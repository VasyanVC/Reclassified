/*
 * gxp_index.c: where a game's shader programs (GXPs) are in its own files, for the shader recipes' loader (gfx_gpu.c).
 *
 * A recipe names its programs by content hash; the game registers them only as it loads them (a level's on its load
 * screen), and building them cold takes longer than that screen lasts. But the programs are in the game's files as they
 * are registered -- Killzone's sit uncompressed inside its lumps, in game_data/data_ngp.psarc (mission 2's art lump alone
 * holds 3070, byte-identical to what the game registers). So every file under app0 is scanned once for GXP headers
 * ("GXP\0", the size at +8): each PSARC's entries block by block (psarc.c), other files as they are, media skipped. The
 * index -- each program's content hash, size, file, archive entry and offset; not a byte of the program -- is cached in
 * the shader cache (programs.idx) and rebuilt when the eligible files or their identities change. The programs the recipes want
 * are read: a range read inflates only the one or two 64 KB blocks a program sits in.
 * All of it on background threads at a low priority (the scan's first run: a few seconds of a few cores).
 */
#include "gxp_index.h"
#include "platform.h"
#include "caps.h"   /* INSTR-31 phase 2: the tier's scan-thread count and the process cap */
#include "psarc.h"
#include "usse.h"
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif
#ifdef __APPLE__
#include <pthread/qos.h>
#endif
#ifdef __linux__
#include <sys/resource.h>
#include <sys/syscall.h>
#endif

/* PSARC manifest normalization can change the entry numbers stored in v2. */
#define IDX_HEADER "# ativ program index 4"
typedef struct { uint32_t hash, size; int32_t src, entry; uint64_t off; } Loc;   /* entry -1: a plain file */
typedef struct { char *rel; int psarc; uint64_t size, mtime, change; Psarc ps; } Source;
static struct {
	char app0[1024], cache[1024];
	Source *src; int nsrc, src_cap, issues;
	Loc *loc; int nloc, cap; pthread_mutex_t m;
	struct Item { int src, entry; } *items; int nitems; int next;   /* the scan's work: a file, or one entry of an archive (-1: the file itself) */
	uint32_t *want; int nwant, want_all;   /* want_all: every program the index finds (gxp_index_start with no list: gfx_gpu.c's predicted shaders) */
	struct Have { uint32_t hash, size; uint8_t *bytes; } *have; int nhave;   /* sorted by hash */
	int ready, started;
} gi = { .m = PTHREAD_MUTEX_INITIALIZER };

static double now_s(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec / 1e9; }
static void issue(const char *reason, const char *path) {
	if (__atomic_fetch_add(&gi.issues, 1, __ATOMIC_RELAXED) < 8)
		fprintf(stderr, "    gxp index: %s: %s\n", reason, path);
}
static void low_priority(void) {
#ifdef _WIN32
	SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
#elif defined(__APPLE__)
	pthread_set_qos_class_self_np(QOS_CLASS_UTILITY, 0);
#elif defined(__linux__)
	setpriority(PRIO_PROCESS, (id_t)syscall(SYS_gettid), 15);
#endif
}
static int skipped(const char *name) {   /* media: no programs in them, and most of a game's bytes */
	static const char *ext[] = { ".mp4", ".at9", ".at3", ".wav", ".mp3", ".ogg", ".pam", ".pmf", ".avi", ".bik", ".png", ".jpg", ".jpeg", ".gxt", ".dds", ".sfo", ".ttf", ".otf", 0 };
	const char *dot = strrchr(name, '.'); if (!dot) return 0;
	for (int i = 0; ext[i]; i++) if (!strcasecmp(dot, ext[i])) return 1;
	return 0;
}
static int source_meta(Source *s, int fd) {
	struct stat st;
	char magic[4];
	if (fstat(fd, &st) || pread(fd, magic, sizeof magic, 0) != sizeof magic) return 0;
	s->size = (uint64_t)st.st_size;
	s->psarc = !memcmp(magic, "PSAR", 4);
#ifdef _WIN32
	FILE_BASIC_INFO info;
	if (!GetFileInformationByHandleEx((HANDLE)_get_osfhandle(fd), FileBasicInfo, &info, sizeof info)) {
		s->mtime = (uint64_t)st.st_mtime;
		s->change = (uint64_t)st.st_ctime;
		return 2;
	}
	s->mtime = (uint64_t)info.LastWriteTime.QuadPart;
	s->change = (uint64_t)info.ChangeTime.QuadPart;
#elif defined(__APPLE__)
	s->mtime = (uint64_t)st.st_mtimespec.tv_sec * 1000000000 + st.st_mtimespec.tv_nsec;
	s->change = (uint64_t)st.st_ctimespec.tv_sec * 1000000000 + st.st_ctimespec.tv_nsec;
#else
	s->mtime = (uint64_t)st.st_mtim.tv_sec * 1000000000 + st.st_mtim.tv_nsec;
	s->change = (uint64_t)st.st_ctim.tv_sec * 1000000000 + st.st_ctim.tv_nsec;
#endif
	return 1;
}

/* The indexer never needs to keep the whole asset in memory. */
enum { GXP_SCAN_WINDOW = 1u << 20 };
#ifdef _WIN32
/* Budget optional IO workers from actual free memory, independently of
 * memory generation or brand. A directory walk only needs metadata and a
 * small worker stack. A cold scan also keeps a search window, a possible
 * crossing program, packed scratch, and a range decoder. Limit estimated
 * worker storage to 1/16 of currently available memory and commit so this
 * background work can coexist with the renderer. The estimate is advisory.
 * The serial and allocation-failure paths remain necessary. */
static uint64_t index_worker_bytes(int scan) {
	const uint64_t allowance = GXP_SCAN_WINDOW;
	if (!scan) return allowance;
	uint64_t block = 0, packed = 0;
	for (int i = 0; i < gi.nsrc; ++i) {
		const Psarc *ps = &gi.src[i].ps;
		if (ps->fd < 0 || !ps->block_size) continue;
		if (ps->block_size > block) block = ps->block_size;
		for (uint32_t j = 0; j < ps->nz; ++j)
			if (ps->zs[j] > packed) packed = ps->zs[j];
	}
	if (block > packed) packed = block;
	const uint64_t window = block > GXP_SCAN_WINDOW ? block : GXP_SCAN_WINDOW;
	return allowance + window + 3 + GXP_SCAN_WINDOW + 2 * packed + block;
}
static int index_room_for(int workers, uint64_t bytes, uint64_t queue) {
	if (workers <= 1) return workers;
	MEMORYSTATUSEX m = {0};
	m.dwLength = sizeof m;
	if (!GlobalMemoryStatusEx(&m)) return 1;
	const uint64_t room = m.ullAvailPhys < m.ullAvailPageFile ? m.ullAvailPhys : m.ullAvailPageFile;
	const uint64_t budget = room / 16;
	if (budget <= queue) return 1;
	const uint64_t count = (budget - queue) / bytes;
	return count >= (unsigned)workers ? workers : count ? (int)count : 1;
}
#endif
static int index_threads(void) {
	int nt = plat_cpu_count() / 3; if (nt < 1) nt = 1; if (nt > 4) nt = 4;
	{	/* INSTR-31 phase 2: the tier's scan-thread count (LOW 2, MID/HIGH min(4, cores/3)) and the process cap; legacy: unchanged */
		const RecompPolicy *p = recomp_runtime_policy();
		if (p->tier != RECOMP_TIER_LEGACY && p->gxp_scan_threads && (int)p->gxp_scan_threads < nt) nt = (int)p->gxp_scan_threads;
		{ int cap = (int)recomp_policy_thread_count((uint32_t)nt); if (cap < nt) nt = cap; }
	}
	if (nt < 1) nt = 1; if (nt > 4) nt = 4;
	return nt;
}

static int read_source(Source *s, const char *path, const char *rel) {
	int fd = open(path, O_RDONLY);
	if (fd < 0) { issue("cannot open source", rel); return 0; }
	const int ok = source_meta(s, fd);
	close(fd);
	if (!ok || !s->size) { issue("cannot read source identity", rel); return 0; }
	if (ok == 2) issue("high-resolution source identity unavailable", rel);
	return 1;
}

static int source_add(const char *path, const char *rel, int deferred) {
	Source s = {0};
	s.ps.fd = -1;
	if (!deferred && !read_source(&s, path, rel)) return 1;
	if (gi.nsrc == gi.src_cap) {
		if (gi.src_cap > INT_MAX / 2 || (size_t)gi.src_cap > SIZE_MAX / 2 / sizeof *gi.src) return 0;
		int cap = gi.src_cap ? 2 * gi.src_cap : 256;
		Source *next = realloc(gi.src, (size_t)cap * sizeof *next);
		if (!next) return 0;
		gi.src = next; gi.src_cap = cap;
	}
	s.rel = strdup(rel);
	if (!s.rel) return 0;
	gi.src[gi.nsrc++] = s;
	return 1;
}

static int walk(const char *dir, const char *rel, unsigned depth, int deferred) {
	DIR *d = opendir(dir);
	if (!d) { issue("cannot read directory", dir); return 1; }
	int ok = 1;
	for (;;) {
		errno = 0;
		struct dirent *de = readdir(d);
		if (!de) { if (errno) issue("directory enumeration stopped", dir); break; }
		if (de->d_name[0] == '.') continue;
		char p[2048], r[1024];
		if ((size_t)snprintf(p, sizeof p, "%s/%s", dir, de->d_name) >= sizeof p ||
		    (size_t)snprintf(r, sizeof r, "%s%s%s", rel, *rel ? "/" : "", de->d_name) >= sizeof r) {
			issue("source path is too long", de->d_name); continue;
		}
		struct stat st;
		if (stat(p, &st)) { issue("cannot inspect source", r); continue; }
		if (S_ISDIR(st.st_mode)) {
			if (depth >= 128) { issue("directory depth exceeded", r); continue; }
			if (!walk(p, r, depth + 1, deferred)) { ok = 0; break; }
		} else if (S_ISREG(st.st_mode) && st.st_size >= 16 && !skipped(de->d_name)) {
			if (!source_add(p, r, deferred)) { ok = 0; break; }
		}
	}
	closedir(d);
	return ok;
}
/* The inventory is fixed during this pass. Each worker fills a distinct
 * slot and preserves the exact header, file size and high-resolution times.
 * The caller alone compacts failed reads and sorts the surviving entries. */
static void *identity_worker(void *arg) {
	int *next = arg;
	low_priority();
	for (;;) {
		const int i = __atomic_fetch_add(next, 1, __ATOMIC_RELAXED);
		if (i >= gi.nsrc) return NULL;
		Source *s = &gi.src[i];
		char path[2048];
		if ((size_t)snprintf(path, sizeof path, "%s/%s", gi.app0, s->rel) >= sizeof path) {
			issue("source path is too long", s->rel);
			s->size = 0;
		} else if (!read_source(s, path, s->rel)) s->size = 0;
	}
}

static void collect_identities(int nt) {
	pthread_t threads[3];
	int started = 0, next = 0;
	/* The index thread participates, including when all helper starts fail. */
	if (gi.nsrc >= 128)
		for (int i = 1; i < nt; ++i)
			if (!pthread_create(&threads[started], NULL, identity_worker, &next)) ++started;
	identity_worker(&next);
	for (int i = 0; i < started; ++i) pthread_join(threads[i], NULL);
	int count = 0;
	for (int i = 0; i < gi.nsrc; ++i) {
		if (!gi.src[i].size) { free(gi.src[i].rel); continue; }
		if (count != i) gi.src[count] = gi.src[i];
		++count;
	}
	gi.nsrc = count;
}

static int identity_threads(void) {
#if defined(_WIN32) && !defined(CASCADE_BASE)
	const char *title = getenv("RECOMP_TITLE");
	const char *edition = getenv("RECOMP_CODBOD_EDITION");
	const char *option = getenv("RECOMP_CODBOD_PARALLEL_INDEX");
	if (title && !strcmp(title, "PCSB00232") && edition && !strcmp(edition, title) &&
	    !getenv("RECOMP_CODBOD_BASE") && (!option || !strcmp(option, "1"))) return index_room_for(index_threads(), index_worker_bytes(0), 0);
#endif
	return 1;
}

static int source_cmp(const void *a, const void *b) {
	return strcmp(((const Source *)a)->rel, ((const Source *)b)->rel);
}
/* Recheck the span supplied by the earlier window or the on-disk index
 * against this read. A source may have been replaced between the two. */
static int program_span_matches(const uint8_t *b, uint32_t span) {
	if (span < 128 || span > (1u << 20) || memcmp(b, "GXP", 4)) return 0;
	uint32_t n;
	memcpy(&n, b + 8, sizeof n);
	return n == span;
}
static int add(uint32_t hash, uint32_t size, int src, int entry, uint64_t off) {
	pthread_mutex_lock(&gi.m);
	if (gi.nloc == gi.cap) {
		int c = gi.cap ? (gi.cap <= INT_MAX / 2 ? 2 * gi.cap : 0) : 16384;
		Loc *n = c && (size_t)c <= SIZE_MAX / sizeof *n ? realloc(gi.loc, (size_t)c * sizeof *n) : NULL;
		if (!n) { pthread_mutex_unlock(&gi.m); return 0; }
		gi.loc = n; gi.cap = c;
	}
	gi.loc[gi.nloc++] = (Loc){ hash, size, src, entry, off };
	pthread_mutex_unlock(&gi.m);
	return 1;
}
/* the GXP headers in buf[0, n) (an item's bytes from offset base on), each one's whole program from `get` when it runs
 * past buf; magic at buf[i] for i < limit only (the window's overlap is searched again with the next one) */
typedef int (*GetFn)(void *ctx, uint64_t off, void *out, size_t len);
static void find(const uint8_t *buf, size_t n, size_t limit, uint64_t base, uint64_t total, GetFn get, void *ctx, int src, int entry) {
	for (size_t i = 0; i < limit; i++) {
		const uint8_t *g = memchr(buf + i, 'G', limit - i); if (!g) return;
		i = (size_t)(g - buf);
		if (i + 4 > n || memcmp(g, "GXP", 4)) continue;
		uint8_t hdr[12]; const uint8_t *hp = g;
		if (i + 12 > n) {
			if (base + i + 12 > total) continue;
			if (get(ctx, base + i, hdr, sizeof hdr)) {
				issue("cannot read candidate header", gi.src[src].rel); continue;
			}
			hp = hdr;
		}
		uint32_t size; memcpy(&size, hp + 8, 4);
		if (size < 128 || size > (1u << 20) || base + i + size > total) continue;
		uint8_t *owned = NULL;
		if (i + size > n) {
			owned = malloc(size);
			if (!owned || get(ctx, base + i, owned, size)) {
				issue("cannot read candidate program", gi.src[src].rel);
				free(owned); continue;
			}
			g = owned;
		}
		if (owned && !program_span_matches(g, size)) {
			issue("source changed while reading a program", gi.src[src].rel);
		} else if (usse_gxp_sane(g, size)) {
			uint32_t sz;
			uint32_t h = usse_gxp_hash(g, &sz);
			if (!add(h, sz, src, entry, base + i)) issue("program index allocation failed", gi.src[src].rel);
		}
		free(owned);
	}
}
typedef struct { Source *s; const PsarcEntry *e; int fd; } Ctx;
static int get_any(void *c, uint64_t off, void *out, size_t len) {
	Ctx *x = c;
	if (x->e) return psarc_read_range(&x->s->ps, x->e, off, out, len);
	return pread(x->fd, out, len, (off_t)off) == (ssize_t)len ? 0 : -1;
}
/* One work buffer per scanner. The search only retains offsets, so this
 * storage is free for the next file after find() returns. A large archive
 * block never becomes permanent capacity for unrelated files. */
typedef struct { uint8_t *bytes; size_t capacity; PsarcScratch packed; } ScanBuffer;
static uint8_t *scan_storage(ScanBuffer *scratch, size_t n) {
	if (scratch->capacity < n) {
		/* All previous contents are dead. Avoid keeping a second live copy. */
		free(scratch->bytes);
		scratch->bytes = malloc(n);
		scratch->capacity = scratch->bytes ? n : 0;
	}
	return scratch->bytes;
}
static void scan_item(struct Item it, ScanBuffer *scratch) {
	const int si = it.src, ei = it.entry; Source *s = &gi.src[si];
	if (ei >= 0) {   /* a PSARC entry: block by block, each searched with the previous block's last bytes before it */
		const PsarcEntry *e = &s->ps.e[ei]; const uint32_t bs = s->ps.block_size;
		if (!bs || (uint64_t)bs + 3 > SIZE_MAX) { issue("invalid archive block size", s->rel); return; }
		uint8_t *buf = scan_storage(scratch, (size_t)bs + 3);
		if (!buf) { issue("archive scan allocation failed", s->rel); return; }
		Ctx x = { s, e, -1 }; uint64_t foff = e->off; size_t carry = 0;
		for (uint32_t k = 0; (uint64_t)k * bs < e->size; k++) {
			uint32_t n;
			if (psarc_block_buffered(&s->ps, e, k, &foff, buf + carry, &n, &scratch->packed)) {
				issue("cannot read archive member", e->name ? e->name : s->rel); break;
			}
			const uint64_t base = (uint64_t)k * bs - carry;
			const size_t have = carry + n;
			const int last = (uint64_t)k * bs + n >= e->size;
			carry = last ? 0 : (have < 3 ? have : 3);
			find(buf, have, have - carry, base, e->size, get_any, &x, si, ei);
			memmove(buf, buf + have - carry, carry);
		}
		if (bs > GXP_SCAN_WINDOW || scratch->packed.len > GXP_SCAN_WINDOW) {
			free(scratch->packed.p);
			free(scratch->bytes);
			*scratch = (ScanBuffer){0};
		}
	} else {   /* a plain file, at most 1 MiB at a time */
		char p[2048]; snprintf(p, sizeof p, "%s/%s", gi.app0, s->rel);
		const int fd = open(p, O_RDONLY);
		if (fd < 0) { issue("cannot open source for scan", s->rel); return; }
		size_t win = s->size < GXP_SCAN_WINDOW ? (size_t)s->size : GXP_SCAN_WINDOW;
		uint8_t *buf = scan_storage(scratch, win + 3);
		/* The three-byte overlap and the get_any fallback also work with
		 * shorter windows. A failed allocation must not skip the file. */
		while (!buf && win > 4096) {
			win = win / 2 < 4096 ? 4096 : win / 2;
			buf = scan_storage(scratch, win + 3);
		}
		Ctx x = { s, 0, fd };
		if (!buf) issue("file scan allocation failed", s->rel);
		for (uint64_t at = 0; buf && at < s->size; ) {
			const size_t want = s->size - at < win ? (size_t)(s->size - at) : win;
			const uint64_t remaining = s->size - at - want;
			const size_t have = want + (remaining < 3 ? (size_t)remaining : 3);
			if (pread(fd, buf, have, (off_t)at) != (ssize_t)have) { issue("cannot read source for scan", s->rel); break; }
			find(buf, have, want, at, s->size, get_any, &x, si, -1);
			at += want;
		}
		close(fd);
	}
}
/* Even with no space for an optional work list, visit all sources serially.
 * The index thread always participates. Only helpers can retire. */
typedef struct { int participants; uint64_t bytes, queue; } ScanHelper;
static void *scan_worker(void *arg) {
	low_priority();
	ScanBuffer scratch = {0};
#ifdef _WIN32
	const ScanHelper *helper = arg;
	unsigned left = 128;
	uint64_t span = 0;
#else
	(void)arg;
#endif
	for (;;) {
#ifdef _WIN32
		/* Recheck between items, before reserving another. Never retire
		 * with a claimed item, even if a large file straddles the check. */
		if (helper && (!left || span >= (32u << 20))) {
			if (index_room_for(helper->participants, helper->bytes, helper->queue) < helper->participants) break;
			left = 128;
			span = 0;
		}
#endif
		const int i = __atomic_fetch_add(&gi.next, 1, __ATOMIC_RELAXED);
		if (i >= gi.nitems) break;
		const struct Item item = gi.items[i];
#ifdef _WIN32
		if (helper) {
			const Source *src = &gi.src[item.src];
			const uint64_t bytes = item.entry < 0 ? src->size : src->ps.e[item.entry].size;
			span += bytes > (32u << 20) ? (32u << 20) : bytes;
			--left;
		}
#endif
		scan_item(item, &scratch);
	}
	free(scratch.packed.p);
	free(scratch.bytes);
	return 0;
}
static size_t scan_queue_size(void) {
	/* Leave room for each participant's final atomic increment. */
	const size_t max_items = SIZE_MAX / sizeof *gi.items < (size_t)INT_MAX - 4 ?
	                         SIZE_MAX / sizeof *gi.items : (size_t)INT_MAX - 4;
	size_t total = 0;
	for (int i = 0; i < gi.nsrc; ++i) {
		const Psarc *ps = &gi.src[i].ps;
		const size_t n = ps->fd < 0 ? 1 : (size_t)ps->n;
		if (n > max_items - total) return 0;
		total += n;
	}
	return total > 1 ? total * sizeof *gi.items : 0;
}
static void scan_sources(void) {
	int nt = index_threads();
	const size_t queue = nt > 1 ? scan_queue_size() : 0;
	uint64_t bytes = 0;
#ifdef _WIN32
	if (queue) {
		bytes = index_worker_bytes(1);
		nt = index_room_for(nt, bytes, queue);
	}
retry_serial:
#endif
	gi.next = gi.nitems = 0;
	gi.items = nt > 1 && queue ? malloc(queue) : NULL;
	ScanBuffer scratch = {0};
	for (int i = 0; i < gi.nsrc; ++i) {
		const Psarc *ps = &gi.src[i].ps;
		const int start = ps->fd < 0 ? -1 : 0;
		const int end = ps->fd < 0 ? 0 : ps->n;
		for (int k = start; k < end; ++k) {
			const struct Item item = { i, k };
			if (gi.items) gi.items[gi.nitems++] = item;
			else scan_item(item, &scratch);
		}
	}
	if (!gi.items) {
		free(scratch.packed.p);
		free(scratch.bytes);
		return;
	}
#ifdef _WIN32
	nt = index_room_for(nt, bytes, queue);
	if (nt == 1) {
		/* Pressure can rise while the work list is being filled. No
		 * item has been claimed yet, so drop it before the first read. */
		free(gi.items);
		gi.items = NULL;
		goto retry_serial;
	}
#endif
	pthread_t workers[3];
	ScanHelper args[3];
	int started = 0;
	for (int i = 1; i < nt && i < gi.nitems; ++i) {
		args[started] = (ScanHelper){ started + 2, bytes, queue };
		if (!pthread_create(&workers[started], NULL, scan_worker, &args[started])) ++started;
	}
	scan_worker(NULL);
	for (int i = 0; i < started; ++i) pthread_join(workers[i], NULL);
	free(gi.items); gi.items = NULL;
}
static int loc_cmp(const void *a, const void *b) { const Loc *x = a, *y = b; return x->hash < y->hash ? -1 : x->hash > y->hash ? 1 : x->src != y->src ? x->src - y->src : x->entry != y->entry ? x->entry - y->entry : x->off < y->off ? -1 : x->off > y->off; }
/* Detect accidental changes to sorted entries before subset lookup. Hash
 * fixed-width values, never host padding or text-mode line endings. */
static uint32_t location_checksum(void) {
	uint32_t h = 2166136261u;
	for (int i = 0; i < gi.nloc; ++i) {
		const Loc *l = &gi.loc[i];
		const uint32_t fields[] = { l->hash, l->size, (uint32_t)l->src, (uint32_t)l->entry,
		                            (uint32_t)l->off, (uint32_t)(l->off >> 32) };
		for (unsigned j = 0; j < sizeof fields / sizeof fields[0]; ++j)
			h = (h ^ fields[j]) * 16777619u;
	}
	return h;
}
static int load_cache(const char *path) {   /* 1: the index as it was saved, its files unchanged */
	FILE *f = fopen(path, "r"); if (!f) return 0;
	char line[4096];
	int ok = fgets(line, sizeof line, f) && !strcmp(line, IDX_HEADER "\n"), nf = 0, complete = 0;
	while (ok && fgets(line, sizeof line, f)) {
		if (complete || !strchr(line, '\n')) { ok = 0; break; }
		if (line[0] == 'F') {
			int i, ps, end; unsigned long long sz, mt, change;
			if (sscanf(line, "F %d %d %llu %llu %llu%n", &i, &ps, &sz, &mt, &change, &end) != 5 ||
			    i != nf || i >= gi.nsrc || line[end] != ' ' || gi.src[i].psarc != ps ||
			    gi.src[i].size != sz || gi.src[i].mtime != mt || gi.src[i].change != change) { ok = 0; break; }
			line[strcspn(line, "\n")] = 0;
			if (strcmp(line + end + 1, gi.src[i].rel)) { ok = 0; break; }
			nf++;
		} else if (line[0] == 'G') {
			unsigned h, sz; int s, e, end; unsigned long long off;
			if (nf != gi.nsrc || sscanf(line, "G %x %u %d %d %llu%n", &h, &sz, &s, &e, &off, &end) != 5 ||
			    line[end] != '\n' || s < 0 || s >= gi.nsrc || sz < 128 || sz > (1u << 20) ||
			    (gi.nloc && h <= gi.loc[gi.nloc - 1].hash)) { ok = 0; break; }
			const Source *src = &gi.src[s];
			if (src->psarc ? e < 0 || e >= src->ps.n : e != -1) { ok = 0; break; }
			const uint64_t limit = e < 0 ? src->size : src->ps.e[e].size;
			if (off > limit || sz > limit - off || !add(h, sz, s, e, off)) { ok = 0; break; }
		} else if (line[0] == 'E') {
			int count, end; unsigned checksum;
			complete = sscanf(line, "E %d %8x%n", &count, &checksum, &end) == 2 && checksum == location_checksum() && line[end] == '\n' && count == gi.nloc;
			if (!complete) ok = 0;
		} else ok = 0;
	}
	ok = ok && complete && !ferror(f);
	fclose(f);
	if (!ok || nf != gi.nsrc) { gi.nloc = 0; return 0; }
	return 1;
}
static void save_cache(const char *path) {
	char tmp[1100]; snprintf(tmp, sizeof tmp, "%s.%d.tmp", path, (int)getpid());
	FILE *f = fopen(tmp, "w");
	if (!f) { fprintf(stderr, "    gxp index: cannot create cache %s: %s\n", tmp, strerror(errno)); return; }
	fprintf(f, "%s\n", IDX_HEADER);
	for (int i = 0; i < gi.nsrc; i++) fprintf(f, "F %d %d %llu %llu %llu %s\n", i, gi.src[i].psarc,
	        (unsigned long long)gi.src[i].size, (unsigned long long)gi.src[i].mtime, (unsigned long long)gi.src[i].change, gi.src[i].rel);
	for (int i = 0; i < gi.nloc; i++) fprintf(f, "G %08x %u %d %d %llu\n", gi.loc[i].hash, gi.loc[i].size, gi.loc[i].src, gi.loc[i].entry, (unsigned long long)gi.loc[i].off);
	fprintf(f, "E %d %08x\n", gi.nloc, (unsigned)location_checksum());
	int failed = ferror(f);
	if (fclose(f)) failed = 1;
	if (failed || rename(tmp, path)) {
		fprintf(stderr, "    gxp index: cannot replace cache %s\n", path);
		unlink(tmp);
	}
}
static int u32_cmp(const void *a, const void *b) { const uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b; return (x > y) - (x < y); }
static void *index_main(void *arg) {
	(void)arg; low_priority();
	const double t0 = now_s();
	const int nt_identity = identity_threads();
	if (!walk(gi.app0, "", 0, nt_identity > 1)) issue("source inventory allocation failed", gi.app0);
	if (nt_identity > 1) collect_identities(nt_identity);
	if (gi.nsrc > 1) qsort(gi.src, (size_t)gi.nsrc, sizeof *gi.src, source_cmp);
	for (int i = 0; i < gi.nsrc; i++) {
		Source *s = &gi.src[i];
		if (!s->psarc) continue;
		char path[2048]; snprintf(path, sizeof path, "%s/%s", gi.app0, s->rel);
		if (psarc_open(&s->ps, path)) issue("cannot open PSARC", s->rel);
	}
	char idx[1100]; snprintf(idx, sizeof idx, "%s/programs.idx", gi.cache);
	int cached = !gi.issues && load_cache(idx);
load_programs:
	if (!cached) {
		scan_sources();
		if (gi.nloc > 1) qsort(gi.loc, (size_t)gi.nloc, sizeof *gi.loc, loc_cmp);
		int u = 0;
		for (int i = 0; i < gi.nloc; i++)
			if (!u || gi.loc[i].hash != gi.loc[u - 1].hash) gi.loc[u++] = gi.loc[i];
		gi.nloc = u;
	}
	/* load_cache already requires strictly increasing hashes. Both paths now
	 * publish in hash order, including when a requested program is missing. */
	const double t1 = now_s();
	const int count = gi.want_all ? gi.nloc : gi.nwant;
	if (!gi.want_all && count > 1) qsort(gi.want, (size_t)count, sizeof *gi.want, u32_cmp);
	gi.have = count ? calloc((size_t)count, sizeof *gi.have) : NULL;
	if (count && !gi.have) issue("program data allocation failed", gi.app0);
	int nunique = 0;
	for (int w = 0; w < count; w++) {
		if (!gi.want_all && w && gi.want[w] == gi.want[w - 1]) continue;
		nunique++;
		if (!gi.have) continue;
		int lo = w;
		if (!gi.want_all) {
			lo = 0;
			int hi = gi.nloc;
			while (lo < hi) {
				int mid = lo + (hi - lo) / 2;
				if (gi.loc[mid].hash < gi.want[w]) lo = mid + 1;
				else hi = mid;
			}
			if (lo == gi.nloc || gi.loc[lo].hash != gi.want[w]) continue;
		}
		const Loc *l = &gi.loc[lo]; Source *s = &gi.src[l->src];
		const uint32_t span = l->size;
		uint8_t *b = malloc(span);
		if (!b) { issue("program data allocation failed", s->rel); continue; }
		int bad;
		if (l->entry >= 0) bad = !s->psarc || l->entry >= s->ps.n || psarc_read_range(&s->ps, &s->ps.e[l->entry], l->off, b, span);
		else { char p[2048]; snprintf(p, sizeof p, "%s/%s", gi.app0, s->rel); int fd = open(p, O_RDONLY); bad = fd < 0 || pread(fd, b, span, (off_t)l->off) != (ssize_t)span; if (fd >= 0) close(fd); }
		uint32_t sz;
		if (bad || !program_span_matches(b, span) || !usse_gxp_sane(b, span) || usse_gxp_hash(b, &sz) != l->hash || sz != span) {
			/* File metadata alone cannot validate a cached offset. Retry a clean
			 * scan once, only on a payload mismatch, before publishing any data. */
			if (cached && !bad && !gi.issues) {
				fprintf(stderr, "    gxp index: stale program location, rescanning once\n");
				free(b);
				for (int j = 0; j < gi.nhave; j++) free(gi.have[j].bytes);
				free(gi.have);
				gi.have = NULL;
				gi.nhave = gi.nloc = cached = 0;
				goto load_programs;
			}
			issue("cannot read indexed program", s->rel);
			free(b); continue;
		}
		gi.have[gi.nhave++] = (struct Have){ l->hash, l->size, b };
	}
	const double t2 = now_s();
	if (!cached && !gi.issues) save_cache(idx);
	fprintf(stderr, "    gxp index: %d programs in %d files under %s (%s in %.1f s); %d of the %d the shader recipes want read in %.0f ms\n",
	        gi.nloc, gi.nsrc, gi.app0, cached ? "from the cache" : "scanned", t1 - t0, gi.nhave, nunique, (t2 - t1) * 1e3);
	if (gi.issues) fprintf(stderr, "    gxp index: coverage unverified (%d scan/read issues); cache not updated\n", gi.issues);
	for (int i = 0; i < gi.nsrc; i++) {
		if (gi.src[i].ps.fd >= 0) psarc_close(&gi.src[i].ps);
		free(gi.src[i].rel);
	}
	free(gi.src); gi.src = NULL; gi.nsrc = gi.src_cap = 0;
	free(gi.want); gi.want = NULL; gi.nwant = 0;
	free(gi.loc); gi.loc = 0; gi.nloc = gi.cap = 0;
	__atomic_store_n(&gi.ready, 1, __ATOMIC_RELEASE);
	return 0;
}
void gxp_index_start(const char *app0, const char *cache_dir, const uint32_t *want, int nwant) {
	if (gi.started++) return;
	if (!app0 || !*app0 || !cache_dir || !*cache_dir || nwant < 0 ||
	    strlen(app0) >= sizeof gi.app0 || strlen(cache_dir) >= sizeof gi.cache) {
		fprintf(stderr, "    gxp index: invalid source, cache path, or requested count\n");
		__atomic_store_n(&gi.ready, 1, __ATOMIC_RELEASE); return;
	}
	strcpy(gi.app0, app0); strcpy(gi.cache, cache_dir);
	gi.want_all = !want;
	if (want && nwant) {
		gi.want = (size_t)nwant <= SIZE_MAX / sizeof *gi.want ? malloc((size_t)nwant * sizeof *gi.want) : NULL;
		if (!gi.want) {
			fprintf(stderr, "    gxp index: cannot allocate %d requested hashes\n", nwant);
			__atomic_store_n(&gi.ready, 1, __ATOMIC_RELEASE); return;
		}
		memcpy(gi.want, want, (size_t)nwant * sizeof *want); gi.nwant = nwant;
	}
	pthread_t t;
	if (pthread_create(&t, 0, index_main, 0)) {
		fprintf(stderr, "    gxp index: cannot start the index thread\n");
		free(gi.want); gi.want = NULL; gi.nwant = 0;
		__atomic_store_n(&gi.ready, 1, __ATOMIC_RELEASE); return;
	}
	pthread_detach(t);
}
int gxp_index_ready(void) { return __atomic_load_n(&gi.ready, __ATOMIC_ACQUIRE); }
int gxp_index_count(void) { return gxp_index_ready() ? gi.nhave : 0; }
uint32_t gxp_index_hash_at(int i) { return gxp_index_ready() && i >= 0 && i < gi.nhave ? gi.have[i].hash : 0; }
const uint8_t *gxp_index_program(uint32_t hash, uint32_t *size) {
	if (!gxp_index_ready()) return 0;
	int lo = 0, hi = gi.nhave;
	while (lo < hi) { int mid = lo + (hi - lo) / 2; if (gi.have[mid].hash < hash) lo = mid + 1; else hi = mid; }
	if (lo == gi.nhave || gi.have[lo].hash != hash) return 0;
	*size = gi.have[lo].size; return gi.have[lo].bytes;
}
