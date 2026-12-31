#ifndef CODBOD_BINDINGS_UI_H
#define CODBOD_BINDINGS_UI_H

#include <algorithm>
#include <iterator>
#include "ui_theme.h"
#include "codbod_vita_diagram.h"

struct CodControlRequest {
	int pad_action = -1;
	bool device = false;
	bool touch = false;
};
enum CodKeyAction {
	CK_FORWARD, CK_BACK, CK_MOVE_LEFT, CK_MOVE_RIGHT, CK_SPRINT,
	CK_CROSS, CK_CIRCLE, CK_SQUARE, CK_TRIANGLE, CK_L, CK_R, CK_START, CK_SELECT,
	CK_UP, CK_DOWN, CK_LEFT, CK_RIGHT, CK_COUNT
};

static constexpr const char *cod_controller_actions[PBA_N] = {
	"Jump", "Crouch", "Reload / interact", "Switch weapon", "Aim", "Fire", "Pause", "Scoreboard",
	"Select streak", "Sprint (D-pad)", "Weapon module", "NVG / use streak", "Touch actions", "Steady aim",
	"L3 (PS TV)", "Recenter gyro",
};

/* CoD keeps a title-specific copy on the first edit, just like enabling
 * "Different buttons for this game" in the in-game controls. */
static constexpr struct KeyBinding { const char *key, *action, *default_key; } cod_keyboard[CK_COUNT] = {
	{"bind_move_up", "Move forward", "W"}, {"bind_move_down", "Move back", "S"},
	{"bind_move_left", "Move left", "A"}, {"bind_move_right", "Move right", "D"},
	{"bind_sprint", "Sprint (hold)", "Left Shift"},
	{"bind_cross", cod_controller_actions[PBA_CROSS], "Space"}, {"bind_circle", cod_controller_actions[PBA_CIRCLE], "C"},
	{"bind_square", cod_controller_actions[PBA_SQUARE], "F"}, {"bind_triangle", cod_controller_actions[PBA_TRIANGLE], "E"},
	{"bind_l", cod_controller_actions[PBA_L], "Q"}, {"bind_r", cod_controller_actions[PBA_R], "R"},
	{"bind_start", cod_controller_actions[PBA_START], "Return"}, {"bind_select", cod_controller_actions[PBA_SELECT], "Tab"},
	{"bind_up", cod_controller_actions[PBA_UP], "Up"}, {"bind_down", cod_controller_actions[PBA_DOWN], "Down"},
	{"bind_left", cod_controller_actions[PBA_LEFT], "Left"}, {"bind_right", cod_controller_actions[PBA_RIGHT], "Right"},
};
static constexpr VitaPart cod_key_parts[CK_COUNT] = {
	VitaPart::left_stick, VitaPart::left_stick, VitaPart::left_stick, VitaPart::left_stick, VitaPart::none,
	VitaPart::cross, VitaPart::circle, VitaPart::square, VitaPart::triangle, VitaPart::l, VitaPart::r,
	VitaPart::start, VitaPart::select, VitaPart::up, VitaPart::down, VitaPart::left, VitaPart::right,
};
static constexpr VitaPart cod_pad_parts[PBA_N] = {
	VitaPart::cross, VitaPart::circle, VitaPart::square, VitaPart::triangle, VitaPart::l, VitaPart::r,
	VitaPart::start, VitaPart::select, VitaPart::up, VitaPart::down, VitaPart::left, VitaPart::right,
	VitaPart::front, VitaPart::rear, VitaPart::none, VitaPart::none,
};
static SDL_Keycode cod_key_code(const SetTarget &t, const KeyBinding &binding) {
	const std::string name = tget(t, binding.key, binding.default_key);
	const SDL_Keycode key = SDL_GetKeyFromName(name.c_str());
	return name.empty() || key != SDLK_UNKNOWN ? key : SDL_GetKeyFromName(binding.default_key);
}
static PadBinds cod_pad_binds(const SetTarget &t) {
	PadBinds binds{};
	pb_resolve(&binds, [](const char *name, void *ctx) -> const char * {
		const std::string *entry = ini_find(*static_cast<Ini *>(ctx), name);
		return entry ? entry->c_str() : nullptr;
	}, t.x, tget(t, "shoulder_buttons", "triggers") == "bumpers");
	return binds;
}
static void keep_cod_bindings(const SetTarget &t) {
	if (atoi(tget(t, "bindings_own", "0").c_str()) != 0) return;
	const PadBinds binds = cod_pad_binds(t);
	for (const KeyBinding &b : cod_keyboard) target_write(t, b.key, SDL_GetKeyName(cod_key_code(t, b)));
	for (int a = 0; a < PBA_N; a++) {
		char key[24]; target_write(t, pb_key(a, key, sizeof key), pb_input_name(binds.in[a]));
	}
	target_write(t, "bindings_own", "1");
}

static const char *cod_pad_label(int input, SDL_GamepadType type) {
	if (input == PBI_NONE) return "Unbound";
	const bool ps = type == SDL_GAMEPAD_TYPE_PS3 || type == SDL_GAMEPAD_TYPE_PS4 || type == SDL_GAMEPAD_TYPE_PS5;
	const bool sw = type >= SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO && type <= SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR;
	if (input >= SDL_GAMEPAD_BUTTON_SOUTH && input <= SDL_GAMEPAD_BUTTON_NORTH) {
		switch (SDL_GetGamepadButtonLabelForType(type, (SDL_GamepadButton)input)) {
		case SDL_GAMEPAD_BUTTON_LABEL_A: return "A";
		case SDL_GAMEPAD_BUTTON_LABEL_B: return "B";
		case SDL_GAMEPAD_BUTTON_LABEL_X: return "X";
		case SDL_GAMEPAD_BUTTON_LABEL_Y: return "Y";
		case SDL_GAMEPAD_BUTTON_LABEL_CROSS: return "Cross";
		case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE: return "Circle";
		case SDL_GAMEPAD_BUTTON_LABEL_SQUARE: return "Square";
		case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE: return "Triangle";
		default: return pb_input_name(input);
		}
	}
	switch (input) {
	case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return sw ? "L" : ps ? "L1" : "LB";
	case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return sw ? "R" : ps ? "R1" : "RB";
	case PBI_LTRIG: return sw ? "ZL" : ps ? "L2" : "LT";
	case PBI_RTRIG: return sw ? "ZR" : ps ? "R2" : "RT";
	case SDL_GAMEPAD_BUTTON_BACK: return sw ? "Minus" : ps ? "Share / Select" : "View / Back";
	case SDL_GAMEPAD_BUTTON_START: return sw ? "Plus" : ps ? "Options / Start" : "Menu / Start";
	case SDL_GAMEPAD_BUTTON_LEFT_STICK: return "Left stick click";
	case SDL_GAMEPAD_BUTTON_RIGHT_STICK: return "Right stick click";
	case SDL_GAMEPAD_BUTTON_DPAD_UP: return "D-pad up";
	case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return "D-pad down";
	case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return "D-pad left";
	case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return "D-pad right";
	case SDL_GAMEPAD_BUTTON_TOUCHPAD: return "Touchpad click";
	case SDL_GAMEPAD_BUTTON_MISC1: return "Extra button";
	default: return pb_input_name(input);
	}
}

enum class CodCaptureDevice { none, keyboard, controller };

static struct {
	CodCaptureDevice device = CodCaptureDevice::none;
	int action = -1;
	Uint64 deadline = 0;
	SDL_Keycode key = SDLK_UNKNOWN;
	SDL_Gamepad *pad = nullptr;
	bool pad_down[SDL_GAMEPAD_BUTTON_COUNT]{};
	bool left_trigger_down = false, right_trigger_down = false;
	int input = -2;
	bool cancel = false;
} g_cod_capture;

/* Keep the selected SDL handle across listens. Opening a fresh gamepad handle
 * can report a held trigger as zero until the next hardware update. */
static SDL_Gamepad *g_cod_listen_pad;

static void cod_close_capture() {
	g_cod_capture = {};
	ImGui::CloseCurrentPopup();
}

static void cod_start_capture(CodCaptureDevice device, int action) {
	g_cod_capture.device = device;
	g_cod_capture.action = action;
	g_cod_capture.deadline = SDL_GetTicks() + 5000;
}

static bool capture_binding_key(const SDL_Event &event) {
	if (g_cod_capture.device == CodCaptureDevice::none) return false;
	if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST) g_cod_capture.cancel = true;
	if (event.type != SDL_EVENT_KEY_DOWN && event.type != SDL_EVENT_KEY_UP) return false;
	if (event.key.key == SDLK_ESCAPE) {
		if (event.type == SDL_EVENT_KEY_DOWN) g_cod_capture.cancel = true;
		return true;
	}
	if (g_cod_capture.device != CodCaptureDevice::keyboard) return g_cod_capture.input == -2;
	if (g_cod_capture.key != SDLK_UNKNOWN && g_cod_capture.key != SDLK_F10) return false;
	if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat &&
	    (g_cod_capture.key == SDLK_UNKNOWN || g_cod_capture.key == SDLK_F10)) g_cod_capture.key = event.key.key;
	return true;
}

enum class CodConflict { pending, swap, replace };

static CodConflict cod_binding_conflict(const char *input, const char *action) {
	ImGui::Text("%s is assigned to %s.", input, action);
	if (ImGui::Button("Swap bindings")) return CodConflict::swap;
	ImGui::SameLine();
	if (ImGui::Button("Replace binding")) return CodConflict::replace;
	return CodConflict::pending;
}

static const char *cod_keyboard_label(SDL_Keycode key) {
	return key == SDLK_UNKNOWN ? "Unbound" : SDL_GetKeyName(key);
}

static bool cod_binding_row(const char *caption, const char *value, float field = 0) {
	const float column = ImGui::GetContentRegionAvail().x;
	const float caption_width = ImGui::CalcTextSize(caption).x + ImGui::GetStyle().ItemSpacing.x;
	const float split = ImGui::GetCursorPosX() + std::max(column * .46f, caption_width);
	if (field > 0) {
		ImGui::BeginGroup();
		ImGui::AlignTextToFramePadding();
		ImGui::TextUnformatted(caption);
	} else {
		ImGui::AlignTextToFramePadding();
		ImGui::TextUnformatted(caption);
		if (caption_width < column * .68f) {
			ImGui::SameLine();
			ImGui::SetCursorPosX(split);
		}
	}
	const std::string label = std::string(value) + "###input";
	const bool pressed = ImGui::Button(label.c_str(), {field > 0 ? field : -FLT_MIN, 0});
	if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s: %s", caption, value);
	if (field > 0) ImGui::EndGroup();
	return pressed;
}

template<typename Draw>
static void cod_binding_group(const char *title, std::initializer_list<int> items,
                              const Draw &draw) {
	ImGui::SeparatorText(title);
	const float em = ImGui::GetFontSize();
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {ImGui::GetStyle().FramePadding.x, .31f * em});
	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {ImGui::GetStyle().ItemSpacing.x, .44f * em});
	for (int item : items) draw(item);
	ImGui::PopStyleVar(2);
}

template<typename Draw>
static void cod_binding_cross(const char *title, const int (&items)[4], const Draw &draw) {
	ImGui::SeparatorText(title);
	const float em = ImGui::GetFontSize();
	const float gap = ImGui::GetStyle().ItemSpacing.x;
	const float width = ImGui::GetContentRegionAvail().x;
	if (width < 10 * em) {
		for (int item : items) draw(item);
		return;
	}
	const float field = (width - gap) * .5f;
	const float offset = (width - field) * .5f;
	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {gap, .16f * em});
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {.42f * em, .19f * em});
	ImGui::Indent(offset);
	draw(items[0], field);
	ImGui::Unindent(offset);
	draw(items[1], field);
	ImGui::SameLine(0, gap);
	draw(items[2], field);
	ImGui::Indent(offset);
	draw(items[3], field);
	ImGui::Unindent(offset);
	ImGui::PopStyleVar(2);
}

template<typename Draw>
static void cod_binding_strip(const int (&items)[4], const Draw &draw) {
	const float em = ImGui::GetFontSize();
	const float width = ImGui::GetContentRegionAvail().x;
	const float gap = ImGui::GetStyle().ItemSpacing.x;
	const int columns = width < 18 * em ? 2 : 4;
	const float field = (width - gap * (columns - 1)) / columns;
	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {gap, .33f * em});
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {.42f * em, .24f * em});
	for (int i = 0; i < 4; ++i) {
		if (i % columns) ImGui::SameLine(0, gap);
		draw(items[i], field);
	}
	ImGui::PopStyleVar(2);
}

// Keep the narrow view in the parent scroll area so every assignment is reachable.
template<typename Left, typename Center, typename Right>
static void cod_binding_layout(const Left &left, const Center &center, const Right &right) {
	const float width = ImGui::GetContentRegionAvail().x;
	if (width < 33 * ImGui::GetFontSize()) {
		center(true);
		left();
		right();
		return;
	}
	const bool wide = width >= 55 * ImGui::GetFontSize();
	if (!wide) center(false);
	if (ImGui::BeginTable("assignments", wide ? 3 : 2, ImGuiTableFlags_SizingStretchProp)) {
		ImGui::TableSetupColumn("Left", ImGuiTableColumnFlags_WidthStretch, 1);
		if (wide) ImGui::TableSetupColumn("Vita", ImGuiTableColumnFlags_WidthStretch, 1.8f);
		ImGui::TableSetupColumn("Right", ImGuiTableColumnFlags_WidthStretch, 1);
		ImGui::TableNextColumn();
		left();
		if (wide) {
			ImGui::TableNextColumn();
			center(true);
		}
		ImGui::TableNextColumn();
		right();
		ImGui::EndTable();
	}
}

static SDL_GamepadType cod_controller_type();

static VitaPart cod_vita_pair(bool stacked, VitaPart selected, const PadBinds &binds, bool keyboard) {
	const SDL_GamepadType type = cod_controller_type();
	const char *front_value = keyboard ? "Left click" : cod_pad_label(binds.in[PBA_L2], type);
	const char *rear_value = cod_pad_label(binds.in[PBA_R2], type);
	const float em = ImGui::GetFontSize();
	const float rail_width = std::max(5.2f * em, std::max(ImGui::CalcTextSize(front_value).x, ImGui::CalcTextSize(rear_value).x)
		+ 2 * ImGui::GetStyle().FramePadding.x);
	const auto surface = [&](bool rear, const char *id) {
		ImGui::PushID(id);
		ImGui::TextDisabled("%s", rear ? "Rear" : "Front");
		const float max_em = stacked ? (rear ? 16.0f : 19.0f) : 15.0f;
		VitaPart result = VitaPart::none;
		const auto assignment = [&](bool alongside) {
			const char *caption = cod_controller_actions[rear ? PBA_R2 : PBA_L2];
			const char *binding = rear ? (keyboard ? "Right click" : rear_value) : front_value;
			const float field = alongside ? std::max(1.0f, ImGui::GetContentRegionAvail().x - 1) : 0;
			if (cod_binding_row(caption, binding, field))
				result = rear ? VitaPart::rear : VitaPart::front;
			if (rear && ImGui::IsItemHovered()) {
				if (keyboard) ImGui::SetTooltip("Hold Alt while mouse look is active. Click here to edit the controller binding: %s.", rear_value);
				else ImGui::SetTooltip("Rear touch / hold breath (sniper): %s.", binding);
			}
		};
		const float width = ImGui::GetContentRegionAvail().x;
		if (width >= 2 * rail_width + 12 * em &&
		    ImGui::BeginTable("touch layout", 3, ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_NoPadOuterX)) {
			ImGui::TableSetupColumn("Left control", ImGuiTableColumnFlags_WidthFixed, rail_width);
			ImGui::TableSetupColumn("Diagram", ImGuiTableColumnFlags_WidthStretch);
			ImGui::TableSetupColumn("Right control", ImGuiTableColumnFlags_WidthFixed, rail_width);
			ImGui::TableNextColumn();
			if (!rear) {
				ImGui::Dummy({0, em});
				assignment(true);
			}
			ImGui::TableNextColumn();
			const VitaPart diagram = cod_vita_diagram(id, rear, selected, max_em);
			if (diagram != VitaPart::none) result = diagram;
			ImGui::TableNextColumn();
			if (rear) {
				ImGui::Dummy({0, em});
				assignment(true);
			}
			ImGui::EndTable();
		} else {
			result = cod_vita_diagram(id, rear, selected, max_em);
			assignment(false);
		}
		ImGui::PopID();
		return result;
	};
	if (!stacked && !ImGui::BeginTable("diagram sides", 2, ImGuiTableFlags_SizingStretchSame))
		return VitaPart::none;
	if (!stacked) ImGui::TableNextColumn();
	const VitaPart front = surface(false, "front");
	if (!stacked) ImGui::TableNextColumn();
	const VitaPart rear = surface(true, "rear");
	if (!stacked) ImGui::EndTable();
	return rear == VitaPart::none ? front : rear;
}

static CodControlRequest cod_keyboard_editor(const SetTarget &t) {
	const PadBinds pad_binds = cod_pad_binds(t);
	VitaPart clicked = VitaPart::none;
	static VitaPart hovered = VitaPart::none;
	const auto row = [&](int i, float field = 0) {
		const KeyBinding &binding = cod_keyboard[i];
		const SDL_Keycode key = cod_key_code(t, binding);
		ImGui::PushID(binding.key);
		if (cod_binding_row(binding.action, cod_keyboard_label(key), field)) cod_start_capture(CodCaptureDevice::keyboard, i);
		if (ImGui::IsItemHovered() || ImGui::IsItemFocused()) hovered = cod_key_parts[i];
		if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) ImGui::OpenPopup("key options");
		if (ImGui::BeginPopup("key options")) {
			if (ImGui::MenuItem("Clear binding", nullptr, false, key != SDLK_UNKNOWN)) {
				keep_cod_bindings(t);
				target_write(t, binding.key, "");
			}
			if (ImGui::MenuItem("Restore this key")) {
				cod_start_capture(CodCaptureDevice::keyboard, i);
				g_cod_capture.key = SDL_GetKeyFromName(binding.default_key);
			}
			ImGui::EndPopup();
		}
		ImGui::PopID();
	};
	const VitaPart selected = g_cod_capture.device == CodCaptureDevice::keyboard ?
	                         cod_key_parts[g_cod_capture.action] : hovered;
	hovered = VitaPart::none;
	cod_binding_layout([&] {
		cod_binding_cross("D-pad", {CK_UP, CK_LEFT, CK_RIGHT, CK_DOWN}, row);
		cod_binding_cross("Left stick", {CK_FORWARD, CK_MOVE_LEFT, CK_MOVE_RIGHT, CK_BACK}, row);
	}, [&](bool stacked) {
		cod_binding_strip({CK_L, CK_SELECT, CK_START, CK_R}, row);
		clicked = cod_vita_pair(stacked, selected, pad_binds, true);
	}, [&] {
		cod_binding_cross("Face buttons", {CK_TRIANGLE, CK_SQUARE, CK_CIRCLE, CK_CROSS}, row);
		ImGui::SeparatorText("Right stick");
		if (ImGui::Button("Mouse look settings", {-FLT_MIN, 0})) clicked = VitaPart::right_stick;
		cod_binding_group("Movement", {CK_SPRINT}, row);
		if (ImGui::Button("Restore keyboard defaults")) {
			keep_cod_bindings(t);
			for (const KeyBinding &binding : cod_keyboard) target_write(t, binding.key, binding.default_key);
		}
	});
	if (clicked == VitaPart::rear) return {PBA_R2};
	if (clicked == VitaPart::front) return {-1, false, true};
	if (clicked == VitaPart::right_stick) return {-1, true, false};
	if (clicked == VitaPart::left_stick) ImGui::OpenPopup("Left stick directions");
	else if (clicked != VitaPart::none) {
		const auto mapped = std::find(std::begin(cod_key_parts), std::end(cod_key_parts), clicked);
		if (mapped != std::end(cod_key_parts)) cod_start_capture(CodCaptureDevice::keyboard, int(mapped - cod_key_parts));
	}
	if (ImGui::BeginPopup("Left stick directions")) {
		for (int i : {CK_FORWARD, CK_MOVE_LEFT, CK_MOVE_RIGHT, CK_BACK})
			if (ImGui::MenuItem(cod_keyboard[i].action, cod_keyboard_label(cod_key_code(t, cod_keyboard[i]))))
				cod_start_capture(CodCaptureDevice::keyboard, i);
		ImGui::EndPopup();
	}
	if (g_cod_capture.device != CodCaptureDevice::keyboard) return {};
	if (!ImGui::IsPopupOpen("Change key")) ImGui::OpenPopup("Change key");
	if (ImGui::BeginPopupModal("Change key", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
		const int selected = g_cod_capture.action;
		const SDL_Keycode key = g_cod_capture.key;
		const bool has_key = key != SDLK_UNKNOWN && key != SDLK_F10;
		const Uint64 now = SDL_GetTicks();
		bool close = g_cod_capture.cancel || (!has_key && now >= g_cod_capture.deadline);
		if (!close && has_key) {
			const KeyBinding &binding = cod_keyboard[selected];
			int other = -1;
			for (int i = 0; i < CK_COUNT; ++i)
				if (i != selected && cod_key_code(t, cod_keyboard[i]) == key) { other = i; break; }
			const CodConflict choice = other < 0 ? CodConflict::swap : cod_binding_conflict(SDL_GetKeyName(key), cod_keyboard[other].action);
			if (choice != CodConflict::pending) {
				const SDL_Keycode old = cod_key_code(t, binding);
				if (key != old || other >= 0) {
					keep_cod_bindings(t);
					if (other >= 0) target_write(t, cod_keyboard[other].key,
						choice == CodConflict::swap && old != SDLK_UNKNOWN ? SDL_GetKeyName(old) : "");
					target_write(t, binding.key, SDL_GetKeyName(key));
				}
				close = true;
			}
		} else if (!close) {
			ImGui::Text("Press a key for %s (%llu s).", cod_keyboard[selected].action,
			            static_cast<unsigned long long>((g_cod_capture.deadline - now + 999) / 1000));
			if (key == SDLK_F10) ImGui::TextDisabled("F10 opens the overlay. Choose another key.");
		}
		if (ImGui::Button("Cancel") || close) cod_close_capture();
		ImGui::EndPopup();
	}
	return {};
}

static bool cod_trigger_down(Sint16 value, bool was_down) {
	return was_down ? value > 8192 : value >= 16384;
}

static void cod_start_pad_capture(int action, SDL_JoystickID device) {
	if (g_cod_listen_pad && (!SDL_GamepadConnected(g_cod_listen_pad) || SDL_GetGamepadID(g_cod_listen_pad) != device)) {
		SDL_CloseGamepad(g_cod_listen_pad);
		g_cod_listen_pad = nullptr;
	}
	if (!g_cod_listen_pad) g_cod_listen_pad = SDL_OpenGamepad(device);
	SDL_Gamepad *pad = g_cod_listen_pad;
	if (!pad) return;
	cod_start_capture(CodCaptureDevice::controller, action);
	g_cod_capture.pad = pad;
	for (const auto &entry : pb_inputs)
		if (entry.id < SDL_GAMEPAD_BUTTON_COUNT) g_cod_capture.pad_down[entry.id] = SDL_GetGamepadButton(pad, (SDL_GamepadButton)entry.id);
	g_cod_capture.left_trigger_down = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 8192;
	g_cod_capture.right_trigger_down = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 8192;
}

static void cod_poll_pad_capture() {
	SDL_Gamepad *pad = g_cod_capture.pad;
	if (!pad || g_cod_capture.input != -2 || g_cod_capture.cancel) return;
	if (!SDL_GamepadConnected(pad)) { g_cod_capture.cancel = true; return; }
	for (const auto &entry : pb_inputs) {
		if (entry.id >= SDL_GAMEPAD_BUTTON_COUNT) continue;
		const bool down = SDL_GetGamepadButton(pad, (SDL_GamepadButton)entry.id);
		if (down && !g_cod_capture.pad_down[entry.id]) { g_cod_capture.input = entry.id; return; }
		g_cod_capture.pad_down[entry.id] = down;
	}
	const bool left = cod_trigger_down(SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER), g_cod_capture.left_trigger_down);
	const bool right = cod_trigger_down(SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER), g_cod_capture.right_trigger_down);
	if (left && !g_cod_capture.left_trigger_down) g_cod_capture.input = PBI_LTRIG;
	else if (right && !g_cod_capture.right_trigger_down) g_cod_capture.input = PBI_RTRIG;
	g_cod_capture.left_trigger_down = left;
	g_cod_capture.right_trigger_down = right;
}

static SDL_JoystickID cod_controller_device;

static void cod_controller_source(bool show_picker) {
	SDL_JoystickID &device = cod_controller_device;
	int count = 0;
	SDL_JoystickID *pads = SDL_GetGamepads(&count);
	if (!pads) count = 0;
	if (count > 0 && std::find(pads, pads + count, device) == pads + count) device = pads[0];
	if (count == 0) device = 0;
	const char *name = device ? SDL_GetGamepadNameForID(device) : nullptr;
	if (show_picker && device && ImGui::BeginCombo("Controller", name ? name : "Controller")) {
		for (int i = 0; i < count; ++i) {
			ImGui::PushID(i);
			const char *candidate = SDL_GetGamepadNameForID(pads[i]);
			if (ImGui::Selectable(candidate ? candidate : "Controller", pads[i] == device)) device = pads[i];
			ImGui::PopID();
		}
		ImGui::EndCombo();
	}
	SDL_free(pads);
}

static SDL_GamepadType cod_controller_type() {
	return cod_controller_device ? SDL_GetGamepadTypeForID(cod_controller_device) : SDL_GAMEPAD_TYPE_PS5;
}

static CodControlRequest cod_controller_editor(const SetTarget &t) {
	const SDL_GamepadType type = cod_controller_type();
	const PadBinds binds = cod_pad_binds(t);
	VitaPart clicked = VitaPart::none;
	static VitaPart hovered = VitaPart::none;
	int requested = -1;
	const VitaPart selected = g_cod_capture.device == CodCaptureDevice::controller ?
	                         cod_pad_parts[g_cod_capture.action] : hovered;
	hovered = VitaPart::none;
	const auto row = [&](int action, float field = 0) {
		ImGui::PushID(action);
		if (cod_binding_row(cod_controller_actions[action], cod_pad_label(binds.in[action], type), field))
			requested = action;
		if (ImGui::IsItemHovered() || ImGui::IsItemFocused()) hovered = cod_pad_parts[action];
		ImGui::PopID();
	};
	cod_binding_layout([&] {
		cod_binding_cross("D-pad", {PBA_UP, PBA_LEFT, PBA_RIGHT, PBA_DOWN}, row);
		cod_binding_group("Left stick", {PBA_L3}, row);
	}, [&](bool stacked) {
		cod_binding_strip({PBA_L, PBA_SELECT, PBA_START, PBA_R}, row);
		clicked = cod_vita_pair(stacked, selected, binds, false);
	}, [&] {
		cod_binding_cross("Face buttons", {PBA_TRIANGLE, PBA_SQUARE, PBA_CIRCLE, PBA_CROSS}, row);
		cod_binding_group("Right stick", {PBA_R3}, row);
		if (ImGui::Button("Configure analog sticks", {-FLT_MIN, 0})) clicked = VitaPart::right_stick;
		if (ImGui::Button("Restore controller defaults")) {
			keep_cod_bindings(t);
			for (int a = 0; a < PBA_N; ++a) { char key[24]; target_write(t, pb_key(a, key, sizeof key), ""); }
		}
	});
	if (clicked == VitaPart::left_stick || clicked == VitaPart::right_stick) return {-1, true, false};
	if (clicked != VitaPart::none) {
		const auto mapped = std::find(std::begin(cod_pad_parts), std::end(cod_pad_parts), clicked);
		if (mapped != std::end(cod_pad_parts)) requested = int(mapped - cod_pad_parts);
	}
	return {requested};
}

static void cod_controller_assignment(const SetTarget &t, int requested) {
	const SDL_GamepadType type = cod_controller_type();
	const PadBinds binds = cod_pad_binds(t);
	static int selected_action;
	if (requested >= 0) {
		selected_action = requested;
		ImGui::OpenPopup("Controller assignment");
	}
	if (ImGui::BeginPopupModal("Controller assignment", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
		ImGui::TextUnformatted(cod_controller_actions[selected_action]);
		if (selected_action == PBA_L2 || selected_action == PBA_R2) {
			ImGui::TextDisabled("Mouse: %s click or drag.", selected_action == PBA_L2 ? "left" : "right");
			ImGui::TextDisabled("Hold Alt while mouse look is active.");
		}
		ImGui::SetNextItemWidth(19 * ImGui::GetFontSize());
		if (ImGui::BeginCombo("##input", cod_pad_label(binds.in[selected_action], type))) {
			const auto option = [&](int input) {
				const bool current = input == binds.in[selected_action];
				ImGui::PushID(input);
				if (ImGui::Selectable(cod_pad_label(input, type), current) && !current) {
					cod_start_capture(CodCaptureDevice::controller, selected_action);
					g_cod_capture.input = input;
				}
				if (current) ImGui::SetItemDefaultFocus();
				ImGui::PopID();
			};
			option(PBI_NONE);
			for (const auto &entry : pb_inputs) option(entry.id);
			ImGui::EndCombo();
		}
		ImGui::BeginDisabled(!cod_controller_device);
		if (ImGui::Button("Listen")) cod_start_pad_capture(selected_action, cod_controller_device);
		ImGui::EndDisabled();
		if (!cod_controller_device && ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
			ImGui::SetTooltip("Connect a controller to listen for input.");
		ImGui::SameLine();
		ImGui::BeginDisabled(binds.in[selected_action] == PBI_NONE);
		if (ImGui::Button("Clear binding")) {
			cod_start_capture(CodCaptureDevice::controller, selected_action);
			g_cod_capture.input = PBI_NONE;
		}
		ImGui::EndDisabled();
		ImGui::SameLine();
		if (ImGui::Button("Cancel") || ImGui::IsKeyPressed(ImGuiKey_Escape) ||
		    g_cod_capture.device == CodCaptureDevice::controller)
			ImGui::CloseCurrentPopup();
		ImGui::EndPopup();
	}
	if (g_cod_capture.device != CodCaptureDevice::controller) return;
	if (!ImGui::IsPopupOpen("Change controller button")) ImGui::OpenPopup("Change controller button");
	if (ImGui::BeginPopupModal("Change controller button", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
		cod_poll_pad_capture();
		const int action = g_cod_capture.action, input = g_cod_capture.input;
		const Uint64 now = SDL_GetTicks();
		bool close = g_cod_capture.cancel || (input == -2 && now >= g_cod_capture.deadline);
		if (!close && input != -2) {
			const int other = pb_find(&binds, input);
			const CodConflict choice = other < 0 || other == action ? CodConflict::swap :
				cod_binding_conflict(cod_pad_label(input, type), cod_controller_actions[other]);
			if (choice != CodConflict::pending) {
				if (input != binds.in[action]) {
					keep_cod_bindings(t);
					char key[24];
					if (other >= 0) target_write(t, pb_key(other, key, sizeof key), pb_input_name(choice == CodConflict::swap ? binds.in[action] : PBI_NONE));
					target_write(t, pb_key(action, key, sizeof key), pb_input_name(input));
				}
				close = true;
			}
		} else if (!close) ImGui::Text("Press a button for %s (%llu s).", cod_controller_actions[action],
		                            static_cast<unsigned long long>((g_cod_capture.deadline - now + 999) / 1000));
		if (ImGui::Button("Cancel") || close) cod_close_capture();
		ImGui::EndPopup();
	}
}

static int cod_touch_editor(const SetTarget &t) {
	const PadBinds binds = cod_pad_binds(t);
	const SDL_GamepadType type = cod_controller_type();
	int requested = -1;
	const auto surface = [&](bool rear) {
		ImGui::PushID(rear ? "rear panel" : "front panel");
		ImGui::SeparatorText(rear ? "Rear touch pad" : "Front touchscreen");
		ui::muted_wrapped(rear ? "Right click or drag. Hold Alt first while mouse look is active."
		                       : "Left click or drag. Hold Alt first while mouse look is active.");
		ImGui::Spacing();
		const int action = rear ? PBA_R2 : PBA_L2;
		if (cod_binding_row(rear ? "R2 / Rear cursor" : "L2 / Front cursor", cod_pad_label(binds.in[action], type)))
			requested = action;
		ImGui::PopID();
	};
	if (ImGui::GetContentRegionAvail().x >= 38 * ImGui::GetFontSize() &&
	    ImGui::BeginTable("touch surfaces", 2, ImGuiTableFlags_SizingStretchSame)) {
		ImGui::TableNextColumn(); surface(false);
		ImGui::TableNextColumn(); surface(true);
		ImGui::EndTable();
	} else {
		surface(false);
		surface(true);
	}
	ui::muted_wrapped("Hold a modifier and move a stick. Press Cross, L or R to touch.");
	ui::muted_wrapped("A controller touchpad sends front touches. Hold R2 before touching to use the rear pad. In PS TV mode L2 and R2 act as virtual buttons.");
	return requested;
}

static constexpr struct { int id; const char *value, *label; } cod_mouse_buttons[] = {
	{SDL_BUTTON_LEFT, "left", "Left button"}, {SDL_BUTTON_MIDDLE, "middle", "Middle button"},
	{SDL_BUTTON_RIGHT, "right", "Right button"}, {SDL_BUTTON_X1, "x1", "Mouse button 4"},
	{SDL_BUTTON_X2, "x2", "Mouse button 5"}, {0, "none", "Unbound"},
};

static const char *cod_mouse_value(int id, bool label = false) {
	for (const auto &button : cod_mouse_buttons) if (button.id == id) return label ? button.label : button.value;
	return label ? "Unbound" : "none";
}

static int cod_mouse_button(const std::string &value, int fallback) {
	for (const auto &button : cod_mouse_buttons) if (value == button.value) return button.id;
	return fallback;
}

static void cod_mouse_editor(const SetTarget &t) {
	static constexpr const char *keys[] = {"codbod_mouse_aim_button", "codbod_mouse_fire_button"};
	static constexpr const char *actions[] = {"Aim", "Fire"};
	const int selected[] = {cod_mouse_button(tget(t, keys[0], "right"), SDL_BUTTON_RIGHT),
	                        cod_mouse_button(tget(t, keys[1], "left"), SDL_BUTTON_LEFT)};
	ImGui::TextDisabled("Gameplay buttons. Selecting an occupied button swaps the two actions.");
	for (int i = 0; i < 2; ++i) {
		ImGui::PushID(keys[i]);
		if (ImGui::BeginCombo(actions[i], cod_mouse_value(selected[i], true))) {
			for (const auto &button : cod_mouse_buttons) {
				if (!ImGui::Selectable(button.label, selected[i] == button.id) || selected[i] == button.id) continue;
				if (button.id && selected[1 - i] == button.id) target_write(t, keys[1 - i], cod_mouse_value(selected[i]));
				target_write(t, keys[i], button.value);
			}
			ImGui::EndCombo();
		}
		ImGui::PopID();
	}
	if (ImGui::Button("Restore mouse defaults")) {
		target_write(t, keys[0], "right");
		target_write(t, keys[1], "left");
	}
}

#endif
