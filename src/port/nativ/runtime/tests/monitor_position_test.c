/* Standalone test. Include the runtime core and platform directories. */
#include "metrics.c"
#include <assert.h>

static int px, py, size = 100;
double plat_cpu_seconds(void) { return 1; }
int plat_cpu_count(void) { return 8; }
uint64_t guest_time_us_peek(void) { return now_us(); }
int settings_has(const char *key) { return 0; }
int settings_int(const char *key, int def) {
	if (!strcmp(key, "codbod_osd_x")) return px;
	if (!strcmp(key, "codbod_osd_y")) return py;
	if (!strcmp(key, "codbod_osd_size")) return size;
	return def;
}
void gfx_gpu_get_counts(uint32_t *a, uint32_t *b) { *a = *b = 0; }

static void check_pixels(int w, int h, int x, int y) {
	px = x;
	py = y;
	const int stride = w + 3;
	uint8_t *frame = malloc(4 * stride * h);
	assert(frame);
	memset(frame, 255, 4 * stride * h);
	metrics_osd_composite(frame, stride, w, h);
	MonitorRect box = monitor_position(w, h, 0, osd_w, osd_h, x, y, size);
	assert(box.w && box.h && box.x >= 0 && box.y >= 0);
	assert(box.x + box.w <= w && box.y + box.h <= h);
	for (int j = 0; j < h; ++j) for (int i = 0; i < stride; ++i) {
		if (i < box.x || i >= box.x + box.w || j < box.y || j >= box.y + box.h)
			assert(frame[4 * (j * stride + i)] == 255);
	}
	assert(frame[4 * (box.y * stride + box.x)] != 255);
	free(frame);
}

int main(void) {
	MonitorRect box = monitor_position(960, 544, 32, 200, 80, 5000, 5000, 100);
	assert(box.x == 380 && box.y == 248 && box.scale == 1);
	box = monitor_position(960, 544, 32, 200, 80, -1, 20000, 100);
	assert(box.x == 4 && box.y == 460);
	box = monitor_position(1920, 1080, 32, 200, 80, 10000, 0, 100);
	assert(box.x == 1712 && box.y == 40);
	assert(!monitor_position(128, 16, 16, 200, 80, 0, 0, 100).scale);
    box = monitor_position(960, 544, 0, 200, 80, 10000, 10000, 150);
    assert(box.w==300 && box.h==120 && box.x==656 && box.y==420);
    box = monitor_position(960, 544, 0, 200, 80, 10000, 10000, 75);
    assert(box.w==150 && box.h==60 && box.x==806 && box.y==480);
	uint64_t now = now_us();
	for (int i = 79; i >= 0; --i) gring_push(now - i * 16667, 16667);
	maybe_tick(now);
	for (size = 75; size <= 150; size += 25) for (int level = 1; level <= 5; level++) {
		rebuild_osd(level);
		check_pixels(960, 544, 0, 0);
		check_pixels(960, 544, 10000, 10000);
		check_pixels(64, 31, 3500, 7500);
		check_pixels(1, 1, 10000, 10000);
	}
	puts("Monitor position PASS: five profiles, menu, clamping, stride and tiny frames");
}
