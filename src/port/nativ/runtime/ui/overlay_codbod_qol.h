/* The window supplies the exact source crop used by the game image. */

static OverlayQolView g_qol_frame;

struct CodBodQolPaint {
	float x, y, scale;
	bool visible;
};

static CodBodQolPaint codbod_qol_geometry(int element) {
	const CodBodHudWidget &widget = codbod_hud_widgets[element];
	char key[32];
	snprintf(key, sizeof key, "codbod_hud_%s", widget.id);
	const bool visible = settings_int(key, 1) != 0;
	snprintf(key, sizeof key, "codbod_hud_%s_scale", widget.id);
	const float scale = codbod_hud_scale_factor((float)settings_float(key, 100));
	snprintf(key, sizeof key, "codbod_hud_%s_x", widget.id);
	const float dx = codbod_hud_offset((float)settings_float(key, 0), widget.left, widget.right, 960, scale);
	snprintf(key, sizeof key, "codbod_hud_%s_y", widget.id);
	const float dy = codbod_hud_offset((float)settings_float(key, 0), widget.top, widget.bottom, 544, scale);
	return {0.5f * (widget.left + widget.right) + dx, 0.5f * (widget.top + widget.bottom) + dy, scale, visible};
}

static int codbod_qol_key_width(PromptIcon icon) {
	return (icon.style == PROMPT_KEY || icon.style == PROMPT_SHOULDER) && strlen(icon.label) >= 5 ? 42 : 32;
}

static ImFontAtlasRectId codbod_qol_glyph(PromptIcon icon) {
	struct Glyph { PromptIcon icon; ImFontAtlasRectId rect; };
	static Glyph glyphs[128];
	static unsigned count;
	for (unsigned i=0;i<count;++i)
		if (glyphs[i].icon.style==icon.style && !strcmp(glyphs[i].icon.label,icon.label)) return glyphs[i].rect;
	if (count==IM_ARRAYSIZE(glyphs)) return ImFontAtlasRectId_Invalid;
	const int width = 2 * codbod_qol_key_width(icon);
	constexpr int height = 40;
	uint8_t rgba[84 * height * 4] = {};
	ImFontAtlas *atlas=ImGui::GetIO().Fonts;
	ImFontAtlasRect area;
	const auto id=atlas->AddCustomRect(width,height,&area);
	if (id==ImFontAtlasRectId_Invalid) return id;
	ImTextureData *texture=atlas->TexData;
	if (texture->Format == ImTextureFormat_RGBA32) prompt_icon_draw_hud(icon,rgba,width,height);
	else prompt_icon_draw(icon,rgba,width,height);
	ImFontAtlasTextureBlockConvert(rgba,ImTextureFormat_RGBA32,width*4,
		(unsigned char *)texture->GetPixelsAt(area.x,area.y),texture->Format,texture->GetPitch(),width,height);
	glyphs[count++]={icon,id};
	return id;
}

struct CodBodQolKeys { PromptIcon first, second; };

static CodBodQolKeys codbod_qol_keys(int action,int touch) {
	PromptIcon direct=window_codbod_bound_icon(action);
	if (direct.style) return {direct,{}};
	if (action==CAS_THROWBACK || action==CAS_STREAK) {
		direct=window_codbod_bound_icon(action==CAS_THROWBACK?CAS_LETHAL:PBA_RIGHT);
		if (direct.style) return {direct,{}};
	}
	if (!touch) return {};
	if (window_kbm_active()) {
		if (touch==PBA_R2) return {};
		const PromptIcon mouse={PROMPT_MOUSE_LEFT,{}};
		return settings_int("mouse_look",1)?CodBodQolKeys{{PROMPT_KEY,"ALT"},mouse}:CodBodQolKeys{mouse,{}};
	}
	return {window_codbod_bound_icon(touch),window_codbod_bound_icon(PBA_CROSS)};
}

static void codbod_qol_draw_keys(ImDrawList *draw, const OverlayQolView &view, ImVec2 middle,
                                 float scale, const CodBodQolKeys &keys, int alignment=0, float vertical_margin=10,
                                 unsigned opacity=255) {
	if (!keys.first.style) return;
	const bool duo=keys.second.style!=0;
	const float h=20*scale,w=static_cast<float>(codbod_qol_key_width(keys.first))*scale,gap=8*scale;
	const float total=duo?w+gap+codbod_qol_key_width(keys.second)*scale:w;
	middle.x-=alignment * total * .5f;
	const float edge_x=std::min(total*.5f,view.w*.5f),edge_y=std::min(vertical_margin*scale,view.h*.5f);
	middle.x=std::clamp(middle.x,view.x+edge_x,view.x+view.w-edge_x);
	middle.y=std::clamp(middle.y,view.y+edge_y,view.y+view.h-edge_y);
	const float x=middle.x-total*.5f,y=middle.y-h*.5f;
	auto glyph=[&](PromptIcon icon,float left) {
		ImFontAtlas *atlas=ImGui::GetIO().Fonts;
		ImFontAtlasRect area;
		if (!atlas->GetCustomRect(codbod_qol_glyph(icon),&area)) return;
		const float right = left + codbod_qol_key_width(icon)*scale;
		const float unit = std::min(view.w / 960, view.h / 544);
		const ImVec2 offset{unit * CODBOD_TEXT_SHADOW_X, unit * CODBOD_TEXT_SHADOW_Y};
		draw->AddImage(atlas->TexRef,{left+offset.x,y+offset.y},{right+offset.x,y+h+offset.y},area.uv0,area.uv1,
		               codbod_text_shadow_color(opacity));
		draw->AddImage(atlas->TexRef,{left,y},{right,y+h},area.uv0,area.uv1,
		               atlas->TexData->Format == ImTextureFormat_RGBA32 ? IM_COL32(255,255,255,opacity) : IM_COL32(184,205,218,opacity));
	};
	glyph(keys.first,x);
	if (duo) {
		const float plus=x+w+gap*.5f;
		const ImU32 color=IM_COL32(255,255,255,opacity);
		draw->AddLine({plus-2*scale,middle.y},{plus+2*scale,middle.y},color);
		draw->AddLine({plus,middle.y-2*scale},{plus,middle.y+2*scale},color);
		glyph(keys.second,x+w+gap);
	}
}

static void codbod_skip_prompt(const OverlayQolView &view, int progress) {
    const CodBodQolKeys key = codbod_qol_keys(PBA_CROSS, 0);
    if (progress < 0 || !key.first.style) return;
    float unit = std::min(view.w / (960 * view.uw), view.h / (544 * view.vh));
    static const int skip_size = settings_int("codbod_skip_size",85);
    unit *= std::max(60, std::min(100, skip_size)) * .01f;

	char language[16];
	const char *locale = settings_str("launcher_language", "ru", language, sizeof language);
	const char *caption = !strcmp(locale,"pl") ? "Przytrzymaj, aby pominąć" :
	    !strcmp(locale,"fr") ? "Maintenir pour passer" :
	    !strcmp(locale,"de") ? "Zum Überspringen gedrückt halten" :
	    !strcmp(locale,"es") ? "Mantén pulsado para omitir" :
	    !strcmp(locale,"it") ? "Tieni premuto per saltare" :
	    !strcmp(locale,"ja") ? "長押しでスキップ" :
	    !strcmp(locale,"en") ? "Hold to skip" : "Удерживайте, чтобы пропустить";
	ImFont *font = ImGui::GetFont();
    const float keyUnits = codbod_qol_key_width(key.first) / 15.f + .55f;
    const float widthUnits = mosaic::prompt_inset + keyUnits + 3.f;
    float e = 15.f * unit;
    const float width = font->CalcTextSizeA(e, FLT_MAX, 0, caption).x;
    e *= std::min(1.f, view.w / (width + widthUnits * e));
    const float panelWidth = font->CalcTextSizeA(e, FLT_MAX, 0, caption).x +
                             (mosaic::prompt_inset + keyUnits) * e;
    const ImVec2 p(view.x + view.w - 1.5f * e - panelWidth,
                   view.y + view.h - (1.45f + mosaic::prompt_height) * e);
    auto *draw = ImGui::GetBackgroundDrawList();
    const auto center = mosaic::prompt_panel(draw, p, caption, e, keyUnits * e,
                                              std::clamp(progress / 1000.f, 0.f, 1.f), 1.f);
    codbod_qol_draw_keys(draw, view, center, e / 15.f, key);
}

static void codbod_frontend_prompts(const OverlayQolView &view) {
	if (view.w <= 0 || view.h <= 0 || view.uw <= 0 || view.vh <= 0) return;
	const float sx = view.w / (960 * view.uw), sy = view.h / (544 * view.vh);
	float unit = std::min(sx, sy);
	ImDrawList *draw = ImGui::GetBackgroundDrawList();
	float x, y;
	if (codbod_menu_start_prompt(&x, &y)) {
		const ImVec2 center{view.x + (x - 960 * view.u) * sx, view.y + (y - 544 * view.v) * sy};
		codbod_qol_draw_keys(draw, view, center, unit * 1.48f, codbod_qol_keys(PBA_START, 0));
	}
    codbod_skip_prompt(view, window_codbod_cutscene_progress());
}

static const struct CodBodQolBadge {
	int element;
	uint32_t signal;
	int action, touch;
} codbod_qol_badges[] = {
	{CODBOD_TACTICAL_KEY, CODQ_TACTICAL, CAS_TACTICAL, PBA_L2},
	{CODBOD_LETHAL_KEY, CODQ_LETHAL, CAS_LETHAL, PBA_L2},
	{CODBOD_KNIFE_KEY, CODQ_KNIFE, CAS_KNIFE, PBA_L2},
	{CODBOD_STREAK_KEY, CODQ_STREAK, CAS_STREAK, PBA_L2},
	{CODBOD_THROWBACK_KEY, CODQ_THROWBACK, CAS_THROWBACK, PBA_L2},
	{CODBOD_NVG_KEY, CODQ_NVG, PBA_RIGHT, 0},
	{CODBOD_MODULE_KEY, CODQ_MODULE, PBA_LEFT, 0},
	{CODBOD_WEAPON_KEY, CODQ_WEAPON, PBA_TRIANGLE, 0},
	{CODBOD_STEADY_KEY, CODQ_STEADY, CAS_BREATH, PBA_R2},
};

static void codbod_qol_render(const OverlayQolView &view) {
	if (!(view.signals & CODQ_PLAYING) || view.w <= 0 || view.h <= 0 || view.uw <= 0 || view.vh <= 0) return;
	static bool loaded, equipment, weapon, posture;
	static CodBodQolPaint positions[CODBOD_HUD_COUNT];
	if (!loaded) {
		loaded = true;
		equipment = settings_int(CODBOD_QOL_EQUIP_KEY, 1) != 0;
		weapon = settings_int(CODBOD_QOL_WEAPON_KEY, 1) != 0;
		posture = settings_int(CODBOD_QOL_POSTURE_KEY, 1) != 0;
		if (posture) positions[CODBOD_POSTURE] = codbod_qol_geometry(CODBOD_POSTURE);
		positions[CODBOD_WEAPON_SLOTS] = codbod_qol_geometry(CODBOD_WEAPON_SLOTS);
		for (const CodBodQolBadge &item : codbod_qol_badges) {
			if (!(item.signal == CODQ_WEAPON ? weapon : equipment)) continue;
			const auto &anchor=codbod_hud_prompt_anchors[item.element-CODBOD_TACTICAL_KEY];
			const CodBodQolPaint owner=codbod_qol_geometry(anchor.owner);
			CodBodQolPaint pos=codbod_qol_geometry(item.element);
			const auto &base=codbod_hud_widgets[item.element];
			const auto &art=codbod_hud_widgets[anchor.owner];
			// Saved button offsets stay adjustable relative to the parent artwork.
			pos.x=owner.x+(anchor.x-.5f*(art.left+art.right))*owner.scale+
				(pos.x-.5f*(base.left+base.right));
			pos.y=owner.y+(anchor.y-.5f*(art.top+art.bottom))*owner.scale+
				(pos.y-.5f*(base.top+base.bottom));
			pos.scale*=owner.scale;
			pos.visible &= owner.visible;
			positions[item.element] = pos;
		}
	}
	const float sx = view.w / (960 * view.uw), sy = view.h / (544 * view.vh);
	const float unit = std::min(sx, sy);
	const auto location = [&](const CodBodQolPaint &pos) {
		return ImVec2(view.x + (pos.x - 960 * view.u) * sx, view.y + (pos.y - 544 * view.v) * sy);
	};
	ImDrawList *draw = ImGui::GetBackgroundDrawList();
	draw->PushClipRect({view.x, view.y}, {view.x + view.w, view.y + view.h}, true);
	const float badge = window_kbm_active() ? 1.f : 1.3f;
	const float posture_margin = badge > 1.f ? 10.f : CODBOD_POSTURE_KEY_HALF_HEIGHT;
	const unsigned pose = (view.signals >> CODQ_POSTURE_SHIFT) & 3;
	const unsigned character = (view.signals >> CODQ_STANCE_CHARACTER_SHIFT) & 3;
	const unsigned opacity = (view.signals >> CODQ_STANCE_ALPHA_SHIFT) & 255;
	if (posture && pose && opacity && positions[CODBOD_POSTURE].visible) {
		const CodBodQolPaint &pos = positions[CODBOD_POSTURE];
		ImVec2 middle = location(pos);
		const float scale = unit * pos.scale;
		const CodBodQolKeys keys = codbod_qol_keys(PBA_CIRCLE, 0);
		const float key_offset = CODBOD_POSTURE_KEY_OFFSET * scale;
		if (keys.first.style)
			middle.y = std::min(middle.y, view.y + view.h - key_offset - posture_margin * scale * badge);
		if (!codbod_draw_stance_sprite(draw, middle, scale, pose, character, opacity)) {
			const float size = 36 * scale;
			codbod_posture_art(draw, {middle.x - size * 0.5f, middle.y - size * 0.5f}, size, pose,
				IM_COL32(255, 255, 255, opacity));
		}
		middle.x += CODBOD_POSTURE_KEY_X * scale;
		middle.y += key_offset;
		codbod_qol_draw_keys(draw, view, middle, scale * badge, keys, 0, posture_margin, opacity);
	}
	const CodBodQolPaint &slots = positions[CODBOD_WEAPON_SLOTS];
	const uint32_t inventory = gfx_codbod_weapon_slots();
	const unsigned weapon_opacity = inventory >> 24;
	const bool show_slots = slots.visible && weapon_opacity && (inventory & 0xffffu) != 0xffffu;
	for (const CodBodQolBadge &item : codbod_qol_badges) {
		if (item.signal == CODQ_WEAPON && slots.visible) continue;
		CodBodQolPaint pos=positions[item.element];
		if (!(view.signals & item.signal) || !pos.visible) continue;
		if (item.action==CAS_LETHAL && (view.signals&CODQ_THROWBACK) &&
		    (!window_kbm_active() || !window_codbod_bound_icon(CAS_THROWBACK).style) &&
		    window_codbod_bound_icon(CAS_LETHAL).style) continue;
		const auto &anchor=codbod_hud_prompt_anchors[item.element-CODBOD_TACTICAL_KEY];
		if (item.action==CAS_THROWBACK) {
			// Cache screen coordinates only. The actionable touch expires independently.
			static int x,y;
			static uint64_t until;
			const uint64_t now = SDL_GetTicksNS() / 1000;
			if (gfx_codbod_throwback_touch(&x,&y)) until = now + CODBOD_HUD_GAP_US;
			else if (now >= until) continue;
			// The presented prompt can move between HUD movies. Follow its untransformed quad.
			const auto &art=codbod_hud_widgets[anchor.owner];
			const float scale=codbod_qol_geometry(anchor.owner).scale;
			pos.x+=(x*.5f-(art.left+art.right)*.5f)*scale;
			pos.y+=(y*.5f-(art.top+art.bottom)*.5f)*scale;
		}
		codbod_qol_draw_keys(draw,view,location(pos),unit*pos.scale*badge,codbod_qol_keys(item.action,item.touch),anchor.alignment);
	}
	if (show_slots) {
		const float scale = unit * slots.scale;
		const ImVec2 center = location(slots);
		codbod_qol_draw_keys(draw,view,{center.x+CODBOD_WEAPON_SLOTS_KEY_X*scale,center.y},scale*badge,
		                     codbod_qol_keys(PBA_TRIANGLE,0),0,10,weapon_opacity);
		const unsigned selected = (inventory >> 16) & 255u;
		for (unsigned slot = 0; slot < 2; ++slot) {
			const float y = center.y + (slot * 24.f - 22.f) * scale;
			codbod_draw_weapon_slot_icon(draw,{center.x-33*scale,y},scale,
			                             (inventory>>(8*slot))&255u,slot == selected ? weapon_opacity : weapon_opacity*155/255);
		}
	}
	draw->PopClipRect();
}
