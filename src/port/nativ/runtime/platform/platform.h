/*
 * The runtime's small interface to the operating system: what differs between POSIX (macOS, Linux, Android) and
 * Windows in more than spelling. Two implementations, platform_posix.c and platform_win32.c; build.sh compiles
 * the one for its target. (What only differs in spelling -- mkdir's mode argument, pread, localtime_r -- the
 * Windows build gets from win32_compat.h instead, force-included, so the POSIX call sites stay as they are.)
 *
 * Guest memory: the Vita's 4 GB address space is one host reservation (main.c, recomp_mem), read-write and
 * backed by memory only where touched. Texture write tracking (guestwatch.c) makes pages of it read-only and
 * catches the first write to each: a write fault the runtime handles and retries, where any other fault is a
 * crash to report.
 */
#ifndef ATIV_PLATFORM_H
#define ATIV_PLATFORM_H
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* memory */
void *plat_reserve(size_t bytes);                       /* zeroed, read-write, backed on first touch; 0 on failure */
/* Commit the pages a guest range touches, when they belong to a lazy plat_reserve (the adoption-candidate
 * default; formerly RECOMP_COMMIT=reserve / a LOW/HANDHELD tier: Windows MEM_RESERVE/PAGE_NOACCESS, committed a
 * page at a time from the fault handler; RECOMP_COMMIT=whole restores the whole-commit-first order).
 * The kernel cannot raise a user-mode fault for its own copy into a user buffer, so a read(2)/pread(2)/fread
 * into an uncommitted page fails with ERROR_NOACCESS instead of committing the page -- exactly the D1
 * "game.img: truncated" start-up failure. Every OS-mediated write into the guest arena calls this first; a
 * CPU store keeps faulting into the handler as before, so untouched guest data is still never committed.
 * No-op (1) for ranges outside a lazy reservation, and for a range that is already committed. 1 = every
 * page of the range is committed, 0 = a commit failed (the caller's access will report the error as before). */
int plat_commit_range(void *p, size_t bytes);
#ifdef _WIN32
/* Only for a newly allocated, unpublished guest range. One means all
 * pages were newly committed and already have zero initial contents. */
int plat_try_fresh_zero(void *p, size_t bytes);
#endif
void plat_thread_name(char *buf, size_t n);   /* this thread's name ("" when it has none): kernel.c names host threads after guest threads -- diagnostics say which */
int plat_protect(void *p, size_t bytes, int writable);  /* whole pages, read-only (0), read-write (1) or no access (-1); 0 on success.
                                                         * A lazy page is committed first: Windows cannot protect an uncommitted page
                                                         * (VirtualProtect fails), and a range a caller needs protected is one the
                                                         * guest writes or the runtime reads -- it is about to be backed anyway. */
size_t plat_page_size(void);

/* faults. A write-fault hook gets every access fault first (newest hook first) and returns 1 when it made the
 * access valid -- the access then runs again -- else 0. A fault no hook takes, or an illegal instruction, goes
 * to the crash handler, which reports; the process then dies the platform's default way (a core, the debugger,
 * Windows Error Reporting). */
typedef int (*PlatFaultHook)(void *addr);
void plat_add_fault_hook(PlatFaultHook hook);
typedef void (*PlatCrashFn)(const char *what, void *addr);
void plat_set_crash_handler(PlatCrashFn fn);
void plat_backtrace(FILE *f);                            /* this thread's native stack, best effort */

/* time and processors */
int plat_cpu_count(void);                                /* online logical processors */
double plat_cpu_seconds(void);                           /* this process's CPU time so far, user + system */
uint64_t plat_now_us(void);                              /* a monotonic microsecond clock for intervals, the platform's cheapest (not one to
                                                          * compare with another module's clock: macOS counts uptime, without sleep) */
void plat_random(void *buf, size_t n);                   /* n unpredictable bytes (an install's own ids: apputil.c's console id) */
void plat_sleep_ns(uint64_t ns);                         /* as precise as the platform allows (Windows: a high-resolution waitable timer, not Sleep's 1-16 ms) */
uint64_t plat_timedwait_slack_us(void);                  /* how late a timed condition-variable wait may wake past its deadline (Windows
                                                          * winpthreads: on the ~15.6 ms system tick; POSIX: 0) -- kernel.c kernel_cb_sleep */

/* INSTR-31 phase 2: the energy/thread policy hooks. Every one is a no-op unless RECOMP_POWER_POLICY /
 * RECOMP_MMCSS / RECOMP_THREAD_POLICY ask for it; the default (legacy) reproduces today's behaviour
 * exactly (HighQoS grant + timeBeginPeriod(1) for the process lifetime, no MMCSS, no priority/affinity
 * changes). See runtime/platform/policy.c and report/instr31/phase1-2.md. */
void plat_power_policy_begin(void);        /* apply the resolved policy once: timer resolution, throttling grant */
void plat_power_set_running(int running);  /* pause/resume: release/re-take the scoped timer resolution (idempotent) */
int plat_mmcss_begin(void);                /* register this thread with MMCSS "Games" when the policy asks; 1 = registered */
void plat_mmcss_end(void);                 /* revert this thread's MMCSS registration (idempotent) */
#ifdef _WIN32
int plat_audio_worker_priority(void);
#endif
void plat_thread_boost(void);              /* above-normal priority for the calling (present) thread when asked (idempotent) */
int plat_process_memory(uint64_t *ws_bytes, uint64_t *commit_bytes);   /* best effort; 0 when unavailable (bytes untouched) */
int plat_thread_ideal(int index);          /* hint: the calling guest thread's ideal processor; -1 = not set by policy */

#endif
