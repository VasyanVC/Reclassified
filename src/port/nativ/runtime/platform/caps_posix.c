/*
 * caps_posix.c - the portable capability probe for POSIX platforms (Linux, macOS, Android), the counterpart
 * of caps_win32.c. It fills only what the OS exposes cheaply and leaves the rest UNKNOWN, which the resolver
 * turns into the conservative LOW tier: no GPU identity, VRAM or refresh rate is queried here (the
 * authoritative probe is tools/instr31/capability_probe.py; the runtime must not link a GPU driver for a
 * policy hint). Windows is the only platform whose probe is measured today; this one is the compile-level
 * portability path and is documented as design-only until a POSIX measurement exists.
 *
 * No OS setting is changed. Read-only queries: sysconf, uname, getenv.
 */
#include "caps.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#if defined(__linux__) || defined(__APPLE__) || defined(__ANDROID__)
#include <sys/utsname.h>
#endif

int recomp_caps_probe(RecompCaps *caps) {
	if (!caps) return -1;
	recomp_caps_zero(caps);
	snprintf(caps->platform, sizeof caps->platform, "%s",
#if defined(__APPLE__)
	         "macos"
#elif defined(__ANDROID__)
	         "android"
#elif defined(__linux__)
	         "linux"
#else
	         "posix"
#endif
	);
	caps->unknown = RECOMP_CAPS_UNKNOWN_GPU | RECOMP_CAPS_UNKNOWN_DISPLAY;
	long n = 0;
#if defined(_SC_NPROCESSORS_ONLN)
	n = sysconf(_SC_NPROCESSORS_ONLN);
#endif
	if (n > 0) {
		caps->cores_logical = (uint32_t)n;
		caps->cores_physical = (uint32_t)n;   /* (no topology query: SMT is left unknown rather than guessed) */
	} else {
		caps->unknown |= RECOMP_CAPS_UNKNOWN_CPU;
	}
#if defined(_SC_PHYS_PAGES) && defined(_SC_PAGESIZE)
	{
		long pages = sysconf(_SC_PHYS_PAGES), page = sysconf(_SC_PAGESIZE);
		if (pages > 0 && page > 0) caps->ram_total_bytes = (uint64_t)pages * (uint64_t)page;
		else caps->unknown |= RECOMP_CAPS_UNKNOWN_RAM;
	}
#else
	caps->unknown |= RECOMP_CAPS_UNKNOWN_RAM;
#endif
#if defined(__linux__) || defined(__APPLE__) || defined(__ANDROID__)
	{
		struct utsname u;
		if (!uname(&u)) snprintf(caps->cpu_name, sizeof caps->cpu_name, "%s %s", u.machine, u.release);
	}
#endif
	caps->gpu_backend = RECOMP_GPU_UNKNOWN;
	caps->power_source = RECOMP_POWER_UNKNOWN;   /* (no battery API here: SIM/CLI overrides are the test path) */
	caps->unknown |= RECOMP_CAPS_UNKNOWN_POWER;
	caps->present_modes = 1u << RECOMP_PRESENT_VSYNC;
	caps->tier = recomp_caps_tier_from(caps);
	return (caps->unknown & (RECOMP_CAPS_UNKNOWN_CPU | RECOMP_CAPS_UNKNOWN_RAM)) ? -1 : 0;
}
