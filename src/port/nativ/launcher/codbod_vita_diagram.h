#ifndef CODBOD_VITA_DIAGRAM_H
#define CODBOD_VITA_DIAGRAM_H

enum class VitaPart {
	none, up, down, left, right, cross, circle, square, triangle, l, r, select, start,
	left_stick, right_stick, front, rear
};

struct VitaDiagram {
	ImDrawList *draw;
	ImVec2 origin;
	float scale;

	ImVec2 point(float x, float y) const { return {origin.x + scale * x, origin.y + scale * y}; }

	void plate(float x, float y, float w, float h, float radius, ImU32 fill, ImU32 edge) const {
		draw->AddRectFilled(point(x, y), point(x + w, y + h), fill, radius * scale);
		draw->AddRect(point(x, y), point(x + w, y + h), edge, radius * scale);
	}

	void mark(float x, float y, const char *label, ImU32 color) const {
		const float font_size = std::clamp(scale * 20, 9.0f, ImGui::GetFontSize());
		ImFont *font = ImGui::GetFont();
		const ImVec2 size = font->CalcTextSizeA(font_size, FLT_MAX, 0, label);
		const ImVec2 at = point(x, y);
		draw->AddText(font, font_size, {at.x - size.x * .5f, at.y - size.y * .5f}, color, label);
	}
	void line(float x1, float y1, float x2, float y2, ImU32 color, float width = 2) const {
		draw->AddLine(point(x1, y1), point(x2, y2), color, std::max(1.0f, width * scale));
	}
};

static VitaPart cod_vita_diagram(const char *id, bool rear, VitaPart selected, float max_em) {
	const float available = std::max(1.0f, ImGui::GetContentRegionAvail().x);
	const float width = std::min(available, ImGui::GetFontSize() * max_em);
	const ImVec2 start = ImGui::GetCursorScreenPos();
	const VitaDiagram d{ImGui::GetWindowDrawList(), {start.x + (available - width) * .5f, start.y}, width / 460};
	ImGui::PushID(id);
	VitaPart clicked = VitaPart::none;
	const ImU32 edge = IM_COL32(109, 121, 123, 255), ink = IM_COL32(228, 229, 218, 255);
	const ImU32 shell = IM_COL32(64, 72, 72, 255), rim = IM_COL32(38, 46, 46, 255);
	const ImU32 surface = IM_COL32(18, 25, 26, 255), raised = IM_COL32(33, 41, 41, 255);
	const ImU32 amber = ui::u32(ui::accent_hi);
	if (!rear) {
		d.plate(31, 6, 69, 31, 11, rim, edge);
		d.plate(360, 6, 69, 31, 11, rim, edge);
	}
	d.plate(7, 15, 446, 183, 75, rim, edge);
	d.plate(13, 21, 434, 171, 69, shell, rim);

	const auto hotspot = [&](VitaPart part, const char *label, float px, float py, float w, float h) {
		ImGui::SetCursorScreenPos(d.point(px, py));
		if (ImGui::InvisibleButton(label, {w * d.scale, h * d.scale}, ImGuiButtonFlags_EnableNav)) clicked = part;
		if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", label);
		return selected == part || ImGui::IsItemHovered() || ImGui::IsItemFocused();
	};
	if (rear) {
		const bool touch = hotspot(VitaPart::rear, "Rear touch", 87, 40, 286, 132);
		d.plate(82, 35, 296, 142, 15, rim, shell);
		d.plate(87, 40, 286, 132, 12, surface, touch ? amber : edge);
		for (int y = 56; y <= 155; y += 14)
			for (int x = 104; x <= 357; x += 14)
				d.draw->AddCircleFilled(d.point(x, y), std::max(.6f, 1.45f * d.scale), edge, 8);
	} else {
		const bool screen = hotspot(VitaPart::front, "Front touchscreen", 98, 32, 264, 149);
		d.plate(91, 25, 278, 163, 10, rim, shell);
		d.plate(98, 32, 264, 149, 5, surface, screen ? amber : edge);
		d.line(107, 40, 353, 40, raised);

		const auto control = [&](VitaPart part, const char *label, float px, float py, float w, float h, float radius) {
			const bool active = hotspot(part, label, px - w / 2, py - h / 2, w, h);
			d.plate(px - w / 2, py - h / 2, w, h, radius, raised, active ? amber : edge);
			return active ? amber : ink;
		};
		d.mark(67, 15, "L", control(VitaPart::l, "Aim / L", 67, 15, 36, 18, 7));
		d.mark(393, 15, "R", control(VitaPart::r, "Fire / R", 393, 15, 36, 18, 7));

		const auto direction = [&](VitaPart part, const char *label, float x, float y, float dx, float dy) {
			const auto color = control(part, label, x, y, 20, 20, 4);
			d.draw->AddTriangleFilled(d.point(x + 5 * dx, y + 5 * dy),
			                          d.point(x - 3 * dx + 4 * dy, y - 3 * dy - 4 * dx),
			                          d.point(x - 3 * dx - 4 * dy, y - 3 * dy + 4 * dx), color);
		};
		d.plate(40, 57, 36, 52, 7, rim, shell);
		d.plate(32, 68, 52, 30, 7, rim, shell);
		direction(VitaPart::up, "D-pad up", 58, 62, 0, -1);
		direction(VitaPart::down, "D-pad down", 58, 104, 0, 1);
		direction(VitaPart::left, "D-pad left", 36, 83, -1, 0);
		direction(VitaPart::right, "D-pad right", 80, 83, 1, 0);

		const auto triangle = control(VitaPart::triangle, "Triangle", 403, 62, 20, 20, 10);
		d.draw->AddTriangle(d.point(403, 56), d.point(398, 66), d.point(408, 66), triangle, 1.0f);
		const auto square = control(VitaPart::square, "Square", 381, 83, 20, 20, 10);
		d.draw->AddRect(d.point(377, 79), d.point(385, 87), square);
		const auto circle = control(VitaPart::circle, "Circle / Back", 425, 83, 20, 20, 10);
		d.draw->AddCircle(d.point(425, 83), std::max(1.3f, 4.5f * d.scale), circle, 12);
		const auto cross = control(VitaPart::cross, "Cross / Confirm", 403, 104, 20, 20, 10);
		d.line(399, 100, 407, 108, cross);
		d.line(407, 100, 399, 108, cross);

		const auto stick = [&](VitaPart part, const char *label, float x) {
			control(part, label, x, 137, 34, 34, 17);
			d.draw->AddCircleFilled(d.point(x, 137), 11 * d.scale, shell, 24);
			d.draw->AddCircle(d.point(x, 137), 8 * d.scale, edge, 20);
		};
		stick(VitaPart::left_stick, "Left stick", 62);
		stick(VitaPart::right_stick, "Right stick", 398);
		control(VitaPart::select, "Select", 389, 165, 18, 12, 6);
		control(VitaPart::start, "Start", 414, 165, 18, 12, 6);
	}
	ImGui::SetCursorScreenPos(start);
	ImGui::Dummy({available, 208 * d.scale});
	ImGui::PopID();
	return clicked;
}

#endif
