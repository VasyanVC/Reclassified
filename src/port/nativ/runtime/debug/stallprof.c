/*
 * RECOMP_STALL_PROF=ms (vitarecomp run: 150): when no frame has been presented for that long, every thread's call
 * stack is sampled every 2 ms until the next present, and the stall's most common stacks are logged by thread --
 * recompiled guest functions by their fn_XXXXXXXX names, host code by its own -- so a stutter with nothing to show
 * in the hitch log (the renderer idle, no file reads: Killzone's 300-440 ms stalls at a new effect or UI, 2026-10-17)
 * says what the game was doing instead of being guessed at. macOS via Mach thread states and frame-pointer walks,
 * Windows x64 via a suspended thread's context and its unwind data; elsewhere a no-op. Threads are suspended only
 * while their registers and frame chain are copied into a static buffer; names are looked up after the stall, with
 * every thread running (dladdr and GetModuleHandleEx may lock). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

void stallprof_present(void);

#if defined(__APPLE__) && defined(__aarch64__)
#include <dlfcn.h>
#include <mach/mach.h>
#include <mach/mach_vm.h>

#define DEPTH 14
#define MAXS 8192
typedef struct { thread_t th; uint64_t pc[DEPTH]; int n; } Sample;
static Sample samples[MAXS];
static int nsamples;
static volatile uint64_t last_present_us;
static int threshold_ms;
static pthread_t monitor;

static uint64_t now_us(void) { struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return (uint64_t)ts.tv_sec * 1000000u + (uint64_t)ts.tv_nsec / 1000u; }
static int read_words(uint64_t addr, uint64_t out[2]) {
	mach_vm_size_t got = 0;
	return mach_vm_read_overwrite(mach_task_self(), addr, 16, (mach_vm_address_t)out, &got) == KERN_SUCCESS && got == 16;
}
static void sample_all(thread_t self) {
	thread_act_array_t th; mach_msg_type_number_t n;
	if (task_threads(mach_task_self(), &th, &n) != KERN_SUCCESS) return;
	for (mach_msg_type_number_t i = 0; i < n; i++) {
		if (th[i] == self || nsamples >= MAXS) { mach_port_deallocate(mach_task_self(), th[i]); continue; }
		if (thread_suspend(th[i]) == KERN_SUCCESS) {
			arm_thread_state64_t st; mach_msg_type_number_t cnt = ARM_THREAD_STATE64_COUNT;
			if (thread_get_state(th[i], ARM_THREAD_STATE64, (thread_state_t)&st, &cnt) == KERN_SUCCESS) {
				Sample *s = &samples[nsamples++]; s->th = th[i]; s->n = 0;
				s->pc[s->n++] = arm_thread_state64_get_pc(st);
				s->pc[s->n++] = arm_thread_state64_get_lr(st);
				uint64_t fp = arm_thread_state64_get_fp(st), w[2];
				while (s->n < DEPTH && fp && !(fp & 7) && read_words(fp, w)) {   /* {saved fp, return address} */
					if (w[1]) s->pc[s->n++] = w[1] & 0x0000ffffffffffffull;   /* (pointer-authentication bits off) */
					if (w[0] <= fp) break;
					fp = w[0];
				}
			}
			thread_resume(th[i]);
		}
		/* (the port is kept: the report names the thread through it, then lets it go) */
	}
	vm_deallocate(mach_task_self(), (vm_address_t)th, n * sizeof(thread_t));
}
/* an address's symbol, remembered: a stall's thousands of samples repeat a few hundred addresses, and each dladdr walks
 * the image's symbol table -- in Low Power Mode the naming took 80% of a core through Uncharted's longer stalls
 * (2026-11-01). Only this thread calls it; the names are the images' own strings, there for the process's life. */
static const char *sym(uint64_t pc) {
	enum { NC = 16384 }; static struct { uint64_t pc; const char *name; } cache[NC];
	static char buf[64]; Dl_info di;
	uint32_t h = (uint32_t)((pc >> 1) * 2654435761u) & (NC - 1);
	for (int k = 0; k < 32; k++, h = (h + 1) & (NC - 1)) {
		if (cache[h].pc == pc) { if (cache[h].name) return cache[h].name; break; }
		if (!cache[h].pc) { cache[h].pc = pc; cache[h].name = dladdr((void *)pc, &di) && di.dli_sname ? di.dli_sname : 0; if (cache[h].name) return cache[h].name; break; }
		if (k == 31 && dladdr((void *)pc, &di) && di.dli_sname) return di.dli_sname;   /* (a full run of the table: looked up, not kept) */
	}
	snprintf(buf, sizeof buf, "%#llx", (unsigned long long)pc); return buf;
}
typedef struct { char key[512]; int count; } Stack;
static void report(uint64_t stall_us) {
	static Stack st[256]; int nst = 0;
	for (int i = 0; i < nsamples; i++) {
		Sample *s = &samples[i]; char name[64] = "?", key[512];
		pthread_t pt = pthread_from_mach_thread_np(s->th);
		if (pt) pthread_getname_np(pt, name, sizeof name);
		int k = snprintf(key, sizeof key, "[%s]", name[0] ? name : "?");
		char prev[64] = "";
		for (int f = 0; f < s->n && k < (int)sizeof key - 40; f++) {
			const char *nm = sym(s->pc[f]);
			if (!strcmp(prev, nm)) continue;   /* (pc and lr in one function) */
			k += snprintf(key + k, sizeof key - (size_t)k, " < %s", nm);
			snprintf(prev, sizeof prev, "%s", nm);
		}
		int j; for (j = 0; j < nst && strcmp(st[j].key, key); j++);
		if (j == nst) { if (nst == 256) continue; snprintf(st[nst].key, sizeof st[nst].key, "%s", key); st[nst++].count = 0; }
		st[j].count++;
	}
	for (int a = 1; a < nst; a++) for (int b = a; b > 0 && st[b].count > st[b - 1].count; b--) { Stack t = st[b]; st[b] = st[b - 1]; st[b - 1] = t; }
	fprintf(stderr, "    stall: %.0f ms without a present, %d thread samples; most common stacks (count, [thread] innermost < callers):\n", stall_us / 1e3, nsamples);
	/* running first (what took the time), then blocked in the kernel (who waits on whom): a stack whose innermost
	 * frame is a kernel wait -- condition variable, semaphore, sleep, Mach message, an idle work-queue thread */
	static const char *const waits[] = {"__psynch_", "__workq_kernreturn", "mach_msg", "__semwait", "__ulock_wait", "__select", "kevent", "__wait4"};
	for (int pass = 0; pass < 2; pass++) {
		int shown = 0;
		for (int i = 0; i < nst && shown < 10; i++) {
			const char *in = strstr(st[i].key, " < "); in = in ? in + 3 : st[i].key;
			int waiting = 0; for (size_t w = 0; w < sizeof waits / sizeof *waits; w++) if (!strncmp(in, waits[w], strlen(waits[w]))) waiting = 1;
			if (waiting != pass || (pass && strstr(st[i].key, "start_wqthread"))) continue;
			fprintf(stderr, "    stall:   %s %4d %s\n", pass ? "waiting" : "running", st[i].count, st[i].key); shown++;
		}
	}
	/* per thread: how much of the stall it ran and where (its innermost recompiled functions), how much it waited and in
	 * what (the host handler of the import it called, and the guest function that called it) -- the stack lists above
	 * split one busy thread across hundreds of one-sample stacks */
	{	typedef struct { thread_t th; char name[48]; int n, run; char rk[6][96]; int rc[6], nr; char wk[4][96]; int wc[4], nw; } Th;
		static Th ths[96]; int nth = 0;
		for (int i = 0; i < nsamples; i++) {
			Sample *sm = &samples[i]; Th *t = 0;
			for (int k = 0; k < nth; k++) if (ths[k].th == sm->th) t = &ths[k];
			if (!t) { if (nth == 96) continue; t = &ths[nth++]; memset(t, 0, sizeof *t); t->th = sm->th;
				pthread_t pt = pthread_from_mach_thread_np(sm->th); if (pt) pthread_getname_np(pt, t->name, sizeof t->name); if (!t->name[0]) snprintf(t->name, sizeof t->name, "?"); }
			t->n++;
			const char *in = sm->n ? sym(sm->pc[0]) : "?"; int waiting = 0;
			for (size_t w = 0; w < sizeof waits / sizeof *waits; w++) if (!strncmp(in, waits[w], strlen(waits[w]))) waiting = 1;
			char key[96] = "";
			if (!waiting) {   /* the innermost recompiled function on the stack */
				for (int f = 0; f < sm->n && !key[0]; f++) { const char *nm = sym(sm->pc[f]); if (!strncmp(nm, "fn_", 3)) snprintf(key, sizeof key, "%s", nm); }
				if (!key[0]) snprintf(key, sizeof key, "%s", in);
				t->run++;
				int k; for (k = 0; k < t->nr && strcmp(t->rk[k], key); k++);
				if (k == t->nr && t->nr < 6) { snprintf(t->rk[t->nr], sizeof t->rk[0], "%s", key); t->rc[t->nr++] = 0; }
				if (k < 6) t->rc[k]++;
			} else {   /* the import it waits in: the frame below recomp_call_external, and its guest caller */
				const char *h = 0, *g = 0;
				for (int f = 0; f + 1 < sm->n; f++) { const char *nm = sym(sm->pc[f + 1]); if (!strcmp(nm, "recomp_call_external")) { static char hb[64]; snprintf(hb, sizeof hb, "%s", sym(sm->pc[f])); h = hb; if (f + 2 < sm->n) g = sym(sm->pc[f + 2]); break; } }
				if (!h) continue;   /* a host thread's own idle wait: not reported */
				snprintf(key, sizeof key, "%s from %s", h, g ? g : "?");
				int k; for (k = 0; k < t->nw && strcmp(t->wk[k], key); k++);
				if (k == t->nw && t->nw < 4) { snprintf(t->wk[t->nw], sizeof t->wk[0], "%s", key); t->wc[t->nw++] = 0; }
				if (k < 4) t->wc[k]++;
			}
		}
		for (int k = 0; k < nth; k++) {
			Th *t = &ths[k]; int wsum = 0; for (int j = 0; j < t->nw; j++) wsum += t->wc[j];
			if (!t->n || (t->run * 10 < t->n && !wsum) || (t->run * 5 < t->n && wsum * 5 < t->n)) continue;   /* busy 10%+, or 20%+ waiting in a guest import */
			char line[1024]; int o = snprintf(line, sizeof line, "    stall:   thread [%s] running %d%%", t->name, 100 * t->run / t->n);
			for (int a2 = 1; a2 < t->nr; a2++) for (int b2 = a2; b2 > 0 && t->rc[b2] > t->rc[b2 - 1]; b2--) { int c2 = t->rc[b2]; t->rc[b2] = t->rc[b2 - 1]; t->rc[b2 - 1] = c2; char tmp[96]; memcpy(tmp, t->rk[b2], 96); memcpy(t->rk[b2], t->rk[b2 - 1], 96); memcpy(t->rk[b2 - 1], tmp, 96); }
			for (int j = 0; j < t->nr && j < 4 && o < (int)sizeof line - 100; j++) o += snprintf(line + o, sizeof line - (size_t)o, "%s %s %d%%", j ? "," : " (in", t->rk[j], 100 * t->rc[j] / t->n);
			if (t->nr) o += snprintf(line + o, sizeof line - (size_t)o, ")");
			for (int j = 0; j < t->nw && o < (int)sizeof line - 100; j++) o += snprintf(line + o, sizeof line - (size_t)o, "%s %s %d%%", j ? "," : "; waiting in", t->wk[j], 100 * t->wc[j] / t->n);
			fprintf(stderr, "%s\n", line);
		}
	}
	for (int i = 0; i < nsamples; i++) mach_port_deallocate(mach_task_self(), samples[i].th);
}
extern void (*hook_stall_long)(uint64_t stall_us);   /* hooks.c: a game's own diagnostics for a long stall (Killzone's job trace) */
static void *monitor_main(void *arg) {
	(void)arg;
	pthread_setname_np("stallprof");
	thread_t self = mach_thread_self();
	for (;;) {
		usleep(2000);
		uint64_t lp = last_present_us, t = now_us();
		if (!lp || t - lp < (uint64_t)threshold_ms * 1000u) continue;
		uint64_t start = lp;
		/* a report at the stall's end -- and every 3 s while it lasts, so a hang (no present ever again) is reported too */
		while (last_present_us == start) {
			nsamples = 0;
			uint64_t from = now_us();
			while (last_present_us == start && nsamples < MAXS - 64 && now_us() - from < 3000000u) { sample_all(self); usleep(2000); }
			uint64_t end = last_present_us != start ? last_present_us : now_us();
			report(end - start);
			if (hook_stall_long) hook_stall_long(end - start);
		}
	}
	return 0;
}
void stallprof_present(void) {
	static int init = 0;
	if (!init) {
		init = 1; const char *e = getenv("RECOMP_STALL_PROF"); threshold_ms = e && *e ? atoi(e) : 0;
		if (threshold_ms > 0) { pthread_create(&monitor, 0, monitor_main, 0); pthread_detach(monitor); fprintf(stderr, "    stall profiler: stacks of every thread through any stall over %d ms\n", threshold_ms); }
	}
	if (threshold_ms > 0) last_present_us = now_us();
}
#elif defined(_WIN64)
#include <windows.h>
#include <tlhelp32.h>

/* the same sampler, Windows x64. CaptureStackBackTrace captures the *calling* thread's stack only, and every thread
 * worth sampling here is somebody else's: instead each thread's context is copied while it is suspended, and the
 * walk follows the x64 ABI's unwind data (.pdata, in our own image alone -- RtlLookupFunctionEntry can take a lock a
 * suspended thread may hold, so the lookup is a direct binary search over the in-memory .pdata and RtlVirtualUnwind
 * with no handler, which takes none). A frame with no unwind info -- a leaf, or code of another module -- unwinds by
 * the ABI's leaf convention, the return address at [rsp], at most once before the walk stops: that first guess is
 * the known-lossy leaf, and a thread stopped inside another module loses the frames above it. The names come from
 * our exe's own COFF symbol table, read from the exe file once at the profiler's start (the build carries no .pdb,
 * but the linker keeps the table: every fn_XXXXXXXX and the runtime's symbols are in it, with their rvas) -- the
 * dladdr equivalent; a pc outside our image is named module+offset at the report (GetModuleHandleEx can lock, so
 * like dladdr on the macOS it stays out of the suspended window). The suspend discipline is the macOS one: the only
 * calls between SuspendThread and ResumeThread are GetThreadContext and the walk -- reads and pure code, with no
 * early return between them -- so the suspended thread is resumed whatever the walk saw; a thread that exits before
 * its suspend (SuspendThread returning -1) is skipped. */
#define DEPTH 14
#define MAXS 8192
typedef struct { DWORD tid; uint64_t pc[DEPTH]; int n; } Sample;
static Sample samples[MAXS];
static int nsamples;
static volatile uint64_t last_present_us;
static int threshold_ms;
static pthread_t monitor;

static uint64_t now_us(void) { struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return (uint64_t)ts.tv_sec * 1000000u + (uint64_t)ts.tv_nsec / 1000u; }

static uint8_t *image; static uint64_t image_bytes;   /* our own image: the walk reads its .pdata while a thread is suspended */
static RUNTIME_FUNCTION *pdata; static uint32_t npdata;
typedef struct { uint32_t rva; const char *name; } FnSym;
static FnSym *fnsyms; static int nfnsyms;   /* the COFF index, by rva */
static char *strs, *pool;   /* the names live here (and in fnsyms' string table), there for the process's life */

/* a read of the suspended thread's stack that can fault nobody: VirtualQuery first (mach_vm_read_overwrite's job on
 * the macOS), then the load */
static int read_u64(uint64_t addr, uint64_t *out) {
	MEMORY_BASIC_INFORMATION mb;
	if (!addr || !VirtualQuery((LPCVOID)(uintptr_t)addr, &mb, sizeof mb) || mb.State != MEM_COMMIT || mb.Protect == PAGE_NOACCESS || (mb.Protect & PAGE_GUARD)) return 0;
	if ((uint8_t *)(uintptr_t)addr + 8 > (uint8_t *)mb.BaseAddress + mb.RegionSize) return 0;
	*out = *(uint64_t *)(uintptr_t)addr;
	return 1;
}
static RUNTIME_FUNCTION *pdata_find(uint32_t rva) {
	uint32_t lo = 0, hi = npdata;
	while (lo < hi) { uint32_t m = (lo + hi) / 2; if (pdata[m].BeginAddress <= rva) lo = m + 1; else hi = m; }
	if (!lo) return 0;
	return rva < pdata[lo - 1].EndAddress ? &pdata[lo - 1] : 0;
}
static void walk(CONTEXT *c, uint64_t *pc, int *n) {
	int canon = 0;
	for (;;) {
		pc[(*n)++] = c->Rip;
		if (*n >= DEPTH || !c->Rip) break;
		uint64_t rel = c->Rip - (uint64_t)image;
		RUNTIME_FUNCTION *f = rel < image_bytes ? pdata_find((uint32_t)rel) : 0;
		if (f) {
			PVOID h; DWORD64 est;
			RtlVirtualUnwind(UNW_FLAG_NHANDLER, (DWORD64)(uintptr_t)image, c->Rip, f, c, &h, &est, 0);
			if (!c->Rip || c->Rip == pc[*n - 1]) break;   /* (no progress: the walk stops, it never loops) */
			canon = 0;
		} else {
			uint64_t ret;
			if (canon || !read_u64(c->Rsp, &ret) || !ret) break;
			c->Rip = ret; c->Rsp += 8;
			canon = 1;
		}
	}
}
static int rva_order(const void *a, const void *b) {   /* by rva, ties by name, so the same pc always names the same symbol */
	uint32_t x = ((const FnSym *)a)->rva, w = ((const FnSym *)b)->rva;
	return x != w ? (x < w ? -1 : 1) : strcmp(((const FnSym *)a)->name, ((const FnSym *)b)->name);
}
/* the profiler's own image pieces and the name index, once at its start; a failure leaves both empty and the
 * sampler degrades honestly (two frames, module+offset names) rather than no sampler at all */
static void symtab_init(void) {
	image = (uint8_t *)GetModuleHandleA(NULL);
	IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)image;
	if (!image || dos->e_magic != IMAGE_DOS_SIGNATURE) return;
	IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(image + dos->e_lfanew);
	if (nt->Signature != IMAGE_NT_SIGNATURE) return;
	image_bytes = nt->OptionalHeader.SizeOfImage;
	IMAGE_SECTION_HEADER *sec = IMAGE_FIRST_SECTION(nt);
	for (int i = 0; i < nt->FileHeader.NumberOfSections; i++)
		if (!memcmp(sec[i].Name, ".pdata", 6)) { pdata = (RUNTIME_FUNCTION *)(image + sec[i].VirtualAddress); npdata = sec[i].Misc.VirtualSize / sizeof *pdata; }
	char path[MAX_PATH];
	if (!GetModuleFileNameA(NULL, path, sizeof path)) return;
	FILE *f = fopen(path, "rb");
	if (!f) return;
	uint8_t hdr[1024];
	if (fread(hdr, 1, sizeof hdr, f) != sizeof hdr || memcmp(hdr + dos->e_lfanew, "PE\0\0", 4)) { fclose(f); return; }
	uint16_t nsections; uint32_t psym, nsym;   /* IMAGE_FILE_HEADER: NumberOfSections at 2, the table at 8, its count at 12 */
	memcpy(&nsections, hdr + dos->e_lfanew + 4 + 2, 2);
	memcpy(&psym, hdr + dos->e_lfanew + 4 + 8, 4);
	memcpy(&nsym, hdr + dos->e_lfanew + 4 + 12, 4);
	if (fseek(f, (long)psym, SEEK_SET)) { fclose(f); return; }
	IMAGE_SYMBOL *syms = malloc(nsym * sizeof *syms);
	uint32_t strsz = 0;
	if (!syms || fread(syms, sizeof *syms, nsym, f) != nsym || fread(&strsz, 4, 1, f) != 1 || strsz < 4) { free(syms); fclose(f); return; }
	strsz -= 4;
	strs = malloc(strsz);
	pool = malloc(nsym * 9);   /* the inline 8-byte names, NUL-ended */
	fnsyms = calloc(nsym, sizeof *fnsyms);
	if (!strs || !pool || !fnsyms || fread(strs, 1, strsz, f) != strsz) { free(syms); free(strs); free(pool); free(fnsyms); strs = pool = 0; fnsyms = 0; fclose(f); return; }
	fclose(f);
	int n = 0, p = 0;
	for (uint32_t i = 0; i < nsym; i += 1 + syms[i].NumberOfAuxSymbols) {
		IMAGE_SYMBOL *y = &syms[i];
		if ((y->StorageClass != IMAGE_SYM_CLASS_EXTERNAL && y->StorageClass != IMAGE_SYM_CLASS_STATIC) || y->SectionNumber <= 0 || y->SectionNumber > (short)nsections || !y->Value) continue;
		const char *nm;
		uint32_t lead, off;   /* the packed 18-byte records: the 4-byte reads go through memcpy */
		memcpy(&lead, y->N.ShortName, 4);
		if (!lead) {   /* the long form: an offset into the string table */
			memcpy(&off, y->N.ShortName + 4, 4);
			off -= 4;
			if (off >= strsz) continue;
			nm = strs + off;
		} else { memcpy(pool + p, y->N.ShortName, 8); pool[p + 8] = 0; nm = pool + p; p += 9; }
		fnsyms[n].rva = sec[y->SectionNumber - 1].VirtualAddress + y->Value; fnsyms[n++].name = nm;   /* (COFF Value is section-relative, not an rva: as an rva it named the right function for 1% of the fn_ symbols, the section-relative sum for 39%) */
	}
	nfnsyms = n;
	qsort(fnsyms, nfnsyms, sizeof *fnsyms, rva_order);   /* every function's entry is in the table, so the greatest entry at or before a pc is its function */
	free(syms);   /* (strs and pool stay: the names live in them) */
}
static void sample_all(void) {
	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
	if (snap == INVALID_HANDLE_VALUE) return;
	THREADENTRY32 e; e.dwSize = sizeof e;
	for (BOOL ok = Thread32First(snap, &e); ok; ok = Thread32Next(snap, &e)) {
		if (e.th32OwnerProcessID != GetCurrentProcessId() || e.th32ThreadID == GetCurrentThreadId() || nsamples >= MAXS) continue;   /* (the sampler itself is the one thread never sampled) */
		HANDLE t = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_LIMITED_INFORMATION, FALSE, e.th32ThreadID);   /* QUERY_LIMITED: GetProcessIdOfThread below needs it - without it every thread was skipped (the 0-samples stalls, 2026-12-09) */
		if (!t || GetProcessIdOfThread(t) != GetCurrentProcessId()) { if (t) CloseHandle(t); continue; }   /* (exited since the snapshot -- or its TID was recycled to another process: the snapshot's owner check is stale by now) */
		if (SuspendThread(t) == (DWORD)-1) { CloseHandle(t); continue; }
		CONTEXT c; memset(&c, 0, sizeof c); c.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
		if (GetThreadContext(t, &c)) {   /* (registers and frames copied while suspended, the macOS discipline) */
			Sample *s = &samples[nsamples++];
			s->tid = e.th32ThreadID; s->n = 0;
			walk(&c, s->pc, &s->n);
		}
		ResumeThread(t);
		CloseHandle(t);
	}
	CloseHandle(snap);
}
/* the same job as the macOS sym (no cache: dladdr walked the image's whole symbol table, this is a 17-probe search);
 * one buffer, as there -- the report formats the name into its key before the next call */
static const char *sym(uint64_t pc) {
	static char buf[64];
	uint64_t off = pc - (uint64_t)image;
	if (off < image_bytes && nfnsyms) {
		int lo = 0, hi = nfnsyms;
		while (lo < hi) { int m = (lo + hi) / 2; if (fnsyms[m].rva <= off) lo = m + 1; else hi = m; }
		if (lo > 0) return fnsyms[lo - 1].name;
	}
	HMODULE m = 0;
	if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)(uintptr_t)pc, &m) && m) {
		char path[MAX_PATH]; GetModuleFileNameA(m, path, sizeof path);
		char *b = strrchr(path, '\\'); if (!b) b = path; else b++;
		char *dot = strrchr(b, '.'); if (dot) *dot = 0;   /* (kernel32.dll+0x... would never match a "kernel32+" wait prefix) */
		for (char *c = b; *c; c++) if (*c >= 'A' && *c <= 'Z') *c += 32;   /* (the disk's mixed case -- KernelBase -- would miss the lowercase prefixes too) */
		snprintf(buf, sizeof buf, "%s+%#llx", b, (unsigned long long)(pc - (uint64_t)(uintptr_t)m));
	} else snprintf(buf, sizeof buf, "%#llx", (unsigned long long)pc);
	return buf;
}
static void thread_name(DWORD tid, char *buf, size_t n) {
	buf[0] = 0;
	HANDLE t = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid);
	if (t) {
		WCHAR *w = 0;
		if (GetThreadDescription(t, &w) && w) { if (!WideCharToMultiByte(CP_UTF8, 0, w, -1, buf, (int)n, 0, 0)) buf[0] = 0; LocalFree(w); }
		CloseHandle(t);
	}
	if (!buf[0]) snprintf(buf, n, "?");   /* (a thread with no name, as the macOS reports one) */
}
typedef struct { char key[512]; int count; } Stack;
static void report(uint64_t stall_us) {
	static Stack st[256]; int nst = 0;
	for (int i = 0; i < nsamples; i++) {
		Sample *s = &samples[i]; char name[64], key[512];
		thread_name(s->tid, name, sizeof name);
		int k = snprintf(key, sizeof key, "[%s]", name);
		char prev[64] = "";
		for (int f = 0; f < s->n && k < (int)sizeof key - 40; f++) {
			const char *nm = sym(s->pc[f]);
			if (!strcmp(prev, nm)) continue;   /* (pc and lr in one function) */
			k += snprintf(key + k, sizeof key - (size_t)k, " < %s", nm);
			snprintf(prev, sizeof prev, "%s", nm);
		}
		int j; for (j = 0; j < nst && strcmp(st[j].key, key); j++);
		if (j == nst) { if (nst == 256) continue; snprintf(st[nst].key, sizeof st[nst].key, "%s", key); st[nst++].count = 0; }
		st[j].count++;
	}
	for (int a = 1; a < nst; a++) for (int b = a; b > 0 && st[b].count > st[b - 1].count; b--) { Stack t = st[b]; st[b] = st[b - 1]; st[b - 1] = t; }
	fprintf(stderr, "    stall: %.0f ms without a present, %d thread samples; most common stacks (count, [thread] innermost < callers):\n", stall_us / 1e3, nsamples);
	/* running first (what took the time), then blocked in the kernel (who waits on whom): a stack whose innermost
	 * frame is a wait -- a Windows object wait or a message pump (kernelbase -- where Win11's Sleep and the object
	 * waits live -- kernel32, ntdll, user32, win32u: no work of ours lives in the system modules), SDL3's own cond
	 * and audio waits, a winpthreads condition variable, mutex, semaphore or nanosleep */
	static const char *const waits[] = {"kernelbase+", "kernel32+", "ntdll+", "user32+", "win32u+", "sdl3+", "pthread_cond_", "pthread_mutex_", "sem_wait", "sem_timedwait", "nanosleep"};
	for (int pass = 0; pass < 2; pass++) {
		int shown = 0;
		for (int i = 0; i < nst && shown < 10; i++) {
			const char *in = strstr(st[i].key, " < "); in = in ? in + 3 : st[i].key;
			int waiting = 0; for (size_t w = 0; w < sizeof waits / sizeof *waits; w++) if (!strncmp(in, waits[w], strlen(waits[w]))) waiting = 1;
			if (waiting != pass) continue;
			fprintf(stderr, "    stall:   %s %4d %s\n", pass ? "waiting" : "running", st[i].count, st[i].key); shown++;
		}
	}
	/* per thread: how much of the stall it ran and where (its innermost recompiled functions), how much it waited and in
	 * what (the host handler of the import it called, and the guest function that called it) -- the stack lists above
	 * split one busy thread across hundreds of one-sample stacks */
	{	typedef struct { DWORD tid; char name[48]; int n, run; char rk[6][96]; int rc[6], nr; char wk[4][96]; int wc[4], nw; } Th;
		static Th ths[96]; int nth = 0;
		for (int i = 0; i < nsamples; i++) {
			Sample *sm = &samples[i]; Th *t = 0;
			for (int k = 0; k < nth; k++) if (ths[k].tid == sm->tid) t = &ths[k];
			if (!t) { if (nth == 96) continue; t = &ths[nth++]; memset(t, 0, sizeof *t); t->tid = sm->tid; thread_name(sm->tid, t->name, sizeof t->name); }
			t->n++;
			const char *in = sm->n ? sym(sm->pc[0]) : "?"; int waiting = 0;
			for (size_t w = 0; w < sizeof waits / sizeof *waits; w++) if (!strncmp(in, waits[w], strlen(waits[w]))) waiting = 1;
			char key[96] = "";
			if (!waiting) {   /* the innermost recompiled function on the stack */
				for (int f = 0; f < sm->n && !key[0]; f++) { const char *nm = sym(sm->pc[f]); if (!strncmp(nm, "fn_", 3)) snprintf(key, sizeof key, "%s", nm); }
				if (!key[0]) snprintf(key, sizeof key, "%s", in);
				t->run++;
				int k; for (k = 0; k < t->nr && strcmp(t->rk[k], key); k++);
				if (k == t->nr && t->nr < 6) { snprintf(t->rk[t->nr], sizeof t->rk[0], "%s", key); t->rc[t->nr++] = 0; }
				if (k < 6) t->rc[k]++;
			} else {   /* the import it waits in: the frame below recomp_call_external, and its guest caller */
				const char *h = 0, *g = 0;
				for (int f = 0; f + 1 < sm->n; f++) { const char *nm = sym(sm->pc[f + 1]); if (!strcmp(nm, "recomp_call_external")) { static char hb[64]; snprintf(hb, sizeof hb, "%s", sym(sm->pc[f])); h = hb; if (f + 2 < sm->n) g = sym(sm->pc[f + 2]); break; } }
				if (!h) continue;   /* a host thread's own idle wait: not reported */
				snprintf(key, sizeof key, "%s from %s", h, g ? g : "?");
				int k; for (k = 0; k < t->nw && strcmp(t->wk[k], key); k++);
				if (k == t->nw && t->nw < 4) { snprintf(t->wk[t->nw], sizeof t->wk[0], "%s", key); t->wc[t->nw++] = 0; }
				if (k < 4) t->wc[k]++;
			}
		}
		for (int k = 0; k < nth; k++) {
			Th *t = &ths[k]; int wsum = 0; for (int j = 0; j < t->nw; j++) wsum += t->wc[j];
			if (!t->n || (t->run * 10 < t->n && !wsum) || (t->run * 5 < t->n && wsum * 5 < t->n)) continue;   /* busy 10%+, or 20%+ waiting in a guest import */
			char line[1024]; int o = snprintf(line, sizeof line, "    stall:   thread [%s] running %d%%", t->name, 100 * t->run / t->n);
			for (int a2 = 1; a2 < t->nr; a2++) for (int b2 = a2; b2 > 0 && t->rc[b2] > t->rc[b2 - 1]; b2++) { int c2 = t->rc[b2]; t->rc[b2] = t->rc[b2 - 1]; t->rc[b2 - 1] = c2; char tmp[96]; memcpy(tmp, t->rk[b2], 96); memcpy(t->rk[b2], t->rk[b2 - 1], 96); memcpy(t->rk[b2 - 1], tmp, 96); }
			for (int j = 0; j < t->nr && j < 4 && o < (int)sizeof line - 100; j++) o += snprintf(line + o, sizeof line - (size_t)o, "%s %s %d%%", j ? "," : " (in", t->rk[j], 100 * t->rc[j] / t->n);
			if (t->nr) o += snprintf(line + o, sizeof line - (size_t)o, ")");
			for (int j = 0; j < t->nw && o < (int)sizeof line - 100; j++) o += snprintf(line + o, sizeof line - (size_t)o, "%s %s %d%%", j ? "," : "; waiting in", t->wk[j], 100 * t->wc[j] / t->n);
			fprintf(stderr, "%s\n", line);
		}
	}
}
extern void (*hook_stall_long)(uint64_t stall_us);   /* hooks.c: a game's own diagnostics for a long stall (Killzone's job trace) */
static void *monitor_main(void *arg) {
	(void)arg;
	pthread_setname_np(pthread_self(), "stallprof");   /* (winpthreads' two-argument form: kernel.c names its threads the same way) */
	symtab_init();
	for (;;) {
		usleep(2000);
		uint64_t lp = last_present_us, t = now_us();
		if (!lp || t - lp < (uint64_t)threshold_ms * 1000u) continue;
		uint64_t start = lp;
		/* a report at the stall's end -- and every 3 s while it lasts, so a hang (no present ever again) is reported too */
		while (last_present_us == start) {
			nsamples = 0;
			uint64_t from = now_us();
			while (last_present_us == start && nsamples < MAXS - 64 && now_us() - from < 3000000u) { sample_all(); usleep(2000); }
			uint64_t end = last_present_us != start ? last_present_us : now_us();
			report(end - start);
			if (hook_stall_long) hook_stall_long(end - start);
		}
	}
	return 0;
}
void stallprof_present(void) {
	static int init = 0;
	if (!init) {
		init = 1; const char *e = getenv("RECOMP_STALL_PROF"); threshold_ms = e && *e ? atoi(e) : 0;
		if (threshold_ms > 0) { pthread_create(&monitor, 0, monitor_main, 0); pthread_detach(monitor); fprintf(stderr, "    stall profiler: stacks of every thread through any stall over %d ms\n", threshold_ms);
			if (threshold_ms < 33) fprintf(stderr, "    stall profiler: %d ms is under a frame period (16.7 at 60): every frame counts as a stall, so every frame gets its threads suspended and a report -- the profiler itself will cost the frame a millisecond or two. 33+ unless per-frame samples are the point.\n", threshold_ms); }
	}
	if (threshold_ms > 0) last_present_us = now_us();
}
#else
void stallprof_present(void) {}
#endif
