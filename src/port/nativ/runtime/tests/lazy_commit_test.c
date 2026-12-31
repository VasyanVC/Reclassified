/*
 * lazy_commit_test.c - INSTR-31 D1 regression test for the RECOMP_COMMIT=reserve lazy guest arena.
 *
 * D1 (found by the INSTR-31 next A/B, report/instr31/next-ab.md section 4.7): with commit=reserve the 4 GiB
 * guest arena is MEM_RESERVE/PAGE_NOACCESS and committed a page at a time from the vectored exception
 * handler. A guest-arena write by the CPU faults into that handler and works, but a write by the KERNEL --
 * the UCRT's large fread handing its buffer straight to ReadFile, read(2)/pread(2)/recv(2) -- cannot raise a
 * user-mode access violation: it fails with ERROR_NOACCESS and the returned count is short. load_image()
 * therefore reported "game.img: truncated" (exit 1) before the first frame, which blocked
 * RECOMP_TIER=low/handheld.
 *
 * The fix: platform.h plat_commit_range() commits the pages of a guest range that belongs to a lazy
 * reservation; the image loader and every OS-mediated read/write of a guest buffer call it first. This test
 * proves, on the real platform layer (platform_win32.c + policy.c + caps_win32.c, no game data):
 *   1. the arena is lazy under RECOMP_COMMIT=reserve (the policy resolves, the first page is MEM_RESERVE);
 *   2. the D1 failure reproduces without the fix: a large fread and read(2) into an uncommitted page return
 *      short with ERROR_NOACCESS (the kernel copy path; the CPU path is the fault handler's, installed like
 *      the runtime's main() does, and is not what D1 was);
 *   3. plat_commit_range() commits exactly the range: the same reads then succeed byte for byte;
 *   4. the memory saving is kept: pages outside the ranges stay MEM_RESERVE (committed bytes << arena size);
 *   5. the real load_image() read shape (VRIM header + segment table + fread per segment, main.c) loads a
 *      synthetic image through the committed path and reports "truncated" without it;
 *   6. plat_protect() works on a lazy page (it commits first: VirtualProtect cannot protect an uncommitted
 *      page) -- the guestwatch texture-watch path would otherwise switch itself off.
 * Exit 0 = PASS. No game/firmware data: the image is 3 synthetic segments of a simple byte pattern.
 *
 * Build (from the workspace, llvm-mingw, static so the test is a single file):
 *   clang -O1 -g -Wall -Wextra -static -I runtime/platform runtime/tests/lazy_commit_test.c
 *         runtime/platform/platform_win32.c runtime/platform/policy.c runtime/platform/caps_win32.c
 *         -lwinmm -lwinpthread -o x/instr31/next2/lazy_commit_test.exe
 */
#include <windows.h>
#include <errno.h>
#include <fcntl.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "platform.h"
#include "caps.h"

static int checks, fails;
#define CHECK(cond, name) do { checks++; if (!(cond)) { printf("FAIL: %s\n", name); fails++; } } while (0)

static const size_t ARENA = 64u << 20;    /* a small stand-in for the 4 GiB guest arena */
static const size_t PAYLOAD = 4u << 20;   /* the large-read case: UCRT fread hands >= 4 KiB straight to ReadFile */
static const size_t OFF1 = 4u << 20;      /* where the fread case reads to (page aligned) */
static const size_t OFF2 = 8u << 20;      /* where the read(2) case reads to */
static const size_t PROBE_OFF = 32u << 20;/* a page neither case touches */

static int wa_state(unsigned char *p, size_t *bytes) {   /* the VirtualQuery state at p; *bytes = the region's size */
	MEMORY_BASIC_INFORMATION mi;
	if (!VirtualQuery(p, &mi, sizeof mi)) return -1;
	if (bytes) *bytes = mi.RegionSize;
	return (int)mi.State;
}
static int committed_bytes(unsigned char *p, size_t n) {   /* how much of [p, p+n) is MEM_COMMIT (walks the regions) */
	int sum = 0;
	for (size_t off = 0; off < n; ) {
		MEMORY_BASIC_INFORMATION mi;
		if (!VirtualQuery(p + off, &mi, sizeof mi)) break;
		size_t r = mi.RegionSize > n - off ? n - off : mi.RegionSize;
		if (mi.State == MEM_COMMIT) sum += (int)r;
		off += r;
	}
	return sum;
}
static unsigned char byte_at(size_t i) { return (unsigned char)((i * 131u + 7u) & 0xffu); }

/* a file of n bytes of the test pattern */
static int make_file(const char *path, size_t n) {
	FILE *f = fopen(path, "wb");
	if (!f) return 0;
	unsigned char *b = malloc(n);
	if (!b) { fclose(f); return 0; }
	for (size_t i = 0; i < n; i++) b[i] = byte_at(i);
	size_t w = fwrite(b, 1, n, f);
	free(b);
	return fclose(f) == 0 && w == n;
}

/* ---- the loader-shape test: a synthetic VRIM image (main.c load_image's format) ---------------------
 * "VRIM", u32 nsegments, then per segment: u32 addr, u32 len, u32 present (fread len bytes into G(addr)
 * when present). Three segments inside the arena; the last one is unaligned on purpose. */
#define NSEG 3
static const uint32_t seg_addr[NSEG] = {0x00100000u, 0x00200000u, 0x00300123u};
static const uint32_t seg_len[NSEG] = {0x00100000u, 0x00080000u, 0x00040007u};   /* 1 MiB, 512 KiB, ~256 KiB: all direct reads */
static const uint32_t seg_present[NSEG] = {1, 1, 1};

static int write_vrim(const char *path) {
	FILE *f = fopen(path, "wb");
	if (!f) return 0;
	int ok = fwrite("VRIM", 1, 4, f) == 4;
	uint32_t n = NSEG;
	ok = ok && fwrite(&n, 4, 1, f) == 1;
	for (uint32_t s = 0; s < n && ok; s++) {
		uint32_t h[3] = {seg_addr[s], seg_len[s], seg_present[s]};
		ok = fwrite(h, 4, 3, f) == 3;
		if (ok && seg_present[s]) {
			unsigned char *b = malloc(seg_len[s]);
			for (uint32_t i = 0; i < seg_len[s]; i++) b[i] = (unsigned char)(seg_addr[s] + i * 3u);
			ok = fwrite(b, 1, seg_len[s], f) == seg_len[s];
			free(b);
		}
	}
	return fclose(f) == 0 && ok;
}
static int verify_vrim(unsigned char *arena) {
	for (int s = 0; s < NSEG; s++) {
		if (!seg_present[s]) continue;
		for (uint32_t i = 0; i < seg_len[s]; i++)
			if (arena[seg_addr[s] + i] != (unsigned char)(seg_addr[s] + i * 3u)) return 0;
	}
	return 1;
}

/* main.c load_image's segment loop, with the D1 fix: commit the segment's range before the fread */
static int load_vrim(const char *path, unsigned char *arena, int commit_first) {
	FILE *f = fopen(path, "rb");
	if (!f) return -1;
	char magic[4]; uint32_t n;
	if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "VRIM", 4) || fread(&n, 4, 1, f) != 1) { fclose(f); return -1; }
	for (uint32_t s = 0; s < n; s++) {
		uint32_t h[3];
		if (fread(h, 4, 3, f) != 3) { fclose(f); return -2; }                       /* the loader's exit(1) branch */
		if (h[2]) {
			if (commit_first) plat_commit_range(arena + h[0], h[1]);                 /* the fix */
			if (fread(arena + h[0], 1, h[1], f) != h[1]) { fclose(f); return -2; }   /* "%s: truncated" */
		}
	}
	fclose(f);
	return 0;
}

int main(void) {
	setvbuf(stdout, 0, _IONBF, 0);
	SYSTEM_INFO si; GetSystemInfo(&si);
	const size_t ps = si.dwPageSize;
	char tmp[MAX_PATH], tmp2[MAX_PATH];
	GetTempPathA(sizeof tmp, tmp); snprintf(tmp + strlen(tmp), sizeof tmp - strlen(tmp), "lazy_commit_test.bin");
	snprintf(tmp2, sizeof tmp2, "%s.lazy_commit_test.vrim", tmp);
	/* the reserve mode must be requested before the first policy resolve and plat_reserve (both are read once) */
	_putenv_s("RECOMP_COMMIT", "reserve");
	/* the runtime installs its fault/crash handler in main() before reserving the arena; without it a CPU
	 * write into a lazy page crashes instead of committing -- install it here too (a NULL crash fn is fine) */
	plat_set_crash_handler(0);
	const RecompPolicy *pol = recomp_runtime_policy();
	CHECK(pol != 0 && pol->legacy == 0 && pol->guest_commit_whole == 0, "policy resolves RECOMP_COMMIT=reserve (guest_commit_whole=0)");

	unsigned char *arena = plat_reserve(ARENA);
	CHECK(arena != 0, "plat_reserve returns an arena");
	{	size_t r = 0; int st = wa_state(arena, &r);
		CHECK(st == MEM_RESERVE && r >= ARENA, "the arena is a lazy MEM_RESERVE reservation"); }

	/* 2. the D1 failure, both CRT entry points the runtime uses (a large read = the kernel copy path) */
	CHECK(make_file(tmp, PAYLOAD), "synthetic payload file written");
	{	FILE *f = fopen(tmp, "rb");
		SetLastError(0);
		size_t n = f ? fread(arena + OFF1, 1, PAYLOAD, f) : 0;
		DWORD gle = GetLastError();
		if (f) fclose(f);
		CHECK(n != PAYLOAD, "D1: the large fread into an uncommitted lazy page is short (the reported defect)");
		CHECK(gle == 998 /* ERROR_NOACCESS */, "D1: ... and fails with ERROR_NOACCESS, not a user-mode fault");
		printf("  d1 fread: returned %zu of %zu bytes, GetLastError=%lu\n", n, PAYLOAD, (unsigned long)gle);
	}
	{	int fd = _open(tmp, _O_RDONLY | _O_BINARY);
		SetLastError(0);
		int n = fd >= 0 ? (int)_read(fd, arena + OFF2, (unsigned)PAYLOAD) : -1;
		DWORD gle = GetLastError();
		if (fd >= 0) _close(fd);
		CHECK(n < (int)PAYLOAD, "D1: read(2) into an uncommitted lazy page is short too");
		CHECK(gle == 998, "D1: ... with ERROR_NOACCESS (the kernel copy cannot fault the page in)");
	}

	/* 3. commit exactly each range the read needs: both reads succeed byte for byte */
	CHECK(plat_commit_range(arena + OFF1, PAYLOAD) == 1, "plat_commit_range commits the fread's range");
	{	FILE *f = fopen(tmp, "rb");
		size_t n = f ? fread(arena + OFF1, 1, PAYLOAD, f) : 0;
		if (f) fclose(f);
		int match = n == PAYLOAD;
		for (size_t i = 0; i < PAYLOAD && match; i++) if (arena[OFF1 + i] != byte_at(i)) match = 0;
		CHECK(match, "after plat_commit_range: fread is complete and byte-identical");
	}
	CHECK(plat_commit_range(arena + OFF2, PAYLOAD) == 1, "plat_commit_range commits the read(2)'s range");
	{	int fd = _open(tmp, _O_RDONLY | _O_BINARY);
		int n = fd >= 0 ? (int)_read(fd, arena + OFF2, (unsigned)PAYLOAD) : -1;
		if (fd >= 0) _close(fd);
		int match = n == (int)PAYLOAD;
		for (size_t i = 0; i < PAYLOAD && match; i++) if (arena[OFF2 + i] != byte_at(i)) match = 0;
		CHECK(match, "after plat_commit_range: read(2) is complete and byte-identical");
	}
	CHECK(plat_commit_range(arena + OFF1, PAYLOAD) == 1, "plat_commit_range is idempotent (already committed)");

	/* 4. the saving: the committed pages are the read ranges only, the rest of the arena stays lazy */
	{	int committed = committed_bytes(arena, ARENA);
		int expected = (int)(2 * PAYLOAD);
		CHECK(committed >= expected && committed <= expected + (int)(16 * ps), "only the read ranges are committed (untouched guest data stays lazy)");
		printf("  lazy arena: %d of %zu bytes committed (%.1f%%)\n", committed, ARENA, 100.0 * committed / ARENA);
		CHECK(wa_state(arena + PROBE_OFF, 0) == MEM_RESERVE, "a page neither read touched is still MEM_RESERVE");
	}

	/* 5. the loader shape: a synthetic VRIM image loads through the fix and without it says "truncated" */
	CHECK(write_vrim(tmp2), "synthetic VRIM image written (3 segments, one unaligned)");
	{	unsigned char *a2 = plat_reserve(ARENA);
		int payload = (int)(seg_len[0] + seg_len[1] + seg_len[2]);
		CHECK(a2 != 0, "a second lazy arena for the loader test");
		int rc = load_vrim(tmp2, a2, 0);
		CHECK(rc == -2, "without the commit the loader's large read is short (the D1 'game.img: truncated' path)");
		printf("  vrim: 3 segments, %d payload bytes, committed=%d before the fix's load\n", payload, committed_bytes(a2, ARENA));
		rc = load_vrim(tmp2, a2, 1);
		CHECK(rc == 0, "with plat_commit_range the loader completes");
		CHECK(verify_vrim(a2), "every segment's bytes are where the image says (an unaligned segment too)");
		{	int committed = committed_bytes(a2, ARENA);
			CHECK(committed >= payload && committed <= payload + 64 * (int)ps, "the loader commits the segments' pages, not the arena");
			printf("  vrim: 3 segments, %d payload bytes -> %d bytes committed\n", payload, committed); }
		CHECK(wa_state(a2 + PROBE_OFF, 0) == MEM_RESERVE, "the rest of the loader's arena is still lazy");
	}

	/* 6. plat_protect on a lazy page: VirtualProtect cannot protect an uncommitted page; it commits first */
	{	unsigned char *p = arena + PROBE_OFF;
		CHECK(wa_state(p, 0) == MEM_RESERVE, "protection test starts on a lazy page");
		CHECK(plat_protect(p, ps, 0) == 0, "plat_protect read-only succeeds on a lazy page (it commits first)");
		CHECK(wa_state(p, 0) == MEM_COMMIT, "... and the page is now committed");
		CHECK(plat_protect(p, ps, 1) == 0, "restoring read-write succeeds");
	}

	remove(tmp); remove(tmp2);
	printf("lazy_commit_test: %s %d/%d checks\n", fails ? "FAIL" : "PASS", checks - fails, checks);
	return fails ? 1 : 0;
}
