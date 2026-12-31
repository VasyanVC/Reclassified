/*
 * portability_stub_test.c - INSTR-31 P0 compile/run stub for the portable contract.
 *
 * Proves that the two public headers compile together without any OS header or stdio in them
 * (platform.h + caps.h), that the contract's ABI is self-describing, and that the
 * platform-neutral helpers link from policy.c. It prints one cap:/tier: style line and exits 0.
 *
 * Build (llvm-mingw): clang -O1 -g -Wall -I runtime/platform runtime/tests/portability_stub_test.c
 *        runtime/platform/policy.c runtime/platform/caps_win32.c -o x/instr31/portability/stub.exe && run it
 * The platform probe is linked because policy.c's process snapshot calls recomp_caps_probe(); linking policy.c
 * alone fails with "undefined symbol: recomp_caps_probe" (INSTR-30 critic 2 I-10). On a POSIX host link
 * caps_posix.c instead of caps_win32.c.
 * Freestanding header check: clang -x c -fsyntax-only -ffreestanding --target=<t> < /dev/null with
 * caps.h piped in (see report/instr31/phase0.md for the five target commands).
 */
#include <stdio.h>
#include <string.h>

#include "caps.h"
#include "platform.h"

/* A stale caller/binary must notice a contract change rather than read a shifted struct. */
_Static_assert(sizeof(RecompCaps) >= 200, "RecompCaps is a snapshot: no accidental shrink");
_Static_assert(RECOMP_CAPS_ABI == 1u, "contract ABI is 1 until a deliberate change");

static const char *check_platform_header(void) {
	/* plat_* is declared, never called: the header must be self-sufficient. Taking the address
	 * forces the declaration to be visible without a call, which is what this stub proves. */
	const void *fn = (const void *)&plat_timedwait_slack_us;
	return fn ? "declared" : "missing";
}

int main(void) {
	RecompCaps caps;
	RecompPolicy pol;
	RecompPolicyInputs in;
	int rc;

	recomp_caps_zero(&caps);
	strncpy(caps.platform, "stub", sizeof caps.platform - 1);
	caps.cores_physical = 6;
	caps.cores_logical = 12;
	caps.smt = 1;
	caps.ram_total_bytes = 16ull * 1024 * 1024 * 1024;
	caps.vram_total_bytes = 8ull * 1024 * 1024 * 1024;
	caps.gpu_backend = RECOMP_GPU_VULKAN;
	caps.power_source = RECOMP_POWER_AC;
	caps.present_modes = 1u;
	caps.tier = recomp_caps_tier_from(&caps);

	memset(&in, 0, sizeof in);
	in.tier = RECOMP_TIER_LEGACY;
	rc = policy_apply(&caps, &in, &pol);
	if (rc != 0 || !pol.legacy || pol.gpu_tex_budget_mb != 1024u) {
		fprintf(stderr, "portability_stub_test: legacy resolution failed (rc=%d)\n", rc);
		return 1;
	}
	printf("cap: platform=%s cores=%u/%u ram_mb=%llu vram_mb=%llu backend=%s power=%s tier=%s plat_apis=%s\n",
	       caps.platform, caps.cores_physical, caps.cores_logical,
	       (unsigned long long)(caps.ram_total_bytes / (1024ull * 1024ull)),
	       (unsigned long long)(caps.vram_total_bytes / (1024ull * 1024ull)),
	       recomp_caps_backend_name(caps.gpu_backend), recomp_caps_power_name(caps.power_source),
	       recomp_caps_tier_name(pol.tier), check_platform_header());
	printf("tier: %s legacy=%d render_scale=%d frame_history=%d gpu_tex_mb=%u\n",
	       recomp_caps_tier_name(pol.tier), pol.legacy, pol.render_scale, pol.frame_history,
	       pol.gpu_tex_budget_mb);
	printf("portability_stub_test: PASS\n");
	return 0;
}
