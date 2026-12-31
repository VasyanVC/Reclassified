/* platform.h on Windows (llvm-mingw, UCRT) */
#undef _WIN32_WINNT   /* (win32_compat.h, force-included, brought mingw's default: Windows 7) */
#define _WIN32_WINNT 0x0A00   /* Windows 10 and later (SetProcessInformation's power throttling) */
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <timeapi.h>
#include <stdlib.h>   /* (INSTR-27: getenv/strtol of the sleep policy and the waitstats path, calloc of a thread's row) */
#include <string.h>
#include <psapi.h>    /* (PROCESS_MEMORY_COUNTERS only: GetProcessMemoryInfo is loaded dynamically, no -lpsapi) */
#include "platform.h"
#include "caps.h"     /* the resolved policy (recomp_runtime_policy): INSTR-31 phase 2 energy/thread knobs */
#include <pthread.h>   /* (winpthreads: kernel.c names threads through it, so it has the names) */

/* The reservation: committed whole when the commit limit allows (pages still only become memory when touched),
 * else reserved and committed a page at a time from the exception handler below -- Windows has no overcommit,
 * and 4 GB of commit charge fails where the page file is small.
 * INSTR-31 phase 1 added RECOMP_COMMIT=reserve (or a LOW/HANDHELD tier): it skips the whole-commit attempt and
 * goes straight to the lazy reservation, so the private commit of the process drops by the untouched part of
 * the 4 GiB guest arena. The D1 fix (plat_commit_range) keeps OS-mediated reads/writes correct on that path.
 * Adoption candidate (INSTR-30 final pass): reserve is now the default for every mode; RECOMP_COMMIT=whole is
 * the explicit opt-out (it restores today's whole-commit-first order exactly). The resolved policy is read once
 * per process (policy.c), so a fixed value is cached here. */
typedef struct { uint8_t *base; size_t bytes; } Lazy;
static Lazy lazy[4]; static int nlazy;
static SRWLOCK lazy_lock = SRWLOCK_INIT;
static int fresh_zero_enabled;
static int prefer_fresh_zero(void) {
	const char *v = getenv("RECOMP_CODBOD_FRESH_ZERO");
	const char *title = getenv("RECOMP_TITLE");
	const char *edition = getenv("RECOMP_CODBOD_EDITION");
	return v && !strcmp(v, "1") && title && !strcmp(title, "PCSB00232") &&
	       edition && !strcmp(edition, title) && !getenv("RECOMP_CODBOD_BASE");
}
static int commit_reserve_only(void) {
	static int v = -1;
	if (v < 0) {
		const RecompPolicy *p = recomp_runtime_policy();
		v = !p->guest_commit_whole;   /* reserve (adoption default) unless the user asked for whole */
	}
	return v;
}
void *plat_reserve(size_t bytes) {
	void *p = 0;
	if (!commit_reserve_only()) {
		p = VirtualAlloc(0, bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
		if (p) return p;
	}
	p = VirtualAlloc(0, bytes, MEM_RESERVE, PAGE_NOACCESS);
	if (!p) return 0;
	const int prefer = prefer_fresh_zero();
	AcquireSRWLockExclusive(&lazy_lock);
	if (!nlazy) fresh_zero_enabled = prefer;
	if (nlazy < 4) { lazy[nlazy].base = p; lazy[nlazy].bytes = bytes; nlazy++; }
	ReleaseSRWLockExclusive(&lazy_lock);
	return p;
}
static int lazy_commit(void *addr) {   /* a touch of a reserved, uncommitted page of a lazy reservation: commit it */
	uint8_t *a = addr; int ours = 0, ok = 0;
	/* Serialize the query/commit interval with plat_commit_range, plat_try_fresh_zero and other
	 * concurrent first-touch faults; a second fault on an already committed page succeeds. */
	AcquireSRWLockExclusive(&lazy_lock);
	for (int i = 0; i < nlazy; i++) if (a >= lazy[i].base && a < lazy[i].base + lazy[i].bytes) ours = 1;
	if (!ours) { ReleaseSRWLockExclusive(&lazy_lock); return 0; }
	MEMORY_BASIC_INFORMATION mi;
	if (VirtualQuery(a, &mi, sizeof mi)) {
		if (mi.State == MEM_RESERVE) {
			const size_t ps = plat_page_size();
			ok = VirtualAlloc((void *)((uintptr_t)a & ~(uintptr_t)(ps - 1)), ps, MEM_COMMIT, PAGE_READWRITE) != NULL;
		} else if (mi.State == MEM_COMMIT) {
			ok = 1;
		}
	}
	ReleaseSRWLockExclusive(&lazy_lock);
	return ok;
}

/* VirtualAlloc does not zero already committed pages. Require the exact
 * requested range to be wholly reserved in a single registered private
 * allocation. Preserve commitment and access rights while avoiding a write
 * to every physical page before the guest starts using its block. */
int plat_try_fresh_zero(void *p, size_t bytes) {
	if (!p || !bytes || (uintptr_t)p > UINTPTR_MAX - bytes) return 0;
	const size_t ps = plat_page_size();
	if (((uintptr_t)p | bytes) & (ps - 1)) return 0;
	int ok = 0;
	AcquireSRWLockExclusive(&lazy_lock);
	if (fresh_zero_enabled) for (int i = 0; i < nlazy; ++i) {
		const uintptr_t base = (uintptr_t)lazy[i].base;
		if ((uintptr_t)p < base || bytes > lazy[i].bytes ||
		    (uintptr_t)p - base > lazy[i].bytes - bytes) continue;
		MEMORY_BASIC_INFORMATION mi;
		if (VirtualQuery(p, &mi, sizeof mi) == sizeof mi && mi.BaseAddress == p &&
		    mi.AllocationBase == lazy[i].base && mi.AllocationProtect == PAGE_NOACCESS &&
		    mi.Type == MEM_PRIVATE && mi.State == MEM_RESERVE && mi.RegionSize >= bytes) {
			ok = VirtualAlloc(p, bytes, MEM_COMMIT, PAGE_READWRITE) == p;
		}
		break;
	}
	ReleaseSRWLockExclusive(&lazy_lock);
	return ok;
}
/* Commit the pages of a guest range that a lazy reservation owns (platform.h plat_commit_range). The walk is
 * VirtualQuery per protection/state change, not per page: a whole-committed arena (the legacy path) costs one
 * query, and a lazy reservation a handful. This is what fixes D1: load_image's fread of game.img went straight
 * into a PAGE_NOACCESS page, and the UCRT's large-read path hands the buffer to ReadFile, whose kernel-mode copy
 * cannot raise the user-mode access violation on_vectored commits from -- it fails with ERROR_NOACCESS and the
 * loader said "game.img: truncated". The same call brackets every OS-mediated read/write of a guest buffer
 * (io.c, fios.c, apputil.c, net.c); a CPU store still faults into on_vectored, so untouched guest data is never
 * committed. A range outside our lazy reservations is left alone (0: the caller's access keeps its error).
 * INSTR-30 reconciliation fixes: checked length arithmetic (a wrapped range must not report success) and a
 * fast path so RECOMP_COMMIT=whole (no lazy reservation ever registered) does not take the lock/query walk. */
int plat_commit_range(void *p, size_t bytes) {
	if (!p || !bytes) return 1;
	if (__atomic_load_n(&nlazy, __ATOMIC_ACQUIRE) == 0) return 1;   /* whole-commit: nothing here is lazy */
	if ((uintptr_t)p > UINTPTR_MAX - bytes) return 0;               /* wrapped range: report failure, do not inspect */
	const size_t ps = plat_page_size();
	uint8_t *end = (uint8_t *)(((uintptr_t)p + bytes + ps - 1) & ~(uintptr_t)(ps - 1));   /* whole pages: VirtualAlloc rounds, be exact */
	uint8_t *q = (uint8_t *)((uintptr_t)p & ~(uintptr_t)(ps - 1));
	int ok = 1;
	AcquireSRWLockExclusive(&lazy_lock);
	while (q < end) {
		MEMORY_BASIC_INFORMATION mi;
		if (!VirtualQuery(q, &mi, sizeof mi)) { ok = 0; break; }
		uint8_t *rnext = (uint8_t *)mi.BaseAddress + mi.RegionSize;
		uint8_t *qend = end < rnext ? end : rnext;
		if (mi.State != MEM_COMMIT) {
			int ours = 0;
			for (int i = 0; i < nlazy; i++) if (q >= lazy[i].base && q < lazy[i].base + lazy[i].bytes) ours = 1;
			if (ours) { if (!VirtualAlloc(q, (size_t)(qend - q), MEM_COMMIT, PAGE_READWRITE)) ok = 0; }
			else ok = 0;   /* a reservation that is not the guest arena: not ours to commit */
		}
		q = qend;
	}
	ReleaseSRWLockExclusive(&lazy_lock);
	return ok;
}
void plat_thread_name(char *buf, size_t n) { if (!n) return; buf[0] = 0; pthread_getname_np(pthread_self(), buf, n); }
int plat_protect(void *p, size_t bytes, int writable) {   /* (a lazy page can't be protected before it is committed: platform.h) */
	DWORD old, prot = writable < 0 ? PAGE_NOACCESS : writable ? PAGE_READWRITE : PAGE_READONLY;
	if (VirtualProtect(p, bytes, prot, &old)) return 0;   /* today's path, unchanged: one call, no commit walk */
	if (GetLastError() != 487 /* ERROR_INVALID_ADDRESS: an uncommitted page of a lazy reservation */) return -1;
	if (!plat_commit_range(p, bytes)) return -1;
	return VirtualProtect(p, bytes, prot, &old) ? 0 : -1;
}
size_t plat_page_size(void) { static size_t ps; if (!ps) { SYSTEM_INFO si; GetSystemInfo(&si); ps = si.dwPageSize; } return ps; }

/* Faults. A vectored handler sees every exception first -- including the ones a driver or SDL raises and handles
 * itself -- so it only ever claims what a hook makes valid, and never reports. The crash report comes from the
 * unhandled-exception filter, which runs only when nothing else wanted the exception. */
#define MAX_HOOKS 4
static PlatFaultHook hooks[MAX_HOOKS]; static int nhooks;
static PlatCrashFn crash_fn;
static LONG CALLBACK on_vectored(EXCEPTION_POINTERS *ep) {
	if (ep->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || ep->ExceptionRecord->NumberParameters < 2) return EXCEPTION_CONTINUE_SEARCH;
	void *addr = (void *)ep->ExceptionRecord->ExceptionInformation[1];
	DWORD saved = GetLastError();
	for (int i = nhooks - 1; i >= 0; i--) if (hooks[i](addr)) { SetLastError(saved); return EXCEPTION_CONTINUE_EXECUTION; }
	if (lazy_commit(addr)) { SetLastError(saved); return EXCEPTION_CONTINUE_EXECUTION; }
	SetLastError(saved);
	return EXCEPTION_CONTINUE_SEARCH;
}
static LONG WINAPI on_unhandled(EXCEPTION_POINTERS *ep) {
	DWORD code = ep->ExceptionRecord->ExceptionCode;
	void *addr = code == EXCEPTION_ACCESS_VIOLATION && ep->ExceptionRecord->NumberParameters >= 2 ? (void *)ep->ExceptionRecord->ExceptionInformation[1] : ep->ExceptionRecord->ExceptionAddress;
	const char *what = code == EXCEPTION_ACCESS_VIOLATION ? "access violation" : code == EXCEPTION_ILLEGAL_INSTRUCTION ? "illegal instruction" :
	                   code == EXCEPTION_STACK_OVERFLOW ? "stack overflow" : code == EXCEPTION_INT_DIVIDE_BY_ZERO ? "integer divide by zero" : "unhandled exception";
	if (crash_fn) crash_fn(what, addr);
	return EXCEPTION_CONTINUE_SEARCH;   /* then the default: Windows Error Reporting, or the debugger */
}
static void install(void) {
	static int done; if (done) return; done = 1;
	AddVectoredExceptionHandler(1, on_vectored);
	SetUnhandledExceptionFilter(on_unhandled);
	ULONG guarantee = 1 << 16; SetThreadStackGuarantee(&guarantee);   /* (room to report a stack overflow on the main thread) */
	plat_power_policy_begin();   /* INSTR-31 phase 2: legacy = timeBeginPeriod(1) + the HighQoS grant, as before */
}
/* ------------------------------------------------------------------ INSTR-31 phase 2: energy / thread policy
 * Today's behaviour (RECOMP_POWER_POLICY unset = legacy) is exactly what this file did before: timeBeginPeriod(1)
 * for the process lifetime (guest timeouts wake on time) and a cleared PROCESS_POWER_THROTTLING state (EcoQoS may
 * not move this process to the efficient cores or ignore its timer resolution). The arms change only what Windows
 * is allowed to do with the process -- never rendering, never guest-visible synchronisation:
 *   performance  legacy's grants, made explicit; MMCSS on the present thread when RECOMP_MMCSS=games
 *   balanced     same grants while the game runs; the 1 ms timer resolution is released on pause and at exit
 *   battery      EcoQoS throttling ALLOWED and the timer scoped: the DC arm's hypothesis is that the machine may
 *                slow this process down between presents; p99/energy are measured, not assumed
 * RECOMP_MMCSS=games registers the present thread with MMCSS ("Games" task); RECOMP_THREAD_POLICY=ideal gives guest
 * threads a round-robin ideal processor (kernel.c). Every hook is idempotent and a no-op when the policy does not
 * ask for it. */
static SRWLOCK power_lock = SRWLOCK_INIT;
static int timer_held, power_applied, mmcss_on, boost_done;
static void *mmcss_handle;
static DWORD mmcss_index;
static void power_at_exit(void);
void plat_power_policy_begin(void) {
	const RecompPolicy *p = recomp_runtime_policy();
	AcquireSRWLockExclusive(&power_lock);
	if (power_applied) { ReleaseSRWLockExclusive(&power_lock); return; }
	power_applied = 1;
	if (p->timer_ms) { timeBeginPeriod(p->timer_ms); timer_held = 1; }   /* legacy: 1 ms, held for the process (as before) */
	if (p->timer_scope) atexit(power_at_exit);                            /* the scoped arms give it back on exit/pause */
	{	/* EcoQoS: State bit set = allowed, clear = denied (today) */
		DWORD flags = PROCESS_POWER_THROTTLING_EXECUTION_SPEED | PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION;
		PROCESS_POWER_THROTTLING_STATE pt = {PROCESS_POWER_THROTTLING_CURRENT_VERSION, flags,
		                                    p->allow_power_throttling ? flags : 0};
		SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &pt, sizeof pt);
	}
	ReleaseSRWLockExclusive(&power_lock);
	fprintf(stderr, "    power: %s%s (timer %u ms%s, throttling %s, MMCSS %s)\n", recomp_policy_power_name(p->power_mode),
	        p->power_mode == RECOMP_POWERMODE_LEGACY ? " (legacy: today's grants)" : "",
	        p->timer_ms, p->timer_scope ? ", scoped to running" : ", held for the process",
	        p->allow_power_throttling ? "allowed" : "denied", (p->mmcss_games || p->present_mmcss) ? "on request" : "off");
}
void plat_power_set_running(int running) {
	const RecompPolicy *p = recomp_runtime_policy();
	if (!p->timer_scope || !p->timer_ms) return;
	AcquireSRWLockExclusive(&power_lock);
	if (running && !timer_held) { timeBeginPeriod(p->timer_ms); timer_held = 1; }
	else if (!running && timer_held) { timeEndPeriod(p->timer_ms); timer_held = 0; }
	ReleaseSRWLockExclusive(&power_lock);
}
static void power_at_exit(void) {
	plat_power_set_running(0);
}
int plat_mmcss_begin(void) {
	const RecompPolicy *p = recomp_runtime_policy();
	if (!p->present_mmcss || mmcss_on) return mmcss_on;
	typedef HANDLE (WINAPI *AvBegin)(LPCSTR, LPDWORD);
	typedef BOOL (WINAPI *AvEnd)(HANDLE);
	static AvBegin begin; static AvEnd end;
	if (!begin) { HMODULE m = LoadLibraryA("avrt.dll"); if (!m) return 0; begin = (AvBegin)(void *)GetProcAddress(m, "AvSetMmThreadCharacteristicsA"); end = (AvEnd)(void *)GetProcAddress(m, "AvRevertMmThreadCharacteristics"); }
	if (!begin) return 0;
	mmcss_handle = begin("Games", &mmcss_index);
	mmcss_on = mmcss_handle != 0;
	(void)end;
	if (mmcss_on) atexit(plat_mmcss_end);   /* INSTR-30 critic 4 P16: revert the registration at exit (was never called) */
	fprintf(stderr, "    power: present thread MMCSS Games: %s\n", mmcss_on ? "registered" : "not available");
	return mmcss_on;
}
void plat_mmcss_end(void) {
	if (!mmcss_on || !mmcss_handle) { mmcss_on = 0; return; }
	typedef BOOL (WINAPI *AvEnd)(HANDLE);
	HMODULE m = GetModuleHandleA("avrt.dll"); AvEnd end = m ? (AvEnd)(void *)GetProcAddress(m, "AvRevertMmThreadCharacteristics") : 0;
	if (end) end(mmcss_handle);
	mmcss_handle = 0; mmcss_on = 0;
}
/* Deadline-sensitive guest mixer and output workers run at the same host tier
 * as a boosted presenter. The priority belongs only to the current thread. */
int plat_audio_worker_priority(void) {
    return SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL) != 0;
}
void plat_thread_boost(void) {
	const RecompPolicy *p = recomp_runtime_policy();
	if (!p->present_priority || boost_done) return;
	boost_done = 1;
	SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
}
int plat_process_memory(uint64_t *ws_bytes, uint64_t *commit_bytes) {
	typedef BOOL (WINAPI *GetMem)(HANDLE, PROCESS_MEMORY_COUNTERS *, DWORD);
	static GetMem fn;
	if (!fn) { HMODULE m = GetModuleHandleA("kernel32.dll"); if (m) fn = (GetMem)(void *)GetProcAddress(m, "K32GetProcessMemoryInfo"); }
	if (!fn) return 0;
	PROCESS_MEMORY_COUNTERS mc; memset(&mc, 0, sizeof mc); mc.cb = sizeof mc;
	if (!fn(GetCurrentProcess(), &mc, sizeof mc)) return 0;
	if (ws_bytes) *ws_bytes = (uint64_t)mc.WorkingSetSize;
	if (commit_bytes) *commit_bytes = (uint64_t)mc.PagefileUsage;   /* private commit */
	return 1;
}
int plat_thread_ideal(int index) {
	const RecompPolicy *p = recomp_runtime_policy();
	if (!p->guest_affinity || index < 0) return -1;
	return SetThreadIdealProcessor(GetCurrentThread(), (DWORD)(index % plat_cpu_count())) == (DWORD)-1 ? -1 : index;
}
void plat_add_fault_hook(PlatFaultHook hook) { install(); if (nhooks < MAX_HOOKS) hooks[nhooks++] = hook; }
void plat_set_crash_handler(PlatCrashFn fn) { crash_fn = fn; install(); }
void plat_backtrace(FILE *f) {   /* addresses as module+offset: llvm-addr2line / llvm-symbolizer on the .exe (built with -g) names them */
	void *bt[48]; USHORT n = CaptureStackBackTrace(1, 48, bt, 0);
	for (USHORT i = 0; i < n; i++) {
		HMODULE m = 0; char name[MAX_PATH] = "?";
		if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)bt[i], &m) && m) {
			GetModuleFileNameA(m, name, sizeof name);
			const char *b = strrchr(name, '\\'); fprintf(f, "  %2u %s+%#llx\n", i, b ? b + 1 : name, (unsigned long long)((uint8_t *)bt[i] - (uint8_t *)m));
		} else fprintf(f, "  %2u %p\n", i, bt[i]);
	}
}

int plat_cpu_count(void) { DWORD n = GetActiveProcessorCount(ALL_PROCESSOR_GROUPS); return n ? (int)n : 1; }
double plat_cpu_seconds(void) {
	FILETIME c, e, k, u;
	if (!GetProcessTimes(GetCurrentProcess(), &c, &e, &k, &u)) return 0;
	uint64_t kt = ((uint64_t)k.dwHighDateTime << 32) | k.dwLowDateTime, ut = ((uint64_t)u.dwHighDateTime << 32) | u.dwLowDateTime;
	return (kt + ut) / 1e7;   /* 100 ns units */
}
uint64_t plat_now_us(void) {   /* (QueryPerformanceCounter: what winpthreads' clock_gettime reads, without its conversions) */
	static LARGE_INTEGER f; LARGE_INTEGER c;
	if (!f.QuadPart) QueryPerformanceFrequency(&f);
	QueryPerformanceCounter(&c);
	return (uint64_t)(c.QuadPart / f.QuadPart) * 1000000u + (uint64_t)(c.QuadPart % f.QuadPart) * 1000000u / (uint64_t)f.QuadPart;
}
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif
/* A high-resolution waitable timer still wakes ~0.5 ms after it was set, whatever it was asked for: a guest's
 * DelayThread(1), a yield in a spin-wait, took 470-500 us. Killzone's missions spin-wait for their job threads that way,
 * ~43 times a frame. So a sleep under 1 ms gives the core up (SwitchToThread) until its deadline on the performance
 * counter, and never for less than 100 us: exact 1 us sleeps let a guest's lock-poll loop re-take its lightweight mutex
 * before the thread waiting for it woke (Killzone stopped at its boot). The Vita itself rounds a 1-199 us delay up to
 * 200 us. Cost: a thread in a short sleep keeps a core busy for that sleep. Found and measured in Luufen's fork
 * (b729a64): Killzone's mission frames 12.4 -> 10.7 ms there */
static uint64_t win_now_ns(void) {
	static LARGE_INTEGER f; LARGE_INTEGER c;
	if (!f.QuadPart) QueryPerformanceFrequency(&f);
	QueryPerformanceCounter(&c);
	return (uint64_t)(c.QuadPart / f.QuadPart) * 1000000000ull + (uint64_t)(c.QuadPart % f.QuadPart) * 1000000000ull / (uint64_t)f.QuadPart;
}
/* winpthreads' pthread_cond_timedwait waits on the ~15.6 ms system tick: a 200 us deadline took 1.9-17.6 ms (Luufen's fork,
 * 4918665: Phantasy Star Nova's DelayThreadCB(200) took ~10 ms and its frames two vblanks at 60) */
uint64_t plat_timedwait_slack_us(void) { return 20000; }
/* ---- INSTR-27 D1: the sleep policy ------------------------------------------------------------------------------
 * Everything the runtime sleeps ends in plat_sleep_ns: a guest's sceKernelDelayThread (kernel.c:671-684 -> nanosleep ->
 * win32_nanosleep, win32_compat.c:37-41), display.c's vblank pacing, and the runtime's own waits. The comment above
 * says why a sub-1 ms sleep gives the core up by spinning SwitchToThread to its deadline -- and the measured session
 * (report/instr27/phase0-1.md 4.2: 1,400,416 sceKernelDelayThread calls, 10.1 % of all imports, two 200 us pollers)
 * says what that costs: a thread in a short sleep keeps a core busy. This switch keeps today's code as the default and
 * adds arms that let the thread wait instead:
 *
 *   RECOMP_SLEEP_POLICY=legacy  today's path, unchanged (also the spelling "spin" from INSTR-27's A/B; not
 *                               a second code path).
 *   RECOMP_SLEEP_POLICY=hybrid  spins for min(RECOMP_SLEEP_SPIN_US, requested) and blocks on the thread's timer for the
 *                               rest: a 200 us poll then costs ~50 us of a core, not 200.
 *   RECOMP_SLEEP_POLICY=timer   blocks on the timer at once (one switch-to-thread first, then the wait).
 *   RECOMP_SLEEP_SPIN_US=<0..500>  (default 50) hybrid's spin; 0 makes hybrid the timer arm.
 *
 * Adoption candidate (INSTR-30 final pass): the policy is resolved by platform/policy.c and read from the process
 * snapshot. When RECOMP_SLEEP_POLICY is unset the resolved default is mode-aware: windowed/real-clock play gets
 * `timer` (the arm measured at CPU -92.7 %, 30 fps, p99 34.1 ms); a deterministic test/fixed-clock run
 * (RECOMP_CLOCK=fixed, or a headless RECOMP_UNPACED run) keeps `legacy`, so the frozen gate/ladder timing never
 * depends on host wake latency. An explicit RECOMP_SLEEP_POLICY wins in every mode (for example
 * RECOMP_SLEEP_POLICY=legacy in a play session, or =timer in a benchmark). policy.c prints the effective value
 * once per run.
 *
 * Preserved in every arm: (1) the 100 us floor -- a sleep under it asks for 100 us (the comment above: a guest's
 * lock-poll loop that slept 1 us took its mutex again before the waiter woke; the Vita itself rounds 1-199 us up to
 * 200); (2) a delay of 0 still yields -- legacy and hybrid spin SwitchToThread at least once, timer switches once and
 * then blocks; (3) no long sleep spins -- 1 ms and over blocks on the timer in every arm, and the spin of a short one
 * is bounded by RECOMP_SLEEP_SPIN_US (<= 500 us); (4) guest time -- under RECOMP_CLOCK=fixed the guest's clock is its
 * vblanks (16667 us a period) plus a microsecond per polling read, and a delay never advances it (guest_time_slept,
 * display.c:128-138, only ends a read streak), so the policy changes how long a host thread is away from a core and
 * never the microsecond the game reads: the same frames, presented the same way. The host's own pacing (the vblank
 * sleep, the audio queue) is real time by display.c's design, so a fixed-clock headless run can change its wall time
 * and not its frame content -- which is exactly what the deferred A/B measures. The one way the policy could change
 * what the game sees is a game reading host wall time instead of guest time; the gate and the ladder are the
 * behavioural proof (INSTR-27 9.3), and `spin`/`legacy` is the always-available rollback.
 */
enum { SLEEPP_LEGACY, SLEEPP_HYBRID, SLEEPP_TIMER };
static int sleep_policy(void) {
	static int v = -1;
	if (v < 0) {
		/* The adoption-candidate default (windowed play: timer; deterministic test/fixed-clock run: legacy) and the
		 * explicit RECOMP_SLEEP_POLICY override are both resolved by platform/policy.c, which also logs the value. */
		switch (recomp_runtime_policy()->sleep_policy) {
		case RECOMP_SLEEP_HYBRID: v = SLEEPP_HYBRID; break;
		case RECOMP_SLEEP_TIMER: v = SLEEPP_TIMER; break;
		default: v = SLEEPP_LEGACY; break;
		}
	}
	return v;
}
static const char *sleep_policy_name(void) { const int p = sleep_policy(); return p == SLEEPP_HYBRID ? "hybrid" : p == SLEEPP_TIMER ? "timer" : "legacy"; }
static int sleep_spin_us(void) {   /* RECOMP_SLEEP_SPIN_US: the hybrid arm's spin, clamped (the instruction's 0-500) */
	static int v = -1;
	if (v < 0) {
		const char *e = getenv("RECOMP_SLEEP_SPIN_US");
		long n = e && *e ? strtol(e, 0, 10) : 50;
		if (n < 0) n = 0;
		if (n > 500) n = 500;
		v = (int)n;
	}
	return v;
}
/* This thread's high-resolution waitable timer: created on its first wait -- never inside a wait itself -- and kept
 * for the thread's life (the process closes it, as the pre-existing >= 1 ms path always has). Creating and closing one
 * per sleep would put two handle operations into the very path the policy is about. Where the timer cannot be created
 * (before Windows 10 1803), Sleep rounds up to the tick: the timer arm is coarse there, not wrong. */
static HANDLE sleep_timer_of_thread(void) {
	static __thread HANDLE timer; static __thread int tried;
	if (!tried) { tried = 1; timer = CreateWaitableTimerExW(0, 0, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS); }
	return timer;
}
static void sleep_timer_wait_ns(uint64_t ns) {
	if (!ns) return;
	HANDLE t = sleep_timer_of_thread();
	if (t) {
		LARGE_INTEGER due; due.QuadPart = -(LONGLONG)((ns + 99) / 100);   /* relative, 100 ns units */
		if (SetWaitableTimer(t, &due, 0, 0, 0, FALSE)) { WaitForSingleObject(t, INFINITE); return; }
	}
	Sleep((DWORD)((ns + 999999) / 1000000));
}

/* ---- INSTR-27 D2 (partial): RECOMP_WAITSTATS_CSV=<path> ----------------------------------------------------------
 * Wait calls by bucket per thread, so the deferred measurement can attribute the session's 1,400,416
 * sceKernelDelayThread calls (report/instr27/phase0-1.md 4.2: the log holds each thread's last call only, so the
 * sub-1 ms share -- the open question Q1 -- has never been measured). One row per thread per 65,536 of its own waits,
 * the deltas since that thread's previous row, plus a final row per thread and one "process" row at exit; main.c's
 * RECOMP_IMPORT_CACHE adds "importcache" rows to the same file. Twenty columns:
 *   kind,t_ms,thread,tid,waits_zero,waits_sub1ms,waits_ge1ms,req_ns_min,req_ns_max,req_ns_sum,
 *   elapsed_ns_sum,spin_ns_sum,timer_ns_sum,late_ns_avg,late_ns_max,ic_lookups,ic_hits,ic_misses,policy,spin_us
 * waits_zero counts calls that asked for 0 -- not a guest DelayThread(0), which kernel.c:672 maps to 1 us -- waits_sub1ms the
 * rest under 1 ms, waits_ge1ms the timer path; req is what the arm asked for after the floor, elapsed is the wall time the call took,
 * spin/timer are the parts of it, late is elapsed - req when positive (the timer's wake overshoot). Bounded to 60,000
 * rows / 8 MiB, after which one "truncated" row is written and the file is closed. Unset: a cached load and a branch,
 * no clock read, no lock, no file. Armed: two QPC reads per wait (the elapsed column) -- an instrument, not a default.
 * Rows are a thread's own snapshot, taken by that thread; the exit drain reads the other threads' counters without a
 * lock, so a thread still running at exit can leave its last row short by what it is counting at that instant (the
 * process row's counters are exact: every wait adds them atomically).
 */
enum { SLEEPSTAT_THREADS = 256, SLEEPSTAT_STEP = 65536, SLEEPSTAT_ROWS = 60000 };
#define SLEEPSTAT_BYTES (8u << 20)
typedef struct {
	char name[32]; DWORD tid; uint64_t rows;                 /* rows: waits since this thread's last row */
	uint64_t w0, wsub, wge;                                  /* calls by bucket (this row) */
	uint64_t req_min, req_max, req_sum;                      /* requested ns, after the floor */
	uint64_t elapsed_sum, spin_sum, timer_sum;               /* wall ns inside the call, and its parts */
	uint64_t late_sum, late_n, late_max;                     /* elapsed - requested, when positive */
} SleepStat;
static SleepStat *sleep_stats[SLEEPSTAT_THREADS];
static int sleep_stats_n;
static pthread_mutex_t sleep_csv_m = PTHREAD_MUTEX_INITIALIZER;
static FILE *sleep_csv;
static uint64_t sleep_csv_t0, sleep_csv_rows, sleep_csv_bytes;
static int sleep_csv_failed;                                 /* fopen refused: the instrument is off, the run is not */
static int sleep_stats_on;                                   /* the CSV is armed and open */
static uint64_t proc_waits, proc_w0, proc_wsub, proc_wge;    /* the run's totals, atomically (the process row) */
static uint64_t proc_req_min = UINT64_MAX, proc_req_max, proc_req_sum;
static uint64_t proc_elapsed_sum, proc_spin_sum, proc_timer_sum, proc_late_sum, proc_late_n, proc_late_max;
static const char sleep_csv_head[] =
	"kind,t_ms,thread,tid,waits_zero,waits_sub1ms,waits_ge1ms,req_ns_min,req_ns_max,req_ns_sum,"
	"elapsed_ns_sum,spin_ns_sum,timer_ns_sum,late_ns_avg,late_ns_max,ic_lookups,ic_hits,ic_misses,policy,spin_us\n";
static uint64_t sleep_csv_ms(void) { return sleep_csv_t0 ? (win_now_ns() - sleep_csv_t0) / 1000000ull : 0; }
static void sleep_csv_append_ex(const char *line, size_t n);   /* (below: the cap and the file) */
static void sleep_csv_append(const char *line) { sleep_csv_append_ex(line, strlen(line)); }
static void sleepstat_flush(SleepStat *s);   /* (below: a thread's window row) */
static void sleepstat_process_row(void);     /* (below) */
static void sleepstats_at_exit(void) {   /* the last rows, then the file closes: a run killed outright loses them */
	SleepStat *rows[SLEEPSTAT_THREADS]; int n = 0;
	pthread_mutex_lock(&sleep_csv_m);
	for (int i = 0; i < sleep_stats_n && i < SLEEPSTAT_THREADS; i++) rows[n++] = sleep_stats[i];
	pthread_mutex_unlock(&sleep_csv_m);
	for (int i = 0; i < n; i++) sleepstat_flush(rows[i]);
	sleepstat_process_row();
	pthread_mutex_lock(&sleep_csv_m);
	if (sleep_csv) { fflush(sleep_csv); fclose(sleep_csv); sleep_csv = 0; }
	sleep_stats_on = 0;
	pthread_mutex_unlock(&sleep_csv_m);
}
static void sleep_stats_arm(const char *path) {
	pthread_mutex_lock(&sleep_csv_m);
	if (!sleep_csv && !sleep_csv_failed) {
		sleep_csv = fopen(path, "w");
		if (sleep_csv) {
			const size_t h = sizeof sleep_csv_head - 1;
			fwrite(sleep_csv_head, 1, h, sleep_csv); fflush(sleep_csv);
			sleep_csv_t0 = win_now_ns(); sleep_csv_bytes = h; sleep_csv_rows = 0; sleep_stats_on = 1;
			atexit(sleepstats_at_exit);
		} else sleep_csv_failed = 1;
	}
	pthread_mutex_unlock(&sleep_csv_m);
}
static int sleepstats_on(void) {   /* the cached env switch: a load and a branch when unset */
	static int v = -1;
	if (v < 0) {
		const char *e = getenv("RECOMP_WAITSTATS_CSV");
		int on = 0;
		if (e && *e) { sleep_stats_arm(e); on = sleep_stats_on; }
		v = on ? 1 : 0;
	}
	return v == 1;
}
static void sleepstat_note(uint64_t ns, uint64_t req, uint64_t elapsed, uint64_t spin, uint64_t timer);
void plat_stats_import_cache(uint64_t lookups, uint64_t hits, uint64_t misses) {   /* main.c's RECOMP_IMPORT_CACHE */
	if (!sleepstats_on()) return;
	char line[512];
	snprintf(line, sizeof line, "importcache,%llu,-,0,0,0,0,0,0,0,0,0,0,0,0,%llu,%llu,%llu,%s,%d",
	         (unsigned long long)sleep_csv_ms(), (unsigned long long)lookups, (unsigned long long)hits,
	         (unsigned long long)misses, sleep_policy_name(), sleep_spin_us());
	sleep_csv_append(line);
}

void plat_sleep_ns(uint64_t ns) {
	const int stats = sleepstats_on();
	const uint64_t t0 = stats ? win_now_ns() : 0;
	uint64_t req = ns, spin = 0, timer_ns = 0;
	if (ns < 1000000) {
		req = ns < 100000 ? 100000 : ns;   /* the 100 us floor (comment above, 108-112) */
		switch (sleep_policy()) {
		case SLEEPP_TIMER:
			timer_ns = req;
			SwitchToThread();   /* (a delay of 0 still gives the core up: this, then the block below) */
			sleep_timer_wait_ns(req);
			break;
		case SLEEPP_HYBRID:
			spin = (uint64_t)sleep_spin_us() * 1000u;
			if (spin > req) spin = req;
			if (spin) {
				const uint64_t end = win_now_ns() + spin;
				do SwitchToThread(); while (win_now_ns() < end);   /* (at least one yield) */
			} else SwitchToThread();
			timer_ns = req - spin;
			if (timer_ns) sleep_timer_wait_ns(timer_ns);
			break;
		default:   /* legacy: the pre-INSTR-27 code, unchanged -- a sub-1 ms sleep spins to its deadline */
			spin = req;
			{	const uint64_t end = win_now_ns() + req;
				do SwitchToThread(); while (win_now_ns() < end); }
			break;
		}
	} else {
		timer_ns = ns;
		sleep_timer_wait_ns(ns);   /* (1 ms and over: the timer in every arm, never a spin) */
	}
	if (stats) sleepstat_note(ns, req, win_now_ns() - t0, spin, timer_ns);
}

/* ---- the wait statistics behind the switch (the row writers) */
static SleepStat *sleep_stat_thread(void) {
	static __thread SleepStat *me; static __thread int tried;
	if (!tried) {
		tried = 1;
		SleepStat *s = calloc(1, sizeof *s);
		if (!s) return 0;
		plat_thread_name(s->name, sizeof s->name);   /* (kernel.c names every guest thread; a host thread may have none) */
		if (!s->name[0]) snprintf(s->name, sizeof s->name, "(host)");
		for (char *p = s->name; *p; p++) if (*p == ',' || *p == '\n' || *p == '\r') *p = '_';
		s->tid = GetCurrentThreadId(); s->req_min = UINT64_MAX;
		pthread_mutex_lock(&sleep_csv_m);
		if (sleep_stats_n < SLEEPSTAT_THREADS) sleep_stats[sleep_stats_n++] = s; else { free(s); s = 0; }
		pthread_mutex_unlock(&sleep_csv_m);
		me = s;
	}
	return me;
}
static void sleepstat_note(uint64_t ns, uint64_t req, uint64_t elapsed, uint64_t spin, uint64_t timer) {
	const uint64_t late = elapsed > req ? elapsed - req : 0;
	__atomic_add_fetch(&proc_waits, 1, __ATOMIC_RELAXED);
	if (ns == 0) __atomic_add_fetch(&proc_w0, 1, __ATOMIC_RELAXED);
	else if (ns < 1000000) __atomic_add_fetch(&proc_wsub, 1, __ATOMIC_RELAXED);
	else __atomic_add_fetch(&proc_wge, 1, __ATOMIC_RELAXED);
	__atomic_add_fetch(&proc_req_sum, req, __ATOMIC_RELAXED);
	__atomic_add_fetch(&proc_elapsed_sum, elapsed, __ATOMIC_RELAXED);
	__atomic_add_fetch(&proc_spin_sum, spin, __ATOMIC_RELAXED);
	__atomic_add_fetch(&proc_timer_sum, timer, __ATOMIC_RELAXED);
	if (late) { __atomic_add_fetch(&proc_late_sum, late, __ATOMIC_RELAXED); __atomic_add_fetch(&proc_late_n, 1, __ATOMIC_RELAXED); }
	{	uint64_t m = __atomic_load_n(&proc_late_max, __ATOMIC_RELAXED); if (late > m) __atomic_store_n(&proc_late_max, late, __ATOMIC_RELAXED); }
	{	uint64_t m = __atomic_load_n(&proc_req_min, __ATOMIC_RELAXED); if (req < m) __atomic_store_n(&proc_req_min, req, __ATOMIC_RELAXED); }
	{	uint64_t m = __atomic_load_n(&proc_req_max, __ATOMIC_RELAXED); if (req > m) __atomic_store_n(&proc_req_max, req, __ATOMIC_RELAXED); }
	SleepStat *s = sleep_stat_thread();
	if (!s) return;
	if (ns == 0) s->w0++; else if (ns < 1000000) s->wsub++; else s->wge++;
	if (req < s->req_min) s->req_min = req;
	if (req > s->req_max) s->req_max = req;
	s->req_sum += req; s->elapsed_sum += elapsed; s->spin_sum += spin; s->timer_sum += timer;
	s->late_sum += late; if (late) s->late_n++;
	if (late > s->late_max) s->late_max = late;
	if (++s->rows >= SLEEPSTAT_STEP) sleepstat_flush(s);
}
static void sleepstat_flush(SleepStat *s) {
	if (!s || !s->rows) return;
	char line[512];
	snprintf(line, sizeof line, "wait,%llu,%s,%lu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,0,0,0,%s,%d",
	         (unsigned long long)sleep_csv_ms(), s->name, (unsigned long)s->tid,
	         (unsigned long long)s->w0, (unsigned long long)s->wsub, (unsigned long long)s->wge,
	         (unsigned long long)s->req_min, (unsigned long long)s->req_max, (unsigned long long)s->req_sum,
	         (unsigned long long)s->elapsed_sum, (unsigned long long)s->spin_sum, (unsigned long long)s->timer_sum,
	         (unsigned long long)(s->late_n ? s->late_sum / s->late_n : 0), (unsigned long long)s->late_max,
	         sleep_policy_name(), sleep_spin_us());
	sleep_csv_append(line);
	s->rows = 0; s->w0 = s->wsub = s->wge = 0; s->req_min = UINT64_MAX; s->req_max = 0; s->req_sum = 0;
	s->elapsed_sum = s->spin_sum = s->timer_sum = 0; s->late_sum = s->late_n = s->late_max = 0;
}
static void sleepstat_process_row(void) {
	if (!sleep_stats_on) return;
	const uint64_t late_n = __atomic_load_n(&proc_late_n, __ATOMIC_RELAXED), late_sum = __atomic_load_n(&proc_late_sum, __ATOMIC_RELAXED);
	char line[512];
	snprintf(line, sizeof line, "process,%llu,process,0,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,0,0,0,%s,%d",
	         (unsigned long long)sleep_csv_ms(),
	         (unsigned long long)__atomic_load_n(&proc_w0, __ATOMIC_RELAXED), (unsigned long long)__atomic_load_n(&proc_wsub, __ATOMIC_RELAXED),
	         (unsigned long long)__atomic_load_n(&proc_wge, __ATOMIC_RELAXED), (unsigned long long)__atomic_load_n(&proc_req_min, __ATOMIC_RELAXED),
	         (unsigned long long)__atomic_load_n(&proc_req_max, __ATOMIC_RELAXED), (unsigned long long)__atomic_load_n(&proc_req_sum, __ATOMIC_RELAXED),
	         (unsigned long long)__atomic_load_n(&proc_elapsed_sum, __ATOMIC_RELAXED), (unsigned long long)__atomic_load_n(&proc_spin_sum, __ATOMIC_RELAXED),
	         (unsigned long long)__atomic_load_n(&proc_timer_sum, __ATOMIC_RELAXED), (unsigned long long)(late_n ? late_sum / late_n : 0),
	         (unsigned long long)__atomic_load_n(&proc_late_max, __ATOMIC_RELAXED),
	         sleep_policy_name(), sleep_spin_us());
	sleep_csv_append(line);
}
static void sleep_csv_append_ex(const char *line, size_t n) {
	if (!n || !sleep_stats_on) return;
	pthread_mutex_lock(&sleep_csv_m);
	if (sleep_csv && sleep_stats_on) {
		if (sleep_csv_rows >= SLEEPSTAT_ROWS || sleep_csv_bytes + n + 1 > SLEEPSTAT_BYTES) {
			char tr[256];
			snprintf(tr, sizeof tr, "truncated,%llu,truncated,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,%s,%d",
			         (unsigned long long)sleep_csv_ms(), sleep_policy_name(), sleep_spin_us());
			fputs(tr, sleep_csv); fputc('\n', sleep_csv); fflush(sleep_csv);
			fclose(sleep_csv); sleep_csv = 0; sleep_stats_on = 0;
		} else {
			fwrite(line, 1, n, sleep_csv); fputc('\n', sleep_csv); fflush(sleep_csv);
			sleep_csv_rows++; sleep_csv_bytes += n + 1;
		}
	}
	pthread_mutex_unlock(&sleep_csv_m);
}

void plat_random(void *buf, size_t n) {   /* the system's own generator (bcrypt.dll, loaded on first use: no import library needed) */
	typedef LONG (WINAPI *GenRandom)(void *, PUCHAR, ULONG, ULONG);
	static GenRandom gen; HMODULE m;
	if (!gen && (m = LoadLibraryA("bcrypt.dll"))) gen = (GenRandom)(void *)GetProcAddress(m, "BCryptGenRandom");
	if (gen && gen(NULL, (PUCHAR)buf, (ULONG)n, 0x00000002 /* BCRYPT_USE_SYSTEM_PREFERRED_RNG */) == 0) return;
	LARGE_INTEGER t; QueryPerformanceCounter(&t);
	for (size_t i = 0; i < n; i++) ((unsigned char *)buf)[i] = (unsigned char)(t.QuadPart >> (i % 56)) ^ (unsigned char)(GetTickCount() >> (i % 24));
}
