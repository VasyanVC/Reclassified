/* The locked SDL_GPU submit/fence calls: see gpulock.h for why they exist. */
#define GPULOCK_IMPL
#include "gpulock.h"
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static pthread_mutex_t gpu_m = PTHREAD_MUTEX_INITIALIZER;
void gpu_lock(void) { pthread_mutex_lock(&gpu_m); }
void gpu_unlock(void) { pthread_mutex_unlock(&gpu_m); }
/* Diagnostic only, protected by gpu_m. Collisions discard samples.
 * Observed completions are a lower bound, never a queue-idle assertion. */
typedef struct { SDL_GPUFence *fence; unsigned long long serial; } Submission;
static Submission submitted[1024];
static unsigned long long issued, observed;
static int audit = -1;
static void record_submit(SDL_GPUFence *fence, const char *caller, int line) {
	if (audit < 0) audit = getenv("RECOMP_GPU_SUBMIT_AUDIT") != NULL;
	if (!audit) return;
	++issued;
	if (fence) submitted[((uintptr_t)fence >> 4) % 1024] = (Submission){fence, issued};
	if (!(issued % 8192))
		fprintf(stderr, "gpu submit: issued=%llu observed=%llu %s:%d\n", issued, observed, caller, line);
}
static void record_fence(SDL_GPUFence *fence, int complete) {
	if (audit != 1 || !fence) return;
	Submission *slot = &submitted[((uintptr_t)fence >> 4) % 1024];
	if (slot->fence != fence) return;
	if (complete && observed < slot->serial) observed = slot->serial;
	slot->fence = NULL;
}
/* All submits share gpu_m. Stop the game at the first confirmed Vulkan
 * loss, before a null fence can be mistaken for completed work. No SDL
 * teardown or atexit handlers may resubmit work to this dead device. */
static void check_device_lost(const char *where, const char *caller, int line) {
	const char *error = SDL_GetError();
	if (!error || !strstr(error, "VK_ERROR_DEVICE_LOST")) return;
	fprintf(stderr, "gpu: fatal device loss during %s (%s:%d) at %llu ms: %s (exit 74)\n",
	        where, caller, line, (unsigned long long)SDL_GetTicks(), error);
	if (audit == 1) fprintf(stderr, "gpu loss: issued=%llu observed=%llu\n", issued, observed);
	fflush(stderr);
	_Exit(74);
}
#ifdef _WIN32
/* A polled SDL 3.4.16 Vulkan fence may be reset while the old submission
 * still owns live resources. Its real wait performs command retirement.
 * The renderer owns one process-lifetime device. Keep released handles
 * in host ownership until retirement succeeds, grouping adjacent releases
 * under gpu_m. Only confirmed signals enter the blocking driver call.
 * No global idle, premature reuse, or polling sleep under the lock. */
enum { RETIRE_LIMIT = 64 };
typedef struct RetireBatch {
	SDL_GPUDevice *dev;
	Uint32 count;
	SDL_GPUFence *fence[RETIRE_LIMIT];
} RetireBatch;
static RetireBatch active_release;
/* These slots are only touched if even a full batch could not be retired.
 * Keep a second chance for every handle, without sleeping or busy-polling.
 * A driver that permanently refuses completion must not leak without bound. */
enum { DEFER_LIMIT = 128 };
static RetireBatch delayed[DEFER_LIMIT];
static Uint32 oldest, ndelayed;
static int retirement(SDL_GPUDevice *dev) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *v = getenv("RECOMP_CODBOD_RETIRE_FENCES");
		const char *title = getenv("RECOMP_TITLE");
		const char *edition = getenv("RECOMP_CODBOD_EDITION");
		const char *base = getenv("RECOMP_CODBOD_BASE");
		enabled = title && !strcmp(title, "PCSB00232") && (!v || !strcmp(v, "1")) &&
		          edition && !strcmp(edition, "PCSB00232") && !base &&
		          SDL_GetVersion() == SDL_VERSIONNUM(3, 4, 16);
	}
	if (!enabled) return 0;
	const char *driver = SDL_GetGPUDeviceDriver(dev);
	return driver && !strcmp(driver, "vulkan");
}
/* Include unsuccessful query and wait attempts in audit timing. These
 * counters are updated under gpu_m and stay off outside the audit. */
static void record_retirement(Uint64 begin, Uint32 count, Uint32 pending) {
	static unsigned total, calls, peak_backlog, attempts[12];
	static Uint64 cost, longest;
	const Uint64 ns = SDL_GetTicksNS() - begin;
	Uint32 bucket = 0;
	while (bucket < 11 && ns > (1000u << bucket)) ++bucket;
	++attempts[bucket];
	cost += ns; if (ns > longest) longest = ns;
	if (ndelayed > peak_backlog) peak_backlog = ndelayed;
	total += count;
	++calls;
	if (total / 4096 != (total - count) / 4096) {
		unsigned cumulative = 0, p99 = 0;
		while (p99 < 11) {
			cumulative += attempts[p99];
			if ((Uint64)cumulative * 100 >= (Uint64)calls * 99) break;
			++p99;
		}
		fprintf(stderr, "gpu: retired %u completed fences in %u batches (%u deferred), %llu us max %llu us, p99 bucket %u, peak backlog %u pages\n", total, calls, pending,
		        (unsigned long long)(cost / 1000), (unsigned long long)(longest / 1000), p99, peak_backlog);
	}
}
static void retire_batch(RetireBatch *batch) {
	if (!batch->count) return;
	const Uint64 begin = audit == 1 ? SDL_GetTicksNS() : 0;
	SDL_GPUFence *ready[RETIRE_LIMIT];
	Uint32 nr = 0, later = 0;
	SDL_ClearError();
	for (Uint32 i = 0; i < batch->count; ++i) {
		SDL_GPUFence *f = batch->fence[i];
		if (SDL_QueryGPUFence(batch->dev, f)) ready[nr++] = f;
		else {
			check_device_lost("fence release query", __func__, __LINE__);
			batch->fence[later++] = f;
		}
	}
	if (!nr) {
		if (audit == 1) record_retirement(begin, 0, later);
		return;
	}
	SDL_ClearError();
	if (!SDL_WaitForGPUFences(batch->dev, true, ready, nr)) {
		check_device_lost("fence retirement", __func__, __LINE__);
		static Uint32 retries;
		if (!(retries++ & 255))
			fprintf(stderr, "gpu: retrying fence retirement: %s\n", SDL_GetError());
		memcpy(batch->fence + later, ready, nr * sizeof *ready);
		if (audit == 1) record_retirement(begin, 0, batch->count);
		return;
	}
	for (Uint32 i = 0; i < nr; ++i) {
		record_fence(ready[i], 0);
		SDL_ReleaseGPUFence(batch->dev, ready[i]);
	}
	if (audit == 1) record_retirement(begin, nr, later);
	batch->count = later;
	if (!batch->count) batch->dev = NULL;
}
static void retire_batch_locked(void) {
	retire_batch(&active_release);
	if (ndelayed) {
		/* One older batch per submit, in round-robin order. */
		RetireBatch *old = &delayed[oldest];
		retire_batch(old);
		if (!old->count) --ndelayed;
		else if (ndelayed < DEFER_LIMIT) delayed[(oldest + ndelayed) % DEFER_LIMIT] = *old;
		oldest = (oldest + 1) % DEFER_LIMIT;
	}
}
/* The fast path retires a single deferred page. Only at capacity try a
 * bounded sweep before failing. Keep pages dense per device and preserve
 * ownership of all handles for which completion is still uncertain. */
static void compact_delayed(void) {
	Uint32 kept = 0;
	for (Uint32 i = 0; i < ndelayed; ++i) {
		RetireBatch *src = &delayed[(oldest + i) % DEFER_LIMIT];
		retire_batch(src);
		for (Uint32 j = 0; src->count && j < kept; ++j) {
			RetireBatch *dst = &delayed[(oldest + j) % DEFER_LIMIT];
			if (src->dev != dst->dev || dst->count == RETIRE_LIMIT) continue;
			Uint32 take = RETIRE_LIMIT - dst->count;
			if (take > src->count) take = src->count;
			src->count -= take;
			memcpy(dst->fence + dst->count, src->fence + src->count,
			       take * sizeof *src->fence);
			dst->count += take;
		}
		if (src->count) {
			if (kept != i) delayed[(oldest + kept) % DEFER_LIMIT] = *src;
			++kept;
		}
	}
	ndelayed = kept;
}
static int fits_release(const RetireBatch *batch, SDL_GPUDevice *dev) {
	return batch->count < RETIRE_LIMIT && (!batch->count || batch->dev == dev);
}
static void queue_release(SDL_GPUDevice *dev, SDL_GPUFence *f) {
	RetireBatch *batch = &active_release;
	if (!fits_release(batch, dev)) retire_batch_locked();
	if (!fits_release(batch, dev)) {
		/* Even a full queue may have completed work, or an active fence
		 * can signal during the sweep. Give previously refused waits
		 * one bounded retry at capacity. Never wait on an unready fence. */
		for (int pass = 0; pass < 2 && ndelayed == DEFER_LIMIT; ++pass) {
			compact_delayed();
			for (Uint32 i = 0; i < ndelayed; ++i) {
				RetireBatch *dst = &delayed[(oldest + i) % DEFER_LIMIT];
				if (fits_release(dst, dev)) {
					dst->fence[dst->count++] = f;
					return;
				}
			}
			retire_batch(batch);
			if (fits_release(batch, dev)) {
				batch->dev = dev;
				batch->fence[batch->count++] = f;
				return;
			}
		}
		if (ndelayed == DEFER_LIMIT) {
			/* No unconfirmed release or forced teardown on a failed driver. */
			fprintf(stderr, "gpu: unrecoverable fence retirement backlog (%u batches, exit 75)\n", ndelayed);
			fflush(stderr);
			_Exit(75);
		}
		if (!ndelayed)
			fprintf(stderr, "gpu: deferring unresolved fence batch (%u handles)\n", batch->count);
		delayed[(oldest + ndelayed++) % DEFER_LIMIT] = *batch;
		batch->count = 0;
	}
	batch->dev = dev;
	batch->fence[batch->count++] = f;
}
#else
#define retire_batch_locked() ((void)0)
#endif
bool gpu_submit_at(SDL_GPUCommandBuffer *cmd, const char *caller, int line) {
	gpu_lock();
	retire_batch_locked();
	SDL_ClearError();  /* classify this submit, never an earlier thread error */
	bool r = SDL_SubmitGPUCommandBuffer(cmd);
	if (!r) check_device_lost("submit", caller, line);
	else record_submit(NULL, caller, line);
	gpu_unlock();
	return r;
}
SDL_GPUFence *gpu_submit_fence_at(SDL_GPUCommandBuffer *cmd, const char *caller, int line) {
	gpu_lock();
	retire_batch_locked();
	SDL_ClearError();  /* classify this submit, never an earlier thread error */
	SDL_GPUFence *f = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
	if (!f) check_device_lost("submit with fence", caller, line);
	else record_submit(f, caller, line);
	gpu_unlock();
	return f;
}
bool gpu_submit(SDL_GPUCommandBuffer *cmd) { return gpu_submit_at(cmd, "legacy", 0); }
SDL_GPUFence *gpu_submit_fence(SDL_GPUCommandBuffer *cmd) { return gpu_submit_fence_at(cmd, "legacy", 0); }
void gpu_release_fence(SDL_GPUDevice *dev, SDL_GPUFence *f) {
	if (!f) return;
	gpu_lock();
#ifdef _WIN32
	if (retirement(dev)) {
		queue_release(dev, f);
		gpu_unlock();
		return;
	}
#endif
	record_fence(f, 0);
	SDL_ReleaseGPUFence(dev, f);
	gpu_unlock();
}
bool gpu_query_fence(SDL_GPUDevice *dev, SDL_GPUFence *f) { if (!f) return false; gpu_lock(); bool r = SDL_QueryGPUFence(dev, f); if (r) record_fence(f, 1); gpu_unlock(); return r; }
/* SDL_WaitForGPUFences's contract (all of them, or any one) as a poll of locked queries: a few yields
 * for a wait that is about to end, then 100 us sleeps (macOS's timer leeway makes those ~150 us; a
 * 10 ms readback wait is ~70 wakes). A null fence counts as signaled, as the callers' checks assume. */
bool gpu_wait_fences(SDL_GPUDevice *dev, bool wait_all, SDL_GPUFence *const *fences, Uint32 n) {
	for (int k = 0;; k++) {
		int done = wait_all;
		gpu_lock();
		/* Vulkan reports both NOT_READY and errors as false. Sample only
		 * on long waits. Clear stale thread errors before this poll. */
		const int inspect = (k & 63) == 63;
		if (inspect) SDL_ClearError();
		for (Uint32 i = 0; i < n; i++) {
			int q = !fences[i] || SDL_QueryGPUFence(dev, fences[i]);
			if (q) record_fence(fences[i], 1);
			if (inspect && !q) check_device_lost("fence wait", __func__, __LINE__);
			done = wait_all ? done && q : done || q;
		}
		gpu_unlock();
		if (done || !n) return true;
		if (k < 16) sched_yield();
#ifdef _WIN32
		/* Preserve the short-fence path. Back off only for long waits.
		 * No lock is held during sleep; every wake checks the real fence. */
		else if (k >= 48) usleep(350);
#endif
		else usleep(100);
	}
}
/* a locked empty submit: its cleanup loop retires every command buffer the GPU has finished, so a
 * fence another thread is about to look at or release outside this lock (SDL's own swapchain in-flight
 * fence: window.c's present loop) is referenced by nothing in SDL's submitted list any more */
void gpu_sweep(SDL_GPUDevice *dev) {
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(dev);
	if (cmd) gpu_submit_at(cmd, __func__, __LINE__);
}
