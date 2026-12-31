#ifndef RECLASSIFIED_HOME_H
#define RECLASSIFIED_HOME_H

namespace reclassified {

inline constexpr char title[] = "Reclassified";
inline constexpr char version[] = "0.10";
inline constexpr char cover_file[] = "reclassified-cover.png";
inline ImFont *emphasis = nullptr;

enum class Action { None, Play, Settings, Information, Close, Profile };

inline float shell_unit(float width, float em) {
    return std::clamp(width * .0012f, .85f, em / 15.f);
}

inline float ease(float x) {
    x = std::clamp(x, 0.f, 1.f);
    return x * x * (3.f - 2.f * x);
}

inline float bezier(float x,float x1,float y1,float x2,float y2) {
    if (x<=0 || x>=1) return std::clamp(x,0.f,1.f);
    const auto at = [](float t,float a,float b) {
        const float u = 1.f-t;
        return t*(3.f*u*(u*a+t*b)+t*t);
    };
    float lo = 0, hi = 1;
    for (int i=0;i<13;++i) {
        const float t = (lo+hi)*.5f;
        if (at(t,x1,x2)<x) lo=t;
        else hi=t;
    }
    return at((lo+hi)*.5f,y1,y2);
}

inline float arrive(float t) { return bezier(t,.2f,.8f,.24f,1.f); }
inline float unfold(float t) { return bezier(t,.35f,0.f,.65f,1.f); }
inline float soften(float t) { return bezier(t,.25f,.1f,.25f,1.f); }

inline float animated(ImGuiID id, bool target, bool motion, float duration = .16f,
                      float (*curve)(float) = ease) {
    auto *state = ImGui::GetStateStorage();
    const ImGuiID start_id = id ^ 0x632ea5fu;
    const ImGuiID time_id = id ^ 0x335da59u;
    const float now = float(ImGui::GetTime());
    const bool previous = state->GetBool(id);
    float start = state->GetFloat(start_id);
    float since = state->GetFloat(time_id);
    const auto sample = [now,motion,duration,curve](float from,bool to,float at) {
        return motion && from!=float(to) ? from+(float(to)-from)*curve((now-at)/duration) : float(to);
    };
    if (previous != target) {
        start = sample(start, previous, since);
        since = now;
        state->SetBool(id, target);
        state->SetFloat(start_id, start);
        state->SetFloat(time_id, since);
    }
    return sample(start, target, since);
}

inline ImVec4 blend(ImVec4 a, ImVec4 b, float t) {
    return ImVec4(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t,
                  a.w + (b.w - a.w) * t);
}

inline const ImVec4 ink(.945f,.94f,.937f,1), amber(1,.459f,.102f,1), amber_hint(1,.545f,.271f,1);

struct Cover {
    Tex main, blurred;
    ImVec2 origin, extent;

    ImVec2 uv(ImVec2 point) const {
        const float u = std::min(1.f,extent.x*main.h/(extent.y*main.w));
        const float v = std::min(1.f,extent.y*main.w/(extent.x*main.h));
        return ImVec2((1.f-u)*.65f+u*(point.x-origin.x)/extent.x,
                      (1.f-v)*.49f+v*(point.y-origin.y)/extent.y);
    }
};

inline void glass(ImDrawList &draw,const Cover &cover,ImVec2 a,ImVec2 b,float radius,float opacity,
                  ImVec4 tint) {
    draw.PushClipRect(cover.origin,ImVec2(cover.origin.x+cover.extent.x,cover.origin.y+cover.extent.y),false);
    for (int margin : {14,10,7,4}) {
        const auto shade = IM_COL32(0,0,0,int(opacity*10));
        draw.AddRectFilled(ImVec2(a.x-margin,a.y-margin*.3f),ImVec2(b.x+margin,b.y+margin),shade,radius+margin);
    }
    if (cover.main.t && cover.blurred.t)
        draw.AddImageRounded(tex_ref(cover.blurred),a,b,cover.uv(a),cover.uv(b),
                             IM_COL32(145,145,151,int(opacity*255)),radius);
    tint.w *= opacity;
    draw.AddRectFilled(a,b,ImGui::ColorConvertFloat4ToU32(tint),radius);
    draw.AddRect(a,b,IM_COL32(255,255,255,int(opacity*39)),radius);
    draw.PopClipRect();
}

inline bool toggle(const char *id, bool on, bool motion, bool russian = false) {
    const float em = ImGui::GetFontSize();
    const float h = em * 1.43f, w = em * 2.5f, r = h * .5f;
    ImGui::PushID(id);
    const bool pressed = ImGui::InvisibleButton("##switch", ImVec2(w, h), ImGuiButtonFlags_EnableNav);
    if (pressed) on = !on;
    const float amount = animated(ImGui::GetID("switch transition"), on, motion);
    const ImVec2 a = ImGui::GetItemRectMin();
    auto *draw = ImGui::GetWindowDrawList();
    const ImVec4 off(.376f, .38f, .39f, 1);
    const ImU32 track = ImGui::GetColorU32(blend(off, ui::accent, amount));
    draw->AddRectFilled(a, ImGui::GetItemRectMax(), track, r);
    draw->AddCircleFilled(ImVec2(a.x + r + (w - h) * amount, a.y + r), r - em * .18f,
                          ImGui::GetColorU32(ImVec4(.952f, .952f, .956f, 1)));
    if (ImGui::IsItemFocused() && ImGui::GetIO().NavVisible)
        draw->AddRect(a, ImGui::GetItemRectMax(), ui::u32(ui::accent_hi), r);
    ImGui::SetItemTooltip("%s", on ? (russian ? "Включено" : "On") : (russian ? "Выключено" : "Off"));
    ImGui::PopID();
    return pressed;
}

inline ImVec2 wordmark_size(Tex mark, float width) {
    return ImVec2(width, width * mark.h / mark.w);
}

inline void heading(Tex mark) {
    if (!mark.t) {
        ui::heading(title, ImGui::GetFontSize() * 1.3f);
        return;
    }
    const float width = std::clamp(ImGui::GetContentRegionAvail().x, 1.f, ImGui::GetFontSize() * 17);
    ImGui::Image(tex_ref(mark), wordmark_size(mark, width));
}

inline ImU32 avatar_fill(int tone) {
    constexpr ImU32 fills[] = {IM_COL32(53,54,60,255), IM_COL32(66,77,59,255),
                                IM_COL32(61,74,87,255), IM_COL32(87,66,54,255)};
    return ImGui::GetColorU32(fills[std::clamp(tone,0,3)]);
}

inline void profile_avatar(ImDrawList &draw, ImVec2 p, float radius, int mode, int tone, const std::string &name,
                           bool highlighted = false) {
    const ImU32 ink = ImGui::GetColorU32(IM_COL32(246,245,242,255));
    draw.AddCircleFilled(p,radius,avatar_fill(tone));
    draw.AddCircle(p,radius,ImGui::GetColorU32(highlighted ? IM_COL32(224,220,217,255) : IM_COL32(108,109,115,255)));
    if (mode == 1) {
        draw.AddCircle(p,radius*.42f,ink);
    } else if (mode == 2) {
        const float h = radius*.48f;
        const ImVec2 points[] = {{p.x,p.y-h},{p.x+h,p.y},{p.x,p.y+h},{p.x-h,p.y}};
        draw.AddPolyline(points,4,ink,1.3f,ImDrawFlags_Closed);
    } else if (mode == 3) {
        for (int offset : {-1,0,1})
            draw.AddLine(ImVec2(p.x-radius*.34f,p.y+offset*radius*.24f),
                         ImVec2(p.x+radius*.34f,p.y+offset*radius*.24f),ink,1.4f);
    } else {
        const char *after = name.c_str();
        SDL_StepUTF8(&after,nullptr);
        const float font_size = radius*.91f;
        const auto size = ImGui::GetFont()->CalcTextSizeA(font_size,FLT_MAX,0,name.c_str(),after);
        draw.AddText(ImGui::GetFont(),font_size,ImVec2(p.x-size.x*.5f,p.y-size.y*.5f),ink,name.c_str(),after);
    }
}

inline void draw_icon(ImDrawList &draw, Action action, ImVec2 p, float s, ImU32 color) {
    const auto at = [p, s](float x, float y) { return ImVec2(p.x + x * s, p.y + y * s); };
    const float stroke = std::max(1.0f, s * .13f);
    switch (action) {
    case Action::Play:
        draw.AddTriangleFilled(at(-.34f, -.47f), at(.46f, 0), at(-.34f, .47f), color);
        break;
    case Action::Settings:
        draw.AddLine(at(-.49f, -.25f), at(.49f, -.25f), color, stroke);
        draw.AddLine(at(-.49f, .25f), at(.49f, .25f), color, stroke);
        draw.AddCircleFilled(at(-.20f, -.25f), s * .15f, color);
        draw.AddCircleFilled(at(.20f, .25f), s * .15f, color);
        break;
    case Action::Information:
        draw.AddCircle(p, s * .49f, color, 0, stroke);
        draw.AddCircleFilled(at(0, -.19f), stroke * .57f, color);
        draw.AddLine(at(0, 0), at(0, .23f), color, stroke);
        break;
    case Action::Close: {
        const ImVec2 door[] = {at(.06f, -.43f), at(-.44f, -.43f), at(-.44f, .43f), at(.06f, .43f)};
        draw.AddPolyline(door, 4, color, stroke);
        draw.AddLine(at(-.20f, 0), at(.48f, 0), color, stroke);
        draw.AddLine(at(.23f, -.22f), at(.48f, 0), color, stroke);
        draw.AddLine(at(.48f, 0), at(.23f, .22f), color, stroke);
        break;
    }
    default:
        break;
    }
}

inline bool account_row(const char *id,const char *label,int glyph,int tone,bool active,bool motion) {
    const float em = ImGui::GetFontSize();
    const bool clicked = ImGui::InvisibleButton(id,ImVec2(std::max(1.f,ImGui::GetContentRegionAvail().x),em*2.08f),ImGuiButtonFlags_EnableNav);
    const bool focus = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
    const float hover = animated(ImGui::GetID(id)^0x62a5121u,ImGui::IsItemHovered() || focus,motion,.15f,soften);
    const float down = animated(ImGui::GetID(id)^0xc521678u,ImGui::IsItemActive(),motion,.16f,arrive);
    auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
    const float dx = (b.x-a.x)*down*.0115f, dy = (b.y-a.y)*down*.0115f;
    a.x+=dx; a.y+=dy; b.x-=dx; b.y-=dy;
    auto &draw = *ImGui::GetWindowDrawList();
    draw.AddRectFilled(a,b,ui::u32(ImVec4(1,1,1,(active ? .065f : 0.f)+.08f*hover)),em*.43f);
    draw.AddRect(a,b,ui::u32(focus ? amber_hint : ImVec4(1,1,1,.28f*hover)),em*.43f);
    const ImVec2 center(a.x+em*1.16f,(a.y+b.y)*.5f);
    if (glyph>=0) profile_avatar(draw,center,em*.73f,glyph,tone,label);
    else if (glyph==-1) {
        draw.AddLine(ImVec2(center.x-em*.26f,center.y),ImVec2(center.x+em*.26f,center.y),ui::u32(amber_hint));
        draw.AddLine(ImVec2(center.x,center.y-em*.26f),ImVec2(center.x,center.y+em*.26f),ui::u32(amber_hint));
    } else draw_icon(draw,Action::Settings,center,em*.82f,ui::u32(ink));
    const float font_size = em*.83f;
    draw.PushClipRect(a,ImVec2(b.x-(active ? em*1.26f : em*.35f),b.y),true);
    draw.AddText(ImGui::GetFont(),font_size,ImVec2(a.x+em*2.22f,center.y-font_size*.5f),ui::u32(ink),label);
    draw.PopClipRect();
    if (active) {
        const ImVec2 check[] = {{b.x-em*1.05f,center.y},{b.x-em*.89f,center.y+em*.16f},{b.x-em*.53f,center.y-em*.21f}};
        draw.AddPolyline(check,3,ui::u32(amber_hint),1.1f,ImDrawFlags_None);
    }
    return clicked;
}

inline Action shell(const Cover &art, Tex wordmark, const std::string &name, int avatar_mode,
                    int avatar_tone, bool account_open, bool russian, bool can_play, bool motion, bool home,
                    Action active, float rail, bool &profile_hovered) {
    auto &draw = *ImGui::GetWindowDrawList();
    ImFont *font = ImGui::GetFont();
    const float em = ImGui::GetFontSize();
    const ImVec2 origin = art.origin, size = art.extent;
    const float unit = shell_unit(size.x, em);
    const ImVec2 end(origin.x + size.x, origin.y + size.y);
    const float radius = 16 * unit;
    draw.AddRectFilled(origin,end,IM_COL32(26,27,29,255),radius);
    const float cover_alpha = animated(ImGui::GetID("cover fade"),home,motion,.18f,soften);
    if (art.main.t && cover_alpha>0) {
        draw.AddImageRounded(tex_ref(art.main),origin,end,art.uv(origin),art.uv(end),
                             IM_COL32(255, 255, 255, int(255 * cover_alpha)), radius);
        draw.AddRectFilled(origin,ImVec2(origin.x+radius+1,end.y),IM_COL32(21,22,24,255),
                           radius, ImDrawFlags_RoundCornersLeft);
        const float stop[] = {0, .16f, .39f, .68f};
        const int alpha[] = {255, 229, 96, 0};
        for (int i = 0; i < 3; ++i) {
            const ImU32 left = IM_COL32(21,22,24,int(alpha[i]*cover_alpha));
            const ImU32 right = IM_COL32(21,22,24,int(alpha[i+1]*cover_alpha));
            draw.AddRectFilledMultiColor(ImVec2(std::max(origin.x+radius,origin.x+size.x*stop[i]),origin.y+1),
                ImVec2(origin.x+size.x*stop[i+1],end.y-1),left,right,right,left);
        }
        const float fade_top = end.y-size.y*.49f;
        const int first = draw.VtxBuffer.Size;
        draw.AddRectFilled(ImVec2(origin.x,fade_top),end,IM_COL32(17,18,20,int(120*cover_alpha)),radius,ImDrawFlags_RoundCornersBottom);
        for (int i=first;i<draw.VtxBuffer.Size;++i) {
            auto &vertex = draw.VtxBuffer[i];
            const float amount = std::clamp((vertex.pos.y-fade_top)/(end.y-fade_top),0.f,1.f);
            const auto alpha = static_cast<ImU32>((vertex.col>>IM_COL32_A_SHIFT)*amount);
            vertex.col = (vertex.col & ~IM_COL32_A_MASK) | (alpha<<IM_COL32_A_SHIFT);
        }
    }
    draw.AddRect(origin, end, IM_COL32(61, 62, 65, 255), radius);

    Action selected = Action::None;
    if (rail > 0) {
    const float x = origin.x + std::clamp(size.x * .045f, 18 * unit, 55 * unit);
    const float button_w = std::min(rail - (x - origin.x) - 12 * unit,
                                    std::clamp(size.x * .224f, 169 * unit, 225 * unit));
    const float menu_scale = em/16.f;
    const float button_h = 44*menu_scale, gap = 7*menu_scale;
    const float menu_h = button_h*4+gap*3;
    const float first_y = origin.y+(size.y-menu_h)*.5f+em*.88f;
    if (wordmark.t) {
        const auto mark = wordmark_size(wordmark,std::max(1.f,button_w));
        const float mark_bottom = first_y-em*1.94f;
        draw.AddImage(tex_ref(wordmark),ImVec2(x,mark_bottom-mark.y),ImVec2(x+mark.x,mark_bottom));
    }
    float y = first_y;
    struct Row { Action action; const char *en; const char *ru; };
    constexpr Row rows[] = {
        {Action::Play, "Play", "Играть"},
        {Action::Settings, "Settings", "Настройки"},
        {Action::Information, "Information", "Информация"},
        {Action::Close, "Close", "Закрыть"},
    };
    for (const Row &row : rows) {
        ImGui::SetCursorScreenPos(ImVec2(x, y));
        ImGui::PushID(static_cast<int>(row.action));
        const bool primary = row.action == Action::Play;
        const bool quiet = row.action == Action::Close;
        ImGui::BeginDisabled(primary && !can_play);
        const char *label = russian ? row.ru : row.en;
        if (ImGui::InvisibleButton(label, ImVec2(button_w, button_h), ImGuiButtonFlags_EnableNav))
            selected = row.action;
        const bool focused = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
        const float amount = animated(ImGui::GetID("hover"),active==row.action || ImGui::IsItemHovered() || focused,motion,.16f,soften);
        const float press = animated(ImGui::GetID("press"),ImGui::IsItemActive(),motion,.16f,arrive);
        const ImVec4 base = primary ? amber : ImVec4(.137f,.141f,.149f,quiet ? 0.f : .68f);
        const ImVec4 over = primary ? ImVec4(1, .56f, .24f, 1) : ImVec4(.22f, .224f, .235f, 1);
        const ImVec4 ink = primary ? ui::accent_ink :
            blend(quiet ? ImVec4(.706f, .71f, .722f, 1) : ImVec4(.925f, .925f, .933f, 1),
                  ImVec4(1, 1, 1, 1), amount);
        ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
        const float dx = (b.x-a.x)*press*.0115f, dy = (b.y-a.y)*press*.0115f;
        a.x+=dx; a.y+=dy; b.x-=dx; b.y-=dy;
        draw.AddRectFilled(a, b, ImGui::GetColorU32(blend(base, over, amount)), 7 * unit);
        if (amount > 0 && !primary)
            draw.AddRect(a, b, ImGui::GetColorU32(ImVec4(.294f, .298f, .306f, amount)), 7 * unit);
        if (focused) draw.AddRect(a, b, ui::u32(ui::accent_hi), 7 * unit);
        const float label_size = std::clamp(size.x*.0188f,14*menu_scale,21*menu_scale);
        const ImU32 text = ImGui::GetColorU32(ink);
        draw_icon(draw,row.action,ImVec2(a.x+23*unit,y+button_h*.5f),17*unit,text);
        draw.AddText(emphasis ? emphasis : font,label_size,ImVec2(a.x+44*unit,y+(button_h-label_size)*.5f),text,label);
        ImGui::EndDisabled();
        ImGui::PopID();
        y += button_h+gap;
    }
    }

    const float badge_h = 40*em/16.f, small = 14*em/16.f;
    const float right = end.x-23*em/16.f, top = origin.y+25*em/16.f;
    const float name_w = std::min(font->CalcTextSizeA(small, FLT_MAX, 0, name.c_str()).x, size.x * .36f);
    const float left = right-name_w-79*em/16.f;
    const float name_x = left+45*em/16.f;
    ImGui::SetCursorScreenPos(ImVec2(left, top));
    if (ImGui::InvisibleButton("##active-profile", ImVec2(right - left, badge_h), ImGuiButtonFlags_EnableNav))
        selected = Action::Profile;
    const bool focused = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
    profile_hovered = ImGui::IsItemHovered();
    const bool highlight = profile_hovered || focused || account_open;
    const float hover = animated(ImGui::GetID("profile hover"),highlight,motion,.16f,soften);
    const float mid = top + badge_h*.5f;
    const ImVec2 a(left,top), b(right,top+badge_h);
    draw.AddRectFilled(a,b,ui::u32(blend(ImVec4(.14f,.14f,.15f,.89f),ImVec4(.205f,.2f,.21f,1),hover)),12*unit);
    draw.AddRect(a,b,focused ? ui::u32(ui::accent_hi) : ui::u32(ImVec4(.9f,.89f,.88f,.21f+.26f*hover)),12*unit);
    profile_avatar(draw,ImVec2(left+21*unit,mid),14.5f*unit,avatar_mode,avatar_tone,name);
    draw.PushClipRect(ImVec2(name_x, top), ImVec2(name_x + name_w, top + badge_h), true);
    draw.AddText(emphasis ? emphasis : font,small,ImVec2(name_x,mid-small*.5f),ui::u32(ink),name.c_str());
    draw.PopClipRect();
    const float turn = animated(ImGui::GetID("profile chevron"),account_open,motion);
    const float tip = 1.65f*unit*(1.f-turn*2.f);
    const ImVec2 chevron[] = {{right-15*unit,mid-tip},{right-12*unit,mid+tip},{right-9*unit,mid-tip}};
    draw.AddPolyline(chevron,3,ui::u32(ui::text),1.1f,ImDrawFlags_None);

    if (home && active==Action::Profile) return selected;
    const std::string build = std::string(russian ? "Версия " : "Version ") + version;
    const float build_w = font->CalcTextSizeA(small, FLT_MAX, 0, build.c_str()).x;
    const ImVec2 badge(right - build_w - 25 * unit, end.y - 40 * unit);
    draw.AddRectFilled(badge, ImVec2(right, badge.y + 23 * unit), IM_COL32(23, 24, 26, 190), 5 * unit);
    draw.AddText(font, small, ImVec2(badge.x + 5 * unit, badge.y + 4 * unit),
                 IM_COL32(214, 215, 217, 255), build.c_str());
    draw.AddCircle(ImVec2(right - 10 * unit, badge.y + 11 * unit), 4 * unit, IM_COL32(174, 176, 178, 255));
    return selected;
}

} // namespace reclassified
#endif
