/*
 * caps_win32.c - INSTR-31 P0 draft: the Windows implementation of caps.h's recomp_caps_probe().
 *
 * It queries, read-only and without any OS setting change: physical/logical cores + SMT + hybrid
 * efficiency classes and cache sizes (GetLogicalProcessorInformationEx), RAM and commit limit
 * (GlobalMemoryStatusEx), the power source and battery charge (GetSystemPowerStatus), the CPU name
 * from the environment (PROCESSOR_IDENTIFIER), whether the Vulkan loader is installed (the runtime's
 * default Windows backend), and - since the INSTR-30 reconciliation pass - the display adapter's
 * dedicated VRAM from the display-class registry (read-only, no COM/DXGI link dependency; 0 stays
 * "unknown", never guessed). GPU name/driver remain unqueried; the authoritative read-only probe for
 * those is tools/instr31/capability_probe.py (nvidia-smi / CIM).
 *
 * Call sites: the runtime resolves this snapshot once per process (policy.c recomp_runtime_policy) and
 * the tier/power call sites read it; with no tier/power env the resolved policy is legacy and no
 * behaviour changes (except the two adopted defaults documented in INSTR-30 Amendment A1.2). This file
 * only has to compile and link under the Windows toolchain and pass runtime/tests/caps_test.c.
 */
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0601   /* GetLogicalProcessorInformationEx / SYSTEM_POWER_STATUS */
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <stdio.h>   /* snprintf in the read-only VRAM registry probe */
#include <string.h>

#include "caps.h"

#include <stddef.h>

static uint32_t mask_count(KAFFINITY mask) {
	uint32_t n = 0;
	for (; mask; mask &= mask - 1) ++n;
	return n;
}

/* OS records are variable in size. Read only the fields needed and do not
 * publish a partial topology if a core record is truncated or inconsistent. */
typedef SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX ProcessorInfo;
static int topology_cores(RecompCaps *caps, const BYTE *buf, DWORD len) {
	const size_t header = offsetof(ProcessorInfo, Processor);
	const size_t base = header + offsetof(PROCESSOR_RELATIONSHIP, GroupMask);
	uint32_t physical = 0, logical = 0;
	BYTE first_class = 0;
	int hybrid = 0;
	for (size_t off = 0; off < len;) {
		const BYTE *rec = buf + off;
		DWORD size;
		LOGICAL_PROCESSOR_RELATIONSHIP relation;
		if (len - off < header) return 0;
		memcpy(&size, rec + offsetof(ProcessorInfo, Size), sizeof size);
		memcpy(&relation, rec + offsetof(ProcessorInfo, Relationship), sizeof relation);
		if (size < header || size > len - off) return 0;
		if (relation == RelationProcessorCore) {
			if (size < base) return 0;
			WORD groups;
			memcpy(&groups, rec + header + offsetof(PROCESSOR_RELATIONSHIP, GroupCount), sizeof groups);
			if (!groups || groups > (size - base) / sizeof(GROUP_AFFINITY)) return 0;
			for (WORD g = 0; g < groups; ++g) {
				KAFFINITY mask;
				memcpy(&mask, rec + base + g * sizeof(GROUP_AFFINITY) + offsetof(GROUP_AFFINITY, Mask), sizeof mask);
				const uint32_t n = mask_count(mask);
				if (!n || n > UINT32_MAX - logical) return 0;
				logical += n;
			}
			/* EfficiencyClass belongs to every core, including single-threaded cores. */
			const BYTE eff = rec[header + offsetof(PROCESSOR_RELATIONSHIP, EfficiencyClass)];
			if (!physical) first_class = eff;
			else if (eff != first_class) hybrid = 1;
			++physical;
		}
		off += size;
	}
	if (!physical) return 0;
	caps->cores_physical = physical;
	caps->cores_logical = logical;
	caps->smt = logical > physical;
	caps->hybrid = hybrid;
	return 1;
}

/* Bound only optional worker pools, at their creation. Do not pin threads,
 * infer bandwidth from a RAM label, or reinterpret one group as the machine. */
uint32_t recomp_win32_worker_count(uint32_t want) {
	if (want < 2) return want;
	if (GetActiveProcessorGroupCount() == 1) {
		DWORD_PTR proc, system;
		if (GetProcessAffinityMask(GetCurrentProcess(), &proc, &system)) {
			const uint32_t allowed = mask_count(proc & system);
			if (allowed && allowed < want) want = allowed;
		}
	}
	if (want > 2) {
		HANDLE event = CreateMemoryResourceNotification(LowMemoryResourceNotification);
		if (event) {
			BOOL low = FALSE;
			if (QueryMemoryResourceNotification(event, &low) && low) want = 2;
			CloseHandle(event);
		}
	}
	return want;
}

static void probe_topology(RecompCaps *caps) {
	DWORD len = 0;
	if (!GetLogicalProcessorInformationEx(RelationProcessorCore, 0, &len) &&
	    GetLastError() != ERROR_INSUFFICIENT_BUFFER) {
		caps->unknown |= RECOMP_CAPS_UNKNOWN_CPU;
		return;
	}
	if (!len) {
		caps->unknown |= RECOMP_CAPS_UNKNOWN_CPU;
		return;
	}
	BYTE *buf = (BYTE *)HeapAlloc(GetProcessHeap(), 0, len);
	if (!buf) {
		caps->unknown |= RECOMP_CAPS_UNKNOWN_CPU;
		return;
	}
	if (!GetLogicalProcessorInformationEx(RelationProcessorCore, (PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX)buf, &len) ||
	    !topology_cores(caps, buf, len)) caps->unknown |= RECOMP_CAPS_UNKNOWN_CPU;
	HeapFree(GetProcessHeap(), 0, buf);

	/* cache sizes: L1 data, L2 unified, L3 unified (largest of each) */
	len = 0;
	if (!GetLogicalProcessorInformationEx(RelationCache, 0, &len) && GetLastError() != ERROR_INSUFFICIENT_BUFFER) return;
	if (!len) return;
	buf = (BYTE *)HeapAlloc(GetProcessHeap(), 0, len);
	if (!buf) return;
	if (GetLogicalProcessorInformationEx(RelationCache, (PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX)buf, &len)) {
		const size_t header = offsetof(ProcessorInfo, Cache);
		const size_t min_size = header + offsetof(CACHE_RELATIONSHIP, Type) + sizeof(PROCESSOR_CACHE_TYPE);
		for (size_t off = 0; off < len && len - off >= header;) {
			const BYTE *rec = buf + off;
			LOGICAL_PROCESSOR_RELATIONSHIP rel;
			DWORD sz;
			memcpy(&rel, rec + offsetof(ProcessorInfo, Relationship), sizeof rel);
			memcpy(&sz, rec + offsetof(ProcessorInfo, Size), sizeof sz);
			if (sz < header || sz > len - off) break;
			if (rel == RelationCache && sz >= min_size) {
				const BYTE level = rec[header + offsetof(CACHE_RELATIONSHIP, Level)];
				DWORD size;
				PROCESSOR_CACHE_TYPE type;
				memcpy(&size, rec + header + offsetof(CACHE_RELATIONSHIP, CacheSize), sizeof size);
				memcpy(&type, rec + header + offsetof(CACHE_RELATIONSHIP, Type), sizeof type);
				uint32_t kb = size / 1024u;
				if (level == 1 && type == CacheData && kb > caps->cache_l1_kb) caps->cache_l1_kb = kb;
				if (level == 2 && type == CacheUnified && kb > caps->cache_l2_kb) caps->cache_l2_kb = kb;
				if (level == 3 && type == CacheUnified && kb > caps->cache_l3_kb) caps->cache_l3_kb = kb;
			}
			off += sz;
		}
	}
	HeapFree(GetProcessHeap(), 0, buf);
}

static void probe_power(RecompCaps *caps) {
	SYSTEM_POWER_STATUS sps;
	if (!GetSystemPowerStatus(&sps)) {
		caps->power_source = RECOMP_POWER_UNKNOWN;
		caps->unknown |= RECOMP_CAPS_UNKNOWN_POWER;
		return;
	}
	if (sps.ACLineStatus == 1) caps->power_source = RECOMP_POWER_AC;
	else if (sps.ACLineStatus == 0) caps->power_source = RECOMP_POWER_BATTERY;
	else caps->power_source = RECOMP_POWER_UNKNOWN;
	if (sps.BatteryFlag != 128 && sps.BatteryLifePercent != 255) caps->battery_pct = sps.BatteryLifePercent;
	else caps->battery_pct = -1;
}

/* Dedicated-VRAM probe: the display-class registry is what the vendor driver publishes before any GPU
 * device is opened, so it needs no COM, no DXGI import library and no display session. Values:
 *   HardwareInformation.qwMemorySize  REG_QWORD, bytes (current NVIDIA/AMD/Intel drivers)
 *   HardwareInformation.MemorySize    older REG_BINARY: 4-byte DWORD in MB or 8-byte bytes
 * Read-only; on any failure VRAM stays 0 = unknown and the resolver maps it conservatively (LOW tier,
 * HIGH's texture budget falls back to the legacy 1024 MB - never 0). advapi32 is loaded dynamically so
 * the link line does not change. INSTR-30 critic 4 P5 (HIGH budget resolved to 0 because VRAM was
 * never probed). */
static void probe_vram(RecompCaps *caps) {
	typedef LONG (WINAPI *OpenFn)(HKEY, LPCSTR, DWORD, REGSAM, PHKEY);
	typedef LONG (WINAPI *QueryFn)(HKEY, LPCSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD);
	typedef LONG (WINAPI *CloseFn)(HKEY);
	HMODULE adv = LoadLibraryA("advapi32.dll");
	OpenFn open_fn; QueryFn query_fn; CloseFn close_fn;
	HKEY class_key;
	uint64_t best = 0;
	if (!adv) return;
	open_fn = (OpenFn)(void *)GetProcAddress(adv, "RegOpenKeyExA");
	query_fn = (QueryFn)(void *)GetProcAddress(adv, "RegQueryValueExA");
	close_fn = (CloseFn)(void *)GetProcAddress(adv, "RegCloseKey");
	if (!open_fn || !query_fn || !close_fn) return;
	if (open_fn(HKEY_LOCAL_MACHINE, "SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e968-e325-11ce-bfc1-08002be10318}",
	            0, KEY_READ | KEY_WOW64_64KEY, &class_key) != 0) return;
	for (DWORD i = 0; i < 16; i++) {
		char sub[8];
		HKEY k;
		snprintf(sub, sizeof sub, "%04lu", (unsigned long)i);
		if (open_fn(class_key, sub, 0, KEY_READ | KEY_WOW64_64KEY, &k) != 0) continue;
		{
			BYTE buf[8];
			DWORD type = 0, len = sizeof buf;
			if (query_fn(k, "HardwareInformation.qwMemorySize", 0, &type, buf, &len) == 0 &&
			    (type == REG_QWORD || type == REG_BINARY) && len >= 8) {
				uint64_t v = 0;
				memcpy(&v, buf, sizeof v);
				if (v > best) best = v;
			} else {
				len = sizeof buf;
				if (query_fn(k, "HardwareInformation.MemorySize", 0, &type, buf, &len) == 0 && type == REG_BINARY) {
					uint64_t v = 0;
					if (len >= 8) { memcpy(&v, buf, sizeof v); }
					else if (len >= 4) { DWORD mb; memcpy(&mb, buf, sizeof mb); v = (uint64_t)mb * 1024ull * 1024ull; }
					if (v > best) best = v;
				}
			}
		}
		close_fn(k);
	}
	close_fn(class_key);
	if (best) caps->vram_total_bytes = best;
}

int recomp_caps_probe(RecompCaps *caps) {
	if (!caps) return -1;
	recomp_caps_zero(caps);
	strncpy(caps->platform, "windows", sizeof caps->platform - 1);
	{
		DWORD n = GetEnvironmentVariableA("PROCESSOR_IDENTIFIER", caps->cpu_name, (DWORD)sizeof caps->cpu_name);
		if (!n || n >= sizeof caps->cpu_name) caps->cpu_name[0] = 0;
	}
	probe_topology(caps);
	{
		MEMORYSTATUSEX ms;
		ms.dwLength = sizeof ms;
		if (GlobalMemoryStatusEx(&ms)) {
			caps->ram_total_bytes = ms.ullTotalPhys;
			caps->ram_available_bytes = ms.ullAvailPhys;
			caps->commit_limit_bytes = ms.ullTotalPageFile;
		} else {
			caps->unknown |= RECOMP_CAPS_UNKNOWN_RAM;
		}
	}
	if (!caps->cores_logical || !caps->cores_physical) caps->unknown |= RECOMP_CAPS_UNKNOWN_CPU;
	probe_vram(caps);   /* read-only display-class registry; 0 = unknown, never guessed */
	/* GPU backend: the loader's presence, never a driver query. A VRAM value found above is the
	 * policy-relevant half and clears UNKNOWN_GPU for the tier/HIGH-budget path; name/driver stay unknown. */
	{
		char path[MAX_PATH];
		UINT n = GetSystemDirectoryA(path, MAX_PATH);
		if (n && n + 12 < MAX_PATH) {
			strcat(path, "\\vulkan-1.dll");
			if (GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES) caps->gpu_backend = RECOMP_GPU_VULKAN;
			else caps->gpu_backend = RECOMP_GPU_SOFTWARE;
		} else {
			caps->gpu_backend = RECOMP_GPU_UNKNOWN;
		}
		if (!caps->vram_total_bytes) caps->unknown |= RECOMP_CAPS_UNKNOWN_GPU;   /* no VRAM, no GPU identity */
	}
	caps->present_modes = 1u << 0;   /* VSYNC is always available (P02) */
	probe_power(caps);
	caps->handheld = 0;              /* never inferred on x86 */
	caps->tier = recomp_caps_tier_from(caps);
	return (caps->unknown & (RECOMP_CAPS_UNKNOWN_CPU | RECOMP_CAPS_UNKNOWN_RAM)) ? -1 : 0;
}
