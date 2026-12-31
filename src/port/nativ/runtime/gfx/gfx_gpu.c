#include "codbod_gxp_version.h"
/*
 * SDL_GPU backend (RECOMP_GFX=gpu): render targets/textures/draws on the real GPU, translating
 * each draw's own GXP programs to SPIR-V (usse_spirv.c) instead of running them in the CPU
 * interpreter. A draw whose programs don't translate (see usse_spirv.h's coverage) falls back to
 * the software backend for that one draw -- gfx_soft_draw still writes straight into the target's
 * guest memory, so around a fallback this file downloads/uploads the GPU texture to keep guest
 * memory and the GPU texture in sync (see target_sync_for_cpu/target_sync_for_gpu).
 *
 * Scope (first real version, Shovel Knight-sized): one colour target at a time plus whatever
 * offscreen targets the game uses, a simple (address, format, width, height, content-hash)
 * texture cache, a pipeline cache keyed by (vprog, fprog, blend/depth/stencil/cull state), and a
 * readback path for presentation and RECOMP_SHOT. Vertex fetch reuses gfx_soft.c's
 * gfx_fetch_vertex_pa (same attribute packing as the CPU path) into a per-draw storage buffer
 * instead of a local UsseInst -- see usse_spirv.h for why the GPU vertex shader can just read
 * that directly. Every primitive (list/strip/fan) is expanded into a flat triangle list on the
 * CPU before upload (gfx.h's gfx_prim_tri), so the GPU draw is always a plain SDL_GPU_PRIMITIVETYPE_TRIANGLELIST
 * of 3*ntriangles sequential vertices -- simpler than threading index buffers and strip/fan
 * topology through the translator's gl_VertexIndex-only vertex-fetch model.
 */
#include <SDL3/SDL.h>
#include "gpulock.h"   /* every SDL submit/fence call below is the locked one: Homebrew SDL 3.4.16's Metal fence race, see that header */
#include "fsr/fsr.h"
#include <stdio.h>
#include "diagnostic_line.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "rt.h"
#include "gfx.h"
#include "codbod_airbase_blend.h"
#include "codbod_shadow_diagnostics.h"
#include "codbod_shadow_compare.h"
#include "codbod_present.h"
#include "codbod_forward_light.h"
#include "codbod_text_shadow.h"
#include "../ui/prompt_icon.h"
#include "usse.h"
#include "usse_spirv.h"
extern SpirvModule usse_spirv_raw_geometry(const UsseProgram *prog, const UsseFragLayout *fl, const uint32_t sa[256]);
#include "guestwatch.h"
#include "metrics.h"
#include "settings.h"
#include "ssao.h"
#ifdef RECOMP_MTL_ARCHIVE
#include "mtl_archive.h"   /* this machine's archive of Metal's compiles (macOS) */
#endif
#include "vk_shaders.h"   /* the built-in shaders' SPIR-V twins (runtime/gfx/shaders/build.sh), for Vulkan */
/* RECOMP_GPU_STATS=1 timing: microseconds per frame in each stage of gfx_gpu_draw */
#include <time.h>
#include <errno.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#ifndef _WIN32
#include <sys/utsname.h>
#endif
#include "gxp_index.h"
#include "platform.h"   /* (plat_cpu_count) */
#include "caps.h"       /* INSTR-31 phase 1/2: the resolved tier policy (legacy = every knob is today's value) */
#include "quality.h"    /* INSTR-31 phase 2: the RECOMP_AUTO_QUALITY controller */
#include <pthread.h>
#ifdef __APPLE__
#include <pthread/qos.h>
#elif defined(__linux__)
#include <sys/resource.h>
#include <sys/syscall.h>
#endif
static int trace_sync(void);
static int sync_instr_on(void);   /* (INSTR-28 R0 accounting, below: also turns the timers on) */
static void dlstat_note(const char *why, uint32_t bytes, uint64_t t0);   /* (INSTR-31 phase 2: RECOMP_GPU_DLSTATS, below) */
static int lazy_upload(void);   /* (INSTR-31 phase 2: RECOMP_GPU_LAZY_UPLOAD, below) */
/* The per-draw timers below (the t_* accumulators and the hitch thresholds) read the clock ~20 times a draw
 * whether or not anything prints them: clock_gettime/mach_absolute_time was 5.5-6% of the render thread's
 * on-CPU time at every render scale, ~1 ms per heavy frame. us_now() returns 0 unless something reads the
 * timers -- RECOMP_GPU_STATS, RECOMP_HITCH_LOG, RECOMP_GPU_FENCE_STATS, RECOMP_GPU_SYNC_CSV or
 * RECOMP_GPU_FENCE_STATS>=2 (the INSTR-28 R0 accounting), or RECOMP_GPU_TIMERS=1 to force them on (=0
 * forces them off: the A/B of the clock reads) -- resolved once. Every use in this file is an accumulator
 * or a threshold test, so zeros are harmless; the metrics line's render time is gfx_dispatch.c's own clock. */
static int timing_on(void) {
	static int v = -1;
	if (v < 0) {
		const char *e = getenv("RECOMP_GPU_TIMERS"), *h = getenv("RECOMP_HITCH_LOG");
		v = e && *e ? atoi(e) != 0 : getenv("RECOMP_GPU_STATS") != 0 || (h && *h && atoi(h) > 0) || getenv("RECOMP_GPU_FENCE_STATS") != 0 || sync_instr_on();
	}
	return v;
}
static uint64_t us_now(void) { return timing_on() ? plat_now_us() : 0; }
/* INSTR-31 phase 1 (defect fix): the FENCE_STATS mark timestamps must not go through us_now(). The harness pins
 * RECOMP_GPU_TIMERS=0 to keep the ~20 per-draw clock reads out of the render thread, and timing_on()'s ternary
 * resolves on that variable FIRST -- the FENCE_STATS/SYNC_CSV OR-chain behind it is then never evaluated, so
 * every us_now() in the fence block read 0: the 1 Hz "gpu fence" line never printed (now - last_report stayed 0)
 * and every GPU-busy / present-latency value was 0.000. This clock is read only inside the fence block, which is
 * reachable only when fence_stats_on()/sync_instr_on() (a few reads a frame), so it is unconditional here and the
 * RECOMP_GPU_TIMERS=0 A/B of the per-draw clocks keeps its meaning. */
static uint64_t fm_now(void) { return plat_now_us(); }
/* ---------------------------------------------------------------- INSTR-28 PHASE 0 (R0): GPU-sync accounting
 * "The 43.60 ms readback wait is either the GPU being 40 ms behind or the CPU waiting on a queue it did
 * not need to": nothing measured told those apart (the hitch log is host time). This counts, per presented
 * frame, what the CPU *waited* and what the GPU *ran*, split by the kind of wait, without changing a single
 * call or its order. OFF BY DEFAULT: RECOMP_GPU_FENCE_STATS>=2 or RECOMP_GPU_SYNC_CSV=<path> switches it on;
 * with neither set sync_instr_on() is a cached false and every site below is one predictable branch with no
 * clock read (the same discipline as us_now()).
 *
 *   waits     CPU time inside SDL_WaitForGPUFences / SDL_AcquireGPUCommandBuffer, split:
 *             submit   -- SDL_AcquireGPUCommandBuffer at a scene flush (the queue-full backpressure path;
 *                         not every acquire in this file is wrapped, only the scene submit's)
 *             readback -- a readback's fence (readback_complete) and the present's pre-wait on due ones
 *             ring     -- vertex/index/LDST-window ring fences, and the texture transfer ring's
 *             download -- target_download_texels' fence (a synchronous target download, D3's cost)
 *             other    -- the remaining waits (F5's frame-history save, debug dumps, FSR's timing, the
 *                         visibility poller's wait); opt-in paths only, so usually 0
 *   readbacks readbacks enqueued this frame: requests, bytes, the target guest addresses (up to 4)
 *   busy      the fence marks' busy time for a presented frame (the GPU-busy proxy of FENCE_STATS): the
 *             sum of the marks' busy between the previous present mark and this frame's, complete only
 *             after this frame's present mark has signalled -- i.e. one or more presents later, which is
 *             why every row carries the frame it belongs to (gpu_busy_frame, display.c's 1-based number)
 *             and why a row can carry a value for an earlier frame. Empty = not measured (FENCE_STATS off),
 *             never zero.
 *   inflight  present marks still un-signalled at this present (the GPU's queue depth in frames)
 *   mode/scale  present mode (env / the vsync setting / headless) and the GPU backend's render scale.
 * The CSV (RECOMP_GPU_SYNC_CSV=<path>) is line-buffered, bounded to 60000 rows / 8 MiB, one row per
 * presented frame, and carries the same numbers; a 1 Hz "gpu sync (1 s):" stderr line carries the split for
 * the last second. Neither is written unless asked for. RECOMP_GPU_ASYNC_PVRTC appends two columns at the
 * end (pvrtc_predecode_uses: PVRTC levels uploaded from an off-thread decode's image; deferred_uploads:
 * uploads tex_up_defer put past the present's budget) -- the version tag and every existing column keep
 * their name, order and meaning, so the receipts parse as before. */
enum { SYNC_SUBMIT, SYNC_READBACK, SYNC_RING, SYNC_DOWNLOAD, SYNC_OTHER, SYNC_NWAITS };
typedef struct {
	uint64_t wall_us;               /* plat_now_us() at the present this row describes */
	uint64_t present_delta_us;      /* wall_us minus the previous row's (present-to-present, host time) */
	uint32_t waits_n[SYNC_NWAITS]; uint64_t waits_us[SYNC_NWAITS];
	uint64_t rb_pre_us; /* Display thread only. Other waits can overlap it. */
	uint32_t rb_requests, rb_targets_n; uint64_t rb_bytes; uint32_t rb_targets[4];
	uint32_t draws, sw_draws, flushes; uint64_t t_total_us;   /* captured before the stats/hitch consumers reset the counters */
	uint32_t inflight;              /* present marks in flight at this present */
} GpuSyncRow;
static GpuSyncRow sync_row;         /* accumulating the frame being recorded; consumed and reset at each present */
static uint64_t sync_last_present_us;
static uint64_t sync_busy_us, sync_busy_frame, sync_busy_latency_us; static int sync_busy_known;   /* the last completed presented frame's GPU-busy proxy (survives the per-frame reset: display.c reads it after present) */
static int sync_instr_on_impl(void) {
	const char *csv = getenv("RECOMP_GPU_SYNC_CSV"); if (csv && *csv) return 1;
	const char *fs = getenv("RECOMP_GPU_FENCE_STATS"); return fs && atoi(fs) >= 2;
}
static int sync_instr_on(void) { static int v = -1; if (v < 0) v = sync_instr_on_impl(); return v; }
/* a wait's end: count [t0, now) (t0 0: off, or the site passed no stamp -- nothing to count) */
static void sync_wait_end(int kind, uint64_t t0) { if (t0 && sync_instr_on()) { sync_row.waits_us[kind] += plat_now_us() - t0; sync_row.waits_n[kind]++; } }
static uint64_t sync_t0(void) { return sync_instr_on() ? plat_now_us() : 0; }
static uint32_t n_shader_builds, n_vring_wraps;
/* Counts are cumulative so a worker completing across a present cannot lose its sample. */
enum { WORK_SHADER, WORK_TRANSLATE, WORK_COMPILE, WORK_PIPELINE, WORK_PIPE_COMPILE, WORK_TEXTURE, WORK_TEXTURE_US, WORK_READY_SHADER, WORK_READY_PIPELINE, WORK_PVRTC_USES, WORK_DEFERRED, WORK_COUNT };   /* the last two: RECOMP_GPU_ASYNC_PVRTC's per-frame CSV columns (sync_csv_open) */
static uint64_t sync_work[WORK_COUNT], sync_work_prev[WORK_COUNT], sync_work_frame[WORK_COUNT];
static int shader_preparing;
static void sync_work_add(int kind, uint64_t value) {
	if (!shader_preparing && sync_instr_on()) __atomic_add_fetch(&sync_work[kind], value, __ATOMIC_RELAXED);
}
/* RECOMP_HITCH_LOG=ms (display.c): a presented frame longer than that logs what the renderer did in it.
 * These count this frame's first-use work (a shader translated, cross-compiled and compiled; a pipeline
 * created; a texture uploaded) and its waits (a target download, a readback, a ring wrap), snapshotted
 * at present (gfx_gpu_last_frame_costs) */
static int hitch_log(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_HITCH_LOG"); v = e && *e && atoi(e) > 0; } return v; }
static int gpu_stats_on(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_GPU_STATS") != 0; return v; }   /* (RECOMP_GPU_STATS=1: the verbose per-frame stats lines; one consumer of the frame counters, like the hitch log) */
static uint32_t n_pipe_builds, n_tgt_downloads, n_readback_waits, n_ring_waits;
static uint64_t t_pipe_build, t_tgt_download, t_readback_wait, t_ring_wait, t_shader_xlate, t_shader_msl, t_shader_compile, t_vfetch_max;
static uint32_t n_shader_cached;   /* shaders whose MSL came from the cache this frame (msl_cache_get) */
static GfxGpuFrameCosts last_costs;
void gfx_gpu_last_frame_costs(GfxGpuFrameCosts *out) { *out = last_costs; }
#define VRING_WORDS (16u << 20)   /* the vertex ring: 64 MB of PA records, several frames' worth */
static SDL_GPUBuffer *vring; static SDL_GPUTransferBuffer *vring_xfer; static uint32_t vring_pos, vring_capacity;   /* in words */
#define IRING_WORDS (4u << 20)    /* the index ring: 16 MB of 32-bit indices */
static SDL_GPUBuffer *iring; static SDL_GPUTransferBuffer *iring_xfer; static uint32_t iring_pos, iring_capacity;
/* the LDST window ring: the 64 KB guest-memory windows a vertex program's LDSTs read through (storage buffer 1,
 * usse_spirv.h's USSE_LDST_WINDOW), placed at any word offset (the draw's window table carries it). It replaced a
 * GPU buffer and a transfer buffer created, filled and released for every such draw: free on Metal, 8 ms of
 * Uncharted's render thread a frame on Vulkan (an RTX 5070 Ti at 42-46 fps, CPU-bound) */
/* All four editions share a renderer title. Use it for lifetime guards,
 * and require the specific tested game and update for compact paths. */
static int codbod_stream_family(void) {
	const char *title = getenv("RECOMP_TITLE");
	return title && !strcmp(title, "PCSB00232");
}
static int compact_game_streams(void) {
	const char *edition = getenv("RECOMP_CODBOD_EDITION");
	const char *base = getenv("RECOMP_CODBOD_BASE");
	return codbod_stream_family() && edition && !strcmp(edition, "PCSB00232") &&
	       !base;
}
static uint32_t wring_words(void) {
	static uint32_t words;
	if (!words) {
		const char *v = getenv("RECOMP_CODBOD_LDST_RING_MIB");
		const int compact = compact_game_streams() && (!v || !strcmp(v, "16"));
		words = compact ? (4u << 20) : (8u << 20);
		fprintf(stderr, "    gpu: LDST ring %u MiB per buffer\n", words >> 18);
	}
	return words;
}
static SDL_GPUBuffer *wring; static SDL_GPUTransferBuffer *wring_xfer; static uint32_t wring_pos;   /* in words */
static uint32_t bw_lo = ~0u, bw_hi, bwr_lo = ~0u, bwr_hi;   /* the pending batch's window words: written this batch (its one upload), and referenced (its fence) */
static uint32_t n_ldst_new, n_ldst_reused;   /* this frame's windows placed / reused */
static int no_indexed(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_GPU_NO_INDEXED") != 0; return v; }   /* RECOMP_GPU_NO_INDEXED=1: one record per index, as before */
static uint64_t t_up_decode, t_up_xfer, t_up_submit;   /* (RECOMP_GPU_STATS) the texture uploads' decode, transfer buffers (create, map, copy), command buffer (acquire, submit, release) */
/* RECOMP_GPU_ASYNC_PVRTC: the present's synchronous texture-upload time, capped at TEX_UP_BUDGET_US by
 * tex_up_defer (the uploads past it defer to the next bind cycle, their PVRTC decodes kicked off-thread).
 * plat_now_us and not us_now: the budget must not go inert when the timers are off -- the gate stands on
 * its own (uploads cost two clock reads each, not the per-draw ~20 us_now() was kept away from). */
#define TEX_UP_BUDGET_US 6000   /* the measured Op2 frame spent 39.7 ms across 147 texture uploads */
static uint64_t tex_up_spent;
static uint64_t t_vfetch, t_texhash, t_texup, t_tsync, t_view, t_submit, t_shader, t_pipe, t_bind, t_setup, t_vbuf, t_pass, t_total, t_map, t_acq, t_scene_sync;
static void texture_upload_timing(uint64_t started) {
	const uint64_t elapsed = us_now() - started;
	t_texup += elapsed;
	sync_work_add(WORK_TEXTURE, 1);
	sync_work_add(WORK_TEXTURE_US, elapsed);
}
static uint64_t write_clock;   /* bumps whenever a GPU target or depth surface gets new content: views (see target_view) follow it */
#ifdef RECOMP_SPIRV_CROSS
#include <spirv_cross/spirv_cross_c.h>
#endif
/* the scene's draws are recorded and submitted together (see "the draw batch" below); anything that
 * reads or rewrites what a recorded draw writes or samples flushes them first */
static void batch_flush(const char *why);
static void build_wait(const int *pending);   /* (the build workers, below: batch_flush waits for the pipelines its draws were recorded with) */
static void vis_complete(int wait); static void vis_download(void); static int vis_pending(void); static int vis_pending_set(void);   /* (the visibility test, with gfx_gpu_draw) */
static SDL_GPUBuffer *qbuf; static SDL_GPUTransferBuffer *qzero;   /* its counters, and zeros to reset them from */
static int batch_flushing;   /* inside batch_flush: it must not run again from anything it calls (view_pipeline_for's eviction) */
/* the fences of the scene command buffers still in flight (every flush submits with one): a ring
 * wrap waits for THESE, never for the whole device. SDL_WaitForGPUIdle froze Unit 13's armory
 * scene: it waits inside SDL's renderer lock while the window thread sits in
 * SDL_WaitAndAcquireGPUSwapchainTexture holding the same lock for a drawable that only the next
 * present can free -- and present was waiting on the renderer lock for this draw. */
static SDL_GPUDevice *gpu(void);
#define RING_FENCES 64
typedef struct { SDL_GPUFence *f; uint32_t vlo, vhi, ilo, ihi, wlo, whi; uint64_t vlap, ilap, wlap; } RingFence;   /* the words [lo, hi) of each ring its draws' records occupy, and in which lap of that ring */
static RingFence ring_fences[RING_FENCES]; static int n_ring_fences;
static uint64_t vring_lap, iring_lap, wring_lap;   /* each ring's lap: bumped at its wrap */
/* Once a transfer has been placed, its upload and its readers can be
 * in different submissions. Preserve the early registration and add
 * any ranges read by the new batch if binding split the two. */
static void ring_reference_windows(const uint32_t win[][4], int n) {
	for (int k = 0; k < n; ++k) {
		const uint32_t first = win[k][2], end = first + win[k][1] / 4;
		if (first < bwr_lo) bwr_lo = first;
		if (end > bwr_hi) bwr_hi = end;
	}
}
/* An untracked submission cannot safely be retried or retired. Stop
 * before reusing any of its vertex, index or animation data. Never
 * wait for device idle here, since the renderer can hold a lock. */
static void ring_check(int ok, const char *why) {
	if (ok) return;
	const char *error = SDL_GetError();
	fprintf(stderr, "gpu: cannot ensure stream lifetime (%s): %s\n", why, error ? error : "");
	fflush(stderr);
	_Exit(error && strstr(error, "VK_ERROR_DEVICE_LOST") ? 74 : 75);
}
static SDL_GPUCommandBuffer *ring_acquire(void) {
	SDL_ClearError();
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
	if (cmd) return cmd;
	/* Nothing has been recorded yet. One retry for a transient failure.
	 * A lost device cannot recover. Never resubmit an issued command. */
	const char *error = SDL_GetError();
	ring_check(!error || !strstr(error, "VK_ERROR_DEVICE_LOST"), "acquire");
	SDL_ClearError();
	cmd = SDL_AcquireGPUCommandBuffer(gpu());
	ring_check(cmd != NULL, "acquire");
	return cmd;
}
static void ring_wait_checked(SDL_GPUFence *fence, const char *why) {
	ring_check(fence != NULL, why);
	if (SDL_WaitForGPUFences(gpu(), true, &fence, 1)) return;
	const char *error = SDL_GetError();
	ring_check(!error || !strstr(error, "VK_ERROR_DEVICE_LOST"), why);
	if (SDL_QueryGPUFence(gpu(), fence)) return;
	ring_check(SDL_WaitForGPUFences(gpu(), true, &fence, 1), why);
}
static void ring_fence_add(SDL_GPUFence *f, uint32_t vlo, uint32_t vhi, uint32_t ilo, uint32_t ihi, uint32_t wlo, uint32_t whi) {
	ring_check(f != NULL, "submit");
	/* Stop at the first incomplete submission. Later completions can
	 * safely stay tracked until the next pass or a range-specific wait. */
	int k = 0;
	while (k < n_ring_fences && SDL_QueryGPUFence(gpu(), ring_fences[k].f)) {
		SDL_ReleaseGPUFence(gpu(), ring_fences[k].f);
		++k;
	}
	if (k) {
		n_ring_fences -= k;
		memmove(ring_fences, ring_fences + k, sizeof ring_fences[0] * (size_t)n_ring_fences);
	}
	if (n_ring_fences == RING_FENCES) { uint64_t tw = sync_t0(); ring_wait_checked(ring_fences[0].f, "retire"); sync_wait_end(SYNC_RING, tw); SDL_ReleaseGPUFence(gpu(), ring_fences[0].f); memmove(ring_fences, ring_fences + 1, sizeof ring_fences[0] * (size_t)--n_ring_fences); }
	ring_fences[n_ring_fences++] = (RingFence){ f, vlo, vhi, ilo, ihi, wlo, whi, vring_lap, iring_lap, wring_lap };
}
/* Before the CPU writes words [pos, pos+n) of the vertex (ring 0), index (ring 1) or LDST window (ring 2) ring: wait for the scene
 * command buffers of an EARLIER lap whose records are still there -- the previous lap's draws over that
 * region, three or four frames old and long finished, so this almost never waits. The rule before waited at
 * every wrap for every fence in flight, i.e. for the GPU to finish everything submitted so far, the scenes
 * of the frame being recorded included: 1-37 ms of render-thread stall every few frames at 60 fps (the
 * hitch log's "ring waits"). RECOMP_GPU_RING_WAIT_ALL=1: that rule, for comparison. */
static void ring_wait_region(int ring, uint32_t pos, uint32_t n, int at_wrap) {
	static int all = -1; if (all < 0) all = getenv("RECOMP_GPU_RING_WAIT_ALL") != 0;
	if (all && !at_wrap) return;
	uint64_t lap = ring == 2 ? wring_lap : ring ? iring_lap : vring_lap;
	/* Submissions are kept in order and each lap only advances.
	 * With no older laps outstanding, a forward write cannot overlap. */
	if (!n_ring_fences) return;
	const RingFence *oldest = &ring_fences[0];
	if (!all && (ring == 2 ? oldest->wlap : ring ? oldest->ilap : oldest->vlap) == lap) return;
	int k = 0;
	for (int i = 0; i < n_ring_fences; i++) {
		RingFence *r = &ring_fences[i];
		uint64_t rlap = ring == 2 ? r->wlap : ring ? r->ilap : r->vlap; uint32_t lo = ring == 2 ? r->wlo : ring ? r->ilo : r->vlo, hi = ring == 2 ? r->whi : ring ? r->ihi : r->vhi;
		if (all || (rlap < lap && lo < hi && lo < pos + n && hi > pos)) {
			uint64_t t0 = us_now(); ring_wait_checked(r->f, "overlap"); t_ring_wait += us_now() - t0; n_ring_waits++; sync_wait_end(SYNC_RING, t0);
			SDL_ReleaseGPUFence(gpu(), r->f);
		} else ring_fences[k++] = *r;
	}
	n_ring_fences = k;
}
static void batch_retire(SDL_GPUTexture *tex, const char *why);   /* tex is about to be rewritten or released: pending draws that bind it go first */
static int batch_uses(SDL_GPUTexture *tex);

extern void *window_gpu_device(void);   /* window.c */
extern void *window_handle(void);
extern void window_present(uint32_t base, uint32_t w, uint32_t h, uint32_t pitch);

#ifdef RECOMP_SPIRV_CROSS
/* Metal: SDL_GPU doesn't take SPIR-V there, so cross-compile to MSL once per shader at creation
 * time (build.sh only links spirv-cross on Mac -- Vulkan on Linux/Windows takes our SPIR-V as-is,
 * see make_shader). Returns a malloc'd, NUL-terminated MSL source string (*out_len includes the
 * NUL, matching what SDL_CreateGPUShader's code_size wants for MSL source), or 0 on failure.
 *
 * SDL3's Metal backend binds resources by FIXED slot (see SDL_CreateGPUShader's own doc comment):
 * uniform buffers first, at [[buffer(0..)]], then storage buffers right after; sampled textures
 * at [[texture(0..)]] with samplers at the matching [[sampler(0..)]]. spirv-cross's *default* MSL
 * numbering instead renumbers resources in declaration order AFTER dead-code-eliminating anything
 * unused -- a vertex program that happens not to read its SA uniform buffer (common: plenty of
 * simple vertex shaders only touch PA) gets its uniform buffer dropped from the function signature
 * entirely, which shifts its storage buffer down to [[buffer(0)]] -- but SDL_GPU still binds the
 * storage buffer at [[buffer(1)]] (since it was TOLD this shader has 1 uniform buffer), so the
 * shader reads from the wrong slot. This produced a real, silent bug here: gl_Position computed
 * from garbage, no error anywhere, caught only by bisecting with a hand-written MSL shader (see
 * RECOMP_GPU_DEBUG_FLAT) down to inspecting the actual generated MSL's parameter list. Pinning
 * every resource's MSL index explicitly (ignoring whether spirv-cross would otherwise elide it)
 * fixes this regardless of which resources a given program happens to use. */
static int hitch_log(void);
static uint64_t us_now(void);
static void *spirv_cross_to_msl(const uint32_t *words, uint32_t nwords, int is_fragment, int nsmp, int nsbuf, int nub, size_t *out_len) {   /* nub: uniform buffers (2: a motion variant's, usse_spirv_set_motion) */   /* nsbuf: vertex storage buffers (PA input, LDST windows) */
	uint64_t tq0 = us_now();
	spvc_context ctx; spvc_context_create(&ctx);
	spvc_parsed_ir ir;
	if (spvc_context_parse_spirv(ctx, words, nwords, &ir) != SPVC_SUCCESS) {
		fprintf(stderr, "    gpu: spirv-cross parse: %s\n", spvc_context_get_last_error_string(ctx)); spvc_context_destroy(ctx); return 0;
	}
	spvc_compiler comp;
	if (spvc_context_create_compiler(ctx, SPVC_BACKEND_MSL, ir, SPVC_CAPTURE_MODE_TAKE_OWNERSHIP, &comp) != SPVC_SUCCESS) {
		fprintf(stderr, "    gpu: spirv-cross create_compiler: %s\n", spvc_context_get_last_error_string(ctx)); spvc_context_destroy(ctx); return 0;
	}
	uint64_t tq1 = us_now();
	spvc_compiler_options opts; spvc_compiler_create_compiler_options(comp, &opts);
	/* MSL 2.3 (the platform stays macOS): framebuffer fetch -- a fragment module's input attachment (fetch mode 2,
	 * see fetch_mode) becomes a `float4 ... [[color(0)]]` input read from tile memory -- is refused by spirv-cross
	 * on macOS below it. The version is part of every shader's generated source: MSL_CACHE_MAGIC bumps with it */
	spvc_compiler_options_set_uint(opts, SPVC_COMPILER_OPTION_MSL_VERSION, SPVC_MAKE_MSL_VERSION(2, 3, 0));
	spvc_compiler_options_set_bool(opts, SPVC_COMPILER_OPTION_MSL_FRAMEBUFFER_FETCH_SUBPASS, SPVC_TRUE);
	spvc_compiler_install_compiler_options(comp, opts);
	SpvExecutionModel stage = is_fragment ? SpvExecutionModelFragment : SpvExecutionModelVertex;
	/* uniform buffer (SA): set 1 (vertex) or 3 (fragment), binding 0 -> MSL buffer 0, always */
	{ spvc_msl_resource_binding_2 b; spvc_msl_resource_binding_init_2(&b);
		b.stage = stage; b.desc_set = is_fragment ? 3 : 1; b.binding = 0; b.count = 1; b.msl_buffer = 0;
		spvc_compiler_msl_add_resource_binding_2(comp, &b); }
	if (nub > 1) {   /* the motion variant's previous-frame SA: set 1, binding 1 -> MSL buffer 1 (SDL's order: the uniform buffers, then the storage buffers) */
		spvc_msl_resource_binding_2 b; spvc_msl_resource_binding_init_2(&b);
		b.stage = stage; b.desc_set = 1; b.binding = 1; b.count = 1; b.msl_buffer = 1;
		spvc_compiler_msl_add_resource_binding_2(comp, &b); }
	for (int k = 0; !is_fragment && k < nsbuf; k++) {   /* vertex storage buffers: set 0, binding nsmp+k (after its textures) -> MSL buffer 1+k (right after the uniform buffer): the PA input, then the LDST windows */
		spvc_msl_resource_binding_2 b; spvc_msl_resource_binding_init_2(&b);
		b.stage = stage; b.desc_set = 0; b.binding = (unsigned)(nsmp + k); b.count = 1; b.msl_buffer = (unsigned)(nub + k);
		spvc_compiler_msl_add_resource_binding_2(comp, &b);
	}
	for (int i = 0; i < nsmp; i++) {   /* sampled textures: set 2 (vertex: 0), binding i -> MSL texture/sampler i (a fetch-mode-2 module's input attachment is not a resource: no binding) */
		spvc_msl_resource_binding_2 b; spvc_msl_resource_binding_init_2(&b);
		b.stage = stage; b.desc_set = is_fragment ? 2 : 0; b.binding = (unsigned)i; b.count = 1; b.msl_texture = (unsigned)i; b.msl_sampler = (unsigned)i;
		spvc_compiler_msl_add_resource_binding_2(comp, &b);
	}
	const char *src;
	if (spvc_compiler_compile(comp, &src) != SPVC_SUCCESS) {
		fprintf(stderr, "    gpu: spirv-cross compile: %s\n", spvc_context_get_last_error_string(ctx)); spvc_context_destroy(ctx); return 0;
	}
	size_t len = strlen(src);
	uint64_t tq2 = us_now();
	if (hitch_log()) fprintf(stderr, "    gpu hitch:   spirv-cross: %u SPIR-V words -> %zu bytes of MSL: parse+compiler %.2f ms, compile %.2f ms\n", nwords, len, (tq1 - tq0) / 1e3, (tq2 - tq1) / 1e3);
	char *out = malloc(len + 1); memcpy(out, src, len + 1);
	*out_len = len + 1;
	spvc_context_destroy(ctx);
	return out;
}
#endif

#ifdef RECOMP_SPIRV_CROSS
/* ---- the MSL cache (RECOMP_SHADER_CACHE=dir; default "shader_cache" in the working directory, next to
 * settings.ini; 0 = off). spirv-cross's SPIR-V -> MSL translation above costs 1-19 ms per program on this
 * Mac (median 1.4 ms; the game's big fragment programs are 30-57K SPIR-V words -> 100-200 KB of MSL) and
 * runs on the render thread at the program's first draw: entering a Unit 13 level built ~100 shaders (300
 * ms, a visible freeze) and a new effect or enemy mid-level a few more, 2-20 ms each -- a dropped frame or
 * two at 60 fps. Metal's own compile of the MSL is cached by the OS already (0.02-0.1 ms here on a repeat
 * run); this caches the step before it, so a repeat run builds a shader in ~0.1 ms. One file per shader,
 * named by a 64-bit hash of the SPIR-V words and the binding parameters, holding the SPIR-V itself
 * (compared whole on a hit: nothing rests on the hash) and the MSL; a miss translates and writes the file
 * whole, then renames it into place (two game processes may share the directory). The SPIR-V is the key,
 * so a translator change (usse_spirv.c) misses, never mis-hits; a change to the binding scheme in
 * spirv_cross_to_msl must bump MSL_CACHE_MAGIC. */
static uint64_t hash_bytes(const void *p, size_t n);   /* (textures, below) */
static const char *msl_salt(void) { const char *e = getenv("RECOMP_GPU_SALT_MSL"); return e && *e ? e : 0; }   /* (make_shader's measurement: no archive under it) */
#ifdef RECOMP_MTL_ARCHIVE
static int mtl_archive_on;   /* this machine's archive of Metal's compiles is open (mtl_archive.m) */
static uint32_t n_shader_libs, n_view_libs;   /* shaders and view variants made from their kept library */
#endif
static const char *msl_cache_dir(void) {
	static const char *d = (const char *)1;
	if (d == (const char *)1) {
		const char *e = getenv("RECOMP_SHADER_CACHE");
		d = e ? (*e && strcmp(e, "0") ? e : 0) : "shader_cache";
		if (d && mkdir(d, 0755) && errno != EEXIST) { fprintf(stderr, "    gpu: shader cache: cannot create %s (%s): translating every shader\n", d, strerror(errno)); d = 0; }
	}
	return d;
}
typedef struct { char magic[8]; uint32_t nwords, is_fragment, nsmp, nsbuf, msl_len, lib_len; } MslCacheHeader;   /* then the SPIR-V words, then msl_len bytes of MSL (its NUL included), then lib_len bytes of library block (0: none) */
#define MSL_CACHE_MAGIC "VRMSL002"   /* 002: MSL 2.3 + framebuffer-fetch subpasses (spirv_cross_to_msl) */
/* the library block (mtl_archive.m, RECOMP_MTL_ARCHIVE builds): Metal's own compile of the MSL above, from a pipeline this
 * machine made -- "LIB1", u32 entry length, the entry's name, u32 n, n bytes of library. A file without one (older, or
 * from a build without the archive) reads as before */
typedef struct { void *air; size_t n; char entry[64]; } MslLib;
static uint64_t msl_cache_key(const uint32_t *words, uint32_t nwords, int is_fragment, int nsmp, int nsbuf) {
	return hash_bytes(words, 4 * (size_t)nwords) ^ ((uint64_t)(uint32_t)is_fragment << 56) ^ ((uint64_t)(uint32_t)nsmp << 48) ^ ((uint64_t)(uint32_t)nsbuf << 40);
}
static void msl_cache_path(char *path, size_t n, uint64_t key) { snprintf(path, n, "%s/%016llx.msl", msl_cache_dir(), (unsigned long long)key); }
static int msl_lib_read(FILE *f, uint32_t len, MslLib *lib) {   /* (f just past the MSL) */
	uint8_t hd[8]; uint32_t el, n;
	if (len < 12 || fread(hd, 1, 8, f) != 8 || memcmp(hd, "LIB1", 4) || (memcpy(&el, hd + 4, 4), el == 0 || el >= sizeof lib->entry || 12 + el > len)) return 0;
	if (fread(lib->entry, 1, el, f) != el || fread(&n, 4, 1, f) != 1 || 12 + (size_t)el + n != len) return 0;
	lib->entry[el] = 0;
	if (!(lib->air = malloc(n)) || fread(lib->air, 1, n, f) != n) { free(lib->air); lib->air = 0; return 0; }
	lib->n = n;
	return 1;
}
static void *msl_cache_get(uint64_t key, const uint32_t *words, uint32_t nwords, int is_fragment, int nsmp, int nsbuf, size_t *out_len, MslLib *lib) {   /* lib: its library block too, if it has one */
	if (!msl_cache_dir()) return 0;
	char path[1024]; msl_cache_path(path, sizeof path, key);
	FILE *f = fopen(path, "rb"); if (!f) return 0;
	MslCacheHeader h; void *out = 0; uint32_t *w = 0;
	if (fread(&h, sizeof h, 1, f) == 1 && !memcmp(h.magic, MSL_CACHE_MAGIC, 8) && h.nwords == nwords && h.is_fragment == (uint32_t)is_fragment && h.nsmp == (uint32_t)nsmp && h.nsbuf == (uint32_t)nsbuf && h.msl_len > 0 && h.msl_len < (64u << 20)) {
		w = malloc(4 * (size_t)nwords); out = malloc(h.msl_len);
		if (w && out && fread(w, 4, nwords, f) == nwords && !memcmp(w, words, 4 * (size_t)nwords) && fread(out, 1, h.msl_len, f) == h.msl_len && ((char *)out)[h.msl_len - 1] == 0) {
			*out_len = h.msl_len;
			if (lib && h.lib_len && h.lib_len < (64u << 20)) msl_lib_read(f, h.lib_len, lib);
		}
		else { free(out); out = 0; }
	}
	free(w); fclose(f);
	return out;
}
static int msl_cache_put(uint64_t key, const uint32_t *words, uint32_t nwords, int is_fragment, int nsmp, int nsbuf, const void *msl, size_t len) {   /* 1: the file is there */
	if (!msl_cache_dir() || !len) return 0;
	char path[1024], tmp[1100]; msl_cache_path(path, sizeof path, key);
	snprintf(tmp, sizeof tmp, "%s.%d.tmp", path, (int)getpid());
	FILE *f = fopen(tmp, "wb");
	if (!f) { static int said; if (!said++) fprintf(stderr, "    gpu: shader cache: cannot write %s (%s)\n", tmp, strerror(errno)); return 0; }
	MslCacheHeader h = { {0}, nwords, (uint32_t)is_fragment, (uint32_t)nsmp, (uint32_t)nsbuf, (uint32_t)len, 0 }; memcpy(h.magic, MSL_CACHE_MAGIC, 8);
	int ok = fwrite(&h, sizeof h, 1, f) == 1 && fwrite(words, 4, nwords, f) == nwords && fwrite(msl, 1, len, f) == len;
	ok = !fclose(f) && ok;
	if (!ok || rename(tmp, path)) { unlink(tmp); return 0; }
	return 1;
}
#ifdef RECOMP_MTL_ARCHIVE
/* libraries of MSL the renderer writes itself (the view variants: hundreds, made as the game reads its targets in new
 * ways): <shader cache>/metal_text/<key>.lib, an .msl file's library block alone, by a hash of the text and its entry
 * (TEXT_KEY set, which mtl_archive.m hands back to msl_lib_store) */
#define TEXT_KEY (1ull << 63)
static uint64_t text_key(const char *msl, const char *entry) {
	uint64_t h = 1469598103934665603ULL;
	for (const char *p = msl; *p; p++) { h ^= (uint8_t)*p; h *= 1099511628211ULL; }
	h ^= 0xff; h *= 1099511628211ULL;
	for (const char *p = entry; *p; p++) { h ^= (uint8_t)*p; h *= 1099511628211ULL; }
	return h | TEXT_KEY;
}
static void text_lib_path(char *path, size_t n, uint64_t key) { snprintf(path, n, "%s/metal_text/%016llx.lib", msl_cache_dir(), (unsigned long long)key); }
static int text_lib_get(uint64_t key, MslLib *lib) {
	if (!msl_cache_dir()) return 0;
	char path[1024]; text_lib_path(path, sizeof path, key);
	FILE *f = fopen(path, "rb"); if (!f) return 0;
	fseek(f, 0, SEEK_END); const long len = ftell(f); fseek(f, 0, SEEK_SET);
	const int ok = len > 12 && len < (64L << 20) && msl_lib_read(f, (uint32_t)len, lib);
	fclose(f);
	return ok;
}
/* mtl_archive.m: a shader's library, from a pipeline this machine made, into its file (rewritten whole, then renamed into
 * place: another game process may be reading it) */
static void msl_lib_store(uint64_t key, int is_fragment, const char *entry, const void *air, size_t n) {
	char path[1024], tmp[1100];
	if (key & TEXT_KEY) {   /* (a view variant's: a file of its own) */
		char dir[1024]; snprintf(dir, sizeof dir, "%s/metal_text", msl_cache_dir()); mkdir(dir, 0755);
		text_lib_path(path, sizeof path, key); snprintf(tmp, sizeof tmp, "%s.%d.tmp", path, (int)getpid());
		const uint32_t el = (uint32_t)strlen(entry), an = (uint32_t)n;
		FILE *f = el && el < 64 && n < (64u << 20) ? fopen(tmp, "wb") : 0; if (!f) return;
		int ok = fwrite("LIB1", 1, 4, f) == 4 && fwrite(&el, 4, 1, f) == 1 && fwrite(entry, 1, el, f) == el && fwrite(&an, 4, 1, f) == 1 && fwrite(air, 1, n, f) == n;
		ok = !fclose(f) && ok;
		if (!ok || rename(tmp, path)) unlink(tmp);
		(void)is_fragment; return;
	}
	msl_cache_path(path, sizeof path, key);
	FILE *f = fopen(path, "rb"); if (!f) return;
	MslCacheHeader h; uint8_t *body = 0; size_t bl = 0;
	if (fread(&h, sizeof h, 1, f) == 1 && !memcmp(h.magic, MSL_CACHE_MAGIC, 8) && h.is_fragment == (uint32_t)is_fragment && h.msl_len > 0 && h.msl_len < (64u << 20) && h.nwords < (16u << 20)) {
		bl = 4 * (size_t)h.nwords + h.msl_len;
		if ((body = malloc(bl)) && fread(body, 1, bl, f) != bl) { free(body); body = 0; }
	}
	fclose(f);
	const uint32_t el = (uint32_t)strlen(entry), an = (uint32_t)n;
	if (!body || !el || el >= 64 || n >= (64u << 20)) { free(body); return; }
	h.lib_len = 12 + el + an;
	snprintf(tmp, sizeof tmp, "%s.%d.lib.tmp", path, (int)getpid());
	if (!(f = fopen(tmp, "wb"))) { free(body); return; }
	int ok = fwrite(&h, sizeof h, 1, f) == 1 && fwrite(body, 1, bl, f) == bl && fwrite("LIB1", 1, 4, f) == 4 && fwrite(&el, 4, 1, f) == 1 && fwrite(entry, 1, el, f) == el && fwrite(&an, 4, 1, f) == 1 && fwrite(air, 1, n, f) == n;
	ok = !fclose(f) && ok;
	if (!ok || rename(tmp, path)) unlink(tmp);
	free(body);
}
#endif
#endif
static SDL_GPUDevice *gpu(void) { return (SDL_GPUDevice *)window_gpu_device(); }
/* the GPU device (window.c, gfxreplay.c): SDL picks the backend. Vulkan is asked for fragmentStoresAndAtomics as well (the
 * visibility tests count in a buffer from a fragment shader, which SDL_GPU otherwise binds for reading only; Metal writes it as
 * it is), and for robustBufferAccess: a shader reading past the end of a buffer gets zeros instead of a GPU fault. Metal shrugs
 * such reads off; on the RTX laptop under Windows two sessions ended with the driver resetting the GPU (nvlddmkm event 153,
 * VK_ERROR_DEVICE_LOST: Killzone crashed, Unit 13 froze, 2026-10-23). A device without the features is made without them,
 * the tests then off. */
static int vk_fragment_stores;   /* a Vulkan device with fragmentStoresAndAtomics */
static int codbod_clip_jitter;
static int codbod_fsr_mode(void);
void *gfx_gpu_create_device(void) {
	SDL_GPUDevice *d = 0;
#ifndef __APPLE__   /* (on Apple, Metal: SDL could otherwise find MoltenVK) */
	if (!getenv("SDL_GPU_DRIVER") || !strcmp(getenv("SDL_GPU_DRIVER"), "vulkan")) {
		uint32_t vk10[55] = {0}; vk10[0] = 1; vk10[26] = 1;   /* VkPhysicalDeviceFeatures, 55 VkBool32 in the spec's order: [0] robustBufferAccess, [26] fragmentStoresAndAtomics */
		SDL_GPUVulkanOptions vo = {0}; vo.vulkan_api_version = 1u << 22; vo.vulkan_10_physical_device_features = vk10;   /* (VK_MAKE_VERSION(1, 0, 0): SDL's own default) */
		SDL_PropertiesID p = SDL_CreateProperties();
		SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_SPIRV_BOOLEAN, true);
		SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_DEBUGMODE_BOOLEAN, getenv("RECOMP_GPU_DEBUG_SDL") != 0);   /* (off, as SDL_CreateGPUDevice's was; RECOMP_GPU_DEBUG_SDL=1: SDL's checks -- they stop at an integer-format texture made for sampling, the stencil preload's) */
		SDL_SetStringProperty(p, SDL_PROP_GPU_DEVICE_CREATE_NAME_STRING, "vulkan");
		{ const char *lp = getenv("RECOMP_GPU_LOW_POWER"); if (lp && *lp && *lp != '0') SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_PREFERLOWPOWER_BOOLEAN, true); }   /* (RECOMP_GPU_LOW_POWER=1: SDL picks an integrated GPU where there's one beside a discrete one: a laptop's Radeon, for testing) */
        SDL_SetPointerProperty(p, SDL_PROP_GPU_DEVICE_CREATE_VULKAN_OPTIONS_POINTER, &vo);
		d = SDL_CreateGPUDeviceWithProperties(p);
		SDL_DestroyProperties(p);
		vk_fragment_stores = d != 0;
	}
#endif
#ifdef __APPLE__
	if (!d) d = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_MSL | SDL_GPU_SHADERFORMAT_METALLIB, false, 0);   /* (METALLIB: a shader's library from this machine's archive, mtl_archive.m) */
#else
	if (!d) d = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_MSL, false, 0);
#endif
#ifdef RECOMP_MTL_ARCHIVE
	if (d && (SDL_GetGPUShaderFormats(d) & SDL_GPU_SHADERFORMAT_METALLIB) && msl_cache_dir() && !msl_salt()) mtl_archive_on = mtl_archive_open(msl_cache_dir(), msl_lib_store);
#endif
	if (d) {
		const char *driver = SDL_GetGPUDeviceDriver(d);
		const char *name = SDL_GetStringProperty(SDL_GetGPUDeviceProperties(d), SDL_PROP_GPU_DEVICE_NAME_STRING, "?");
#ifdef _WIN32
		/* Even a -0.001 px viewport origin can drop the last column/row
		 * on Radeon Vulkan. Pick a single translation mode before warming
		 * pipelines, without changing shader keys in other configurations. */
		codbod_clip_jitter = driver && !strcmp(driver, "vulkan") && name && strstr(name, "AMD Radeon") && codbod_fsr_mode();
		usse_spirv_set_clip_jitter(codbod_clip_jitter);
#endif
		fprintf(stderr, "    gpu: %s device %s%s\n", driver, name, vk_fragment_stores ? " (robustBufferAccess, fragmentStoresAndAtomics on)" : "");
		if (codbod_clip_jitter) fprintf(stderr, "    CoD FSR: clip-space raster jitter\n");
	}
	return d;
}
/* D24_UNORM_S8_UINT isn't supported on Metal/Apple Silicon (no 24-bit depth format at all there);
 * query what the device actually supports instead of hardcoding one -- D32_FLOAT_S8_UINT is the
 * common combined depth-stencil fallback. */
static SDL_GPUTextureFormat depth_format(void) {
	static SDL_GPUTextureFormat f; static int have;
	if (!have) {
		have = 1;
		f = SDL_GPUTextureSupportsFormat(gpu(), SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT, SDL_GPU_TEXTURETYPE_2D, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET)
		    ? SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT : SDL_GPU_TEXTUREFORMAT_D32_FLOAT_S8_UINT;
	}
	return f;
}
static uint32_t index_at(const GfxDraw *d, uint32_t i) { return d->index_format ? RD32(d->indices + 4 * i) : RD16(d->indices + 2 * i); }

/* ---------------------------------------------------------------- shader modules, per translated program */
typedef struct { uint32_t addr, hash, hash2; int kind; uint32_t cube_mask, snap_mask; int pa_words; SDL_GPUShader *shader;   /* hash: the program's content; hash2: the vertex program's for a fragment shader (its varyings) */ int ok, pending; int smp_units[16]; int nsmp; int fetch; int ldst_sa[8], nldst;
	uint32_t layout_hash; int pcf_unit, pcf, points, fzero, motion; int hnext; int low, prebuilt; uint64_t spv_hash, rid; int warm, wrefs, pred; uint64_t wkey; uint64_t lib_key; int on_disk; SDL_GPUShader *packed[3]; unsigned packed_bits; } ShaderEntry;   /* lib_key: its MSL cache file's, while that has no library yet (its first pipeline keeps one: mtl_archive.m); on_disk: that file is kept (not a predicted shader's) */   /* warm: a warm-up build's (outside the table: built, then released once wrefs reaches 0), wkey its key in warm.txt; low: queued behind every build a draw waits for (a shader recipe's prebuild; cleared when a draw wants it: bq_promote); prebuilt: made from a recipe, no draw has used it yet; spv_hash: its module's words (RECOMP_SHADER_RECIPES_VERIFY); rid: its recipe's id (0 none) */   /* pending: a build worker is compiling shader (gpu_async); shader and ok are final once it reads 0 */   /* fzero: a FRAGCOLOR program's blend-unit variant, its usse_fragment_fb_blend class (usse_spirv_set_fetch_zero; fetch 3 or 4), 0 none */   /* points: the point-sprite variant (usse_spirv_set_points) */   /* pcf: the filtered-shadow taps the module was built with (shadow_filter), on pcf_unit */   /* layout_hash: a vertex program's fetch plan (vf_plan: the draw's attribute layout the module decodes itself), 0 for the PA-record variant and for fragment programs */   /* ldst_sa: SA words holding the guest pointers the vertex program's LDSTs read through (SpirvModule.ldst_sa) */   /* fetch: SpirvModule.frag_fetch -- 1 samples the framebuffer copy at binding nsmp, 2 reads it as a framebuffer-fetch input */   /* kind: the colour target's, for fragment programs (-1 vertex); cube_mask: which units are cube maps (baked into the module) */
/* the shader table: never evicted (pipelines point at their shaders); looked up through a hash of the program's content
 * hash and its vertex program's -- a linear search over a long session's ~1500 variants ran for every draw. 2048 entries
 * filled in a 10-minute Killzone session with render-scale changes (each scale adds snap variants) */
#define MAXSHADER 8192
#define SHADER_HASH 4096
static ShaderEntry shaders[MAXSHADER]; static int nshaders; static int shader_head[SHADER_HASH];   /* bucket heads: index + 1 */

static uint64_t hash_bytes(const void *p, size_t n);   /* (textures, below) *//* This is an alternative encoding of one prevalidated geometry program.
 * Keep the original module and all mandatory pipelines intact on failure. */
#define RAW_PROGRAM 0x1df28d4eu
#define RAW_RECIPE UINT64_C(0xe9b4bb97401c9ee9)
#define RAW_SOURCE UINT64_C(0x23b540026cc86783)
#define RAW_VARIANT UINT64_C(0xcab2e9a0f1cecbf1)
#define RAW_WORDS 12626u
static int exact_view_backend(void);
static int geometry_enabled(void) {
#if defined(_WIN32) && !defined(CASCADE_BASE)
	const char *v = getenv("RECOMP_CODBOD_RAW_HALF");
	return (!v || !strcmp(v,"1")) && compact_game_streams() && exact_view_backend() &&
	       !getenv("RECOMP_PROBE") && !getenv("RECOMP_GPU_DEBUG_FLAT");
#else
	return 0;
#endif
}
static int geometry_matches(const ShaderEntry *e) {
	return e && e->hash == RAW_PROGRAM && e->spv_hash == RAW_SOURCE &&
	       !e->hash2 && e->kind == 5 && !e->snap_mask && !e->cube_mask &&
	       !e->motion && !e->fetch && !e->nldst && !e->pcf && !e->points &&
	       !e->layout_hash && !e->pa_words && !e->warm && !e->pred &&
	       e->nsmp == 3 && e->smp_units[0] == 0 && e->smp_units[1] == 2 && e->smp_units[2] == 1;
}
static int geometry_valid(const SpirvModule *m) {
	return m && m->ok && m->words && m->nwords == RAW_WORDS &&
	       hash_bytes(m->words, RAW_WORDS * sizeof(uint32_t)) == RAW_VARIANT;
}

/* TEMP diagnostic (RECOMP_GPU_DEBUG_FLAT): a hand-written, known-good MSL pair bypassing the
 * translator entirely -- an oversized full-screen triangle (ignores the vertex buffer) and a flat
 * red fragment shader (ignores everything). If this renders, the pipeline/render-pass mechanics
 * are fine and the bug is in a translated shader's own math; if it doesn't, it's pipeline/pass
 * state. Declares none of the real resources (no storage buffer/samplers/uniforms). */
static const char *flat_msl =
	"#include <metal_stdlib>\nusing namespace metal;\n"
	"struct VOut { float4 position [[position]]; };\n"
	"vertex VOut main0(uint vid [[vertex_id]]) {\n"
	"  float2 p[3] = { float2(-1,1), float2(3,1), float2(-1,-3) };\n"
	"  VOut o; o.position = float4(p[vid], 0, 1); return o;\n"
	"}\n"
	"fragment float4 main0_frag(VOut in [[stage_in]]) { return float4(1,0,0,1); }\n"
	/* visualizes the real vertex shader's own location-0 varying directly, to tell an upstream
	 * (vertex-side) colour bug from a downstream (fragment-side) one */
	"struct VIn { float4 v0 [[user(locn0)]]; };\n"
	"fragment float4 main0_vis(VIn in [[stage_in]]) { return in.v0; }\n";

typedef struct { uint64_t msl_us, compile_us; int cached, no_disk; uint64_t lib_key; int on_disk, from_lib; } ShaderBuildTimes;   /* one make_shader call's (the t_shader_* totals are shared with the build workers); no_disk (in): the MSL isn't kept in the shader cache's files (a predicted shader's: the OS's cache is the point, and Killzone's ~10000 would be gigabytes) */
static SDL_GPUShader *make_shader(SpirvModule *m, int is_fragment, int nsmp, int nsbuf, uint32_t addr, ShaderBuildTimes *bt) {   /* nsbuf: vertex storage buffers (the PA input, plus the LDST windows); any thread (gpu_async) */
	SDL_GPUShaderFormat fmt = SDL_GetGPUShaderFormats(gpu());
	const void *code; size_t code_size; const char *entry = "main";
	const char *flatmode = getenv("RECOMP_GPU_DEBUG_FLAT");
	int flat = flatmode && (!strcmp(flatmode, "1") || !strcmp(flatmode, "both") || (is_fragment ? (!strcmp(flatmode, "frag") || !strcmp(flatmode, "vis")) : !strcmp(flatmode, "vert")));
	if (flat && (fmt & SDL_GPU_SHADERFORMAT_MSL)) {
		SDL_GPUShaderCreateInfo ci = {0};
		ci.code = (const Uint8 *)flat_msl; ci.code_size = strlen(flat_msl) + 1; ci.format = SDL_GPU_SHADERFORMAT_MSL;
		ci.entrypoint = !is_fragment ? "main0" : (flatmode && !strcmp(flatmode, "vis")) ? "main0_vis" : "main0_frag";
		ci.stage = is_fragment ? SDL_GPU_SHADERSTAGE_FRAGMENT : SDL_GPU_SHADERSTAGE_VERTEX;
		SDL_GPUShader *sh = SDL_CreateGPUShader(gpu(), &ci);
		if (!sh) fprintf(stderr, "    gpu: flat shader failed: %s\n", SDL_GetError());
		return sh;
	}
#ifdef RECOMP_SPIRV_CROSS
	size_t mlen = 0; void *msl = 0; MslLib lib = {0}; uint64_t key = 0;
	if (fmt & SDL_GPU_SHADERFORMAT_MSL) {
		uint64_t tx0 = us_now();
		key = msl_cache_key(m->words, m->nwords, is_fragment, nsmp, nsbuf);
#ifdef RECOMP_MTL_ARCHIVE
		MslLib *want_lib = mtl_archive_on ? &lib : 0;
#else
		MslLib *want_lib = 0;
#endif
		msl = msl_cache_get(key, m->words, m->nwords, is_fragment, nsmp, nsbuf, &mlen, want_lib);   /* the cache (above), else spirv-cross, and the cache remembers */
		if (msl) { bt->cached = 1; bt->on_disk = 1; __atomic_add_fetch(&n_shader_cached, 1, __ATOMIC_RELAXED); }
		else { msl = spirv_cross_to_msl(m->words, m->nwords, is_fragment, nsmp, nsbuf, m->motion ? 2 : 1, &mlen); if (msl && !bt->no_disk) bt->on_disk = msl_cache_put(key, m->words, m->nwords, is_fragment, nsmp, nsbuf, msl, mlen); }
		bt->msl_us = us_now() - tx0; __atomic_add_fetch(&t_shader_msl, bt->msl_us, __ATOMIC_RELAXED);
		if (!msl) return 0;
		/* RECOMP_GPU_DEBUG_DUMP=1: save each shader's cross-compiled MSL to /tmp/gpudump_<addr>_<stage>.metal
		 * (keyed by guest address, not a bare counter -- that's what made the earlier version of
		 * this useful for bisecting a real bug down to one specific program's generated source) */
		if (getenv("RECOMP_GPU_DEBUG_DUMP")) { char path[64]; snprintf(path, sizeof path, "/tmp/gpudump_%08x_%s.metal", addr, is_fragment ? "frag" : "vert");
			FILE *f = fopen(path, "wb"); if (f) { fwrite(msl, 1, mlen, f); fclose(f); } }
		{ const char *salt_tag = msl_salt(); const int salt = salt_tag != 0;   /* RECOMP_GPU_SALT_MSL=1 (measurement): a unique comment per shader, so the OS's Metal compiler cache never hits -- a first-ever compile; =<tag>: the same comment on every shader, a machine whose cache has seen none of them until a run with that tag (the warm-up's test) */
		  if (salt) { static unsigned n; char tag[96]; int tl = strcmp(salt_tag, "1") ? snprintf(tag, sizeof tag, "\n// salt %.60s\n", salt_tag) : snprintf(tag, sizeof tag, "\n// salt %d %u\n", (int)getpid(), __atomic_fetch_add(&n, 1, __ATOMIC_RELAXED)); char *m2 = realloc(msl, mlen + (size_t)tl); if (m2) { memcpy(m2 + mlen - 1, tag, (size_t)tl + 1); msl = m2; mlen += (size_t)tl; } } }
		code = msl; code_size = mlen; entry = "main0"; fmt = SDL_GPU_SHADERFORMAT_MSL;   /* spirv-cross's MSL entry point name; `fmt` must name exactly the one format being provided, not every format the device supports */
#ifdef RECOMP_MTL_ARCHIVE
		if (lib.air && !msl_salt()) { code = lib.air; code_size = lib.n; entry = lib.entry; fmt = SDL_GPU_SHADERFORMAT_METALLIB; bt->from_lib = 1; }   /* this machine compiled it before: its library, not the MSL (Metal's compile of it: ~70 ms cold) */
		else if (mtl_archive_on && bt->on_disk && !msl_salt()) bt->lib_key = key;   /* (its first pipeline keeps its library) */
#endif
	} else
#endif
	{ code = m->words; code_size = 4 * (size_t)m->nwords; fmt = SDL_GPU_SHADERFORMAT_SPIRV; }
	SDL_GPUShaderCreateInfo ci = {0};
	ci.code = code; ci.code_size = code_size; ci.entrypoint = entry; ci.format = fmt;
	ci.stage = is_fragment ? SDL_GPU_SHADERSTAGE_FRAGMENT : SDL_GPU_SHADERSTAGE_VERTEX;
	ci.num_samplers = !flat ? (uint32_t)nsmp : 0;   /* (a vertex program's own textures too: usse_spirv.c's vertex SMP) */
	ci.num_storage_buffers = (!is_fragment && !flat) ? (uint32_t)nsbuf : 0;
	ci.num_uniform_buffers = flat ? 0 : m->motion ? 2 : 1;   /* SA, both stages (and a motion variant's previous-frame SA) */
	uint64_t tc0 = us_now();
	SDL_GPUShader *sh = SDL_CreateGPUShader(gpu(), &ci);
#ifdef RECOMP_MTL_ARCHIVE
	if (bt->from_lib && sh) __atomic_add_fetch(&n_shader_libs, 1, __ATOMIC_RELAXED);
	if (bt->from_lib && !sh) {   /* a kept library Metal won't take (another OS's compiler's?): the MSL, and its library kept again */
		static int said; if (!said++) fprintf(stderr, "    gpu: shader archive: a kept library didn't load (%s): compiling the MSL\n", SDL_GetError());
		ci.code = msl; ci.code_size = mlen; ci.entrypoint = entry = "main0"; ci.format = fmt = SDL_GPU_SHADERFORMAT_MSL; bt->from_lib = 0; bt->lib_key = key;
		sh = SDL_CreateGPUShader(gpu(), &ci);
	}
#endif
	bt->compile_us = us_now() - tc0; __atomic_add_fetch(&t_shader_compile, bt->compile_us, __ATOMIC_RELAXED);
	if (!sh) fprintf(stderr, "    gpu: make_shader: fmt=%u stage=%d samplers=%u storage=%u uniforms=%u code_size=%zu entry=%s err=%s\n",
	                  (unsigned)fmt, ci.stage, ci.num_samplers, ci.num_storage_buffers, ci.num_uniform_buffers, code_size, entry, SDL_GetError());
#ifdef RECOMP_SPIRV_CROSS
	free(msl); free(lib.air);
#endif
	return sh;
}
/* FRAGCOLOR_USED on the GPU (the Vita's programmable blending: the fragment program starts from its pixel's
 * colour, see gfx_gpu_draw): how the translated program gets that colour. 1 = copy: the colour target is
 * copied before the draw (a copy pass between two render passes) and the copy sampled at gl_FragCoord --
 * works on every backend. 2 = fb: framebuffer fetch -- the program reads [[color(0)]] from tile memory, no
 * copy, no pass split, and in primitive order (a draw's later triangles see its earlier ones, as on the
 * hardware and in gfx_soft.c; the copy path read the pre-draw colour for the whole draw). Metal on Apple GPUs
 * only (spirv-cross emits it, Metal supports it on Apple silicon). The default is fb there, copy elsewhere;
 * RECOMP_GPU_FETCH=copy|fb overrides. Decided once, before the first shader is translated (the mode is
 * baked into the fragment module). */
static int fetch_mode(void) {
	static int m;
	if (!m) {
		int msl = (SDL_GetGPUShaderFormats(gpu()) & SDL_GPU_SHADERFORMAT_MSL) != 0;
#if defined(__APPLE__) && defined(__aarch64__)
		m = msl ? 2 : 1;
#else
		m = 1;
#endif
		const char *e = getenv("RECOMP_GPU_FETCH");
		if (e && !strcmp(e, "copy")) m = 1;
		else if (e && !strcmp(e, "fb")) { if (msl) m = 2; else fprintf(stderr, "    gpu: RECOMP_GPU_FETCH=fb needs the Metal backend: FRAGCOLOR draws copy the target\n"); }
		else if (e && *e) fprintf(stderr, "    gpu: RECOMP_GPU_FETCH=%s: not copy or fb, ignored\n", e);
		usse_spirv_set_fetch_mode(m);
		{	/* the lean F16 conversion: verified bit-exact on Apple silicon's GPU only (usse_spirv.c); RECOMP_GPU_F16_LEAN=0 for the old form */
			const char *l = getenv("RECOMP_GPU_F16_LEAN");
#if defined(__APPLE__) && defined(__aarch64__)
			usse_spirv_set_f16_lean(msl && !(l && *l == '0'));
#else
			usse_spirv_set_f16_lean(l && *l == '1');
#endif
		}
		if (trace_sync()) fprintf(stderr, "gpu trace: FRAGCOLOR fetch mode %s\n", m == 2 ? "fb (framebuffer fetch)" : "copy");
	}
	return m;
}
/* canonical varyings (usse_spirv_set_canonical_varyings): a fragment shader no longer depends on the vertex program it is
 * drawn with -- its key drops the pairing (ShaderEntry.hash2 0), the draw pushes the vertex program's component counts
 * (UsseDrawUniforms.vfetch[2..3]), and a fragment program's shader can be built from its own bytes alone (a recipe needs no
 * vertex program registered). RECOMP_GPU_CANON_VARY=0: the positional layout, a fragment shader per pairing, as before */
static int canon_vary_on(void) {
	static int on = -1;
	if (on < 0) { const char *e = getenv("RECOMP_GPU_CANON_VARY"); on = !(e && *e == '0'); usse_spirv_set_canonical_varyings(on); }
	return on;
}
/* predicted shaders (RECOMP_SHADER_PREDICT=0: off): with canonical varyings a fragment shader's variant follows from its
 * program's bytes -- the kind only for a raw-word colour, cube units from its 3-component reads (usse_spirv_predict_cube),
 * its samplers from its own literals and dependent-sampler table, no render-scale snap: 2071 of Killzone's 2077 recorded
 * fragment shaders were exactly that (the 6 others 2x snap variants). So once the recipes' warm-up is done it builds every
 * other fragment program in the game's files in that variant and releases it (warm.txt keeps what was built: once per
 * machine): a level nobody recorded finds its shader libraries in the OS's cache. Pipelines aren't predicted: their state
 * is the draw's. Vertex programs neither: their fetch plans are the game's vertex formats */
/* predicted pipelines (RECOMP_PIPE_PREDICT=0|1; on by default on Vulkan with an NVIDIA device): on Vulkan a shader module
 * compiles nothing, the pipeline is the whole cost -- but NVIDIA's driver keeps a compiled fragment stage for any other
 * vertex shader and target format with the same blend and depth/stencil state (scratchpad pipereuse: 120 Killzone
 * pipelines 12.6 s cold, 0.86 s again with another vertex shader, 10.4 s with another blend; Mesa's RADV recompiles for
 * a new vertex shader instead). So each predicted fragment shader is also built into pipelines with a stand-in vertex
 * shader (any vertex shader fits any fragment shader with canonical varyings) in the recipes' most common states
 * (pred_states) -- Killzone: 5 (blend, depth/stencil) states hold 90% of its recorded pipelines */
/* one pipeline layout for every vertex shader (RECOMP_GPU_VS_LAYOUT=0|1; on by default on Vulkan): each declares two
 * storage buffers, the PA input and the LDST windows, whether it has windows or not (a window-less draw binds the PA
 * buffer twice). A Vulkan pipeline's layout is the whole pipeline's: NVIDIA recompiled a fragment stage it had for every
 * vertex shader whose layout differed -- a skinned one's second buffer recompiled all 120 a stand-in had built (12.6 s),
 * with one layout for all it took 1.3 s (scratchpad pipereuse). Off on Metal: its argument tables are per stage, and the
 * MSL would change for nothing */
static int vs_layout_uniform(void) {
	static int on = -1;
	if (on < 0) { const char *e = getenv("RECOMP_GPU_VS_LAYOUT"); on = e && *e ? *e != '0' : !(SDL_GetGPUShaderFormats(gpu()) & SDL_GPU_SHADERFORMAT_MSL); }
	return on;
}
static int pipe_predict_on(void) {
	static int on = -1;
	if (on < 0) {
		const char *e = getenv("RECOMP_PIPE_PREDICT");
		if (e && *e) on = *e != '0';
		else { const char *name = SDL_GetStringProperty(SDL_GetGPUDeviceProperties(gpu()), SDL_PROP_GPU_DEVICE_NAME_STRING, "");
			on = canon_vary_on() && !(SDL_GetGPUShaderFormats(gpu()) & SDL_GPU_SHADERFORMAT_MSL) && name && strstr(name, "NVIDIA"); }
	}
	return on;
}
static int predict_on(void) {   /* (Metal by default, where the shader library is most of the cost; on Vulkan only for predicted pipelines -- a module alone compiles nothing; RECOMP_SHADER_PREDICT=1 forces it) */
	static int on = -1;
	if (on < 0) { const char *e = getenv("RECOMP_SHADER_PREDICT"); on = canon_vary_on() && (e && *e ? *e != '0' : (SDL_GetGPUShaderFormats(gpu()) & SDL_GPU_SHADERFORMAT_MSL) != 0 || pipe_predict_on()); }
	return on;
}
/* filtered shadows (settings "shadow_filter": 0 the game's own single sample, 1 soft -- the default -- 2 softer;
 * RECOMP_SHADOW_FILTER wins): a fragment program that names one of its samplers like a shadow map (Uncharted's
 * resolve: g_tShadowMap) is built with usse_spirv_set_pcf -- 16 taps on a 4x4 grid, one (soft) or two (softer)
 * shadow-map texels apart at 1x, whatever the render scale -- and averages its own compare over them. The Vita
 * takes one tap: at a PC resolution every sunlit leaf showed hard, texel-sized steps. */
static int g_points_draw;   /* gfx_gpu_draw: this draw is SCE_GXM_PRIMITIVE_POINTS sprites (get_shader picks the point-sprite variants) */
static int g_lines_draw;    /* ... SCE_GXM_PRIMITIVE_LINES: the vertex shader's lines variant (usse_spirv_set_points 2), whose records are two words wider */
static int g_motion_draw;   /* gfx_gpu_draw: get_shader wants a vertex program's motion variant (usse_spirv_set_motion; the motion pass, RECOMP_MV) */
static int g_fzero_draw;    /* gfx_gpu_draw: this draw's fragment program's framebuffer blend goes to the blend unit -- its usse_fragment_fb_blend class (get_shader picks that variant) */
static int shadow_filter_want(void) {
	extern int settings_int(const char *, int);
	const char *e = getenv("RECOMP_SHADOW_FILTER"); int n = e ? atoi(e) : settings_int("shadow_filter", 1);
	return n < 0 ? 0 : n > 2 ? 2 : n;
}
/* Keep the launcher flag compatible. Its explicit 2 selects the previous
 * 2048 atlas for comparisons, while the enabled default uses 3072. */
static int codbod_shadow_atlas_scale(void) {
	static int scale;
	if (!scale) {
		const char *option = getenv("RECOMP_SHADOW_ATLAS2048");
		scale = !option || !*option || *option == '0' ? 1 : !strcmp(option, "2") ? 2 : 3;
	}
	return scale;
}
static int shadow_pcf_taps(void) { return codbod_shadow_atlas_scale() > 1 ? 9 : 16; }
/* the texture unit a fragment program samples its shadow map through: a sampler parameter (category 2) whose
 * name says "shadow", -1 for none. By content hash: the shader patcher reuses addresses for other programs. */
static int shadow_unit(uint32_t prog, uint32_t hash) {
	if (hash == 0xcc81f369u && RD32(prog + 8) == 660) {
		const char *title = getenv("RECOMP_TITLE");
		/* CoD blurs the resolved shadow color here. Its preloaded samples cannot use PCF tap offsets. */
		if (title && !strcmp(title, "PCSB00232")) return -1;
	}
	static struct { uint32_t hash; int unit; } memo[512]; static int nmemo;
	for (int i = 0; i < nmemo; i++) if (memo[i].hash == hash) return memo[i].unit;
	int unit = -1;
	uint32_t cnt = RD32(prog + 0x24), base = prog + 0x28 + RD32(prog + 0x28);
	for (uint32_t i = 0; i < cnt && i < 64 && unit < 0; i++) {
		uint32_t p = base + 16 * i;
		if ((RD16(p + 4) & 15) != 2) continue;
		const char *name = (const char *)G(p + (int32_t)RD32(p));
		char low[64]; size_t k = 0; for (; k < sizeof low - 1 && name[k]; k++) low[k] = (char)tolower((unsigned char)name[k]); low[k] = 0;
		if (strstr(low, "shadow")) { int r = (int32_t)RD32(p + 12); if (r >= 0 && r < 16) unit = r; }
	}
	if (nmemo < 512) { memo[nmemo].hash = hash; memo[nmemo].unit = unit; nmemo++; }
	return unit;
}
/* ---------------------------------------------------------------- asynchronous builds
 * A first-ever Metal compile of a translated program takes 10-180 ms: Killzone's frame_3408 replayed with the
 * OS compiler cache defeated (RECOMP_GPU_SALT_MSL) built 320 shaders in 21.4 s, 67 ms each. They ran on the
 * render thread at each program's first draw, so every new effect, enemy or room froze the game for a few
 * frames -- and a translator change (usse_spirv.c) makes every shader first-ever again. gpu_async (on with a
 * window, i.e. in play): the MSL step and the compile run on build workers, and so does a pipeline once both
 * its shaders exist (Vulkan's driver compiles there); a draw whose shader or pipeline is still being built is
 * skipped -- the object shows up a few frames late instead of the game stopping -- as emulators' asynchronous
 * shader modes do. Translation (0.06 ms a program) stays on the render thread: the translator's set_* switches
 * are global. Headless runs and replays build synchronously, so the gate's and the shots' output stays
 * deterministic; RECOMP_GPU_ASYNC=0|1 overrides, RECOMP_GPU_ASYNC_THREADS=n sets the workers (default two thirds
 * of the cores, 1-8; below the game's threads in priority). Creation is safe off the render thread: SDL's Metal backend calls only MTLDevice
 * methods there and its Vulkan backend locks its layout caches (SDL 3.4's SDL_gpu_metal.m / SDL_gpu_vulkan.c);
 * no command buffer is touched. */
static int gpu_async(void) {
	static int v = -1;
	if (v < 0) { extern int window_active(void); const char *e = getenv("RECOMP_GPU_ASYNC"); v = e && *e ? atoi(e) != 0 : window_active(); }
	return v;
}
/* gpu_overlap (with gpu_async; RECOMP_GPU_OVERLAP=0 off): a draw that must wait for its builds (not skippable: see
 * skip_lossless) no longer waits at the draw -- it goes into the batch with its pipeline still pending, and the batch's
 * flush waits for them all at once. A pipeline whose shaders are still compiling waits in bq_wait and is queued as they
 * finish (bq_release), so the next draws' shaders compile alongside instead of after. It was one build at a time while the
 * other workers idled: Killzone's first visit through a door waited for ~20 shaders and ~10 pipelines in turn (2026-10-20). */
static int gpu_overlap(void) {
	static int v = -1;
	if (v < 0) { const char *e = getenv("RECOMP_GPU_OVERLAP"); v = gpu_async() && !(e && *e == '0'); }
	return v;
}
typedef struct { ShaderEntry *e; SpirvModule m; int is_frag, nsmp, nsbuf; uint32_t addr; uint64_t t0, xlate_us; int async, material_probe; } ShaderJob;   /* nsmp/nsbuf: make_shader's */
typedef struct { struct PipeEntry *p; SDL_GPUGraphicsPipelineCreateInfo ci; SDL_GPUColorTargetDescription ctd; uint32_t vprog, fprog; uint64_t t0; int async;
	ShaderEntry *vse, *fse; int null_fs; int warm; uint64_t wkey; } PipeJob;   /* warm: a warm-up build's (p outside the table: the pipeline is released when built) */   /* vse/fse: its shaders -- their objects go into ci when it's built (gpu_overlap: queued while they were still building) */   /* ci's colour target is ctd (pipeline_build points it there) */
typedef struct { struct ViewVariant *slot; char *src; const char *entry; SDL_GPUShader *vsh; int fmt; uint64_t t0; } ViewJob;   /* a baked view variant (view_pipeline_for): its MSL text, owned by the job */
typedef struct BuildJob { struct BuildJob *next; int is_pipe; ShaderJob sj; PipeJob pj; ViewJob vj; int low, prebuild; } BuildJob;   /* is_pipe: 0 a shader, 1 a pipeline, 2 a view variant; low: 1 in bq_head[2] (what registered programs complete), 2 in bq_head[3] (the warm-up and predicted passes) -- bq_promote clears it; prebuild: a shader recipe's (counted in bq_low until done) */
static uint32_t n_async_skips;   /* draws skipped this frame: a build in flight */
/* the shader recipes' warm-up builds (below, with the recipes): done ones reported to the render thread, which releases them */
static pthread_mutex_t warm_m = PTHREAD_MUTEX_INITIALIZER;
static struct WarmDone { uint64_t key; int kind; } *warm_dones; static int nwarm_dones, warm_dones_cap;
static struct WarmRel { ShaderEntry *e; SDL_GPUGraphicsPipeline *pipe; } *warm_rels; static int nwarm_rels, warm_rels_cap;
static int warm_record;   /* warm.txt is open: every build that works goes into it (the OS's shader cache has it from then on) */
static uint32_t prep_built;   /* the warm-up's builds finished, shaders and pipelines (any thread: the shader prep card's progress, below) */
static void warm_done(uint64_t key, int kind, int ok) {   /* any thread: a build that worked, for warm.txt */
	if (!ok || !key || !__atomic_load_n(&warm_record, __ATOMIC_RELAXED)) return;
	pthread_mutex_lock(&warm_m);
	if (nwarm_dones == warm_dones_cap) { int c = warm_dones_cap ? 2 * warm_dones_cap : 1024; struct WarmDone *n = realloc(warm_dones, c * sizeof *n); if (n) { warm_dones = n; warm_dones_cap = c; } }
	if (nwarm_dones < warm_dones_cap) warm_dones[nwarm_dones++] = (struct WarmDone){ key, kind };
	pthread_mutex_unlock(&warm_m);
}
static void warm_release(ShaderEntry *e, SDL_GPUGraphicsPipeline *pipe) {   /* any thread: for the render thread to release */
	pthread_mutex_lock(&warm_m);
	if (nwarm_rels == warm_rels_cap) { int c = warm_rels_cap ? 2 * warm_rels_cap : 1024; struct WarmRel *n = realloc(warm_rels, c * sizeof *n); if (n) { warm_rels = n; warm_rels_cap = c; } }
	if (nwarm_rels < warm_rels_cap) warm_rels[nwarm_rels++] = (struct WarmRel){ e, pipe };
	pthread_mutex_unlock(&warm_m);
}
static void warm_unref(ShaderEntry *e) { if (e && !__atomic_sub_fetch(&e->wrefs, 1, __ATOMIC_ACQ_REL)) warm_release(e, 0); }
static void bq_release(void);   /* (the build queue, below) */
/* A standard material read is always available. The optional sibling
 * shaders differ only in one or two dedicated uint constants. Neither the
 * pack nor the primary module is edited. Only test runs can compile
 * siblings after startup, so a missing variant cannot hitch a real draw. */
static int material_capable(void);
static int material_recipe(uint64_t hash, unsigned *n, unsigned *a, unsigned *b) {
    switch (hash) {
    case UINT64_C(0x176ad4d4571a1ef3): *n=8247; *a=507; *b=507; return 1;
    case UINT64_C(0x19098de11e796c2c): *n=12150; *a=492; *b=492; return 1;
    case UINT64_C(0x20cbc77342e1ddc5): *n=10461; *a=427; *b=427; return 1;
    case UINT64_C(0x2401c3144cbd31a3): *n=5552; *a=414; *b=414; return 1;
    case UINT64_C(0x2daff1e66fd428d7): *n=4926; *a=402; *b=402; return 1;
    case UINT64_C(0x3b60d0a324491942): *n=13957; *a=535; *b=535; return 1;
    case UINT64_C(0x4140f54769f6600f): *n=8430; *a=519; *b=519; return 1;
    case UINT64_C(0x4167fe916ce68049): *n=14360; *a=443; *b=539; return 1;
    case UINT64_C(0x4ccd777d75bc2098): *n=5369; *a=402; *b=402; return 1;
    case UINT64_C(0x4d7a9e2241250dac): *n=14714; *a=455; *b=551; return 1;
    case UINT64_C(0x4f3f6dbf2b92af86): *n=13868; *a=439; *b=439; return 1;
    case UINT64_C(0x606bdefca76240d7): *n=10644; *a=439; *b=439; return 1;
    case UINT64_C(0x775496414836b797): *n=12557; *a=387; *b=387; return 1;
    case UINT64_C(0x80c61eefd10f77ea): *n=15645; *a=523; *b=523; return 1;
    case UINT64_C(0x818a21d138cf54e4): *n=5109; *a=414; *b=414; return 1;
    case UINT64_C(0xa5904f3c4a5b5bd5): *n=15828; *a=535; *b=535; return 1;
    case UINT64_C(0xb84efa84f6eda37b): *n=11967; *a=480; *b=480; return 1;
    case UINT64_C(0xbd8794ddd5f2431a): *n=12740; *a=399; *b=399; return 1;
    case UINT64_C(0xda907e3fc88b0550): *n=13685; *a=427; *b=427; return 1;
    case UINT64_C(0xec7f282c37d83c4e): *n=13774; *a=523; *b=523; return 1;
    default: return 0;
    }
}
/* The complete integer sibling is only reachable when each material
 * binding is an exact 7200 by 2040 view with a 5 by 5 grid. Thus both
 * sampler scales are five and floor(size / scale + 0.5) gives 1440 and
 * 408. Do not fold coordinates, derivatives, conversions or colour.
 * Leave original and partial bindings, including fractional FSR, alone. */
static uint32_t *material_grid_five(const ShaderEntry *e, const SpirvModule *m) {
    typedef struct { uint16_t pos, value; uint32_t words[6]; } Change;
    static const Change changes[]={
        {1479,0,{262256,38,264,263}},
        {1525,0,{393385,38,276,270,264,99}},
        {1692,1,{393228,38,310,1,8,309}},
        {1488,0,{262256,38,266,265}},
        {1531,0,{393385,38,277,270,266,99}},
        {1795,2,{393228,38,330,1,8,329}},
        {658,0,{262256,38,88,87}},
        {704,0,{393385,38,103,96,88,102}},
        {871,1,{393228,38,137,1,8,136}},
        {667,0,{262256,38,90,89}},
        {710,0,{393385,38,104,96,90,102}},
        {974,2,{393228,38,157,1,8,156}},
        {567,0,{262256,38,74,73}},
        {613,0,{393385,38,89,82,74,88}},
        {780,1,{393228,38,123,1,8,122}},
        {576,0,{262256,38,76,75}},
        {619,0,{393385,38,90,82,76,88}},
        {883,2,{393228,38,143,1,8,142}},
        {664,0,{262256,38,78,77}},
        {710,0,{393385,38,92,85,78,91}},
        {877,1,{393228,38,126,1,8,125}},
        {673,0,{262256,38,80,79}},
        {716,0,{393385,38,93,85,80,91}},
        {980,2,{393228,38,146,1,8,145}},
        {2928,0,{262256,38,532,531}},
        {2974,0,{393385,38,542,538,532,91}},
        {3141,1,{393228,38,575,1,8,574}},
        {2937,0,{262256,38,534,533}},
        {2980,0,{393385,38,543,538,534,91}},
        {3244,2,{393228,38,595,1,8,594}},
        {567,0,{262256,38,74,73}},
        {613,0,{393385,38,89,82,74,88}},
        {780,1,{393228,38,123,1,8,122}},
        {576,0,{262256,38,76,75}},
        {619,0,{393385,38,90,82,76,88}},
        {883,2,{393228,38,143,1,8,142}},
        {540,0,{262256,38,73,72}},
        {586,0,{393385,38,88,81,73,87}},
        {753,1,{393228,38,122,1,8,121}},
        {549,0,{262256,38,75,74}},
        {592,0,{393385,38,89,81,75,87}},
        {856,2,{393228,38,142,1,8,141}},
        {1619,0,{262256,38,288,287}},
        {1665,0,{393385,38,300,294,288,112}},
        {1832,1,{393228,38,334,1,8,333}},
        {1628,0,{262256,38,290,289}},
        {1671,0,{393385,38,301,294,290,112}},
        {1935,2,{393228,38,354,1,8,353}},
        {1135,0,{262256,38,186,185}},
        {1181,0,{393385,38,198,192,186,148}},
        {1348,1,{393228,38,232,1,8,231}},
        {1144,0,{262256,38,188,187}},
        {1187,0,{393385,38,199,192,188,148}},
        {1451,2,{393228,38,252,1,8,251}},
        {709,0,{262256,38,88,87}},
        {755,0,{393385,38,103,96,88,102}},
        {922,1,{393228,38,137,1,8,136}},
        {718,0,{262256,38,90,89}},
        {761,0,{393385,38,104,96,90,102}},
        {1025,2,{393228,38,157,1,8,156}},
        {1627,0,{262256,38,288,287}},
        {1673,0,{393385,38,300,294,288,112}},
        {1840,1,{393228,38,334,1,8,333}},
        {1636,0,{262256,38,290,289}},
        {1679,0,{393385,38,301,294,290,112}},
        {1943,2,{393228,38,354,1,8,353}},
    };
    unsigned start,end,first,bound,tf;
    switch (e->spv_hash) {
    case UINT64_C(0x176ad4d4571a1ef3): start=0; end=6; first=533; bound=1571; tf=38; break;
    case UINT64_C(0x20cbc77342e1ddc5): start=6; end=12; first=537; bound=2003; tf=38; break;
    case UINT64_C(0x2daff1e66fd428d7): start=12; end=18; first=504; bound=941; tf=38; break;
    case UINT64_C(0x4167fe916ce68049): start=18; end=30; first=601; bound=2755; tf=38; break;
    case UINT64_C(0x4ccd777d75bc2098): start=30; end=36; first=504; bound=1028; tf=38; break;
    case UINT64_C(0x775496414836b797): start=36; end=42; first=477; bound=2386; tf=38; break;
    case UINT64_C(0x80c61eefd10f77ea): start=42; end=48; first=557; bound=2999; tf=38; break;
    case UINT64_C(0xb84efa84f6eda37b): start=48; end=54; first=589; bound=2289; tf=38; break;
    case UINT64_C(0xda907e3fc88b0550): start=54; end=60; first=588; bound=2627; tf=38; break;
    case UINT64_C(0xec7f282c37d83c4e): start=60; end=66; first=565; bound=2633; tf=38; break;
    default: return NULL;
    }
    const uint32_t *src=m->words;
    const unsigned n=m->nwords;
    if (n<6 || n>65536 || src[3]!=bound || first>=n || (src[first]&65535)!=54) return NULL;
    for (unsigned k=start;k<end;k++) {
        const Change *a=&changes[k];
        unsigned count=a->words[0]>>16;
        if (a->pos<first || a->pos+count>n || memcmp(src+a->pos,a->words,count*sizeof *src)) return NULL;
    }
    uint32_t *dst=malloc((n+12u)*sizeof *src);
    if (!dst) return NULL;
    memcpy(dst,src,first*sizeof *src);
    const uint32_t v[3]={0x40a00000u,0x44b40000u,0x43cc0000u};
    for (unsigned k=0;k<3;k++) {
        uint32_t *p=dst+first+4*k;
        p[0]=0x0004002bu; p[1]=tf; p[2]=bound+k; p[3]=v[k];
    }
    dst[3]+=3;
    memcpy(dst+first+12,src+first,(n-first)*sizeof *src);
    for (unsigned k=start;k<end;k++) {
        const Change *a=&changes[k];
        uint32_t *p=dst+a->pos+12;
        unsigned count=p[0]>>16;
        p[0]=0x00040053u; /* OpCopyObject */
        p[3]=bound+a->value;
        for (unsigned j=4;j<count;j++) p[j]=0x00010000u;
    }
    return dst;
}
static void material_specialize(ShaderEntry *e, const SpirvModule *m, int samplers, int buffers) {
    const char *enabled=getenv("RECOMP_CODBOD_BIND_PACKED");
    if ((enabled && strcmp(enabled,"1")) || !compact_game_streams()) return;
    unsigned n,a,b;
    if (!material_recipe(e->spv_hash, &n, &a, &b)) return;
#ifdef RECOMP_CODBOD_REPLAY
    const char *test=getenv("RECOMP_CODBOD_PACKED_PROBE");
#else
	const char *test=NULL;
#endif
    if ((!shader_preparing && !(test && !strcmp(test,"1"))) || !compact_game_streams() ||
        !m || !m->ok || !m->words || m->nwords!=n || e->warm || e->pred || e->packed_bits ||
        !e->spv_hash || e->kind < 0 || !e->snap_mask || e->motion ||
        a<8 || b<8 || a>=n || b>=n || m->words[a-3]!=0x0004002bu || m->words[b-3]!=0x0004002bu ||
        m->words[a]!=0x53d70000u || m->words[b]!=0x53d70000u) return;
    const unsigned bits=a==b?1u:3u;
    if (e->nsmp<1 || e->nsmp>16) return;
    for (unsigned unit=0;unit<2;unit++) if (bits & (1u<<unit)) {
        int uses=0;
        for (int i=0;i<e->nsmp;++i) uses+=e->smp_units[i]==(int)unit;
        if (uses!=1) return;
    }
    if ((e->snap_mask&65535u)!=bits) return;
    SpirvModule alt=*m;
    alt.words=malloc(n*sizeof *alt.words);
    if (!alt.words) return;
    memcpy(alt.words,m->words,n*sizeof *alt.words);
    for (unsigned mask=1;mask<=bits;++mask) {
        alt.words[a]=0x53d70000u|mask;
        alt.words[b]=0x53d70000u|mask;
        ShaderBuildTimes bt={0};
        SDL_GPUShader *sh=NULL;
        if (mask==bits && e->snap_mask==bits &&
            (SDL_GetGPUShaderFormats(gpu()) & SDL_GPU_SHADERFORMAT_SPIRV)) {
            SpirvModule fixed=alt;
            fixed.words=material_grid_five(e,&alt);
            if (fixed.words) {
                fixed.nwords+=12;
                sh=make_shader(&fixed,1,samplers,buffers,0,&bt);
                free(fixed.words);
            }
        }
        if (!sh) sh=make_shader(&alt,1,samplers,buffers,0,&bt);
        if (!sh) {
            for (unsigned k=0;k<mask-1;++k) {
                SDL_ReleaseGPUShader(gpu(),e->packed[k]);
                e->packed[k]=NULL;
            }
            free(alt.words);
            return;
        }
        e->packed[mask-1]=sh;
    }
    free(alt.words);
    e->packed_bits=bits;
}

static void shader_build(ShaderJob *j) {   /* the MSL and the compile, on the render thread or a build worker; then the entry is final */
	ShaderEntry *e = j->e; ShaderBuildTimes bt = {0}; bt.no_disk = e->pred;
	SDL_GPUShader *sh = make_shader(&j->m, j->is_frag, j->nsmp, j->nsbuf, j->addr, &bt);
    if (sh && j->is_frag && j->material_probe) material_specialize(e,&j->m,j->nsmp,j->nsbuf);
	sync_work_add(WORK_COMPILE, bt.compile_us);
	usse_spirv_free(&j->m);
	if (hitch_log() && !e->prebuilt) fprintf(stderr, "    gpu hitch: %s shader %#x kind %d snap %#x layout %08x %s in %.2f ms (translate %.2f, msl %.2f%s, compile %.2f)\n", j->is_frag ? "fragment" : "vertex", j->addr, e->kind, e->snap_mask, e->layout_hash,
	                         j->async ? "ready (built by a worker)" : "built", (us_now() - j->t0) / 1e3, j->xlate_us / 1e3, bt.msl_us / 1e3, bt.cached ? " cached" : "", bt.compile_us / 1e3);
	if (!sh) fprintf(stderr, "    gpu: %#x: SDL_CreateGPUShader failed: %s\n", j->addr, SDL_GetError());
	e->shader = sh; e->ok = sh != 0; e->lib_key = bt.lib_key; e->on_disk = bt.on_disk;
	__atomic_store_n(&e->pending, 0, __ATOMIC_RELEASE);
	bq_release();
	warm_done(e->wkey, 's', e->ok);
	if (e->warm) { __atomic_add_fetch(&prep_built, 1, __ATOMIC_RELAXED); warm_unref(e); }
}
static void pipeline_build(PipeJob *j);   /* (with the pipelines, below) */
static void view_variant_build(ViewJob *j);   /* (with the views, below) */
static pthread_mutex_t bq_m = PTHREAD_MUTEX_INITIALIZER; static pthread_cond_t bq_c = PTHREAD_COND_INITIALIZER, bq_idle = PTHREAD_COND_INITIALIZER;
static int bq_inflight;   /* queued or building (or waiting for their shaders: bq_wait) */
static BuildJob *bq_wait;   /* pipeline jobs whose shaders are still building (gpu_overlap): queued by bq_release as each shader is done */
static BuildJob *bq_head[4], *bq_tail[4];   /* [0] pipelines (their shaders are done: nearest to drawing), [1] shaders, [2] the prebuilds of programs the game registered (a level's, on its load screen),
                                              * [3] the bulk prebuilds (the warm-up of every recipe, the predicted pass): low, [3] only when [2] is empty */
static int bq_low;   /* the recipes' jobs not done yet (BuildJob.prebuild): not the game waiting (gfx_gpu_build_status) */
static int bq_low_active, bq_low_cap;   /* workers on bq_head[2] and [3] jobs now, and at most: RECOMP_SHADER_PREBUILD_RESERVE (default 2) stay free for what a draw
                                         * wants -- with all 8 on prebuilds, a draw's promoted build waited for one of them to finish a cold compile of up to ~2 s */
static int bq_stopping, bq_running;   /* gfx_gpu_builds_stop: no job starts any more; jobs a worker is running now */
static int bq_bulk_active, bq_bulk_cap = 1 << 30;   /* workers on bq_head[3] jobs now, and at most (pred_throttle lowers it: not a level's own prebuilds) */
static int bq_workers;   /* 0 not started, -1 none could start */
static void *build_worker(void *arg) {
	(void)arg;
#ifdef __APPLE__
	pthread_set_qos_class_self_np(QOS_CLASS_UTILITY, 0);   /* below the game's threads; the Metal compiler service runs at the requester's QoS. Frame_3408 cold: as fast as the default class (8 workers 4.0 s, 6 workers 4.7 vs 4.9) */
#elif defined(__linux__)
	setpriority(PRIO_PROCESS, (id_t)syscall(SYS_gettid), 10);   /* (the Vulkan driver compiles on this thread) */
#endif
	for (;;) {
		pthread_mutex_lock(&bq_m);
		#define BQ_LOW_OK (bq_low_active < bq_low_cap)
		while (bq_stopping || (!bq_head[0] && !bq_head[1] && !(bq_head[2] && BQ_LOW_OK) && !(bq_head[3] && BQ_LOW_OK && bq_bulk_active < bq_bulk_cap))) pthread_cond_wait(&bq_c, &bq_m);
		int q = bq_head[0] ? 0 : bq_head[1] ? 1 : bq_head[2] && BQ_LOW_OK ? 2 : 3; BuildJob *j = bq_head[q];
		#undef BQ_LOW_OK
		if (!(bq_head[q] = j->next)) bq_tail[q] = 0;
		bq_low_active += q >= 2; bq_bulk_active += q == 3; bq_running++;
		pthread_mutex_unlock(&bq_m);
		if (j->is_pipe == 2) view_variant_build(&j->vj); else if (j->is_pipe) pipeline_build(&j->pj); else shader_build(&j->sj);
		const int pre = j->prebuild; free(j);
		pthread_mutex_lock(&bq_m); if (pre) bq_low--; if (q >= 2) { bq_low_active--; bq_bulk_active -= q == 3; pthread_cond_signal(&bq_c); } bq_running--; if (!--bq_inflight || !bq_running) pthread_cond_broadcast(&bq_idle); pthread_mutex_unlock(&bq_m);
	}
	return 0;
}
/* before exit(): no build starts any more and the running ones end, at most 5 s -- exit() destroys spirv-cross's statics, and a
 * worker inside it then crashed (a scripted test ending mid warm-up). The window's close is _exit: no destructors run there */
void gfx_gpu_builds_stop(void) {
	if (bq_workers <= 0) return;
	pthread_mutex_lock(&bq_m); bq_stopping = 1;
	struct timespec ts; clock_gettime(CLOCK_REALTIME, &ts); ts.tv_sec += 5;
	while (bq_running) if (pthread_cond_timedwait(&bq_idle, &bq_m, &ts)) break;
	pthread_mutex_unlock(&bq_m);
}
void gfx_gpu_builds_wait(void) {   /* until every queued build is done (a replay's RECOMP_GPU_ASYNC=1 measurement: how long the workers take) */
	pthread_mutex_lock(&bq_m); while (bq_inflight) pthread_cond_wait(&bq_idle, &bq_m); pthread_mutex_unlock(&bq_m);
}
static void bq_release(void) {   /* the waiting pipelines whose shaders are both done, into the queue (counted in bq_inflight already) */
	pthread_mutex_lock(&bq_m);
	for (BuildJob **pj = &bq_wait; *pj; ) {
		BuildJob *j = *pj;
		if ((j->pj.vse && __atomic_load_n(&j->pj.vse->pending, __ATOMIC_ACQUIRE)) || (j->pj.fse && __atomic_load_n(&j->pj.fse->pending, __ATOMIC_ACQUIRE))) { pj = &j->next; continue; }
		*pj = j->next; j->next = 0;
		const int q = j->low == 2 ? 3 : j->low ? 2 : 0;
		if (bq_tail[q]) bq_tail[q]->next = j; else bq_head[q] = j;
		bq_tail[q] = j; pthread_cond_signal(&bq_c);
	}
	pthread_mutex_unlock(&bq_m);
}
static int build_enqueue(BuildJob *src) {   /* 0: no worker -- the caller builds it */
	if (!bq_workers) {
		const char *e = getenv("RECOMP_GPU_ASYNC_THREADS"); long ncpu = plat_cpu_count();
		int n = e && *e ? atoi(e) : (int)(ncpu * 2 / 3); if (n < 1) n = 1; if (n > 8) n = 8;   /* frame_3408's 336 cold builds: 1 worker 20.8 s, 4 ~4.5 s, 8 ~2.3 s, 12 no faster (this 12-core Mac) */
		/* INSTR-31 phase 2: the tier's worker cap (MID 4, LOW/HANDHELD 2, HIGH min(8, 2/3 cores)) and the
		 * process-wide RECOMP_THREADS cap, applied only when the policy is not legacy; the explicit
		 * RECOMP_GPU_ASYNC_THREADS still wins as before. Fewer workers = less idle spinning and less memory
		 * for build stacks on weak machines; the builds just take longer (the prebuild reserve scales with it). */
		{
			const RecompPolicy *p = recomp_runtime_policy();
			int cap = n;
			/* Share CPU capacity with software rasterization. On DC bound
			 * background compilation, leaving explicit worker choices alone. */
			const char *economy = getenv("RECOMP_CODBOD_PRESENT_ECONOMY");
			const char *software = getenv("RECOMP_CODBOD_SOFTWARE");
			if ((!e || !*e) && economy && !strcmp(economy, "1") &&
			    !recomp_policy_deterministic_mode() && !getenv("RECOMP_HEADLESS")) {
				const int limit = software && !strcmp(software, "1") ? 2 :
				    (p->power_mode == RECOMP_POWERMODE_BALANCED || p->power_mode == RECOMP_POWERMODE_BATTERY) &&
				    recomp_runtime_caps()->power_source == RECOMP_POWER_BATTERY ? 4 : n;
				if (limit < cap) cap = limit;
			}
			if (p->tier != RECOMP_TIER_LEGACY && p->gpu_build_workers && (int)p->gpu_build_workers < cap) cap = (int)p->gpu_build_workers;
			cap = (int)recomp_policy_thread_count((uint32_t)cap);
			if (cap < n) n = cap;
		}
		bq_workers = -1;
		for (int i = 0; i < n; i++) { pthread_t t; if (!pthread_create(&t, 0, build_worker, 0)) { pthread_detach(t); bq_workers = bq_workers < 0 ? 1 : bq_workers + 1; } }
		{ const char *r = getenv("RECOMP_SHADER_PREBUILD_RESERVE"); const int keep = r && *r ? atoi(r) : 2;
		  pthread_mutex_lock(&bq_m); bq_low_cap = bq_workers - keep < 1 ? 1 : bq_workers - keep; pthread_mutex_unlock(&bq_m); }
		fprintf(stderr, "    gpu: shaders and pipelines build asynchronously on %d worker thread%s (RECOMP_GPU_ASYNC=0: on the render thread)\n", bq_workers, bq_workers == 1 ? "" : "s");
	}
	if (bq_workers < 0) return 0;
	BuildJob *j = malloc(sizeof *j); if (!j) return 0;
	*j = *src; j->next = 0; j->sj.async = j->pj.async = 1; j->prebuild = j->low;
	int q = j->low == 2 ? 3 : j->low ? 2 : j->is_pipe ? 0 : 1;
	pthread_mutex_lock(&bq_m);
	if (j->prebuild) bq_low++;
	if (j->is_pipe == 1 && ((j->pj.vse && __atomic_load_n(&j->pj.vse->pending, __ATOMIC_ACQUIRE)) || (j->pj.fse && __atomic_load_n(&j->pj.fse->pending, __ATOMIC_ACQUIRE)))) {
		j->next = bq_wait; bq_wait = j; bq_inflight++;   /* (checked under the lock shader_build's bq_release takes after clearing pending: none slips between) */
		pthread_mutex_unlock(&bq_m); return 1;
	}
	if (bq_tail[q]) bq_tail[q]->next = j; else bq_head[q] = j;
	bq_tail[q] = j; bq_inflight++;
	pthread_cond_signal(&bq_c);
	pthread_mutex_unlock(&bq_m);
	return 1;
}
static int shader_pending(const ShaderEntry *e) { return e && __atomic_load_n(&e->pending, __ATOMIC_ACQUIRE); }
/* a draw wants a build a shader recipe queued (low): to the front of its queue -- or, for a pipeline still waiting
 * in bq_wait, its own shaders, and it goes to the pipelines' queue when they're done (render thread) */
static void bq_promote_locked(ShaderEntry *e, struct PipeEntry *p) {
	for (int lq = 2; lq <= 3; lq++) {
		BuildJob *prev = 0;
		for (BuildJob *j = bq_head[lq]; j; prev = j, j = j->next) {
			if (e ? !(j->is_pipe == 0 && j->sj.e == e) : !(j->is_pipe == 1 && j->pj.p == p)) continue;
			if (prev) prev->next = j->next; else bq_head[lq] = j->next;
			if (bq_tail[lq] == j) bq_tail[lq] = prev;
			const int q = e ? 1 : 0; j->low = 0;
			j->next = bq_head[q]; bq_head[q] = j; if (!bq_tail[q]) bq_tail[q] = j;
			pthread_cond_signal(&bq_c);   /* (a worker held back by bq_low_cap takes it) */
			return;
		}
	}
	if (p) for (BuildJob *j = bq_wait; j; j = j->next) if (j->is_pipe == 1 && j->pj.p == p) {
		j->low = 0;
		if (j->pj.vse && j->pj.vse->low) { j->pj.vse->low = 0; bq_promote_locked(j->pj.vse, 0); }
		if (j->pj.fse && j->pj.fse->low) { j->pj.fse->low = 0; bq_promote_locked(j->pj.fse, 0); }
		return;
	}
}
static void bq_promote(ShaderEntry *e, struct PipeEntry *p) { pthread_mutex_lock(&bq_m); bq_promote_locked(e, p); pthread_mutex_unlock(&bq_m); }

/* ---------------------------------------------------------------- shader recipes
 * A first visit to an area builds its shaders and pipelines as the game first draws with them: seconds of "Compiling
 * shaders" at a Killzone door (2026-10-20), and each one is first-ever again after a translator change (usse_spirv.c) or on
 * a new machine. A recipe is what one of them is built from, less the program itself: the content hash of the game's GXP
 * (the program a draw uses is one the game registered with Sony's shader patcher, its bytes unchanged -- all 406 Killzone
 * drew with sat at registered addresses), for a fragment shader its vertex program's, the target's kind, the cube/snap/
 * point/framebuffer-blend variant, the units its dependent samplers read (usse_spirv_sa_read: the only SA entries a module
 * depends on), a vertex shader's fetch plan (UsseVfLayout); for a pipeline, the draw state get_pipeline reads. Not a byte
 * of the game, so a game's recipes ship with the port: packs/<title>/shaders.txt (RECOMP_SHADER_RECIPES_SHIPPED; `vitarecomp
 * recipes <title>` merges a player's into it).
 * Play records every shader and pipeline it creates (shader_cache/recipes.txt; RECOMP_SHADER_RECIPES=<file> elsewhere, =0
 * off). As the game registers each program -- at boot and on each level's load screen, before the level's first draws
 * (Killzone: frames 968-1018, draws from 1050) -- the recipes it completes are translated on the render thread, a slice of
 * each frame (RECOMP_SHADER_PREBUILD_MS, default 2), and compiled by the build workers behind every build a draw waits for;
 * a draw that reaches one still queued moves it to the front (bq_promote). In play only (gpu_async and a window, or
 * RECOMP_SHADER_RECIPES set): headless runs and replays are unchanged. RECOMP_SHADER_RECIPES_VERIFY=1: each prebuilt shader
 * a draw first uses is translated again from the draw's own inputs and the two modules compared; new records are logged.
 * The files: RECIPES_HEADER, then a line per record (the order doesn't matter; a merge is a sort -u):
 *   S <id> <v|f> <hash> <hash2> <kind> <cube_mask> <snap_mask> <points> <fzero> <SA unit entries: idx:unit,... | ->
 *     <fetch plan: n,npa,index_reg,instance_reg/stream,offset,stride,reg,fmt,comps,kind,dcomps,rawlen/... | ->
 *   P <vertex S id> <fragment S id> <get_pipeline's state: pipe_state's NPV fields>
 * where an S line's id is a hash of the rest of it (checked on load). */

#define RECIPES_HEADER "# ativ shader recipes 1"
#define NPV 26
typedef struct { uint64_t id; int is_frag, kind, points, fzero, nsa, has_vf, state; uint32_t hash, hash2, cube_mask, snap_mask; uint8_t sa_idx[32], sa_unit[32];
	UsseVfLayout vf; ShaderEntry *e; int pipes;
	uint64_t wkey; int wstate, wneed, wleft, wheld; ShaderEntry *we; } Recipe;   /* state: 0 waiting for its programs, 1 built (e), 2 passed over; pipes: its first PipeLink + 1; w*: the warm-up's (recipes_warm) */
typedef struct { int vs, fs, done; int32_t v[NPV]; uint64_t wkey; int wneed, wdone; } PipeRecipe;   /* vs/fs: Recipe indices */
typedef struct { int pipe, next; } PipeLink;
typedef struct { uint32_t hash, addr; int occ, nuse, use, fill; } RecipeProg;   /* a program the recipes name: where the game registered it (0 not yet), its recipes (rc.use[use .. use+nuse)) */
static struct {
	int state, fd;   /* state: 0 not loaded, 1 loaded (recording while fd >= 0), -1 off */
	Recipe *r; int nr; PipeRecipe *p; int np; PipeLink *l; int nl; int *use;
	RecipeProg *prog; uint32_t prog_cap;
	int *work; int nwork, work_at, work_cap, work_sorted;   /* recipes to try: their programs were just registered (tried in index order: the order play first used them) */
	uint32_t *reg; int nreg, reg_at, reg_cap;   /* registered programs not looked at yet (the render thread's copy of reg_q) */
	uint32_t (*preg)[2]; int npreg, preg_at, preg_cap;   /* registered programs no recipe names, for predict_registered: address and content hash */
	uint64_t burst_t0, t_render; int burst, regs, built_sh, built_pp, have, skipped, stale, built_pred;   /* a burst: the work a level's registrations started (built_pred: predict_registered's) */
	int used_sh, used_pp, verified, differ, recorded, too_many_sa, p_missed;
	int warm_phase, warm_at, warm_fd, w_keyed, w_missing, w_built, w_fail, w_sh, w_pp, w_need_sh, w_need_pp; uint32_t scratch[2]; uint64_t warm_t0, t_warm;   /* the warm-up (recipes_warm): phase 0 off, 1 waiting for the program index, 2 keys, 3 builds, 4 queued, 6 predicted shaders (predict_warm), 7 their builds queued, 5 done */
	int pred_at, p_frag, p_sh, p_warm, p_recorded, p_fail; uint64_t pred_t0;   /* the predicted shaders' pass */
	int32_t pst[8][26]; int npst, p_pp, p_pp_warm; ShaderEntry *stand_vs;   /* predicted pipelines (pipe_predict_on): their states (pred_states) and stand-in vertex shader */
} rc = { .fd = -1, .warm_fd = -1 };
static const char *recipes_file(void) {   /* this machine's recipes: what play recorded */
	static char path[1100]; static int done;
	if (!done) {
		done = 1;
		const char *e = getenv("RECOMP_SHADER_CACHE"), *m = getenv("RECOMP_SHADER_RECIPES");
		const char *d = e ? (*e && strcmp(e, "0") ? e : 0) : "shader_cache";   /* (msl_cache_dir's) */
		if (m && *m && strcmp(m, "0") && strcmp(m, "1")) snprintf(path, sizeof path, "%s", m);
		else if (d && !(m && *m == '0')) { if (mkdir(d, 0755) && errno != EEXIST) return 0; snprintf(path, sizeof path, "%s/recipes.txt", d); }
	}
	return path[0] ? path : 0;
}
static int recipes_on(void) {
	static int v = -1;
	if (v < 0) { extern int window_active(void); const char *m = getenv("RECOMP_SHADER_RECIPES");
		v = (shader_preparing || (gpu_async() && (window_active() || (m && *m && *m != '0')))) && recipes_file() && !getenv("RECOMP_PROBE") && !getenv("RECOMP_GPU_DEBUG_FLAT"); }
	return v;
}
static int recipes_verify(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_SHADER_RECIPES_VERIFY") != 0; return v; }
#define RC_SET (1 << 17)
#define WTAG_S (0x5753ull << 48)   /* (warm.txt's keys in the set: a shader module, a pipeline) */
#define WTAG_P (0x5750ull << 48)
static uint64_t rc_set[RC_SET]; static int rc_nset;   /* every record's key, loaded or written (open addressing; 0 empty) */
static uint64_t *rc_slot(uint64_t k) {
	k |= 1;
	for (uint32_t i = (uint32_t)(k ^ k >> 32) & (RC_SET - 1); ; i = (i + 1) & (RC_SET - 1)) if (!rc_set[i] || rc_set[i] == k) return &rc_set[i];
}
static int rc_set_add(uint64_t k) {   /* 1: new (0 too once the set is full: recording stops) */
	uint64_t *s = rc_slot(k); if (*s) return 0;
	if (rc_nset >= RC_SET * 3 / 4) { static int said; if (!said++) fprintf(stderr, "    gpu: shader recipes: %d records, no room for more: recording stops\n", rc_nset); return 0; }
	*s = k | 1; rc_nset++; return 1;
}
/* an S line's text after its id (rc_shader_text) and its id; 0 if it can't be written */
static uint64_t rc_shader_text(char *o, size_t n, const ShaderEntry *e, int is_frag, const uint8_t *idx, const uint8_t *unit, int nsa, const UsseVfLayout *vf) {
	int k = snprintf(o, n, "%c %08x %08x %d %08x %08x %d %d ", is_frag ? 'f' : 'v', e->hash, e->hash2, e->kind, e->cube_mask, e->snap_mask, e->points, e->fzero);
	if (!nsa) k += snprintf(o + k, n - k, "-");
	for (int i = 0; i < nsa && k < (int)n; i++) k += snprintf(o + k, n - k, "%s%x:%x", i ? "," : "", idx[i], unit[i]);
	if (!vf && k < (int)n) k += snprintf(o + k, n - k, " -");
	else if (k < (int)n) {
		k += snprintf(o + k, n - k, " %d,%d,%d,%d", vf->n, vf->npa, vf->index_reg, vf->instance_reg);
		for (int j = 0; j < vf->n && j < 32 && k < (int)n; j++) { const UsseVfAttr *a = &vf->a[j];
			k += snprintf(o + k, n - k, "/%u,%u,%u,%u,%u,%u,%u,%u,%u", a->stream, a->offset, a->stride, a->reg, a->fmt, a->comps, a->kind, a->dcomps, a->rawlen); }
	}
	return k < (int)n ? hash_bytes(o, (size_t)k) : 0;
}
static void pipe_state(const GfxDraw *d, int has_depth, int ckind, int depth_ok, int stencil_ok, int cull_sdl, int null_fs, int32_t v[NPV]) {   /* what get_pipeline builds from */
	const int32_t t[NPV] = { d->cull, cull_sdl, has_depth, ckind, depth_ok, stencil_ok, null_fs, d->depth_write, (int32_t)d->depth_func,
		d->stencil_func, d->stencil_fail, d->depth_fail, d->depth_pass, d->stencil_cmask, d->stencil_wmask, d->fp_disabled,
		d->blend.present, d->blend.mask, d->blend.color_func, d->blend.alpha_func, d->blend.color_src, d->blend.color_dst, d->blend.alpha_src, d->blend.alpha_dst,
		d->depth_bias_factor, d->depth_bias_units };
	memcpy(v, t, sizeof t);
}
static uint64_t rc_bytes, rc_cap_bytes;   /* INSTR-31 phase 2: recipes.txt's stored size and cap (0 = uncapped, today) */
static uint32_t rc_cap_mb(void) {
	static int v = -2;
	if (v == -2) {
		const char *e = getenv("RECOMP_SHADER_CACHE_MB");
		long mb = e && *e ? atol(e) : -1;
		if (mb < 0) { const RecompPolicy *p = recomp_runtime_policy(); mb = p->tier != RECOMP_TIER_LEGACY ? (long)p->shader_cache_cap_mb : 0; }
		v = (int)(mb > 0 ? mb : 0);
	}
	return (uint32_t)v;
}
static void rc_write(const char *line, int n) {   /* one record, in one write (another game process may append too) */
	{ const uint32_t cap = rc_cap_mb(); if (cap && !rc_cap_bytes) rc_cap_bytes = (uint64_t)cap << 20; }
	if (rc_cap_bytes && rc_bytes + (uint64_t)n > rc_cap_bytes) {
		static int said; if (!said++) fprintf(stderr, "    gpu: shader recipes: %s reached its cap (%.0f MB, RECOMP_SHADER_CACHE_MB/tier): recording stops, the file stays as it is\n", recipes_file() ? recipes_file() : "recipes.txt", rc_cap_bytes / 1048576.0);
		close(rc.fd); rc.fd = -1; return;
	}
	if (write(rc.fd, line, (size_t)n) != n) { fprintf(stderr, "    gpu: shader recipes: write failed (%s): recording stops\n", strerror(errno)); close(rc.fd); rc.fd = -1; return; }
	rc_bytes += (uint64_t)n;
	rc.recorded++;
}
static int restoring_modules;
static void recipes_load(void);   /* (below) */
/* get_shader made e (from these inputs): its recipe, recorded unless it's known */
static void recipe_note_shader(ShaderEntry *e, int is_frag, const uint32_t sa[256], const UsseVfLayout *vf) {
	if (!recipes_on()) return;
	recipes_load();
	uint32_t read[8]; usse_spirv_sa_read(read);   /* (the translation shader_new just did) */
	uint8_t idx[32], unit[32]; int nsa = 0;
	for (int i = 0; i < 256; i++) if (read[i >> 5] >> (i & 31) & 1) {
		if (nsa == 32) { rc.too_many_sa++; return; }   /* (never seen: a recipe would leave units out) */
		idx[nsa] = (uint8_t)i; unit[nsa++] = (uint8_t)sa[i];
	}
	char text[4096]; const uint64_t id = rc_shader_text(text, sizeof text, e, is_frag, idx, unit, nsa, vf);
	if (!id) return;
	e->rid = id;
	if (rc.fd >= 0 && rc_set_add(id)) {
		char line[4200]; const int n = snprintf(line, sizeof line, "S %016llx %s\n", (unsigned long long)id, text);
		rc_write(line, n);
		if (recipes_verify()) fprintf(stderr, "    gpu: recipes: new %s shader %#x hash %08x/%08x kind %d layout %08x\n", is_frag ? "fragment" : "vertex", e->addr, e->hash, e->hash2, e->kind, e->layout_hash);
	}
}
static void recipe_note_pipe(const GfxDraw *d, const ShaderEntry *vs, const ShaderEntry *fs, int has_depth, int ckind, int depth_ok, int stencil_ok, int cull_sdl, int null_fs) {
	if (!recipes_on() || rc.fd < 0 || !vs->rid || !fs->rid) return;   /* (a shader without a recipe) */
	int32_t v[NPV]; pipe_state(d, has_depth, ckind, depth_ok, stencil_ok, cull_sdl, null_fs, v);
	char line[512]; int n = snprintf(line, sizeof line, "P %016llx %016llx", (unsigned long long)vs->rid, (unsigned long long)fs->rid);
	for (int i = 0; i < NPV; i++) n += snprintf(line + n, sizeof line - n, " %d", v[i]);
	if (rc_set_add(hash_bytes(line, (size_t)n) ^ 0x5049ull << 48)) {
		n += snprintf(line + n, sizeof line - n, "\n"); rc_write(line, n);
		if (recipes_verify()) fprintf(stderr, "    gpu: recipes: new pipeline %08x/%08x kind %d\n", vs->hash, fs->hash, ckind);
	}
}

static uint32_t shader_bucket(uint32_t hash, uint32_t hash2, uint32_t layout_hash) { return (hash ^ hash2 * 0x9E3779B1u ^ layout_hash * 0x85EBCA6Bu) % SHADER_HASH; }
static ShaderEntry *shader_find(uint32_t hash, uint32_t hash2, int kind, uint32_t cube_mask, uint32_t snap_mask, uint32_t layout_hash, int pcf, int points, int fzero) {   /* pcf -1: the shadow filter setting's */
	for (int i = shader_head[shader_bucket(hash, hash2, layout_hash)]; i; i = shaders[i - 1].hnext) { ShaderEntry *x = &shaders[i - 1];
		if (x->hash == hash && x->hash2 == hash2 && x->kind == kind && x->cube_mask == cube_mask && x->snap_mask == snap_mask && x->layout_hash == layout_hash && x->points == points && x->fzero == fzero && x->motion == g_motion_draw
		    && x->pcf == (pcf >= 0 ? pcf : x->pcf_unit >= 0 && shadow_filter_want() ? shadow_pcf_taps() : 0)) return x; }
	return 0;
}
/* prog translated into e (its key fields set): the job that builds it (shader_enqueue), 0 if the translation failed */
static int fetch_uses_sampler(int mode) { return mode == 1 || mode == 5; }

static int shader_translate(ShaderEntry *e, const UsseProgram *prog, const UsseVertexLayout *vl, const UsseFragLayout *fl, const uint32_t sa_tex_unit[256], const UsseVfLayout *vf, ShaderJob *sj) {
	int smp_units[16], nsmp = 0;
	fetch_mode(); canon_vary_on();   /* (sets the translator's FRAGCOLOR mode and varying layout before its first module) */
	uint64_t tb0 = us_now();
	usse_spirv_set_pcf(e->pcf ? e->pcf_unit : -1, e->pcf); usse_spirv_set_points(e->points); usse_spirv_set_fetch_zero(e->fzero >= USSE_FB_LERP_KEEP ? 2 : e->fzero ? 1 : 0); usse_spirv_set_motion(e->motion);
	{ static long pf = -1; if (pf < 0) { const char *v = getenv("RECOMP_PROBE_FPROG"); pf = v ? (long)strtoul(v, 0, 16) : 0; } usse_spirv_set_probe_off(pf && (uint32_t)pf != e->addr); }   /* RECOMP_PROBE_FPROG=<hex addr>: probe that fragment program only, so the textures and framebuffer it reads stay real */
	SpirvModule m = usse_spirv_translate(prog, vl, fl, sa_tex_unit, 16, smp_units, &nsmp, e->kind < 0 ? 0 : e->kind, e->cube_mask, e->snap_mask, vf);
	usse_spirv_set_pcf(-1, 0); usse_spirv_set_points(0); usse_spirv_set_probe_off(0); usse_spirv_set_fetch_zero(0); usse_spirv_set_motion(0);
	uint64_t tb1 = us_now(); t_shader_xlate += tb1 - tb0;
	sync_work_add(WORK_TRANSLATE, tb1 - tb0);
	if (!m.ok) { fprintf(stderr, "    gpu: %#x: %s\n", e->addr, m.err); usse_spirv_free(&m); return 0; }
	int is_frag = usse_is_fragment(prog);
	e->fetch = m.frag_fetch; e->nldst = m.nldst_sa; e->pa_words = m.pa_words; memcpy(e->ldst_sa, m.ldst_sa, sizeof e->ldst_sa);
	e->nsmp = nsmp; memcpy(e->smp_units, smp_units, sizeof smp_units);
	e->spv_hash = hash_bytes(m.words, 4 * (size_t)m.nwords);
#ifdef RECOMP_CODBOD_REPLAY
	/* Private capture dispatch. Runtime uses the primary program until all
 * startup work is complete and the replacement pipeline has succeeded. */
	if (!shader_preparing && is_frag && geometry_matches(e)) {
		const char *probe=getenv("RECOMP_CODBOD_PACKED_PROBE");
		if (probe && !strcmp(probe,"1") && geometry_enabled()) {
			SpirvModule alt=usse_spirv_raw_geometry(prog,fl,sa_tex_unit);
			if (geometry_valid(&alt)) {
				usse_spirv_free(&m);
				m=alt;
				e->spv_hash=RAW_VARIANT;
				fprintf(stderr,"P122 replay geometry\n");
			} else usse_spirv_free(&alt);
		}
	}
#endif
	*sj = (ShaderJob){ e, m, is_frag, nsmp + fetch_uses_sampler(m.frag_fetch) + (is_frag ? m.nldst_sa : 0), is_frag ? 0 : (m.nldst_sa || vs_layout_uniform() ? 2 : 1), e->addr, tb0, tb1 - tb0, 0, 0 };   /* colour and raw-word framebuffer copies each bind one sampler, before the fragment LDST targets */
	{ const uint64_t w[4] = { e->spv_hash, (uint64_t)sj->is_frag, (uint64_t)sj->nsmp, (uint64_t)sj->nsbuf }; e->wkey = hash_bytes(w, sizeof w); }   /* (its key in the shader recipes' warm.txt: the MSL cache's -- the module and its bindings) */
	return 1;
}
static void shader_enqueue(const ShaderJob *sj, int low) {   /* (the worker owns the module now) */
	BuildJob bj = { .low = low, .sj = *sj };
#ifdef RECOMP_CODBOD_REPLAY
	/* Only the diagnostic replay compiles variants outside preflight. */
	if (sj->is_frag && !shader_preparing) {
		const char *probe=getenv("RECOMP_CODBOD_PACKED_PROBE");
		bj.sj.material_probe = probe && !strcmp(probe,"1") && material_capable();
	}
#endif
	sj->e->pending = 1;
	if (!gpu_async() || !build_enqueue(&bj)) shader_build(&bj.sj);
}
/* a new entry and its build (queued with gpu_async); low: a shader recipe's prebuild (bq_head[2]) */
static ShaderEntry *shader_new(uint32_t addr, const UsseProgram *prog, uint32_t hash, uint32_t hash2, const UsseVertexLayout *vl, const UsseFragLayout *fl, const uint32_t sa_tex_unit[256], int kind, uint32_t cube_mask, uint32_t snap_mask,
                               const UsseVfLayout *vf, uint32_t layout_hash, int pcf_unit, int pcf, int points, int fzero, int low) {
	if (nshaders >= MAXSHADER) { static int said; if (!said++) fprintf(stderr, "    gpu: the shader table is full (%d): new programs go to the software path\n", MAXSHADER); return 0; }
	if (!low) { n_shader_builds++; sync_work_add(WORK_SHADER, 1); }
	if (trace_sync()) fprintf(stderr, "gpu trace: shader built for %#x hash %08x/%08x kind %d (%d so far)%s\n", addr, hash, hash2, kind, nshaders + 1, low ? " (recipe)" : "");
	const uint32_t bucket = shader_bucket(hash, hash2, layout_hash);
	ShaderEntry *e = &shaders[nshaders++]; memset(e, 0, sizeof *e); e->hnext = shader_head[bucket]; shader_head[bucket] = nshaders; e->addr = addr; e->hash = hash; e->hash2 = hash2; e->kind = kind; e->cube_mask = cube_mask; e->snap_mask = snap_mask; e->layout_hash = layout_hash;
	e->pcf_unit = pcf_unit; e->pcf = pcf; e->points = points; e->fzero = fzero; e->motion = g_motion_draw; e->low = e->prebuilt = low;
	ShaderJob sj;
	if (shader_translate(e, prog, vl, fl, sa_tex_unit, vf, &sj)) shader_enqueue(&sj, low);
	return e;
}
/* a draw's first use of a shader a recipe prebuilt (RECOMP_SHADER_RECIPES_VERIFY: the module its own inputs make, compared) */
static void recipe_used_shader(ShaderEntry *x, uint32_t addr, const UsseProgram *prog, const UsseVertexLayout *vl, const UsseFragLayout *fl, const uint32_t sa[256], const UsseVfLayout *vf) {
	x->prebuilt = 0; rc.used_sh++;
	sync_work_add(WORK_READY_SHADER, 1);
	if (!recipes_verify()) return;
	int smp_units[16], nsmp = 0;
	usse_spirv_set_motion(x->motion); usse_spirv_set_pcf(x->pcf ? x->pcf_unit : -1, x->pcf); usse_spirv_set_points(x->points); usse_spirv_set_fetch_zero(x->fzero >= USSE_FB_LERP_KEEP ? 2 : x->fzero ? 1 : 0);
	SpirvModule m = usse_spirv_translate(prog, vl, fl, sa, 16, smp_units, &nsmp, x->kind < 0 ? 0 : x->kind, x->cube_mask, x->snap_mask, vf);
	usse_spirv_set_pcf(-1, 0); usse_spirv_set_points(0); usse_spirv_set_fetch_zero(0);
	usse_spirv_set_motion(0);
	const uint64_t h = m.ok ? hash_bytes(m.words, 4 * (size_t)m.nwords) : 0; usse_spirv_free(&m);
	rc.verified++; if (h != x->spv_hash) rc.differ++;
	fprintf(stderr, "    gpu: recipes: draw uses prebuilt %s shader %#x (%08x): %s module (%d of %d differ)\n", x->kind < 0 ? "vertex" : "fragment", addr, x->hash, h == x->spv_hash ? "the same" : "A DIFFERENT", rc.differ, rc.verified);
}

static ShaderEntry *get_shader(uint32_t addr, const UsseProgram *prog, const UsseProgram *vprog, const UsseVertexLayout *vl, const UsseFragLayout *fl, const uint32_t sa_tex_unit[256], int kind, uint32_t cube_mask, uint32_t snap_mask,
                               const UsseVfLayout *vf, uint32_t layout_hash) {   /* vf/layout_hash: a vertex program's GPU-side fetch plan (vf_plan), null/0 for the CPU packer's records (and fragment programs) */
	uint32_t hash = usse_program_hash(prog), hash2 = vprog && !canon_vary_on() ? usse_program_hash(vprog) : 0;
	usse_spirv_key(prog, fl, sa_tex_unit, &kind, &cube_mask, &snap_mask);
	int pcf_unit = kind >= 0 && kind != 5 /* TK_RAW: words, not a colour to average */ ? shadow_unit(addr, hash) : -1, pcf = pcf_unit >= 0 && shadow_filter_want() ? shadow_pcf_taps() : 0;   /* (fragment programs: kind is the target's) */
	const int pts = g_points_draw ? 1 : g_lines_draw && !usse_is_fragment(prog) ? 2 : 0;   /* (a line's fragment program is the plain one) */
	ShaderEntry *x = shader_find(hash, hash2, kind, cube_mask, snap_mask, layout_hash, pcf, pts, g_fzero_draw);
	if (x) {
		if (x->prebuilt) recipe_used_shader(x, addr, prog, vl, fl, sa_tex_unit, vf);
		if (x->low) { x->low = 0; if (shader_pending(x)) bq_promote(x, 0); }
		return x;
	}
	ShaderEntry *e = shader_new(addr, prog, hash, hash2, vl, fl, sa_tex_unit, kind, cube_mask, snap_mask, vf, layout_hash, pcf_unit, pcf, pts, g_fzero_draw, 0);
	if (e && !e->motion && (shader_pending(e) || e->ok)) recipe_note_shader(e, usse_is_fragment(prog), sa_tex_unit, vf);   /* (motion variants aren't recorded: the motion pass is a setting) */
	if (e && kind >= 0 && rc.warm_phase == 5 && rc.p_frag && e->wkey && !*rc_slot(e->wkey ^ WTAG_S)) {   /* a fragment shader neither predicted nor built before, after the predicted pass: say how it differs */
		static uint32_t told[256]; static int ntold; int seen = 0;
		for (int i = 0; i < ntold; i++) seen |= told[i] == hash;
		rc.p_missed++;
		if (!seen) {
			if (ntold < 256) told[ntold++] = hash;
			UsseDraw d; memset(&d, 0, sizeof d); usse_setup_registers(prog, &d, 0, 0);
			uint32_t sa[256]; for (int i = 0; i < 256; i++) sa[i] = d.sa_unit[i] ? d.sa_unit[i] - 1u : d.sa[i].u;
			const uint32_t pcube = usse_spirv_predict_cube(prog, fl, sa);
			uint32_t rd[8]; usse_spirv_sa_read(rd);   /* (the entries shader_new's translation read: its samplers) */
			int sa_differ = 0; for (int i = 0; i < 256; i++) sa_differ += (rd[i >> 5] >> (i & 31) & 1) && (sa[i] & 0xFF) != (sa_tex_unit[i] & 0xFF);
			fprintf(stderr, "    gpu: predicted shaders: fragment %#x (%08x) drawn in a variant not predicted -- cube %#x (predicted %#x), snap %#x, points %d, fzero %d, %d of its samplers not where its own tables put them; built now and recorded for next time\n",
			        addr, hash, cube_mask, pcube, snap_mask, pts, g_fzero_draw, sa_differ);
		}
	}
	return e;
}

/* ---------------------------------------------------------------- textures */
typedef struct { uint32_t addr, format, width, height; int layout; int stale, bc; uint64_t used, checked_frame; SDL_GPUTexture *tex; SDL_GPUSampler *samp[4][2][3][3];
	const void *view_src; uint64_t view_gen; int view_depth; SDL_GPUTextureFormat vfmt; int vfilt, vlinear;   /* a view (see target_view): built from this render target / depth entry at that generation; vfmt: its texture's format (RECOMP_GPU_VIEW_FAST's view_format), vfilt: linear-filtered; vlinear: of an sRGB target -- samples give decoded values, as the target itself does */
	/* change detection (see get_texture): the guest bytes the decode reads, [addr, addr+span); a
	 * content hash per host page of them; the guest write clock when the pages were last checked
	 * (guestwatch.h); hot: rewritten so much every frame that it is hashed once a frame instead of
	 * watched (streak/calm count the frames towards and back out of that); full: the next check
	 * re-hashes every page (and closes them again); nchk: re-checks in frame chk_frame */
	uint32_t span, wclock, nph; uint64_t *ph; int hot, streak, calm, full, nchk; uint64_t big_frame, chk_frame;
	uint64_t chash; int levels; uint64_t bytes; uint32_t art_bytes;
	uint32_t palette; uint64_t phash;   /* P4 / P8: the palette's address (part of the key: the same indices under another palette are
	                                     * another texture) and a hash of its entries (rewritten in place: decoded again) */
	PromptIcon prompt;
	uint8_t sx, sy, soften_corridor_detail, sample_srgb, filter_fine_detail; uint8_t deferred;   /* deferred: RECOMP_GPU_ASYNC_PVRTC put its upload past the present's budget -- the bind retries it (tex_up_defer) and the unchanged fast-paths below must not skip it until the upload lands */
} TexEntry;   /* sx, sy: a view's texels a guest pixel (its source's scale: target_scale) */   /* chash/levels: the uploaded bytes' hash over the whole span and its mip count (get_texture: a texture that moved) */   /* samp[min][mag][addrmode_u][addrmode_v]; layout: GfxTexture's (3 = cube: a 6-layer cube texture) */
/* The texture table: up to MAXTEX entries and tex_budget() bytes of GPU textures (an estimate per entry, TexEntry.bytes), the
 * least recently used one replaced past either. It was a fixed 512 entries: a Killzone area that samples more than that a
 * frame thrashed it -- least-recently-used order evicts exactly what the next frame needs first, so the same 277 textures
 * were decoded and uploaded as new again every frame (250-435 a frame, 47-84 ms; 20-44 fps for 40 s, 2026-10-20). A
 * session's textures came to ~850 MB at most if all were kept. tex_index: the slot last found for an (address, format,
 * size) hash, checked against the entry on use -- a bind no longer scans the table. */
#define MAXTEX 4096
static TexEntry textures[MAXTEX]; static int ntextures; static uint64_t tex_clock, tex_bytes;
#define TEX_INDEX 16384
static uint16_t tex_index[TEX_INDEX];   /* slot + 1, 0 none */
static unsigned tex_key(const GfxTexture *t) {
	uint32_t h = t->data * 0x9E3779B1u ^ t->format * 0x85EBCA77u ^ (t->width << 16 | t->height) * 0xC2B2AE3Du;
	return (h ^ h >> 15) & (TEX_INDEX - 1);
}
/* the GPU texture cache's byte budget. Precedence: RECOMP_GPU_TEX_BUDGET_MB (today's knob, unchanged) > the tier
 * policy (INSTR-31 phase 2: MID 768 MB, LOW 256 MB, HIGH min(1536 MB, 60 % of VRAM), HANDHELD 256 MB) > 1024 MB.
 * Legacy (no tier set) is exactly the old expression; the tier value only applies when the policy is not legacy.
 * INSTR-31 phase 2 also lets RECOMP_AUTO_QUALITY lower it at runtime (gfx_gpu_set_tex_budget_mb); the budget is only
 * an eviction threshold -- a smaller one costs re-uploads, never a wrong frame. */
static uint64_t tex_budget_bytes;
void gfx_gpu_set_tex_budget_mb(uint32_t mb) { if (mb) __atomic_store_n(&tex_budget_bytes, (uint64_t)mb << 20, __ATOMIC_RELAXED); }
static uint64_t tex_budget(void) {
	uint64_t b = __atomic_load_n(&tex_budget_bytes, __ATOMIC_RELAXED);
	if (!b) {
		const char *e = getenv("RECOMP_GPU_TEX_BUDGET_MB");
		long mb = e && atoi(e) > 0 ? atoi(e) : -1;
		if (mb < 0) {
			const RecompPolicy *p = recomp_runtime_policy();
			if (p->tier != RECOMP_TIER_LEGACY && p->gpu_tex_budget_mb) mb = (long)p->gpu_tex_budget_mb;
		}
		b = (uint64_t)(mb > 0 ? mb : 1024) << 20;
		__atomic_store_n(&tex_budget_bytes, b, __ATOMIC_RELAXED);
	}
	return b;
}
/* a content hash over eight independent 64-bit lanes, 64 bytes an iteration: 23 GB/s on this Mac
 * against 3.5 for the single-lane hash it replaces (each lane's multiply chain is the bound, so
 * more lanes run in parallel). Any difference in one word changes its lane's state for good (every
 * step after it is a bijection of the state); lanes fold together at the end. */
#define HASH_STEP(h, w) do { h = (h ^ (w)) * 0x9E3779B97F4A7C15ull; h ^= h >> 29; } while (0)
static uint64_t hash_bytes(const void *p, size_t n) {
	const uint8_t *b = p; size_t i = 0;
	uint64_t h0 = 0x243F6A8885A308D3ull ^ n, h1 = 0x13198A2E03707344ull, h2 = 0xA4093822299F31D0ull, h3 = 0x082EFA98EC4E6C89ull,
	         h4 = 0x452821E638D01377ull, h5 = 0xBE5466CF34E90C6Cull, h6 = 0xC0AC29B7C97C50DDull, h7 = 0x3F84D5B5B5470917ull;
	for (; i + 64 <= n; i += 64) {
		uint64_t w[8]; memcpy(w, b + i, 64);
		HASH_STEP(h0, w[0]); HASH_STEP(h1, w[1]); HASH_STEP(h2, w[2]); HASH_STEP(h3, w[3]);
		HASH_STEP(h4, w[4]); HASH_STEP(h5, w[5]); HASH_STEP(h6, w[6]); HASH_STEP(h7, w[7]);
	}
	for (; i + 8 <= n; i += 8) { uint64_t w; memcpy(&w, b + i, 8); HASH_STEP(h0, w); }
	for (; i < n; i++) HASH_STEP(h1, b[i]);
	uint64_t h = h0;
	HASH_STEP(h, h1); HASH_STEP(h, h2); HASH_STEP(h, h3); HASH_STEP(h, h4); HASH_STEP(h, h5); HASH_STEP(h, h6); HASH_STEP(h, h7);
	return h;
}
static uint64_t gpu_frame_no;   /* counts presents: an unwatched texture's content is checked once per frame (see get_texture) */
/* GXM's SceGxmTextureAddrMode: 0 repeat, 1 mirror, 2 clamp match SDL's REPEAT/MIRROR/CLAMP 1:1; the
 * rest (3 mirror-once, 4 repeat-ignore-border, 5-7 clamp-full/half-border) have no direct SDL
 * equivalent, so fold to the nearest: 3,5,6,7 -> clamp, 4 -> repeat. */
static SDL_GPUSamplerAddressMode gxm_addr_mode(int m) {
	switch (m & 15) {
	case 0: return SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
	case 1: return SDL_GPU_SAMPLERADDRESSMODE_MIRRORED_REPEAT;
	case 2: return SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
	case 4: return SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
	default: return SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;   /* 3, 5, 6, 7 */
	}
}
/* anisotropic filtering (settings "anisotropy" 1 off / 2 / 4 / 8 / 16, default 16; RECOMP_ANISO wins): the
 * Vita samples with little or none, so surfaces at a glancing angle -- floors, walls, roads -- blur into
 * their small mip levels. (Measured 2026-10-10 on two Uncharted replays: no pixel changed, nor with every
 * sampler clamped to mip 0 -- its textures are so low-resolution that nothing on screen minifies at
 * 960x544 and up; it is here for games and scenes that do.)
 * Every linearly minified texture with mip levels gets it; point-sampled ones and those with one level stay
 * exact. One level: lookup tables and render targets, which the Vita never minifies blurrily anyway. Assassin's
 * Creed III: Liberation grades its frame through a 16x256 colour LUT (a 16x16x16 cube unrolled, read bilinearly at
 * coordinates computed from each pixel's colour): with anisotropy the footprint followed the colour's derivatives
 * down the table, averaging its green axis to one value -- green and magenta speckle over every textured surface,
 * in play only (2026-11-22). A change of setting rebuilds the samplers between scenes (gfx_gpu_begin_scene).
 * gfxreplay: off unless asked, so replays compare against the software path exactly. */
static int aniso_cur = -1;
static int aniso_want(void) {
	extern int settings_int(const char *, int);
	const char *e = getenv("RECOMP_ANISO"); int n = e ? atoi(e) : settings_int("anisotropy", 16);
	return n >= 16 ? 16 : n >= 8 ? 8 : n >= 4 ? 4 : n >= 2 ? 2 : 1;
}
static SDL_GPUSampler *tex_sampler(TexEntry *e, int minf, int magf, int addru, int addrv, int miplin) {
	int trilinear = (minf & 3) == 2 || miplin;   /* SCE_GXM_TEXTURE_FILTER_MIPMAP_LINEAR or the mip filter (gfx.h GFX_TEX_MIP_LINEAR): blend the two nearest levels */
	int mi = minf ? (trilinear ? 2 : 1) : trilinear ? 3 : 0;   /* the cache key keeps the mip mode too (it didn't: a texture sampled first with nearest mips kept that sampler for its trilinear draws) */
	minf = minf ? 1 : 0; magf = magf ? 1 : 0;
	SDL_GPUSamplerAddressMode mu = gxm_addr_mode(addru), mv = gxm_addr_mode(addrv);
	int iu = (int)mu, iv = (int)mv;
	if (e->samp[mi][magf][iu][iv]) return e->samp[mi][magf][iu][iv];
	SDL_GPUSamplerCreateInfo ci = {0};
	ci.min_filter = minf ? SDL_GPU_FILTER_LINEAR : SDL_GPU_FILTER_NEAREST;
	ci.mag_filter = magf ? SDL_GPU_FILTER_LINEAR : SDL_GPU_FILTER_NEAREST;
	ci.mipmap_mode = trilinear ? SDL_GPU_SAMPLERMIPMAPMODE_LINEAR : SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
	ci.address_mode_u = mu; ci.address_mode_v = mv; ci.address_mode_w = mu;
	ci.max_lod = 1000.0f;
	if (minf && aniso_cur > 1 && e->levels > 1) {   /* (mipmapped textures only, above) with trilinear mips: Apple GPUs filter anisotropically only between levels (with nearest mips, 16x changed no pixel of a replay), and blending levels removes the mip bands the Vita's nearest-mip sampling shows on floors */
		ci.enable_anisotropy = true; ci.max_anisotropy = (float)aniso_cur; ci.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_LINEAR;
	}
	if (e->soften_corridor_detail && e->levels > 1) {
		/* Preserve the authored mip chain at distance; blend out only the
		 * finest, high-contrast grain visible on the two corridor finishes. */
		ci.min_lod = 1.25f;
		ci.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_LINEAR;
	}
	return e->samp[mi][magf][iu][iv] = SDL_CreateGPUSampler(gpu(), &ci);
}
static void views_release_samplers(void);   /* below, with the views */
static void tex_release_samplers(TexEntry *e) {
	for (int a = 0; a < 4; a++) for (int b = 0; b < 2; b++) for (int c = 0; c < 3; c++) for (int d = 0; d < 3; d++) if (e->samp[a][b][c][d]) { SDL_ReleaseGPUSampler(gpu(), e->samp[a][b][c][d]); e->samp[a][b][c][d] = 0; }
}
/* (address, format, width, height) cache: re-decodes/re-uploads when the guest overwrites a
 * texture's bytes in place (see get_texture's change detection) or its layout changes */
/* a texture decoded from memory a GPU target has since been downloaded over: decode it again */
static void textures_invalidate(uint32_t lo, uint32_t hi) {
	for (int i = 0; i < ntextures; i++) if (textures[i].addr >= lo && textures[i].addr < hi) { textures[i].stale = 1; textures[i].full = 1; textures[i].checked_frame = 0; }
}
/* a sampler unit the fragment program reads but the draw left unbound: sample transparent black
 * (SDL_GPU still requires every declared sampler to be bound to something) instead of the scene's
 * own colour target -- binding the render target currently being drawn into as one of its own
 * inputs is a read-after-write hazard within the same render pass, undefined on real hardware and
 * every modern API alike, not just "the wrong pixels". */
static SDL_GPUTexture *dummy_texture(void) {
	static SDL_GPUTexture *tex; static int tried;
	if (tried) return tex;
	tried = 1;
	SDL_GPUTextureCreateInfo tci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
		.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER, .width = 1, .height = 1, .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
	tex = SDL_CreateGPUTexture(gpu(), &tci);
	if (!tex) return 0;
	uint8_t px[4] = {0, 0, 0, 0};
	SDL_GPUTransferBufferCreateInfo xci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = 4 };
	SDL_GPUTransferBuffer *xb = SDL_CreateGPUTransferBuffer(gpu(), &xci);
	void *map = SDL_MapGPUTransferBuffer(gpu(), xb, true); memcpy(map, px, 4); SDL_UnmapGPUTransferBuffer(gpu(), xb);
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu()); SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
	SDL_GPUTextureTransferInfo src = { .transfer_buffer = xb, .pixels_per_row = 1, .rows_per_layer = 1 };
	SDL_GPUTextureRegion dst = { .texture = tex, .w = 1, .h = 1, .d = 1 };
	SDL_UploadToGPUTexture(cp, &src, &dst, true);
	SDL_EndGPUCopyPass(cp); SDL_SubmitGPUCommandBuffer(cmd);
	SDL_ReleaseGPUTransferBuffer(gpu(), xb);
	return tex;
}
/* (re)create e->tex for this texture and upload its contents: a 2D texture with every mip level
 * it carries (gfx_soft.c's chain addressing), so the sampler can minify like the hardware
 * instead of aliasing level 0; a cube map (layout 3) as a 6-layer 2D array, one level, its faces
 * in GXM's +X -X +Y -Y +Z -Z order (the shader selects the face: usse_spirv.c's emit_smp) */
/* texture formats whose texels don't survive an 8-bit UNORM upload: signed, 16/32-bit integer,
 * float and depth families (SceGxmTextureBaseFormat S8 .. F32F32, the 16-bit x4 families) -- a
 * deferred renderer's G-buffers (world positions, normals, depth) are these. They upload as
 * RGBA32_FLOAT instead, exactly as the software sampler decodes them. Also the high-numbered
 * ones of the same kind: SBC4 / SBC5 (0x89 / 0x8b), S8S8S8 (0x99) and U2F10F10F10 (0x9a) --
 * Killzone: Mercenary's normalisation cube map is S8S8S8, and as UNORM every direction it
 * returned lost its sign: its lit floors and walls came out a sixth as bright as on the
 * interpreter, the reflections tinted blue */
static int tex_wide(uint32_t format) {
	uint32_t b = format >> 24;
	return b == 0x01 || b == 0x06 || (b >= 0x08 && b <= 0x1f && b != 0x0c) || b == 0x89 || b == 0x8b || b == 0x99 || b == 0x9a;
}
/* UBC1/2/3 (DXT1/3/5) go to the GPU as BC1/2/3 textures, their blocks copied straight from guest
 * memory (gfx_texture_blocks: the software decoder's own block addressing), instead of being
 * decoded here a texel() call per pixel -- that decode was the hottest host function of Unit 13's
 * boot and 725 ms of the first frame of its level (frame_757: ~210 BC textures, mostly 256-512
 * square, swizzled, with mips). Only swizzle 0 (ABGR, the natural order): an SDL GPU texture has
 * no component swizzle, so the others decode as before. UBC4 likewise goes up as BC4 only as
 * SWIZZLE1_R, which is exactly how a BC4_R texture samples, (r, 0, 0, 1); Killzone: Mercenary's
 * UBC4 UI textures are R111 (white, the channel as alpha) and take the decode path.
 * NOT bit-exact with the decode path, by the hardware's arithmetic: Apple's BC decoder (measured
 * on random blocks, every texel matched) expands the endpoints by bit replication as the
 * software does, but interpolates in 6-bit fixed point -- colour (43*e0 + 21*e1 + 32) >> 6, the
 * 3-colour average (e0 + e1 + 1) >> 1, BC3 alpha with weights like 55/64, 46/64 -- where
 * gfx_soft.c's dxt_rgb divides in float and rounds; a texel differs by up to 2/255 (about a third
 * of interpolated texels by 1, ~1.5% by 2). Downstream that is a 1-unit flip of a packed G-buffer
 * byte or of a 10-bit HDR float (4/255 in the 8-bit view) and, on Unit 13's menu, up to 4/255 on
 * 0.05% of the frame. RECOMP_GPU_NO_BC=1 is the exact path. Other GPUs' decoders differ again.
 * Returns the SDL format, or INVALID when this texture takes the decode path. */
static int codbod_srgb_texture(const GfxTexture *t) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		const char *setting = getenv("RECOMP_CODBOD_SRGB_FILTER");
		enabled = title && setting && !strcmp(title, "PCSB00232") && !strcmp(setting, "1");
	}
	const uint32_t base = t->format >> 24;
	return enabled && GFX_TEX_GAMMA(t->format) == 1 && base >= 0x85 && base <= 0x87;
}

static SDL_GPUTextureFormat tex_bc_format(const GfxTexture *t, int cube) {
	static int off = -1; if (off < 0) off = getenv("RECOMP_GPU_NO_BC") != 0;   /* RECOMP_GPU_NO_BC=1: decode every BC texture on the CPU, as before (an A/B check) */
	static int supported[7][2];   /* [format][cube]: 0 unknown, 1 yes, 2 no -- SDL_GPUTextureSupportsFormat once each */
	uint32_t base = t->format >> 24;
	if (off || base < 0x85 || base > 0x88 || ((t->format >> 12) & 7)) return SDL_GPU_TEXTUREFORMAT_INVALID;
	static const SDL_GPUTextureFormat f[] = {
		SDL_GPU_TEXTUREFORMAT_BC1_RGBA_UNORM, SDL_GPU_TEXTUREFORMAT_BC2_RGBA_UNORM,
		SDL_GPU_TEXTUREFORMAT_BC3_RGBA_UNORM, SDL_GPU_TEXTUREFORMAT_BC4_R_UNORM,
		SDL_GPU_TEXTUREFORMAT_BC1_RGBA_UNORM_SRGB, SDL_GPU_TEXTUREFORMAT_BC2_RGBA_UNORM_SRGB,
		SDL_GPU_TEXTUREFORMAT_BC3_RGBA_UNORM_SRGB,
	};
	const int k = (int)base - 0x85 + (codbod_srgb_texture(t) ? 4 : 0);
	if (!supported[k][cube]) {
		supported[k][cube] = SDL_GPUTextureSupportsFormat(gpu(), f[k], cube ? SDL_GPU_TEXTURETYPE_2D_ARRAY : SDL_GPU_TEXTURETYPE_2D, SDL_GPU_TEXTUREUSAGE_SAMPLER) ? 1 : 2;
		if (supported[k][cube] == 2) fprintf(stderr, "    gpu: BC%d%s textures%s not supported by this device: decoded on the CPU\n", (int)base - 0x84, k >= 4 ? " sRGB" : "", cube ? " (array)" : "");
	}
	return supported[k][cube] == 1 ? f[k] : SDL_GPU_TEXTUREFORMAT_INVALID;
}
static uint32_t n_tex_uploads, n_tex_bc;   /* this frame's texture uploads, and how many of them went up as BC blocks */
/* the native BC upload: every level (or cube face) into ONE transfer buffer at its own offset,
 * mapped once (block-aligned offsets, as Metal's buffer-to-texture copy requires of compressed
 * formats). The region is the level's size in texels (max(1, w>>l)): a level smaller than a block
 * (the 2x2 and 1x1 mips) still carries a whole block, and Metal takes a region that reaches the
 * texture's edge without rounding it to the block size; pixels_per_row/rows_per_layer (Vulkan's
 * bufferRowLength/ImageHeight, in texels and a multiple of the block size) are the padded block
 * grid -- Metal derives the row pitch from the region's width itself. */
static uint8_t *tring_begin(uint32_t bytes, uint32_t *off); static int tring_end(SDL_GPUCommandBuffer *cmd, uint32_t lo, uint32_t hi); static SDL_GPUTransferBuffer *tring_map_buffer(void);   /* (the staging ring, below) */
static int upload_texture_bc(TexEntry *e, const GfxTexture *t, int cube, int levels, int layers) {
	size_t total = 0; uint32_t bsz = (t->format >> 24) == 0x85 || (t->format >> 24) == 0x88 ? 8 : 16;   /* UBC1/UBC4: 8-byte blocks */
	GfxTexture lv[16 * 6]; int n = 0;
	size_t off[16 * 6];
	for (int l = 0; l < levels && n < 16 * 6; l++) for (int f = 0; f < layers && n < 16 * 6; f++, n++) {
		if (cube) gfx_texture_face_level(t, f, l, &lv[n]); else gfx_texture_level(t, l, &lv[n]);
		off[n] = total; total += ((size_t)bsz * ((lv[n].width + 3u) / 4) * ((lv[n].height + 3u) / 4) + 15) & ~(size_t)15;
	}
	/* through the staging ring as the decoded uploads go (a transfer buffer created and released per upload was Killzone's
	 * streamed BC textures' 0.8 ms a frame on Vulkan, 2026-10-25); one too big for it takes a buffer of its own */
	if (!total || total > UINT32_MAX) return 0;
	uint32_t base = 0; uint8_t *map = tring_begin((uint32_t)total, &base);
	SDL_GPUTransferBuffer *xb = 0, *src_buf;
	if (map) src_buf = tring_map_buffer();
	else {
		SDL_GPUTransferBufferCreateInfo xci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = (Uint32)total };
		if (!(xb = SDL_CreateGPUTransferBuffer(gpu(), &xci))) return 0;
		if (!(map = SDL_MapGPUTransferBuffer(gpu(), xb, false))) { SDL_ReleaseGPUTransferBuffer(gpu(), xb); return 0; }
		src_buf = xb;
	}
	for (int i = 0; i < n; i++) gfx_texture_blocks(&lv[i], map + base + off[i]);
	SDL_UnmapGPUTransferBuffer(gpu(), src_buf);
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
	SDL_GPUCopyPass *cp = cmd ? SDL_BeginGPUCopyPass(cmd) : NULL;
	if (!cp) {
		if (cmd) SDL_CancelGPUCommandBuffer(cmd);
		if (xb) SDL_ReleaseGPUTransferBuffer(gpu(), xb);
		return 0;
	}
	for (int i = 0; i < n; i++) {
		int l = i / layers, f = i % layers;
		SDL_GPUTextureTransferInfo src = { .transfer_buffer = src_buf, .offset = (Uint32)(base + off[i]), .pixels_per_row = (lv[i].width + 3u) & ~3u, .rows_per_layer = (lv[i].height + 3u) & ~3u };
		SDL_GPUTextureRegion dst = { .texture = e->tex, .mip_level = (Uint32)l, .layer = (Uint32)f, .w = lv[i].width, .h = lv[i].height, .d = 1 };
		SDL_UploadToGPUTexture(cp, &src, &dst, false);
	}
	SDL_EndGPUCopyPass(cp);
	if (xb) {
		const int ok = SDL_SubmitGPUCommandBuffer(cmd);
		SDL_ReleaseGPUTransferBuffer(gpu(), xb);
		if (!ok) return 0;
	} else if (!tring_end(cmd, base, base + (uint32_t)total)) return 0;
	{	/* RECOMP_GPU_DUMP_TEX for a BC texture: the GPU gets blocks, not texels -- write the software decode of level 0 (what those blocks hold, to the hardware decoder's rounding), RGBA8 as for any texture */
		static const char *dt = 0; static int dti = 0; if (!dti) { dti = 1; dt = getenv("RECOMP_GPU_DUMP_TEX"); }
		const char *path = dt ? strchr(dt, ':') : 0;
		if (path && strtoul(dt, 0, 16) == t->data) {
			uint8_t *rgba = malloc(4u * lv[0].width * lv[0].height); gfx_decode_texture_rgba8(&lv[0], rgba);
			FILE *fo = fopen(path + 1, "wb"); if (fo) { fwrite(rgba, 4, (size_t)lv[0].width * lv[0].height, fo); fclose(fo); }
			free(rgba); fprintf(stderr, "gpu: texture %#x went up as BC blocks: dumped their software decode\n", t->data);
		}
	}
	return 1;
}
/* ---- the texture staging ring: one upload transfer buffer the decoded uploads take turns in (TRING_BYTES), each upload's
 * command buffer fenced, and a region written again only once the upload that last used it has finished. A transfer
 * buffer created and released per upload and per mip level cost Killzone 1.4 ms a frame on Vulkan for its ~6 uploads
 * (0.3 on Metal; RECOMP_GPU_STATS's "gpu uploads", 2026-10-21). An upload bigger than a quarter of the ring takes buffers
 * of its own, as before. */
#define TRING_BYTES (64u << 20)
static SDL_GPUTransferBuffer *tring; static uint32_t tring_pos; static uint64_t tring_lap;
typedef struct { SDL_GPUFence *f; uint32_t lo, hi; uint64_t lap; } TringUse;
#define NTRING_USE 256
static TringUse tring_use[NTRING_USE]; static int ntring_use;
static SDL_GPUTransferBuffer *tring_map_buffer(void) { return tring; }
/* Start with room for one maximum eligible upload. Expand only if
 * reusing a region would block. The old transfers have been submitted,
 * so SDL can retire their backing store after GPU completion. */
static uint32_t tring_capacity;
/* Only two growth steps (16 -> 32 -> 64 MiB). SDL owns retirement of
 * the old transfer buffer, but not of the application-owned fences.
 * Recycling a pending Vulkan fence can reset it while still in use.
 * Drain only a signalled prefix, without waiting or blocking uploads. */
static SDL_GPUFence *tring_retired[2 * NTRING_USE];
static int tring_head, tring_tail;
static void tring_collect(void) {
	while (tring_head < tring_tail) {
		SDL_GPUFence *f = tring_retired[tring_head];
		if (!SDL_QueryGPUFence(gpu(), f)) break;
		SDL_ReleaseGPUFence(gpu(), f);
		tring_retired[tring_head++] = NULL;
	}
	if (tring_head == tring_tail) tring_head = tring_tail = 0;
}
static int tring_resize(uint32_t capacity) {
	if (ntring_use > 2 * NTRING_USE - tring_tail) return 0;
	SDL_GPUTransferBufferCreateInfo info = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = capacity };
	SDL_GPUTransferBuffer *next = SDL_CreateGPUTransferBuffer(gpu(), &info);
	if (!next) return 0;
	for (int i = 0; i < ntring_use; i++) tring_retired[tring_tail++] = tring_use[i].f;
#ifdef SDL_MAJOR_VERSION
	if (ntring_use && getenv("RECOMP_GPU_SUBMIT_AUDIT")) fprintf(stderr, "upload growth %u pending %d frame %llu\n", capacity, ntring_use, (unsigned long long)gpu_frame_no);
#endif
	if (tring) SDL_ReleaseGPUTransferBuffer(gpu(), tring);
	tring = next; tring_capacity = capacity;
	ntring_use = 0; tring_pos = 0; tring_lap = 0;
	return 1;
}
static uint8_t *tring_begin(uint32_t bytes, uint32_t *off) {
	if (bytes > TRING_BYTES / 4) return 0;
	if (tring_head < tring_tail) tring_collect();
	if (!tring && !tring_resize(TRING_BYTES / 4)) return 0;
	if (tring_pos + bytes > tring_capacity) { tring_pos = 0; tring_lap++; }
	/* The entries are in submission order. A forward append on the same
	 * lap cannot overlap. Collect small groups instead of polling every
	 * upload. Check older laps even if only one fence is outstanding. */
	if (ntring_use && (tring_use[0].lap != tring_lap || ntring_use >= 8)) {
		int k = 0;
		for (int i = 0; i < ntring_use; i++) {
			TringUse u = tring_use[i];
			if (SDL_QueryGPUFence(gpu(), u.f)) SDL_ReleaseGPUFence(gpu(), u.f);
			else tring_use[k++] = u;
		}
		ntring_use = k;
		/* If every slot is busy, the caller can still upload separately. */
		if (ntring_use == NTRING_USE) return NULL;
		for (int i = 0; i < ntring_use && tring_use[i].lap < tring_lap; i++) {
			TringUse *u = &tring_use[i];
			if (u->lo >= tring_pos + bytes || u->hi <= tring_pos) continue;
			if (tring_capacity < TRING_BYTES && tring_resize(tring_capacity * 2)) break;
			uint64_t t0 = us_now();
			bool done = SDL_WaitForGPUFences(gpu(), true, &u->f, 1);
			t_ring_wait += us_now() - t0; n_ring_waits++; sync_wait_end(SYNC_RING, t0);
			if (!done) return NULL;   /* never overwrite a pending range */
		}
	}
	/* Publish the reservation only after mapping succeeds. A standalone
	 * fallback has exactly bytes of storage and always starts at zero. */
	uint8_t *mapped = SDL_MapGPUTransferBuffer(gpu(), tring, false);
	if (!mapped) return NULL;
	*off = tring_pos;
	tring_pos = (tring_pos + bytes + 255) & ~255u;
	return mapped;
}
static int tring_end(SDL_GPUCommandBuffer *cmd, uint32_t lo, uint32_t hi) {   /* the ring unmapped and the upload's command buffer submitted, fenced */
	SDL_GPUFence *f = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
	if (!f) return 0;
	tring_use[ntring_use++] = (TringUse){ f, lo, hi, tring_lap };
	return 1;
}
/* Keep the GPU allocation format stable when a title reuses a guest address. */
enum { TRACER_STOCK, TRACER_HIDE, TRACER_DIM, TRACER_LOCAL };

static int tracer_mode(void) {
	static int mode = -1;
	if (mode < 0) {
		const char *title = getenv("RECOMP_TITLE");
		const char *value = getenv("RECOMP_CODBOD_HIDE_TRACERS");
		mode = TRACER_STOCK;
		if (title && !strcmp(title, "PCSB00232") && value) {
			if (!strcmp(value, "local")) mode = TRACER_LOCAL;
			else if (!strcmp(value, "dim")) mode = TRACER_DIM;
			else if (!strcmp(value, "1")) mode = TRACER_HIDE;
		}
	}
	return mode;
}
static int tracer_shape(const GfxTexture *t) {
	return t->width == 256 && t->height == 128 &&
	       (t->format == 0x85018000u || t->format == 0x87018000u);
}
static int tracer_signature(const GfxTexture *t) {
	return t->data && hash_bytes(G(t->data),16384) ==
	       (t->format == 0x85018000u ? 0x8b341dbdf1e8f70dull : 0x29c755039de68b91ull);
}
static void dim_tracer_pixels(uint8_t *rgba, size_t count) {
	for (size_t i=0; i<count; i++,rgba+=4)
		for (int c=0;c<3;c++) rgba[c]=(rgba[c]+2)/4;
}
/* Match the source BC3 atlas rather than every particle drawn by its shader. */
static int combat_impact_texture(const GfxTexture *t) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		const char *value = getenv("RECOMP_CODBOD_VISIBLE_IMPACTS");
		enabled = title && value && !strcmp(title, "PCSB00232") && !strcmp(value, "1");
	}
	if (!enabled || !t->data || t->format != 0x87018000u ||
	    !((t->height == 64 && (t->width == 64 || t->width == 512)) ||
	      (t->width == t->height && (t->width == 128 || t->width == 256 || t->width == 1024)))) return 0;
	switch (hash_bytes(G(t->data), 4096)) {
	case 0xfabc1dd035c76dceull: /* brick */
	case 0x34f32d6c7c98d3dfull: /* concrete */
	case 0x6bdfbc3289a8e894ull: /* fabric */
	case 0x1f222d9d5611d84eull: /* generic */
	case 0x4523ed27bf437b33ull: /* glass */
	case 0xcc2eaefd3605aaa0ull: /* metal */
	case 0x22adf956b33f22f9ull: /* plaster */
	case 0x5b865a27db69d4d6ull: /* tile */
	case 0x723a79a87150c220ull: /* wood */
	case 0xe7a6d09abada205aull: /* blood impact */
	case 0x32409b2496a8f0ccull: /* blood splats */
		return 1;
	default: return 0;
	}
}
static void strengthen_impact(uint8_t *rgba, size_t count) {
	for (size_t i = 0; i < count; i++, rgba += 4) {
		unsigned a = rgba[3];
		rgba[3] = (uint8_t)(a + (a * (255 - a) + 127) / 255);
	}
}
static int corridor_detail_texture(const GfxTexture *t) {
	if (t->height != 256 || (t->width != 64 && t->width != 256) ||
	    t->format != 0x85008000u || !t->data) return 0;
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		const char *option = getenv("RECOMP_CODBOD_CORRIDOR_DETAIL");
		enabled = title && option && !strcmp(title,"PCSB00232") && !strcmp(option,"1");
	}
	if (!enabled) return 0;
	uint64_t signature = hash_bytes(G(t->data), 4096);
	return signature == (t->width == 64 ? 0xad5dc298882b9461ull : 0x62c6c7b3412142f4ull);
}

/* Authenticate the high-frequency grate and snow-covered branch materials by
 * content so heap relocation and texture streaming keep the same AA policy. */
static int codbod_fine_detail_texture(const GfxTexture *t) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		enabled = title && !strcmp(title, "PCSB00232") && !getenv("RECOMP_GFX_CHECK");
	}
	if (!enabled || !t->data || t->width != t->height || gfx_texture_levels(t) < 2) return 0;
	const uint32_t format = t->format & 0xff000000u;
	if (!(t->width == 256 && format == 0x83000000u) && !(t->width == 512 && format == 0x85000000u)) return 0;
	const uint64_t signature = hash_bytes(G(t->data), 4096);
	return (t->width == 256 && signature == 0x95e972397ad94416ull) ||
	       (t->width == 512 && signature == 0x0417acd75c406619ull);
}

static float codbod_window_emission_bias(const GfxDraw *d, const UsseProgram *fp, int scale) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		const char *match = getenv("RECOMP_CODBOD_REFERENCE_EMISSION");
		enabled = title && match && !strcmp(title, "PCSB00232") && !strcmp(match, "1");
	}
	if (!enabled) return 0;
	const GfxTexture *diffuse = &d->tex[1], *emission = &d->tex[2];
	if (!diffuse->data || diffuse->format != 0x85008000u || diffuse->width != 256 || diffuse->height != 256 ||
	    !emission->data || emission->format != 0x85008000u || emission->width != 256 || emission->height != 256 ||
	    usse_program_hash(fp) != 0xdff9b981u ||
	    hash_bytes(G(diffuse->data), 4096) != 0x303fe590a869ab5eull ||
	    hash_bytes(G(emission->data), 4096) != 0xe3169d7750e0c821ull) return 0;
	/* Match the reference pane's softer light using its authored emission mip chain.
	 * The scale term offsets the finer hardware derivatives at higher resolution. */
	return 2.0f + log2f((float)scale);
}

PromptIcon (*gfx_prompt_square)(int reload);
void (*gfx_prompt_font_pixels)(const GfxTexture *t, PromptIcon icon, uint8_t *rgba);
static int codbod_reload_hint;

static PromptIcon texture_prompt(const GfxTexture *t) {
	if (gfx_prompt_square && t->width == 1024 && t->height == 1024 &&
	    t->format == 0x7000u && !(t->u_mode & 0x30u) && gfx_texture_levels(t) == 1)
		return gfx_prompt_square(codbod_reload_hint);
	return (PromptIcon){0};
}

enum { CODBOD_ART_EQUIPMENT = 1, CODBOD_ART_THROWBACK, CODBOD_ART_NVG, CODBOD_ART_MODULE, CODBOD_ART_CUTOUT };
static int codbod_hud_clean_art(const GfxTexture *t);

/* The original BC3 textures embed black scanlines under the equipment.
 * Keep the original colored artwork and remove that plate before sampling. */
static void clean_hud_pixels(uint8_t *rgba, unsigned width, unsigned height, int art) {
	if (art == CODBOD_ART_NVG || art == CODBOD_ART_MODULE) {
		/* The left portion is the original D-pad glyph, separate from the icon. */
		const unsigned cut = (art == CODBOD_ART_NVG ? 32u : 30u) * width / 128u;
		for (unsigned y = 0; y < height; ++y)
			memset(rgba + (size_t)y * width * 4, 0, cut * 4);
		return;
	}
	const size_t count = (size_t)width * height;
	for (size_t i = 0; i < count; ++i, rgba += 4) {
		const int r = rgba[0], g = rgba[1], b = rgba[2], a = rgba[3];
		const int rg = r > g ? r : g;
		const int light = rg > b ? rg : b;
		float foreground = (light - 12) / 17.f;
		/* Fully covered equipment artwork also contains dark metal details.
		 * The black scanlines use lower alpha than the opaque sprite. */
		if (art == CODBOD_ART_CUTOUT) foreground = fmaxf(foreground, (a - 79) / 20.f);
		if (art == CODBOD_ART_THROWBACK && 5*r > 8*g)
			foreground = fmaxf((a - 145) / 55.f, (r - 195) / 24.f);
		int opacity = art == CODBOD_ART_THROWBACK ? (4*a + 2)/5 : (12*a + 2)/5;
		if (opacity > 210) opacity = 210;
		rgba[3] = (uint8_t)lroundf(opacity * fminf(1, fmaxf(0, foreground)));
	}
}

#include "gfx_hud_artwork.h"

static void upload_texture(TexEntry *e, const GfxTexture *t, PromptIcon prompt) {
	int cube = ((t->u_mode >> 4) & 3) == 3, levels = cube ? gfx_texture_cube_levels(t) : gfx_texture_levels(t), layers = cube ? 6 : 1;
	if (levels < 1 || levels > 16) goto upload_failed;
	const int had_mips = e->levels > 1;
	e->chash = hash_bytes(G(t->data), e->span); e->levels = levels;   /* what the GPU texture holds (~10 us for 256 KB) */
	e->prompt = prompt;
	int wide = tex_wide(t->format); uint32_t bpp = wide ? 16 : 4;
	const uint32_t fmtbase = t->format & 0xff000000u;
	const int pvrtc_up = fmtbase >= 0x80000000u && fmtbase <= 0x83000000u;   /* the PVRTC family (gfx_soft.c's decode branch): a level may come pre-decoded off the bind path (RECOMP_GPU_ASYNC_PVRTC) */
	batch_retire(e->tex, "texture re-upload");   /* its own command buffer runs before the pending draws that sampled the old content */
	const int soften = corridor_detail_texture(t);
	const int fine_detail = !cube && codbod_fine_detail_texture(t);
	if (fine_detail && getenv("RECOMP_CODBOD_DETAIL_TRACE"))
		fprintf(stderr, "CoD detail texture: %#x %ux%u levels %d\n", t->data, t->width, t->height, levels);
	if (had_mips != (levels > 1) || soften != e->soften_corridor_detail)
		tex_release_samplers(e);
	e->soften_corridor_detail = soften;   /* (anisotropy follows the mips: tex_sampler) */
	e->filter_fine_detail = fine_detail;
	e->layout = (t->u_mode >> 4) & 7;
	n_tex_uploads++;
	if (!prompt.style && levels == 1 && e->layout == 1 && (t->format >> 24) == 0x87 &&
	    e->span == (uint64_t)t->width * t->height && upload_hud_art(e, t)) return;
	if (e->art_bytes) {
		if (e->tex) SDL_ReleaseGPUTexture(gpu(), e->tex);
		e->tex = NULL;
		e->art_bytes = 0;
	}
	const int tracer_candidate = tracer_mode() == TRACER_DIM && tracer_shape(t);
	const int dim = tracer_candidate && tracer_signature(t);
	const int impact = combat_impact_texture(t);
	const int hud_art = t->format == 0x87000000u && e->layout == 1 && t->width == 128 &&
	                    (t->height == 128 || t->height == 64 || t->height == 32) ? codbod_hud_clean_art(t) : 0;
	if ((impact || hud_art) && e->bc && e->tex) {
		SDL_ReleaseGPUTexture(gpu(), e->tex);
		e->tex = NULL;
		e->bc = 0;
	}
	SDL_GPUTextureFormat bc = (tracer_candidate || impact || hud_art) ? SDL_GPU_TEXTUREFORMAT_INVALID : tex_bc_format(t, cube);
	if (bc != SDL_GPU_TEXTUREFORMAT_INVALID) {
		/* the cache re-uploads in place only for the same address/format/size, which makes the same
		 * decision -- unless creating the BC object failed the first time and the entry went RGBA */
		if (e->tex && !e->bc) goto decode;
		if (!e->tex) {
			SDL_GPUTextureCreateInfo tci = { .type = cube ? SDL_GPU_TEXTURETYPE_2D_ARRAY : SDL_GPU_TEXTURETYPE_2D, .format = bc,
				.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER, .width = t->width, .height = t->height, .layer_count_or_depth = (Uint32)layers, .num_levels = (Uint32)levels, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
			e->tex = SDL_CreateGPUTexture(gpu(), &tci);
			if (!e->tex) fprintf(stderr, "    gpu: BC texture %ux%u fmt %#x layout %d: SDL_CreateGPUTexture failed (%s): decoding it instead\n", t->width, t->height, t->format, e->layout, SDL_GetError());
			e->bc = e->tex != 0;
			e->sample_srgb = e->bc && codbod_srgb_texture(t);
		}
		if (e->tex) {
			if (upload_texture_bc(e, t, cube, levels, layers)) n_tex_bc++;
			else goto upload_failed;
			return;
		}
	}
decode:
	if (!e->tex) {
		const SDL_GPUTextureType type = cube ? SDL_GPU_TEXTURETYPE_2D_ARRAY : SDL_GPU_TEXTURETYPE_2D;
		const SDL_GPUTextureFormat srgb = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM_SRGB;
		const int linear_sample = codbod_srgb_texture(t) &&
		                          SDL_GPUTextureSupportsFormat(gpu(), srgb, type, SDL_GPU_TEXTUREUSAGE_SAMPLER);
		const SDL_GPUTextureFormat plain = wide ? SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT : SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
		SDL_GPUTextureCreateInfo tci = { .type = type, .format = linear_sample ? srgb : plain,
			.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER, .width = t->width, .height = t->height, .layer_count_or_depth = (Uint32)layers, .num_levels = (Uint32)levels, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
		e->tex = SDL_CreateGPUTexture(gpu(), &tci);
		e->sample_srgb = e->tex && linear_sample;
		if (!e->tex && linear_sample) {
			tci.format = plain;
			e->tex = SDL_CreateGPUTexture(gpu(), &tci);
		}
		if (!e->tex) { fprintf(stderr, "    gpu: texture %ux%u fmt %#x layout %d: SDL_CreateGPUTexture failed: %s\n", t->width, t->height, t->format, e->layout, SDL_GetError()); return; }
	}
	{	/* through the staging ring: each level decoded straight into it */
		uint32_t total = 0;
		for (int l = 0; l < levels; l++) for (int f = 0; f < layers; f++) {
			GfxTexture lv;
			if (cube) gfx_texture_face_level(t, f, l, &lv); else gfx_texture_level(t, l, &lv);
			uint64_t bytes = (uint64_t)bpp * lv.width * lv.height;
			if (!bytes || bytes + 15 > UINT32_MAX - total) goto upload_failed;
			total += ((uint32_t)bytes + 15) & ~15u;
		}
		uint32_t base; uint64_t tx0 = us_now();
		uint8_t *map = tring_begin(total, &base);
		t_up_xfer += us_now() - tx0;
		if (map) {
			/* SDL requires unmapping before the first upload is recorded.
			 * Keep only region metadata, never a second copy of the pixels. */
			struct { uint32_t offset, width, height; } regions[16 * 6];
			int count = 0;
			uint32_t off = base;
			for (int l = 0; l < levels; l++) for (int f = 0; f < layers; f++) {
				GfxTexture lv; if (cube) gfx_texture_face_level(t, f, l, &lv); else gfx_texture_level(t, l, &lv);
				uint64_t td0 = us_now();
				int pre = !wide && pvrtc_up && gfx_pvrtc_pending_take(&lv, e->chash, map + off);   /* a finished off-thread decode's image, its bytes validated against this upload's whole-span hash */
				if (pre) sync_work_add(WORK_PVRTC_USES, 1);
				else if (wide) gfx_decode_texture_f32(&lv, (float *)(map + off)); else gfx_decode_texture_rgba8(&lv, map + off);
				if (prompt.style) gfx_prompt_font_pixels(&lv, prompt, map + off);
				if (dim) dim_tracer_pixels(map + off, (size_t)lv.width * lv.height);
				if (impact) strengthen_impact(map + off, (size_t)lv.width * lv.height);
				if (hud_art) clean_hud_pixels(map + off, lv.width, lv.height, hud_art);
				t_up_decode += us_now() - td0;
				{	static const char *dt = 0; static int dti = 0; if (!dti) { dti = 1; dt = getenv("RECOMP_GPU_DUMP_TEX"); }   /* (as the path below: level 0 as the GPU receives it) */
					const char *path = dt ? strchr(dt, ':') : 0;
					if (path && l == 0 && f == 0 && strtoul(dt, 0, 16) == t->data) { FILE *o = fopen(path + 1, "wb"); if (o) { fwrite(map + off, bpp, (size_t)lv.width * lv.height, o); fclose(o); } }
				}
				regions[count].offset = off;
				regions[count].width = lv.width;
				regions[count++].height = lv.height;
				off += (bpp * lv.width * lv.height + 15) & ~15u;
			}
			SDL_UnmapGPUTransferBuffer(gpu(), tring);
			uint64_t ts0 = us_now();
			SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
			SDL_GPUCopyPass *cp = cmd ? SDL_BeginGPUCopyPass(cmd) : NULL;
			if (!cp) {
				if (cmd) SDL_CancelGPUCommandBuffer(cmd);
				goto upload_failed;
			}
			for (int i = 0; i < count; ++i) {
				SDL_GPUTextureTransferInfo src = { .transfer_buffer = tring, .offset = regions[i].offset,
				    .pixels_per_row = regions[i].width, .rows_per_layer = regions[i].height };
				SDL_GPUTextureRegion dst = { .texture = e->tex, .mip_level = (Uint32)(i / layers),
				    .layer = (Uint32)(i % layers), .w = regions[i].width, .h = regions[i].height, .d = 1 };
				SDL_UploadToGPUTexture(cp, &src, &dst, false);
			}
			SDL_EndGPUCopyPass(cp);
			if (!tring_end(cmd, base, base + total)) goto upload_failed;
			t_up_submit += us_now() - ts0;
			return;
		}
	}
	uint8_t *rgba = malloc((size_t)bpp * t->width * t->height);
	/* one transfer buffer per upload: re-mapping a single buffer with `cycle` inside one copy pass
	 * left every upload after the first reading uninitialised memory (the cube faces came out as
	 * Metal's magenta fill; mip levels past 0 the same way) -- the buffers are released once the
	 * command buffer is submitted */
	SDL_GPUTransferBuffer *xbs[6 * 16]; int nxb = 0;
	if (!rgba) goto upload_failed;
	uint64_t tu0 = us_now();
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
	SDL_GPUCopyPass *cp = cmd ? SDL_BeginGPUCopyPass(cmd) : NULL;
	if (!cp) goto cancel_upload;
	t_up_submit += us_now() - tu0;
	for (int l = 0; l < levels; l++) for (int f = 0; f < layers; f++) {
		GfxTexture lv; if (cube) gfx_texture_face_level(t, f, l, &lv); else gfx_texture_level(t, l, &lv);
		uint64_t td0 = us_now();
		int pre = !wide && pvrtc_up && gfx_pvrtc_pending_take(&lv, e->chash, rgba);   /* (as the staging ring's path above) */
		if (pre) sync_work_add(WORK_PVRTC_USES, 1);
		else if (wide) gfx_decode_texture_f32(&lv, (float *)rgba); else gfx_decode_texture_rgba8(&lv, rgba);
		if (prompt.style) gfx_prompt_font_pixels(&lv, prompt, rgba);
		if (dim) dim_tracer_pixels(rgba, (size_t)lv.width * lv.height);
		if (impact) strengthen_impact(rgba, (size_t)lv.width * lv.height);
		if (hud_art) clean_hud_pixels(rgba, lv.width, lv.height, hud_art);
		t_up_decode += us_now() - td0;
		{	/* RECOMP_GPU_DUMP_TEX=hexaddr:path: that texture's level 0 as the GPU receives it (RGBA floats when wide, RGBA8 otherwise) -- gfxreplay's RECOMP_REPLAY_TEX writes the software sampler's view of the same texture, for a byte-level comparison */
			static const char *dt = 0; static int dti = 0; if (!dti) { dti = 1; dt = getenv("RECOMP_GPU_DUMP_TEX"); }
			const char *path = dt ? strchr(dt, ':') : 0;
			if (path && l == 0 && f == 0 && strtoul(dt, 0, 16) == t->data) { FILE *o = fopen(path + 1, "wb"); if (o) { fwrite(rgba, bpp, (size_t)lv.width * lv.height, o); fclose(o); } }
		}
		uint64_t tx0 = us_now();
		SDL_GPUTransferBufferCreateInfo xci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = bpp * lv.width * lv.height };
		SDL_GPUTransferBuffer *xb = SDL_CreateGPUTransferBuffer(gpu(), &xci);
		if (!xb) goto cancel_upload;
		xbs[nxb++] = xb;
		void *map = SDL_MapGPUTransferBuffer(gpu(), xb, false);
		if (!map) goto cancel_upload;
		memcpy(map, rgba, (size_t)bpp * lv.width * lv.height); SDL_UnmapGPUTransferBuffer(gpu(), xb);
		t_up_xfer += us_now() - tx0;
		SDL_GPUTextureTransferInfo src = { .transfer_buffer = xb, .pixels_per_row = lv.width, .rows_per_layer = lv.height };
		SDL_GPUTextureRegion dst = { .texture = e->tex, .mip_level = (Uint32)l, .layer = (Uint32)f, .w = lv.width, .h = lv.height, .d = 1 };
		SDL_UploadToGPUTexture(cp, &src, &dst, false);
	}
	uint64_t ts0 = us_now();
	SDL_EndGPUCopyPass(cp);
	const int uploaded = SDL_SubmitGPUCommandBuffer(cmd);
	for (int i = 0; i < nxb; i++) SDL_ReleaseGPUTransferBuffer(gpu(), xbs[i]);
	t_up_submit += us_now() - ts0;
	free(rgba);
	if (uploaded) return;
	goto upload_failed;
cancel_upload:
	if (cp) SDL_EndGPUCopyPass(cp);
	if (cmd) SDL_CancelGPUCommandBuffer(cmd);
	for (int i = 0; i < nxb; i++) SDL_ReleaseGPUTransferBuffer(gpu(), xbs[i]);
	free(rgba);
upload_failed:
	fprintf(stderr, "gpu: texture upload failed at %#x (%s)\n", t->data, SDL_GetError());
	e->levels = 0;  /* invalidate the view so a later lookup retries */
}
/* TexEntry.bytes, and the table's total: its GPU texture's size, about (BC counted at a byte a texel, the most it takes; mips
 * a third more) */
static void tex_account(TexEntry *e) {
	const uint64_t px = (uint64_t)e->width * e->height * (e->layout == 3 ? 6 : 1);
	const uint64_t b = e->tex ? (e->art_bytes ? e->art_bytes :
	                   (e->bc ? px : px * (tex_wide(e->format) ? 16 : 4)) * 4 / 3) : 0;
	tex_bytes += b - e->bytes; e->bytes = b;
}
static uint32_t n_tex_up_deferred;   /* this frame's uploads tex_up_defer put past the present's budget (RECOMP_GPU_ASYNC_PVRTC) */
/* RECOMP_GPU_ASYNC_PVRTC (default OFF: the A/B decides): the present's synchronous upload budget is spent.
 * The bind defers -- the draw keeps the entry's uploaded content (never a placeholder: an entry with no GPU
 * texture of its own binds the unbound-unit fallback, as bind_unit already does), the PVRTC decode kicks
 * off-thread below, and the next bind cycle finds the image ready and uploads it for a memcpy. Until it
 * lands, `deferred` keeps every "nothing changed" fast-path of get_texture from skipping the retry. */
static int codbod_immediate_texture(const TexEntry *e);
static int tex_up_defer(TexEntry *e) {
	if (!gfx_pvrtc_async_on() || tex_up_spent < TEX_UP_BUDGET_US) return 0;
	if (codbod_immediate_texture(e)) return 0;
	e->deferred = 1; n_tex_up_deferred++;
	sync_work_add(WORK_DEFERRED, 1);
	return 1;
}
/* the deferred texture's levels kicked on gfx_soft.c's decode pool: the kick returns instead of waiting,
 * and the next bind cycle's upload_texture copies the ready image in (gfx_pvrtc_pending_take). Only the
 * PVRTC family (gfx_soft.c's decode branch's bases) has an off-thread decode to win by. */
static void tex_predecode_kick(const GfxTexture *t, uint64_t bytes_hash) {
	const uint32_t base = t->format & 0xff000000u;
	if (!gfx_pvrtc_async_on() || base < 0x80000000u || base > 0x83000000u) return;
	const int cube = ((t->u_mode >> 4) & 3) == 3;
	const int levels = cube ? gfx_texture_cube_levels(t) : gfx_texture_levels(t), layers = cube ? 6 : 1;
	for (int l = 0; l < levels; l++) for (int f = 0; f < layers; f++) {
		GfxTexture lv; if (cube) gfx_texture_face_level(t, f, l, &lv); else gfx_texture_level(t, l, &lv);
		gfx_pvrtc_predecode(&lv, bytes_hash);
	}
}
/* ---- change detection. The CPU rewrites textures in place -- Unit 13 draws its menu text into a
 * glyph atlas between frames (a 4 KB-prefix hash missed that: no menu text) -- and a texture the
 * CPU changed must be re-uploaded before the first draw that samples it. Hashing every bound
 * texture whole once a frame did that, at 27 ms of host time on the heavy level frame (frame_757).
 * Now the host pages under each cached texture are read-only (guestwatch.c): the first write to
 * one faults and stamps it with the guest write clock, and a bind costs a load of that clock while
 * nothing is written; after a write only the textures with a page stamped since their last check
 * re-hash, and only those pages (a content hash per page: a write to other data sharing a
 * texture's first or last page re-hashes one page and uploads nothing). The check runs at every
 * bind, not once a frame, so a CPU write between two draws is seen by the second -- what the
 * software path, reading memory at each draw, sees. RECOMP_GPU_NO_TEX_WATCH=1: every texture
 * hashed once a frame as before (still per page, on the faster hash);
 * RECOMP_GPU_TEX_WATCH_VERIFY=1: every watched texture is also hashed whole once a frame and a
 * change the watch didn't flag is reported -- the check that no host write path was missed. */
static int tex_verify(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_GPU_TEX_WATCH_VERIFY") != 0; return v; }
static uint32_t n_tex_binds, n_tex_checked, n_tex_changed, n_tex_new, n_tex_moved, n_tex_missed, n_tex_deferred; static uint64_t n_pages_hashed;
/* the guest bytes a texture's decode reads: every mip level (gfx_soft.c's chain addressing: the
 * level after the last starts where the texture ends), the six faces of a cube, the rows of a
 * strided one, block-compressed ones by whole blocks. (The 4 MB-capped w*h*4 bytes hashed before
 * missed the mip tail of RGBA8 textures and ran 2-8x past the end of the 1- and 2-byte and
 * block-compressed formats into unrelated memory, re-uploading on writes that weren't theirs.) */
static uint32_t tex_span(const GfxTexture *t) {
	GfxTexture x; int layout = (t->u_mode >> 4) & 3;
	if (layout == 3) gfx_texture_face(t, 6, &x);
	else if (t->format & 0xfff) { int b = gfx_texture_bpp(t); return (uint32_t)(t->format & 0xfff) * t->height * (uint32_t)(b ? b : 4); }   /* strided linear: level 0 only, stride x height texels. (Measured as one cube face it came out a whole power-of-two mip chain -- Killzone's 240x136 quarter-res depth, stride 256, as 0x55800 bytes: it "overlapped" the colour target after it, downloaded at each of its 5 binds a frame) */
	else gfx_texture_level(t, gfx_texture_levels(t), &x);
	return x.data - t->data;
}
static uint32_t tex_pages(uint32_t addr, uint32_t span) { int sh = gwatch_page_shift(); return span ? (uint32_t)((((uint64_t)addr + span - 1) >> sh) - (addr >> sh) + 1) : 0; }
/* re-hash e's pages -- every one (`all`), or those stamped after `since` -- against the stored
 * hashes; returns how many changed. With `watched`, a changed page that was not stamped is counted
 * in *missed (RECOMP_GPU_TEX_WATCH_VERIFY: a host write that went round the watch). */
static uint32_t tex_rehash(TexEntry *e, int all, int watched, uint32_t since, uint32_t *missed) {
	int sh = gwatch_page_shift(); uint32_t p0 = e->addr >> sh, changed = 0;
	uint64_t end = (uint64_t)e->addr + e->span;
	for (uint32_t i = 0; i < e->nph; i++) {
		int flagged = watched && gwatch_page_clock(p0 + i) > since;
		if (!all && !flagged) continue;
		uint64_t lo = (uint64_t)(p0 + i) << sh, hi = lo + ((uint64_t)1 << sh);
		if (lo < e->addr) lo = e->addr;
		if (hi > end) hi = end;
		uint64_t h = hash_bytes(G((uint32_t)lo), (size_t)(hi - lo)); n_pages_hashed++;
		if (h != e->ph[i]) { e->ph[i] = h; changed++; if (watched && !flagged) (*missed)++; }
	}
	return changed;
}
/* watched or hot: a write fault costs ~6 us a page, hashing a 16 KB page ~0.7 us -- so a texture
 * with more than a quarter of its pages rewritten in each of 3 consecutive frames (a movie frame, a
 * CPU-animated texture) stops being watched and is hashed whole at its first bind of each frame
 * instead (staleness: none across frames -- the first draw of a frame sees whatever the CPU wrote
 * before it -- but a write between two draws of one frame is seen only next frame, as before
 * this cache had a watch), until 30 frames in a row find it unchanged */
static void tex_policy(TexEntry *e, uint32_t changed) {
	if (!e->hot) {
		if (!changed || changed * 4 <= e->nph || e->big_frame == gpu_frame_no + 1) return;
		e->streak = e->big_frame == gpu_frame_no ? e->streak + 1 : 1; e->big_frame = gpu_frame_no + 1;
		if (e->streak >= 3) { e->hot = 1; e->calm = 0; if (trace_sync()) fprintf(stderr, "gpu trace: texture %#x %ux%u rewritten every frame: hashed each frame, not watched\n", e->addr, e->width, e->height); }
	} else {
		e->calm = changed ? 0 : e->calm + 1;
		if (e->calm >= 30) { e->hot = 0; e->streak = 0; e->full = 1; if (trace_sync()) fprintf(stderr, "gpu trace: texture %#x %ux%u stable again: watched\n", e->addr, e->width, e->height); }
	}
}
/* a P4 / P8 texture's palette entries, hashed (0 for every other format): the page watch covers the indices only */
static uint64_t tex_palette_hash(const GfxTexture *t) {
	const uint32_t b = t->format & 0xff000000u;
	if (!t->palette || (b != 0x94000000u && b != 0x95000000u)) return 0;
	return hash_bytes(G(t->palette), b == 0x94000000u ? 64 : 1024) | 1;
}
static TexEntry *get_texture(const GfxTexture *t) {
	uint64_t th0 = us_now();
	int layout = (t->u_mode >> 4) & 7, watch = gwatch_on();
	const int cube = (layout & 3) == 3;
	const int levels = cube ? gfx_texture_cube_levels(t) : gfx_texture_levels(t);
	const uint32_t cube_span = cube ? tex_span(t) : 0;
	n_tex_binds++;
	TexEntry *e = 0;   /* one entry per (address, format, size): a layout change re-decodes it in place */
	const unsigned key = tex_key(t);
	#define TEX_MATCH(x) ((x)->addr == t->data && (x)->format == t->format && (x)->width == t->width && (x)->height == t->height && (x)->palette == t->palette)
	{ int hint = tex_index[key] - 1; if (hint >= 0 && hint < ntextures && TEX_MATCH(&textures[hint])) e = &textures[hint]; }
	if (!e) for (int i = 0; i < ntextures; i++) { TexEntry *x = &textures[i]; if (TEX_MATCH(x)) { e = x; tex_index[key] = (uint16_t)(i + 1); break; } }
	#undef TEX_MATCH
	const int same_view = e && e->layout == layout && e->levels == levels;
	/* Two one-level cube descriptors can reserve different amounts per face. */
	const int same_storage = same_view && (!cube || e->span == cube_span);
	const PromptIcon prompt = texture_prompt(t);
	const int prompt_changed = e && memcmp(&e->prompt, &prompt, sizeof prompt);
	const uint64_t pal = tex_palette_hash(t);
	if (same_view && e->ph && e->phash != pal && e->span == (cube ? cube_span : tex_span(t))) {   /* its palette rewritten: the same indices, decoded again */
		e->phash = pal; e->used = ++tex_clock; e->checked_frame = gpu_frame_no + 1; e->deferred = 0; n_tex_changed++; t_texhash += us_now() - th0;
		uint64_t tu0 = us_now(); upload_texture(e, t, prompt); tex_account(e); if (!e->levels || !e->tex) return NULL; texture_upload_timing(tu0);
		return e;
	}
	if (same_storage && e->ph && !e->full) {   /* the common case: nothing written over it since its last check */
		int fresh = watch && !e->hot ? gwatch_unchanged(e->addr, e->span, &e->wclock) && (!tex_verify() || e->checked_frame == gpu_frame_no + 1)
		                             : e->checked_frame == gpu_frame_no + 1;   /* hot, or no watch: once a frame */
		/* a texture whose pages keep being written within a frame (a page it shares with data the game
		 * rewrites between draws) re-checks at most 4 times a frame -- a fault and a page hash each;
		 * its later binds that frame use what was uploaded, and the stamps left open bring the first
		 * bind of the next frame back here (the once-a-frame guarantee) */
		if (!fresh && watch && !e->hot && !tex_verify() && e->chk_frame == gpu_frame_no + 1 && e->nchk >= 4) { fresh = 1; n_tex_deferred++; }
		if (fresh && !prompt_changed && !e->deferred) { e->used = ++tex_clock; t_texhash += us_now() - th0; return e; }
	}
	uint32_t span = cube ? cube_span : tex_span(t);
	if (same_view && e->ph && e->span == span) {
		/* a re-check: the pages stamped since the last one; every page when the texture isn't watched,
		 * after a target download over it (`stale`) or coming back from hot */
		int watched = watch && !e->hot && !e->full, all = !watched || tex_verify();
		uint32_t since = e->wclock, missed = 0;
		if (watch && !e->hot) e->wclock = gwatch_protect(e->addr, e->span);   /* closed again BEFORE the bytes are read: a write from here on gets a newer stamp */
		uint32_t changed = tex_rehash(e, all, watched, since, &missed);
		n_tex_checked++;
		if (e->chk_frame != gpu_frame_no + 1) { e->chk_frame = gpu_frame_no + 1; e->nchk = 0; }
		e->nchk++;
		if (missed) { n_tex_missed++; fprintf(stderr, "    gpu: texture watch MISSED a write: texture %#x fmt %#x %ux%u, %u of %u pages changed unflagged\n", t->data, t->format, t->width, t->height, missed, e->nph); }
		tex_policy(e, changed);
		e->full = 0; e->checked_frame = gpu_frame_no + 1; e->used = ++tex_clock;
		t_texhash += us_now() - th0;
		/* unchanged: written with the same bytes, or only the other data sharing its first/last
		 * page; `stale` likewise only forces this check -- a static render target viewed as a
		 * texture every frame was re-decoded and re-uploaded every frame. A deferred upload's
		 * retry (RECOMP_GPU_ASYNC_PVRTC) also reaches the upload with nothing changed. */
		if (!changed && !prompt_changed && !e->deferred) { e->stale = 0; return e; }
		if (changed || prompt_changed) {
			if (trace_sync()) fprintf(stderr, "gpu trace: texture %#x fmt %#x %ux%u u%#x re-uploaded: %s (%u of %u pages)\n", t->data, t->format, t->width, t->height, t->u_mode, e->stale ? "a target came down over it and its bytes changed" : "its bytes changed", changed, e->nph);
			e->stale = 0; n_tex_changed++;
		}
		if (tex_up_defer(e)) tex_predecode_kick(t, hash_bytes(G(t->data), span));   /* the decode off the bind path: the next bind cycle uploads the ready image */
		else {
			uint64_t tb0 = plat_now_us(), tu0 = us_now();
			upload_texture(e, t, prompt); tex_account(e); if (!e->levels || !e->tex) return NULL; texture_upload_timing(tu0);
			tex_up_spent += plat_now_us() - tb0; e->deferred = 0;
			if (hitch_log() && us_now() - tu0 > 1000) fprintf(stderr, "    gpu hitch: texture %#x fmt %#x %ux%u layout %d re-uploaded (%s) in %.2f ms\n", t->data, t->format, t->width, t->height, e->layout, e->bc ? "BC blocks" : "decoded", (us_now() - tu0) / 1e3);
		}
		return e;
	}
	if (e) {   /* same slot, another layout or extent: re-decode in place */
		if (trace_sync()) fprintf(stderr, "gpu trace: texture %#x fmt %#x %ux%u u%#x levels %d re-uploaded: texture view changed\n", t->data, t->format, t->width, t->height, t->u_mode, levels);
		/* The immutable image must match the view even when none of its guest bytes changed. */
		if (!same_view && e->tex) {
			batch_retire(e->tex, "texture view changed");
			SDL_ReleaseGPUTexture(gpu(), e->tex);
			e->tex = NULL;
			e->bc = 0;
		}
		free(e->ph); e->ph = 0; e->stale = 0; n_tex_changed++;
	}
	TexEntry *moved = 0; uint64_t ch = 0;
	if (!e) {
		if (!t->width || !t->height) return 0;
		/* a texture whose bytes moved: Killzone compacts its streaming pool with sceGxmTransferCopy every frame (a 2 MB
		 * block 43,712 bytes down), so a dozen BC textures a frame came back at new addresses with the same bytes and were
		 * decoded and uploaded again as new. An entry holding exactly these bytes -- format, size, layout, mip count, span
		 * and a hash of the whole span, as uploaded -- takes the new address instead: its GPU texture is already right. */
		ch = hash_bytes(G(t->data), span);
		for (int i = 1; i < ntextures && !moved; i++) { TexEntry *x = &textures[i];
			if (x->tex && x->chash == ch && x->span == span && x->format == t->format && x->width == t->width && x->height == t->height && x->layout == layout && x->levels == levels && x->palette == t->palette && x->phash == pal) moved = x; }
		if (moved) {
			if (trace_sync()) fprintf(stderr, "gpu trace: texture %#x fmt %#x %ux%u u%#x: the same bytes as the one at %#x -- moved, not uploaded\n", t->data, t->format, t->width, t->height, t->u_mode, moved->addr);
			e = moved; free(e->ph); e->ph = 0; e->addr = t->data; e->stale = 0; n_tex_moved++;
		}
	}
	if (!e) {
		if (ntextures < MAXTEX && (tex_bytes <= tex_budget() || ntextures < 3)) e = &textures[ntextures++];
		else {   /* full (MAXTEX, or the byte budget): the least recently used goes, with its GPU objects (textures[0] is the unbound-unit fallback: kept) */
			e = &textures[1];
			for (int i = 2; i < ntextures; i++) if (textures[i].used < e->used) e = &textures[i];
			if (e->checked_frame == gpu_frame_no + 1) {   /* this frame's own textures don't fit: it thrashes again */
				static int said; if (!said++) fprintf(stderr, "    gpu: the texture cache (%d entries, %llu MB) can't hold one frame's textures: re-uploads every frame from here (RECOMP_GPU_TEX_BUDGET_MB)\n", ntextures, (unsigned long long)(tex_bytes >> 20));
			}
			tex_bytes -= e->bytes;
			batch_retire(e->tex, "texture released");   /* its samplers go too: they are only bound with it */
			if (e->tex) SDL_ReleaseGPUTexture(gpu(), e->tex);
			for (int a = 0; a < 4; a++) for (int b = 0; b < 2; b++) for (int c = 0; c < 3; c++) for (int d = 0; d < 3; d++) if (e->samp[a][b][c][d]) SDL_ReleaseGPUSampler(gpu(), e->samp[a][b][c][d]);
			free(e->ph);
		}
		if (trace_sync()) fprintf(stderr, "gpu trace: texture %#x fmt %#x %ux%u u%#x uploaded: new\n", t->data, t->format, t->width, t->height, t->u_mode);
		memset(e, 0, sizeof *e); e->addr = t->data; e->format = t->format; e->width = t->width; e->height = t->height; e->palette = t->palette; e->phash = pal; n_tex_new++;
	}
	tex_index[key] = (uint16_t)(e - textures + 1);
	e->palette = t->palette; e->phash = pal;
	e->span = span; e->nph = tex_pages(t->data, span); e->ph = calloc(e->nph ? e->nph : 1, sizeof *e->ph);
	e->hot = e->streak = e->calm = e->full = 0; e->big_frame = 0;
	if (watch) e->wclock = gwatch_protect(e->addr, span);   /* before the bytes are hashed and decoded */
	{ uint32_t none = 0; tex_rehash(e, 1, 0, 0, &none); }
	e->checked_frame = gpu_frame_no + 1; e->used = ++tex_clock;
	t_texhash += us_now() - th0;
	if (moved && !memcmp(&e->prompt, &prompt, sizeof prompt) && hash_bytes(G(t->data), span) == ch) return e;   /* (still those bytes now the pages are closed: a write in between uploads as usual) */
	if (tex_up_defer(e)) {   /* the budget (RECOMP_GPU_ASYNC_PVRTC): the decode kicks off-thread, the next bind cycle uploads the ready image; an entry with no GPU texture of its own returns 0 -- bind_unit's unbound-unit fallback, never a placeholder */
		tex_predecode_kick(t, hash_bytes(G(t->data), span));
		return e->tex ? e : 0;
	}
	{ uint64_t tb0 = plat_now_us(), tu0 = us_now(); upload_texture(e, t, prompt); tex_account(e); if (!e->levels || !e->tex) return NULL; texture_upload_timing(tu0); tex_up_spent += plat_now_us() - tb0;
	  if (hitch_log() && us_now() - tu0 > 1000) fprintf(stderr, "    gpu hitch: texture %#x fmt %#x %ux%u layout %d uploaded new (%s) in %.2f ms\n", t->data, t->format, t->width, t->height, e->layout, e->bc ? "BC blocks" : "decoded", (us_now() - tu0) / 1e3); }
	return e;
}

/* ---------------------------------------------------------------- render targets */
typedef struct {
	uint32_t addr, width, height, stride, format;
	uint32_t guest_bpp, guest_end;   /* immutable, unscaled, stride-based */
	uint8_t type;    /* SceGxmColorSurfaceType (GfxTarget.type): the layout guest memory holds this surface in -- the download/upload encoders must use it (Unit 13's G-buffer is tiled; written linearly, the ambient pass read 32x32 blocks of garbage) */
	SDL_GPUTexture *color, *depth;
	SDL_GPUTexture *own_depth;    /* the depth texture get_target made for it, if any -- `depth` is usually the depth table's (a scene binds its surface's: gfx_gpu_begin_scene), which this entry must never release */
	uint32_t fetch_width;   /* allocated texels, excluding unused light-target padding */
	SDL_GPUTexture *fetch_copy;   /* a copy of `color` taken before a FRAGCOLOR draw, for that draw to sample (made on first need) */
	SDL_GPUTexture *lo;           /* render scale > 1: the 1x copy guest-memory syncs go through (made on first need) */
	SDL_GPUTexture *snap;         /* its pixels as its current scene began, copied on the GPU (target_snapshot; made on first need) */
	uint64_t snap_gen;            /* which snapshot that is (a view of it is rebuilt for the next) */
	int sampled;                  /* a GPU draw has read it as a texture (target_view): not a CPU readback buffer (see readback_enqueue) */
	int self_read;                /* a draw of a scene on it sampled the region it was drawing (same_region_read): its scenes start with a download */
	int cpu_reads;                /* the game read its guest memory on the CPU (the read watch, see readback_enqueue): read back after every scene */
	uint64_t graded_queue, graded_gen;
	uint64_t drawn_frame, prev_drawn_frame;   /* the last two frames (gpu_frame_no) a scene drew into it: drawn every frame, or now and then (skip_lossless) */
	uint64_t reconstructed_gen, reconstructed_frame; /* Includes in-place Native AA. */
	int fsr_derived;             /* reconstructed colour at a different resolution */
	int alias_in;                 /* this scene began with another target's bytes handed over (target_alias_sync): not its own last frame (skip_lossless) */
	int cpu_dirty;   /* guest memory was written since the GPU texture was last uploaded (a CPU-fallback draw happened) */
	int gpu_dirty;   /* the GPU texture has content guest memory doesn't (a GPU draw happened since the last download) */
	uint64_t used;   /* last use, for eviction */
	int kind;        /* target_kind: the GPU texture's format family */
	uint64_t gen;    /* write_clock when the GPU texture last got new content (a draw, an upload from guest) */
	uint8_t sx, sy;  /* its texels a guest pixel, across and down: the render scale, or a boosted target's (target_scale) */
	SDL_GPUTexture *mv; uint64_t mv_frame; uint32_t mv_n;   /* the motion target beside it (RECOMP_MV: mv_target), the frame it was
	                                                          * last cleared in (mv_qframe + 1) and its motion draws that frame */
	float mv_ew, mv_eh;           /* how far right and down its motion draws' viewports reached that frame (texels): what of the target the scene fills */
	uint8_t box_said;             /* box_keep has kept guest bytes of it once: logged */
	uint16_t bx0, by0, bx1, by1;  /* the box (guest pixels, end exclusive) the GPU has changed since guest memory last held all of it:
	                               * draws add their region (box_add), an upload or download empties it, a whole-texture write fills
	                               * it. Outside it guest memory is as new as the GPU texture, or newer (box_misses) */
	uint64_t pyr_frame;           /* the frame the bloom-pyramid passes (bright/blur/blend) last wrote it (gpu_frame_no + 1): its first writer of a frame clears the stale tiles the frame's quads don't reach -- last frame's bloom re-composited at old screen positions was the displaced-ghost class (2026-11-29) */
} TargetEntry;
static void box_none(TargetEntry *e) { e->bx0 = e->by0 = e->bx1 = e->by1 = 0; }
static void box_all(TargetEntry *e) { e->bx0 = e->by0 = 0; e->bx1 = (uint16_t)e->width; e->by1 = (uint16_t)e->height; }
static void box_add(TargetEntry *e, int x0, int y0, int x1, int y1) {
	if (x0 < 0) x0 = 0; if (y0 < 0) y0 = 0; if (x1 > (int)e->width) x1 = (int)e->width; if (y1 > (int)e->height) y1 = (int)e->height;
	if (x1 <= x0 || y1 <= y0) return;
	if (e->bx1 <= e->bx0 || e->by1 <= e->by0) { e->bx0 = (uint16_t)x0; e->by0 = (uint16_t)y0; e->bx1 = (uint16_t)x1; e->by1 = (uint16_t)y1; return; }
	if (x0 < e->bx0) e->bx0 = (uint16_t)x0; if (y0 < e->by0) e->by0 = (uint16_t)y0; if (x1 > e->bx1) e->bx1 = (uint16_t)x1; if (y1 > e->by1) e->by1 = (uint16_t)y1;
}
/* the guest bytes [lo, hi) hold no pixel of e's box (bpp: the surface's bytes a pixel): guest memory there is what the GPU
 * texture has, or newer. Linear surfaces only (a tiled one's rows aren't its memory's). LittleBigPlanet keeps a small
 * swizzled texture in the bottom of its 768x1024 downscale atlas, past every region it draws: each frame's read of it waited
 * for the GPU and brought the whole 3 MB target down */
static int box_on(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_GPU_NO_DRAWN_BOX") == 0; return v; }   /* RECOMP_GPU_NO_DRAWN_BOX=1: whole targets down, as before (an A/B check) */
static int box_misses(const TargetEntry *e, uint32_t lo, uint32_t hi, uint32_t bpp) {
	if (!box_on() || e->type != 0 || !bpp || !e->width) return 0;
	if (e->bx1 <= e->bx0 || e->by1 <= e->by0) return 1;
	const uint32_t pitch = bpp * e->width, end = e->addr + pitch * e->height;
	if (lo < e->addr) lo = e->addr; if (hi > end) hi = end;
	if (hi <= lo) return 1;
	const uint32_t o0 = lo - e->addr, o1 = hi - 1 - e->addr, r0 = o0 / pitch, r1 = o1 / pitch;
	for (uint32_t r = r0 > e->by0 ? r0 : e->by0; r <= r1 && r < e->by1; r++) {   /* the rows both cover: a whole row between the first and last meets the box at once */
		const uint32_t c0 = r == r0 ? o0 % pitch / bpp : 0, c1 = r == r1 ? o1 % pitch / bpp : e->width - 1;
		if (c1 >= e->bx0 && c0 < e->bx1) return 0;
	}
	return 1;
}
/* A download or readback writes the whole surface, but only the box is the GPU's: the rest of guest memory is as new as the
 * texture, or newer -- what the game put there itself. LittleBigPlanet draws 408 rows of a 960x544 target and keeps small
 * textures in the rows below; each download wrote the texture's stale rows over them (its speech bubbles' button icons are
 * multiplied by a 2x2 clip mask there, which came back as a dark pixel: the icons vanished). box_keep saves the surface's
 * bytes when the box isn't all of it, box_put_back restores those outside the box after the write. Linear surfaces only. */
static uint8_t *box_keep(uint32_t addr, uint32_t width, uint32_t height, int type, uint32_t bpp, const uint16_t b[4]) {
	if (!box_on() || type != 0 || (!b[0] && !b[1] && b[2] >= width && b[3] >= height)) return 0;
	const size_t n = (size_t)bpp * width * height; uint8_t *k = malloc(n);
	if (k) memcpy(k, G(addr), n);
	return k;
}
static void box_put_back(uint8_t *k, uint32_t addr, uint32_t width, uint32_t height, uint32_t bpp, const uint16_t b[4]) {
	if (!k) return;
	const uint32_t pitch = bpp * width; const int empty = b[2] <= b[0] || b[3] <= b[1];
	for (uint32_t y = 0; y < height; y++) {
		uint8_t *row = G(addr + y * pitch); const uint8_t *was = k + (size_t)y * pitch;
		if (empty || y < b[1] || y >= b[3]) { memcpy(row, was, pitch); continue; }
		if (b[0]) memcpy(row, was, (size_t)b[0] * bpp);
		if (b[2] < width) memcpy(row + (size_t)b[2] * bpp, was + (size_t)b[2] * bpp, (size_t)(width - b[2]) * bpp);
	}
	free(k);
}
/* the GPU format a guest colour format renders into, with enough precision that a download encodes
 * the bits gfx_soft.c's target_write would: 8-bit families as RGBA8, the half-float families (F16,
 * U2F10F10F10, F11F11F10, SE5M9M9M9) as RGBA16F, F32/F32F32 as RGBA32F */
/* TK_U8S: an sRGB U8U8U8U8 colour surface (gfx.h GFX_TGT_GAMMA) -- an sRGB GPU texture, so the
 * shader's linear output is encoded on write and blending happens in linear, as on the hardware;
 * its bytes are the guest's bytes (the round trip is raw). Sampled directly the GPU decodes it, so a
 * non-gamma texture over it gets the shader's re-encode (UsseDrawUniforms.tex_srgb word 1). */
/* TK_HDR10 (opt-in, RECOMP_GPU_HDR_RG11B10=1): a U2F10F10F10 target as R11G11B10_UFLOAT, 4 bytes a
 * texel as on the Vita, instead of RGBA16F's 8. Its alpha reads as 1.0 everywhere (the view decode's
 * 2-bit alpha, a FRAGCOLOR fetch, a DST_ALPHA blend factor), where RGBA16F kept what the shader wrote;
 * HDR values differ by the 11/11/10-bit encoding before the view's own f10 quantisation. An A/B of
 * the lighting passes' bandwidth, off by default until that difference is measured as harmless. (The
 * translator sees it as its own colour kind: a raw-word colour program would lay its words out as
 * bytes there, as it would for RGBA8 -- no program writes raw words into an HDR target.) */
/* TK_RAW: a half-float target (F16F16F16F16, 8 bytes a pixel, linear) that a program writes as raw words (a TY_U32/S32
 * colour: Resistance's G-buffer packs colour bytes into its two words). As RGBA16F each half went through a float on its
 * way in, and every half with a NaN's bit pattern (a byte pair whose high byte is 0x7C-0x7F or 0xFC-0xFF: alpha 255 in
 * every pixel, any colour byte from 124 up) came out as the one canonical NaN, its low byte zeroed: the hard-edged dark
 * blotches on Resistance's walls. As R32G32_FLOAT the words pass through untouched, as an F32F32 target's do (Unit 13's
 * G-buffer); the translator packs a float colour into halves itself (usse_spirv.c, colour kind TK_RAW), and the guest
 * memory round trip copies bytes. Learned at the first such draw (raw_target_note): that scene is drawn as before, the
 * target's next scene is TK_RAW. RECOMP_GPU_NO_RAW=1: RGBA16F as before (an A/B).
 * Not for good: a raw-word target can't blend on the GPU (a blended or FRAGCOLOR draw into one goes to the software path),
 * so the first such draw that writes colours makes it RGBA16F again from its next scene (float_target_note; one that
 * reads and writes raw words, Resistance's G-buffer decals, keeps it raw) -- Need for Speed Most Wanted's
 * 640x368 scene buffer took one raw-word draw while loading and then ran every frame's ~70 blended draws on the CPU, 9 fps
 * (2026-11-22). A target that changes its mind more than twice stays RGBA16F (raw words lose only NaN-patterned halves
 * there; blending stays on the GPU); one RECOMP_GPU_RAW_TARGETS names stays raw. */
enum { TK_U8, TK_F16, TK_F32, TK_U8S, TK_HDR10, TK_RAW };
_Static_assert(TK_RAW == 5, "usse_spirv.c's colour kind 5");
/* The F32 family (F32: one word a pixel, F32F32: two; the Vita has no wider float colour format)
 * renders as R32G32_FLOAT, 8 bytes a texel, not RGBA32F's 16: gfx_soft.c's target_write stores
 * exactly words 0 and 1 of the colour and its decode reads back (r, g, 0, 1), which is what an R32G32
 * texture samples as -- nothing downstream ever read channels b/a (the byte views pick word 0 or 1,
 * the translator's raw-word layout puts word k in channel k and the GPU drops k >= 2, the download
 * encodes two words). Unit 13's F32F32 G-buffer at 16 B/px was twice the write and twice the read of
 * its ~60 light volumes a frame, at every render scale. RECOMP_GPU_F32F32_RGBA=1: RGBA32F as before,
 * also the fallback where R32G32 is no render target format. Decided once, before the first target. */
static int f32_rg(void) {
	static int v = -1;
	if (v < 0) {
		const char *e = getenv("RECOMP_GPU_F32F32_RGBA");
		if (!gpu()) return 0;   /* (no device yet: nothing is created from the answer) */
		v = !(e && *e && *e != '0') && SDL_GPUTextureSupportsFormat(gpu(), SDL_GPU_TEXTUREFORMAT_R32G32_FLOAT, SDL_GPU_TEXTURETYPE_2D, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER);
	}
	return v;
}
static int hdr_rg11b10(void) {
	static int v = -1;
	if (v < 0) {
		const char *e = getenv("RECOMP_GPU_HDR_RG11B10"); int want = e && *e && *e != '0';
		if (!gpu()) return 0;
		v = want && SDL_GPUTextureSupportsFormat(gpu(), SDL_GPU_TEXTUREFORMAT_R11G11B10_UFLOAT, SDL_GPU_TEXTURETYPE_2D, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER);
		if (want && !v) fprintf(stderr, "gpu: R11G11B10_UFLOAT is no render target format here: U2F10F10F10 targets stay RGBA16F\n");
	}
	return v;
}
static int target_kind(uint32_t fmt) {
	switch (fmt & 0xF1800000u) {
	case 0x41000000u: return hdr_rg11b10() ? TK_HDR10 : TK_F16;
	case 0x01000000u: case 0x00800000u: case 0xF0000000u: case 0x21000000u: case 0x31000000u: return TK_F16;
	case 0x10800000u: case 0x11000000u: return TK_F32;
	/* U16, S16: one 16-bit normalised channel, which F32 holds exactly. RGBA8 kept 8 of the 16 bits (and no sign):
	 * LittleBigPlanet draws its shadow depth into a U16 target, and every receiver compared against the top byte */
	case 0x40800000u: case 0x20800000u: return TK_F32;
	default: return GFX_TGT_GAMMA(fmt) && (fmt & 0xF1800000u) == 0 ? TK_U8S : TK_U8;
	}
}
#define MAXRAWT 16
static struct { uint32_t addr, format; int off, flips, pinned; } raw_targets[MAXRAWT]; static int nraw_targets;   /* off: RGBA16F again (float_target_note) */
static int raw_targets_off(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_GPU_NO_RAW") != 0; return v; }
static int raw_target_is(uint32_t addr, uint32_t fmt) {
	static int seeded;   /* RECOMP_GPU_RAW_TARGETS=<hexaddr>[,...]: known from the start (a one-frame capture's replay draws a target's first scene only) */
	if (!seeded) { seeded = 1; const char *v = getenv("RECOMP_GPU_RAW_TARGETS");
		for (char *q = (char *)v; q && *q && nraw_targets < MAXRAWT; ) { uint32_t a = (uint32_t)strtoul(q, &q, 16); if (a) { raw_targets[nraw_targets].addr = a; raw_targets[nraw_targets++].format = 0; } while (*q == ',' || *q == ' ') q++; if (*q && !isxdigit((unsigned char)*q)) break; } }
	for (int i = 0; i < nraw_targets; i++) if (raw_targets[i].addr == addr && (raw_targets[i].format == fmt || (!raw_targets[i].format && (fmt & 0xF1800000u) == 0x01000000u))) return !raw_targets[i].off;
	return 0;
}
static int raw_target_slot(uint32_t addr, uint32_t fmt) { for (int i = 0; i < nraw_targets; i++) if (raw_targets[i].addr == addr && raw_targets[i].format == fmt) return i; return -1; }
static int codbod_lighting_roles_enabled(void) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE"), *option = getenv("RECOMP_CODBOD_LIGHTING_ROLES");
		enabled = title && option && !strcmp(title, "PCSB00232") && !strcmp(option, "1");
	}
	return enabled;
}

static int codbod_lighting_surface(const GfxTarget *t) {
	return t->depth && t->ds_data && !t->type && t->format == 0x00001000u &&
	       t->width == 720 && t->height == 408 && t->stride == 1024 &&
	       t->ds_format == 0x01266000u && t->ds_stride == 1024 && !t->ds_type &&
	       t->ds_force_load && !t->ds_force_store && t->ms_x == 1 && t->ms_y == 1 && !t->scale_mode;
}

static int codbod_accumulation_offset(uint32_t offset) {
	return offset == 0x678000u || offset == 0x818000u;
}

/* Keep the lighting accumulation used by the CoD grade pass in a linear
 * float attachment. Guest transfers still use the declared 8-bit format. */
static int codbod_extended_lighting(const GfxTarget *t) {
	if (t->format != 0x00001000u || t->stride != 1024 || t->height != 408 || t->type) return 0;
	if (codbod_lighting_roles_enabled()) {
		/* The two accumulation surfaces move with the shared scene depth surface. */
		const int shape = codbod_lighting_surface(t);
		if (!shape || !codbod_accumulation_offset(t->data - t->ds_data)) {
			/* INSTR-136 risk 1 (the S13 class): a render-heap relocation breaks the offset
			 * witness and the FP16 accumulation silently stopped. The scene COLOR sibling
			 * shares this exact shape and legitimately reaches this predicate at the offset
			 * 0x9b8000 on every roles=1 run (the 2026-12-09 fbwarn verdict, H2): it is not
			 * a relocation. Only a shape-matched stranger (neither the accumulation pair nor
			 * that sibling) is the true anomaly. The log is once-only and changes nothing
			 * about the decision. */
			static int reported_relocation;
			if (shape && !reported_relocation && (uint32_t)(t->data - t->ds_data) != 0x9b8000u) {
				reported_relocation = 1;
				fprintf(stderr, "codbod FP16 accumulation: lighting surface shape matched but its offset from the scene depth moved (data %#x - depth %#x = %#x, expected 0x678000/0x818000): the target stays the declared U8 kind\n",
				        t->data, t->ds_data, t->data - t->ds_data);
			}
			return 0;
		}
	} else if (t->data != 0x21038000u && t->data != 0x211d8000u) return 0;
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		const char *option = getenv("RECOMP_CODBOD_EXTENDED_LIGHTS");
		enabled = title && option && !strcmp(title, "PCSB00232") && !strcmp(option, "1");
	}
	return enabled;
}

/* The packed G-buffer positive witness (the target_kind_of sibling of the grade-draw
 * counters at the atexit block below): every successful 0x338000 offset identification
 * counts, and the total shares their exit line. */
static unsigned codbod_gbuffer_identified;

static int target_kind_of(const GfxTarget *t) {
	if (codbod_extended_lighting(t)) return TK_F16;
	const int kind = target_kind(t->format);
	if (kind != TK_F16 || t->type) return kind;
	if (raw_target_is(t->data, t->format)) return TK_RAW;
	/* The packed CoD G-buffer and its depth surface move together. Store
	 * its integer color words exactly, including in its first scene. */
	if (t->data && t->format == 0x01000000u && t->width == 720 && t->height == 408 && t->stride == 1024 &&
	    t->depth && t->ds_data > t->data && !t->ds_stencil_data &&
	    t->ds_format == 0x01266000u && t->ds_stride == 1024 && !t->ds_type && !t->ds_force_load && t->ds_force_store &&
	    t->rt_width == 720 && t->rt_height == 408 && t->ms_x == 1 && t->ms_y == 1 && !t->scale_mode &&
	    codbod_lighting_roles_enabled() && !raw_targets_off() && raw_target_slot(t->data, t->format) < 0) {
		if (t->ds_data - t->data == 0x338000u) {
			codbod_gbuffer_identified++;
			return TK_RAW;
		}
		/* INSTR-136 risk 1 (the S13 class), the target_kind_of sibling of the fbwarn sites:
		 * a render-heap relocation breaks the 0x338000 offset witness and the packed G-buffer
		 * silently falls back to the declared F16 kind. Only a shape-matched stranger reaches
		 * here (every other predicate term is the surface identity); the log is once-only and
		 * changes nothing about the decision. */
		static int reported_relocation;
		if (!reported_relocation) {
			reported_relocation = 1;
			fprintf(stderr, "codbod packed G-buffer: shape matched but its depth offset moved (data %#x - depth %#x = %#x, expected 0x338000): the target stays the declared F16 kind\n",
			        t->data, t->ds_data, t->ds_data - t->data);
		}
	}
	return kind;
}

/* A float target can carry a linear copy of an sRGB surface without
 * losing the values above one. The consumer still needs its gamma policy. */
static int target_retains_extended_srgb(const TargetEntry *e) {
    return e->kind == TK_F16 && e->format == 0x00001000u;
}
static void raw_target_note(const TargetEntry *e, uint32_t fprog) {   /* a raw-word colour drawn into an RGBA16F target: TK_RAW from its next scene (linear F16F16F16F16 only) */
	if (raw_targets_off() || e->type != 0 || (e->format & 0xF1800000u) != 0x01000000u || raw_target_is(e->addr, e->format)) return;
	const int k = raw_target_slot(e->addr, e->format);
	if (k >= 0) {   /* RGBA16F again since a blend: raw once more, unless it has changed its mind too often */
		if (raw_targets[k].flips >= 2) { if (!raw_targets[k].pinned++) fprintf(stderr, "    gpu: target %#x is written as raw words and blended both: it stays RGBA16F (fragment %#x)\n", e->addr, fprog); return; }
		raw_targets[k].off = 0; raw_targets[k].flips++;
	} else {
		if (nraw_targets == MAXRAWT) return;
		raw_targets[nraw_targets].addr = e->addr; raw_targets[nraw_targets].format = e->format; raw_targets[nraw_targets].off = raw_targets[nraw_targets].flips = raw_targets[nraw_targets].pinned = 0; nraw_targets++;
	}
	fprintf(stderr, "    gpu: target %#x %ux%u fmt %#x is written as raw words (fragment %#x): an exact R32G32 texture from its next scene\n", e->addr, e->width, e->height, e->format, fprog);
}
static void float_target_note(const TargetEntry *e, uint32_t fprog) {   /* a blend or FRAGCOLOR draw into a TK_RAW target: RGBA16F from its next scene */
	const int k = raw_target_slot(e->addr, e->format);
	if (k < 0 || raw_targets[k].off) return;   /* (RECOMP_GPU_RAW_TARGETS' entries, format 0, stay raw) */
	raw_targets[k].off = 1; raw_targets[k].flips++;
	fprintf(stderr, "    gpu: target %#x %ux%u is blended into (fragment %#x): RGBA16F again from its next scene\n", e->addr, e->width, e->height, fprog);
}
/* RECOMP_GPU_RAW_BLEND=0: the legacy software fallback for a raw-word WRITER that also has a GXM blend into the target
 * (default: the GPU route below). A target a blended draw writes becomes RGBA16F from its next scene and STAYS it, so
 * the blend unit does that draw (raw-word writes into RGBA16F keep their halves bit-exact through the translator's
 * half pack -- usse_spirv.c's raw-word epilogue). Without this the target stayed raw forever when every blended draw
 * into it was itself a raw-word writer: the software round trip repeated on every frame of its life (CoD Black Ops
 * Declassified's 1024x408 target: 6-9 draws a frame, each a 3.3 MB download + upload with a fence wait, ~60 ms of an
 * 87 ms frame, and the white outline/halo artifacts the fallback's geometry left on the heavy scene). Exactness lost
 * here is only the one a blend already loses in the reference: gfx_soft.c's raw-output blend reads the stored words
 * back as the surface's halves and blends those through floats, so the batch is not word-exact at those pixels anyway.
 * Not for a raw-word program that also READS the framebuffer (FRAGCOLOR: Resistance's decals read and write its words;
 * those words are its input and stay raw), and not for a target RECOMP_GPU_RAW_TARGETS names (a user pin). */
static int raw_blend_gpu(void) {
	/* Default OFF until the gate/GFX_CHECK/screenshots prove it: RECOMP_GPU_NO_RAW=1 showed this title's raw target cannot
	 * be demoted to RGBA16F at all (later passes read it as colour and the whole scene tints green), so the demote is an
	 * opt-in experiment only -- the candidate route that keeps the target raw is the two-pass staging one. */
	static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_GPU_RAW_BLEND"); v = e && *e && *e != '0'; } return v;
}
/* A raw-word (U32/S32) colour program that reads the
 * framebuffer runs on the GPU with its read served from the copy of the target's own R32G32 texture (the fetch
 * machinery mode 1 already makes and binds, exact for words) -- fetch mode 5 in usse_spirv.c loads the words into
 * the integer colour register bit-exactly, the raw-word write path stores them back, no CPU round trip */
static int raw_fetch_gpu(void) {
	/* INSTR-34 route (e), DEFAULT ON since 2026-11-29: the raw-word framebuffer reads render on the GPU
	 * with the words bit-exact (fetch mode 5). The default-off era left those draws on the software
	 * path, whose approximate colour-word preload produced the owner's white-blob class -- visible in
	 * the 2026-11-29 playtest as "(sw fallback)" frames with white masses in smoke/flash draws.
	 * RECOMP_GPU_NO_RAW_FETCH=1 reverts to the software fallback. */
	static int v = -1; if (v < 0) v = !getenv("RECOMP_GPU_NO_RAW_FETCH"); return v;
}
static void raw_target_blend_pin(const TargetEntry *e, uint32_t fprog) {
	for (int i = 0; i < nraw_targets; i++) if (raw_targets[i].addr == e->addr && !raw_targets[i].format && (e->format & 0xF1800000u) == 0x01000000u) return;   /* (RECOMP_GPU_RAW_TARGETS: the user named it raw) */
	int k = raw_target_slot(e->addr, e->format);
	if (k >= 0) {
		if (raw_targets[k].off && raw_targets[k].flips >= 2) return;   /* already pinned (raw_target_note honours flips >= 2) */
		raw_targets[k].off = 1; raw_targets[k].flips = 2;
	} else {
		if (nraw_targets == MAXRAWT) return;
		k = nraw_targets++;
		raw_targets[k].addr = e->addr; raw_targets[k].format = e->format;
		raw_targets[k].off = 1; raw_targets[k].flips = 2; raw_targets[k].pinned = 1;
	}
	fprintf(stderr, "    gpu: target %#x %ux%u fmt %#x is blended into as raw words (fragment %#x): RGBA16F from its next scene, and it stays (the GPU's blend unit does those draws)\n", e->addr, e->width, e->height, e->format, fprog);
}
static SDL_GPUTextureFormat kind_format(int k) {
	return k == TK_F32 || k == TK_RAW ? (f32_rg() ? SDL_GPU_TEXTUREFORMAT_R32G32_FLOAT : SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT) : k == TK_F16 ? SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT
	     : k == TK_HDR10 ? SDL_GPU_TEXTUREFORMAT_R11G11B10_UFLOAT : k == TK_U8S ? SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM_SRGB : SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
}
static uint32_t kind_bytes(int k) { return k == TK_F32 || k == TK_RAW ? (f32_rg() ? 8u : 16u) : k == TK_F16 ? 8 : 4; }   /* (TK_HDR10: 4) */
/* ---- internal resolution. RECOMP_RENDER_SCALE=n (1-RSCALE_MAX; F2 in the window cycles them): every GPU
 * render target, depth/stencil surface, view and FRAGCOLOR copy is n times its guest surface's size,
 * and every draw's viewport and scissor n times its own -- the game's geometry is rasterised at n
 * times the Vita's resolution. TargetEntry and DepthEntry keep the guest's sizes (the syncs, views
 * and address lookups all work in guest pixels); RSX()/RSY() are the GPU texture's. Guest memory stays 1x:
 * a download point-samples each pixel's n x n block down through a 1x copy (TargetEntry.lo), an
 * upload replicates each pixel up the same way. Textures from guest memory are unchanged (sampled
 * at the finer rate, they pick finer mip levels). RECOMP_GFX_CHECK compares per guest pixel: 1x. */
static int rscale = 1, rscale_req;
#define RSCALE_MAX 6   /* 5760x3264 for a 960x544 frame; at 8x a 2048-wide target would pass Metal's 16384-texel limit */
int gfx_gpu_render_scale_max(void) {
	const char *title = getenv("RECOMP_TITLE");
	return title && !strcmp(title, "PCSB00232") ? 4 : RSCALE_MAX;
}
/* and horizontally: for a wider aspect ratio (window.c window_aspect_widen: the game's camera hook draws a
 * k-times wider view into the same guest frame) the x scale is rscale * k rounded up, so the extra view
 * gets its own pixels instead of being squeezed -- every target, depth surface, view, viewport, scissor
 * and copy below is RSX wide and RSY high; the texel-addressed shader paths (target views, snap_fetch)
 * take both factors. 1 and rscale at the native aspect. */
static int rscale_x = 1;
#define RSX(v) ((uint32_t)(v) * (uint32_t)rscale_x)
#define RSY(v) ((uint32_t)(v) * (uint32_t)rscale)
#define SCALED (rscale > 1 || rscale_x > 1)
/* ---- a target's own resolution (RECOMP_TARGET_SCALE, a game's RUN_ENV: "<w>x<h>:<factor>[,...]"): a render target of that
 * guest size draws at <factor> times the render scale, rounded to whole texels a guest pixel -- a game that renders its
 * world below the screen's resolution (Uncharted: 720x408, composited onto its 960x544 frame) gets the world at the
 * screen's texel density instead of three quarters of it. Every texel-addressed path takes the owner's scale (TargetEntry,
 * DepthEntry and view TexEntry sx, sy): the target's texture, its scenes' viewport, scissor, framebuffer copy and depth
 * surface, its views, uploads, downloads and readbacks, snap_fetch's block, the visibility counts' divisor. */
static struct { uint32_t w, h; float f; } tscale[8]; static int ntscale = -1;
static void tscale_init(void) {
	if (ntscale >= 0) return;
	ntscale = 0; const char *e = getenv("RECOMP_TARGET_SCALE");
	while (e && *e && ntscale < 8) {
		unsigned w, h; float f; int used = 0;
		if (sscanf(e, "%ux%u:%f%n", &w, &h, &f, &used) == 3 && used > 0 && f >= 1.0f && f <= 4.0f) { tscale[ntscale].w = w; tscale[ntscale].h = h; tscale[ntscale].f = f; ntscale++; }
		else break;
		e += used; if (*e == ',') e++;
	}
}
int gfx_gpu_target_scale_supported(void) { tscale_init(); return ntscale > 0; }   /* the game names targets to draw finer (the overlay's "Full-resolution world" row) */
/* Guest addresses and byte pitches stay unchanged. Only the physical
 * viewport and aliases of each deferred attachment use the FSR input. */
#include "codbod_fsr_grid.h"
#include "codbod_fsr_camera.h"
static int codbod_world_grid(void);
static int codbod_fsr_failed;
static int codbod_fsr_version(void) {
    static int version;
    if (!version) {
        const char *s = getenv("RECOMP_CODBOD_FSR_VERSION");
        if (!s || !strcmp(s, "3.1.6")) version = FSR_VERSION_316;
        else if (!strcmp(s, "2.3.4")) version = FSR_VERSION_234;
        else {
            fprintf(stderr, "CoD FSR unavailable: invalid version, select 3.1.6 or 2.3.4 in Graphics\n");
            version = -1;
        }
    }
    return version;
}
static int codbod_fsr_mode(void) {
    static int mode = -1;
    if (mode < 0) {
        const char *s = getenv("RECOMP_CODBOD_FSR"), *title = getenv("RECOMP_TITLE");
        mode = s && s[0] >= '1' && s[0] <= '4' && !s[1] && title && !strcmp(title, "PCSB00232") ? s[0] - '0' : 0;
    }
    return codbod_fsr_failed || !codbod_world_grid() || (mode && codbod_fsr_version()<0) ? 0 : mode;
}
static int codbod_world_grid(void) {
    static int n = -1;
    if (n < 0) {
        const char *s = getenv("RECOMP_CODBOD_WORLD_GRID");
        n = s && s[0] >= '1' && s[0] <= '5' && !s[1] ? s[0] - '0' : 0;
    }
    /* The 3x deferred input repeatedly lost the Vulkan device on the
     * mission-one transition. Keep 3x as a reconstruction output only. */
    return n == 3 ? 4 : n;
}
static uint8_t codbod_output_x(void) {
    return (uint8_t)cod_width_multiple(codbod_world_grid(),rscale_x,rscale);
}
static void target_scale(uint32_t w, uint32_t h, uint8_t *sx, uint8_t *sy) {
	tscale_init();
	int x = rscale_x, y = rscale;
    if (w == 720 && h == 408 && codbod_world_grid()) {
        unsigned mode = codbod_fsr_mode();
        *sx = cod_fsr_axis(codbod_output_x(),mode);
        *sy = cod_fsr_axis(codbod_world_grid(),mode);
        return;
    }
	if (ntscale > 0 && settings_int("full_res_world", 1)) for (int k = 0; k < ntscale; k++) if (tscale[k].w == w && tscale[k].h == h) {   /* (settings "full_res_world" 0: the game's own resolution; read at each scene: a change applies at once -- targets at the other scale are new entries, the old ones age out) */
		int a = (int)((float)rscale_x * tscale[k].f + 0.5f), b = (int)((float)rscale * tscale[k].f + 0.5f);
		if (a > x) x = a; if (b > y) y = b; break;
	}
	*sx = (uint8_t)(x > 8 ? 8 : x); *sy = (uint8_t)(y > 8 ? 8 : y);   /* (8: a 2048-wide target within Metal's 16384 texels) */
}
static int any_scaled(void) { tscale_init(); return SCALED || ntscale > 0 || codbod_fsr_mode(); }
#define TSX(e, v) cod_edge((e)->sx,(uint32_t)(v),COD_X)
#define TSY(e, v) cod_edge((e)->sy,(uint32_t)(v),COD_Y)
#define TSCALED(e) ((e)->sx > 1 || (e)->sy > 1)
static inline SDL_Rect physical_rect(int kx,int ky,int x0,int y0,int x1,int y1) {
    const int x=(int)cod_edge(kx,x0,COD_X),y=(int)cod_edge(ky,y0,COD_Y);
    return (SDL_Rect){x,y,(int)cod_edge(kx,x1,COD_X)-x,(int)cod_edge(ky,y1,COD_Y)-y};
}
static int scene_sx = 1, scene_sy = 1;   /* the current scene's target's scale (gfx_gpu_begin_scene) */
float window_aspect_widen(void);   /* window.c (gfxreplay.c: 1, replays render at the captured aspect) */
static int want_rscale_x(int n) {
	float k = window_aspect_widen(), xf = (float)n * k;
	int x = (int)xf; if ((float)x < xf * 0.97f) x++;   /* rounded up, unless within 3%: 32:9 at 2x is 4.03 -- 5 drew 24% more pixels on every wide target for a 0.7% narrower picture (at 1x, 2.01 drew 3x) */
	return x < n ? n : x > 8 ? (8 > n ? 8 : n) : x;   /* 8: a 2048-wide target stays within Metal's 16384 */
}
/* RECOMP_GPU_PRESENT_NOSYNC=1 (headless measurement): a presented frame is NOT downloaded to guest memory
 * at present when nothing reads it there. With a window the frame goes to the swapchain from its GPU
 * texture and guest memory keeps the frame before it (gfx_gpu_present); headless, nothing shows the
 * frame, and the download (a fence wait on the whole frame's GPU work, then a float decode and encode
 * of 960x544 pixels) is 8-12 ms of renderer time a frame the windowed game never pays -- a headless
 * frame-time measurement with it on isn't the game the player plays. Shot frames still sync (RECOMP_SHOT
 * reads guest memory), as do CPU reads and writes of the frame (gfx_gpu_guest_writing, target_view). */
/* A FRAGCOLOR draw's framebuffer copy as a blit (a render pass), not vkCmdCopyImage, on Vulkan. With the copy, Killzone
 * windowed at 3x and 21:9 (3840x1632 targets) lost the device as its level loaded, about one run in two with mailbox
 * presentation and now and then with vsync: the RTX laptop's driver (617.42) reported an invalid write inside another
 * 64 MB image while that copy ran (VK_LAYER_LUNARG_crash_diagnostic, 3 of 3 dumps), with validation and sync validation
 * clean. As a blit: 0 losses in 17 runs, and byte-identical frames (frame_4739 replayed at 3x, 2026-10-26). Metal keeps
 * the copy. RECOMP_GPU_FETCH_BLIT=0|1 picks.
 * Not for a target whose texels are words rather than colours (TK_F32, TK_RAW: BatchEvent.exact): a blit passes them
 * through as floats, and RADV changes some on the way (likely denormals flushed). Assassin's Creed III: Liberation's
 * puddles read its F32F32 scene buffer, two halves a word, and drew as dark slabs on the Radeon 890M only: 3.4% of
 * frame_13655 off, 0.06% with the copy; NVIDIA's blit kept the words (2026-11-23). */
static int fetch_blit(void) {
	static int v = -1;
	if (v < 0) { const char *e = getenv("RECOMP_GPU_FETCH_BLIT"), *dv = gpu() ? SDL_GetGPUDeviceDriver(gpu()) : 0; v = e && *e ? *e != '0' : dv && !strcmp(dv, "vulkan"); }
	return v;
}
static int present_nosync(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_GPU_PRESENT_NOSYNC"); v = e && *e && *e != '0'; } return v; }
static void render_scale_init(void) {
	static int done; if (done) return; done = 1;
	const char *e = getenv("RECOMP_RENDER_SCALE");
	int n;
	if (e && *e) n = atoi(e);   /* the environment wins over everything (the gate, a capture, an A/B) -- unchanged */
	else {
		const RecompPolicy *p = recomp_runtime_policy();
		if (p->tier != RECOMP_TIER_LEGACY) {   /* INSTR-31 D4: the tier table's scale (LOW/HANDHELD 1, MID/HIGH 2) is what a forced tier means; a non-tier opt-in (legacy flag 0, tier LEGACY) must keep the player's setting */
			n = p->render_scale;
			fprintf(stderr, "gpu: render scale %d from the %s tier (RECOMP_RENDER_SCALE unset)\n", n, recomp_caps_tier_name(p->tier));
		} else n = settings_int("render_scale", 1);   /* today: the game's settings.ini, default 1 */
	}
	const int max = gfx_gpu_render_scale_max();
	if (n < 1) n = 1; if (n > max) n = max;
	if (getenv("RECOMP_GFX_CHECK")) n = 1;
	rscale = n; rscale_x = want_rscale_x(n); metrics_set_render_scale(n);
	if (n > 1 || rscale_x > 1 || (e && *e)) fprintf(stderr, "gpu: render scale %dx (%dx horizontally)\n", n, rscale_x);
}
/* F2 cycles the scales allowed for the current title. */
void gfx_gpu_render_scale_cycle(void) {
	int cur = __atomic_load_n(&rscale_req, __ATOMIC_RELAXED); if (!cur) cur = rscale;
	__atomic_store_n(&rscale_req, cur % gfx_gpu_render_scale_max() + 1, __ATOMIC_RELAXED);
}
/* the overlay menu's Display page: a direct pick instead of cycling, same clamp and timing as F2 */
void gfx_gpu_render_scale_request(int n) {
	const int max = gfx_gpu_render_scale_max();
	if (n < 1) n = 1; if (n > max) n = max;
	__atomic_store_n(&rscale_req, n, __ATOMIC_RELAXED);
}
int gfx_gpu_render_scale(void) { return rscale; }
int gfx_gpu_render_scale_wanted(void) { const int r = __atomic_load_n(&rscale_req, __ATOMIC_RELAXED); return r ? r : rscale; }   /* (the menus' pick: a request waits for the next scene, and the game is paused under the menu) */
static uint16_t f2h(float f) {   /* round-to-nearest-even half, with the specials */
	uint32_t b; memcpy(&b, &f, 4);
	uint32_t s = (b >> 16) & 0x8000, e = (b >> 23) & 0xff, m = b & 0x7fffff;
	if (e == 0xff) return (uint16_t)(s | 0x7c00 | (m ? 0x200 : 0));
	int ne = (int)e - 127 + 15;
	if (ne >= 31) return (uint16_t)(s | 0x7c00);
	if (ne <= 0) { if (ne < -10) return (uint16_t)s; m |= 0x800000; uint32_t sh = (uint32_t)(14 - ne); uint32_t h = m >> sh, rem = m & ((1u << sh) - 1), half = 1u << (sh - 1); if (rem > half || (rem == half && (h & 1))) h++; return (uint16_t)(s | h); }
	uint32_t h = s | (uint32_t)ne << 10 | (m >> 13), rem = m & 0x1fff;
	if (rem > 0x1000 || (rem == 0x1000 && (h & 1))) h++;
	return (uint16_t)h;
}
static float h2f(uint16_t h) {
	uint32_t s = (uint32_t)(h & 0x8000) << 16, e = (h >> 10) & 31, m = h & 0x3ff, b;
	if (e == 0) { if (!m) b = s; else { int sh = 0; while (!(m & 0x400)) { m <<= 1; sh++; } b = s | (uint32_t)(113 - sh) << 23 | (m & 0x3ff) << 13; } }
	else if (e == 31) b = s | 0x7f800000 | m << 13;
	else b = s | (e + 112) << 23 | m << 13;
	float f; memcpy(&f, &b, 4); return f;
}
/* a deferred renderer (Unit 13: G-buffer, HDR, shadow, UI passes) cycles through many surfaces;
 * when full, the least recently used one is synced back to guest memory and released */
#define MAXTARGET 32
static TargetEntry targets[MAXTARGET]; static int ntargets;
static uint64_t target_clock;
static void target_download_to_guest(TargetEntry *e);
static const char *sync_why; static void readbacks_complete(uint32_t lo, uint32_t hi);   /* (below) */
static int target_raw_ok(const TargetEntry *e, const GfxTarget *t);
static uint32_t n_fallback, n_gpu_draws; static uint64_t n_gpu_indices;   /* n_gpu_indices: this frame's GPU draws' index counts summed (RECOMP_GPU_STATS: how much geometry -- a level of detail setting's effect) */
/* metrics.c: how many draws this run has sent to the GPU vs. the software fallback path, so far --
 * cumulative, read-only; metrics.c takes its own deltas (RECOMP_GPU_STATS's report, above, is the
 * only thing that ever zeroes these, once a second while it's on) */
void gfx_gpu_get_counts(uint32_t *gpu_draws, uint32_t *fallback_draws) {   /* another thread reads them: atomic both ways */
	*gpu_draws = __atomic_load_n(&n_gpu_draws, __ATOMIC_RELAXED); *fallback_draws = __atomic_load_n(&n_fallback, __ATOMIC_RELAXED);
}
/* RECOMP_GPU_TRACE_SYNC=1: every target upload/download, depth preload, software fallback and sampler binding on stderr */
static int trace_sync(void) {   /* RECOMP_GPU_TRACE_SYNC=1: every sync, flush and view; =a-b: only while gpu_frame_no (presents) is in a..b */
	static int v = -1; static uint64_t lo, hi = ~0ull;
	if (v < 0) { const char *e = getenv("RECOMP_GPU_TRACE_SYNC"); v = e != 0; if (e && strchr(e, '-')) { lo = strtoull(e, 0, 10); hi = strtoull(strchr(e, '-') + 1, 0, 10); } }
	return v && gpu_frame_no >= lo && gpu_frame_no <= hi;
}
/* its GPU objects. Only the depth texture it made itself: `depth` may be a texture the depth table
 * owns -- or owned, and has since released (a surface evicted from the table while a target still
 * pointed at it). Asking the table whether it is "shared" released such a texture a second time
 * whenever the table had already let it go: an F2 render scale change, which drops the table before
 * the depth-only scratch target, aborted in SDL's pending-destroy list (pointer being freed was not
 * allocated) */
static void target_release(TargetEntry *e) {
	if (e->color) SDL_ReleaseGPUTexture(gpu(), e->color);
	if (e->fetch_copy) SDL_ReleaseGPUTexture(gpu(), e->fetch_copy);
	if (e->lo) SDL_ReleaseGPUTexture(gpu(), e->lo);
	if (e->snap) SDL_ReleaseGPUTexture(gpu(), e->snap);
	if (e->own_depth) SDL_ReleaseGPUTexture(gpu(), e->own_depth);
	if (e->mv) SDL_ReleaseGPUTexture(gpu(), e->mv);
	e->color = e->fetch_copy = e->lo = e->snap = e->depth = e->own_depth = e->mv = 0;
}
/* FSR upscaling (M4, RECOMP_FSR_RENDER=<n> below the render scale): the main target -- by its address and size, last
 * frame's -- is drawn at that internal scale; FSR writes the frame at the render scale into the same address's entry at
 * that scale, which, the newest over the address, is what everything after it samples (target_view) */
static struct { uint32_t addr, w, h; } fsr_lo; static int fsr_forward = 1;   /* (fsr_forward: last frame's lit image was the main target -- a deferred renderer doesn't upscale: its G-buffer would shrink under its full-size lighting) */
static int fsr_render_scale(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_FSR_RENDER"); v = e ? atoi(e) : 0; if (v < 0) v = 0; } return v; }
static int fsr_on(void);
static int fsr_upscaling(void) { return fsr_on() && fsr_forward && fsr_render_scale() > 0 && fsr_render_scale() < rscale; }
static void fsr_lo_scale(uint8_t *sx, uint8_t *sy) {   /* the internal scale, its across in proportion to the render scale's (a widened aspect's rscale_x) */
	const int i = fsr_render_scale(), x = (rscale_x * i + rscale / 2) / rscale;
	*sx = (uint8_t)(x < 1 ? 1 : x); *sy = (uint8_t)i;
}
static TargetEntry *get_target_at(const GfxTarget *t, uint8_t sx, uint8_t sy);
static int codbod_shadow_filters_enabled(void);

static int codbod_full_shadow_resolve(void) {
	return rscale >= 2 && codbod_shadow_filters_enabled() && shadow_filter_want() > 0 &&
	       settings_int("full_res_world", 1);
}

static TargetEntry *get_target(const GfxTarget *t) {
	uint8_t sx, sy; target_scale(t->width, t->height, &sx, &sy);
	/* Resolve the depth-tested visibility mask at the 720x408 lighting
	 * grid's sampling rate. Guest storage and strides retain their layout. */
	if (t->width == 360 && t->height == 204 && t->stride == 512 && t->format == 0 &&
	    t->rt_width == 360 && t->rt_height == 204 && !t->type && !t->ds_format &&
	    !t->ds_data && !t->ds_stencil_data &&
	    t->ms_x == 1 && t->ms_y == 1 && !t->scale_mode && codbod_full_shadow_resolve()) {
		if (sx < 4) sx = 4;
		if (sy < 4) sy = 4;
		static int reported;
		if (!reported) {
			reported = 1;
			fprintf(stderr, "CoD shadow mask resolve: %ux%u active pixels\n",
				(unsigned)t->width * sx, (unsigned)t->height * sy);
		}
	}
	if (fsr_upscaling() && t->data == fsr_lo.addr && t->stride == fsr_lo.w && t->height == fsr_lo.h) fsr_lo_scale(&sx, &sy);
	return get_target_at(t, sx, sy);
}

/* The addressed depth table owns the attachment used by these scenes.
 * Do not reserve a second full-size fallback unless the table misses.
 * Other titles, depth-only scratch scenes and unaddressed targets stay on
 * their existing paths. Never publish a borrowed texture as own_depth. */
static int shared_depth_first(const GfxTarget *t, uint8_t sx, uint8_t sy);
static int ensure_private_depth(TargetEntry *e) {
	if (!e->own_depth) {
		SDL_GPUTextureCreateInfo dci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = depth_format(), .usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET,
			.width = TSX(e, e->width), .height = TSY(e, e->height), .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
		e->own_depth = SDL_CreateGPUTexture(gpu(), &dci);
	}
	e->depth = e->own_depth;
	return e->depth != NULL;
}

static TargetEntry *get_target_at(const GfxTarget *t, uint8_t sx, uint8_t sy) {
	const int private_depth = t->depth && !shared_depth_first(t, sx, sy);
	const int kind = target_kind_of(t);
	for (int i = 0; i < ntargets; i++) if (targets[i].addr == t->data && targets[i].width == t->stride && targets[i].height == t->height && targets[i].format == t->format && targets[i].kind == kind && targets[i].type == t->type && targets[i].sx == sx && targets[i].sy == sy) {
		TargetEntry *e = &targets[i];
		e->used = ++target_clock;
		/* the same colour address can be used by one scene with a depth buffer and another
		 * without (e.g. a 3D world pass vs. a flat composite/UI pass onto the same surface) --
		 * a pipeline built for the depth case needs an actual depth attachment to hand the render
		 * pass, even if this target's very first use here didn't have one yet */
		if (private_depth && !e->own_depth && !ensure_private_depth(e)) return NULL;
		return e;
	}
	if (kind == TK_RAW || kind == TK_F16) for (int i = 0; i < ntargets; i++) {   /* the other of the two it was until now (any scale): its pixels to guest memory, which the new one starts from */
		TargetEntry *o = &targets[i]; if (!o->color || o->addr != t->data || o->format != t->format || o->kind != (kind == TK_RAW ? TK_F16 : TK_RAW)) continue;
		readbacks_complete(o->addr, o->addr + 1);
		if (o->gpu_dirty) { sync_why = kind == TK_RAW ? "(now a raw-word target)" : "(RGBA16F again)"; target_download_to_guest(o); }
		batch_retire(o->color, kind == TK_RAW ? "target now raw-word" : "target RGBA16F again"); target_release(o); o->addr = 0; o->used = 0;
	}
	TargetEntry *e;
	if (ntargets < MAXTARGET) e = &targets[ntargets++];
	else {
		e = &targets[0];
		for (int i = 1; i < MAXTARGET; i++) if (targets[i].used < e->used) e = &targets[i];
		if (e->color) {
			batch_retire(e->color, "target eviction");
			readbacks_complete(e->addr, e->addr + 1);
		}
		if (e->gpu_dirty) target_download_to_guest(e);   /* its pixels live on in guest memory */
		target_release(e);
	}
	memset(e, 0, sizeof *e); e->addr = t->data; e->width = t->stride; e->height = t->height; e->format = t->format; e->type = t->type; e->used = ++target_clock; e->sx = sx; e->sy = sy;
	e->kind = kind;
	/* Storage promotion, backing size and live GPU state do not change
	 * the guest pixel width. This runs on every new or recycled slot. */
	e->guest_bpp = (uint32_t)gfx_target_bpp(t);
	e->guest_end = e->addr + e->guest_bpp * e->width * e->height;
	e->cpu_dirty = 1; e->gen = ++write_clock;   /* starts as whatever guest memory holds (an earlier frame's render, a CPU write) */
	SDL_GPUTextureCreateInfo tci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = kind_format(e->kind),
		.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER,
		.width = TSX(e, e->width), .height = TSY(e, e->height), .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
	e->color = SDL_CreateGPUTexture(gpu(), &tci);
	if (!e->color || (private_depth && !ensure_private_depth(e))) {   /* the software path takes this scene instead */
		fprintf(stderr, "    gpu: render target %#x %ux%u fmt %#x: %s\n", t->data, e->width, e->height, t->format, SDL_GetError());
		target_release(e);
		memset(e, 0, sizeof *e);
		return 0;
	}
	return e;
}
static uint8_t extended_srgb_encode[65536], extended_alpha_encode[65536];
static uint16_t extended_srgb_decode[256], extended_alpha_decode[256];
static pthread_once_t extended_srgb_once = PTHREAD_ONCE_INIT;

static void init_extended_srgb_tables(void) {
	for (unsigned i = 0; i < 65536; i++) {
		float c = h2f((uint16_t)i);
		c = !(c > 0) ? 0.f : c > 1.f ? 1.f : c;
		extended_srgb_encode[i] = (uint8_t)(gfx_color_srgb_encode(c) * 255.f + .5f);
		extended_alpha_encode[i] = (uint8_t)(c * 255.f + .5f);
	}
	for (unsigned i = 0; i < 256; i++) {
		float c = i / 255.f;
		extended_srgb_decode[i] = f2h(gfx_color_srgb_decode(c));
		extended_alpha_decode[i] = f2h(c);
	}
}

/* Only the two widened linear attachments with a plain guest sRGB RGBA8 layout. */
static int extended_srgb_guest_io(int kind, const GfxTarget *t) {
	return kind == TK_F16 && t->format == 0x00001000u &&
	       t->stride == t->width && gfx_target_plain_rgba8(t);
}

static void pack_extended_srgb(uint8_t *dst, const uint16_t *src, uint32_t count) {
	pthread_once(&extended_srgb_once, init_extended_srgb_tables);
	for (uint32_t i = 0; i < count; i++, dst += 4, src += 4) {
		dst[0] = extended_srgb_encode[src[0]];
		dst[1] = extended_srgb_encode[src[1]];
		dst[2] = extended_srgb_encode[src[2]];
		dst[3] = extended_alpha_encode[src[3]];
	}
}

static void unpack_extended_srgb(uint16_t *dst, const uint8_t *src, uint32_t count) {
	pthread_once(&extended_srgb_once, init_extended_srgb_tables);
	for (uint32_t i = 0; i < count; i++, dst += 4, src += 4) {
		dst[0] = extended_srgb_decode[src[0]];
		dst[1] = extended_srgb_decode[src[1]];
		dst[2] = extended_srgb_decode[src[2]];
		dst[3] = extended_alpha_decode[src[3]];
	}
}
/* guest memory -> the GPU colour texture (a CPU-fallback draw wrote guest memory; later GPU draws
 * in this scene need to see it) */
/* a TargetEntry as the GfxTarget gfx_soft.c's decode/encode need (only data/format/stride/height
 * matter to them; the GPU texture is always R8G8B8A8, so this entry's own "width" -- really its
 * stride, see get_target -- is both the GfxTarget stride and the decoded/encoded buffer's) */
static GfxTarget target_entry_as_gfx(const TargetEntry *e) { GfxTarget t = { e->addr, e->format, e->width, e->height, e->width, 0 }; t.type = e->type; return t; }

/* R11G11B10_UFLOAT's components: unsigned floats with a 5-bit exponent (bias 15) and 6 (R, G) or 5 (B)
 * mantissa bits -- gfx_soft.c's to_small_float/small_float rules (round half up, 65504 saturates,
 * nothing below zero), for the guest-memory round trip of a TK_HDR10 target */
#include <math.h>
static uint32_t to_ufloat(float f, int mbits) {
	if (!(f > 0)) return 0;
	if (f >= 65504.f) return (30u << mbits) | ((1u << mbits) - 1);
	int e; float m = frexpf(f, &e);   /* f = m * 2^e, m in [0.5, 1) */
	int be = e - 1 + 15;
	if (be <= 0) return (uint32_t)(f * ldexpf(1.f, 14 + mbits) + .5f) & ((1u << mbits) - 1);
	uint32_t mant = (uint32_t)((m * 2 - 1) * (1u << mbits) + .5f);
	if (mant >> mbits) { mant = 0; be++; }
	return ((uint32_t)be << mbits) | mant;
}
static float from_ufloat(uint32_t v, int mbits) {
	uint32_t e = v >> mbits, m = v & ((1u << mbits) - 1);
	if (e == 0) return ldexpf((float)m, -14 - mbits);
	if (e == 31) return m ? 0.f : 65504.f;
	return ldexpf(1.f + (float)m / (1u << mbits), (int)e - 15);
}
/* RGBA floats <-> the GPU texture's own texel bytes for its kind (kind_bytes each) */
static void floats_to_texels(int kind, const float *in, uint8_t *out, uint32_t n) {
	uint32_t tb = kind_bytes(kind);
	for (uint32_t i = 0; i < n; i++) {
		const float *c = in + 4 * i;
		if (kind == TK_F32) memcpy(out + tb * i, c, tb);   /* R32G32: the first two words; RGBA32F: all four */
		else if (kind == TK_RAW) { uint16_t h[4] = { f2h(c[0]), f2h(c[1]), f2h(c[2]), f2h(c[3]) }; memset(out + tb * i, 0, tb); memcpy(out + tb * i, h, 8); }   /* the halves in words 0 and 1 */
		else if (kind == TK_F16) { uint16_t h[4] = { f2h(c[0]), f2h(c[1]), f2h(c[2]), f2h(c[3]) }; memcpy(out + 8 * i, h, 8); }
		else if (kind == TK_HDR10) { uint32_t p = to_ufloat(c[0], 6) | to_ufloat(c[1], 6) << 11 | to_ufloat(c[2], 5) << 22; memcpy(out + 4 * i, &p, 4); }
		else for (int k = 0; k < 4; k++) { float v = c[k]; out[4 * i + k] = (uint8_t)(v <= 0 ? 0 : v >= 1 ? 255 : (uint32_t)(v * 255 + .5f)); }
	}
}
static void texels_to_floats(int kind, const uint8_t *in, float *out, uint32_t n) {
	uint32_t tb = kind_bytes(kind);
	for (uint32_t i = 0; i < n; i++) {
		float *c = out + 4 * i;
		if (kind == TK_F32) { memcpy(c, in + tb * i, tb); if (tb == 8) { c[2] = 0; c[3] = 1; } }   /* R32G32 samples as (r, g, 0, 1): gfx_soft.c's F32F32 decode */
		else if (kind == TK_RAW) { uint16_t h[4]; memcpy(h, in + tb * i, 8); for (int k = 0; k < 4; k++) c[k] = h2f(h[k]); }
		else if (kind == TK_F16) { uint16_t h[4]; memcpy(h, in + 8 * i, 8); for (int k = 0; k < 4; k++) c[k] = h2f(h[k]); }
		else if (kind == TK_HDR10) { uint32_t p; memcpy(&p, in + 4 * i, 4); c[0] = from_ufloat(p & 0x7ff, 6); c[1] = from_ufloat((p >> 11) & 0x7ff, 6); c[2] = from_ufloat(p >> 22, 5); c[3] = 1; }
		else for (int k = 0; k < 4; k++) c[k] = in[4 * i + k] / 255.f;
	}
}
/* guest memory -> the GPU colour texture (a CPU-fallback draw wrote guest memory, or the target is
 * new and starts as whatever an earlier frame or the CPU left there) */
static TargetEntry *scene_entry;   /* the current scene's colour target (see gfx_gpu_begin_scene) */
/* Optional per-flip witness. No pixel readback or extra GPU work. */
static struct {
	int init, enabled, geometry;
	unsigned incoming, submitted, skipped;
	uint64_t indices, submitted_indices, depth;
} flip_trace;
static int scene_open;             /* between gfx_gpu_begin_scene and gfx_gpu_end_scene (scene_entry stays set after: the last scene's) */
static pthread_t scene_thread;      /* the thread that began it */
static SDL_GPUTexture *target_lo(TargetEntry *e) {   /* render scale > 1: the 1x copy of e's texture guest-memory syncs go through */
	if (!e->lo) {
		SDL_GPUTextureCreateInfo ci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = kind_format(e->kind), .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
			.width = e->width, .height = e->height, .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
		e->lo = SDL_CreateGPUTexture(gpu(), &ci);
		if (!e->lo) fprintf(stderr, "    gpu: 1x copy of target %#x %ux%u: %s\n", e->addr, e->width, e->height, SDL_GetError());
	}
	return e->lo;
}
/* 720 active columns are followed by 304 columns of allocation padding.
 * For a fractional transform, rounding the pitch changes the nearest sample
 * in the active rectangle. Blit the two half-open intervals separately. */
static void target_scale_blit(SDL_GPUCommandBuffer *cmd, SDL_GPUBlitInfo bl,
                              uint32_t width, uint32_t height, unsigned from, unsigned to) {
    if (width==1024 && height==COD_Y && (cod_fract(from) || cod_fract(to))) {
        const uint32_t a=cod_visible(from,COD_X), b=cod_visible(to,COD_X);
        if (a<bl.source.w && b<bl.destination.w && a*bl.destination.w!=b*bl.source.w) {
            SDL_GPUBlitInfo body=bl;
            body.source.w=a;
            body.destination.w=b;
            SDL_BlitGPUTexture(cmd,&body);
            bl.load_op=SDL_GPU_LOADOP_LOAD;
            bl.source.x=a; bl.source.w-=a;
            bl.destination.x=b; bl.destination.w-=b;
        }
    }
    SDL_BlitGPUTexture(cmd,&bl);
}
static void target_upload_from_guest(TargetEntry *e) {
	if (e == scene_entry || batch_uses(e->color)) batch_flush("target upload");   /* the upload's own command buffer would otherwise run before the pending draws (or view passes) it must follow */
	if (trace_sync()) fprintf(stderr, "gpu trace: upload target %#x from guest (after %u gpu + %u software draws)\n", e->addr, n_gpu_draws, n_fallback);
	uint32_t npx = e->width * e->height, n = kind_bytes(e->kind) * npx;
	GfxTarget t = target_entry_as_gfx(e);
	SDL_GPUTransferBufferCreateInfo xci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = n };
	SDL_GPUTransferBuffer *xb = SDL_CreateGPUTransferBuffer(gpu(), &xci);
	if (!xb) return;
	void *map = SDL_MapGPUTransferBuffer(gpu(), xb, true);
	if (!map) { SDL_ReleaseGPUTransferBuffer(gpu(), xb); return; }
	if (target_raw_ok(e, &t)) memcpy(map, G(e->addr), n);
	else if (extended_srgb_guest_io(e->kind, &t)) unpack_extended_srgb(map, G(e->addr), npx);
	else {
		float *f = malloc(16u * npx);
		if (!f) { SDL_UnmapGPUTransferBuffer(gpu(), xb); SDL_ReleaseGPUTransferBuffer(gpu(), xb); return; }
		gfx_decode_target_f32(&t, f);
		floats_to_texels(e->kind, f, map, npx);
		free(f);
	}
	SDL_UnmapGPUTransferBuffer(gpu(), xb);
    SDL_GPUTexture *up = TSCALED(e) ? target_lo(e) : e->color;
    if (!up) { SDL_ReleaseGPUTransferBuffer(gpu(),xb); return; }
    SDL_GPUCommandBuffer *cmd=SDL_AcquireGPUCommandBuffer(gpu());
    if (!cmd) { SDL_ReleaseGPUTransferBuffer(gpu(),xb); return; }
    SDL_GPUCopyPass *cp=SDL_BeginGPUCopyPass(cmd);
    if (!cp) { SDL_CancelGPUCommandBuffer(cmd); SDL_ReleaseGPUTransferBuffer(gpu(),xb); return; }
	SDL_GPUTextureTransferInfo src = { .transfer_buffer = xb, .pixels_per_row = e->width, .rows_per_layer = e->height };
	SDL_GPUTextureRegion dst = { .texture = up, .w = e->width, .h = e->height, .d = 1 };
	SDL_UploadToGPUTexture(cp, &src, &dst, true);
	SDL_EndGPUCopyPass(cp);
	if (up != e->color) {
		SDL_GPUBlitInfo bl = { .source = { .texture = up, .w = e->width, .h = e->height }, .destination = { .texture = e->color, .w = TSX(e, e->width), .h = TSY(e, e->height) }, .load_op = SDL_GPU_LOADOP_DONT_CARE, .filter = SDL_GPU_FILTER_NEAREST };
        target_scale_blit(cmd,bl,e->width,e->height,1,e->sx);
    }
    const int uploaded=SDL_SubmitGPUCommandBuffer(cmd);
    SDL_ReleaseGPUTransferBuffer(gpu(), xb);
    if (!uploaded) return;
    e->cpu_dirty = 0; e->gen = ++write_clock; box_none(e);
}
/* the GPU colour texture -> RGBA floats in a caller-owned buffer (not guest memory: RECOMP_GFX_CHECK
 * compares it against the software path without the two stepping on each other) */
static int target_download_texels(TargetEntry *e, float *out, uint8_t *raw, int srgb);
static int target_download_floats(TargetEntry *e, float *out) { return target_download_texels(e, out, 0, 0); }
static int target_download_texels(TargetEntry *e, float *out, uint8_t *raw, int srgb) {   /* raw: the texture's bytes as they are (kind_bytes a texel) instead of floats */
	if (e == scene_entry) batch_flush("target download");   /* the pending draws are what is being read */
	const uint64_t pixels = (uint64_t)e->width * e->height;
	const uint32_t bpp = kind_bytes(e->kind);
	if (!e->color || !pixels || !bpp || pixels > UINT32_MAX / bpp || (!out && !raw)) return 0;
	const uint32_t npx = (uint32_t)pixels, n = bpp * npx;
	SDL_GPUTransferBufferCreateInfo xci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = n };
	SDL_GPUTransferBuffer *xb = SDL_CreateGPUTransferBuffer(gpu(), &xci);
	if (!xb) {
		/* One bounded retry for transient staging pressure. Never submit
		 * a null transfer buffer to SDL's Vulkan backend. */
		xb = SDL_CreateGPUTransferBuffer(gpu(), &xci);
		if (!xb) goto failed;
	}
	if (TSCALED(e) && !target_lo(e)) goto failed;
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
	if (!cmd) goto failed;
	SDL_GPUTexture *down = e->color;
	if (TSCALED(e)) {   /* scaled: one sample of each pixel's n x n block, into the 1x copy (nearest: the guest's bytes are a sample, not a blend -- a packed G-buffer averaged is garbage) */
		SDL_GPUBlitInfo bl = { .source = { .texture = e->color, .w = TSX(e, e->width), .h = TSY(e, e->height) }, .destination = { .texture = e->lo, .w = e->width, .h = e->height }, .load_op = SDL_GPU_LOADOP_DONT_CARE, .filter = SDL_GPU_FILTER_NEAREST };
		target_scale_blit(cmd,bl,e->width,e->height,e->sx,1); down = e->lo;
	}
	SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
	if (!cp) { SDL_CancelGPUCommandBuffer(cmd); goto failed; }
	SDL_GPUTextureRegion src = { .texture = down, .w = e->width, .h = e->height, .d = 1 };
	SDL_GPUTextureTransferInfo dst = { .transfer_buffer = xb, .pixels_per_row = e->width, .rows_per_layer = e->height };
	SDL_DownloadFromGPUTexture(cp, &src, &dst);
	SDL_EndGPUCopyPass(cp);
	SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
	if (!fence) goto failed;
	const uint64_t tw = sync_t0();
	const int ready = SDL_WaitForGPUFences(gpu(), true, &fence, 1);
	sync_wait_end(SYNC_DOWNLOAD, tw);
	SDL_ReleaseGPUFence(gpu(), fence);
	if (!ready) goto failed;
	const uint8_t *map = SDL_MapGPUTransferBuffer(gpu(), xb, false);
	if (!map) goto failed;
	if (srgb) pack_extended_srgb(raw, (const uint16_t *)map, npx);
	else if (raw) memcpy(raw, map, n);
	else texels_to_floats(e->kind, map, out, npx);
	SDL_UnmapGPUTransferBuffer(gpu(), xb);
	SDL_ReleaseGPUTransferBuffer(gpu(), xb);
	return 1;
failed:
	fprintf(stderr, "    gpu: target %#x download failed (%u bytes): %s\n", e->addr, n, SDL_GetError());
	if (xb) SDL_ReleaseGPUTransferBuffer(gpu(), xb);
	return 0;
}
/* an 8-bit target whose guest format is the GPU texture's own byte layout (gfx_target_plain_rgba8): guest memory takes the
 * downloaded bytes as they are -- the float round trip (decode, then encode texel by texel) cost ~3 ms a 960x544 present */
static int target_raw_ok(const TargetEntry *e, const GfxTarget *t) {
	return ((e->kind == TK_U8 || e->kind == TK_U8S) && t->stride == e->width && gfx_target_plain_rgba8(t))
	    || (e->kind == TK_RAW && kind_bytes(TK_RAW) == 8 && t->type == 0 && t->stride == e->width);   /* a raw-word target: its texels are the guest's 8 bytes a pixel */
}
static int target_download_to_buffer(TargetEntry *e, uint8_t *out) {   /* as RGBA8, for RECOMP_GFX_CHECK's comparison */
	uint32_t npx = e->width * e->height;
	float *f = malloc((size_t)16 * npx);
	if (!f || !target_download_floats(e, f)) { free(f); return 0; }
	floats_to_texels(TK_U8, f, out, npx); free(f);
	return 1;
}
static void textures_invalidate(uint32_t lo, uint32_t hi);
/* the GPU colour texture -> guest memory, in the game's declared format, exactly as gfx_soft.c's
 * target_write would have stored the same colours (so a CPU-fallback draw, a texture that reads
 * this memory in another format or layout, present and RECOMP_SHOT all see the real bytes) */
static const char *sync_why = "";   /* for the trace: what asked for this download */
static void target_download_to_guest(TargetEntry *e) {
	if (trace_sync()) fprintf(stderr, "gpu trace: download target %#x to guest %s (after %u gpu + %u software draws)\n", e->addr, sync_why, n_gpu_draws, n_fallback);
	uint64_t tdl0 = us_now(); n_tgt_downloads++;
	const uint64_t dl0 = plat_now_us();   /* (RECOMP_GPU_DLSTATS: the reason/size/cost split, independent of us_now()) */
	uint32_t npx = e->width * e->height;
	GfxTarget t = target_entry_as_gfx(e);
	uint32_t gbytes = (uint32_t)gfx_target_bpp(&t) * npx;
	const uint16_t box[4] = { e->bx0, e->by0, e->bx1, e->by1 };
	const int srgb = extended_srgb_guest_io(e->kind, &t);
	if (srgb || target_raw_ok(e, &t)) {
		gwatch_write_begin(e->addr, gbytes);
		uint8_t *keep = box_keep(e->addr, e->width, e->height, e->type, (uint32_t)gfx_target_bpp(&t), box);
		if (!target_download_texels(e, 0, G(e->addr), srgb)) {
			free(keep);
			gwatch_write_end(e->addr, gbytes);
			return;   /* keep the target dirty for the next sync */
		}
		box_put_back(keep, e->addr, e->width, e->height, (uint32_t)gfx_target_bpp(&t), box);
		gwatch_write_end(e->addr, gbytes);
		e->gpu_dirty = 0; box_none(e);
		textures_invalidate(e->addr, e->addr + gbytes);
		t_tgt_download += us_now() - tdl0;
		dlstat_note(sync_why, gbytes, dl0);
		if (hitch_log() && us_now() - tdl0 > 1000) fprintf(stderr, "    gpu hitch: target %#x %ux%u downloaded to guest memory %s in %.2f ms\n", e->addr, e->width, e->height, sync_why, (us_now() - tdl0) / 1e3);
		return;
	}
	float *f = malloc((size_t)16 * npx);
	if (!f || !target_download_floats(e, f)) { free(f); return; }
	{	/* RECOMP_GPU_TRACE_ADDR=hexaddr: every download that writes that guest address (which target, why) -- what found a
		 * stale float target clobbering Killzone's glass strip (2026-10-17) */
		static uint32_t ta = 1; if (ta == 1) { const char *v = getenv("RECOMP_GPU_TRACE_ADDR"); ta = v ? (uint32_t)strtoul(v, 0, 16) : 0; }
		if (ta && ta >= e->addr && ta < e->addr + gbytes)
			fprintf(stderr, "gpu trace addr: download target %#x fmt %#x %ux%u kind %d (frame %llu) %s writes %#x\n", e->addr, t.format, e->width, e->height, e->kind, (unsigned long long)gpu_frame_no, sync_why, ta);
	}
	gwatch_write_begin(e->addr, gbytes);   /* one call opens the pages under a watched texture, instead of a write fault per page */
	uint8_t *keep = box_keep(e->addr, e->width, e->height, e->type, (uint32_t)gfx_target_bpp(&t), box);
	if (keep && !e->box_said) { e->box_said = 1; fprintf(stderr, "    gpu: target %#x %ux%u comes down as its drawn box %u,%u-%u,%u: guest memory keeps the rest\n", e->addr, e->width, e->height, box[0], box[1], box[2], box[3]); }
	gfx_encode_target_f32(&t, f);
	box_put_back(keep, e->addr, e->width, e->height, (uint32_t)gfx_target_bpp(&t), box);
	gwatch_write_end(e->addr, gbytes);
	{ static uint32_t ta = 1, last = 0xdeadbeef; if (ta == 1) { const char *v = getenv("RECOMP_GPU_TRACE_ADDR"); ta = v ? (uint32_t)strtoul(v, 0, 16) : 0; }
	  if (ta && ta >= e->addr && ta < e->addr + gbytes && RD32(ta) != last) { last = RD32(ta); fprintf(stderr, "gpu trace addr: frame %llu: %#x now holds %#x\n", (unsigned long long)gpu_frame_no, ta, last); } }
	if (trace_sync() && npx > 10 * e->width + 10) fprintf(stderr, "gpu trace:   download (10,10) = %g %g %g -> guest word %#x\n", f[4 * (10 * e->width + 10)], f[4 * (10 * e->width + 10) + 1], f[4 * (10 * e->width + 10) + 2], RD32(e->addr + 4 * (10 * e->width + 10)));
	free(f);
	e->gpu_dirty = 0; box_none(e);
	textures_invalidate(e->addr, e->addr + gbytes);
	t_tgt_download += us_now() - tdl0;
	dlstat_note(sync_why, gbytes, dl0);
	if (hitch_log() && us_now() - tdl0 > 1000) fprintf(stderr, "    gpu hitch: target %#x %ux%u downloaded to guest memory %s in %.2f ms\n", e->addr, e->width, e->height, sync_why, (us_now() - tdl0) / 1e3);
}

/* ---------------------------------------------------------------- pipelines */
typedef struct PipeEntry {
	uint32_t vprog, fprog;
	GfxBlend blend; int cull; int cull_sdl; uint32_t depth_func; int depth_write;   /* cull_sdl: the SDL cull mode this draw's cull + viewport flip resolve to */
	uint8_t stencil_func, stencil_fail, depth_fail, depth_pass, stencil_cmask, stencil_wmask, stencil_ref;
	int has_depth, ckind;   /* ckind: the colour target's kind (its texture format) */
	int depth_ok, stencil_ok;   /* the bound depth/stencil surface's own format: an S8-only surface
	                             * must not depth-test, a depth-only one must not stencil-test */
	uint8_t empty_fragment;    /* Compiled null shader with no uniform bindings. */
	uint8_t fp_disabled;       /* sceGxmSetFrontFragmentProgramEnable(..., DISABLED): no colour write */
	int8_t dbf, dbu;           /* GfxDraw.depth_bias_factor / _units */
	uint8_t dbs;               /* the render scale the slope factor was multiplied by (bias_scale; 0 without a slope factor) */
	SDL_GPUGraphicsPipeline *pipe; SDL_GPUGraphicsPipeline *packed[3]; unsigned packed_bits; int geometry_trace; int pending;   /* pending: a build worker is creating pipe (gpu_async) */
	const void *vse, *fse;            /* the ShaderEntries: a program's variants (cube_mask, snap_mask) share its hash */
	const int *smp_units; int nsmp;   /* points at the fragment ShaderEntry's own arrays */
	int fetch;                         /* the fragment shader samples the framebuffer copy at binding nsmp (fetch mode 1 only: a framebuffer-fetch program needs nothing bound or copied) */
	uint32_t hkey; int hnext; uint64_t used;   /* the table's hash index (pipe_key_hash, bucket chain: index + 1) and last use (LRU) */
	uint8_t low, prebuilt;   /* as ShaderEntry's */
	SDL_GPUGraphicsPipeline *mv_pipe; uint8_t mv_tried; uint64_t mv_retry_after; const void *mv_vse;   /* the motion pass's pipeline for this one's draws (mv_pipeline) and its vertex shader (the motion variant) */
} PipeEntry;
/* The pipeline table: a hash index, and when full the least recently used pipeline goes (after the batch's draws that
 * use it). It was a fixed 2048 with a linear search per draw and no eviction; a 10-minute Killzone session with
 * render-scale changes (the slope bias and the snap variants make pipelines per scale) filled it, and from then on
 * every draw wanting a new pipeline went to the software path -- each one a 6 ms download and re-upload of the HDR
 * target, ~200 ms frames whenever a new effect or area came into view (2026-10-17). */
#define MAXPIPE 4096
#define PIPE_HASH 4096
/* Synchronous startup only. This small fixed list never grows under
 * pressure. Unlisted pipelines retain their original shader. */
static struct { PipeJob jobs[8]; unsigned n; int enabled; } geometry_work;
static void geometry_defer(const PipeJob *j) {
	if (!geometry_work.enabled || !j || !j->p || !j->p->pipe || j->async || j->warm || j->null_fs ||
	    !j->fse || j->fse->rid != RAW_RECIPE || !geometry_matches(j->fse) ||
	    j->p->ckind != TK_RAW || j->ctd.format != kind_format(TK_RAW) ||
	    j->p->fp_disabled || j->p->empty_fragment || j->p->fse != j->fse || j->p->fprog != RAW_PROGRAM ||
	    j->ci.vertex_input_state.num_vertex_buffers || j->ci.vertex_input_state.num_vertex_attributes ||
	    j->ci.target_info.num_color_targets != 1 || geometry_work.n >= 8) return;
	for (unsigned i=0; i<geometry_work.n; i++) if (geometry_work.jobs[i].p == j->p) return;
	PipeJob *copy=&geometry_work.jobs[geometry_work.n++];
	*copy=*j;
	copy->ci.target_info.color_target_descriptions=NULL;
}

/* The selected pipeline shares the primary descriptor layout and
 * vertex shader. Publish the entire set through the normal pending flag. */
/* Collect only proven candidates while the mandatory pipelines are built.
 * The preflight/restore thread is the sole writer. Each base pipeline has
 * already succeeded and occupies a stable table slot until startup ends. */
static struct { PipeJob *jobs; unsigned n, cap; int enabled; } material_work;
static void material_defer(PipeJob *j) {
	if (!material_work.enabled || !j->p || !j->p->pipe || j->p->packed_bits ||
	    !j->fse || !j->fse->rid || !j->fse->snap_mask || j->warm || j->async || j->null_fs ||
	    j->ci.vertex_input_state.num_vertex_buffers || j->ci.vertex_input_state.num_vertex_attributes ||
	    j->ci.target_info.num_color_targets != 1) return;
	unsigned n, a, b;
	if (!material_recipe(j->fse->spv_hash, &n, &a, &b)) return;
	if (material_work.n == material_work.cap) {
		if (material_work.cap >= MAXPIPE) return;
		unsigned cap = material_work.cap ? material_work.cap * 2 : 32;
		PipeJob *next = realloc(material_work.jobs, cap * sizeof *next);
		if (!next) return;
		material_work.jobs = next;
		material_work.cap = cap;
	}
	PipeJob *copy = &material_work.jobs[material_work.n++];
	*copy = *j;
	copy->ci.target_info.color_target_descriptions = NULL;
}
static void material_pipelines(PipeJob *j) {
    if (j->warm || !j->fse || !j->fse->packed_bits || j->null_fs) return;
    const unsigned bits=j->fse->packed_bits;
    if (bits!=1 && bits!=3) return;
#ifdef RECOMP_CODBOD_REPLAY
    const char *test=getenv("RECOMP_CODBOD_PACKED_PROBE");
#else
	const char *test=NULL;
#endif
    if (!shader_preparing && !(test && !strcmp(test,"1"))) return;
    SDL_GPUGraphicsPipelineCreateInfo ci=j->ci;
    for (unsigned i=0;i<bits;++i) {
        ci.fragment_shader=j->fse->packed[i];
        SDL_GPUGraphicsPipeline *alt=ci.fragment_shader ? SDL_CreateGPUGraphicsPipeline(gpu(), &ci) : NULL;
        if (!alt) {
            for (unsigned k=0;k<i;++k) {
                SDL_ReleaseGPUGraphicsPipeline(gpu(),j->p->packed[k]);
                j->p->packed[k]=NULL;
            }
            return;
        }
        j->p->packed[i]=alt;
    }
    j->p->packed_bits=bits;
    if (getenv("RECOMP_CODBOD_VIEW_KERNEL_TRACE"))
        fprintf(stderr,"P32V %08x %u\n",j->fse->hash,bits);
}
static void pipeline_build(PipeJob *j) {
	j->ci.target_info.color_target_descriptions = &j->ctd;
	/* The queue acquires shader completion before dispatch. A caller that could not enqueue still has to wait. */
	if (j->vse) {
		if (!j->async && shader_pending(j->vse)) build_wait(&j->vse->pending);
		j->ci.vertex_shader = j->vse->shader;
	}
	if (j->fse) {
		if (!j->async && shader_pending(j->fse)) build_wait(&j->fse->pending);
		j->ci.fragment_shader = j->fse->shader;
	}
	if (!j->ci.vertex_shader || !j->ci.fragment_shader) {   /* a shader that failed to compile: no pipeline -- its draws are dropped at the flush */
		fprintf(stderr, "    gpu: pipeline %#x/%#x: a shader failed to build\n", j->vprog, j->fprog);
		j->p->pipe = 0; __atomic_store_n(&j->p->pending, 0, __ATOMIC_RELEASE);
		if (j->warm) { warm_unref(j->vse); warm_unref(j->fse); free(j->p); }
		return;
	}
	uint64_t tpb0 = us_now();
#ifdef RECOMP_MTL_ARCHIVE
	if (mtl_archive_on) { ShaderEntry *v = j->vse, *f = j->fse;   /* this machine's archive: every pipeline a draw or a recipe makes (a predicted shader's too, once a draw uses it), not the predicted pass's own guesses; and its shaders' libraries while they have none */
		const int guess = j->warm && ((v && v->pred) || (f && f->pred));
		mtl_archive_want(!guess, v ? __atomic_exchange_n(&v->lib_key, 0, __ATOMIC_ACQ_REL) : 0, f ? __atomic_exchange_n(&f->lib_key, 0, __ATOMIC_ACQ_REL) : 0); }
#endif
	SDL_GPUGraphicsPipeline *pp = SDL_CreateGPUGraphicsPipeline(gpu(), &j->ci);
#ifdef RECOMP_MTL_ARCHIVE
	if (mtl_archive_on) mtl_archive_want_clear();   /* (if SDL made none) */
#endif
	uint64_t dt = us_now() - tpb0; __atomic_add_fetch(&t_pipe_build, dt, __ATOMIC_RELAXED); __atomic_add_fetch(&n_pipe_builds, 1, __ATOMIC_RELAXED);
	sync_work_add(WORK_PIPE_COMPILE, dt);
	if (hitch_log() && (dt > 300 || j->async) && !j->p->prebuilt) fprintf(stderr, "    gpu hitch: pipeline %#x/%#x created in %.2f ms%s\n", j->vprog, j->fprog, dt / 1e3, j->async ? " (by a worker)" : "");
	if (!pp) fprintf(stderr, "    gpu: pipeline %#x/%#x: %s\n", j->vprog, j->fprog, SDL_GetError());
	j->p->pipe = pp;
	if (pp && !j->async && shader_preparing) { material_defer(j); geometry_defer(j); }
	else if (pp && j->fse && j->fse->packed_bits) material_pipelines(j);
	__atomic_store_n(&j->p->pending, 0, __ATOMIC_RELEASE);
	warm_done(j->wkey, 'p', pp != 0);
	if (j->warm) __atomic_add_fetch(&prep_built, 1, __ATOMIC_RELAXED);
	if (j->warm) { if (pp) warm_release(0, pp); warm_unref(j->vse); warm_unref(j->fse); free(j->p); }   /* (its shaders' last reference releases them) */
}
static int pipeline_pending(const PipeEntry *p) { return p && __atomic_load_n(&p->pending, __ATOMIC_ACQUIRE); }
static PipeEntry pipelines[MAXPIPE]; static int npipelines; static int pipe_head[PIPE_HASH]; static uint64_t pipe_clock; static uint32_t n_pipe_evictions;
static uint32_t pipe_key_hash(const GfxDraw *d, const void *vs, const void *fs, int has_depth, int ckind, int depth_ok, int stencil_ok, int cull_sdl, int dbs) {
	uint64_t h = 1469598103934665603ULL;
#define PH(v) do { h ^= (uint64_t)(v); h *= 1099511628211ULL; } while (0)
	PH((uintptr_t)vs); PH((uintptr_t)fs); PH((uint32_t)d->cull); PH((uint32_t)cull_sdl); PH(d->depth_func); PH((uint32_t)d->depth_write);
	PH(d->stencil_func | (uint32_t)d->stencil_fail << 8 | (uint32_t)d->depth_fail << 16 | (uint32_t)d->depth_pass << 24); PH(d->stencil_cmask | (uint32_t)d->stencil_wmask << 8);
	{ const uint8_t *b = (const uint8_t *)&d->blend; for (size_t i = 0; i < sizeof d->blend; i++) PH(b[i]); }
	PH((uint32_t)has_depth | (uint32_t)ckind << 4 | (uint32_t)depth_ok << 8 | (uint32_t)stencil_ok << 9 | (uint32_t)d->fp_disabled << 10);
	PH((uint8_t)d->depth_bias_factor | (uint32_t)(uint8_t)d->depth_bias_units << 8 | (uint32_t)dbs << 16);
#undef PH
	return (uint32_t)(h ^ (h >> 32));
}
static int batch_uses_pipe(const PipeEntry *p);
/* the least recently used pipeline not being built, out of the table (0: every one is being built) */
static PipeEntry *pipe_evict(void) {
	PipeEntry *v = 0;
	for (int i = 0; i < npipelines; i++) { PipeEntry *p = &pipelines[i]; if (!pipeline_pending(p) && (!v || p->used < v->used)) v = p; }
	if (!v) return 0;
	if (batch_uses_pipe(v)) batch_flush("pipeline evicted");
	int idx = (int)(v - pipelines) + 1;
	for (int *link = &pipe_head[v->hkey % PIPE_HASH]; *link; link = &pipelines[*link - 1].hnext) if (*link == idx) { *link = v->hnext; break; }
	if (v->pipe) SDL_ReleaseGPUGraphicsPipeline(gpu(), v->pipe);
	if (v->mv_pipe) SDL_ReleaseGPUGraphicsPipeline(gpu(), v->mv_pipe);
    for (unsigned k=0;k<v->packed_bits;++k) SDL_ReleaseGPUGraphicsPipeline(gpu(),v->packed[k]);
	if (!n_pipe_evictions++) fprintf(stderr, "    gpu: the pipeline table is full (%d): the least recently used ones are released from now on\n", npipelines);
	return v;
}
static SDL_GPUCompareOp conv_cmp(uint32_t f) { static const SDL_GPUCompareOp t[8] = {
	SDL_GPU_COMPAREOP_NEVER, SDL_GPU_COMPAREOP_LESS, SDL_GPU_COMPAREOP_EQUAL, SDL_GPU_COMPAREOP_LESS_OR_EQUAL,
	SDL_GPU_COMPAREOP_GREATER, SDL_GPU_COMPAREOP_NOT_EQUAL, SDL_GPU_COMPAREOP_GREATER_OR_EQUAL, SDL_GPU_COMPAREOP_ALWAYS };
	return t[f & 7]; }
static SDL_GPUStencilOp conv_sop(uint8_t o) { static const SDL_GPUStencilOp t[8] = {
	SDL_GPU_STENCILOP_KEEP, SDL_GPU_STENCILOP_ZERO, SDL_GPU_STENCILOP_REPLACE, SDL_GPU_STENCILOP_INCREMENT_AND_CLAMP,
	SDL_GPU_STENCILOP_DECREMENT_AND_CLAMP, SDL_GPU_STENCILOP_INVERT, SDL_GPU_STENCILOP_INCREMENT_AND_WRAP, SDL_GPU_STENCILOP_DECREMENT_AND_WRAP };
	return t[o & 7]; }
static SDL_GPUBlendFactor conv_factor(uint8_t f) { static const SDL_GPUBlendFactor t[10] = {
	SDL_GPU_BLENDFACTOR_ZERO, SDL_GPU_BLENDFACTOR_ONE, SDL_GPU_BLENDFACTOR_SRC_COLOR, SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_COLOR,
	SDL_GPU_BLENDFACTOR_SRC_ALPHA, SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_GPU_BLENDFACTOR_DST_COLOR, SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_COLOR,
	SDL_GPU_BLENDFACTOR_DST_ALPHA, SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_ALPHA };
	return f < 10 ? t[f] : SDL_GPU_BLENDFACTOR_ONE; }
/* SceGxmBlendFunc: 0 NONE, 1 ADD, 2 SUBTRACT, 3 REVERSE_SUBTRACT, 4 MIN, 5 MAX -- MIN/MAX take the
 * raw source/destination values on real hardware (SDL_GPU's own doc comment agrees: no factors
 * mentioned), matching gfx_soft.c's blend_apply; the caller forces both factors to ONE for those
 * two so a factor that would otherwise scale them first can't. */
static SDL_GPUBlendOp conv_blendop(uint8_t f) { static const SDL_GPUBlendOp t[6] = {
	SDL_GPU_BLENDOP_ADD, SDL_GPU_BLENDOP_ADD, SDL_GPU_BLENDOP_SUBTRACT, SDL_GPU_BLENDOP_REVERSE_SUBTRACT,
	SDL_GPU_BLENDOP_MIN, SDL_GPU_BLENDOP_MAX };
	return f < 6 ? t[f] : SDL_GPU_BLENDOP_ADD; }

static SDL_GPUShader *null_fragment_shader(void);   /* (below, with the other built-in shaders) */
/* RECOMP_GPU_NULL_FS=0: a colour-masked draw runs its real fragment program behind a zero write mask, as before */
static int null_fs_on(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_GPU_NULL_FS"); v = !(e && *e && *e == '0'); } return v; }
/* a depth bias's slope term is the factor times the triangle's depth slope per pixel, and at render scale n the GPU's
 * pixels are n times smaller than the Vita's: the same surface has 1/n of the slope per pixel and got 1/n of the bias the
 * game asked for. Killzone's decals (factor -2) at 3x kept the constant term only, enough up close; on distant walls at
 * a glancing angle, where the slope term is most of it, they flickered in and out as the camera moved (2026-10-17). */
static int slope_scale(int sx, int sy) {
	return cod_fract(sx) || cod_fract(sy) ? sx : SDL_max(sx, sy);
}
static int bias_scale(const GfxDraw *d) {
	return d->depth_bias_factor ? slope_scale(scene_sx, scene_sy) : 0;
}
/* the pipeline get_pipeline builds for this draw state and these shaders (the shader recipes' warm-up builds the same outside
 * the table); *null_fs_io: a colour-masked draw's empty fragment shader (null_fs_on), decided here when < 0. The colour
 * target's description goes to *ctd_out: the caller points ci at its own copy (pipeline_build). */
static void pipe_create_info(const GfxDraw *d, const ShaderEntry *fs, int has_depth, int ckind, int depth_ok, int stencil_ok, int cull_sdl, int *null_fs_io,
                             SDL_GPUGraphicsPipelineCreateInfo *ci_out, SDL_GPUColorTargetDescription *ctd_out) {
	const int dbs = bias_scale(d);
	int dbg_noblend = getenv("RECOMP_GPU_DEBUG_NOBLEND") != 0, dbg_nodepth = getenv("RECOMP_GPU_DEBUG_NODEPTH") != 0;   /* TEMP diagnostics */
	SDL_GPUColorTargetBlendState bs = {0};
	int cf = d->blend.color_func, af = d->blend.alpha_func;
	/* SCE_GXM_BLEND_FUNC_NONE (0) on a channel: the source passes through unblended, i.e. ADD with
	 * factors ONE/ZERO -- not the ZERO/ONE factors the blend info happens to carry (gfx_soft.c's
	 * blend_apply has the same rule; Unit 13's SSAO pass is func NONE, mask R) */
	/* TEMP diagnostic (RECOMP_GPU_FETCH_NOBLEND=1): a program that blends itself through FRAGCOLOR gets no fixed-function blend on top */
	int fetch_noblend = fs->fetch && getenv("RECOMP_GPU_FETCH_NOBLEND");
	if (d->blend.present && !dbg_noblend && !fetch_noblend && (cf || af)) {
		bs.enable_blend = true;
		bs.src_color_blendfactor = cf == 0 || cf >= 4 ? SDL_GPU_BLENDFACTOR_ONE : conv_factor(d->blend.color_src);
		bs.dst_color_blendfactor = cf == 0 ? SDL_GPU_BLENDFACTOR_ZERO : cf >= 4 ? SDL_GPU_BLENDFACTOR_ONE : conv_factor(d->blend.color_dst);
		bs.color_blend_op = conv_blendop(cf);
		bs.src_alpha_blendfactor = af == 0 || af >= 4 ? SDL_GPU_BLENDFACTOR_ONE : conv_factor(d->blend.alpha_src);
		bs.dst_alpha_blendfactor = af == 0 ? SDL_GPU_BLENDFACTOR_ZERO : af >= 4 ? SDL_GPU_BLENDFACTOR_ONE : conv_factor(d->blend.alpha_dst);
		bs.alpha_blend_op = conv_blendop(af);
	}
	if (fs->fzero) {   /* a FRAGCOLOR program's blend-unit variant (gfx_gpu_draw: no GXM blend of its own): the module outputs X (and 1 - K), the target supplies the colour it read */
		int c = fs->fzero, lerp = c == USSE_FB_LERP_KEEP || c == USSE_FB_LERP_OVER;
		bs.enable_blend = true; bs.color_blend_op = bs.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
		bs.src_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
		bs.dst_color_blendfactor = lerp ? SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA : SDL_GPU_BLENDFACTOR_ONE;
		bs.src_alpha_blendfactor = c == USSE_FB_LERP_KEEP ? SDL_GPU_BLENDFACTOR_ZERO : SDL_GPU_BLENDFACTOR_ONE;   /* keep: the source alpha is 1 - K, not the target's */
		bs.dst_alpha_blendfactor = c == USSE_FB_ADD_REPLACE ? SDL_GPU_BLENDFACTOR_ZERO : c == USSE_FB_LERP_OVER ? SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA : SDL_GPU_BLENDFACTOR_ONE;
	}
	/* SceGxmColorMask (A=1 R=2 G=4 B=8) -> SDL_GPUColorComponentFlags (R=1 G=2 B=4 A=8); forced to
	 * nothing when the fragment program itself is disabled (depth/stencil still ran, above) */
	if (d->fp_disabled) { bs.enable_color_write_mask = true; bs.color_write_mask = 0; }
	else if (d->blend.present && (d->blend.mask & 0xf) != 0xf) {
		bs.enable_color_write_mask = true;
		bs.color_write_mask = (uint8_t)((d->blend.mask & 2 ? 1 : 0) | (d->blend.mask & 4 ? 2 : 0) | (d->blend.mask & 8 ? 4 : 0) | (d->blend.mask & 1 ? 8 : 0));
	}
	SDL_GPUColorTargetDescription ctd = { .format = kind_format(ckind), .blend_state = bs };
	SDL_GPUDepthStencilState dss = {0};
	has_depth = has_depth && !dbg_nodepth;
	int dtest = has_depth && depth_ok;
	dss.enable_depth_test = dtest; dss.enable_depth_write = dtest && d->depth_write; dss.compare_op = conv_cmp(d->depth_func);
	/* ALWAYS with keep/keep/keep is a no-op; ALWAYS with a write op (Unit 13 draws its clip masks
	 * that way: always, depth-pass INCR) is not -- skipping those dropped the mask entirely */
	dss.enable_stencil_test = has_depth && stencil_ok && (d->stencil_func != 7 || d->stencil_fail || d->depth_fail || d->depth_pass);
	SDL_GPUStencilOpState sos = { conv_sop(d->stencil_fail), conv_sop(d->depth_pass), conv_sop(d->depth_fail), conv_cmp(d->stencil_func) };
	dss.front_stencil_state = dss.back_stencil_state = sos; dss.compare_mask = d->stencil_cmask; dss.write_mask = d->stencil_wmask;

	/* A draw with its fragment program disabled (sceGxmSetFrontFragmentProgramEnable DISABLED: Uncharted's
	 * ~80 shadow casters and its stencil light volumes a frame, Unit 13's clip masks) writes depth and
	 * stencil only. Its pipeline gets a fragment shader that does nothing instead of the real program
	 * behind the zero colour mask above: no texture lookups or bindings (gfx_gpu_draw's nsmp/fetch gate),
	 * no FRAGCOLOR copy and pass split, and no fragment work on the GPU for pixels that keep nothing.
	 * Not for a program that KILLs or writes depth (DEPTHF): those decide what the depth/stencil pass
	 * does, and the software reference runs them (gfx_soft.c: its no-colour store comes after the shader). */
	int null_fs = *null_fs_io > 0;
	if (*null_fs_io < 0 && d->fp_disabled && null_fs_on()) {
		const UsseProgram *fp = usse_get(d->fprog); const UsseFragLayout *fl = usse_fragment_layout(fp);
		null_fs = !(fl && fl->discard_used) && !usse_program_uses_kill(fp) && !usse_program_uses_depthf(fp) && null_fragment_shader() != 0;
	}
	*null_fs_io = null_fs;
	SDL_GPUGraphicsPipelineCreateInfo ci = {0};   /* (filled here, copied out at the end) */
	if (null_fs) ci.fragment_shader = null_fragment_shader();
	ci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
	ci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
	/* SceGxmCullMode: gfx_soft.c's record_tri now culls (CULL_CW/CCW against the NDC winding,
	 * independent of the viewport), checked by diffing its own output on Unit 13's frame 596
	 * against itself with culling compiled out -- byte-identical, because an opaque 3D scene's
	 * back faces are already hidden behind its front faces by the depth test, so culling them
	 * doesn't move a pixel there; a real test of the winding *direction* needs a scene where it's
	 * visible. Mapping the same cull_mode here (either BACK-for-CW or the reverse) measurably
	 * changed Unit 13's 596 GPU replay against the software reference it's checked against (its sky
	 * gradient, specifically) -- so the winding convention this pipeline's CCW front_face implies
	 * isn't pinned down yet; left off (as before) rather than guessed at. */
	ci.rasterizer_state.cull_mode = (SDL_GPUCullMode)cull_sdl;   /* resolved by the caller from SceGxmCullMode and the viewport's y flip (see gfx_gpu_draw) */
	ci.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
	ci.rasterizer_state.enable_depth_clip = false;   /* clamp, not clip: gfx_soft.c (the reference) never discards a fragment for its z being outside [0,w], only for failing the depth test */
	if (d->depth_bias_factor || d->depth_bias_units) {   /* polygon offset (GfxDraw.depth_bias_*): units in the depth format's steps, factor on the slope */
		ci.rasterizer_state.enable_depth_bias = true; ci.rasterizer_state.depth_bias_constant_factor = (float)d->depth_bias_units;
		ci.rasterizer_state.depth_bias_slope_factor = (float)d->depth_bias_factor * cod_ratio(dbs,COD_X); ci.rasterizer_state.depth_bias_clamp = 0;   /* (bias_scale) */
	}
	ci.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
	ci.depth_stencil_state = dss;
	ci.target_info.num_color_targets = 1;   /* (the colour target: the job's copy of ctd, pipeline_build) */
	ci.target_info.has_depth_stencil_target = has_depth; ci.target_info.depth_stencil_format = depth_format();
	*ci_out = ci; *ctd_out = ctd;
}
static uint32_t n_pipes_made;   /* get_pipeline's new entries (a recipe's prebuild counts its own) */
static uint64_t pipe_warm_key(uint64_t vkey, uint64_t fkey, const int32_t v[NPV]) {   /* a pipeline's key in warm.txt: its shaders' and pipe_state's record */
	uint64_t w[NPV + 4]; w[0] = vkey; w[1] = fkey;
	for (int k = 0; k < NPV; k++) w[2 + k] = (uint32_t)v[k];
	w[NPV + 2] = (uint64_t)depth_format(); w[NPV + 3] = (uint64_t)(v[6] && null_fs_on());
	return hash_bytes(w, sizeof w);
}
/* null_fs: -1 decided here (a draw), else its recipe's; low: a shader recipe's prebuild (bq_head[2]) */
static PipeEntry *get_pipeline(const GfxDraw *d, const ShaderEntry *vs, const ShaderEntry *fs, int has_depth, int ckind, int depth_ok, int stencil_ok, int cull_sdl, int null_fs_rec, int low) {
	int dbs = bias_scale(d);
	uint32_t hk = pipe_key_hash(d, vs, fs, has_depth, ckind, depth_ok, stencil_ok, cull_sdl, dbs);
	for (int i = pipe_head[hk % PIPE_HASH]; i; i = pipelines[i - 1].hnext) {
		PipeEntry *p = &pipelines[i - 1];
		if (p->hkey == hk && p->vprog == vs->hash && p->fprog == fs->hash && p->vse == vs && p->fse == fs && p->cull == d->cull && p->cull_sdl == cull_sdl && p->depth_func == d->depth_func && p->depth_write == d->depth_write
		    && p->stencil_func == d->stencil_func && p->stencil_fail == d->stencil_fail && p->depth_fail == d->depth_fail && p->depth_pass == d->depth_pass
		    && p->stencil_cmask == d->stencil_cmask && p->stencil_wmask == d->stencil_wmask   /* the reference is dynamic state, not part of the pipeline */
		    && !memcmp(&p->blend, &d->blend, sizeof(GfxBlend)) && p->has_depth == has_depth && p->ckind == ckind
		    && p->depth_ok == depth_ok && p->stencil_ok == stencil_ok && p->fp_disabled == d->fp_disabled && p->dbf == d->depth_bias_factor && p->dbu == d->depth_bias_units && p->dbs == dbs)
			{
				if (!low) {
					p->used = ++pipe_clock;
					if (p->prebuilt) { p->prebuilt = 0; rc.used_pp++; sync_work_add(WORK_READY_PIPELINE, 1); }
					if (p->low) { p->low = 0; if (pipeline_pending(p)) bq_promote(0, p); }
				}
				return p;
			}
	}
	static int cap = -1; if (cap < 0) { const char *e = getenv("RECOMP_GPU_PIPE_CAP"); cap = e && atoi(e) > 0 && atoi(e) < MAXPIPE ? atoi(e) : MAXPIPE; }   /* (a smaller table to test eviction) */
	PipeEntry *p = npipelines < cap ? &pipelines[npipelines++] : shader_preparing ? 0 : pipe_evict();
	if (!p) return 0;   /* (every entry being built at once: this draw takes the software path) */
	if (!low) sync_work_add(WORK_PIPELINE, 1);
	memset(p, 0, sizeof *p); p->hkey = hk; p->used = ++pipe_clock; p->low = p->prebuilt = (uint8_t)low; n_pipes_made++; p->hnext = pipe_head[hk % PIPE_HASH]; pipe_head[hk % PIPE_HASH] = (int)(p - pipelines) + 1;
	p->vprog = vs->hash; p->fprog = fs->hash; p->blend = d->blend;   /* the programs by content: the patcher moves them between frames */ p->cull = d->cull; p->cull_sdl = cull_sdl; p->depth_func = d->depth_func; p->depth_write = d->depth_write;
	p->stencil_func = d->stencil_func; p->stencil_fail = d->stencil_fail; p->depth_fail = d->depth_fail; p->depth_pass = d->depth_pass;
	p->stencil_cmask = d->stencil_cmask; p->stencil_wmask = d->stencil_wmask; p->stencil_ref = d->stencil_ref; p->has_depth = has_depth; p->ckind = ckind;
	p->depth_ok = depth_ok; p->stencil_ok = stencil_ok; p->fp_disabled = d->fp_disabled; p->dbf = d->depth_bias_factor; p->dbu = d->depth_bias_units; p->dbs = (uint8_t)dbs;
	p->smp_units = fs->smp_units; p->nsmp = fs->nsmp; p->fetch = fetch_uses_sampler(fs->fetch); p->vse = vs; p->fse = fs;

	int null_fs = null_fs_rec; SDL_GPUGraphicsPipelineCreateInfo ci; SDL_GPUColorTargetDescription ctd;
	pipe_create_info(d, fs, has_depth, ckind, depth_ok, stencil_ok, cull_sdl, &null_fs, &ci, &ctd);
	p->empty_fragment = (uint8_t)(null_fs != 0);
	if (null_fs) { p->nsmp = 0; p->smp_units = 0; p->fetch = 0; }   /* gfx_gpu_draw binds nothing and takes no framebuffer copy for it */
	int32_t v[NPV]; pipe_state(d, has_depth, ckind, depth_ok, stencil_ok, cull_sdl, null_fs, v);
	BuildJob bj = { .is_pipe = 1, .low = low, .pj = { p, ci, ctd, d->vprog, d->fprog, us_now(), 0, (ShaderEntry *)vs, null_fs ? 0 : (ShaderEntry *)fs, null_fs, 0, vs->wkey && fs->wkey ? pipe_warm_key(vs->wkey, fs->wkey, v) : 0 } };
	p->pending = 1;
	if (shader_preparing || !gpu_async() || !build_enqueue(&bj)) pipeline_build(&bj.pj);
	if (!low) recipe_note_pipe(d, vs, fs, has_depth, ckind, depth_ok, stencil_ok, cull_sdl, null_fs);   /* (its own pipe_state: before pipe_create_info's debug overrides) */
	return p;
}

/* ---------------------------------------------------------------- scene/draw */
static GfxTarget scene_target; static int scene_first_draw, scene_soft;
/* Only PVRTC has a background decoder. Deferring a font, icon, or other
 * format can bind stale atlas contents or the fallback for an entire frame.
 * The final HUD pass needs every format ready at first use. */
static int codbod_immediate_texture(const TexEntry *e) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		enabled = title && !strcmp(title, "PCSB00232");
	}
	const uint32_t base = e->format & 0xff000000u;
	const int hud = scene_target.width == 960 && scene_target.height == 544;
	const int immediate = enabled && (hud || base < 0x80000000u || base > 0x83000000u);
	if (immediate && getenv("RECOMP_CODBOD_UPLOAD_TRACE"))
		fprintf(stderr, "immediate upload %llu %08x %ux%u hud=%d\n",
		        (unsigned long long)gpu_frame_no, e->format, e->width, e->height, hud);
	return immediate;
}
#include "gfx_hud_codbod.h"
#include "codbod_display_options.h"

extern uint64_t display_frames(void);
static uint64_t codbod_kill_marker_until;

void gfx_codbod_kill_marker_trigger(void) {
	if (!settings_int(CODBOD_KILL_MARKER_KEY, 1)) return;
	__atomic_store_n(&codbod_kill_marker_until, SDL_GetTicksNS() + 240000000ull, __ATOMIC_RELAXED);
	if (getenv("RECOMP_CODBOD_KILL_MARKER_AUDIT"))
		fprintf(stderr, "CoD-BOD kill marker: confirmed at frame %llu\n", (unsigned long long)display_frames());
}

/* A host-owned copy keeps the authored mask, UVs and HUD placement. Other
 * consumers of the original texture, especially scope and equipment layers,
 * retain the stock texture and shader. */
static SDL_GPUTexture *codbod_kill_marker_texture(const GfxDraw *d) {
	static const uint64_t fingerprints[] = {
		0xca8c3dc6b5403387ull, 0x5fd8837abf4fc84cull, 0x293882359c321c7full,
		0x6a4d10759921c58cull,
	};
	static SDL_GPUTexture *variants[SDL_arraysize(fingerprints)];
	const int crosshair = codbod_hud_reticle_program(d);
	const int hitmarker = codbod_hud_hitmarker_program(d);
	if (!codbod_hud_active || (!crosshair && !hitmarker) || scene_target.width != 960 || scene_target.height != 544 ||
	    !d->viewport_set || d->viewport_disabled || !d->indices || !d->count ||
	    SDL_GetTicksNS() >= __atomic_load_n(&codbod_kill_marker_until, __ATOMIC_RELAXED)) return NULL;
	const GfxTexture *t = &d->tex[0];
	if (!t->data || t->format != 0x87000000u || (t->u_mode & 0x30u) != 0x10u ||
	    !t->width || !t->height || t->width > 128 || t->height > 128 || (t->width & 3) || (t->height & 3)) return NULL;
	const uint64_t hash = hash_bytes(G(t->data), (size_t)t->width * t->height);
	unsigned i = 0;
	while (i < SDL_arraysize(fingerprints) && hash != fingerprints[i]) i++;
	if (i == SDL_arraysize(fingerprints) || (hitmarker != (i == 3))) return NULL;
	if (variants[i]) return variants[i];

	const uint32_t pixels = (uint32_t)t->width * t->height;
	SDL_GPUTextureCreateInfo ci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
	    .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER, .width = t->width, .height = t->height, .layer_count_or_depth = 1,
	    .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
	SDL_GPUTransferBufferCreateInfo upload = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = 4 * pixels };
	SDL_GPUTexture *color = SDL_CreateGPUTexture(gpu(), &ci);
	SDL_GPUTransferBuffer *buffer = color ? SDL_CreateGPUTransferBuffer(gpu(), &upload) : NULL;
	uint8_t *rgba = buffer ? SDL_MapGPUTransferBuffer(gpu(), buffer, false) : NULL;
	if (rgba) {
		gfx_decode_texture_rgba8(t, rgba);
		for (uint32_t at = 0; at < pixels * 4; at += 4) {
			const uint8_t level = SDL_max(rgba[at], SDL_max(rgba[at + 1], rgba[at + 2]));
			rgba[at] = level;
			rgba[at + 1] = (uint8_t)(level * 44u / 255u);
			rgba[at + 2] = (uint8_t)(level * 30u / 255u);
		}
		SDL_UnmapGPUTransferBuffer(gpu(), buffer);
		SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
		if (cmd) {
			SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(cmd);
			SDL_GPUTextureTransferInfo source = { .transfer_buffer = buffer, .pixels_per_row = t->width, .rows_per_layer = t->height };
			SDL_GPUTextureRegion dest = { .texture = color, .w = t->width, .h = t->height, .d = 1 };
			SDL_UploadToGPUTexture(copy, &source, &dest, false);
			SDL_EndGPUCopyPass(copy);
			if (SDL_SubmitGPUCommandBuffer(cmd)) variants[i] = color;
		}
	}
	if (buffer) SDL_ReleaseGPUTransferBuffer(gpu(), buffer);
	if (color && !variants[i]) SDL_ReleaseGPUTexture(gpu(), color);
	return variants[i];
}

/* ---------------------------------------------------------------- depth/stencil buffers, per surface address
 * One depth texture per depth/stencil surface address (ds_data; the colour address for an old
 * capture), as gfx_soft.c keeps them: a scene that force-loads its depth gets the texture the
 * scene that stored it left behind, on the GPU, without a round trip through guest memory. When
 * the newest content IS in guest memory (nothing GPU-side has written this surface yet: a capture's
 * recorded buffer, a CPU-rendered scene), the preload passes below write it into the texture. */
typedef struct { uint32_t key, w, h, ds_stride, fmt; uint8_t type, sx, sy, msx, msy; SDL_GPUTexture *tex, *pre_z, *pre_s, *stored; int gpu_newer, stored_ok, pre_bits; uint64_t used, gen, zgen, stored_zgen, pre_hash; } DepthEntry;   /* ds_stride: the surface's row stride in guest memory (GfxTarget.ds_stride; the texture is w = the colour stride wide); msx, msy: the surface's samples a texel of the texture across and down (depth_samples); gen: write_clock at its last change of any kind, zgen: at its last change of the depth plane (an X8U24 view reads only that); fmt, type: the surface's SceGxmDepthStencilFormat and layout (GfxTarget.ds_format/ds_type), what a view of it decodes */
/* stored, stored_ok: the surface as the scenes that stored it left it, while a later scene without FORCE_STORE draws over tex.
 * The hardware discards such a scene's depth and stencil at its end (they live in tile memory), so memory -- what the
 * next force-loading scene starts from and what a texture over the surface reads -- keeps the last stored scene's. Kept
 * only when gpu_newer (memory is stale: the GPU holds those values); stored_zgen: tex's zgen when they were copied.
 * pre_hash, pre_bits: the guest bytes pre_z/pre_s were decoded from (depth_guest_hash) and the stencil bits they hold. */
#define MAXDEPTHG 32
static DepthEntry depthsg[MAXDEPTHG]; static uint64_t depthg_clock;
/* the depth surface's samples per pixel of the scene's depth texture: an MSAA_DOWNSCALE scene draws single-sampled at its colour
 * surface's size, while its depth surface keeps every sample (a 4X target's: 2x2 a pixel, its stride twice the width); a 1X target
 * downscaled into a surface half its size, the same. Killzone reads its 4X 384x192 pass's depth back at sample size, 768x384 */
static void depth_samples(const GfxTarget *t, uint8_t *mx, uint8_t *my) {
	*mx = t->scale_mode && t->width && (uint32_t)t->rt_width * (t->ms_x ? t->ms_x : 1u) >= 2u * t->width ? 2 : 1;
	*my = t->scale_mode && t->height && (uint32_t)t->rt_height * (t->ms_y ? t->ms_y : 1u) >= 2u * t->height ? 2 : 1;
}
/* Skip the spare only for a proven live shared attachment. Do not rely on
 * a future depth allocation. Keep the first use, misses, failed creations
 * and other layouts on their normal private fallback path. The table changes
 * only at depth_entry_for on this render thread, after the colour lookup. */
static int shared_depth_layout(const GfxTarget *t, uint8_t sx, uint8_t sy) {
#if defined(_WIN32) && !defined(CASCADE_BASE)
	if (!t->data || !t->depth || !t->ds_data || t->ds_stencil_data ||
	    t->width != 720 || t->height != 408 || t->stride != 1024 || t->type ||
	    t->ds_format != 0x01266000u || t->ds_stride != 1024 || t->ds_type ||
	    t->scale_mode || sx != sy || !codbod_lighting_roles_enabled()) return 0;
	const uint32_t off = t->data - t->ds_data;
	const int single = t->ms_x == 1 && t->ms_y == 1 && t->rt_width == 720 && t->rt_height == 408;
	const int accumulation = single && codbod_lighting_surface(t) && codbod_accumulation_offset(off);
	const int geometry = single && t->format == 0x01000000u && t->ds_data - t->data == 0x338000u &&
	                     !t->ds_force_load && t->ds_force_store;
	const int particles = t->ms_x == 2 && t->ms_y == 2 && t->rt_width == 360 && t->rt_height == 204 &&
	                      !t->format && off == 0x1098000u && t->ds_force_load && !t->ds_force_store;
	if (!accumulation && !geometry && !particles) return 0;
	static int enabled = -1;
	if (enabled < 0) {
		const char *v = getenv("RECOMP_CODBOD_SHARED_DEPTH_FIRST");
		const char *driver = SDL_GetGPUDeviceDriver(gpu());
		enabled = (!v || !strcmp(v, "1")) && compact_game_streams() && driver && !strcmp(driver, "vulkan");
		fprintf(stderr, "CoD shared depth first: %d\n", enabled);
	}
	if (!enabled) return 0;
	const uint32_t w = cod_edge(sx, t->stride, COD_X), h = cod_edge(sy, t->height, COD_Y);
	return (w == 5120 && h == 2040) || (w == 3413 && h == 1360) ||
	       (w == 3012 && h == 1200) || (w == 2560 && h == 1020);
#else
	return 0;
#endif
}
static int shared_depth_first(const GfxTarget *t, uint8_t sx, uint8_t sy) {
	if (!shared_depth_layout(t, sx, sy)) return 0;
	for (int i = 0; i < MAXDEPTHG; ++i) {
		const DepthEntry *d = &depthsg[i];
		if (d->key != t->ds_data || d->w != t->stride || d->h != t->height || d->sx != sx || d->sy != sy) continue;
		return d->tex && d->fmt == t->ds_format && d->type == t->ds_type &&
		       d->ds_stride == t->ds_stride && d->msx == 1 && d->msy == 1;
	}
	return 0;
}
static SDL_GPUTexture *depth_texture(const DepthEntry *d) {   /* the surface's texture: its size at its scale */
	SDL_GPUTextureCreateInfo dci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = depth_format(), .usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER,   /* SAMPLER: a depth buffer read back as an X8U24 texture is a view of this (target_view) */
		.width = TSX(d, d->w), .height = TSY(d, d->h), .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
	return SDL_CreateGPUTexture(gpu(), &dci);
}
static DepthEntry *depth_entry_for(const GfxTarget *t, int sx, int sy, int *fresh) {   /* sx, sy: the scene's target's scale */
	uint32_t key = t->ds_data ? t->ds_data : t->data;
	uint8_t mx, my; depth_samples(t, &mx, &my);
	DepthEntry *slot = 0, *oldest = &depthsg[0];
	for (int i = 0; i < MAXDEPTHG; i++) {
		DepthEntry *d = &depthsg[i];
		if (d->key == key && d->w == t->stride && d->h == t->height && d->sx == sx && d->sy == sy) { d->used = ++depthg_clock; d->fmt = t->ds_format; d->type = t->ds_type; d->msx = mx; d->msy = my; if (fresh) *fresh = 0; return d; }
		if (!d->key && !slot) slot = d;
		if (d->used < oldest->used) oldest = d;
	}
	/* a shorter scene on the same surface (its address, row length and scale): the rows it covers are the top of the taller
	 * one's texture, so that texture is its depth (a depth attachment larger than the colour target is allowed: the render
	 * area is the colour target's). Given a new, empty texture, it tested against the stale guest copy: Assassin's Creed III:
	 * Liberation draws its sky's cloud layer in a 704x384 scene over the 704x576 G-buffer's depth, and the clouds came out in
	 * front of everything (2026-11-22). */
	for (int i = 0; i < MAXDEPTHG; i++) {
		DepthEntry *e = &depthsg[i];
		if (e->key == key && e->tex && e->w == t->stride && e->h > t->height && e->sx == sx && e->sy == sy && e->msx == mx && e->msy == my) {
			e->used = ++depthg_clock; e->fmt = t->ds_format; e->type = t->ds_type; if (fresh) *fresh = 0; return e;
		}
	}
	DepthEntry *d = slot ? slot : oldest;
	if (d->tex) SDL_ReleaseGPUTexture(gpu(), d->tex); if (d->pre_z) SDL_ReleaseGPUTexture(gpu(), d->pre_z); if (d->pre_s) SDL_ReleaseGPUTexture(gpu(), d->pre_s);
	if (d->stored) SDL_ReleaseGPUTexture(gpu(), d->stored);
	memset(d, 0, sizeof *d); d->key = key; d->w = t->stride; d->h = t->height; d->sx = (uint8_t)sx; d->sy = (uint8_t)sy; d->ds_stride = t->ds_stride ? t->ds_stride : t->stride; d->fmt = t->ds_format; d->type = t->ds_type; d->msx = mx; d->msy = my; d->used = ++depthg_clock; d->gen = d->zgen = ++write_clock;
	d->tex = depth_texture(d);
	if (!d->tex) {
		/* Do not turn a failed allocation into a permanent hit on a null texture. */
		memset(d, 0, sizeof *d);
		if (fresh) *fresh = 0;
		return NULL;
	}
	if (fresh) *fresh = 1;
	return d;
}
/* a whole depth/stencil texture into another of its size and format, in a copy pass of its own (gfx_gpu_begin_scene runs
 * between batches: nothing is pending) */
static int depth_copy_once(SDL_GPUTexture *from, SDL_GPUTexture *to, const DepthEntry *d) {
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
	if (!cmd) return 0;
	SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
	if (!cp) {
		const char *error = SDL_GetError();
		ring_check(!error || !strstr(error, "VK_ERROR_DEVICE_LOST"), "depth copy begin");
		ring_check(SDL_CancelGPUCommandBuffer(cmd), "depth copy cancel");
		return 0;
	}
	SDL_GPUTextureLocation a = { .texture = from }, b = { .texture = to };
	SDL_CopyGPUTextureToTexture(cp, &a, &b, TSX(d, d->w), TSY(d, d->h), 1, false);
	SDL_EndGPUCopyPass(cp);
	return SDL_SubmitGPUCommandBuffer(cmd);
}
static int depth_copy(SDL_GPUTexture *from, SDL_GPUTexture *to, const DepthEntry *d) {
	if (!from || !to) return 0;
	for (int attempt = 0; attempt < 2; ++attempt) {
		SDL_ClearError();
		if (depth_copy_once(from, to, d)) return 1;
		const char *error = SDL_GetError();
		ring_check(!error || !strstr(error, "VK_ERROR_DEVICE_LOST"), "depth copy");
	}
	return 0;
}
static SDL_GPUSampler *nearest_sampler(void) {
	static SDL_GPUSampler *smp;
	if (!smp) { SDL_GPUSamplerCreateInfo ci = {0}; ci.min_filter = ci.mag_filter = SDL_GPU_FILTER_NEAREST; ci.address_mode_u = ci.address_mode_v = ci.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE; smp = SDL_CreateGPUSampler(gpu(), &ci); }
	return smp;
}
/* the preload: a full-screen triangle whose fragment writes the decoded depth (gl_FragDepth from an
 * R32F texture), then one pass per stencil bit that REPLACEs that bit where an R8 texture has it
 * set (a fragment can't write stencil; the reference value and write mask per pass can). MSL here, SPIR-V
 * from runtime/gfx/shaders/ for Vulkan (builtin_shader). */
static const char *preload_msl =
	"#include <metal_stdlib>\nusing namespace metal;\n"
	"struct VOut { float4 position [[position]]; };\n"
	"vertex VOut main0(uint vid [[vertex_id]]) { float2 p[3] = { float2(-1,1), float2(3,1), float2(-1,-3) }; VOut o; o.position = float4(p[vid], 0, 1); return o; }\n"
	"struct DOut { float d [[depth(any)]]; };\n"
	"fragment DOut main0_depth(VOut in [[stage_in]], texture2d<float> z [[texture(0)]], sampler s [[sampler(0)]]) { DOut o; o.d = z.read(uint2(in.position.xy)).r; return o; }\n"
	"fragment void main0_stencil(VOut in [[stage_in]], texture2d<float> st [[texture(0)]], sampler s [[sampler(0)]], constant uint &bit [[buffer(0)]]) { if ((uint(st.read(uint2(in.position.xy)).r * 255.0f + 0.5f) & bit) == 0u) discard_fragment(); }\n";   /* (the stencil bytes as R8_UNORM: SDL_GPU samples no integer format; x 255 back to the exact byte) */
/* a built-in shader (the preload, the target views): its MSL where the device takes Metal, else its SPIR-V
 * twin from runtime/gfx/shaders/ (vk_shaders.h: the same arithmetic in GLSL, compiled by vk/build.sh) -- Vulkan on
 * Linux, Windows and Android. A change to one side is made to the other. */
static SDL_GPUShader *builtin_shader(const char *msl, const char *msl_entry, const uint32_t *spv, size_t spv_bytes, SDL_GPUShaderStage stage, Uint32 samplers, Uint32 ubufs) {
	SDL_GPUShaderCreateInfo ci = {0};
	if (SDL_GetGPUShaderFormats(gpu()) & SDL_GPU_SHADERFORMAT_MSL) { ci.code = (const Uint8 *)msl; ci.code_size = strlen(msl) + 1; ci.format = SDL_GPU_SHADERFORMAT_MSL; ci.entrypoint = msl_entry; }
	else { ci.code = (const Uint8 *)spv; ci.code_size = spv_bytes; ci.format = SDL_GPU_SHADERFORMAT_SPIRV; ci.entrypoint = "main"; }
	ci.stage = stage; ci.num_samplers = samplers; ci.num_uniform_buffers = ubufs;
	return SDL_CreateGPUShader(gpu(), &ci);
}
static SDL_GPUShader *preload_shader(const char *entry, int fragment, int uniforms) {
	int depth = !strcmp(entry, "main0_depth");
	SDL_GPUShader *sh = builtin_shader(preload_msl, entry, !fragment ? vk_fullscreen_vert : depth ? vk_preload_depth_frag : vk_preload_stencil_frag,
		!fragment ? sizeof vk_fullscreen_vert : depth ? sizeof vk_preload_depth_frag : sizeof vk_preload_stencil_frag,
		fragment ? SDL_GPU_SHADERSTAGE_FRAGMENT : SDL_GPU_SHADERSTAGE_VERTEX, fragment ? 1 : 0, (Uint32)uniforms);
	if (!sh) fprintf(stderr, "    gpu: preload shader %s: %s\n", entry, SDL_GetError());
	return sh;
}
/* the fragment shader of a colour-masked draw (get_pipeline's null_fs): no inputs, no outputs, no
 * work. MSL where the device takes it (compiled once, as preload_msl is), else the translator's empty
 * SPIR-V module (usse_spirv_null_fragment). 0 when neither could be made: the real program is used. */
static SDL_GPUShader *null_fragment_shader(void) {
	static SDL_GPUShader *sh; static int tried;
	if (tried) return sh;
	tried = 1;
	SDL_GPUShaderCreateInfo ci = {0}; ci.stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
	SpirvModule m; memset(&m, 0, sizeof m);
	if (SDL_GetGPUShaderFormats(gpu()) & SDL_GPU_SHADERFORMAT_MSL) {
		static const char *null_msl = "#include <metal_stdlib>\nusing namespace metal;\nfragment void main0() {}\n";
		ci.code = (const Uint8 *)null_msl; ci.code_size = strlen(null_msl) + 1; ci.format = SDL_GPU_SHADERFORMAT_MSL; ci.entrypoint = "main0";
	} else {
		m = usse_spirv_null_fragment();
		if (!m.ok) return 0;
		ci.code = (const Uint8 *)m.words; ci.code_size = 4 * (size_t)m.nwords; ci.format = SDL_GPU_SHADERFORMAT_SPIRV; ci.entrypoint = "main";
	}
	sh = SDL_CreateGPUShader(gpu(), &ci);
	if (!sh) fprintf(stderr, "    gpu: null fragment shader: %s (colour-masked draws run their real program)\n", SDL_GetError());
	usse_spirv_free(&m);
	return sh;
}
static SDL_GPUGraphicsPipeline *preload_pipeline(int bit) {   /* -1: the depth pass; 0..7: the stencil-bit pass */
	static SDL_GPUGraphicsPipeline *pipes[9]; static SDL_GPUShader *vs, *fs_d, *fs_s;
	if (pipes[bit + 1]) return pipes[bit + 1];
	if (!vs) vs = preload_shader("main0", 0, 0);
	if (bit < 0 && !fs_d) fs_d = preload_shader("main0_depth", 1, 0);
	if (bit >= 0 && !fs_s) fs_s = preload_shader("main0_stencil", 1, 1);
	if (!vs || !(bit < 0 ? fs_d : fs_s)) return 0;
	SDL_GPUGraphicsPipelineCreateInfo ci = {0};
	ci.vertex_shader = vs; ci.fragment_shader = bit < 0 ? fs_d : fs_s;
	ci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
	ci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL; ci.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
	ci.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE; ci.rasterizer_state.enable_depth_clip = false;
	ci.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
	SDL_GPUDepthStencilState dss = {0};
	if (bit < 0) { dss.enable_depth_test = true; dss.enable_depth_write = true; dss.compare_op = SDL_GPU_COMPAREOP_ALWAYS; }
	else {
		dss.enable_stencil_test = true;
		SDL_GPUStencilOpState sos = { SDL_GPU_STENCILOP_KEEP, SDL_GPU_STENCILOP_REPLACE, SDL_GPU_STENCILOP_KEEP, SDL_GPU_COMPAREOP_ALWAYS };
		dss.front_stencil_state = dss.back_stencil_state = sos; dss.compare_mask = 0xff; dss.write_mask = (Uint8)(1u << bit);
	}
	ci.depth_stencil_state = dss;
	ci.target_info.num_color_targets = 0; ci.target_info.has_depth_stencil_target = true; ci.target_info.depth_stencil_format = depth_format();
	pipes[bit + 1] = SDL_CreateGPUGraphicsPipeline(gpu(), &ci);
	if (!pipes[bit + 1]) fprintf(stderr, "    gpu: preload pipeline %d: %s\n", bit, SDL_GetError());
	return pipes[bit + 1];
}
static uint32_t n_preload_same;   /* depth preloads of unchanged bytes (RECOMP_GPU_STATS) */
static int ds_hash_on(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_GPU_DEPTH_REDECODE") == 0; return v; }   /* RECOMP_GPU_DEPTH_REDECODE=1: decode every preload (an A/B check) */
/* the guest bytes a preload decodes (gfx_decode_depth_stencil: de->w x de->h samples in the surface's layout -- tiled: whole
 * 32x32 tiles; the stencil plane too when it is separate), hashed with the layout that reads them */
static uint64_t depth_guest_hash(const DepthEntry *de, const GfxTarget *t) {
	const uint32_t fmt = t->ds_format, stride = t->ds_stride ? t->ds_stride : de->w;
	const uint64_t samples = t->ds_type == 1 ? (uint64_t)((de->h + 31) / 32) * (stride / 32 ? stride / 32 : 1) * 1024 : (uint64_t)(de->h - 1) * stride + de->w;
	const uint32_t bpp = fmt == 0x02444000u ? 2 : 4;
	uint64_t h = hash_bytes(G(t->ds_data), (size_t)(samples * bpp)) ^ ((uint64_t)fmt << 32 | (uint64_t)t->ds_type << 31 | stride);
	if (fmt != 0x01266000u && (fmt & 0x00022000u) && t->ds_stencil_data) h = h * 0x100000001b3ull ^ hash_bytes(G(t->ds_stencil_data), (size_t)samples);
	return h ? h : 1;
}
/* The decoded guest image is authoritative, including its padded columns.
 * A clear is equivalent to the fullscreen depth draw and no stencil draws
 * only when every byte of the R32F and R8 inputs is positive zero. */
static int preload_zero_image(const float *z, uint32_t n) {
    uint32_t any = 0;
    for (uint32_t j = 0; j < n; ++j) {
        uint32_t bits;
        memcpy(&bits, z + j, sizeof bits);
        any |= bits;
    }
    return any == 0;
}
static int preload_zero_surface(DepthEntry *de, const float *z, uint32_t n, int stbits, uint32_t W, uint32_t H) {
#if !defined(_WIN32) || defined(CASCADE_BASE)
    return 0;
#endif
    if (stbits || !z || !de->tex || de->w != 1024 || de->h != 408 ||
        n != 1024u * 408u || de->sx != de->sy ||
        !((W == 5120 && H == 2040) || (W == 3413 && H == 1360) ||
          (W == 3012 && H == 1200) || (W == 2560 && H == 1020))) return 0;
    const char *opt = getenv("RECOMP_CODBOD_Z_CLEAR");
    if ((opt && strcmp(opt, "1")) || !compact_game_streams()) return 0;
    const char *driver = SDL_GetGPUDeviceDriver(gpu());
    if (!driver || strcmp(driver, "vulkan") || !preload_zero_image(z, n)) return 0;
    SDL_ClearError();
    SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
    if (!cmd) {
        const char *error = SDL_GetError();
        ring_check(!error || !strstr(error, "VK_ERROR_DEVICE_LOST"), "zero depth acquire");
        return 0;
    }
    SDL_GPUDepthStencilTargetInfo clear = {
        .texture = de->tex, .clear_depth = 0.0f, .clear_stencil = 0,
        .load_op = SDL_GPU_LOADOP_CLEAR, .store_op = SDL_GPU_STOREOP_STORE,
        .stencil_load_op = SDL_GPU_LOADOP_CLEAR, .stencil_store_op = SDL_GPU_STOREOP_STORE
    };
    SDL_GPURenderPass *pass = SDL_BeginGPURenderPass(cmd, 0, 0, &clear);
    if (!pass) {
        const char *error = SDL_GetError();
        ring_check(!error || !strstr(error, "VK_ERROR_DEVICE_LOST"), "zero depth pass");
        ring_check(SDL_CancelGPUCommandBuffer(cmd), "zero depth cancel");
        return 0;
    }
    SDL_EndGPURenderPass(pass);
    SDL_ClearError();
    ring_check(SDL_SubmitGPUCommandBuffer(cmd), "zero depth submit");
    /* The resident staging textures still describe the previous upload. */
    de->pre_hash = 0;
    if (getenv("RECOMP_CODBOD_Z_CLEAR_TRACE"))
        fprintf(stderr,"P66Z %u %u %u\n",W,H,5u*W*H);
    return 1;
}
/* Scale guest samples into upload memory, keeping at most one expanded
 * row in ordinary RAM. Never read a mapped (possibly write-combined) row.
 * The inverse map is exactly the same for integer and fractional grids. */
static void depth_pack_upload(const DepthEntry *de, uint32_t W, uint32_t H,
                              const float *z, const uint8_t *st,
                              uint8_t *out_z, uint8_t *out_s) {
	if (!TSCALED(de)) {
		memcpy(out_z, z, sizeof(*z) * W * H);
		if (out_s) memcpy(out_s, st, (size_t)W * H);
		return;
	}
	const size_t pitch = (size_t)W * sizeof(*z);
	uint32_t *col = malloc((size_t)W * (sizeof(*col) + sizeof(*z) + !!out_s));
	uint8_t *rz = col ? (uint8_t *)(col + W) : NULL;
	uint8_t *rs = rz && out_s ? rz + pitch : NULL;
	if (col) {
		for (uint32_t x = 0; x < W; ++x)
			col[x] = SDL_min(de->w - 1, cod_guest(de->sx, x, COD_X));
	}
	uint32_t prev = UINT32_MAX;
	for (uint32_t y = 0; y < H; ++y) {
		const uint32_t iy = SDL_min(de->h - 1, cod_guest(de->sy, y, COD_Y));
		uint8_t *dz = out_z + pitch * y;
		uint8_t *ds = out_s ? out_s + (size_t)W * y : NULL;
		if (col && iy == prev) {
			memcpy(dz, rz, pitch);
			if (ds) memcpy(ds, rs, W);
			continue;
		}
		const size_t start = (size_t)iy * de->w;
		uint8_t *write_z = col ? rz : dz;
		uint8_t *write_s = col ? rs : ds;
		for (uint32_t x = 0; x < W; ++x) {
			const uint32_t ix = col ? col[x] : SDL_min(de->w - 1, cod_guest(de->sx, x, COD_X));
			memcpy(write_z + sizeof(*z) * x, z + start + ix, sizeof(*z));
			if (write_s) write_s[x] = st[start + ix];
		}
		if (col) {
			memcpy(dz, rz, pitch);
			if (ds) memcpy(ds, rs, W);
		}
		prev = iy;
	}
	free(col);
}
static int depth_try_guest(DepthEntry *de, const GfxTarget *t) {
	if (!de->tex || !de->w || !de->h || !de->sx || !de->sy ||
	    (uint64_t)de->w * de->h > UINT32_MAX / 4u) return 0;
	uint32_t n = de->w * de->h;
	uint32_t W = TSX(de, de->w), H = TSY(de, de->h);
	if (!W || !H || (uint64_t)W * H > UINT32_MAX / 4u) return 0;
	SDL_GPUCommandBuffer *cmd = NULL;
	SDL_GPUTransferBuffer *xz = NULL, *xs = NULL;
	SDL_GPUGraphicsPipeline *depth = NULL, *mask[8] = {0};
	SDL_GPUSampler *sampler = NULL;
	int success = 0;
	/* the same bytes as the last preload: pre_z/pre_s still hold them decoded, so only the passes below run again. Assassin's Creed
	 * III: Liberation copies one template into its depth surface every frame: decoding and uploading it (the upload 5 bytes a
	 * texel at the render scale: 25 MB a frame at 3x) cost it a tenth of its frame rate (2026-11-22) */
	const uint64_t gh = ds_hash_on() ? depth_guest_hash(de, t) : 0;
	const int same = gh && gh == de->pre_hash && de->pre_z && (!de->pre_bits || de->pre_s);
	float *z = 0; uint8_t *st = 0; int stbits = de->pre_bits;
	if (!same) {
		z = malloc(sizeof(float) * n); st = malloc(n);
		if (!z || !st) goto cleanup;
		gfx_decode_depth_stencil(t, de->w, de->h, z, st);
		stbits = 0; for (uint32_t i = 0; i < n; i++) stbits |= st[i];
	}
	if (trace_sync()) fprintf(stderr, "gpu trace: depth preload %#x %ux%u (stencil bits %#x)%s\n", t->ds_data, de->w, de->h, stbits, same ? " (unchanged: decoded already)" : "");
	if (same) n_preload_same++;
	else {
		if (preload_zero_surface(de, z, n, stbits, W, H)) {
			free(z); free(st);
			return 1;
		}
		/* Treat the two planes independently. The depth pass always clears
		 * stencil, so a zero stencil needs no staging or stencil pipeline. */
		SDL_GPUTextureCreateInfo info = { .type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R32_FLOAT,
			.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER, .width = W, .height = H, .layer_count_or_depth = 1,
			.num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
		if (!de->pre_z) de->pre_z = SDL_CreateGPUTexture(gpu(), &info);
		if (!de->pre_z) goto cleanup;
		if (stbits && !de->pre_s) {
			info.format = SDL_GPU_TEXTUREFORMAT_R8_UNORM;
			de->pre_s = SDL_CreateGPUTexture(gpu(), &info);
			if (!de->pre_s) goto cleanup;
		}
	}
	depth = preload_pipeline(-1);
	sampler = nearest_sampler();
	if (!depth || !sampler) goto cleanup;
	for (int b = 0; b < 8; ++b) {
		if (!(stbits & (1 << b))) continue;
		mask[b] = preload_pipeline(b);
		if (!mask[b]) goto cleanup;
	}
	if (!same) {
		n = W * H;
		SDL_GPUTransferBufferCreateInfo info = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = 4u * n };
		xz = SDL_CreateGPUTransferBuffer(gpu(), &info);
		if (!xz) goto cleanup;
		if (stbits) {
			info.size = n;
			xs = SDL_CreateGPUTransferBuffer(gpu(), &info);
			if (!xs) goto cleanup;
		}
		uint8_t *mz = SDL_MapGPUTransferBuffer(gpu(), xz, false);
		if (!mz) goto cleanup;
		uint8_t *ms = xs ? SDL_MapGPUTransferBuffer(gpu(), xs, false) : NULL;
		if (xs && !ms) {
			SDL_UnmapGPUTransferBuffer(gpu(), xz);
			goto cleanup;
		}
		depth_pack_upload(de, W, H, z, st, mz, ms);
		if (xs) SDL_UnmapGPUTransferBuffer(gpu(), xs);
		SDL_UnmapGPUTransferBuffer(gpu(), xz);
		free(z); z = NULL;
		free(st); st = NULL;
	}
	cmd = SDL_AcquireGPUCommandBuffer(gpu());
	if (!cmd) goto cleanup;
	if (!same) {
		SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
		if (!cp) goto cleanup;
		SDL_GPUTextureTransferInfo src = { .transfer_buffer = xz, .pixels_per_row = W, .rows_per_layer = H };
		SDL_GPUTextureRegion dst = { .texture = de->pre_z, .w = W, .h = H, .d = 1 };
		SDL_UploadToGPUTexture(cp, &src, &dst, false);
		if (xs) {
			src.transfer_buffer = xs;
			dst.texture = de->pre_s;
			SDL_UploadToGPUTexture(cp, &src, &dst, false);
		}
		SDL_EndGPUCopyPass(cp);
	}
	SDL_GPUViewport vp = { 0, 0, (float)W, (float)H, 0, 1 }; SDL_Rect sc = { 0, 0, (int)W, (int)H };
	/* pass 1: depth from the texture (the pass clears depth and stencil first: every pixel is rewritten) */
	SDL_GPUDepthStencilTargetInfo dti = { .texture = de->tex, .clear_depth = t->ds_background_depth, .load_op = SDL_GPU_LOADOP_CLEAR, .store_op = SDL_GPU_STOREOP_STORE,
		.stencil_load_op = SDL_GPU_LOADOP_CLEAR, .stencil_store_op = SDL_GPU_STOREOP_STORE, .clear_stencil = 0 };
	SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(cmd, 0, 0, &dti);
	if (!rp) goto cleanup;
	SDL_BindGPUGraphicsPipeline(rp, depth); SDL_SetGPUViewport(rp, &vp); SDL_SetGPUScissor(rp, &sc);
	SDL_GPUTextureSamplerBinding tb = { de->pre_z, sampler }; SDL_BindGPUFragmentSamplers(rp, 0, &tb, 1);
	SDL_DrawGPUPrimitives(rp, 3, 1, 0, 0); SDL_EndGPURenderPass(rp);
	/* passes 2..: each stencil bit any pixel has */
	for (int b = 0; b < 8; b++) {
		if (!mask[b]) continue;
		SDL_GPUDepthStencilTargetInfo sti = { .texture = de->tex, .load_op = SDL_GPU_LOADOP_LOAD, .store_op = SDL_GPU_STOREOP_STORE, .stencil_load_op = SDL_GPU_LOADOP_LOAD, .stencil_store_op = SDL_GPU_STOREOP_STORE };
		rp = SDL_BeginGPURenderPass(cmd, 0, 0, &sti);
		if (!rp) goto cleanup;
		SDL_BindGPUGraphicsPipeline(rp, mask[b]); SDL_SetGPUViewport(rp, &vp); SDL_SetGPUScissor(rp, &sc);
		SDL_SetGPUStencilReference(rp, (Uint8)(1u << b));
		SDL_GPUTextureSamplerBinding sb = { de->pre_s, sampler }; SDL_BindGPUFragmentSamplers(rp, 0, &sb, 1);
		uint32_t bit = 1u << b; SDL_PushGPUFragmentUniformData(cmd, 0, &bit, sizeof bit);
		SDL_DrawGPUPrimitives(rp, 3, 1, 0, 0); SDL_EndGPURenderPass(rp);
	}
	success = SDL_SubmitGPUCommandBuffer(cmd);
	cmd = NULL; /* Submission consumes the command buffer, including on failure. */
	if (success) {
		de->pre_bits = stbits;
		de->pre_hash = gh;
	}
cleanup:
	if (!success) {
		de->pre_hash = 0;
		const char *error = SDL_GetError();
		ring_check(!error || !strstr(error, "VK_ERROR_DEVICE_LOST"), "depth upload");
	}
	if (cmd) ring_check(SDL_CancelGPUCommandBuffer(cmd), "depth upload cancel");
	if (xz) SDL_ReleaseGPUTransferBuffer(gpu(), xz);
	if (xs) SDL_ReleaseGPUTransferBuffer(gpu(), xs);
	free(z); free(st);
	return success;
}
/* Only staging planes are regenerable from the guest. Keep the live
 * depth, the last FORCE_STORE image, ownership and generation intact. */
static void depth_release_preloads(const DepthEntry *keep) {
	for (int i = 0; i < MAXDEPTHG; ++i) {
		DepthEntry *other = &depthsg[i];
		if (other == keep) continue;
		if (other->pre_z) SDL_ReleaseGPUTexture(gpu(), other->pre_z);
		if (other->pre_s) SDL_ReleaseGPUTexture(gpu(), other->pre_s);
		other->pre_z = other->pre_s = NULL;
		other->pre_hash = 0;
		other->pre_bits = 0;
	}
}
static int depth_preload_from_guest(DepthEntry *de, const GfxTarget *t) {
	/* No whole-device wait. A failed transfer releases its scratch and
	 * leaves no published hash. Retry before using a software scene. */
	for (int attempt = 0; attempt < 2; ++attempt) {
		SDL_ClearError();
		if (depth_try_guest(de, t)) return 1;
		if (!attempt) depth_release_preloads(de);
	}
	return 0;
}
static DepthEntry *scene_depth_entry;
static int scene_ds_memory;   /* the scene's depth surface is guest memory's (not gpu_newer) and the scene doesn't store it: memory still holds it after */
static uint32_t n_depth_keeps;   /* depth copies for scenes without FORCE_STORE (RECOMP_GPU_STATS) */
/* A private attachment cannot satisfy a force-load. Resolve the real
 * attachment before snapshots or ownership changes. Fail to the same CPU
 * path as a missing colour target if the device cannot create it. */
static int require_loaded_depth(const GfxTarget *t, TargetEntry *e, DepthEntry **loaded, int *fresh) {
	*loaded = NULL;
	*fresh = 0;
	if (!t->ds_force_load || !shared_depth_layout(t, e->sx, e->sy)) return 1;
	*loaded = depth_entry_for(t, e->sx, e->sy, fresh);
	return *loaded && (*loaded)->tex;
}

static void apply_render_scale(int n);   /* below, with present */
/* a depth-only scene (no colour surface: Unit 13's cascaded shadow atlas, ~150 draws into a 1024x1024
 * D16 surface every frame) renders here like any other, into its depth texture, with this scratch
 * colour attachment for the render pass and pipelines. It is no guest surface (addr 0): never
 * uploaded, downloaded or viewed; outside targets[], so no lookup by address finds it. Handed to
 * the software path, the scene ran every shadow caster's vertex program on the CPU interpreter
 * (~70% of the render thread in level) and, once those scenes rasterised, its triangles too
 * (9 fps); the pass that samples the atlas reads the depth texture through a view (target_view). */
static TargetEntry scratch_entry;
static TargetEntry *scratch_target(const GfxTarget *t) {
	TargetEntry *e = &scratch_entry;
	uint8_t sx, sy; target_scale(t->width, t->height, &sx, &sy);
	int codbod_atlas = 0;
	if ((sx > 1 || sy > 1 || codbod_shadow_atlas_scale() > 1) && t->ds_format == 0x02444000u &&
	    t->width == 1024 && t->height == 1024 && t->stride == 1024 &&
	    t->ds_stride == 1024 && !t->ds_type && !t->ds_force_load && t->ds_force_store &&
	    t->rt_width == 512 && t->rt_height == 512 && t->ms_x == 2 && t->ms_y == 2 && !t->scale_mode) {
		const char *title = getenv("RECOMP_TITLE");
		/* CoD relocates the atlas with its render heap. Scale the physical
		 * viewport, clear, and depth view together so guest tile UVs still agree. */
		if (title && !strcmp(title, "PCSB00232")) {
			codbod_atlas = 1;
			sx = sy = (uint8_t)codbod_shadow_atlas_scale();
		}
	}
	if (!e->color || e->width != t->stride || e->height != t->height || e->sx != sx || e->sy != sy) {
		if (e->color) SDL_ReleaseGPUTexture(gpu(), e->color);
		memset(e, 0, sizeof *e); e->width = t->stride; e->height = t->height; e->kind = TK_U8; e->sx = sx; e->sy = sy;
		SDL_GPUTextureCreateInfo tci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = kind_format(e->kind), .usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
			.width = TSX(e, e->width), .height = TSY(e, e->height), .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
		e->color = SDL_CreateGPUTexture(gpu(), &tci);
		if (!e->color) { fprintf(stderr, "    gpu: depth-only scene %ux%u: %s\n", e->width, e->height, SDL_GetError()); return 0; }
	}
	static uint32_t last_atlas;
	if (codbod_atlas && t->ds_data != last_atlas) {
		last_atlas = t->ds_data;
		fprintf(stderr, "CoD D16 shadow atlas %#x: %ux%u\n", t->ds_data, TSX(e, e->width), TSY(e, e->height));
	}
	e->used = ++target_clock; e->depth = 0;
	return e;
}
/* Render targets that share memory under another shape or format: on the console it is one surface,
 * so a scene starting on one sees what the other drew last. Here each is a GPU texture of its own,
 * and a target this cache met for the first time started from guest memory, which the GPU had never
 * written back. Uncharted with gamma on: its tonemap pass writes the final 720x408 image as an sRGB
 * surface (format 0x1000) and its bullet-tracer / climb-highlight pass draws over the same memory as
 * a linear one (format 0) -- two textures, and the second still held an old frame (seen in testing: the
 * opening cutscene flashed up under every tracer and ledge highlight, 2026-10-09).
 *
 * At a scene's start, each overlapping target whose GPU content is newer than this one's hands it
 * over, in write order:
 *  - the same surface with compatible guest bytes and GPU texels: a GPU texture-to-texture
 *    copy (sRGB and linear RGBA8 store the same bytes). No CPU round trip, render scale kept.
 *  - a different pixel size (Uncharted's 64-bit F32F32 G-buffer and its 32-bit final image share
 *    memory; each scene begins with a full-screen opaque pass): nothing. The other's bits read as this
 *    format are meaningless, and the round trip they cost -- the CPU waiting for the GPU to finish the
 *    frame so far, twice a frame, plus per-pixel float conversion both ways -- took Uncharted from a
 *    locked 60 to ~40 fps (2026-10-09, the first version of this did it for every pair).
 *  - anything else with the same pixel size (another stride or layout over the same bytes): down to
 *    guest memory and this one reloads from there, as before.
 * RECOMP_GPU_NO_ALIAS_SYNC=1: none of it; RECOMP_GPU_ALIAS_LOG=1: each hand-over logged. */
static uint32_t target_bytes(const TargetEntry *e) { GfxTarget t = target_entry_as_gfx(e); return (uint32_t)gfx_target_bpp(&t) * e->width * e->height; }
static int target_bpp_entry(const TargetEntry *e) { GfxTarget t = target_entry_as_gfx(e); return gfx_target_bpp(&t); }
static int target_alias_copy_compatible(const TargetEntry *o, const TargetEntry *e) {
	if (o->addr != e->addr || o->width != e->width || o->height != e->height || o->type != e->type ||
	    o->sx != e->sx || o->sy != e->sy || !e->color) return 0;
	if (o->format == e->format && o->kind == e->kind) return 1;
	/* The linear and sRGB variants of an RGBA8 surface store the same guest bytes. A swizzled or
	 * otherwise distinct format needs guest encoding and decoding, even with the same texel size. */
	return o->type == 0 && (o->kind == TK_U8 || o->kind == TK_U8S) && (e->kind == TK_U8 || e->kind == TK_U8S) &&
	       !(o->format & ~0x3000u) && !(e->format & ~0x3000u);
}
static int target_alias_gpu_copy(TargetEntry *o, TargetEntry *e) {
	batch_flush("alias copy");
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
	if (!cmd) return 0;
	SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
	if (!cp) { SDL_CancelGPUCommandBuffer(cmd); return 0; }
	SDL_GPUTextureLocation src = { .texture = o->color }, dst = { .texture = e->color };
	SDL_CopyGPUTextureToTexture(cp, &src, &dst, TSX(e, e->width), TSY(e, e->height), 1, false);
	SDL_EndGPUCopyPass(cp);
	return SDL_SubmitGPUCommandBuffer(cmd);
}
static void target_alias_sync(TargetEntry *e) {
	static int off = -1, log = -1; if (off < 0) { off = getenv("RECOMP_GPU_NO_ALIAS_SYNC") != 0; log = getenv("RECOMP_GPU_ALIAS_LOG") != 0; }
	if (off || !e || !e->addr) return;
	uint32_t lo = e->addr, hi = e->addr + target_bytes(e);
	int bpp = target_bpp_entry(e);
	TargetEntry *list[MAXTARGET]; int n = 0;
	for (int i = 0; i < ntargets; i++) {
		TargetEntry *o = &targets[i];
		if (o == e || !o->addr || !o->color || !o->gpu_dirty) continue;
		uint32_t olo = o->addr, ohi = o->addr + target_bytes(o);
		if (!(olo < hi && ohi > lo && (e->cpu_dirty || o->gen > e->gen))) continue;
		if (target_bpp_entry(o) != bpp) {
			if (log) fprintf(stderr, "    alias skip: scene %#x fmt %#x %ux%u, %#x fmt %#x %ux%u has another pixel size\n", e->addr, e->format, e->width, e->height, o->addr, o->format, o->width, o->height);
			continue;
		}
		list[n++] = o;
	}
	if (!n) return;
	for (int a = 1; a < n; a++) for (int b = a; b > 0 && list[b - 1]->gen > list[b]->gen; b--) { TargetEntry *x = list[b]; list[b] = list[b - 1]; list[b - 1] = x; }
	int via_guest = 0;
	for (int k = 0; k < n; k++) {
		TargetEntry *o = list[k];
		int copied = target_alias_copy_compatible(o, e) && target_alias_gpu_copy(o, e);
        /* Graded colour and the reconstructed image share a guest address.
         * Preserve the handoff entirely on GPU, only for this identical layout. */
        if (!copied && o->fsr_derived && o->addr == e->addr && o->format == e->format &&
            o->kind == e->kind && o->type == e->type && o->width == e->width && o->height == e->height && e->color) {
            batch_flush("fsr alias");
            SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
            if (cmd) {
                SDL_GPUBlitInfo bl = {
                    .source = { .texture=o->color, .w=TSX(o,o->width), .h=TSY(o,o->height) },
                    .destination = { .texture=e->color, .w=TSX(e,e->width), .h=TSY(e,e->height) },
                    .load_op=SDL_GPU_LOADOP_DONT_CARE, .filter=SDL_GPU_FILTER_NEAREST };
                target_scale_blit(cmd,bl,e->width,e->height,o->sx,e->sx);
                copied = SDL_SubmitGPUCommandBuffer(cmd);
            }
        }
		if (log) fprintf(stderr, "    alias %s: scene %#x fmt %#x %ux%u <- %#x fmt %#x %ux%u (frame %llu)\n", copied ? "copy" : "sync", e->addr, e->format, e->width, e->height,
		                 o->addr, o->format, o->width, o->height, (unsigned long long)gpu_frame_no);
		if (copied) {
			e->cpu_dirty = 0; e->gpu_dirty = 1; e->gen = ++write_clock; via_guest = 0; box_all(e);
			e->reconstructed_gen = o->reconstructed_gen == o->gen && o->gen ? e->gen : 0;
			e->reconstructed_frame = o->reconstructed_frame;
		} else {
			sync_why = "(another target over the same memory begins a scene)";
			target_download_to_guest(o);
			via_guest = 1;
		}
	}
	if (via_guest) e->cpu_dirty = 1;   /* the last hand-over went through guest memory: reload from there before the first draw */
	e->alias_in = 1;
}
/* A draw that samples the part of its own scene's target it is drawing reads, on the Vita, that target as the scene
 * began: the hardware renders a scene tile by tile after the game has submitted all of it, and a tile reaches memory
 * only when the tile is done -- the pixels under a draw are, as a texture, whatever memory held before the scene. Read
 * as rendered so far (a view of the GPU texture, or a download of it), they were the scene's earlier draws.
 * Killzone's reprojection strip (the bottom 384x64 of its 384x192 target: draw 1 fills the target with a uniform
 * colour, draw 2 copies the previous frame's strip back in, draw 3 blends the new low-res scene into it and positions
 * its mesh by sampling it) copied draw 1's fill instead of last frame's strip every frame -- a flat marker colour
 * (0, 0, 0.5, 0.25) everywhere the new scene didn't land, the dark blue that its guns, metal and glass reflect (they
 * sample the strip's downscaled chain), flickering as the two halves of each frame alternated (2026-10-17).
 * Such a read takes the guest-memory path without the scene's own target downloaded: at the start of each scene on a
 * target seen read that way (TargetEntry.self_read), the target goes to guest memory once, and memory holds the scene's
 * starting pixels for all its draws. Reads of other parts of the target keep the target as rendered so far, as the
 * tile order makes them on the console for regions finished earlier (Killzone's bloom atlas reads its earlier levels
 * in the same scene). "The part it is drawing": the texture's rectangle covers at least half of the draw's clip rect. */
static int scene_snap;                               /* the current scene's starting pixels: 1 in guest memory, 2 in its GPU snapshot (target_snapshot) */
/* INSTR-38: the viewports this scene's draws have written so far (target pixels). A self-read whose region
 * intersects one of them must see what that draw wrote (the console's reads run in primitive order; the
 * blur pyramid's blurs read the bright pass's tile the same scene wrote -- serving the scene-start snapshot
 * froze the chain at its previous frame, and the atlas's combine-read region stayed all-zero). Full-target
 * viewports are not recorded: a whole-target draw cannot order tile-level reads (Killzone's strip scene
 * fills the target first, then copies the previous frame's strip -- that copy must keep reading the start). */
static struct { int x0, y0, x1, y1; } scene_wrote[16];
static int scene_wrote_n;
static int scene_written_intersects(const GfxTexture *tex, const TargetEntry *best) {
	GfxTarget g = target_entry_as_gfx(best);
	uint32_t bpp = (uint32_t)gfx_target_bpp(&g), pitch = bpp * best->width;
	if (!bpp || !pitch || tex->data < best->addr) return 0;
	uint32_t off = tex->data - best->addr;
	int ty0 = (int)(off / pitch), tx0 = (int)((off % pitch) / bpp), tx1 = tx0 + (int)tex->width, ty1 = ty0 + (int)tex->height;
	for (int i = 0; i < scene_wrote_n; i++) {
		const int ix0 = tx0 > scene_wrote[i].x0 ? tx0 : scene_wrote[i].x0, iy0 = ty0 > scene_wrote[i].y0 ? ty0 : scene_wrote[i].y0;
		const int ix1 = tx1 < scene_wrote[i].x1 ? tx1 : scene_wrote[i].x1, iy1 = ty1 < scene_wrote[i].y1 ? ty1 : scene_wrote[i].y1;
		if (ix1 > ix0 && iy1 > iy0) return 1;
	}
	return 0;
}
static int cur_wx0, cur_wy0, cur_wx1, cur_wy1;       /* the draw being recorded: its clip rect, target pixels */
/* The starting pixels on the GPU instead (RECOMP_GPU_SNAP=0|1; on by default, as RECOMP_GPU_TRANSFER): a copy of the target taken as
 * the scene begins, which those reads sample (target_view: a view or mip_view of the snapshot). The download made Killzone's
 * strip scene a fence wait on the GPU every frame, 4.3 ms on the RTX laptop. Anything that can only read the starting pixels
 * from guest memory gets the snapshot downloaded there once (snap_to_guest). */
static void target_sync_for_gpu(TargetEntry *e);   /* (below) */
static void target_scene_sync(TargetEntry *e) {
	/* A new attachment has no deferred draws of its own. Let the previous GPU owner supply its
	 * initial bytes before an optional upload can make stale guest bytes look newer. */
	if (e->drawn_frame && lazy_upload()) target_sync_for_gpu(e);
	target_alias_sync(e);
}
static int gpu_snap_on(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_GPU_SNAP"); v = e && *e ? *e != '0' : 1; } return v; }   /* (on Metal too since 2026-11-17, with RECOMP_GPU_TRANSFER) */
static int target_snapshot(TargetEntry *e) {
	static uint64_t snaps;
	target_sync_for_gpu(e);   /* (guest memory newer after a CPU write: up first, as a scene starting on it would) */
	if (!e->snap) {
		SDL_GPUTextureCreateInfo tci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = kind_format(e->kind), .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
			.width = TSX(e, e->width), .height = TSY(e, e->height), .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
		if (!(e->snap = SDL_CreateGPUTexture(gpu(), &tci))) return 0;
	}
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
	if (!cmd) return 0;
	SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
	SDL_GPUTextureLocation from = { .texture = e->color }, to = { .texture = e->snap };
	SDL_CopyGPUTextureToTexture(cp, &from, &to, TSX(e, e->width), TSY(e, e->height), 1, false);
	SDL_EndGPUCopyPass(cp);
	SDL_SubmitGPUCommandBuffer(cmd);   /* (after the scenes that drew it, before this one's draws: both in submission order) */
	e->snap_gen = ++snaps | (1ull << 63);   /* (never a TargetEntry.gen: a view of the live target and one of a snapshot never pass for each other) */
	return 1;
}
static void snap_to_guest(TargetEntry *e) {   /* the guest-memory path needs the starting pixels there: the snapshot, downloaded (once a scene) */
	SDL_GPUTexture *c = e->color; e->color = e->snap; sync_why = "(scene start, for a read the GPU snapshot can't serve)"; target_download_to_guest(e); e->color = c;
	e->gpu_dirty = 1; box_all(e);   /* (the target itself has drawn on since) */
	scene_snap = 1;
}
static int same_region_read(const GfxTexture *tex) {
	if (!scene_entry || scene_entry == &scratch_entry || !tex || !tex->data) return 0;
	const uint32_t bpp = scene_entry->guest_bpp, pitch = bpp * scene_entry->width;
	if (!bpp || !pitch || tex->data < scene_entry->addr || tex->data >= scene_entry->guest_end) return 0;
	uint32_t off = tex->data - scene_entry->addr;
	int ty0 = (int)(off / pitch), tx0 = (int)((off % pitch) / bpp), tx1 = tx0 + tex->width, ty1 = ty0 + tex->height;
	int ix0 = tx0 > cur_wx0 ? tx0 : cur_wx0, iy0 = ty0 > cur_wy0 ? ty0 : cur_wy0, ix1 = tx1 < cur_wx1 ? tx1 : cur_wx1, iy1 = ty1 < cur_wy1 ? ty1 : cur_wy1;
	if (ix1 <= ix0 || iy1 <= iy0) return 0;
	long inter = (long)(ix1 - ix0) * (iy1 - iy0), warea = (long)(cur_wx1 - cur_wx0) * (cur_wy1 - cur_wy0);
	return warea > 0 && 2 * inter >= warea;
}
/* ---- the HUD at its native shape on a wider aspect ratio (settings "hud_layout": edges | 16:9 | stretch). The game's camera
 * hook widens the 3D view k times (window_aspect_widen), but its 2D elements are still laid out for 960 x 544 and the wider
 * frame stretched them k times. A HUD draw -- in a scene whose target has been presented (the display buffer), of the kind
 * the game's RECOMP_HUD_DRAWS names (below), under 90% of the screen wide and tall (the full-screen composite and backgrounds stay as
 * they are: Uncharted's menus draw their backdrop as two full-height half-screen quads, which as HUD made one centred group
 * that took the whole menu with it, narrowed into the middle -- on an ultrawide, 2026-10-23; where it lands: its own
 * vertex program run on the CPU, gfx_draw_clip_bounds) -- gets a viewport k times
 * narrower, placed so one point keeps its place:
 * edges, the screen edge of its third (left/right elements keep their pixel distance from that edge, middle ones from the
 * centre: the minimap stays in its corner, the crosshair and subtitles centred); 16:9, the centre for all (the HUD as a
 * centred native-width frame). Its shape is then the game's own, in native pixels. A draw falling back to the software path
 * keeps the stretch. Off at the native aspect. */
static volatile uint32_t presented_ring[4], presented_n;
static int scene_hud;               /* this scene's target has been presented: its 2D draws are the HUD */
static int hud_mode_cur = 2;        /* 0 stretch, 1 16:9, 2 edges: settings "hud_layout", read at each present */
static uint32_t n_hud_draws; static uint64_t t_hud;
static void hud_note_present(uint32_t base) {
	for (int i = 0; i < 4; i++) if (presented_ring[i] == base) goto mode;
	presented_ring[presented_n++ & 3] = base;
mode:;
	char b[16]; settings_str("hud_layout", "edges", b, sizeof b);
	hud_mode_cur = !strcmp(b, "stretch") ? 0 : !strcmp(b, "16:9") ? 1 : 2;
}
void gfx_gpu_hud_note_present(uint32_t base) { hud_note_present(base); }   /* gfxreplay: a one-frame capture presents after its scenes, so they are noted up front */
static int hud_scene(uint32_t addr) { for (int i = 0; i < 4; i++) if (addr && presented_ring[i] == addr) return 1; return 0; }
/* what drew into each displayed buffer since its last present (F5's frame history, gfx_gpu_present): draws recorded, those the
 * HUD layout took, those skipped while their pipeline built, those on the software path */
enum { DISP_DRAWS, DISP_HUD, DISP_SKIPPED, DISP_SOFT };
static struct { uint32_t base, n[4]; } disp_count[4];
/* and each scene into a displayed buffer, as it ends (F5's line: which thread drew how much into which buffer, in order --
 * Killzone's HUD flicker: at 60 fps its HUD scene went into the other frame's buffer, that buffer shown with the world
 * alone, 2026-11-01) */
typedef struct { uint32_t base; uint16_t draws; char th[14]; } SceneRec;
#define SCENE_RECS 8
static SceneRec scene_recs[SCENE_RECS]; static int scene_nrecs; static uint32_t scene_disp_draws;
static void disp_note(int what) {
	if (!scene_hud) return;
	if (what == DISP_DRAWS) scene_disp_draws++;
	const uint32_t a = scene_target.data; int k = 0;
	for (int i = 0; i < 4; i++) { if (disp_count[i].base == a) { k = i; goto hit; } if (!disp_count[i].base) k = i; }
	memset(&disp_count[k], 0, sizeof disp_count[k]); disp_count[k].base = a;
hit:
	disp_count[k].n[what]++;
}
/* RECOMP_HUD_DRAWS (a game's RUN_ENV): which draws of the presented scene are its HUD -- "2d" those whose every vertex has
 * w = 1, "scene" every draw that isn't full-screen, 3D ones too (Killzone: its minimap is a small tilted 3D map; the scene
 * holds nothing else after the composite); unset, none: a game whose 3D world draws straight into the display buffer would
 * have its world squeezed */
static int hud_draws(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_HUD_DRAWS"); v = !e ? 0 : !strcmp(e, "scene") ? 2 : !strcmp(e, "2d") ? 1 : 0; } return v; }
int gfx_gpu_hud_supported(void) { return hud_draws() != 0; }
static int hud_classify(const GfxDraw *d, float out[4]) {   /* 1: a HUD draw, its NDC extent in out */
	if (window_aspect_widen() < 1.01f || !hud_mode_cur || !hud_draws()) return 0;
	uint64_t t0 = us_now(); float b[6];
	int ok = gfx_draw_clip_bounds(d, 16, b), hud = ok && (hud_draws() == 2 || (b[4] > 0.999f && b[5] < 1.001f)) && b[1] - b[0] < 1.8f && b[3] - b[2] < 1.8f;   /* (full height: a backdrop, see above) */
	t_hud += us_now() - t0;
	static int log = -1; if (log < 0) log = getenv("RECOMP_HUD_LOG") != 0;
	if (log) fprintf(stderr, "    hud: vprog %#x %u verts %s x %.3f..%.3f y %.3f..%.3f w %.3f..%.3f\n", d->vprog, d->count, !ok ? "no bounds" : hud ? "HUD" : "not HUD", b[0], b[1], b[2], b[3], b[4], b[5]);
	if (hud) memcpy(out, b, 4 * sizeof(float));
	return hud;
}
/* ---- screen-space ambient occlusion (ssao.c) on a game's main 3D scene, named by its RUN_ENV: RECOMP_SSAO=<colour
 * format>:<vertex uniform buffer>:<float offset> -- the scene whose colour surface has that SceGxmColorFormat (gamma bits
 * aside), with a depth surface, at least 30 draws; its camera's projection matrix (column-major) at that float offset of
 * that vertex uniform buffer of its draws (a perspective one: P[2][3] = -1, P[3][3] = 0), with its viewport's z mapping, the
 * one most of the scene's draws use (ao_note_draw) -- read from the game every frame, so a field-of-view or widescreen hook
 * moves it too.
 * Killzone: 0x1000000 (its F16 HDR scene), buffer 1 (_ngp_view) at float 24: an infinite far plane, near 0.02. Applied at
 * the scene's end, before anything samples it. Off unless named, and with settings "ssao" 0. */
static struct { int parsed, on, ub, off; uint32_t fmt; } ao_spec;
static int ao_scene, ao_draws; static uint32_t n_ao;
static struct { SsaoCamera cam; int n; } ao_cand[4]; static int ao_ncand;   /* the scene's cameras by viewport z mapping, with how many draws use each */
static int ao_spec_ok(void) {
	if (!ao_spec.parsed) {
		ao_spec.parsed = 1; const char *e = getenv("RECOMP_SSAO"); unsigned f; int ub, off;
		if (e && sscanf(e, "%x:%d:%d", &f, &ub, &off) == 3 && ub >= 0 && ub < 14 && off >= 0) { ao_spec.on = 1; ao_spec.fmt = f; ao_spec.ub = ub; ao_spec.off = off; }
	}
	return ao_spec.on;
}
int gfx_gpu_ssao_supported(void) { return ao_spec_ok(); }
/* each draw with a perspective projection in the named buffer votes for its camera -- the projection and its viewport's
 * z mapping. The one most draws use is the world's: Killzone draws its first-person weapon with the same projection
 * squeezed into the front tenth of the depth range (z mapping 0.05/0.05, 6 draws, against the world's 0.5/0.5, ~170), and
 * the weapon comes first */
static void ao_note_draw(const GfxDraw *d) {
	ao_draws++;
	if (!d->vubuf[ao_spec.ub]) return;
	float P[16]; const uint32_t a = d->vubuf[ao_spec.ub] + 4u * (uint32_t)ao_spec.off;
	for (int i = 0; i < 16; i++) { uint32_t w = RD32(a + 4u * (uint32_t)i); memcpy(&P[i], &w, 4); }
	if (!(fabsf(P[11] + 1.0f) < 1e-4f) || P[15] != 0.0f || !(P[0] > 0) || !(P[5] > 0) || !isfinite(P[10]) || !isfinite(P[14]) || P[14] == 0.0f) return;
	const int vz = d->viewport_set && !d->viewport_disabled;
	const SsaoCamera c = { P[0], P[5], P[10], P[14], vz ? d->vp_zoff : 0.0f, vz && d->vp_zscale != 0.0f ? d->vp_zscale : 1.0f };
	for (int k = 0; k < ao_ncand; k++) if (ao_cand[k].cam.zoff == c.zoff && ao_cand[k].cam.zscale == c.zscale) { ao_cand[k].n++; return; }
	if (ao_ncand < 4) { ao_cand[ao_ncand].cam = c; ao_cand[ao_ncand].n = 1; ao_ncand++; }
}
static const SsaoCamera *ao_camera(void) {   /* the scene's world camera: the most-used z mapping's */
	int best = -1; for (int k = 0; k < ao_ncand; k++) if (best < 0 || ao_cand[k].n > ao_cand[best].n) best = k;
	if (best < 0) return 0;
	static int logn; if (getenv("RECOMP_SSAO_LOG") && logn++ < 10) for (int k = 0; k < ao_ncand; k++) fprintf(stderr, "    ssao camera%s: %d draws: P00 %g P11 %g P22 %g P32 %g, z %g + %g * z/w\n", k == best ? " (used)" : "", ao_cand[k].n,
		ao_cand[k].cam.p00, ao_cand[k].cam.p11, ao_cand[k].cam.p22, ao_cand[k].cam.p32, ao_cand[k].cam.zoff, ao_cand[k].cam.zscale);
	return &ao_cand[best].cam;
}
/* ---- motion vectors (RECOMP_MV=1; notes/motion-vectors.md, branch motion-vectors). The main 3D scene's opaque draws
 * that write depth are drawn a second time after each flush's own passes, into an RG16F target beside the scene's colour
 * target, depth-tested against the depth the scene left ("or equal", in the scene's own direction; no write): only the
 * visible surface writes, whatever order the draws came in and whatever an alpha test cut away. M0: the pass writes the
 * coverage marker (1, 1) (usse_spirv_motion_fragment); M1 writes the vectors. RECOMP_MV_DUMP: the motion target and
 * its colour target as the game queues a frame (mv_capture). */
/* M4: FSR 3.1 (fsr/fsr.c). Offered where the game's pack says it's verified (RECOMP_FSR_SUPPORTED, from RUN_ENV: the F10
 * menu's anti-aliasing choice, settings "fsr"); RECOMP_FSR=1 or =0 forces it either way. Decided once a frame
 * (fsr_update, at present: a menu change applies from the next frame); F4 flips it live until the setting changes. The
 * motion vectors run while it's on (or RECOMP_MV) */
int settings_int(const char *key, int def);
int gfx_gpu_fsr_supported(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_FSR_SUPPORTED"); v = e && *e && *e != '0'; } return v; }
static int fsr_profile_owned(void) {
    static int profile=-1;
    if (profile<0) {
        const char *title=getenv("RECOMP_TITLE");
        profile=title && !strcmp(title,"PCSB00232") && getenv("RECOMP_CODBOD_FSR")!=NULL;
    }
    return profile;
}
static int fsr_wanted(void) {
    /* A profile explicitly set to Off must override legacy global switches. */
    if (fsr_profile_owned()) return codbod_fsr_mode()!=0;
	static int forced = -2; if (forced == -2) { const char *e = getenv("RECOMP_FSR"); forced = e && *e ? *e != '0' : -1; }
	return forced >= 0 ? forced : gfx_gpu_fsr_supported() && settings_int("fsr", 0) != 0;
}
static uint64_t mv_qframe;   /* frames the game has queued (gfx_gpu_frame_queued): the motion pass's frame count, kept on the thread that draws */
static int fsr_live, fsr_restart, fsr_wanted_last = -1;   /* (fsr_restart: back on, its history starts over) */
static int mv_on(void);
static void fsr_update(void) {
	const int w = fsr_wanted(), mv_was = fsr_wanted_last >= 0 && mv_on();
	if (w != fsr_wanted_last) { fsr_wanted_last = w; if (w != fsr_live) { fsr_live = w; if (w) fsr_restart = 1; } }
	if (!mv_was && mv_on() && mv_qframe < gpu_frame_no) mv_qframe = gpu_frame_no;   /* (the motion vectors start: their frame count from the presented frames', so frame windows mean the same frames) */
}
static int fsr_on(void) { if (fsr_wanted_last < 0) fsr_update(); return fsr_live; }
int gfx_gpu_fsr_active(void) { return fsr_on(); }   /* (post.c: no FXAA over FSR's frame) */
void gfx_gpu_fsr_toggle(void) {
	if (fsr_profile_owned() || codbod_fsr_mode() || (!gfx_gpu_fsr_supported() && !fsr_wanted())) return;
	const int mv_was = mv_on();
	fsr_live = !fsr_on(); if (fsr_live) fsr_restart = 1;
	if (!mv_was && mv_on() && mv_qframe < gpu_frame_no) mv_qframe = gpu_frame_no;
	extern void overlay_toast(const char *msg, double seconds);
	overlay_toast(fsr_live ? "FSR 3.1 anti-aliasing on" : "FSR 3.1 anti-aliasing off", 2.0);
	fprintf(stderr, "    fsr: %s (F4)\n", fsr_live ? "on" : "off");
}
static int fg_vec_on;   /* frame generation wants the game's motion (gfx_gpu_frame_gen_vectors, from window.c's present loop) */
static int mv_on(void) { static int env = -1; if (env < 0) env = getenv("RECOMP_MV") != 0; return env || fsr_on() || __atomic_load_n(&fg_vec_on, __ATOMIC_RELAXED); }
void gfx_gpu_frame_gen_vectors(int on) { __atomic_store_n(&fg_vec_on, on, __ATOMIC_RELAXED); }
int gfx_gpu_mv_on(void) { return mv_on(); }
static int mv_scene;                                      /* the open scene gets a motion pass */
static TargetEntry *mv_best; static uint32_t mv_best_n;  /* this frame's target with the most motion draws (the dump's) */
/* M3 jitter (RECOMP_MV_JITTER=1, or =<phases>; 8 by default): each frame's main scene drawn a sub-pixel off, a Halton (2, 3)
 * point in (-0.5, 0.5) render pixels, cycling over the phases, so a temporal pass (FSR) gathers new samples every frame.
 * The viewport normally carries the offset. On Radeon Vulkan with CoD FSR the
 * vertex epilogue applies it after recording the unshifted motion coordinates.
 * Matching depth and material draws share a phase. The HUD stays unshifted. */
static int mv_jitter_phases(void) {
	static int v = -2;
	if (v == -2) { const char *e = getenv("RECOMP_MV_JITTER"); v = e ? atoi(e) : -1; if (v == 1) v = 8; if (v < -1) v = 0; }   /* (-1: not asked for, FSR's) */
	if (v >= 0) return v;
	if (!fsr_on()) return 0;   /* (with FSR: on while it is, F4) */
	if (codbod_fsr_mode() && codbod_world_grid()) {
        const unsigned out=cod_visible(codbod_output_x(),COD_X);
        return cod_fsr_phases(out,cod_visible(cod_fsr_axis(codbod_output_x(),codbod_fsr_mode()),COD_X));
    }
    const int k = fsr_upscaling() ? rscale / fsr_render_scale() : 1; return 8 * k * k;   /* (FSR's 8 * (display / render)^2) */
}
static float halton(uint32_t i, uint32_t b) { float f = 1, r = 0; while (i) { f /= (float)b; r += f * (float)(i % b); i /= b; } return r; }
static void mv_jitter(uint64_t frame, float *jx, float *jy) {   /* the frame's offset in render pixels (x right, y down) */
	const int n = mv_jitter_phases(); if (n < 2) { *jx = *jy = 0; return; }
	const uint32_t i = (uint32_t)(frame % (uint64_t)n) + 1; *jx = halton(i, 2) - 0.5f; *jy = halton(i, 3) - 0.5f;
}
static int codbod_jit_accumulation;
static int mv_jit_scene; static float mv_jx, mv_jy;   /* the open scene is jittered, by this much */
static const void *mv_main_entry, *mv_main_depth;   /* the main target: last frame's with the most motion draws (mv_best), and its depth buffer -- not every
                                                     * scene mv_is_main takes (Killzone's final composite into the display buffer is 960x544 with a depth flag: its HUD isn't jittered) */
static const void *mv_best_depth;   /* mv_best's depth buffer (its DepthEntry) */
static CodFsrCameraVotes cod_fsr_camera;
/* FSR's colour: the frame's first other target drawn with the main depth buffer, else the main target -- the main target
 * itself in a forward renderer (Killzone), the lit image of a deferred one (Uncharted: its main target is the G-buffer,
 * F32, that the lighting reads; FSR over it scrambled the lighting). The first, not the last: Uncharted draws a one-draw
 * pass on its tone-mapped image with the main depth on some frames only (shooting), and FSR's colour flipped between the
 * two (a triple image). Last frame's; mv_lit_cur collects this frame's */
static const void *mv_lit, *mv_lit_cur;
/* the frame's scenes in order (mv_ord), and where the scenes on FSR's colour were: a deferred renderer draws its
 * transparent geometry (Uncharted's glass, its particles) in more scenes on the lit image after the composite, with a
 * scene between that reads the lit image (Uncharted's 360x204 one, for the glass to refract) -- FSR runs once the last
 * of them is done (a read from a scene past last frame's last lit scene, mv_lit_last_ord), the later ones are jittered
 * like the G-buffer (their geometry is depth-tested against its jittered depth: unjittered, the glass's edges
 * flickered), and the lit image is copied as the second of them begins (the reactive mask's opaque-only image) */
static int mv_ord, mv_lit_ord_cur, mv_lit_last_ord = 1 << 30, mv_lit_seen, mv_lit_index = -1;   /* (mv_lit_index: the open scene's place among this frame's scenes on mv_lit, -1 another) */
static uint32_t mv_votes_inv, mv_votes_fwd; static int mv_main_inverted;   /* the main scene's motion draws testing GREATER vs LESS this frame; last frame's verdict (FSR's inverted depth) */
/* RECOMP_MV_SCENES=<from>-<to> (frames queued): each scene's target, and the first draw of each that samples the main
 * colour target (directly or through a view) -- where in a game's frame a temporal pass (M4) goes */
static int mv_scene_log(void) {
	static long from = -2, to; if (from == -2) { const char *e = getenv("RECOMP_MV_SCENES"); from = -1; if (e && sscanf(e, "%ld-%ld", &from, &to) != 2) from = -1; }
	return from >= 0 && (long)mv_qframe >= from && (long)mv_qframe <= to;
}
static int mv_scene_no, mv_scene_said;   /* the open scene's number in the frame; it has said it samples the main target */
static char mv_scene_draws[4096]; static int mv_scene_nd;   /* (the main scene's draws in order: O opaque with motion, B blended, n neither -- where its transparent part begins) */
static uint64_t codbod_jitter_frame;
static uint32_t mv_jit_draws, mv_jit_scenes, mv_jit_depth_scenes;
static uint64_t n_mv_draws; static uint32_t n_mv_pipes;
static int mv_is_main(const GfxTarget *t, const TargetEntry *e) {   /* a depth buffer and a 16:9-ish colour target at least 640 wide */
	if (!t->depth || !e || e == &scratch_entry || !e->color) return 0;
	float a = (float)t->width / (float)(t->height ? t->height : 1);
	return t->width >= 640 && a > 1.5f && a < 2.0f;
}
static SDL_GPUTexture *mv_target(TargetEntry *e) {   /* (a size or render scale change makes a new TargetEntry: its motion target with it) */
	if (!e->mv) {
		SDL_GPUTextureCreateInfo ci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R16G16_FLOAT, .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
			.width = TSX(e, e->width), .height = TSY(e, e->height), .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
		e->mv = SDL_CreateGPUTexture(gpu(), &ci);
		if (!e->mv) { static int said; if (!said++) fprintf(stderr, "    gpu mv: motion target %ux%u: %s\n", ci.width, ci.height, SDL_GetError()); }
	}
	return e->mv;
}
/* A temporary driver failure must not disable motion until exit.
 * Only retry a failing creation on a later queued frame. A missing shared
 * shader uses one cooldown across all PSOs, including a failed restore. */
static uint64_t mv_retry_frame(uint8_t *failures) {
	if (*failures < 7) ++*failures;
	if (!codbod_stream_family()) return UINT64_MAX;
	return mv_qframe + (1u << (*failures - 1));
}
static uint8_t mv_frag_failures;
static uint64_t mv_frag_retry_after;
static SDL_GPUShader *mv_fragment_shader(void) {
	static SDL_GPUShader *sh;
	if (sh || mv_qframe < mv_frag_retry_after) return sh;
	SDL_GPUShaderCreateInfo ci = {0}; ci.stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
	SpirvModule m; memset(&m, 0, sizeof m);
	if (SDL_GetGPUShaderFormats(gpu()) & SDL_GPU_SHADERFORMAT_MSL) {
		static const char *msl = "#include <metal_stdlib>\nusing namespace metal;\nstruct In { float4 cur [[user(locn30)]]; float4 prev [[user(locn31)]]; };\n"
			"fragment float4 main0(In in [[stage_in]]) { float2 d = in.cur.xy / in.cur.w - in.prev.xy / in.prev.w; return float4(d * 0.5, 0.0, 0.0); }\n";
		ci.code = (const Uint8 *)msl; ci.code_size = strlen(msl) + 1; ci.format = SDL_GPU_SHADERFORMAT_MSL; ci.entrypoint = "main0";
	} else {
		m = usse_spirv_motion_fragment();
		if (!m.ok) {
			usse_spirv_free(&m);
			mv_frag_retry_after = mv_retry_frame(&mv_frag_failures);
			return 0;
		}
		ci.code = (const Uint8 *)m.words; ci.code_size = 4 * (size_t)m.nwords; ci.format = SDL_GPU_SHADERFORMAT_SPIRV; ci.entrypoint = "main";
	}
	sh = SDL_CreateGPUShader(gpu(), &ci);
	if (!sh) {
		if (!mv_frag_failures) fprintf(stderr, "    gpu mv: motion fragment shader: %s\n", SDL_GetError());
		mv_frag_retry_after = mv_retry_frame(&mv_frag_failures);
	}
	usse_spirv_free(&m);
	return sh;
}
/* a draw's pipeline for the motion pass: its own vertex shader, cull mode and depth bias, the motion fragment shader,
 * the depth test as its own but "or equal", no depth write, the RG16F target */
static SDL_GPUGraphicsPipeline *mv_pipeline(PipeEntry *pe) {
	if (pe->mv_pipe || (pe->mv_tried && mv_qframe < pe->mv_retry_after)) return pe->mv_pipe;
	const ShaderEntry *vs = pe->mv_vse;
	if (!vs || shader_pending(vs) || !vs->shader) return 0;
	SDL_GPUShader *fs = mv_fragment_shader();
	if (!fs) return 0;
	SDL_GPUColorTargetDescription ctd = { .format = SDL_GPU_TEXTUREFORMAT_R16G16_FLOAT };
	SDL_GPUGraphicsPipelineCreateInfo ci = {0};
	ci.vertex_shader = vs->shader; ci.fragment_shader = fs; ci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
	ci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL; ci.rasterizer_state.cull_mode = (SDL_GPUCullMode)pe->cull_sdl;
	ci.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE; ci.rasterizer_state.enable_depth_clip = false;
	if (pe->dbf || pe->dbu) { ci.rasterizer_state.enable_depth_bias = true; ci.rasterizer_state.depth_bias_constant_factor = (float)pe->dbu; ci.rasterizer_state.depth_bias_slope_factor = (float)pe->dbf * cod_ratio(pe->dbs,COD_X); }
	SDL_GPUCompareOp op = conv_cmp(pe->depth_func);
	op = op == SDL_GPU_COMPAREOP_GREATER || op == SDL_GPU_COMPAREOP_GREATER_OR_EQUAL ? SDL_GPU_COMPAREOP_GREATER_OR_EQUAL
	   : op == SDL_GPU_COMPAREOP_LESS || op == SDL_GPU_COMPAREOP_LESS_OR_EQUAL ? SDL_GPU_COMPAREOP_LESS_OR_EQUAL : SDL_GPU_COMPAREOP_EQUAL;
	ci.depth_stencil_state.enable_depth_test = true; ci.depth_stencil_state.enable_depth_write = false; ci.depth_stencil_state.compare_op = op;
	/* a little toward the camera: the motion variant is another shader, and Metal's fast math can round its depth a step away
	 * from the draw's own -- enough to fail "or equal" (skinned characters' long programs did) and leave the vectors of what
	 * the earlier passes drew behind them. RECOMP_MV_DEPTH_BIAS=<steps> (default below) */
	{ static float steps = -1; if (steps < 0) { const char *e = getenv("RECOMP_MV_DEPTH_BIAS"); steps = e ? (float)atof(e) : 8; }   /* (8: Killzone's soldier came through; 0 off) */
	  if (steps > 0) { const float toward = op == SDL_GPU_COMPAREOP_GREATER_OR_EQUAL ? steps : -steps;
	    ci.rasterizer_state.enable_depth_bias = true; ci.rasterizer_state.depth_bias_constant_factor += toward; } }
	ci.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
	ci.target_info.color_target_descriptions = &ctd; ci.target_info.num_color_targets = 1;
	ci.target_info.has_depth_stencil_target = true; ci.target_info.depth_stencil_format = depth_format();
	if (!shader_preparing && getenv("RECOMP_CODBOD_PREP_TRACE"))
		fprintf(stderr, "    gpu: late motion pipeline\n");
	pe->mv_pipe = SDL_CreateGPUGraphicsPipeline(gpu(), &ci);
	if (pe->mv_pipe) n_mv_pipes++;
	else {
		static int said;
		pe->mv_retry_after = mv_retry_frame(&pe->mv_tried);
		if (!said) { said = 1; fprintf(stderr, "    gpu mv: motion pipeline: %s\n", SDL_GetError()); }
	}
	return pe->mv_pipe;
}
/* the previous frame's SA of the same draw: draws keyed by their vertex program, streams, indices, count and primitive.
 * Equal keys (one mesh drawn at many places: Killzone's blossom clusters, Uncharted's temple rocks) pair with the previous
 * frame's record of that key whose SA is nearest, each taken once, over the whole group: by order alone, one culled or re-sorted copy shifted every later one onto its neighbour's matrices
 * (RECOMP_MV_MATCH=order: the n'th to the n'th, as before), and a search 32 either side of its own place missed copies
 * the game had re-sorted further (Uncharted's climbing wall: rocks got another rock's vectors, 300 px, and FSR pulled
 * their history from there: they flickered). Unmatched (a first frame, a new object): this frame's, no motion. The LDST
 * pointer words stay this frame's (M2 points them at the previous windows) */
#define MV_TAB 8192
typedef struct { uint64_t key; uint32_t sa[256]; int taken, n; } MvRec;   /* n: a key's first record: its draws this frame */
static MvRec *mv_tab[2]; static int mv_cur; static uint32_t mv_matched, mv_unmatched, mv_windowed, mv_posed, mv_moved;   /* windowed: motion draws whose vertex program reads LDST windows (bones in memory: M2); moved: matched off their own occurrence */
static uint64_t mv_draw_key(const GfxDraw *d) {
	uint64_t h = 0xcbf29ce484222325ull;
	#define MVMIX(x) (h = (h ^ (uint64_t)(x)) * 0x100000001b3ull)
	MVMIX(d->vprog); MVMIX(d->indices); MVMIX(d->count); MVMIX(d->prim); MVMIX(d->nstream);
	for (int i = 0; i < d->nstream && i < 16; i++) MVMIX(d->stream[i]);
	#undef MVMIX
	return h | 1;
}
static uint64_t mv_occ_key(uint64_t k, int occ) { return occ ? (k ^ 0x9E3779B97F4A7C15ull * (uint64_t)occ) | 1 : k; }   /* (the n'th draw of a key in a frame) */
static MvRec *mv_slot(MvRec *t, uint64_t key, int add) {
	for (uint32_t i = (uint32_t)(key >> 17) % MV_TAB, n = 0; n < MV_TAB; i = (i + 1) % MV_TAB, n++) {
		if (t[i].key == key) return &t[i];
		if (!t[i].key) { if (add) { t[i].key = key; return &t[i]; } return 0; }
	}
	return 0;
}
static float mv_sa_dist(const uint32_t *a, const uint32_t *b, float stop) {   /* how far apart two SAs are, word by word as floats (early out past stop) */
	float d = 0;
	for (int i = 0; i < 256 && d < stop; i++) {
		if (a[i] == b[i]) continue;
		float x, y; memcpy(&x, &a[i], 4); memcpy(&y, &b[i], 4);
		float t = fabsf(x - y); d += t == t && t < 1e3f ? t : 1e3f;   /* (pointer words, NaNs: a large step, not infinity) */
	}
	return d;
}
/* An unmatched draw's previous SA from a sibling: a draw of the same vertex program that did match this frame. Words the two
 * share (the camera, the frame's constants) take the sibling's previous values; words they don't (a draw's own placement)
 * stay its own. Borderlands 2's snow drew as terrain patches from one vertex buffer, re-tessellated as the camera moves: each
 * frame's patches came with new index lists (counts 1246 -> 1150 -> 190), so a third of them matched nothing and got this
 * frame's SA, no motion, in the middle of a turn (2026-11-23). A program whose camera is folded into each draw's own matrix
 * shares nothing with its siblings and keeps no motion, as before. Not for LDST programs (their pointer words point at
 * windows). A draw that comes before any sibling has matched is patched when one does, if its batch is still open
 * (mv_pend, gfx_gpu_draw) */
typedef struct { uint32_t vprog; const uint32_t *cur, *prev; } MvSib;
static MvSib mv_sib[64]; static int mv_nsib; static uint32_t mv_sib_fresh, mv_sibbed, mv_sib_late;   /* fresh: the vertex program this draw matched with (gfx_gpu_draw patches its pending siblings) */
static uint32_t mv_syn[256]; static int mv_npend;   /* (mv_pend_d's count, beside the batch)*/
static const MvSib *mv_sib_find(uint32_t vprog) { for (int i = 0; i < mv_nsib; i++) if (mv_sib[i].vprog == vprog) return &mv_sib[i]; return 0; }
static void mv_sib_note(uint32_t vprog, const uint32_t *cur, const uint32_t *prev) {
	MvSib *s = (MvSib *)mv_sib_find(vprog);
	if (!s && mv_nsib < 64) s = &mv_sib[mv_nsib++];
	if (s) { s->vprog = vprog; s->cur = cur; s->prev = prev; }
	mv_sib_fresh = vprog;
}
static void mv_sib_apply(uint32_t *out, const uint32_t *cur, const MvSib *s) { for (int i = 0; i < 256; i++) out[i] = cur[i] == s->cur[i] ? s->prev[i] : cur[i]; }
static int mv_match_time(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_MV_MATCH_TIME") != 0; return v; }   /* (the matching's CPU time a frame, logged) */
static double mv_match_ns; static uint32_t mv_match_n;
/* this frame's SA of the draw recorded, and the previous frame's of the same draw returned (0: unmatched) */
static const uint32_t *mv_match(const GfxDraw *d, const uint32_t *sa, int ldst) {
	static int by_order = -1; if (by_order < 0) { const char *e = getenv("RECOMP_MV_MATCH"); by_order = e && !strcmp(e, "order"); }
	if (!mv_tab[0]) { mv_tab[0] = calloc(MV_TAB, sizeof(MvRec)); mv_tab[1] = calloc(MV_TAB, sizeof(MvRec)); }
	if (!mv_tab[0] || !mv_tab[1]) return 0;
	struct timespec t0; if (mv_match_time()) clock_gettime(CLOCK_MONOTONIC, &t0);
	MvRec *cur = mv_tab[mv_cur], *prev = mv_tab[mv_cur ^ 1];
	const uint64_t k = mv_draw_key(d);
	MvRec *r0 = mv_slot(cur, k, 0); int occ = 0;
	if (r0) occ = r0->n++; else if ((r0 = mv_slot(cur, k, 1))) r0->n = 1;
	MvRec *r = occ ? mv_slot(cur, mv_occ_key(k, occ), 1) : r0;
	if (r) { memcpy(r->sa, sa, sizeof r->sa); r->taken = 0; }
	const MvRec *p0 = mv_slot(prev, k, 0); const int np = p0 ? p0->n : 0;
	MvRec *p = 0;
	if (by_order) p = occ < np ? mv_slot(prev, mv_occ_key(k, occ), 0) : 0;
	else {
		MvRec *own = occ < np ? mv_slot(prev, mv_occ_key(k, occ), 0) : 0;
		float best = own && !own->taken ? mv_sa_dist(sa, own->sa, INFINITY) : INFINITY; p = own && !own->taken ? own : 0;   /* (its own place first: a tight early out) */
		for (int o = 0; best > 0 && o < np; o++) {
			MvRec *q = o == occ ? 0 : mv_slot(prev, mv_occ_key(k, o), 0);
			if (!q || q->taken) continue;
			const float dd = mv_sa_dist(sa, q->sa, best);
			if (dd < best) { best = dd; p = q; }
		}
		if (p) { p->taken = 1; if (p != own) mv_moved++; }
	}
	const MvSib *sib = 0;
	if (p) { mv_matched++; if (r) mv_sib_note(d->vprog, r->sa, p->sa); }
	else if (!ldst && (sib = mv_sib_find(d->vprog))) { mv_sib_apply(mv_syn, sa, sib); mv_sibbed++; }
	else mv_unmatched++;
	{	/* RECOMP_MV_MATCH_LOG=<from>-<to> (frames queued): each motion draw, matched or not, with what its key is made of */
		static long lf = -2, lt; if (lf == -2) { const char *e = getenv("RECOMP_MV_MATCH_LOG"); lf = -1; if (e && sscanf(e, "%ld-%ld", &lf, &lt) != 2) lf = -1; }
		if (lf >= 0 && (long)mv_qframe >= lf && (long)mv_qframe <= lt)
			fprintf(stderr, "    mv match: frame %llu vprog %#x count %u prim %u indices %#x streams %u: %#x %#x, occurrence %d of %d before: %s\n", (unsigned long long)mv_qframe, d->vprog, d->count, d->prim, d->indices,
			        d->nstream, d->nstream > 0 ? d->stream[0] : 0, d->nstream > 1 ? d->stream[1] : 0, occ, np, p ? (by_order || p == mv_slot(prev, mv_occ_key(k, occ), 0) ? "matched" : "matched another occurrence") : sib ? "a sibling's shared words" : "UNMATCHED");
	}
	if (mv_match_time()) { struct timespec t1; clock_gettime(CLOCK_MONOTONIC, &t1); mv_match_ns += (t1.tv_sec - t0.tv_sec) * 1e9 + (t1.tv_nsec - t0.tv_nsec); mv_match_n++; }
	return p ? p->sa : sib ? mv_syn : 0;
}
/* M2: a motion draw's LDST windows (bone palettes) as they were when it drew, by guest address, once per address a frame:
 * the next frame's motion pass places the snapshots in the LDST ring beside that frame's windows, and its previous-frame
 * uniform block points its pointer words at them -- a skinned character's previous pose, not only its previous placement */
#define MV_WINS 64
typedef struct { uint32_t base; uint8_t *data; } MvWin;
static MvWin mv_win[2][MV_WINS]; static int mv_nwin[2];
static const uint8_t *mv_win_find(int t, uint32_t base) { for (int i = 0; i < mv_nwin[t]; i++) if (mv_win[t][i].base == base) return mv_win[t][i].data; return 0; }
static void mv_win_snap(uint32_t base) {
	const int t = mv_cur;
	if (mv_win_find(t, base) || mv_nwin[t] >= MV_WINS) return;
	MvWin *w = &mv_win[t][mv_nwin[t]];
	if (!w->data && !(w->data = malloc(USSE_LDST_WINDOW))) return;
	w->base = base; memcpy(w->data, G(base), USSE_LDST_WINDOW); mv_nwin[t]++;
}
static void mv_frame_end(void) {   /* this frame's records become the previous frame's */
	if (mv_match_time() && mv_match_n) fprintf(stderr, "    mv match: %u draws, %.3f ms\n", mv_match_n, mv_match_ns / 1e6);
	mv_match_ns = 0; mv_match_n = 0; mv_nsib = 0; mv_sib_fresh = 0; mv_npend = 0;
	if (!mv_tab[0]) return;
	mv_cur ^= 1; mv_nwin[mv_cur] = 0;   /* (the snapshots' buffers kept for reuse) */
	for (int i = 0; i < MV_TAB; i++) mv_tab[mv_cur][i].key = 0;
}
static float half_to_float(uint16_t h) {
	uint32_t e = (h >> 10) & 0x1f, m = h & 0x3ff; float v = e == 0 ? ldexpf((float)m, -24) : e == 31 ? (m ? NAN : INFINITY) : ldexpf((float)(m | 0x400), (int)e - 25);
	return h & 0x8000 ? -v : v;
}
static void *mv_download(SDL_GPUTexture *t, uint32_t w, uint32_t h, uint32_t bpp) {   /* a texture's texels, malloc'd (0: failed) */
	SDL_GPUTransferBufferCreateInfo xci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = bpp * w * h };
	SDL_GPUTransferBuffer *xb = SDL_CreateGPUTransferBuffer(gpu(), &xci);
	if (!xb) return 0;
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu()); SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
	SDL_GPUTextureRegion src = { .texture = t, .w = w, .h = h, .d = 1 };
	SDL_GPUTextureTransferInfo dst = { .transfer_buffer = xb, .pixels_per_row = w, .rows_per_layer = h };
	SDL_DownloadFromGPUTexture(cp, &src, &dst); SDL_EndGPUCopyPass(cp);
	SDL_GPUFence *f = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
	{ uint64_t tw = sync_t0(); SDL_WaitForGPUFences(gpu(), true, &f, 1); sync_wait_end(SYNC_OTHER, tw); } SDL_ReleaseGPUFence(gpu(), f);
	void *out = 0; const void *px = SDL_MapGPUTransferBuffer(gpu(), xb, false);
	if (px && (out = malloc((size_t)bpp * w * h))) memcpy(out, px, (size_t)bpp * w * h);
	if (px) SDL_UnmapGPUTransferBuffer(gpu(), xb);
	SDL_ReleaseGPUTransferBuffer(gpu(), xb);
	return out;
}
/* RECOMP_MV_DUMP=<path with %u>: the frame's motion target and the colour target it belongs to, as the game queued the
 * frame (both under one frame number, nothing of the next frame drawn yet): <path> (x to red, y to green around grey:
 * grey = no motion or not covered; RECOMP_MV_DUMP_GAIN), <path>.raw (width, height, then the RG16F pairs) and
 * <path>.color.ppm (8-bit targets as they are, float ones clamped to 0..1). Every RECOMP_MV_DUMP_EVERY'th frame
 * (30), RECOMP_MV_DUMP_FROM/_TO a window, all counted in frames queued */
static void mv_capture(TargetEntry *e, uint64_t f) {
	static const char *dump = (const char *)1; static int every = 30; static float gain = 8;
	static long from = 0, to = -1;
	if (dump == (const char *)1) { dump = getenv("RECOMP_MV_DUMP"); const char *v = getenv("RECOMP_MV_DUMP_EVERY"); if (v && atoi(v) > 0) every = atoi(v); v = getenv("RECOMP_MV_DUMP_GAIN"); if (v && atof(v) > 0) gain = (float)atof(v);
		if ((v = getenv("RECOMP_MV_DUMP_FROM"))) from = atol(v); if ((v = getenv("RECOMP_MV_DUMP_TO"))) to = atol(v); }
	if (!dump || !e || !e->mv || !e->color || f % (uint64_t)every || (long)f < from || (to >= 0 && (long)f > to)) return;
	batch_flush("motion capture");
	const uint32_t w = TSX(e, e->width), h = TSY(e, e->height);
	char path[512]; snprintf(path, sizeof path, dump, (unsigned)f);
	uint16_t *mv = mv_download(e->mv, w, h, 4);
	if (mv) {
		FILE *fo = fopen(path, "wb");
		if (fo) {
			fprintf(fo, "P6\n%u %u\n255\n", w, h);
			for (uint32_t i = 0; i < w * h; i++) {
				float x = half_to_float(mv[2 * i]), y = half_to_float(mv[2 * i + 1]);
				uint8_t c[3] = { (uint8_t)fminf(255, fmaxf(0, 127.5f + 127.5f * x * gain)), (uint8_t)fminf(255, fmaxf(0, 127.5f + 127.5f * y * gain)), 128 };
				fwrite(c, 1, 3, fo);
			}
			fclose(fo);
		}
		char rp[530]; snprintf(rp, sizeof rp, "%s.raw", path); FILE *fr = fopen(rp, "wb");
		if (fr) { uint32_t wh[2] = { w, h }; fwrite(wh, 4, 2, fr); fwrite(mv, 4, (size_t)w * h, fr); fclose(fr); }
		free(mv);
	}
	if (mv_jitter_phases() >= 2) {   /* <path>.jitter: the frame's offset in render pixels, x right and y down */
		float jx, jy; mv_jitter(f, &jx, &jy); char jp[530]; snprintf(jp, sizeof jp, "%s.jitter", path); FILE *fj = fopen(jp, "w");
		if (fj) { fprintf(fj, "%.6f %.6f\n", jx, jy); fclose(fj); }
	}
	const uint32_t bpp = kind_bytes(e->kind);   /* (the colour as the GPU holds it: RGBA8, RGBA16F, R11G11B10, R32G32 or RGBA32F) */
	uint8_t *px = mv_download(e->color, w, h, bpp);
	char cp[530]; snprintf(cp, sizeof cp, "%s.color.ppm", path); FILE *fc = px ? fopen(cp, "wb") : 0;
	if (fc) {
		fprintf(fc, "P6\n%u %u\n255\n", w, h);
		for (uint32_t i = 0; i < w * h; i++) {
			const uint8_t *q = px + (size_t)bpp * i; float v[3] = { 0, 0, 0 }; uint8_t c[3];
			if (e->kind == TK_U8 || e->kind == TK_U8S) { memcpy(c, q, 3); fwrite(c, 1, 3, fc); continue; }
			if (e->kind == TK_F16 || e->kind == TK_RAW) for (int k = 0; k < 3; k++) { uint16_t hv; memcpy(&hv, q + 2 * k, 2); v[k] = half_to_float(hv); }
			else if (e->kind == TK_HDR10) {   /* R11G11B10_UFLOAT: 6- and 5-bit mantissas over 5-bit exponents */
				uint32_t x; memcpy(&x, q, 4); const uint32_t f[3] = { x & 0x7ff, (x >> 11) & 0x7ff, x >> 22 }; const int mb[3] = { 6, 6, 5 };
				for (int k = 0; k < 3; k++) { uint32_t m = f[k] & ((1u << mb[k]) - 1), ex = f[k] >> mb[k]; v[k] = ex ? ldexpf(1.0f + (float)m / (float)(1u << mb[k]), (int)ex - 15) : ldexpf((float)m / (float)(1u << mb[k]), -14); }
			} else for (int k = 0; k < 3 && 4 * k < (int)bpp; k++) memcpy(&v[k], q + 4 * k, 4);   /* (F32: R32G32's blue reads 0) */
			for (int k = 0; k < 3; k++) c[k] = (uint8_t)(v[k] != v[k] ? 0 : fminf(255, fmaxf(0, 255 * v[k] + 0.5f)));
			fwrite(c, 1, 3, fc);
		}
		fclose(fc);
	}
	free(px);
}
/* M4: FSR 3.1 as temporal anti-aliasing (RECOMP_FSR=1, which turns the motion vectors and the jitter on), on the main
 * target once a frame, when the first draw outside the main scene samples it -- in Killzone the final composite, after
 * every 3D pass and before the HUD (RECOMP_MV_SCENES): the anti-aliased frame replaces the target's, and its views follow */
static uint64_t fsr_frame = ~0ull; static uint32_t n_fsr, n_fsr_cuts; static double t_fsr_ms, t_fsr_empty_ms;   /* (t_fsr_empty_ms: an empty command buffer's round trip, the timing's own share) */
static uint32_t fsr_matched, fsr_unmatched;
/* FSR's opaque-only image (its reactive mask, fsr.c): the main target's colour copied before the first draw after its
 * opaque ones -- Killzone's puddles, glows and particles, which blend in the shader (FRAGCOLOR) after its 158 opaque
 * draws. The mask marks what they changed: FSR leans on the current frame there instead of a history that smeared them */
static SDL_GPUTexture *fsr_opaque; static uint32_t fsr_opaque_w, fsr_opaque_h; static int fsr_opaque_kind = -1; static uint64_t fsr_opaque_frame;
static SDL_GPUTexture *fsr_opaque_for(const TargetEntry *e) {
	const uint32_t w = TSX(e, e->width), h = TSY(e, e->height);
	if (fsr_opaque && fsr_opaque_w == w && fsr_opaque_h == h && fsr_opaque_kind == e->kind) return fsr_opaque;
	if (fsr_opaque) SDL_ReleaseGPUTexture(gpu(), fsr_opaque);
	SDL_GPUTextureCreateInfo ci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = kind_format(e->kind), .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
		.width = w, .height = h, .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
	fsr_opaque = SDL_CreateGPUTexture(gpu(), &ci); fsr_opaque_w = w; fsr_opaque_h = h; fsr_opaque_kind = e->kind;
	return fsr_opaque;
}
static int fsr_reactive(float *threshold, float *value) {   /* RECOMP_FSR_REACTIVE=<threshold>,<value> (0.2,0.9: the SDK sample's), =0 no mask */
	static int on = -1; static float t = 0.2f, v = 0.9f;
	if (on < 0) { const char *e = getenv("RECOMP_FSR_REACTIVE"); on = !(e && !strcmp(e, "0")); if (e && on) sscanf(e, "%f,%f", &t, &v); }
	*threshold = t; *value = v; return on;
}   /* this frame's motion draws in the main target matched to last frame's, and not (a cut: most unmatched) */
static int fsr_submit_wait(SDL_GPUCommandBuffer *cmd) {
    SDL_GPUFence *fe=cmd ? SDL_SubmitGPUCommandBufferAndAcquireFence(cmd) : NULL;
    if (!fe) return 0;
    uint64_t tw=sync_t0();
    int ok=SDL_WaitForGPUFences(gpu(),true,&fe,1);
    sync_wait_end(SYNC_OTHER,tw);
    SDL_ReleaseGPUFence(gpu(),fe);
    return ok;
}
static void fsr_failure(const char *where,int mode) {
    const char *why=SDL_GetError();
    fprintf(stderr,"FSR %s failed: %s\n",where,why ? why : "unknown");
    fsr_restart=1;
    if (why && strstr(why,"VK_ERROR_DEVICE_LOST")) exit(74);
    if (mode) codbod_fsr_failed=1;
}
static void fsr_run(TargetEntry *e) {
	if (fsr_frame == mv_qframe) return;
    const int mode = codbod_fsr_mode();
    if (mode && (e == mv_main_entry || e->kind != TK_U8S || e->height != 408 || e->width != 1024 ||
        !mv_main_entry || ((TargetEntry *)mv_main_entry)->kind != TK_RAW ||
        e->addr - ((TargetEntry *)mv_main_entry)->addr != 0xcf0000u)) return;   /* (once a frame) */
	const DepthEntry *de = mv_main_depth; TargetEntry *mt = (TargetEntry *)mv_main_entry;   /* (e: the colour, mv_lit; mt: the main target, its vectors) */
	const int lit = e != mt;
	const char *skip = !mt || mt->mv_frame != mv_qframe + 1 ? "its main scene didn't draw this frame" : !mt->mv || !e->color ? "no motion or colour texture" : !de || !de->tex ? "no depth texture"
	                 : lit && (TSX(e, e->width) != TSX(mt, mt->width) || TSY(e, e->height) != TSY(mt, mt->height)) ? "the lit image isn't the main target's size"
	                 : lit && (mode ? (e->graded_queue != mv_qframe + 1 || e->graded_gen != e->gen) : e->drawn_frame != gpu_frame_no + 1) ? "the lit image wasn't drawn this frame" : 0;   /* (a multisampled surface's msx/msy are its layout in guest memory: the texture is the target's size) */
	/* The guest renderer may submit an unrelated present between grading
     * and composition. Motion and graded color belong to a queue epoch. */
    if (mode && (skip || e->drawn_frame != gpu_frame_no + 1) && getenv("RECOMP_CODBOD_FSR_TRACE"))
        fprintf(stderr, "FSR freshness %llu: %s\n", (unsigned long long)mv_qframe, skip ? skip : "queue match");
    if (skip) { static uint64_t said = ~0ull; if (said != mv_qframe && getenv("RECOMP_FSR_DUMP")) { said = mv_qframe; fprintf(stderr, "    fsr: frame %llu: not run: %s\n", (unsigned long long)mv_qframe, skip); } return; }
	if (mode && codbod_jitter_frame != mv_qframe+1) return;
    if (mode && (mv_best!=mt || mv_best_depth!=de ||
        !cod_fsr_camera_matches(&cod_fsr_camera,mv_qframe+1,mt->color,mt->mv,de->tex) ||
        TSX(mt,mt->width)!=TSX(de,de->w) || TSY(mt,mt->height)!=TSY(de,de->h))) {
        fsr_restart=1;
        return;
    }
    if (mode && fsr_frame+1 != mv_qframe) fsr_restart = 1;
    batch_flush("fsr");
    SDL_GPUCommandBuffer *cmd=SDL_AcquireGPUCommandBuffer(gpu());
    if (!cmd) { fsr_failure("acquire",mode); return; }
	static uint64_t last_ns; const uint64_t now = SDL_GetTicksNS(); const float ms = last_ns ? (float)(now - last_ns) / 1e6f : 16.7f; last_ns = now;
	float jx, jy; mv_jitter(mv_qframe, &jx, &jy);
	/* Keep RCAS on Radeon Quality/Performance only. Native AA and Balanced
     * exceeded the measured frame budget with the additional pass. Do not feed profile CAS
     * back into temporal output. Keep explicit diagnostic overrides. */
    static float sharp = -2;
    if (sharp == -2) {
        const char *v = getenv("RECOMP_FSR_SHARPNESS");
        sharp = v ? (float)atof(v) : (codbod_clip_jitter && (mode == COD_FSR_QUALITY || mode == COD_FSR_PERFORMANCE) ? 0.40f : -1.0f);
    }
	float rt = 0, rv = 0;
	static const TargetEntry *fsr_last_color; const int recolor = fsr_last_color && fsr_last_color != e; fsr_last_color = e;   /* (another colour target than last time: its history isn't this one's) */
	const int cut = recolor || fsr_matched + fsr_unmatched >= 16 && fsr_unmatched * 2 > fsr_matched + fsr_unmatched;   /* (a camera cut or a new place: no history worth blending) */
	n_fsr_cuts += cut;
	TargetEntry *dest = e;   /* (anti-aliasing alone: the frame back into the target it was drawn in) */
	uint8_t dsx, dsy; target_scale(e->width, e->height, &dsx, &dsy);
	if (mode) {
        dsy = (uint8_t)codbod_world_grid();
        dsx = codbod_output_x();
    }
    if ((mode || !lit) && (dsx != e->sx || dsy != e->sy)) {   /* upscaling (a forward renderer's: the lit image of a deferred one isn't drawn at the internal scale): the same address's entry at the render scale */
		GfxTarget tg = target_entry_as_gfx(e);
		/* Color and motion must survive an LRU miss for the scaled output. */
		e->used = ++target_clock;
		if (mt) mt->used = ++target_clock;
		if (!(dest = get_target_at(&tg, dsx, dsy)) || dest == e) {
            SDL_CancelGPUCommandBuffer(cmd);
            if (mode) codbod_fsr_failed = 1;
            return;
        }
	}
	/* Only the verified CoD graded image has 720 active columns at
     * offset zero in a 1024-wide guest pitch. Input loads use texelFetch.
     * Motion is viewport-relative. History, jitter, depth projection and
     * dispatches must all use the same visible width. Keep guest allocation
     * and sampler pitch intact for the later HUD pass. */
    const uint32_t active = mode ? 720u : e->width;
    const CodFsrProjection lens = mode ?
        cod_fsr_camera_resolve(&cod_fsr_camera,mv_qframe+1,mt->color,mt->mv,de->tex,mv_main_inverted) :
        (CodFsrProjection){.inverted=mv_main_inverted};
    const FsrFrame f = { .color = e->color, .depth = de->tex, .motion = mt->mv, .rw = TSX(e, active), .rh = TSY(e, e->height), .dest = dest->color, .dw = TSX(dest, active), .dh = TSY(dest, dest->height),
		.jitter_x = jx, .jitter_y = jy, .frame_ms = ms, .hdr = e->kind != TK_U8 && e->kind != TK_U8S, .inverted = lens.inverted, .reset = cut || fsr_restart, .sharpness = sharp,
        .camera_near = lens.znear, .camera_far = lens.zfar, .camera_fov_y = lens.vertical,
		.opaque = fsr_opaque_frame == mv_qframe + 1 && fsr_reactive(&rt, &rv) ? fsr_opaque : 0,   /* (forward: before the transparent draws; deferred: before the scenes after the composite) */ .reactive_threshold = rt, .reactive_value = rv, .version = mode ? codbod_fsr_version() : FSR_VERSION_316, .input_width = TSX(e, e->width) };
	fsr_restart = 0;
	static int timing = -1; if (timing < 0) {
		const char *value = getenv("RECOMP_FSR_TIME");
		timing = value && atoi(value) > 0;
	}   /* (the GPU drained first, then FSR alone timed: a measurement, it stalls the frame) */
	uint64_t t0 = 0;
	if (timing) for (int k = 0; k < 2; k++) {   /* (once to drain the GPU, once more to time an empty round trip) */
		t0=SDL_GetTicksNS();
        if (!fsr_submit_wait(SDL_AcquireGPUCommandBuffer(gpu()))) {
            fsr_failure("timing control",mode);
            SDL_CancelGPUCommandBuffer(cmd);
            return;
        }
		if (k) t_fsr_empty_ms += (double)(SDL_GetTicksNS() - t0) / 1e6;
		t0 = SDL_GetTicksNS();
	}
	static const char *dump = (const char *)1; static long from, to;   /* RECOMP_FSR_DUMP=<prefix with %u>, RECOMP_FSR_DUMP_FROM/_TO (frames queued): fsr_dump's files */
	if (dump == (const char *)1) { dump = getenv("RECOMP_FSR_DUMP"); const char *v; from = (v = getenv("RECOMP_FSR_DUMP_FROM")) ? atol(v) : 0; to = (v = getenv("RECOMP_FSR_DUMP_TO")) ? atol(v) : -1; }
	const int dumping = dump && (long)mv_qframe >= from && (to < 0 || (long)mv_qframe <= to);
	fsr_keep_input(dumping);
	const int ok = fsr_dispatch(gpu(), &cmd, &f);
    if (!cmd) { fsr_failure("record",mode); return; }
    if (!((dumping || timing) ? fsr_submit_wait(cmd) : SDL_SubmitGPUCommandBuffer(cmd))) {
        fsr_failure("submission or completion",mode);
        return;
    }
    if (dumping) {
		char prefix[512]; snprintf(prefix, sizeof prefix, dump, (unsigned)mv_qframe); if (ok) fsr_dump(gpu(), prefix);
		fprintf(stderr, "    fsr: frame %llu: %ux%u -> %ux%u %s, depth %s, jitter %.3f %.3f\n", (unsigned long long)mv_qframe, f.rw, f.rh, f.dw, f.dh, f.hdr ? "HDR" : "LDR", f.inverted ? "inverted" : "forward", jx, jy);
    } else if (timing) t_fsr_ms+=(double)(SDL_GetTicksNS()-t0)/1e6;
    if (ok) fsr_frame=mv_qframe;
    else fsr_restart=1;
    if (mode) {
        static const char *logged;
        static int trace=-1;
        if (trace<0) trace=getenv("RECOMP_CODBOD_FSR_TRACE")!=NULL;
        if (trace && ok) fprintf(stderr,"FSR projection: %llu near %.6f far %.2f fov_y %.8f inverted %d samples %u\n",
            (unsigned long long)mv_qframe,lens.znear,lens.zfar,lens.vertical,lens.inverted,cod_fsr_camera.tested);
        if (!ok) { codbod_fsr_failed = 1; fprintf(stderr, "CoD FSR unavailable, restoring full scene grid\n"); }
        else if (trace || logged!=fsr_provider()) fprintf(stderr, "CoD FSR %s mode %d: graded scene %ux%u -> %ux%u, active %ux%u -> %ux%u, frame %llu\n",
            (logged=fsr_provider()), mode, TSX(e,e->width),f.rh,TSX(dest,dest->width),f.dh,f.rw,f.rh,f.dw,f.dh,(unsigned long long)mv_qframe);
    }
    if (ok) { dest->fsr_derived = mode && dest != e; dest->gen = ++write_clock; dest->reconstructed_gen = mode ? dest->gen : 0; dest->reconstructed_frame = mv_qframe + 1; dest->gpu_dirty = 1; dest->cpu_dirty = 0; box_all(dest); dest->used = ++target_clock; n_fsr++; }   /* (the newest over the address: what samples it next gets FSR's frame) */
}
/* the game queued its frame for display (gxm_sony.c's observer through gfx_frame_queued, on the thread that drew it): the
 * motion vectors' frame boundary. Not present: the game draws the next frame's first scenes before the display queue's
 * thread flips the last one, and those draws would match against the wrong frame and clear a motion target mid-frame.
 * The frame's capture (RECOMP_MV_DUMP), a line of counts every 300 frames, then this frame's records become the previous */
static const char *fsr_time_str(void) { static char b[800]; b[0] = 0; if (n_fsr && t_fsr_ms > 0) { const char *p = fsr_profile(); snprintf(b, sizeof b, "; %.2f ms each, of which an empty round trip %.2f%s%s", t_fsr_ms / n_fsr, t_fsr_empty_ms / n_fsr, *p ? "; by pass: " : "", p); } return b; }
/* Frame generation's copy of each frame's motion (fg_vectors, window.c), taken as the game queues the frame: by present, the
 * render thread can be drawing the next frame, whose first motion draw clears the target. Keyed by the colour target of the
 * frame's last scene, the buffer the game queued (gfx_gpu_present finds it by that address) and handed over once. Four
 * slots: triple buffering and one more */
#define FGV_N 4
static struct { uint32_t addr; SDL_GPUTexture *tex; uint32_t w, h, rw, rh; uint64_t seq; } fgv[FGV_N];
static uint64_t fgv_seq; static uint32_t fgv_last;   /* fgv_last: the colour target of the last scene begun */
static void fgv_snapshot(TargetEntry *e, uint32_t addr) {
	const uint32_t w = TSX(e, e->width), h = TSY(e, e->height);
	int k = 0;
	for (int i = 0; i < FGV_N; i++) { if (fgv[i].addr == addr) { k = i; break; } if (fgv[i].seq < fgv[k].seq) k = i; }
	if (fgv[k].tex && (fgv[k].w != w || fgv[k].h != h)) { SDL_ReleaseGPUTexture(gpu(), fgv[k].tex); fgv[k].tex = 0; }
	fgv[k].addr = 0;
	if (!fgv[k].tex) {
		SDL_GPUTextureCreateInfo ci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R16G16_FLOAT, .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER,
			.width = w, .height = h, .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
		if (!(fgv[k].tex = SDL_CreateGPUTexture(gpu(), &ci))) return;
		fgv[k].w = w; fgv[k].h = h;
	}
	batch_flush("frame generation's motion");   /* (the motion pass first, then the copy, on the one queue) */
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu()); if (!cmd) return;
	SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
	SDL_GPUTextureLocation src = { .texture = e->mv }, dst = { .texture = fgv[k].tex };
	SDL_CopyGPUTextureToTexture(cp, &src, &dst, w, h, 1, false);
	SDL_EndGPUCopyPass(cp); SDL_SubmitGPUCommandBuffer(cmd);
	fgv[k].addr = addr; fgv[k].seq = ++fgv_seq;
	fgv[k].rw = e->mv_ew >= 1.0f && e->mv_ew < (float)w ? (uint32_t)(e->mv_ew + 0.5f) : w;   /* (the part the scene filled: Borderlands 2 draws 960 of its 1024) */
	fgv[k].rh = e->mv_eh >= 1.0f && e->mv_eh < (float)h ? (uint32_t)(e->mv_eh + 0.5f) : h;
}
void gfx_gpu_frame_queued(void) {
	if (!mv_on()) return;
	TargetEntry *e = mv_best;
	if (__atomic_load_n(&fg_vec_on, __ATOMIC_RELAXED) && e && e->mv && e->mv_frame == mv_qframe + 1 && fgv_last) fgv_snapshot(e, fgv_last);
	mv_capture(e, mv_qframe);
	if (mv_qframe % 300 == 0) {
		fprintf(stderr, "    gpu mv: frame %llu: %llu motion draws so far, %u pipelines, this frame's target %ux%u (%u draws); matched %u (%u to another occurrence of their key), unmatched %u (and %u from a sibling's shared words, %u of them patched later), reading LDST windows %u (%u with their previous pose); jittered %u draws in %u scenes (%u of them on the main depth only); FSR ran %u times (%u of them reset as cuts%s) since the last line\n",
		        (unsigned long long)mv_qframe, (unsigned long long)n_mv_draws, n_mv_pipes, e ? TSX(e, e->width) : 0, e ? TSY(e, e->height) : 0, mv_best_n, mv_matched, mv_moved, mv_unmatched - mv_sib_late, mv_sibbed + mv_sib_late, mv_sib_late, mv_windowed, mv_posed, mv_jit_draws, mv_jit_scenes, mv_jit_depth_scenes, n_fsr, n_fsr_cuts, fsr_time_str());
		mv_matched = mv_moved = mv_unmatched = mv_windowed = mv_posed = 0; mv_sibbed = mv_sib_late = 0; mv_jit_draws = mv_jit_scenes = mv_jit_depth_scenes = 0; n_fsr = n_fsr_cuts = 0; t_fsr_ms = t_fsr_empty_ms = 0;
	}
	if (codbod_fsr_mode() && mv_best_n <= 1) {
        /* Front end and flat transitions have no useful temporal history. */
        mv_best = NULL;
        mv_lit_cur = NULL;
    }
    mv_main_entry = mv_best; mv_main_depth = mv_best ? mv_best_depth : 0;   /* (next frame's main target: jitter, the scene log) */
	mv_lit = mv_lit_cur ? mv_lit_cur : codbod_fsr_mode() ? NULL : mv_best; mv_lit_cur = 0; fsr_forward = !mv_best || mv_lit == mv_best;   /* (FSR's colour next frame) */
	mv_lit_last_ord = mv_lit_ord_cur ? mv_lit_ord_cur : 1 << 30; mv_lit_ord_cur = 0; mv_ord = 0; mv_lit_seen = 0;
	if (mv_best) { fsr_lo.addr = mv_best->addr; fsr_lo.w = mv_best->width; fsr_lo.h = mv_best->height; }   /* (FSR upscaling: drawn at the internal scale from the next frame) */
	fsr_matched = fsr_unmatched = 0;
	if (mv_votes_inv + mv_votes_fwd) mv_main_inverted = mv_votes_inv > mv_votes_fwd; mv_votes_inv = mv_votes_fwd = 0;
	mv_best = 0; mv_best_n = 0;
	mv_frame_end(); mv_qframe++;
}
/* A force-load without a usable GPU attachment can use the software
 * scene only while depth is in guest memory. Complete pending colour
 * writes in generation order before exposing that same memory to it. */
static uint32_t recovery_addr, recovery_len;
/* Both GPU copies remain authoritative if no legal fallback exists.
 * Leave them intact, complete this scene without drawing into stale
 * storage and let the next scene acquire its own bindings normally. */
static void depth_unavailable(const char *reason) {
	static int warned;
	if (!warned) {
		warned = 1;
		fprintf(stderr, "    gpu: unable to recover depth scene (%s)\n", reason);
	}
	if (scene_entry) scene_entry->depth = scene_entry->own_depth;
	scene_entry = NULL;
	scene_depth_entry = NULL;
	scene_soft = scene_ds_memory = scene_snap = 0;
}
static void depth_guest_scene(const GfxTarget *t) {
	if (recovery_len) { depth_unavailable("overlapping depth recovery"); return; }
	if (t->ds_data && t->ds_force_load) {
		for (int i = 0; i < MAXDEPTHG; ++i) {
			const DepthEntry *d = &depthsg[i];
			if (d->key == t->ds_data && d->tex && d->gpu_newer) {
				depth_unavailable("depth recovery would use an older guest surface");
				return;
			}
		}
	}
	if (scene_entry != &scratch_entry && t->data) {
		const uint32_t lo = t->data, len = target_bytes(scene_entry);
		if (!(lo == scene_entry->addr && len && len <= UINT32_MAX - lo)) { depth_unavailable("recovery color bounds"); return; }
		const uint32_t hi = lo + len;
		readbacks_complete(lo, hi);
		for (;;) {
			TargetEntry *next = NULL;
			for (int i = 0; i < ntargets; ++i) {
				TargetEntry *e = &targets[i];
				if (!e->color || !e->gpu_dirty || lo >= (uint64_t)e->addr + target_bytes(e) || hi <= e->addr) continue;
				if (!next || e->gen < next->gen) next = e;
			}
			if (!next) break;
			sync_why = "(depth recovery)";
			for (int attempt = 0; next->gpu_dirty && attempt < 2; ++attempt)
				target_download_to_guest(next);
			if (next->gpu_dirty) { depth_unavailable("depth recovery color readback"); return; }
		}
		recovery_addr = lo;
		recovery_len = len;
		gwatch_write_begin(lo, len);
	}
	scene_entry->depth = scene_entry->own_depth;
	scene_entry = NULL;
	scene_depth_entry = NULL;
	scene_ds_memory = scene_snap = 0;
	scene_soft = 1;
	gfx_soft_begin_scene(t);
}
static void depth_guest_finish(void) {
	if (!recovery_len) return;
	gfx_gpu_guest_written(recovery_addr, recovery_len);
	textures_invalidate(recovery_addr, recovery_addr + recovery_len);
	recovery_addr = recovery_len = 0;
}
void gfx_gpu_begin_scene(const GfxTarget *t) {
	if (!flip_trace.init) {
		const char *v = getenv("RECOMP_CODBOD_FLIP_TRACE");
		flip_trace.enabled = v && !strcmp(v, "1");
		flip_trace.init = 1;
	}
	flip_trace.geometry = flip_trace.enabled && t->format == 0x01000000u &&
		t->width == 720 && t->height == 408 && t->data && t->depth &&
		t->ds_data - t->data == 0x338000u;
	codbod_mission_hud = 0;
	codbod_hud_seen = 0;
	codbod_hud_reset_messages();
	scene_open = 1; scene_thread = pthread_self();
	gfx_soft_use_interp();   /* the CPU fallback and check reference run the real shaders */
	render_scale_init();
	/* a requested render scale (F2) applies here, between scenes: present comes from the display
	 * thread while the render thread may already have the next frame's first scene open (both games
	 * begin it before the flip), and dropping every surface there left that scene drawing into a
	 * released target */
	{ int req = __atomic_exchange_n(&rscale_req, 0, __ATOMIC_RELAXED); if (req && req != rscale && gpu()) { batch_flush("render scale change"); apply_render_scale(req); }
	  else if (gpu() && want_rscale_x(rscale) != rscale_x) { batch_flush("aspect change"); apply_render_scale(rscale); } }   /* the aspect ratio setting moved: the targets' width with it */
	{ int a = aniso_want(); if (a != aniso_cur && gpu()) {   /* the anisotropy setting (first scene, or changed): samplers rebuilt */
		if (aniso_cur >= 0) { batch_flush("anisotropy change"); for (int i = 0; i < ntextures; i++) tex_release_samplers(&textures[i]); views_release_samplers(); }
		aniso_cur = a; } }
	if (!gpu()) {   /* no device (creation failed, or several replays racing for one): every scene renders on the software path -- say so once, a silent switch mis-measured GPU parity for an afternoon */
		static int said; if (!said) { said = 1; fprintf(stderr, "gpu: no GPU device -- rendering on the software path\n"); }
		scene_soft = 1;   /* so gfx_gpu_end_scene ends it: left 0, the scene was never flushed and a RECOMP_REPLAY_DRAWS dump of it lacked every draw (gfxbisect.py's software side read 6.92% for Shovel Knight's 0.00) */
		gfx_soft_begin_scene(t); return;
	}
	batch_flush("scene begun without an end");   /* normally empty: gfx_gpu_end_scene flushed (targets and depth surfaces may be evicted below) */
	vis_complete(0);   /* visibility counters the GPU has finished: into guest memory */
	scene_target = *t;
	fgv_last = t->data;   /* (frame generation's motion goes with the frame drawn here last: fgv_snapshot) */
	scene_hud = hud_scene(t->data); scene_disp_draws = 0;
	static int no_depth_only = -1; if (no_depth_only < 0) no_depth_only = getenv("RECOMP_GPU_NO_DEPTH_ONLY") != 0;   /* RECOMP_GPU_NO_DEPTH_ONLY=1: depth-only scenes on the software path, as before */
	scene_entry = t->data ? get_target(t) : t->depth && t->ds_data && t->width && !no_depth_only ? scratch_target(t) : 0;
	/* The preceding scene was flushed above. A later scene can reuse
	 * the same padded target with a wider viewport, including width 0
	 * which means the full allocation. Recreate scratch on first use. */
	if (scene_entry && scene_entry->fetch_copy &&
	    scene_entry->fetch_width < TSX(scene_entry, t->width && t->width < scene_entry->width ? t->width : scene_entry->width)) {
		SDL_ReleaseGPUTexture(gpu(), scene_entry->fetch_copy);
		scene_entry->fetch_copy = NULL;
	}
	scene_first_draw = 1;
	scene_soft = !scene_entry;
	scene_depth_entry = 0;
	scene_sx = scene_entry ? scene_entry->sx : rscale_x; scene_sy = scene_entry ? scene_entry->sy : rscale;   /* (the target's own scale: target_scale) */
	if (scene_soft) { gfx_soft_begin_scene(t); return; }   /* gfx_gpu_draw hands every draw of this scene to the software path */
	DepthEntry *loaded_depth;
	int loaded_fresh;
	if (!require_loaded_depth(t, scene_entry, &loaded_depth, &loaded_fresh)) {
		depth_guest_scene(t);
		return;
	}
	scene_entry->fsr_derived = 0;
	scene_entry->alias_in = 0;
	if (scene_entry != &scratch_entry) target_scene_sync(scene_entry);
	if (scene_entry->drawn_frame != gpu_frame_no + 1) { scene_entry->prev_drawn_frame = scene_entry->drawn_frame; scene_entry->drawn_frame = gpu_frame_no + 1; }   /* (+1: 0 = never) */
	scene_snap = 0;
	scene_wrote_n = 0;   /* INSTR-38: the new scene's written regions start empty */
	if (scene_entry != &scratch_entry && scene_entry->self_read) {   /* (same_region_read) */
		/* the GPU snapshot also when guest memory holds the same pixels (a readback after the scene before): the guest-memory
		 * path then decodes the target as a texture on the CPU for the scene's reads. Resistance reads its 1024x256 F16 bloom
		 * atlas on the CPU after every scene, so its blur passes re-decoded the atlas every other frame, 20 ms each time */
		if (gpu_snap_on() && target_snapshot(scene_entry)) scene_snap = 2;
		else { if (scene_entry->gpu_dirty) { sync_why = "(scene start: read in its own scene)"; target_download_to_guest(scene_entry); } scene_snap = 1; }
	}
	scene_entry->depth = scene_entry->own_depth;   /* (never a texture a previous scene borrowed from the depth table: it may be gone) */
	if (t->depth) {   /* the depth/stencil buffer by its own address, shared between the scenes that use it */
		int fresh = loaded_fresh;
		DepthEntry *de = loaded_depth ? loaded_depth : depth_entry_for(t, scene_entry->sx, scene_entry->sy, &fresh);
		if (de && de->tex) {
			scene_depth_entry = de; scene_entry->depth = de->tex;
			/* no FORCE_STORE: the hardware throws this scene's depth and stencil away at its end, and the surface in memory
			 * stays the last stored scene's (DepthEntry.stored). Assassin's Creed III: Liberation copies a template into its
			 * depth surface every frame -- far depth, and in the stencil an 8x8 pattern of 0-63 its G-buffer pass fades
			 * objects by and its lighting splits pixels by (bit 5: which half of a pair of chroma channels a pixel keeps) --
			 * then draws a depth-only scene over it without storing, then force-loads it: with that scene's cleared stencil
			 * instead, the whole world came out green and magenta in a checker (2026-11-22). RECOMP_GPU_DEPTH_STORE_ALL=1:
			 * every scene's depth kept, as before */
			static int store_all = -1; if (store_all < 0) store_all = getenv("RECOMP_GPU_DEPTH_STORE_ALL") != 0;
			const int discard = t->ds_data && !t->ds_force_store && !store_all;
			scene_ds_memory = discard && !de->gpu_newer;   /* memory has it: this scene leaves gpu_newer clear */
			if (de->gpu_newer && de->stored_ok && t->ds_data && t->ds_force_load) {
				if (depth_copy(de->stored, de->tex, de)) {
					de->gen = de->zgen = ++write_clock;
					n_depth_keeps++;
					if (trace_sync()) fprintf(stderr, "gpu trace: depth %#x %ux%u: loaded the last stored surface\n", de->key, de->w, de->h);
				} else { depth_unavailable("could not restore stored GPU depth"); return; }
			} else if (discard && de->gpu_newer && !de->stored_ok) {
				for (int attempt = 0; !de->stored && attempt < 2; ++attempt) {
					if (attempt) depth_release_preloads(de);
					de->stored = depth_texture(de);
				}
				if (de->stored && depth_copy(de->tex, de->stored, de)) {
					de->stored_ok = 1;
					de->stored_zgen = de->zgen;
					n_depth_keeps++;
					if (trace_sync()) fprintf(stderr, "gpu trace: depth %#x %ux%u: saved before a transient scene\n", de->key, de->w, de->h);
				} else { depth_unavailable("could not protect GPU depth before discard"); return; }
			}
			if (t->ds_data && t->ds_force_load) {
				static int no_preload = -1; if (no_preload < 0) no_preload = getenv("RECOMP_GPU_NO_DEPTH_PRELOAD") != 0;
				/* force-load: the surface as it stands -- on the GPU if a GPU scene wrote it last, else from guest memory */
				if ((fresh || !de->gpu_newer) && !no_preload) {
					if (!depth_preload_from_guest(de, t)) {
						depth_guest_scene(t);
						return;
					}
					de->gen = de->zgen = ++write_clock;
				}
			}
			/* (no force-load: the first draw's render pass clears it to the background values, as before) */
		}
	}
	if (t->depth && !scene_depth_entry && scene_entry != &scratch_entry &&
	    !scene_entry->depth && !ensure_private_depth(scene_entry)) {
		scene_entry = NULL;
		scene_soft = 1;
		gfx_soft_begin_scene(t);
		return;
	}
	if (scene_entry == &scratch_entry && !scene_depth_entry) { scene_entry = 0; scene_soft = 1; gfx_soft_begin_scene(t); }   /* a depth-only scene is its depth texture */
	ao_draws = ao_ncand = 0;
	ao_scene = ao_spec_ok() && scene_entry && scene_entry != &scratch_entry && scene_depth_entry && (t->format & ~0x3000u) == ao_spec.fmt && ssao_enabled();   /* (ambient occlusion, above) */
	mv_scene = mv_on() && scene_depth_entry && mv_is_main(t, scene_entry) && (!codbod_fsr_mode() || scene_entry->kind == TK_RAW);   /* (motion vectors, above) */
	if (mv_scene_log()) {
		static uint64_t f = ~0ull; if (f != mv_qframe) { f = mv_qframe; mv_scene_no = 0; }
		mv_scene_said = 0; mv_scene_nd = 0;
		fprintf(stderr, "    mv scenes: frame %llu scene %d: target %#x %ux%u fmt %#x kind %d, depth %#x%s%s\n", (unsigned long long)mv_qframe, mv_scene_no++, t->data, t->width, t->height, t->format,
		        scene_entry ? scene_entry->kind : -1, t->depth ? t->ds_data : 0, (const void *)scene_entry == mv_main_entry ? " MAIN" : mv_scene ? " (motion pass)" : "",
		        (const void *)scene_entry != mv_main_entry && scene_depth_entry && (const void *)scene_depth_entry == mv_main_depth ? " (main depth)" : "");
	}
	if (mv_on() && !mv_lit_cur && (!codbod_fsr_mode() ||
        (codbod_lighting_surface(t) && t->data-t->ds_data == 0x9b8000u)) && scene_depth_entry && mv_main_depth && (const void *)scene_depth_entry == mv_main_depth && (const void *)scene_entry != mv_main_entry && scene_entry && scene_entry->color) mv_lit_cur = scene_entry;
	mv_ord++; mv_lit_index = -1;
	if (scene_entry && (const void *)scene_entry == mv_lit) { mv_lit_index = mv_lit_seen++; mv_lit_ord_cur = mv_ord; }
	/* the jitter: the main target's scenes, and those on its depth buffer -- unless that's a deferred renderer's lighting
	 * (mv_lit isn't the main target): its full-screen passes, moved, would read the G-buffer a sub-pixel off */
	mv_jit_scene = (!codbod_fsr_mode() || mv_lit) && mv_jitter_phases() >= 2 && mv_on() && scene_depth_entry && ((const void *)scene_entry == mv_main_entry || ((const void *)scene_depth_entry == mv_main_depth && (codbod_fsr_mode() ? 0 : (!mv_lit || mv_lit == mv_main_entry || mv_lit_index >= 1))));   /* (a deferred renderer's lit-image scenes after the composite: its transparent geometry) */
	/* Deferred lighting includes a second material pass on the same depth.
	 * Only replayed surfaces must match the subpixel origin of this frame's
	 * G-buffer. Moving the screen-space light and mask reads would move them
	 * twice. The graded colour sibling is handled by composite_mesh below. */
	codbod_jit_accumulation = mv_main_depth && scene_depth_entry == mv_main_depth &&
	    codbod_jitter_frame == mv_qframe + 1 && codbod_fsr_mode() &&
	    codbod_lighting_surface(t) && codbod_accumulation_offset(t->data - t->ds_data);
	if (mv_jit_scene) { mv_jitter(mv_qframe, &mv_jx, &mv_jy); mv_jit_scenes++; if ((const void *)scene_entry != mv_main_entry) mv_jit_depth_scenes++; }
}
/* Reject a flip between scene start and this draw. In particular, do not
 * translate the light volumes which sample the already shifted G-buffer. */
static int codbod_accumulation_mesh(const GfxDraw *d, const PipeEntry *pipe) {
	if (codbod_jitter_frame != mv_qframe + 1 || !mv_main_entry || !pipe->has_depth ||
	    !pipe->depth_ok || !pipe->depth_write || d->depth_func != 3 || g_points_draw || g_lines_draw)
		return 0;
	const TargetEntry *main = mv_main_entry;
	const uint32_t size = target_bytes(main);
	for (int u = 0; u < 16; ++u)
		if (d->tex[u].data - main->addr < size) return 0;
	return 1;
}

/* a deferred renderer's composite (mv_lit's first scene, unjittered above) also draws meshes again over the G-buffer's
 * depth, most tested EQUAL: Uncharted's second pass for foliage, glass, skin. Unmoved over the jittered depth, the test
 * passed on a different scatter of pixels each frame, so with FSR on those surfaces showed in part and flickered. They
 * take the frame's jitter: a mesh (more than a quad) tested EQUAL, or tested otherwise without reading the G-buffer.
 * The light volumes read it at their own pixel and stay put: moved, they lit it a sub-pixel off (foliage flickered 5x) */
static int composite_mesh(const GfxDraw *d, const PipeEntry *pipe) {
	static int on = -1; if (on < 0) { const char *e = getenv("RECOMP_MV_COMPOSITE"); on = !(e && *e == '0'); }   /* (=0: not, for an A/B) */
	if (!(on && mv_lit && mv_lit != mv_main_entry && (const void *)scene_entry == mv_lit && mv_lit_index == 0 && mv_main_entry
	      && (const void *)scene_depth_entry == mv_main_depth && mv_jitter_phases() >= 2 && mv_on())) return 0;
	if (!pipe->has_depth || d->count <= 6 || d->depth_func == 0 || d->depth_func == 7) return 0;   /* (NEVER, ALWAYS: no test) */
	if (d->depth_func == 2) return 1;
	const TargetEntry *m = (const TargetEntry *)mv_main_entry; const uint32_t lo = m->addr, hi = lo + target_bytes(m);
	for (int u = 0; u < 16; u++) if (d->tex[u].data >= lo && d->tex[u].data < hi) return 0;
	return 1;
}
/* guest memory [addr, addr+len) was written behind the GPU's back (gfxreplay restoring a capture's
 * memory records at a scene's start; a game writing into a surface with the CPU): the overlapping
 * colour targets re-upload from guest memory before their next GPU use, and the overlapping
 * depth/stencil surfaces preload from it again -- what gfx_soft.c sees by reading memory directly */
/* ---- CPU readback. A small render target no GPU draw ever samples is one the game reads with the
 * CPU: Unit 13 and Uncharted reduce the HDR frame to a 32x32 F32 luminance target (Unit 13 cycles
 * three, 4 KB apart, reading each a few frames later) and compute the tonemap exposure from it on the
 * CPU. The GPU backend leaves a target on the GPU until something on the host side reads it, so the
 * game read whatever guest memory last held there -- its exposure followed stale or never-written
 * luminance: Uncharted's surfaces far too dark, Unit 13 blown out with bloom at times (the software
 * path, writing guest memory itself, never had this). At the end of such a target's scene its texels
 * are copied down without waiting (its own command buffer and fence) and written to guest memory at
 * the next present, or before a guest write over them -- by then the GPU has long finished that scene.
 * A small FLOAT target is read back even when GPU draws sample it too: Uncharted's hold-it-to-the-light
 * parchments accumulate how much light each point of the paper got in a 160x120 F32 target the GPU
 * ping-pongs (so it is sampled) and the CPU counts its lit texels for the "% complete" (fn_813bdbfa) --
 * with it left out the symbols showed through the paper and the percentage never moved (2026-10-13). A
 * landed copy never marks the target CPU-written: the GPU's stays the one draws use.
 * RECOMP_GPU_READBACK_MAX=pixels (default 32768, 0 = off): the largest target treated this way. */
typedef struct { TargetEntry *e; GfxTarget t; int kind; uint64_t gen; SDL_GPUTransferBuffer *xb; SDL_GPUFence *fence; uint64_t frame; int pinned, tiled, split_corner; uint32_t capacity; uint16_t box[4]; } Readback;   /* box: the target's drawn box when queued (box_keep) */   /* frame: gpu_frame_no when enqueued; pinned: the presenting thread holds the fence for a wait outside the lock (gfx_gpu_readbacks_due) */
#define MAXREADBACK 16
static Readback readbacks[MAXREADBACK]; static int nreadbacks;
static SDL_GPUFence *parked[MAXREADBACK]; static int nparked;   /* fences of pinned readbacks another thread completed: the presenting thread releases them at its present, after its wait */
static uint32_t n_readbacks;   /* RECOMP_GPU_STATS: this frame's */
/* RECOMP_GPU_READBACK_GATED=1 (INSTR-28 PHASE 1 draft, default OFF: measurement and in-game acceptance are
 * PHASE 0-1 work on a clean GPU). The read watch above is sticky: once the game reads a target once, every
 * later scene copies the whole target back forever, even when the game never reads it again -- and while a
 * copy is still running the next scene's enqueue waits for its fence inside the renderer lock (the hitch
 * log's readback waits). Gated, the sticky flag becomes one read = one copy:
 *   - readback_complete: a copy that landed clears cpu_reads; readback_enqueue's existing !cpu_reads branch
 *     re-arms the target's pages at the next scene end, so the NEXT guest read faults and marks it again;
 *   - readback_enqueue: while a copy of the target is still in flight, a second enqueue is dropped instead of
 *     waiting for the first copy's fence (at most one copy per target in flight; landing order preserved).
 * Nothing else changes: age/wait/pre-wait policy, the bytes copied and the present-time landing are the same,
 * and a target the game keeps reading every frame still gets one copy a frame -- only the forever-after-it-
 * stopped reads and the in-lock re-enqueue wait go away. The read that triggered the watch still sees fresh
 * bytes one present later, as before. Correctness risk: while a copy is in flight the guest sees the bytes of
 * the previous landed copy (one to a few frames old), not of the newest scene; the deferred in-game run must
 * prove no gameplay/visual difference (GFX_CHECK, gate, shots, the training-mission route). */
static int readback_gated(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_GPU_READBACK_GATED"); v = e && *e && atoi(e) != 0; } return v; }
/* INSTR-31 phase 2: RECOMP_GPU_LAZY_UPLOAD=1 (default OFF). A software-path fallback draws into guest memory and the
 * old code immediately uploaded the WHOLE target back to the GPU texture -- although every later GPU consumer of that
 * texture already syncs from guest memory first (the per-draw target_sync_for_gpu at the top of gfx_gpu_draw, the
 * target_view/ldst paths and the snapshot path), and the present path needs the texture only when gpu_dirty is set.
 * Lazy, the fallback marks the target cpu_dirty instead, so a run of software draws (the HUD/menu overlays at a
 * frame's end are the common case) collapses to ONE upload when a GPU consumer finally needs it -- or to none at all
 * when the frame ends with them. The two consumers that bypass the per-draw sync are covered explicitly:
 * ssao_apply at end_scene and hist_record (the F5 frame history), both sync first when the flag is on. Guest-visible
 * state is identical: the same bytes reach the same texture before the same draw; only the timing (and the number)
 * of the uploads changes. The deferred in-game referee is in report/instr31/phase1-2.md. */
static int lazy_upload(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_GPU_LAZY_UPLOAD"); v = e && *e && atoi(e) != 0; } return v; }
static int codbod_fast_atlas_readback(void) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE"), *option = getenv("RECOMP_CODBOD_FAST_ATLAS_READBACK");
		enabled = title && !strcmp(title, "PCSB00232") && (!option || !strcmp(option, "1"));
	}
	return enabled;
}
static int codbod_luminance_atlas_shape(const GfxTarget *t) {
	return t->format == 0x01100000u && !t->type && t->width == 1024 && t->stride == 1024 && t->height == 256;
}

static int codbod_pyramid_writer(const GfxTarget *t, const UsseProgram *fp, uint32_t address) {
	if (!fp || !codbod_luminance_atlas_shape(t) || t->ds_data || t->ds_stencil_data || t->rt_width != 1024 || t->rt_height != 256 ||
	    t->ms_x != 1 || t->ms_y != 1 || t->scale_mode || !codbod_lighting_roles_enabled()) return 0;
	const uint32_t size = RD32(address + 8);
	switch (usse_program_hash(fp)) {
	case 0x949932c4u: return size == 547;
	case 0x55e3c5d2u: return size == 340;
	case 0xa2c50342u: return size == 356;
	default: return 0;
	}
}

static uint16_t canonical_readback_half(uint16_t h) {
	return (h & 0x7fffu) > 0x7c00u ? (uint16_t)((h & 0x8000u) | 0x7e00u) : h;
}
/* Linear 0x01100000 stores B,G,R,A halves. Preserve the float encoder's signed NaN canonicalization. */
static void pack_codbod_atlas(uint8_t *guest, const uint8_t *map, uint32_t npx) {
	uint32_t i = 0;
#if defined(__clang__) && (defined(__SSE2__) || defined(__aarch64__))
	/* Two pixels per vector. Work on bits to retain negative zero, signed
	 * NaNs and subnormals. The mapped and guest pointers need no alignment. */
	typedef uint16_t Lanes __attribute__((vector_size(16)));
	for (; npx - i >= 2; i += 2) {
		Lanes v;
		memcpy(&v, map + (size_t)i * 8, sizeof v);
		const Lanes nan = (Lanes)((v & 0x7fff) > 0x7c00);
		v = (v & ~nan) | (((v & 0x8000) | 0x7e00) & nan);
		v = __builtin_shufflevector(v, v, 2, 1, 0, 3, 6, 5, 4, 7);
		memcpy(guest + (size_t)i * 8, &v, sizeof v);
	}
#endif
	for (; i < npx; i++) {
		uint16_t rgba[4];
		memcpy(rgba, map + i * sizeof rgba, sizeof rgba);
		const uint16_t bgra[4] = { canonical_readback_half(rgba[2]), canonical_readback_half(rgba[1]),
		                           canonical_readback_half(rgba[0]), canonical_readback_half(rgba[3]) };
		memcpy(guest + i * sizeof bgra, bgra, sizeof bgra);
	}
}
/* The six bloom quads leave most of this freshly cleared atlas untouched.
 * Stage only the five padded rectangles. Each row starts on a 256-byte
 * boundary and each region on a 512-byte boundary. A later write changes the generation,
 * and a split batch or an unfamiliar layout always takes the full path. */
static const SDL_Rect atlas_regions[] = {
	{0, 0, 388, 116}, {0, 124, 132, 72}, {480, 0, 164, 68},
	{736, 0, 164, 68}, {736, 124, 164, 72}
};
static uint64_t tiled_atlas_gen, split_atlas_gen;
/* The first group is L-shaped. Keep the four-texel guard and original
 * pitch. Split only the download, never the texture used for drawing. */
enum { ATLAS_TOP_ROWS = 68, ATLAS_LEFT_COLS = 244 };

typedef struct { uint32_t offset, pitch; } AtlasTile;
typedef struct {
	AtlasTile tiles[SDL_arraysize(atlas_regions)];
	uint32_t bytes;
} AtlasLayout;

/* A single layout for the GPU copy and CPU unpack. Pitch is in pixels,
 * offsets are in bytes. No guest stride or source rectangle changes. */
static AtlasLayout atlas_layout(void) {
	AtlasLayout layout = {0};
	for (unsigned i = 0; i < SDL_arraysize(atlas_regions); i++) {
		const SDL_Rect a = atlas_regions[i];
		const uint32_t pitch = (a.w + 31u) & ~31u;
		const uint32_t offset = (layout.bytes + 511u) & ~511u;
		layout.tiles[i] = (AtlasTile){offset, pitch};
		layout.bytes = offset + pitch * a.h * 8u;
	}
	return layout;
}

static int atlas_quad_covered_ext(const GfxDraw *d, int *can_split) {
	float b[6];
	if (d->count != 4 || d->viewport_disabled || !gfx_draw_clip_bounds(d, 16, b) ||
	    !(b[4] > 0.999f && b[5] < 1.001f)) return 0;
	const float x0 = (1.f + b[0]) * 512, x1 = (1.f + b[1]) * 512;
	const float y0 = (1.f - b[3]) * 128, y1 = (1.f - b[2]) * 128;
	for (unsigned i = 0; i < SDL_arraysize(atlas_regions); i++) {
		const SDL_Rect a = atlas_regions[i];
		if (x0 >= (a.x ? a.x + 4 : 0) && x1 <= a.x + a.w - 4 &&
		    y0 >= (a.y ? a.y + 4 : 0) && y1 <= a.y + a.h - 4) {
			if (!i && can_split && x1 > ATLAS_LEFT_COLS - 4 && y1 > ATLAS_TOP_ROWS - 4)
				*can_split = 0;
			return (int)i + 1;
		}
	}
	return 0;
}

#define atlas_quad_covered(d) atlas_quad_covered_ext((d), NULL)

/* Return every byte of the original guest image, including opaque black
 * in the gaps. Never consume stale pixels from the recycled buffer. */
static void pack_tiled_atlas(uint8_t *guest, const uint8_t *map, int split_corner) {
	const uint16_t clear[4] = {0, 0, 0, 0x3c00};
	const AtlasLayout layout = atlas_layout();
	/* Active rectangles are ordered left to right on every scanline. */
	for (int y = 0; y < 256; y++) {
		const int row = y * 1024 * 8;
		int x = 0;
		for (unsigned i = 0; i < SDL_arraysize(atlas_regions); i++) {
			SDL_Rect a = atlas_regions[i];
			if (!i && split_corner && y >= ATLAS_TOP_ROWS) a.w = ATLAS_LEFT_COLS;
			if (y < a.y || y >= a.y + a.h) continue;
			for (; x < a.x; x++) memcpy(guest + row + x * 8, clear, 8);
			const int off = row + a.x * 8;
			const AtlasTile tile = layout.tiles[i];
			pack_codbod_atlas(guest + off, map + tile.offset + (y - a.y) * tile.pitch * 8u, a.w);
			x = a.x + a.w;
		}
		for (; x < 1024; x++) memcpy(guest + row + x * 8, clear, 8);
	}
}

/* Reuse one matching staging buffer for the per-frame luminance readback.
 * Access is serialized by the renderer lock. Only a completed, unmapped
 * download can enter the spare slot, never a pending or failed one. */
static SDL_GPUTransferBuffer *atlas_spare;
static uint64_t atlas_spare_frame;
static uint32_t atlas_spare_bytes;
/* The tiled rectangles can be downloaded into a full-size buffer. Track
 * the actual allocation across submissions, not the last image footprint.
 * A completed mapping lives in this single spare for at most two frames. */
static int reuse_atlas_capacity(void) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *v = getenv("RECOMP_CODBOD_REUSE_ATLAS_CAPACITY");
		enabled = compact_game_streams() && (!v || !strcmp(v, "1"));
	}
	return enabled;
}
static SDL_GPUTransferBuffer *atlas_take_spare(const GfxTarget *target, int kind,
                                               uint32_t *capacity) {
	if (!atlas_spare || !codbod_luminance_atlas_shape(target)) return NULL;
	if (atlas_spare_bytes < *capacity ||
	    (atlas_spare_bytes != *capacity && !reuse_atlas_capacity())) {
		SDL_ReleaseGPUTransferBuffer(gpu(), atlas_spare);
		atlas_spare = NULL;
		return NULL;
	}
	if (kind != TK_F16) return NULL;
	SDL_GPUTransferBuffer *xb = atlas_spare;
	atlas_spare = NULL;
	*capacity = atlas_spare_bytes;
	return xb;
}
static void atlas_return_or_release(const Readback *r, int mapped, int packed) {
	const int reusable = mapped && r->kind == TK_F16 &&
	                      codbod_luminance_atlas_shape(&r->t) &&
	                      (packed || reuse_atlas_capacity());
	if (reusable && r->capacity && r->capacity <= 1024u * 256u * 8u &&
	    (!atlas_spare || (reuse_atlas_capacity() && atlas_spare_bytes < r->capacity))) {
		if (atlas_spare) SDL_ReleaseGPUTransferBuffer(gpu(), atlas_spare);
		atlas_spare = r->xb;
		atlas_spare_bytes = r->capacity;
		atlas_spare_frame = gpu_frame_no;
	} else SDL_ReleaseGPUTransferBuffer(gpu(), r->xb);
}
/* Called under the renderer lock. A signalled fence also covers a
 * successful pre-wait on the presenting thread. Never infer completion
 * from the pinned bit alone: that thread can still be waiting. */
static void readback_complete(Readback *r, int ready) {
	if (!ready) {
		const uint64_t t0 = us_now();
		ready = SDL_WaitForGPUFences(gpu(), true, &r->fence, 1);
		t_readback_wait += us_now() - t0;
		n_readback_waits++;
		sync_wait_end(SYNC_READBACK, t0);
	}
	if (r->pinned) { if (nparked < MAXREADBACK) parked[nparked++] = r->fence; }   /* (never freed under a lock-free waiter; at most MAXREADBACK can be pinned between presents) */
	else SDL_ReleaseGPUFence(gpu(), r->fence);
	if (!ready) {
		fprintf(stderr, "    gpu: readback wait failed for target %#x: %s\n", r->t.data, SDL_GetError());
		SDL_ReleaseGPUTransferBuffer(gpu(), r->xb);
		return;
	}
	uint32_t npx = r->t.stride * r->t.height;
	const int raw = ((r->kind == TK_U8 || r->kind == TK_U8S) && r->t.stride == r->t.width && gfx_target_plain_rgba8(&r->t))
	             || (r->kind == TK_RAW && kind_bytes(TK_RAW) == 8 && r->t.type == 0 && r->t.stride == r->t.width);   /* (target_raw_ok: the bytes as they are) */
	const int atlas = codbod_lighting_roles_enabled() ? codbod_luminance_atlas_shape(&r->t) :
	                  (r->t.data == 0x21e00000u && r->t.stride == 1024 && r->t.height == 256);
	const int pack_atlas = r->tiled || (atlas && r->kind == TK_F16 && r->t.format == 0x01100000u && r->t.type == 0 &&
	                       r->t.width == r->t.stride && !r->box[0] && !r->box[1] && r->box[2] >= r->t.width &&
	                       r->box[3] >= r->t.height && codbod_fast_atlas_readback());
	const uint32_t gbytes = (uint32_t)gfx_target_bpp(&r->t) * npx;
	const int srgb = extended_srgb_guest_io(r->kind, &r->t);
	float *f = raw || srgb || pack_atlas ? 0 : malloc(16u * npx);
	/* (no memory for the floats: this copy doesn't land, and the target stays the GPU's -- guest memory keeps its last
	 * bytes. The machine was out of memory: on Windows a 33 GB analysis beside Resistance, whose present then wrote
	 * through the null pointer and crashed, 2026-11-24) */
	const uint8_t *map = raw || srgb || pack_atlas || f ? SDL_MapGPUTransferBuffer(gpu(), r->xb, false) : 0;
	if (map) {
		if (pack_atlas) {
			gwatch_write_begin(r->t.data, gbytes);
			if (r->tiled) pack_tiled_atlas(G(r->t.data), map, r->split_corner);
			else pack_codbod_atlas(G(r->t.data), map, npx);
			gwatch_write_end(r->t.data, gbytes);
		} else if (raw || srgb) { gwatch_write_begin(r->t.data, gbytes); uint8_t *keep = box_keep(r->t.data, r->t.stride, r->t.height, r->t.type, (uint32_t)gfx_target_bpp(&r->t), r->box);
		           if (srgb) pack_extended_srgb(G(r->t.data), (const uint16_t *)map, npx);
		           else memcpy(G(r->t.data), map, gbytes);
		           box_put_back(keep, r->t.data, r->t.stride, r->t.height, (uint32_t)gfx_target_bpp(&r->t), r->box); gwatch_write_end(r->t.data, gbytes); }
		else texels_to_floats(r->kind, map, f, npx);
		if (atlas && (f || pack_atlas)) {
			static int trace = -1;
			if (trace < 0) trace = getenv("RECOMP_CODBOD_ATLAS_TRACE") != NULL;
			if (trace) {
				float alpha;
				if (pack_atlas) {
					uint16_t h;
					/* Alpha at (0,128) is in the second tile. */
					const AtlasTile t = atlas_layout().tiles[1];
					const uint32_t row = r->tiled ? t.offset + (128 - atlas_regions[1].y) * t.pitch * 8u : 128 * 1024 * 8u;
					memcpy(&h, map + row + 6, sizeof h);
					alpha = h2f(h);
				} else alpha = f[4 * 128 * 1024 + 3];
				fprintf(stderr, "atlas readback: produced %llu landed %llu alpha %.9g%s\n",
				        (unsigned long long)r->frame, (unsigned long long)gpu_frame_no, alpha, pack_atlas ? " packed" : "");
			}
		}
		SDL_UnmapGPUTransferBuffer(gpu(), r->xb);
	}
	atlas_return_or_release(r, map != NULL, pack_atlas);
	if (map) {
		if (f) { gwatch_write_begin(r->t.data, gbytes); uint8_t *keep = box_keep(r->t.data, r->t.stride, r->t.height, r->t.type, (uint32_t)gfx_target_bpp(&r->t), r->box);
		            gfx_encode_target_f32(&r->t, f); box_put_back(keep, r->t.data, r->t.stride, r->t.height, (uint32_t)gfx_target_bpp(&r->t), r->box); gwatch_write_end(r->t.data, gbytes); }
		textures_invalidate(r->t.data, r->t.data + gbytes);
		if (r->e->addr == r->t.data && r->e->gen == r->gen) { r->e->gpu_dirty = 0; box_none(r->e); }   /* (still the same target, nothing drawn into it since) */
		if (readback_gated() && r->e->addr == r->t.data) {   /* R1 draft: the copy landed -- the target is not "read every scene" any more; the next guest read faults on the re-armed pages (readback_enqueue's !cpu_reads branch) */
			r->e->cpu_reads = 0;
			static int said; if (!said) { said = 1; fprintf(stderr, "    gpu: readback-gated: target %#x %ux%u landed with fresh bytes; cpu_reads cleared (the next scene end re-arms the read watch: a copy now follows a guest read, not every scene)\n", r->t.data, r->t.width, r->t.height); }
		}
		if (trace_sync()) fprintf(stderr, "gpu trace: readback of target %#x %ux%u written to guest memory\n", r->t.data, r->t.stride, r->t.height);
	}
	free(f);
}
static void readbacks_complete(uint32_t lo, uint32_t hi) {   /* the pending ones over [lo, hi) (all: 0, ~0u) */
	int k = 0;
	for (int i = 0; i < nreadbacks; i++) {
		Readback *r = &readbacks[i]; uint32_t rhi = r->t.data + (uint32_t)gfx_target_bpp(&r->t) * r->t.stride * r->t.height;
		if (r->t.data < hi && rhi > lo) readback_complete(r, SDL_QueryGPUFence(gpu(), r->fence)); else readbacks[k++] = *r;
	}
	nreadbacks = k;
}
/* At present: the pending readbacks land if the GPU has finished them (a fence query, no wait), or are made
 * to land once they are RECOMP_GPU_READBACK_AGE presents old (default 1: the previous frame's; 2 was measured
 * too, see the end of this comment) -- never a wait on the current frame's GPU work. Waiting for them all here, as before, held the display thread (and through the renderer
 * lock the render thread, already recording the next frame) until the GPU had finished the scene that drew
 * them: 5-19 ms a frame at 60 fps on Unit 13's 32x32 exposure target (the hitch log's "readback waits").
 * Forcing those one present old (RECOMP_GPU_READBACK_AGE=1, the rule before) still waited 8.6-15.3 ms a
 * frame at render scale 3, where the GPU runs about a frame behind the CPU: the readback of frame N is
 * queued behind the rest of N's scenes, and present N+1 comes before the GPU reaches them. Two presents
 * later it has long finished. The exposure value reaches guest memory a present later than it did -- within
 * the latency the console's own GPU has, and the game smooths it over frames. A guest write over the
 * target (gfx_gpu_guest_writing) and a re-enqueue of the same target (readback_enqueue) still land the
 * pending one first, whatever its age. RECOMP_GPU_READBACK_WAIT=1: wait for all at present, as before.
 * Two presents of age (RECOMP_GPU_READBACK_AGE=2) let the CPU run two frames ahead of a GPU that is the
 * bottleneck (render scale 3), and the frames came out bimodal -- bursts of 16.7 ms frames, then 30-45 ms
 * stalls with nothing drawn: Unit 13 at 3x, 74 frames over 25 ms per 300 instead of 5-6, 1% low 66 ms instead
 * of 47-50, at the same fps (integration, 2026-10-09). One present of age keeps the queue one frame deep and
 * the frames even, and the wait for it happens off the renderer lock below, which is what mattered. */
static int readback_age(void) { static int v = -1; if (v < 0) { const char *a = getenv("RECOMP_GPU_READBACK_AGE"); v = a && *a && atoi(a) > 0 ? atoi(a) : 1; } return v; }
static int readback_wait_all(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_GPU_READBACK_WAIT") != 0; return v; }
static int readback_due(const Readback *r) { return readback_wait_all() || r->frame + (uint64_t)readback_age() <= gpu_frame_no; }   /* present makes it land whether or not the GPU is done */
/* The wait itself belongs outside the renderer lock. Even two presents old, a readback is still running at render
 * scale 3: the GPU is the bottleneck there (23 ms a frame against a 16.7 ms vblank) and the forced landing is what
 * paces the CPU to it, so the wait is as long as the GPU is behind, every frame -- 10-15 ms -- and under the lock
 * it held the render thread (10% of it in the mutex) and was counted twice in the "render" metric. gfx_dispatch.c's
 * gfx_present takes the lock just to collect the due fences here (_due), waits for them with the lock released
 * (_wait; the render thread keeps recording the next frame), then presents under the lock, where they land with no
 * wait left. A pinned readback -- one whose fence the presenting thread holds for that wait -- is never released by
 * anyone else: readback_complete parks the fence (parked[]) and the presenting thread releases it at its present,
 * after its wait on it is over. One presenting thread at a time (the display queue thread; gfxreplay's main thread).
 * The pre-wait's time is folded into the hitch log's readback waits at the present. Measured at render scale 3
 * (Unit 13, headless): the render thread's mutex wait 13.5% -> 2.4%, the "render" metric 34-40 -> 12-18 ms, fps
 * unchanged (GPU-bound). The price of two presents of allowed lag, in that GPU-bound regime: a synchronous
 * download (a shot, a CPU write over a GPU target) waits for two frames of queued GPU work instead of one -- the
 * headless run's shot frames went 30 -> 54 ms; RECOMP_GPU_READBACK_AGE=1 keeps the queue one frame deep. */
static uint64_t prewait_us; static uint32_t prewait_n;
int gfx_gpu_readbacks_due(void **fences, int max) {
	if (!gpu()) return 0;
	int n = 0;
	for (int i = 0; i < nreadbacks && n < max; i++) { Readback *r = &readbacks[i]; if (readback_due(r) && !SDL_QueryGPUFence(gpu(), r->fence)) { r->pinned = 1; fences[n++] = r->fence; } }
	return n;
}
void gfx_gpu_readbacks_wait(void **fences, int n) {
	if (!gpu() || n <= 0) return;
	const uint64_t t0 = us_now();
	SDL_WaitForGPUFences(gpu(), true, (SDL_GPUFence **)fences, (uint32_t)n);
	prewait_us += us_now() - t0;
	prewait_n++;
}
static void readbacks_complete_at_present(void) {
	for (int i = 0; i < nparked; i++) SDL_ReleaseGPUFence(gpu(), parked[i]);   /* this thread's wait on them is over */
	nparked = 0;
	/* Only the presenting thread accumulates the unlocked wait. The shared
	 * synchronization counters are updated under the renderer lock here. */
	if (sync_instr_on()) {
		sync_row.rb_pre_us += prewait_us;
		sync_row.waits_us[SYNC_READBACK] += prewait_us;
		sync_row.waits_n[SYNC_READBACK] += prewait_n;
	}
	t_readback_wait += prewait_us; n_readback_waits += prewait_n; prewait_us = 0; prewait_n = 0;
	int k = 0;
	for (int i = 0; i < nreadbacks; i++) {
		Readback *r = &readbacks[i];
		const int ready = SDL_QueryGPUFence(gpu(), r->fence);
		const int land = ready || r->pinned || readback_due(r);
		r->pinned = 0;   /* (released by readback_complete below, not parked: the wait is over) */
		if (land) readback_complete(r, ready); else readbacks[k++] = *r;
	}
	nreadbacks = k;
}
/* The read watch: which GPU-only targets does the game read on the CPU? Killzone measures its scene's brightness from a few
 * texels of its 384x512 post-processing atlas -- a target its own draws sample, which the rule below never read back: guest
 * memory held a stale image, the auto-exposure opened to its maximum (17.3, where the console's is ~1.5) and every scene came
 * out washed white (2026-10-19). So after each scene a target the rule leaves on the GPU has its whole guest pages made
 * inaccessible (gwatch_read_arm); the game's first access to one marks the target (cpu_reads), read back after every scene
 * from then on. The graphics code's own accesses (inside gfx_dispatch.c's lock) don't count. RECOMP_GPU_NO_READ_WATCH=1: off. */
extern __thread int gfx_host_depth;
static uint32_t rw_pending[16];
static void read_hook(uint32_t addr) {   /* (from the fault handler, any thread: records only) */
	if (gfx_host_depth || !addr) return;
	/* Publish the address in the same operation that claims the slot. The renderer may drain at any time. */
	for (size_t i = 0; i < sizeof rw_pending / sizeof rw_pending[0]; i++) {
		uint32_t empty = 0;
		if (__atomic_compare_exchange_n(&rw_pending[i], &empty, addr, 0, __ATOMIC_RELEASE, __ATOMIC_RELAXED)) return;
	}
}
static void read_watch_marks(void) {
	for (size_t k = 0; k < sizeof rw_pending / sizeof rw_pending[0]; k++) {
		/* Avoid a locked write for each empty slot at every scene end. */
		if (!__atomic_load_n(&rw_pending[k], __ATOMIC_ACQUIRE)) continue;
		const uint32_t a = __atomic_exchange_n(&rw_pending[k], 0, __ATOMIC_ACQ_REL);
		for (int i = 0; a && i < ntargets; i++) {
			TargetEntry *t = &targets[i]; if (!t->color || !t->addr || t->cpu_reads) continue;
			GfxTarget g = target_entry_as_gfx(t); const uint32_t hi = t->addr + (uint32_t)gfx_target_bpp(&g) * t->width * t->height;
			if (a < t->addr || a >= hi) continue;
			t->cpu_reads = 1;
			fprintf(stderr, "    gpu: the game reads target %#x %ux%u on the CPU (at +%#x): %s\n", t->addr, t->width, t->height, a - t->addr,
			        readback_gated() ? "read back after this read; the watch is re-armed when the copy lands (RECOMP_GPU_READBACK_GATED=1)" : "read back after every scene from now on");
		}
	}
}
static void readback_enqueue(TargetEntry *e) {
	static int maxpx = -1, all, watch; if (maxpx < 0) { const char *v = getenv("RECOMP_GPU_READBACK_MAX"); maxpx = v ? atoi(v) : 32768; all = getenv("RECOMP_GPU_READBACK_ALL") != 0;
		watch = !getenv("RECOMP_GPU_NO_READ_WATCH") && gwatch_on(); if (watch) gwatch_set_read_hook(read_hook); }
	if (watch) read_watch_marks();
	if (!e || !e->addr || !e->gpu_dirty) return;
	if (!all && !e->cpu_reads && ((e->sampled && e->kind != TK_F32) || !maxpx || e->width * e->height > (uint32_t)maxpx)) {
		if (watch) { GfxTarget g = target_entry_as_gfx(e); gwatch_read_arm(e->addr, (uint32_t)gfx_target_bpp(&g) * e->width * e->height); }
		return;
	}   /* RECOMP_GPU_READBACK_ALL=1 (diagnosis): every scene's target, so guest memory holds what the console's would -- does the game read a target on the CPU the rule above misses? */
	if (readback_gated()) {   /* R1 draft: at most one copy of a target in flight -- a duplicate would block on the running copy's fence here, in the renderer lock (the measured 43.6 ms readback wait's in-lock half), and copy the same bytes again. Landing order is unchanged: the single copy lands as the age/wait policy already says */
		GfxTarget g = target_entry_as_gfx(e); const uint32_t ehi = e->addr + (uint32_t)gfx_target_bpp(&g) * e->width * e->height;
		for (int i = 0; i < nreadbacks; i++) { const Readback *r = &readbacks[i]; const uint32_t rhi = r->t.data + (uint32_t)gfx_target_bpp(&r->t) * r->t.stride * r->t.height; if (r->t.data < ehi && rhi > e->addr) return; }
	}
	readbacks_complete(e->addr, e->addr + 1);   /* an older copy of this one first */
	if (nreadbacks == MAXREADBACK) readbacks_complete(0, ~0u);
	uint32_t n = kind_bytes(e->kind) * e->width * e->height;
	const GfxTarget target = target_entry_as_gfx(e);
	if (TSCALED(e) && !target_lo(e)) return;
	const int tiled = e->gen && e->gen == tiled_atlas_gen && e->kind == TK_F16 &&
	    codbod_luminance_atlas_shape(&target) && !e->bx0 && !e->by0 && e->bx1 >= 1024 && e->by1 >= 256 &&
	    codbod_fast_atlas_readback();
	const int split_corner = tiled && e->gen == split_atlas_gen;
	const uint32_t capacity = tiled ? atlas_layout().bytes : n;
	SDL_GPUTransferBufferCreateInfo xci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = capacity };
	uint32_t allocated = capacity;
	SDL_GPUTransferBuffer *xb = atlas_take_spare(&target, e->kind, &allocated);
	if (xb) {
		if (sync_instr_on()) {
			static unsigned reused;
			if (++reused == 1024) fprintf(stderr, "    gpu: luminance staging buffer reused 1024 times (%u bytes requested, %u allocated)\n", capacity, allocated);
		}
	} else xb = SDL_CreateGPUTransferBuffer(gpu(), &xci);
	if (!xb) return;
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
	if (!cmd) { SDL_ReleaseGPUTransferBuffer(gpu(), xb); return; }
	SDL_GPUTexture *down = e->color;
	if (TSCALED(e)) {
		SDL_GPUBlitInfo bl = { .source = { .texture = e->color, .w = TSX(e, e->width), .h = TSY(e, e->height) }, .destination = { .texture = e->lo, .w = e->width, .h = e->height }, .load_op = SDL_GPU_LOADOP_DONT_CARE, .filter = SDL_GPU_FILTER_NEAREST };
		target_scale_blit(cmd,bl,e->width,e->height,e->sx,1); down = e->lo;
	}
	SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
	if (!cp) {
		SDL_CancelGPUCommandBuffer(cmd);
		SDL_ReleaseGPUTransferBuffer(gpu(), xb);
		return;
	}
	SDL_GPUTextureRegion src = { .texture = down, .w = e->width, .h = e->height, .d = 1 };
	SDL_GPUTextureTransferInfo dst = { .transfer_buffer = xb, .pixels_per_row = e->width, .rows_per_layer = e->height };
	if (tiled) {
		const AtlasLayout layout = atlas_layout();
		n = 0;
		for (unsigned i = 0; i < SDL_arraysize(atlas_regions); i++) {
			const SDL_Rect a = atlas_regions[i];
			src.x = a.x; src.y = a.y; src.w = a.w; src.h = a.h;
			dst.offset = layout.tiles[i].offset;
			dst.pixels_per_row = layout.tiles[i].pitch;
			dst.rows_per_layer = a.h;
			if (!i && split_corner) {
				src.h = ATLAS_TOP_ROWS;
				SDL_DownloadFromGPUTexture(cp, &src, &dst);
				n += src.w * src.h * 8;
				dst.offset += ATLAS_TOP_ROWS * dst.pixels_per_row * 8;
				src.y = ATLAS_TOP_ROWS;
				src.h = a.h - ATLAS_TOP_ROWS;
				src.w = ATLAS_LEFT_COLS;
			}
			SDL_DownloadFromGPUTexture(cp, &src, &dst);
			n += src.w * src.h * 8;
		}
	} else SDL_DownloadFromGPUTexture(cp, &src, &dst);
	SDL_EndGPUCopyPass(cp);
	Readback *r = &readbacks[nreadbacks++]; r->frame = gpu_frame_no; r->pinned = 0;   /* (the slot may hold a compacted-away entry's flag) */
	r->capacity = allocated;
	r->split_corner = split_corner; r->tiled = tiled; r->e = e; r->t = target; r->kind = e->kind; r->gen = e->gen; r->xb = xb; r->box[0] = e->bx0; r->box[1] = e->by0; r->box[2] = e->bx1; r->box[3] = e->by1;
	r->fence = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
	if (!r->fence) { SDL_ReleaseGPUTransferBuffer(gpu(), xb); nreadbacks--; return; }
	n_readbacks++;
	if (sync_instr_on()) {   /* INSTR-28 R0: this frame's readback requests, their bytes and the target(s) addressed */
		sync_row.rb_requests++; sync_row.rb_bytes += n;
		int have = 0; for (int i = 0; i < (int)sync_row.rb_targets_n; i++) if (sync_row.rb_targets[i] == e->addr) have = 1;
		if (!have && sync_row.rb_targets_n < 4) sync_row.rb_targets[sync_row.rb_targets_n++] = e->addr;
	}
}
static void target_flush_guest_range(uint32_t lo, uint32_t hi, const char *why) {
	TargetEntry *ordered[MAXTARGET];
	int n = 0;
	for (int i = 0; i < ntargets; i++) {
		TargetEntry *e = &targets[i];
		if (!e->color || !e->gpu_dirty || lo >= e->addr + target_bytes(e) || hi <= e->addr) continue;
		int k = n++;
		for (; k > 0 && ordered[k - 1]->gen > e->gen; k--) ordered[k] = ordered[k - 1];
		ordered[k] = e;
	}
	for (int i = 0; i < n; i++) { sync_why = why; target_download_to_guest(ordered[i]); }
}
void gfx_gpu_guest_writing(uint32_t addr, uint32_t len) {
	/* BEFORE the bytes land: a target the GPU has drawn into since its last download goes to guest
	 * memory first, so the write replaces only the bytes it covers -- a capture's per-draw restore
	 * of a 2.7 KB texture window at the top of Unit 13's bloom pyramid marked the whole 512 KB
	 * target for re-upload, and the re-upload brought back whatever stale bytes the rest of guest
	 * memory held (every bloom level came out a flat red) */
	gwatch_write_begin(addr, len);   /* the pages open once for the whole copy, not a fault each (texture change detection: get_texture) */
	if (!gpu()) return;
	readbacks_complete(addr, addr + len);   /* a pending readback lands first: the write replaces it */
	/* the pending draws (see "the draw batch") read nothing from guest memory -- their vertices, LDST
	 * windows and textures were taken when recorded -- and their depth never comes down to it: only a
	 * download of the scene's target below has to wait for them (target_download_floats flushes) */
	target_flush_guest_range(addr, addr + len, "(before a guest write)");
}
void gfx_gpu_guest_reading(uint32_t addr, uint32_t len) {   /* gfx_gpu_guest_writing's download without the write: a transfer's source stays the GPU's (marked written, the target re-uploaded before every next GPU use -- Killzone's streak strip each frame) */
	if (!gpu()) return;
	readbacks_complete(addr, addr + len);
	target_flush_guest_range(addr, addr + len, "(before a guest read)");
}
void gfx_gpu_guest_written(uint32_t addr, uint32_t len) {
	gwatch_write_end(addr, len);
	if (!gpu()) return;
	for (int i = 0; i < ntargets; i++) {
		TargetEntry *e = &targets[i]; if (!e->color) continue;
		GfxTarget t = target_entry_as_gfx(e); uint32_t hi = e->addr + (uint32_t)gfx_target_bpp(&t) * e->width * e->height;
		if (addr < hi && addr + len > e->addr) { e->cpu_dirty = 1; e->gpu_dirty = 0; if (trace_sync()) fprintf(stderr, "gpu trace: guest wrote [%#x, +%u) over target %#x: re-upload before its next use\n", addr, len, e->addr); }
	}
	for (int i = 0; i < MAXDEPTHG; i++) {
		DepthEntry *de = &depthsg[i]; if (!de->tex) continue;
		uint32_t hi = de->key + 4u * de->w * de->h;   /* generous: every depth/stencil format is at most 4 bytes a sample */
		if (addr < hi && addr + len > de->key) de->gpu_newer = de->stored_ok = 0;
	}
}
/* every GPU target -> guest memory (gfxreplay's RECOMP_REPLAY_DRAWS dump: the state mid-frame) */
/* gfxreplay's RECOMP_REPLAY_STENCIL=path (Metal only, a debugging aid): the stencil of the depth/stencil surface at ds as the GPU
 * has it, one byte a texel, as a P5 PGM the depth texture's size -- eight full-screen passes over a scratch R8G8B8A8 target,
 * each adding 1 << bit / 255 where a stencil test of that bit alone passes. 0 when there is no such surface or no Metal. */
int gfx_gpu_debug_stencil(uint32_t ds, const char *path) {
	if (!gpu() || !(SDL_GetGPUShaderFormats(gpu()) & SDL_GPU_SHADERFORMAT_MSL)) return 0;
	batch_flush("stencil dump");
	DepthEntry *de = 0; for (int i = 0; i < MAXDEPTHG; i++) if (depthsg[i].key == ds && depthsg[i].tex && (!de || depthsg[i].used > de->used)) de = &depthsg[i];
	if (!de) return 0;
	uint32_t W = TSX(de, de->w), H = TSY(de, de->h);
	static const char *msl = "#include <metal_stdlib>\nusing namespace metal;\nstruct VOut { float4 position [[position]]; };\n"
		"vertex VOut main0(uint vid [[vertex_id]]) { float2 p[3] = { float2(-1,1), float2(3,1), float2(-1,-3) }; VOut o; o.position = float4(p[vid], 0, 1); return o; }\n"
		"fragment float4 main0_bit(VOut in [[stage_in]], constant float &v [[buffer(0)]]) { return float4(v, 0, 0, 1); }\n";
	SDL_GPUShaderCreateInfo vi = { .code = (const Uint8 *)msl, .code_size = strlen(msl) + 1, .entrypoint = "main0", .format = SDL_GPU_SHADERFORMAT_MSL, .stage = SDL_GPU_SHADERSTAGE_VERTEX };
	SDL_GPUShaderCreateInfo fi = vi; fi.entrypoint = "main0_bit"; fi.stage = SDL_GPU_SHADERSTAGE_FRAGMENT; fi.num_uniform_buffers = 1;
	SDL_GPUShader *vs = SDL_CreateGPUShader(gpu(), &vi), *fs = SDL_CreateGPUShader(gpu(), &fi);
	SDL_GPUTextureCreateInfo ti = { .type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, .usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, .width = W, .height = H, .layer_count_or_depth = 1, .num_levels = 1 };
	SDL_GPUTexture *out = SDL_CreateGPUTexture(gpu(), &ti);
	if (!vs || !fs || !out) return 0;
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
	SDL_GPUColorTargetInfo cti = { .texture = out, .load_op = SDL_GPU_LOADOP_CLEAR, .clear_color = (SDL_FColor){0, 0, 0, 0}, .store_op = SDL_GPU_STOREOP_STORE };
	SDL_GPUDepthStencilTargetInfo dti = { .texture = de->tex, .load_op = SDL_GPU_LOADOP_LOAD, .stencil_load_op = SDL_GPU_LOADOP_LOAD, .store_op = SDL_GPU_STOREOP_STORE, .stencil_store_op = SDL_GPU_STOREOP_STORE };
	SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(cmd, &cti, 1, &dti);
	SDL_GPUViewport vp = { 0, 0, (float)W, (float)H, 0, 1 }; SDL_SetGPUViewport(rp, &vp);
	for (int bit = 0; bit < 8; bit++) {
		SDL_GPUColorTargetDescription ctd = { .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM };
		ctd.blend_state.enable_blend = true; ctd.blend_state.color_blend_op = ctd.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
		ctd.blend_state.src_color_blendfactor = ctd.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
		ctd.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO; ctd.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
		SDL_GPUGraphicsPipelineCreateInfo ci = {0};
		ci.vertex_shader = vs; ci.fragment_shader = fs; ci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
		ci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL; ci.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
		ci.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
		SDL_GPUStencilOpState sos = { SDL_GPU_STENCILOP_KEEP, SDL_GPU_STENCILOP_KEEP, SDL_GPU_STENCILOP_KEEP, SDL_GPU_COMPAREOP_EQUAL };
		ci.depth_stencil_state.enable_stencil_test = true; ci.depth_stencil_state.front_stencil_state = ci.depth_stencil_state.back_stencil_state = sos;
		ci.depth_stencil_state.compare_mask = (Uint8)(1u << bit); ci.depth_stencil_state.write_mask = 0;
		ci.target_info.num_color_targets = 1; ci.target_info.color_target_descriptions = &ctd;
		ci.target_info.has_depth_stencil_target = true; ci.target_info.depth_stencil_format = depth_format();
		SDL_GPUGraphicsPipeline *pp = SDL_CreateGPUGraphicsPipeline(gpu(), &ci);
		if (!pp) continue;
		SDL_BindGPUGraphicsPipeline(rp, pp); SDL_SetGPUStencilReference(rp, (Uint8)(1u << bit));
		float v = (float)(1u << bit) / 255.0f; SDL_PushGPUFragmentUniformData(cmd, 0, &v, sizeof v);
		SDL_DrawGPUPrimitives(rp, 3, 1, 0, 0);
		SDL_ReleaseGPUGraphicsPipeline(gpu(), pp);
	}
	SDL_EndGPURenderPass(rp);
	SDL_GPUTransferBufferCreateInfo bi = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = 4 * W * H };
	SDL_GPUTransferBuffer *tb = SDL_CreateGPUTransferBuffer(gpu(), &bi);
	SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
	SDL_GPUTextureRegion src = { .texture = out, .w = W, .h = H, .d = 1 }; SDL_GPUTextureTransferInfo dst = { .transfer_buffer = tb, .pixels_per_row = W, .rows_per_layer = H };
	SDL_DownloadFromGPUTexture(cp, &src, &dst); SDL_EndGPUCopyPass(cp);
	SDL_GPUFence *f = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd); SDL_WaitForGPUFences(gpu(), true, &f, 1); SDL_ReleaseGPUFence(gpu(), f);
	const uint8_t *px = SDL_MapGPUTransferBuffer(gpu(), tb, false);
	FILE *o = fopen(path, "wb");
	if (o) { fprintf(o, "P5\n%u %u\n255\n", W, H); for (uint32_t i = 0; i < W * H; i++) fputc(px[4 * i], o); fclose(o); }
	SDL_UnmapGPUTransferBuffer(gpu(), tb); SDL_ReleaseGPUTransferBuffer(gpu(), tb);
	SDL_ReleaseGPUTexture(gpu(), out); SDL_ReleaseGPUShader(gpu(), vs); SDL_ReleaseGPUShader(gpu(), fs);
	return o != 0;
}
void gfx_gpu_sync_all(void) {
	if (!gpu()) return;
	batch_flush("sync to guest");
	readbacks_complete(0, ~0u);
	target_flush_guest_range(0, ~0u, "(sync to guest)");
}
/* a scene's visibility results are in guest memory before it ends (RECOMP_VIS_SYNC=0: a frame or so later, as they come
 * back). The game reads them once the scene's notification says it is done, and the host writes notifications at the
 * kick, right after this: read a frame late, Killzone's occlusion culling hid what had just come into view -- objects and
 * NPCs flashing in and out, at every cutscene cut. Waiting costs the scene's GPU time, on scenes with queries only.
 * The default now holds the scene's notification back instead (gfx_gpu_vis_defer): the counts still come before it, and
 * the render thread goes on. Waiting here held a render thread on the GPU every scene with queries: windowed at 3x and
 * 21:9 on the RTX laptop, 36 fps waiting against 47 not (2026-10-26). Not waiting at all read Killzone's flares late
 * (their count is their brightness): a red or blue light shone through whatever had just moved in front of it.
 * RECOMP_VIS_SYNC=1 waits here as before, =set for SET tests only (flares late), =0 never (counts late). */
static int vis_sync(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_VIS_SYNC"); v = !e || !*e ? 3 : *e == '0' ? 0 : !strcmp(e, "set") ? 2 : 1; } return v; }   /* 3 defer, 1 all, 2 SET only, 0 none */
int gfx_gpu_scene_open_on(uint32_t base) {   /* (under the lock) a scene into base being drawn by another thread: gfx_present waits for it */
	return scene_open && base && scene_target.data == base && !pthread_equal(scene_thread, pthread_self());
}
void gfx_gpu_end_scene(void) {
	scene_open = 0;
	if (scene_hud && scene_nrecs < SCENE_RECS) {   /* (disp_note's scene record) */
		extern void plat_thread_name(char *buf, size_t n); SceneRec *r = &scene_recs[scene_nrecs++];   /* (a guest thread's host thread carries its name) */
		r->base = scene_target.data; r->draws = (uint16_t)(scene_disp_draws > 65535 ? 65535 : scene_disp_draws);
		plat_thread_name(r->th, sizeof r->th); if (!r->th[0]) snprintf(r->th, sizeof r->th, "?");
	}
	scene_disp_draws = 0;
	if (mv_scene_nd) {   /* (RECOMP_MV_SCENES: the main scene's draws, as runs) */
		char out[512]; int n = 0; mv_scene_draws[mv_scene_nd] = 0;
		for (int i = 0; i < mv_scene_nd && n < (int)sizeof out - 16; ) { int j = i; while (j < mv_scene_nd && mv_scene_draws[j] == mv_scene_draws[i]) j++; n += snprintf(out + n, sizeof out - (size_t)n, "%d%c ", j - i, mv_scene_draws[i]); i = j; }
		fprintf(stderr, "    mv scenes: frame %llu scene %d: draws %s\n", (unsigned long long)mv_qframe, mv_scene_no - 1, out); mv_scene_nd = 0;
	}
	if (scene_soft) { gfx_soft_end_scene(); depth_guest_finish(); scene_soft = 0; }
	if (gpu()) {
		batch_flush("end of scene");
		if (scene_depth_entry && scene_target.depth && scene_target.ds_force_store && scene_depth_entry->gpu_newer) scene_depth_entry->stored_ok = 0;   /* stored: tex is the surface (DepthEntry.stored) */
		scene_ds_memory = 0;
		const SsaoCamera *cam = ao_scene && ao_draws >= 30 && scene_entry && scene_depth_entry && scene_depth_entry->tex ? ao_camera() : 0;
		if (cam && lazy_upload()) target_sync_for_gpu(scene_entry);   /* (INSTR-31 phase 2: ssao_apply reads the colour texture directly) */
		if (cam && ssao_apply(gpu(), scene_entry->color, kind_format(scene_entry->kind), scene_depth_entry->tex, TSX(scene_entry, scene_entry->width), TSY(scene_entry, scene_entry->height), cam)) { n_ao++; box_all(scene_entry); }   /* before anything reads the scene */
		ao_scene = 0;
		if (scene_entry) readback_enqueue(scene_entry);
		if (vis_pending() && (vis_sync() == 1 || (vis_sync() == 2 && vis_pending_set()))) vis_complete(1);
	}
}

static void target_sync_for_cpu(TargetEntry *e) { if (e && e->addr && e->gpu_dirty) { uint64_t t0 = us_now(); target_download_to_guest(e); t_tsync += us_now() - t0; } }
static void target_sync_for_gpu(TargetEntry *e) { if (e && e->addr && e->cpu_dirty) { uint64_t t0 = us_now(); target_upload_from_guest(e); t_tsync += us_now() - t0; } }

/* ---------------------------------------------------------------- target views
 * A texture over memory a GPU render target (or depth surface) owns, in another format, layout or
 * sub-rectangle: Unit 13's lighting reads its F32F32 G-buffer as 1440-wide U8U8U8U8 / S8S8S8S8
 * bytes, its depth buffer as X8U24, its HDR buffer as U2F10F10F10, and its bloom pyramid as strided
 * sub-rectangles of one F11F11F10 atlas -- every frame. Decoding those from guest memory meant a
 * download (fence wait + float encode), a per-texel decode and a 4-16 byte/texel upload per view per
 * frame: 130 of a 752 ms level frame. A view is instead rendered on the GPU: a full-screen pass
 * reads the source texture's pixels and writes what gfx_soft.c's texel() would decode from the
 * bytes the target would have stored (same quantisation, same component rules) into an RGBA32F
 * texture the draw then samples like any other. It is rebuilt only when the source has new content
 * (TargetEntry.gen; DepthEntry.zgen, its depth plane). Pairs this doesn't know fall back to the guest-memory path, traced. */
typedef struct { uint32_t off_bytes, tex_stride, tgt_stride, tex_bpp, tgt_bpp, mode, tgt_w, tgt_h, swz[4], scale, scale_y, ms_x, ms_y;
	uint32_t vfmt;
	int exact_view;   /* host only, zero requests the general view */
	int full_atlas;   /* host only: the complete 1024 x 256 view was requested */
	int copy_view;    /* host only: identity mode-0 view served by a GPU texture copy */
	int identity_fetch; /* host only: mode-0 view whose mapping is texelFetch(src, FragCoord) */
	int blit_view;    /* host only: identity mode-0 view served by a format-converting GPU blit */
} ViewU;   /* the shader's uniforms (the first 16 words, pushed to the GPU as-is); swz: per output component, the decoded component 0-3 or 4 = zero, 5 = one (gfx_soft.c's apply_swizzle); ms_x, ms_y: the source's guest memory holds that many samples a pixel across and down (an MSAA depth surface's, read at sample size), 0 = 1; vfmt (RECOMP_GPU_VIEW_FAST, appended: host-side only, never read by the shader): the view's own SDL_GPUTextureFormat, carried from view_format() at target_view() through batch_add_view/batch_flush's existing ViewU copy to view_pass, which picks the pipeline by it without either of those two functions' bodies changing */
static int view_copy_on(void) {
	/* Capability-checked opt-in: SDL's copy API has no format-transfer query or error return,
	 * so the cross-adapter-risky copy path is only used when explicitly requested. */
	static int enabled = -1;
	if (enabled < 0) { const char *e = getenv("RECOMP_CODBOD_VIEW_COPY"); enabled = e && *e && strcmp(e, "0"); }
	return enabled;
}
static int view_identity_on(void) {
	static int enabled = -1;
	if (enabled < 0) { const char *e = getenv("RECOMP_CODBOD_VIEW_IDENTITY"); enabled = !e || strcmp(e, "0"); }
	return enabled;
}
static int view_blit_on(void) {
	/* VK_FORMAT_FEATURE_BLIT_SRC/DST is not exposed through SDL_GPU; opt-in only. */
	static int enabled = -1;
	if (enabled < 0) { const char *e = getenv("RECOMP_CODBOD_VIEW_BLIT"); enabled = e && *e && strcmp(e, "0"); }
	return enabled;
}
static int batch_add_view(SDL_GPUTexture *dst, SDL_GPUTexture *src, int from_depth, const ViewU *u, uint32_t copy_w, uint32_t copy_h);   /* (the draw batch, below) */
static int view_pass(SDL_GPUCommandBuffer *cmd, SDL_GPUTexture *dst, SDL_GPUTexture *src, int from_depth, const ViewU *u);
static const char *view_msl =
	"#include <metal_stdlib>\nusing namespace metal;\n"
	"struct VOut { float4 position [[position]]; };\n"
	"vertex VOut main0(uint vid [[vertex_id]]) { float2 p[3] = { float2(-1,1), float2(3,1), float2(-1,-3) }; VOut o; o.position = float4(p[vid], 0, 1); return o; }\n"
	"struct ViewU { uint off_bytes, tex_stride, tgt_stride, tex_bpp, tgt_bpp, mode, tgt_w, tgt_h; uint4 swz; uint scale, scale_y, ms_x, ms_y; };\n"
	"static float4 swizzle(float4 c, uint4 z) { float4 o; for (uint k = 0u; k < 4u; k++) o[k] = z[k] < 4u ? c[z[k]] : z[k] == 4u ? 0.0 : 1.0; return o; }\n"
	/* gfx_soft.c's to_small_float / small_float: unsigned floats, 5-bit exponent (bias 15), mbits of mantissa, rounded half up */
	"static uint tsf(float f, uint mbits) { if (!(f > 0.0)) return 0u; if (f >= 65504.0) return (30u << mbits) | ((1u << mbits) - 1u); int e; float m = frexp(f, e); int be = e - 1 + 15;"
	" if (be <= 0) return uint(f * ldexp(1.0, 14 + int(mbits)) + .5) & ((1u << mbits) - 1u); uint mant = uint((m * 2.0 - 1.0) * float(1u << mbits) + .5); if (mant >> mbits) { mant = 0u; be++; } return (uint(be) << mbits) | mant; }\n"
	"static float sfl(uint v, uint mbits) { uint e = v >> mbits, m = v & ((1u << mbits) - 1u); if (e == 0u) return ldexp(float(m), -14 - int(mbits)); if (e == 31u) return m != 0u ? 0.0 : 65504.0; return ldexp(1.0 + float(m) / float(1u << mbits), int(e) - 15); }\n"
	"static float q(float f, uint mbits) { return sfl(tsf(f, mbits), mbits); }\n"
	/* destination texel -> the source pixel holding its bytes (linear addressing in both; identity for same-layout full views) and which 32-bit word of that pixel;
	 * at render scale n both are n times the guest's size: the guest pixel's mapping, the same sub-pixel of the source's block */
	"static uint2 srcpix(uint2 P, constant ViewU &u, thread uint &sub) { uint2 sc = uint2(u.scale, u.scale_y), p = P / sc, f = P % sc; uint b = u.off_bytes + (p.y * u.tex_stride + p.x) * u.tex_bpp; uint pix = b / u.tgt_bpp; sub = (b % u.tgt_bpp) / 4u;"
	" return min(uint2(pix % u.tgt_stride, pix / u.tgt_stride) / max(uint2(u.ms_x, u.ms_y), uint2(1u)), uint2(u.tgt_w - 1u, u.tgt_h - 1u)) * sc + f; }\n"
	"static float s8(uint bb) { int v = int(bb); if (v >= 128) v -= 256; return v <= -127 ? -1.0 : float(v) / 127.0; }\n"
	/* the sRGB transfer function both ways (an sRGB texture's decoded values <-> the bytes it stores) */
	"static float3 enc(float3 x) { return select(1.055 * pow(x, float3(1.0 / 2.4)) - 0.055, 12.92 * x, x <= 0.0031308); }\n"
	"static float3 dec(float3 x) { return select(pow((x + 0.055) / 1.055, float3(2.4)), x / 12.92, x <= 0.04045); }\n"
	"fragment float4 main0_view(VOut in [[stage_in]], texture2d<float> src [[texture(0)]], sampler s [[sampler(0)]], constant ViewU &u [[buffer(0)]]) {\n"
	"  if (u.mode == 7u || u.mode == 8u) {\n"   /* a GXM transfer downscale (gfx_gpu_transfer_downscale): the 2x2 box of source guest pixels from off_bytes (rows of tgt_stride pixels) at the same sub-pixel, on the stored bytes (mode 8: an sRGB source and destination, whose bytes are its encoded values) */
	"    uint2 sc = uint2(u.scale, u.scale_y), P = uint2(in.position.xy), p = P / sc, f = P % sc; uint o0 = u.off_bytes / 4u;\n"
	"    uint2 org = uint2(o0 % u.tgt_stride, o0 / u.tgt_stride) + 2u * p, lim = uint2(u.tgt_w - 1u, u.tgt_h - 1u); uint4 s = uint4(0u);\n"
	"    for (uint d = 0u; d < 4u; d++) { float4 c = src.read(min(org + uint2(d & 1u, d >> 1u), lim) * sc + f); if (u.mode == 8u) c.rgb = enc(c.rgb); s += uint4(saturate(c) * 255.0 + 0.5); }\n"
	"    float4 r = float4((s + 2u) / 4u) / 255.0; if (u.mode == 8u) r.rgb = dec(r.rgb); return r; }\n"
	"  uint sub; uint2 sp = srcpix(uint2(in.position.xy), u, sub); float4 c = src.read(sp);\n"
	"  if (u.mode == 5u || u.mode == 6u) return swizzle(float4(c.r, 0.0, 0.0, 1.0), u.swz);\n"                   /* U8, F32 (one component) */
	"  if (u.mode == 1u) return float4(q(c.r, 6u), q(c.g, 6u), q(c.b, 5u), 1.0);\n"                          /* F11F11F10 */
	"  if (u.mode == 2u) { float al = c.a <= 0.0 ? 0.0 : c.a >= 1.0 ? 3.0 : floor(c.a * 3.0 + .5); return float4(q(c.r, 5u), q(c.g, 5u), q(c.b, 5u), al / 3.0); }\n"   /* U2F10F10F10 */
	"  if (u.mode == 3u || u.mode == 4u) { uint w = as_type<uint>(sub == 1u ? c.g : sub == 2u ? c.b : sub == 3u ? c.a : c.r); float4 o;\n"   /* the pixel's words as U8U8U8U8 / S8S8S8S8 bytes */
	"    for (uint k = 0u; k < 4u; k++) { uint bb = (w >> (8u * k)) & 255u; o[k] = u.mode == 3u ? float(bb) / 255.0 : s8(bb); } return swizzle(o, u.swz); }\n"
	"  return swizzle(c, u.swz); }\n"                                                                                           /* 0: the same values (F16x4, U8x4) */
	"fragment float4 main0_view_depth(VOut in [[stage_in]], depth2d<float> src [[texture(0)]], sampler s [[sampler(0)]], constant ViewU &u [[buffer(0)]]) {\n"
	"  uint sub; uint2 sp = srcpix(uint2(in.position.xy), u, sub); uint mask = u.swz.x; sp = (sp & ~mask) + (mask >> 1u); float d = src.read(sp);\n"
	"  if (u.mode == 1u) { float qd = floor(d * 65535.0 + .5) / 65535.0; return float4(qd, qd, qd, 1.0); }\n"
	"  float m = 16777215.0; float t = d * m; float r = fma(d, m, -t); float p = t + (r > 0.5 ? 1.0 : (r < -0.5 ? -1.0 : 0.0)); float qd = p / m; return float4(qd, qd, qd, 1.0); }\n";   /* X8U24: 24-bit depth, as the software path stores and reads it; mode 1, D16 read as U16: 16-bit. INSTR-38: the exact lattice recovery (the shipped +0.5 bias overshoots odd raw values in [2^23, 2^24); the D16 branch keeps the shipped arithmetic) */
/* ---------------------------------------------------------------- RECOMP_GPU_VIEW_FAST
 * Two independent changes to the view pass above, both off at RECOMP_GPU_VIEW_FAST=0 (the view_msl /
 * view_pipeline / RGBA32F-only pass just above, unchanged):
 * 1. Narrow view textures. view_entry's RGBA32F texture is wider than most decodes need: a byte view
 *    (mode 3/4) only ever writes n/255 or v/127 per channel, an identity view of an F16 target (mode 0)
 *    only ever holds f16-exact values, F11F11F10 tiles (mode 1) decode to exactly the f11/f10 grid. view_format
 *    picks the narrowest exact format for those (point-sampled only: a linear-filtered view keeps RGBA32F,
 *    since filtering a narrow format isn't the same arithmetic as filtering floats); the HDR view (mode 2,
 *    U2F10F10F10) stays RGBA32F -- its 2-bit alpha's 1/3, 2/3 aren't f16-exact. Byte views drop from 16 to 1
 *    byte a texel. Checked byte-identical against RGBA32F on 5 U13/Uncharted captures.
 * 2. Baked per-view shaders. srcpix's addressing (a division and a modulo by the uniform's tgt_stride, plus
 *    the mode dispatch) runs the same for every fragment of a view pass with values that are the same for
 *    every fragment of THAT view -- but they are still a per-draw uniform read to the general shader above,
 *    which cannot fold them. view_msl_variant re-renders the exact same shader text with one view's ViewU
 *    baked in as a MSL `constant` global instead of a push-constant parameter (a source-text transform of
 *    view_msl itself -- the three places that mention the parameter are removed by exact substring match,
 *    so a change to view_msl's shape that breaks one simply fails the match and view_pipeline_for falls
 *    back to the general pipeline, never emits a wrong shader): the Metal compiler then has a compile-time
 *    divisor for the division/modulo (its usual strength reduction, not row-alignment math) and a compile-
 *    time mode, so every other mode's branch -- and HDR's frexp/ldexp quantiser when the mode isn't 2 -- is
 *    dead code. Pipelines are cached per (from_depth, format, and every ViewU field the generated text
 *    depends on) in a 32-entry LRU (views themselves top out at MAXVIEW below, so 32 variants comfortably
 *    covers one scale's steady state); on a cache miss or a compile failure the general pipeline above
 *    runs instead, at the correct (possibly narrow) format either way -- never a format mismatch against
 *    the view's own texture. */
static int view_fast_on(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_GPU_VIEW_FAST"); v = !(e && *e && atoi(e) == 0); } return v; }   /* RECOMP_GPU_VIEW_FAST=0: today's views (RGBA32F, the general shader above, unchanged) */
/* every format view_format can return (kind_format's included: mode 0's), each with its own general pipeline. A format
 * missing here once shared slot 0 with RGBA32F: the slot's pipeline was built at whichever of the two asked first, and
 * the other's views were drawn by a pipeline of the wrong colour format -- an RGBA32F pipeline into an sRGB RGBA8 view
 * leaves each texel holding the float bits of its red channel. The sRGB views (564ef9f) went that way whenever the baked
 * cache was full during a flush: Killzone's store cards in rainbow noise after a while in play, every time on Vulkan,
 * which has only the general pipelines (2026-10-17) */
static const SDL_GPUTextureFormat view_fmts[] = { SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_SNORM, SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT, SDL_GPU_TEXTUREFORMAT_R11G11B10_UFLOAT, SDL_GPU_TEXTUREFORMAT_R32G32_FLOAT,
                                                  SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM_SRGB, SDL_GPU_TEXTUREFORMAT_R16G16B16A16_UNORM, SDL_GPU_TEXTUREFORMAT_R16_UNORM, SDL_GPU_TEXTUREFORMAT_R32_FLOAT };
#define NVIEWFMT ((int)(sizeof view_fmts / sizeof *view_fmts))
static int view_fmt_index(SDL_GPUTextureFormat f) { for (int i = 0; i < NVIEWFMT; i++) if (view_fmts[i] == f) return i; return -1; }
/* the view's own texture format: RGBA32F unless VIEW_FAST, a linear-filtered view (filtering a narrow
 * format isn't exact), a depth view, or an unsupported narrow format on this GPU */
/* The device, usage and texture type are fixed for a view pipeline.
 * Cache only positive answers and reset on a device transition. */
static int view_format_supported(SDL_GPUTextureFormat fmt) {
	static SDL_GPUDevice *owner;
	static uint8_t known[NVIEWFMT];
	SDL_GPUDevice *device = gpu();
	int slot = view_fmt_index(fmt);
	if (device != owner) {
		memset(known, 0, sizeof known);
		owner = device;
	}
	if (slot >= 0 && known[slot]) return 1;
	if (!SDL_GPUTextureSupportsFormat(device, fmt, SDL_GPU_TEXTURETYPE_2D,
	    SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER)) return 0;
	if (slot >= 0) known[slot] = 1;
	return 1;
}
static SDL_GPUTextureFormat view_format(int from_depth, int mode, int src_kind, int filtered) {
	SDL_GPUTextureFormat f = SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT;
	if (!view_fast_on() || from_depth || filtered) return f;
	switch (mode) {
	case 3: case 5: f = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM; break;
	case 4: f = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_SNORM; break;
	case 0: f = src_kind == TK_F32 ? SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT : kind_format(src_kind); break;
	case 1: f = SDL_GPU_TEXTUREFORMAT_R11G11B10_UFLOAT; break;
	/* mode 2 (HDR, U2F10F10F10): stays RGBA32F -- the 2-bit alpha is not f16-exact */
	}
	if (f != SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT && !view_format_supported(f)) f = SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT;
	return f;
}
/* the shared vertex shader (view_msl's main0: no ViewU, nothing to bake -- every pipeline below, general or baked, uses this one) */
static SDL_GPUShader *view_vertex_shader(void) {
	static SDL_GPUShader *vs;
	if (vs) return vs;
	vs = builtin_shader(view_msl, "main0", vk_fullscreen_vert, sizeof vk_fullscreen_vert, SDL_GPU_SHADERSTAGE_VERTEX, 0, 0);
	if (!vs) fprintf(stderr, "    gpu: view vertex shader: %s\n", SDL_GetError());
	return vs;
}
/* Two words per source pixel. The visible crop uses the first 720 of 1024 columns. The shader
 * decodes one word per output pixel at the exact same subpixel phase as
 * view.frag. Offsets, row wrapping and sample grids need the general shader. */
static int material_view_exact(const ViewU *u, uint32_t w, uint32_t h) {
	if (u->mode != 3 || u->vfmt != SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM ||
	    u->scale != u->scale_y || u->tgt_w != u->tgt_stride ||
	    u->tex_stride != 2 * u->tgt_stride) return 0;
	/* Fractional FSR inputs have already been mapped to physical rows.
	 * The cropped two-word width and the padded row pitch are distinct. */
	if (u->scale == 2) {
		if (w != 2880 || h != 816 || u->tgt_w != 1024 || u->tgt_h != 408) return 0;
	} else if (u->scale != 1 || h != u->tgt_h ||
	           !((w == 1920 && h == 544 && u->tgt_w == 1365) ||
	             (w == 1696 && h == 480 && u->tgt_w == 1206) ||
	             (w == 1440 && h == 408 && u->tgt_w == 1024))) return 0;
	return u->tex_bpp == 4 && u->tgt_bpp == 8 && !u->off_bytes &&
	       !u->ms_x && !u->ms_y && !u->swz[0] && u->swz[1] == 1 &&
	       u->swz[2] == 2 && u->swz[3] == 3;
}
/* The 1024-square D16 atlas uses one depth texel per physical pixel.
 * Keep the original depth rounding, PCF sampling and relative offsets. */
static int shadow_view_exact(const ViewU *u, uint32_t w, uint32_t h) {
	return u->mode == 1 && u->vfmt == SDL_GPU_TEXTUREFORMAT_R32_FLOAT &&
	       u->scale == 2 && u->scale_y == 2 && w == 2048 && h == 2048 &&
	       u->tex_stride == 1024 && u->tgt_stride == 1024 &&
	       u->tgt_w == 1024 && u->tgt_h == 1024 &&
	       u->tex_bpp == 2 && u->tgt_bpp == 2 && !u->off_bytes &&
	       !u->ms_x && !u->ms_y && !u->swz[0];
}
/* One renderer device per process, as for view_pipeline_general.
 * Unsupported formats and failed optional resources have a null entry. */
static SDL_GPUGraphicsPipeline *exact_view_pipe[2], *wide_material_pipe;
static int wide_material_exact(const ViewU *u, uint32_t src_w, uint32_t src_h, uint32_t w, uint32_t h) {
	if (u->mode != 3 || u->vfmt != SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT ||
	    u->scale != u->scale_y || u->tgt_w != u->tgt_stride || u->full_atlas ||
	    u->tex_stride != 2 * u->tgt_stride || u->tex_bpp != 4 || u->tgt_bpp != 8 ||
	    u->off_bytes || u->ms_x || u->ms_y || u->swz[0] || u->swz[1] != 1 ||
	    u->swz[2] != 2 || u->swz[3] != 3 || h != src_h) return 0;
	/* Preserve both words in a guest texel and its subpixel phase. For
	 * fractional FSR the mapper has already resolved the physical pitches. */
	if (u->scale == 5)
		return w == 7200 && h == 2040 && u->tgt_w == 1024 && u->tgt_h == 408 && src_w == 5120;
	return u->scale == 1 && h == u->tgt_h && src_w == u->tgt_w &&
	       ((w == 4800 && h == 1360 && src_w == 3413) ||
	        (w == 4236 && h == 1200 && src_w == 3012) ||
	        (w == 3600 && h == 1020 && src_w == 2560));
}
/* Only point-fetch readers with the matching translated shader may
 * bind the byte view. Old packs and unexpected layouts keep the F32 view. */
static int exact_view_backend(void);
static int packed_read_module(int unit, int slot, int count, uint32_t snap, uint64_t module) {
	if (unit < 0 || unit > 1 || !(snap & (1u << unit))) return 0;
	switch (module) {
	case UINT64_C(0x2daff1e66fd428d7):
	case UINT64_C(0x4ccd777d75bc2098):
	case UINT64_C(0x775496414836b797):
		return snap == 0x00000001u && ((unit == 0 && slot == 0 && count == 1));
	case UINT64_C(0x2401c3144cbd31a3):
	case UINT64_C(0x818a21d138cf54e4):
	case UINT64_C(0xbd8794ddd5f2431a):
		return snap == 0x00010001u && ((unit == 0 && slot == 0 && count == 1));
	case UINT64_C(0x20cbc77342e1ddc5):
	case UINT64_C(0xb84efa84f6eda37b):
	case UINT64_C(0xda907e3fc88b0550):
		return snap == 0x00000001u && ((unit == 0 && slot == 0 && count == 2));
	case UINT64_C(0x19098de11e796c2c):
	case UINT64_C(0x4f3f6dbf2b92af86):
	case UINT64_C(0x606bdefca76240d7):
		return snap == 0x00010001u && ((unit == 0 && slot == 0 && count == 2));
	case UINT64_C(0x176ad4d4571a1ef3):
		return snap == 0x00000001u && ((unit == 0 && slot == 1 && count == 2));
	case UINT64_C(0x4140f54769f6600f):
		return snap == 0x00010001u && ((unit == 0 && slot == 1 && count == 2));
	case UINT64_C(0x80c61eefd10f77ea):
	case UINT64_C(0xec7f282c37d83c4e):
		return snap == 0x00000001u && ((unit == 0 && slot == 1 && count == 3));
	case UINT64_C(0x3b60d0a324491942):
	case UINT64_C(0xa5904f3c4a5b5bd5):
		return snap == 0x00010001u && ((unit == 0 && slot == 1 && count == 3));
	case UINT64_C(0x4167fe916ce68049):
		return snap == 0x00000003u && ((unit == 0 && slot == 3 && count == 4) || (unit == 1 && slot == 1 && count == 4));
	case UINT64_C(0x4d7a9e2241250dac):
		return snap == 0x00030003u && ((unit == 0 && slot == 3 && count == 4) || (unit == 1 && slot == 1 && count == 4));
	default: return 0;
	}
}
static int packed_read_on(void) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *v = getenv("RECOMP_CODBOD_READ_PACKED");
		const char *b = getenv("RECOMP_CODBOD_BIND_PACKED");
		enabled = compact_game_streams() && view_fast_on() && (!v || !strcmp(v, "1")) &&
		          (!b || !strcmp(b, "1")) && exact_view_backend() &&
		          view_format_supported(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM);
	}
	return enabled;
}
/* A snap program is selected before the most recent overlapping target
 * is resolved. Never substitute a different sampling grid. A deferred CPU
 * upload remains the responsibility of the ordinary view path. */
static int packed_grid_ok(int requested, int fractional, int dirty) {
	return !dirty && requested == 1 + !!fractional;
}
static int packed_read_trace(void) {
	static int trace = -1;
	if (trace < 0) trace = getenv("RECOMP_CODBOD_VIEW_KERNEL_TRACE") != NULL;
	return trace;
}
static int exact_view_trace;
static SDL_GPUGraphicsPipeline *exact_view_create(SDL_GPUShader *vs,
    SDL_GPUTextureFormat fmt, const uint32_t *spv, size_t bytes) {
	if (!view_format_supported(fmt)) return NULL;
	SDL_GPUShader *frag = builtin_shader("", "", spv, bytes, SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 1);
	if (!frag) return NULL;
	SDL_GPUColorTargetDescription ct = { .format = fmt };
	SDL_GPUGraphicsPipelineCreateInfo ci = {0};
	ci.vertex_shader = vs; ci.fragment_shader = frag;
	ci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
	ci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
	ci.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
	ci.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
	ci.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
	ci.target_info.num_color_targets = 1; ci.target_info.color_target_descriptions = &ct;
	SDL_GPUGraphicsPipeline *pipe = SDL_CreateGPUGraphicsPipeline(gpu(), &ci);
	SDL_ReleaseGPUShader(gpu(), frag);
	return pipe;
}
/* Format-specific pipelines are created independently for the active
 * renderer. A missing capability must leave the generic conversion usable. */
static int exact_view_backend(void) {
	SDL_GPUDevice *device = gpu();
	if (!device) return 0;
	const char *driver = SDL_GetGPUDeviceDriver(device);
	if (!driver || strcmp(driver, "vulkan")) return 0;
	const Uint32 formats = SDL_GetGPUShaderFormats(device);
	return (formats & SDL_GPU_SHADERFORMAT_SPIRV) && !(formats & SDL_GPU_SHADERFORMAT_MSL);
}
static void exact_view_init(void) {
	static int started;
	if (started) return;
	started = 1;
	if (!compact_game_streams() || !view_fast_on()) return;
	const char *v = getenv("RECOMP_CODBOD_VIEW_KERNELS");
	int modes = !v || !strcmp(v, "6") ? 6 : !strcmp(v, "2") ? 2 : !strcmp(v, "4") ? 4 : 0;
	const char *wide = getenv("RECOMP_CODBOD_WIDE_MATERIAL");
	const int try_wide = wide && !strcmp(wide, "1");
	if (!modes && !try_wide) return;
	if (!exact_view_backend()) return;
	SDL_GPUShader *vs = view_vertex_shader();
	if (!vs) return;
	exact_view_trace = getenv("RECOMP_CODBOD_VIEW_KERNEL_TRACE") != NULL;
	if (try_wide) {
		wide_material_pipe = exact_view_create(vs, SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT,
		    vk_view_material_frag, sizeof vk_view_material_frag);
		fprintf(stderr, "    gpu: wide material %s\n", wide_material_pipe ? "ready" : "fallback");
	}
	if (modes & 2) {
		exact_view_pipe[0] = exact_view_create(vs, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
		    vk_view_material_frag, sizeof vk_view_material_frag);
		fprintf(stderr, "    gpu: material view 2x %s\n", exact_view_pipe[0] ? "ready" : "fallback");
	}
	if (modes & 4) {
		exact_view_pipe[1] = exact_view_create(vs, SDL_GPU_TEXTUREFORMAT_R32_FLOAT,
		    vk_view_depth_texel_frag, sizeof vk_view_depth_texel_frag);
		fprintf(stderr, "    gpu: shadow view 2x %s\n", exact_view_pipe[1] ? "ready" : "fallback");
	}
}
/* Query the actual renderer on its owner thread. Recheck each binding
 * against the real layout and consumer at draw time. */
static int material_candidate(void) {
	/* A catalog scan must not allocate optional GPU objects before primary
	 * shaders, layouts, and motion pipelines have been restored. */
	if (!compact_game_streams() || !codbod_full_shadow_resolve() ||
	    codbod_world_grid() != 5 || codbod_output_x() != 5 || !packed_read_on()) return 0;
	const char *v = getenv("RECOMP_CODBOD_VIEW_KERNELS");
	return !v || !strcmp(v,"6") || !strcmp(v,"2");
}
static int material_capable(void) {
	if (!material_candidate()) return 0;
	exact_view_init();
	return exact_view_pipe[0] != NULL;
}

/* view_msl's own two fragment entrypoints, at a given output format (used for every view when VIEW_FAST
 * is off, on Vulkan (vk/view.frag, vk/view_depth.frag), and as the exact-format fallback when a baked
 * variant's compile fails): a cache keyed on the output format (view_fmts) */
static SDL_GPUGraphicsPipeline *view_pipeline_general(int from_depth, SDL_GPUTextureFormat fmt) {
	static SDL_GPUGraphicsPipeline *pipes[2][NVIEWFMT]; static SDL_GPUShader *fsg[2]; static int tried;
	int fi = view_fmt_index(fmt);
	if (fi < 0) {   /* no pipeline: view_render declines and the texture decodes from guest memory, slower but right */
		static int said; if (!said++) fprintf(stderr, "    gpu: no view pipeline for texture format %d (add it to view_fmts): those views go through guest memory\n", (int)fmt);
		return 0;
	}
	if (pipes[from_depth][fi]) return pipes[from_depth][fi];
	if (!tried) exact_view_init();
	SDL_GPUShader *vsh = view_vertex_shader();
	if (!vsh) return 0;
	if (!tried) {
		tried = 1;
		for (int k = 0; k < 2; k++) {
			const char *entry = k == 0 ? "main0_view" : "main0_view_depth";
			fsg[k] = builtin_shader(view_msl, entry, k == 0 ? vk_view_frag : vk_view_depth_frag, k == 0 ? sizeof vk_view_frag : sizeof vk_view_depth_frag, SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 1);
			if (!fsg[k]) fprintf(stderr, "    gpu: view shader (general) %s: %s\n", entry, SDL_GetError());
		}
	}
	if (!fsg[from_depth]) return 0;
	SDL_GPUGraphicsPipelineCreateInfo ci = {0};
	ci.vertex_shader = vsh; ci.fragment_shader = fsg[from_depth];
	ci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
	ci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL; ci.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
	ci.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
	ci.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
	SDL_GPUColorTargetDescription ctd = { .format = fmt };
	ci.target_info.num_color_targets = 1; ci.target_info.color_target_descriptions = &ctd;
	pipes[from_depth][fi] = SDL_CreateGPUGraphicsPipeline(gpu(), &ci);
	if (!pipes[from_depth][fi]) fprintf(stderr, "    gpu: view pipeline (general, fmt %d): %s\n", (int)fmt, SDL_GetError());
	return pipes[from_depth][fi];
}
static SDL_GPUGraphicsPipeline *identity_view_pipeline(SDL_GPUTextureFormat fmt) {
	static SDL_GPUGraphicsPipeline *pipes[NVIEWFMT];
	static int failed[NVIEWFMT];
	int fi = view_fmt_index(fmt);
	if (fi < 0) return 0;
	if (pipes[fi]) return pipes[fi];
	if (failed[fi]) return 0;
	SDL_GPUShader *vsh = view_vertex_shader();
	SDL_GPUShader *fsh = builtin_shader("", "", vk_view_identity_frag, sizeof vk_view_identity_frag, SDL_GPU_SHADERSTAGE_FRAGMENT, 1, 0);
	if (!vsh || !fsh) { if (fsh) SDL_ReleaseGPUShader(gpu(), fsh); failed[fi] = 1; return 0; }
	SDL_GPUGraphicsPipelineCreateInfo ci = {0};
	ci.vertex_shader = vsh; ci.fragment_shader = fsh;
	ci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
	ci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL; ci.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
	ci.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
	ci.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
	SDL_GPUColorTargetDescription ctd = { .format = fmt };
	ci.target_info.num_color_targets = 1; ci.target_info.color_target_descriptions = &ctd;
	pipes[fi] = SDL_CreateGPUGraphicsPipeline(gpu(), &ci);
	SDL_ReleaseGPUShader(gpu(), fsh);
	if (!pipes[fi]) {
		failed[fi] = 1;
		fprintf(stderr, "    gpu: view identity pipeline (fmt %d): %s\n", (int)fmt, SDL_GetError());
	}
	return pipes[fi];
}
/* one in-place substring replacement (0: `from` not found, buf unchanged); view_msl_variant's safety net --
 * every call site checks its expected match count and gives up on the baked shader, never a partial edit */
static int str_replace1(char *buf, size_t cap, const char *from, const char *to) {
	char *p = strstr(buf, from);
	if (!p) return 0;
	size_t flen = strlen(from), tlen = strlen(to), buflen = strlen(buf), taillen = buflen - (size_t)(p - buf) - flen;
	if (buflen - flen + tlen + 1 > cap) return 0;
	memmove(p + tlen, p + flen, taillen + 1);   /* +1: the NUL */
	memcpy(p, to, tlen);
	return 1;
}
static int str_replace_all(char *buf, size_t cap, const char *from, const char *to) { int n = 0; while (str_replace1(buf, cap, from, to)) n++; return n; }
/* view_msl's main0_view / main0_view_depth / srcpix, unchanged, with one view's ViewU baked in as a
 * `constant` global in place of the [[buffer(0)]] parameter (see the design comment above view_fast_on):
 * every occurrence of that parameter is removed from view_msl's own text by exact match (0 on any
 * mismatch: the caller falls back to the general, unbaked pipeline, byte-identical either way since it's
 * the same formula, just not constant-folded) */
static const char *view_msl_variant(const ViewU *u) {
	static char buf[8192];
	size_t n = strlen(view_msl);
	if (n + 1 > sizeof buf) return 0;
	memcpy(buf, view_msl, n + 1);
	if (!str_replace1(buf, sizeof buf, "constant ViewU &u, thread uint &sub", "thread uint &sub")) return 0;   /* srcpix's declaration (1) */
	if (str_replace_all(buf, sizeof buf, ", constant ViewU &u [[buffer(0)]]", "") != 2) return 0;               /* both entrypoints' parameter */
	if (str_replace_all(buf, sizeof buf, "(uint2(in.position.xy), u, sub)", "(uint2(in.position.xy), sub)") != 2) return 0;   /* both entrypoints' call into srcpix */
	/* one sample a pixel (every view but an MSAA depth surface's): srcpix and the struct as they were before ms_x/ms_y, so the
	 * text, and with it the library and pipeline this machine's archive keeps for it, is the same as before */
	const int ms = u->ms_x > 1 || u->ms_y > 1;
	if (!ms && !str_replace1(buf, sizeof buf, " / max(uint2(u.ms_x, u.ms_y), uint2(1u))", "")) return 0;
	char decl[384];
	if (ms) snprintf(decl, sizeof decl, "struct ViewU { uint off_bytes, tex_stride, tgt_stride, tex_bpp, tgt_bpp, mode, tgt_w, tgt_h; uint4 swz; uint scale, scale_y, ms_x, ms_y; };\n"
		"constant ViewU u = { %uu, %uu, %uu, %uu, %uu, %uu, %uu, %uu, uint4(%uu,%uu,%uu,%uu), %uu, %uu, %uu, %uu };\n",
		u->off_bytes, u->tex_stride, u->tgt_stride, u->tex_bpp, u->tgt_bpp, u->mode, u->tgt_w, u->tgt_h, u->swz[0], u->swz[1], u->swz[2], u->swz[3], u->scale, u->scale_y, u->ms_x, u->ms_y);
	else snprintf(decl, sizeof decl, "struct ViewU { uint off_bytes, tex_stride, tgt_stride, tex_bpp, tgt_bpp, mode, tgt_w, tgt_h; uint4 swz; uint scale, scale_y; };\n"
		"constant ViewU u = { %uu, %uu, %uu, %uu, %uu, %uu, %uu, %uu, uint4(%uu,%uu,%uu,%uu), %uu, %uu };\n",
		u->off_bytes, u->tex_stride, u->tgt_stride, u->tex_bpp, u->tgt_bpp, u->mode, u->tgt_w, u->tgt_h, u->swz[0], u->swz[1], u->swz[2], u->swz[3], u->scale, u->scale_y);
	if (!str_replace1(buf, sizeof buf, "struct ViewU { uint off_bytes, tex_stride, tgt_stride, tex_bpp, tgt_bpp, mode, tgt_w, tgt_h; uint4 swz; uint scale, scale_y, ms_x, ms_y; };\n", decl)) return 0;
	return buf;
}
static uint64_t view_variant_hash(int from_depth, const ViewU *u) {
	uint64_t h = 1469598103934665603ULL;   /* FNV-1a over every field view_msl_variant bakes, plus vfmt and from_depth (view_format/view_pipeline_general's key) */
	uint32_t vals[14] = { (uint32_t)from_depth, (uint32_t)u->vfmt, u->mode, u->scale, u->off_bytes, u->tex_stride, u->tgt_stride, u->tex_bpp, u->tgt_bpp, u->tgt_w, u->tgt_h, u->scale_y, u->ms_x, u->ms_y };
	for (int i = 0; i < 14; i++) { h ^= vals[i]; h *= 1099511628211ULL; }
	for (int i = 0; i < 4; i++) { h ^= u->swz[i]; h *= 1099511628211ULL; }
	return h;
}
typedef struct ViewVariant { uint64_t key, used; SDL_GPUShader *fs; SDL_GPUGraphicsPipeline *pipe; int pending; } ViewVariant;   /* pending: a build worker is making fs/pipe */
#define MAXVIEWVARIANT 256   /* Killzone's level uses ~36 a frame at one render scale; menus, other scales and other games' views on top */
static ViewVariant view_variants[MAXVIEWVARIANT]; static int nview_variants; static uint64_t view_variant_clock;
/* evicted variants' shaders and pipelines: released at the end of the batch_flush that may still bind them (batch_flush, below) */
static struct { SDL_GPUShader *fs; SDL_GPUGraphicsPipeline *pipe; } view_released[MAXVIEWVARIANT]; static int nview_released;
static void view_released_free(void) {
	for (int i = 0; i < nview_released; i++) { if (view_released[i].pipe) SDL_ReleaseGPUGraphicsPipeline(gpu(), view_released[i].pipe); if (view_released[i].fs) SDL_ReleaseGPUShader(gpu(), view_released[i].fs); }
	nview_released = 0;
}
static void view_variant_build(ViewJob *j) {   /* on a build worker or the render thread: the shader and pipeline, then the slot is final */
	SDL_GPUShaderCreateInfo ci = {0};
	ci.code = (const Uint8 *)j->src; ci.code_size = strlen(j->src) + 1; ci.format = SDL_GPU_SHADERFORMAT_MSL;
	ci.entrypoint = j->entry; ci.stage = SDL_GPU_SHADERSTAGE_FRAGMENT; ci.num_samplers = 1; ci.num_uniform_buffers = 0;
#ifdef RECOMP_MTL_ARCHIVE
	/* this machine's archive: the variant's library when it has kept one (no compile at all), else the MSL, its library kept
	 * by its first pipeline; and the pipeline archived. Cold, each was a compile on the OS's shared compiler, queued behind
	 * whatever it had: 557 a session, ready in 0.4 s at the median and 14 s at the worst (2026-10-25) */
	MslLib lib = {0}; uint64_t fkey = 0;
	if (mtl_archive_on && !getenv("RECOMP_GPU_VIEW_COLD")) {
		const uint64_t k = text_key(j->src, j->entry);
		if (text_lib_get(k, &lib)) { ci.code = lib.air; ci.code_size = lib.n; ci.entrypoint = lib.entry; ci.format = SDL_GPU_SHADERFORMAT_METALLIB; }
		else fkey = k;
	}
	SDL_GPUShader *fs = SDL_CreateGPUShader(gpu(), &ci);
	if (fs && lib.air) __atomic_add_fetch(&n_view_libs, 1, __ATOMIC_RELAXED);
	if (!fs && lib.air) { ci.code = (const Uint8 *)j->src; ci.code_size = strlen(j->src) + 1; ci.format = SDL_GPU_SHADERFORMAT_MSL; ci.entrypoint = j->entry; fs = SDL_CreateGPUShader(gpu(), &ci); fkey = text_key(j->src, j->entry); }
	free(lib.air);
#else
	SDL_GPUShader *fs = SDL_CreateGPUShader(gpu(), &ci);
#endif
	SDL_GPUGraphicsPipeline *pipe = 0;
	if (!fs) fprintf(stderr, "    gpu: view shader (baked): %s\n", SDL_GetError());
	else {
		SDL_GPUGraphicsPipelineCreateInfo ci2 = {0};
		ci2.vertex_shader = j->vsh; ci2.fragment_shader = fs;
		ci2.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
		ci2.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL; ci2.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
		ci2.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
		ci2.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
		SDL_GPUColorTargetDescription ctd = { .format = (SDL_GPUTextureFormat)j->fmt };
		ci2.target_info.num_color_targets = 1; ci2.target_info.color_target_descriptions = &ctd;
#ifdef RECOMP_MTL_ARCHIVE
		if (mtl_archive_on) mtl_archive_want(1, 0, fkey);
#endif
		pipe = SDL_CreateGPUGraphicsPipeline(gpu(), &ci2);
#ifdef RECOMP_MTL_ARCHIVE
		if (mtl_archive_on) mtl_archive_want_clear();
#endif
		if (!pipe) { fprintf(stderr, "    gpu: view pipeline (baked): %s\n", SDL_GetError()); SDL_ReleaseGPUShader(gpu(), fs); fs = 0; }
	}
	if (hitch_log() && us_now() - j->t0 > 2000) fprintf(stderr, "    gpu hitch: view variant ready in %.2f ms%s\n", (us_now() - j->t0) / 1e3, j->slot->pending ? " (built by a worker)" : "");
	free(j->src); j->src = 0;
	j->slot->fs = fs; j->slot->pipe = pipe;
	__atomic_store_n(&j->slot->pending, 0, __ATOMIC_RELEASE);
}
/* the pipeline view_pass binds: a cached baked variant (from_depth/vfmt/u's addressing all literal, *baked
 * set so the caller skips the uniform push -- the shader doesn't declare that buffer any more), or, with
 * VIEW_FAST off or any step of building a variant failing, view_pipeline_general at the correct format */
/* A variant missing from the cache was built here, on the render thread, inside the frame: a burst of new views (a menu
 * opening, a new area, a first run of a new binary -- Metal's shader cache cold) stalled the game for seconds, ~60 ms a cold
 * compile. And once the cache was full, a view asked for inside batch_flush (where view passes run) was compiled and thrown
 * away, every frame: Killzone's level rebuilt its ~36 views each frame, 1.4 ms warm and seconds cold (2026-10-19). Now a miss
 * takes a slot at once (evicting the least recently used built one; its pipeline is released after the flush that may still
 * bind it), the build goes to a worker (gpu_async), and the general pipeline -- the same formula, unbaked -- draws meanwhile. */
static SDL_GPUGraphicsPipeline *view_pipeline_for(int from_depth, const ViewU *u, int *baked) {
	*baked = 0;
	SDL_GPUTextureFormat fmt = (SDL_GPUTextureFormat)u->vfmt;
	if (!view_fast_on() || !(SDL_GetGPUShaderFormats(gpu()) & SDL_GPU_SHADERFORMAT_MSL)) return view_pipeline_general(from_depth, fmt);   /* baked variants are MSL text: Vulkan takes the general pipeline */
	uint64_t key = view_variant_hash(from_depth, u);
	for (int i = 0; i < nview_variants; i++) if (view_variants[i].key == key) {
		ViewVariant *v = &view_variants[i]; v->used = ++view_variant_clock;
		if (__atomic_load_n(&v->pending, __ATOMIC_ACQUIRE) || !v->pipe) return view_pipeline_general(from_depth, fmt);   /* building, or its build failed */
		*baked = 1; return v->pipe;
	}
	const char *src = view_msl_variant(u);
	if (!src) return view_pipeline_general(from_depth, fmt);
	SDL_GPUShader *vsh = view_vertex_shader();
	if (!vsh) return view_pipeline_general(from_depth, fmt);
	ViewVariant *slot = 0;
	static int cap = -1; if (cap < 0) { const char *e = getenv("RECOMP_GPU_VIEW_VARIANTS"); cap = e && atoi(e) > 0 && atoi(e) < MAXVIEWVARIANT ? atoi(e) : MAXVIEWVARIANT; }   /* (a smaller cache to test the eviction paths) */
	if (nview_variants < cap) slot = &view_variants[nview_variants++];
	else {
		for (int i = 0; i < nview_variants; i++) if (!__atomic_load_n(&view_variants[i].pending, __ATOMIC_ACQUIRE) && (!slot || view_variants[i].used < slot->used)) slot = &view_variants[i];
		if (!slot || nview_released == MAXVIEWVARIANT) return view_pipeline_general(from_depth, fmt);   /* (every slot building, or the release list full: next time) */
		view_released[nview_released].fs = slot->fs; view_released[nview_released].pipe = slot->pipe; nview_released++;
		slot->fs = 0; slot->pipe = 0;
		if (!batch_flushing) batch_flush("view variant released");   /* (inside a flush: released at its end) */
	}
	slot->key = key; slot->used = ++view_variant_clock; slot->fs = 0; slot->pipe = 0;
	ViewJob vj = { slot, 0, from_depth ? "main0_view_depth" : "main0_view", vsh, (int)fmt, us_now() };
	{	/* RECOMP_GPU_VIEW_COLD=1 (measurement): a unique comment on each variant's text, so Metal's shader cache never has it -- every build a cold compile */
		static int cold = -1; if (cold < 0) cold = getenv("RECOMP_GPU_VIEW_COLD") != 0;
		static unsigned nonce; size_t n = strlen(src) + 64; vj.src = malloc(n);
		if (!vj.src) return view_pipeline_general(from_depth, fmt);
		if (cold) snprintf(vj.src, n, "// cold %u %llu\n%s", ++nonce, (unsigned long long)us_now(), src); else memcpy(vj.src, src, strlen(src) + 1);
	}
	if (gpu_async()) {
		BuildJob bj; memset(&bj, 0, sizeof bj); bj.is_pipe = 2; bj.vj = vj;
		__atomic_store_n(&slot->pending, 1, __ATOMIC_RELEASE);
		if (build_enqueue(&bj)) return view_pipeline_general(from_depth, fmt);
		__atomic_store_n(&slot->pending, 0, __ATOMIC_RELEASE);   /* (no worker: built here) */
	}
	view_variant_build(&vj);
	if (!slot->pipe) return view_pipeline_general(from_depth, fmt);
	*baked = 1;
	return slot->pipe;
}
#define MAXVIEW 32
static TexEntry views[MAXVIEW]; static int nviews;
static void views_release_samplers(void) { for (int i = 0; i < nviews; i++) tex_release_samplers(&views[i]); }
static int no_views(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_GPU_NO_VIEWS") != 0; return v; }   /* RECOMP_GPU_NO_VIEWS=1: the guest-memory path for every render-target read (an A/B check) */
/* view_depth.frag emits (q,q,q,1) with q = code / 65535 for D16.
 * RGBA16 UNORM stores all 65536 codes in every lane, including the replicated
 * G/B reads. Never reduce the precision of X8U24 depths. */
static int compact_d16_atlas(void) {
	static int available = -1;
	if (available < 0) {
		const char *title = getenv("RECOMP_TITLE");
		const char *option = getenv("RECOMP_CODBOD_COMPACT_ATLAS");
		const SDL_GPUTextureFormat fmt = SDL_GPU_TEXTUREFORMAT_R16G16B16A16_UNORM;
		available = title && !strcmp(title, "PCSB00232") && view_fast_on() &&
		    (!option || atoi(option)) && (SDL_GetGPUShaderFormats(gpu()) & SDL_GPU_SHADERFORMAT_SPIRV) &&
		    SDL_GPUTextureSupportsFormat(gpu(), fmt, SDL_GPU_TEXTURETYPE_2D,
		        SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER) &&
		    view_pipeline_general(1, fmt);
		if (available) fprintf(stderr, "    gpu: D16 atlas RGBA16_UNORM fallback available\n");
	}
	return available;
}
static int codbod_spot_resolve(uint32_t hash, uint32_t address) {
	return (hash == 0xb476beb9u && RD32(address + 8) == 727) ||
	       (hash == 0x5c39045du && RD32(address + 8) == 663);
}

/* Only these shader / sampler pairs gather component 0 exclusively
 * (usse_spirv.c, OpImageGather). The forward shader also samples other
 * units as RGBA. A new consumer must keep the replicated depth view. */
static int cascade_red_view(uint32_t prog, int unit) {
	static int supported = -1;
	if (!supported) return 0;
	const UsseProgram *fp = prog ? usse_get(prog) : NULL;
	const uint32_t hash = fp ? usse_program_hash(fp) : 0;
	const int resolve = unit == 1 && (hash == CODBOD_CASCADE_SHADOW_RESOLVE_HASH ||
	    codbod_spot_resolve(hash, prog));
	const int forward = unit == 6 && fp && usse_spirv_codbod_forward_ldst(fp);
	if (!resolve && !forward) {
		/* If the title also samples other components, keep one compatible
		 * view. Alternating formats would recreate the atlas every frame. */
		fprintf(stderr, "    gpu: mixed D16 atlas consumers, retaining RGBA16_UNORM\n");
		supported = 0;
		return 0;
	}
	if (supported < 0) {
		const char *option = getenv("RECOMP_CODBOD_SCALAR_ATLAS");
		const SDL_GPUTextureFormat fmt = SDL_GPU_TEXTUREFORMAT_R16_UNORM;
		supported = (!option || atoi(option)) &&
		    SDL_GPUTextureSupportsFormat(gpu(), fmt, SDL_GPU_TEXTURETYPE_2D,
		        SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER) &&
		    view_pipeline_general(1, fmt);
		if (supported) fprintf(stderr, "    gpu: D16 cascade gather R16_UNORM\n");
	}
	return supported;
}
static int depth_view_off(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_GPU_DEPTH_VIEW"); v = e && e[0] == '0' && !e[1]; } return v; }   /* INSTR-38 (supersedes INSTR-37's opt-in): the 24-bit (X8U24) depth view is the DEFAULT again — the census proved the guest bytes a decline would read are an all-zero constant no GPU producer refreshes (report/instr38/depth-provenance.md: min 0 max 0 distinct 1 of 417792, gpu_newer 1, 4577 serves). RECOMP_GPU_DEPTH_VIEW=0 declines the view to the guest decode — the A/B arm that reproduces the INSTR-37 look. D16 views keep their own path. The view's quantiser carries INSTR-38's exact lattice recovery (tools/instr38/quant_check.py: the shipped +0.5 bias overshot 25 % of the lattice). */
static int depth_guest_hash_on(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_GPU_DEPTH_GUEST_HASH") != 0; return v; }   /* INSTR-38 CREATE-TOOL 8.1: census the guest depth bytes a declined X8U24 texture would read */
/* a four-component target of any swizzle (U8x4, F16x4): its GPU texture holds the colour as drawn (r, g, b, a), its memory
 * the components in the order gfx_soft.c's target_write_of stores for the swizzle (component i = colour enc[s][i]: ABGR,
 * ARGB, RGBA, BGRA), and the texture's selectors index that memory, so the view's selectors are the two composed. ABGR
 * alone had a view before: every other swizzle took the guest-memory path, a synchronous download per read (WipEout
 * 2048's 480x272 ARGB target, every frame) */
static void view_swz_stored(uint32_t tgt_fmt, uint32_t swz[4]) {
	static const uint8_t enc[4][4] = { {0,1,2,3}, {2,1,0,3}, {3,2,1,0}, {3,0,1,2} };
	const uint8_t *e = enc[(tgt_fmt >> 20) & 3];
	for (int k = 0; k < 4; k++) if (swz[k] < 4) swz[k] = e[swz[k]];
}
/* which decode the view shader runs for a target's format read by a texture's base format (-1: none known); tex_bpp: the texture's bytes per texel */
static int view_mode(uint32_t tgt_fmt, const GfxTexture *tex, uint32_t *tex_bpp, uint32_t swz[4]) {
	uint32_t tb = tgt_fmt & 0xF1800000u, xb = tex->format & 0xff000000u, sw = (tex->format >> 12) & 7;
	*tex_bpp = 4;
	/* gfx_soft.c's apply_swizzle, as component selectors: four-component formats permute, one-component
	 * formats (U8) place the one value; the HDR packed formats take none */
	static const uint8_t sw4[8][4] = { {0,1,2,3}, {2,1,0,3}, {3,2,1,0}, {1,2,3,0}, {0,1,2,5}, {2,1,0,5}, {3,2,1,5}, {1,2,3,5} };
	static const uint8_t sw1[8][4] = { {0,4,4,5}, {0,4,4,4}, {0,5,5,5}, {0,0,0,0}, {0,0,0,4}, {0,0,0,5}, {4,4,4,0}, {5,5,5,0} };
	int ncomp = xb == 0x0c000000u || xb == 0x0d000000u || xb == 0x1b000000u ? 4 : xb == 0x00000000u || xb == 0x12000000u || xb == 0x09000000u || xb == 0x0a000000u ? 1 : 0;
	for (int k = 0; k < 4; k++) swz[k] = ncomp == 4 ? sw4[sw][k] : ncomp == 1 ? sw1[sw][k] : (uint32_t)k;
	switch (tb) {
	case 0x80800000u: *tex_bpp = 1; return xb == 0x00000000u ? 5 : -1;                          /* U8 as U8 */
	case 0xB0800000u: *tex_bpp = 2; if (xb != 0x07000000u) return -1;                         /* U8U8 as U8U8: the RGBA8 target's r, g (gfx_soft.c stores R in the
	                                                                                               * low byte and decodes it from there); Killzone's 384x384 depth-pair
	                                                                                               * target, sampled by ~40 draws a frame, came down every frame */
		swz[0] = 0; swz[1] = 1; swz[2] = 4; swz[3] = 5; return 0;
	case 0x40800000u: *tex_bpp = 2; return xb == 0x09000000u ? 6 : -1;                          /* U16 as U16, S16 as S16 (an F32 target: target_kind): one channel at
	                                                                                               * full precision. LittleBigPlanet samples its 768x768 U16 shadow
	                                                                                               * atlas as 384x384 tiles, three downloads a frame */
	case 0x20800000u: *tex_bpp = 2; return xb == 0x0a000000u ? 6 : -1;
	case 0x10000000u: *tex_bpp = 3; if (xb != 0x98000000u) return -1;                         /* U8U8U8 as U8U8U8: the colour, its two byte orders composed
	                                                                                               * (BGR: R lowest, RGB: B lowest; a texture's other SWIZZLE3 modes read as
	                                                                                               * BGR). LittleBigPlanet's 960x544 one came down every time it was read */
		{ const int flip = (((tgt_fmt >> 20) & 3) == 1) != (sw == 1); swz[0] = flip ? 2u : 0u; swz[1] = 1; swz[2] = flip ? 0u : 2u; swz[3] = 5; }
		return 0;
	case 0x10800000u: return xb == 0x12000000u ? 6 : -1;                                        /* F32 as F32 (mode 5's decode at full precision: Uncharted's
	                                                                                               * shadow mask went through guest memory, its lighting read
	                                                                                               * it at 1x and every lit silhouette got a 1x-pixel halo) */
	case 0x01000000u: *tex_bpp = 8; if (xb != 0x1b000000u) return -1;                         /* F16F16F16F16 as F16F16F16F16 */
		view_swz_stored(tgt_fmt, swz); return 0;
	case 0x21000000u: return xb == 0x1a000000u ? 1 : -1;                                        /* F11F11F10 as F11F11F10 */
	case 0x41000000u: return xb == 0x9a000000u ? 2 : -1;                                        /* U2F10F10F10 as U2F10F10F10 */
	case 0x11000000u: return xb == 0x0c000000u ? 3 : xb == 0x0d000000u ? 4 : -1;                /* F32F32 as U8U8U8U8 / S8S8S8S8 bytes */
	case 0x00000000u:                                                                          /* U8U8U8U8 as U8U8U8U8 (a sub-rectangle; the exact case binds the target itself) */
		if (xb != 0x0c000000u) return -1;
		view_swz_stored(tgt_fmt, swz); return 0;
	}
	return -1;
}
/* the texture's addressing of the target's memory as a source-pixel mapping (ViewU), or 0 when the layouts don't line up */
static int view_mapping(uint32_t tgt_addr, uint32_t tgt_stride, uint32_t tgt_w, uint32_t tgt_h, int tgt_type, uint32_t tgt_bpp, const GfxTexture *tex, uint32_t tex_bpp, int sx, int sy, ViewU *u, int past_end) {   /* sx, sy: the source's scale; past_end: the texture may run on past the target (the shader repeats its last row) */
	int layout = (tex->u_mode >> 4) & 3;
	if (gfx_texture_levels(tex) != 1) return 0;   /* a mip chain past the view's own level isn't the target's */
	uint32_t swz[4]; memcpy(swz, u->swz, sizeof swz);   /* set by view_mode before this */
	*u = (ViewU){ tex->data - tgt_addr, 0, tgt_stride, tex_bpp, tgt_bpp, 0, tgt_w, tgt_h, { swz[0], swz[1], swz[2], swz[3] }, (uint32_t)sx, (uint32_t)sy, 0, 0 };
	if (layout == 0 && tgt_type == 0) {   /* linear rows over linear rows, at any offset and stride */
		u->tex_stride = (tex->format & 0xfff) ? (tex->format & 0xfff) : ((tex->width + 7u) & ~7u);
		uint64_t end = (uint64_t)u->off_bytes + ((uint64_t)(tex->height - 1) * u->tex_stride + tex->width) * tex_bpp;
		if (!past_end && end > (uint64_t)tgt_stride * tgt_h * tgt_bpp + tgt_bpp) return 0;
        if (cod_fract(sx) || cod_fract(sy)) {
            /* The shader walks complete words in physical rows. The two
             * material words of one RAW texel must never be resampled
             * separately. Validate the original byte span above first. */
            if (!tgt_stride || !tgt_bpp || !tex_bpp) return 0;
            const uint32_t first=u->off_bytes/tgt_bpp;
            const uint32_t row=cod_edge(sx,tgt_stride,COD_X);
            const uint32_t px=cod_edge(sx,first%tgt_stride,COD_X);
            const uint32_t py=cod_edge(sy,first/tgt_stride,COD_Y);
            u->off_bytes=(py*row+px)*tgt_bpp+u->off_bytes%tgt_bpp;
            u->tex_stride=u->tex_stride*tex_bpp==tgt_stride*tgt_bpp ? row*tgt_bpp/tex_bpp :
                          cod_edge(sx,u->tex_stride,COD_X);
            u->tgt_stride=row;
            u->tgt_w=cod_edge(sx,tgt_w,COD_X);
            u->tgt_h=cod_edge(sy,tgt_h,COD_Y);
            u->scale=u->scale_y=1;
        }
        return 1;   /* +1 pixel: a byte view at +4 of an F32F32 target ends one word past it (the shader clamps that read) */
	}
	if (cod_fract(sx) || cod_fract(sy)) return 0; /* No virtual tiling for byte aliases. */
    if (u->off_bytes || tex->height > tgt_h || tex_bpp != tgt_bpp) return 0;
	if (layout == 2 && tgt_type == 1 && ((tex->width + 31u) & ~31u) == tgt_stride) { u->tex_stride = tgt_stride; return 1; }   /* the same 32x32 tiling (the target's width here is its stride, a whole number of tiles): identity */
	if (layout == 1 && tgt_type == 2 && tex->width == tgt_w) { u->tex_stride = tgt_stride; return 1; }   /* the same Morton order over the same square */
	return 0;
}
/* A recurring scene view alternates formats. Retain the allocations in
 * the existing bounded LRU, but invalidate the old interpretation on each
 * switch. The next use must decode the current source, even at equal gen. */
/* The X8U24 conversion in view_depth.frag writes (q,q,q,1). This ONE
 * nearest sampler only reads R (private register 4). Its G/B/A results,
 * registers 5..7, are dead even along either gamma branch. Keep exactly
 * the same 32-bit q, mapping, generation, draw order and depth source.
 * Other programs, samplers and optional stored-depth reads need RGBA. */
static int scalar_scene_z24_on(void) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *v = getenv("RECOMP_CODBOD_SCALAR_Z24");
		enabled = compact_game_streams() && (!v || !strcmp(v, "1")) && view_fast_on();
	}
	return enabled;
}
static int scalar_scene_z24(const GfxTexture *tex, uint32_t prog, int unit) {
	if (!prog || unit != 0 || tex->format != 0x15000400u || tex->width != 720 ||
	    tex->height != 408 || tex->u_mode != 2 || tex->min_filter || tex->mag_filter ||
	    !scalar_scene_z24_on() || RD32(prog + 8) != 339) return 0;
	const UsseProgram *fp = usse_get(prog);
	int words = 0;
	if (!fp || usse_program_hash(fp) != 0xf3934431u ||
	    usse_primary_signature(fp, &words) != UINT64_C(0x0675d16131f9bd8b) ||
	    words != 8) return 0;
	const SDL_GPUTextureFormat fmt = SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
	return (SDL_GetGPUShaderFormats(gpu()) & SDL_GPU_SHADERFORMAT_SPIRV) &&
	       view_format_supported(fmt) && view_pipeline_general(1, fmt);
}

/* The four audited modules only gather R from this slot. The depth
 * shader still emits q = code / 65535 at F32 precision. Pair the shader
 * fingerprint with the guest consumer and exact binding. Unknowns use
 * the original conversion, including other readers in the same frame. */
static int scalar_atlas_on(void) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *v = getenv("RECOMP_CODBOD_SCALAR_D16");
		enabled = 0;
		if (compact_game_streams() && (!v || !strcmp(v, "1")) && view_fast_on())
			enabled = exact_view_backend();
	}
	return enabled;
}
static int scalar_atlas_module(int unit, int slot, int nsmp, int fetch, int nldst, uint64_t spv) {
	if (nldst) return 0;
	if (unit == 1 && slot == 0 && nsmp == 2 && fetch == 1) {
		if (spv == UINT64_C(0xa291bfb67ffdb19f)) return 2;
		if (spv == UINT64_C(0xc4df23818e7b5e23)) return 3;
		if (spv == UINT64_C(0xd822ed19f37009e1)) return 4;
	}
	if (unit == 6 && slot == 1 && nsmp == 7 && !fetch && spv == UINT64_C(0xefa1c49a92e4b7ca)) return 5;
	return 0;
}
static int scalar_atlas_reader(uint32_t prog, int unit, int module) {
	if (!prog || !scalar_atlas_on()) return 0;
	const UsseProgram *fp = usse_get(prog);
	if (!fp) return 0;
	const uint32_t hash = usse_program_hash(fp);
	if (unit == 1) {
		if (!((module == 2 && hash == CODBOD_CASCADE_SHADOW_RESOLVE_HASH) ||
		      (module == 3 && hash == 0xb476beb9u && codbod_spot_resolve(hash, prog)) ||
		      (module == 4 && hash == 0x5c39045du && codbod_spot_resolve(hash, prog)))) return 0;
	} else if (unit != 6 || module != 5 || hash != 0xd22eba5eu || !usse_spirv_codbod_forward_ldst(fp)) return 0;
	const SDL_GPUTextureFormat fmt = SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
	return view_format_supported(fmt) && view_pipeline_general(1, fmt);
}

static int retain_scene_view_formats(const GfxTexture *tex) {
	/* Keep D16 aliases live across slots of one draw. At 3x, a red-only
	 * read can precede the first mixed reader that selects RGBA16. */
	if (tex->format == 0x09000400u && tex->width == 1024 && tex->height == 1024 &&
	    codbod_stream_family()) return 1;
	/* A different unit can sample the wide alias in this very draw.
	 * Retain its handle even if the general format cache is disabled. */
	if (tex->format == 0x15000400u && tex->width == 720 && tex->height == 408 &&
	    ((tex->u_mode >> 4) & 3) == 0 && scalar_scene_z24_on()) return 1;
	/* A single draw can bind a packed material both filtered and nearest.
	 * They can have different GPU formats. Keep the first texture alive
	 * while preparing the second slot, before the draw enters the batch. */
	if (tex->width == 1440 && tex->height == 408 && codbod_stream_family()) return 1;
	/* A nearest bind can also precede a filtered bind of the cropped
	 * HDR texture. Neither may release a sibling slot during one draw. */
	if (tex->width == 720 && tex->height == 408 && tex->format == 0x0c010400u &&
		((tex->u_mode >> 4) & 3) == 0 && codbod_stream_family()) return 1;
	if (tex->width != 720 || tex->height != 408 || !codbod_lighting_roles_enabled()) return 0;
	static int enabled = -1;
	if (enabled < 0) {
		const char *v = getenv("RECOMP_CODBOD_VIEW_FORMAT_CACHE");
		enabled = v && !strcmp(v, "1");
		fprintf(stderr, "CoD view format cache: %d\n", enabled);
	}
	return enabled;
}

static TexEntry *view_entry(const GfxTexture *tex, SDL_GPUTextureFormat vfmt, int sx, int sy) {   /* sx, sy: its source's scale */   /* the view's own texture object (vfmt: RGBA32F unless RECOMP_GPU_VIEW_FAST narrowed it; the texture's size), LRU */
	int layout = (tex->u_mode >> 4) & 3;
	/* Find the requested view and invalidate competing interpretations
	 * in one walk. A retained hit cannot stop early: a later slot may
	 * still refer to the same guest address in the alternate format. */
	const int retain = retain_scene_view_formats(tex);
	TexEntry *hit = NULL;
	for (int i = 0; i < nviews; i++) {
		TexEntry *v = &views[i];
		if (v->addr != tex->data || v->format != tex->format ||
		    v->width != tex->width || v->height != tex->height ||
		    v->layout != layout || v->sx != sx || v->sy != sy || v->levels > 1) continue;
		if (retain && v->vfmt != vfmt) {
			v->view_src = NULL;
			continue;
		}
		if (!hit) hit = v;
		if (!retain) break;
	}
	if (hit) {
		TexEntry *v = hit;
		v->used = ++tex_clock;
		if (!v->tex || v->vfmt != vfmt) {   /* the same texture now decodes to another format (a depth <-> colour swap over the same memory, or narrow <-> RGBA32F as filtering turns on/off): recreate it */
			if (v->tex) {
				batch_retire(v->tex, "view format changed");
				SDL_ReleaseGPUTexture(gpu(), v->tex);
			}
			v->tex = 0;
			v->view_src = 0;
			SDL_GPUTextureCreateInfo tci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = vfmt, .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
				.width = TSX(v, tex->width), .height = TSY(v, tex->height), .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
			v->tex = SDL_CreateGPUTexture(gpu(), &tci); v->vfmt = vfmt;
		}
		return v;
	}
	TexEntry *v;
	if (nviews < MAXVIEW) v = &views[nviews++];
	else { v = &views[0]; for (int i = 1; i < MAXVIEW; i++) if (views[i].used < v->used) v = &views[i];
		batch_retire(v->tex, "view released");
		if (v->tex) SDL_ReleaseGPUTexture(gpu(), v->tex);
		for (int a = 0; a < 4; a++) for (int b = 0; b < 2; b++) for (int c = 0; c < 3; c++) for (int d = 0; d < 3; d++) if (v->samp[a][b][c][d]) SDL_ReleaseGPUSampler(gpu(), v->samp[a][b][c][d]); }
	memset(v, 0, sizeof *v); v->addr = tex->data; v->format = tex->format; v->width = tex->width; v->height = tex->height; v->layout = layout; v->used = ++tex_clock; v->vfmt = vfmt; v->sx = (uint8_t)sx; v->sy = (uint8_t)sy;
	SDL_GPUTextureCreateInfo tci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = vfmt, .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
		.width = TSX(v, tex->width), .height = TSY(v, tex->height), .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };   /* the target's scale: a view is the target's pixels */
	v->tex = SDL_CreateGPUTexture(gpu(), &tci);
	return v;
}
static int view_render(TexEntry *v, SDL_GPUTexture *src, int from_depth, const ViewU *u) {
	if (!v || !v->tex || !src) return 0;
	if (!from_depth && (u->copy_view || u->blit_view)) {
		uint64_t tc0 = us_now();
		const uint32_t cw = TSX(v, v->width), ch = TSY(v, v->height);
		if (u->copy_view && trace_sync()) fprintf(stderr, "gpu trace: view copy %ux%u\n", cw, ch);
		if (!u->copy_view && trace_sync()) fprintf(stderr, "gpu trace: view blit %ux%u\n", cw, ch);
		int queued = batch_add_view(v->tex, src, 0, u, cw, ch);
		if (queued < 0) return 0;
		if (!queued) {
			SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
			if (!cmd) return 0;
			if (u->copy_view) {
				SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
				SDL_GPUTextureLocation sl = { .texture = src, .x = 0, .y = 0 };
				SDL_GPUTextureLocation dl = { .texture = v->tex, .x = 0, .y = 0 };
				SDL_CopyGPUTextureToTexture(cp, &sl, &dl, cw, ch, 1, false);
				SDL_EndGPUCopyPass(cp);
			} else {
				SDL_GPUBlitInfo bl = { .source = { .texture = src, .x = 0, .y = 0, .w = (Uint32)cw, .h = (Uint32)ch },
				    .destination = { .texture = v->tex, .x = 0, .y = 0, .w = (Uint32)cw, .h = (Uint32)ch },
				    .load_op = SDL_GPU_LOADOP_DONT_CARE, .filter = SDL_GPU_FILTER_NEAREST };
				SDL_BlitGPUTexture(cmd, &bl);
			}
			if (!SDL_SubmitGPUCommandBuffer(cmd)) return 0;
		}
		t_view += us_now() - tc0;
		return 1;
	}
	SDL_GPUGraphicsPipeline *pipe = view_pipeline_general(from_depth, (SDL_GPUTextureFormat)u->vfmt);   /* the pass may bind a baked variant instead (view_pipeline_for); this one must exist on any backend */
	if (!pipe || !nearest_sampler()) return 0;
	ViewU mapped;
	if (exact_view_pipe[!!from_depth] && !u->exact_view) {
		mapped = *u;
		const uint32_t w = TSX(v,v->width), h = TSY(v,v->height);
		mapped.exact_view = from_depth ? shadow_view_exact(u, w, h) : material_view_exact(u, w, h);
		u = &mapped;
	}
	uint64_t t0 = us_now();
	/* the pass goes into the consuming scene's command buffer (batch_add_view): at its head when its
	 * source is another scene's target (nothing pending writes it, nothing pending sampled this view),
	 * else in draw order, where it sees what the pending draws drew (the scene's own target or depth)
	 * and the draws before it still sample the view as it was -- each was a flush, 19 a frame on Unit
	 * 13's level (bloom pyramid, lighting). RECOMP_GPU_VIEW_HOIST=0: as before, its own command
	 * buffer when no draw is pending (8 a frame there), in draw order otherwise */
	int queued = batch_add_view(v->tex, src, from_depth, u, 0, 0);
	if (queued < 0) return 0;
	if (!queued) {
		SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
		if (!cmd) return 0;
		if (!view_pass(cmd, v->tex, src, from_depth, u)) {
			SDL_CancelGPUCommandBuffer(cmd);
			return 0;
		}
		if (!SDL_SubmitGPUCommandBuffer(cmd)) return 0;
	}
	t_view += us_now() - t0;
	return 1;
}
/* A mipmapped texture whose every level is a GPU colour target: level 0 rows of one, each other level a whole one at the chain's
 * address. Killzone's streak strip is one: the bottom 384x64 of its sRGB 384x192 target, with the four levels its own
 * sceGxmTransferDownscale chain makes (GPU targets since gfx_gpu_transfer_downscale). The guest-memory path below downloaded all
 * five every frame; this copies them into one mipmapped texture on the GPU, again only when one of them has new content. At the
 * targets' render scale (a level is its target's own texels). 0: not that shape, so the paths below take it. */
static TexEntry *mip_view(const GfxTexture *tex, TargetEntry *best, SDL_GPUTexture *l0, uint64_t l0gen) {   /* l0: level 0 from this texture of best's instead (its snapshot), l0gen its generation */
	const int n = gfx_texture_levels(tex);
	if (n < 2 || n > 16 || ((tex->u_mode >> 4) & 3) != 0 || (tex->format & 0xfff) || (tex->format & 0x9F007000u) != 0x0c000000u) return 0;   /* a linear U8U8U8U8 (ABGR) chain at its natural stride, by the texel format's own bits (31, 24-28, 12-14): Killzone samples the strip with a LOD bias and linear mips too (bits 15-23) */
	if (best->kind != TK_U8 && best->kind != TK_U8S) return 0;
	TargetEntry *lv[16]; uint32_t x0 = 0, y0 = 0; uint64_t sig = 1469598103934665603ULL;
	for (int l = 0; l < n; l++) {
		GfxTexture x; gfx_texture_level(tex, l, &x);
		TargetEntry *t = l ? 0 : best;
		for (int i = 0; l && i < ntargets; i++) { TargetEntry *c = &targets[i]; if (c->color && c->addr == x.data && c->width == x.width && c->height == x.height && (!t || c->gen > t->gen)) t = c; }
		if (!t || cod_fract(t->sx) || cod_fract(t->sy) || t->kind != best->kind || t->sx != best->sx || t->sy != best->sy || t->type != 0 || (scene_open && t == scene_entry && !(l == 0 && l0))) return 0;
		if (l == 0) {   /* the texture's rows inside its target, at the target's pitch */
			const uint32_t pitch = 4u * t->width, off = x.data - t->addr;
			if (x.data < t->addr || off % 4u || ((x.width + 7u) & ~7u) != t->width) return 0;
			x0 = off % pitch / 4u; y0 = off / pitch;
			if (x0 + x.width > t->width || y0 + x.height > t->height) return 0;
		}
		lv[l] = t; sig = (sig ^ (l == 0 && l0 ? l0gen : t->gen) ^ (uint64_t)(uintptr_t)t) * 1099511628211ULL;
	}
	const SDL_GPUTextureFormat fmt = kind_format(best->kind);
	TexEntry *v = 0;
	for (int i = 0; i < nviews; i++) { TexEntry *e = &views[i]; if (e->levels == n && e->addr == tex->data && e->format == tex->format && e->width == tex->width && e->height == tex->height && e->sx == best->sx && e->sy == best->sy && e->vfmt == fmt) { v = e; break; } }
	if (!v) {
		if (nviews < MAXVIEW) v = &views[nviews++];
		else { v = &views[0]; for (int i = 1; i < MAXVIEW; i++) if (views[i].used < v->used) v = &views[i];
			batch_retire(v->tex, "view released");
			if (v->tex) SDL_ReleaseGPUTexture(gpu(), v->tex);
			for (int a = 0; a < 4; a++) for (int b = 0; b < 2; b++) for (int c = 0; c < 3; c++) for (int d = 0; d < 3; d++) if (v->samp[a][b][c][d]) SDL_ReleaseGPUSampler(gpu(), v->samp[a][b][c][d]); }
		memset(v, 0, sizeof *v); v->addr = tex->data; v->format = tex->format; v->width = tex->width; v->height = tex->height; v->levels = n; v->vfmt = fmt; v->sx = best->sx; v->sy = best->sy;
		SDL_GPUTextureCreateInfo tci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = fmt, .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER,
			.width = TSX(v, tex->width), .height = TSY(v, tex->height), .layer_count_or_depth = 1, .num_levels = (Uint32)n, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
		v->tex = SDL_CreateGPUTexture(gpu(), &tci);
		if (!v->tex) { memset(v, 0, sizeof *v); return 0; }   /* (an empty slot: never matched) */
	}
	v->used = ++tex_clock; v->vfilt = tex->min_filter || tex->mag_filter; v->vlinear = best->kind == TK_U8S;
	if (v->view_gen != sig || v->view_src != best) {
		for (int l = l0 ? 1 : 0; l < n; l++) target_sync_for_gpu(lv[l]);   /* (guest memory newer after a CPU write: up first) */
		SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
		if (!cmd) return 0;
		SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
		for (int l = 0; l < n; l++) {
			GfxTexture x; gfx_texture_level(tex, l, &x);
			SDL_GPUTextureLocation from = { .texture = l == 0 && l0 ? l0 : lv[l]->color, .x = l ? 0 : TSX(best, x0), .y = l ? 0 : TSY(best, y0) }, to = { .texture = v->tex, .mip_level = (Uint32)l };
			SDL_CopyGPUTextureToTexture(cp, &from, &to, TSX(v, x.width), TSY(v, x.height), 1, false);
		}
		SDL_EndGPUCopyPass(cp);
		SDL_SubmitGPUCommandBuffer(cmd);   /* (ahead of the pending batch, which samples it: its sources were all written by work already submitted) */
		v->view_gen = sig; v->view_src = best; v->view_depth = 0;
	}
	return v;
}
/* the newest depth surface a texture sits over (its own key, or — for an X8U24 texture — the first
 * two sample rows of an MSAA surface's next pixel: Killzone reads its 4X pass's depth at +0 and +4).
 * Factored out of target_view for the referee's depth materialisation (INSTR-38 PHASE 2). */
static DepthEntry *depth_entry_over_texture(const GfxTexture *tex, const int x8u24) {
	DepthEntry *dbest = 0;
	for (int i = 0; i < MAXDEPTHG; i++) {
		DepthEntry *de = &depthsg[i]; if (!de->tex || (de->key != tex->data && !(x8u24 && tex->data > de->key && tex->data - de->key < 8u * de->ds_stride))) continue;
		if (!dbest || de->gen > dbest->gen) dbest = de;
	}
	return dbest;
}
/* the texture's binding when it reads a render target's memory: a view (returned), the target's
 * own colour texture (*exact set, 0 returned: the exact U8U8U8U8 case), or 0 with every overlapping
 * target synced to guest memory for the ordinary decode (no view known for the pair, or disabled) */
static int gpu_debug_no_rtt(void) {   /* cached once: env is fixed for the process lifetime */
	static int state = -1;
	if (state < 0) state = getenv("RECOMP_GPU_DEBUG_NO_RTT") != 0;
	return state;
}
static TexEntry *target_view(const GfxTexture *tex, TargetEntry **exact, uint32_t cascade_prog, int cascade_unit, int scalar_depth_module, int direct_material, uint32_t *packed_read, SDL_GPUSampler **gather_sampler, int *unavailable) {
	*gather_sampler = NULL;
	*exact = 0;
	int snap = 0;   /* the scene's own pixels under the draw: as the scene began (same_region_read) */
	if (same_region_read(tex)) {
		if (scene_snap) snap = 1;
		else if (!scene_entry->self_read) { scene_entry->self_read = 1; fprintf(stderr, "    gpu: target %#x %ux%u read under its own draw (texture %#x %ux%u, draw clip %d,%d-%d,%d): its scenes start from guest memory\n", scene_entry->addr, scene_entry->width, scene_entry->height, tex->data, tex->width, tex->height, cur_wx0, cur_wy0, cur_wx1, cur_wy1); }
	}
	TargetEntry *best = 0;
	for (int ti = 0; ti < ntargets; ti++) {   /* the newest target holding the texture's first texel */
		TargetEntry *te2 = &targets[ti]; if (!te2->color) continue;
		const uint32_t thi = te2->guest_end;
		if (tex->data < te2->addr || tex->data >= thi) continue;
		if (!best || te2->gen > best->gen) best = te2;
		te2->sampled = 1;
	}
	const uint32_t type = tex->format & 0xff000000u;
	const int x8u24 = type == 0x15000000u;
	DepthEntry *dbest = x8u24 || type == 0x09000000u ? depth_entry_over_texture(tex, x8u24) : 0;
	int d16 = dbest && dbest->fmt == 0x02444000u;   /* a D16 surface, read back as a U16 texture (Unit 13's shadow atlas) */
	if (dbest && type != (d16 ? 0x09000000u : 0x15000000u)) dbest = 0;
	if (!best && !dbest) return 0;   /* (after the filter: a depth surface it ruled out, with no colour target here, went on to read best->kind of a null best -- Uncharted, right after an F2 had dropped every target) */
	const uint32_t span = tex_span(tex);
	const uint32_t xhi = tex->data + (span ? span : 4u * tex->width * tex->height);
	int ex = best && best->addr == tex->data && (best->kind == TK_U8 || best->kind == TK_U8S) && (best->format & 0xF1800000u) == 0 && ((best->format >> 20) & 3) == 0
	         && (tex->format & ~0x30000u) == 0x0c000000u && ((tex->u_mode >> 4) & 3) == 0 && tex->width == best->width && tex->height == best->height;   /* (the texture's gamma bits aside: the shader's sRGB masks handle them) */
	{	/* RECOMP_GPU_TRACE_ADDR=hexaddr: a texture over that address -- which target or depth surface it resolves to, every
		 * candidate with its format, size, kind and age (a stale entry over reused memory read in another format) */
		static uint32_t ta = 1; if (ta == 1) { const char *v = getenv("RECOMP_GPU_TRACE_ADDR"); ta = v ? (uint32_t)strtoul(v, 0, 16) : 0; }
		if (ta && ta >= tex->data && ta < xhi) {
			static unsigned said; if (said++ < 200) {
				fprintf(stderr, "gpu trace addr: frame %llu texture %#x fmt %#x %ux%u u%#x v%#x: best target %#x fmt %#x %ux%u kind %d gen %llu%s, depth %#x%s\n", (unsigned long long)gpu_frame_no,
				        tex->data, tex->format, tex->width, tex->height, tex->u_mode, tex->v_mode, best ? best->addr : 0, best ? best->format : 0, best ? best->width : 0, best ? best->height : 0,
				        best ? best->kind : -1, best ? (unsigned long long)best->gen : 0ull, best == scene_entry ? " (the scene's own)" : "", dbest ? dbest->key : 0, snap ? " snap" : "");
				for (int ti = 0; ti < ntargets; ti++) { TargetEntry *t2 = &targets[ti]; if (!t2->color || t2 == best) continue;
					GfxTarget tg = target_entry_as_gfx(t2); uint32_t thi = t2->addr + (uint32_t)gfx_target_bpp(&tg) * t2->width * t2->height;
					if (tex->data < thi && xhi > t2->addr) fprintf(stderr, "gpu trace addr:   also over it: target %#x fmt %#x %ux%u kind %d gen %llu dirty %d/%d\n", t2->addr, t2->format, t2->width, t2->height, t2->kind, (unsigned long long)t2->gen, t2->gpu_dirty, t2->cpu_dirty); }
			}
		}
	}
	/* INSTR-38: a same-region read of a region an earlier draw of THIS scene already wrote (its viewport) sees
	 * that content, not the scene-start snapshot (the console reads in primitive order; the blur pyramid's blurs
	 * read the bright pass's tile the same scene wrote -- the snapshot froze the chain at the previous frame). The
	 * live target serves such a read, with the batch flushed so the earlier draw's pixels have landed. */
	const int drawn_earlier = snap && scene_written_intersects(tex, best);
	/* Each luminance tile samples a distinct intermediate view. The batch
	 * orders self views between render passes (never hoisted), so no
	 * host submission is needed between tiles. Keep the explicit flush
	 * for mip chains, direct attachments and other target layouts. */
	const int ordered_tile = drawn_earlier && best == scene_entry && !dbest && !ex &&
	    !no_views() && gfx_texture_levels(tex) == 1 && best->kind == TK_F16 &&
	    codbod_luminance_atlas_shape(&scene_target) && codbod_lighting_roles_enabled() &&
	    best->pyr_frame == gpu_frame_no + 1;
	if (drawn_earlier && !ordered_tile) batch_flush("self-read of a region drawn earlier in this scene");
	const int snap2 = snap && !drawn_earlier && scene_snap == 2 && best == scene_entry && best->snap && !dbest;   /* the starting pixels in the GPU snapshot */
	if (snap && !snap2 && !drawn_earlier) { if (scene_snap == 2) snap_to_guest(scene_entry); goto guest; }   /* INSTR-38: a drawn-earlier read falls through to the live exact/view serves below (the guest bytes here are stale for it) */
	if (best && !dbest && best->kind != TK_RAW && gfx_texture_levels(tex) > 1 && !no_views()) { TexEntry *mv = mip_view(tex, best, snap2 ? best->snap : 0, snap2 ? best->snap_gen : 0); if (mv) return mv; }   /* every level a GPU target (the transfer chain's) */
	if (ex && !snap2 && (!dbest || best->gen > dbest->gen) && !gpu_debug_no_rtt()) {
		if (best == scene_entry) batch_flush("scene target sampled");   /* sampled while it is the attachment (undefined either way): at least after the draws before it */
		*exact = best; return 0;
	}
	if (!no_views()) {
		ViewU u; TexEntry *v = 0;
		if (dbest && (!best || dbest->gen > best->gen)) {   /* the depth surface's content is the newest over this memory */
			for (int k = 0; k < 4; k++) u.swz[k] = (uint32_t)k;
			const uint32_t msx = dbest->msx ? dbest->msx : 1u, msy = dbest->msy ? dbest->msy : 1u;
			const int dv_ok = d16 || !depth_view_off();   /* INSTR-38: the 24-bit view is the default again (see depth_view_off); RECOMP_GPU_DEPTH_VIEW=0 declines to the guest decode (the INSTR-37 A/B arm) */
			if (!dv_ok) { static unsigned said_dv; if (!said_dv++) fprintf(stderr, "    gpu: X8U24 depth view declined (texture %#x fmt %#x): decoded from guest memory (RECOMP_GPU_DEPTH_VIEW=0 restores this; the view is the default)\n", tex->data, tex->format); }
			if (dv_ok && dbest->gpu_newer && view_mapping(dbest->key, dbest->ds_stride, dbest->w * msx, dbest->h * msy, dbest->type, d16 ? 2 : 4, tex, d16 ? 2 : 4, dbest->sx, dbest->sy, &u, 0)) {   /* (the surface's memory: its samples) */
				u.swz[0] = 0;
				u.mode = d16 ? 1u : 0u;   /* the depth view's quantisation: 16 bits, else 24 */
				if (msx > 1 || msy > 1) { u.tgt_w = dbest->w; u.tgt_h = dbest->h; u.ms_x = msx; u.ms_y = msy; }   /* a sample -> the texture's pixel holding it (drawn single-sampled) */
				SDL_GPUTextureFormat vfmt = view_format(1, (int)u.mode, 0, tex->min_filter || tex->mag_filter);
				if (d16 && tex->format == 0x09000400u && tex->width == 1024 && tex->height == 1024 &&
				    dbest->sx == 3 && dbest->sy == 3 && compact_d16_atlas())
					vfmt = cascade_red_view(cascade_prog, cascade_unit) ? SDL_GPU_TEXTUREFORMAT_R16_UNORM :
					    SDL_GPU_TEXTUREFORMAT_R16G16B16A16_UNORM;
				const int gather_only = scalar_depth_module >= 2 && d16 && !u.ms_x && !u.ms_y && !u.off_bytes && tex->format == 0x09000400u &&
				    tex->width == 1024 && tex->height == 1024 && dbest->sx == 2 && dbest->sy == 2 &&
				    vfmt == SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT &&
				    scalar_atlas_reader(cascade_prog, cascade_unit, scalar_depth_module);
				if (gather_only)
					vfmt = SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
				if (scalar_depth_module == 1 && !d16 && !dbest->stored_ok && !u.off_bytes && !u.ms_x && !u.ms_y &&
				    dbest->w == 1024 && dbest->h == 408 && dbest->ds_stride == 1024 &&
				    scalar_scene_z24(tex, cascade_prog, cascade_unit))
					vfmt = SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
				/* If a narrow allocation fails, preflight the original wide
				 * representation with its ordinary sampler. If both fail once,
				 * retry the pair after the old backing has been retired. */
				const int narrow = vfmt == SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
				for (int attempt = 0; attempt < (narrow ? 4 : 1); ++attempt) {
					if (narrow) vfmt = (attempt & 1) ? SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT
					                                 : SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
					u.vfmt = (uint32_t)vfmt;
					v = view_entry(tex, vfmt, dbest->sx, dbest->sy);
					if (!v || !v->tex) continue;
					SDL_GPUSampler *sampler = NULL;
					if (narrow) {
						const int component_gather = gather_only && vfmt == SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
						sampler = component_gather
							? tex_sampler(v, 0, 0, tex->u_mode & 15, tex->v_mode & 15, 0)
							: tex_sampler(v, tex->min_filter, tex->mag_filter, tex->u_mode & 15, tex->v_mode & 15,
							              (int)GFX_TEX_MIP_LINEAR(tex->format));
						if (!sampler) continue;
					}
					v->vlinear = 0;
					SDL_GPUTexture *src = dbest->stored_ok ? dbest->stored : dbest->tex; const uint64_t zg = dbest->stored_ok ? dbest->stored_zgen : dbest->zgen;   /* (memory: the last stored scene's) */
					if (v->view_src != dbest || v->view_gen != zg || v->view_depth != (int)(1u + u.swz[0])) {
						if (trace_sync()) fprintf(stderr, "gpu trace: view of depth %#x %ux%u for texture %#x fmt %#x %ux%u u%#x (rebuilt%s)\n", dbest->key, dbest->w, dbest->h, tex->data, tex->format, tex->width, tex->height, tex->u_mode, dbest->stored_ok ? ", stored" : "");
						if (view_render(v, src, 1, &u)) { v->view_src = dbest; v->view_gen = zg; v->view_depth = (int)(1u + u.swz[0]); } else v = 0;
					}
					if (v) { *gather_sampler = sampler; return v; }
				}
				/* No depth download exists for the generic guest fallback. */
				if (narrow) { *unavailable = 1; return NULL; }
			}
			if (trace_sync()) fprintf(stderr, "gpu trace: no view of depth %#x %ux%u (gpu newer %d, gen %llu) for texture %#x fmt %#x %ux%u u%#x: decoded from guest memory\n", dbest->key, dbest->w, dbest->h, dbest->gpu_newer, (unsigned long long)dbest->gen, tex->data, tex->format, tex->width, tex->height, tex->u_mode);
		} else if (best) {
			/* a raw-word target holds its two words as an F32F32 target does (R32G32): read as bytes by the same view
			 * (Resistance's lighting reads its G-buffer as U8U8U8U8 at twice the width), as halves by none (guest memory) */
			uint32_t tex_bpp; int mode = view_mode(best->kind == TK_RAW ? 0x11000000u : best->format, tex, &tex_bpp, u.swz);
			GfxTarget tg = target_entry_as_gfx(best);
			/* an sRGB target: the view pass reads decoded values. Mode 0 (U8U8U8U8 as U8U8U8U8, a sub-rectangle) passes them on
			 * -- into an sRGB view texture (re-encoded to the same bytes) or RGBA32F (kept decoded) -- and the draw's shader treats
			 * the view as it treats the target bound directly (bind_unit's sRGB masks). The other reinterpretations read raw bytes:
			 * guest memory. Killzone's streak strip (the bottom 384x64 of an sRGB 384x192 target) went down twice a frame. */
			if ((best->kind == TK_U8S || target_retains_extended_srgb(best)) && mode != 0) mode = -1;
			/* a texture that starts at a U8U8U8U8 target, rows as wide, and runs on past its last row: Persona 4 Golden draws
			 * its 3D into 1024x476 targets and samples each as a 1024x1024 texture (the top 476 rows). With nothing else drawn
			 * past the target, the rows below repeat its last (the game reads only the rows it drew); it went down to guest
			 * memory every frame, the scene at 1x whatever the render scale. Its view is RGBA8: the target's own bytes,
			 * filtered as the target bound directly would be, and at 6x a quarter of RGBA32F's 600 MB */
			int tall = 0;
			if (mode == 0 && best->kind == TK_U8 && best->type == 0 && tex->data == best->addr && ((tex->u_mode >> 4) & 3) == 0 && tex->height > best->height
			    && ((tex->format & 0xfff) ? (tex->format & 0xfff) : ((tex->width + 7u) & ~7u)) == best->width) {
				tall = 1;
				for (int ti = 0; ti < ntargets && tall; ti++) { TargetEntry *t2 = &targets[ti]; if (t2 == best || !t2->color) continue;
					GfxTarget tg2 = target_entry_as_gfx(t2); uint32_t thi = t2->addr + (uint32_t)gfx_target_bpp(&tg2) * t2->width * t2->height;
					if (tex->data < thi && xhi > t2->addr) tall = 0; }
			}
			if (mode >= 0 && view_mapping(best->addr, best->width, best->width, best->height, best->type, (uint32_t)gfx_target_bpp(&tg), tex, tex_bpp, best->sx, best->sy, &u, tall)) {   /* a TargetEntry's width is the surface stride */
				u.mode = (uint32_t)mode;
				u.copy_view = 0;
				u.identity_fetch = 0;
				u.blit_view = 0;
				int vfilt = tex->min_filter || tex->mag_filter;
				/* The packed CoD material buffer feeds per-channel lighting.
				 * Keep its decoded byte view in full precision at the higher resolve tier. */
				const int material_shape = mode == 3 && best->kind == TK_RAW && best->width == 1024 &&
					best->height == 408 && tex->width == 1440 && tex->height == 408;
				const int packed_material = material_shape && codbod_full_shadow_resolve();
				static int share_material = -1;
				if (material_shape && share_material < 0) {
					const char *e = getenv("RECOMP_CODBOD_SHARE_MATERIAL");
					share_material = compact_game_streams() && (e ? !strcmp(e, "1") : 1);
				}
				SDL_GPUTextureFormat vfmt = packed_material ? SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT :
					(tall ? kind_format(TK_U8) : view_format(0, mode, best->kind, vfilt));
				u.vfmt = (uint32_t)vfmt;
				u.full_atlas = tex->width == 1024 && tex->height == 256;
				if (view_copy_on() && !snap2 && mode == 0 && !tall && !u.full_atlas && best->type == 0 &&
				    ((tex->u_mode >> 4) & 3) == 0 && vfmt == kind_format(best->kind) &&
				    u.off_bytes == 0 && u.tex_stride == u.tgt_stride && u.tex_bpp == u.tgt_bpp &&
				    u.swz[0] == 0 && u.swz[1] == 1 && u.swz[2] == 2 && u.swz[3] == 3 &&
				    tex->data == best->addr && tex->width <= best->width && tex->height <= best->height &&
				    (vfmt == SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT ||
				     vfmt == SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM))
					u.copy_view = 1;
				if (view_identity_on() && !snap2 && mode == 0 && best->type == 0 &&
				    ((tex->u_mode >> 4) & 3) == 0 && tex->data == best->addr &&
				    u.off_bytes == 0 && u.ms_x <= 1 && u.ms_y <= 1 &&
				    u.tex_bpp == u.tgt_bpp && u.tex_stride == u.tgt_stride &&
				    u.swz[0] == 0 && u.swz[1] == 1 && u.swz[2] == 2 && u.swz[3] == 3 &&
				    (uint64_t)TSX(best, tex->width) <= (uint64_t)(u.tgt_w < u.tgt_stride ? u.tgt_w : u.tgt_stride) * u.scale &&
				    (uint64_t)TSY(best, tex->height) <= (uint64_t)u.tgt_h * u.scale_y &&
				    TSX(best, tex->width) <= TSX(best, best->width) &&
				    TSY(best, tex->height) <= TSY(best, best->height))
					u.identity_fetch = 1;
				if (u.identity_fetch && view_blit_on() && exact_view_backend() && !u.copy_view &&
				    vfmt == SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT &&
				    (best->kind == TK_F16 || best->kind == TK_U8 || best->kind == TK_U8S))
					u.blit_view = 1;
				if (!snap2) target_sync_for_gpu(best);   /* guest memory may hold the newest bytes (a software draw, a replay's restore) */
				/* Gamma is applied per binding in bind_unit, after decoding.
				 * Reuse only identical formats, source generations and mappings. */
				GfxTexture key = *tex;
				if (packed_material || (material_shape && share_material)) key.format &= ~(3u << 16);
				if (exact_view_pipe[0] && packed_material && direct_material && packed_read && !vfilt && !snap && !snap2 && !tall &&
				    packed_grid_ok(direct_material, cod_fract(best->sx) || cod_fract(best->sy), best->cpu_dirty) &&
				    (direct_material!=1 || (best->sx==5 && best->sy==5)) &&
				    !drawn_earlier && best != scene_entry && best->color &&
				    (!scene_entry || scene_entry->color != best->color) && tex->data == best->addr &&
				    !target_retains_extended_srgb(best) &&
				    (kind_format(best->kind) == SDL_GPU_TEXTUREFORMAT_R32G32_FLOAT ||
				     kind_format(best->kind) == SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT) &&
				    wide_material_exact(&u, TSX(best,best->width), TSY(best,best->height),
				                        TSX(best,tex->width), TSY(best,tex->height))) {
					const SDL_GPUTextureFormat fmt = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
					ViewU bytes = u;
					bytes.vfmt = (uint32_t)fmt;
					bytes.exact_view = 1;
					TexEntry *narrow = view_entry(&key, fmt, best->sx, best->sy);
					SDL_GPUSampler *sampler = narrow && narrow->tex ?
						tex_sampler(narrow, tex->min_filter, tex->mag_filter, tex->u_mode & 15, tex->v_mode & 15,
						            (int)GFX_TEX_MIP_LINEAR(tex->format)) : NULL;
					if (sampler) {
						narrow->vfilt = 0;
						narrow->vlinear = 0;
						if ((narrow->view_src == best && narrow->view_gen == best->gen && !narrow->view_depth) ||
						    view_render(narrow, best->color, 0, &bytes)) {
							narrow->view_src = best;
							narrow->view_gen = best->gen;
							narrow->view_depth = 0;
							*gather_sampler = sampler;
							*packed_read |= 1u << (16 + cascade_unit);
							if (packed_read_trace()) fprintf(stderr,"P32R %d %u %u %u\n",cascade_unit,
							        TSX(best,tex->width),TSY(best,tex->height),u.scale);
							return narrow;
						}
					}
				}
				v = view_entry(&key, vfmt, best->sx, best->sy); v->vfilt = vfilt; v->vlinear = best->kind == TK_U8S || target_retains_extended_srgb(best);
				const uint64_t want = snap2 ? best->snap_gen : best->gen;   /* (a view of the snapshot: its own generation) */
				if (v->view_src != best || v->view_gen != want || v->view_depth) {
					if (trace_sync()) fprintf(stderr, "gpu trace: view of target %#x fmt %#x %ux%u (mode %d) for texture %#x fmt %#x %ux%u u%#x (rebuilt)\n", best->addr, best->format, best->width, best->height, mode, tex->data, tex->format, tex->width, tex->height, tex->u_mode);
					if (wide_material_pipe && packed_material && !snap2 && !tall && !v->vlinear &&
					    (kind_format(best->kind) == SDL_GPU_TEXTUREFORMAT_R32G32_FLOAT ||
					     kind_format(best->kind) == SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT) &&
					    wide_material_exact(&u, TSX(best,best->width), TSY(best,best->height),
					                        TSX(v,v->width), TSY(v,v->height)))
						u.exact_view = 2;
					if (view_render(v, snap2 ? best->snap : best->color, 0, &u)) { v->view_src = best; v->view_gen = want; v->view_depth = 0; } else v = 0;
				}
				if (v) return v;
			}
			if (trace_sync()) fprintf(stderr, "gpu trace: no view of target %#x fmt %#x %ux%u type %u for texture %#x fmt %#x %ux%u u%#x: decoded from guest memory\n", best->addr, best->format, best->width, best->height, best->type, tex->data, tex->format, tex->width, tex->height, tex->u_mode);
		}
	}
	if (snap2) snap_to_guest(scene_entry);   /* a snapshot read no view serves: memory as the scene began, below */
	/* the guest-memory path: every overlapping target's GPU content goes to guest memory first, oldest
	 * first (as target_alias_sync) so the newest bytes land last, as in the Vita's memory. In array
	 * order, Uncharted's last-frame composite (U8, 720x408, the first half of the same memory) came down
	 * after this frame's F32F32 G-buffer and its lighting read the old final image as albedo and normals:
	 * ghost copies over the top half of the screen on every frame but the first (Linux, before Vulkan
	 * had views) */
guest:;
	if (x8u24 && dbest && depth_guest_hash_on()) {   /* INSTR-38 CREATE-TOOL 8.1: the guest bytes a declined X8U24 depth texture is about to read. The loop below syncs colour targets only — a pure depth texture gets NO download here, so these bytes are whatever a software store last wrote (gfx_soft.c's depth_store_to_guest) or the game's own CPU writes. */
		GfxTarget dg; memset(&dg, 0, sizeof dg);
		dg.ds_data = dbest->key; dg.ds_stride = dbest->ds_stride; dg.ds_format = dbest->fmt; dg.ds_type = dbest->type;
		const uint32_t stride = dbest->ds_stride ? dbest->ds_stride : dbest->w;
		uint32_t mn = 0xffffffffu, mx = 0; int distinct = 0;
		uint8_t *seen = calloc(1u << (24 - 3), 1);   /* 2 MiB bitmap over the low 24 bits */
		if (seen) {
			for (uint32_t y = 0; y < dbest->h; y++) {
				const uint32_t *row = (const uint32_t *)(G(dbest->key) + (size_t)y * stride * 4);
				for (uint32_t x = 0; x < stride && x < dbest->w; x++) {
					const uint32_t p = row[x] & 0xffffffu;
					if (p < mn) mn = p;
					if (p > mx) mx = p;
					if (!(seen[p >> 3] & (1 << (p & 7)))) { seen[p >> 3] |= 1 << (p & 7); distinct++; }
				}
			}
			free(seen);
		}
		fprintf(stderr, "depth guest hash: frame %llu surface %#x hash %016llx words min %u max %u distinct %d (of %u) gpu_newer %d gen %llu\n",
		        (unsigned long long)gpu_frame_no, dbest->key, (unsigned long long)depth_guest_hash(dbest, &dg), mn, mx, distinct, stride ? stride * dbest->h : 0, dbest->gpu_newer, (unsigned long long)dbest->gen);
	}
	TargetEntry *list[MAXTARGET]; int n = 0;
	for (int ti = 0; ti < ntargets; ti++) {
		TargetEntry *te2 = &targets[ti]; if (!te2->color || !te2->gpu_dirty || (snap && te2 == scene_entry)) continue;   /* (snap: memory holds its starting pixels) */
		const uint32_t thi = te2->guest_end;
		if (tex->data >= thi || xhi <= te2->addr) continue;
		if (box_misses(te2, tex->data, xhi, te2->guest_bpp)) {   /* nothing the GPU drew is under it: guest memory is current */
			if (trace_sync()) fprintf(stderr, "gpu trace: texture %#x fmt %#x %ux%u is outside what target %#x drew (%u,%u-%u,%u): no download\n", tex->data, tex->format, tex->width, tex->height, te2->addr, te2->bx0, te2->by0, te2->bx1, te2->by1);
			continue;
		}
		list[n++] = te2;
	}
	for (int a = 1; a < n; a++) for (int b = a; b > 0 && list[b - 1]->gen > list[b]->gen; b--) { TargetEntry *x = list[b]; list[b] = list[b - 1]; list[b - 1] = x; }
	for (int k = 0; k < n; k++) {
		TargetEntry *te2 = list[k];
		if (trace_sync()) fprintf(stderr, "gpu trace: texture %#x fmt %#x %ux%u u%#x is a view of target %#x fmt %#x %ux%u kind %d\n", tex->data, tex->format, tex->width, tex->height, tex->u_mode, te2->addr, te2->format, te2->width, te2->height, te2->kind);
		sync_why = "(texture view)"; target_sync_for_cpu(te2);
	}
	return 0;
}

/* a draw's texture `tex` on a stage's unit `unit` (sampler slot `slot` of program `prog`, for the trace) as a
 * binding: render-to-texture first (target_view), else the decoded texture, else a dummy; the units the shader
 * must sRGB-decode / re-encode and those bound at the render scale (snap_fetch) are or-ed into the masks */
static uint8_t unit_sx[16], unit_sy[16];   /* the scale of the target (or view) each of the draw's fragment units samples (0: none) -- snap_fetch's block, tex_srgb word 3 */
static uint32_t snap_scale(uint32_t snap_mask) {   /* the block snap_fetch steps in: its snapped units' target's scale (one word for the draw: they should agree), else any bound target's, else the render scale */
	int pick = -1;
	for (int u = 0; u < 16; u++) if ((snap_mask >> u & 1) && unit_sx[u]) {
		if (pick < 0) pick = u;
		else if (unit_sx[u] != unit_sx[pick] || unit_sy[u] != unit_sy[pick]) { static int said; if (!said++) fprintf(stderr, "    gpu: a draw's snapped reads are of targets at different scales (%dx%d, %dx%d): the first's block for both\n", unit_sx[pick], unit_sy[pick], unit_sx[u], unit_sy[u]); }
	}
	for (int u = 0; u < 16 && pick < 0; u++) if (unit_sx[u]) pick = u;
	if (pick>=0 && (cod_fract(unit_sx[pick]) || cod_fract(unit_sy[pick]))) return 1u | 1u<<16;
    return pick < 0 ? (uint32_t)rscale_x | (uint32_t)rscale << 16 : (uint32_t)unit_sx[pick] | (uint32_t)unit_sy[pick] << 16;
}
/* A single opt-in readback of the quantized depth view the cascade resolver
 * actually samples. Download its existing colour view, not the depth attachment
 * or stale guest-memory bytes. */
static void codbod_shadow_atlas_dump(const GfxTexture *tex, const TexEntry *view, uint32_t prog) {
	static int initialized, attempted;
	static uint64_t frame;
	if (!initialized) {
		initialized = 1;
		const char *option = getenv("RECOMP_CODBOD_SHADOW_ATLAS_FRAME");
		const char *title = getenv("RECOMP_TITLE");
		if (option && *option >= '1' && *option <= '9' && title && !strcmp(title, "PCSB00232")) {
			char *end;
			errno = 0;
			const unsigned long long parsed = strtoull(option, &end, 10);
			if (errno != ERANGE && !*end) frame = parsed;
		}
	}
	if (!frame || attempted || gpu_frame_no != frame) return;
	const UsseProgram *program = usse_get(prog);
	if (!program || usse_program_hash(program) != CODBOD_CASCADE_SHADOW_RESOLVE_HASH) return;
	attempted = 1;
	if (!view || !view->view_depth || !view->view_src || !view->tex ||
	    (view->vfmt != SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT && view->vfmt != SDL_GPU_TEXTUREFORMAT_R16G16B16A16_UNORM &&
	     view->vfmt != SDL_GPU_TEXTUREFORMAT_R16_UNORM && view->vfmt != SDL_GPU_TEXTUREFORMAT_R32_FLOAT)) {
		fprintf(stderr, "CoD shadow atlas: frame %llu address %#x has no live depth view\n",
			(unsigned long long)frame, tex->data);
		return;
	}
	const uint32_t width = TSX(view, view->width), height = TSY(view, view->height);
	if (width != height || (width != 1024 && width != 2048 && width != 3072)) {
		fprintf(stderr, "CoD shadow atlas: frame %llu address %#x unexpected dimensions %ux%u\n",
			(unsigned long long)frame, tex->data, width, height);
		return;
	}
	batch_flush("CoD shadow atlas diagnostic view");
	const int compact = view->vfmt == SDL_GPU_TEXTUREFORMAT_R16_UNORM ||
	                    view->vfmt == SDL_GPU_TEXTUREFORMAT_R16G16B16A16_UNORM;
	const uint32_t lanes = (view->vfmt == SDL_GPU_TEXTUREFORMAT_R16_UNORM ||
	                        view->vfmt == SDL_GPU_TEXTUREFORMAT_R32_FLOAT) ? 1u : 4u;
	SDL_GPUTransferBufferCreateInfo tci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD,
		.size = lanes * (compact ? 2u : 4u) * width * height };
	SDL_GPUTransferBuffer *transfer = SDL_CreateGPUTransferBuffer(gpu(), &tci);
	int saved = 0;
	char name[100];
	snprintf(name, sizeof name, "shadow-atlas-%llu-%08x-%ux%u.pgm", (unsigned long long)frame, tex->data, width, height);
	if (transfer) {
		SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
		SDL_GPUCopyPass *pass = cmd ? SDL_BeginGPUCopyPass(cmd) : NULL;
		if (pass) {
			const SDL_GPUTextureRegion source = { .texture = view->tex, .w = width, .h = height, .d = 1 };
			const SDL_GPUTextureTransferInfo destination = { .transfer_buffer = transfer,
				.pixels_per_row = width, .rows_per_layer = height };
			SDL_DownloadFromGPUTexture(pass, &source, &destination);
			SDL_EndGPUCopyPass(pass);
			SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
			if (fence && SDL_WaitForGPUFences(gpu(), true, &fence, 1)) {
				const float *rgba = SDL_MapGPUTransferBuffer(gpu(), transfer, false);
				if (rgba) {
					FILE *file = fopen(name, "wb");
					if (file) {
						uint8_t row[2 * 3072];
						saved = fprintf(file, "P5\n%u %u\n65535\n", width, height) >= 0;
						for (uint32_t y = 0; y < height && saved; ++y) {
							for (uint32_t x = 0; x < width; ++x) {
								const uint32_t index = lanes * (y * width + x);
								const float depth = compact ? ((const uint16_t *)rgba)[index] / 65535.0f : rgba[index];
								const unsigned code = !(depth > 0) ? 0u : depth >= 1 ? 65535u : (unsigned)(depth * 65535.0f + 0.5f);
								row[2 * x] = (uint8_t)(code >> 8);
								row[2 * x + 1] = (uint8_t)code;
							}
							saved = fwrite(row, 2, width, file) == width;
						}
						if (fclose(file)) saved = 0;
					}
					SDL_UnmapGPUTransferBuffer(gpu(), transfer);
				}
			}
			if (fence) SDL_ReleaseGPUFence(gpu(), fence);
		} else if (cmd) SDL_CancelGPUCommandBuffer(cmd);
		SDL_ReleaseGPUTransferBuffer(gpu(), transfer);
	}
	fprintf(stderr, "CoD shadow atlas: frame %llu address %#x view %ux%u %s %s\n",
		(unsigned long long)frame, tex->data, width, height, saved ? "saved" : "could not save", name);
}
/* Associate the airbase exposure blend with the same presented image. */
static float airbase_pending, airbase_presented;
float gfx_codbod_airbase_weight(void) { return airbase_presented; }

/* Keep the existing per-image edge policy ABI. window.c snapshots this bit
 * alongside the published texture, including when a later flip is skipped.
 * The old fine-detail hint was ignored by the final pass. */
static int codbod_reconstructed_presented;

int gfx_codbod_fine_edge_aa(void) {
	return codbod_reconstructed_presented;
}

static void bind_unit(const GfxTexture *tex, int unit, SDL_GPUTextureSamplerBinding *b, uint32_t *srgb_dec, uint32_t *srgb_enc, uint32_t *scaled_units, const char *stage, uint32_t prog, int slot, unsigned *reconstructed_units, int scalar_depth_module, int direct_material) {
	/* render-to-texture: a texture over memory a GPU scene has rendered into (offscreen
	 * then composite; or, as Unit 13 does, a surface read back in other formats and
	 * layouts -- its F32F32 target sampled as RGBA8 and as a double-width S8S8S8S8 view 4
	 * bytes in). Only when the texture describes exactly the target -- same address and
	 * size, and a format whose texels are the target's RGBA8 texels -- is the GPU's colour
	 * texture sampled directly; otherwise the target is synced to guest memory (in its
	 * declared format, as gfx_soft.c stores it) and the texture decoded from there like
	 * any other, so every reinterpretation reads the real bytes. */
	TargetEntry *src_target = 0; uint64_t tb0 = us_now();
	if (fsr_on() && tex && mv_main_entry && mv_lit && (const void *)scene_entry != mv_lit && (const void *)scene_entry != mv_main_entry && tex->data == ((const TargetEntry *)mv_lit)->addr) {
        if (mv_ord > mv_lit_last_ord) fsr_run((TargetEntry *)mv_lit);
    }   /* (M4: before the first draw that reads the frame FSR works on, past the scenes that draw it) */
	SDL_GPUSampler *gather_sampler = NULL;
	int unavailable = 0;
	TexEntry *te = (tex && tex->data) ? target_view(tex, &src_target, stage[0] == 'f' ? prog : 0, unit, scalar_depth_module, direct_material, srgb_dec, &gather_sampler, &unavailable) : 0;   /* render-to-texture: a view, the target itself, or guest memory (see target_view) */
	/* Keep the existing incomplete-binding path on permanent refusal.
	 * The CPU copy is not current when a GPU-only depth view is needed. */
	if (unavailable) { b->texture = NULL; b->sampler = NULL; return; }
	if (stage[0] == 'f' && unit == 1 && tex && tex->data && tex->format == 0x09000400u &&
	    tex->width == 1024 && tex->height == 1024) codbod_shadow_atlas_dump(tex, te, prog);
	if (src_target) target_sync_for_gpu(src_target);   /* its newest content may be in guest memory (a software-fallback draw, a replay's restored page): the texture must hold it before being sampled -- sampled stale it was Metal's uninitialised fill, a whole magenta frame */
	if (!te && !src_target && tex && tex->data) te = get_texture(tex);
	if (reconstructed_units && unit >= 0 && unit < 16) {
		const TargetEntry *source = src_target ? src_target : te && !te->view_depth ? te->view_src : NULL;
		if (source && source->gen && source->reconstructed_gen == source->gen &&
		    source->reconstructed_frame == mv_qframe + 1 && (src_target || te->view_gen == source->gen))
			*reconstructed_units |= 1u << unit;
	}
	if (mv_main_entry && !mv_scene_said && mv_scene_log() && ((const void *)src_target == mv_main_entry || (te && te->view_src == mv_main_entry))) {
		mv_scene_said = 1; fprintf(stderr, "    mv scenes: frame %llu scene %d: draw %u samples the main target (%s, unit %d, %ux%u)\n", (unsigned long long)mv_qframe, mv_scene_no - 1, n_gpu_draws, src_target ? "directly" : "a view", unit, tex->width, tex->height);
	}
	t_bind += us_now() - tb0;
	SDL_GPUTexture *dummy = dummy_texture();
	b->texture = src_target ? src_target->color : te ? te->tex : dummy ? dummy : (scene_entry ? scene_entry->color : 0);
	if ((src_target || (te && te->view_src)) && unit >= 0 && unit < 16) {
		*scaled_units |= 1u << unit;
		if (stage[0] == 'f') { unit_sx[unit] = src_target ? src_target->sx : te->sx; unit_sy[unit] = src_target ? src_target->sy : te->sy; }
	}
	if (tex && tex->data && unit >= 0 && unit < 16) {   /* sRGB: a gamma texture over plain data decodes in the shader; a non-gamma one over an sRGB target re-encodes what the GPU decoded */
		int tg = GFX_TEX_GAMMA(tex->format) && !tex_wide(tex->format), st = (src_target && (src_target->kind == TK_U8S || target_retains_extended_srgb(src_target))) || (te && (te->view_src ? te->vlinear : te->sample_srgb));
		if (tg && !st) *srgb_dec |= 1u << unit;
		if (!tg && st) *srgb_enc |= 1u << unit;
	}
	if (trace_sync() && tex) fprintf(stderr, "gpu trace: draw %u %s %#x slot %d unit %d tex %#x fmt %#x %ux%u u%#x -> %s%s\n", n_gpu_draws, stage, prog, slot, unit, tex->data, tex->format, tex->width, tex->height, tex->u_mode, src_target ? "target" : te && te->view_src ? "view" : te ? "texture" : "dummy", te && te->sample_srgb ? " (sRGB sampled)" : te && !te->view_src && tex_wide(tex->format) ? " (wide)" : "");
	b->sampler = gather_sampler ? gather_sampler
	                : te ? tex_sampler(te, tex->min_filter, tex->mag_filter, tex->u_mode & 15, tex->v_mode & 15, (int)GFX_TEX_MIP_LINEAR(tex->format))
	                : tex_sampler(&textures[0], tex ? tex->min_filter : 0, tex ? tex->mag_filter : 0, tex ? (tex->u_mode & 15) : 2, tex ? (tex->v_mode & 15) : 2, tex ? (int)GFX_TEX_MIP_LINEAR(tex->format) : 0);
}
/* ---------------------------------------------------------------- the draw batch
 * A scene's draws go to the GPU together: gfx_gpu_draw packs each draw's vertex records and indices
 * into the rings as before but only RECORDS the rest (pipeline, viewport, scissor, stencil
 * reference, uniforms, sampler bindings, the draw call); a flush then makes one command buffer --
 * one copy pass (one upload per ring for the whole contiguous range the batch used, plus the LDST
 * windows), the render passes issuing every recorded draw -- and submits it. Acquiring a command
 * buffer, a copy pass, a LOAD/STORE render pass and a submit PER DRAW cost ~15 ms of host time on
 * Unit 13's 654-draw level frame 757 (vertex upload 5.1 + pass 6.5 + submit 2.7 + acquire 0.7);
 * batched, the same work is ~2 ms in 10 command buffers, one per scene.
 * Inside the command buffer, two things end the scene's render pass and start another with LOAD
 * ops, in draw order: a FRAGCOLOR draw (the copy of the colour target it samples is taken in a copy
 * pass between the two) and a view built from a texture a pending draw wrote (target_view: Unit 13's
 * bloom pyramid samples each level of its atlas while drawing the next; its lighting pass samples
 * its own depth as X8U24) -- the view's own pass goes between the two.
 * A flush comes at the end of a scene and before anything outside the command buffer that reads what
 * the pending draws write or rewrites what they sample, since a command buffer submitted later runs
 * later: a download or an upload of the scene's target (a software fallback, a guest write over it),
 * the scene's target sampled directly, a texture re-uploaded or released while a pending draw binds
 * it, a ring wrap (then the submitted scene buffers' fences are waited for: see ring_fences_wait), RECOMP_GFX_CHECK (it compares
 * every draw's own result), present and sync. RECOMP_GPU_STATS's "gpu batch" line counts each. */
typedef struct {
	PipeEntry *pipe; uint8_t stencil_ref; int indexed, nsbuf, ntsb;
	SDL_GPUViewport vp; SDL_Rect sc;
	uint32_t vring_off, vbytes, iring_off, nidx, first_vertex;   /* this draw's region of each ring (bytes) */
	uint32_t ibytes; int isize;   /* its index ring region's size (a multiple of 4) and the index element size (2 or 4; the GPU-side fetch draws the game's 16-bit indices as they are) */
	int wring;   /* binds the LDST window ring as storage buffer 1 (its windows: placed when the draw is recorded) */
	SDL_GPUTextureSamplerBinding tsb[25];   /* the program's samplers (16), the framebuffer copy, the fragment LDST targets (8) */
	SDL_GPUTextureSamplerBinding vtsb[16]; int nvtsb;   /* the vertex program's textures (GfxDraw.vtex) */
	UsseDrawUniforms vu, fu;
	int qslot;   /* a visibility query (vis_query_add): its counter in qbuf, -1 for a real draw */
	int hud; float hud_b[4];   /* a HUD draw (hud_classify) and where it lands (NDC: min x, max x, min y, max y): hud_layout narrows its vp at the flush */
	uint8_t mv;   /* drawn again in the motion pass (RECOMP_MV: an opaque, depth-writing draw of the main scene) */
	UsseDrawUniforms pvu;   /* the motion pass's second uniform block: vu with the same draw's SA of the previous frame (mv_prev) */
    unsigned char material_mask;
} BatchDraw;
/* between draws pos-1 and pos: the FRAGCOLOR copy of src into dst (view 0; the region (x, y, w, h): the draw's
 * scissor rectangle, all its fragments can read), or a view pass of src into dst (hoisted: a view of another
 * scene's target, put at pos 0 ahead of the scene's first render pass -- see batch_add_view). Kept sorted by pos. */
typedef struct { int pos, view, view_copy, view_blit, from_depth, hoisted, job, exact, last_shared, bounded_light; SDL_GPUTexture *src, *dst; uint32_t x, y, w, h; union { ViewU u; SDL_Rect partial; }; } BatchEvent;   /* job: a FRAGCOLOR copy's extent still being measured (fjobs[job - 1], fetch_join); exact: a byte copy even where fetch_blit (the target's texels are words) */
static struct {
	BatchDraw *d; int n, cap;
	BatchEvent *ev; int nev, evcap;
	SDL_GPUTexture *color, *depth;
	int clear_ds, debug_clear; float clear_z; uint8_t clear_s;
	int nq; uint32_t qaddr[256]; uint8_t qset[256], qmiss[256];   /* the batch's visibility queries: slot k counts into guest word qaddr[k] */
	SDL_GPUTexture *mv; int mv_clear;   /* the scene's motion target (RECOMP_MV) and whether its pass clears it first */
	int atlas_tiles, can_split;
	unsigned char atlas_region[6];
	int bloom_clear;                    /* the scene is the bloom pyramid's atlas and this is its first pyramid pass of the frame: the color pass clears it (the stale-tile ghosts, 2026-11-29) */
} batch;
static uint64_t t_flush;   /* every flush's time, counted into t_total by batch_flush itself wherever it happens (gfx_gpu_draw leaves the nested ones out of its own) */
static uint32_t n_batch_additive;   /* this frame's FRAGCOLOR draws blended ONE/ONE instead of copied (gfx_gpu_draw) */
static uint32_t n_fetch_narrowed;   /* this frame's FRAGCOLOR copies narrowed to their draw's extent (fetch_narrow) */
static uint32_t n_batch_cmd, n_batch_pass, n_batch_draws, n_batch_fetch, n_batch_views, n_views_hoisted, n_views_inorder, n_views_alone;   /* the view passes: at the head of the scene's command buffer, in draw order (a render-pass split), in their own command buffer (RECOMP_GPU_VIEW_HOIST=0) */
static struct { const char *why; uint32_t n; } flush_why[16]; static int n_flush_why;
/* A FRAGCOLOR copy narrowed to the pixels its draw can cover. The copy's bytes were the cost, not the pass split: at 2x and
 * 32:9 Killzone's ~130 copies a frame took 5 ms of a 12.6 ms median frame (7.8 ms with 1x1 copies, the same 750 frames), and
 * its FRAGCOLOR draws cover 0.1-1.5% of the target (a decal, a lit sprite) while each copied its whole scissor. The extent
 * is the draw's own vertex program run on the CPU over every distinct vertex (gfx_bounds_prepare/run/result, cached),
 * mapped as gfx_soft.c maps it, plus a guest pixel each side. The runs go to RECOMP_FETCH_BBOX_THREADS workers (half the
 * logical processors, 1 to 4: a Steam Deck's 8 give 4; 0 on the render thread), at ~2.5 us a vertex too slow for it, and the flush that issues the copies waits for them
 * (fetch_join). Anything it can't be sure of keeps the whole scissor: more than RECOMP_FETCH_BBOX_MAX indices (384, or 768 for light snapshots; 0
 * never narrows), a vertex behind the eye, a program beyond the interpreter, vertex textures (a GPU target's guest bytes
 * may be stale) and HUD draws (hud_layout moves them at the flush). */
#define FN_JOBS 1024
static struct FetchJob {
	GfxBoundsJob *j; int ready;   /* ready: gfx_bounds_run is done (or the result was cached) */
	int vset, vdis, volume; float xoff, xscale, yoff, yscale; uint32_t vw, h; int sx0, sy0, sx1, sy1, kx, ky;   /* the draw's viewport and scissor (guest pixels), the scene's render scale */
} fjobs[FN_JOBS];
static int fn_n, fn_next, fn_done, fn_threads = -1;
static pthread_mutex_t fn_m = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t fn_work = PTHREAD_COND_INITIALIZER, fn_fin = PTHREAD_COND_INITIALIZER;
static void *fn_worker(void *arg) {
	(void)arg;
	pthread_mutex_lock(&fn_m);
	for (;;) {
		while (fn_next >= fn_n) pthread_cond_wait(&fn_work, &fn_m);
		struct FetchJob *f = &fjobs[fn_next++];
		pthread_mutex_unlock(&fn_m);
		gfx_bounds_run(f->j);
		pthread_mutex_lock(&fn_m);
		f->ready = 1;
		/* fetch_join waits for the entire batch under fn_m. */
		if (++fn_done == fn_n) pthread_cond_signal(&fn_fin);
	}
	return 0;
}
/* Measured smaller transfers, but live pacing is still under review.
 * Only the render thread reads the option or queues a partial region. */
/* These indexed lists are generated with one PA block per occurrence.
 * Keep a complete snapshot when any vertex, transform or binding is uncertain. */
extern int gfx_bounds_enable_particles(GfxBoundsJob *, uint32_t);
extern int gfx_bounds_particles_state(const GfxBoundsJob *);
static int particle_bounds_enabled(void) {
    static int enabled = -1;
    if (enabled < 0) {
        const char *opt = getenv("RECOMP_CODBOD_PARTICLE_BOUNDS");
        const char *driver = SDL_GetGPUDeviceDriver(gpu());
        enabled = driver && !strcmp(driver, "vulkan") && (!opt || !strcmp(opt, "1"));
    }
    return enabled;
}
static int partial_pending;
static int light_volume_bounds_enabled(void) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *v = getenv("RECOMP_CODBOD_LIGHT_VOLUME_BOUNDS");
		enabled = v && !strcmp(v, "1");
	}
	return enabled;
}
static void fetch_apply(struct FetchJob *f, BatchEvent *e) {
	float b[6];
	int partial = f->volume && gfx_bounds_is_partial(f->j);
    const int particles=f->volume==3 ? gfx_bounds_particles_state(f->j) : 0;
	if (particles==4) {
        /* Retain the draw and ordering. Fully outside particles cannot
         * fetch a sample. Leave one logical pixel for the copy event. */
        const SDL_Rect a=physical_rect(f->kx,f->ky,0,0,1,1);
        if (!e->x && !e->y && a.x==0 && a.y==0 && a.w>0 && a.h>0 &&
            e->w>(uint32_t)a.w && e->h>(uint32_t)a.h) {
            e->partial=(SDL_Rect){0,0,(int)e->w,(int)e->h};
            e->w=(uint32_t)a.w; e->h=(uint32_t)a.h;
            e->bounded_light=2;
            n_fetch_narrowed++;
        }
        return;
    }
    if (!gfx_bounds_result(f->j, b) && !partial) return;
	float x[2], y[2];
	for (int k = 0; k < 2; k++) {
		float nx = b[k], ny = b[2 + k];
		if (f->vset && f->vdis) { x[k] = nx; y[k] = ny; }
		else if (f->vset) { x[k] = f->xoff + f->xscale * nx; y[k] = f->yoff + f->yscale * ny; }
		else { x[k] = (nx + 1) * 0.5f * (float)f->vw; y[k] = (1 - ny) * 0.5f * (float)f->h; }
	}
	float fx0 = floorf(fminf(x[0], x[1])) - 1, fx1 = ceilf(fmaxf(x[0], x[1])) + 1, fy0 = floorf(fminf(y[0], y[1])) - 1, fy1 = ceilf(fmaxf(y[0], y[1])) + 1;
    if (particles==3) { fx0-=3; fx1+=3; fy0-=3; fy1+=3; }
	if (!(fx0 < fx1 && fy0 < fy1)) return;   /* (a NaN) */
	/* Do not convert an unbounded or off-screen interval to integers. */
    /* Saturate fully outside intervals before any float-to-int conversion.
     * Preserve the existing one-pixel ordering event for ordinary jobs. */
    if (fx0 >= f->sx1 || fx1 <= f->sx0 || fy0 >= f->sy1 || fy1 <= f->sy0) {
        if (partial || particles==3) return;
        fx0=fx1=(float)f->sx0;
        fy0=fy1=(float)f->sy0;
    }
	int x0 = fx0 > f->sx0 ? (int)fx0 : f->sx0, x1 = fx1 < f->sx1 ? (int)fx1 : f->sx1, y0 = fy0 > f->sy0 ? (int)fy0 : f->sy0, y1 = fy1 < f->sy1 ? (int)fy1 : f->sy1;
	if (partial) {
		if (x1 > x0 && y1 > y0) {
			partial_pending = 1;
			e->partial = physical_rect(f->kx,f->ky,x0,y0,x1,y1);
		}
		return;
	}
    if (particles==3 && (x1<=x0 || y1<=y0)) return;
	if (x1 <= x0 || y1 <= y0) { x0 = f->sx0; y0 = f->sy0; x1 = x0 + 1; y1 = y0 + 1; }   /* off screen: draws nothing, a token copy keeps the event */
	SDL_Rect area=physical_rect(f->kx,f->ky,x0,y0,x1,y1);
    if (area.w<=0 || area.h<=0) return; /* Keep the prevalidated parent rectangle. */
    if (particles==3) {
        if (area.x<0 || area.y<0 || e->x || e->y ||
            (uint64_t)area.x+area.w>e->w || (uint64_t)area.y+area.h>e->h) return;
        e->partial=(SDL_Rect){0,0,(int)e->w,(int)e->h};
    }
    e->x=area.x; e->y=area.y; e->w=area.w; e->h=area.h;
	e->bounded_light = f->vset && !f->vdis && !partial && x1-x0>1 && y1-y0>1;
    if (particles==3) e->bounded_light=2;
	n_fetch_narrowed++;
}
static void fetch_narrow(const GfxDraw *d, const GfxVertexPacker *pack, const ShaderEntry *vs, BatchEvent *e, uint32_t vw, int sx0, int sy0, int sx1, int sy1) {
	static int lim = -1, automatic;
	if (lim < 0) {
		const char *v = getenv("RECOMP_FETCH_BBOX_MAX");
		automatic = !v;
		lim = v ? atoi(v) : 384;
		if (lim < 0) lim = 0;
		if (lim > GFX_BOUNDS_INDICES) lim = GFX_BOUNDS_INDICES;
	}
	if (fn_threads < 0) {
		const char *v = getenv("RECOMP_FETCH_BBOX_THREADS"); int nc = plat_cpu_count() / 2; fn_threads = v ? atoi(v) : nc < 1 ? 1 : nc > 4 ? 4 : nc;
		{	/* INSTR-31 phase 2: the tier's bbox-worker count and the process cap (legacy: unchanged) */
			const RecompPolicy *p = recomp_runtime_policy();
			if (!v && p->tier != RECOMP_TIER_LEGACY && p->fetch_bbox_workers && (int)p->fetch_bbox_workers < fn_threads) fn_threads = (int)p->fetch_bbox_workers;
			{ int cap = (int)recomp_policy_thread_count((uint32_t)fn_threads); if (cap < fn_threads) fn_threads = cap; }
		}
		if (fn_threads < 1) fn_threads = 1;
		for (int i = 0; i < fn_threads; i++) { pthread_t t; if (pthread_create(&t, 0, fn_worker, 0)) { fn_threads = i; break; } pthread_detach(t); }
	}
	if (!d->count || d->count > GFX_BOUNDS_INDICES || vs->nsmp || fn_n >= FN_JOBS) return;
	const int light = scene_entry && target_retains_extended_srgb(scene_entry) &&
	                  codbod_lighting_surface(&scene_target) && codbod_lighting_roles_enabled();
	if (d->count > (uint32_t)lim && !(automatic && light)) return;
	struct FetchJob *f = &fjobs[fn_n];   /* (fn_n moves only here and in fetch_join, both the render thread's) */
	if (!f->j && !(f->j = gfx_bounds_job_new())) return;
	int r = gfx_bounds_prepare_packed(f->j, d, pack);
	if (!r) return;
	f->volume = light && r == 1 && light_volume_bounds_enabled() && d->count >= 6 && gfx_prim_tris(d->prim,d->count) &&
		!d->viewport_disabled && d->viewport_set &&
		fabsf(d->vp_xscale) >= 1 && fabsf(d->vp_xscale) <= 2048 &&
		fabsf(d->vp_yscale) >= 1 && fabsf(d->vp_yscale) <= 2048 &&
		fabsf(d->vp_xoff) <= 4096 && fabsf(d->vp_yoff) <= 4096;
	if (f->volume) gfx_bounds_enable_volume(f->j);
    if (r==1 && !f->volume && vs->hash==0x2c35d201u && !vs->hash2 && d->fprog &&
        d->indices && !d->prim && (d->count==276 || d->count==300) &&
        d->viewport_set && !d->viewport_disabled && vw==720 && scene_entry && scene_entry->height==408 &&
        d->vp_xscale==360.f && d->vp_yscale==-204.f &&
        d->vp_xoff==360.f && d->vp_yoff==204.f && !vs->points &&
        sx0==0 && sy0==0 && sx1==720 && sy1==408 &&
        !e->exact && !e->view && compact_game_streams() && particle_bounds_enabled()) {
        const UsseProgram *fragment=usse_get(d->fprog);
        if (fragment && usse_program_hash(fragment)==0x2ae4a102u &&
            gfx_bounds_enable_particles(f->j,d->count)) f->volume=3;
    }
	f->vset = d->viewport_set; f->vdis = d->viewport_disabled; f->xoff = d->vp_xoff; f->xscale = d->vp_xscale; f->yoff = d->vp_yoff; f->yscale = d->vp_yscale;
	f->vw = vw; f->h = scene_entry->height; f->sx0 = sx0; f->sy0 = sy0; f->sx1 = sx1; f->sy1 = sy1; f->kx = scene_sx; f->ky = scene_sy;
	if (r == 2 || !fn_threads) { if (r == 1) gfx_bounds_run(f->j); fetch_apply(f, e); return; }   /* cached, or no workers: now */
	/* Stencil variants frequently use identical meshes. Share the
	 * pending bounds calculation, not the draw or its snapshot. */
	if (light && fn_n) {
		const struct FetchJob *p = &fjobs[fn_n - 1];
		if (p->volume == f->volume && p->vset == f->vset && p->vdis == f->vdis && p->vw == f->vw && p->h == f->h &&
		    p->xoff == f->xoff && p->xscale == f->xscale && p->yoff == f->yoff && p->yscale == f->yscale &&
		    p->sx0 == sx0 && p->sy0 == sy0 && p->sx1 == sx1 && p->sy1 == sy1 &&
		    p->kx == f->kx && p->ky == f->ky && gfx_bounds_same_inputs(f->j, p->j)) {
			e->job = fn_n;
			return;
		}
	}
	f->ready = 0; e->job = fn_n + 1;
	pthread_mutex_lock(&fn_m);
	++fn_n;
	/* Workers check the queue again while holding this same mutex.
	 * With every worker running, nobody can be waiting on fn_work. */
	if (fn_next - fn_done < fn_threads) pthread_cond_signal(&fn_work);
	pthread_mutex_unlock(&fn_m);
}
static void fetch_join(void) {   /* (batch_flush, before it issues the copies) every queued run done, each event its extent */
	if (!fn_n) return;
	pthread_mutex_lock(&fn_m); while (fn_done < fn_n) pthread_cond_wait(&fn_fin, &fn_m); pthread_mutex_unlock(&fn_m);
	for (int i = 0; i < batch.nev; i++) if (batch.ev[i].job) { fetch_apply(&fjobs[batch.ev[i].job - 1], &batch.ev[i]); batch.ev[i].job = 0; }
	pthread_mutex_lock(&fn_m); fn_n = fn_next = fn_done = 0; pthread_mutex_unlock(&fn_m);
}
static int batch_uses(SDL_GPUTexture *tex) {
	if (!tex) return 0;
	for (int i = 0; i < batch.n; i++) for (int k = 0; k < batch.d[i].ntsb; k++) if (batch.d[i].tsb[k].texture == tex) return 1;
	for (int i = 0; i < batch.n; i++) for (int k = 0; k < batch.d[i].nvtsb; k++) if (batch.d[i].vtsb[k].texture == tex) return 1;
	for (int i = 0; i < batch.nev; i++) if (batch.ev[i].src == tex || batch.ev[i].dst == tex) return 1;
	return 0;
}
static int batch_uses_pipe(const PipeEntry *p) { for (int i = 0; i < batch.n; i++) if (batch.d[i].pipe == p) return 1; return 0; }
static void batch_retire(SDL_GPUTexture *tex, const char *why) { if (tex && (batch.n || batch.nev) && batch_uses(tex)) batch_flush(why); }
static uint32_t batch_gen;   /* batches flushed so far (mv_pend: a pending draw's batch still open) */
static struct { int idx; uint32_t gen, vprog; } mv_pend_d[64];   /* this frame's unmatched motion draws no sibling had matched yet (mv_sib_apply) */
/* Reserve an entire append before exposing any slots, including the
 * dependency between a draw and its fetch, motion or visibility work. */
static void *batch_grow(void *p, int *capacity, int used, int add, int first, size_t size) {
	if (used < 0 || add < 1 || add > INT32_MAX - used) return NULL;
	const int need = used + add;
	int cap = *capacity ? *capacity : first;
	while (cap < need) {
		if (cap > INT32_MAX/2) return NULL;
		cap *= 2;
	}
	if ((size_t)cap > SIZE_MAX / size) return NULL;
	void *next = realloc(p, (size_t)cap * size);
	if (next) *capacity = cap;
	return next;
}
static int batch_reserve(int draws, int events) {
	if (batch.cap - batch.n < draws) {
		BatchDraw *d = batch_grow(batch.d, &batch.cap, batch.n, draws, 256, sizeof *d);
		if (!d) return 0;
		batch.d = d;
	}
	if (batch.evcap - batch.nev < events) {
		BatchEvent *ev = batch_grow(batch.ev, &batch.evcap, batch.nev, events, 64, sizeof *ev);
		if (!ev) return 0;
		batch.ev = ev;
	}
	return 1;
}
static BatchDraw *batch_add(void) {
	BatchDraw *b = &batch.d[batch.n++]; b->hud = 0;
	return b;
}
static BatchEvent *batch_event(void) {

	BatchEvent *e = &batch.ev[batch.nev++]; memset(e, 0, sizeof *e); e->pos = batch.n;
	return e;
}
/* view_render's pass, into whichever command buffer: the full-screen triangle decoding src into dst */
static int view_pass_rect(SDL_GPUCommandBuffer *cmd, SDL_GPUTexture *dst, SDL_GPUTexture *src, int from_depth, const ViewU *u, const SDL_Rect *dirty) {
	if (!cmd || !dst || !src) return 0;
	SDL_GPUSampler *sampler = nearest_sampler();
	if (!sampler) return 0;
	SDL_GPUColorTargetInfo ct = { .texture = dst, .load_op = dirty ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_DONT_CARE, .store_op = SDL_GPU_STOREOP_STORE };
	int baked = 0;
	SDL_GPUGraphicsPipeline *chosen = 0;
	if (!from_depth && !dirty && u->identity_fetch && exact_view_backend() &&
	    (chosen = identity_view_pipeline((SDL_GPUTextureFormat)u->vfmt))) {
		baked = 1;
	} else if (!from_depth && !dirty && wide_material_pipe && u->exact_view == 2 &&
	    u->vfmt == SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT) {
		chosen = wide_material_pipe;
		if (exact_view_trace) fprintf(stderr, "P32K 7 %u %u %u %u\n", u->scale, u->scale_y, u->mode, u->vfmt);
	} else if (exact_view_pipe[!!from_depth] && u->exact_view == 1) {
		chosen = exact_view_pipe[!!from_depth];
		if (exact_view_trace) fprintf(stderr, "P32K %d %u %u %u %u\n", from_depth ? 6 : 5, u->scale, u->scale_y, u->mode, u->vfmt);
	} else chosen = view_pipeline_for(from_depth, u, &baked);
	if (!chosen) return 0;
	SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(cmd, &ct, 1, 0);
	if (!rp) return 0;
	SDL_BindGPUGraphicsPipeline(rp, chosen);   /* RECOMP_GPU_VIEW_FAST: a per-view baked pipeline (no uniform buffer -- u is baked into it) or the general one at u's format */
	SDL_GPUTextureSamplerBinding b = { src, sampler }; SDL_BindGPUFragmentSamplers(rp, 0, &b, 1);
	if (!baked) SDL_PushGPUFragmentUniformData(cmd, 0, u, 16 * sizeof(uint32_t));
	if (dirty) SDL_SetGPUScissor(rp, dirty);
	SDL_DrawGPUPrimitives(rp, 3, 1, 0, 0);
	SDL_EndGPURenderPass(rp);
	return 1;
}
static int view_pass(SDL_GPUCommandBuffer *cmd, SDL_GPUTexture *dst, SDL_GPUTexture *src, int from_depth, const ViewU *u) {
	return view_pass_rect(cmd, dst, src, from_depth, u, NULL);
}
/* OPT42: the four redundant views cost enough at 4x on NVIDIA Vulkan
 * to improve live pacing. OPT45: the vendor prefix and the 4x pin were
 * validation scope, not correctness (report/opt45/scale-coupling-static.md
 * -- every eligibility check in atlas_refresh is relative and guest memory
 * stays 1x), so they become a per-adapter capability memo, the
 * view_format_supported pattern: the decision is cached per device change,
 * and an adapter the table does not admit keeps the full path. Each row is
 * one measured (driver, device prefix, scene scale) qualification. The RTX
 * 4060 row carries the OPT42 byte evidence (report/opt42/README.md); the
 * Radeon row is structurally eligible but qualified=false until its own 2x
 * byte battery passes (report/opt45/), so its default stays the full path
 * and only RECOMP_CODBOD_ATLAS_REFRESH_ADAPT=<key> admits it, for the
 * qualification runs. RECOMP_CODBOD_ATLAS_REFRESH=0 still wins over every
 * row. */
typedef struct {
	const char *key;      /* the RECOMP_CODBOD_ATLAS_REFRESH_ADAPT value that selects the row */
	const char *driver;   /* SDL_GetGPUDeviceDriver */
	const char *device;   /* SDL_PROP_GPU_DEVICE_NAME_STRING prefix */
	int scale;            /* the scene scale the row's qualification holds at */
	int qualified;        /* 1: the row's own byte evidence exists; 0: opt-in only, default full path */
} AtlasAdapter;
static const AtlasAdapter atlas_adapters[] = {
	{ "nvidia-4x", "vulkan", "NVIDIA ", 4, 1 },
	{ "amd-2x", "vulkan", "AMD Radeon", 2, 0 },
};
static int atlas_partial_updates(void) {
#if defined(_WIN32)
	static SDL_GPUDevice *last;
	static const AtlasAdapter *row;
	SDL_GPUDevice *dev = gpu();
	if (!dev) return 0;
	if (dev != last) {
		const char *driver = SDL_GetGPUDeviceDriver(dev);
		const char *name = SDL_GetStringProperty(SDL_GetGPUDeviceProperties(dev), SDL_PROP_GPU_DEVICE_NAME_STRING, "");
		const char *opt = getenv("RECOMP_CODBOD_ATLAS_REFRESH");
		const char *adapt = getenv("RECOMP_CODBOD_ATLAS_REFRESH_ADAPT");
		row = NULL;
		if (driver && name && !(opt && *opt == '0'))
			for (size_t i = 0; i < sizeof atlas_adapters / sizeof *atlas_adapters; i++) {
				const AtlasAdapter *a = &atlas_adapters[i];
				if (strcmp(driver, a->driver) || strncmp(name, a->device, strlen(a->device))) continue;
				if (a->qualified || (adapt && !strcmp(adapt, a->key))) row = a;
				break;   /* the first identity match decides, so one row can never shadow a later one */
			}
		last = dev;
	}
	/* the scale is each row's own qualification axis, re-checked per call
	 * like the old pin was: atlas_refresh's eligibility stays scale-free */
	return row && scene_sx == row->scale && scene_sy == row->scale;
#else
	return 0;
#endif
}
/* Within one verified six-quad atlas generation only one padded region
 * changed since the preceding decode. The destination must be the same
 * texture and we must have seen exactly one intervening producer. */
static int atlas_refresh(const BatchEvent *prev, const BatchEvent *cur, SDL_Rect *rect) {
	const ViewU *u = &cur->u;
	if (!prev->view || prev->from_depth || cur->from_depth || prev->src != batch.color ||
	    cur->src != batch.color || prev->dst != cur->dst || cur->pos < 2 || cur->pos > 5 ||
	    prev->pos != cur->pos - 1 || memcmp(&prev->u, u, sizeof *u) ||
	    !u->full_atlas || u->mode || u->off_bytes || u->tex_stride != 1024 || u->tgt_stride != 1024 ||
	    u->tex_bpp != 8 || u->tgt_bpp != 8 || u->tgt_w != 1024 || u->tgt_h != 256 ||
	    u->scale != scene_sx || u->scale_y != scene_sy || u->ms_x || u->ms_y) return 0;
	const BatchDraw *draw = &batch.d[prev->pos];
	if (draw->vp.x || draw->vp.y || draw->vp.w != 1024 * scene_sx || draw->vp.h != 256 * scene_sy) return 0;
	const SDL_Rect a = atlas_regions[batch.atlas_region[prev->pos]];
	*rect = (SDL_Rect){ a.x * scene_sx, a.y * scene_sy, a.w * scene_sx, a.h * scene_sy };
	return 1;
}
/* ---------------------------------------------------------------- GXM transfers on the GPU
 * sceGxmTransferDownscale (gxm_sony.c) runs on the CPU over guest memory, so a source the GPU drew had to come down first (a
 * fence wait on all the GPU work queued so far, then a download), and the destination went back up as a texture at its next
 * use. Killzone downscales its streak strip (the bottom 384x64 of an sRGB 384x192 target) four times a frame, each level the
 * next one's source. On a discrete GPU (the RTX laptop, Windows) that first download was 4.3 ms a frame, 42 s of a 7-minute
 * session (2026-10-23). When the source is a plain U8U8U8U8 colour target holding the rows whole, the box filter runs on the
 * GPU instead (the view shader's modes 7 and 8, on the stored bytes as the hardware's is). The destination becomes a GPU target
 * over its memory, at the source's render scale: the next level's source, and what later draws sample (target_view).
 * Guest memory under it is behind until something reads it there: readback_enqueue's rule as for a scene's target (a small
 * one read back a frame later, a sampled one watched), a CPU write's download, a capture (which takes the CPU path).
 * Byte-exact on Metal and Vulkan (RECOMP_GPU_TRANSFER_CHECK=1). On by default (with Vulkan since 2026-10-26, Metal since 2026-11-17), with the snapshot (gpu_snap_on):
 * the two together took the last fence wait out of Killzone's frame, windowed at 3x and 21:9 on the RTX laptop 43 -> 55 fps
 * (2026-10-26; on 2026-10-23 the frame rate hadn't moved, with vsync's stall and the flare waits still in it). Their extra
 * resource churn made SDL crash in the window thread's submit until that thread took the renderer's lock too (window.c).
 * RECOMP_GPU_TRANSFER=0|1 picks. Returns 0 for the CPU path to do it. */
int gfxcap_active(void);   /* gfx_capture.c */
/* On Metal too since 2026-11-17: byte-exact there (RECOMP_GPU_TRANSFER_CHECK=1, 40 of Killzone's downscales: 0 bytes differ), and
 * with the snapshot it took the strip's per-frame wait and download out of the Mac's frame too (Killzone 1.00's recorded level,
 * unpaced: 76 -> 95 fps median of three on the M4 Pro) */
static int gpu_transfer_on(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_GPU_TRANSFER"); v = e && *e ? *e != '0' : 1; } return v; }
int gfx_gpu_transfer_downscale(uint32_t src, uint32_t sw, uint32_t sh, uint32_t sstride, uint32_t dst, uint32_t dstride) {
	if (!gpu() || !gpu_transfer_on() || gfxcap_active()) return 0;
	static int trace = -1; if (trace < 0) trace = getenv("RECOMP_GPU_TRANSFER_TRACE") != 0;   /* RECOMP_GPU_TRANSFER_TRACE=1: why a transfer stayed on the CPU */
#define DECLINE(why) do { if (trace) fprintf(stderr, "gpu transfer: downscale %ux%u %#x -> %#x stays on the CPU: %s\n", sw, sh, src, dst, why); return 0; } while (0)
	const uint32_t dw = sw / 2, dh = sh / 2;
	if (!dw || !dh || sstride % 4 || dstride != 4 * dw) DECLINE("its strides");   /* (a wider destination row: the pass would write the bytes past the rectangle too) */
	TargetEntry *s = 0;   /* the newest plain U8U8U8U8 colour target holding the source rows whole, at its own pitch */
	for (int i = 0; i < ntargets; i++) {
		TargetEntry *t = &targets[i];
		if (!t->color || t->type != 0 || (t->kind != TK_U8 && t->kind != TK_U8S) || (t->format & 0xF1800000u) || ((t->format >> 20) & 3)) continue;
		const uint32_t pitch = 4u * t->width; if (sstride != pitch || src < t->addr) continue;
		const uint32_t off = src - t->addr, x0 = off % pitch / 4u, y0 = off / pitch;
		if (off % 4u || x0 + sw > t->width || y0 + sh > t->height) continue;
		if (!s || t->gen > s->gen) s = t;
	}
	if (!s) {
		if (trace) for (int i = 0; i < ntargets; i++) { TargetEntry *t = &targets[i]; if (t->color && src >= t->addr && src < t->addr + 4u * t->width * t->height) fprintf(stderr, "gpu transfer:   over target %#x fmt %#x %ux%u kind %d type %u\n", t->addr, t->format, t->width, t->height, t->kind, t->type); }
		DECLINE("no plain U8U8U8U8 target holds the source");
	}
	if (scene_open && s == scene_entry) DECLINE("its source is the scene being drawn");
	if (dst < s->addr + 4u * s->width * s->height && dst + dstride * dh > s->addr) DECLINE("in place");   /* (in place, or into the scene being drawn: the CPU path's order) */
	GfxTarget dt = { dst, s->format, dw, dh, dw, 0 };
	/* Do not evict the source while allocating the destination. */
	s->used = ++target_clock;
	TargetEntry *d = get_target(&dt);
	if (!d || d == s || cod_fract(s->sx) || cod_fract(s->sy) || (scene_open && d == scene_entry) || d->sx != s->sx || d->sy != s->sy || d->kind != s->kind) DECLINE("its destination target (scale, kind)");
	SDL_GPUGraphicsPipeline *p = view_pipeline_general(0, kind_format(d->kind));
	if (!p) DECLINE("no view pipeline");
	batch_flush("transfer");   /* the pending draws (which may write the source, or sample the destination as it was) first */
	target_sync_for_gpu(s);
	ViewU u = {0}; u.off_bytes = src - s->addr; u.tgt_stride = u.tgt_w = s->width; u.tgt_h = s->height; u.mode = s->kind == TK_U8S ? 8u : 7u;
	u.scale = s->sx; u.scale_y = s->sy; u.vfmt = (uint32_t)kind_format(d->kind);
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
	if (!cmd) return 0;
	SDL_GPUColorTargetInfo ct = { .texture = d->color, .load_op = SDL_GPU_LOADOP_DONT_CARE, .store_op = SDL_GPU_STOREOP_STORE };
	SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(cmd, &ct, 1, 0);
	SDL_BindGPUGraphicsPipeline(rp, p);
	SDL_GPUTextureSamplerBinding b = { s->color, nearest_sampler() }; SDL_BindGPUFragmentSamplers(rp, 0, &b, 1);
	SDL_PushGPUFragmentUniformData(cmd, 0, &u, sizeof u);
	SDL_DrawGPUPrimitives(rp, 3, 1, 0, 0);
	SDL_EndGPURenderPass(rp);
	if (!SDL_SubmitGPUCommandBuffer(cmd)) return 0;
	d->cpu_dirty = 0; d->gpu_dirty = 1; d->gen = ++write_clock; d->reconstructed_gen = s->gen && s->reconstructed_gen == s->gen ? d->gen : 0; d->reconstructed_frame = s->reconstructed_frame; box_all(d); d->prev_drawn_frame = d->drawn_frame; d->drawn_frame = gpu_frame_no; d->used = ++target_clock;
	readback_enqueue(d);
	return 1;
#undef DECLINE
}
/* sceGxmTransferFill over a GPU colour target, on the GPU. On the CPU the fill wrote guest memory, so the target came down first
 * (a fence wait and a download of every byte), the fill ran over it, and the whole target went back up before its next draw.
 * Assassin's Creed III: Liberation clears its 704x576 F32F32 G-buffer (3.2 MB) with two fills a frame (1024 and 384 pixels of
 * four bytes a row: the hardware's widest fill is 1024), 8 ms of CPU fill on top of the download and upload (2026-11-22). A
 * zero fill (a clear: zero bits are zero in every texel format here) of a rectangle a linear target holds at its own pitch, in
 * whole pixels of it, becomes an upload of zeros into that texel rectangle (at the render scale), ordered after the pending
 * draws; guest memory under it stays behind as it does under any draw. Returns 0 for the CPU path to do it. */
static SDL_GPUTransferBuffer *zero_xb; static uint32_t zero_xb_size;
static SDL_GPUTransferBuffer *zero_buffer(uint32_t bytes) {   /* an upload buffer of zeros, kept (never written again, so never cycled) */
	if (zero_xb && zero_xb_size >= bytes) return zero_xb;
	if (zero_xb) { SDL_ReleaseGPUTransferBuffer(gpu(), zero_xb); zero_xb = 0; zero_xb_size = 0; }
	SDL_GPUTransferBufferCreateInfo ci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = bytes };
	SDL_GPUTransferBuffer *b = SDL_CreateGPUTransferBuffer(gpu(), &ci); if (!b) return 0;
	void *p = SDL_MapGPUTransferBuffer(gpu(), b, false);
	if (!p) { SDL_ReleaseGPUTransferBuffer(gpu(), b); return 0; }
	memset(p, 0, bytes); SDL_UnmapGPUTransferBuffer(gpu(), b);
	zero_xb = b; zero_xb_size = bytes;
	return b;
}
int gfx_gpu_transfer_fill(uint32_t base, uint32_t w, uint32_t h, uint32_t stride, uint32_t color, uint32_t bytes) {
	if (!gpu() || !gpu_transfer_on() || gfxcap_active()) return 0;
	static int trace = -1; if (trace < 0) trace = getenv("RECOMP_GPU_TRANSFER_TRACE") != 0;
#define DECLINE(why) do { if (trace) fprintf(stderr, "gpu transfer: fill %ux%u at %#x stays on the CPU: %s\n", w, h, base, why); return 0; } while (0)
	if (!bytes || bytes > 4 || (bytes < 4 ? color & ((1u << (8 * bytes)) - 1) : color)) DECLINE("a colour other than zero");
	TargetEntry *t = 0; uint32_t x0 = 0, x1 = 0, y0 = 0;
	for (int i = 0; i < ntargets; i++) {   /* the newest linear colour target holding the rectangle's rows at its own pitch, in whole pixels */
		TargetEntry *e = &targets[i];
		if (!e->color || e->type != 0) continue;
		const uint32_t bpp = (uint32_t)target_bpp_entry(e), pitch = bpp * e->width;
		if (!bpp || stride != pitch || base < e->addr) continue;
		const uint32_t off = base - e->addr, xo = off % pitch, yy = off / pitch, xb = w * bytes;
		if (xo % bpp || xb % bpp || xo + xb > pitch || yy + h > e->height) continue;
		if (!t || e->gen > t->gen) { t = e; x0 = xo / bpp; x1 = (xo + xb) / bpp; y0 = yy; }
	}
	if (!t) DECLINE("no linear GPU target holds the rectangle at its own pitch");
	if (scene_open && t == scene_entry) DECLINE("it fills the scene being drawn");
	const uint32_t rw = TSX(t,x1)-TSX(t,x0), rh = TSY(t,y0+h)-TSY(t,y0);
    if (!rw || !rh) DECLINE("no physical sample in fill");
	SDL_GPUTransferBuffer *zb = zero_buffer(rw * rh * kind_bytes(t->kind));
	if (!zb) DECLINE("no upload buffer");
	batch_flush("transfer");   /* the pending draws (which may write the target) first */
	target_sync_for_gpu(t);    /* guest bytes newer than the texture elsewhere in it go up first */
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
	if (!cmd) return 0;
	SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
	SDL_GPUTextureTransferInfo src = { .transfer_buffer = zb, .offset = 0, .pixels_per_row = rw, .rows_per_layer = rh };
	SDL_GPUTextureRegion dst = { .texture = t->color, .x = TSX(t,x0), .y = TSY(t,y0), .w = rw, .h = rh, .d = 1 };
	SDL_UploadToGPUTexture(cp, &src, &dst, false);
	SDL_EndGPUCopyPass(cp);
	SDL_SubmitGPUCommandBuffer(cmd);
	t->gpu_dirty = 1; t->gen = ++write_clock; box_add(t, (int)x0, (int)y0, (int)x1, (int)(y0 + h)); t->used = ++target_clock;
	readback_enqueue(t);
	if (trace) fprintf(stderr, "gpu transfer: fill %ux%u at %#x on the GPU: target %#x pixels %u..%u rows %u..%u\n", w, h, base, t->addr, x0, x1, y0, y0 + h);
	return 1;
#undef DECLINE
}
/* A view pass recorded into the scene's command buffer. One sourced from the scene's own colour target or
 * depth surface goes in draw order (after the pending draws, which write it, before the draw that reads
 * the view: a render-pass split). One sourced from another scene's target is HOISTED to the head of the
 * command buffer, before the scene's first render pass: nothing pending writes its source (a batch holds
 * one scene's draws, all into the scene's attachments; an upload of the source flushes first, as its
 * src is pending -- batch_uses; a guest write only marks the target cpu_dirty) and nothing pending
 * sampled this view with older content (a view is rebuilt only when its source's gen changed, and a
 * pending draw that bound it keeps it in draw order below) -- so the pass reads the same data, writes
 * the same texture and runs in the same order relative to the scene that produced the source (already
 * submitted) as a pass in its own command buffer or a split would: byte-identical, without the
 * standalone command buffer (8 a frame on Unit 13's level) or the split's store and load of the
 * attachments at the render scale (2 a frame, its lighting scene's shadow mask and SSAO views).
 * Returns 0 only with RECOMP_GPU_VIEW_HOIST=0 and no pending draw: view_render then submits its own. */
static int view_hoist(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_GPU_VIEW_HOIST"); v = !(e && *e == '0'); } return v; }
static int batch_add_view(SDL_GPUTexture *dst, SDL_GPUTexture *src, int from_depth, const ViewU *u, uint32_t copy_w, uint32_t copy_h) {
	int self = scene_entry && (src == scene_entry->color || (scene_target.depth && src == scene_entry->depth));   /* (scene_entry, not batch.color/depth: those are set by the first recorded draw) */
	int hoist = view_hoist() && !self && !batch_uses(dst);
	if (!view_hoist() && !batch.n) { n_views_alone++; n_batch_views++; return 0; }
	if (!batch_reserve(0, 1)) return batch.n || batch.nev ? -1 : 0;
	BatchEvent *e = batch_event(); e->view = 1; e->view_copy = u->copy_view; e->view_blit = u->blit_view && !u->copy_view; e->dst = dst; e->src = src; e->from_depth = from_depth; e->u = *u;
	if (e->view_copy || e->view_blit) { e->x = 0; e->y = 0; e->w = copy_w; e->h = copy_h; }
	if (hoist) {   /* to the front, after the pos-0 events already there (in-order views of a scene without a draw yet, an earlier hoisted view): the list stays sorted by pos */
		int k = 0; while (k < batch.nev - 1 && batch.ev[k].pos == 0) k++;
		if (k < batch.nev - 1) { BatchEvent tmp = *e; memmove(&batch.ev[k + 1], &batch.ev[k], (size_t)(batch.nev - 1 - k) * sizeof *e); batch.ev[k] = tmp; e = &batch.ev[k]; }
		e->pos = 0; e->hoisted = 1; n_views_hoisted++;
	} else n_views_inorder++;
	n_batch_views++;
	return 1;
}
static int fence_stats_on(void); static void fence_mark(int present);   /* RECOMP_GPU_FENCE_STATS (defined before apply_render_scale, below) */
static char fm_tag[320];   /* RECOMP_GPU_FENCE_TRACE: the tag of the next fence mark, what the command buffer held (batch_flush fills it) */
/* the batch's HUD draws, laid out (at its flush: all of a scene's are known by then). Each draw is narrowed k times about
 * an anchor its group decides: a draw mostly (60%) inside another's box joins that one (the minimap's compass letter, an
 * icon on a banner); a group reaching the outer 6% of the screen keeps its distance from that edge, and so does a group
 * next to one that does (the Valor icon, its rank, the balance's symbol and digits, the labels above them: separate
 * draws side by side); a small
 * group about the centre keeps the centre (the crosshair's ticks); any other keeps its own centre -- objective markers
 * are drawn where the game projects their target (with the widened camera), so they stay on it. 16:9: the edge groups
 * close in to a centred 16:9 frame (their anchor the centre), the rest as in edges. */
static void hud_layout(void) {
	const float k = window_aspect_widen();
	int idx[256], n = 0;
	for (int i = 0; i < batch.n && n < 256; i++) if (batch.d[i].hud) idx[n++] = i;
	if (!n || k < 1.01f) return;
	int par[256]; float g[256][4];
	for (int a = 0; a < n; a++) {   /* containment: the largest earlier draw holding 60% of this one's box -- a panel's contents
		 * come after it; what was drawn before is behind it (Uncharted's main-menu labels under a dialog, which went with it) */
		const float *A = batch.d[idx[a]].hud_b; float areaA = (A[1] - A[0]) * (A[3] - A[2]), best = 0; par[a] = a;
		for (int c = 0; c < a; c++) {
			const float *C = batch.d[idx[c]].hud_b; float areaC = (C[1] - C[0]) * (C[3] - C[2]);
			if (areaC <= areaA || areaC <= best) continue;
			float ix = fminf(A[1], C[1]) - fmaxf(A[0], C[0]), iy = fminf(A[3], C[3]) - fmaxf(A[2], C[2]);
			if (ix > 0 && iy > 0 && ix * iy >= 0.6f * areaA) { par[a] = c; best = areaC; }
			else if (areaA <= 0 && A[0] >= C[0] && A[1] <= C[1] && A[2] >= C[2] && A[3] <= C[3]) { par[a] = c; best = areaC; }   /* (a degenerate box: a point or a line inside) */
		}
	}
	for (int a = 0; a < n; a++) { int r = a, guard = 0; while (par[r] != r && guard++ < 256) r = par[r]; par[a] = r; }
	for (int a = 0; a < n; a++) if (par[a] == a) memcpy(g[a], batch.d[idx[a]].hud_b, sizeof g[a]);
	for (int a = 0; a < n; a++) if (par[a] != a) { const float *A = batch.d[idx[a]].hud_b; float *G = g[par[a]];
		G[0] = fminf(G[0], A[0]); G[1] = fmaxf(G[1], A[1]); G[2] = fminf(G[2], A[2]); G[3] = fmaxf(G[3], A[3]); }
	/* a panel drawn as two halves meeting at the centre line is one group (Uncharted's dialogs: two mirrored quads, each
	 * reaching past its screen edge with transparent margin -- anchored to their edges, the dialog split in two on an
	 * ultrawide, its buttons with it; captures frame_1074 and frame_1853, 2026-10-22) */
	for (int a = 0; a < n; a++) if (par[a] == a) for (int c = 0; c < n; c++) if (c != a && par[c] == c) {
		const float *A = g[a], *C = g[c], hmin = fminf(A[3] - A[2], C[3] - C[2]), oy = fminf(A[3], C[3]) - fmaxf(A[2], C[2]);
		if (fabsf(A[1] - C[0]) > 0.04f || fabsf(A[1]) > 0.06f || A[0] > -0.2f || C[1] < 0.2f || oy < 0.5f * hmin) continue;
		if (fabsf(A[2] - C[2]) > 0.03f || fabsf(A[3] - C[3]) > 0.03f) continue;   /* mirrored halves share their top and bottom: not a neighbour that happens to touch the centre (Uncharted's chapter cards under its dialog) */
		for (int x = 0; x < n; x++) if (par[x] == c) par[x] = a;
		g[a][0] = fminf(A[0], C[0]); g[a][1] = fmaxf(A[1], C[1]); g[a][2] = fminf(A[2], C[2]); g[a][3] = fmaxf(A[3], C[3]);
	}
	float anc[256]; int edge[256];   /* per group root: its anchor, and whether it's an edge group (one that crosses the centre never is) */
	for (int a = 0; a < n; a++) if (par[a] == a) { edge[a] = g[a][0] < -0.88f && g[a][1] < 0 ? -1 : g[a][1] > 0.88f && g[a][0] > 0 ? 1 : 0; anc[a] = 0; }
	for (int pass = 0, changed = 1; changed && pass < 16; pass++) {   /* a row beside an edge group: the same edge */
		changed = 0;
		for (int a = 0; a < n; a++) if (par[a] == a && !edge[a] && !(g[a][0] < 0 && g[a][1] > 0)) for (int c = 0; c < n; c++) if (par[c] == c && edge[c]) {
			const float *A = g[a], *C = g[c];
			/* neighbours: side by side (or one above the other) -- from touching, a sliver of overlap included, to a small
			 * gap -- and lined up over half the smaller one's height (width); a wide overlap (subtitles across the
			 * minimap's box) is no neighbour */
			float gx = fmaxf(A[0], C[0]) - fminf(A[1], C[1]), gy = fmaxf(A[2], C[2]) - fminf(A[3], C[3]);   /* the gap on each axis, negative where they overlap */
			float ox = -gx, oy = -gy, wmin = fminf(A[1] - A[0], C[1] - C[0]), hmin = fminf(A[3] - A[2], C[3] - C[2]);
			int beside = gx > -0.02f && gx < 0.08f && oy > 0.5f * hmin, above = gy > -0.02f && gy < 0.08f && ox > 0.5f * wmin;
			if (beside || above) { edge[a] = edge[c]; changed = 1; break; }
		}
	}
	for (int a = 0; a < n; a++) if (par[a] == a) {
		const float cx = 0.5f * (g[a][0] + g[a][1]), w = g[a][1] - g[a][0];
		anc[a] = edge[a] ? (hud_mode_cur == 1 ? 0.0f : (float)edge[a]) : (fabsf(cx) < 0.15f && w < 0.5f) ? 0.0f : cx;
	}
	{	static int log = -1; if (log < 0) { const char *e = getenv("RECOMP_HUD_LOG"); log = e ? atoi(e) : 0; }
		if (log >= 2) for (int a = 0; a < n; a++) if (par[a] == a) {   /* RECOMP_HUD_LOG=2: the groups */
			int m = 0; for (int x = 0; x < n; x++) m += par[x] == a;
			fprintf(stderr, "    hud group %d: %d draws, x %.3f..%.3f y %.3f..%.3f, edge %d, anchor %.3f\n", a, m, g[a][0], g[a][1], g[a][2], g[a][3], edge[a], anc[a]);
		}
	}
	for (int a = 0; a < n; a++) {
		SDL_GPUViewport *vp = &batch.d[idx[a]].vp; const float A = anc[par[a]];
		vp->x += 0.5f * (A + 1.0f) * vp->w * (1.0f - 1.0f / k); vp->w /= k;   /* NDC A lands where it did; everything about it 1/k as wide */
		n_hud_draws++;
	}
}
/* Lighting variants fetch the previous color with texelFetch at FragCoord.
 * A second draw can reuse the first copy if its stencil test cannot pass
 * at any sample written by the first. Preserve every draw and stencil op. */
static int light_fetch_disjoint(const BatchDraw *a, const BatchDraw *b) {
	const PipeEntry *p = a->pipe, *q = b->pipe;
	if (!p->fetch || !q->fetch || !p->has_depth || !q->has_depth ||
	    !p->stencil_ok || !q->stencil_ok ||
	    p->stencil_fail || p->depth_fail || q->stencil_fail || q->depth_fail) return 0;
	const unsigned mask = q->stencil_cmask;
	const unsigned ref = b->stencil_ref & mask;
	if (!p->depth_pass && p->stencil_func == 2 && q->stencil_func == 2)
		return ((a->stencil_ref ^ b->stencil_ref) & mask & p->stencil_cmask) != 0;
	/* ZERO after a passing fragment excludes the following positive
	 * reference <= stencil test when every bit it reads is cleared. */
	if (p->depth_pass == 1 && (p->stencil_wmask & mask) == mask &&
	    q->stencil_func == 3 && ref != 0) return 1;
	/* REPLACE fixes every bit tested by the next light. A strict
	 * LESS fails on equality regardless of operand order. */
	if ((p->stencil_wmask & mask) != mask || p->depth_pass != 2) return 0;
	return q->stencil_func == 1 && (a->stencil_ref & mask) == ref;
}
static int overlap_hits;
static int light_overlap_enabled(void) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *v = getenv("RECOMP_CODBOD_LIGHT_OVERLAP");
		enabled = v && !strcmp(v, "1");
	}
	return enabled;
}

/* A larger snapshot is only useful for intersecting footprints. Keep
 * the ordinary stencil proof and never grow beyond their combined area. */
static int light_union(BatchEvent *a, const BatchEvent *b) {
	if (a->exact || b->exact || !a->w || !a->h || !b->w || !b->h ||
	    a->x >= b->x+b->w || b->x >= a->x+a->w ||
	    a->y >= b->y+b->h || b->y >= a->y+a->h) return 0;
	uint32_t x = a->x < b->x ? a->x : b->x, y = a->y < b->y ? a->y : b->y;
	uint32_t r = a->x+a->w, t = a->y+a->h;
	if (r < b->x+b->w) r = b->x+b->w;
	if (t < b->y+b->h) t = b->y+b->h;
	if ((uint64_t)(r-x)*(t-y) > (uint64_t)a->w*a->h + (uint64_t)b->w*b->h) return 0;
	overlap_hits++;
	a->x=x; a->y=y; a->w=r-x; a->h=t-y;
	return 1;
}

/* Reuse completed bounds before sharing modifies positions or unions.
 * Only tighten the original scissor for known point-light shaders. */
static void point_fetch_scissors(void) {
	static int enabled = -1, trace;
	if (enabled < 0) {
		const char *v = getenv("RECOMP_CODBOD_POINT_FETCH_SCISSOR");
		enabled = v && !strcmp(v, "1");
		trace = getenv("RECOMP_POINT_FETCH_COUNTS") != NULL;
	}
	if (!enabled || !batch.depth || !scene_entry || !target_retains_extended_srgb(scene_entry) ||
	    !codbod_lighting_roles_enabled() || !codbod_lighting_surface(&scene_target)) return;
	int hits = 0;
	uint64_t saved = 0;
	for (int k = 0; k < batch.nev; k++) {
		const BatchEvent *e = &batch.ev[k];
		if (e->view || e->exact || !e->bounded_light || e->pos < 0 || e->pos >= batch.n ||
		    e->src != batch.color || e->dst != scene_entry->fetch_copy) continue;
		BatchDraw *b = &batch.d[e->pos];
		const PipeEntry *p = b->pipe;
		if (b->hud || !p->fetch || p->vprog != 0xaaefaa12u ||
		    (p->fprog != 0x95234519u && p->fprog != 0x3ffeffb3u)) continue;
		SDL_Rect r = b->sc;
		if (r.x < 0 || r.y < 0 || r.w <= 0 || r.h <= 0 ||
		    e->x < (unsigned)r.x || e->y < (unsigned)r.y ||
		    e->x+e->w > (unsigned)(r.x+r.w) || e->y+e->h > (unsigned)(r.y+r.h) ||
		    (e->w == (unsigned)r.w && e->h == (unsigned)r.h)) continue;
		b->sc = (SDL_Rect){(int)e->x,(int)e->y,(int)e->w,(int)e->h};
		hits++;
		saved += (uint64_t)r.w*r.h - (uint64_t)e->w*e->h;
	}
	if (trace && hits) fprintf(stderr, "point-fetch %llu %d %llu\n",
	    (unsigned long long)gpu_frame_no, hits, (unsigned long long)saved);
}

static void share_light_fetches(void) {
	const int partial = partial_pending;
	partial_pending = 0;
	if (batch.nev < 2 || !scene_entry || !batch.depth || !target_retains_extended_srgb(scene_entry) ||
	    !codbod_lighting_roles_enabled()) return;
	int out = 0, previous = -1;
	for (int k = 0; k < batch.nev; k++) {
		const int last = previous;
		previous = batch.ev[k].pos;
		BatchEvent *e = &batch.ev[k], *first = out ? &batch.ev[out - 1] : NULL;
		if (first && !first->view && !e->view && e->src == batch.color && e->src == first->src &&
		    e->dst == first->dst && e->dst == scene_entry->fetch_copy &&
		    first->pos >= 0 && e->pos < batch.n && e->pos > first->pos && e->pos - first->pos <= 2 &&
		    last == e->pos - 1) {
			int safe = 1;
			for (int i = first->pos; i < e->pos; i++) {
				const BatchDraw *a = &batch.d[i], *b = &batch.d[e->pos];
				if (!light_fetch_disjoint(a, b) || (i > first->pos && a->pipe->depth_pass)) safe = 0;
			}
			if (safe && ((first->x == e->x && first->y == e->y && first->w == e->w && first->h == e->h) ||
			    (!partial && light_overlap_enabled() && light_union(first, e)))) {
				/* A shared snapshot must still cover every consumer. */
				if (partial && first->partial.w && (first->partial.x != e->partial.x ||
					first->partial.y != e->partial.y || first->partial.w != e->partial.w ||
					first->partial.h != e->partial.h)) first->partial.w = 0;
				first->last_shared = e->pos; n_batch_fetch--; continue;
			}
		}
		if (out != k) batch.ev[out] = *e;
		out++;
	}
	batch.nev = out;
	if (!partial) return;
	/* Preserve original sharing decisions, then narrow before grouping. */
	for (int k = 0; k < out; k++) {
		BatchEvent *e = &batch.ev[k];
		if (e->view) continue;
		SDL_Rect b = e->partial;
		if (b.w<=0 || b.h<=0) continue;
		e->x = b.x; e->y = b.y; e->w = b.w; e->h = b.h;
		n_fetch_narrowed++;
	}
}

static void batch_flush_body(const char *why);
static void batch_flush(const char *why) {
	if (batch_flushing) { static int said; if (!said++) fprintf(stderr, "    gpu: batch_flush (%s) called from inside batch_flush: ignored (a bug: report it)\n", why); return; }
	batch_flushing = 1; batch_flush_body(why); batch_flushing = 0;
	if (nview_released) view_released_free();   /* evicted view variants: nothing unsubmitted binds them now */
}
/* Most draws use short contiguous streams. Start with a quarter of
 * the maximum backing store, retaining the original single-draw limits.
 * Grow only between batches. SDL retains submitted buffers until their
 * commands finish. Fence history may conservatively cover an old ring. */
static uint32_t *vertex_map, *index_map;
static void finish_stream_uploads(void) {
	if (index_map) { SDL_UnmapGPUTransferBuffer(gpu(), iring_xfer); index_map = NULL; }
	if (vertex_map) { SDL_UnmapGPUTransferBuffer(gpu(), vring_xfer); vertex_map = NULL; }
}
static int reserve_stream(int index, uint32_t words) {
	uint32_t *capacity = index ? &iring_capacity : &vring_capacity;
	if (*capacity && words <= *capacity) return 1;
	uint32_t limit = index ? IRING_WORDS : VRING_WORDS;
	if (words > limit) return 0;
	uint32_t size = limit / 4;
	while (size < words) size *= 2;
	SDL_GPUBufferCreateInfo info = { .usage = index ? SDL_GPU_BUFFERUSAGE_INDEX : SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ, .size = size * 4 };
	SDL_GPUBuffer *buffer = SDL_CreateGPUBuffer(gpu(), &info);
	if (!buffer) return 0;
	SDL_GPUTransferBufferCreateInfo upload = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = size * 4 };
	SDL_GPUTransferBuffer *transfer = SDL_CreateGPUTransferBuffer(gpu(), &upload);
	if (!transfer) { SDL_ReleaseGPUBuffer(gpu(), buffer); return 0; }
	SDL_GPUBuffer **old = index ? &iring : &vring;
	SDL_GPUTransferBuffer **src = index ? &iring_xfer : &vring_xfer;
	if (*old) {
		batch_flush("stream growth"); ring_check(!batch.n && !batch.nev && !batch_flushing, "wrap");
		SDL_ReleaseGPUBuffer(gpu(), *old);
		SDL_ReleaseGPUTransferBuffer(gpu(), *src);
		if (index) { iring_pos = 0; iring_lap++; }
		else { vring_pos = 0; vring_lap++; }
	}
	*old = buffer; *src = transfer; *capacity = size;
	return 1;
}

/* A light snapshot is scratch, never the light history itself. Scene
 * changes submit the previous batch. SDL orders submissions and the
 * first blit repopulates every texel sampled by the new group. Move the
 * sole owning pointer, so resize/eviction still releases exactly once. */
static SDL_GPUTexture *take_light_scratch(const TargetEntry *dst, uint32_t width) {
	/* Experimental until balanced pacing and stability tests pass. */
	static int enabled = -1;
	if (enabled < 0) {
		const char *v = getenv("RECOMP_CODBOD_LIGHT_SCRATCH");
		enabled = v && !strcmp(v, "1");
	}
	if (!enabled) return NULL;
	for (int i = 0; i < ntargets; i++) {
		TargetEntry *src = &targets[i];
		if (src == dst || !src->fetch_copy || src->fetch_width != width ||
			src->width != dst->width || src->height != dst->height ||
			src->sx != dst->sx || src->sy != dst->sy || src->type != dst->type ||
			!target_retains_extended_srgb(src) || batch_uses(src->fetch_copy)) continue;
		SDL_GPUTexture *copy = src->fetch_copy;
		src->fetch_copy = NULL;
		src->fetch_width = 0;
		return copy;
	}
	return NULL;
}

/* A group reads one version of the colour target. A single rectangular
 * blit can fill adjacent footprints without another render-pass boundary.
 * Only merge a dense pair: at most 1/16 additional texels, and never
 * extend across a view, a format change or a different command position. */
static int light_chains(void) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *v = getenv("RECOMP_CODBOD_LIGHT_CHAINS");
		enabled = v && !strcmp(v, "2") ? 2 : v && !strcmp(v, "1");
	}
	return enabled;
}

static int merge_light_blits(BatchEvent *a, const BatchEvent *b, uint64_t area, int chains) {
	if (a->pos != b->pos || a->src != b->src || a->dst != b->dst ||
	    a->view || b->view || a->exact || b->exact) return 0;
	uint32_t x = a->x < b->x ? a->x : b->x, y = a->y < b->y ? a->y : b->y;
	uint32_t r = a->x + a->w, t = a->y + a->h;
	if (r < b->x + b->w) r = b->x + b->w;
	if (t < b->y + b->h) t = b->y + b->h;
	area += (uint64_t)b->w * b->h;
	if ((uint64_t)(r-x) * (t-y) > area + (chains == 2 ? 0 : area / (chains ? 4 : 16))) return 0;
	a->x = x; a->y = y; a->w = r-x; a->h = t-y;
	return 1;
}

/* Snapshot disjoint light footprints together. Stencil-shared draws
 * have the same bounds. Between footprints only cross draws with a
 * zero colour write mask. All depth/stencil operations stay in order. */
static void group_light_regions(void) {
	if (batch.nev < 2 || !scene_entry || !target_retains_extended_srgb(scene_entry) ||
	    !codbod_lighting_roles_enabled()) return;
	int start = 0, last = -1;
	int limits = 0, writes = 0, overlaps = 0, joined = 0, initial = 0;
	for (int i = 0; i < batch.nev; i++) {
		BatchEvent *e = &batch.ev[i];
		if (e->view || e->src != batch.color || e->dst != scene_entry->fetch_copy ||
		    e->pos < 0 || e->pos >= batch.n || !batch.d[e->pos].pipe->fetch) {
			start = i + 1;
			continue;
		}
		const int prev = last;
		last = e->last_shared ? e->last_shared : e->pos;
		if (i == start) { initial++; continue; }
		if (i - start >= (light_chains() == 1 ? 16 : 8) || e->pos <= prev || e->pos - prev > 8) { limits++;
			start = i;
			continue;
		}
		for (int j = prev + 1; j < e->pos; j++) {
			if (!batch.d[j].pipe->fp_disabled) { writes++; start = i; break; }
		}
		for (int j = start; j < i; j++) {
			const BatchEvent *a = &batch.ev[j];
			if (e->x < a->x + a->w && a->x < e->x + e->w &&
			    e->y < a->y + a->h && a->y < e->y + e->h) { overlaps++;
				start = i;
				break;
			}
		}
		if (start != i) joined++;
		e->pos = batch.ev[start].pos;
	}
	static int census = -1;
	if (census < 0) census = getenv("RECOMP_LIGHT_SPLIT_COUNTS") != NULL;
	if (census && overlap_hits) fprintf(stderr, "light unions %llu %d\n", (unsigned long long)gpu_frame_no, overlap_hits);
	overlap_hits = 0;
	if (census && initial)
		fprintf(stderr, "light splits %llu %d %d %d %d %d\n",
		        (unsigned long long)gpu_frame_no, initial, limits, writes, overlaps, joined);
}

/* A later binding can flush an earlier conversion while its consumer is
 * still on the stack, before it joins the batch. Remember failed handles
 * on the render thread. A successful draw only compares one serial. */
static struct {
	uint64_t serial;
	SDL_GPUTexture *dst[16];
} failed_views;
static int view_bindings_lost(uint64_t start, const SDL_GPUTextureSamplerBinding *frag, int nf,
                               const SDL_GPUTextureSamplerBinding *vert, int nv) {
	uint64_t count = failed_views.serial - start;
	if (count > 16) return 1;
	for (uint64_t i=0; i<count; i++) {
		SDL_GPUTexture *dst = failed_views.dst[(start+i) & 15u];
		for (int k=0; k<nf; ++k) if (frag[k].texture == dst) return 1;
		for (int k=0; k<nv; ++k) if (vert[k].texture == dst) return 1;
	}
	return 0;
}
/* A late failure cannot publish the cached generation. Omit only draws
 * reading the missing view until its next independent full definition.
 * A missed visibility SET stays conservatively visible like vis_unknown. */
static void batch_missing_view(int event) {
	static PipeEntry unavailable;
	SDL_GPUTexture *dst = batch.ev[event].dst;
	failed_views.dst[failed_views.serial++ & 15u] = dst;
	for (int i=0; i<nviews; ++i) if (views[i].tex == dst) {
		views[i].view_src = NULL;
		views[i].view_gen = 0;
		views[i].view_depth = 0;
	}
	int end = batch.n;
	for (int i=event+1; i<batch.nev; ++i) {
		if (batch.ev[i].view && batch.ev[i].dst == dst) { end = batch.ev[i].pos; break; }
	}
	for (int i=batch.ev[event].pos; i<end; ++i) {
		BatchDraw *d = &batch.d[i];
		int dependent = 0;
		for (int k=0; k<d->ntsb; k++) if (d->tsb[k].texture == dst) dependent=1;
		for (int k=0; k<d->nvtsb; k++) if (d->vtsb[k].texture == dst) dependent=1;
		if (dependent) {
			if (d->qslot >= 0) batch.qmiss[d->qslot] = batch.qset[d->qslot];
			d->pipe = &unavailable;
			d->mv = 0;
		}
	}
	static int warned;
	if (!warned) { warned=1; fprintf(stderr,"    gpu: view unavailable before use, invalidating affected bindings\n"); }
}
static void batch_flush_body(const char *why) {
	finish_stream_uploads();
	fetch_join();
	if (!batch.n && !batch.nev) return;   /* (events alone -- a scene whose views were built but whose draws never reached the GPU -- still go: their consumer may be a later scene) */
	hud_layout();
	for (int i = 0; i < batch.n; i++) if (pipeline_pending(batch.d[i].pipe)) build_wait(&batch.d[i].pipe->pending);   /* (gpu_overlap: recorded while building, all in flight at once) */
    /* A pending particle copy borrows the partial rectangle only until
     * this point. It must not enter the partial light sharing pass. */
    for (int k=0; k<batch.nev; ++k) {
        BatchEvent *e=batch.ev+k;
        if (e->view || e->bounded_light!=2) continue;
        e->bounded_light=0;
        SDL_Rect old=e->partial;
        e->partial=(SDL_Rect){0};
        const BatchDraw *b=e->pos>=0 && e->pos<batch.n ? batch.d+e->pos : NULL;
        const PipeEntry *p=b ? b->pipe : NULL;
        float delta[2]={0};
        if (b && codbod_clip_jitter) memcpy(delta,&b->vu.stream[0][2],sizeof delta);
        if (e->exact || !scene_entry || e->src!=batch.color || e->dst!=scene_entry->fetch_copy ||
            !p || b->hud || b->qslot>=0 || p->fetch!=1 || !p->pipe || p->vprog!=0x2c35d201u || p->fprog!=0x2ae4a102u ||
            b->ntsb<=0 || b->tsb[b->ntsb-1].texture!=e->dst ||
            b->sc.x!=old.x || b->sc.y!=old.y || b->sc.w!=old.w || b->sc.h!=old.h ||
            b->vu.viewport_z[2]!=0.f || b->vu.viewport_z[3]!=0.f ||
            !(fabsf(delta[0])*old.w<=2.f && fabsf(delta[1])*old.h<=2.f) ||
            !(fabsf(b->vp.x)<=1.0f && fabsf(b->vp.y)<=1.0f &&
              fabsf(b->vp.w-old.w)<=1.f && fabsf(b->vp.h-old.h)<=1.f)) {
            e->x=old.x; e->y=old.y; e->w=old.w; e->h=old.h;
            continue;
        }
        if (exact_view_trace) fprintf(stderr,"particle bounds %d %d %d %u %u %u %u\n",
            e->pos,old.w,old.h,e->x,e->y,e->w,e->h);
    }
    point_fetch_scissors();
	share_light_fetches();
	group_light_regions();
	const int tiled = batch.bloom_clear && batch.n == 6 && batch.atlas_tiles == 6 &&
	    scene_entry && batch.color == scene_entry->color && !batch.mv;
	int partial_views = tiled && atlas_partial_updates();
	uint64_t t0 = us_now();
	{ int i; for (i = 0; i < n_flush_why; i++) if (flush_why[i].why == why) break;
	  if (i == n_flush_why && n_flush_why < 16) { flush_why[n_flush_why].why = why; flush_why[n_flush_why++].n = 0; }
	  if (i < 16) flush_why[i].n++; }
	if (trace_sync()) fprintf(stderr, "gpu trace: flush %d draws, %d passes between them (%s) after %u gpu draws\n", batch.n, batch.nev, why, n_gpu_draws);
	n_batch_cmd++; n_batch_draws += (uint32_t)batch.n;
	SDL_GPUCommandBuffer *cmd = ring_acquire();
	t_acq += us_now() - t0;
	sync_wait_end(SYNC_SUBMIT, t0);   /* INSTR-28 R0: a scene submit's acquire -- the queue-full backpressure path */
	uint64_t tc0 = us_now();
	uint32_t vlo = ~0u, vhi = 0, ilo = ~0u, ihi = 0;   /* bytes; the fence below remembers them (ring_fence_add) */
	if (batch.n) {   /* the rings: the batch's draws took consecutive regions (a wrap flushes first), so one upload each covers them all -- alignment gaps between records included, harmless */
		for (int i = 0; i < batch.n; i++) {
			BatchDraw *b = &batch.d[i];
			if (b->vring_off < vlo) vlo = b->vring_off; if (b->vring_off + b->vbytes > vhi) vhi = b->vring_off + b->vbytes;
			if (b->indexed) { if (b->iring_off < ilo) ilo = b->iring_off; if (b->iring_off + b->ibytes > ihi) ihi = b->iring_off + b->ibytes; }
		}
		SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
		{ SDL_GPUTransferBufferLocation s = { .transfer_buffer = vring_xfer, .offset = vlo }; SDL_GPUBufferRegion r = { .buffer = vring, .offset = vlo, .size = vhi - vlo }; SDL_UploadToGPUBuffer(cp, &s, &r, false); }   /* its own region of the ring: nothing else in flight touches it */
		if (ihi > ilo) { SDL_GPUTransferBufferLocation s = { .transfer_buffer = iring_xfer, .offset = ilo }; SDL_GPUBufferRegion r = { .buffer = iring, .offset = ilo, .size = ihi - ilo }; SDL_UploadToGPUBuffer(cp, &s, &r, false); }
		if (bw_hi > bw_lo) { SDL_GPUTransferBufferLocation s = { .transfer_buffer = wring_xfer, .offset = 4 * bw_lo }; SDL_GPUBufferRegion r = { .buffer = wring, .offset = 4 * bw_lo, .size = 4 * (bw_hi - bw_lo) }; SDL_UploadToGPUBuffer(cp, &s, &r, false); }   /* the windows this batch placed (a wrap flushes first: one region) */
		if (batch.nq) { SDL_GPUTransferBufferLocation s = { .transfer_buffer = qzero, .offset = 0 }; SDL_GPUBufferRegion r = { .buffer = qbuf, .offset = 0, .size = 4u * (uint32_t)batch.nq }; SDL_UploadToGPUBuffer(cp, &s, &r, false); }   /* its visibility counters from 0 */
		SDL_EndGPUCopyPass(cp);
	} else if (bw_hi > bw_lo) {   /* windows placed for draws that went to the software path after all: up anyway, a later draw may reuse them */
		SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
		SDL_GPUTransferBufferLocation s = { .transfer_buffer = wring_xfer, .offset = 4 * bw_lo }; SDL_GPUBufferRegion r = { .buffer = wring, .offset = 4 * bw_lo, .size = 4 * (bw_hi - bw_lo) }; SDL_UploadToGPUBuffer(cp, &s, &r, false);
		SDL_EndGPUCopyPass(cp);
	}
	t_vbuf += us_now() - tc0;

	uint64_t tp0 = us_now(); uint32_t pass0 = n_batch_pass; int merged_copies = 0;
	int pos = 0, first = 1;   /* (the hoisted view passes, pos 0, come out of the loop before the scene's first render pass; a batch of events alone begins no render pass and leaves batch.color/depth unread) */
	for (int e = 0; e <= batch.nev; e++) {
		int end = e < batch.nev ? batch.ev[e].pos : batch.n;
		if (end > pos) {   /* the scene's draws [pos, end) in one render pass */
			SDL_GPUColorTargetInfo cti = { .texture = batch.color, .load_op = batch.debug_clear || batch.bloom_clear ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD, .clear_color = batch.bloom_clear ? (SDL_FColor){0, 0, 0, 1} : (SDL_FColor){0, 1, 0, 1}, .store_op = SDL_GPU_STOREOP_STORE };   /* the bloom clear = BLACK (the debug green = the owner's green-frame artifact, 2026-11-30) */
			/* Depth-only passes have no guest colour surface. Keep their real
			 * depth and stencil stores, but discard the dummy colour attachment. */
			if (batch.color && batch.color == scratch_entry.color && !batch.debug_clear && !batch.bloom_clear) {
				cti.load_op = SDL_GPU_LOADOP_DONT_CARE;
				cti.store_op = SDL_GPU_STOREOP_DONT_CARE;
			}
			/* depth/stencil: cleared to the surface's background values by the scene's first pass
			 * unless force-loaded, loaded otherwise; always stored -- later passes and later scenes
			 * sharing the surface load it (force_store's guest-memory round trip isn't done: the
			 * combined format's download layout is backend-defined) */
			int clear = first && batch.clear_ds;
			SDL_GPUDepthStencilTargetInfo dti = { .texture = batch.depth, .clear_depth = batch.clear_z, .clear_stencil = batch.clear_s,
				.load_op = clear ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD, .stencil_load_op = clear ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD,
				.store_op = SDL_GPU_STOREOP_STORE, .stencil_store_op = SDL_GPU_STOREOP_STORE };
			SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(cmd, &cti, 1, batch.depth ? &dti : 0);
			n_batch_pass++; first = 0;
			batch.bloom_clear = 0;   /* (only the flush's first pass cleared: the later splits and scenes load) */
			/* the dynamic state between draws of the pass, set only when it changes (uniform data pushed
			 * stays bound for the later draws of the command buffer, across pipeline binds -- but a view
			 * pass in between pushes its own, so every pass starts from nothing) */
			SDL_GPUGraphicsPipeline *lpipe = 0; const BatchDraw *last = 0, *last_fu = 0; int ibound = 0;
			static int skip_empty = -1, count_empty;
			if (skip_empty < 0) {
				const char *v = getenv("RECOMP_CODBOD_SKIP_EMPTY_UNIFORMS");
				skip_empty = compact_game_streams() && (!v || !strcmp(v, "1"));
				count_empty = getenv("RECOMP_EMPTY_COUNTS") != NULL;
			}
			int skipped = 0;
			for (int i = pos; i < end && !batch.debug_clear; i++) {
				BatchDraw *b = &batch.d[i];
				if (!b->pipe->pipe) continue;   /* (gpu_overlap: its pipeline failed to build -- dropped, the state before it still current) */
				SDL_GPUGraphicsPipeline *selected = b->material_mask ? b->pipe->packed[b->material_mask-1] : b->pipe->pipe;
                if (selected != lpipe) {
					SDL_BindGPUGraphicsPipeline(rp, selected); lpipe = selected;
					if (!b->material_mask && b->pipe->geometry_trace) { fprintf(stderr,"geometry bound %08x\n",b->pipe->fprog); b->pipe->geometry_trace=0; }
				}
				/* SDL_GPU's viewport/scissor/stencil reference are dynamic state, not baked into the pipeline:
				 * a pass that never sets a viewport rasterises nothing (a real bug here once: no errors, the
				 * target left as Metal's magenta fill); a stencil reference never set stays 0 */
				if (!last || last->stencil_ref != b->stencil_ref) SDL_SetGPUStencilReference(rp, b->stencil_ref);
				if (!last || memcmp(&last->vp, &b->vp, sizeof b->vp)) SDL_SetGPUViewport(rp, &b->vp);
				if (!last || memcmp(&last->sc, &b->sc, sizeof b->sc)) SDL_SetGPUScissor(rp, &b->sc);
				if (!last || last->wring != b->wring || last->nsbuf != b->nsbuf) {
					SDL_GPUBuffer *sbufs[2] = { vring, b->wring ? wring : vring };   /* the shader declared 2 when it has LDST windows; a window-less draw of such a program binds the PA buffer twice */
					SDL_BindGPUVertexStorageBuffers(rp, 0, sbufs, (uint32_t)b->nsbuf);
				}
				if (!last || memcmp(&last->vu, &b->vu, sizeof b->vu)) SDL_PushGPUVertexUniformData(cmd, 0, &b->vu, sizeof b->vu);
				/* Only advance the reference on a consumer. The next real shader
				 * must compare against data actually bound in this pass. */
				if (skip_empty && b->pipe->empty_fragment && b->qslot < 0) {
					if (count_empty && (!last || memcmp(&last->fu, &b->fu, sizeof b->fu))) skipped++;
				} else {
					if (!last_fu || memcmp(&last_fu->fu, &b->fu, sizeof b->fu))
						SDL_PushGPUFragmentUniformData(cmd, 0, &b->fu, sizeof b->fu);
					last_fu = b;
				}
				if (b->ntsb && (!last || last->ntsb != b->ntsb || memcmp(last->tsb, b->tsb, (size_t)b->ntsb * sizeof b->tsb[0]))) SDL_BindGPUFragmentSamplers(rp, 0, b->tsb, (uint32_t)b->ntsb);
				if (b->nvtsb && (!last || last->nvtsb != b->nvtsb || memcmp(last->vtsb, b->vtsb, (size_t)b->nvtsb * sizeof b->vtsb[0]))) SDL_BindGPUVertexSamplers(rp, 0, b->vtsb, (uint32_t)b->nvtsb);
				if (b->qslot >= 0) SDL_BindGPUFragmentStorageBuffers(rp, 0, &qbuf, 1);   /* a visibility query: its counters (the slot is in its uniforms) */
				if (b->indexed) {
					if (ibound != b->isize) { SDL_GPUBufferBinding ib = { .buffer = iring }; SDL_BindGPUIndexBuffer(rp, &ib, b->isize == 2 ? SDL_GPU_INDEXELEMENTSIZE_16BIT : SDL_GPU_INDEXELEMENTSIZE_32BIT); ibound = b->isize; }   /* the whole ring, rebound when the element size changes: each draw starts at its own first index */
					SDL_DrawGPUIndexedPrimitives(rp, b->nidx, 1, b->iring_off / (uint32_t)b->isize, (int32_t)b->first_vertex, 0);   /* gl_VertexIndex = index + first_vertex: this draw's records in the ring (the GPU-side fetch: the game's own index, first_vertex 0) */
				} else SDL_DrawGPUPrimitives(rp, b->nidx, 1, b->first_vertex, 0);   /* gl_VertexIndex = first_vertex + i */
				last = b;
			}
			SDL_EndGPURenderPass(rp);
			if (skipped) fprintf(stderr, "empty-uniform %llu %d %u\n", (unsigned long long)gpu_frame_no, skipped, (unsigned)sizeof(batch.d[0].fu));
			pos = end;
		}
		if (e == batch.nev) break;
		BatchEvent *ev = &batch.ev[e];
		if (ev->view) {
			if (ev->view_copy) {
				SDL_GPUCopyPass *vcp = SDL_BeginGPUCopyPass(cmd);
				SDL_GPUTextureLocation vs = { .texture = ev->src, .x = 0, .y = 0 };
				SDL_GPUTextureLocation vd = { .texture = ev->dst, .x = 0, .y = 0 };
				SDL_CopyGPUTextureToTexture(vcp, &vs, &vd, ev->w, ev->h, 1, false);
				SDL_EndGPUCopyPass(vcp);
			} else if (ev->view_blit) {
				SDL_Rect rect = { 0, 0, (int)ev->w, (int)ev->h };
				const int update = partial_views && e && atlas_refresh(ev - 1, ev, &rect);
				if (update) {
					static int once;
					if (!once) { once = 1; fprintf(stderr, "    gpu: incremental atlas refresh active\n"); }
				}
				SDL_GPUBlitInfo bl = { .source = { .texture = ev->src, .x = (Uint32)rect.x, .y = (Uint32)rect.y, .w = (Uint32)rect.w, .h = (Uint32)rect.h },
				    .destination = { .texture = ev->dst, .x = (Uint32)rect.x, .y = (Uint32)rect.y, .w = (Uint32)rect.w, .h = (Uint32)rect.h },
				    .load_op = SDL_GPU_LOADOP_DONT_CARE, .filter = SDL_GPU_FILTER_NEAREST };
				SDL_BlitGPUTexture(cmd, &bl);
			} else {
				SDL_Rect rect;
				const int update = partial_views && e && atlas_refresh(ev - 1, ev, &rect);
				if (update) {
					static int once;
					if (!once) { once = 1; fprintf(stderr, "    gpu: incremental atlas refresh active\n"); }
				}
				if (!view_pass_rect(cmd, ev->dst, ev->src, ev->from_depth, &ev->u, update ? &rect : NULL)) {
					batch_missing_view(e);
					partial_views = 0;
				}
			}
		}
		else if (fetch_blit() && !ev->exact) {   /* the same copy as a blit (fetch_blit: Vulkan) */
			/* FRAGCOLOR reads only the current pixel. The first blit of a
			 * light group starts a fresh scratch image. Later blits must
			 * preserve the regions already copied for this group. */
			const int fresh = scene_entry && ev->src == batch.color && ev->dst == scene_entry->fetch_copy &&
			    (!e || batch.ev[e - 1].pos != ev->pos) && target_retains_extended_srgb(scene_entry) &&
			    codbod_lighting_roles_enabled();
			BatchEvent region;
			int merged = 0;
			/* Keep the first discard and subsequent loads. Bound the total
			 * rectangle by original pixels, never by already inflated unions. */
			/* Mode 2 preserves the baseline first pair and group limit.
			 * Additional unions must fit the original texel budget. */
			const int policy = light_chains();
			const int chains = policy && scene_entry && ev->src == batch.color &&
			    ev->dst == scene_entry->fetch_copy && target_retains_extended_srgb(scene_entry) &&
			    codbod_lighting_roles_enabled() ? policy : 0;
			if ((fresh || chains) && e + 1 < batch.nev && batch.ev[e + 1].pos == ev->pos) {
				region = *ev;
				uint64_t pixels = (uint64_t)region.w * region.h;
				while (e + 1 < batch.nev && merge_light_blits(&region, &batch.ev[e + 1], pixels, (chains == 2 && fresh && !merged) ? 0 : chains)) {
					ev = &region;
					e++;
					pixels += (uint64_t)batch.ev[e].w * batch.ev[e].h;
					n_batch_fetch--;
					merged_copies++;
					merged = 1;
					if (!chains) break;
				}
			}
			{	/* OPT43 Phase A instrument (RECOMP_LIGHT_COPY_CENSUS=1, default OFF; independent of
				 * RECOMP_LIGHT_BOUNDS_CENSUS): one stderr line per blit-path copy event, purely
				 * diagnostic. full = the region spans the destination scratch (its extents are only
				 * known for the current scene's copy); next = the consumer draw's fragment program
				 * (0: the position is outside this batch). */
				static int copy_census = -1; if (copy_census < 0) { const char *v = getenv("RECOMP_LIGHT_COPY_CENSUS"); copy_census = v && !strcmp(v, "1"); }
				if (copy_census) {
					const int full = scene_entry && ev->dst == scene_entry->fetch_copy &&
					    !ev->x && !ev->y && ev->w >= scene_entry->fetch_width && ev->h >= TSY(scene_entry, scene_entry->height);
					const uint32_t next = ev->pos >= 0 && ev->pos < batch.n && batch.d[ev->pos].pipe ? batch.d[ev->pos].pipe->fprog : 0;
					fprintf(stderr, "light copy: frame %llu pos %d src %p dst %p at %u,%u %ux%u full %d loadop %s exact %d view %d merged %d next %#x\n",
					        (unsigned long long)gpu_frame_no, ev->pos, (void *)ev->src, (void *)ev->dst,
					        ev->x, ev->y, ev->w, ev->h, full, fresh ? "fresh-dont-care" : "load",
					        ev->exact, ev->view, merged, next);
				}
			}
			SDL_GPUBlitInfo bl = { .source = { .texture = ev->src, .x = ev->x, .y = ev->y, .w = ev->w, .h = ev->h }, .destination = { .texture = ev->dst, .x = ev->x, .y = ev->y, .w = ev->w, .h = ev->h }, .load_op = fresh ? SDL_GPU_LOADOP_DONT_CARE : SDL_GPU_LOADOP_LOAD, .filter = SDL_GPU_FILTER_NEAREST };
			SDL_BlitGPUTexture(cmd, &bl);
		} else {   /* the framebuffer copy the next draw's FRAGCOLOR reads: the colour target as every earlier draw left it */
			{	/* OPT43-B: the copy-pass branch of the RECOMP_LIGHT_COPY_CENSUS (the fetch_blit branch's record
				 * above this loop): the exact-word fetch copies (TK_F32/TK_RAW scenes; fetch_blit() off is this
				 * branch's other resident, not the Windows Vulkan path). Same gate and record format, so one
				 * parser reads both branches; `exact 1` + `loadop copy-exact` identify the branch (no LOADOP
				 * exists on SDL_CopyGPUTextureToTexture, and merge_light_blits never runs here). Print-only,
				 * like the blit branch's record. */
				static int copy_census = -1; if (copy_census < 0) { const char *v = getenv("RECOMP_LIGHT_COPY_CENSUS"); copy_census = v && !strcmp(v, "1"); }
				if (copy_census) {
					const int full = scene_entry && ev->dst == scene_entry->fetch_copy &&
					    !ev->x && !ev->y && ev->w >= scene_entry->fetch_width && ev->h >= TSY(scene_entry, scene_entry->height);
					const uint32_t next = ev->pos >= 0 && ev->pos < batch.n && batch.d[ev->pos].pipe ? batch.d[ev->pos].pipe->fprog : 0;
					fprintf(stderr, "light copy: frame %llu pos %d src %p dst %p at %u,%u %ux%u full %d loadop copy-exact exact %d view %d merged 0 next %#x\n",
					        (unsigned long long)gpu_frame_no, ev->pos, (void *)ev->src, (void *)ev->dst,
					        ev->x, ev->y, ev->w, ev->h, full, ev->exact, ev->view, next);
				}
			}
			SDL_GPUCopyPass *fcp = SDL_BeginGPUCopyPass(cmd);
			SDL_GPUTextureLocation fsrc = { .texture = ev->src, .x = ev->x, .y = ev->y }, fdst = { .texture = ev->dst, .x = ev->x, .y = ev->y };
			SDL_CopyGPUTextureToTexture(fcp, &fsrc, &fdst, ev->w, ev->h, 1, false);
			SDL_EndGPUCopyPass(fcp);
		}
	}
	if (batch.mv && batch.depth) {   /* the motion pass (mv_on): this batch's motion draws again, into the scene's motion target, against its finished depth */
		int k = 0; for (int i = 0; i < batch.n; i++) k += batch.d[i].mv;
		if (k) {
			SDL_GPUColorTargetInfo mti = { .texture = batch.mv, .load_op = batch.mv_clear ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD, .store_op = SDL_GPU_STOREOP_STORE };
			SDL_GPUDepthStencilTargetInfo mdt = { .texture = batch.depth, .load_op = SDL_GPU_LOADOP_LOAD, .stencil_load_op = SDL_GPU_LOADOP_LOAD,
				.store_op = SDL_GPU_STOREOP_STORE, .stencil_store_op = SDL_GPU_STOREOP_STORE };
			SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(cmd, &mti, 1, &mdt);
			batch.mv_clear = 0;
			SDL_GPUGraphicsPipeline *lp = 0; const BatchDraw *last = 0; int ibound = 0;
			for (int i = 0; i < batch.n; i++) {
				BatchDraw *b = &batch.d[i];
				if (!b->mv || !b->pipe->pipe) continue;
				SDL_GPUGraphicsPipeline *mp = mv_pipeline(b->pipe);
				if (!mp) continue;
				if (mp != lp) { SDL_BindGPUGraphicsPipeline(rp, mp); lp = mp; }
				if (!last || memcmp(&last->vp, &b->vp, sizeof b->vp)) SDL_SetGPUViewport(rp, &b->vp);
				if (!last || memcmp(&last->sc, &b->sc, sizeof b->sc)) SDL_SetGPUScissor(rp, &b->sc);
				if (!last || last->wring != b->wring || last->nsbuf != b->nsbuf) { SDL_GPUBuffer *sbufs[2] = { vring, b->wring ? wring : vring }; SDL_BindGPUVertexStorageBuffers(rp, 0, sbufs, (uint32_t)b->nsbuf); }
				if (!last || memcmp(&last->vu, &b->vu, sizeof b->vu)) SDL_PushGPUVertexUniformData(cmd, 0, &b->vu, sizeof b->vu);
				if (!last || memcmp(&last->pvu, &b->pvu, sizeof b->pvu)) SDL_PushGPUVertexUniformData(cmd, 1, &b->pvu, sizeof b->pvu);   /* (the previous frame's: mv_prev) */
				if (b->nvtsb && (!last || last->nvtsb != b->nvtsb || memcmp(last->vtsb, b->vtsb, (size_t)b->nvtsb * sizeof b->vtsb[0]))) SDL_BindGPUVertexSamplers(rp, 0, b->vtsb, (uint32_t)b->nvtsb);
				if (b->indexed) {
					if (ibound != b->isize) { SDL_GPUBufferBinding ib = { .buffer = iring }; SDL_BindGPUIndexBuffer(rp, &ib, b->isize == 2 ? SDL_GPU_INDEXELEMENTSIZE_16BIT : SDL_GPU_INDEXELEMENTSIZE_32BIT); ibound = b->isize; }
					SDL_DrawGPUIndexedPrimitives(rp, b->nidx, 1, b->iring_off / (uint32_t)b->isize, (int32_t)b->first_vertex, 0);
				} else SDL_DrawGPUPrimitives(rp, b->nidx, 1, b->first_vertex, 0);
				last = b; n_mv_draws++;
			}
			SDL_EndGPURenderPass(rp);
		}
	}
	t_pass += us_now() - tp0;
	{ uint64_t ts0 = us_now(); SDL_GPUFence *f = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd); t_submit += us_now() - ts0;
	  if (f && tiled) {
		  tiled_atlas_gen = scene_entry->gen;
		  split_atlas_gen = batch.can_split ? tiled_atlas_gen : 0;
	  }
	  ring_fence_add(f, vlo / 4, vhi / 4, ilo == ~0u ? 0 : ilo / 4, ilo == ~0u ? 0 : ihi / 4, bwr_lo == ~0u ? 0 : bwr_lo, bwr_hi); }
	bw_lo = bwr_lo = ~0u; bw_hi = bwr_hi = 0;
	vis_download();
	if (fence_stats_on()) {   /* RECOMP_GPU_FENCE_STATS: a mark after every scene submit (see fence_mark); tagged with what this command buffer held */
		int nv = 0, nf = 0, nh = 0; for (int i = 0; i < batch.nev; i++) { if (batch.ev[i].view) { nv++; nh += batch.ev[i].hoisted; } else nf++; }
		snprintf(fm_tag, sizeof fm_tag, "tgt %#x fmt %#x %ux%u rt %ux%u ms%ux%u ds %#x fmt %#x ld%d st%d: %d draws %u passes %d views %d fetchcopies (%s)%s", scene_target.data, scene_target.format, scene_target.width, scene_target.height, scene_target.rt_width, scene_target.rt_height, scene_target.ms_x, scene_target.ms_y, scene_target.ds_data, scene_target.ds_format, scene_target.ds_force_load, scene_target.ds_force_store, batch.n, n_batch_pass - pass0, nv, nf - merged_copies, why, nh ? " hoisted" : "");
		fence_mark(0);
	}
	batch.n = batch.nev = 0; batch.nq = 0; batch.mv = 0; batch.mv_clear = 0; batch.bloom_clear = 0; batch.atlas_tiles = 0; batch_gen++;
	t_flush += us_now() - t0; t_total += us_now() - t0;
}

/* RECOMP_GFX_CHECK=1: after each GPU draw, run the exact same draw through the software path on
 * its own copy of the pre-draw target (snapshotted by the caller, in the target's own raw format,
 * right after the two were last agreed to be in sync) and diff the two results -- the software
 * path stays the reference the GPU path is checked against everywhere else, so this is just that
 * same check applied mechanically, per draw, instead of only by eye on a whole presented frame.
 * Reports only the first divergent draw for the whole run (this is meant to localise the first
 * bug, not enumerate every pixel of every later one it causes). */
static int gfx_check_on(void) { static int c = -1; if (c < 0) c = getenv("RECOMP_GFX_CHECK") != 0; return c; }
static float codbod_effect_factor(const char *name) {
	const char *title = getenv("RECOMP_TITLE");
	const char *value = getenv(name);
	if (title && !strcmp(title, "PCSB00232") && value && !gfx_check_on()) {
		char *end;
		float parsed = strtof(value, &end);
		if (end != value && !*end && parsed >= 0.0f && parsed <= 1.0f) return parsed;
	}
	return 1.0f;
}

static void codbod_scale_light_diffuse(UsseDraw *uniforms, unsigned base, float factor) {
	uint32_t rg = uniforms->sa[base].u, ba = uniforms->sa[base + 1].u;
	uniforms->sa[base].u = (uint32_t)usse_scale_f16((uint16_t)rg, factor) |
	                      (uint32_t)usse_scale_f16((uint16_t)(rg >> 16), factor) << 16;
	uniforms->sa[base + 1].u = (ba & 0xffff0000u) | usse_scale_f16((uint16_t)ba, factor);
}

static int codbod_light_program(const UsseProgram *program, uint32_t address, uint32_t hash, uint32_t size) {
	return program && usse_program_hash(program) == hash && RD32(address + 8) == size;
}

/* PCSB00232 cheap-light m_Diffuse is packed F16 RGB in SA2 and SA3.lo. */
static void codbod_light_diffuse(const GfxDraw *d, const UsseProgram *vp, const UsseProgram *fp, UsseDraw *uniforms) {
	static float factor = -1.0f;
	if (factor < 0.0f) factor = codbod_effect_factor("RECOMP_CODBOD_LIGHT_DIFFUSE");
	if (factor == 1.0f || rscale <= 1 || !codbod_light_program(vp, d->vprog, 0xaaefaa12u, 566)) return;
	const int full = codbod_light_program(fp, d->fprog, 0x95234519u, 827);
	if (!full && !codbod_light_program(fp, d->fprog, 0x3ffeffb3u, 632)) return;
	uint32_t rg = uniforms->sa[2].u, ba = uniforms->sa[3].u;
	codbod_scale_light_diffuse(uniforms, 2, factor);
	static unsigned reported;
	unsigned bit = full ? 1u : 2u;
	if (!(reported & bit)) {
		reported |= bit;
		fprintf(stderr, "codbod light diffuse: fprog %#x scale %d factor %g %08x/%08x -> %08x/%08x\n",
		        d->fprog, rscale, factor, rg, ba, uniforms->sa[2].u, uniforms->sa[3].u);
	}
}

static int codbod_local_light_target(void) {
	if (scene_sx != 2 || scene_sy != 2 || !target_retains_extended_srgb(scene_entry)) return 0;
	if (!codbod_lighting_roles_enabled())
		return scene_entry->addr == 0x21038000u || scene_entry->addr == 0x211d8000u;
	const int shape = codbod_lighting_surface(&scene_target);
	const int ok = shape && codbod_accumulation_offset(scene_target.data - scene_target.ds_data);
	if (shape && !ok) {
		/* INSTR-136 risk 1 (the S13 class): the reference lights resolve the same relocated
		 * scene heap as the FP16 accumulation; without this line a relocation silences them
		 * for the rest of the scene. The scene COLOR sibling legitimately reaches this
		 * predicate at the offset 0x9b8000 (the 2026-12-09 fbwarn verdict, H2): it is not
		 * a relocation, so only a shape-matched stranger is logged. The log is once-only
		 * and changes nothing. */
		static int reported_relocation;
		if (!reported_relocation && (uint32_t)(scene_target.data - scene_target.ds_data) != 0x9b8000u) {
			reported_relocation = 1;
			fprintf(stderr, "codbod reference lights: scene surface shape matched but its accumulation offset moved (data %#x - depth %#x = %#x, expected 0x678000/0x818000): the reference point/parallel lights stay off\n",
			        scene_target.data, scene_target.ds_data, scene_target.data - scene_target.ds_data);
		}
	}
	return ok;
}

static void codbod_spotlight_detail(const GfxDraw *d, const UsseProgram *vp, const UsseProgram *fp,
                                   UsseDraw *fragment) {
	if (!codbod_light_program(fp, d->fprog, CODBOD_CHEAP_SPOT_HASH, 874)) return;
	fragment->sa[CODBOD_RACK_SHADOW_STRENGTH_SA].f = 0.f;
	if (!codbod_lighting_roles_enabled() || gfx_check_on() ||
	    !codbod_light_program(vp, d->vprog, 0x57ef8889u, 547) ||
	    d->count != 36 || !d->indices || d->nattr != 1 || d->nstream != 1 ||
	    d->attr[0].stream != 0 || d->attr[0].offset != 0 || d->attr[0].format != 9 ||
	    d->attr[0].comps != 3 || !d->stream[0] || d->stride[0] != 12) return;
	const int nova = fragment->sa[1].u == 0x42004100u &&
	                 fragment->sa[4].u == 0x45004475u && (uint16_t)fragment->sa[5].u == 0x43f8u;
	const int rack = fragment->sa[1].u == 0x3c0041b7u &&
	                 fragment->sa[4].u == 0x413241bbu && (uint16_t)fragment->sa[5].u == 0x3efbu;
	if ((!nova && !rack) || !codbod_extended_lighting(&scene_target)) return;
	const float corner[3] = {nova ? -48.445545f : 30.269375f, nova ? 52.875412f : 13.512008f,
	                         nova ? -0.811108f : -10.793020f};
	for (uint32_t i = 0; i < d->count; i++) {
		float position[3];
		memcpy(position, G(d->stream[0] + index_at(d, i) * 12), sizeof position);
		if (!(fabsf(position[0] - corner[0]) < 0.02f && fabsf(position[1] - corner[1]) < 0.02f &&
		      fabsf(position[2] - corner[2]) < 0.02f)) continue;
		if (nova) codbod_scale_light_diffuse(fragment, 4, 0.65f);
		/* The rack spotlight selects one visibility channel. Leave the fully lit and
		 * fully shadowed samples fixed while deepening fractional coverage. */
		else fragment->sa[CODBOD_RACK_SHADOW_STRENGTH_SA].f = 1.f;
		static unsigned logged;
		const unsigned bit = nova ? 1u : 2u;
		if (!(logged & bit)) {
			logged |= bit;
			fprintf(stderr, "CoD spotlight detail: %s\n", nova ? "Nova reactor highlight rolloff" : "weapons rack contact contrast");
		}
		break;
	}
}

/* Match the measured original light pool using the static source's exact
 * world position and authored half-precision diffuse color. Camera changes
 * affect its view-space uniforms but leave these identifying values intact. */
static void codbod_reference_point_light(const GfxDraw *d, const UsseProgram *vp, const UsseProgram *fp,
                                        const UsseDraw *vertex, UsseDraw *fragment) {
	if (!codbod_local_light_target()) return;
	int full = d->fprog == 0x16f5bda0u;
	if (codbod_lighting_roles_enabled()) {
		if (!codbod_light_program(vp, d->vprog, 0xaaefaa12u, 566)) return;
		full = codbod_light_program(fp, d->fprog, 0x95234519u, 827);
		if (!full && !codbod_light_program(fp, d->fprog, 0x3ffeffb3u, 632)) return;
	} else if (d->vprog != 0x16f5c360u || (!full && d->fprog != 0x16f5c0e0u)) return;
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		const char *option = getenv("RECOMP_CODBOD_REFERENCE_POINT_LIGHTS");
		enabled = title && option && !strcmp(title, "PCSB00232") &&
		          !strcmp(option, "1") && !gfx_check_on();
	}
	if (!enabled) return;
	static const struct {
		uint32_t position[3], diffuse_rg;
		uint16_t diffuse_b;
		float diffuse, specular;
		const char *name;
	} lights[] = {
		/* Mission_15 courtyard wall lamp (directionalLight1 in the archive). */
		{ {0xc1fb93deu, 0x41918fdbu, 0x4064079eu}, 0x37ef3981u, 0x2f55u, 1.20f, 1.25f, "Berlin courtyard" },
		/* Mission_04 SunGlow_pointLight13. Its native specular term remains neutral. */
		{ {0x42b71d5du, 0x410de384u, 0x4159e2f5u}, 0x3f5841bfu, 0x3dc9u, 2.0f, 1.0f, "Escort Service window" },
	};
	for (unsigned i = 0; i < sizeof lights / sizeof *lights; i++) {
		if (vertex->sa[22].u != lights[i].position[0] ||
		    vertex->sa[23].u != lights[i].position[1] ||
		    vertex->sa[24].u != lights[i].position[2] ||
		    fragment->sa[2].u != lights[i].diffuse_rg ||
		    (uint16_t)fragment->sa[3].u != lights[i].diffuse_b) continue;
		codbod_scale_light_diffuse(fragment, 2, lights[i].diffuse);
		if (full && lights[i].specular != 1.f) {
			uint32_t intensity = fragment->sa[6].u;
			fragment->sa[6].u = (intensity & 0xffff0000u) |
			                   usse_scale_f16((uint16_t)intensity, lights[i].specular);
		}
		static unsigned reported;
		if (!(reported & (1u << i))) {
			reported |= 1u << i;
			fprintf(stderr, "CoD point light reference: %s\n", lights[i].name);
		}
		break;
	}
}

/* Ops M.I.A.'s directional diffuse color uniquely identifies the source in
 * the captured campaign fixtures. The 2x preview keeps its native mask and
 * specular intensity while bringing the illuminated facade closer to RefVid. */
static void codbod_reference_parallel_light(const GfxDraw *d, const UsseProgram *vp, const UsseProgram *fp,
                                           UsseDraw *fragment) {
	if (!codbod_local_light_target() ||
	    fragment->sa[0].u != 0x00003c00u || fragment->sa[1].u != 0 ||
	    fragment->sa[4].u != 0x38d039dcu || fragment->sa[5].u != 0x36303550u) return;
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		const char *option = getenv("RECOMP_CODBOD_REFERENCE_PARALLEL_LIGHT");
		enabled = title && option && !strcmp(title, "PCSB00232") &&
		          !strcmp(option, "1") && !gfx_check_on();
	}
	if (!enabled) return;
	if (codbod_lighting_roles_enabled()) {
		if (!codbod_light_program(vp, d->vprog, 0x72d724deu, 578) ||
		    (!codbod_light_program(fp, d->fprog, 0xbc56c94du, 733) &&
		     !codbod_light_program(fp, d->fprog, 0xc832af63u, 527))) return;
	} else {
		if (d->vprog != 0x16f528a0u ||
		    (d->fprog != 0x16f521a0u && d->fprog != 0x16f524a0u)) return;
		const uint32_t hash = usse_program_hash(fp);
		if (hash != (d->fprog == 0x16f521a0u ? 0xbc56c94du : 0xc832af63u)) return;
	}
	codbod_scale_light_diffuse(fragment, 4, 1.20f);
	static int reported;
	if (!reported) {
		reported = 1;
		fprintf(stderr, "CoD parallel light reference: Ops M.I.A.\n");
	}
}

static int codbod_shadow_filters_enabled(void) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE"), *option = getenv("RECOMP_CODBOD_SHADOW_EDGES");
		enabled = title && option && !strcmp(title, "PCSB00232") && !strcmp(option, "1") && !gfx_check_on();
	}
	return enabled;
}

static void codbod_shadow_edges(const GfxDraw *d, const UsseProgram *vp, const UsseProgram *fp,
		UsseDraw *vertex, UsseDraw *fragment) {
	const GfxTexture *mask = &d->tex[0], *position = &d->tex[1];
	if (!fp || scene_target.width != 360 || scene_entry->format != 0 ||
	    scene_entry->width != 512 || scene_entry->height != 204 ||
	    !mask->data || mask->format != 0x0c000400u || mask->width != 720 || mask->height != 408 ||
	    !position->data || position->format != 0x1b001400u || position->width != 720 || position->height != 408 ||
	    fragment->sa[0].u != 0x00003c00u || fragment->sa[1].u != 0x00002e66u ||
	    fragment->sa[2].u != 0x00003000u) return;
	if (!codbod_shadow_filters_enabled() || usse_program_hash(fp) != 0xcc81f369u || RD32(d->fprog + 8) != 660) return;
	const int mode = shadow_filter_want();
	if (!mode) return;
	static int soften = -1;
	if (soften < 0) {
		const char *option = getenv("RECOMP_CODBOD_SHADOW_SOFTNESS");
		soften = option && !strcmp(option, "1");
	}
	/* Keep the guest depth test and normalized weights. Only the contribution of
	 * neighbors which already passed that test increases. */
	static int compare = -1, compare_depth;
	static uint64_t compare_first, compare_last, compare_reported = UINT64_MAX;
	if (compare < 0) {
		compare = codbod_shadow_trace_range(getenv("RECOMP_CODBOD_SHADOW_COMPARE"), &compare_first, &compare_last);
		const char *option = getenv("RECOMP_CODBOD_SHADOW_COMPARE_DEPTH");
		compare_depth = compare && option && !strcmp(option, "1");
	}
	const int arm = compare ? codbod_shadow_compare_arm(gpu_frame_no, compare_first, compare_last) : -1;
	fragment->sa[2].u = codbod_shadow_neighbor_weight(mode, arm < 0 || compare_depth ? soften : arm);
	if (arm >= 0 && compare_depth) fragment->sa[1].u = codbod_shadow_compare_threshold(arm);
	if (arm >= 0 && compare_reported != gpu_frame_no) {
		compare_reported = gpu_frame_no;
		fprintf(stderr, "CoD shadow comparison: frame %llu arm %c weight %#x depth %#x\n",
		        (unsigned long long)gpu_frame_no, 'A' + arm, fragment->sa[2].u, fragment->sa[1].u);
	}
	static int radius_probe = -1, wide_radius;
	static uint64_t radius_first, radius_last, radius_reported = UINT64_MAX;
	if (radius_probe < 0) {
		radius_probe = codbod_shadow_trace_range(getenv("RECOMP_CODBOD_WALL_RADIUS_COMPARE"), &radius_first, &radius_last);
		const char *option = getenv("RECOMP_CODBOD_WALL_SOFTEN");
		wide_radius = option && !strcmp(option, "1");
	}
	const int radius_arm = radius_probe ? codbod_shadow_compare_arm(gpu_frame_no, radius_first, radius_last) : -1;
	if (radius_arm >= 0 && radius_reported == UINT64_MAX) {
		static int initial;
		if (!initial) {
			initial = 1;
			fprintf(stderr, "CoD wall shadow vertex: frame %llu hash %#x size %u SA0 %.9g SA1 %.9g SA4 %.9g SA6 %.9g SA7 %.9g\n",
			        (unsigned long long)gpu_frame_no, usse_program_hash(vp), RD32(d->vprog + 8),
			        vertex->sa[0].f, vertex->sa[1].f, vertex->sa[4].f, vertex->sa[6].f, vertex->sa[7].f);
		}
	}
	if ((wide_radius || radius_arm >= 0) && codbod_light_program(vp, d->vprog, 0x3bcec43bu, 411)) {
		const float dx = vertex->sa[6].f, dy = vertex->sa[7].f;
		/* The vertex secondary program generates these four UV offsets in
		 * texel units. Keep the centre sample and the depth rejection intact. */
		if (codbod_wall_shadow_offsets_match(vertex->sa[0].f, vertex->sa[1].f, vertex->sa[4].f, dx, dy)) {
			const float scale = radius_arm == 1 || (wide_radius && radius_arm < 0) ? 1.75f : 1.0f;
			if (scale != 1.0f) {
				fragment->sa[2].u = codbod_shadow_neighbor_weight(mode, 1);
				const unsigned offsets[] = {0, 1, 4, 6, 7};
				for (unsigned i = 0; i < sizeof offsets / sizeof offsets[0]; i++)
					vertex->sa[offsets[i]].f *= scale;
				static int widened;
				if (!widened && radius_arm < 0) {
					widened = 1;
					fprintf(stderr, "CoD shadow resolve: wider same-surface taps, scale %.2f\n", scale);
				}
			}
			if (radius_arm >= 0 && radius_reported != gpu_frame_no) {
				radius_reported = gpu_frame_no;
				fprintf(stderr, "CoD wall shadow radius: frame %llu arm %c scale %.2f offsets %.6f %.6f\n",
				        (unsigned long long)gpu_frame_no, 'A' + radius_arm, scale, dx, dy);
			}
		}
	}
	static unsigned reported;
	if (!(reported & (1u << mode))) {
		reported |= 1u << mode;
		fprintf(stderr, "CoD shadow resolve: depth-aware shadow edges, mode %d%s\n",
			mode, soften ? ", stronger penumbra" : "");
	}
}

static int codbod_directional_shadow_uniforms(const GfxDraw *d, const UsseProgram *fp,
		float bias[2]) {
	const GfxTexture *position = &d->tex[0], *atlas = &d->tex[1];
	if (!fp || scene_target.width != 720 || scene_entry->width != 1024 || scene_entry->height != 408 ||
	    scene_entry->format != 0 || !position->data || position->format != 0x1b001400u ||
	    position->width != 720 || position->height != 408 || !atlas->data || atlas->format != 0x09000400u ||
	    atlas->width != 1024 || atlas->height != 1024 || RD32(d->fprog + 8) != 757 ||
	    !codbod_shadow_filters_enabled() || usse_program_hash(fp) != CODBOD_CASCADE_SHADOW_RESOLVE_HASH) return 0;
	static int probe = -1;
	static uint64_t first, last, reported = UINT64_MAX;
	if (probe < 0)
		probe = codbod_shadow_trace_range(getenv("RECOMP_CODBOD_WALL_SHADOW_PROBE"), &first, &last);
	const int arm = probe ? codbod_shadow_compare_arm(gpu_frame_no, first, last) : -1;
	if (arm >= 0 && reported != gpu_frame_no) {
		reported = gpu_frame_no;
		fprintf(stderr, "CoD wall shadow probe: frame %llu arm %c\n",
		        (unsigned long long)gpu_frame_no, 'A' + arm);
	}
	/* Arm B makes only the directional depth test pass. The lightmaps and the
	 * normal composition pass still run, for attribution of baked shadows. */
	if (arm == 1) {
		bias[0] = bias[1] = 2.0f;
		return 0;
	}
	/* At every atlas size the second cascade can mistake the window wall's
	 * casting surface for an occluder. Its depth is only about 50–60 D16 codes
	 * from the receiving plane, before accounting for the four raster samples. */
	const unsigned mode = (unsigned)shadow_filter_want();
	bias[0] = (float)codbod_cascade_bias_codes(0) / 65535.0f;
	bias[1] = (float)codbod_cascade_bias_codes(1) / 65535.0f;
	/* Each tile and its viewport scale with the depth texture. The guest
	 * projects receivers over 254 units inside a 255-unit caster viewport.
	 * Expanding that span only on larger maps displaced the lookup by up
	 * to two native texels, removing shadows under eaves and at contacts.
	 * Preserve the authored matrices and let the existing split crossfade
	 * and tile-bounded edge gathers operate at physical texel resolution. */
	return arm >= 0 ? 0 : (mode ? 1 : 2);
}

/* The full point and spot programs read m_IntensityAndPad.x for specular
 * only. Leave their diffuse variants and the packed high half untouched. */
static void codbod_local_specular(const GfxDraw *d, const UsseProgram *vp, const UsseProgram *fp, UsseDraw *uniforms) {
	static float point_factor = -1.0f, spot_factor = -1.0f;
	float factor;
	unsigned word;
	if (codbod_light_program(vp, d->vprog, 0xaaefaa12u, 566) &&
	    codbod_light_program(fp, d->fprog, 0x95234519u, 827)) {
		if (point_factor < 0.0f) point_factor = codbod_effect_factor("RECOMP_CODBOD_POINT_SPECULAR");
		factor = point_factor;
		word = 6;
	} else if (codbod_light_program(vp, d->vprog, 0x57ef8889u, 547) &&
	           codbod_light_program(fp, d->fprog, 0x94ac9c7cu, 1044)) {
		if (spot_factor < 0.0f) spot_factor = codbod_effect_factor("RECOMP_CODBOD_SPOT_SPECULAR");
		factor = spot_factor;
		word = 10;
	} else return;
	if (factor == 1.0f) return;
	uint32_t intensity = uniforms->sa[word].u;
	uniforms->sa[word].u = (intensity & 0xffff0000u) | usse_scale_f16((uint16_t)intensity, factor);
}

static void codbod_lamp_halo(const GfxDraw *d, const UsseProgram *vp, const UsseProgram *fp, UsseDraw *uniforms) {
	if (usse_program_hash(fp) != CODBOD_SOFT_PARTICLE_HASH) return;
	float gain = 1.0f;
	static float factor = -1.0f;
	if (factor < 0.0f) factor = codbod_effect_factor(getenv("RECOMP_CODBOD_PROFILE_HALO") ? "RECOMP_CODBOD_PROFILE_HALO" : "RECOMP_CODBOD_LAMP_HALO");
	const GfxTexture *texture = &d->tex[0];
	if (factor != 1.0f && texture->data && texture->format == 0x85018000u && texture->height == 256 &&
	    codbod_light_program(fp, d->fprog, CODBOD_SOFT_PARTICLE_HASH, 578)) {
		/* Match the captured flare and beam textures by their top-level BC1
		 * bytes. Other effects use this program with different textures. */
		if (texture->width == 256 && codbod_light_program(vp, d->vprog, 0x83d893efu, 1846) &&
		    hash_bytes(G(texture->data), 32768) == 0x59ce7c3d5ebddcbeull)
			gain = factor;
		if (texture->width == 512 && codbod_light_program(vp, d->vprog, 0x43171027u, 1121) &&
		    hash_bytes(G(texture->data), 65536) == 0x1350cdb6dbafdbf7ull)
			gain = factor;
	}
	memcpy(&uniforms->sa[CODBOD_SOFT_PARTICLE_GAIN_SA].u, &gain, sizeof gain);
}

/* The two tracer materials can span the view at any camera angle. Suppress
 * their colour-only draws by asset content, independent of screen position. */
static int codbod_tracer_draw(const GfxDraw *d) {
	const GfxTexture *t = &d->tex[0];
	return tracer_mode() && tracer_shape(t) && !d->depth_write && !d->stencil_fail &&
	       !d->depth_fail && !d->depth_pass && tracer_signature(t);
}

/* Bound the guest tracer before rasterization so an unverified streak cannot
 * cover the view. Accepted draws retain their guest depth test and blending. */
static int codbod_local_tracer(const GfxDraw *d) {
	if (d->count < 6 || d->count > 60 || d->count % 6 || d->cull || d->vis_addr || !d->indices ||
	    !d->viewport_set || d->viewport_disabled || !isfinite(d->vp_xscale) || !isfinite(d->vp_yscale) ||
	    gfx_prim_kind(d->prim) != GFX_PRIM_TRIANGLES || !codbod_lighting_surface(&scene_target) ||
	    !codbod_accumulation_offset(scene_target.data - scene_target.ds_data)) return 0;
	const UsseProgram *vp = usse_get(d->vprog), *fp = usse_get(d->fprog);
	if (!vp || !fp || usse_program_hash(vp) != 0xcff44e52u || usse_program_hash(fp) != 0xe60be83du)
		return 0;
	float box[6], kx, ky;
	/* With at most 60 indices, the 64-sample call visits every vertex. */
	if (!gfx_draw_clip_bounds(d, 64, box) || box[4] <= 0.25f || box[0] < -1.f || box[1] > 1.f ||
	    box[2] < -1.f || box[3] > 1.f) return 0;
	gfx_line_pixels(d, scene_target.width, scene_target.height, &kx, &ky);
	return (box[1] - box[0]) * kx <= 64.f && (box[3] - box[2]) * ky <= 64.f;
}

/* The close-up muzzle sprite has its own BC3 atlas. The same particle programs
 * also draw other effects, so identify the texture as well as the draw state. */
static int codbod_hide_muzzle_flash(const GfxDraw *d) {
	const GfxTexture *t = &d->tex[0];
	if (!d->fprog || !t->data || t->width != 1024 || t->height != 1024 ||
	    t->format != 0x87018000u || d->depth_write || d->stencil_fail || d->depth_fail || d->depth_pass) return 0;
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		const char *value = getenv("RECOMP_CODBOD_HIDE_MUZZLE_FLASH");
		enabled = title && value && !strcmp(title, "PCSB00232") && !strcmp(value, "1");
	}
	if (!enabled) return 0;
	uint32_t size;
	return usse_content_hash(d->fprog, &size) == 0xe60be83du && size == 316 &&
	       hash_bytes(G(t->data), 65536) == 0xf93df851e0d912e8ull;
}

/* The positive witness (the 2026-12-09 fbwarn card): every successful grade-draw
 * identification counts, and the total is reported at process exit (the kernel.c
 * by_work memo atexit pattern) -- the phase-1 engagement evidence becomes a
 * self-contained per-run instrument. The position-only counter carries the benign
 * single-component rebinds as a NON-consuming class (they must not spend the site-3
 * relocation once-flag). The packed G-buffer counter (target_kind_of, declared above)
 * rides the same line. A run with no counter set prints nothing. The atexit handler does
 * not run on _exit()/abort() paths (the window-close quit bypasses it); the
 * frame-capped exit() runs reach it. */
static unsigned codbod_grade_identified;
static unsigned codbod_grade_position_only_mismatch;
static void codbod_grade_identified_atexit(void) {
	if (codbod_grade_identified || codbod_grade_position_only_mismatch || codbod_gbuffer_identified)
		fprintf(stderr, "codbod grade draws identified: %u (position-only mismatches: %u) gbuffer-0x338000 matches: %u\n",
		        codbod_grade_identified, codbod_grade_position_only_mismatch, codbod_gbuffer_identified);
}
__attribute__((constructor)) static void codbod_grade_identified_init(void) { atexit(codbod_grade_identified_atexit); }

/* INSTR-139: the shadow-caster census (RECOMP_SHADOW_CASTER_TRACE=1, default off). The depth-only
 * cascaded shadow atlas scene (the scratch target) records the guest fragment program of every GPU
 * draw it submits, with that program's draw count and the first draw's region clip (guest pixels;
 * cur_wx0.. is set above the trace blocks). The once-per-run dump answers the enemy-shadow study's
 * M-A vs M-B (report/instr139/enemy-shadow-study.md): the character meshes' hashes among the
 * casters = M-B (the atlas density/blur wash), the world/static set only = M-A (the authored blob).
 * Draws the soft path took (soft_fallback returns above the census site) are not counted -- the
 * study's live sessions show sw_draws = 0, so the GPU set is the full caster set there. A run with
 * the gate unset never touches the table and prints nothing. The atexit handler does not run on
 * the window-close _exit path; gfx_gpu_quit dumps there instead (the dumped flag keeps one dump). */
static uint32_t caster_seen[256];
static int caster_nseen, caster_bounds[256][4], caster_dumped;
static unsigned caster_counts[256];
static void caster_census_dump(void) {
	if (caster_dumped || !caster_nseen) return;
	caster_dumped = 1;
	for (int i = 0; i < caster_nseen; i++)
		fprintf(stderr, "CoD shadow caster program %#x: %u draws, the bounds %d,%d-%d,%d\n",
		        caster_seen[i], caster_counts[i], caster_bounds[i][0], caster_bounds[i][1], caster_bounds[i][2], caster_bounds[i][3]);
	fprintf(stderr, "CoD shadow caster census: %d distinct programs%s\n", caster_nseen,
	        caster_nseen == 256 ? " (table full: further programs unrecorded)" : "");
}
__attribute__((constructor)) static void caster_census_init(void) { atexit(caster_census_dump); }

static int codbod_compare_shadow_caster(const GfxDraw *d, const UsseProgram *vp, const UsseProgram *fp) {
	static int enabled = -1;
	static uint64_t first, last, reported = UINT64_MAX;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		enabled = title && !strcmp(title, "PCSB00232") &&
		    codbod_shadow_trace_range(getenv("RECOMP_CODBOD_SHADOW_CASTER_COMPARE"), &first, &last);
	}
	if (!enabled || gpu_frame_no < first || gpu_frame_no > last || scene_entry != &scratch_entry ||
	    scene_target.ds_format != 0x02444000u || scene_target.width != 1024 || scene_target.height != 1024 ||
	    !scene_target.ds_force_store || !d->depth_write || !vp || !fp ||
	    usse_program_hash(vp) != 0x68a5e3c8u || usse_program_hash(fp) != 0xf748f34cu) return 0;
	const int arm = codbod_shadow_compare_arm(gpu_frame_no, first, last);
	if (reported != gpu_frame_no) {
		reported = gpu_frame_no;
		fprintf(stderr, "CoD shadow caster comparison: frame %llu arm %c skinned atlas writes %s\n",
		        (unsigned long long)gpu_frame_no, 'A' + arm, arm == 1 ? "omitted" : "kept");
	}
	return arm == 1;
}

/* A mesh candidate can be correlated between the atlas and the visible geometry
 * pass by its streams, indices and vertex program. A region clip is not a mesh bound. */
static void codbod_shadow_draw_trace(const GfxDraw *d, const UsseProgram *vp, const UsseProgram *fp,
		const UsseDraw *vertex) {
	static int enabled = -1;
	static uint64_t first, last;
	static unsigned rows[2];
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		const char *option = getenv("RECOMP_CODBOD_SHADOW_DRAW_TRACE");
		enabled = title && !strcmp(title, "PCSB00232") && codbod_shadow_trace_range(option, &first, &last);
		if (title && !strcmp(title, "PCSB00232") && option && !enabled)
			fprintf(stderr, "CoD shadow draw: expected first:last (up to 16 frames)\n");
	}
	if (!enabled || gpu_frame_no < first || gpu_frame_no > last) return;
	const int atlas = scene_entry == &scratch_entry;
	if (!atlas && (scene_target.format != 0x01000000u || scene_target.width != 720 ||
	    scene_target.height != 408 || !scene_target.depth || !scene_target.data ||
	    scene_target.ds_data <= scene_target.data || scene_target.ds_data - scene_target.data != 0x338000u)) return;
	const char *pass = atlas ? "atlas" : "geometry";
	if (rows[atlas] >= 8192u) {
		if (rows[atlas] == 8192u) {
			rows[atlas]++;
			fprintf(stderr, "CoD shadow draw: %s capture capped at 8192 rows\n", pass);
		}
		return;
	}
	rows[atlas]++;
	const unsigned streams = (unsigned)SDL_clamp(d->nstream, 0, 16);
	const unsigned long long mesh_streams = (unsigned long long)hash_bytes(d->stream, streams * sizeof d->stream[0]);
	const unsigned long long mesh_strides = (unsigned long long)hash_bytes(d->stride, streams * sizeof d->stride[0]);
	/* Sample the submitted index order and one floating-point input independently
	 * of guest addresses. This can correlate a moved buffer, not identify an actor. */
	const GfxAttr *sample_attr = NULL;
	for (int i = 0; i < d->nattr && i < 16; ++i) {
		const GfxAttr *attr = &d->attr[i];
		if (attr->stream < streams && attr->comps >= 3 && attr->format >= 8 && attr->format <= 10 &&
		    (!sample_attr || attr->reg < sample_attr->reg)) sample_attr = attr;
	}
	unsigned long long index_sample = 0, attr_sample = 0;
	if (d->indices && d->count >= 3) {
		uint32_t indices[12];
		uint8_t values[12][12] = {0};
		const unsigned attr_bytes = sample_attr && sample_attr->format == 8 ? 6u : 12u;
		const uint32_t first_index = index_at(d, 0);   /* the draw already fetched these indices */
		static uint64_t region_frame = UINT64_MAX;
		static uint32_t region_lo[64], region_hi[64];
		static int region_count;
		if (sample_attr && gpu_frame_no != region_frame) {
			extern int guest_mem_ranges(uint32_t lo[], uint32_t hi[], int max);
			region_count = guest_mem_ranges(region_lo, region_hi, 64);
			region_frame = gpu_frame_no;
		}
		int sampled_attr = sample_attr != NULL;
		for (unsigned i = 0; i < 12; ++i) {
			const uint32_t index = index_at(d, (uint32_t)((uint64_t)(d->count - 1) * i / 11));
			indices[i] = index - first_index;
			if (!sampled_attr) continue;
			const unsigned stream = sample_attr->stream;
			const uint64_t addr = (uint64_t)d->stream[stream] + (uint64_t)index * d->stride[stream] + sample_attr->offset;
			int mapped = 0;
			for (int j = 0; j < region_count; ++j)
				if (addr >= region_lo[j] && addr + attr_bytes <= region_hi[j]) { mapped = 1; break; }
			if (d->stream[stream] && d->stride[stream] && mapped)
				memcpy(values[i], G((uint32_t)addr), attr_bytes);
			else sampled_attr = 0;
		}
		index_sample = (unsigned long long)hash_bytes(indices, sizeof indices);
		if (sampled_attr) attr_sample = (unsigned long long)hash_bytes(values, sizeof values);
	}
	const unsigned long long pose_sample = (unsigned long long)hash_bytes(vertex->sa, 32 * sizeof vertex->sa[0]);
	fprintf(stderr, "CoD shadow draw: pass=%s frame=%llu draw=%u target=%#x depth=%#x "
		"vp=%#x vp_hash=%#x fp=%#x fp_hash=%#x prim=%#x indices=%#x index_format=%#x count=%u "
		"streams=%u stream_hash=%llx stride_hash=%llx stream0=%#x stream1=%#x vuniforms=%#x "
		"vubuf=%#x,%#x,%#x,%#x clip=%d,%d,%d,%d viewport=%g,%g,%g,%g depth_write=%d "
		"index_sample=%llx attr_sample=%llx attr_format=%u pose_sample=%llx\n",
		pass, (unsigned long long)gpu_frame_no, n_gpu_draws, scene_target.data, scene_target.ds_data,
		d->vprog, vp ? usse_program_hash(vp) : 0u, d->fprog, fp ? usse_program_hash(fp) : 0u,
		d->prim, d->indices, d->index_format, d->count, streams, mesh_streams, mesh_strides,
		streams ? d->stream[0] : 0u, streams > 1 ? d->stream[1] : 0u, d->vuniforms,
		d->vubuf[0], d->vubuf[1], d->vubuf[2], d->vubuf[3], cur_wx0, cur_wy0, cur_wx1, cur_wy1,
		d->vp_xoff, d->vp_yoff, d->vp_xscale, d->vp_yscale, d->depth_write,
		index_sample, attr_sample, sample_attr ? (unsigned)sample_attr->format : 0u, pose_sample);
}

static int codbod_grade_draw(const GfxDraw *d, const UsseProgram *vp, const UsseProgram *fp) {
	if (!codbod_lighting_roles_enabled())
		return d->vprog == 0x16f38780u && d->fprog == 0x16f38480u &&
		       d->tex[0].data == 0x21e00000u && scene_entry->addr == 0x21378000u;
	const uint32_t depth = scene_target.ds_data;
	const GfxTexture *atlas = &d->tex[0], *light = &d->tex[1], *position = &d->tex[2];
	const int position_bound = position->data - depth == 0xd60000u &&
		position->format == 0x1b001400u && position->width == 720 && position->height == 408;
	/* Refraction can leave the other light accumulator bound in the unused
	 * guest slot. Both surfaces still have the established lighting roles. */
	const int refraction_tail = position->data != light->data &&
		codbod_accumulation_offset(position->data - depth) &&
		position->format == light->format && position->width == light->width && position->height == light->height;
	if (!codbod_lighting_surface(&scene_target) || scene_target.data - depth != 0x9b8000u ||
	    atlas->data - depth != 0x1440000u || atlas->format != 0x1b001400u || atlas->width != 1024 || atlas->height != 256 ||
	    !codbod_accumulation_offset(light->data - depth) || light->format != 0x0c010400u || light->width != 720 || light->height != 408 ||
	    (!position_bound && !refraction_tail)) {
		/* INSTR-136 risk 1 (the S13 class): the scoped grade draw is identified by render-heap
		 * offsets; a relocation makes the grade silently stop engaging (the phase-1 trace's
		 * "grade: frame" lines would just disappear). The grade programs matching prove this
		 * really is the grade draw. The benign classes (the 2026-12-09 fbwarn verdict, H2, and
		 * the 12-09 re-accept transient): the boot draw's unbound position target (data 0, its
		 * diff wraps) is neither warned nor counted; a bound-but-wrong load-transition rebind
		 * (only the position witness moved, e.g. 0xf30154c0 during the briefing->map rebuild)
		 * is counted in the exit counter and does NOT consume this once-flag; the scene COLOR
		 * sibling shape that fires sites 1/2 is excluded there, and this site requires the
		 * calibrated color offset, so it has no analog here. The once-flag is consumed only by
		 * a multi-component mismatch -- the color or the atlas witness moved too -- which is
		 * the true relative-layout change. The log is once-only and changes nothing. */
		const int color_moved = scene_target.data - depth != 0x9b8000u;
		const int atlas_moved = atlas->data - depth != 0x1440000u;
		static int reported_relocation;
		if (!reported_relocation && position->data && (color_moved || atlas_moved) &&
		    codbod_lighting_surface(&scene_target) && vp && fp &&
		    usse_program_hash(vp) == 0xbfbce73du && RD32(d->vprog + 8) == 355 &&
		    usse_program_hash(fp) == 0xd32badecu && RD32(d->fprog + 8) == 741) {
			reported_relocation = 1;
			fprintf(stderr, "codbod grade draw: grade programs matched but the render-heap offsets moved (color-depth %#x atlas-depth %#x light-depth %#x position-depth %#x, expected color-depth 0x9b8000, atlas-depth 0x1440000, light-depth 0x678000 or 0x818000, position-depth 0xd60000): the grade draw is not identified\n",
			        scene_target.data - depth, atlas->data - depth, light->data - depth, position->data - depth);
		}
		/* The position-only transient (non-consuming): only the position witness moved while
		 * the color/atlas/light witnesses all stayed calibrated. The enclosing branch fired,
		 * so reaching here with every other witness calibrated means the position component
		 * mismatched (offset or format/size). The counter tallies the draws hitting the
		 * calibration predicate during a position-only transient (draws, not deduplicated
		 * events) -- the documented instrument semantics, no gating. */
		if (position->data && !color_moved && !atlas_moved &&
		    codbod_lighting_surface(&scene_target) &&
		    atlas->format == 0x1b001400u && atlas->width == 1024 && atlas->height == 256 &&
		    codbod_accumulation_offset(light->data - depth) &&
		    light->format == 0x0c010400u && light->width == 720 && light->height == 408)
			codbod_grade_position_only_mismatch++;
		return 0;
	}
	if (!(vp && fp && usse_program_hash(vp) == 0xbfbce73du && RD32(d->vprog + 8) == 355 &&
	      usse_program_hash(fp) == 0xd32badecu && RD32(d->fprog + 8) == 741)) return 0;
	static int reported_refraction_tail;
	if (refraction_tail && !reported_refraction_tail) {
		reported_refraction_tail = 1;
		fprintf(stderr, "codbod grade draw: refraction light pair keeps the exposure history\n");
	}
	/* The first successful identification prints the four calibrated offsets once: a
	 * self-calibrating witness that the calibration holds on this build. Boundary: a
	 * position-component drift shows only in the position-only count (the identified
	 * line prints once per process and never re-prints); a drift that moves color or
	 * atlas trips the once relocation warning; a light-only or atlas-format-only drift
	 * is currently invisible to both. */
	static int reported_identified;
	if (!reported_identified) {
		reported_identified = 1;
		fprintf(stderr, "codbod grade draw identified: color-depth %#x atlas-depth %#x light-depth %#x position-depth %#x (the calibration holds)\n",
		        scene_target.data - depth, atlas->data - depth, light->data - depth, position->data - depth);
	}
	codbod_grade_identified++;
	return 1;
}

/* PCSB00232's post-process material carries manual_average_luminance in SA3.lo.
 * The colour matrix can animate independently while this exposure history is live. */
static void codbod_stabilize_exposure(UsseDraw *uniforms) {
	static int enabled = -1;
	/* Modes: 1 = the legacy soft-step, 2 = the production dark-pulse guard,
	 * 3 = the console-parity wall-rate cap (mode 2, the owner A/B preset). */
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		const char *setting = getenv("RECOMP_CODBOD_STABLE_EXPOSURE");
		enabled = 0;
		if (title && !strcmp(title, "PCSB00232") && setting && !gfx_check_on()) {
			if (!strcmp(setting, "1")) enabled = 1;
			if (!strcmp(setting, "2")) enabled = 2;
			if (!strcmp(setting, "3")) enabled = 3;
		}
	}
	if (!enabled) return;
	static uint64_t frame;
	static uint64_t hold_until;
	static int hold_direction;
	static float filtered;
	static float previous_average;
	static uint16_t whitepoint;
	static uint32_t grade[6];
	static int cinematic;
	extern int display_frame_rate_60(void);
	const uint32_t word = uniforms->sa[3].u;
	const float average = half_to_float((uint16_t)word);
	if (!display_frame_rate_60() || !isfinite(average) || average <= 0.0f) {
		filtered = 0.0f;
		return;
	}
	const uint16_t white = (uint16_t)uniforms->sa[1].u;
	uint32_t matrix[6];
	for (int i = 0; i < 6; i++) matrix[i] = uniforms->sa[6 + i].u;
	const int next_cinematic = half_to_float(white) >= 1.5f;
	const int guard = enabled >= 2; /* modes 2 and 3 share the dark-pulse guard */
	const int interrupted = gpu_frame_no > frame + (guard ? 3 : 1);
	const int grade_changed = enabled == 1
		? whitepoint != white || memcmp(grade, matrix, sizeof matrix)
		: cinematic != next_cinematic;
	if (filtered <= 0.0f || interrupted || grade_changed) {
		filtered = average;
		previous_average = average;
		hold_until = 0;
		whitepoint = white;
		memcpy(grade, matrix, sizeof grade);
		cinematic = next_cinematic;
	} else if (frame != gpu_frame_no) {
		/* The guest adapts per tick: scale the constants for wall time so the
		 * 60/30-tick settings clamp at the same luminance-per-second --
		 * (1 - step) * rate = const, hold / rate = const (0.99 @ 60 ~= 0.980 @ 30
		 * = the 0.603/s production cap (0.6061/s at 30, within the 5 pct band); hold 30 @ 60 == 15 @ 30 = the same 0.5 s
		 * window; the display_frame_rate_60() span idiom at the airbase smooth
		 * below). Mode 3 caps the step at the console's measured organic rate
		 * (-ln(0.995) * 60 = 0.300/s vs 0.296/s, report/instr139). */
		const float step60 = guard && !cinematic ? (enabled == 3 ? 0.995f : 0.99f) : 0.94f;
		const float step = 1.0f - (1.0f - step60) * (display_frame_rate_60() ? 1.0f : 2.0f);
		/* The grade can turn either direction of an exposure excursion into a dark pulse. */
		if (guard && !cinematic && gpu_frame_no >= hold_until) {
			hold_direction = 0;
			if (average < 0.75f * fminf(previous_average, filtered)) hold_direction = -1;
			if (average > fmaxf(previous_average, filtered) / 0.75f) hold_direction = 1;
			if (hold_direction) hold_until = gpu_frame_no + (display_frame_rate_60() ? 30u : 15u);
		}
		if ((average - filtered) * hold_direction <= 0.0f) hold_until = 0;
		if (gpu_frame_no >= hold_until)
			filtered = fmaxf(step * filtered, fminf(filtered / step, average));
		previous_average = average;
	}
	frame = gpu_frame_no;
	if (filtered == average) return;
	uniforms->sa[3].u = (word & 0xffff0000u) | usse_scale_f16((uint16_t)word, filtered / average);
	static int trace = -1;
	if (trace < 0) trace = getenv("RECOMP_CODBOD_ATLAS_TRACE") != NULL;
	if (trace) fprintf(stderr, "exposure: frame %llu %.9g -> %.9g\n", (unsigned long long)frame, average, filtered);
}
/* Apply the measured airbase calibration to the identified lightmap. Ease the
 * host gain independently of the guest's animated colour matrix. */
static void codbod_calibrate_airbase(const GfxDraw *d, UsseDraw *uniforms) {
	static int enabled = -1;
	static int smooth, blend_boundaries;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		const char *option = getenv("RECOMP_CODBOD_AIRBASE_GRADE");
		const char *transition = getenv("RECOMP_CODBOD_AIRBASE_SMOOTH");
		const char *boundary = getenv("RECOMP_CODBOD_AIRBASE_BLEND");
		enabled = title && option && !strcmp(title, "PCSB00232") && !strcmp(option, "1") && !gfx_check_on();
		smooth = transition && !strcmp(transition, "1");
		blend_boundaries = smooth && boundary && !strcmp(boundary, "1");
	}
	if (!enabled) return;
	static uint64_t frame;
	static uint64_t fade_start;
	static int identified;
	static int saw_authored_grade;
	static float from_gain = 1.0f, target_gain = 1.0f;
	static CodbodAirbaseBlend blend;
	if (gpu_frame_no > frame + 3 || gpu_frame_no < frame) {
		identified = 0;
		saw_authored_grade = 0;
		blend = (CodbodAirbaseBlend){0};
	}
	frame = gpu_frame_no;
	const uint32_t exposure = uniforms->sa[0].u;
	if ((uint16_t)exposure != 0x3266u || (uint16_t)uniforms->sa[1].u != 0x3c00u ||
	    (uint16_t)uniforms->sa[2].u != 0x3800u) {
		identified = 0;
		saw_authored_grade = 0;
		blend = (CodbodAirbaseBlend){0};
		return;
	}
	static const float neutral[12] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0 };
	int neutral_grade = 1;
	for (unsigned i = 0; i < 12; i++) {
		const uint16_t packed = (uint16_t)(uniforms->sa[6 + i / 2].u >> (16 * (i & 1)));
		if (!(fabsf(h2f(packed) - neutral[i]) <= 0.0001f)) {
			neutral_grade = 0;
			break;
		}
	}
	const GfxTexture *lightmap = &d->tex[4];
	if (blend_boundaries) {
		extern int display_frame_rate_60(void);
		const int match = neutral_grade && lightmap->data && lightmap->format == 0x85010000u &&
			lightmap->width == 512 && lightmap->height == 512 &&
			hash_bytes(G(lightmap->data), 1024) == 0x3bb010537e26399eull;
		const float wanted = match ? 0.5f : 1.0f;
		if (match != identified) {
			identified = match;
			fprintf(stderr, "CoD airbase: reference exposure %s at frame %llu\n",
				match ? "enter" : "leave", (unsigned long long)frame);
		}
		/* Keep the gain continuous while the same grade draw switches lightmaps. */
		const float gain = codbod_airbase_blend_gain(&blend, frame, display_frame_rate_60() ? 18u : 9u, wanted);
		airbase_pending = 2.0f * (1.0f - gain);
		if (gain != 1.0f)
			uniforms->sa[0].u = (exposure & 0xffff0000u) | usse_scale_f16((uint16_t)exposure, gain);
		return;
	}
	if (!neutral_grade && (!smooth || !identified)) {
		identified = 0;
		saw_authored_grade = 1;
		return;
	}
	if ((smooth || !identified) && (!lightmap->data || lightmap->format != 0x85010000u ||
	    lightmap->width != 512 || lightmap->height != 512 ||
	    hash_bytes(G(lightmap->data), 1024) != 0x3bb010537e26399eull)) {
		identified = 0;
		saw_authored_grade = !neutral_grade;
		return;
	}
	const float wanted = neutral_grade ? 0.5f : 1.0f;
	float gain = wanted;
	if (smooth) {
		extern int display_frame_rate_60(void);
		const unsigned span = display_frame_rate_60() ? 18u : 9u;
		if (identified) {
			const float t = fminf(1.0f, (float)(frame - fade_start) / (float)span);
			gain = from_gain + (target_gain - from_gain) * t * t * (3.0f - 2.0f * t);
		} else if (saw_authored_grade) gain = 1.0f;
	}
	if (!identified || target_gain != wanted) {
		if (neutral_grade) fprintf(stderr, "CoD airbase: reference exposure active at frame %llu\n",
		                         (unsigned long long)frame);
		identified = 1;
		from_gain = gain;
		target_gain = wanted;
		fade_start = frame;
		saw_authored_grade = 0;
	}
	airbase_pending = 2.0f * (1.0f - gain);
	uniforms->sa[0].u = (exposure & 0xffff0000u) | usse_scale_f16((uint16_t)exposure, gain);
}

static void codbod_grade_trace(const UsseDraw *uniforms, uint32_t guest_exposure, uint32_t guest_average) {
	static int enabled = -1;
	static unsigned rows;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE");
		const char *trace = getenv("RECOMP_CODBOD_GRADE_TRACE");
		enabled = title && trace && !strcmp(title, "PCSB00232") && !strcmp(trace, "1");
	}
	if (!enabled || rows >= 60000) return;
	rows++;
	uint32_t matrix[6];
	for (unsigned i = 0; i < 6; i++) matrix[i] = uniforms->sa[6 + i].u;
	fprintf(stderr, "grade: frame %llu exposure %.8g -> %.8g average %.8g -> %.8g whitepoint %.8g matrix %016llx\n",
	        (unsigned long long)gpu_frame_no,
	        h2f((uint16_t)guest_exposure), h2f((uint16_t)uniforms->sa[0].u),
	        h2f((uint16_t)guest_average), h2f((uint16_t)uniforms->sa[3].u),
	        h2f((uint16_t)uniforms->sa[1].u), (unsigned long long)hash_bytes(matrix, sizeof matrix));
}
static int gfx_check_reported, full_reported;
/* INSTR-42: the per-class repeat bound. The known HUD glyph classes (0x8196/0x8197 pairs) diverge
 * cosmetically EVERY frame and used to exhaust the global 400-report cap by frame ~281, blinding
 * the referee to every draw after that -- including the whole mission (the first in-mission
 * composite frame = 2237; every "clean" r31-r34 verdict certified no in-mission draw). A class
 * whose (vprog, fprog) pair has reported 16 times in this run is established: skip it entirely
 * (also saves the per-frame software replay cost) and keep the global budget for the new classes. */
static int gfx_check_class(uint32_t vp, uint32_t fp, int bump) {
	static uint32_t pairs[64][2]; static int counts[64]; static int n;
	for (int i = 0; i < n; i++) if (pairs[i][0] == vp && pairs[i][1] == fp) { if (bump) counts[i]++; return counts[i]; }
	if (!bump || n >= 64) return 0;
	pairs[n][0] = vp; pairs[n][1] = fp; counts[n] = 1; n++; return 1;
}
/* RECOMP_GFX_CHECK=rgb: ignore alpha (a target that is only ever presented never shows it, and an
 * alpha-only difference in a clear otherwise stops the check before any visible divergence) */
static int gfx_check_channels(void) { static int n = 0; if (!n) { const char *e = getenv("RECOMP_GFX_CHECK"); n = e && !strcmp(e, "rgb") ? 3 : 4; } return n; }
static void gfx_check_draw(const GfxDraw *d, TargetEntry *e, int has_depth, const uint8_t *pre_raw, uint32_t pre_bytes) {
	if (gfx_check_reported >= 400 && full_reported) return;
	if (gfx_check_class(d->vprog, d->fprog, 0) >= 16) return;   /* an established class: re-checking it every frame only burns the budget (INSTR-42) */
	uint32_t n4 = 4u * e->width * e->height;
	uint8_t *gpu_rgba = malloc(n4);
	if (!gpu_rgba || !target_download_to_buffer(e, gpu_rgba)) { free(gpu_rgba); return; }   /* the GPU's own result for this draw, straight off the texture -- doesn't touch guest memory */

	uint8_t *post_raw = malloc(pre_bytes); memcpy(post_raw, G(e->addr), pre_bytes);   /* whatever the real run currently has there (likely still pre_raw: only GPU draws touch guest memory via explicit syncs) */
	memcpy(G(e->addr), pre_raw, pre_bytes);   /* the agreed-upon starting point */
	/* textures that are live GPU render targets: the software draw reads them from guest memory */
	for (int u = 0; u < 16; u++) if (d->tex[u].data) for (int ti = 0; ti < ntargets; ti++)
		if (targets[ti].addr == d->tex[u].data && &targets[ti] != e) target_sync_for_cpu(&targets[ti]);
	/* INSTR-38 PHASE 2 (RECOMP_GFX_CHECK_DEPTH=1): the sync above sees colour targets only. An X8U24
	 * texture over a DepthEntry would decode whatever a software store last wrote -- on this title the
	 * census proved that an all-zero constant nobody refreshes (report/instr38/depth-provenance.md).
	 * The depth view the real draw sampled holds this frame's depth: download it, recover the raw
	 * 24-bit words in float64, and plant them in the guest bytes the software draw is about to read.
	 * Checked draws only, one span per texture, saved and restored below with the colour span. */
	static int check_depth_on = -1; if (check_depth_on < 0) check_depth_on = getenv("RECOMP_GFX_CHECK_DEPTH") != 0;
	uint8_t *depth_span = 0; size_t depth_span_bytes = 0; uint32_t depth_span_addr = 0;
	if (check_depth_on) for (int u = 0; u < 16; u++) if (d->tex[u].data && (!depth_span_addr || d->tex[u].data != depth_span_addr)) {
		const GfxTexture *t = &d->tex[u];
		DepthEntry *de = (t->format & 0xff000000u) == 0x15000000u ? depth_entry_over_texture(t, 1) : 0;
		if (!de || !de->gpu_newer) continue;
		const uint64_t zg = de->stored_ok ? de->stored_zgen : de->zgen;
		TexEntry *v = 0;
		for (int i = 0; i < nviews; i++) if (views[i].view_src == de && views[i].view_depth && views[i].view_gen == zg && views[i].tex &&
		    views[i].addr == t->data && views[i].format == t->format &&
		    views[i].width == t->width && views[i].height == t->height &&
		    views[i].layout == ((t->u_mode >> 4) & 3) && views[i].sx == de->sx && views[i].sy == de->sy &&
		    (views[i].vfmt == SDL_GPU_TEXTUREFORMAT_R32_FLOAT || views[i].vfmt == SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT)) {
			v = &views[i];
			break;
		}
		if (!v) continue;   /* no live view for this surface (built before the check, or hoisted away): the draw stays "not referee-able" on depth */
		const uint32_t vw = TSX(v, v->width), vh = TSY(v, v->height);
		const uint32_t lanes = v->vfmt == SDL_GPU_TEXTUREFORMAT_R32_FLOAT ? 1u : 4u;
		SDL_GPUTransferBufferCreateInfo xci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = 4u * lanes * vw * vh };
		SDL_GPUTransferBuffer *xb = SDL_CreateGPUTransferBuffer(gpu(), &xci);
		if (!xb) continue;
		SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
		if (!cmd) { SDL_ReleaseGPUTransferBuffer(gpu(), xb); continue; }
		SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
		SDL_GPUTextureRegion srcr = { .texture = v->tex, .w = vw, .h = vh, .d = 1 };
		SDL_GPUTextureTransferInfo dsti = { .transfer_buffer = xb, .pixels_per_row = vw, .rows_per_layer = vh };
		SDL_DownloadFromGPUTexture(cp, &srcr, &dsti);
		SDL_EndGPUCopyPass(cp);
		SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
		if (!fence || !SDL_WaitForGPUFences(gpu(), 1, &fence, 1)) { if (fence) SDL_ReleaseGPUFence(gpu(), fence); SDL_ReleaseGPUTransferBuffer(gpu(), xb); continue; }
		SDL_ReleaseGPUFence(gpu(), fence);
		const float *q = (const float *)SDL_MapGPUTransferBuffer(gpu(), xb, false);   /* cycle=false: this download buffer holds the fence-completed copy (cycle=true would hand back a fresh zeroed one) */
		if (!q) { SDL_ReleaseGPUTransferBuffer(gpu(), xb); continue; }
		const uint32_t stride = t->format & 0xfffu ? t->format & 0xfffu : (t->width + 7u) & ~7u;   /* the texture's guest row, as the software texel walk takes it */
		const uint32_t sx = v->sx ? v->sx : 1, sy = v->sy ? v->sy : 1;
		depth_span_bytes = (size_t)stride * t->height * 4;
		depth_span = malloc(depth_span_bytes);
		if (depth_span) {
			depth_span_addr = t->data;
			memcpy(depth_span, G(t->data), depth_span_bytes);   /* saved: restored right after the software draw */
			for (uint32_t y = 0; y < t->height; y++) {
				uint32_t *row = (uint32_t *)(G(t->data) + (size_t)y * stride * 4);
				const uint32_t vy = SDL_min(cod_edge(sy,y,COD_Y),vh-1);
				for (uint32_t x = 0; x < t->width && x < stride; x++) {
					const uint32_t vx = SDL_min(cod_edge(sx,x,COD_X),vw-1);
					const double qv = q[((size_t)vy * vw + vx) * lanes];
					const uint32_t p = qv > 0.0 ? (uint32_t)floor(qv * 16777215.0 + 0.5) : 0u;   /* float64 recovery (PHASE 2.2) */
					row[x] = (row[x] & 0xff000000u) | (p & 0x00ffffffu);
				}
			}
			static unsigned said_rd; if (!said_rd++) fprintf(stderr, "referee depth: texture %#x surface %#x words %u\n", t->data, de->key, stride * t->height);
			static unsigned said_rd2; if (!said_rd2++) { const uint32_t *probe = (const uint32_t *)(G(t->data)); fprintf(stderr, "referee depth: row0 first words %08x %08x %08x %08x\n", probe[0] & 0xffffffu, probe[1] & 0xffffffu, probe[2] & 0xffffffu, probe[3] & 0xffffffu); }
		}
		SDL_UnmapGPUTransferBuffer(gpu(), xb);
		SDL_ReleaseGPUTransferBuffer(gpu(), xb);
	}
	GfxTarget gt = target_entry_as_gfx(e); gt.depth = has_depth;
	/* gfx_soft_draw's render() reads file-scope scene state (the colour target, the depth/stencil
	 * buffer) that only gfx_soft_begin_scene sets up -- in RECOMP_GFX=gpu that call never otherwise
	 * happens, so without this the "software reference" draw was a silent no-op (record_tri bails
	 * on scene_target.data==0) and soft_rgba below decoded the PRE-draw state, not a real render.
	 * NOTE: this resets the depth/stencil buffer to its cleared state rather than replaying this
	 * scene's actual accumulated depth history, so a depth-tested (not ALWAYS) draw deep in a 3D
	 * scene can still read as a false divergence here; good enough for the opaque/ALWAYS UI draws
	 * this is first catching, revisit if later reports turn out to be artifacts of this gap. */
	gfx_soft_begin_scene(&gt);
	gfx_soft_draw(d);                           /* same draw, software path, writing on top of that same starting point */
	gfx_soft_end_scene();                       /* the software path only records triangles at draw time; its flush rasterises them */
	uint8_t *soft_rgba = malloc(n4);
	gfx_decode_target_rgba8(&gt, soft_rgba);
	memcpy(G(e->addr), post_raw, pre_bytes);   /* restore: the GPU path stays authoritative for the real run */
	free(post_raw);
	if (depth_span) { memcpy(G(depth_span_addr), depth_span, depth_span_bytes); free(depth_span); depth_span = 0; }   /* INSTR-38: the depth guest bytes restored too */

	int x0 = -1, y0 = -1, x1 = -1, y1 = -1, ndiff = 0;
	const int tol = 12;   /* absorbs float-path rounding, not a real divergence (both sides already decode through the same gfx_decode_target_rgba8) */
	for (uint32_t y = 0; y < e->height; y++) for (uint32_t x = 0; x < e->width; x++) {
		const uint8_t *a = gpu_rgba + 4 * (y * e->width + x), *b = soft_rgba + 4 * (y * e->width + x);
		int diff = 0; for (int k = 0; k < gfx_check_channels(); k++) if (abs((int)a[k] - (int)b[k]) > tol) diff = 1;
		if (!diff) continue;
		ndiff++;
		if (x0 < 0 || (int)x < x0) x0 = (int)x; if ((int)x > x1) x1 = (int)x;
		if (y0 < 0 || (int)y < y0) y0 = (int)y; if ((int)y > y1) y1 = (int)y;
	}
	/* RECOMP_GFX_CHECK_FPROG=<addr>: the full report (with image dumps) goes to the first divergent
	 * draw of that fragment program instead of the first divergent draw overall */
	static long want_fp = -2; if (want_fp == -2) { const char *e = getenv("RECOMP_GFX_CHECK_FPROG"); want_fp = e ? strtol(e, 0, 16) : -1; }
	static int full_done; int full = ndiff && !full_done && (want_fp < 0 || (uint32_t)want_fp == d->fprog);
	if (ndiff && gfx_check_class(d->vprog, d->fprog, 1) > 16 && !full) ndiff = 0;   /* over this class's per-run bound: counted, not re-reported (INSTR-42) */
	if (full) full_done = full_reported = 1;
	if (ndiff && !full && gfx_check_reported++ >= 0) {   /* the rest: one line per divergent draw */
		const GfxTexture *t0 = d->tex[0].data ? &d->tex[0] : 0;
		fprintf(stderr, "RECOMP_GFX_CHECK: also divergent -- vprog=%#x fprog=%#x target=%#x fmt=%#x blend=%d depth=%u/%d  %d px, bbox (%d,%d)-(%d,%d)  tex0 %s%#x\n",
		        d->vprog, d->fprog, e->addr, e->format, d->blend.present, d->depth_func, d->depth_write, ndiff, x0, y0, x1, y1,
		        t0 ? "fmt " : "", t0 ? t0->format : 0);
		ndiff = 0;
	}
	if (ndiff) {
		fprintf(stderr, "RECOMP_GFX_CHECK: first divergent draw -- vprog=%#x fprog=%#x target=%#x %ux%u fmt=%#x\n"
		                "  blend=%d depth_func=%u depth_write=%d stencil_func=%u cull=%d\n"
		                "  %d/%u pixels differ (tol %d), bbox (%d,%d)-(%d,%d)\n",
		        d->vprog, d->fprog, e->addr, e->width, e->height, e->format,
		        d->blend.present, d->depth_func, d->depth_write, d->stencil_func, d->cull,
		        ndiff, e->width * e->height, tol, x0, y0, x1, y1);
		FILE *f = fopen("/tmp/gfxcheck_gpu.ppm", "wb");
		if (f) { fprintf(f, "P6\n%u %u\n255\n", e->width, e->height); for (uint32_t i = 0; i < e->width * e->height; i++) fwrite(gpu_rgba + 4 * i, 1, 3, f); fclose(f); }
		f = fopen("/tmp/gfxcheck_soft.ppm", "wb");
		if (f) { fprintf(f, "P6\n%u %u\n255\n", e->width, e->height); for (uint32_t i = 0; i < e->width * e->height; i++) fwrite(soft_rgba + 4 * i, 1, 3, f); fclose(f); }
		fprintf(stderr, "  saved /tmp/gfxcheck_gpu.ppm, /tmp/gfxcheck_soft.ppm\n");
		/* the textures it could read, decoded as the software path sees them (/tmp/gfxcheck_tex<unit>.ppm),
		 * and which one the GPU path would bind instead if the address is a live render target */
		for (int u = 0; u < 16; u++) {
			const GfxTexture *t = &d->tex[u];
			if (!t->data || !t->width || !t->height) continue;
			int live = 0; for (int ti = 0; ti < ntargets; ti++) if (targets[ti].addr == t->data) live = 1;
			fprintf(stderr, "  tex unit %d: data %#x fmt %#x %ux%u u_mode %#x v_mode %#x%s\n", u, t->data, t->format, t->width, t->height,
			        t->u_mode, t->v_mode, live ? "  [live GPU render target: GPU samples its colour texture]" : "");
			uint8_t *rgba = malloc(4u * t->width * t->height); gfx_decode_texture_rgba8(t, rgba);
			char path[64]; snprintf(path, sizeof path, "/tmp/gfxcheck_tex%d.ppm", u);
			FILE *tf = fopen(path, "wb");
			if (tf) { fprintf(tf, "P6\n%u %u\n255\n", t->width, t->height); for (uint32_t i = 0; i < (uint32_t)t->width * t->height; i++) fwrite(rgba + 4 * i, 1, 3, tf); fclose(tf); }
			free(rgba);
		}
		{   /* the interpreter's clip-space positions for the first vertices, to set against where the GPU drew */
			const UsseProgram *vp = usse_get(d->vprog);
			UsseDraw vd = {0}; UsseInst in;
			usse_setup_registers(vp, &vd, d->vuniforms, d->vubuf);
			memset(&in, 0, sizeof in); usse_run_secondary(vp, &in, &vd);
			fprintf(stderr, "  prim %u count %u; interpreter positions:", d->prim, d->count);
			for (uint32_t i = 0; i < d->count && i < 6; i++) {
				gfx_fetch_vertex_pa(d, usse_vertex_layout(vp), index_at(d, i), &in);
				usse_run_primary(vp, &in, &vd, 0, 0);
				fprintf(stderr, " (%g %g %g %g)", in.o[0].f, in.o[1].f, in.o[2].f, in.o[3].f);
			}
			fprintf(stderr, "\n");
		}
		{ const UsseFragLayout *fl = usse_fragment_layout(usse_get(d->fprog)); if (fl) for (int i = 0; i < fl->niters; i++) if (fl->iters[i].is_tex) fprintf(stderr, "  iterator %d samples unit %d into PA%d\n", i, fl->iters[i].tex_unit, fl->iters[i].pa); }
	}
	free(gpu_rgba); free(soft_rgba);
}

/* one draw on the CPU instead (a program the translator doesn't cover, a pipeline that couldn't be
 * made): the target synced down, the draw rasterised, the target synced back up. The software path
 * records triangles at draw time and rasterises them at its scene's flush -- a bare gfx_soft_draw
 * drew nothing (Unit 13's menu text went missing). Its depth buffer starts cleared: a depth-tested
 * fallback draw doesn't see this scene's GPU depth (fine for the overlays that need this so far) */
/* RECOMP_GPU_STATS=1: how many draws ran where, printed at present */
static struct { const char *why; uint32_t n; } fallback_why[8]; static int n_fallback_why;
/* RECOMP_GPU_SWFALL=1 (default off): the software-fallback variants. One line per variant the first time it runs -- its
 * fragment program, the GXM blend state that sent it there, the target's format and kind, depth state, whether the
 * program reads the framebuffer and whether it writes raw words -- and a 1 Hz line with each variant's draws and the
 * CPU time the whole round trip (target download, one software scene, upload) cost. The versioned rows carry
 * the same interval's present range for pairing with the CSV. Unset, every site here is a cached false branch. */
static int swfall_on(void) {
	static int v = -1;
	if (v < 0) { const char *e = getenv("RECOMP_GPU_SWFALL"); v = e && *e && strcmp(e, "0"); }
	return v;
}
typedef struct {
	const char *why; uint32_t fprog, vprog, addr, format; int kind, w, h;
	uint8_t bp, cf, af, cs, cd, as, ad, mask, dfunc, dwrite, fcolor, rawcolor;
	uint32_t n; uint64_t us, first_frame, last_frame;
} SwfallVariant;
static SwfallVariant swfall_v[32]; static int n_swfall; static uint64_t swfall_last_us;
static uint32_t swfall_untracked;
static void swfall_note(const GfxDraw *d, const TargetEntry *e, const char *why, uint64_t t0) {
	if (!swfall_on()) return;
	const uint64_t us = plat_now_us() - t0;
	const int kind = e ? e->kind : -1;
	const uint32_t format = e ? e->format : 0;
	const int width = e ? (int)e->width : 0, height = e ? (int)e->height : 0;
	int i = 0;
	for (; i < n_swfall; i++) {
		const SwfallVariant *v = &swfall_v[i];
		if (v->why == why && v->fprog == d->fprog && v->vprog == d->vprog && v->kind == kind &&
		    v->format == format && v->w == width && v->h == height)
			break;
	}
	if (i == (int)(sizeof swfall_v / sizeof swfall_v[0])) { swfall_untracked++; return; }
	if (i == n_swfall) {
		const UsseFragLayout *fl = usse_fragment_layout(usse_get(d->fprog));
		SwfallVariant *v = &swfall_v[n_swfall++];
		memset(v, 0, sizeof *v);
		v->why = why; v->fprog = d->fprog; v->vprog = d->vprog;
		v->addr = e ? e->addr : 0; v->format = format; v->kind = kind; v->w = width; v->h = height;
		v->bp = (uint8_t)d->blend.present; v->cf = d->blend.color_func; v->af = d->blend.alpha_func;
		v->cs = d->blend.color_src; v->cd = d->blend.color_dst; v->as = d->blend.alpha_src; v->ad = d->blend.alpha_dst; v->mask = d->blend.mask;
		v->dfunc = (uint8_t)d->depth_func; v->dwrite = (uint8_t)d->depth_write;
		v->fcolor = (uint8_t)(fl && fl->frag_color_used); v->rawcolor = (uint8_t)usse_frag_raw_color(fl);
		fprintf(stderr, "    gpu swfall: first \"%s\": vprog %#x fprog %#x target %#x fmt %#x kind %d %dx%d; blend %d color func %u (src %u dst %u) alpha func %u (src %u dst %u) mask %#x; depth func %u write %d; fragcolor %d rawcolor %d\n",
		        why, d->vprog, d->fprog, v->addr, v->format, v->kind, v->w, v->h,
		        v->bp, v->cf, v->cs, v->cd, v->af, v->as, v->ad, v->mask, v->dfunc, v->dwrite, v->fcolor, v->rawcolor);
	}
	SwfallVariant *v = &swfall_v[i];
	/* Draws are attributed to the next present, which advances gpu_frame_no before the CSV row. */
	if (!v->n) v->first_frame = gpu_frame_no + 1;
	v->last_frame = gpu_frame_no + 1;
	v->n++;
	v->us += us;
}
/* the GPU targets holding bytes a draw reads from guest memory -- its uniform buffers and vertex streams (and,
 * with `textures`, its textures of both stages) starting inside one -- go down to it first, oldest first so the
 * newest land last (target_view's order). A software-path draw reads everything from guest memory: it sampled
 * Killzone's bloom atlas and quarter-res targets as whatever bytes were last downloaded there, and its
 * fragment programs that read the HDR scene through uniform buffers (LDST, draw 141 of frame 2400) read an
 * old frame. A GPU draw's SA words come from guest memory too (usse_setup_registers). The current scene's
 * target is the caller's (soft_fallback syncs it; a GPU draw reading its own target is undefined anyway). */
static void sync_draw_reads(const GfxDraw *d, int textures, const UsseProgram *fp) {   /* fp: a GPU draw's fragment program -- its uniform buffers it reaches only through LDST pointers are read from the GPU target itself (emit_ldst_target), no download */
	uint32_t a[80]; int n = 0;
	for (int i = 0; i < 14; i++) { if (d->vubuf[i]) a[n++] = d->vubuf[i]; if (d->fubuf[i] && (!fp || usse_buffer_words(fp, i))) a[n++] = d->fubuf[i]; }
	if (d->vuniforms) a[n++] = d->vuniforms;
	if (d->funiforms) a[n++] = d->funiforms;
	for (int i = 0; i < d->nstream && i < 16; i++) if (d->stream[i]) a[n++] = d->stream[i];
	if (textures) for (int u = 0; u < 16; u++) { if (d->tex[u].data) a[n++] = d->tex[u].data; if (d->vtex[u].data) a[n++] = d->vtex[u].data; }
	TargetEntry *list[MAXTARGET]; int nl = 0;
	for (int ti = 0; ti < ntargets; ti++) {
		TargetEntry *te = &targets[ti]; if (!te->color || !te->gpu_dirty || te == scene_entry) continue;
		GfxTarget tg = target_entry_as_gfx(te);
		uint32_t lo = te->addr, hi = lo + (uint32_t)gfx_target_bpp(&tg) * te->width * te->height;
		for (int k = 0; k < n; k++) if (a[k] >= lo && a[k] < hi) { list[nl++] = te; break; }
	}
	for (int x = 1; x < nl; x++) for (int y = x; y > 0 && list[y - 1]->gen > list[y]->gen; y--) { TargetEntry *t = list[y]; list[y] = list[y - 1]; list[y - 1] = t; }
	for (int k = 0; k < nl; k++) { sync_why = textures ? "(software draw input)" : "(draw uniforms/streams)"; target_sync_for_cpu(list[k]); }
}
/* the software path's stencil compare (gfx_soft.c's depth_pass on stencil values): ref OP stencil */
static int stencil_passes(uint32_t f, uint8_t ref, uint8_t st) {
	switch (f & 7) { case 0: return 0; case 1: return ref < st; case 2: return ref == st; case 3: return ref <= st; case 4: return ref > st; case 5: return ref != st; case 6: return ref >= st; default: return 1; }
}
static void soft_fallback(const GfxDraw *d, const char *why) {
	int skip = scene_entry == &scratch_entry;
	if (skip) why = "depth-only scene: draw skipped";   /* the software path's depth buffer isn't the GPU's: drawn there, it would be lost */
	/* a draw whose stencil test fails at every pixel on the software path does nothing there: each fallback is a software
	 * scene of its own whose stencil starts at the background value (no force-load) and is never stored (no force-store) --
	 * the marks the scene's earlier draws made are in the GPU's depth/stencil texture, which the CPU can't read. Skipped
	 * whole: no target download or upload. Killzone's edge mask (0x11337280) tests the marks 0x11337a20 made where the
	 * quarter-res effects buffer has edges and stores upsampling classes into the composite's stencil plane: ~8 ms a frame
	 * of round trips that never wrote a byte. (On the hardware it runs at the marked pixels; that needs it on the GPU.) */
	else if (scene_target.depth && (!scene_target.ds_data || (scene_target.ds_format & 0x00022000u))
	    && !(scene_target.ds_data && (scene_target.ds_force_load || scene_target.ds_force_store))
	    && !stencil_passes(d->stencil_func, d->stencil_ref & d->stencil_cmask, (scene_target.ds_data ? scene_target.ds_background_stencil : 0) & d->stencil_cmask))
		why = "stencil test can't pass on the software path: draw skipped", skip = 1;
	__atomic_add_fetch(&n_fallback, 1, __ATOMIC_RELAXED); disp_note(DISP_SOFT);
	if (trace_sync()) fprintf(stderr, "gpu trace: software fallback (%s) after %u gpu draws, fprog %#x\n", why, n_gpu_draws, d->fprog);
	{ int i; for (i = 0; i < n_fallback_why; i++) if (fallback_why[i].why == why) break;
	  if (i == n_fallback_why && n_fallback_why < 8) { fallback_why[n_fallback_why].why = why; fallback_why[n_fallback_why++].n = 0; }   /* (a reason's count carried over from an earlier frame before this reset) */
	  if (i < 8) fallback_why[i].n++; }
	if (skip) return;
	const uint64_t sw0 = swfall_on() ? plat_now_us() : 0;   /* RECOMP_GPU_SWFALL: the whole round trip's CPU cost */
	sync_why = "(software draw color)";
	target_sync_for_cpu(scene_entry);
	sync_draw_reads(d, 1, 0);
	gfx_soft_begin_scene(&scene_target);
	gfx_soft_draw(d);
	gfx_soft_end_scene();
	if (lazy_upload()) scene_entry->cpu_dirty = 1;   /* INSTR-31 phase 2: the upload waits for a GPU consumer (see lazy_upload) */
	else target_upload_from_guest(scene_entry);   /* keep the GPU texture consistent for any later GPU draw this scene, or present */
	scene_first_draw = 0;
	if (sw0) swfall_note(d, scene_entry, why, sw0);
}
/* ---- a draw's vertex data path. Default: the GPU-side fetch -- the raw vertex streams of the draw's index range [lo, hi]
 * are copied as they are into the vertex ring (one memcpy per stream), its 16-bit indices verbatim into the index ring, and
 * the vertex shader, specialised on the draw's attribute layout (usse_spirv.c's emit_vertex_fetch, usse_spirv.h's
 * UsseVfLayout), decodes each attribute itself. Before, the render thread converted every vertex of every draw into a PA
 * record through gfx_vertex_pack (9-10 ms of a 14 ms gfx_gpu_draw on Unit 13's shooting stretch: 190-200K records a frame)
 * and re-emitted the triangles as rebased 32-bit indices. The plan is the packer's own (gfx_vertex_packer_init's
 * GfxPackAttr list, slot by slot), so the shader builds the same words; a layout the packer calls `slow`, a draw whose copies
 * would exceed VF_MAX_BYTES or run past guest memory, or a sparse index range (the records are the cheaper upload) keeps
 * the packer and the PA-record shader variant. RECOMP_GPU_CPU_VFETCH=1: every draw on the packer, as before. Decided before
 * the vertex shader is looked up: the plan's hash is part of its key (ShaderEntry.layout_hash). */
static int cpu_vfetch(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_GPU_CPU_VFETCH") != 0; return v; }
#define VF_MAX_BYTES (8u << 20)
typedef struct {
	int gpu;                        /* 1: the streams go up raw, the shader fetches (vf/hash name its variant) */
	UsseVfLayout vf; uint32_t hash;
	uint32_t lo, hi, ntri, nidx;    /* the draw's index range and its triangles (3 indices each) */
	int nst; struct { int s; uint32_t src, bytes; } st[16];   /* the stream copies: guest address, byte count */
	uint32_t words;                 /* ring words every copy takes together (each 4-byte aligned, one slack word after it) */
} VfPlan;
static uint32_t hash32(const void *p, size_t n) { const uint8_t *b = p; uint32_t h = 2166136261u; for (size_t i = 0; i < n; i++) { h ^= b[i]; h *= 16777619u; } return h; }
static uint32_t attr_bytes(uint8_t fmt) { switch (fmt) { case 9: case 10: return 4; case 6: case 3: case 7: case 2: case 8: return 2; default: return 1; } }   /* gfx_soft.c's attr_byte_size */
/* vf_plan zeroes the complete plan and fills only a[0..n). Fold the
 * unused, zero-filled bytes in one step without changing persisted keys. */
static uint32_t vf_layout_key(const UsseVfLayout *vf) {
	if ((unsigned)vf->n > sizeof vf->a / sizeof vf->a[0]) return hash32(vf, sizeof *vf);
	const uint8_t *bytes = (const uint8_t *)vf;
	const size_t used = (size_t)vf->n * sizeof vf->a[0];
	uint32_t h = hash32(bytes, used), power = 16777619u;
	for (size_t left = sizeof vf->a - used; left; left >>= 1) {
		if (left & 1) h *= power;
		power *= power;
	}
	for (size_t i = sizeof vf->a; i < sizeof *vf; ++i)
		h = (h ^ bytes[i]) * 16777619u;
	return h;
}
static int fast_vertex_prep(void) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *v = getenv("RECOMP_CODBOD_VERTEX_PREP");
		enabled = !compact_game_streams() ? 0 :
		          (!v || !strcmp(v, "2")) ? 2 : !strcmp(v, "1");
	}
	return enabled;
}
/* Per-thread entries own their complete input bytes. A slot conflict or
 * any change to a binding, stride, count or padding is always a miss.
 * No guest pointer or GPU object is retained across draws. */
typedef struct { UsseVfLayout layout; uint32_t key; int valid; } VfKeySlot;
static uint32_t vf_cached_key(const UsseVfLayout *vf) {
	static __thread VfKeySlot slots[8];
	VfKeySlot *slot = &slots[((unsigned)vf->n ^ (unsigned)vf->npa) & 7u];
	if (!slot->valid || memcmp(&slot->layout, vf, sizeof *vf)) {
		slot->key = vf_layout_key(vf);
		memcpy(&slot->layout, vf, sizeof *vf);
		slot->valid = 1;
	}
	return slot->key;
}
/* Keep the reduction in the input element width. memcpy accepts unaligned
 * indices. Do not read past n, including at the end of guest memory. */
static void vf_range16(const uint8_t *ib, uint32_t n, uint32_t *lo, uint32_t *hi) {
	uint16_t smallest = UINT16_MAX, largest = 0;
	for (uint32_t i = 0; i < n; ++i) {
		uint16_t ix;
		memcpy(&ix, ib + 2 * i, sizeof ix);
		if (ix < smallest) smallest = ix;
		if (ix > largest) largest = ix;
	}
	*lo = n ? smallest : UINT32_MAX;
	*hi = largest;
}


static void vf_plan(const GfxDraw *d, const UsseVertexLayout *vl, int npa, VfPlan *p, GfxVertexPacker *pk) {
	pk->d = NULL;
	memset(p, 0, sizeof *p);
	uint32_t n = d->count; p->ntri = gfx_prim_tris(d->prim, n); p->nidx = 3 * p->ntri;
	if (g_points_draw) { p->ntri = 2 * n; p->nidx = 6 * n; }   /* (a point is two triangles: the CPU packer, each point's record six times) */
	if (g_lines_draw) { p->ntri = 2 * (n / 2); p->nidx = 6 * (n / 2); }   /* (a line too: each endpoint's record three times) */
	uint32_t lo = ~0u, hi = 0; const uint8_t *ib = G(d->indices);   /* the index range, both paths need it */
	if (d->index_format) for (uint32_t i = 0; i < n; i++) { uint32_t ix; memcpy(&ix, ib + 4 * i, 4); if (ix < lo) lo = ix; if (ix > hi) hi = ix; }
	else if (n >= 8) vf_range16(ib, n, &lo, &hi);
	else for (uint32_t i = 0; i < n; i++) { uint16_t ix; memcpy(&ix, ib + 2 * i, 2); if (ix < lo) lo = ix; if (ix > hi) hi = ix; }
	p->lo = lo; p->hi = hi;
	if (cpu_vfetch() || !p->ntri || g_points_draw || g_lines_draw) return;
	gfx_vertex_packer_init(pk, d, vl, npa);
	if (pk->slow) return;
	/* The packer just matched each attribute to its program slot. Its
	 * source index stays valid for this immutable draw, including holes. */
	UsseVfLayout *vf = &p->vf;
	for (int j = 0; j < pk->n; ++j) {
		const GfxPackAttr *q = &pk->a[j];
		const GfxAttr *a = &d->attr[q->source];
		if (a->stream >= 16 || q->base != d->stream[a->stream] + a->offset || q->stride != d->stride[a->stream]) return;
		vf->a[j] = (UsseVfAttr){ a->stream, a->offset, d->stride[a->stream], q->reg, q->fmt, q->comps, q->kind, q->dcomps, q->rawlen };
	}
	vf->n = pk->n; vf->npa = npa; vf->index_reg = pk->index_reg; vf->instance_reg = pk->instance_reg;
	for (int k = 0; k < vf->n; k++) {   /* each stream's record extent: the furthest byte an attribute reads */
		int st = vf->a[k].stream, m;
		for (m = 0; m < p->nst && p->st[m].s != st; m++);
		if (m == p->nst) { p->st[p->nst].s = st; p->st[p->nst].bytes = 0; p->nst++; }
		uint32_t ext = vf->a[k].offset + (vf->a[k].kind == 1 ? vf->a[k].rawlen : vf->a[k].comps * attr_bytes(vf->a[k].fmt));
		if (ext > p->st[m].bytes) p->st[m].bytes = ext;
	}
	uint64_t total = 0;
	for (int m = 0; m < p->nst; m++) {   /* the copy: records lo..hi of the stream, [lo*stride, hi*stride + extent) */
		int st = p->st[m].s; uint32_t stride = d->stride[st];
		uint64_t src = (uint64_t)d->stream[st] + (uint64_t)lo * stride, bytes = (uint64_t)(hi - lo) * stride + p->st[m].bytes;
		if (src + bytes > (1ull << 32)) return;   /* past the end of guest memory */
		p->st[m].src = (uint32_t)src; p->st[m].bytes = (uint32_t)bytes;
		total += bytes; p->words += (uint32_t)((bytes + 3) / 4) + 1;
	}
	if (total > VF_MAX_BYTES || hi - lo + 1 > 4u * p->nidx + 4096 || p->words > VRING_WORDS || p->nidx > IRING_WORDS) return;
	const int mode = fast_vertex_prep();
	p->hash = (mode == 2 ? vf_cached_key(vf) : mode ? vf_layout_key(vf) : hash32(vf, sizeof *vf)) | 1;   /* (the struct was zeroed: its padding hashes alike) */
	p->gpu = 1;
}
/* Bounded skinning palettes. Only the verified primary instruction
 * streams below use this fast path. All seven loads use a packed U8 lane
 * widened to 16 bits, multiplied by 64 and added to a base SA. The LDST
 * immediate includes a four-byte post increment. At index 255 the last
 * load needs word 4096, so a 16 KiB window is one word too small.
 * The previous pose uses the same program and a different SA snapshot.
 * Keep both SA strides guarded even if a prior palette is unavailable. */
#define CODBOD_PALETTE_BYTES (255u * 64u + 4u + 64u)
/* The SA16 / SA40 forms convert four U8 indices via float32.
 * Only accept the two verified GPU layouts. A different packing,
 * an attribute writing the same PA or a CPU fetch uses the full window. */
static int palette_layout(int sa, const UsseVfLayout *vf) {
	static const UsseVfAttr v16[] = {
		{0,0,24,0,9,3,2,4,0}, {0,20,24,4,0,4,2,4,0}, {0,12,24,8,8,4,2,4,0},
	};
	static const UsseVfAttr v40[] = {
		{0,0,68,0,9,4,2,4,0}, {0,16,68,4,9,4,2,4,0}, {0,32,68,8,9,4,2,4,0},
		{0,64,68,12,0,4,2,4,0}, {0,48,68,16,9,4,2,4,0},
	};
	if (!vf || (sa != 16 && sa != 40) || vf->index_reg != -1 || vf->instance_reg != -1 ||
	    vf->n != (sa == 16 ? 3 : 5) || vf->npa != (sa == 16 ? 12 : 20)) return 0;
	const UsseVfAttr *ref = sa == 16 ? v16 : v40;
	for (int i = 0; i < vf->n; ++i) {
		const UsseVfAttr *a = &vf->a[i], *b = &ref[i];
		if (a->stream != b->stream || a->offset != b->offset || a->stride != b->stride ||
		    a->reg != b->reg || a->fmt != b->fmt || a->comps != b->comps ||
		    a->kind != b->kind || a->dcomps != b->dcomps || a->rawlen != b->rawlen) return 0;
	}
	return 1;
}
static int palette_profile(int sa, uint32_t shader, int count, uint64_t raw) {
	if (sa == 16)
		return (count == 74 && shader == 0x68a5e3c8u && raw == 0xfe0991b462d0821aull) ||
		       (count == 71 && shader == 0xef915635u && raw == 0xe2f4750474568aceull);
	if (sa == 40)
		return count == 116 && shader == 0x18376763u && raw == 0x87578487bd396f16ull;
	if (sa == 24 && count == 105 && raw == 0xaf23bd7f60d1efaeull) {
		switch (shader) {
		case 0x004a8d4eu: case 0x06f86965u: case 0x115b48a7u:
		case 0x11c718b4u: case 0x2e61312cu: case 0x632a5c21u:
		case 0x9af79f39u: case 0xc37e2ad9u: case 0xfba83431u: return 1;
		default: return 0;
		}
	}
	return sa == 44 && count == 129 && raw == 0x4c27f3117e20291cull &&
	       (shader == 0x930676e9u || shader == 0xbd03e566u);
}
static uint32_t palette_bytes(const UsseProgram *vp, int sa, uint32_t stride,
                              const uint32_t *prior, const UsseVfLayout *vf) {
	const int slot = sa == 16 ? 18 : sa == 40 ? 41 : sa + 3;
	if (sa != 24 && sa != 44 && !palette_layout(sa, vf)) return USSE_LDST_WINDOW;
	if (stride != 64 || (prior && prior[slot] != 64))
		return USSE_LDST_WINDOW;
	int count;
	const uint64_t raw = usse_primary_signature(vp, &count);
	if (!palette_profile(sa, usse_program_hash(vp), count, raw)) return USSE_LDST_WINDOW;
	return CODBOD_PALETTE_BYTES;
}
static int palette_ranges(void) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *v = getenv("RECOMP_CODBOD_SKIN_RANGE");
		enabled = !compact_game_streams() ? 0 :
		          (!v || !strcmp(v, "2")) ? 2 : !strcmp(v, "1");
		fprintf(stderr, "    gpu: bounded palettes %d\n", enabled);
	}
	return enabled;
}

/* The host mirror can satisfy a shorter request, never a longer one.
 * Compare the complete requested prefix on the current lap. A failed
 * mirror allocation still copies the payload into the upload buffer. */
#define NLDSTWIN 32
typedef struct { uint32_t addr, off, bytes; uint64_t lap; uint8_t *host; } LdstWin;
static LdstWin ldst_win[NLDSTWIN]; static int ldst_win_next;
static uint32_t ldst_window_reuse(uint32_t addr, uint32_t bytes) {
	for (int i = 0; i < NLDSTWIN; i++) {
		LdstWin *c = &ldst_win[i];
		if (c->host && c->addr == addr && c->lap == wring_lap && c->bytes >= bytes && !memcmp(c->host, G(addr), bytes)) { n_ldst_reused++; return c->off; }
	}
	return ~0u;
}
static void ldst_window_placed(uint32_t addr, uint32_t off, uint32_t *dst, uint32_t bytes) {
	LdstWin *c = 0;
	for (int i = 0; i < NLDSTWIN && !c; i++) if (ldst_win[i].host && ldst_win[i].addr == addr) c = &ldst_win[i];   /* (the same address's older bytes: replaced) */
	if (!c) { c = &ldst_win[ldst_win_next]; ldst_win_next = (ldst_win_next + 1) % NLDSTWIN; }
	if (!c->host && !(c->host = malloc(USSE_LDST_WINDOW))) {
		/* The host mirror is optional, the transfer itself is not. */
		memcpy(dst, G(addr), bytes);
		n_ldst_new++;
		return;
	}
	memcpy(c->host, G(addr), bytes); memcpy(dst, c->host, bytes);
	c->addr = addr; c->bytes = bytes; c->off = off; c->lap = wring_lap; n_ldst_new++;
}
/* ---- the visibility test on the GPU (GfxDraw.vis_addr). SDL_GPU has no occlusion queries, so a draw with the test on is
 * preceded by a query draw: the same geometry, the draw's own depth and stencil tests with every write off, and a fragment
 * shader that runs after them ([[early_fragment_tests]]) and adds one to its counter in qbuf. A batch's counters are
 * zeroed in its copy pass, copied back by a command buffer submitted after it, and written to guest memory
 * (gfx_vis_write) when that one's fence has passed -- a frame or so after the scene, where the hardware writes them as
 * the scene finishes; Killzone's flares read them in their vertex programs, a frame late. Counted at the render scale,
 * so divided back to the guest's pixels. The fragment shader writes a buffer SDL binds for reading: Metal takes that as
 * it is, Vulkan with fragmentStoresAndAtomics (gfx_gpu_create_device asks for it); without, the counters stay as the
 * game left them. */
#define QSLOTS 256
typedef struct { SDL_GPUFence *f; SDL_GPUTransferBuffer *xb; int n; uint32_t addr[QSLOTS]; uint8_t miss[QSLOTS]; uint32_t div, units; int set;   /* set: a SET test among them (vis_sync) */
	uint64_t seq; int ndef; uint32_t daddr[4], dval[4]; } VisPending;   /* ndef: the scene's fragment-phase writes, held back until the counts land (gfx_gpu_vis_defer) */
#define NVISP 8
static VisPending visp[NVISP]; static int visp_r, visp_n;
static uint64_t vis_seq, vis_kick_seq;   /* the newest batch of counts, and the one the next kick's notification follows (0: none since the last kick) */
static int vis_ndeferred;                 /* batches holding back a notification (atomic: gfx_gpu_vis_deferred reads it without the lock) */
static uint32_t n_def, n_def_wait, n_def_poll;   /* (RECOMP_GPU_STATS) notifications held back, and how many the game's wait / the poller completed */
static int vis_pending(void) { return visp_n; }
static int vis_pending_set(void) { for (int i = 0; i < visp_n; i++) if (visp[(visp_r + i) % NVISP].set) return 1; return 0; }
static SDL_GPUShader *query_fragment_shader(void) {
	static SDL_GPUShader *sh; static int tried;
	if (tried) return sh;
	tried = 1;
	const int msl = (SDL_GetGPUShaderFormats(gpu()) & SDL_GPU_SHADERFORMAT_MSL) != 0;
	if (!msl && !vk_fragment_stores) { fprintf(stderr, "    gpu: visibility tests need Metal or Vulkan's fragmentStoresAndAtomics: their counters are left as the game set them\n"); return 0; }
	static const char *query_msl = "#include <metal_stdlib>\nusing namespace metal;\nstruct QU { uint slot; };\n"
		"[[early_fragment_tests]] fragment void main0(constant QU &q [[buffer(0)]], device atomic_uint *counts [[buffer(1)]]) { atomic_fetch_add_explicit(&counts[q.slot], 1u, memory_order_relaxed); }\n";
	SDL_GPUShaderCreateInfo ci = {0};
	if (msl) { ci.code = (const Uint8 *)query_msl; ci.code_size = strlen(query_msl) + 1; ci.format = SDL_GPU_SHADERFORMAT_MSL; ci.entrypoint = "main0"; }
	else { ci.code = (const Uint8 *)vk_vis_query_frag; ci.code_size = sizeof vk_vis_query_frag; ci.format = SDL_GPU_SHADERFORMAT_SPIRV; ci.entrypoint = "main"; }   /* (runtime/gfx/shaders/vis_query.frag) */
	ci.stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
	ci.num_uniform_buffers = 1; ci.num_storage_buffers = 1;   /* (Metal: the uniform at buffer 0, storage buffers after it; Vulkan: set 2 binding 0, set 3 binding 0) */
	sh = SDL_CreateGPUShader(gpu(), &ci);
	if (!sh) { fprintf(stderr, "    gpu: visibility query shader: %s (counters left as the game set them)\n", SDL_GetError()); return 0; }
	SDL_GPUBufferCreateInfo bci = { .usage = SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ, .size = 4 * QSLOTS };
	SDL_GPUTransferBufferCreateInfo zci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = 4 * QSLOTS };
	qbuf = SDL_CreateGPUBuffer(gpu(), &bci); qzero = SDL_CreateGPUTransferBuffer(gpu(), &zci);
	if (qzero) { void *z = SDL_MapGPUTransferBuffer(gpu(), qzero, false); if (z) { memset(z, 0, 4 * QSLOTS); SDL_UnmapGPUTransferBuffer(gpu(), qzero); } }
	if (!qbuf || !qzero) { SDL_ReleaseGPUShader(gpu(), sh); sh = 0; }
	return sh;
}
typedef struct { const void *vse; int cull_sdl, has_depth, ckind, depth_ok, stencil_ok; uint32_t depth_func; uint8_t stencil_func, stencil_cmask; PipeEntry e; } QueryPipe;
#define MAXQPIPE 1024
static QueryPipe qpipes[MAXQPIPE]; static int nqpipes;
static PipeEntry *query_pipeline(const GfxDraw *d, const ShaderEntry *vs, int has_depth, int ckind, int depth_ok, int stencil_ok, int cull_sdl) {
	SDL_GPUShader *fs = query_fragment_shader(); if (!fs) return 0;
	uint8_t sf = stencil_ok && has_depth ? d->stencil_func : 7;
	for (int i = 0; i < nqpipes; i++) { QueryPipe *q = &qpipes[i];
		if (q->vse == vs && q->cull_sdl == cull_sdl && q->has_depth == has_depth && q->ckind == ckind && q->depth_ok == depth_ok && q->stencil_ok == stencil_ok && q->depth_func == d->depth_func && q->stencil_func == sf && q->stencil_cmask == d->stencil_cmask)
			return !pipeline_pending(&q->e) && q->e.pipe ? &q->e : 0; }   /* (still being built: no query this time, the counter keeps its last value) */
	if (nqpipes >= MAXQPIPE) { static int said; if (!said++) fprintf(stderr, "    gpu: the visibility-query pipeline table is full (%d): new queries keep their counters' last values\n", MAXQPIPE); return 0; }
	QueryPipe *q = &qpipes[nqpipes++]; memset(q, 0, sizeof *q);
	q->vse = vs; q->cull_sdl = cull_sdl; q->has_depth = has_depth; q->ckind = ckind; q->depth_ok = depth_ok; q->stencil_ok = stencil_ok; q->depth_func = d->depth_func; q->stencil_func = sf; q->stencil_cmask = d->stencil_cmask;
	SDL_GPUColorTargetDescription ctd = { .format = kind_format(ckind) }; ctd.blend_state.enable_color_write_mask = true; ctd.blend_state.color_write_mask = 0;
	SDL_GPUGraphicsPipelineCreateInfo ci = {0};
	ci.fragment_shader = fs; ci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
	ci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL; ci.rasterizer_state.cull_mode = (SDL_GPUCullMode)cull_sdl; ci.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE; ci.rasterizer_state.enable_depth_clip = false;
	ci.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
	ci.depth_stencil_state.enable_depth_test = has_depth && depth_ok; ci.depth_stencil_state.enable_depth_write = false; ci.depth_stencil_state.compare_op = conv_cmp(d->depth_func);
	ci.depth_stencil_state.enable_stencil_test = sf != 7;   /* the test only: KEEP everywhere, nothing written */
	SDL_GPUStencilOpState sos = { SDL_GPU_STENCILOP_KEEP, SDL_GPU_STENCILOP_KEEP, SDL_GPU_STENCILOP_KEEP, conv_cmp(sf) };
	ci.depth_stencil_state.front_stencil_state = ci.depth_stencil_state.back_stencil_state = sos; ci.depth_stencil_state.compare_mask = d->stencil_cmask; ci.depth_stencil_state.write_mask = 0;
	ci.target_info.color_target_descriptions = &ctd; ci.target_info.num_color_targets = 1; ci.target_info.has_depth_stencil_target = has_depth; ci.target_info.depth_stencil_format = depth_format();
	/* built like every other pipeline (gpu_async: on a worker): a first-ever one is tens of ms, and a level's flares need
	 * dozens at once -- built here, Killzone's first frames with flares took 2-3 s each */
	BuildJob bj = { .is_pipe = 1, .pj = { &q->e, ci, ctd, d->vprog, d->fprog, us_now(), 0, (ShaderEntry *)vs } };   /* vse: a vertex shader still compiling (gpu_async) is waited for -- the pipeline was built without one, failed, and its tests went uncounted for good (Killzone: ~67 occlusion tests a frame, 2026-10-21) */
	q->e.pending = 1;
	if (!gpu_async() || !build_enqueue(&bj)) pipeline_build(&bj.pj);
	return !pipeline_pending(&q->e) && q->e.pipe ? &q->e : 0;
}
static void vis_unknown(const GfxDraw *d);   /* (below) */
static uint32_t n_vis_queries;
static void vis_query_add(const GfxDraw *d, const ShaderEntry *vs, int has_depth, int ckind, int depth_ok, int stencil_ok, int cull_sdl) {   /* the draw just recorded (the batch's last) gets its query ahead of it */
	if (batch.nq >= QSLOTS) { vis_unknown(d); return; }
	PipeEntry *qp = query_pipeline(d, vs, has_depth, ckind, depth_ok, stencil_ok, cull_sdl); if (!qp) { vis_unknown(d); return; }   /* (its pipeline still being built, or none: no count this time) */
	batch_add(); BatchDraw *real = &batch.d[batch.n - 1], *q = &batch.d[batch.n - 2];   /* (batch_add may move the array) */
	*real = *q;   /* the draw moves up one; its copy in front becomes the query */
	int slot = batch.nq++; batch.qaddr[slot] = d->vis_addr; batch.qset[slot] = d->vis_set; batch.qmiss[slot] = 0; n_vis_queries++;
	q->pipe = qp; q->material_mask = 0; q->ntsb = 0; q->qslot = slot; memset(&q->fu, 0, sizeof q->fu); memcpy(&q->fu, &slot, 4);
}
/* the counters copied back since: written to guest memory once their fence has passed (all of them with `wait`) */
static void vis_complete(int wait) {
	while (visp_n) {
		VisPending *p = &visp[visp_r];
		if (!wait && !SDL_QueryGPUFence(gpu(), p->f)) break;
		{ uint64_t tw = sync_t0(); SDL_WaitForGPUFences(gpu(), true, &p->f, 1); sync_wait_end(SYNC_OTHER, tw); }   /* (the visibility poller's wait: an opt-in path) */
		const uint32_t *c = SDL_MapGPUTransferBuffer(gpu(), p->xb, false);
		if (c) {
			uint32_t addr[QSLOTS], sum[QSLOTS]; int n = 0;
			for (int k = 0; k < p->n; k++) { int j; for (j = 0; j < n && addr[j] != p->addr[k]; j++) {} if (j == n) { addr[n] = p->addr[k]; sum[n] = 0; n++; } sum[j] += p->miss[k] ? 1u : c[k]; }
			SDL_UnmapGPUTransferBuffer(gpu(), p->xb);
			for (int j = 0; j < n; j++) gfx_vis_write(addr[j], sum[j] ? (uint32_t)(((uint64_t)sum[j]*p->units + p->div - 1) / p->div) : 0);
		}
		if (p->ndef) {   /* the scene's notification after its counts, as the GPU writes them: the game reads the counts once it says done */
			__atomic_thread_fence(__ATOMIC_RELEASE);
			for (int k = 0; k < p->ndef; k++) __atomic_store_n((uint32_t *)G(p->daddr[k]), p->dval[k], __ATOMIC_RELEASE);
			p->ndef = 0; __atomic_sub_fetch(&vis_ndeferred, 1, __ATOMIC_ACQ_REL);
			extern void (*gfx_kick_done_hook)(void); if (gfx_kick_done_hook) gfx_kick_done_hook();
		}
		SDL_ReleaseGPUFence(gpu(), p->f); p->f = 0;
		visp_r = (visp_r + 1) % NVISP; visp_n--;
	}
}
/* after a batch with queries is submitted: its counters into a download (its own command buffer, which runs after it) */
static void vis_download(void) {
	if (!batch.nq) return;
	if (visp_n == NVISP) vis_complete(1);   /* (the GPU NVISP batches behind: wait for them) */
	VisPending *p = &visp[(visp_r + visp_n) % NVISP];
	if (!p->xb) { SDL_GPUTransferBufferCreateInfo xci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = 4 * QSLOTS }; p->xb = SDL_CreateGPUTransferBuffer(gpu(), &xci); }
	if (!p->xb) { batch.nq = 0; return; }
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
	SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
	SDL_GPUBufferRegion r = { .buffer = qbuf, .offset = 0, .size = 4u * (uint32_t)batch.nq }; SDL_GPUTransferBufferLocation l = { .transfer_buffer = p->xb, .offset = 0 };
	SDL_DownloadFromGPUBuffer(cp, &r, &l);
	SDL_EndGPUCopyPass(cp);
	p->f = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
	p->n = batch.nq; memcpy(p->addr, batch.qaddr, sizeof(uint32_t) * (size_t)batch.nq); p->units=1;
    if (cod_fract(scene_sx) || cod_fract(scene_sy)) {
        p->units=COD_X*COD_Y;
        p->div=cod_visible(scene_sx,COD_X)*cod_visible(scene_sy,COD_Y);
    } else p->div=(uint32_t)(scene_sx * scene_sy);
    if (!p->div) p->div = 1;
	p->set = 0; for (int k = 0; k < batch.nq; k++) p->set |= batch.qset[k];
	memcpy(p->miss, batch.qmiss, (size_t)batch.nq);
	p->ndef = 0; p->seq = ++vis_seq;
	if (p->f) { visp_n++; vis_kick_seq = p->seq; }
	batch.nq = 0;
}
/* The scene's notification after its counts, without the render thread waiting for them (RECOMP_VIS_SYNC default, "defer").
 * The game reads a scene's visibility counts once its fragment notification says the scene is done (Killzone's flares:
 * the count is their brightness). The kick (gpu.c) writes a scene's notifications at once, the host having drawn it; when
 * that scene's counts are still on the GPU, its fragment-phase writes are handed here instead and written by vis_complete
 * right after the counts land. Nothing reads a stale count, and nothing waits unless the game does: its wait for the
 * notification (sceGpuSignalWait, gpu.c) completes them then, and a poller (gfx_dispatch.c) completes finished ones so
 * a game polling the word alone sees it too. 1: taken (the kick writes the rest), 0: write them now. */
int gfx_gpu_vis_defer(const uint32_t *addr, const uint32_t *val, int n) {
	if (vis_sync() != 3 || !vis_kick_seq || n <= 0 || n > 4) { vis_kick_seq = 0; return 0; }
	for (int i = 0; i < visp_n; i++) {
		VisPending *p = &visp[(visp_r + i) % NVISP];
		if (p->seq != vis_kick_seq) continue;
		for (int k = 0; k < n; k++) { p->daddr[k] = addr[k]; p->dval[k] = val[k]; }
		p->ndef = n; __atomic_add_fetch(&vis_ndeferred, 1, __ATOMIC_ACQ_REL); vis_kick_seq = 0; n_def++;
		return 1;
	}
	vis_kick_seq = 0; return 0;   /* (its counts already landed) */
}
int gfx_gpu_vis_deferred(void) { return __atomic_load_n(&vis_ndeferred, __ATOMIC_ACQUIRE); }
void gfx_gpu_vis_flush(int wait) {
	if (!gpu() || !visp_n) return;
	const int before = vis_ndeferred; vis_complete(wait); const int done = before - vis_ndeferred;
	if (wait) n_def_wait += (uint32_t)done; else n_def_poll += (uint32_t)done;
}
static uint32_t n_vis_unknown;   /* (RECOMP_GPU_STATS) a frame's visibility queries drawn, and SET tests answered visible unseen */
static void vis_unknown(const GfxDraw *d) { if (d->vis_addr && d->vis_set) { gfx_vis_write(d->vis_addr, 1); n_vis_unknown++; } }   /* a SET test (occlusion culling) this frame can't count: visible -- a 0 deletes the object (the popping of 2026-10-16) */
static void async_skip(const GfxDraw *d, const char *why) {   /* gpu_async: the draw waits for its build by not happening */
	if (flip_trace.geometry) flip_trace.skipped++;
	n_async_skips++; vis_unknown(d); disp_note(DISP_SKIPPED);
	/* ...but it still writes its target, as far as which surface over that memory is newest goes: the target keeps its last
	 * frame's picture and views must go on taking it, not another target over the same memory that is now newer by write
	 * order. Uncharted's tonemap target is the memory of the next frame's other-format pass too; with its draw skipped the
	 * composite took that one, read as colour -- purple static for a few frames during movement (capture
	 * frame_3029, 2026-10-22: the live composite sampled the other pass's bytes; the replay, built in advance, was clean). */
	if (scene_entry && scene_entry != &scratch_entry) { scene_entry->gpu_dirty = 1; scene_entry->gen = ++write_clock; }
	if (trace_sync()) fprintf(stderr, "gpu trace: draw %#x/%#x skipped: %s\n", d->vprog, d->fprog, why);
}
/* gpu_async skips a draw whose shader or pipeline is still being built only on a target a scene drew into in the frame
 * before too: it is drawn again next frame, and the object shows up a frame or two late. A target drawn into now and then
 * -- a glyph atlas, a picture cached once -- keeps what is drawn into it, and a draw skipped there was lost for good:
 * Killzone rasterises each glyph into its font atlas the first time a string needs it, and its first menu text lost the
 * first seven ("T h i s g a m"), every boot, to the build of the glyph shader. Those draws wait for their build.
 * And only while the target still holds its own last frame: a scene that began by taking over another target's bytes at the
 * same memory (target_alias_sync: the same surface under another format of the same pixel size) would show those as its
 * own picture. Such a scene's draws wait too. */
static int skip_lossless(void) {
	static int keep_pending = -1;
	if (keep_pending < 0) {
		const char *setting = getenv("RECOMP_GPU_KEEP_PENDING_DRAWS");
		const char *title = getenv("RECOMP_TITLE");
		/* CoD samples recurring targets in the same frame's lighting and shadow passes. */
		keep_pending = setting ? !strcmp(setting, "1") : title && !strcmp(title, "PCSB00232");
	}
	/* A target reused every frame can still need a pending draw for its current image. */
	return !keep_pending && scene_entry && !scene_entry->alias_in && scene_entry->prev_drawn_frame &&
	       scene_entry->prev_drawn_frame + 1 >= scene_entry->drawn_frame;
}
static uint64_t build_wait_since;   /* (atomic) when the render thread began waiting for a build (SDL_GetTicksNS), 0 none: gfx_gpu_build_status */
static uint64_t build_wait_total;   /* (atomic) all the waits so far, ns: a burst of short ones (a level's first load) adds up too */
static void build_wait(const int *pending) {
	uint64_t t0 = us_now();
	if (__atomic_load_n(pending, __ATOMIC_ACQUIRE)) __atomic_store_n(&build_wait_since, SDL_GetTicksNS() | 1, __ATOMIC_RELAXED);
	while (__atomic_load_n(pending, __ATOMIC_ACQUIRE)) usleep(100);
	const uint64_t w0 = __atomic_exchange_n(&build_wait_since, 0, __ATOMIC_RELAXED);
	if (w0) __atomic_add_fetch(&build_wait_total, SDL_GetTicksNS() - w0, __ATOMIC_RELAXED);
	t_shader += us_now() - t0;
}
/* for the window's "Compiling shaders" notice: how long the game has waited on a build so far (ms, 0 not waiting), all the
 * waits ever (ms, the current one included), and the shaders and pipelines queued or building on the workers */
/* ---- the shader recipes' loading and builds (see shader recipes, with get_shader) */
static uint64_t rc_us(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint64_t)t.tv_sec * 1000000 + t.tv_nsec / 1000; }   /* (us_now is 0 unless the stats are on) */
static pthread_mutex_t reg_m = PTHREAD_MUTEX_INITIALIZER; static uint32_t reg_q[1 << 14]; static int reg_qn;
/* hooks.c gxm_register, on the game thread registering it: sceGxmShaderPatcherRegisterProgram's GXP */
void gfx_gpu_program_registered(uint32_t gxp) {
	pthread_mutex_lock(&reg_m);
	if (reg_qn < (int)(sizeof reg_q / sizeof *reg_q)) reg_q[reg_qn++] = gxp;
	else { static int said; if (!said++) fprintf(stderr, "    gpu: shader recipes: over %d programs registered between two frames: the rest have no prebuild\n", reg_qn); }
	pthread_mutex_unlock(&reg_m);
}
static int parse_sa(const char *s, Recipe *r) {
	r->nsa = 0; if (!strcmp(s, "-")) return 1;
	while (*s) {
		unsigned i, u; int k;
		if (sscanf(s, "%x:%x%n", &i, &u, &k) != 2 || i > 255 || u > 255 || r->nsa >= 32) return 0;
		r->sa_idx[r->nsa] = (uint8_t)i; r->sa_unit[r->nsa++] = (uint8_t)u; s += k;
		if (*s == ',') s++; else if (*s) return 0;
	}
	return 1;
}
static int parse_vf(const char *s, Recipe *r) {
	UsseVfLayout *vf = &r->vf; memset(vf, 0, sizeof *vf); r->has_vf = 0;
	if (!strcmp(s, "-")) return 1;
	int n, npa, ir, inr, k;
	if (sscanf(s, "%d,%d,%d,%d%n", &n, &npa, &ir, &inr, &k) != 4 || n < 0 || n > 32) return 0;
	s += k;
	for (int j = 0; j < n; j++) {
		unsigned a[9];
		if (sscanf(s, "/%u,%u,%u,%u,%u,%u,%u,%u,%u%n", &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6], &a[7], &a[8], &k) != 9) return 0;
		vf->a[j] = (UsseVfAttr){ (uint16_t)a[0], (uint16_t)a[1], (uint16_t)a[2], (uint16_t)a[3], (uint8_t)a[4], (uint8_t)a[5], (uint8_t)a[6], (uint8_t)a[7], (uint8_t)a[8] };   /* (as vf_plan fills it: the hash covers the struct) */
		s += k;
	}
	if (*s) return 0;
	vf->n = n; vf->npa = npa; vf->index_reg = ir; vf->instance_reg = inr; r->has_vf = 1;
	return 1;
}
static int parse_shader(char *line, Recipe *r) {   /* "S <id> <text>": 0 if malformed or its id isn't its text's */
	unsigned long long id; char c, sa[1024], vf[4096]; int kind, points, fzero; unsigned h, h2, cube, snap;
	if (strlen(line) < 20 || line[18] != ' ' || sscanf(line + 2, "%16llx", &id) != 1) return 0;
	const char *text = line + 19;
	if (hash_bytes(text, strlen(text)) != id) return 0;
	if (sscanf(text, "%c %x %x %d %x %x %d %d %1023s %4095s", &c, &h, &h2, &kind, &cube, &snap, &points, &fzero, sa, vf) != 10 || (c != 'v' && c != 'f')) return 0;
	memset(r, 0, sizeof *r);
	r->id = id; r->is_frag = c == 'f'; r->hash = h; r->hash2 = c == 'f' && canon_vary_on() ? 0 : h2; r->kind = kind;   /* (a recipe from before canonical varyings: its pairing no longer matters) */ r->cube_mask = cube; r->snap_mask = snap; r->points = points; r->fzero = fzero;
	return parse_sa(sa, r) && parse_vf(vf, r);
}
static RecipeProg *rc_prog(uint32_t hash, int add) {   /* the programs the recipes name */
	if (!rc.prog) return 0;
	for (uint32_t i = (hash * 0x9E3779B1u) & (rc.prog_cap - 1); ; i = (i + 1) & (rc.prog_cap - 1)) {
		RecipeProg *p = &rc.prog[i];
		if (p->occ && p->hash == hash) return p;
		if (!p->occ) { if (!add) return 0; p->occ = 1; p->hash = hash; return p; }
	}
}
static char *rc_read(const char *path, size_t *len) {
	FILE *f = fopen(path, "rb"); if (!f) return 0;
	fseek(f, 0, SEEK_END); const long n = ftell(f); fseek(f, 0, SEEK_SET);
	char *b = n >= 0 && n < (1L << 30) ? malloc((size_t)n + 1) : 0;
	if (b && fread(b, 1, (size_t)n, f) == (size_t)n) { b[n] = 0; *len = (size_t)n; } else { free(b); b = 0; }
	fclose(f); return b;
}
static const char *shader_cache_dir(void); static void warm_open(const char *dir);   /* (the warm-up, below) */
static void recipes_start_loader(void) {
	/* the loader: the recipes' programs out of the game's own files (gxp_index.c), for the warm-up (recipes_warm) */
	const char *off = getenv("RECOMP_SHADER_LOADER"), *cache = shader_cache_dir();
	extern const char *host_app0(void);   /* io.c */
	char app0[4096]; const char *p = host_app0();
	uint32_t *want = malloc((2 * (size_t)rc.nr + 1) * sizeof *want); int nwant = 0;
	if (want && (rc.nr || predict_on()) && cache && !(off && *off == '0') && realpath(p, app0) && !(mkdir(cache, 0755) && errno != EEXIST)) {
		for (int i = 0; i < rc.nr; i++) { want[nwant++] = rc.r[i].hash; if (rc.r[i].is_frag && rc.r[i].hash2) want[nwant++] = rc.r[i].hash2; }
		warm_open(cache);
		gxp_index_start(app0, cache, predict_on() ? 0 : want, nwant);   /* (predicting: every program in the files) */
		rc.warm_phase = 1;
	}
	free(want);
}
static void recipes_load(void) {   /* once, on the render thread: the shipped recipes and this machine's, and the file open for this session's */
	if (rc.state) return;
	rc.state = -1;
	const char *local = recipes_file(); if (!local) return;
	const char *shipped = getenv("RECOMP_SHADER_RECIPES_SHIPPED");
	const char *paths[2] = { shipped && *shipped ? shipped : 0, local };
	char *buf[2] = { 0, 0 }; size_t len[2] = { 0, 0 }; int local_ok = 0, nship = 0;
	const size_t hl = strlen(RECIPES_HEADER);
	for (int f = 0; f < 2; f++) {
		if (!paths[f] || !(buf[f] = rc_read(paths[f], &len[f]))) continue;
		if (len[f] > hl && !strncmp(buf[f], RECIPES_HEADER, hl) && buf[f][hl] == '\n') { if (f) local_ok = 1; continue; }
		if (f && len[f]) { char old[1200]; snprintf(old, sizeof old, "%s.old", local); rename(local, old); fprintf(stderr, "    gpu: shader recipes: %s is another version's (moved to %s): starting a new one\n", local, old); }
		else if (!f) fprintf(stderr, "    gpu: shader recipes: %s isn't this version's recipes: not used\n", paths[f]);
		free(buf[f]); buf[f] = 0; len[f] = 0;
	}
	char **lines = 0; int nl = 0, ns = 0, cap = 0, nship_lines = 0;   /* every line, NUL-terminated in place */
	for (int f = 0; f < 2; f++) {
		if (!buf[f]) continue;
		for (char *p = buf[f] + hl + 1, *end = buf[f] + len[f]; p < end; ) {
			char *nlp = memchr(p, '\n', (size_t)(end - p)); if (!nlp) break;   /* (a last line cut short: a session that ended mid-write) */
			*nlp = 0;
			if (nl == cap) { cap = cap ? 2 * cap : 4096; char **n2 = realloc(lines, cap * sizeof *n2); if (!n2) break; lines = n2; }
			lines[nl++] = p; ns += p[0] == 'S'; p = nlp + 1;
		}
		if (!f) nship_lines = nl;
	}
	uint32_t idcap = 64; while (idcap < 2u * (uint32_t)ns + 64) idcap *= 2;
	struct { uint64_t id; int ix; } *ids = calloc(idcap, sizeof *ids);
	rc.r = calloc((size_t)ns + 1, sizeof *rc.r);
	if (!ids || !rc.r) { free(ids); free(lines); free(buf[0]); free(buf[1]); return; }
	for (int i = 0; i < nl; i++) {   /* the shaders, then the pipelines between them */
		if (lines[i][0] != 'S' || lines[i][1] != ' ') continue;
		Recipe *r = &rc.r[rc.nr];
		if (!parse_shader(lines[i], r) || !rc_set_add(r->id)) continue;
		uint32_t k = (uint32_t)(r->id ^ r->id >> 32) & (idcap - 1); while (ids[k].id) k = (k + 1) & (idcap - 1);
		ids[k].id = r->id; ids[k].ix = rc.nr++; nship += i < nship_lines;
	}
	for (int i = 0; i < nl; i++) {
		if (lines[i][0] != 'P' || lines[i][1] != ' ') continue;
		unsigned long long a, b; int32_t v[NPV]; int k = 0, n;
		if (sscanf(lines[i], "P %16llx %16llx%n", &a, &b, &n) != 2) continue;
		const char *s = lines[i] + n;
		for (; k < NPV; k++) { int m; if (sscanf(s, " %d%n", &v[k], &m) != 1) break; s += m; }
		if (k < NPV || *s || !rc_set_add(hash_bytes(lines[i], strlen(lines[i])) ^ 0x5049ull << 48)) continue;
		int ia = -1, ib = -1;
		for (uint32_t j = (uint32_t)(a ^ a >> 32) & (idcap - 1); ids[j].id; j = (j + 1) & (idcap - 1)) if (ids[j].id == a) { ia = ids[j].ix; break; }
		for (uint32_t j = (uint32_t)(b ^ b >> 32) & (idcap - 1); ids[j].id; j = (j + 1) & (idcap - 1)) if (ids[j].id == b) { ib = ids[j].ix; break; }
		if (ia < 0 || ib < 0 || rc.r[ia].is_frag || !rc.r[ib].is_frag) continue;
		if (!(rc.np & 1023)) { PipeRecipe *p2 = realloc(rc.p, (rc.np + 1024) * sizeof *p2); PipeLink *l2 = realloc(rc.l, (2 * rc.np + 2048) * sizeof *l2); if (p2) rc.p = p2; if (l2) rc.l = l2; if (!p2 || !l2) break; }
		PipeRecipe *q = &rc.p[rc.np]; *q = (PipeRecipe){ .vs = ia, .fs = ib }; memcpy(q->v, v, sizeof v);   /* (all of it: rc.p grows by realloc, and a warm-up flag left from the heap -- wdone -- skipped up to 2 of 3 pipelines, a number that changed run to run) */
		rc.l[rc.nl] = (PipeLink){ rc.np, rc.r[ia].pipes }; rc.r[ia].pipes = ++rc.nl;
		rc.l[rc.nl] = (PipeLink){ rc.np, rc.r[ib].pipes }; rc.r[ib].pipes = ++rc.nl;
		rc.np++;
	}
	free(ids); free(lines); free(buf[0]); free(buf[1]);
	/* the programs they name: each one's recipes, found when the game registers it */
	for (rc.prog_cap = 64; rc.prog_cap < 4u * (uint32_t)rc.nr + 64; rc.prog_cap *= 2) {}
	rc.prog = calloc(rc.prog_cap, sizeof *rc.prog); rc.use = calloc(2 * (size_t)rc.nr + 1, sizeof *rc.use);
	if (!rc.prog || !rc.use) { free(rc.prog); rc.prog = 0; rc.nr = rc.np = 0; }
	for (int i = 0; i < rc.nr; i++) { rc_prog(rc.r[i].hash, 1)->nuse++; if (rc.r[i].is_frag && rc.r[i].hash2) rc_prog(rc.r[i].hash2, 1)->nuse++; }
	int at = 0;
	for (uint32_t i = 0; rc.prog && i < rc.prog_cap; i++) if (rc.prog[i].occ) { rc.prog[i].use = at; at += rc.prog[i].nuse; }
	for (int i = 0; i < rc.nr; i++) {
		RecipeProg *p = rc_prog(rc.r[i].hash, 0); rc.use[p->use + p->fill++] = i;
		if (rc.r[i].is_frag && rc.r[i].hash2) { p = rc_prog(rc.r[i].hash2, 0); rc.use[p->use + p->fill++] = i; }
	}
	/* this session's records go on the end of the local file (a new one if it was missing or another version's) */
	rc.fd = open(local, O_WRONLY | O_CREAT | O_APPEND | (local_ok ? 0 : O_TRUNC), 0644);
	if (rc.fd < 0) fprintf(stderr, "    gpu: shader recipes: cannot open %s (%s): not recording\n", local, strerror(errno));
	else if (!local_ok) { char h[64]; const int n = snprintf(h, sizeof h, "%s\n", RECIPES_HEADER); if (write(rc.fd, h, (size_t)n) != n) { close(rc.fd); rc.fd = -1; } else rc_bytes = (uint64_t)n; }
	else { struct stat st; char last = '\n'; if (!fstat(rc.fd, &st) && st.st_size > 0) { rc_bytes = (uint64_t)st.st_size; int r2 = open(local, O_RDONLY); if (r2 >= 0) { if (pread(r2, &last, 1, st.st_size - 1) != 1) last = '\n'; close(r2); } }
		if (last != '\n' && write(rc.fd, "\n", 1) != 1) { close(rc.fd); rc.fd = -1; } }   /* (after a line cut short) */
	rc.state = 1;
	fprintf(stderr, "    gpu: shader recipes: %d shaders and %d pipelines (%d shaders from %s)%s\n", rc.nr, rc.np, nship, paths[0] ? paths[0] : "no shipped set", rc.fd < 0 ? ", not recording" : "");
	if (restoring_modules) { rc.warm_phase=5; return; }
	recipes_start_loader();
}
static void rc_registered(uint32_t addr) {   /* a program the game registered: the recipes that name it, to try */
	if (!addr || memcmp(G(addr), "GXP", 4)) return;
	uint32_t size; const uint32_t h = usse_content_hash(addr, &size); RecipeProg *p = rc_prog(h, 0);
	if (!p) {   /* (no recipe: its predicted shader, after the recipes' work) */
		static int on = -1; if (on < 0) { const char *e = getenv("RECOMP_SHADER_PREDICT_REGISTERED"); on = !(e && *e == '0'); }   /* (=0: left to the predicted pass) */
		if (!on || !predict_on()) return;
		if (rc.npreg == rc.preg_cap) { int c = rc.preg_cap ? rc.preg_cap * 2 : 4096; uint32_t (*q)[2] = realloc(rc.preg, c * sizeof *q); if (!q) return; rc.preg = q; rc.preg_cap = c; }
		rc.preg[rc.npreg][0] = addr; rc.preg[rc.npreg][1] = h; rc.npreg++;
		return;
	}
	p->addr = addr; rc.regs++;
	if (rc.nwork + p->nuse > rc.work_cap) { int c = rc.work_cap ? rc.work_cap : 4096; while (c < rc.nwork + p->nuse) c *= 2; int *w = realloc(rc.work, c * sizeof *w); if (!w) return; rc.work = w; rc.work_cap = c; }
	for (int k = 0; k < p->nuse; k++) rc.work[rc.nwork++] = rc.use[p->use + k];
}
static void draw_of_state(const int32_t v[NPV], GfxDraw *d) {   /* the GfxDraw fields of pipe_state's record */
	memset(d, 0, sizeof *d);
	d->cull = v[0]; d->depth_write = v[7]; d->depth_func = (uint32_t)v[8];
	d->stencil_func = (uint8_t)v[9]; d->stencil_fail = (uint8_t)v[10]; d->depth_fail = (uint8_t)v[11]; d->depth_pass = (uint8_t)v[12]; d->stencil_cmask = (uint8_t)v[13]; d->stencil_wmask = (uint8_t)v[14]; d->fp_disabled = (uint8_t)v[15];
	d->blend.present = v[16]; d->blend.mask = (uint8_t)v[17]; d->blend.color_func = (uint8_t)v[18]; d->blend.alpha_func = (uint8_t)v[19];
	d->blend.color_src = (uint8_t)v[20]; d->blend.color_dst = (uint8_t)v[21]; d->blend.alpha_src = (uint8_t)v[22]; d->blend.alpha_dst = (uint8_t)v[23];
	d->depth_bias_factor = (int8_t)v[24]; d->depth_bias_units = (int8_t)v[25];
}
static void recipe_try_pipe(int i) {
	PipeRecipe *q = &rc.p[i]; const Recipe *a = &rc.r[q->vs], *b = &rc.r[q->fs];
	if (q->done || a->state != 1 || b->state != 1) return;
	q->done = 1;
	if (npipelines >= MAXPIPE * 3 / 4) { rc.skipped++; return; }
	const int32_t *v = q->v; GfxDraw d; draw_of_state(v, &d);
	const uint32_t made = n_pipes_made;
	get_pipeline(&d, a->e, b->e, v[2], v[3], v[4], v[5], v[1], v[6] && null_fs_on() && null_fragment_shader() != 0, 1);
	if (n_pipes_made != made) rc.built_pp++; else rc.have++;
}
static void recipe_try(int i) {   /* built once its programs are registered (a fragment shader's vertex program too) */
	Recipe *r = &rc.r[i];
	if (r->state) return;
	const RecipeProg *b = rc_prog(r->hash, 0), *pr = r->is_frag && r->hash2 ? rc_prog(r->hash2, 0) : 0;
	if (!b || !b->addr || (r->is_frag && r->hash2 && (!pr || !pr->addr))) return;
	if ((r->snap_mask && !any_scaled()) || nshaders >= MAXSHADER * 3 / 4) { r->state = 2; rc.skipped++; return; }   /* (snap variants: a draw at 1x never wants them) */
	uint32_t size;
	if (usse_content_hash(b->addr, &size) != r->hash || (pr && usse_content_hash(pr->addr, &size) != r->hash2)) { rc.stale++; return; }   /* (unregistered since, its memory reused: it may be registered again) */
	const UsseProgram *prog = usse_get(b->addr), *vprog = pr ? usse_get(pr->addr) : 0;
	const UsseVertexLayout *vl = r->is_frag ? (vprog ? usse_vertex_layout(vprog) : 0) : usse_vertex_layout(prog); const UsseFragLayout *fl = r->is_frag ? usse_fragment_layout(prog) : 0;
	uint32_t sa[256]; memset(sa, 0, sizeof sa); for (int k = 0; k < r->nsa; k++) sa[r->sa_idx[k]] = r->sa_unit[k];
	usse_spirv_key(prog, fl, sa, &r->kind, &r->cube_mask, &r->snap_mask);   /* (get_shader's key) */
	const uint32_t layout_hash = r->has_vf ? hash32(&r->vf, sizeof r->vf) | 1 : 0;   /* (vf_plan's) */
	const int pcf_unit = r->is_frag && r->kind!=TK_RAW ? shadow_unit(b->addr, r->hash) : -1, pcf = pcf_unit >= 0 && shadow_filter_want() ? shadow_pcf_taps() : 0;
	ShaderEntry *e = shader_find(r->hash, r->hash2, r->kind, r->cube_mask, r->snap_mask, layout_hash, pcf, r->points, r->fzero);
	if (e) rc.have++;
	else if ((e = shader_new(b->addr, prog, r->hash, r->hash2, vl, fl, sa, r->kind, r->cube_mask, r->snap_mask, r->has_vf ? &r->vf : 0, layout_hash, pcf_unit, pcf, r->points, r->fzero, 1))) rc.built_sh++;
	if (!e || (!shader_pending(e) && !e->ok)) { r->state = 2; rc.skipped++; return; }
	if (!e->rid) e->rid = r->id;
	r->e = e; r->state = 1;
	for (int k = r->pipes; k; k = rc.l[k - 1].next) recipe_try_pipe(rc.l[k - 1].pipe);
}
/* ---- the warm-up: every recipe built once from the game's own files (gxp_index.c) and released, so that the OS's shader
 * cache holds it before the game first loads its programs -- a level's registration then builds at warm speed (Killzone's
 * level 1: ~950 builds in 0.4 s warm against ~7 s cold, on a load screen of 1-2 s). Nothing stays built: memory doesn't grow
 * with the number of levels the recipes cover. What it built is remembered (warm.txt in the shader cache: a key per shader
 * module and per pipeline), but every start builds them all again (warm_open: the OS's cache is shared and size-limited,
 * and lets builds go): a few seconds of the workers at OS-cache speed. RECOMP_SHADER_LOADER=0: off. */
#define WARM_HEADER "# ativ warm 1"
#define WARM_SCRATCH (1u << 20)
static const char *shader_cache_dir(void) { const char *e = getenv("RECOMP_SHADER_CACHE"); return e ? (*e && strcmp(e, "0") ? e : 0) : "shader_cache"; }
static void warm_fingerprint(char *out, size_t n) {
#ifdef _WIN32
	const char *rel = "windows";
#else
	struct utsname u; const char *rel = uname(&u) ? "?" : u.release;   /* (an OS update clears its shader cache) */
#endif
#ifdef RECOMP_SPIRV_CROSS
	snprintf(out, n, "%s %s %s", WARM_HEADER, MSL_CACHE_MAGIC, rel);
#else
	snprintf(out, n, "%s spirv %s", WARM_HEADER, rel);
#endif
}
static void warm_open(const char *dir) {   /* warm.txt: what earlier starts built (into rc_set), and the file open for this one's */
	char path[1100], fp[160], line[256]; snprintf(path, sizeof path, "%s/warm.txt", dir); warm_fingerprint(fp, sizeof fp);
	FILE *f = fopen(path, "r"); int same = 0, n = 0;
	if (f) {
		same = fgets(line, sizeof line, f) && !strncmp(line, fp, strlen(fp)) && line[strlen(fp)] == '\n';
		unsigned long long k; char t;
		/* counted, no longer trusted (2026-10-25): the OS's shader cache is shared by every program and size-limited (macOS:
		 * ~0.5 GB of rotating files), so builds a start made can be gone by the next -- a night of GPU test runs pushed out a
		 * Killzone level's, the warm-up skipped 8031 builds as warm, and ~270 shaders compiled cold mid-play (70-85 ms each).
		 * Every start builds every recipe again: at OS-cache speed when it still has them (well under a millisecond each), at
		 * boot rather than mid-play when it doesn't */
		while (same && fgets(line, sizeof line, f)) if (sscanf(line, "%c %16llx", &t, &k) == 2 && (t == 's' || t == 'p')) n++;
		fclose(f);
	}
	rc.warm_fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);   /* (this start's builds, written afresh) */
	if (rc.warm_fd >= 0) { char h[200]; const int k = snprintf(h, sizeof h, "%s\n", fp); if (write(rc.warm_fd, h, (size_t)k) != k) { close(rc.warm_fd); rc.warm_fd = -1; } }
	if (rc.warm_fd >= 0) __atomic_store_n(&warm_record, 1, __ATOMIC_RELAXED);
	if (n) fprintf(stderr, "    gpu: shader recipes: %d builds made last start (%s): all made again, the OS's cache may have let some go\n", n, path);
}
/* Keep the original drain boundary and 19-byte record format. Only
 * build this stack buffer during a drain that has completed work. */
static void warm_write_done(const struct WarmDone *d, int nd) {
	char block[4096];
	size_t used = 0;
	for (int i = 0; i < nd; i++) {
		if (!rc_set_add(d[i].key ^ (d[i].kind == 's' ? WTAG_S : WTAG_P))) continue;
		if (sizeof block - used < 20) {
			if (write(rc.warm_fd, block, used) != (int)used) goto failed;
			used = 0;
		}
		used += (size_t)snprintf(block + used, sizeof block - used, "%c %016llx\n",
		    d[i].kind, (unsigned long long)d[i].key);
	}
	if (!used || write(rc.warm_fd, block, used) == (int)used) return;
failed:
	close(rc.warm_fd);
	rc.warm_fd = -1;
	__atomic_store_n(&warm_record, 0, __ATOMIC_RELAXED);
}
static void warm_drain(void) {   /* the warm-up builds the workers finished: into warm.txt, and their objects released */
	pthread_mutex_lock(&warm_m);
	struct WarmDone *d = warm_dones; const int nd = nwarm_dones; struct WarmRel *r = warm_rels; const int nr = nwarm_rels;
	warm_dones = 0; nwarm_dones = warm_dones_cap = 0; warm_rels = 0; nwarm_rels = warm_rels_cap = 0;
	pthread_mutex_unlock(&warm_m);
	if (nd && rc.warm_fd >= 0) warm_write_done(d, nd);
	for (int i = 0; i < nr; i++) {
		if (r[i].pipe) SDL_ReleaseGPUGraphicsPipeline(gpu(), r[i].pipe);
		if (r[i].e) { if (r[i].e->shader) SDL_ReleaseGPUShader(gpu(), r[i].e->shader); free(r[i].e); }
	}
	free(d); free(r);
}
static int warm_scratch(void) {   /* guest memory the warm-up decodes programs in (usse_decode_uncached reads guest addresses) */
	if (!rc.scratch[1]) { extern uint32_t guest_alloc(uint32_t size, uint32_t align); rc.scratch[0] = guest_alloc(WARM_SCRATCH, 64); rc.scratch[1] = rc.scratch[0] ? guest_alloc(WARM_SCRATCH, 64) : 0; }
	return rc.scratch[1] != 0;
}
static int warm_translate(int i, ShaderEntry *e, ShaderJob *sj) {   /* recipe i translated from the game's files: 1, 0 failed, -1 its programs aren't there */
	const Recipe *r = &rc.r[i]; uint32_t sz, sz2 = 0;
	const uint8_t *b = gxp_index_program(r->hash, &sz), *b2 = r->is_frag && r->hash2 ? gxp_index_program(r->hash2, &sz2) : 0;
	if (!b || (r->is_frag && r->hash2 && !b2) || sz > WARM_SCRATCH || sz2 > WARM_SCRATCH || !warm_scratch()) return -1;
	memcpy(G(rc.scratch[0]), b, sz < 128 ? 128 : sz); if (b2) memcpy(G(rc.scratch[1]), b2, sz2 < 128 ? 128 : sz2);   /* (gxp_index keeps at least the 128 bytes the hash reads) */
	UsseProgram *prog = usse_decode_uncached(rc.scratch[0]), *vprog = b2 ? usse_decode_uncached(rc.scratch[1]) : 0;
	int ok = prog && usse_program_hash(prog) == r->hash && (!b2 || (vprog && usse_program_hash(vprog) == r->hash2));
	if (ok) {
		memset(e, 0, sizeof *e);
		e->motion = g_motion_draw; e->addr = rc.scratch[0]; e->hash = r->hash; e->hash2 = r->hash2; e->kind = r->kind; e->cube_mask = r->cube_mask; e->snap_mask = r->snap_mask;
		e->layout_hash = r->has_vf ? hash32(&r->vf, sizeof r->vf) | 1 : 0; e->points = r->points; e->fzero = r->fzero; e->prebuilt = 1;   /* (prebuilt: no hitch log) */
		uint32_t sa[256]; memset(sa, 0, sizeof sa); for (int k = 0; k < r->nsa; k++) sa[r->sa_idx[k]] = r->sa_unit[k];
		const UsseFragLayout *fl = r->is_frag ? usse_fragment_layout(prog) : 0;
		usse_spirv_key(prog, fl, sa, &e->kind, &e->cube_mask, &e->snap_mask);   /* (get_shader's key) */
		e->pcf_unit = e->kind >= 0 && e->kind != TK_RAW ? shadow_unit(rc.scratch[0], r->hash) : -1;
		e->pcf = e->pcf_unit >= 0 && shadow_filter_want() ? shadow_pcf_taps() : 0;
		ok = shader_translate(e, prog, r->is_frag ? (vprog ? usse_vertex_layout(vprog) : 0) : usse_vertex_layout(prog), fl, sa, r->has_vf ? &r->vf : 0, sj);
	}
	usse_program_free(prog); usse_program_free(vprog);
	return ok;
}

/* A recipe is portable, an SDL GPU handle is not. Keep only the translated
 * SPIR-V and scalar binding data. Recreate objects on the new device before
 * guest execution. A missing or stale bundle leaves the normal draw path intact. */
typedef struct {
    uint64_t id;
    uint32_t words, cube, snap;
    int32_t kind, unit, taps, fetch, pa, samplers, ldst, slots[16], sa[8], motion;
} PreparedModule;
typedef struct { uint64_t version, digest; uint32_t count, bytes; } PreparedHeader;
static struct { uint8_t *data; size_t len, cap; uint32_t count; int failed; } prepared;
/* Resolve the exact words from the validated primary pack. Optional shaders and
 * pipelines consume no startup retry slots and cannot prevent primary creation. */
static void material_finish(uint8_t *data, size_t length, int complete) {
	if (complete && data && material_work.n && material_capable()) {
		for (size_t off=0; length-off >= sizeof(PreparedModule); ) {
			PreparedModule m;
			memcpy(&m, data+off, sizeof m);
			off += sizeof m;
			if (m.words < 5 || m.words > (length-off)/4) break;
			uint32_t *words = (uint32_t *)(data+off);
			off += 4*(size_t)m.words;
			if (m.motion || !m.snap) continue;
			for (unsigned i=0; i<material_work.n; i++) {
				ShaderEntry *e = material_work.jobs[i].fse;
				if (e->rid != m.id || e->packed_bits || e->nsmp != m.samplers ||
				    e->snap_mask != m.snap || e->fetch != m.fetch || e->nldst != m.ldst ||
				    hash_bytes(words,4*(size_t)m.words) != e->spv_hash) continue;
				unsigned first = 0;
				while (first < i && material_work.jobs[first].fse != e) ++first;
				if (first != i) continue;
				SpirvModule mod = { .words=words, .nwords=m.words, .ok=1 };
				material_specialize(e,&mod,m.samplers+fetch_uses_sampler(m.fetch)+m.ldst,0);
			}
		}
		for (unsigned i=0; i<material_work.n; i++) {
			PipeJob *job = &material_work.jobs[i];
			job->ci.target_info.color_target_descriptions = &job->ctd;
			if (!job->p->packed_bits) material_pipelines(job);
		}
	}
	free(material_work.jobs);
	memset(&material_work,0,sizeof material_work);
}

#define PREPARED_LIMIT (96u << 20)
static uint64_t prepared_version(void) {
    const char *keys[] = {"RECOMP_TITLE","RECOMP_CODBOD_EDITION","RECOMP_CODBOD_BASE","RECOMP_GPU_F16","RECOMP_GPU_F16_LEAN","RECOMP_GPU_NO_JUMPS",
        "RECOMP_CODBOD_FORWARD_LDST","RECOMP_LIGHT_DEPTH_AWARE","RECOMP_MV_JITTER","RECOMP_CODBOD_LIGHT_PAIRS","RECOMP_CODBOD_READ_PACKED","RECOMP_CODBOD_RAW_HALF"};
    /* Deterministic schema/version key: clean rebuilds must share prepared-shader caches. */
    const char build[] = "reclassified-spirv-v2";
    uint64_t h = hash_bytes(build,sizeof build);
    for (size_t i=0; i<sizeof keys/sizeof keys[0]; i++) {
        const char *v=getenv(keys[i]);
        h=h*1099511628211ULL ^ (v ? hash_bytes(v,strlen(v)) : 0);
    }
    const int options[]={fetch_mode(),canon_vary_on(),vs_layout_uniform(),shadow_filter_want(),
        shadow_pcf_taps(),rscale,rscale_x,codbod_fsr_mode(),codbod_clip_jitter,mv_on()};
    return h ^ hash_bytes(options,sizeof options);
}
static int prepared_path(char *path, size_t n) {
    const char *dir=shader_cache_dir(), *title=getenv("RECOMP_CODBOD_EDITION");
    if (!title || !*title) title=getenv("RECOMP_TITLE");
    if (!dir || !title || !gpu() || getenv("RECOMP_PROBE") || getenv("RECOMP_GPU_DEBUG_FLAT") ||
        getenv("RECOMP_DISABLE_SPV_CACHE") || !(SDL_GetGPUShaderFormats(gpu()) & SDL_GPU_SHADERFORMAT_SPIRV)) return 0;
    if (strcmp(title,"PCSB00232") && strcmp(title,"PCSE00097") && strcmp(title,"PCSB00213") && strcmp(title,"PCSG00135")) return 0;
    int len=snprintf(path,n,"%s/prepared-%s.spvpack",dir,title);
    return len>0 && (size_t)len<n;
}
/* A separately replaceable, fixed-size derivative of the primary module.
 * No catalogue entries are added. A stale, missing or rejected derivative
 * cannot invalidate the normal pack and cannot trigger compilation in play. */
static int geometry_path(char *out, size_t n) {
	char base[1100];
	if (!prepared_path(base,sizeof base)) return 0;
	int len=snprintf(out,n,"%s.geometry",base);
	return len>0 && (size_t)len<n;
}
static SpirvModule geometry_load(void) {
	SpirvModule m={0};
	char path[1160];
	if (!geometry_path(path,sizeof path)) return m;
	FILE *f=fopen(path,"rb");
	if (!f) return m;
	PreparedHeader h;
	if (fread(&h,sizeof h,1,f)==1 && h.version==prepared_version() &&
	    h.count==1 && h.bytes==RAW_WORDS*sizeof(uint32_t) && h.digest==RAW_VARIANT) {
		m.words=malloc(h.bytes);
		if (m.words && fread(m.words,1,h.bytes,f)==h.bytes && fgetc(f)==EOF && !ferror(f)) {
			m.nwords=RAW_WORDS;
			m.ok=1;
		}
	}
	fclose(f);
	return m;
}
static int geometry_save(const SpirvModule *m) {
	char path[1160],tmp[1240];
	if (!geometry_valid(m) || !geometry_path(path,sizeof path)) return 0;
	int len=snprintf(tmp,sizeof tmp,"%s.%llu.tmp",path,(unsigned long long)SDL_GetTicksNS());
	if (len<=0 || (size_t)len>=sizeof tmp) return 0;
	FILE *f=fopen(tmp,"wbx");
	if (!f) return 0;
	PreparedHeader h={prepared_version(),RAW_VARIANT,1,RAW_WORDS*sizeof(uint32_t)};
	int ok=fwrite(&h,sizeof h,1,f)==1 && fwrite(m->words,1,h.bytes,f)==h.bytes;
	if (fclose(f) || !ok || !SDL_RenamePath(tmp,path)) { remove(tmp); return 0; }
	return 1;
}
static SpirvModule geometry_compile(void) {
	SpirvModule m={0};
	for (int i=0; i<rc.nr; ++i) {
		const Recipe *r=&rc.r[i];
		if (r->id!=RAW_RECIPE || !r->e || !geometry_matches(r->e) || !r->is_frag ||
		    r->hash!=RAW_PROGRAM || r->hash2 || r->has_vf || r->nsa<0 || (size_t)r->nsa>sizeof r->sa_idx/sizeof r->sa_idx[0]) continue;
		uint32_t sz=0;
		const uint8_t *b=gxp_index_program(r->hash,&sz);
		if (!b || sz<128 || sz>WARM_SCRATCH || !warm_scratch()) return m;
		memcpy(G(rc.scratch[0]),b,sz);
		UsseProgram *prog=usse_decode_uncached(rc.scratch[0]);
		if (prog && usse_program_hash(prog)==r->hash) {
			uint32_t sa[256]={0};
			for (int k=0;k<r->nsa;k++) sa[r->sa_idx[k]]=r->sa_unit[k];
			m=usse_spirv_raw_geometry(prog,usse_fragment_layout(prog),sa);
		}
		usse_program_free(prog);
		break;
	}
	return m;
}
static void geometry_finish(int complete, int cold) {
	if (complete && geometry_work.enabled && geometry_work.n) {
		SpirvModule m=cold ? geometry_compile() : geometry_load();
		unsigned ready=0;
		if (geometry_valid(&m)) {
			ShaderBuildTimes bt={0};
			SDL_GPUShader *shader=make_shader(&m,1,3,0,0,&bt);
			if (shader) {
				for (unsigned i=0; i<geometry_work.n; i++) {
					PipeJob *j=&geometry_work.jobs[i];
					j->ci.target_info.color_target_descriptions=&j->ctd;
					j->ci.fragment_shader=shader;
					SDL_GPUGraphicsPipeline *alt=SDL_CreateGPUGraphicsPipeline(gpu(),&j->ci);
					if (!alt) continue;
					SDL_GPUGraphicsPipeline *base=j->p->pipe;
					j->p->pipe=alt;
					j->p->geometry_trace=packed_read_trace();
					SDL_ReleaseGPUGraphicsPipeline(gpu(),base);
					++ready;
				}
				SDL_ReleaseGPUShader(gpu(),shader);
			}
		}
		int saved=cold && ready && geometry_save(&m);
		fprintf(stderr,"    gpu: geometry %s ready=%u/%u saved=%d\n",cold?"prepared":"restored",ready,geometry_work.n,saved);
		usse_spirv_free(&m);
	}
	memset(&geometry_work,0,sizeof geometry_work);
}
static void prepared_add(const Recipe *r, const ShaderJob *j) {
    const ShaderEntry *e=j->e;
    if (prepared.failed) return;
    if (j->m.nwords<5 || j->m.nwords>(1u<<20) || e->nsmp<0 || e->nsmp>16 || e->nldst<0 || e->nldst>8) {
        prepared.failed=1; return;
    }
    PreparedModule m={.id=r->id,.words=j->m.nwords,.cube=e->cube_mask,.snap=e->snap_mask,
        .kind=e->kind,.unit=e->pcf_unit,.taps=e->pcf,.fetch=e->fetch,.pa=e->pa_words,
        .samplers=e->nsmp,.ldst=e->nldst,.motion=e->motion};
    memcpy(m.slots,e->smp_units,e->nsmp*sizeof(int));
    memcpy(m.sa,e->ldst_sa,e->nldst*sizeof(int));
    size_t size=prepared.len+sizeof m+4*(size_t)m.words;
    if (size>PREPARED_LIMIT) { prepared.failed=1; return; }
    if (size>prepared.cap) {
        size_t cap=size*2>PREPARED_LIMIT ? PREPARED_LIMIT : size*2;
        void *next=realloc(prepared.data,cap);
        if (!next) { prepared.failed=1; return; }
        prepared.data=next; prepared.cap=cap;
    }
    memcpy(prepared.data+prepared.len,&m,sizeof m);
    memcpy(prepared.data+prepared.len+sizeof m,j->m.words,m.words*4);
    prepared.len=size; prepared.count++;
}
static int prepared_sequence_ok(const uint8_t *data, size_t len, uint32_t count);
static int prepared_save(void) {
    char path[1100], tmp[1200];
    if (!prepared_path(path,sizeof path)) return 1;
    if (!prepared.count || prepared.count>MAXSHADER || prepared.failed) return 0;
    if (compact_game_streams() && !prepared_sequence_ok(prepared.data, prepared.len, prepared.count)) {
        fprintf(stderr,"    gpu: incomplete shader catalog, skipping prepared pack write\n");
        return 0;
    }
    PreparedHeader h={prepared_version(),hash_bytes(prepared.data,prepared.len),prepared.count,(uint32_t)prepared.len};
    snprintf(tmp,sizeof tmp,"%s.%llu.tmp",path,(unsigned long long)SDL_GetTicksNS());
    FILE *f=fopen(tmp,"wbx");
    if (!f) return 0;
    int ok=fwrite(&h,sizeof h,1,f)==1 && fwrite(prepared.data,1,h.bytes,f)==h.bytes;
    if (fclose(f) || !ok || !SDL_RenamePath(tmp,path)) { remove(tmp); return 0; }
    fprintf(stderr,"    gpu: prepared SPIR-V saved modules=%u bytes=%u\n",h.count,h.bytes);
    return 1;
}

static int prepare_recipe_shader(Recipe *r) {
	ShaderEntry key;
	ShaderJob job;
	const int result = warm_translate((int)(r - rc.r), &key, &job);
	if (result != 1) return result;
	prepared_add(r,&job);
	ShaderEntry *e = shader_find(key.hash, key.hash2, key.kind, key.cube_mask, key.snap_mask,
	                            key.layout_hash, key.pcf, key.points, key.fzero);
	if (e) usse_spirv_free(&job.m);
	else {
		if (nshaders == MAXSHADER) { usse_spirv_free(&job.m); return 0; }
		shader_build(&job);
		if (!key.ok) return 0;
		const uint32_t bucket = shader_bucket(key.hash, key.hash2, key.layout_hash);
		e = &shaders[nshaders++];
		*e = key;
		e->rid = r->id;
		e->hnext = shader_head[bucket];
		shader_head[bucket] = nshaders;
	}
	r->e = e;
	r->state = 1;
	return 1;
}

/* A motion module belongs to the same source recipe. Keep the primary
 * vertex shader attached to it while the motion shader gets a separate key.
 * This only runs during cold preparation before guest execution. */
static int prepare_motion_shader(Recipe *r) {
	ShaderEntry *primary = r->e;
	const int state = r->state;
	const int saved = g_motion_draw;
	g_motion_draw = 1;
	const int built = prepare_recipe_shader(r);
	g_motion_draw = saved;
	const int ok = built > 0 && r->e && r->e != primary && r->e->motion && r->e->shader;
	r->e = primary;
	r->state = state;
	return ok;
}

static unsigned prepare_mv_seen, prepare_mv_ready;
static int prepare_motion_pipeline(PipeEntry *p, const ShaderEntry *v) {
	/* Permit the first real draw to retry a transient restore error. */
	if (!p->mv_vse) {
		const int saved = g_motion_draw;
		g_motion_draw = 1;
		p->mv_vse = shader_find(v->hash, v->hash2, v->kind, v->cube_mask,
		    v->snap_mask, v->layout_hash, v->pcf, v->points, v->fzero);
		g_motion_draw = saved;
	}
	const ShaderEntry *motion = p->mv_vse;
	if (motion && motion->motion && motion->shader && mv_pipeline(p)) return 1;
	/* An absent or failed auxiliary pipeline must be retryable. */
	p->mv_tried = 0;
	return 0;
}

static void prepare_motion_report(const char *phase) {
	if (prepare_mv_seen && (prepare_mv_ready != prepare_mv_seen ||
	                         getenv("RECOMP_CODBOD_PREP_TRACE"))) {
		fprintf(stderr, "    gpu: %s motion checks=%u/%u objects=%u\n",
		        phase, prepare_mv_ready, prepare_mv_seen, n_mv_pipes);
	}
	prepare_mv_seen = prepare_mv_ready = 0;
}

static int prepare_recipe_pipeline(const PipeRecipe *q, int scale) {
	const Recipe *vs = &rc.r[q->vs], *fs = &rc.r[q->fs];
	const int32_t *v = q->v;
	GfxDraw d;
	draw_of_state(v, &d);
	/* A recorded slope-biased pipeline can be used on both native and scaled targets. */
	scene_sx = scene_sy = scale;
	const int before = npipelines;
	PipeEntry *p = get_pipeline(&d, vs->e, fs->e, v[2], v[3], v[4], v[5], v[1],
	                            v[6] && null_fs_on() && null_fragment_shader() != 0, 1);
	if (p && p->pipe) {
		if (mv_on() && !vs->points) {
			if (compact_game_streams()) {
				prepare_mv_seen++;
				if (!prepare_motion_pipeline(p, vs->e)) return 0;
				prepare_mv_ready++;
			} else if (!p->mv_vse) {
				(void)prepare_motion_pipeline(p, vs->e);
			}
		}
        return 1;
    }
	if (p && npipelines > before) {
		pipe_head[p->hkey % PIPE_HASH] = p->hnext;
		npipelines--;
	}
	return 0;
}

/* The game's shadow atlas, mask, world grid and output can use different
 * scales. A change of aspect can alter the X axis during play. Only the
 * 13 slope-biased recipes in the current catalog depend on this key.
 * target_scale and want_rscale_x both bound integer axes to 8. Fractional
 * axes are tagged values, not the end of a range to enumerate. */
static int prepare_recipe_variants(const PipeRecipe *q) {
	int ok = prepare_recipe_pipeline(q, 1);
	if (!q->v[24]) return ok;
	const int game = codbod_stream_family();
	const int limit = game ? 8 : SDL_max(rscale, rscale_x);
	for (int scale = 2; scale <= limit; ++scale)
		ok &= prepare_recipe_pipeline(q, scale);
	if (game && codbod_world_grid()) {
		const int mode = codbod_fsr_mode();
		if (mode) {
			const int grid = codbod_world_grid();
			const int sy = cod_fsr_axis(grid, mode);
			for (int x = grid; x <= limit; ++x) {
				const int key = slope_scale(cod_fsr_axis(x, mode), sy);
				/* Integers and fallback scales are covered above. A tagged
				 * key includes x, so no two iterations submit the same key. */
				if (cod_fract(key)) ok &= prepare_recipe_pipeline(q, key);
			}
		}
	}
	return ok;
}

static int prepared_metadata_ok(const Recipe *r, const PreparedModule *m) {
    if (m->id!=r->id || m->motion<0 || m->motion>1 || (m->motion && r->is_frag) ||
        m->samplers<0 || m->samplers>16 || m->ldst<0 || m->ldst>8 ||
        m->pa<0 || m->pa>4096 || m->fetch<0 || m->fetch>5 ||
        (m->taps && (m->unit<0 || !r->is_frag || m->taps!=shadow_pcf_taps())) || m->unit < -1 || m->unit>15 || (m->kind<0)==r->is_frag) return 0;
    for (int i=0;i<m->samplers;i++) if ((unsigned)m->slots[i]>=16) return 0;
    for (int i=0;i<m->ldst;i++) if ((unsigned)m->sa[i]>=256) return 0;
    return 1;
}

/* A pack emitted in the preflight loop has one primary per recipe in
 * catalog order, followed immediately by its optional motion variant.
 * Verify the entire sequence before publishing any entry to shader_find.
 * The header count alone does not prove that the tail was restored. */
static int prepared_sequence_ok(const uint8_t *data, size_t len, uint32_t count) {
    if (!data || !count || count > MAXSHADER || !rc.r || rc.nr <= 0) return 0;
    const int motion = mv_on();
    size_t off = 0;
    uint32_t seen = 0;
    for (int i = 0; i < rc.nr; ++i) {
        const Recipe *r = &rc.r[i];
        const int variants = 1 + (motion && !r->is_frag && !r->points);
        for (int v = 0; v < variants; ++v) {
            PreparedModule m;
            if (seen >= count || len - off < sizeof m) return 0;
            memcpy(&m, data + off, sizeof m);
            off += sizeof m;
            if (m.words < 5 || m.words > (1u << 20) || m.words > (len - off) / 4 ||
                m.motion != v || !prepared_metadata_ok(r, &m)) return 0;
            uint32_t magic;
            memcpy(&magic, data + off, sizeof magic);
            if (magic != 0x07230203) return 0;
            off += (size_t)m.words * 4;
            ++seen;
        }
    }
    return seen == count && off == len;
}

static int prepared_restore_module(Recipe *r, const PreparedModule *m, uint32_t *words) {
    const uint32_t layout=r->has_vf ? hash32(&r->vf,sizeof r->vf)|1 : 0;
    if (!prepared_metadata_ok(r, m)) return 0;
    g_motion_draw=m->motion;
    ShaderEntry *e=shader_find(r->hash,r->hash2,m->kind,m->cube,m->snap,layout,m->taps,r->points,r->fzero);
    g_motion_draw=0;
    if (!e) {
        if (nshaders==MAXSHADER) return 0;
        SpirvModule mod={.words=words,.nwords=m->words,.ok=1,.motion=m->motion};
        ShaderBuildTimes bt={0};
        SDL_GPUShader *sh=make_shader(&mod,r->is_frag,m->samplers+fetch_uses_sampler(m->fetch)+(r->is_frag?m->ldst:0),
            r->is_frag?0:(m->ldst||vs_layout_uniform()?2:1),0,&bt);
        if (!sh) return 0;
        uint32_t bucket=shader_bucket(r->hash,r->hash2,layout);
        e=&shaders[nshaders++];
        *e=(ShaderEntry){.hash=r->hash,.hash2=r->hash2,.kind=m->kind,.cube_mask=m->cube,.snap_mask=m->snap,
            .pa_words=m->pa,.shader=sh,.ok=1,.nsmp=m->samplers,.fetch=m->fetch,.nldst=m->ldst,
            .layout_hash=layout,.pcf_unit=m->unit,.pcf=m->taps,.points=r->points,.fzero=r->fzero,.motion=m->motion,
            .hnext=shader_head[bucket],.prebuilt=1,.spv_hash=hash_bytes(words,4*(size_t)m->words),.rid=r->id};
        memcpy(e->smp_units,m->slots,sizeof e->smp_units);
        memcpy(e->ldst_sa,m->sa,sizeof e->ldst_sa);

        shader_head[bucket]=nshaders;
    }
    if (!m->motion) { r->e=e; r->state=1; }
    return 1;
}

/* Only the game startup path retries object creation. Never spin on a
 * persistent driver error or move this work into the frame loop. */
static int prepared_restore_variants(const PipeRecipe *q, unsigned *budget) {
    const unsigned seen=prepare_mv_seen, ready=prepare_mv_ready;
    int ok=prepare_recipe_variants(q);
    if (ok || !*budget) return ok;
    --*budget;
    prepare_mv_seen=seen;
    prepare_mv_ready=ready;
    mv_frag_retry_after=0;
    return prepare_recipe_variants(q);
}

void gfx_gpu_restore_prepared(void) {
    char path[1100];
    if (nshaders || rc.state || !prepared_path(path,sizeof path)) return;
    FILE *f=fopen(path,"rb");
    if (!f) return;
    uint64_t start=plat_now_us();
    render_scale_init();
    PreparedHeader h;
    uint8_t *data=NULL;
    if (fread(&h,sizeof h,1,f)!=1 || h.version!=prepared_version() || !h.count || h.count>MAXSHADER ||
        !h.bytes || h.bytes>PREPARED_LIMIT || !(data=malloc(h.bytes)) ||
        fread(data,1,h.bytes,f)!=h.bytes || fgetc(f)!=EOF || hash_bytes(data,h.bytes)!=h.digest) {
        fprintf(stderr,"    gpu: prepared SPIR-V stale or invalid, falling back\n");
        fclose(f); free(data); return;
    }
    fclose(f);
    shader_preparing=1;
    if (codbod_stream_family()) mv_frag_retry_after = 0;
    restoring_modules=1;
    recipes_load();
    restoring_modules=0;
    const int ordered=compact_game_streams();
    if (ordered && !prepared_sequence_ok(data,h.bytes,h.count)) {
        free(data);
        shader_preparing=0;
        fprintf(stderr,"    gpu: prepared SPIR-V catalog mismatch, falling back\n");
        rc.warm_phase=0;
        if (rc.state>0) recipes_start_loader();
        return;
    }
    material_work.enabled = material_candidate();
	geometry_work.enabled = geometry_enabled();
    unsigned budget=ordered ? 8u : 0u;
    int recipe=-1;
    size_t off=0;
    int loaded=0, pipes=0;
    for (uint32_t i=0;i<h.count;i++) {
        PreparedModule m;
        if (h.bytes-off<sizeof m) break;
        memcpy(&m,data+off,sizeof m); off+=sizeof m;
        if (m.words<5 || m.words>(h.bytes-off)/4 || m.words>(1u<<20)) break;
        uint32_t *words=(uint32_t *)(data+off);
        off+=4*m.words;
        if (words[0]!=0x07230203) break;
        if (ordered) {
            if (!m.motion) ++recipe;
            int ok=prepared_restore_module(&rc.r[recipe],&m,words);
            if (!ok && budget) {
                --budget;
                ok=prepared_restore_module(&rc.r[recipe],&m,words);
            }
            loaded+=ok;
        } else for (int k=0;k<rc.nr;k++) if (rc.r[k].id==m.id) {
            loaded+=prepared_restore_module(&rc.r[k],&m,words);
            break;
        }
    }

    int sx=scene_sx, sy=scene_sy;
    for (int i=0;i<rc.np;i++) {
        PipeRecipe *q=&rc.p[i];
        if (!rc.r[q->vs].e || !rc.r[q->fs].e) continue;
        int ok=prepared_restore_variants(q,&budget);
        q->done=ok; pipes+=ok;
    }
    scene_sx=sx; scene_sy=sy;

    n_pipe_builds=n_shader_cached=0;
    t_pipe_build=t_shader_xlate=t_shader_msl=t_shader_compile=0;
    const int complete=loaded==(int)h.count && off==h.bytes && pipes==rc.np &&
                       prepare_mv_ready==prepare_mv_seen;
	if (complete) exact_view_init();
    material_finish(data,h.bytes,complete);
	geometry_finish(complete,0);
    free(data);
    if (ordered && budget!=8u)
        fprintf(stderr,"    gpu: startup retries=%u complete=%d\n",8u-budget,complete);
    prepare_motion_report("restored");
    shader_preparing=0;
    if (codbod_stream_family()) mv_frag_retry_after = 0;
    if (ordered && !complete) {
        fprintf(stderr,"    gpu: incomplete SPIR-V restore, retaining valid entries and resuming loader\n");
        rc.warm_phase=0;
        if (rc.state>0) recipes_start_loader();
    }
    fprintf(stderr,"    gpu: restored SPIR-V modules=%d/%u pipelines=%d/%d elapsed_ms=%.2f\n",
        loaded,h.count,pipes,rc.np,(plat_now_us()-start)/1000.);
}

/* Called on the window thread while there is no guest or other renderer user. */
int gfx_gpu_prepare_shaders(int (*progress)(const char *, int, int), int *partial) {
	*partial = 0;
	if (!gpu()) return 0;
	const uint64_t start = plat_now_us();
	fprintf(stderr, "    gpu: preflight begin (before guest startup)\n");

	shader_preparing = 1;
	if (codbod_stream_family()) mv_frag_retry_after = 0;
	render_scale_init();
	material_work.enabled = material_candidate();
	geometry_work.enabled = geometry_enabled();
	recipes_load();
	int result = 0;
	if (!rc.nr || rc.warm_phase != 1) goto done;
	while (!gxp_index_ready()) {
		if (!progress("Indexing shader programs", 0, 0)) { result = -1; goto done; }
		SDL_Delay(32);
	}
	int ready = 0, absent = 0, failed = 0, skipped = 0, pipelines_ready = 0, pipelines_failed = 0, blocked = 0;
	for (int i = 0; i < rc.nr; i++) {
		if (!progress("Building shaders", i, rc.nr)) { result = -1; goto done; }
		Recipe *r = &rc.r[i];
		/* Keep scaled variants in the pack even when preparing at native resolution. */
		const int built = prepare_recipe_shader(r);
		if (built > 0) {
            ready++;
            if (!r->is_frag && !r->points && mv_on()) {
                if (compact_game_streams()) {
                    if (!prepare_motion_shader(r)) failed++;
                } else {
                    ShaderEntry key;
                    ShaderJob job;
                    g_motion_draw=1;
                    if (warm_translate(i,&key,&job)==1) {
                        prepared_add(r,&job);
                        usse_spirv_free(&job.m);
                    } else failed++;
                    g_motion_draw=0;
                }
            }
        }
		else if (built < 0) absent++;
		else failed++;
	}
	const int saved_x = scene_sx, saved_y = scene_sy;
	for (int i = 0; i < rc.np; i++) {
		if (!progress("Building graphics pipelines", i, rc.np)) { result = -1; break; }
		PipeRecipe *q = &rc.p[i];
		const Recipe *a = &rc.r[q->vs], *b = &rc.r[q->fs];

		if (a->state != 1 || b->state != 1) { blocked++; continue; }
		int built = prepare_recipe_variants(q);
		q->done = built;
		if (built) pipelines_ready++;
		else pipelines_failed++;
	}
	scene_sx = saved_x;
	scene_sy = saved_y;
	if (result < 0) goto done;
	prepare_motion_report("preflight");
	*partial = absent || failed || blocked || pipelines_failed;
	fprintf(stderr, "    gpu: preflight ready: shaders=%d/%d missing=%d failed=%d scale_skipped=%d pipelines=%d/%d blocked=%d failed=%d objects=%d/%d elapsed_ms=%.0f\n",
	        ready, rc.nr, absent, failed, skipped, pipelines_ready, rc.np, blocked, pipelines_failed,
	        nshaders, npipelines, (plat_now_us() - start) / 1e3);
	if (ready && (!rc.np || pipelines_ready) && (*partial || prepared_save())) {
		rc.warm_phase = 5;
		result = 1;
	}
done:
	if (result > 0 && !*partial) exact_view_init();
	material_finish(prepared.data,prepared.len,result > 0 && !*partial && !prepared.failed);
	geometry_finish(result > 0 && !*partial && !prepared.failed,1);
	prepare_mv_seen = prepare_mv_ready = 0;
	free(prepared.data); memset(&prepared,0,sizeof prepared);
	n_pipe_builds = n_shader_cached = 0;
	t_pipe_build = t_shader_xlate = t_shader_msl = t_shader_compile = 0;
	shader_preparing = 0;
	if (codbod_stream_family()) mv_frag_retry_after = 0;
	return result;
}

static uint64_t warm_shader_key(const ShaderJob *sj) { return sj->e->wkey; }   /* (shader_translate's) */
static uint64_t warm_pipe_key(const PipeRecipe *q) { return pipe_warm_key(rc.r[q->vs].wkey, rc.r[q->fs].wkey, q->v); }
static void warm_hold_done(Recipe *r) { if (r->wheld) { r->wheld = 0; warm_unref(r->we); } }   /* the warm-up has made every pipeline it will with r's shader */
static void warm_pipe(PipeRecipe *q) {   /* a pipeline of two warm-up shaders, built and released */
	Recipe *a = &rc.r[q->vs], *b = &rc.r[q->fs];
	q->wdone = 1;
	GfxDraw d; draw_of_state(q->v, &d);
	int null_fs = q->v[6] && null_fs_on() && null_fragment_shader() != 0;
	SDL_GPUGraphicsPipelineCreateInfo ci; SDL_GPUColorTargetDescription ctd;
	PipeEntry *p = calloc(1, sizeof *p);
	if (p) {   /* (its references to the shaders first: the warm-up's own may be the last ones, let go of below) */
		pipe_create_info(&d, b->we, q->v[2], q->v[3], q->v[4], q->v[5], q->v[1], &null_fs, &ci, &ctd);
		p->pending = 1; p->prebuilt = 1;
		__atomic_add_fetch(&a->we->wrefs, 1, __ATOMIC_ACQ_REL); if (!null_fs) __atomic_add_fetch(&b->we->wrefs, 1, __ATOMIC_ACQ_REL);
		BuildJob bj = { .is_pipe = 1, .low = 2, .pj = { p, ci, ctd, a->hash, b->hash, us_now(), 0, a->we, null_fs ? 0 : b->we, null_fs, 1, q->wkey } };
		if (!build_enqueue(&bj)) pipeline_build(&bj.pj);
		rc.w_pp++;
	}
	if (--a->wleft == 0) warm_hold_done(a);
	if (b != a && --b->wleft == 0) warm_hold_done(b);
}
static void recipes_warm_slice(uint64_t t0, uint64_t budget);
static void recipes_warm(uint64_t t0, uint64_t budget) {   /* (recipes_step, when no registration is being handled) a slice of the warm-up */
	if (rc.warm_phase == 1) { if (!gxp_index_ready()) return; rc.warm_phase = 2; rc.warm_at = 0; rc.warm_t0 = rc_us(); }
	recipes_warm_slice(t0, budget);
	rc.t_warm += rc_us() - t0;
}
static int pst_group(const int32_t *v, const int32_t *w) {   /* the same (blend, depth/stencil) state: what NVIDIA's fragment stage depends on (pipe_state: 2 has_depth, 4-5, 7-14 depth/stencil, 16-23 blend) */
	if (v[2] != w[2] || v[4] != w[4] || v[5] != w[5]) return 0;
	for (int k = 7; k <= 14; k++) if (v[k] != w[k]) return 0;
	for (int k = 16; k <= 23; k++) if (v[k] != w[k]) return 0;
	return 1;
}
static void pred_states(void) {   /* predicted pipelines' states: RECOMP_PIPE_PREDICT_STATES=<file> (a pipe_state record a line, or whole P lines), else the recipes' most common (blend, depth/stencil) states */
	rc.npst = 0;
	int want = 5; { const char *n = getenv("RECOMP_PIPE_PREDICT_N"); if (n && atoi(n) > 0) want = atoi(n) < 8 ? atoi(n) : 8; }
	const char *path = getenv("RECOMP_PIPE_PREDICT_STATES");
	FILE *f = path && *path ? fopen(path, "r") : 0;
	if (f) {
		char line[1024];
		while (rc.npst < want && fgets(line, sizeof line, f)) {
			char *q = line; if (*q == 'P') for (int skip = 0; skip < 3 && *q; skip++) { while (*q && *q != ' ') q++; while (*q == ' ') q++; }   /* (a P line: its ids skipped) */
			int32_t v[NPV]; int k = 0; char *end;
			for (; k < NPV; k++) { long x = strtol(q, &end, 10); if (end == q) break; v[k] = (int32_t)x; q = end; }
			if (k == NPV) memcpy(rc.pst[rc.npst++], v, sizeof v);
		}
		fclose(f);
		return;
	}
	enum { G = 128 }; static struct { int32_t v[NPV]; int n; } g[G]; int ng = 0;   /* (the groups, each with its first record as its state) */
	for (int i = 0; i < rc.np; i++) {
		const int32_t *v = rc.p[i].v;
		if (v[6] || v[15]) continue;   /* (no fragment shader of its own: the null one, or the program disabled) */
		int k = 0; while (k < ng && !pst_group(g[k].v, v)) k++;
		if (k == ng) { if (ng == G) continue; memcpy(g[ng].v, v, sizeof g[ng].v); g[ng].n = 0; ng++; }
		g[k].n++;
	}
	for (int n = 0; n < want && n < ng; n++) {   /* (the largest groups, in order) */
		int best = -1; for (int k = 0; k < ng; k++) if (g[k].n > 0 && (best < 0 || g[k].n > g[best].n)) best = k;
		if (best < 0) break;
		memcpy(rc.pst[rc.npst++], g[best].v, sizeof g[best].v); g[best].n = -1;
	}
}
static ShaderEntry *stand_in_vs(void) {   /* a vertex shader for predicted pipelines: the first program in the files that translates (its PA-record variant), built once and held */
	for (int i = 0; i < gxp_index_count(); i++) {
		uint32_t h = gxp_index_hash_at(i), sz; const uint8_t *b = gxp_index_program(h, &sz);
		if (!b || sz > WARM_SCRATCH || !warm_scratch()) continue;
		memcpy(G(rc.scratch[1]), b, sz < 128 ? 128 : sz);
		UsseProgram *prog = usse_decode_uncached(rc.scratch[1]);
		if (!prog || usse_program_hash(prog) != h || usse_is_fragment(prog)) { usse_program_free(prog); continue; }
		UsseDraw d; memset(&d, 0, sizeof d); usse_setup_registers(prog, &d, 0, 0);
		uint32_t sa[256]; for (int k = 0; k < 256; k++) sa[k] = d.sa_unit[k] ? d.sa_unit[k] - 1u : d.sa[k].u;
		ShaderEntry *e = calloc(1, sizeof *e); ShaderJob sj;
		if (!e) { usse_program_free(prog); return 0; }
		e->addr = rc.scratch[1]; e->hash = h; e->kind = -1; e->pcf_unit = -1; e->prebuilt = 1;
		const int ok = shader_translate(e, prog, usse_vertex_layout(prog), 0, sa, 0, &sj);
		usse_program_free(prog);
		if (!ok || e->nldst) { if (ok) usse_spirv_free(&sj.m); free(e); continue; }   /* (no LDST windows: nothing for them to point at) */
		e->warm = 1; e->wrefs = 2; e->pred = 1;   /* (its build's reference and the pass's, let go of when the pass is done) */
		shader_enqueue(&sj, 2);
		return e;
	}
	return 0;
}
static void predict_pipe(ShaderEntry *vs, ShaderEntry *fs, const int32_t v[NPV]) {   /* a predicted pipeline built and released (warm_pipe's), unless warm already */
	const uint64_t key = pipe_warm_key(vs->wkey, fs->wkey, v);
	if (*rc_slot(key ^ WTAG_P)) { rc.p_pp_warm++; return; }
	GfxDraw d; draw_of_state(v, &d);
	int null_fs = 0; SDL_GPUGraphicsPipelineCreateInfo ci; SDL_GPUColorTargetDescription ctd;
	PipeEntry *p = calloc(1, sizeof *p); if (!p) return;
	pipe_create_info(&d, fs, v[2], v[3], v[4], v[5], v[1], &null_fs, &ci, &ctd);
	p->pending = 1; p->prebuilt = 1;
	__atomic_add_fetch(&vs->wrefs, 1, __ATOMIC_ACQ_REL); __atomic_add_fetch(&fs->wrefs, 1, __ATOMIC_ACQ_REL);
	BuildJob bj = { .is_pipe = 1, .low = 2, .pj = { p, ci, ctd, vs->hash, fs->hash, us_now(), 0, vs, fs, 0, 1, key } };
	if (!build_enqueue(&bj)) pipeline_build(&bj.pj);
	rc.p_pp++;
}
static void predict_warm(uint32_t hash) {   /* a program in the game's files: its predicted fragment shader (predict_on) built and released, unless warm already */
	if (rc_prog(hash, 0)) { rc.p_recorded++; return; }   /* (a recipe names it: the warm-up built it as recorded) */
	uint32_t sz; const uint8_t *b = gxp_index_program(hash, &sz);
	if (!b || sz > WARM_SCRATCH || !warm_scratch()) return;
	memcpy(G(rc.scratch[0]), b, sz < 128 ? 128 : sz);
	UsseProgram *prog = usse_decode_uncached(rc.scratch[0]);
	if (!prog || usse_program_hash(prog) != hash || !usse_is_fragment(prog)) { usse_program_free(prog); return; }
	rc.p_frag++;
	const UsseFragLayout *fl = usse_fragment_layout(prog);
	UsseDraw d; memset(&d, 0, sizeof d); usse_setup_registers(prog, &d, 0, 0);   /* (its literals and dependent-sampler table: no uniform buffers) */
	uint32_t sa[256]; for (int i = 0; i < 256; i++) sa[i] = d.sa_unit[i] ? d.sa_unit[i] - 1u : d.sa[i].u;   /* (gfx_gpu_draw's sa_for_smp) */
	const uint32_t cube = usse_spirv_predict_cube(prog, fl, sa);
	for (int k = 0; k < 3; k++) {   /* kind 0; and 1, 2 for a raw-word colour (usse_spirv_key keeps those) */
		int kind = k; uint32_t c = cube; usse_spirv_key(prog, fl, sa, &kind, &c, 0);
		if (kind != k) break;
		ShaderEntry *e = calloc(1, sizeof *e); ShaderJob sj;
		if (!e) break;
		e->addr = rc.scratch[0]; e->hash = hash; e->kind = kind; e->cube_mask = c; e->prebuilt = 1;   /* (prebuilt: no hitch log) */
		e->pcf_unit = shadow_unit(rc.scratch[0], hash); e->pcf = e->pcf_unit >= 0 && shadow_filter_want() ? shadow_pcf_taps() : 0;
		if (!shader_translate(e, prog, 0, fl, sa, 0, &sj)) { free(e); rc.p_fail++; continue; }
		const int warm = *rc_slot(e->wkey ^ WTAG_S) != 0;
		int need = !warm;   /* (or one of its predicted pipelines isn't warm) */
		for (int st = 0; !need && rc.stand_vs && st < rc.npst; st++) need = !*rc_slot(pipe_warm_key(rc.stand_vs->wkey, e->wkey, rc.pst[st]) ^ WTAG_P);
		if (!need) { usse_spirv_free(&sj.m); free(e); rc.p_warm++; rc.p_pp_warm += rc.stand_vs ? rc.npst : 0; continue; }
		e->warm = 1; e->wrefs = 2; e->pred = 1;   /* (references: its build's, and this pass's while it queues pipelines; pred: no MSL file) */
		if (warm) rc.p_warm++; else rc.p_sh++;
		shader_enqueue(&sj, 2);   /* (warm already but with pipelines to make: the module again -- on Vulkan it costs nothing) */
		for (int st = 0; rc.stand_vs && st < rc.npst; st++) predict_pipe(rc.stand_vs, e, rc.pst[st]);
		warm_unref(e);
	}
	usse_program_free(prog);
}
/* a program the game registered that no recipe names (a level nobody recorded: Killzone's multiplayer maps were 2-50%
 * covered by the shipped recipes): a fragment program's predicted shader goes into the table now, as a recipe's would, on
 * the level's load screen -- not when the predicted pass reaches it in the files' order (on a machine that never compiled
 * them, a quarter of an hour on two workers), and with its MSL kept like any table shader's. Vertex programs wait for
 * their draws: a vertex shader's fetch plan is the draw's vertex formats */
static void predict_registered(uint32_t addr, uint32_t h) {
	uint32_t size;
	if (nshaders >= MAXSHADER * 3 / 4 || memcmp(G(addr), "GXP", 4) || usse_content_hash(addr, &size) != h) return;   /* (unregistered since, its memory reused) */
	const UsseProgram *prog = usse_get(addr);
	if (!prog || !usse_is_fragment(prog)) return;
	const uint32_t hash = usse_program_hash(prog);
	const UsseFragLayout *fl = usse_fragment_layout(prog);
	UsseDraw d; memset(&d, 0, sizeof d); usse_setup_registers(prog, &d, 0, 0);   /* (predict_warm's prediction) */
	uint32_t sa[256]; for (int i = 0; i < 256; i++) sa[i] = d.sa_unit[i] ? d.sa_unit[i] - 1u : d.sa[i].u;
	const uint32_t cube = usse_spirv_predict_cube(prog, fl, sa);
	const int pcf_unit = shadow_unit(addr, hash), pcf = pcf_unit >= 0 && shadow_filter_want() ? shadow_pcf_taps() : 0;
	for (int k = 0; k < 3; k++) {
		int kind = k; uint32_t c = cube; usse_spirv_key(prog, fl, sa, &kind, &c, 0);
		if (kind != k) break;
		if (shader_find(hash, 0, kind, c, 0, 0, pcf, 0, 0)) { rc.have++; continue; }
		if (shader_new(addr, prog, hash, 0, 0, fl, sa, kind, c, 0, 0, 0, pcf_unit, pcf, 0, 0, 1)) rc.built_pred++;
		if (recipes_verify()) fprintf(stderr, "    gpu: shader recipes: frame %llu: predicted at registration: fragment shader %#x (%08x) kind %d cube %x pcf %d\n", (unsigned long long)gpu_frame_no, addr, hash, kind, c, pcf);
	}
}
static int pred_low_cap = -1;   /* the bulk lane's cap before the predicted pass lowered it (-1: not lowered) */
static void pred_throttle(int on) {   /* the predicted pass builds on at most RECOMP_SHADER_PREDICT_WORKERS (default 2) workers: a cold first
                                       * session's own builds queue behind whatever the OS's shader compiler already has (Killzone, every
                                       * shader cold: draws waited 9-17 s with the pass on 6 workers against 4.4 s without it) */
	pthread_mutex_lock(&bq_m);
	if (on && pred_low_cap < 0) { static int n = -1; if (n < 0) { const char *e = getenv("RECOMP_SHADER_PREDICT_WORKERS"); n = e && atoi(e) > 0 ? atoi(e) : 2; }
		pred_low_cap = bq_bulk_cap; bq_bulk_cap = n; }   /* (the bulk lane only: a level's own prebuilds, bq_head[2], keep every low worker) */
	else if (!on && pred_low_cap >= 0) { bq_bulk_cap = pred_low_cap; pred_low_cap = -1; pthread_cond_broadcast(&bq_c); }
	pthread_mutex_unlock(&bq_m);
}
static void warm_archive(void) {   /* the recipes' warm-up is done (what follows, the predicted shaders, isn't archived): this machine's archive written (mtl_archive.m) */
#ifdef RECOMP_MTL_ARCHIVE
	if (!mtl_archive_on) return;
	fprintf(stderr, "    gpu: shader archive: so far %u shaders and %u view variants made from their kept libraries\n", __atomic_load_n(&n_shader_libs, __ATOMIC_RELAXED), __atomic_load_n(&n_view_libs, __ATOMIC_RELAXED));
	mtl_archive_report();
	mtl_archive_flush_soon(1);
#endif
}
void gfx_gpu_quit(void) {   /* the window closes (window.c: _exit, no atexit handlers): this machine's archive written first */
	caster_census_dump();   /* the atlas caster census (RECOMP_SHADOW_CASTER_TRACE): the _exit path never reaches the atexit dump */
#ifdef RECOMP_MTL_ARCHIVE
	if (mtl_archive_on) mtl_archive_flush(2);
#endif
}
/* ---- the shader prep card (overlay.cpp build_prep). A first start's warm-up of every recipe can take minutes (cold,
 * on an M4 Pro: Killzone's ~5.6k shaders and ~9.6k pipelines in 142 s, Uncharted's 254 builds in 5 s), and a draw whose shader
 * isn't built yet waits for it or is skipped. Once the warm-up's builds have run 1.5 s from the first one done (8 s at
 * most), the time left is estimated from their rate: over RECOMP_SHADER_PREP_SECS (15) the overlay pauses the game under a card with
 * the progress and Skip, and every build worker takes the warm-up (no reserve for draws: the game is paused). The
 * paused game doesn't present, so the window's loop steps the warm-up instead (gfx_gpu_shader_prep_tick: any pause,
 * the menu's too). Later starts find the OS's shader cache warm and finish under the limit: no card. An update's new
 * recipes, or an OS update that cleared the cache, bring it back for what's missing. Settings "shader_prep" 0: never;
 * RECOMP_SHADER_PREP=0 never, =1 always (the card's own test). The predicted shaders that follow the recipes aren't
 * waited for: they build behind the game as before. */
enum { PREP_OFF, PREP_MEASURE, PREP_QUIET, PREP_CARD, PREP_BACKGROUND, PREP_FINISHED };
static int prep_state;   /* (under the renderer lock; read by the overlay without it) */
static int prep_total, prep_reserve = -1, prep_said; static uint64_t prep_t0, prep_first, prep_rate_t; static uint32_t prep_rate_n; static double prep_rate;
static int prep_force(void) { static int v = -2; if (v == -2) { const char *e = getenv("RECOMP_SHADER_PREP"); v = e && *e ? atoi(e) : -1; } return v; }
static void prep_workers(int all) {   /* the card up: every worker on the warm-up; down: the reserve for draws back */
	pthread_mutex_lock(&bq_m);
	if (all && prep_reserve < 0) { prep_reserve = bq_low_cap; bq_low_cap = bq_workers; pthread_cond_broadcast(&bq_c); }
	else if (!all && prep_reserve >= 0) { bq_low_cap = prep_reserve; prep_reserve = -1; }
	pthread_mutex_unlock(&bq_m);
}
static void prep_start(void) {   /* the warm-up's builds begin: rc.w_need_sh shaders and rc.w_need_pp pipelines */
	extern int window_active(void); extern int settings_int(const char *, int);
	prep_total = rc.w_need_sh + rc.w_need_pp; prep_t0 = prep_rate_t = rc_us(); prep_first = 0; prep_rate_n = 0; prep_rate = 0;
	__atomic_store_n(&prep_built, 0, __ATOMIC_RELAXED);
	const int f = prep_force();
	prep_state = f == 0 || !window_active() || bq_workers <= 0 || !gpu_async() || (f < 0 && !settings_int("shader_prep", 1)) ? PREP_OFF : PREP_MEASURE;
}
static void prep_finish(void) {   /* the recipes' builds are all done */
	if (prep_state == PREP_OFF || prep_state == PREP_FINISHED) return;
	if (prep_state != PREP_QUIET) fprintf(stderr, "    gpu: shader prep: %d builds in %.1f s%s\n", prep_total, (rc_us() - prep_t0) / 1e6, prep_state == PREP_BACKGROUND ? " (skipped: built behind the game)" : "");
	__atomic_store_n(&prep_state, prep_state == PREP_QUIET ? PREP_OFF : PREP_FINISHED, __ATOMIC_RELEASE);
	prep_workers(0);
}
static void prep_update(void) {   /* each warm-up step: the rate, and whether to ask for the card */
	if (prep_state != PREP_MEASURE && prep_state != PREP_CARD && prep_state != PREP_BACKGROUND) return;
	const uint64_t now = rc_us(); const uint32_t b = __atomic_load_n(&prep_built, __ATOMIC_RELAXED);
	if (now - prep_rate_t >= 1000000) {   /* (the rate over the last second or so, smoothed: the card's speed, not the measuring's) */
		const double r = (b - prep_rate_n) / ((now - prep_rate_t) / 1e6); prep_rate = prep_rate > 0 ? prep_rate * 0.7 + r * 0.3 : r; prep_rate_t = now; prep_rate_n = b;
	}
	if (prep_state != PREP_MEASURE) return;
	if (b && !prep_first) { prep_first = now; prep_rate_t = now; prep_rate_n = b; }
	/* the rate from the first build done, not from the start: the first cold compiles take a while to come back (Uncharted's
	 * cold start: none done at 2 s, all 268 at 5.2 s), and counted from the start they made a 5 s warm-up look endless */
	const double el = (now - prep_t0) / 1e6, run = prep_first ? (now - prep_first) / 1e6 : 0;
	if (prep_force() == 1 ? el < 0.5 : (b < 32 || run < 1.5) && el < 8.0) return;   /* (warm builds ramp up: Killzone's second start read 13 s at 0.5 s in and took 5.7 s) */
	const double secs = getenv("RECOMP_SHADER_PREP_SECS") ? atof(getenv("RECOMP_SHADER_PREP_SECS")) : 15.0, eta = b > 1 && run > 0 ? (prep_total - (int)b) * run / (b - 1) : 1e6;
	if (prep_force() == 1 || eta > secs) {
		fprintf(stderr, "    gpu: shader prep: %u of %d builds in %.1f s, about %.0f s left: the card\n", b, prep_total, el, eta);
		if (prep_rate <= 0 && b > 1 && run > 0) prep_rate = (b - 1) / run;
		__atomic_store_n(&prep_state, PREP_CARD, __ATOMIC_RELEASE); prep_workers(1);
	} else { fprintf(stderr, "    gpu: shader prep: %u of %d builds in %.1f s, about %.0f s left: no card\n", b, prep_total, el, eta); __atomic_store_n(&prep_state, PREP_QUIET, __ATOMIC_RELEASE); }
}
/* the overlay's view: 0 nothing to show, 1 the card, 2 skipped (building behind the game: the corner line), 3 just
 * finished after showing either (once); done / total builds, seconds left (< 0: not known yet) */
int gfx_gpu_shader_prep(int *done, int *total, double *eta_s) {
	const int st = __atomic_load_n(&prep_state, __ATOMIC_ACQUIRE);
	const int d = (int)__atomic_load_n(&prep_built, __ATOMIC_RELAXED);
	*total = prep_total; *done = d < prep_total ? d : prep_total;
	*eta_s = prep_rate > 0 ? (prep_total - *done) / prep_rate : -1;
	if (st == PREP_FINISHED) { if (!__atomic_exchange_n(&prep_said, 1, __ATOMIC_ACQ_REL)) return 3; return 0; }
	return st == PREP_CARD ? 1 : st == PREP_BACKGROUND ? 2 : 0;
}
void gfx_gpu_shader_prep_skip(void) {   /* the card's Skip (any thread): the game goes on, the builds behind it */
	int c = PREP_CARD;
	if (__atomic_compare_exchange_n(&prep_state, &c, PREP_BACKGROUND, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) { fprintf(stderr, "    gpu: shader prep: skipped at %u of %d\n", __atomic_load_n(&prep_built, __ATOMIC_RELAXED), prep_total); prep_workers(0); }
}
static void recipes_step(void);   /* (below) */
void gfx_gpu_shader_prep_tick(void) {   /* the window's loop, while the game is paused (under the lock): the warm-up goes on without presents */
	if (gpu() && rc.warm_phase && rc.warm_phase != 5) recipes_step();
}
static void warm_recipes_done(void) {   /* the recipes' warm-up is queued: the predicted shaders next, or done */
	prep_finish();
	warm_archive();
	if (predict_on() && gxp_index_count()) {
		rc.warm_phase = 6; rc.pred_at = 0; rc.pred_t0 = rc_us(); pred_throttle(1);
		if (pipe_predict_on()) { pred_states(); if (rc.npst) rc.stand_vs = stand_in_vs(); }
	}
	else rc.warm_phase = 5;
}
static void recipes_warm_slice(uint64_t t0, uint64_t budget) {
	while (rc.warm_phase == 2 && rc_us() - t0 < budget) {   /* each recipe's keys */
		if (rc.warm_at == rc.nr) {   /* which builds aren't warm yet */
			for (int i = 0; i < rc.np; i++) {
				PipeRecipe *q = &rc.p[i];
				if (rc.r[q->vs].wstate != 1 || rc.r[q->fs].wstate != 1) continue;
				q->wkey = warm_pipe_key(q); q->wneed = !*rc_slot(q->wkey ^ WTAG_P);
				if (q->wneed) { rc.r[q->vs].wleft++; if (q->fs != q->vs) rc.r[q->fs].wleft++; rc.w_need_pp++; }
			}
			for (int i = 0; i < rc.nr; i++) { Recipe *r = &rc.r[i]; r->wneed = r->wstate == 1 && (r->wleft || !*rc_slot(r->wkey ^ WTAG_S)); rc.w_need_sh += r->wneed; }
			fprintf(stderr, "    gpu: shader recipes: warm-up: %d of %d shaders translated from the game's files (%d built for this session already or not at this render scale, %d not in the files); %d shaders and %d pipelines aren't warm yet (%.0f ms of the render thread over %.1f s)\n",
			        rc.w_keyed, rc.nr, rc.w_built, rc.w_missing, rc.w_need_sh, rc.w_need_pp, (rc.t_warm + rc_us() - t0) / 1e3, (rc_us() - rc.warm_t0) / 1e6);
			rc.warm_at = 0; if (rc.w_need_sh) { rc.warm_phase = 3; prep_start(); } else warm_recipes_done();
			break;
		}
		Recipe *r = &rc.r[rc.warm_at++];
		if (r->state || (r->snap_mask && !any_scaled())) { r->wstate = 2; rc.w_built++; continue; }   /* (built for this session already; snap variants at 1x) */
		ShaderEntry tmp; ShaderJob sj; const int k = warm_translate((int)(r - rc.r), &tmp, &sj);
		if (k == 1) { r->wkey = warm_shader_key(&sj); usse_spirv_free(&sj.m); r->wstate = 1; rc.w_keyed++; }
		else { r->wstate = 2; rc.w_missing += k < 0; }
	}
	while (rc.warm_phase == 3 && rc_us() - t0 < budget) {   /* the builds, in the order play first used them */
		pthread_mutex_lock(&bq_m); const int queued = bq_low; pthread_mutex_unlock(&bq_m);
		if (queued > 48) break;   /* (a few dozen modules waiting at a time, not thousands) */
		if (rc.warm_at == rc.nr) {
			for (int i = 0; i < rc.nr; i++) warm_hold_done(&rc.r[i]);   /* (pipelines whose other shader failed) */
			rc.warm_phase = 4;
			break;
		}
		const int i = rc.warm_at++; Recipe *r = &rc.r[i];
		if (!r->wneed) continue;
		ShaderEntry *e = calloc(1, sizeof *e); ShaderJob sj;
		const int k = e ? warm_translate(i, e, &sj) : -1;
		if (k != 1 || warm_shader_key(&sj) != r->wkey) {   /* (not as it was keyed: its pipelines go unbuilt) */
			rc.w_fail++;
			if (k == 1) usse_spirv_free(&sj.m);
			free(e); r->wneed = 0;
			for (int l = r->pipes; l; l = rc.l[l - 1].next) { PipeRecipe *q = &rc.p[rc.l[l - 1].pipe];
				if (!q->wneed || q->wdone) continue;
				q->wdone = 1; Recipe *o = &rc.r[q->vs == i ? q->fs : q->vs]; if (o != r && --o->wleft == 0) warm_hold_done(o); }
			continue;
		}
		e->warm = 1; e->wrefs = 2; e->wkey = r->wkey; r->we = e; r->wheld = 1;   /* (two references: its build's and the warm-up's, until its pipelines are made) */
		shader_enqueue(&sj, 2); rc.w_sh++;
		for (int l = r->pipes; l; l = rc.l[l - 1].next) { PipeRecipe *q = &rc.p[rc.l[l - 1].pipe];
			if (q->wneed && !q->wdone && rc.r[q->vs].we && rc.r[q->fs].we) warm_pipe(q); }
		if (!r->wleft) warm_hold_done(r);
	}
	if (rc.warm_phase == 4) {
		pthread_mutex_lock(&bq_m); const int left = bq_low; pthread_mutex_unlock(&bq_m);
		if (!left) { fprintf(stderr, "    gpu: shader recipes: warm-up done: %d shaders and %d pipelines built from the game's files and released (%d shaders not as keyed), %.1f s after the index was ready (%.0f ms of the render thread)\n", rc.w_sh, rc.w_pp, rc.w_fail, (rc_us() - rc.warm_t0) / 1e6, rc.t_warm / 1e3); warm_recipes_done(); }
	}
	while (rc.warm_phase == 6 && rc_us() - t0 < budget) {   /* every other fragment program in the game's files, in its predicted variant */
		pthread_mutex_lock(&bq_m); const int queued = bq_low, game = bq_inflight - bq_low; pthread_mutex_unlock(&bq_m);
		if (queued > 16 || game > 0) break;   /* (a few modules waiting at a time; none added while the game's own builds are in flight) */
		if (rc.pred_at >= gxp_index_count()) { rc.warm_phase = 7; break; }
		predict_warm(gxp_index_hash_at(rc.pred_at++));
	}
	if (rc.warm_phase == 7) {
		pthread_mutex_lock(&bq_m); const int left = bq_low; pthread_mutex_unlock(&bq_m);
		if (!left) {
			rc.warm_phase = 5;
			fprintf(stderr, "    gpu: shader recipes: predicted shaders: %d fragment programs in the game's files without a recipe -- %d shaders built and released, %d warm already, %d not translated (%d programs had recipes); %d pipelines in %d states built, %d warm already; %.1f s\n",
			        rc.p_frag, rc.p_sh, rc.p_warm, rc.p_fail, rc.p_recorded, rc.p_pp, rc.npst, rc.p_pp_warm, (rc_us() - rc.pred_t0) / 1e6);
			if (rc.stand_vs) { warm_unref(rc.stand_vs); rc.stand_vs = 0; }
			pred_throttle(0);
		}
	}
}
static int cmp_int(const void *a, const void *b) { const int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y); }
static void recipes_step(void) {   /* each present: the programs registered since, and a slice of the builds they allow */
	if (!recipes_on() || (recipes_load(), rc.state <= 0) || bq_workers < 0) { pthread_mutex_lock(&reg_m); reg_qn = 0; pthread_mutex_unlock(&reg_m); return; }   /* (no build workers: it would all be built on the render thread) */
	if (recipes_verify() && gpu_frame_no % 300 == 0)
		fprintf(stderr, "    gpu: recipes: frame %llu: draws waited %.0f ms for builds so far; %d prebuilt shaders and %d pipelines used; %d records new this session; %d fragment shaders the prediction missed\n",
		        (unsigned long long)gpu_frame_no, __atomic_load_n(&build_wait_total, __ATOMIC_RELAXED) / 1e6, rc.used_sh, rc.used_pp, rc.recorded, rc.p_missed);
	warm_drain();
	prep_update();
	static uint64_t budget; if (!budget) { const char *e = getenv("RECOMP_SHADER_PREBUILD_MS"); budget = (uint64_t)((e && atof(e) > 0 ? atof(e) : 2.0) * 1000); }
	pthread_mutex_lock(&reg_m);
	if (reg_qn && rc.nreg + reg_qn > rc.reg_cap) { int c = rc.reg_cap ? rc.reg_cap : 8192; while (c < rc.nreg + reg_qn) c *= 2; uint32_t *g = realloc(rc.reg, c * sizeof *g); if (g) { rc.reg = g; rc.reg_cap = c; } }
	if (reg_qn && rc.nreg + reg_qn <= rc.reg_cap) { memcpy(rc.reg + rc.nreg, reg_q, reg_qn * sizeof *reg_q); rc.nreg += reg_qn; }
	reg_qn = 0;
	pthread_mutex_unlock(&reg_m);
	if (rc.reg_at == rc.nreg && rc.work_at == rc.nwork && rc.preg_at == rc.npreg) {   /* nothing to do: once its builds are done, the burst's summary */
		rc.nreg = rc.reg_at = rc.nwork = rc.work_at = rc.npreg = rc.preg_at = 0;
		if (rc.burst) {
			pthread_mutex_lock(&bq_m); const int left = bq_low; pthread_mutex_unlock(&bq_m);
			if (!left) {
				rc.burst = 0;
				if (rc.built_sh || rc.built_pp || rc.built_pred) fprintf(stderr, "    gpu: shader recipes: %d registered programs had recipes: %d shaders and %d pipelines built, and %d predicted shaders for programs without one, in %.1f s (%.0f ms of it on the render thread), %d built already, %d passed over, %d stale; draws have used %d prebuilt shaders and %d pipelines so far\n",
				        rc.regs, rc.built_sh, rc.built_pp, rc.built_pred, (rc_us() - rc.burst_t0) / 1e6, rc.t_render / 1e3, rc.have, rc.skipped, rc.stale, rc.used_sh, rc.used_pp);
			}
		}
		if (rc.warm_phase && rc.warm_phase != 5) recipes_warm(rc_us(), budget);   /* (between levels' registrations: the warm-up) */
		return;
	}
	if (!rc.burst) { rc.burst_t0 = rc_us(); rc.t_render = 0; rc.regs = rc.built_sh = rc.built_pp = rc.have = rc.skipped = rc.stale = rc.built_pred = 0; }
	rc.burst = 1;
	const uint64_t t0 = rc_us();
	while (rc_us() - t0 < budget) {
		if (rc.reg_at < rc.nreg) { rc_registered(rc.reg[rc.reg_at++]); rc.work_sorted = 0; }
		else if (rc.work_at < rc.nwork) {
			if (!rc.work_sorted) { qsort(rc.work + rc.work_at, (size_t)(rc.nwork - rc.work_at), sizeof *rc.work, cmp_int); rc.work_sorted = 1; }   /* (a recipe file is in the order play first used each: the build queue gets them so) */
			recipe_try(rc.work[rc.work_at++]);
		} else if (rc.preg_at < rc.npreg) { predict_registered(rc.preg[rc.preg_at][0], rc.preg[rc.preg_at][1]); rc.preg_at++; }
		else break;
	}
	rc.t_render += rc_us() - t0;
}
void gfx_gpu_build_status(double *wait_ms, double *total_ms, int *inflight) {
	const uint64_t t = __atomic_load_n(&build_wait_since, __ATOMIC_RELAXED), now = SDL_GetTicksNS();
	*wait_ms = t ? (now - t) / 1e6 : 0;
	*total_ms = __atomic_load_n(&build_wait_total, __ATOMIC_RELAXED) / 1e6 + *wait_ms;
	pthread_mutex_lock(&bq_m); *inflight = bq_inflight - bq_low; pthread_mutex_unlock(&bq_m);   /* (the recipes' prebuilds aren't the game waiting) */
}
/* Consumed once per guest present, including CPU/readback presents. */
static int combat_effect_drawn, scripted_countdown_drawn, combat_mission_hud_drawn;
static void gfx_gpu_draw_raw(const GfxDraw *d, float xp_style);

static void gfx_gpu_draw_text_shadow(const GfxDraw *d) {
	GfxDraw shadow = *d;
	shadow.vp_xoff += CODBOD_TEXT_SHADOW_X * fabsf(d->vp_xscale) / 480.0f;
	shadow.vp_yoff += CODBOD_TEXT_SHADOW_Y * fabsf(d->vp_yscale) / 272.0f;
	gfx_gpu_draw_raw(&shadow, -CODBOD_TEXT_SHADOW_OPACITY);
}

static void gfx_gpu_draw_impl(const GfxDraw *d, float xp_style) {
	if (codbod_hud_active && codbod_hud_text_program(d) && codbod_hud_text_color(d)) {
		gfx_gpu_draw_text_shadow(d);
		if (!xp_style) xp_style = CODBOD_TEXT_FACE_STYLE;
	}
	gfx_gpu_draw_raw(d, xp_style);
}

/* Scaleform rasterizes some digits one texel shorter than the capitals.
 * Align the two type heights independently, leaving punctuation, accents
 * and descenders untouched. Coalesce neighbouring glyphs with equal metrics. */
static void codbod_hud_draw_caption(const GfxDraw *d, uint32_t first, uint32_t count) {
	const int id = codbod_hud_weapon_name;
	if (codbod_hud_layout[id].hidden || !count || count % 6) return;
	uint32_t start = first;
	int previous = 0;
	for (uint32_t at = first; at <= first + count; at += 6) {
		int height = 0;
		if (at < first + count) {
			const GfxDraw glyph = codbod_hud_index_slice(d, at, 6);
			float b[4];
			if (codbod_hud_rect(&glyph, b) && codbod_hud_glyph_ink_rect(&glyph, b) &&
			    fabsf(b[3] - 455.0f) < 0.45f) {
				if (fabsf(b[2] - 438.0f) < 0.45f) height = 17;
				if (fabsf(b[2] - 443.0f) < 0.45f) height = 12;
			}
		}
		if (at > start && (height != previous || at == first + count)) {
			GfxDraw run = codbod_hud_index_slice(d, start, at - start);
			if (previous) {
				const float scale = (previous + 1.0f) / previous;
				run.vp_yoff = 455.0f + (run.vp_yoff - 455.0f) * scale;
				run.vp_yscale *= scale;
			}
			if (codbod_hud_layout[id].changed) codbod_hud_transform(&run, id);
			gfx_gpu_draw_impl(&run, 0);
			start = at;
		}
		previous = height;
	}
}

static void codbod_hud_draw_text_slice(const GfxDraw *d, uint32_t first, uint32_t count, int element) {
	if (element == CODBOD_WEAPON_NAME) {
		codbod_hud_draw_caption(d, first, count);
		return;
	}
	const int magazine = element == CODBOD_HUD_MAGAZINE;
	const int reserve = element == CODBOD_HUD_RESERVE;
	const int vector = magazine && codbod_hud_ammo_outline(d);
	if ((magazine || reserve) && !vector && count > 6 && count % 6 == 0) {
		for (uint32_t at = first; at < first + count; at += 6)
			codbod_hud_draw_text_slice(d, at, 6, element);
		return;
	}
	if (magazine || reserve) element = CODBOD_AMMO;
	if (element >= 0 && codbod_hud_layout[element].hidden) return;
	GfxDraw part = codbod_hud_index_slice(d, first, count);
	if (magazine || reserve) codbod_hud_ammo_place(&part, reserve, vector);
	if (element >= 0 && codbod_hud_layout[element].changed) codbod_hud_transform(&part, element);
	if (vector) gfx_gpu_draw_text_shadow(&part);
	uint32_t tint;
	float xp_style = 0;
	if (element == CODBOD_XP && codbod_hud_read_text_tint(&part, &tint)) {
		if (tint == 0 && codbod_hud_xp_edge) return;
		if (tint == CODBOD_XP_TINT) xp_style = 1.0f + codbod_hud_xp_edge;
	}
	codbod_reload_hint = element == CODBOD_AMMO_PROMPT;
	gfx_gpu_draw_impl(&part, xp_style);
	codbod_reload_hint = 0;
}

static void codbod_hud_draw_text_batch(const GfxDraw *d) {
	GfxDraw parts[2];
	int ids[2];
	if (codbod_hud_split_text(d, parts, ids)) {
		codbod_hud_draw_text_slice(d, 0, parts[0].count, ids[0]);
		codbod_hud_draw_text_slice(d, parts[0].count, parts[1].count, ids[1]);
		return;
	}
	const int packed = d->vprog == CODBOD_GXP(0x8196d080u, 0x8195ddb0u);
	const int ammo = codbod_hud_has_owner(CODBOD_AMMO);
	const int xp = codbod_hud_xp_edge || codbod_hud_layout[CODBOD_XP].changed;
	const int clock = packed && codbod_mission_hud && codbod_hud_layout[CODBOD_COUNTDOWN].changed;
	const GfxAttr *color = 0;
	if ((packed || ammo || xp) &&
	    (d->count >= 24 || (codbod_hud_layout[CODBOD_NOTICES].changed && d->count) || (ammo && d->count)) && d->count <= 768 &&
	    d->count % 6 == 0 && codbod_hud_full_viewport(d))
		color = codbod_hud_text_color(d);
	if (!color) {
		gfx_gpu_draw_impl(d, 0);
		return;
	}
	/* Scaleform batches distinct clips into one indexed draw. Classify consecutive
	 * glyphs of each tint, including shadows and glow, in the guest's draw order. */
	uint32_t pending = 0;
	int pending_element = -1;
	for (uint32_t first = 0; first < d->count;) {
		const uint32_t rgb = codbod_hud_vertex_tint(d, color, first);
		uint32_t end = first + 6;
		while (end < d->count && codbod_hud_vertex_tint(d, color, end) == rgb) end += 6;
		const GfxDraw part = codbod_hud_index_slice(d, first, end - first);
		uint32_t boundaries[4] = {first, end};
		uint32_t clock_offset;
		const int have_clock = clock && codbod_hud_packed_clock(&part, rgb, &clock_offset);
		if (have_clock) {
			boundaries[1] = first + clock_offset;
			boundaries[2] = boundaries[1] + CODBOD_CLOCK_INDICES;
			boundaries[3] = end;
		}
		for (int i = 0; i < (have_clock ? 3 : 1); i++) {
			const uint32_t start = boundaries[i], count = boundaries[i + 1] - start;
			if (!count) continue;
			const GfxDraw slice = codbod_hud_index_slice(d, start, count);
			int element = -1;
			if (have_clock && i == 1) element = CODBOD_COUNTDOWN;
			else if (packed) element = codbod_hud_packed_element(&slice, rgb);
			float bounds[4];
			const int have_bounds = element < 0 && (ammo || (xp && rgb == 0)) && codbod_hud_rect(&slice, bounds);
			const int caption = ammo && rgb == 0xe6d5b8u;
			const int mixed_ammo = ammo && have_bounds && bounds[1] >= (caption ? 475 : 785) && bounds[0] <= 959 &&
			                       bounds[3] >= 421 && bounds[2] <= 532;
			const int scan_shadow = xp && rgb == 0 && have_bounds &&
			                        bounds[1] >= 360 && bounds[0] <= 600 && bounds[3] >= 125 && bounds[2] <= 220;
			uint32_t shadow_end = start;
			/* A shared atlas batch can contain the weapon caption and both
			 * counters. Keep the two numeric rows separate inside that batch. */
			for (uint32_t at = start; at < start + count; at += mixed_ammo || scan_shadow ? 6 : count) {
				int group = element;
				if (mixed_ammo) {
					const GfxDraw glyph = codbod_hud_index_slice(d, at, 6);
					group = caption && codbod_hud_weapon_caption(&glyph, rgb) ?
					        CODBOD_WEAPON_NAME : codbod_hud_ammo_digit(&glyph);
				}
				if (scan_shadow && at >= shadow_end) shadow_end = codbod_hud_xp_shadow_end(d, at, start + count);
				if (at < shadow_end) group = CODBOD_XP;
				if (group != pending_element) {
					if (pending < at) codbod_hud_draw_text_slice(d, pending, at - pending, pending_element);
					pending = at;
					pending_element = group;
				}
			}
		}
		first = end;
	}
	codbod_hud_draw_text_slice(d, pending, d->count - pending, pending_element);
}

static void codbod_hud_draw_action_batch(const GfxDraw *d) {
    uint32_t first;
    const uint32_t count = codbod_interaction_span(d, &first);
    if (!count) { codbod_hud_draw_text_batch(d); return; }
    if (first) {
        const GfxDraw prefix = codbod_hud_index_slice(d, 0, first);
        codbod_hud_draw_text_batch(&prefix);
    }
    codbod_hud_draw_text_slice(d, first, count, CODBOD_INTERACT);
    if (first + count < d->count) {
        const GfxDraw suffix = codbod_hud_index_slice(d, first + count, d->count - first - count);
        codbod_hud_draw_text_batch(&suffix);
    }
}

static void codbod_hud_draw_packed_text(const GfxDraw *d) {
	uint32_t offset;
	uint32_t count = codbod_hud_packed_ammo_prompt(d, &offset);
	if (!count) count = codbod_hud_reload_prompt_span(d, &offset);
	if (!count) {
		codbod_hud_draw_action_batch(d);
		return;
	}
	if (offset) {
		const GfxDraw prefix = codbod_hud_index_slice(d, 0, offset);
		codbod_hud_draw_action_batch(&prefix);
	}
	codbod_hud_draw_text_slice(d, offset, count, CODBOD_AMMO_PROMPT);
	if (offset + count < d->count) {
		const GfxDraw suffix = codbod_hud_index_slice(d, offset + count, d->count - offset - count);
		codbod_hud_draw_action_batch(&suffix);
	}
}

void gfx_gpu_draw(const GfxDraw *d) {
	if (!gpu() || !scene_entry) { if (!gpu() || scene_soft) gfx_soft_draw(d); return; }   /* (no target and no software scene: nothing begun to draw into -- dropped) */
	GfxDraw title_caption;
	if (gfx_codbod_title_bind && gfx_codbod_title_bind(&scene_target, d, &title_caption)) {
		gfx_gpu_draw_impl(&title_caption, 0);
		return;
	}
	int hud_x_shift = 0;
	const int hud_element = codbod_hud_element(d, &hud_x_shift);
	/* Preserve scripted detonation lighting before the mission HUD appears. */
	if (codbod_mission_hud) combat_mission_hud_drawn = 1;
	if (codbod_hud_active && !combat_mission_hud_drawn && !scripted_countdown_drawn &&
	    d->count >= 48 && (d->vprog == CODBOD_GXP(0x8196cd40u, 0x8195da70u) || d->vprog == CODBOD_GXP(0x8196d080u, 0x8195ddb0u)) && codbod_hud_full_viewport(d)) {
		uint32_t tint;
		GfxDraw parts[2];
		int ids[2];
		scripted_countdown_drawn =
		    (codbod_hud_text_tint(d, &tint) && codbod_hud_countdown_text(d, tint)) ||
		    codbod_hud_classify_split_text(d, parts, ids);
	}
	if (hud_element == CODBOD_HUD_SKIP) return;
	if (hud_element == CODBOD_HUD_KNIFE_ONLY) {
		GfxDraw part = *d;
		if (codbod_hud_knife_crop(&part)) gfx_gpu_draw_impl(&part, 0);
		return;
	}
	if (hud_element == CODBOD_HUD_RESERVE || hud_element == CODBOD_WEAPON_NAME) {
		codbod_hud_draw_text_slice(d, 0, d->count, hud_element);
		return;
	}
	if (hud_element == CODBOD_HUD_AMMO_TEXT) {
		if (codbod_hud_layout[CODBOD_AMMO].hidden) return;
		CodBodAmmoRun runs[CODBOD_AMMO_MAX_GLYPHS];
		unsigned n = codbod_hud_ammo_runs(d, runs);
		if (!n) {
			runs[0] = (CodBodAmmoRun){d->count, CODBOD_AMMO};
			n = 1;
		}
		for (unsigned i = 0, first = 0; i < n; i++) {
			codbod_hud_draw_text_slice(d, first, runs[i].count, runs[i].element);
			first += runs[i].count;
		}
		return;
	}
	if (hud_element == CODBOD_HUD_FRAME) {
		GfxDraw part = *d;
		if (codbod_hud_frame_half(&part, CODBOD_MAP)) gfx_gpu_draw_impl(&part, 0);
		part = *d;
		if (codbod_hud_frame_half(&part, CODBOD_COMPASS)) gfx_gpu_draw_impl(&part, 0);
		return;
	}
	if (hud_element == CODBOD_XP) {
		codbod_hud_draw_text_slice(d, 0, d->count, hud_element);
		return;
	}
	if (hud_element == CODBOD_AMMO_PROMPT ||
	    (hud_element < 0 && gfx_prompt_square && codbod_hud_ammo_prompt_standalone(d))) {
		codbod_hud_draw_text_slice(d, 0, d->count, CODBOD_AMMO_PROMPT);
		return;
	}
	if (hud_element >= 0) {
		if (codbod_hud_layout[hud_element].hidden) return;
		GfxDraw transformed = *d;
		transformed.vp_xoff += hud_x_shift;
		codbod_hud_transform(&transformed, hud_element);
		gfx_gpu_draw_impl(&transformed, 0);
		return;
	}
	if (codbod_hud_active && codbod_hud_text_program(d)) codbod_hud_draw_packed_text(d);
	else gfx_gpu_draw_impl(d, 0);
}

/* A missing directional pass can arrive as two zero-vector lights. The
 * mask filter would overwrite the last good mask with the cleared target.
 * Keep just the matching light inputs across short gaps, never a scene image. */
static int codbod_bridge_sun(const GfxDraw **draw, GfxDraw *replacement,
                             const UsseProgram **fp, UsseDraw *fragment) {
	static struct {
		uint64_t pass, filtered, filtered_present, resolve_present;
		unsigned pending, gap, paired;
		uint32_t raw, mask, position;
		struct {
			uint64_t frame;
			uint32_t program, vertex, geometry, target;
			GfxTexture mask;
			UsseDraw registers;
		} light[2];
	} sun;
	const GfxDraw *d = *draw;
	if (!*fp || d->count > 6 || (scene_target.width != 720 && scene_target.width != 360) ||
	    !codbod_lighting_roles_enabled() || gfx_check_on()) return 0;
	const uint32_t hash = usse_program_hash(*fp);
	/* A display flip can split a resolve/filter/light sequence, or two sequences
	 * can run before one flip. Consume each resolve exactly once. Use presents
	 * only as an extra age limit, never as the identity of a light pair. */
	const uint64_t present = gpu_frame_no;
	if (hash == CODBOD_CASCADE_SHADOW_RESOLVE_HASH) {
		sun.paired = sun.pending && sun.raw == scene_target.data && sun.position == d->tex[0].data &&
		             present - sun.resolve_present <= 1 && fragment->sa[0].u == 0x3c000000u;
		sun.pending = 1;
		sun.resolve_present = present;
		sun.raw = scene_target.data;
		sun.position = d->tex[0].data;
		sun.gap = 0;
	} else if (hash == 0xcc81f369u && scene_target.width == 360) {
		const int resolved = sun.pending;
		sun.pending = sun.gap = 0;
		sun.pass++;
		if (!sun.raw || d->tex[0].data != sun.raw || d->tex[1].data != sun.position) {
			sun.mask = 0;
			return 0;
		}
		if (resolved) {
			sun.filtered = sun.pass;
			sun.filtered_present = present;
			sun.mask = scene_target.data;
		} else if (sun.mask && sun.mask == scene_target.data && sun.pass - sun.filtered <= 4 &&
		           present - sun.filtered_present <= 4 &&
		           sun.light[0].frame == sun.filtered && sun.light[1].frame == sun.filtered) {
			sun.gap = 3;
			return 1;
		}
	} else if (hash == 0xbc56c94du || hash == 0xc832af63u) {
		const int i = hash == 0xc832af63u;
		if (!sun.pending && sun.filtered == sun.pass && sun.mask && d->tex[1].data == sun.mask &&
		    ((fragment->sa[2].u & 0x7fff7fff) || (fragment->sa[3].u & 0x7fff))) {
			/* A one-pass duplicate in the second mask channel adds the same sun twice.
			 * Keep different directions, colours, programs and receivers independent. */
			if (sun.paired && sun.light[i].frame == sun.pass && fragment->sa[0].u == 0x3c000000u &&
			    sun.light[i].registers.sa[0].u == 0x3c00u && sun.light[i].target == scene_target.data &&
			    sun.light[i].program == d->fprog && sun.light[i].vertex == d->vprog &&
			    sun.light[i].geometry == d->tex[0].data &&
			    !memcmp(fragment->sa + 1, sun.light[i].registers.sa + 1,
			            sizeof fragment->sa - sizeof fragment->sa[0])) {
				if (getenv("RECOMP_CODBOD_GRADE_TRACE")) fprintf(stderr, "sun duplicate %llu %d\n", (unsigned long long)present, i);
				return 1;
			}
			sun.light[i].frame = sun.pass;
			sun.light[i].target = scene_target.data;
			sun.light[i].program = d->fprog;
			sun.light[i].vertex = d->vprog;
			sun.light[i].geometry = d->tex[0].data;
			sun.light[i].mask = d->tex[1];
			sun.light[i].registers = *fragment;
		}
	} else if (sun.gap && present - sun.filtered_present <= 4 && (hash == 0xb97afafbu || hash == 0x78f3caedu) &&
	           !(fragment->sa[0].u & 0x7fff7fff) && !(fragment->sa[1].u & 0x7fff)) {
		const int i = hash == 0x78f3caedu;
		if (!(sun.gap & (1u << i))) return 0;
		sun.gap &= ~(1u << i);
		if (d->vprog != sun.light[i].vertex || d->tex[0].data != sun.light[i].geometry) return 0;
		*replacement = *d;
		replacement->fprog = sun.light[i].program;
		replacement->tex[1] = sun.light[i].mask;
		*draw = replacement;
		*fp = usse_get(replacement->fprog);
		*fragment = sun.light[i].registers;
		if (getenv("RECOMP_CODBOD_GRADE_TRACE")) fprintf(stderr, "sun bridge %llu %d\n", (unsigned long long)present, i);
	}
	return 0;
}

/* Texture creation can fail after a device or allocation error. SDL's
 * Vulkan backend dereferences the handles while recording the batch. */
static int draw_bindings_ready(const SDL_GPUTextureSamplerBinding *bindings, int count) {
	for (int i = 0; i < count; i++)
		if (!bindings[i].texture || !bindings[i].sampler) return 0;
	return 1;
}

/* The lw light-program classification tag shared by the two entry censuses (the OPT43-B
 * draw record's fhash/vhash + lw fields and the OPT43-D light bounds filter): fragment
 * then vertex char by CONTENT hash ('-' = no match), which survives the game's
 * program-address moves between builds. The December six-fprog address filter was dead
 * since the 0x1715 heap drift (census v3 run 1: zero live lw rows matched any kept
 * address, the low 16 bits still matching the content classes). */
static void gfx_draw_lw_tag(const GfxDraw *d, uint32_t *fhash, uint32_t *vhash, char *fcls, char *vcls) {
	const UsseProgram *fqp = usse_get(d->fprog), *vqp = usse_get(d->vprog);
	const uint32_t fh = fqp ? usse_program_hash(fqp) : 0, vh = vqp ? usse_program_hash(vqp) : 0;
	*fhash = fh;
	*vhash = vh;
	*fcls = fh == 0x95234519u || fh == 0x3ffeffb3u ? 'p' :
	        fh == 0x61716b9au || fh == 0x94ac9c7cu ? 's' :
	        fh == 0xbc56c94du || fh == 0xc832af63u ? 'l' : '-';
	*vcls = vh == 0xaaefaa12u ? 'p' : vh == 0x57ef8889u ? 's' : vh == 0x72d724deu ? 'l' : '-';
}

/* OPT43/OPT46 Phase A instrument (RECOMP_LIGHT_BOUNDS_CENSUS=1, default OFF; independent of
 * RECOMP_LIGHT_COPY_CENSUS): one stderr line per light volume draw with its conservative
 * projected bounds, called from the gfx_gpu_draw_raw entry, beside the RECOMP_DRAW_CENSUS
 * block (OPT43-C relocation: the original deep December-era site sat behind the funnel's
 * early-exit gates + the six-fprog filter and was structurally silent on the live path --
 * the entry draw census recorded the light draws every campaign, e.g. census v3 run 1:
 * 31,012 lw-tagged of 909,157 records, while the deep site stayed at 0 light bounds
 * records). The bounds reuse
 * the fetch_narrow machinery itself (gfx_bounds_prepare/run/result, the eye-plane volume rules
 * included; the volume eligibility mirrors fetch_narrow's minus the separate
 * RECOMP_CODBOD_LIGHT_VOLUME_BOUNDS switch, so records exist with that option in either
 * state), and the NDC->guest-pixel mapping plus the 1-pixel pad mirror fetch_apply line for
 * line: OUTSIDE here is definitionally the Phase-C skip condition, FULL means the padded
 * bounds cover the whole scissor, PARTIAL every other non-empty box. UNPROVEN = the
 * interpreter refused the draw or no valid bounds came back and it is not an eye-plane
 * partial: never a skip proof (gfx_soft.c's refusal rules). Prints only: with the gate off
 * nothing runs, with it on no draw, copy or GPU state changes (what the shared bounds cache
 * receives is the deterministic value the fetch job would have computed anyway). With
 * RECOMP_CODBOD_LIGHT_SCISSOR=1 the same computation also arms the OPT46 Phase-C scissor
 * narrowing (the statics below); the printed records stay byte-identical either way. */
/* OPT46 Phase C (RECOMP_CODBOD_LIGHT_SCISSOR=1, default OFF): the light-class volume draws
 * submit this conservative projected box as their scissor instead of the full target. Set by
 * light_bounds_census from the SAME bounds computation the census prints (one prepare/run/
 * mapping per draw, never computed twice), consumed at the one site a draw acquires its
 * submitted scissor (gfx_gpu_draw_raw's b->sc). Render thread only, and nothing between the
 * two sites re-enters gfx_gpu_draw_raw, so the box always belongs to the draw in flight.
 * Cleared at the top of every instrumented draw: only a proven box re-arms it. The full
 * scissor stays for the gate-off, non-light (lw '-'), prepare/run-refused, eye-plane-partial,
 * empty-box and full-cover cases; the copy side and every census record stay untouched. */
static int light_scissor_narrow;
static int light_scissor_box[4];   /* guest pixels, clamped to the draw's scissor (the census bounds column) */
static void light_bounds_census(const GfxDraw *d, uint32_t vw, int sx0, int sy0, int sx1, int sy1) {
	static int census = -1; if (census < 0) { const char *v = getenv("RECOMP_LIGHT_BOUNDS_CENSUS"); census = v && !strcmp(v, "1"); }
	static int scissor_narrow = -1; if (scissor_narrow < 0) { const char *v = getenv("RECOMP_CODBOD_LIGHT_SCISSOR"); scissor_narrow = v && !strcmp(v, "point") ? 2 : v && !strcmp(v, "1"); }
	if (!census && !scissor_narrow) return;
	light_scissor_narrow = 0;   /* (per draw: only a proven box below re-arms it) */
	const uint32_t fp = d->fprog;
	uint32_t fh, vh;   /* (the shared computation also yields the hashes; unused here) */
	char fcls, vcls;
	gfx_draw_lw_tag(d, &fh, &vh, &fcls, &vcls);
	if (fcls == '-' && vcls == '-') return;   /* OPT43-D: the lw-tag predicate -- the December six-fprog filter was dead since the 0x1715 heap drift (zero live lw rows matched any kept address, census v3 run 1) */
	const char lc = fcls != '-' ? fcls : vcls;
	const int eligible = scissor_narrow == 1 || (scissor_narrow == 2 &&
	    fcls == 'p' && vcls == 'p' && scene_entry && codbod_lighting_roles_enabled() &&
	    codbod_lighting_surface(&scene_target) && target_retains_extended_srgb(scene_entry) &&
	    d->viewport_set && !d->viewport_disabled &&
	    codbod_light_program(usse_get(d->vprog), d->vprog, vh, 566) &&
	    codbod_light_program(usse_get(d->fprog), d->fprog, fh, fh == 0x95234519u ? 827 : 632));
	if (!eligible && !census) return;
	const char *cls = lc == 'p' ? "point" : lc == 's' ? "spot" : lc == 'l' ? "parallel" : "other";
	static uint64_t seq;
	static GfxBoundsJob *j;   /* the render thread's only, like bounds_cache */
	if (!j && !(j = gfx_bounds_job_new())) return;
	const int r = gfx_bounds_prepare(j, d);
	if (r == 1) {   /* (fetch_narrow: the eye-plane volume rules only for a fresh eligible run) */
		if (scene_entry && target_retains_extended_srgb(scene_entry) && codbod_lighting_surface(&scene_target) &&
		    codbod_lighting_roles_enabled() && d->count >= 6 && gfx_prim_tris(d->prim, d->count) &&
		    !d->viewport_disabled && d->viewport_set &&
		    fabsf(d->vp_xscale) >= 1 && fabsf(d->vp_xscale) <= 2048 &&
		    fabsf(d->vp_yscale) >= 1 && fabsf(d->vp_yscale) <= 2048 &&
		    fabsf(d->vp_xoff) <= 4096 && fabsf(d->vp_yoff) <= 4096)
			gfx_bounds_enable_volume(j);
		gfx_bounds_run(j);
	}
	float b[6];
	const int partial = gfx_bounds_is_partial(j);
	const int ok = r ? gfx_bounds_result(j, b) : 0;   /* (r == 0: j still holds the previous draw's, unread) */
	const char *verdict = "UNPROVEN";
	char bounds[64] = "- - - -", ext[64] = "- - - -";
	if (ok || partial) {   /* (fetch_apply's gate: a failed result is only usable as an eye-plane partial) */
		if (scissor_narrow == 2 && (!isfinite(b[0]) || !isfinite(b[1]) || !isfinite(b[2]) || !isfinite(b[3]))) return;
		float x[2], y[2];   /* fetch_apply's mapping and pad, mirrored line for line */
		for (int k = 0; k < 2; k++) {
			const float nx = b[k], ny = b[2 + k];
			if (d->viewport_set && d->viewport_disabled) { x[k] = nx; y[k] = ny; }
			else if (d->viewport_set) { x[k] = d->vp_xoff + d->vp_xscale * nx; y[k] = d->vp_yoff + d->vp_yscale * ny; }
			else { x[k] = (nx + 1) * 0.5f * (float)vw; y[k] = (1 - ny) * 0.5f * (float)scene_entry->height; }
		}
		const float fx0 = floorf(fminf(x[0], x[1])) - 1, fx1 = ceilf(fmaxf(x[0], x[1])) + 1, fy0 = floorf(fminf(y[0], y[1])) - 1, fy1 = ceilf(fmaxf(y[0], y[1])) + 1;
		if (scissor_narrow == 2 && !(fx0 >= -1e8f && fy0 >= -1e8f && fx1 <= 1e8f && fy1 <= 1e8f)) return;
		if (fx0 < fx1 && fy0 < fy1) {   /* not (a NaN) */
			const int x0 = fx0 > sx0 ? (int)fx0 : sx0, x1 = fx1 < sx1 ? (int)fx1 : sx1, y0 = fy0 > sy0 ? (int)fy0 : sy0, y1 = fy1 < sy1 ? (int)fy1 : sy1;
			if (census) snprintf(bounds, sizeof bounds, "%d %d %d %d", x0, y0, x1, y1);
			if (census) snprintf(ext, sizeof ext, "%.0f %.0f %.0f %.0f", fx0, fy0, fx1, fy1);
			verdict = partial ? "PARTIAL" :   /* an eye-plane partial is never a skip proof */
			          (x1 <= x0 || y1 <= y0) ? "OUTSIDE" :
			          fx0 <= sx0 && fx1 >= sx1 && fy0 <= sy0 && fy1 >= sy1 ? "FULL" : "PARTIAL";
			if (eligible && ok && !partial && x1 > x0 && y1 > y0) {   /* (the Phase-C box: valid result, not an eye-plane partial, non-empty; a FULL-cover box re-writes the same full scissor) */
				light_scissor_box[0] = x0; light_scissor_box[1] = y0; light_scissor_box[2] = x1; light_scissor_box[3] = y1;
				light_scissor_narrow = 1;
				if (scissor_narrow == 2 && (x0 > sx0 || x1 < sx1 || y0 > sy0 || y1 < sy1)) {
					static unsigned count;
					if (++count == 1 || count % 10000 == 0)
						fprintf(stderr, "point light boxes narrowed: %u\n", count);
				}
			}
		}
	}
	if (census) fprintf(stderr, "light bounds: frame %llu seq %llu fprog %#x vprog %#x class %s depth %u bounds %s ext %s vp %.1f/%.1f/%.1f/%.1f vset %u/%u scissor %d,%d-%d,%d verdict %s\n",
	        (unsigned long long)gpu_frame_no, (unsigned long long)++seq, fp, d->vprog, cls, d->depth_func, bounds, ext,
	        d->vp_xoff, d->vp_xscale, d->vp_yoff, d->vp_yscale, d->viewport_set, d->viewport_disabled,
	        sx0, sy0, sx1, sy1, verdict);
}

static void gfx_gpu_draw_raw(const GfxDraw *d, float xp_style) {
	if (flip_trace.geometry) { flip_trace.incoming++; flip_trace.indices += d->count; }
	{	/* OPT43-B: the unfiltered per-draw chokepoint census (RECOMP_DRAW_CENSUS=1, default OFF, print-only).
		 * The December-era RECOMP_LIGHT_TRACE site sits ~525 lines deeper, behind the early-exit gates
		 * and filtered to six fixed GUEST program addresses; it never fired live (the OPT43-A campaign,
		 * 9 runs, both adapters) -- the RECOMP_LIGHT_BOUNDS_CENSUS census in the next block moved up
		 * beside this one for the same reason (OPT43-C). This record is the FIRST thing the GPU backend's funnel
		 * does with a draw (gfx_dispatch.c emit_draw -> gfx_gpu_draw -> gfx_gpu_draw_impl -> here), so a class
		 * that no longer reaches the deeper site is visible here with its CONTENT hash (usse_program_hash),
		 * which survives the game's program-address moves between builds (get_pipeline's "programs by
		 * content" note). Bounds = the region-clip box the draw would take (the :9741 mapping, mirrored);
		 * the projected-bounds machinery stays with the lw-tag-filtered census (the relocated
		 * block below): per-draw CPU vertex programs over
		 * every draw are not a print-only-cost instrument. lw = the CoD light-program class by CONTENT hash,
		 * fragment char then vertex char ('-' = no match): point 0x95234519|0x3ffeffb3 vertex 0xaaefaa12,
		 * spot 0x61716b9a|0x94ac9c7c vertex 0x57ef8889, parallel 0xbc56c94d|0xc832af63 vertex 0x72d724de
		 * (the codbod_light_program classes). */
		static int census = -1; if (census < 0) { const char *v = getenv("RECOMP_DRAW_CENSUS"); census = v && !strcmp(v, "1"); }
		if (census) {
			static unsigned long long census_seq;
			if (!census_seq) fprintf(stderr, "draw census schema: 2 rgb=func/src/dst alpha=func/src/dst\n");
			uint32_t fh, vh;
			char fcls, vcls;
			gfx_draw_lw_tag(d, &fh, &vh, &fcls, &vcls);   /* (the shared tag computation, OPT43-D; the record bytes unchanged) */
			const uint32_t cvw = scene_target.width && scene_target.width <= scene_entry->width ? scene_target.width : scene_entry->width;
			int cx0 = 0, cy0 = 0, cx1 = (int)cvw, cy1 = (int)scene_entry->height;
			if (d->clip_mode == 0x80000000u) {   /* SCE_GXM_REGION_CLIP_OUTSIDE: the box, as :9741 narrows it */
				if ((int)d->clip_xmin > cx0) cx0 = (int)d->clip_xmin;
				if ((int)d->clip_ymin > cy0) cy0 = (int)d->clip_ymin;
				if ((int)d->clip_xmax + 1 < cx1) cx1 = (int)d->clip_xmax + 1;
				if ((int)d->clip_ymax + 1 < cy1) cy1 = (int)d->clip_ymax + 1;
				if (cx1 < cx0) cx1 = cx0; if (cy1 < cy0) cy1 = cy0;
			}
			fprintf(stderr, "draw census: frame %llu seq %llu vprog %#x fprog %#x fhash %08x vhash %08x lw %c%c count %u prim %u target %#x %ux%u kind %d tex0 %#x/%#x attr %u stride %u blend %d func %u mask %#x rgb %u/%u/%u alpha %u/%u/%u depth %u/%d clip %d,%d-%d,%d vp %.1f/%.1f/%.1f/%.1f vset %u/%u\n",
			        (unsigned long long)gpu_frame_no, ++census_seq, d->vprog, d->fprog, fh, vh, fcls, vcls,
			        d->count, d->prim, scene_entry->addr, (uint32_t)scene_entry->width, (uint32_t)scene_entry->height,
			        scene_entry->kind, d->tex[0].data, d->tex[0].format, d->nattr, d->nstream ? d->stride[0] : 0,
			        d->blend.present, (unsigned)d->blend.color_func, (unsigned)d->blend.mask,
			        (unsigned)d->blend.color_func, (unsigned)d->blend.color_src, (unsigned)d->blend.color_dst,
			        (unsigned)d->blend.alpha_func, (unsigned)d->blend.alpha_src, (unsigned)d->blend.alpha_dst,
			        d->depth_func, d->depth_write, cx0, cy0, cx1, cy1,
			        d->vp_xoff, d->vp_xscale, d->vp_yoff, d->vp_yscale, d->viewport_set, d->viewport_disabled);
		}
	}
	{	/* OPT43-C: the census's vw/scissor are gathered here -- the deep site received the
		 * :9817/:9830 locals; the entry computes the same values by the same mapping (the
		 * RECOMP_DRAW_CENSUS block above mirrors the identical region-clip narrowing), and
		 * light_bounds_census reads this same draw record. A CLIP_ALL draw (returned just
		 * below, never seen by the deep site) records as OUTSIDE: a true verdict, not a gap. */
		const uint32_t vw = scene_target.width && scene_target.width <= scene_entry->width ? scene_target.width : scene_entry->width;
		int sx0 = 0, sy0 = 0, sx1 = (int)vw, sy1 = (int)scene_entry->height;
		if (d->clip_mode == 0x80000000u) {   /* SCE_GXM_REGION_CLIP_OUTSIDE: the :9830 scissor narrowing */
			if ((int)d->clip_xmin > sx0) sx0 = (int)d->clip_xmin;
			if ((int)d->clip_ymin > sy0) sy0 = (int)d->clip_ymin;
			if ((int)d->clip_xmax + 1 < sx1) sx1 = (int)d->clip_xmax + 1;
			if ((int)d->clip_ymax + 1 < sy1) sy1 = (int)d->clip_ymax + 1;
			if (sx1 < sx0) sx1 = sx0; if (sy1 < sy0) sy1 = sy0;
		}
		light_bounds_census(d, vw, sx0, sy0, sx1, sy1);
	}
	if (codbod_hide_muzzle_flash(d)) {
		combat_effect_drawn = 1;
		return;
	}
	if (codbod_tracer_draw(d)) {
		combat_effect_drawn = 1;
		const int mode = tracer_mode();
		if (mode == TRACER_HIDE || (mode == TRACER_LOCAL && !codbod_local_tracer(d))) return;
		if (mode == TRACER_LOCAL) {
			static int reported;
			if (!reported) {
				reported = 1;
				fprintf(stderr, "CoD local tracer: bounded guest draw active\n");
			}
		}
	}
	disp_note(DISP_DRAWS);
	if (trace_sync()) {
		fprintf(stderr, "gpu trace: state frame %llu draw %u vp %#x fp %#x target %#x count %u scale %ux%u "
		                "blend %d mask %#x rgb %u/%u/%u alpha %u/%u/%u depth %u/%d stencil %u/%u\n",
		        (unsigned long long)gpu_frame_no, n_gpu_draws, d->vprog, d->fprog, scene_entry->addr, d->count,
		        (unsigned)scene_sx, (unsigned)scene_sy, d->blend.present, (unsigned)d->blend.mask,
		        (unsigned)d->blend.color_func, (unsigned)d->blend.color_src, (unsigned)d->blend.color_dst,
		        (unsigned)d->blend.alpha_func, (unsigned)d->blend.alpha_src, (unsigned)d->blend.alpha_dst,
		        d->depth_func, d->depth_write, (unsigned)d->stencil_func, (unsigned)d->stencil_ref);
	}
	if (ao_scene) ao_note_draw(d);   /* the main scene's camera, for its ambient occlusion */
	if (d->clip_mode == 0x40000000u) return;   /* SCE_GXM_REGION_CLIP_ALL: nothing drawn (gfx_soft.c's record_tri agrees); scene_first_draw untouched so the next real draw still clears if it's the scene's first */
	/* SCE_GXM_PRIMITIVE_POINTS: point sprites, expanded to quads on the CPU by gfx_soft.c's
	 * render_points_interp (the pipelines here are triangle lists; a few dozen sprites per prompt).
	 * Uncharted's swipe prompts draw this way into a widget-sized target (see gfx_soft.c) */
	g_points_draw = 0;
	if (gfx_prim_kind(d->prim) == GFX_PRIM_POINTS) {   /* RECOMP_GPU_NO_POINTS=1 drops them instead: the A/B of what the fallback costs (the target comes down and goes back up around each point draw) */
		static int no_points = -1, soft_points = -1; if (no_points < 0) { no_points = getenv("RECOMP_GPU_NO_POINTS") != 0; soft_points = getenv("RECOMP_GPU_SOFT_POINTS") != 0; }
		if (no_points) return;
		if (soft_points) { soft_fallback(d, "point sprites"); return; }   /* RECOMP_GPU_SOFT_POINTS=1: the software path's sprites, as before */
		g_points_draw = 1;   /* on the GPU: six vertices a point, the corner offsets in the vertex shader (usse_spirv_set_points) */
	}
	/* SCE_GXM_PRIMITIVE_LINES: a quad each (gfx.h's gfx_line_offset), six records a line and each moved across it by the
	 * vertex shader. RECOMP_GPU_NO_LINES=1 drops them, as both backends did before 2026-11 */
	g_lines_draw = 0;
	if (gfx_prim_kind(d->prim) == GFX_PRIM_LINES) {
		static int no_lines = -1; if (no_lines < 0) no_lines = getenv("RECOMP_GPU_NO_LINES") != 0;
		if (no_lines) return;
		g_lines_draw = 1;
	}
	uint64_t td0 = us_now(), tf0 = t_flush;
	const UsseProgram *vp = usse_get(d->vprog), *fp = usse_get(d->fprog);
	const UsseVertexLayout *vl = usse_vertex_layout(vp);
	const UsseFragLayout *fl = usse_fragment_layout(fp);
	if (codbod_compare_shadow_caster(d, vp, fp)) return;

	/* secondary programs run on the CPU regardless of backend (see usse_spirv.h): this resolves
	 * dependent-sampler texture-unit assignment too, which the translator needs up front */
	UsseDraw vdraw, fdraw;   /* (usse_setup_registers clears both whole) */
	sync_draw_reads(d, 0, fp);   /* (the SA words below, the vertex streams the rings copy) */
	usse_setup_registers(vp, &vdraw, d->vuniforms, d->vubuf);
	usse_setup_registers(fp, &fdraw, d->funiforms, d->fubuf);
	GfxDraw sun_draw;
	if (codbod_bridge_sun(&d, &sun_draw, &fp, &fdraw)) return;
	if (d == &sun_draw) fl = usse_fragment_layout(fp);
	if (codbod_grade_draw(d, vp, fp)) {
		const uint32_t guest_exposure = fdraw.sa[0].u, guest_average = fdraw.sa[3].u;
		codbod_stabilize_exposure(&fdraw);
		codbod_calibrate_airbase(d, &fdraw);
		codbod_grade_trace(&fdraw, guest_exposure, guest_average);
	}
	codbod_reference_parallel_light(d, vp, fp, &fdraw);
	UsseInst scratch;   /* (2 KB cleared for each program with a secondary program to run: most have none) */
	if (usse_has_secondary(vp)) { memset(&scratch, 0, sizeof scratch); usse_run_secondary(vp, &scratch, &vdraw); }
	if (usse_has_secondary(fp)) { memset(&scratch, 0, sizeof scratch); usse_run_secondary(fp, &scratch, &fdraw); }
	const int forward_ldst = usse_spirv_codbod_forward_ldst(fp);
	const uint32_t forward_literal = fdraw.sa[121].u;
	uint16_t forward_limit = 0;
	if (forward_ldst) {
		const uint32_t base = d->funiforms;
		const char *field = NULL;
		uint32_t actual = 0;
		if (!base || (base & 3) || base > UINT32_MAX - CODBOD_FORWARD_CASCADE_END) {
			field = "uniform-address"; actual = base;
		} else if (fdraw.sa[114].u != base + CODBOD_FORWARD_DEFAULT_BASE) {
			field = "uniform-offset"; actual = fdraw.sa[114].u - base;
		} else if (fdraw.sa[122].u) {
			field = "descriptor-base"; actual = fdraw.sa[122].u;
		} else if (!forward_literal || forward_literal > UINT32_MAX - 24) {
			field = "literal-address"; actual = forward_literal;
		} else if (!codbod_forward_cascade_limit_valid(forward_limit = RD16(base + CODBOD_FORWARD_CASCADE_LIMIT))) {
			field = "cascade-limit"; actual = forward_limit;
		} else if ((actual = RD32(forward_literal + 12)) != 0x0000bc00u) {
			field = "shadow-literal";
		} else if ((actual = RD32(forward_literal + 20)) != 0x3f800000u) {
			field = "scale-literal";
		}
		if (field) {
			if (swfall_on()) {
				static uint64_t reported = UINT64_MAX;
				if (reported != gpu_frame_no) {
					reported = gpu_frame_no;
					fprintf(stderr, "CoD forward-light LDST guard: frame %llu fprog %#x field %s actual %#x\n",
					        (unsigned long long)(gpu_frame_no + 1), d->fprog, field, actual);
				}
			}
			soft_fallback(d, "CoD forward-light LDST input outside verified layout");
			return;
		}
	}

	uint32_t sa_for_smp[256]; for (int i = 0; i < 256; i++) sa_for_smp[i] = fdraw.sa_unit[i] ? fdraw.sa_unit[i] - 1u : fdraw.sa[i].u;   /* a dependent sampler's unit (UsseDraw.sa_unit; its SA words stay 0) */
	uint32_t cube_mask = 0; for (int i = 0; i < 16; i++) if (d->tex[i].data && ((d->tex[i].u_mode >> 4) & 3) == 3) cube_mask |= 1u << i;
	/* the vertex program's own (GfxDraw.vtex; its dependent units from vdraw's table, as the fragment's) */
	uint32_t vsa_for_smp[256]; for (int i = 0; i < 256; i++) vsa_for_smp[i] = vdraw.sa_unit[i] ? vdraw.sa_unit[i] - 1u : vdraw.sa[i].u;
	uint32_t vcube_mask = 0; for (int i = 0; i < 16; i++) if (d->vtex[i].data && ((d->vtex[i].u_mode >> 4) & 3) == 3) vcube_mask |= 1u << i;
	/* cube maps: uploaded as 6-layer 2D arrays and face-selected in the shader (a real cube texture
	 * sampled as unbound -- solid magenta -- on Metal); RECOMP_GPU_NO_CUBE=1 sends such draws to the
	 * software path instead */
	static int gpu_cube = -1; if (gpu_cube < 0) gpu_cube = getenv("RECOMP_GPU_NO_CUBE") == 0;
	if ((cube_mask || vcube_mask) && !gpu_cube) { soft_fallback(d, "cube map texture"); return; }
	/* FRAGCOLOR_USED: the program starts from the framebuffer's colour at its pixel (the hardware's
	 * programmable blending): the translator reads it from tile memory (fetch mode 2, Metal: nothing
	 * to do here) or fetches it from a copy of the colour target taken just before the draw (mode 1,
	 * below; see fetch_mode); RECOMP_GPU_NO_FETCH=1 sends such draws to the software path instead.
	 * (In mode 1 two triangles of one draw covering a pixel both read the pre-draw colour; the hardware
	 * and mode 2 read the first's result -- convex light volumes and full-screen passes don't overlap
	 * themselves.) */
	static int gpu_fetch = -1; if (gpu_fetch < 0) gpu_fetch = getenv("RECOMP_GPU_NO_FETCH") == 0;
	if (fl && fl->frag_color_used && !gpu_fetch) { soft_fallback(d, "framebuffer colour (FRAGCOLOR)"); return; }
	if (scene_entry->kind == TK_F16 && usse_frag_raw_color(fl)) raw_target_note(scene_entry, d->fprog);
	/* a raw-word target holds words, not colours: nothing to blend with or read back as one. A draw that writes colours
	 * into it (Need for Speed's blends) makes it RGBA16F again from its next scene; one that reads the words and writes
	 * words back doesn't: Resistance's G-buffer decals (fragment 0x17205de0, the framebuffer's words through bitwise ops)
	 * turned its G-buffer RGBA16F for good, and every colour word that reads as a NaN came back as 0x7E00 (green specks) */
	if (scene_entry->kind == TK_RAW && ((fl && fl->frag_color_used) || (d->blend.present && (d->blend.color_func || d->blend.alpha_func)))) {
		const int blended = d->blend.present && (d->blend.color_func || d->blend.alpha_func);
		if (!usse_frag_raw_color(fl)) float_target_note(scene_entry, d->fprog);
		else if (blended && (!fl || !fl->frag_color_used) && raw_blend_gpu()) raw_target_blend_pin(scene_entry, d->fprog);   /* (RECOMP_GPU_RAW_BLEND: RGBA16F from its next scene, GPU blend, no more round trips) */
		else if (usse_frag_raw_color(fl) && fl && fl->frag_color_used && raw_fetch_gpu()) {
			static uint32_t told[16]; static int ntold; int seen = 0;
			for (int i = 0; i < ntold; i++) if (told[i] == d->fprog) seen = 1;
			if (!seen && ntold < 16) { told[ntold++] = d->fprog; fprintf(stderr, "    gpu: raw-word draw %#x reads the framebuffer copy (fetch mode 5)\n", d->fprog); }
		}
		else { soft_fallback(d, "a blend into a raw-word target"); return; }   /* (this draw only: the target's format cannot change inside a scene) */
	}
	__atomic_add_fetch(&n_gpu_draws, 1, __ATOMIC_RELAXED); n_gpu_indices += d->count;
	t_setup += us_now() - td0;
	uint64_t tsh0 = us_now();
	/* render scale > 1: the units that read a GPU render target's bytes at another texel size,
	 * point-sampled (usse_spirv.c's snap_fetch: their reads at the 1x pixel centre) */
	uint32_t snap_mask = 0;
	static int no_snapfetch = -1; if (no_snapfetch < 0) no_snapfetch = getenv("RECOMP_GPU_NO_SNAPFETCH") != 0;   /* INSTR-38 probe S4: the spot light's three units read three different-geometry buffers; snap_fetch's block scale may mis-map them at render scale 2 */
	if (any_scaled() && !no_snapfetch) for (int i = 0; i < 16; i++) {
		const GfxTexture *tx = &d->tex[i]; uint32_t tb;
		if (!tx->data || (cube_mask >> i & 1) || tx->min_filter || tx->mag_filter || !(tb = (uint32_t)gfx_texture_bpp(tx))) continue;
		for (int k = 0; k < ntargets; k++) {
			TargetEntry *te = &targets[k]; if (!te->color || !TSCALED(te)) continue;   /* (a target at 1x: its texels are the bytes' size) */
			if (tx->data < te->addr) continue;
			GfxTarget tg = target_entry_as_gfx(te); uint32_t bpp = (uint32_t)gfx_target_bpp(&tg);
			if (tx->data < te->addr + bpp * te->width * te->height && bpp != tb) {
                snap_mask |= 1u << i;
                /* The upper half of the same shader key identifies
                 * two-word views of the fractional 720x408 G-buffer. */
                if ((cod_fract(te->sx) || cod_fract(te->sy)) && te->kind==TK_RAW &&
                    te->width==1024 && te->height==408 && tx->width==1440 && tx->height==408 && bpp==8 && tb==4)
                    snap_mask |= 1u << (16+i);
                break;
            }
		}
	}
	GfxVertexPacker pk;
	VfPlan plan; vf_plan(d, vl, usse_program_pa_words(vp), &plan, &pk);   /* the vertex data path (above) picks the vertex shader variant */
	ShaderEntry *vs = get_shader(d->vprog, vp, 0, vl, 0, vsa_for_smp, -1, vcube_mask, 0, plan.gpu ? &plan.vf : 0, plan.hash);
	if (plan.gpu && (!vs || (!shader_pending(vs) && !vs->ok))) { plan.gpu = 0; vs = get_shader(d->vprog, vp, 0, vl, 0, vsa_for_smp, -1, vcube_mask, 0, 0, 0); }   /* (a layout the fetch prologue refused: the packer's variant, as before) */
	/* fetch mode 1 (no framebuffer read: Vulkan) and a FRAGCOLOR program whose use of the colour it reads is a
	 * blend the blend unit can do (usse_fragment_fb_blend -- Uncharted's deferred lights add into the HDR target,
	 * its particles alpha-blend into it in the shader): that variant and blend, instead of a copy of the whole
	 * target before the draw. A float target only (an 8-bit one clamps the source before blending, the Vita
	 * clamps the result) and no GXM blend of the draw's own. The Vita rounds each result to the target's format
	 * (U2F10F10F10's 5-bit mantissas), the blend unit keeps F16 between draws: a little more precise.
	 * RECOMP_GPU_NO_ADDITIVE=1: the copies. */
	static int no_additive = -1; if (no_additive < 0) no_additive = getenv("RECOMP_GPU_NO_ADDITIVE") != 0;
	g_fzero_draw = fl && fl->frag_color_used && fetch_mode() == 1 && !no_additive && (scene_entry->kind == TK_F16 || scene_entry->kind == TK_HDR10)
	               && !target_retains_extended_srgb(scene_entry)
	               && !(d->blend.present && (d->blend.color_func || d->blend.alpha_func)) ? usse_fragment_fb_blend(fp) : 0;
	if (g_fzero_draw) {
		static uint32_t told[64]; static int ntold; uint32_t h = usse_program_hash(fp); int seen = 0;
		static const char *what[5] = { "", "adds to it: ONE/ONE", "adds to it, alpha replaced: ONE/ONE, alpha ONE/ZERO", "blends over it, alpha kept: ONE/ONE_MINUS_SRC_ALPHA", "blends over it: ONE/ONE_MINUS_SRC_ALPHA" };
		for (int i = 0; i < ntold; i++) if (told[i] == h) seen = 1;
		if (!seen && ntold < 64) { told[ntold++] = h; fprintf(stderr, "    gpu: fragment %#x reads the framebuffer and %s blending, no copy\n", d->fprog, what[g_fzero_draw]); }
	}
	/* an F32F32 surface given more half floats than it has channels: their words stored as they are (usse_spirv.c kind 6) */
	const int fkind = scene_entry->kind == TK_F32 && (scene_entry->format & 0xf1800000u) == 0x11000000u && fl && fl->color_type == 5 /* TY_F16 */ && fl->color_comps > 2 ? 6 : scene_entry->kind;
	ShaderEntry *fs = get_shader(d->fprog, fp, vp, vl, fl, sa_for_smp, fkind, cube_mask, snap_mask, 0, 0);
	{	/* RECOMP_GXM_PATCHER_LOG=1: each fragment program's first draw, against when the game's shader patcher made it (hooks.c gxm_fp_create) */
		static int on = -1; if (on < 0) on = getenv("RECOMP_GXM_PATCHER_LOG") != 0;
		if (on) { static uint32_t seen[4096]; static int ns; int k = 0; for (; k < ns && seen[k] != d->fprog; k++) {}
			if (k == ns) { extern uint64_t display_frames(void); if (ns < 4096) seen[ns++] = d->fprog; fprintf(stderr, "    gpu: first draw of fragment gxp %#x frame %llu\n", d->fprog, (unsigned long long)display_frames()); } }
	}
	if (g_fzero_draw) n_batch_additive++;
	g_fzero_draw = 0;
	t_shader += us_now() - tsh0;
	{	/* RECOMP_GPU_FORCE_SKIP=n[,n...]: those draws (1-based over every draw this backend is handed: a replay's numbering)
		 * skipped as if their shader or pipeline were still being built, where skip_lossless allows it -- the async skip on
		 * demand, for a replay (whose builds are synchronous) of what only a live session's timing does */
		static uint32_t nd; nd++;
		static const char *fsk = (const char *)1; if (fsk == (const char *)1) fsk = getenv("RECOMP_GPU_FORCE_SKIP");
		if (fsk) for (const char *p = fsk; *p; ) { char *e; unsigned long v = strtoul(p, &e, 10); if (e == p) break;
			if (v == nd && skip_lossless()) { async_skip(d, "RECOMP_GPU_FORCE_SKIP"); fprintf(stderr, "    gpu: draw %u skipped (forced)\n", nd); return; }
			p = *e == ',' ? e + 1 : e; }
	}
	if (shader_pending(vs) || shader_pending(fs)) {   /* (gpu_async) */
		if (skip_lossless()) { async_skip(d, "a shader is being built"); return; }
		if (!gpu_overlap()) { if (vs) build_wait(&vs->pending); if (fs) build_wait(&fs->pending); }   /* (gpu_overlap: the flush waits) */
	}
	if (!vs || !fs || (!shader_pending(vs) && !vs->ok) || (!shader_pending(fs) && !fs->ok)) { soft_fallback(d, "program not translated"); return; }   /* translator doesn't cover this pair yet */
	/* the pipeline, before anything below touches the rings or the targets: a draw whose pipeline is still being built is skipped whole */
	/* ds_format 0 (an old capture, or a surface we never saw ourselves): both planes present, as before */
	int ds_depth_ok = !scene_target.ds_data || (scene_target.ds_format & 0x00044000u) != 0;
	int ds_stencil_ok = !scene_target.ds_data || (scene_target.ds_format & 0x00022000u) != 0;
	/* SceGxmCullMode against the NDC winding (gfx_soft.c's record_tri: CW culls a negative NDC
	 * area, CCW a positive one). SDL_GPU's front face is in its NDC too (y up, as Metal evaluates
	 * it; its Vulkan backend flips the viewport and the winding itself), and the game's clip
	 * position goes to gl_Position untouched, so CW is simply the back face of a CCW-front
	 * pipeline, whatever the viewport does with y. Checked on Unit 13's frame 1200: the other
	 * convention culls the full-screen ambient pass entirely. RECOMP_GPU_CULL_SWAP=1: that other
	 * convention, for diagnosis. */
	static int swap = -1; if (swap < 0) swap = getenv("RECOMP_GPU_CULL_SWAP") != 0;
	int cull_sdl = g_points_draw || g_lines_draw ? SDL_GPU_CULLMODE_NONE : d->cull == 1 ? (swap ? SDL_GPU_CULLMODE_FRONT : SDL_GPU_CULLMODE_BACK)
	             : d->cull == 2 ? (swap ? SDL_GPU_CULLMODE_BACK : SDL_GPU_CULLMODE_FRONT) : SDL_GPU_CULLMODE_NONE;
	uint64_t tp0 = us_now();
	PipeEntry *pipe = get_pipeline(d, vs, fs, scene_target.depth != 0, scene_entry->kind, ds_depth_ok, ds_stencil_ok, cull_sdl, -1, 0);
	t_pipe += us_now() - tp0;
	if (pipeline_pending(pipe)) {
		if (skip_lossless()) { async_skip(d, "its pipeline is being built"); return; }
		if (!gpu_overlap()) build_wait(&pipe->pending);   /* (gpu_overlap: recorded pending, the flush waits) */
	}
	if (!pipe || (!pipeline_pending(pipe) && !pipe->pipe)) { soft_fallback(d, "no pipeline"); return; }
	/* a fragment program's LDST windows (usse_spirv.c's emit_ldst_target): each pointer (+4: the load's own offset) inside
	 * a GPU colour target -- F16F16F16F16 or 8-bit RGBA, never the scene's own -- whose texture the shader fetches from.
	 * Killzone's quarter-res pass reads its HDR scene so: through guest memory that was a 4 MB download a frame. */
	TargetEntry *ldst_te[8] = {0}; uint32_t ldst_win[8][4]; memset(ldst_win, 0, sizeof ldst_win);
	for (int k = 0; k < fs->nldst && k < 8; k++) {
		uint32_t ptr = fdraw.sa[fs->ldst_sa[k] & 255].u + 4; TargetEntry *te = 0; uint32_t bpp = 0;
		for (int ti = 0; ti < ntargets; ti++) {
			TargetEntry *x = &targets[ti]; if (!x->color || (x->kind != TK_F16 && x->kind != TK_U8)) continue;
			GfxTarget tg = target_entry_as_gfx(x); uint32_t b = (uint32_t)gfx_target_bpp(&tg);
			if (ptr >= x->addr && ptr < x->addr + b * x->width * x->height && (!te || x->gen > te->gen)) { te = x; bpp = b; }
		}
		if (!te || te == scene_entry || !((te->kind == TK_F16 && bpp == 8) || (te->kind == TK_U8 && bpp == 4))) { soft_fallback(d, "fragment LDST outside a GPU colour target"); return; }
		ldst_te[k] = te;
		ldst_win[k][0] = te->addr; ldst_win[k][1] = bpp * te->width * te->height; ldst_win[k][2] = bpp * te->width;
        /* The LDST window knows its own surface. A sampler elsewhere in the
         * draw can use an unrelated grid. The only two formats allowed above
         * are half4 and u8x4. Encode that bit and the per-axis numerators. */
        ldst_win[k][3] = (te->kind == TK_F16 ? 1u : 0u) | (TSX(te,COD_X)<<1) | (TSY(te,COD_Y)<<16);
	}
	for (int k = 0; k < fs->nldst && k < 8; k++) target_sync_for_gpu(ldst_te[k]);   /* (its newest bytes may be in guest memory: a software draw) */
	/* guest memory newer than the scene's target (a software draw; in a replay, a memory record
	 * restored over it -- ~20 ms of Unit 13's frame 757 replay, which the live game doesn't have) */
	{ uint64_t ts0 = us_now(), tf1 = t_flush; target_sync_for_gpu(scene_entry); t_scene_sync += us_now() - ts0 - (t_flush - tf1); }

	/* RECOMP_GFX_CHECK=1: snapshot guest memory (the agreed-upon pre-draw state, just synced
	 * above) in the target's own raw format, so the comparison below can run the software path
	 * on an exact copy of what the GPU is about to draw onto, then diff the two results. */
	uint8_t *check_pre = 0; uint32_t check_pre_bytes = 0;
	if (gfx_check_on() && scene_entry->addr) {
		GfxTarget gt = target_entry_as_gfx(scene_entry);
		check_pre_bytes = (uint32_t)gfx_target_bpp(&gt) * scene_entry->width * scene_entry->height;
		check_pre = malloc(check_pre_bytes);
		target_sync_for_cpu(scene_entry);   /* the GPU texture is the current state; guest memory may be draws behind */
		memcpy(check_pre, G(scene_entry->addr), check_pre_bytes);
	}

	/* the draw's vertices and indices into the rings (one persistent storage buffer and its transfer buffer
	 * each; a fresh pair per draw cost 49 ms of a 206 ms frame). GPU-side fetch (vf_plan, the default): the
	 * raw streams of the index range [lo, hi], one memcpy each, and the game's own indices verbatim
	 * (16-bit as 16-bit; a strip or fan expanded into a 32-bit list by gfx.h's gfx_prim_tri, in the order of
	 * gfx_soft.c's render_interp) -- gl_VertexIndex is the vertex's own index, first_vertex 0, the shader
	 * subtracts lo (UsseDrawUniforms.vfetch) to find its record in each stream's copy. CPU packer (the plan
	 * declined, or RECOMP_GPU_CPU_VFETCH=1): one PA record per vertex of [lo, hi] packed exactly like
	 * gfx_soft.c's fetch_interp (gfx_vertex_pack), pa_words each, the triangles as 32-bit indices rebased by
	 * lo, the draw starting at its first record (gl_VertexIndex counts from first_vertex); a sparse range
	 * (more records than indices) packs one record per index instead. */
	uint32_t ntri = plan.ntri, pos[3];
	if (!ntri) { free(check_pre); return; }
	uint64_t tv0 = us_now();
	uint32_t npa = (uint32_t)vs->pa_words, nverts, need_words;
	const uint32_t rec = npa + (g_lines_draw ? 2 : 0);   /* a record's words: a line's carry its offset after the program's */
	uint32_t lo = plan.lo, hi = plan.hi, nuniq = hi - lo + 1, nidx = plan.nidx, nrec = 0;
	int kind = gfx_prim_kind(d->prim), indexed, isize = 4;   /* isize: the index ring's element size for this draw */
	if (plan.gpu) { indexed = 1; need_words = plan.words; if (!d->index_format && (kind == GFX_PRIM_TRIANGLES || kind == GFX_PRIM_EDGES)) isize = 2; }
	else { indexed = !g_points_draw && !g_lines_draw && nuniq <= nidx && nidx <= IRING_WORDS && !no_indexed(); nrec = indexed ? nuniq : nidx; need_words = nrec * rec; }
	uint32_t iwords = indexed ? (isize == 2 ? (nidx + 1) / 2 : nidx) : 0;   /* the index ring words this draw takes: 16-bit indices two to a word, every draw's region word-aligned */
	if (indexed && !reserve_stream(1, iwords)) {
		if (plan.gpu) { free(check_pre); soft_fallback(d, "no index ring"); return; }
		indexed = 0; iwords = 0; nrec = nidx; need_words = nrec * rec;
	}
	if (!reserve_stream(0, need_words)) { free(check_pre); soft_fallback(d, "no vertex ring"); return; }
	if (!plan.gpu) { uint32_t al = g_points_draw ? 6 * npa : rec; vring_pos = (vring_pos + al - 1) / al * al; }   /* records of this width start at a multiple of it (point sprites: of six of them, gl_VertexIndex % 6 is the corner) */
	/* the GPU may still read the ring's start: wait (once per wrap; the ring holds several frames) --
	 * after submitting the pending draws, whose records are where the ring ends (an idle wait doesn't
	 * cover work not yet submitted, and their batch's one upload must not span the wrap) */
	if (vring_pos + need_words > vring_capacity) { batch_flush("ring wrap"); ring_check(!batch.n && !batch.nev && !batch_flushing, "wrap"); vring_pos = 0; vring_lap++; n_vring_wraps++; ring_wait_region(0, 0, need_words, 1); }
	else ring_wait_region(0, vring_pos, need_words, 0);
	if (indexed) {
		if (iring_pos + iwords > iring_capacity) { batch_flush("ring wrap"); ring_check(!batch.n && !batch.nev && !batch_flushing, "wrap"); iring_pos = 0; iring_lap++; n_vring_wraps++; ring_wait_region(1, 0, iwords, 1); }
		else ring_wait_region(1, iring_pos, iwords, 0);
	}
	uint64_t tm0 = us_now();
	/* One map per recorded batch. All regions are fence-checked above,
	 * and both buffers are unmapped before recording any GPU copies. */
	if (!vertex_map) vertex_map = SDL_MapGPUTransferBuffer(gpu(), vring_xfer, false);
	if (indexed && !index_map) index_map = SDL_MapGPUTransferBuffer(gpu(), iring_xfer, false);
	if (!vertex_map || (indexed && !index_map)) {
		finish_stream_uploads();
		free(check_pre); soft_fallback(d, "stream mapping failed"); return;
	}
	uint32_t first_vertex = plan.gpu ? 0 : vring_pos / rec, *vmap = vertex_map + vring_pos, *vp_out = vmap;
	t_map += us_now() - tm0;
	uint32_t iring_off = 0, vf_stream_w[16] = {0};   /* vf_stream_w: each stream copy's ring word offset (UsseDrawUniforms.stream) */
	if (plan.gpu) {
		uint32_t w = vring_pos;
		for (int m = 0; m < plan.nst; m++) { memcpy(vmap + (w - vring_pos), G(plan.st[m].src), plan.st[m].bytes); vf_stream_w[plan.st[m].s] = w; w += (plan.st[m].bytes + 3) / 4 + 1; }
		uint32_t *imap = index_map + iring_pos;
		if (kind == GFX_PRIM_TRIANGLES || kind == GFX_PRIM_EDGES) memcpy(imap, G(d->indices), (size_t)isize * nidx);
		else { uint32_t *ip = imap; for (uint32_t t = 0; t < ntri; t++) { gfx_prim_tri(d->prim, t, pos); for (int k = 0; k < 3; k++) *ip++ = index_at(d, pos[k]); } }
		iring_off = iring_pos * 4; iring_pos += iwords;
	} else {
		if (pk.d != d || pk.vl != vl || pk.npa != (int)npa)
			gfx_vertex_packer_init(&pk, d, vl, (int)npa);
		if (indexed) {
			for (uint32_t v = lo; v <= hi; v++, vp_out += npa) gfx_vertex_pack(&pk, v, vp_out);
			uint32_t *imap = index_map + iring_pos, *ip = imap;
			for (uint32_t t = 0; t < ntri; t++) { gfx_prim_tri(d->prim, t, pos); for (int k = 0; k < 3; k++) *ip++ = index_at(d, pos[k]) - lo; }
			iring_off = iring_pos * 4; iring_pos += iwords;
		} else if (g_points_draw) {   /* each point's record six times: the vertex shader takes its corner from gl_VertexIndex % 6 */
			for (uint32_t i = 0; i < d->count; i++) { gfx_vertex_pack(&pk, index_at(d, i), vp_out); for (int k = 1; k < 6; k++) memcpy(vp_out + (size_t)k * npa, vp_out, 4u * npa); vp_out += 6 * npa; }
		} else if (g_lines_draw) {   /* each line's two triangles, six records (a-, a+, b-, a+, b+, b-): its endpoint's record and after it the
			 * corner's offset across the line in target pixels. Which way the line runs on screen takes both endpoints'
			 * positions: the vertex program runs here for them (gfx_soft.c), on a copy of the draw's registers */
			static UsseDraw lvd; lvd = vdraw;
			float kx, ky; gfx_line_pixels(d, scene_target.width, scene_target.height, &kx, &ky);
			static const float side[6] = { -1, 1, -1, 1, 1, -1 };
			for (uint32_t i = 0; i + 1 < d->count; i += 2, vp_out += 6 * rec) {
				uint32_t *a = vp_out, *b = vp_out + 2 * rec;
				gfx_vertex_pack(&pk, index_at(d, i), a); gfx_vertex_pack(&pk, index_at(d, i + 1), b);
				float pa[4], pb[4], ox = 0, oy = 0;
				if (gfx_vertex_position(vp, &lvd, d->vtex, a, (int)npa, pa) && gfx_vertex_position(vp, &lvd, d->vtex, b, (int)npa, pb) && pa[3] > 0 && pb[3] > 0)
					gfx_line_offset(d, (pb[0] / pb[3] - pa[0] / pa[3]) * kx, (pb[1] / pb[3] - pa[1] / pa[3]) * ky, &ox, &oy);
				else {   /* (the program beyond the interpreter, or an endpoint behind the eye: taken as running across) */
					gfx_line_offset(d, 1, 0, &ox, &oy);
					static int said; if (!said++) fprintf(stderr, "    gpu: a line drawn without its endpoints' positions (vertex program %#x beyond the interpreter, or behind the eye): widened as a horizontal one\n", d->vprog);
				}
				memcpy(vp_out + rec, a, 4u * npa); memcpy(vp_out + 3 * rec, a, 4u * npa); memcpy(vp_out + 4 * rec, b, 4u * npa); memcpy(vp_out + 5 * rec, b, 4u * npa);
				for (int k = 0; k < 6; k++) { float o[2] = { side[k] * ox, side[k] * oy }; memcpy(vp_out + (size_t)k * rec + npa, o, sizeof o); }
			}
		} else {
			for (uint32_t t = 0; t < ntri; t++) { gfx_prim_tri(d->prim, t, pos); for (int k = 0; k < 3; k++, vp_out += npa) gfx_vertex_pack(&pk, index_at(d, pos[k]), vp_out); }
		}
	}
	uint32_t vring_off = vring_pos * 4; vring_pos += need_words;
	nverts = nidx;
	t_vfetch += us_now() - tv0; if (us_now() - tv0 > t_vfetch_max) t_vfetch_max = us_now() - tv0;


	/* the vertex records' bytes (160 words/vertex at most, matching usse_spirv.c's StorageBuffer layout) go up with the batch */
	uint64_t tvb0 = us_now();
	uint32_t vbytes = need_words * 4;

	/* the motion pass (mv_on): whether this draw takes part, decided before its windows go into the ring, the previous
	 * frame's SA of it (mv_match), and its previous windows (M2: mv_win_snap's), placed below beside this frame's */
	/* a deferred renderer's surfaces drawn after its lighting, on the lit image (Uncharted's windscreens: unblended, depth
	 * tested, no depth write; the shader writes the glass's whole colour) take part too, into the main target's vectors:
	 * without them FSR moved the glass with what's behind it, and the reactive mask then left it the raw jittered frame,
	 * which shimmered. A real depth comparison only (the motion pass tests "or equal"), and no full-screen quad (its zero
	 * motion would cover the scene's) */
	const int lit_after = (const void *)scene_entry == mv_lit && mv_lit != mv_main_entry && mv_lit_index >= 1 && mv_main_entry && d->count > 6
	                      && (d->depth_func == 1 || d->depth_func == 3 || d->depth_func == 4 || d->depth_func == 6);   /* (GXM LESS, LESS_EQUAL, GREATER, GREATER_EQUAL) */
	const int mv_want = mv_scene && (pipe->depth_write || lit_after) && pipe->has_depth && pipe->depth_ok && !fs->fzero && !g_points_draw && !g_lines_draw && !(d->blend.present && (d->blend.color_func || d->blend.alpha_func));
	const uint32_t *mv_psa = 0; uint32_t mv_pwin[8][4]; int mv_npwin = 0; const uint8_t *mv_psrc[8];
	if (mv_want) {
		uint32_t csa[256]; for (int i = 0; i < 256; i++) csa[i] = vdraw.sa[i].u;
		mv_sib_fresh = 0; mv_psa = mv_match(d, csa, vs->nldst);
		for (int k = 0; mv_psa && k < vs->nldst && k < 8; k++) {   /* every window's snapshot, or none of them */
			mv_psrc[k] = mv_win_find(mv_cur ^ 1, mv_psa[vs->ldst_sa[k] & 255]);
			if (!mv_psrc[k]) { mv_npwin = 0; break; }
			mv_npwin++;
		}
	}
	/* the LDST windows (see usse_spirv.c's emit_ldst): USSE_LDST_WINDOW bytes of guest memory from
	 * each distinct pointer the vertex program's SA words hold, as storage buffer 1 */
	uint32_t win[8][4]; int nwin = 0;
	for (int k = 0; k < vs->nldst; k++) {
		uint32_t b = vdraw.sa[vs->ldst_sa[k] & 255].u, j;
		for (j = 0; j < (uint32_t)nwin && win[j][0] != b; j++);
		if (j < (uint32_t)nwin || !b || b > 0xFFFFFFFFu - USSE_LDST_WINDOW) continue;
		win[nwin][0] = b; win[nwin][1] = USSE_LDST_WINDOW; win[nwin][2] = (uint32_t)nwin * (USSE_LDST_WINDOW / 4); win[nwin][3] = 0; nwin++;
		if (trace_sync()) fprintf(stderr, "gpu trace: draw %u LDST window %d: SA%d = %#x, first words %#x %#x %#x\n", n_gpu_draws, nwin - 1, vs->ldst_sa[k], b, RD32(b), RD32(b + 4), RD32(b + 8));
	}
	if (nwin) {   /* each window into the LDST ring (guest memory as it is now: the batch's copy pass uploads it), or the one already there */
		if (!wring) {
			SDL_GPUBufferCreateInfo wci = { .usage = SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ, .size = wring_words() * 4 };
			wring = SDL_CreateGPUBuffer(gpu(), &wci);
			SDL_GPUTransferBufferCreateInfo wxci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = wring_words() * 4 };
			wring_xfer = SDL_CreateGPUTransferBuffer(gpu(), &wxci);
			if (!wring || !wring_xfer) {
				if (wring) SDL_ReleaseGPUBuffer(gpu(), wring);
				if (wring_xfer) SDL_ReleaseGPUTransferBuffer(gpu(), wring_xfer);
				wring = NULL; wring_xfer = NULL;
				finish_stream_uploads();
				free(check_pre); soft_fallback(d, "no LDST window ring"); return;
			}
		}
		uint32_t bytes = USSE_LDST_WINDOW;
		if (palette_ranges() && nwin == 1 && vs->nldst == 1) {
			const int sa = vs->ldst_sa[0];
			if (sa == 24 || sa == 44 || (palette_ranges() == 2 && (sa == 16 || sa == 40))) {
				const int slot = sa == 16 ? 18 : sa == 40 ? 41 : sa + 3;
				bytes = palette_bytes(vp, sa, vdraw.sa[slot].u, mv_psa, plan.gpu ? &plan.vf : NULL);
			}
		}
		const uint32_t ww = bytes / 4;
		if (wring_pos + (uint32_t)(nwin + mv_npwin) * ww > wring_words()) {   /* (an empty batch doesn't flush: its ranges are of windows no recorded draw uses, and the lap change retires them from the reuse cache) */
			batch_flush("LDST ring wrap"); ring_check(!batch.n && !batch.nev && !batch_flushing, "wrap"); wring_pos = 0; wring_lap++; bw_lo = bwr_lo = ~0u; bw_hi = bwr_hi = 0; ring_wait_region(2, 0, (uint32_t)(nwin + mv_npwin) * ww, 1);
		}
		uint32_t *wmap = 0;
		for (int k = 0; k < nwin; k++) {
			uint32_t off = ldst_window_reuse(win[k][0], bytes);
			if (off == ~0u) {
				ring_wait_region(2, wring_pos, ww, 0);
				if (!wmap) wmap = (uint32_t *)SDL_MapGPUTransferBuffer(gpu(), wring_xfer, false);
				if (!wmap) {
					finish_stream_uploads();
					free(check_pre); soft_fallback(d, "LDST window mapping failed"); return;
				}
				off = wring_pos; wring_pos += ww;
				ldst_window_placed(win[k][0], off, wmap + off, bytes);
				if (off < bw_lo) bw_lo = off; if (off + ww > bw_hi) bw_hi = off + ww;
			}
			if (off < bwr_lo) bwr_lo = off; if (off + ww > bwr_hi) bwr_hi = off + ww;
			win[k][1] = bytes; win[k][2] = off;   /* the window's word offset in storage buffer 1 */
		}
		for (int k = 0; k < mv_npwin; k++) {   /* the previous frame's windows (M2), never through the reuse cache: an address's contents of the previous frame */
			ring_wait_region(2, wring_pos, ww, 0);
			if (!wmap) wmap = (uint32_t *)SDL_MapGPUTransferBuffer(gpu(), wring_xfer, false);
			if (!wmap) {
				finish_stream_uploads();
				free(check_pre); soft_fallback(d, "LDST motion mapping failed"); return;
			}
			const uint32_t off = wring_pos; wring_pos += ww;
			memcpy(wmap + off, mv_psrc[k], bytes);
			if (off < bw_lo) bw_lo = off; if (off + ww > bw_hi) bw_hi = off + ww;
			if (off < bwr_lo) bwr_lo = off; if (off + ww > bwr_hi) bwr_hi = off + ww;
			mv_pwin[k][0] = mv_psa[vs->ldst_sa[k] & 255]; mv_pwin[k][1] = bytes; mv_pwin[k][2] = off; mv_pwin[k][3] = 0;
		}
		if (mv_want) for (int k = 0; k < nwin; k++) mv_win_snap(win[k][0]);   /* (this frame's, for the next frame's pass) */
		if (wmap) SDL_UnmapGPUTransferBuffer(gpu(), wring_xfer);
	}
	if (!nwin) mv_npwin = 0;   /* (no window placed: none of the previous frame's either) */
	const uint32_t placed_batch = batch_gen;
	t_vbuf += us_now() - tvb0;

	int debug_clear = 0; { static int dc = -1; if (dc < 0) dc = getenv("RECOMP_GPU_DEBUG_CLEAR") != 0; debug_clear = dc; }   /* TEMP diagnostic: clear to green, skip the draws */
	uint64_t tr0 = us_now();
	/* the surface's logical size, not its stride: a 960-wide display laid out 1024 wide spread every
	 * full-screen draw over 1024 columns (Shovel Knight's composite came out stretched by 1024/960) */
	uint32_t vw = scene_target.width && scene_target.width <= scene_entry->width ? scene_target.width : scene_entry->width;
	SDL_GPUViewport vp2;
	if (d->viewport_set && !d->viewport_disabled) {   /* sceGxmSetViewport: screen = offset + scale * ndc */
		vp2.w = 2.0f * d->vp_xscale; vp2.x = d->vp_xoff - d->vp_xscale;
		vp2.h = -2.0f * d->vp_yscale; vp2.y = d->vp_yoff + d->vp_yscale;
		vp2.min_depth = 0.0f; vp2.max_depth = 1.0f;   /* z is mapped in the vertex shader (zOffset + zScale * z/w): the depth range stays the full [0,1] */
	} else if (d->viewport_set && !g_points_draw) {   /* SCE_GXM_VIEWPORT_DISABLED: positions in target pixels, mapped to clip space by the vertex epilogue (viewport_z[2..3], below) */
		vp2 = (SDL_GPUViewport){ 0, 0, (float)vw, (float)scene_entry->height, 0.0f, 1.0f };
	} else if (d->viewport_set) {   /* (DISABLED point sprites: clip position as the device position, as before) */
		vp2 = (SDL_GPUViewport){ -1.0f, -1.0f, 2.0f, 2.0f, 0.0f, 1.0f };
	} else vp2 = (SDL_GPUViewport){ 0, 0, (float)vw, (float)scene_entry->height, 0.0f, 1.0f };   /* never set: the old implicit full-target mapping */
	/* sceGxmSetRegionClip: OUTSIDE scissors to the box (xMin/yMin/xMax/yMax inclusive, pixels);
	 * ALL already returned above; NONE (default, 0 -- an old capture too) leaves the full target */
	int sx0 = 0, sy0 = 0, sx1 = (int)vw, sy1 = (int)scene_entry->height;
	if (d->clip_mode == 0x80000000u) {
		if ((int)d->clip_xmin > sx0) sx0 = (int)d->clip_xmin;
		if ((int)d->clip_ymin > sy0) sy0 = (int)d->clip_ymin;
		if ((int)d->clip_xmax + 1 < sx1) sx1 = (int)d->clip_xmax + 1;
		if ((int)d->clip_ymax + 1 < sy1) sy1 = (int)d->clip_ymax + 1;
		if (sx1 < sx0) sx1 = sx0; if (sy1 < sy0) sy1 = sy0;
	}
	cur_wx0 = sx0; cur_wy0 = sy0; cur_wx1 = sx1; cur_wy1 = sy1;   /* (same_region_read, for the binds below) */
	{	/* INSTR-38: for a draw that reads its own target's memory, record the draw's rasterised bounds (the vertex
		 * program on the CPU: gfx_draw_clip_bounds): the tiles the blur pyramid writes, for the read-after-write
		 * ordering of scene_written_intersects. Its texture rectangles, bounds and area test all use guest pixels.
		 * The pyramid's quads cover single atlas tiles under a full-target viewport. */
		int reads_own = 0;
		GfxTarget sg = target_entry_as_gfx(scene_entry);
		const uint32_t sbpp = (uint32_t)gfx_target_bpp(&sg), send = scene_entry->addr + sbpp * scene_entry->width * scene_entry->height;
		for (int u = 0; u < 16 && !reads_own; u++) if (d->tex[u].data && d->tex[u].data >= scene_entry->addr && d->tex[u].data < send) reads_own = 1;
		if (reads_own && scene_wrote_n < 16) {
			float b[6];
			if (gfx_draw_clip_bounds(d, 16, b)) {
				float fx0 = b[0], fx1 = b[1], fy0 = b[2], fy1 = b[3];
				if (!d->viewport_set || !d->viewport_disabled) {
					fx0 = vp2.x + (1.0f + b[0]) * 0.5f * vp2.w;
					fx1 = vp2.x + (1.0f + b[1]) * 0.5f * vp2.w;
					fy0 = vp2.y + (1.0f - b[3]) * 0.5f * vp2.h;
					fy1 = vp2.y + (1.0f - b[2]) * 0.5f * vp2.h;
				}
				/* Clip-space Y points up. The atlas and its scissor use top-down pixels. */
				int ix0 = (int)SDL_clamp(floorf(fminf(fx0, fx1)), (float)sx0, (float)sx1);
				int ix1 = (int)SDL_clamp(ceilf(fmaxf(fx0, fx1)), (float)sx0, (float)sx1);
				int iy0 = (int)SDL_clamp(floorf(fminf(fy0, fy1)), (float)sy0, (float)sy1);
				int iy1 = (int)SDL_clamp(ceilf(fmaxf(fy0, fy1)), (float)sy0, (float)sy1);
				const long area = (long)(ix1 - ix0) * (iy1 - iy0), whole = (long)(int)vw * (int)scene_entry->height;
				if (ix1 > ix0 && iy1 > iy0 && area * 10 < whole) {
					scene_wrote[scene_wrote_n].x0 = ix0; scene_wrote[scene_wrote_n].y0 = iy0;
					scene_wrote[scene_wrote_n].x1 = ix1; scene_wrote[scene_wrote_n].y1 = iy1;
					scene_wrote_n++;   /* a whole-target draw cannot order tile-level reads: not recorded */
				}
			}
		}
	}
	/* Scale the viewport for GPU draws after recording the writes in guest target pixels. */
	vp2.x *= cod_ratio(scene_sx,COD_X); vp2.w *= cod_ratio(scene_sx,COD_X);
	vp2.y *= cod_ratio(scene_sy,COD_Y); vp2.h *= cod_ratio(scene_sy,COD_Y);
	{   /* the bloom atlas's first writer of the frame clears the stale tiles the frame's quads don't reach (the displaced-bloom ghosts; the mv_clear pattern). INSTR-42 CRITICAL FIX (2026-11-30): this block sat INSIDE the light_trace gate -- with no trace env set the clear never fired in ANY installed runtime, so the f903848 default-ON flip (and r34's "verification" of it) ran inert; the owner's blobs stayed. Hoisted out; the fire log below is the engagement proof. */
		if (scene_entry && scene_entry->pyr_frame != gpu_frame_no + 1 &&
		    (codbod_lighting_roles_enabled() ? codbod_pyramid_writer(&scene_target, fp, d->fprog) :
		     (d->fprog == 0x16f2c860u || d->fprog == 0x16f2c120u || d->fprog == 0x16f2bd60u))) {
			static int bclear = -1; if (bclear < 0) { const char *be = getenv("RECOMP_GPU_BLOOM_CLEAR"); bclear = !(be && be[0] == '0'); }   /* 2026-11-30: DEFAULT ON -- the BLACK clear color (5087) removed the green-frame blocker; opt out with RECOMP_GPU_BLOOM_CLEAR=0 */
			if (bclear) {
				static unsigned clear_fires; if (clear_fires++ % 600u == 0u || clear_fires < 4u)   /* the engagement proof the audits demanded */
					fprintf(stderr, "pyramid clear: frame %llu writer %#x fire #%u\n", (unsigned long long)gpu_frame_no, d->fprog, clear_fires);
				scene_entry->pyr_frame = gpu_frame_no + 1; batch.bloom_clear = 1;
			}
		}
	}
	{   /* INSTR-42 the program census (RECOMP_GPU_PROG_CENSUS=1): one first-seen line per (vprog, fprog) with the draw's state signature -- identifies the paper-debris/satchel/wall material programs from a short owner play run (report/instr42/paper-effect-study.md); inert without the env */
		static int cens = -1; if (cens < 0) cens = getenv("RECOMP_GPU_PROG_CENSUS") != 0;
		static uint32_t seen[256][2]; static int nseen;
		if (cens) {
			int q; for (q = 0; q < nseen; q++) if (seen[q][0] == d->vprog && seen[q][1] == d->fprog) break;
			if (q == nseen && nseen < 256) {
				seen[nseen][0] = d->vprog; seen[nseen][1] = d->fprog; nseen++;
				fprintf(stderr, "prog census: fprog %#x vprog %#x count %u blend %d depth %u/%d target %#x %ux%u tex0 fmt %#x nattr %u stride %u\n",
				        d->fprog, d->vprog, d->count, d->blend.present, d->depth_func, d->depth_write,
				        scene_entry ? scene_entry->addr : 0, scene_entry ? (uint32_t)scene_entry->width : 0, scene_entry ? (uint32_t)scene_entry->height : 0,
				        d->tex[0].data ? d->tex[0].format : 0, d->nattr, d->nstream ? d->stride[0] : 0);
			}
		}
	}
	{	/* INSTR-139: the shadow-caster census (RECOMP_SHADOW_CASTER_TRACE=1): every GPU draw into the
		 * depth-only atlas scene (scene_entry == &scratch_entry; caster_census_dump above reports per
		 * program at exit) -- inert without the env */
		static int caster_trace = -1; if (caster_trace < 0) caster_trace = getenv("RECOMP_SHADOW_CASTER_TRACE") != 0;
		if (caster_trace && scene_entry == &scratch_entry) {
			int q; for (q = 0; q < caster_nseen; q++) if (caster_seen[q] == d->fprog) break;
			if (q < caster_nseen) caster_counts[q]++;
			else if (caster_nseen < 256) {
				caster_seen[q] = d->fprog; caster_counts[q] = 1;
				caster_bounds[q][0] = cur_wx0; caster_bounds[q][1] = cur_wy0;
				caster_bounds[q][2] = cur_wx1; caster_bounds[q][3] = cur_wy1;
				caster_nseen++;
			}   /* a 257th distinct program: unrecorded (the dump's total says the table is full) */
		}
	}
	codbod_shadow_draw_trace(d, vp, fp, &vdraw);
	{	/* INSTR-38: the deferred light draws' constants and state (RECOMP_LIGHT_TRACE=1): the per-light draws
		 * are the green-blob class's rendering (a projected volume per light; the fragment's only hue is m_Diffuse) */
		static int light_trace = -1; if (light_trace < 0) light_trace = getenv("RECOMP_LIGHT_TRACE") != 0;
		if (light_trace) {
			const uint32_t fp = d->fprog;
			if (fp == 0x16f5bda0u || fp == 0x16f5c0e0u || fp == 0x16f5a6e0u || fp == 0x16f597e0u || fp == 0x16f521a0u || fp == 0x16f524a0u)
				fprintf(stderr, "light draw: frame %llu fprog %#x count %u sa %08x %08x %08x %08x %08x %08x %08x %08x depth %u clip %d,%d-%d,%d vp %.1f/%.1f/%.1f/%.1f vset %u\n",
				        (unsigned long long)gpu_frame_no, fp, d->count, vdraw.sa[0].u, vdraw.sa[1].u, vdraw.sa[2].u, vdraw.sa[3].u,
				        vdraw.sa[4].u, vdraw.sa[5].u, vdraw.sa[6].u, vdraw.sa[7].u, d->depth_func,
				        cur_wx0, cur_wy0, cur_wx1, cur_wy1, d->vp_xoff, d->vp_xscale, d->vp_yoff, d->vp_yscale, d->viewport_set);
			if (light_trace && (fp == 0x16f5bda0u || fp == 0x16f5c0e0u))   /* the volume's vertex-stage transform words: the white-inferno class drew 36 identical full-target volumes a frame (s4 run); their projection lives here */
				fprintf(stderr, "light vuni: frame %llu fprog %#x words %08x %08x %08x %08x %08x %08x %08x %08x | %08x %08x %08x %08x %08x %08x %08x %08x | %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x\n",
				        (unsigned long long)gpu_frame_no, fp,
				        vdraw.sa[8].u, vdraw.sa[9].u, vdraw.sa[10].u, vdraw.sa[11].u, vdraw.sa[12].u, vdraw.sa[13].u, vdraw.sa[14].u, vdraw.sa[15].u,
				        vdraw.sa[16].u, vdraw.sa[17].u, vdraw.sa[18].u, vdraw.sa[19].u, vdraw.sa[20].u, vdraw.sa[21].u, vdraw.sa[22].u, vdraw.sa[23].u,
				        vdraw.sa[24].u, vdraw.sa[25].u, vdraw.sa[26].u, vdraw.sa[27].u, vdraw.sa[28].u, vdraw.sa[29].u, vdraw.sa[30].u, vdraw.sa[31].u, vdraw.sa[32].u, vdraw.sa[33].u);
			{   /* the pyramid passes' target addresses (INSTR-38's atlas-region question): what the bright/blur/blend draws render INTO, one line each */
				static int pyr_trace = -1; if (pyr_trace < 0) pyr_trace = getenv("RECOMP_PYRAMID_TRACE") != 0;
				if (pyr_trace && (fp == 0x16f2c860u || fp == 0x16f2c120u || fp == 0x16f2bd60u || fp == 0x16f38480u))
					fprintf(stderr, "pyramid draw: frame %llu fprog %#x vprog %#x count %u -> target %#x %ux%u sa %08x %08x %08x %08x %08x %08x %08x %08x clip %d,%d-%d,%d vp %g,%g %g,%g set %u\n",
					        (unsigned long long)gpu_frame_no, fp, d->vprog, d->count, scene_entry->addr, scene_entry->width, scene_entry->height,
					        vdraw.sa[0].u, vdraw.sa[1].u, vdraw.sa[2].u, vdraw.sa[3].u, vdraw.sa[4].u, vdraw.sa[5].u, vdraw.sa[6].u, vdraw.sa[7].u,
					        cur_wx0, cur_wy0, cur_wx1, cur_wy1, d->vp_xoff, d->vp_xscale, d->vp_yoff, d->vp_yscale, d->viewport_set);
				if (pyr_trace && fp == 0x16f2c860u)   /* the bright pass's FRAGMENT words (fdraw: b->fu is memcpy'd from it later, at :6902): sa0 = bloom_threshold, sa2 = maxLuminance, sa6 = the blend factor, sa8/sa10 = the clamps — the atlas was black at the window view with a live candle in frame (d3) */
					fprintf(stderr, "pyramid fu: frame %llu fprog %#x fu %08x %08x %08x %08x %08x %08x %08x %08x\n",
					        (unsigned long long)gpu_frame_no, fp, fdraw.sa[0].u, fdraw.sa[1].u, fdraw.sa[2].u, fdraw.sa[3].u, fdraw.sa[4].u, fdraw.sa[5].u, fdraw.sa[6].u, fdraw.sa[7].u);
			{   /* Record the guest index stream and the interpreter's position for each referenced point-volume vertex. */
				static unsigned volume_samples[2];
				static int volume_frame_configured;
				static unsigned long long volume_frame;
				static int volume_frame_valid = 1;
				if (!volume_frame_configured) {
					const char *env = getenv("RECOMP_LIGHT_VOLUME_FRAME");
					if (env) {
						char *end;
						volume_frame = strtoull(env, &end, 10);
						volume_frame_valid = *env >= '0' && *env <= '9' && !*end && volume_frame <= UINT32_MAX;
						if (!volume_frame_valid) fprintf(stderr, "light volume: invalid frame selection\n");
					} else volume_frame = ~0ull;
					volume_frame_configured = 1;
				}
				const unsigned volume_limit = volume_frame == ~0ull ? 1 : 32;
				const uint32_t lv[2] = { 0x16f5bda0u, 0x16f5c0e0u };
				for (int q = 0; q < 2; q++) if (fp == lv[q] && volume_frame_valid &&
				        (volume_frame == ~0ull || volume_frame == gpu_frame_no) && volume_samples[q] < volume_limit) {
					volume_samples[q]++;
						fprintf(stderr, "light vfetch: fprog %#x vprog %#x nstream %d nattr %d", d->fprog, d->vprog, d->nstream, d->nattr);
						for (int s = 0; s < d->nstream && s < 2; s++) fprintf(stderr, " [s%d addr %#x stride %u]", s, d->stream[s], d->stride[s]);
						for (int a = 0; a < d->nattr && a < 6; a++) fprintf(stderr, " gattr%d reg=%u stream=%u off=%u fmt=%#x comps=%u", a, d->attr[a].reg, d->attr[a].stream, d->attr[a].offset, d->attr[a].format, d->attr[a].comps);
						for (int a = 0; a < vl->nattrs && a < 6; a++) fprintf(stderr, " parsed%d reg=%d type=%u comps=%u words=%u", a, vl->attrs[a].reg, vl->attrs[a].type, vl->attrs[a].comps, vl->attrs[a].words);
						fprintf(stderr, " vuni");
						for (int w = 0; w < 26; w++) fprintf(stderr, " %08x", vdraw.sa[w].u);
						fprintf(stderr, "\n");
					if (!d->count || d->count > 400 || hi < lo || hi - lo >= 400) {
						fprintf(stderr, "light volume: index stream outside diagnostic bounds\n");
						continue;
					}
					UsseDraw uniforms;
					usse_setup_registers(vp, &uniforms, d->vuniforms, d->vubuf);
					fprintf(stderr, "light volume: frame %llu vprog %#x fprog %#x prim %u count %u format %u raw_sa20 %08x post_sa20 %08x target %ux%u viewport %u/%u %.9g %.9g %.9g %.9g depth %u/%d stencil %u/%u blend %d/%u/%u/%u\n",
					        (unsigned long long)gpu_frame_no, d->vprog, fp, d->prim, d->count, d->index_format,
					        uniforms.sa[20].u, vdraw.sa[20].u, scene_entry->width, scene_entry->height,
					        d->viewport_set, d->viewport_disabled, d->vp_xoff, d->vp_xscale, d->vp_yoff, d->vp_yscale,
					        d->depth_func, d->depth_write, d->stencil_func, d->stencil_ref,
					        d->blend.present, d->blend.color_func, d->blend.color_src, d->blend.color_dst);
					uint8_t seen[400] = {0};
					fprintf(stderr, "light indices:");
					for (uint32_t i = 0; i < d->count; i++) fprintf(stderr, " %u", index_at(d, i));
					fprintf(stderr, "\n");
					for (uint32_t i = 0; i < d->count; i++) {
						uint32_t ix = index_at(d, i);
						if (ix < lo || ix > hi || seen[ix - lo]) continue;
						seen[ix - lo] = 1;
						UsseInst vertex;
						gfx_fetch_vertex_pa(d, vl, ix, &vertex);
						fprintf(stderr, "light vertex: %u pa %08x %08x %08x", ix, vertex.pa[0].u, vertex.pa[1].u, vertex.pa[2].u);
						uniforms = vdraw;
						usse_run_primary(vp, &vertex, &uniforms, 0, 0);
						fprintf(stderr, " clip %.9g %.9g %.9g %.9g\n", vertex.o[0].f, vertex.o[1].f, vertex.o[2].f, vertex.o[3].f);
					}
					}
				}
				if (pyr_trace && fp == 0x16f38480u)   /* the composite's fragment words 6-15: sa6/sa8/sa10 = the matHSV colour-matrix rows (F16 pairs) -- the blue-window/hue class lives here */
					fprintf(stderr, "pyramid cfu: frame %llu fprog %#x fu0..15 %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x \n",
					        (unsigned long long)gpu_frame_no, fp, fdraw.sa[0].u, fdraw.sa[1].u, fdraw.sa[2].u, fdraw.sa[3].u, fdraw.sa[4].u, fdraw.sa[5].u, fdraw.sa[6].u, fdraw.sa[7].u, fdraw.sa[8].u, fdraw.sa[9].u, fdraw.sa[10].u, fdraw.sa[11].u, fdraw.sa[12].u, fdraw.sa[13].u, fdraw.sa[14].u, fdraw.sa[15].u);
				static int said_vfetch[6];
				static const uint32_t vfetch_progs[6] = { 0x16f38480u, 0x16f2c860u, 0x16f2c120u, 0x16f2bd60u, 0x16f2c2a0u, 0x16f2bee0u };
				int vf_q = -1; for (int q = 0; q < 6; q++) if (fp == vfetch_progs[q] && !said_vfetch[q]) { said_vfetch[q] = 1; vf_q = q; break; }
				if (pyr_trace && vf_q >= 0) {   /* INSTR-40: the raw verts + the fetch layout per pyramid pass -- the blur/blend tile placement = the open disconnect */
					fprintf(stderr, "pyramid vfetch: fprog %#x vprog %#x nstream %d nattr %d", fp, d->vprog, d->nstream, d->nattr);
					for (int s = 0; s < d->nstream && s < 4; s++) fprintf(stderr, " [s%d addr %#x stride %u]", s, d->stream[s], d->stride[s]);
					for (int a = 0; a < d->nattr && a < 6; a++) fprintf(stderr, " gattr%d reg=%u stream=%u off=%u fmt=%#x comps=%u", a, d->attr[a].reg, d->attr[a].stream, d->attr[a].offset, d->attr[a].format, d->attr[a].comps);
					for (int a = 0; a < vl->nattrs && a < 6; a++) fprintf(stderr, " parsed%d reg=%d type=%u comps=%u words=%u", a, vl->attrs[a].reg, vl->attrs[a].type, vl->attrs[a].comps, vl->attrs[a].words);
					const uint8_t *v0 = d->nstream > 0 ? (const uint8_t *)G(d->stream[0]) : 0;
					if (v0 && d->stride[0]) { fprintf(stderr, " verts");
						for (int v = 0; v < (int)d->count && v < 8; v++) { const uint32_t *w = (const uint32_t *)(v0 + (size_t)v * d->stride[0]); fprintf(stderr, " |%08x %08x %08x %08x", w[0], w[1], w[2], w[3]); }
					}
					fprintf(stderr, "\n");
				}
				if (pyr_trace && fp == 0x16f38480u && scene_entry->fetch_copy && kind_bytes(scene_entry->kind) == 4) {   /* INSTR-40 H3: dump the composite fetch copy -- if it holds the PREVIOUS frame combine, the grade grades stale content and camera motion shows it as displaced ghosts */
					static Uint32 said_fdump_frame;
					if (said_fdump_frame != gpu_frame_no) {
						said_fdump_frame = (Uint32)gpu_frame_no;
						uint32_t fw = scene_entry->fetch_width, fh = (uint32_t)TSY(scene_entry, scene_entry->height);
						SDL_GPUTransferBufferCreateInfo tci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = 4u * fw * fh };
						SDL_GPUTransferBuffer *tb = SDL_CreateGPUTransferBuffer(gpu(), &tci);
						if (tb) {
							SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
							SDL_GPUCopyPass *cp = cmd ? SDL_BeginGPUCopyPass(cmd) : NULL;
							if (!cp) {
								if (cmd) SDL_CancelGPUCommandBuffer(cmd);
								SDL_ReleaseGPUTransferBuffer(gpu(), tb);
								goto fetch_dump_done;
							}
							SDL_GPUTextureRegion src = { .texture = scene_entry->fetch_copy, .w = fw, .h = fh, .d = 1 };
							SDL_GPUTextureTransferInfo ti = { .transfer_buffer = tb, .pixels_per_row = fw, .rows_per_layer = fh };
							SDL_DownloadFromGPUTexture(cp, &src, &ti);
							SDL_EndGPUCopyPass(cp);
							SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
							const bool ok = fence && SDL_WaitForGPUFences(gpu(), true, &fence, 1);
							if (fence) SDL_ReleaseGPUFence(gpu(), fence);
							void *m = ok ? SDL_MapGPUTransferBuffer(gpu(), tb, false) : NULL;
							if (m != NULL) {
								char fname[64]; snprintf(fname, sizeof fname, "fetchcopy-%llu.rgba", (unsigned long long)gpu_frame_no);
								FILE *ff = fopen(fname, "wb");
								bool saved = ff && fwrite(m, 1, tci.size, ff) == tci.size;
								if (ff && fclose(ff)) saved = false;
								SDL_UnmapGPUTransferBuffer(gpu(), tb);
								if (!saved) fprintf(stderr, "fetchcopy dump failed: %s\n", fname);
								else fprintf(stderr, "fetchcopy dump: frame %llu -> %s (%ux%u)\n", (unsigned long long)gpu_frame_no, fname, fw, fh);
							}
							SDL_ReleaseGPUTransferBuffer(gpu(), tb);
						}
					}
				}
fetch_dump_done:
				{   /* once per questioned program: the DECODED program disassembly */
					static int said_dis[2];
					const uint32_t qa[2] = { 0x16f38480u, 0x1724e8e0u };
					for (int q = 0; q < 2; q++) if (fp == qa[q] && !said_dis[q]++) {
						char dname[64]; snprintf(dname, sizeof dname, "dis-%#x.txt", qa[q]);
						FILE *df = fopen(dname, "wb");
						if (df) { usse_disassemble(usse_get(d->fprog), df); fclose(df); fprintf(stderr, "gpu: disassembled %#x -> %s\n", qa[q], dname); }
					}
				}
			}
		}
	}
	const uint64_t binding_start = failed_views.serial;
	SDL_GPUTextureSamplerBinding tsb[25]; int ntsb = 0;
	if (pipe->fetch && !scene_entry->fetch_copy) {   /* the framebuffer copy this draw's FRAGCOLOR reads (taken in its batch's copy pass) */
		SDL_GPUTextureCreateInfo fci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = kind_format(scene_entry->kind), .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | (fetch_blit() ? SDL_GPU_TEXTUREUSAGE_COLOR_TARGET : 0),
			.width = TSX(scene_entry, scene_entry->width), .height = TSY(scene_entry, scene_entry->height), .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
		/* Mode 1 indexes by integer FragCoord. Both the scissor and
		 * every snapshot end at vw, independent of the colour stride.
		 * Leave the original target and its sampling coordinates intact. */
		if (target_retains_extended_srgb(scene_entry) && codbod_lighting_surface(&scene_target) &&
			codbod_lighting_roles_enabled()) {
			fci.width = TSX(scene_entry, vw);
			if (fetch_blit() && fci.width < TSX(scene_entry, scene_entry->width))
				scene_entry->fetch_copy = take_light_scratch(scene_entry, fci.width);
		}
		if (!scene_entry->fetch_copy) scene_entry->fetch_copy = SDL_CreateGPUTexture(gpu(), &fci);
		scene_entry->fetch_width = fci.width;
	}
	t_setup += us_now() - tr0;
	uint32_t srgb_dec = 0, srgb_enc = 0;   /* UsseDrawUniforms.tex_srgb: units the shader decodes / re-encodes (usse_spirv.c srgb_fixup) */
	memset(unit_sx, 0, sizeof unit_sx); memset(unit_sy, 0, sizeof unit_sy);
	unsigned reconstructed_units = 0;
	uint32_t scaled_units = 0;             /* tex_srgb word 2: units bound to a texture at the render scale (a view, the target itself) -- snap_fetch */
	if (pipe->nsmp || pipe->fetch) {
		for (int i = 0; i < pipe->nsmp; i++) {
			int unit = pipe->smp_units[i];
			int direct = 0;
			if (unit >= 0 && unit <= 1 && (fs->snap_mask & (1u << unit)) && packed_read_on() &&
                !pipeline_pending(pipe) && (pipe->packed_bits & (1u << unit)) &&
			    packed_read_module(unit, i, pipe->nsmp, fs->snap_mask, fs->spv_hash)) {
				direct = 1 + !!(fs->snap_mask & (1u << (16 + unit)));
				/* The pending draw is not in the batch yet. A later binding can
				 * trigger FSR and evict its target before batch_uses can protect
				 * it. Keep an independent view whenever this draw can do that. */
				if (fsr_on() && mv_main_entry && mv_lit && (const void *)scene_entry != mv_lit &&
				    (const void *)scene_entry != mv_main_entry && mv_ord > mv_lit_last_ord) {
					const uint32_t lit = ((const TargetEntry *)mv_lit)->addr;
					for (int k = 0; k < pipe->nsmp; ++k) {
						const int u = pipe->smp_units[k];
						if (u >= 0 && u < 16 && d->tex[u].data == lit) direct = 0;
					}
					for (int k = 0; k < vs->nsmp && k < 16; ++k) {
						const int u = vs->smp_units[k];
						if (u >= 0 && u < 16 && d->vtex[u].data == lit) direct = 0;
					}
				}
			}
			bind_unit((unit >= 0 && unit < 16) ? &d->tex[unit] : 0, unit, &tsb[i], &srgb_dec, &srgb_enc, &scaled_units, "fprog", d->fprog, i, &reconstructed_units,
			          unit == 0 && pipe->nsmp == 1 && !pipe->fetch && !fs->nldst &&
			          fs->spv_hash == UINT64_C(0x9fe528e0e2f9e313) ? 1 :
			          scalar_atlas_module(unit, i, pipe->nsmp, pipe->fetch, fs->nldst, fs->spv_hash), direct);
			if (unit == 0) {
				SDL_GPUTexture *marker = codbod_kill_marker_texture(d);
				if (marker) {
					reconstructed_units &= ~1u;
					tsb[i].texture = marker; srgb_dec &= ~0x10001u; srgb_enc &= ~1u; scaled_units &= ~1u;
					static uint64_t reported;
					const uint64_t marker_until = __atomic_load_n(&codbod_kill_marker_until, __ATOMIC_RELAXED);
					if (reported != marker_until && getenv("RECOMP_CODBOD_KILL_MARKER_AUDIT")) {
						reported = marker_until;
						fprintf(stderr, "CoD-BOD kill marker: drawn at frame %llu\n", (unsigned long long)display_frames());
					}
				}
			}
		}
		ntsb = pipe->nsmp;
		if (pipe->fetch && scene_entry->fetch_copy) {   /* the framebuffer copy, point-sampled, after the program's own textures */
			static SDL_GPUSampler *fetch_sampler;
			if (!fetch_sampler) { SDL_GPUSamplerCreateInfo ci = {0}; ci.min_filter = ci.mag_filter = SDL_GPU_FILTER_NEAREST; ci.address_mode_u = ci.address_mode_v = ci.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE; fetch_sampler = SDL_CreateGPUSampler(gpu(), &ci); }
			tsb[ntsb].texture = scene_entry->fetch_copy; tsb[ntsb].sampler = fetch_sampler; ntsb++;
		}
	}

	SDL_GPUTextureSamplerBinding vtsb[16]; uint32_t v_srgb_dec = 0, v_srgb_enc = 0, v_scaled = 0;
	for (int i = 0; i < vs->nsmp && i < 16; i++) {
		int unit = vs->smp_units[i];
		bind_unit((unit >= 0 && unit < 16) ? &d->vtex[unit] : 0, unit, &vtsb[i], &v_srgb_dec, &v_srgb_enc, &v_scaled, "vprog", d->vprog, i, NULL, 0, 0);
	}

	for (int k = 0; k < fs->nldst && k < 8 && ntsb < 25; k++) { tsb[ntsb].texture = ldst_te[k]->color; tsb[ntsb].sampler = nearest_sampler(); ntsb++; }   /* the LDST targets, after the samplers and the framebuffer copy (emit_ldst_target's bindings) */

	if ((pipe->fetch && !scene_entry->fetch_copy) ||
	    !draw_bindings_ready(tsb, ntsb) || !draw_bindings_ready(vtsb, vs->nsmp < 16 ? vs->nsmp : 16)) {
		static int warned;
		if (!warned) {
			warned = 1;
			fprintf(stderr, "    gpu: skipping incomplete draw bindings at frame %llu: %s\n",
			        (unsigned long long)gpu_frame_no, SDL_GetError());
		}
		free(check_pre);
		async_skip(d, "incomplete texture or sampler");
		return;
	}

	/* record the draw (see "the draw batch"): binding its textures above may have flushed the draws
	 * before it (a re-upload) or put a view pass after them; a FRAGCOLOR draw gets its framebuffer
	 * copy, taken between the render pass of the draws before it and its own */
	uint64_t trc0 = us_now();
	int ds_clear = scene_target.depth && scene_first_draw && !(scene_target.ds_data && scene_target.ds_force_load);
	if (batch.n && (batch.color != scene_entry->color || batch.depth != (scene_target.depth ? scene_entry->depth : 0))) batch_flush("attachments changed");   /* not expected inside a scene; kept so a batch never mixes them */
	if (failed_views.serial != binding_start &&
	    view_bindings_lost(binding_start, tsb, ntsb, vtsb, vs->nsmp < 16 ? vs->nsmp : 16)) {
		free(check_pre);
		async_skip(d, "view conversion failed during binding");
		return;
	}
	/* Reserve both possible events before publishing the first. */
	if (batch.cap - batch.n < 2 || batch.evcap - batch.nev < 2) {
		const int draw_slots = 1 + !!d->vis_addr;
		const int event_slots = !!pipe->fetch + (fsr_on() && fsr_opaque_frame != mv_qframe + 1);
		if (!batch_reserve(draw_slots, event_slots) && !batch_reserve(draw_slots, event_slots)) {
			free(check_pre);
			async_skip(d, "draw storage");
			return;
		}
	}
	int fetch_ev = -1;   /* this draw's copy event (narrowed to its extent below, once b->hud is known) */
	if (pipe->fetch && scene_entry->fetch_copy) {   /* (fetch mode 1) only the draw's scissor rectangle can be read: Unit 13's half-res particle draws copy a quarter of the target */
		int cw = cod_span(scene_sx,sx0,sx1,COD_X), ch = cod_span(scene_sy,sy0,sy1,COD_Y);
		if (cw > 0 && ch > 0) {
			BatchEvent *e = batch_event(); e->src = scene_entry->color; e->dst = scene_entry->fetch_copy; e->x = cod_edge(scene_sx,sx0,COD_X); e->y = cod_edge(scene_sy,sy0,COD_Y); e->w = (uint32_t)cw; e->h = (uint32_t)ch;
			e->exact = scene_entry->kind == TK_F32 || scene_entry->kind == TK_RAW;   /* words, not colours (fetch_blit) */
			n_batch_fetch++; fetch_ev = batch.nev - 1;
			{	/* OPT43-B v3 (RECOMP_NEXT_READ_CENSUS=1, default OFF, print-only, gate read once): the
				 * next-reader footprint at the copy-CONSUMPTION site. Phase B.1 (the copy-reuse upper
				 * bound) needs, per copied region, WHICH programs read it and how much of it they sample;
				 * the RECOMP_LIGHT_COPY_CENSUS records carry only the copied regions (post-narrowing).
				 * This draw is the consumer whose fetch event was just created: its scissor-derived rect
				 * (the same computation as the event above) IS its read extent for a same-coordinate
				 * fetch -- fetch mode 1 indexes by integer FragCoord, so scissor testing bounds every
				 * sample. One record per consuming draw, printed standalone: its `light copy:` event
				 * joins offline by frame + dst pointer + pos (the draw's batch position, the copy
				 * record's own pos field -- this keeps the OPT43-A/B copy records untouched as evidence
				 * of record). Consumer identity is the fragment program's CONTENT hash
				 * (usse_program_hash, 0 when unknown), so soft-particle 0x571e2b56 (usse_spirv.h
				 * CODBOD_SOFT_PARTICLE_HASH) and the rest stay attributable across builds (the draw
				 * census's hash discipline). verdict IN: the read extent lies inside the fetch_copy
				 * texture, every sample backed by copied content; CLIPPED: it runs past the scratch's
				 * extent (fetch_width x height, the same reference extents the copy census's `full`
				 * verdict uses) -- the light path's scratch is narrower than its target (the vw-width
				 * allocation, take_light_scratch), and the sampler clamps at its edge, so the outside
				 * band of the read extent is not backed by copied content. */
				static int next_read_census = -1; if (next_read_census < 0) { const char *v = getenv("RECOMP_NEXT_READ_CENSUS"); next_read_census = v && !strcmp(v, "1"); }
				if (next_read_census) {
					static unsigned long long next_read_seq;
					const UsseProgram *fq = usse_get(d->fprog);
					const uint32_t fh = fq ? usse_program_hash(fq) : 0;
					const uint32_t rx = cod_edge(scene_sx,sx0,COD_X), ry = cod_edge(scene_sy,sy0,COD_Y);
					const uint32_t rfe = (uint32_t)TSY(scene_entry, scene_entry->height);
					const int in = rx <= scene_entry->fetch_width && rx + (uint32_t)cw <= scene_entry->fetch_width &&
					    ry <= rfe && ry + (uint32_t)ch <= rfe;
					fprintf(stderr, "next read: frame %llu seq %llu dst %p pos %d consumer fprog %#x fhash %08x region %u,%u %ux%u verdict %s\n",
					        (unsigned long long)gpu_frame_no, ++next_read_seq, (void *)scene_entry->fetch_copy, e->pos,
					        d->fprog, fh, rx, ry, (uint32_t)cw, (uint32_t)ch, in ? "IN" : "CLIPPED");
				}
			}
		}
	}
	{ float rt, rv;   /* (FSR's opaque-only image: before the first draw after the main scene's opaque ones, once a frame) */
	  if (fsr_on() && fsr_reactive(&rt, &rv) && fsr_opaque_frame != mv_qframe + 1 && (((const void *)scene_entry == mv_main_entry && mv_lit == mv_main_entry && !mv_want && scene_entry->mv_frame == mv_qframe + 1 && scene_entry->mv_n)
	      || ((const void *)scene_entry == mv_lit && mv_lit != mv_main_entry && mv_lit_index >= 1 && !mv_want)) && fsr_opaque_for(scene_entry)) {
		BatchEvent *ev = batch_event(); ev->src = scene_entry->color; ev->dst = fsr_opaque; ev->w = TSX(scene_entry, scene_entry->width); ev->h = TSY(scene_entry, scene_entry->height);
		fsr_opaque_frame = mv_qframe + 1;
	  } }
	BatchDraw *b = batch_add();
	if (nwin && placed_batch != batch_gen) {
		ring_reference_windows(win, nwin);
		ring_reference_windows(mv_pwin, mv_npwin);
	}
	if (batch.n == 1) {
		batch.color = scene_entry->color; batch.depth = scene_target.depth ? scene_entry->depth : 0; batch.debug_clear = debug_clear;
		/* an old capture (ds_data 0) clears to 1.0/0, as before */
		batch.clear_ds = ds_clear; batch.clear_z = scene_target.ds_data ? scene_target.ds_background_depth : 1.0f; batch.clear_s = scene_target.ds_data ? scene_target.ds_background_stencil : 0;
	}
	b->pipe = pipe; b->material_mask = (unsigned char)((srgb_dec >> 16) & 3u);
    srgb_dec &= ~0x30000u;
    b->stencil_ref = d->stencil_ref; b->indexed = indexed; b->nsbuf = vs->nldst || vs_layout_uniform() ? 2 : 1; b->ntsb = ntsb; b->qslot = -1;
	b->hud = scene_hud && d->viewport_set && !d->viewport_disabled && vp2.w > 0 && hud_classify(d, b->hud_b);   /* the HUD at its native shape (hud_layout, at the flush) */
	if (b->hud) disp_note(DISP_HUD);
	b->mv = 0;
	TargetEntry *mvt = lit_after ? (TargetEntry *)mv_main_entry : scene_entry;   /* (whose motion target: the main target's for a deferred renderer's later surfaces) */
	if (mv_want && !b->hud && mv_target(mvt) && TSX(mvt, mvt->width) == TSX(scene_entry, scene_entry->width) && TSY(mvt, mvt->height) == TSY(scene_entry, scene_entry->height)) {
		b->mv = 1; batch.mv = mvt->mv;   /* drawn again in the motion pass (mv_on) */
		{ const SDL_GPUCompareOp op = conv_cmp(pipe->depth_func); if (op == SDL_GPU_COMPAREOP_GREATER || op == SDL_GPU_COMPAREOP_GREATER_OR_EQUAL) mv_votes_inv++; else if (op == SDL_GPU_COMPAREOP_LESS || op == SDL_GPU_COMPAREOP_LESS_OR_EQUAL) mv_votes_fwd++; }
		if ((const void *)scene_entry == mv_main_entry) { if (mv_psa) fsr_matched++; else fsr_unmatched++; }   /* (FSR's cut test) */
		if (mvt->mv_frame != mv_qframe + 1) {
            mvt->mv_frame = mv_qframe + 1; mvt->mv_n = 0; mvt->mv_ew = mvt->mv_eh = 0; batch.mv_clear = 1;
            if (mvt==mv_main_entry && codbod_fsr_mode())
                cod_fsr_camera_begin(&cod_fsr_camera,mvt->mv_frame,mvt->color,mvt->mv,
                    scene_depth_entry ? scene_depth_entry->tex : NULL);
        }
        /* World motion only, before viewport jitter. The shader loader has
         * already bounds-checked and copied the default uniform register file. */
        if (mvt==mv_main_entry && !lit_after && codbod_fsr_mode() && cod_fsr_camera.tested<128 &&
            scene_depth_entry==mv_main_depth && scene_depth_entry && scene_depth_entry->tex==cod_fsr_camera.depth &&
            mvt->kind==TK_RAW && mvt->height==408 && d->viewport_set && !d->viewport_disabled &&
            d->vp_xoff==360.f && d->vp_yoff==204.f && d->vp_xscale==360.f && d->vp_yscale==-204.f &&
            d->vuniforms && d->count>6 && d->depth_write &&
            (d->depth_func==1 || d->depth_func==3 || d->depth_func==4 || d->depth_func==6)) {
            const int base=usse_default_uniform_base(vp,16);
            if (base>=0) {
                float m[16];
                memcpy(m,&vdraw.sa[base],sizeof m);
                cod_fsr_camera_sample(&cod_fsr_camera,m,d->depth_func>=4,d->vp_zoff,d->vp_zscale);
            }
        }
		if (!lit_after && ++scene_entry->mv_n > mv_best_n) { mv_best_n = scene_entry->mv_n; mv_best = scene_entry; mv_best_depth = scene_depth_entry; }
	}
	if (mv_scene_log() && ((const void *)scene_entry == mv_main_entry || (const void *)scene_entry == mv_lit) && mv_scene_nd < (int)sizeof mv_scene_draws - 1) {
		/* O opaque with motion, A additive (ONE, ONE), T alpha (SRC_ALPHA, 1 - SRC_ALPHA), B other blending, f blends in the shader (FRAGCOLOR), w writes depth, n neither */
		const int bl = d->blend.present && (d->blend.color_func || d->blend.alpha_func);
		const char c = b->mv ? 'O' : bl && d->blend.color_src == 1 && d->blend.color_dst == 1 ? 'A' : bl && d->blend.color_src == 4 && d->blend.color_dst == 5 ? 'T' : bl ? 'B' : pipe->fetch ? 'f' : d->depth_write ? 'w' : 'n';
		if ((const void *)scene_entry == mv_lit && mv_lit != mv_main_entry && mv_scene_nd < 80)
			fprintf(stderr, "    mv scenes: lit draw %d %c: blend %d/%d,%d depth func %u write %d, %u indices, prim %u, viewport %s\n", mv_scene_nd, c, d->blend.color_func, d->blend.color_src, d->blend.color_dst,
			        d->depth_func, d->depth_write, d->count, d->prim, d->viewport_disabled ? "off" : "on");
		mv_scene_draws[mv_scene_nd++] = c;
	}
	if (fetch_ev >= 0 && !b->hud) fetch_narrow(d, &pk, vs, &batch.ev[fetch_ev], vw, sx0, sy0, sx1, sy1);
	b->vp = vp2; b->sc = physical_rect(scene_sx,scene_sy,sx0,sy0,sx1,sy1);
	/* OPT46 Phase C (RECOMP_CODBOD_LIGHT_SCISSOR=1, default OFF): a light volume draw submits the
	 * conservative projected box (the census bounds column: fetch_apply's floor/ceil +1 pad, clamped
	 * to the draw's scissor) instead of the full target. The box is conservative by construction --
	 * gfx_bounds_* ran the draw's own vertex program on the CPU over every distinct vertex with the
	 * same vertex-stage SA words the draw submits (the fetch_narrow precedent; the SA-word patch
	 * hooks below write the FRAGMENT stage only), so samples outside it render nothing and the
	 * narrowing is byte-identical by construction. The copy side is untouched (fetch_narrow above
	 * keeps the draw's scissor); depth and blend state are untouched; every census record is
	 * untouched. Refused, eye-plane-partial, empty-box and non-light draws keep the full scissor.
	 * (The sub-pixel motion-pass jitter, where enabled, stays inside the +1 pad.) */
	if (light_scissor_narrow && !b->hud)
		b->sc = physical_rect(scene_sx,scene_sy,light_scissor_box[0],light_scissor_box[1],light_scissor_box[2],light_scissor_box[3]);
	if (codbod_hud_active == 1 && scene_target.width == 960 && scene_target.height == 544 &&
	    usse_scaleform_canvas(vp)) {
		float hx, hy;
		codbod_canvas_scale(window_aspect_widen(), &hx, &hy);
		const float ox = (1.f - hx) * 480.f * scene_sx, oy = (1.f - hy) * 272.f * scene_sy;
		b->vp.x = ox + hx * b->vp.x; b->vp.w *= hx;
		b->vp.y = oy + hy * b->vp.y; b->vp.h *= hy;
		const int right = (int)ceilf(ox + hx * (b->sc.x + b->sc.w));
		const int bottom = (int)ceilf(oy + hy * (b->sc.y + b->sc.h));
		b->sc.x = (int)floorf(ox + hx * b->sc.x); b->sc.w = right - b->sc.x;
		b->sc.y = (int)floorf(oy + hy * b->sc.y); b->sc.h = bottom - b->sc.y;
	}
	if (b->mv) { const float ex = fmaxf(vp2.x, vp2.x + vp2.w), ey = fmaxf(vp2.y, vp2.y + vp2.h); if (ex > mvt->mv_ew) mvt->mv_ew = ex; if (ey > mvt->mv_eh) mvt->mv_eh = ey; }   /* (the scene's extent in its motion target: fgv_snapshot) */
	if (mv_jit_scene && !b->hud) { codbod_jitter_frame = mv_qframe+1; b->vp.x += mv_jx; b->vp.y += mv_jy; mv_jit_draws++; }   /* (M3 jitter: the motion pass draws with the same viewport, its depth test agrees) */
	else if (codbod_jit_accumulation && !b->hud && codbod_accumulation_mesh(d, pipe)) {
		b->vp.x += mv_jx;
		b->vp.y += mv_jy;
		mv_jit_draws++;
	}
	else if (!b->hud && composite_mesh(d, pipe)) { float jx, jy; mv_jitter(mv_qframe, &jx, &jy); b->vp.x += jx; b->vp.y += jy; mv_jit_draws++; }
	if (batch.bloom_clear && batch.atlas_tiles == batch.n - 1 && !b->hud &&
	    vp2.x == 0 && vp2.y == 0 && vp2.w == 1024 * scene_sx && vp2.h == 256 * scene_sy &&
	    codbod_fast_atlas_readback() && codbod_pyramid_writer(&scene_target, fp, d->fprog)) {
		if (!batch.atlas_tiles) {
			static int split = -1;
			if (split < 0) {
				const char *v = getenv("RECOMP_CODBOD_SPLIT_ATLAS");
				split = v && !strcmp(v, "1");
			}
			batch.can_split = split;
		}
		const int region = atlas_quad_covered_ext(d, &batch.can_split);
		if (region) {
			if (batch.atlas_tiles < 6) batch.atlas_region[batch.atlas_tiles] = (unsigned char)(region - 1);
			batch.atlas_tiles++;
		}
	}
	b->vring_off = vring_off; b->vbytes = vbytes; b->iring_off = iring_off; b->nidx = nverts; b->first_vertex = first_vertex; b->isize = isize; b->ibytes = 4 * iwords;
	b->wring = nwin > 0;
	memcpy(b->tsb, tsb, (size_t)ntsb * sizeof tsb[0]);
	b->nvtsb = vs->nsmp < 16 ? vs->nsmp : 16; memcpy(b->vtsb, vtsb, (size_t)b->nvtsb * sizeof vtsb[0]);
	{	/* the SA words plus the viewport z mapping (see emit_vert_epilogue); the fragment stage's block has the same shape */
		codbod_reference_point_light(d, vp, fp, &vdraw, &fdraw);
		codbod_spotlight_detail(d, vp, fp, &fdraw);
		codbod_light_diffuse(d, vp, fp, &fdraw);
		codbod_local_specular(d, vp, fp, &fdraw);
		codbod_lamp_halo(d, vp, fp, &fdraw);
		codbod_shadow_edges(d, vp, fp, &vdraw, &fdraw);
		if (xp_style && fp) {
			const uint32_t hash = usse_program_hash(fp);
			if (usse_codbod_shadow_font(hash))
				fdraw.sa[CODBOD_XP_STYLE_SA].f = xp_style;
		}
		float bias[2] = {0};
		uint32_t shadow_coverage = forward_ldst ? 0 : codbod_directional_shadow_uniforms(d, fp, bias);
		if (!shadow_coverage && !forward_ldst && fp &&
			codbod_spot_resolve(usse_program_hash(fp), d->fprog))
			shadow_coverage = codbod_shadow_filters_enabled() && shadow_filter_want() > 0;
		memcpy(b->vu.sa, vdraw.sa, sizeof b->vu.sa); memcpy(b->fu.sa, fdraw.sa, sizeof b->fu.sa);
		memset(b->vu.vfetch, 0, sizeof b->vu.vfetch); memset(b->vu.stream, 0, sizeof b->vu.stream); memset(b->fu.vfetch, 0, sizeof b->fu.vfetch); memset(b->fu.stream, 0, sizeof b->fu.stream);   /* (before the point sprites' size and flip below: cleared after them, both were zeroed since 7b823b5) */
		if (forward_ldst) {
			_Static_assert(sizeof b->fu.stream == CODBOD_FORWARD_CASCADE_END - CODBOD_FORWARD_CASCADE_START,
			               "four forward-light cascade matrices fit the fragment stream member");
			memcpy(b->fu.sa + CODBOD_FORWARD_SA, G(d->funiforms + CODBOD_FORWARD_DEFAULT_START),
			       CODBOD_FORWARD_CASCADE_START - CODBOD_FORWARD_DEFAULT_START);
			memcpy(b->fu.stream, G(d->funiforms + CODBOD_FORWARD_CASCADE_START), sizeof b->fu.stream);
			/* Match the interpreter's reads when the current USSE setup leaves SA122 at zero. */
			memcpy(b->fu.sa + CODBOD_FORWARD_DESC_SA, G(CODBOD_FORWARD_DESC_START),
			       CODBOD_FORWARD_DESC_END - CODBOD_FORWARD_DESC_START);
			b->fu.sa[CODBOD_FORWARD_LITERAL_SA] = RD32(forward_literal + 12);
			b->fu.sa[CODBOD_FORWARD_LITERAL_SA + 1] = RD32(forward_literal + 20);
			if (swfall_on() && forward_limit != 0x4200u) {
				static int reported;
				if (!reported) {
					reported = 1;
					fprintf(stderr, "CoD forward-light LDST GPU: frame %llu fprog %#x cascade-limit %#x\n",
					        (unsigned long long)(gpu_frame_no + 1), d->fprog, forward_limit);
				}
			}
			static int logged;
			if (!logged || trace_sync()) {
				logged = 1;
				fprintf(stderr, "    gpu: CoD forward-light LDST %#x GPU draw %u with original shadow and cascade inputs\n", d->fprog, n_gpu_draws);
			}
		} else {
			memcpy(&b->fu.stream[0][0], bias, sizeof bias);
			memcpy(&b->fu.stream[0][2], &shadow_coverage, sizeof shadow_coverage);
			if (bias[0] > 0 || bias[1] > 0) {
				static int logged;
				if (!logged) {
					logged = 1;
					fprintf(stderr, "    gpu: CoD cascade comparison margin %.0f D16 codes, second %.0f\n",
					        bias[0] * 65535.0f, bias[1] * 65535.0f);
				}
			}
		}
		if (codbod_clip_jitter && !b->hud && b->vp.w == vp2.w && b->vp.h == vp2.h &&
		    vp2.w > 0 && vp2.h > 0 && (b->vp.x != vp2.x || b->vp.y != vp2.y)) {
			/* Identical subpixel offset in clip space. Y points down in the viewport.
			 * The integer viewport and scissor retain all four edges. */
			const float delta[2] = {2.f * (b->vp.x - vp2.x) / vp2.w, -2.f * (b->vp.y - vp2.y) / vp2.h};
			memcpy(&b->vu.stream[0][2], delta, sizeof delta);
			b->vp = vp2;
		}
		b->vu.vfetch[3] = 0x3f800000u;   /* the fetch prologue's opaque 0 and 1.0f in .z/.w (emit_vertex_fetch; every draw, harmless for the rest) */
		int vz_on = d->viewport_set && !d->viewport_disabled;
		b->vu.viewport_z[0] = b->fu.viewport_z[0] = vz_on ? d->vp_zoff : 0.0f; b->vu.viewport_z[1] = b->fu.viewport_z[1] = vz_on ? d->vp_zscale : 1.0f;
		b->vu.viewport_z[2] = b->vu.viewport_z[3] = b->fu.viewport_z[2] = b->fu.viewport_z[3] = 0;
		if (d->viewport_set && d->viewport_disabled && !g_points_draw) { b->vu.viewport_z[2] = 2.0f / (float)vw; b->vu.viewport_z[3] = 2.0f / (float)scene_entry->height; }   /* (emit_vert_epilogue's pixel -> clip mapping) */
		if (g_points_draw) {   /* point sprites: half a target pixel in NDC per axis, signed for the screen's directions (gfx_soft.c's render_points_interp) */
			float kx, ky; int ydown, xleft = 0;
			if (d->viewport_set && d->viewport_disabled) { kx = ky = 1; ydown = 1; }
			else if (d->viewport_set) { kx = fabsf(d->vp_xscale); ky = fabsf(d->vp_yscale); ydown = d->vp_yscale > 0; xleft = d->vp_xscale < 0; }
			else { kx = scene_target.width * 0.5f; ky = scene_target.height * 0.5f; ydown = 0; }
			if (!(kx > 0)) kx = 1;
			if (!(ky > 0)) ky = 1;
			b->vu.viewport_z[2] = 0.5f * (xleft ? -1.0f : 1.0f) / kx; b->vu.viewport_z[3] = 0.5f * (ydown ? 1.0f : -1.0f) / ky;
			float size = d->point_line_width ? (float)d->point_line_width : 1.0f, flip = d->polygon_mode == 2 ? 1.0f : 0.0f;   /* POINT_10UV */
			memcpy(&b->vu.vfetch[0], &size, 4); memcpy(&b->vu.vfetch[1], &flip, 4);
		}
		if (g_lines_draw) {   /* lines: x/w and y/w units per target pixel (gfx.h's gfx_line_pixels), for the offsets in their records */
			float kx, ky; gfx_line_pixels(d, scene_target.width, scene_target.height, &kx, &ky);
			float sx = 1.0f / kx, sy = 1.0f / ky; memcpy(&b->vu.vfetch[0], &sx, 4); memcpy(&b->vu.vfetch[1], &sy, 4);
		}
		memset(b->vu.win, 0, sizeof b->vu.win); memset(b->fu.win, 0, sizeof b->fu.win); memcpy(b->vu.win, win, (size_t)nwin * sizeof win[0]);
		if (fs->nldst) memcpy(b->fu.win, ldst_win, (size_t)(fs->nldst < 8 ? fs->nldst : 8) * sizeof ldst_win[0]);   /* the fragment LDST targets (emit_ldst_target) */
		b->fu.tex_srgb[0] = srgb_dec; b->fu.tex_srgb[1] = srgb_enc;
		/* Low 16 bits select scaled texture units. The high bit lets a
		 * shared light shader recognize an already rounded RGBA16F snapshot
		 * without splitting its shader key or invalidating warm pipelines. */
		b->fu.tex_srgb[2] = scaled_units | (pipe->fetch && scene_entry->kind == TK_F16 ? USSE_SNAPSHOT_RGBA16F : 0);
		for (int u = 0; u < 16; u++) {   /* each unit's texture LOD bias (usse_spirv.c sample_lod) */
			b->fu.lod_bias[u] = d->tex[u].data ? GFX_TEX_LOD_BIAS(d->tex[u].format) : 0.0f;
			b->vu.lod_bias[u] = d->vtex[u].data ? GFX_TEX_LOD_BIAS(d->vtex[u].format) : 0.0f;
		}
		b->fu.lod_bias[2] += codbod_window_emission_bias(d, fp, (int)SDL_max(1.f, SDL_min(cod_ratio(scene_sx,COD_X),cod_ratio(scene_sy,COD_Y))));
		b->vu.tex_srgb[0] = v_srgb_dec; b->vu.tex_srgb[1] = v_srgb_enc; b->vu.tex_srgb[2] = v_scaled;   /* the vertex stage's own units */ b->vu.tex_srgb[3] = b->fu.tex_srgb[3] = snap_scale(snap_mask);   /* snap_fetch: x | y << 16, the snapped target's scale */
		/* the GPU-side fetch's lowest index and each stream copy's ring word offset (emit_vertex_fetch); zeros for the packer's records (cleared above) */
		if (canon_vary_on()) { b->fu.vfetch[2] = usse_spirv_vary_ncomp(vl, 0); b->fu.vfetch[3] = usse_spirv_vary_ncomp(vl, 1); }   /* (the vertex program's component counts: canonical varyings) */
		if (fs->pcf && d->tex[fs->pcf_unit].width && d->tex[fs->pcf_unit].height) {   /* filtered shadows: the grid step in UV (usse_spirv_set_pcf), in the shadow map's 1x texels */
			float texels = shadow_filter_want() >= 2 ? 2.0f : 1.0f, su = texels / d->tex[fs->pcf_unit].width, sv = texels / d->tex[fs->pcf_unit].height;
			memcpy(&b->fu.vfetch[0], &su, 4); memcpy(&b->fu.vfetch[1], &sv, 4);
		}
		if (plan.gpu) { b->vu.vfetch[0] = lo; b->vu.vfetch[1] = (uint32_t)plan.nst;   /* (point sprites never fetch on the GPU: vf_plan) */ for (int m = 0; m < plan.nst; m++) { b->vu.stream[plan.st[m].s][0] = vf_stream_w[plan.st[m].s]; b->vu.stream[plan.st[m].s][1] = d->stride[plan.st[m].s]; } }
	}
	if (b->mv) {   /* the motion pass's vertex shader (the program's motion variant) and the draw's SA of the previous frame */
		g_motion_draw = 1; ShaderEntry *mvs = g_points_draw || g_lines_draw ? 0 : get_shader(d->vprog, vp, 0, vl, 0, vsa_for_smp, -1, vcube_mask, 0, plan.gpu ? &plan.vf : 0, plan.hash); g_motion_draw = 0;
		if (mvs) {
			pipe->mv_vse = mvs; b->pvu = b->vu;
			if (mv_psa) memcpy(b->pvu.sa, mv_psa, sizeof b->pvu.sa);
			else if (!vs->nldst && mv_npend < 64) { mv_pend_d[mv_npend].idx = (int)(b - batch.d); mv_pend_d[mv_npend].gen = batch_gen; mv_pend_d[mv_npend++].vprog = d->vprog; }   /* (a sibling may match later in this batch) */
			if (mv_sib_fresh == d->vprog) {   /* this draw matched: the same program's earlier unmatched draws in this batch take its shared words */
				const MvSib *sib = mv_sib_find(d->vprog);
				for (int i = 0; sib && i < mv_npend; ) {
					if (mv_pend_d[i].vprog != d->vprog || mv_pend_d[i].gen != batch_gen) { i++; continue; }
					BatchDraw *pb = &batch.d[mv_pend_d[i].idx];
					if (pb->mv) { mv_sib_apply(pb->pvu.sa, pb->vu.sa, sib); mv_sib_late++; }
					mv_pend_d[i] = mv_pend_d[--mv_npend];
				}
			}
			if (vs->nldst) {   /* LDST windows: the previous frame's (M2), else this frame's pointers and windows (no pose motion) */
				mv_windowed++;
				if (mv_npwin) { memset(b->pvu.win, 0, sizeof b->pvu.win); memcpy(b->pvu.win, mv_pwin, (size_t)mv_npwin * sizeof mv_pwin[0]); mv_posed++; }
				else for (int i = 0; i < vs->nldst && i < 8; i++) { int w = vs->ldst_sa[i]; if (w >= 0 && w < 256) b->pvu.sa[w] = b->vu.sa[w]; }
			}
		} else b->mv = 0;
	}
	if (flip_trace.geometry) {
		flip_trace.submitted++;
		flip_trace.submitted_indices += d->count;
		flip_trace.depth = scene_depth_entry ? scene_depth_entry->zgen : 0;
	}
	if (d->vis_addr) vis_query_add(d, vs, scene_target.depth != 0, scene_entry->kind, ds_depth_ok, ds_stencil_ok, cull_sdl);
	/* what the draw writes, as views and the guest-memory syncs see it: the colour target always;
	 * the depth/stencil surface only when the pipeline can change it (a depth or stencil write, or
	 * the scene's first batch clearing it), and its depth plane (what its X8U24 view reads) only on
	 * a depth write or clear -- a bump per draw made Unit 13's lighting pass, which samples its own
	 * depth while each light's stencil volume writes stencil with depth writes off, rebuild that view,
	 * and so flush the batch, before every draw */
	/* Preserve reconstruction through later HUD draws, never across reuse. */
	const int keep_reconstruction = reconstructed_units ||
	    (scene_entry->reconstructed_frame == mv_qframe + 1 && scene_entry->reconstructed_gen == scene_entry->gen);
	scene_entry->gpu_dirty = 1; scene_entry->gen = ++write_clock; scene_first_draw = 0;
	if (scene_entry == mv_lit_cur || scene_entry == mv_lit) {
        scene_entry->graded_queue = mv_qframe + 1;
        scene_entry->graded_gen = scene_entry->gen;
    }
    scene_entry->reconstructed_gen = keep_reconstruction ? scene_entry->gen : 0;
	scene_entry->reconstructed_frame = keep_reconstruction ? mv_qframe + 1 : 0;
	{	/* the pixels it can change: its region clip and, for triangles, its viewport (clip space ends there), a pixel's margin */
		int x0 = cur_wx0, y0 = cur_wy0, x1 = cur_wx1, y1 = cur_wy1;
		if (d->viewport_set && !d->viewport_disabled && !g_points_draw && !g_lines_draw) {
			const float ax = fabsf(d->vp_xscale), ay = fabsf(d->vp_yscale);
			const int vx0 = (int)floorf(d->vp_xoff - ax) - 1, vx1 = (int)ceilf(d->vp_xoff + ax) + 1, vy0 = (int)floorf(d->vp_yoff - ay) - 1, vy1 = (int)ceilf(d->vp_yoff + ay) + 1;
			if (vx0 > x0) x0 = vx0; if (vy0 > y0) y0 = vy0; if (vx1 < x1) x1 = vx1; if (vy1 < y1) y1 = vy1;
		}
		box_add(scene_entry, x0, y0, x1, y1);
	}
	if (scene_depth_entry && scene_target.depth) {
		int st_on = ds_stencil_ok && (d->stencil_func != 7 || d->stencil_fail || d->depth_fail || d->depth_pass);   /* get_pipeline's enable_stencil_test */
		int zwrites = ds_clear || (ds_depth_ok && d->depth_write);
		int writes = zwrites || (st_on && d->stencil_wmask && (d->stencil_fail || d->depth_fail || d->depth_pass));
		if (!scene_ds_memory) scene_depth_entry->gpu_newer = 1;   /* (a scene that doesn't store it leaves memory the surface's) */
		if (writes) scene_depth_entry->gen = ++write_clock;
		if (zwrites) scene_depth_entry->zgen = scene_depth_entry->gen;
	}
	t_pass += us_now() - trc0;
	if (check_pre) batch_flush("RECOMP_GFX_CHECK");   /* the check reads this draw's own result */
	t_total += us_now() - td0 - (t_flush - tf0);   /* the flushes inside this draw counted themselves */

	if (check_pre) { gfx_check_draw(d, scene_entry, scene_target.depth != 0, check_pre, check_pre_bytes); free(check_pre); }
}

/* ---------------------------------------------------------------- GPU timing (RECOMP_GPU_FENCE_STATS=1)
 * How long the GPU itself takes per presented frame. The host never waits for the GPU at present (the
 * game sees its kick complete at once), so frame times and the render thread's host time say nothing
 * about GPU execution. On: after every scene submit (batch_flush) and at every present an empty
 * command buffer goes in with a fence, "a mark". The queue runs in order, so a mark's completion is
 * the completion of everything submitted before it. A polling thread (100 us) stamps each mark's
 * completion (SDL_QueryGPUFence is an atomic read on the Metal backend); the GPU's own time between
 * marks is busy_i = done_i - max(done_{i-1}, submit_i) (nothing of mark i's work can start before it
 * was submitted), summed per presented frame. One stderr line a second: busy ms/frame, the busiest
 * frame, the present mark's submit->done latency (how far the GPU runs behind the game) and how many
 * presents were still in flight at each present. RECOMP_GPU_FENCE_TRACE=1 prints every mark: in a
 * replay (gfxreplay calls gfx_gpu_fence_stats_finish) mark k is scene k, so the per-scene GPU cost of
 * a captured frame. Off, nothing here runs and no command buffer is added. */
#include <pthread.h>
typedef struct { SDL_GPUFence *f; uint64_t submit, done; int state, present; uint64_t frame; char tag[320]; } FenceMark;   /* state 0 free, 1 pending, 2 done (fences released on the render thread); tag: what the command buffer before this mark held (batch_flush), frame: gpu_frame_no at submit -- both for RECOMP_GPU_FENCE_TRACE */
#define NFM 1024
static FenceMark fm[NFM]; static int fm_w, fm_r;   /* ring: written at fm_w, folded from fm_r, both in submit order */
static pthread_mutex_t fm_m = PTHREAD_MUTEX_INITIALIZER;
static int fence_stats_on(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_GPU_FENCE_STATS"); v = e && *e && *e != '0'; } return v; }
static void *fm_poll(void *arg) {
	(void)arg;
	for (;;) {
		usleep(100);
		pthread_mutex_lock(&fm_m);
		for (int i = fm_r; i != fm_w; i = (i + 1) % NFM) if (fm[i].state == 1 && fm[i].f && SDL_QueryGPUFence(gpu(), fm[i].f)) { fm[i].done = fm_now(); fm[i].state = 2; }
		const int idle = fm_r == fm_w;   /* INSTR-31 phase 2 (energy): no mark in flight, poll at 1 ms instead of 10 kHz; the measurement only loses up to 1 ms of stamp precision while idle */
		pthread_mutex_unlock(&fm_m);
		if (idle) usleep(900);
	}
	return 0;
}
static struct { uint64_t last_done, last_report, acc_busy, frame_acc, max_frame, acc_lat, max_lat, acc_inflight, max_inflight; uint32_t nframes, nmarks, npresent; } fmst;
static void fence_mark(int present) {
	static int started; if (!started) { started = 1; pthread_t t; pthread_create(&t, 0, fm_poll, 0); pthread_detach(t); }
	pthread_mutex_lock(&fm_m);
	/* fold the completed marks, in submit order, stopping at the first still pending (completion order is submission order) */
	while (fm_r != fm_w && fm[fm_r].state == 2) {
		FenceMark *e = &fm[fm_r];
		uint64_t start = fmst.last_done > e->submit ? fmst.last_done : e->submit, busy = e->done > start ? e->done - start : 0;
		uint64_t idle = fmst.last_done && e->submit > fmst.last_done ? e->submit - fmst.last_done : 0;   /* the GPU had nothing queued between the previous mark's completion and this one's submit */
		if (e->done > fmst.last_done) fmst.last_done = e->done;
		fmst.acc_busy += busy; fmst.frame_acc += busy; fmst.nmarks++;
		{ static int tr = -1; if (tr < 0) { const char *te = getenv("RECOMP_GPU_FENCE_TRACE"); tr = te && *te && *te != '0'; }
		  if (tr) fprintf(stderr, "    gpu fence mark %u%s: busy %.2f ms, submit->done %.2f ms, idle before %.2f ms [f%llu %s]\n", fmst.nmarks, e->present ? " (present)" : "", busy / 1e3, (e->done - e->submit) / 1e3, idle / 1e3, (unsigned long long)e->frame, e->tag); }
		if (e->present) { uint64_t lat = e->done - e->submit; fmst.acc_lat += lat; if (lat > fmst.max_lat) fmst.max_lat = lat; if (fmst.frame_acc > fmst.max_frame) fmst.max_frame = fmst.frame_acc;
			if (fence_stats_on()) { sync_busy_us = fmst.frame_acc; sync_busy_frame = e->frame + 1; sync_busy_latency_us = lat; sync_busy_known = 1; }   /* INSTR-28 R0: the GPU-busy proxy of presented frame e->frame (display.c's 1-based number); known one or more presents late. Also what gfx_gpu_frame_gpu_busy() hands INSTR-26's frame-time CSV */
			fmst.frame_acc = 0; fmst.nframes++; }
		SDL_ReleaseGPUFence(gpu(), e->f); e->f = 0; e->state = 0;
		fm_r = (fm_r + 1) % NFM;
	}
	if (present) { uint32_t inflight = 0; for (int i = fm_r; i != fm_w; i = (i + 1) % NFM) if (fm[i].present) inflight++; fmst.acc_inflight += inflight; if (inflight > fmst.max_inflight) fmst.max_inflight = inflight; fmst.npresent++;
		if (sync_instr_on()) sync_row.inflight = inflight; }   /* INSTR-28 R0: the GPU's queue depth, in presents, at this present */
	if ((fm_w + 1) % NFM != fm_r) {
		FenceMark *e = &fm[fm_w];
		SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
		if (cmd) { e->f = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd); e->submit = fm_now(); e->present = present; e->state = e->f ? 1 : 0; e->frame = gpu_frame_no; if (present) memcpy(e->tag, "present", sizeof "present"); else memcpy(e->tag, fm_tag, sizeof e->tag); if (e->f) fm_w = (fm_w + 1) % NFM; }
	}
	pthread_mutex_unlock(&fm_m);
}
static void fence_stats_report(const char *why) {
	uint64_t now = fm_now(); if (!fmst.last_report) fmst.last_report = now;
	fprintf(stderr, "    gpu fence (%s): %u frames done, gpu busy %.1f ms/frame (max %.1f), %.0f%% of %.2f s busy (%u marks), present submit->done latency avg %.1f ms (max %.1f), frames in flight at present avg %.2f (max %llu)\n",
	        why, fmst.nframes, fmst.nframes ? fmst.acc_busy / 1e3 / fmst.nframes : fmst.acc_busy / 1e3, fmst.max_frame / 1e3, now > fmst.last_report ? 100.0 * fmst.acc_busy / (double)(now - fmst.last_report) : 0.0, (now - fmst.last_report) / 1e6, fmst.nmarks,
	        fmst.nframes ? fmst.acc_lat / 1e3 / fmst.nframes : 0.0, fmst.max_lat / 1e3, fmst.npresent ? (double)fmst.acc_inflight / fmst.npresent : 0.0, (unsigned long long)fmst.max_inflight);
	fmst.last_report = now; fmst.acc_busy = fmst.max_frame = fmst.acc_lat = fmst.max_lat = fmst.acc_inflight = fmst.max_inflight = 0; fmst.nframes = fmst.nmarks = fmst.npresent = 0;
}
static void fence_stats_present(void) {
	fence_mark(1);
	uint64_t now = fm_now(); if (!fmst.last_report) fmst.last_report = now;
	if (now - fmst.last_report >= 1000000) fence_stats_report("1 s");
}
/* ---- INSTR-28 R0: the per-frame row, the bounded CSV and the 1 Hz summary (the accounting block at the top
 * of this file has the contract). Read-only towards rendering: no submit, no wait, no ordering change; the
 * frame counters are snapshotted (and only reset here when neither the stats nor the hitch log consumes
 * them). Everything is behind sync_instr_on(); unset, the two call sites are cached branches. */
#define SYNC_CSV_MAX_ROWS 60000u
#define SYNC_CSV_MAX_BYTES (8u << 20)
static struct { FILE *f; int tried, disabled; uint32_t rows; uint64_t bytes; } sync_csv;
static int sync_csv_on(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_GPU_SYNC_CSV"); v = e && *e; } return v; }
static int sync_present_mode(void) {   /* 0 driver default, 1 fifo/vsync, 2 headless (the same resolution INSTR-26's CSV uses) */
	static int v = -2;
	if (v == -2) {
		extern int window_active(void);
		const char *pe = getenv("RECOMP_PRESENT_MODE");
		if (pe && *pe) v = !strcmp(pe, "fifo") ? 1 : !strcmp(pe, "headless") ? 2 : 0;
		else if (!window_active()) v = 2;
		else { char vs[8]; settings_str("vsync", "off", vs, sizeof vs); v = !strcmp(vs, "on") ? 1 : 0; }
	}
	return v;
}
static const char *sync_present_mode_str(void) { const int m = sync_present_mode(); return m == 1 ? "fifo" : m == 2 ? "headless" : "default"; }
static void sync_capture_counts(void) {   /* the frame's renderer counters, before the stats/hitch consumers reset them */
	sync_row.draws = __atomic_load_n(&n_gpu_draws, __ATOMIC_RELAXED);
	sync_row.sw_draws = __atomic_load_n(&n_fallback, __ATOMIC_RELAXED);
	sync_row.flushes = n_batch_cmd;
	sync_row.t_total_us = t_total;
	for (int i = 0; i < WORK_COUNT; i++) {
		const uint64_t total = __atomic_load_n(&sync_work[i], __ATOMIC_RELAXED);
		sync_work_frame[i] = total - sync_work_prev[i];
		sync_work_prev[i] = total;
	}
	if (!gpu_stats_on() && !hitch_log()) {   /* this instrument is the only consumer: reset them for the next frame */
		__atomic_store_n(&n_gpu_draws, 0, __ATOMIC_RELAXED); __atomic_store_n(&n_fallback, 0, __ATOMIC_RELAXED);
		n_batch_cmd = 0; t_total = 0;
	}
}
static void sync_csv_open(void) {
	sync_csv.tried = 1;
	const char *path = getenv("RECOMP_GPU_SYNC_CSV");
	if (!path || !*path) return;
	sync_csv.f = fopen(path, "w");
	if (!sync_csv.f) { fprintf(stderr, "RECOMP_GPU_SYNC_CSV: cannot write %s\n", path); sync_csv.disabled = 1; return; }
	setvbuf(sync_csv.f, NULL, _IOLBF, 0);   /* line-buffered: a row is on disk when the frame is done */
	extern int window_active(void);
	fprintf(sync_csv.f, "# codbod-gpu-sync/2\n");
	fprintf(sync_csv.f, "# meta: present_mode=%s render_scale=%d window=%d fence_stats=%d\n", sync_present_mode_str(), gfx_gpu_render_scale(), window_active(), fence_stats_on() ? 1 : 0);
	fprintf(sync_csv.f, "frame,wall_us,present_us,draws,sw_draws,flushes,t_total_ms,tgt_downloads,t_tgt_download_wait_us,readback_requests,readback_bytes,readback_targets,readback_waits,readback_wait_us,submit_waits,submit_wait_us,ring_waits,ring_wait_us,other_waits,other_wait_us,gpu_busy_us,gpu_busy_frame,present_latency_us,inflight,present_mode,render_scale,shader_builds,shader_translate_us,shader_compile_us,pipeline_builds,pipeline_compile_us,texture_uploads,texture_upload_us,prebuilt_shader_first_uses,prebuilt_pipeline_first_uses,pvrtc_predecode_uses,deferred_uploads\n");
}
static struct {   /* the 1 Hz summary's accumulator */
	uint64_t last_report_us, waits_us[SYNC_NWAITS], rb_bytes, busy_us, busy_max, lat_sum, lat_max, inf_sum;
	uint32_t frames, waits_n[SYNC_NWAITS], rb_req, busy_n, inf_max;
} sync_sum;
static uint64_t sync_sum_last_busy_frame;   /* (outside the accumulator: a report must not recount the frame it last saw) */
static void sync_summary_report(void) {
	uint64_t now = plat_now_us();
	if (!sync_sum.last_report_us) { sync_sum.last_report_us = now; return; }
	if (now - sync_sum.last_report_us < 1000000) return;
	const double secs = (double)(now - sync_sum.last_report_us) / 1e6;
	const double inf = sync_sum.frames ? (double)sync_sum.inf_sum / sync_sum.frames : 0.0;
	if (sync_sum.busy_n) {
		diagnostic_line("    gpu sync (1 s): %u frames, gpu busy %.1f ms/frame (max %.1f, %u measured, %.1f%% of %.2f s), present latency avg %.1f max %.1f ms, frames in flight avg %.2f max %u; waits: submit %.2f ms (%u), readback %.2f ms (%u), ring %.2f ms (%u), download %.2f ms (%u), other %.2f ms (%u); readback requests %u, %llu B; mode %s scale %d\n",
		        sync_sum.frames, sync_sum.busy_us / 1e3 / sync_sum.busy_n, sync_sum.busy_max / 1e3, sync_sum.busy_n, 100.0 * sync_sum.busy_us / (1e6 * secs), secs,
		        sync_sum.lat_sum / 1e3 / sync_sum.busy_n, sync_sum.lat_max / 1e3, inf, sync_sum.inf_max,
		        sync_sum.waits_us[SYNC_SUBMIT] / 1e3, sync_sum.waits_n[SYNC_SUBMIT], sync_sum.waits_us[SYNC_READBACK] / 1e3, sync_sum.waits_n[SYNC_READBACK],
		        sync_sum.waits_us[SYNC_RING] / 1e3, sync_sum.waits_n[SYNC_RING], sync_sum.waits_us[SYNC_DOWNLOAD] / 1e3, sync_sum.waits_n[SYNC_DOWNLOAD],
		        sync_sum.waits_us[SYNC_OTHER] / 1e3, sync_sum.waits_n[SYNC_OTHER],
		        sync_sum.rb_req, (unsigned long long)sync_sum.rb_bytes, sync_present_mode_str(), gfx_gpu_render_scale());
	} else {
		diagnostic_line("    gpu sync (1 s): %u frames, gpu busy n/a (fence stats off; RECOMP_GPU_FENCE_STATS>=2 measures it), frames in flight avg %.2f max %u; waits: submit %.2f ms (%u), readback %.2f ms (%u), ring %.2f ms (%u), download %.2f ms (%u), other %.2f ms (%u); readback requests %u, %llu B; mode %s scale %d\n",
		        sync_sum.frames, inf, sync_sum.inf_max,
		        sync_sum.waits_us[SYNC_SUBMIT] / 1e3, sync_sum.waits_n[SYNC_SUBMIT], sync_sum.waits_us[SYNC_READBACK] / 1e3, sync_sum.waits_n[SYNC_READBACK],
		        sync_sum.waits_us[SYNC_RING] / 1e3, sync_sum.waits_n[SYNC_RING], sync_sum.waits_us[SYNC_DOWNLOAD] / 1e3, sync_sum.waits_n[SYNC_DOWNLOAD],
		        sync_sum.waits_us[SYNC_OTHER] / 1e3, sync_sum.waits_n[SYNC_OTHER],
		        sync_sum.rb_req, (unsigned long long)sync_sum.rb_bytes, sync_present_mode_str(), gfx_gpu_render_scale());
	}
	memset(&sync_sum, 0, sizeof sync_sum); sync_sum.last_report_us = now;
}
static void sync_emit(void) {
	if (!sync_instr_on()) return;
	uint64_t now = plat_now_us();
	sync_row.wall_us = now;
    static int split_trace = -1;
    if (split_trace < 0) {
        const char *opt = getenv("RECOMP_GPU_SPLIT_TRACE");
        split_trace = opt && *opt && *opt != '0';
    }
    if (split_trace) {
        fprintf(stderr, "readback split frame=%llu display_us=%llu locked_us=%llu\n",
            (unsigned long long)gpu_frame_no, (unsigned long long)sync_row.rb_pre_us,
            (unsigned long long)(sync_row.waits_us[SYNC_READBACK] - sync_row.rb_pre_us));
    }
	sync_row.present_delta_us = sync_last_present_us && now > sync_last_present_us ? now - sync_last_present_us : 0;
	sync_last_present_us = now;
	if (sync_csv_on()) {
		if (!sync_csv.tried) sync_csv_open();
		if (sync_csv.f && !sync_csv.disabled) {
			if (sync_csv.rows >= SYNC_CSV_MAX_ROWS || sync_csv.bytes >= SYNC_CSV_MAX_BYTES) {
				fprintf(stderr, "RECOMP_GPU_SYNC_CSV: capped at %u rows / %llu bytes, stopped\n", sync_csv.rows, (unsigned long long)sync_csv.bytes);
				fclose(sync_csv.f); sync_csv.f = NULL; sync_csv.disabled = 1;
			} else {
				char busy[24] = "", bframe[24] = "", lat[24] = "", targets[64] = "";
				if (sync_busy_known) {   /* (the last completed presented frame's proxy: frozen if the GPU is still behind) */
					snprintf(busy, sizeof busy, "%llu", (unsigned long long)sync_busy_us);
					snprintf(bframe, sizeof bframe, "%llu", (unsigned long long)sync_busy_frame);
					snprintf(lat, sizeof lat, "%llu", (unsigned long long)sync_busy_latency_us);
				}
				for (int i = 0; i < (int)sync_row.rb_targets_n && i < 4; i++) { int at = (int)strlen(targets); snprintf(targets + at, sizeof targets - (size_t)at, "%s0x%x", i ? "|" : "", sync_row.rb_targets[i]); }
				int n = fprintf(sync_csv.f, "%llu,%llu,%llu,%u,%u,%u,%.3f,%u,%llu,%u,%llu,%s,%u,%llu,%u,%llu,%u,%llu,%u,%llu,%s,%s,%s,%u,%s,%d,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu\n",
				        (unsigned long long)gpu_frame_no, (unsigned long long)sync_row.wall_us, (unsigned long long)sync_row.present_delta_us,
				        sync_row.draws, sync_row.sw_draws, sync_row.flushes, sync_row.t_total_us / 1e3,
				        sync_row.waits_n[SYNC_DOWNLOAD], (unsigned long long)sync_row.waits_us[SYNC_DOWNLOAD],
				        sync_row.rb_requests, (unsigned long long)sync_row.rb_bytes, targets,
				        sync_row.waits_n[SYNC_READBACK], (unsigned long long)sync_row.waits_us[SYNC_READBACK],
				        sync_row.waits_n[SYNC_SUBMIT], (unsigned long long)sync_row.waits_us[SYNC_SUBMIT],
				        sync_row.waits_n[SYNC_RING], (unsigned long long)sync_row.waits_us[SYNC_RING],
				        sync_row.waits_n[SYNC_OTHER], (unsigned long long)sync_row.waits_us[SYNC_OTHER],
				        busy, bframe, lat, sync_row.inflight, sync_present_mode_str(), gfx_gpu_render_scale(),
				        (unsigned long long)sync_work_frame[WORK_SHADER], (unsigned long long)sync_work_frame[WORK_TRANSLATE],
				        (unsigned long long)sync_work_frame[WORK_COMPILE], (unsigned long long)sync_work_frame[WORK_PIPELINE],
				        (unsigned long long)sync_work_frame[WORK_PIPE_COMPILE], (unsigned long long)sync_work_frame[WORK_TEXTURE],
				        (unsigned long long)sync_work_frame[WORK_TEXTURE_US], (unsigned long long)sync_work_frame[WORK_READY_SHADER],
				        (unsigned long long)sync_work_frame[WORK_READY_PIPELINE], (unsigned long long)sync_work_frame[WORK_PVRTC_USES],
				        (unsigned long long)sync_work_frame[WORK_DEFERRED]);
				if (n > 0) { sync_csv.rows++; sync_csv.bytes += (uint64_t)n; }
			}
		}
	}
	sync_sum.frames++;
	for (int k = 0; k < SYNC_NWAITS; k++) { sync_sum.waits_n[k] += sync_row.waits_n[k]; sync_sum.waits_us[k] += sync_row.waits_us[k]; }
	sync_sum.rb_req += sync_row.rb_requests; sync_sum.rb_bytes += sync_row.rb_bytes;
	sync_sum.inf_sum += sync_row.inflight; if (sync_row.inflight > sync_sum.inf_max) sync_sum.inf_max = sync_row.inflight;
	if (sync_busy_known && sync_sum_last_busy_frame != sync_busy_frame) {   /* one sample per frame, whichever present observed it complete */
		sync_sum_last_busy_frame = sync_busy_frame; sync_sum.busy_n++; sync_sum.busy_us += sync_busy_us;
		if (sync_busy_us > sync_sum.busy_max) sync_sum.busy_max = sync_busy_us;
		sync_sum.lat_sum += sync_busy_latency_us; if (sync_busy_latency_us > sync_sum.lat_max) sync_sum.lat_max = sync_busy_latency_us;
	}
	sync_summary_report();
	memset(&sync_row, 0, sizeof sync_row);
}
int gfx_gpu_frame_gpu_busy(uint64_t *busy_us, uint64_t *busy_frame) {   /* gfx.h: for display.c's RECOMP_FRAMETIME_CSV (INSTR-26's writer, change-requested: this file does not edit it) */
	if (!fence_stats_on() || !sync_busy_known) return 0;
	if (busy_us) *busy_us = sync_busy_us;
	if (busy_frame) *busy_frame = sync_busy_frame;
	return 1;
}
/* a replay (gfxreplay.c): wait for every mark, then report what the GPU took for the frame(s) drawn */
void gfx_gpu_fence_stats_finish(void) {
	if (!fence_stats_on() || !gpu()) return;
	fence_mark(1);   /* (a present mark after everything: the last frame's total lands) */
	for (int k = 0; k < 20000; k++) { int pending = 0; pthread_mutex_lock(&fm_m); for (int i = fm_r; i != fm_w; i = (i + 1) % NFM) if (fm[i].state == 1) pending = 1; pthread_mutex_unlock(&fm_m); if (!pending) break; usleep(500); }
	fence_mark(0); fence_stats_report("finish");
}

/* a render scale change (F2), between frames: every target goes to guest memory at the old scale and
 * every GPU surface is dropped -- targets come back from guest memory at the new one; depth/stencil
 * surfaces start over (a scene that force-loads one this frame preloads it from guest memory, which
 * the GPU never wrote: one frame's depth may be wrong) */
static void apply_render_scale(int n) {
	batch_flush("render scale change"); readbacks_complete(0, ~0u);
	for (int i = 0; i < ntargets; i++) { TargetEntry *e = &targets[i]; if (e->gpu_dirty) { sync_why = "(render scale change)"; target_download_to_guest(e); } target_release(e); }
	ntargets = 0;
	target_release(&scratch_entry); memset(&scratch_entry, 0, sizeof scratch_entry);
	for (int i = 0; i < MAXDEPTHG; i++) {
		DepthEntry *d = &depthsg[i];
		if (d->tex) SDL_ReleaseGPUTexture(gpu(), d->tex); if (d->pre_z) SDL_ReleaseGPUTexture(gpu(), d->pre_z); if (d->pre_s) SDL_ReleaseGPUTexture(gpu(), d->pre_s);
		if (d->stored) SDL_ReleaseGPUTexture(gpu(), d->stored);
		memset(d, 0, sizeof *d);
	}
	for (int i = 0; i < nviews; i++) {
		TexEntry *v = &views[i];
		if (v->tex) SDL_ReleaseGPUTexture(gpu(), v->tex);
		for (int a = 0; a < 4; a++) for (int b = 0; b < 2; b++) for (int c = 0; c < 3; c++) for (int d = 0; d < 3; d++) if (v->samp[a][b][c][d]) SDL_ReleaseGPUSampler(gpu(), v->samp[a][b][c][d]);
		memset(v, 0, sizeof *v);
	}
	nviews = 0;
	scene_entry = 0; scene_depth_entry = 0;
	rscale = n; rscale_x = want_rscale_x(n); metrics_set_render_scale(n);
	settings_set_int("render_scale", n); settings_save();   /* F2 / the menu: kept for the next run */
	fprintf(stderr, "gpu: render scale %dx (%dx horizontally)\n", n, rscale_x);
}
/* ---- F5's frame history (RECOMP_FRAME_HISTORY=n presents, default 180 with a window: 3 s at 60 fps, 0 off). A flicker of a frame or two
 * (Killzone's HUD, 2026-10-25) is over before F12's capture starts: the capture caught the frame after it. So the last n
 * presented frames are kept, small, on the GPU (one blit each, 480 pixels wide), with what drew into each displayed buffer
 * (disp_note), and F5 (window.c) writes them out: a line a frame to the log, the pictures to captures/f5_<frame>/. Few draws in
 * a flickered frame = the game didn't draw it; the same count = this renderer lost it. */
#define HIST_MAX 256
#define HIST_W 480u
typedef struct { uint64_t frame; uint32_t base, n[4]; uint8_t from_gpu, img, nsc; SceneRec sc[SCENE_RECS]; } HistRec;
static HistRec hist[HIST_MAX]; static uint32_t hist_head;   /* presents recorded; the newest in slot (hist_head - 1) % hist_len() */
static SDL_GPUTexture *hist_tex[HIST_MAX]; static uint32_t hist_w, hist_h;
static int hist_save_mark;   /* an F5 waiting for the next present (its mark number) */
static uint32_t hist_len(void) {
	static int v = -1;
	if (v < 0) {
		extern int window_active(void); const char *e = getenv("RECOMP_FRAME_HISTORY");
		if (e) v = atoi(e);
		else {
			const RecompPolicy *p = recomp_runtime_policy();   /* INSTR-31 phase 2: the tier's history (MID 120, LOW 60, HANDHELD 0) */
			v = p->tier != RECOMP_TIER_LEGACY ? p->frame_history : window_active() ? 180 : 0;
		}
		v = v < 0 ? 0 : v > HIST_MAX ? HIST_MAX : v;
	}
	return (uint32_t)v;
}
void gfx_gpu_history_save(int mark) { __atomic_store_n(&hist_save_mark, mark, __ATOMIC_RELEASE); }   /* (window.c's F5: any thread) */
static void hist_record(uint32_t base, TargetEntry *e, uint32_t w, uint32_t h, int from_gpu) {
	if (lazy_upload() && e && e->cpu_dirty) target_sync_for_gpu(e);   /* INSTR-31 phase 2: the frame-history blit reads the colour texture directly (legacy: no-op) */
	extern uint64_t display_frames(void);
	uint32_t n[4] = {0};
	for (int i = 0; i < 4; i++) if (disp_count[i].base == base) { memcpy(n, disp_count[i].n, sizeof n); memset(disp_count[i].n, 0, sizeof disp_count[i].n); }
	{	/* RECOMP_FRAME_HISTORY_LOG=1: every present's line as it happens (a headless run's whole record, no F5 needed) */
		static int log = -1; if (log < 0) log = getenv("RECOMP_FRAME_HISTORY_LOG") != 0;
		if (log) fprintf(stderr, "  present frame %llu: buffer %#x, %u draws into it (%u HUD, %u skipped while building, %u on the software path)\n", (unsigned long long)display_frames(), base, n[DISP_DRAWS], n[DISP_HUD], n[DISP_SKIPPED], n[DISP_SOFT]);
	}
	const uint32_t len = hist_len(); if (!len) return;
	const uint32_t slot = hist_head++ % len; HistRec *r = &hist[slot];
	memset(r, 0, sizeof *r); r->frame = display_frames(); r->base = base; r->from_gpu = (uint8_t)from_gpu; memcpy(r->n, n, sizeof r->n);
	r->nsc = (uint8_t)scene_nrecs; memcpy(r->sc, scene_recs, sizeof r->sc); scene_nrecs = 0;
	if (!e || !e->color || e->cpu_dirty || !w || !h) return;   /* (guest memory newer than the texture: no picture) */
	const uint32_t hw = HIST_W, hh = (uint32_t)((uint64_t)HIST_W * h / w) ? (uint32_t)((uint64_t)HIST_W * h / w) : 1u;
	if (hw != hist_w || hh != hist_h) {   /* the frame's shape changed (aspect ratio, render scale): a new ring */
		for (uint32_t i = 0; i < HIST_MAX; i++) { if (hist_tex[i]) { batch_retire(hist_tex[i], "frame history resized"); SDL_ReleaseGPUTexture(gpu(), hist_tex[i]); hist_tex[i] = 0; } hist[i].img = 0; }
		hist_w = hw; hist_h = hh;
	}
	if (!hist_tex[slot]) {
		SDL_GPUTextureCreateInfo ci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
			.width = hw, .height = hh, .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
		hist_tex[slot] = SDL_CreateGPUTexture(gpu(), &ci);
	}
	SDL_GPUCommandBuffer *cmd = hist_tex[slot] ? SDL_AcquireGPUCommandBuffer(gpu()) : 0;
	if (!cmd) return;
	SDL_GPUBlitInfo b = { .source = { .texture = e->color, .w = w, .h = h }, .destination = { .texture = hist_tex[slot], .w = hw, .h = hh }, .load_op = SDL_GPU_LOADOP_DONT_CARE, .filter = SDL_GPU_FILTER_LINEAR };
	SDL_BlitGPUTexture(cmd, &b); SDL_SubmitGPUCommandBuffer(cmd);
	r->img = 1;
}
typedef struct { char dir[64]; uint32_t w, h, n; uint64_t frame[HIST_MAX]; uint8_t *px; } HistWrite;
static void *hist_write(void *arg) {   /* (a thread of its own: 180 PNGs, the size a bug report can carry) */
	HistWrite *j = arg; const size_t one = 4u * j->w * j->h;
	for (uint32_t k = 0; k < j->n; k++) {
		char path[128]; snprintf(path, sizeof path, "%s/%llu.png", j->dir, (unsigned long long)j->frame[k]);
		/* bytes R, G, B, A; the target's alpha isn't the picture's (XBGR: ignored, so no frame saves see-through) */
		SDL_Surface *s = SDL_CreateSurfaceFrom((int)j->w, (int)j->h, SDL_PIXELFORMAT_XBGR8888, j->px + one * k, (int)(4 * j->w));
		if (s) { SDL_SavePNG(s, path); SDL_DestroySurface(s); }
	}
	{	/* and the session's log as it stands (vitarecomp's tee of stderr, beside the game): only the last two are kept, and the
		 * moment's context went with the next runs (Killzone's Botzone melee freeze, 2026-11-01) */
		char to[160]; snprintf(to, sizeof to, "%s/session.log", j->dir);
		FILE *in = fopen("session.log", "rb"), *out = in ? fopen(to, "wb") : 0;
		if (in && out) { char b[65536]; size_t n; while ((n = fread(b, 1, sizeof b, in)) > 0) fwrite(b, 1, n, out); }
		if (out) fclose(out);
		if (in) fclose(in);
	}
	free(j->px); free(j);
	return 0;
}
static void hist_save(int mark) {
	const uint32_t len = hist_len(); if (!len || !hist_head) return;
	const uint32_t n = hist_head < len ? hist_head : len, first = hist_head - n;
	extern uint64_t display_frames(void);
	HistWrite *j = calloc(1, sizeof *j); if (!j) return;
	snprintf(j->dir, sizeof j->dir, "captures/f5_%llu", (unsigned long long)display_frames());
	mkdir("captures", 0755); mkdir(j->dir, 0755);
	fprintf(stderr, "frame history at F5 mark %d: the last %u presents (pictures and this log in %s/):\n", mark, n, j->dir);
	for (uint32_t k = first; k < hist_head; k++) {
		const HistRec *r = &hist[k % len];
		char sc[256]; int sl = 0; sc[0] = 0;
		for (int q = 0; q < r->nsc && sl < (int)sizeof sc - 40; q++) sl += snprintf(sc + sl, sizeof sc - (size_t)sl, "%s%#x %u by %s", q ? ", " : "; scenes since the last present: ", r->sc[q].base, r->sc[q].draws, r->sc[q].th);
		fprintf(stderr, "  frame %llu: buffer %#x, %u draws into it (%u HUD, %u skipped while building, %u on the software path), shown from %s%s%s\n", (unsigned long long)r->frame, r->base,
		        r->n[DISP_DRAWS], r->n[DISP_HUD], r->n[DISP_SKIPPED], r->n[DISP_SOFT], r->from_gpu ? "the GPU" : "guest memory", r->img ? "" : ", no picture", sc);
	}
	for (uint32_t k = first; k < hist_head; k++) if (hist[k % len].img && hist_tex[k % len]) j->n++;
	const size_t one = 4u * hist_w * hist_h;
	SDL_GPUTransferBuffer *xb = 0;
	if (j->n) { SDL_GPUTransferBufferCreateInfo xci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = (Uint32)(one * j->n) }; xb = SDL_CreateGPUTransferBuffer(gpu(), &xci); }
	SDL_GPUCommandBuffer *cmd = xb ? SDL_AcquireGPUCommandBuffer(gpu()) : 0;
	if (!cmd) { if (xb) SDL_ReleaseGPUTransferBuffer(gpu(), xb); free(j); return; }
	SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd); uint32_t i = 0;
	for (uint32_t k = first; k < hist_head; k++) {
		const HistRec *r = &hist[k % len]; if (!r->img || !hist_tex[k % len]) continue;
		SDL_GPUTextureRegion src = { .texture = hist_tex[k % len], .w = hist_w, .h = hist_h, .d = 1 };
		SDL_GPUTextureTransferInfo dst = { .transfer_buffer = xb, .offset = (Uint32)(one * i), .pixels_per_row = hist_w, .rows_per_layer = hist_h };
		SDL_DownloadFromGPUTexture(cp, &src, &dst); j->frame[i++] = r->frame;
	}
	SDL_EndGPUCopyPass(cp);
	SDL_GPUFence *f = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
	if (f) { uint64_t tw = sync_t0(); SDL_WaitForGPUFences(gpu(), true, &f, 1); sync_wait_end(SYNC_OTHER, tw); SDL_ReleaseGPUFence(gpu(), f); }
	const uint8_t *px = SDL_MapGPUTransferBuffer(gpu(), xb, false);
	j->w = hist_w; j->h = hist_h; j->px = px ? malloc(one * j->n) : 0;
	if (j->px) memcpy(j->px, px, one * j->n);
	if (px) SDL_UnmapGPUTransferBuffer(gpu(), xb);
	SDL_ReleaseGPUTransferBuffer(gpu(), xb);
	pthread_t t;
	if (!j->px || pthread_create(&t, 0, hist_write, j)) { free(j->px); free(j); return; }
	pthread_detach(t);
}
/* ---------------------------------------------------------------- INSTR-31 phase 2: runtime quality/memory hooks
 * Two optional, measurement/policy-only instruments at present:
 *  - RECOMP_AUTO_QUALITY=1: the frame-interval controller (quality.h). It only moves the two levers that are safe
 *    at runtime -- the render scale (through the existing rscale_req path, applied between scenes) and the texture
 *    cache budget (gfx_gpu_set_tex_budget_mb) -- with hysteresis and hard bounds; fewer bytes to cache can cost a
 *    re-upload, never a wrong frame. Note: a render-scale change is persisted by apply_render_scale (settings.ini),
 *    so a deferred acceptance run must snapshot/revert the shared settings file. Off by default.
 *  - RECOMP_CACHE_STATS=1: a 1 Hz line attributing the process footprint (texture cache bytes/entries, pipeline
 *    and shader tables, readbacks, targets, frame-history ring, worker count, tier) plus WS/private commit from
 *    the platform and the committed blocks' hole count/mass (sysmem_hole_stats) -- the breakdown a RAM/VRAM budget
 *    can be assigned with, and the steady hole mass the decommit decision is gated on. Off by default.
 *  - RECOMP_GPU_DLSTATS=1: which code path asks for the synchronous target downloads (the measured 726 frames),
 *    one 1 Hz line with per-reason count/bytes/CPU time. Measurement only. Off by default.
 * Everything here is a cached branch when its switch is unset. */
static RecompQualityState quality;
static int quality_ready;
static uint64_t quality_last_us, stats_last_us, dlstats_last_us;
static struct { const char *why; uint32_t n; uint64_t bytes, us; } dlstats[16]; static int ndlstats;
static int dlstats_on(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_GPU_DLSTATS") != 0; return v; }
/* INSTR-30 critic 2 I-08: the present path must not read the clock when no consumer exists. This caches the
 * three switches stats_tick/quality_tick actually act on, so the default path has no per-present clock read. */
static int perf_ticks_on(void) {
	static int v = -1;
	if (v < 0) {
		const RecompPolicy *p = recomp_runtime_policy();
		v = p->auto_quality || getenv("RECOMP_CACHE_STATS") != 0 || getenv("RECOMP_GPU_DLSTATS") != 0 || swfall_on();
	}
	return v;
}
static void dlstat_note(const char *why, uint32_t bytes, uint64_t t0) {
	if (!dlstats_on()) return;
	for (int i = 0; i < ndlstats; i++) if (dlstats[i].why == why) { dlstats[i].n++; dlstats[i].bytes += bytes; dlstats[i].us += plat_now_us() - t0; return; }
	if (ndlstats < (int)(sizeof dlstats / sizeof dlstats[0])) { dlstats[ndlstats].why = why; dlstats[ndlstats].n = 1; dlstats[ndlstats].bytes = bytes; dlstats[ndlstats].us = plat_now_us() - t0; ndlstats++; }
}
static void quality_tick(uint64_t now) {
	const RecompPolicy *p = recomp_runtime_policy();
	if (!p->auto_quality) return;
	if (!quality_ready) {
		quality_ready = 1;
		int base = gfx_gpu_render_scale_wanted();
		recomp_quality_init(&quality, base, (uint32_t)(tex_budget() >> 20), p->frame_budget_us ? p->frame_budget_us : 33333);
		{ const char *ms = getenv("RECOMP_AUTO_QUALITY_MIN_SCALE"); if (ms && *ms && atoi(ms) >= 1) quality.min_scale = (uint32_t)atoi(ms); }
		{ const char *mt = getenv("RECOMP_AUTO_QUALITY_MIN_TEX_MB"); if (mt && *mt && atoi(mt) >= 0) quality.min_tex_mb = (uint32_t)atoi(mt); }
		quality_last_us = now;
		fprintf(stderr, "    auto quality: on (base render scale %d, budget %u MB, frame budget %.1f ms, min scale %u, min tex %u MB)\n",
		        quality.base_scale, quality.base_tex_mb, quality.budget_us / 1e3, quality.min_scale, quality.min_tex_mb);
		return;
	}
	if (!quality_last_us) { quality_last_us = now; return; }
	const uint32_t dt = now > quality_last_us && now - quality_last_us < 1000000 ? (uint32_t)(now - quality_last_us) : 0;
	quality_last_us = now;
	RecompQualityChange ch;
	if (recomp_quality_step(&quality, dt, &ch)) {
		if (ch.render_scale != gfx_gpu_render_scale_wanted()) gfx_gpu_render_scale_request(ch.render_scale);
		gfx_gpu_set_tex_budget_mb(ch.tex_budget_mb);
		fprintf(stderr, "    auto quality: level %d: render scale %d, texture budget %u MB (frame EMA %.1f ms, budget %.1f ms)\n",
		        ch.level, ch.render_scale, ch.tex_budget_mb, quality.ema_us / 1e3, quality.budget_us / 1e3);
	}
}
static void stats_tick(uint64_t now) {
	static int on = -1, dlon = -1, swf = -1;
	if (on < 0) on = getenv("RECOMP_CACHE_STATS") != 0;
	if (dlon < 0) dlon = dlstats_on();
	if (swf < 0) swf = swfall_on();
	if (!on && !dlon && !swf) return;
	if (!stats_last_us) { stats_last_us = now; dlstats_last_us = now; }
	if (swf && (!swfall_last_us || now - swfall_last_us >= 1000000)) {   /* RECOMP_GPU_SWFALL: the fallback variants' draws and round-trip cost */
		swfall_last_us = now;
		uint32_t n = 0; uint64_t us = 0;
		for (int i = 0; i < n_swfall; i++) { n += swfall_v[i].n; us += swfall_v[i].us; }
		fprintf(stderr, "    gpu swfall (1 s): %u draws fell back, %.1f ms inside their round trips;", n, us / 1e3);
		for (int i = 0; i < n_swfall; i++) if (swfall_v[i].n)
			fprintf(stderr, " \"%s\" fprog %#x target %#x fmt %#x kind %d: %u (avg %.1f ms)%s", swfall_v[i].why, swfall_v[i].fprog,
			        swfall_v[i].addr, swfall_v[i].format, swfall_v[i].kind, swfall_v[i].n, swfall_v[i].us / 1e3 / swfall_v[i].n,
			        i + 1 < n_swfall ? "," : "");
		fprintf(stderr, "\n");
		for (int i = 0; i < n_swfall; i++) {
			SwfallVariant *v = &swfall_v[i];
			if (!v->n) continue;
			fprintf(stderr, "    gpu swfall/1: frame %llu-%llu draws %u total_us %llu vprog %#x fprog %#x fmt %#x kind %d target_size %dx%d reason \"%s\"\n",
			        (unsigned long long)v->first_frame, (unsigned long long)v->last_frame, v->n, (unsigned long long)v->us,
			        v->vprog, v->fprog, v->format, v->kind, v->w, v->h, v->why);
			v->n = 0;
			v->us = 0;
		}
		if (swfall_untracked) {
			fprintf(stderr, "    gpu swfall/1: untracked draws %u\n", swfall_untracked);
			swfall_untracked = 0;
		}
	}
	if (dlon && now - dlstats_last_us >= 1000000) {
		dlstats_last_us = now;
		uint32_t n = 0; for (int i = 0; i < ndlstats; i++) n += dlstats[i].n;
		diagnostic_line("    gpu dl (1 s): %u target downloads;", n);
		for (int i = 0; i < ndlstats; i++) if (dlstats[i].n) fprintf(stderr, " %s: %u (%.1f MB, %.1f ms)%s", dlstats[i].why ? dlstats[i].why : "?", dlstats[i].n,
		                                                               dlstats[i].bytes / 1048576.0, dlstats[i].us / 1e3, i + 1 < ndlstats ? "," : "");
		fprintf(stderr, "\n");
		memset(dlstats, 0, sizeof dlstats); ndlstats = 0;
	}
	if (on && now - stats_last_us >= 1000000) {
		stats_last_us = now;
		uint64_t ws = 0, commit = 0; plat_process_memory(&ws, &commit);
		extern void sysmem_hole_stats(uint32_t *count, uint64_t *bytes);   /* (sysmem.c: the committed blocks' free-range total) */
		uint32_t holes_n = 0; uint64_t holes_bytes = 0; sysmem_hole_stats(&holes_n, &holes_bytes);
		const RecompPolicy *p = recomp_runtime_policy();
		diagnostic_line("    cache (1 s): textures %d entries, %.1f MB (budget %.0f MB); pipelines %d/%d; shaders %d; readbacks %d; targets %d; history %u x %ux%u; build workers %d; tier %s%s; ws %.1f MB, commit %.1f MB, holes %u, %.1f MB; texture staging %u MiB\n",
		        ntextures, tex_bytes / 1048576.0, tex_budget() / 1048576.0, npipelines, MAXPIPE, (int)nshaders, nreadbacks, ntargets,
		        hist_len(), hist_w, hist_h, bq_workers, recomp_caps_tier_name(p->tier), p->legacy ? " (legacy)" : "",
		        ws / 1048576.0, commit / 1048576.0, holes_n, holes_bytes / 1048576.0, tring_capacity >> 20);
	}
}
void gfx_gpu_present(uint32_t base, uint32_t width, uint32_t height, uint32_t pitch, uint32_t format) {
	airbase_presented = airbase_pending;
	airbase_pending = 0.0f;
	codbod_reconstructed_presented = 0;
	codbod_qol_present(base);
	const int combat_effect = combat_effect_drawn && !(scripted_countdown_drawn && !combat_mission_hud_drawn);
	combat_effect_drawn = scripted_countdown_drawn = combat_mission_hud_drawn = 0;
	fsr_update();   /* (FSR's setting, once a frame) */
	render_scale_init();
	hud_note_present(base);
	if (gpu()) { batch_flush("present"); readbacks_complete_at_present(); vis_complete(0); }   /* normally empty: the scene's end flushed; the CPU reads its readbacks from the next frame on */
	{	/* INSTR-38 CREATE-TOOL 8.4-lite: RECOMP_GPU_CHAIN_DUMP=<frame> — at that frame's present, download every live target as RGBA8 (chain-<frame>-<addr>-<w>x<h>.rgba in the process cwd) for the chain-diff probes. INSTR-40: <a-b> dumps every frame in the range, <a-b:s> every s-th — the consecutive-frame stale-region analysis */
		static uint32_t chain_dump_lo, chain_dump_hi = ~0u, chain_dump_step = 1; static int chain_dump_init;
		if (!chain_dump_init) {
			const char *e = getenv("RECOMP_GPU_CHAIN_DUMP"); chain_dump_lo = e ? (uint32_t)strtoul(e, 0, 10) : 0; chain_dump_init = 1;
			if (e && (chain_dump_hi = ~0u, 1)) { const char *dash = strchr(e, '-'); if (dash) { chain_dump_hi = (uint32_t)strtoul(dash + 1, 0, 10); const char *col = strchr(dash + 1, ':'); if (col) chain_dump_step = (uint32_t)strtoul(col + 1, 0, 10); if (!chain_dump_step) chain_dump_step = 1; } }
		}
		if (chain_dump_lo && gpu_frame_no >= chain_dump_lo && gpu_frame_no <= chain_dump_hi && (gpu_frame_no - chain_dump_lo) % chain_dump_step == 0) {
			char name[160];
			for (int i = 0; i < ntargets; i++) {
				TargetEntry *x = &targets[i]; if (!x->color || !x->addr) continue;
				GfxTarget g = target_entry_as_gfx(x);
				uint32_t bytes = (uint32_t)gfx_target_bpp(&g) * x->width * x->height;
				uint8_t *buf = malloc(bytes);
				if (!buf) continue;
				if (!target_download_to_buffer(x, buf)) { free(buf); continue; }
				snprintf(name, sizeof name, "chain-%llu-%#x-%ux%u.rgba", (unsigned long long)gpu_frame_no, x->addr, x->width, x->height);
				FILE *f = fopen(name, "wb"); if (f) { fwrite(buf, 1, bytes, f); fclose(f); }
				free(buf);
				fprintf(stderr, "chain dump: frame %llu target %#x %ux%u kind %d gen %llu\n", (unsigned long long)gpu_frame_no, x->addr, x->width, x->height, x->kind, (unsigned long long)x->gen);
			}
			{   /* INSTR-42: the DEPTH surfaces too (the shadow atlas 0x21518000 = the depth-only writers' target, never dumped) -- the raw depth texture bytes, the format as-is */
				static int depth_dumped;
				if (!depth_dumped) {
					depth_dumped = 1;
					extern int guest_mem_ranges(uint32_t lo[], uint32_t hi[], int max);
					uint32_t dlo[64], dhi[64]; int dn = guest_mem_ranges(dlo, dhi, 64);
					for (int i = 0; i < MAXDEPTHG; i++) {
						DepthEntry *de = &depthsg[i];
						if (!de->tex || !de->w || !de->h) continue;
						int live = 0; for (int r = 0; r < dn && !live; r++) live = de->key >= dlo[r] && de->key < dhi[r];
						if (!live) continue;
						snprintf(name, sizeof name, "chain-%llu-depth-%#x-%ux%u-fmt%#x.bin", (unsigned long long)gpu_frame_no, de->key, de->w, de->h, de->fmt);
						fprintf(stderr, "chain dump: frame %llu depth %#x %ux%u fmt %#x\n", (unsigned long long)gpu_frame_no, de->key, de->w, de->h, de->fmt);
					}
				}
			}
			static int tex_dumped;
			if (!tex_dumped) {   /* the decoded textures, through the runtime's own decoder (gfx_soft.c: the correct swizzle/layout/BC), on the range's first dumped frame only (275 files a frame is waste for the consecutive analysis). Only ranges the image/heap map (core/main.c guest_mem_ranges): stale entries above the map crashed the frame (s3 run, guest 0x922d00c0). */
				tex_dumped = 1;
				extern int guest_mem_ranges(uint32_t lo[], uint32_t hi[], int max);
				uint32_t glo[64], ghi[64]; int nranges = guest_mem_ranges(glo, ghi, 64);
				for (int i = 0; i < ntextures; i++) {
					TexEntry *x = &textures[i]; if (!x->addr || !x->span || !x->width || !x->height) continue;
					int live = 0; for (int r = 0; r < nranges && !live; r++) live = x->addr >= glo[r] && x->addr < ghi[r] && x->span <= ghi[r] - x->addr;
					if (!live) continue;
					GfxTexture gt = { .data = x->addr, .format = x->format, .width = x->width, .height = x->height, .u_mode = (uint8_t)(x->layout << 4), .v_mode = 0, .palette = x->palette };
					uint8_t *buf = malloc(4u * (uint32_t)gt.width * (uint32_t)gt.height);
					if (!buf) continue;
					gfx_decode_texture_rgba8(&gt, buf);
					snprintf(name, sizeof name, "chain-%llu-tex-%#x-%ux%u-fmt%#x.rgba", (unsigned long long)gpu_frame_no, x->addr, x->width, x->height, x->format);
					FILE *tf = fopen(name, "wb"); if (tf) { fwrite(buf, 1, 4u * (uint32_t)gt.width * (uint32_t)gt.height, tf); fclose(tf); }
					free(buf);
					fprintf(stderr, "chain dump: frame %llu texture %#x %ux%u fmt %#x span %u\n", (unsigned long long)gpu_frame_no, x->addr, x->width, x->height, x->format, x->span);
				}
			}
		}
	}
	if (gpu() && fence_stats_on()) fence_stats_present();
	if (sync_instr_on()) sync_capture_counts();   /* INSTR-28 R0: this frame's renderer counters (before the stats/hitch consumers reset them) */
	if (gpu_stats_on()) {
		fprintf(stderr, "    gpu stats: frame %llu: %u draws on the GPU (%llu indices), %u on the software path this frame, %u skipped (building), %u readbacks, tables %d shaders %d pipelines", (unsigned long long)gpu_frame_no, n_gpu_draws, (unsigned long long)n_gpu_indices, n_fallback, n_async_skips, n_readbacks, nshaders, npipelines); n_readbacks = 0; n_gpu_indices = 0; if (!hitch_log()) n_async_skips = 0;
		for (int i = 0; i < n_fallback_why; i++) fprintf(stderr, "%s %u %s", i ? "," : ":", fallback_why[i].n, fallback_why[i].why);
		fprintf(stderr, "\n    gpu time: %.1f ms = setup %.1f + vertex fetch %.1f (%u ring wraps) + shaders %.1f (%u built) + pipelines %.1f + vertex upload %.1f + texture binding %.1f (hash %.1f, upload %.1f [%u textures, %u as BC blocks], target sync %.1f, views %.1f) + scene target upload %.1f + pass %.1f + submit %.1f + other %.1f [map %.1f acquire %.1f]\n",
		        t_total / 1e3, t_setup / 1e3, t_vfetch / 1e3, n_vring_wraps, t_shader / 1e3, n_shader_builds, t_pipe / 1e3, t_vbuf / 1e3, t_bind / 1e3, t_texhash / 1e3, t_texup / 1e3, n_tex_uploads, n_tex_bc, t_tsync / 1e3, t_view / 1e3, t_scene_sync / 1e3, t_pass / 1e3, t_submit / 1e3, ((double)t_total - (double)(t_setup + t_vfetch + t_shader + t_pipe + t_vbuf + t_bind + t_scene_sync + t_pass + t_submit)) / 1e3, t_map / 1e3, t_acq / 1e3);   /* signed: the syncs at present/guest-write time are outside t_total */
		{	uint32_t wf = 0, wm = 0, wp = 0; gwatch_stats(&wf, &wm, &wp);   /* change detection (get_texture): its time is the "hash" bucket above */
			fprintf(stderr, "    gpu visibility: %u queries, %u SET tests answered visible unseen; %u notifications held for their counts (%u completed by the game's wait, %u by the poller)\n", n_vis_queries, n_vis_unknown, n_def, n_def_wait, n_def_poll);
			n_vis_queries = n_vis_unknown = 0; n_def = n_def_wait = n_def_poll = 0;
			if (n_ao) { fprintf(stderr, "    gpu ssao: %u scenes\n", n_ao); n_ao = 0; }
			if (n_hud_draws || t_hud) { fprintf(stderr, "    gpu hud: %u draws at their native shape (%.2f ms finding them)\n", n_hud_draws, t_hud / 1e3); n_hud_draws = 0; t_hud = 0; }
			fprintf(stderr, "    gpu uploads: decode %.2f ms, transfer buffers %.2f ms, command buffers %.2f ms\n", t_up_decode / 1e3, t_up_xfer / 1e3, t_up_submit / 1e3); t_up_decode = t_up_xfer = t_up_submit = 0;
			fprintf(stderr, "    gpu textures: %u binds, %u re-checked (%llu pages hashed), %u changed, %u new, %u moved, %u deferred to the next frame%s; watch %s: %u write faults, %u bracketed host writes, %u pages closed\n",
			        n_tex_binds, n_tex_checked, (unsigned long long)n_pages_hashed, n_tex_changed, n_tex_new, n_tex_moved, n_tex_deferred, n_tex_missed ? " -- WATCH MISSED WRITES" : "", gwatch_on() ? "on" : "off", wf, wm, wp);
			if (n_tex_up_deferred) {   /* RECOMP_GPU_ASYNC_PVRTC: the budget worked this frame */
				uint64_t pc[3]; gfx_pvrtc_async_counters(pc);
				fprintf(stderr, "    gpu async pvrtc: %u uploads deferred past the present budget; %llu decodes finished off-thread, %llu jobs dropped (backpressure or superseded bytes), %llu kicks failed\n", n_tex_up_deferred, (unsigned long long)pc[0], (unsigned long long)pc[1], (unsigned long long)pc[2]);
			}
			n_tex_binds = n_tex_checked = n_tex_changed = n_tex_new = n_tex_moved = n_tex_missed = n_tex_deferred = n_tex_up_deferred = 0; n_pages_hashed = 0; }
		/* the scene command buffers (one copy pass + one render pass each) and why each batch was submitted */
		fprintf(stderr, "    gpu batch: %u draws in %u scene command buffers, %u render passes (%u FRAGCOLOR copies, %u narrowed, %u additive, and %u view passes: %u hoisted to the head, %u in draw order, %u in their own command buffer), %u LDST windows placed, %u reused, %u depth copies around unstored scenes, %u depth preloads of unchanged bytes, flushed at", n_batch_draws, n_batch_cmd, n_batch_pass, n_batch_fetch, n_fetch_narrowed, n_batch_additive, n_batch_views, n_views_hoisted, n_views_inorder, n_views_alone, n_ldst_new, n_ldst_reused, n_depth_keeps, n_preload_same);
		for (int i = 0; i < n_flush_why; i++) fprintf(stderr, "%s %s %u", i ? "," : "", flush_why[i].why, flush_why[i].n);
		fprintf(stderr, "\n");
		n_batch_additive = n_ldst_new = n_ldst_reused = 0;
		n_batch_draws = n_batch_cmd = n_batch_pass = n_batch_fetch = n_fetch_narrowed = n_batch_views = n_views_hoisted = n_views_inorder = n_views_alone = 0; n_flush_why = 0; t_flush = 0; n_depth_keeps = n_preload_same = 0;
		__atomic_store_n(&n_gpu_draws, 0, __ATOMIC_RELAXED); __atomic_store_n(&n_fallback, 0, __ATOMIC_RELAXED); n_fallback_why = 0; n_shader_builds = n_vring_wraps = 0; n_tex_uploads = n_tex_bc = 0; t_total = t_vfetch = t_texhash = t_texup = t_tsync = t_view = t_submit = t_shader = t_pipe = t_bind = t_setup = t_vbuf = t_pass = t_map = t_acq = t_scene_sync = 0;
	}
	gpu_frame_no++;   /* textures are re-checked against guest memory from here on */
	if (atlas_spare && gpu_frame_no - atlas_spare_frame > 2) {
		SDL_ReleaseGPUTransferBuffer(gpu(), atlas_spare);
		atlas_spare = NULL;
	}
	tex_up_spent = 0;   /* the upload budget (RECOMP_GPU_ASYNC_PVRTC) is per present */
	if (gpu()) recipes_step();
	if (gpu()) {
		GfxTarget t = { base, 0, width, height, pitch, 0 };
		/* the display buffer as the game last rendered it: a U8U8U8U8 surface, plain or sRGB (the display scans out
		 * the bytes either way). get_target with the display's format 0 found only a plain one: Killzone renders its
		 * front end into an sRGB surface (RECOMP_SRGB=1), so present made a new, empty plain target over the same
		 * memory and every frame from the first logo to the level came out black */
		TargetEntry *e = 0;
		for (int i = 0; i < ntargets; i++) {
			TargetEntry *x = &targets[i];
			if (x->addr == base && x->color && x->width == pitch && x->height == height && x->type == 0 && (x->kind == TK_U8 || x->kind == TK_U8S) && (!e || x->gen > e->gen)) e = x;
		}
		if (e) e->used = ++target_clock; else e = get_target(&t);
		codbod_reconstructed_presented = e && !e->cpu_dirty && e->gen && e->reconstructed_gen == e->gen;
		static const char *dump = (const char *)1; if (dump == (const char *)1) dump = getenv("RECOMP_GPU_DUMP_PRESENT");
		static int shots = -1; if (shots < 0) shots = getenv("RECOMP_SHOT") != 0;
		if (dump && e->color && (e->kind == TK_U8 || e->kind == TK_U8S) && (!shots || gfx_soft_shot_due())) {   /* (what the GPU drew last: a replay may have restored guest memory over it since); with RECOMP_SHOT, on the shot frames, "%u" in the path the frame */   /* RECOMP_GPU_DUMP_PRESENT=path: the frame at the render scale (guest memory and RECOMP_SHOT hold it at 1x), overwritten each present */
			target_sync_for_gpu(e);   /* (a frame rendered before a render scale change is only in guest memory) */
			uint32_t w = TSX(e, width), h = TSY(e, height), n = 4 * w * h;
			SDL_GPUTransferBufferCreateInfo xci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = n };
			SDL_GPUTransferBuffer *xb = SDL_CreateGPUTransferBuffer(gpu(), &xci);
			SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu());
            /* Opt-in QA only. Run the actual window post chain on the captured
             * frame at native render size. Strip guest pitch before sampling. */
            SDL_GPUTexture *input = NULL, *result = NULL;
            int processed = 0;
            if (getenv("RECOMP_CODBOD_SHOT_POST")) {
                extern int post_present(SDL_GPUDevice *, SDL_GPUCommandBuffer *, SDL_GPUTexture *,
                    uint32_t, uint32_t, uint32_t, float, float, float, float,
                    SDL_GPUTexture *, SDL_GPUTextureFormat, float, float, float, float);
                SDL_GPUTextureCreateInfo ci = { .type = SDL_GPU_TEXTURETYPE_2D,
                    .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
                    .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
                    .width = w, .height = h, .layer_count_or_depth = 1, .num_levels = 1 };
                input = SDL_CreateGPUTexture(gpu(), &ci);
                result = SDL_CreateGPUTexture(gpu(), &ci);
                if (input && result) {
                    SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(cmd);
                    SDL_GPUTextureLocation a = { .texture=e->color }, b = { .texture=input };
                    SDL_CopyGPUTextureToTexture(copy,&a,&b,w,h,1,false);
                    SDL_EndGPUCopyPass(copy);
                    processed = post_present(gpu(),cmd,input,w,h,1,0,0,w,h,result,ci.format,0,0,w,h);
                    fprintf(stderr,"CoD post capture %ux%u processed=%d\n",w,h,processed);
                }
            }
            SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
            SDL_GPUTextureRegion src = { .texture = processed ? result : e->color, .w = w, .h = h, .d = 1 };
			SDL_GPUTextureTransferInfo dst = { .transfer_buffer = xb, .pixels_per_row = w, .rows_per_layer = h };
			SDL_DownloadFromGPUTexture(cp, &src, &dst); SDL_EndGPUCopyPass(cp);
			SDL_GPUFence *f = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd); { uint64_t tw = sync_t0(); SDL_WaitForGPUFences(gpu(), true, &f, 1); sync_wait_end(SYNC_OTHER, tw); } SDL_ReleaseGPUFence(gpu(), f);
			const uint8_t *px = SDL_MapGPUTransferBuffer(gpu(), xb, false);
			char path[512]; snprintf(path, sizeof path, dump, (unsigned)gpu_frame_no);
			FILE *fo = fopen(path, "wb");
			if (fo && px) { fprintf(fo, "P6\n%u %u\n255\n", w, h); for (uint32_t i = 0; i < w * h; i++) fwrite(px + 4 * i, 1, 3, fo); }
			if (fo) fclose(fo);
			SDL_UnmapGPUTransferBuffer(gpu(), xb); SDL_ReleaseGPUTransferBuffer(gpu(), xb);
            if (input) SDL_ReleaseGPUTexture(gpu(),input);
            if (result) SDL_ReleaseGPUTexture(gpu(),result);
        }
        extern int window_active(void); extern void window_present_gpu(void *tex, uint32_t w, uint32_t h, int raw, int combat_effect);
		static int no_gpu_present = -1; if (no_gpu_present < 0) no_gpu_present = getenv("RECOMP_GPU_NO_PRESENT") != 0;   /* RECOMP_GPU_NO_PRESENT=1: present through guest memory as before */
		/* an sRGB frame goes to the window as raw texels (a copy, not a blit) where the backend copies between the sRGB and
		 * plain forms of a format: Vulkan does. Through guest memory instead, Killzone's windowed frames each cost a download
		 * and a wait for the whole frame, and the window showed the 1x frame at any render scale (2026-10-26) */
		/* an sRGB frame reaches the window on the GPU where its bytes can move as they are: Vulkan's copy, Metal's
		 * re-encoding pass (post.c post_srgb_raw); elsewhere through guest memory (RECOMP_GPU_SRGB_PRESENT_SYNC=1: always) */
		static int srgb_copy = -1;
		if (srgb_copy < 0) { extern int post_srgb_raw_ready(SDL_GPUDevice *); const char *dv = SDL_GetGPUDeviceDriver(gpu());
			srgb_copy = getenv("RECOMP_GPU_SRGB_PRESENT_SYNC") ? 0 : (dv && !strcmp(dv, "vulkan")) || post_srgb_raw_ready(gpu()); }
		const int via_gpu = e->gpu_dirty && !gfx_soft_shot_due() && format == 0 && window_active() && !no_gpu_present && (e->kind != TK_U8S || srgb_copy);
		hist_record(base, e, TSX(e, width), TSY(e, height), via_gpu);
		{ const int m = __atomic_exchange_n(&hist_save_mark, 0, __ATOMIC_ACQ_REL); if (m) hist_save(m); }
		{ static long at = -2; if (at == -2) { const char *v = getenv("RECOMP_FRAME_HISTORY_SAVE_AT"); at = v ? atol(v) : -1; }   /* RECOMP_FRAME_HISTORY_SAVE_AT=frame: F5's save without a window (tests) */
		  extern uint64_t display_frames(void); if (at >= 0 && (long)display_frames() >= at) { at = -1; hist_save(0); } }
		/* libgxm can flip the old member of the pair before its next render.
		 * Leave the newer window texture in place. Guest flips, readbacks,
		 * history and display timing still advance on the original timeline. */
		static CodFlipHistory flips;
		static int cod_display = -1;
		if (cod_display < 0) {
			const char *title = getenv("RECOMP_TITLE");
			cod_display = title && !strcmp(title, "PCSB00232") && !gfx_check_on();
		}
		const int stale = cod_display && codbod_stale_flip(&flips, base, e->gen,
			via_gpu && width == 960 && height == 544 && pitch == 1024 && !e->cpu_dirty && e->drawn_frame);
		if (flip_trace.enabled) {
			fprintf(stderr, "flip17 frame=%llu base=%#x gen=%llu gpu=%d stale=%d geometry=%u/%u indices=%llu/%llu skipped=%u depth_before_last=%llu grade_total=%u\n",
				(unsigned long long)gpu_frame_no, base, (unsigned long long)e->gen, via_gpu, stale,
				flip_trace.submitted, flip_trace.incoming, (unsigned long long)flip_trace.submitted_indices,
				(unsigned long long)flip_trace.indices, flip_trace.skipped, (unsigned long long)flip_trace.depth, codbod_grade_identified);
			flip_trace.incoming = flip_trace.submitted = flip_trace.skipped = 0;
			flip_trace.indices = flip_trace.submitted_indices = flip_trace.depth = 0;
		}
		if (stale) {
			if (flip_trace.enabled) fprintf(stderr, "flip17 rejected gen=%llu after=%llu\n", (unsigned long long)e->gen, (unsigned long long)flips.last.gen);
			gfx_soft_skip_window = 1;
		} else if (via_gpu) {   /* (an sRGB-format frame would decode in a blit: copied raw on Vulkan, else it presents from its raw bytes below) */
			/* the frame goes to the window from the GPU texture: no fence wait, encode and re-upload
			 * per frame. Guest memory keeps the frame before this one until something reads it (a
			 * shot, a texture over it, a CPU write: each syncs first) */
			{	/* this frame's motion for frame generation (fgv_snapshot), once */
				extern void window_frame_vectors(void *mv, uint32_t w, uint32_t h, uint32_t rw, uint32_t rh);
				int k = -1;
				if (__atomic_load_n(&fg_vec_on, __ATOMIC_RELAXED)) for (int i = 0; i < FGV_N; i++) if (fgv[i].addr == e->addr && fgv[i].tex && (k < 0 || fgv[i].seq > fgv[k].seq)) k = i;
				if (k >= 0) { window_frame_vectors(fgv[k].tex, fgv[k].w, fgv[k].h, fgv[k].rw, fgv[k].rh); fgv[k].addr = 0; }
				else window_frame_vectors(0, 0, 0, 0, 0);
			}
			window_present_gpu(e->color, TSX(e, width), TSY(e, height), e->kind == TK_U8S, combat_effect); gfx_soft_skip_window = 1;
		} else if (!window_active() && !gfx_soft_shot_due() && format == 0 && present_nosync()) { /* RECOMP_GPU_PRESENT_NOSYNC=1, headless: the frame stays on the GPU, as it does with a window (see present_nosync); window_present below is a no-op without a window */ }
		else { sync_why = "(present)"; target_sync_for_cpu(e); }   /* guest memory must hold what the GPU rendered before anything reads it below */
	}
	if (hitch_log()) {   /* this frame's first-use work and waits, for display.c's hitch line; then the counters start the next frame (RECOMP_GPU_STATS, if also on, zeroed them above already: run one or the other) */
		GfxGpuFrameCosts c = { .draws = __atomic_load_n(&n_gpu_draws, __ATOMIC_RELAXED), .fallback = __atomic_load_n(&n_fallback, __ATOMIC_RELAXED), .shaders = n_shader_builds, .pipes = n_pipe_builds, .tex_uploads = n_tex_uploads, .tex_new = n_tex_new,
			.tgt_downloads = n_tgt_downloads, .readback_waits = n_readback_waits, .ring_waits = n_ring_waits, .flushes = n_batch_cmd,
			.t_total = t_total, .t_shader = t_shader, .t_xlate = t_shader_xlate, .t_msl = t_shader_msl, .t_compile = t_shader_compile, .t_pipe = t_pipe_build, .t_texup = t_texup, .t_tgt_download = t_tgt_download,
			.t_readback_wait = t_readback_wait, .t_ring_wait = t_ring_wait, .t_vfetch = t_vfetch, .t_tsync = t_tsync, .t_scene_sync = t_scene_sync, .t_vfetch_max = t_vfetch_max, .t_map = t_map, .shaders_cached = n_shader_cached, .skipped = n_async_skips };
		for (int i = 0; i < n_fallback_why && i < 4; i++) { c.fb_why[i] = fallback_why[i].why; c.fb_n[i] = fallback_why[i].n; }
		c.nshaders = (uint32_t)nshaders; c.npipes = (uint32_t)npipelines;
		last_costs = c;
		__atomic_store_n(&n_gpu_draws, 0, __ATOMIC_RELAXED); __atomic_store_n(&n_fallback, 0, __ATOMIC_RELAXED); n_fallback_why = 0; n_shader_builds = n_vring_wraps = 0; n_tex_uploads = n_tex_bc = 0; n_tex_new = 0; n_batch_cmd = 0;
		n_pipe_builds = n_tgt_downloads = n_readback_waits = n_ring_waits = 0; n_async_skips = 0;
		t_total = t_vfetch = t_texhash = t_texup = t_tsync = t_view = t_submit = t_shader = t_pipe = t_bind = t_setup = t_vbuf = t_pass = t_map = t_acq = t_scene_sync = 0;
		t_pipe_build = t_tgt_download = t_readback_wait = t_ring_wait = t_shader_xlate = t_shader_msl = t_shader_compile = t_vfetch_max = 0; n_shader_cached = 0;
	}
	/* RECOMP_SHOT, RECOMP_USSE_PROFILE and (unless done above) window_present all live in gfx_soft_present */
	gfx_soft_present(base, width, height, pitch, format);
	{	/* RECOMP_RENDER_SCALE_SWITCH=frame:n,...: request scale n after that present -- F2 without a window, for tests */
		static const char *sw = (const char *)1; if (sw == (const char *)1) sw = getenv("RECOMP_RENDER_SCALE_SWITCH");
		for (const char *p = sw; p && *p; p += strcspn(p, ",") + (p[strcspn(p, ",")] != 0)) {
			unsigned long f = strtoul(p, 0, 10); const char *c = strchr(p, ':');
			if (c && f == gpu_frame_no) gfx_gpu_render_scale_request(atoi(c + 1));
		}
	}
	{	/* RECOMP_SETTINGS_SWITCH=frame:key=value,...: a setting changed after that present, as the menu would: an A/B inside one
		 * scripted run (fov 1 then 1.5 at the same spot) instead of two runs to the same frame */
		static const char *sw = (const char *)1; if (sw == (const char *)1) sw = getenv("RECOMP_SETTINGS_SWITCH");
		for (const char *p = sw; p && *p; p += strcspn(p, ",") + (p[strcspn(p, ",")] != 0)) {
			const unsigned long f = strtoul(p, 0, 10); const char *c = strchr(p, ':'), *eq = c ? strchr(c, '=') : 0; const size_t n = strcspn(p, ",");
			if (!c || !eq || eq >= p + n || f != gpu_frame_no) continue;
			char k[48], v[48]; snprintf(k, sizeof k, "%.*s", (int)(eq - c - 1), c + 1); snprintf(v, sizeof v, "%.*s", (int)(p + n - eq - 1), eq + 1);
			settings_set_str(k, v); fprintf(stderr, "    settings switch: frame %lu: %s = %s\n", f, k, v);
		}
	}
	sync_emit();   /* INSTR-28 R0: this present's row and the 1 Hz summary (a cached no-op unless RECOMP_GPU_SYNC_CSV or RECOMP_GPU_FENCE_STATS>=2) */
	{	/* INSTR-31 phase 2: the presenting thread's power/priority request (legacy: no-op) */
		static int power_done;
		if (!power_done) { power_done = 1; plat_mmcss_begin(); plat_thread_boost(); }
	}
	if (perf_ticks_on()) { uint64_t now = plat_now_us(); quality_tick(now); stats_tick(now); }   /* INSTR-31 phase 2: auto quality / cache attribution (no clock read on the default path) */
}
