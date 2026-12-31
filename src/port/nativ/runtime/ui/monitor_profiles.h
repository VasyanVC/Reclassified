#include "monitor_position.h"

/* Included after the HUD text helpers. Sample only while the graph is visible. */
static void draw_monitor_profile(ImDrawList *dl, int mode) {
	ImFont *font = ImGui::GetFont();
	const float font_size = ImGui::GetFontSize() * 2.f;
	const ImU32 mint = IM_COL32(100, 239, 201, 255);
	const ImU32 white = IM_COL32(245, 248, 253, 255);
	float width = 0;
	for (int i = 0; i < g_nosd; ++i)
		width = std::max(width, font->CalcTextSizeA(font_size, FLT_MAX, 0.f, g_osd[i]).x);
	const ImVec2 display = ImGui::GetIO().DisplaySize;
	const float bar = g_bar_h * g_bar_vis * g_bar_vis * (3.f - 2.f * g_bar_vis);
	const int rows = g_nosd + (mode == 3 ? 2 : 0);
	const MonitorRect box = monitor_position((int)display.x, (int)display.y, (int)ceilf(bar),
	    (int)ceilf(width + 12), (int)ceilf(rows * (font_size + 2) + 12),
	    settings_int("codbod_osd_x", 0), settings_int("codbod_osd_y", 0), settings_int("codbod_osd_size", 100));
	if (!box.scale) return;
	const float scale = box.scale, fs = font_size * scale, pad = 6 * scale, lh = fs + 2 * scale;
	const float graph = mode == 3 ? 2 * lh : 0;
	const float x = box.x, y = box.y, bottom = y + box.h;
	mosaic::monitorBounds = {x, y, x + box.w, bottom};
	mosaic::monitorFrame = ImGui::GetFrameCount();
	width *= scale;
	dl->PushClipRect({x, y}, {x + box.w, bottom}, true);
	dl->AddRectFilled({x, y}, {x + box.w, bottom}, IM_COL32(7, 12, 19, 201));
	dl->AddRectFilled({x, y}, {x + scale * 3, bottom}, mint);
	for (int i = 0; i < g_nosd; ++i) {
		const ImU32 color = i == 0 ? mint : white;
		overlay_game_text(dl, font, fs, {x + pad, y + pad + i * lh}, display.x / 960 * scale, color, g_osd[i]);
	}
	if (graph) {
		float ms[64];
		const int n = metrics_osd_history(ms, 64);
		const float base = bottom - pad;
		for (int i = 1; i <= 2; ++i) {
			float h = base - i * graph / 3;
			dl->AddLine({x + pad, h}, {x + pad + width, h}, IM_COL32(255, 255, 255, 52));
		}
		ImVec2 points[64];
		for (int i = 0; i < n; ++i)
			points[i] = {x + pad + width * (64 - n + i) / 63, base - graph * std::min(ms[i] / 50.f, 1.f)};
		if (n > 1) dl->AddPolyline(points, n, mint, 2.f * scale);
	}
	dl->PopClipRect();
}
