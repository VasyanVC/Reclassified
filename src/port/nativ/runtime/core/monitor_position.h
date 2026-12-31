#ifndef RECOMP_MONITOR_POSITION_H
#define RECOMP_MONITOR_POSITION_H

typedef struct MonitorRect {
	int x, y, w, h;
	float scale;
} MonitorRect;

/* Coordinates are ten-thousandths of the remaining travel, after fitting the panel. */
static inline int monitor_offset(int travel, int value) {
	if (value <= 0) return 0;
	if (value >= 10000) return travel;
	return (int)(travel * (value / 10000.0) + 0.5);
}

static inline MonitorRect monitor_position(int w, int h, int bar, int pw, int ph, int x, int y, int percent) {
	MonitorRect box = {0, 0, 0, 0, 0};
	const int mx = (int)(w * 0.004 + 0.5), my = (int)(h * 0.0075 + 0.5);
	const int aw = w - 2 * mx, ah = h - bar - 2 * my;
	if (aw <= 0 || ah <= 0 || pw <= 0 || ph <= 0) return box;
	box.scale = (percent < 75 ? 75 : percent > 150 ? 150 : percent) / 100.f;
	if (pw * box.scale > aw) box.scale = (float)aw / pw;
	if (ph * box.scale > ah) box.scale = (float)ah / ph;
	box.w = (int)(pw * box.scale + 0.5f);
	box.h = (int)(ph * box.scale + 0.5f);
	if (!box.w) box.w = 1;
	if (!box.h) box.h = 1;
	box.x = mx + monitor_offset(aw - box.w, x);
	box.y = bar + my + monitor_offset(ah - box.h, y);
	return box;
}

#endif
