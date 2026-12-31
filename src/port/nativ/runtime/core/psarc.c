/*
 * psarc.c: PSARC archives on the host (see psarc.h). Moved out of fios.c, with byte-range and block reads added for
 * gxp_index.c.
 */
#include "psarc.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <zlib.h>

static uint64_t be(const uint8_t *b, int n) { uint64_t v = 0; while (n--) v = v << 8 | *b++; return v; }
static int entry_cmp(const void *a, const void *b) { return strcmp(((const PsarcEntry *)a)->name, ((const PsarcEntry *)b)->name); }
static uint32_t zsize(const Psarc *a, uint32_t blk) { return a->zs[blk] ? a->zs[blk] : a->block_size; }

/* Per-read scratch. The archive is also accessed from concurrent scan
 * threads. Never share an inflate buffer or keep it in the file handle. */
/* A whole-entry reader can group consecutive compressed blocks inside
 * its existing allocation. Never speculate across an entry, grow the
 * scratch for read-ahead, or expose a partially decoded file. */
typedef struct { uint32_t pos, left; } PackedRun;
static uint32_t packed_span(const Psarc *a, const PsarcEntry *e, uint32_t k, uint32_t n,
                            size_t capacity, uint64_t foff) {
	if (a->block_size > (1u << 16) || capacity > (1u << 16)) return n;
	if (!a->nz || e->block >= a->nz) return n;
	const uint64_t count = (e->size - 1) / a->block_size + 1;
	const uint32_t avail = a->nz - e->block;
	/* k is checked by read_block, and the whole-entry table by psarc_read. */
	for (uint64_t next = (uint64_t)k + 1; next < count && next < avail && n < capacity; ++next) {
		const uint64_t remain = e->size - next * a->block_size;
		const uint32_t len = zsize(a, e->block + (uint32_t)next);
		if (len >= a->block_size || len >= remain || len > capacity - n ||
		    foff > (uint64_t)INT64_MAX - n - len) break;
		n += len;
	}
	return n;
}
static int read_block(const Psarc *a, const PsarcEntry *e, uint32_t k, uint64_t *foff, uint8_t *out, uint32_t *n, PsarcScratch *z, int reuse, PackedRun *run) {
	const uint64_t at = (uint64_t)k * a->block_size;
	if (!a->block_size || at >= e->size || e->block >= a->nz || k >= a->nz - e->block) return -1;
	const uint32_t zsz = zsize(a, e->block + k);
	const uint32_t want = e->size - at < a->block_size ? (uint32_t)(e->size - at) : a->block_size;
	if (*foff > (uint64_t)INT64_MAX - zsz) return -1;
	if (zsz == want) {   /* stored, including a full block encoded with a zero size */
		if (pread(a->fd, out, want, (off_t)*foff) != (ssize_t)want) return -1;
	} else {
		if (zsz > z->len) {
			free(z->p);
			/* Amortize repeated calls on ordinary blocks only. Never inflate
			 * the scratch reserve to the full size of a large or one-off block. */
			z->len = reuse && zsz < a->block_size && a->block_size <= (1u << 16) ? a->block_size : zsz;
			z->p = malloc(z->len);
			if (!z->p && z->len > zsz) { z->len = zsz; z->p = malloc(zsz); }
			if (!z->p) { z->len = 0; return -1; }
		}
		const uint8_t *input = z->p;
		if (run && run->left) {
			if (run->left < zsz || run->pos > z->len - zsz) return -1;
			input += run->pos;
			run->pos += zsz;
			run->left -= zsz;
		} else {
			const uint32_t span = run && reuse && zsz < want ?
				packed_span(a, e, k, zsz, z->len, *foff) : zsz;
			if (pread(a->fd, z->p, span, (off_t)*foff) != (ssize_t)span) return -1;
			if (span > zsz) { run->pos = zsz; run->left = span - zsz; }
		}
		uLongf got = want;
		const int result = input[0] != 0x78 ? Z_DATA_ERROR : uncompress(out, &got, input, zsz);
		if (result == Z_MEM_ERROR) return -1;
		if (result != Z_OK || got != want) {
			if (zsz < want) return -1; /* never expose an uninitialized suffix */
			memcpy(out, input, want); /* padded stored tail */
		}
	}
	*n = want;
	*foff += zsz;
	return 0;
}
int psarc_block_buffered(const Psarc *a, const PsarcEntry *e, uint32_t k, uint64_t *foff, uint8_t *out, uint32_t *n, PsarcScratch *z) {
	return read_block(a, e, k, foff, out, n, z, (uint64_t)k * a->block_size + a->block_size < e->size, NULL);
}
int psarc_block(const Psarc *a, const PsarcEntry *e, uint32_t k, uint64_t *foff, uint8_t *out, uint32_t *n) {
	PsarcScratch z = {0};
	const int rc = read_block(a, e, k, foff, out, n, &z, 0, NULL);
	free(z.p);
	return rc;
}
uint8_t *psarc_read(const Psarc *a, const PsarcEntry *e) {
	if (e->size >= SIZE_MAX || !a->block_size) return NULL;
	if (e->size && (e->block >= a->nz || (e->size - 1) / a->block_size >= a->nz - e->block)) return NULL;
	/* Each call writes exactly min(block_size, remaining) to the final
	 * destination. Leave one byte for the manifest's terminating NUL. */
	uint8_t *out = malloc((size_t)e->size + 1);
	if (!out) return NULL;
	PsarcScratch z = {0};
	PackedRun run = {0};
	uint64_t got = 0, foff = e->off;
	for (uint32_t k = 0; got < e->size; k++) {
		uint32_t n;
		if (read_block(a, e, k, &foff, out + (size_t)got, &n, &z, e->size - got > a->block_size, &run)) {
			free(z.p); free(out); return NULL;
		}
		got += n;
	}
	free(z.p);
	out[(size_t)got] = 0;
	return out;
}
int psarc_read_range(const Psarc *a, const PsarcEntry *e, uint64_t off, void *out, size_t len) {
	if (off > e->size || len > e->size - off) return -1;
	if (!len) return 0;
	if (!a->block_size || e->block >= a->nz || (off + len - 1) / a->block_size >= a->nz - e->block) return -1;
	const uint32_t k0 = (uint32_t)(off / a->block_size), k1 = (uint32_t)((off + len - 1) / a->block_size);
	uint64_t foff = e->off;
	for (uint32_t k = 0; k < k0; k++) {
		const uint32_t bytes = zsize(a, e->block + k);
		if (foff > (uint64_t)INT64_MAX - bytes) return -1;
		foff += bytes;
	}
	PsarcScratch z = {0};
	/* Commit a block to the caller only after the entire read and inflate
	 * succeeded. The private whole-file path can still decode in place. */
	uint8_t *blk = NULL;
	size_t done = 0;
	for (uint32_t k = k0; k <= k1; k++) {
		const uint64_t bstart = (uint64_t)k * a->block_size, from = off + done - bstart;
		const size_t want = e->size - bstart < a->block_size ? (size_t)(e->size - bstart) : a->block_size;
		const size_t take = want - (size_t)from < len - done ? want - (size_t)from : len - done;
		uint8_t *dst = (uint8_t *)out + done;
		if (!blk) {
			blk = malloc(want);
			if (!blk) break;
		}
		uint32_t n;
		if (read_block(a, e, k, &foff, blk, &n, &z, k != k1, NULL)) break;
		memcpy(dst, blk + from, take);
		done += take;
	}
	free(z.p); free(blk);
	return done == len ? 0 : -1;
}
int psarc_open(Psarc *a, const char *path) {
	memset(a, 0, sizeof *a); a->fd = -1;
	const int fd = open(path, O_RDONLY);
	uint8_t h[32];
	if (fd < 0 || pread(fd, h, 32, 0) != 32 || memcmp(h, "PSAR", 4)) { if (fd >= 0) close(fd); return -1; }
	const uint32_t toc = (uint32_t)be(h + 12, 4), esz = (uint32_t)be(h + 16, 4), n = (uint32_t)be(h + 20, 4);
	a->block_size = (uint32_t)be(h + 24, 4); a->icase = be(h + 28, 4) & 1; a->fd = fd;
	if (toc < 32 + (uint64_t)n * esz || esz < 30 || !n || n > INT32_MAX || !a->block_size) { close(fd); a->fd = -1; return -1; }
	uint8_t *t = malloc(toc);
	if (!t || pread(fd, t, toc, 0) != (ssize_t)toc) { free(t); close(fd); a->fd = -1; return -1; }
	const int zb = a->block_size <= 0x10000 ? 2 : a->block_size <= 0x1000000 ? 3 : 4;
	a->nz = (toc - 32 - n * esz) / zb;
	if ((uint64_t)a->nz + 1 > SIZE_MAX / sizeof *a->zs) { free(t); psarc_close(a); return -1; }
	a->zs = malloc(sizeof *a->zs * ((size_t)a->nz + 1));
	if (!a->zs) { free(t); psarc_close(a); return -1; }
	for (uint32_t i = 0; i < a->nz; i++) a->zs[i] = (uint32_t)be(t + 32 + n * esz + i * zb, zb);
	PsarcEntry *all = calloc(n, sizeof *all);
	if (!all) { free(t); psarc_close(a); return -1; }
	for (uint32_t i = 0; i < n; i++) {
		const uint8_t *e = t + 32 + i * esz;
		all[i].block = (uint32_t)be(e + 16, 4); all[i].size = be(e + 20, 5); all[i].off = be(e + 25, 5);
	}
	free(t);
	char *man = (char *)psarc_read(a, &all[0]);
	if (!man) { free(all); psarc_close(a); return -1; }
	man[all[0].size] = 0;   /* (psarc_read leaves room) */
	a->e = calloc(n, sizeof *a->e);
	if (!a->e) { free(man); free(all); psarc_close(a); return -1; }
	/* Match the tool reader: blank lines consume no entry. Validate the entire list. */
	char *line = man, *end = man + all[0].size;
	while (line < end) {
		char *next = line + strcspn(line, "\r\n");
		if (next < end) {
			if (!*next) goto bad_manifest;  /* embedded NUL */
			*next++ = 0;
		}
		while (*line == '/') line++;
		if (*line) {
			if ((uint32_t)a->n >= n - 1) goto bad_manifest;
			PsarcEntry *entry = &a->e[a->n];
			*entry = all[a->n + 1];
			entry->name = strdup(line);
			if (!entry->name) goto bad_manifest;
			if (a->icase) for (char *q = entry->name; *q; q++) if (*q >= 'A' && *q <= 'Z') *q += 32;
			a->n++;
		}
		line = next;
	}
	if ((uint32_t)a->n != n - 1) goto bad_manifest;
	free(man); free(all);
	qsort(a->e, a->n, sizeof *a->e, entry_cmp);
	return 0;
bad_manifest:
	free(man); free(all); psarc_close(a); return -1;
}
void psarc_close(Psarc *a) {
	if (a->fd >= 0) close(a->fd);
	for (int i = 0; i < a->n; i++) free(a->e[i].name);
	free(a->e); free(a->zs);
	memset(a, 0, sizeof *a); a->fd = -1;
}
const PsarcEntry *psarc_find(const Psarc *a, const char *name) {
	const PsarcEntry probe = { (char *)name };
	return bsearch(&probe, a->e, a->n, sizeof *a->e, entry_cmp);
}
