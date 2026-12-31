// Reclassified overlay 04. Included only by the SDL/ImGui renderer.
#include <algorithm>
#pragma push_macro("rename")
#pragma push_macro("sync")
#undef rename
#undef sync
#include <fstream>
#include <vector>
#include <array>
#include "../../launcher/codbod_trophy_progress.h"
#pragma pop_macro("sync")
#pragma pop_macro("rename")
#include "cascade_bindings.h"
extern "C" unsigned mosaic_trophy_revision(void);
extern "C" int mosaic_trophy(int, char *, int, char *, int, int *);
extern "C" unsigned char *mosaic_icon(int, uint32_t *);
extern "C" int mosaic_practice(int);
extern "C" int window_select_audio_output(const char *);
extern "C" void window_audio_output_name(char *, int);
namespace mosaic {
#include "mosaic_guides.h"
static bool enabled() {
    static const bool active = [] {
        const char *t = getenv("RECOMP_TITLE");
        return t && (!strcmp(t, "PCSB00232") || !strcmp(t, "PCSE00097") || !strcmp(t, "PCSB00213") ||
                     !strcmp(t, "PCSG00135"));
    }();
    return active;
}
static bool base() {
    static const bool active = getenv("RECOMP_CODBOD_BASE") != nullptr;
    return active;
}
static bool ru() {
    static bool r = []() {
        char b[16];
        return !strcmp(settings_str("launcher_language", "ru", b, sizeof b), "ru");
    }();
    return r;
}
#include "mosaic_locale.h"
static const char *tr(const char *r, const char *e) { return ru() ? r : mosaic_translate(e); }
static ImVec4 orange(1, .54f, .22f, 1), red(.965f, .686f, .64f, 1), gold(1, .816f, .6f, 1),
    green(.62f, .87f, .52f, 1), white(.95f, .95f, .96f, 1);
static ImVec4 ranks[] = {
    orange, {.68f, .85f, .93f, 1}, {1, .76f, .32f, 1}, {.8f, .83f, .89f, 1}, {.98f, .65f, .45f, 1}};
static float font_size() {
    auto size = ImGui::GetIO().DisplaySize;
    return std::clamp(roundf(std::min(size.y, size.x * .625f) / 46.f),
                      std::clamp(floorf(size.x / 55.f), 15.f, 20.f), 34.f);
}
static float em() { return ImGui::GetFontSize(); }
static ImU32 color(ImVec4 c, float alpha = 1) {
    c.w *= alpha;
    return ImGui::GetColorU32(c);
}
static int page, filter, rank;
static bool dirty;
static double flush_at;
static void mark_dirty() {
    dirty = true;
    flush_at = ImGui::GetTime() + .6;
}
static void put_number(const char *key, double v, double) {
    char value[48];
    snprintf(value, sizeof value, "%g", v);
    settings_set_own(key, value);
    mark_dirty();
}
static void put_string(const char *key, const char *v, const char *) {
    settings_set_own(key, v);
    mark_dirty();
}
extern "C" void window_reload_shortcut(void);
extern "C" const char *window_overlay_key_label(void);
extern "C" int window_prompt_family(void);
static int captured_source;
// Match LauncherWeb motion.css. Solve the CSS timing curve for elapsed time.
static bool motion_enabled() {
#ifdef _WIN32
    static const bool animate = [] {
        BOOL enabled = TRUE;
        return !SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0) || enabled != FALSE;
    }();
    return animate;
#else
    return true;
#endif
}
// Launcher revealLayers: stagger only the first five visible elements.
static double layersAt = -1;
static int layerIndex;
static float ease(float t, float x1 = .25f, float y1 = .1f, float x2 = .25f, float y2 = 1) {
    if (!motion_enabled()) return t < 0 ? 0.f : 1.f;
    if (t <= 0 || t >= 1)
        return std::clamp(t, 0.f, 1.f);
    auto curve = [](float u, float a, float b) {
        float v = 1 - u;
        return 3 * v * v * u * a + 3 * v * u * u * b + u * u * u;
    };
    float low = 0, high = 1;
    for (int i = 0; i < 12; i++) {
        float mid = (low + high) * .5f;
        if (curve(mid, x1, x2) < t)
            low = mid;
        else
            high = mid;
    }
    return curve((low + high) * .5f, y1, y2);
}
static float layer_alpha(double epoch, int index) {
    if (!motion_enabled() || index >= 5) return 1;
    float t = float(ImGui::GetTime() - epoch) - .032f * index;
    return .32f + .68f * ease(t / .245f, .18f, .78f, .26f, 1);
}
struct Motion {
    bool visible = false;
    float start = 0;
    double when = -1;
    float sample(float enter, float exit, bool panel = false) const {
        float t = float(ImGui::GetTime() - when) / (visible ? enter : exit);
        float k = panel ? (visible ? ease(t, .2f, .8f, .24f, 1) : ease(t, .36f, .04f, .48f, 1)) : ease(t);
        return start + ((visible ? 1.f : 0.f) - start) * k;
    }
    void show(bool on, float enter, float exit, bool panel = false) {
        if (on == visible)
            return;
        start = sample(enter, exit, panel);
        visible = on;
        when = ImGui::GetTime();
    }
};
static Motion panelMotion, gradeMotion;
static bool gradePinned, gradeDismissed;
static double changed = -1;
static void select(int i) {
    if (page != i) {
        mosaic_commit();
        mosaic_binding = -1;
        page = i;
        gradeMotion = {};
        gradePinned = gradeDismissed = false;
        layersAt = changed = ImGui::GetTime();
        g_rebind = g_prebind = -1;
    }
}
static float transition(ImGuiID id, bool target, float duration, bool initial = false) {
    auto *state = ImGui::GetStateStorage();
    float now = float(ImGui::GetTime());
    bool old = state->GetBool(id, initial);
    float elapsed = now - state->GetFloat(id + 2, -1);
    if (elapsed >= duration && target == old) return old ? 1.f : 0.f;
    float from = state->GetFloat(id + 1, initial ? 1.f : 0.f);
    float t = ease(elapsed / duration, .2f, .8f, .25f, 1);
    float value = from + ((old ? 1.f : 0.f) - from) * t;
    if (target != old) {
        state->SetFloat(id + 1, value);
        state->SetFloat(id + 2, now);
        state->SetBool(id, target);
    }
    return value;
}
static bool picker(const char *id, ImVec2 origin) {
    if (!ImGui::IsPopupOpen(id))
        return false;
    auto *st = ImGui::GetStateStorage();
    ImGui::PushID(id);
    auto stamp = ImGui::GetID("##opened");
    int frame = ImGui::GetFrameCount();
    if (st->GetInt(stamp, -2) < frame - 1)
        st->SetFloat(stamp + 1, float(ImGui::GetTime()));
    st->SetInt(stamp, frame);
    float t = float(ImGui::GetTime()) - st->GetFloat(stamp + 1);
    ImGui::PopID();
    ImGui::SetNextWindowPos(
        {origin.x, origin.y + 2.15f * em() - 5 * (1 - ease(t / .255f, .2f, .8f, .24f, 1))});
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, ImGui::GetStyle().Alpha * ease(t / .21f));
    ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, .6f * em());
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {.32f * em(), .32f * em()});
    ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(.133f, .137f, .149f, 1));
    if (ImGui::BeginPopup(id))
        return true;
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(3);
    return false;
}
static void end_picker() {
    ImGui::EndPopup();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(3);
}
static bool button(const char *label, ImVec4 tint, float width = 0, bool active = false, float height = 0) {
    if (!height)
        height = 2.15f * em();
    ImGui::PushID(label);
    float hover = transition(
        ImGui::GetID("##hover"),
        ImGui::IsMouseHoveringRect(
            ImGui::GetCursorScreenPos(),
            {ImGui::GetCursorScreenPos().x +
                 (width > 0 ? width : ImGui::CalcTextSize(label).x + 2 * ImGui::GetStyle().FramePadding.x),
             ImGui::GetCursorScreenPos().y + height}) &&
            ImGui::IsWindowHovered(),
        .18f);
    float selected = transition(ImGui::GetID("##selected"), active, .21f, active);
    ImGui::PopID();
    ImGui::PushStyleColor(ImGuiCol_Text, tint);
    ImGui::PushStyleColor(ImGuiCol_Border,
                          active ? orange
                                 : ImVec4(tint.x + (orange.x - tint.x) * hover,
                                          tint.y + (orange.y - tint.y) * hover,
                                          tint.z + (orange.z - tint.z) * hover, .22f + .78f * hover));
    ImGui::PushStyleColor(ImGuiCol_Button, tint.y == red.y && strcmp(label, "##state")
                                               ? ImVec4(.225f, .16f, .17f, 1)
                                           : tint.y == gold.y ? ImVec4(.27f, .205f, .155f, 1)
                                           : ImVec4(.16f+.03f*selected+.06f*hover,
                                                    .165f+.03f*selected+.055f*hover,
                                                    .18f+.03f*selected+.055f*hover, .96f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered,
                          ImVec4(.16f + .065f * hover, .165f + .06f * hover, .18f + .06f * hover, 1));
    bool hit = ImGui::Button(label, {width, height});
    float press = transition(ImGui::GetID("##press") ^ ImGui::GetItemID(), ImGui::IsItemActive(), .11f);
    if (press > 0)
        ImGui::GetWindowDrawList()->AddRectFilled(ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                                                color(white, .085f * press), ImGui::GetStyle().FrameRounding);
    ImGui::PopStyleColor(4);
    return hit;
}
#include "mosaic_icons.h"
static bool atlas_image(ImFontAtlasRectId &rect, ImFontAtlasRect &r, const unsigned char *png, int length,
                        int width, int height) {
    auto *atlas = ImGui::GetIO().Fonts;
    if (rect == ImFontAtlasRectId_Invalid) {
        int w, h, n;
        auto *rgba = stbi_load_from_memory(png, length, &w, &h, &n, 4);
        if (!rgba)
            return false;
        if (w == width && h == height) {
            rect = atlas->AddCustomRect(w, h, &r);
            if (rect != ImFontAtlasRectId_Invalid) {
                auto *tex = atlas->TexData;
                ImFontAtlasTextureBlockConvert(rgba, ImTextureFormat_RGBA32, w * 4,
                                               (unsigned char *)tex->GetPixelsAt(r.x, r.y), tex->Format,
                                               tex->GetPitch(), w, h);
                tex->UseColors = true;
            }
        }
        stbi_image_free(rgba);
    }
    return rect != ImFontAtlasRectId_Invalid && atlas->GetCustomRect(rect, &r);
}
static void glyph(ImDrawList *d, int id, ImVec2 center, float size, ImU32 tint) {
    static ImFontAtlasRectId rect = ImFontAtlasRectId_Invalid;
    auto *atlas = ImGui::GetIO().Fonts;
    ImFontAtlasRect r;
    constexpr int rows = (ico_count + icon_columns - 1) / icon_columns;
    if (!atlas_image(rect, r, icon_png, sizeof icon_png, 32 * icon_columns, 32 * rows))
        return;
    float u = (r.uv1.x - r.uv0.x) / icon_columns, v = (r.uv1.y - r.uv0.y) / rows;
    float x = r.uv0.x + (id % icon_columns) * u, y = r.uv0.y + (id / icon_columns) * v;
    float a = fabsf(size) * .5f;
    d->AddImage(atlas->TexRef, {center.x - a, center.y - a}, {center.x + a, center.y + a},
                {x, size < 0 ? y + v : y}, {x + u, size < 0 ? y : y + v}, tint);
}
static void cup(ImDrawList *dl, ImVec2 p, float s, ImU32 c) { glyph(dl, ico_trophy, p, s * 1.34f, c); }
struct Record {
    char name[128], desc[1024];
    int grade, won;
    float wrap = 0, fontSize = 0, titleHeight = 0, bodyHeight = 0;
    double retryAt = 0;
    ImFontAtlasRectId rect = ImFontAtlasRectId_Invalid;
};
static Record rows[34];
static void art(int id, ImDrawList *dl, ImVec2 pos, float size, float opacity = 1) {
    if (id < 0 || id >= 34)
        return;
    auto &row = rows[id];
    auto *atlas = ImGui::GetIO().Fonts;
    ImFontAtlasRect r;
    if (row.rect == ImFontAtlasRectId_Invalid) {
        if (ImGui::GetTime() < row.retryAt) return;
        row.retryAt = ImGui::GetTime() + 2;
        uint32_t len = 0;
        unsigned char *png = mosaic_icon(id, &len);
        if (!png)
            return;
        int w, h, n;
        auto *rgba = stbi_load_from_memory(png, (int)len, &w, &h, &n, 4);
        free(png);
        if (!rgba)
            return;
        if (w <= 256 && h <= 256) {
            row.rect = atlas->AddCustomRect(w, h, &r);
            if (row.rect != ImFontAtlasRectId_Invalid) {
                auto *tex = atlas->TexData;
                ImFontAtlasTextureBlockConvert(rgba, ImTextureFormat_RGBA32, w * 4,
                                               (unsigned char *)tex->GetPixelsAt(r.x, r.y), tex->Format,
                                               tex->GetPitch(), w, h);
                tex->UseColors = true;
            }
        }
        stbi_image_free(rgba);
    }
    if (row.rect != ImFontAtlasRectId_Invalid && atlas->GetCustomRect(row.rect, &r))
        dl->AddImageRounded(atlas->TexRef, pos, {pos.x + size, pos.y + size}, r.uv0, r.uv1,
                            color({1, 1, 1, 1}, opacity), size * .14f);
}
static void guide(int id) {
    char url[384];
    if (id < 0)
        SDL_OpenURL("https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies");
    else if (id < IM_ARRAYSIZE(guides)) {
        snprintf(url, sizeof url,
                 "https://stratege.ru/vita/trophies/call_of_duty_black_ops_declassified/spisok_1/%s",
                 guides[id]);
        SDL_OpenURL(url);
    }
}
static void lock_icon(ImDrawList *d, ImVec2 p, float s, ImU32 c, bool open) {
    glyph(d, open ? ico_unlocked : ico_lock, {p.x, p.y + .1f * s}, s * 1.26f, c);
}
static void trophies() {
    static unsigned seen;
    const unsigned revision = mosaic_trophy_revision();
    static double listAt = -1;
    static int lastFilter, lastRank;
    int count[5] = {}, won[5] = {};
    for (int i = 0; i < 34; i++) {
        auto &r = rows[i];
        if (revision != seen) {
            r.grade = mosaic_trophy(i, r.name, sizeof r.name, r.desc, sizeof r.desc, &r.won);
            r.wrap = 0;
        }
        if (r.grade < 1 || r.grade > 4) {
            r.grade = 0;
            continue;
        }
        count[r.grade]++;
        count[0]++;
        won[r.grade] += r.won;
        won[0] += r.won;
    }
    seen = revision;
    if (!count[0]) {
        ImGui::TextWrapped("%s", tr("Трофеи появятся после загрузки игрового профиля.",
                                    "Waiting for the game trophy context."));
        return;
    }
    float e = em(), w = ImGui::GetContentRegionAvail().x;
    auto *dl = ImGui::GetWindowDrawList();
    const float h = 2.15f * e;
    const char *grades[] = {tr("Все трофеи", "All trophies"), tr("Платина", "Platinum"), tr("Золото", "Gold"),
                            tr("Серебро", "Silver"), tr("Бронза", "Bronze")};
    const char *guideLabel = tr("Гайды", "Guides");
    const char *stateLabels[] = {tr("Закрытые", "Locked"), tr("Открытые", "Unlocked")};
    const float guideWidth = std::max(6.2f * e, ImGui::CalcTextSize(guideLabel).x + 2.6f * e);
    const float spacing = ImGui::GetStyle().ItemSpacing.x;
    const float desired = std::max(7.6f * e, 2.65f * e +
        std::max(ImGui::CalcTextSize(stateLabels[0]).x, ImGui::CalcTextSize(stateLabels[1]).x));
    bool single = w >= 10 * e + guideWidth + 3 * spacing + 2 * desired;
    const float filterWidth = std::min(desired, (w - spacing) * .5f);
    if (!single) {
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(grades[rank]);
        ImGui::SameLine(w - 10 * e);
    }
    auto pos = ImGui::GetCursorScreenPos();
    bool press = button("##grade", white, 10 * e, rank != 0 || gradeMotion.visible);
    bool over = ImGui::IsItemHovered();
    if (!over)
        gradeDismissed = false;
    if (press) {
        gradePinned = !gradePinned;
        gradeDismissed = !gradePinned;
    }
    for (int k = 1; k <= 4; k++)
        cup(dl, {pos.x + (k * 1.03f) * e, pos.y + h * .5f}, .91f * e, color(ranks[k]));
    glyph(dl, ico_down, {pos.x + 9.4f * e, pos.y + h * .5f}, gradeMotion.visible ? -.88f * e : .88f * e,
          color(orange));
    char value[16], target[16];
    snprintf(value, sizeof value, "%d /", won[rank]);
    snprintf(target, sizeof target, "%d", count[rank]);
    const ImVec2 origin(pos.x + 5.03f * e, pos.y + .53f * e);
    dl->AddText(origin, color(rank ? ranks[rank] : won[0] == count[0] ? orange : white), value);
    dl->AddText({origin.x + ImGui::CalcTextSize(value).x + .26f * e, origin.y},
                color(rank ? ranks[rank] : orange), target);
    { // Anchor to the left edge of the count, independently of the pointer.
        float pad = .32f * e, row = 2.15f * e, width = 12.4f * e, height = 5 * row + 6 * pad;
        // Keep the longest translated grade and a completed counter on one line.
        for (int i = 0; i < 5; ++i) {
            const float reserve = (i ? 2.f : .6f) * e + .56f * e + 2 * pad + .7f * e;
            width = std::max(width, reserve + ImGui::CalcTextSize(grades[i]).x +
                ImGui::CalcTextSize("88 /").x + .26f * e + ImGui::CalcTextSize("88").x);
        }
        auto size = ImGui::GetIO().DisplaySize;
        ImVec2 anchor(std::clamp(pos.x, 0.f, std::max(0.f, size.x - width)),
                      std::max(0.f, std::min(pos.y + h, size.y - height - 2)));
        bool inside = gradeMotion.visible &&
                      ImGui::IsMouseHoveringRect(anchor, {anchor.x + width, anchor.y + height}, false);
        if (!g_open || mosaic_cancel || ImGui::IsKeyPressed(ImGuiKey_Escape) ||
            (!over && !inside && ImGui::IsMouseClicked(0))) {
            gradePinned = false;
            gradeDismissed = true;
        }
        gradeMotion.show(g_open && !gradeDismissed && (over || inside || gradePinned), .2f, .2f);
        float slide = gradeMotion.sample(.2f, .2f);
        if (gradeMotion.visible || slide > 0) {
            ImGui::PushStyleVar(ImGuiStyleVar_Alpha,
                                ImGui::GetStyle().Alpha * gradeMotion.sample(.17f, .17f));
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {pad, pad});
            ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, .65f * e);
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {pad, pad});
            ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(.133f, .137f, .149f, 1));
            ImGui::SetNextWindowPos({anchor.x, anchor.y - 5 * (1 - slide)});
            ImGui::SetNextWindowSize({width, height + 2});
            if (press)
                ImGui::SetNextWindowFocus();
            if (ImGui::Begin("##MosaicGrades", nullptr,
                             ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                 ImGuiWindowFlags_NoSavedSettings |
                                 (gradeMotion.visible ? 0 : ImGuiWindowFlags_NoInputs))) {
                auto *draw = ImGui::GetWindowDrawList();
                for (int i = 0; i < 5; i++) {
                    ImGui::PushID(i);
                    auto at = ImGui::GetCursorScreenPos();
                    float rw = ImGui::GetContentRegionAvail().x;
                    if (button("##gradeRow", white, rw, rank == i)) {
                        rank = i;
                        gradePinned = false;
                        gradeDismissed = true;
                        gradeMotion.show(false, .2f, .2f);
                    }
                    float y = at.y + (row - e) * .5f;
                    if (i)
                        cup(draw, {at.x + 1.05f * e, at.y + row * .5f}, .84f * e, color(ranks[i]));
                    draw->AddText({at.x + (i ? 2.f : .6f) * e, y}, color(i ? ranks[i] : white), grades[i]);
                    char score[32];
                    snprintf(score, sizeof score, "%d / %d", won[i], count[i]);
                    const float right = at.x + rw - .56f * e;
                    if (!i) {
                        snprintf(score, sizeof score, "%d /", won[i]);
                        char total[12];
                        snprintf(total, sizeof total, "%d", count[i]);
                        float tx = right - ImGui::CalcTextSize(total).x;
                        draw->AddText({tx, y}, color(orange), total);
                        draw->AddText({tx - .26f * e - ImGui::CalcTextSize(score).x, y},
                                      color(won[i] == count[i] ? orange : white), score);
                    } else
                        draw->AddText({right - ImGui::CalcTextSize(score).x, y}, color(ranks[i]), score);
                    ImGui::PopID();
                }
            }
            ImGui::End();
            ImGui::PopStyleColor();
            ImGui::PopStyleVar(4);
        }
    }
    for (int i = 1; i <= 2; i++) {
        if (i == 2 || single)
            ImGui::SameLine();
        auto p = ImGui::GetCursorScreenPos();
        auto tint = i == 1 ? red : green;
        ImGui::PushID(i);
        if (button("##state", tint, filterWidth))
            filter = filter == i ? 0 : i;
        float highlight = transition(ImGui::GetID("##filter"), filter == i, .18f);
        if (highlight > 0)
            dl->AddRectFilled(p, {p.x + filterWidth, p.y + h}, color(tint, .21f * highlight), e * .45f);
        lock_icon(dl, {p.x + 1.1f * e, p.y + .95f * e}, e, color(tint), i == 2);
        const char *label = stateLabels[i - 1];
        const float size = ImGui::GetFontSize() * std::min(1.f,
            (filterWidth - 2.55f * e) / std::max(1.f, ImGui::CalcTextSize(label).x));
        dl->AddText(ImGui::GetFont(), size, {p.x + 2.1f * e, p.y + (h - size) * .5f}, color(tint), label);
        ImGui::PopID();
    }
    if (single || 2 * filterWidth + 2 * spacing + guideWidth <= w)
        ImGui::SameLine(w - guideWidth);
    auto guides = ImGui::GetCursorScreenPos();
    if (button("##guides", orange, guideWidth))
        guide(-1);
    dl->AddText({guides.x + .8f * e, guides.y + .55f * e}, color(orange), guideLabel);
    auto arrow = [&](float x, float y, float s) {
        dl->AddLine({x - s, y + s}, {x + s, y - s}, color(orange), 1.4f);
        dl->AddLine({x - s, y - s}, {x + s, y - s}, color(orange), 1.4f);
        dl->AddLine({x + s, y - s}, {x + s, y + s}, color(orange), 1.4f);
    };
    arrow(guides.x + guideWidth - 1.2f * e, guides.y + h * .5f, .29f * e);
    auto bar = ImGui::GetCursorScreenPos();
    float thickness = std::max(3.f, .2f * e);
    dl->AddRectFilled(bar, {bar.x + w, bar.y + thickness}, color(white, .16f), 2);
    if (won[rank] && count[rank])
        dl->AddRectFilled(bar, {bar.x + w * won[rank] / count[rank], bar.y + thickness}, color(orange), 2);
    ImGui::Dummy({w, thickness});
    static codbod_trophies::ProgressCounts progress{};
    static double next_read;
    if (ImGui::GetTime() >= next_read) {
        next_read = ImGui::GetTime() + 2;
        // Profile data and practice journals can change independently. Check metadata
        // before opening files. Periodically retry even on coarse timestamp filesystems.
        static const auto paths = [] {
            const char *fs = getenv("RECOMP_CODBOD_STATS_FS");
            if (!fs || !*fs) fs = getenv("RECOMP_FS");
            std::array<std::filesystem::path, 4> files;
            if (fs && *fs) {
                auto root = std::filesystem::u8path(fs);
                files = {root / "savedata0" / "profile.dat", root / ".local-cheats" / "mission-stars.json",
                         root / ".local-cheats" / "special-stars.json", root / ".local-cheats" / "wave-stars.json"};
            }
            return files;
        }();
        if (!paths[0].empty()) {
            static std::array<std::filesystem::file_time_type, 4> stamps{};
            static double retry;
            bool reload = ImGui::GetTime() >= retry;
            for (size_t i = 0; i < paths.size(); ++i) {
                std::error_code ec;
                auto stamp = std::filesystem::last_write_time(paths[i], ec);
                if (stamp != stamps[i]) reload = true;
                stamps[i] = stamp;
            }
            if (reload) {
                progress = codbod_trophies::read_progress(paths[0], nullptr, nullptr, nullptr, nullptr, nullptr, true);
                retry = ImGui::GetTime() + (progress[31].second ? 30 : 2);
            }
        }
    }
    const bool filtered = lastFilter != filter || lastRank != rank;
    if (filtered) {
        lastFilter = filter;
        lastRank = rank;
        listAt = ImGui::GetTime();
        ImGui::SetNextWindowScroll({-1, 0});
    }
    int visibleRows = 0;
    ImGui::BeginChild("##list", {0, 0});
    dl = ImGui::GetWindowDrawList();
    float width = ImGui::GetContentRegionAvail().x;
    for (int tier = 1; tier <= 4; ++tier)
        for (int i = 0; i < 34; i++) {
            auto &r = rows[i];
            if (tier != r.grade)
                continue;
            if (!r.grade || (rank && rank != r.grade) || (filter == 1 && r.won) || (filter == 2 && !r.won))
                continue;
            ImGui::PushID(i);
            auto p = ImGui::GetCursorScreenPos();
            float textWidth = std::max(5.f * e, width - (width > 28 * e ? 12.6f : 7.8f) * e);
            if (r.wrap != textWidth || r.fontSize != e) {
                r.wrap = textWidth;
                r.fontSize = e;
                r.titleHeight = ImGui::GetFont()->CalcTextSizeA(e * 1.2f, FLT_MAX, textWidth, r.name).y;
                r.bodyHeight = ImGui::CalcTextSize(r.desc, nullptr, false, textWidth).y;
            }
            float rowH = std::max(e * 4.85f, r.titleHeight + r.bodyHeight + 1.65f * e);
            ImVec2 end(p.x + width, p.y + rowH);
            // Keep navigation and scroll extent even when artwork and text are clipped.
            const bool visible = ImGui::IsRectVisible(p, end);
            float mid = p.y + rowH * .5f;
            if (visible) {
                float a = layer_alpha(std::max(listAt, layersAt), visibleRows++);
                ImGui::PushStyleVar(ImGuiStyleVar_Alpha, ImGui::GetStyle().Alpha * a);
                bool over = ImGui::IsWindowHovered() && ImGui::IsMouseHoveringRect(p, end);
                float glow = transition(ImGui::GetID("##row"), over, .18f);
                dl->AddRectFilled(p, end, color({.153f + .04f*glow, .157f + .04f*glow, .173f + .04f*glow, .965f}), e*.48f);
                dl->AddRect(p, end, color({.267f + .733f*glow, .271f + .269f*glow, .29f - .07f*glow, 1}), e*.48f);
                art(i, dl, {p.x + .55f * e, mid - 1.72f * e}, 3.44f * e);
                if (!r.won) {
                    dl->AddRectFilled({p.x + .55f * e, mid - 1.72f * e}, {p.x + 4 * e, mid + 1.72f * e},
                                      ImGui::GetColorU32(IM_COL32(20, 21, 24, 120)), e * .45f);
                    dl->AddRectFilled({p.x + 2.55f * e, mid + .34f * e}, {p.x + 4 * e, mid + 1.72f * e},
                                      ImGui::GetColorU32(IM_COL32(24, 25, 28, 246)), e * .23f);
                    lock_icon(dl, {p.x + 3.26f * e, mid + .94f * e}, e, color(white), false);
                }
                cup(dl, {p.x + 5.25f * e, r.won ? mid : mid - .9f * e}, r.won ? 1.15f * e : e, color(ranks[r.grade]));
                float top =
                    mid -
                    (r.titleHeight + r.bodyHeight + .32f * e) * .5f;
                dl->AddText(ImGui::GetFont(), 1.2f * e, {p.x + 6.65f * e, top}, color(white), r.name, nullptr,
                            textWidth);
                dl->AddText(ImGui::GetFont(), e, {p.x + 6.65f * e, top + r.titleHeight + .32f * e},
                            ImGui::GetColorU32(IM_COL32(198, 199, 203, 255)), r.desc, nullptr, textWidth);
                if (width > 28 * e && (i == 0 || progress[i].second)) {
                    auto [value, target] = progress[i];
                    if (i == 0) {
                        value = won[0] - won[1];
                        target = count[0] - count[1];
                    }
                    value = r.won ? target : std::clamp(value, 0, target);
                    float x = end.x - 5.3f * e, y = mid - .43f * e;
                    dl->AddRectFilled({x, y}, {x + 4.5f * e, y + .2f * e},
                                      ImGui::GetColorU32(IM_COL32(98, 99, 102, 255)), 2);
                    if (value)
                        dl->AddRectFilled({x, y}, {x + 4.5f * e * value / target, y + .2f * e}, color(orange), 2);
                    char n[16], maxText[16];
                    snprintf(n, sizeof n, "%d", value);
                    snprintf(maxText, sizeof maxText, "%d", target);
                    float right = end.x - .8f * e;
                    auto part = [&](const char *text, ImVec4 tint) {
                        right -= ImGui::CalcTextSize(text).x;
                        dl->AddText({right, mid + .1f * e}, color(tint), text);
                    };
                    part(maxText, orange);
                    part(" / ", {.7f, .7f, .72f, 1});
                    part(n, value == target ? orange : white);
                }
            }
            if (!r.won) {
                ImGui::SetCursorScreenPos({p.x + 4.58f * e, mid + .13f * e});
                bool hit = visible ? button("##guide", orange, 1.34f * e, false, 1.34f * e)
                                   : ImGui::Button("##guide", {1.34f * e, 1.34f * e});
                if (hit)
                    guide(i);
                if (visible) arrow(p.x + 5.25f * e, mid + .8f * e, .22f * e);
            }
            if (visible) ImGui::PopStyleVar();
            ImGui::SetCursorScreenPos({p.x, end.y});
            ImGui::Dummy({width, 0});
            ImGui::PopID();
        }
    ImGui::EndChild();
}
static SDL_AudioStream *samples[3];
static int preview = -1;
static void stop_audio() {
    preview = -1;
    for (auto &s : samples)
        if (s) {
            SDL_DestroyAudioStream(s);
            s = nullptr;
        }
}
static const char *audio_keys[] = {"volume", "codbod_audio_effects", "codbod_audio_voice",
                                   "codbod_audio_music", "audio_sync_trim_ms"};
static void gain() {
    for (int i = 0; i < 3; i++)
        if (samples[i])
            SDL_SetAudioStreamGain(
                samples[i], (float)(window_master_volume() * settings_float(audio_keys[i + 1], 100) * .01));
}
static double audio_error;
static SDL_AudioDeviceID preview_output() {
    char chosen[2048];
    window_audio_output_name(chosen, sizeof chosen);
    if (!*chosen) return SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK;
    int count = 0;
    SDL_AudioDeviceID result = SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK;
    auto ids = SDL_GetAudioPlaybackDevices(&count);
    for (int i = 0; ids && i < count; ++i) {
        const char *name = SDL_GetAudioDeviceName(ids[i]);
        if (name && !strcmp(chosen, name)) result = ids[i];
    }
    SDL_free(ids);
    return result;
}
static void play(int channel) {
    bool toggle = channel == preview;
    stop_audio();
    if (toggle)
        return;
    preview = channel;
    const char *files[] = {"effectsVolume.wav", ru() ? "voice-ru.wav" : "voice-en.wav", "musicVolume.wav"};
    for (int i = 0; i < 3; i++)
        if (!channel || channel == i + 1) {
            char file[2048];
            SDL_AudioSpec spec;
            Uint8 *buf = nullptr;
            Uint32 n = 0;
            snprintf(file, sizeof file, "%sLauncherWeb/on-demand/%s", SDL_GetBasePath(), files[i]);
            if (!SDL_LoadWAV(file, &spec, &buf, &n)) {
                audio_error = ImGui::GetTime() + 3;
                continue;
            }
            samples[i] =
                SDL_OpenAudioDeviceStream(preview_output(), &spec, nullptr, nullptr);
            if (!samples[i] || !SDL_PutAudioStreamData(samples[i], buf, n))
                audio_error = ImGui::GetTime() + 3;
            SDL_free(buf);
        }
    gain();
    for (auto s : samples)
        if (s) {
            SDL_FlushAudioStream(s);
            SDL_ResumeAudioStreamDevice(s);
        }
}
// One fold per card. Cache the measured expanded height in the parent window.
// Calibration groups are nested inside the screen card.
struct CardContext {
    ImGuiStorage *store;
    ImGuiID id;
    bool fading;
};
static ImVector<CardContext> parents;
static ImGuiStorage *cardStore;
static ImGuiID cardId;
static bool fadingBody;
static float fold_amount() {
    float elapsed = float(ImGui::GetTime()) - cardStore->GetFloat(cardId + 1, -1);
    bool opening = cardStore->GetBool(cardId + 2, true);
    float t = opening ? ease(elapsed / .255f, .2f, .8f, .24f, 1) : ease(elapsed / .235f, .36f, .04f, .48f, 1);
    float from = cardStore->GetFloat(cardId + 3, 1);
    return from + ((opening ? 1.f : 0.f) - from) * t;
}
static void card(const char *id) {
    float alpha = parents.empty() ? layer_alpha(layersAt, layerIndex++) : 1.f;
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, ImGui::GetStyle().Alpha * alpha);
    parents.push_back({cardStore, cardId, fadingBody});
    cardStore = ImGui::GetStateStorage();
    ImGui::PushID(id);
    cardId = ImGui::GetID("##fold-motion");
    ImGui::PopID();
    fadingBody = false;
    float amount = fold_amount(), expanded = cardStore->GetFloat(cardId, 0);
    float height = 0;
    if (expanded > 0 && amount > 0 && amount < 1) {
        float collapsed = 2.95f * em();
        height = collapsed + (expanded - collapsed) * amount;
    }
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(.14f, .145f, .16f, .99f));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, .65f * em());
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(.56f * em(), .4f * em()));
    ImGui::BeginChild(id, {0, height},
                      (height > 0 ? 0 : ImGuiChildFlags_AutoResizeY) |
                          ImGuiChildFlags_AlwaysUseWindowPadding | ImGuiChildFlags_Borders,
                      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
}
static void end_card() {
    if (fadingBody) {
        ImGui::EndDisabled();
        ImGui::PopStyleVar();
    }
    if (fold_amount() >= 1)
        cardStore->SetFloat(cardId, ImGui::GetWindowHeight());
    ImGui::EndChild();
    ImGui::PopStyleVar(3);
    ImGui::PopStyleColor();
    const auto parent = parents.back();
    parents.pop_back();
    cardStore = parent.store;
    cardId = parent.id;
    fadingBody = parent.fading;
}
static bool fold(const char *title, Icon symbol, bool initially_open = true) {
    auto *store = ImGui::GetStateStorage();
    auto id = ImGui::GetID(title);
    bool open = store->GetBool(id, initially_open);
    if (!initially_open && cardStore->GetFloat(cardId + 1, -1) < 0 && !open) {
        cardStore->SetBool(cardId + 2, false);
        cardStore->SetFloat(cardId + 3, 0);
    }
    auto p = ImGui::GetCursorScreenPos();
    float w = ImGui::GetContentRegionAvail().x, e = em();
    ImGui::PushID(title);
    bool plain = page == 3 || parents.size() > 1;
    if (plain)
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
    if (plain)
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0);
    if (plain ? ImGui::Button("##category", {w, 2.15f * e}) : button("##category", white, w))
        store->SetBool(id, open = !open);
    if (plain) {
        if (ImGui::IsItemHovered())
            ImGui::GetWindowDrawList()->AddRect(p, {p.x + w, p.y + 2.15f * e}, color(orange), e * .45f);
        ImGui::PopStyleVar();
        ImGui::PopStyleColor();
    }
    ImGui::PopID();
    auto *d = ImGui::GetWindowDrawList();
    glyph(d, symbol, {p.x + .97f * e, p.y + 1.07f * e}, 1.1f * e, color(orange));
    float left = 1.85f * e;
    float fs = std::min(e, e * (w - left - 1.6f * e) / std::max(1.f, ImGui::CalcTextSize(title).x));
    d->AddText(ImGui::GetFont(), fs, {p.x + left, p.y + 1.07f * e - .5f * fs}, color(plain ? orange : white),
               title);
    glyph(d, ico_down, {p.x + w - e, p.y + 1.07f * e}, open ? -e : e, color(orange));
    if (open != cardStore->GetBool(cardId + 2, true)) {
        cardStore->SetFloat(cardId + 3, fold_amount());
        cardStore->SetFloat(cardId + 1, float(ImGui::GetTime()));
        cardStore->SetBool(cardId + 2, open);
    }
    float amount = fold_amount();
    if ((open || amount > 0) && amount < 1) {
        fadingBody = true;
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, amount * ImGui::GetStyle().Alpha);
        ImGui::BeginDisabled(!open);
    }
    return open || amount > 0;
}
static bool custom_device();
#ifdef _WIN32
extern "C" void mosaic_request_gain(unsigned);
#endif
static void number(const char *label, const char *key, float def, float lo, float hi, float scale = 1,
                   float offset = 0, int sample = -1, const char *hint = nullptr) {
    ImGui::PushID(key);
    float raw = sample == 0 ? window_master_volume() : (float)settings_float(key, def);
    const bool deviceOption = !strcmp(key, "stick_deadzone") || !strcmp(key, "touch_cursor_speed");
    const char *per = nullptr;
    const char *other = nullptr;
    bool inherited = false;
    if (deviceOption) {
        bool dz = !strcmp(key, "stick_deadzone");
        per = dz ? "padbind_cascade_deadzone" : "padbind_cascade_touch_speed";
        other = dz ? "padbind_cascade_custom_deadzone" : "padbind_cascade_custom_touch_speed";
        if (custom_device())
            std::swap(per, other);
        char buf[32];
        inherited = !strcmp(settings_str(other, "inherit", buf, sizeof buf), "inherit");
        const char *selected = settings_str(per, "inherit", buf, sizeof buf);
        if (strcmp(selected, "inherit") && cascade_accepts(per, selected))
            raw = (float)atof(selected);
    }
    float v = raw * scale + offset;
    float room = ImGui::GetContentRegionAvail().x;
    const bool wide = room >= 28 * em();
    const float left = ImGui::GetCursorPosX() + room * (page == 2 ? .515f : .448f);
    const bool fov = !strcmp(key, CODBOD_FOV_KEY);
    if (hint) {
        ImGui::BeginGroup();
        ImGui::PushTextWrapPos(wide ? left - .45f * em() : 0);
        ImGui::TextUnformatted(label);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(.73f, .73f, .75f, 1));
        ImGui::PushFont(nullptr, roundf(em() * .87f));
        ImGui::TextUnformatted(hint);
        ImGui::PopFont();
        ImGui::PopStyleColor();
        ImGui::PopTextWrapPos();
        ImGui::EndGroup();
    } else if (!fov) {
        ImGui::AlignTextToFramePadding();
        ImGui::PushTextWrapPos(wide ? left - .45f * em() : 0);
        ImGui::TextUnformatted(label);
        ImGui::PopTextWrapPos();
    }
    if (wide && !fov) {
        float dy = std::max(0.f, (ImGui::GetItemRectSize().y - 2.15f * em()) * .5f);
        ImGui::SameLine(left);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + dy);
    }
    const char *fmt = !strcmp(key, CODBOD_FOV_KEY)         ? "%.2f°"
                      : !strcmp(key, "audio_sync_trim_ms") ? tr("%.0f мс", "%.0f ms")
                                                           : "%.0f%%";
    if (!strcmp(key, "codbod_display_temperature") || !strcmp(key, "codbod_display_tint") ||
        !strcmp(key, "codbod_display_shadows") || !strcmp(key, "codbod_display_highlights"))
        fmt = "%.0f";
    float e = em(), gap = ImGui::GetStyle().ItemSpacing.x;
    float width = std::max(e * 3, ImGui::GetContentRegionAvail().x - (sample >= 0 ? 8.9f : 6.75f) * e -
                                      gap * (sample >= 0 ? 3 : 2));
    ImGui::SetNextItemWidth(width);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0);
    for (auto k : {ImGuiCol_Text, ImGuiCol_FrameBg, ImGuiCol_FrameBgHovered, ImGuiCol_FrameBgActive,
                   ImGuiCol_SliderGrab, ImGuiCol_SliderGrabActive})
        ImGui::PushStyleColor(k, ImVec4(0, 0, 0, 0));
    bool edit = ImGui::SliderFloat("##value", &v, lo * scale + offset, hi * scale + offset, fmt,
                                   ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_NoInput);
    ImGui::PopStyleColor(6);
    ImGui::PopStyleVar();
    auto *dl = ImGui::GetWindowDrawList();
    const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
    float y = (a.y + b.y) * .5f,
          x = a.x + e * .52f +
              (b.x - a.x - e * 1.04f) * std::clamp(((v - offset) / scale - lo) / (hi - lo), 0.f, 1.f);

    dl->AddLine({a.x + .35f * e, y}, {b.x - .35f * e, y}, ImGui::GetColorU32(IM_COL32(75, 76, 80, 255)),
                .46f * e);
    dl->AddLine({a.x + .35f * e, y}, {x, y}, color(orange), .46f * e);
    dl->AddCircleFilled({x, y + 1.5f}, .6f * e, ImGui::GetColorU32(IM_COL32(0, 0, 0, 90)));
    dl->AddCircleFilled({x, y}, .55f * e, color(ImGui::IsItemHovered() ? gold : orange));
    ImGui::SameLine();
    ImGui::SetNextItemWidth(4.6f * e);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {.32f * e, .51f * e});
    if (ImGui::InputFloat("##exact", &v, 0, 0, fmt, ImGuiInputTextFlags_AutoSelectAll)) {
        if (std::isfinite(v)) {
            v = std::clamp(v, lo * scale + offset, hi * scale + offset);
            edit = true;
        }
    }
    ImGui::PopStyleVar();
    if (sample >= 0) {
        ImGui::SameLine();
        auto p = ImGui::GetCursorScreenPos();
        float e = em();
        if (button("##listen", white, 2.15f * e))
            play(sample);
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip("%s",
                              sample == preview ? tr("Остановить", "Stop") : tr("Прослушать", "Listen"));
        if (sample == preview)
            dl->AddRectFilled({p.x + .68f * e, p.y + .68f * e}, {p.x + 1.47f * e, p.y + 1.47f * e},
                              color(orange), 2);
        else
            glyph(dl, ico_sound, {p.x + 1.075f * e, p.y + 1.075f * e}, e * 1.48f, color(orange));
    }
    ImGui::SameLine();
    auto rp = ImGui::GetCursorScreenPos();
    if (button("##reset", red, 2.15f * e)) {
        v = def * scale + offset;
        edit = true;
    }
    glyph(dl, ico_reset, {rp.x + ImGui::GetItemRectSize().x * .5f, rp.y + ImGui::GetItemRectSize().y * .5f},
          1.34f * e, color(red));
    if (ImGui::IsItemHovered())
        ImGui::SetTooltip("%s", tr("Сбросить", "Reset"));
    if (edit) {
        if (deviceOption && inherited)
            put_number(other, settings_float(key, def), def);
        put_number(key, (v - offset) / scale, def);
#ifdef _WIN32
        if (sample > 0)
            mosaic_request_gain(sample - 1);
#endif
        if (deviceOption)
            put_number(per, (v - offset) / scale, def);
        if (!strncmp(key, "codbod_display_", 15))
            put_number("codbod_grade_active", -1, -1);
        gain();
    }
    if (page == 2)
        ImGui::Dummy({0, .42f * e});
    ImGui::Separator();
    ImGui::PopID();
}
#include "mosaic_display.h"
static const char *audio_icon_kind(const char *hardware) {
    if (SDL_strcasestr(hardware, "head") || strstr(hardware, "Науш") || strstr(hardware, "Гарнит"))
        return "headphones";
    if (SDL_strcasestr(hardware, "HDMI") || SDL_strcasestr(hardware, "display") ||
        SDL_strcasestr(hardware, " TV") || SDL_strcasestr(hardware, "monitor"))
        return "display";
    return "speakers";
}
static void output_picker(bool video = false) {
    struct Device { std::string key, name; SDL_DisplayID target = 0; };
    struct List { double retry = 0, nextScan = 0; std::vector<Device> devices; std::string systemName; };
    static List audioList, videoList;
    auto &[retry, nextScan, devices, systemName] = video ? videoList : audioList;
    double now = ImGui::GetTime();
    char audio[2048] = {};
    if (!video) window_audio_output_name(audio, sizeof audio);
    if (devices.empty() || now >= nextScan) {
        nextScan = now + 1;
        devices.clear();
        devices.push_back({});
        if (video) {
            devices[0].target = auto_display();
            const char *name = SDL_GetDisplayName(devices[0].target);
            systemName = name ? name : "";
            int count = 0;
            auto ids = SDL_GetDisplays(&count);
            for (int i = 0; ids && i < count; ++i) {
                const auto key = display_key(ids[i]);
                const char *label = SDL_GetDisplayName(ids[i]);
                if (!key.empty()) devices.push_back({key, label && *label ? label : key, ids[i]});
            }
            SDL_free(ids);
            // Only qualify identical model names. Keep the hardware spelling intact.
            for (size_t i = 1; i < devices.size(); ++i)
                for (size_t j = i + 1; j < devices.size(); ++j)
                    if (devices[i].name == devices[j].name) {
                        const auto model = devices[i].name;
                        for (auto &item : devices)
                            if (item.name == model) item.name += " · " + item.key;
                        break;
                    }
            for (auto &item : devices) {
                if (item.key.empty()) continue;
                const auto *mode = SDL_GetCurrentDisplayMode(item.target);
                if (mode && mode->w > 0 && mode->h > 0) {
                    int a = mode->w, b = mode->h;
                    while (b) { int rem = a % b; a = b; b = rem; }
                    int x = mode->w / a, y = mode->h / a;
                    if ((x == 8 && y == 5) || (x == 5 && y == 8)) { x *= 2; y *= 2; }
                    char details[128];
                    SDL_snprintf(details, sizeof details, " (%d:%d / %d×%d", x, y, mode->w, mode->h);
                    item.name += details;
                    if (mode->refresh_rate > 1) {
                        SDL_snprintf(details, sizeof details, " / %.0f %s", mode->refresh_rate, tr("Гц", "Hz"));
                        item.name += details;
                    }
                    item.name += ")";
                }
                if (item.target == devices.front().target) systemName = item.name;
            }
        } else {
            // The menu can open before the guest has opened its first port.
            if (!SDL_WasInit(SDL_INIT_AUDIO)) SDL_InitSubSystem(SDL_INIT_AUDIO);
            const char *def = SDL_GetAudioDeviceName(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK);
            systemName = def ? def : "";
            int n = 0;
            auto ids = SDL_GetAudioPlaybackDevices(&n);
            for (int i = 0; ids && i < n; ++i) {
                const char *name = SDL_GetAudioDeviceName(ids[i]);
                if (name && *name && strlen(name) < 2048 &&
                    std::none_of(devices.begin(), devices.end(), [&](const Device &d) { return d.key == name; }))
                    devices.push_back({name, name});
            }
            SDL_free(ids);
            if (SDL_getenv("RECOMP_SETTINGS_AUDIT")) {
                static std::string lastSystem, lastSelection;
                static bool seen;
                if (!seen || lastSystem != systemName || lastSelection != audio) {
                    const char *effective = *audio ? audio : systemName.c_str();
                    fprintf(stderr, "    audio picker: default=%s selected=%s effective=%s icon=%s\n",
                            systemName.c_str(), *audio ? audio : "Auto", effective, audio_icon_kind(effective));
                    lastSystem = systemName;
                    lastSelection = audio;
                    seen = true;
                }
            }
        }
    }
    if (video && display_failed) {
        display_failed = false;
        retry = now + 3;
        nextScan = 0;
    }
    const Device *current = &devices.front();
    Device missing;
    for (const auto &device : devices)
        if (video ? (device.target == selected_display.id && device.key == selected_display.key)
                  : device.key == audio) current = &device;
    if (!video && *audio && current == &devices.front()) {
        missing = {audio, audio};
        current = &missing;
    }
    const float e = em(), side = 2.15f * e;
    const float width = ImGui::GetContentRegionAvail().x - side - ImGui::GetStyle().ItemSpacing.x;
    ImGui::TextUnformatted(video ? tr("Монитор", "Monitor") : tr("Устройство вывода", "Audio output"));
    const auto &defaultDeviceName = systemName; // C++17 cannot capture a structured binding.
    auto row = [&](const Device &device, float w, bool face) {
        auto p = ImGui::GetCursorScreenPos();
        bool hit = button("##output", white, w, &device == current);
        auto d = ImGui::GetWindowDrawList();
        const char *name = device.name.c_str();
        const char *label = *name ? name : tr("Авто (По умолчанию)", "Auto (Default)");
        const char *hardware = *name ? name : defaultDeviceName.c_str();
        const char *kind = video ? "display" : audio_icon_kind(hardware);
        ImVec2 c(p.x + e, p.y + side / 2);
        if (!strcmp(kind, "headphones")) {
            d->PathArcTo(c, .4f * e, IM_PI, 2 * IM_PI);
            d->PathStroke(color(orange), 0, 1.5f);
            for (float dx : {-.4f, .4f})
                d->AddRectFilled({c.x+(dx-.09f)*e,c.y-.05f*e},{c.x+(dx+.09f)*e,c.y+.35f*e},color(orange),2);
        } else {
            glyph(d, !strcmp(kind, "display") ? ico_display : ico_sound, c, e, color(orange));
        }
        d->PushClipRect(p, {p.x + w - (face ? 1.7f : .45f) * e, p.y + side}, true);
        float font = ImGui::GetFontSize();
        {
            const float available = w - (face ? 3.7f : 2.45f) * e;
            font *= std::clamp(available / std::max(1.f, ImGui::CalcTextSize(label).x), .78f, 1.f);
        }
        d->AddText(ImGui::GetFont(), font, {p.x + 1.95f * e, c.y - font * .5f}, color(white), label);
        d->PopClipRect();
        if (face) glyph(d, ico_down, {p.x+w-e,c.y}, .9f*e, color(orange));
        if (ImGui::IsItemHovered() && *hardware) ImGui::SetTooltip("%s", hardware);
        return hit;
    };
    auto corner = ImGui::GetCursorScreenPos();
    if (row(*current, width, true)) ImGui::OpenPopup("##outputs");
    ImGui::SameLine();
    auto refresh = ImGui::GetCursorScreenPos();
    if (button("##refresh-output", gold, side)) nextScan = 0;
    auto draw = ImGui::GetWindowDrawList();
    ImVec2 center(refresh.x + side/2, refresh.y + side/2);
    for (float sign : {-1.f, 1.f}) {
        const float a = sign > 0 ? 0.f : IM_PI;
        draw->PathArcTo(center, .36f*e, a - 2.85f, a - .3f);
        draw->PathStroke(color(gold), 0, 1.4f);
        ImVec2 tip(center.x + sign*.36f*e, center.y - sign*.11f*e);
        draw->AddLine(tip, {tip.x,tip.y-sign*.22f*e}, color(gold), 1.4f);
        draw->AddLine(tip, {tip.x-sign*.22f*e,tip.y}, color(gold), 1.4f);
    }
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s",tr("Обновить устройства","Refresh devices"));
    if (ImGui::IsPopupOpen("##outputs"))
        ImGui::SetNextWindowSizeConstraints({width,0},{width, std::min(e*14,ImGui::GetIO().DisplaySize.y-corner.y-side)});
    if (picker("##outputs", corner)) {
        for (auto &device : devices) {
            const auto &name = device.key;
            ImGui::PushID(name.c_str());
            if (row(device, ImGui::GetContentRegionAvail().x, false)) {
                if (video) {
                    pending_display = {device.target, device.key};
                    nextScan = retry = 0;
                } else {
                    stop_audio();
                    if (window_select_audio_output(name.c_str())) {
                        retry = 0;
                        const char *file = SDL_getenv("RECOMP_CODBOD_OUTPUT_REPLY");
                        std::string msg = "output:" + name;
                        if (file && *file && !SDL_SaveFile(file, msg.data(), msg.size()))
                            SDL_Log("Could not save output preference");
                    } else retry = now + 3;
                }
                ImGui::CloseCurrentPopup();
            }
            ImGui::PopID();
        }
        end_picker();
    }
    if (now < retry) ImGui::TextColored(red,"%s",video ? tr("Не удалось сменить монитор","Could not switch monitor")
                                                        : tr("Не удалось переключить устройство","Could not switch audio output"));
    else if (devices.size() == 1) ImGui::TextDisabled("%s", tr("Нет активных устройств","No active devices"));
    ImGui::Separator();
}
static void sound() {
    if (preview >= 0 && std::none_of(std::begin(samples), std::end(samples), [](auto stream) {
            return stream && SDL_GetAudioStreamQueued(stream) > 0;
        }))
        stop_audio();
    card("##sound");
    output_picker();
    const char *hints[] = {
        tr("Меняет громкость всех звуков игры.", "Adjusts all game audio."),
        tr("Звуки окружения, движения и боя.", "Controls ambient, movement and combat sounds."),
        tr("Громкость речи и команд персонажей.", "Adjusts dialogue and character callouts."),
        tr("Меняет громкость музыки отдельно от голосов.", "Adjusts background music."),
        tr("Помогает совместить звук с изображением.", "Helps synchronize sound with the picture.")};
    const char *labels[] = {tr("Общая громкость", "Master volume"), tr("Громкость эффектов", "Effects"),
                            tr("Громкость голосов", "Voices"), tr("Громкость музыки", "Music"),
                            tr("Коррекция задержки звука", "Audio delay")};
    for (int i = 0; i < 5; i++) {
        if (base() && i > 0 && i < 4)
            continue;
        number(labels[i], audio_keys[i],
               i == 0  ? 1
               : i < 4 ? 100
                       : 0,
               i == 4 ? -100 : 0, i ? 100 : 1, i ? 1 : 100, 0, i < 4 ? i : -1, hints[i]);
    }
    end_card();
    if (ImGui::GetTime() < audio_error)
        ImGui::TextColored(red, "%s", tr("Образец звука недоступен", "Audio preview unavailable"));
}
static void screen() {
    card("##display-output");
    output_picker(true);
    end_card();
    if (!base()) {
        card("##fov");
        if (fold(tr("Угол обзора (FOV)", "Field of view"), ico_fov)) {
            number(tr("Угол обзора", "Field of view"), CODBOD_FOV_KEY, CODBOD_FOV_DEFAULT, CODBOD_FOV_MIN,
                   CODBOD_FOV_MAX);
        }
        end_card();
    }
    const char *names[] = {"Яркость",     "Контраст", "Гамма", "Насыщенность",
                           "Температура", "Оттенок",  "Тени",  "Светлые участки"};
    const char *help[] = {"Делает весь кадр светлее или темнее.",
                          "Меняет разницу между светом и тенью.",
                          "Настраивает средние тона.",
                          "При 0% кадр чёрно-белый.",
                          "От холодных тонов к тёплым.",
                          "От зелёного к пурпурному.",
                          "Настраивает тёмные участки.",
                          "Настраивает яркие участки."};
    card("##calibration");
    if (fold(tr("Калибровка изображения", "Image calibration"), ico_calibrate)) {
        for (int group = 0; group < 2; ++group) {
            card(group ? "##light" : "##color");
            if (fold(group ? tr("Свет", "Light") : tr("Цвет", "Color"), group ? ico_toneLight : ico_toneColor)) {
                for (int i = 0; i < CODBOD_DISPLAY_OPTIONS; i++) {
                    if ((i >= 3 && i <= 5) == bool(group))
                        continue;
                    const auto &o = codbod_display_options[i];
                    number(tr(names[i], o.label), o.key, o.neutral, o.low, o.high, i == 2 ? 100 : 1,
                           i < 2 ? 100 : 0, -1, tr(help[i], o.help));
                }
            }
            end_card();
        }
    }
    end_card();
    card("##monitor");
    if (fold(tr("Мониторинг", "Monitoring"), ico_gfxMonitor, false)) {
        const char *modes[] = {tr("Выкл.", "Off"),         "FPS",
                               tr("Подробно", "Detailed"), tr("Ритм кадров", "Frame pacing"),
                               tr("Система", "System"),    tr("Компактный", "Compact")};
        float gap = ImGui::GetStyle().ItemSpacing.x;
        int cols = ImGui::GetContentRegionAvail().x > 27 * em() ? 3 : 2;
        float width = (ImGui::GetContentRegionAvail().x - (cols - 1) * gap) / cols;
        for (int i = 0; i < 6; i++) {
            if (i % cols)
                ImGui::SameLine();
            if (button(modes[i], white, width, metrics_osd_level() == i)) {
                metrics_osd_set(i);
                put_number("osd", i, 0);
            }
        }
        number(tr("Размер", "Size"), "codbod_osd_size", 100, 75, 150);
        number(tr("По горизонтали", "Horizontal position"), "codbod_osd_x", 0, 0, 10000, .01f);
        number(tr("По вертикали", "Vertical position"), "codbod_osd_y", 0, 0, 10000, .01f);
    }
    end_card();
}
static bool switch_row(const char *label, const char *detail, bool on) {
    auto *d = ImGui::GetWindowDrawList();
    float e = em(), w = ImGui::GetContentRegionAvail().x, tw = std::max(5 * e, w - 6 * e);
    auto p = ImGui::GetCursorScreenPos();
    float th = ImGui::CalcTextSize(label, nullptr, false, tw).y;
    float h = std::max(
        3 * e, th + 1.15f * e + (detail ? .35f * e + ImGui::CalcTextSize(detail, nullptr, false, tw).y : 0));
    ImGui::PushID(label);
    bool hit = ImGui::InvisibleButton("##switch", {w, h}, ImGuiButtonFlags_EnableNav);
    float mix = transition(ImGui::GetID("##toggle-motion"), hit ? !on : on, .21f, on);
    ImGui::PopID();
    d->AddRectFilled(p, {p.x + w, p.y + h}, ImGui::GetColorU32(IM_COL32(37, 38, 42, 249)), .52f * e);
    d->AddRect(p, {p.x + w, p.y + h},
               ImGui::IsItemHovered() || ImGui::IsItemFocused()
                   ? color(orange)
                   : ImGui::GetColorU32(IM_COL32(63, 64, 69, 255)),
               .52f * e);
    d->AddText(ImGui::GetFont(), e, {p.x + .75f * e, p.y + (detail ? .5f * e : (h - th) * .5f)}, color(white),
               label, nullptr, tw);
    if (detail)
        d->AddText(ImGui::GetFont(), e, {p.x + .75f * e, p.y + th + .85f * e},
                   ImGui::GetColorU32(IM_COL32(185, 186, 191, 255)), detail, nullptr, tw);
    float x = p.x + w - 4 * e, y = p.y + h * .5f;
    d->AddRectFilled({x, y - .86f * e}, {x + 3.1f * e, y + .86f * e},
                     color({.373f + .61f * mix, .376f + .059f * mix, .392f - .388f * mix, 1}), e);
    d->AddCircleFilled({x + (.86f + 1.38f * mix) * e, y}, .65f * e,
                       color({.95f - .825f * mix, .95f - .864f * mix, .96f - .913f * mix, 1}));
    return hit;
}
static void flag(const char *title, const char *key, int def) {
    bool v = settings_int(key, def) != 0;
    if (switch_row(title, nullptr, v))
        put_number(key, !v, def);
}

static int source;
extern "C" const char *window_custom_device(void);
static bool custom_device() {
    char b[20];
    return !strcmp(settings_str("input_mode", "auto", b, sizeof b), "pad") &&
           !strcmp(settings_str("padbind_cascade_device", "standard", b, sizeof b), "custom");
}
static int connected_family();
static const char *controller_label(int family, bool compact = false) {
    switch (family) {
    case 1: return compact ? "Gaming Station" : "Gaming Station Controller";
    case 2: return compact ? "Play Box" : "Play Box Controller";
    case 3: return compact ? "Portable Console" : "Portable Console Controller";
    default: return tr("Геймпад", "Gamepad");
    }
}
static const ImVec4 device_colors[] = {white, {.41f, .75f, 1, 1}, green, red};
static const char *device(bool compact = false, int *tint = nullptr) {
    const bool custom = custom_device();
    if (tint) *tint = 0;
    if (!custom && window_kbm_active())
        return tr("Клавиатура и мышь", "Keyboard and mouse");
    if (!mosaic_pad && !(custom && window_custom_device()))
        return tr("Геймпад не подключён", "No controller connected");
    char layout[24];
    settings_str(custom ? "padbind_cascade_custom_layout" : "padbind_cascade_layout",
                 custom ? "playstation" : "auto", layout, sizeof layout);
    const int family = !strcmp(layout,"playstation") ? 1 : !strcmp(layout,"xbox") ? 2 :
                       !strcmp(layout,"nintendo") ? 3 : connected_family();
    if (tint) *tint = family;
    return controller_label(family, compact);
}
// Use one stable button ID so Auto switching never steals controller focus.
static bool device_button(const char *id, const char *label, bool keyboard, float width, bool active) {
    float e = em();
    auto p = ImGui::GetCursorScreenPos();
    bool clicked = button(id, white, width, active);
    auto *d = ImGui::GetWindowDrawList();
    float text = ImGui::CalcTextSize(label).x;
    float right = !strcmp(id, "##picker") || active ? 1.65f * e : .35f * e;
    float start = p.x + .52f * e;
    if (active) {
        ImVec2 m(p.x + width - e, p.y + 1.075f * e);
        d->AddLine({m.x - .36f * e, m.y}, {m.x - .10f * e, m.y + .24f * e}, color(orange), 1.6f);
        d->AddLine({m.x - .10f * e, m.y + .24f * e}, {m.x + .38f * e, m.y - .26f * e}, color(orange), 1.6f);
    }
    glyph(d, keyboard ? ico_controls : ico_game, {start + .72f * e, p.y + 1.075f * e}, 1.53f * e,
          color(orange));
    d->PushClipRect(p, {p.x + width - right, p.y + 2.15f * e}, true);
    const float room = width - right - 2.37f * e;
    const float size = ImGui::GetFontSize() * std::clamp(room / std::max(1.f, text), .78f, 1.f);
    d->AddText(ImGui::GetFont(), size, {start + 1.85f * e, p.y + 1.075f * e - size * .5f}, color(white), label);
    d->PopClipRect();
    if (text > room && ImGui::IsItemHovered())
        ImGui::SetTooltip("%s", label);
    return clicked;
}
static int focus_group = -1;
static void view(bool rear) {
    static ImFontAtlasRectId rect = ImFontAtlasRectId_Invalid;
    ImFontAtlasRect r;
    if (!atlas_image(rect, r, device_png, sizeof device_png, 448, 408))
        return;
    float w = ImGui::GetContentRegionAvail().x, scale = w / 448.f;
    float v = (r.uv1.y - r.uv0.y) * .5f;
    auto p = ImGui::GetCursorScreenPos();
    ImGui::Image(ImGui::GetIO().Fonts->TexRef, {w, 204 * scale}, {r.uv0.x, r.uv0.y + rear * v},
                 {r.uv1.x, r.uv0.y + (rear + 1) * v});
    if (!ImGui::IsItemHovered())
        return;
    for (const auto &z : zones) {
        if (rear != (!strcmp(z.part, "rear")))
            continue;
        ImVec2 a(p.x + scale * z.x, p.y + scale * z.y), b(a.x + scale * z.w, a.y + scale * z.h);
        if (!ImGui::IsMouseHoveringRect(a, b))
            continue;
        ImGui::GetWindowDrawList()->AddRectFilled(a, b, color(orange, .52f), em() * .3f);
        int group = rear                            ? 0
                    : !strcmp(z.part, "front")      ? 4
                    : !strcmp(z.part, "leftstick")  ? 3
                    : !strcmp(z.part, "rightstick") ? 5
                                                    : 6;
        for (int i = 0; i < 12; ++i)
            if (!strcmp(z.part, cascade_actions[i]))
                group = i < 4 ? 1 : i < 6 ? 0 : i < 8 ? 6 : 2;
        if (ImGui::IsMouseClicked(0))
            focus_group = group;
        break;
    }
}
// Bindings set by the launcher override the engine's keyboard and SDL pad defaults.
static const char *effective_input(int i, char *inherited) {
    // Match Cascade's context bindings before falling back to native defaults.
    if (i == CAS_INTERACT || (!source && i == CAS_BREATH)) {
        i = i == CAS_INTERACT ? PBA_SQUARE : CAS_SPRINT;
        char key[96];
        cascade_key(key, sizeof key, source, i);
        if (strcmp(settings_str(key, "none", inherited, 96), "none"))
            return inherited;
    }
    if (source == 1 && i >= CAS_DIR && i < CAS_SPRINT) {
        static const char *axes[] = {"axis0-", "axis0+", "axis1-", "axis1+",
                                     "axis2-", "axis2+", "axis3-", "axis3+"};
        return axes[i - CAS_DIR];
    }
    if (source == 1 && i < PBA_N)
        return pb_input_name(window_pad_input(i));
    if (source == 1 && i == CAS_BREATH)
        return "rightstick";
    if (source)
        return "";
    if (i == PBA_L || i == PBA_R) {
        char button[16];
        settings_str(i == PBA_L ? CODBOD_MOUSE_AIM_KEY : CODBOD_MOUSE_FIRE_KEY, i == PBA_L ? "right" : "left",
                     button, sizeof button);
        const char *buttons[] = {"left", "middle", "right", "x1", "x2"};
        for (int k = 0; k < 5; k++)
            if (!strcmp(buttons[k], button)) {
                snprintf(inherited, 96, "mouse%d", k + 1);
                return inherited;
            }
    }
    if (i < 12)
        return window_kb_key_name(i + 4);
    if (i >= 21 && i <= 24) {
        const int idx[] = {2, 3, 0, 1};
        return window_kb_key_name(idx[i - 21]);
    }
    if (i == CAS_BREATH || i == CAS_SPRINT)
        return window_kb_key_name(16);
    if (i == CAS_PRONE)
        return "Z";
    if (i >= 25 && i <= 28)
        return "mouse";
    return "";
}
static const char *assigned_cap(const char *v, int family, char *buf, int device_source = -1) {
    if (!v || !*v)
        return "";
    if (device_source < 0 ? source : device_source) {
        if (!strcmp(v, "guide")) return "home";
        if (!strcmp(v, "misc1")) return "capture";
        static const char *const pad[][3] = {{"cross", "face:A", "face:B"},
                                             {"circle", "face:B", "face:A"},
                                             {"square", "face:X", "face:Y"},
                                             {"triangle", "face:Y", "face:X"},
                                             {"shoulder:SHARE", "view", "shoulder:-"},
                                             {"home", "home", "home"},
                                             {"shoulder:START", "menu", "shoulder:+"},
                                             {"stick:L3", "stick:L3", "stick:L3"},
                                             {"stick:R3", "stick:R3", "stick:R3"},
                                             {"shoulder:L1", "shoulder:LB", "shoulder:L"},
                                             {"shoulder:R1", "shoulder:RB", "shoulder:R"},
                                             {"up", "up", "up"},
                                             {"down", "down", "down"},
                                             {"left", "left", "left"},
                                             {"right", "right", "right"}};
        int id = pb_input_parse(v);
        if (id == -2) id = SDL_GetGamepadButtonFromString(v);
        if (id >= 0 && id < 15)
            return pad[id][family - 1];
        if (id == PBI_LTRIG)
            return family == 1 ? "shoulder:L2" : family == 2 ? "shoulder:LT" : "shoulder:ZL";
        if (id == PBI_RTRIG)
            return family == 1 ? "shoulder:R2" : family == 2 ? "shoulder:RT" : "shoulder:ZR";
        if (id == 20)
            return "touch";
        if ((id >= 16 && id <= 19) || (id >= 21 && id <= 25)) {
            snprintf(buf, 96, "key:%c%d", id < 20 ? 'P' : 'M', id < 20 ? id-15 : id-19);
            return buf;
        }
        if (!strncmp(v, "axis", 4))
            return v[4] < '2' ? "stick:LS" : "stick:RS";
        return "";
    }
    static const char *const aliases[][2] = {{"wheel", "mouse-wheel-both"},
                                             {"mouse", "mouse-move"},
                                             {"mouse1", "mouse-left"},
                                             {"mouse2", "mouse-middle"},
                                             {"mouse3", "mouse-right"},
                                             {"mouse4", "mouse-x1"},
                                             {"mouse5", "mouse-x2"},
                                             {"Left Ctrl", "key:LCTRL"},
                                             {"Right Ctrl", "key:RCTRL"},
                                             {"Left Shift", "key:LSHIFT"},
                                             {"Right Shift", "key:RSHIFT"},
                                             {"Left Alt", "key:LALT"},
                                             {"Right Alt", "key:RALT"},
                                             {"Return", "key:ENTER"},
                                             {"Backspace", "key:BKSP"},
                                             {"Delete", "key:DEL"},
                                             {"Insert", "key:INS"},
                                             {"Escape", "key:ESC"},
                                             {"Up", "up"},
                                             {"Down", "down"},
                                             {"Left", "left"},
                                             {"Right", "right"}};
    for (auto &a : aliases)
        if (!strcasecmp(v, a[0]))
            return a[1];
    snprintf(buf, 96, "key:%s", v);
    return buf;
}
static bool draw_cap(const char *name, ImVec2 center, float size, bool original, ImDrawList *draw = nullptr,
                     float alpha = 1) {
    if (!name || !*name)
        return false;
    if (!original && !strncmp(name, "key:", 4)) {
        const char *face = name + 4;
        if (!strcasecmp(face,"LSHIFT")) face = "LSHFT";
        if (!strcasecmp(face,"RSHIFT")) face = "RSHFT";
        auto *d = draw ? draw : ImGui::GetWindowDrawList();
        auto *font = ImGui::GetFont();
        // Fit function keys by their visible ink, keeping one baseline and equal gaps.
        if (face[0] == 'F' && face[1] >= '1' && face[1] <= '9' &&
            (!face[2] || (face[2] >= '0' && face[2] <= '9' && !face[3]))) {
            const float em = roundf(size * (face[2] ? .61f : .68f));
            auto *baked = font->GetFontBaked(em);
            float left[3], advance[3], width = 0, top = em, bottom = 0;
            const float gap = std::max(1.f, roundf(size * .05f));
            for (int i = 0; face[i]; ++i) {
                auto *glyph = baked->FindGlyph(face[i]);
                left[i] = glyph->X0;
                advance[i] = glyph->X1 - glyph->X0 + gap;
                width += advance[i];
                top = std::min(top, glyph->Y0);
                bottom = std::max(bottom, glyph->Y1);
            }
            width -= gap;
            const float w = roundf(std::max(size * 1.12f, width + .31f * size)), h = roundf(size * .94f);
            ImVec2 p(roundf(center.x - w/2), roundf(center.y - h/2));
            d->AddRectFilled(p, {p.x+w,p.y+h}, color({.72f,.804f,.855f,1},alpha), h*.19f);
            float x = p.x + roundf((w-width)/2), y = p.y + roundf((h-top-bottom)/2);
            for (int i = 0; face[i]; ++i) {
                font->RenderChar(d, em, {x-left[i],y}, color({.094f,.13f,.157f,1},alpha), face[i]);
                x += advance[i];
            }
            return true;
        }
        float fs = roundf(size * .58f);
        float text = font->CalcTextSizeA(fs, FLT_MAX, 0, face).x;
        if (text > size * 1.65f) fs *= size * 1.65f / text;
        auto dims = font->CalcTextSizeA(fs, FLT_MAX, 0, face);
        float w = roundf(std::max(size, dims.x + .33f * size)), h = roundf(size * .88f);
        ImVec2 p(roundf(center.x - w*.5f), roundf(center.y - h*.5f));
        d->AddRectFilled(p, {p.x+w,p.y+h}, color({.72f,.804f,.855f,1},alpha), h*.19f);
        d->AddText(font,fs,{roundf(center.x-dims.x*.5f),roundf(center.y-dims.y*.5f)},
                   color({.094f,.13f,.157f,1},alpha),face);
        return true;
    }
    struct CachedCap {
        ImFontAtlasRectId rect = ImFontAtlasRectId_Invalid;
    };
    static CachedCap cache[IM_ARRAYSIZE(cap_images)];
    for (int i = 0; i < IM_ARRAYSIZE(cap_images); ++i) {
        const auto &cap = cap_images[i];
        if (cap.offset < 0 || cap.length <= 0 || size_t(cap.offset) + size_t(cap.length) > sizeof(caps_png)) continue;
        if (strcasecmp(name, cap.name))
            continue;
        ImFontAtlasRect r;
        if (!atlas_image(cache[i].rect, r, caps_png + cap.offset, cap.length, cap.w, cap.h))
            return false;
        // Keep the source aspect ratio and align all four edges to physical pixels.
        float scale = std::min(size / cap.h, 1.5f * size / cap.w);
        float w = roundf(cap.w * scale), h = roundf(cap.h * scale);
        // Original bindings are anchored to the edge of the adjacent key.
        ImVec2 p(roundf(center.x - (original ? w : w * .5f)), roundf(center.y - h * .5f));
        (draw ? draw : ImGui::GetWindowDrawList())
            ->AddImage(ImGui::GetIO().Fonts->TexRef, p, {p.x + w, p.y + h}, r.uv0, r.uv1,
                       ImGui::GetColorU32(original ? IM_COL32(190, 190, 190, 200) : IM_COL32_WHITE, alpha));
        return true;
    }
    return false;
}
static int connected_family() {
    if (!mosaic_pad)
        return 0;
    switch (SDL_GetGamepadType(mosaic_pad)) {
    case SDL_GAMEPAD_TYPE_PS3:
    case SDL_GAMEPAD_TYPE_PS4:
    case SDL_GAMEPAD_TYPE_PS5:
        return 1;
    case SDL_GAMEPAD_TYPE_XBOX360:
    case SDL_GAMEPAD_TYPE_XBOXONE:
        return 2;
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR:
        return 3;
    default:
        return 0;
    }
}
static void capabilities(ImVec4 tint) {
    if (!mosaic_pad)
        return;
    const auto connection = SDL_GetGamepadConnectionState(mosaic_pad);
    const int link = connection == SDL_JOYSTICK_CONNECTION_WIRED      ? ico_pad_wired
                     : connection == SDL_JOYSTICK_CONNECTION_WIRELESS ? ico_pad_wireless
                                                                      : ico_pad_unknown;
    const bool rumble = SDL_GetBooleanProperty(SDL_GetGamepadProperties(mosaic_pad),
                                               SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN, false);
    const bool gyro = SDL_GamepadHasSensor(mosaic_pad, SDL_SENSOR_GYRO);
    float e = em();
    for (int i = 0; i < 3; i++) {
        ImGui::SameLine();
        auto p = ImGui::GetCursorScreenPos();
        p.y += .27f * e;
        ImGui::Dummy({1.6f * e, 1.9f * e});
        auto *d = ImGui::GetWindowDrawList();
        bool available = i == 0 ? link != ico_pad_unknown : i == 1 ? rumble : gyro;
        auto c = available ? tint : white;
        d->AddRectFilled(p, {p.x + 1.6f * e, p.y + 1.6f * e}, color(c, .08f), .32f * e);
        d->AddRect(p, {p.x + 1.6f * e, p.y + 1.6f * e}, color(c, .7f), .32f * e);
        glyph(d,
              i == 0   ? link
              : i == 1 ? ico_pad_rumble
                       : ico_pad_gyro,
              {p.x + .8f * e, p.y + .8f * e}, 1.06f * e, color(white));
        if (i && !available)
            d->AddLine({p.x + .26f * e, p.y + 1.34f * e}, {p.x + 1.34f * e, p.y + .26f * e}, color(white),
                       1.5f);
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip(
                "%s",
                i == 0 ? (link == ico_pad_wired      ? tr("Проводное подключение", "Wired")
                          : link == ico_pad_wireless ? tr("Беспроводное подключение", "Wireless")
                                                     : tr("Тип подключения неизвестен", "Unknown connection"))
                : i == 1 ? (rumble ? tr("Вибрация", "Vibration") : tr("Без вибрации", "No vibration"))
                         : (gyro ? tr("Гироскоп", "Gyroscope") : tr("Без гироскопа", "No gyroscope")));
    }
}
static void controls() {
    char b[64];
    const char *mode = settings_str("input_mode", "kbm", b, sizeof b);
    int active = !strcmp(mode, "auto") ? 0 : !strcmp(mode, "kbm") ? 1 : 3;
    if (active == 3) {
        char custom[32];
        if (strcmp(settings_str("padbind_cascade_device", "standard", custom, sizeof custom), "custom"))
            active = 2;
    }
    const bool autoKeyboard = !active ? window_kbm_active() : !connected_family();
    const char *keyboardLabel = tr("Клавиатура и мышь", "Keyboard and mouse");
    const char *padLabel = tr("Геймпад", "Gamepad");
    const std::string automatic = std::string(tr("Авто", "Auto")) + " (" +
                                  (autoKeyboard ? keyboardLabel : padLabel) + ")";
    const char *options[] = {automatic.c_str(), keyboardLabel, padLabel, tr("Кастомное устройство", "Custom device")};
    card("##sources");
    float available = ImGui::GetContentRegionAvail().x;
    float gap = ImGui::GetStyle().ItemSpacing.x;
    const char *inputTitle = tr("Устройство ввода", "Input device");
    float col = std::min(available * .54f, std::max(ImGui::CalcTextSize(inputTitle).x + gap,
                                                  ImGui::CalcTextSize(options[active]).x + 4.3f * em()));
    auto origin = ImGui::GetCursorPosX();
    ImGui::TextDisabled("%s", inputTitle);
    ImGui::SameLine(origin + col + gap);
    ImGui::TextDisabled("%s", tr("Раскладка геймпада", "Controller layout"));
    const char *caption = options[active];
    auto corner = ImGui::GetCursorScreenPos();
    if (device_button("##picker", caption, active == 1 || (!active && autoKeyboard), col, false))
        ImGui::OpenPopup("##input-options");
    glyph(ImGui::GetWindowDrawList(), ico_down, {corner.x + col - .78f * em(), corner.y + 1.07f * em()},
          .88f * em(), color(orange));
    if (picker("##input-options", corner)) {
        float width = col;
        for (auto option : options)
            width = std::max(width, ImGui::CalcTextSize(option).x + 4.3f * em());
        for (int i = 0; i < 4; i++) {
            ImGui::PushID(i);
            bool clicked = device_button("##input", options[i], i == 1 || (!i && autoKeyboard), width, i == active);
            ImGui::PopID();
            if (clicked) {
                put_string("input_mode", i == 0 ? "auto" : i == 1 ? "kbm" : "pad", "auto");
                put_string("padbind_cascade_device", i == 3 ? "custom" : "standard", "standard");
                if (i != 1) {
                    const bool custom = i == 3;
                    for (int dz = 0; dz < 2; dz++) {
                        const char *per =
                            custom ? (dz ? "padbind_cascade_custom_deadzone"
                                         : "padbind_cascade_custom_touch_speed")
                                   : (dz ? "padbind_cascade_deadzone" : "padbind_cascade_touch_speed");
                        char value[32];
                        const char *raw = settings_str(per, "inherit", value, sizeof value);
                        if (strcmp(raw, "inherit") && cascade_accepts(per, raw))
                            put_string(dz ? "stick_deadzone" : "touch_cursor_speed", raw, dz ? "0" : "1");
                    }
                }
                dirty = true;
                active = i;
                ImGui::CloseCurrentPopup();
                mosaic_binding = -1;
            }
        }
        end_picker();
    }
    ImGui::SameLine(origin + col + gap);
    static int editing = window_kbm_active() ? 0 : 1;
    if (active)
        editing = active - 1;
    else if (mosaic_binding < 0)
        editing = window_kbm_active() ? 0 : 1;
    if (source != editing)
        mosaic_binding = -1;
    source = editing;
    int family = connected_family();
    {
        char current[24];
        const char *key = source == 2 ? "padbind_cascade_custom_layout" : "padbind_cascade_layout";
        settings_str(key, source == 2 ? "playstation" : "auto", current, sizeof current);
        const char *kinds[] = {"auto", "playstation", "xbox", "nintendo"};
        const char *names[] = {tr("Авто", "Auto"), "Gaming Station", "Play Box", "Portable Console"};
        const auto &colors = device_colors;
        int chosen = 0;
        for (int i = 1; i < 4; i++)
            if (!strcmp(current, kinds[i]))
                chosen = i;
        if (chosen)
            family = chosen;
        int layout = family;
        if (!family)
            family = 1;
        float lw = std::min(available - col - gap, ImGui::CalcTextSize(names[layout]).x + 1.5f * em());
        auto layoutPos = ImGui::GetCursorScreenPos();
        if (button(names[layout], colors[layout], lw))
            ImGui::OpenPopup("##layout");
        if (ImGui::IsItemHovered() && !chosen)
            ImGui::SetTooltip("%s", tr("Автоопределение", "Automatic detection"));
        if (mosaic_pad) {
            float rest = available - col - lw - 2 * gap;
            const char *desc = controller_label(layout);
            if (desc) {
                if (rest > ImGui::CalcTextSize(desc).x + 7.8f * em())
                    ImGui::SameLine();
                else
                    rest = available;
                ImGui::AlignTextToFramePadding();
                ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + rest - 6.7f * em());
                ImGui::TextWrapped("— %s", desc);
                ImGui::PopTextWrapPos();
            }
            if (rest < 5.9f * em()) {
                ImGui::Dummy({.01f, 1.95f * em()});
            }
            capabilities(colors[layout]);
        }
        if (picker("##layout", layoutPos)) {
            for (int i = source == 2 ? 1 : 0; i < 4; i++) {
                if (button(names[i], colors[i], 14 * em(), i == chosen)) {
                    put_string(key, kinds[i], source == 2 ? "playstation" : "auto");
                    ImGui::CloseCurrentPopup();
                }
            }
            end_picker();
        }
    }
    end_card();
    auto shortcut = [&]() {
        card("##shortcut");
        if (fold(tr("Кнопка закрытия и открытия оверлея","Overlay toggle button"), ico_overlayKey)) {
            char value[96], buf[96];
            settings_str(cascade_overlay_keys[source], cascade_overlay_defaults[source], value, sizeof value);
            auto pos = ImGui::GetCursorScreenPos();
            float w = ImGui::GetContentRegionAvail().x, e = em();
            bool capturing = overlay_capturing_shortcut();
            float reset = 2.25f * e;
            if (button("##choose",white,w-reset-ImGui::GetStyle().ItemSpacing.x,capturing)) {
                captured_source = source;
                mosaic_binding = capturing ? -1 : shortcut_binding;
            }
            auto *d = ImGui::GetWindowDrawList();
            const char *label = capturing ? tr("Нажмите кнопку…","Press a button…") :
                tr("Открыть / закрыть","Open / close");
            float fs = std::min(e, e * (w-reset-4.5f*e)/std::max(1.f,ImGui::CalcTextSize(label).x));
            d->AddText(ImGui::GetFont(), fs, {pos.x+.45f*e,pos.y+1.075f*e-fs*.5f}, color(white), label);
            ImVec2 mid(ImGui::GetItemRectMax().x-1.6f*e,pos.y+1.075f*e);
            if (!capturing && !draw_cap(assigned_cap(value, family ? family : 1, buf),mid,1.46f*e,false)) {
                snprintf(buf,sizeof buf,"key:%s",value);
                draw_cap(buf,mid,1.46f*e,false);
            }
            ImGui::SameLine();
            if (button("##shortcut-reset",red,reset)) {
                mosaic_binding = -1;
                put_string(cascade_overlay_keys[source],cascade_overlay_defaults[source],"");
                window_reload_shortcut();
            }
            glyph(d,ico_reset,{ImGui::GetItemRectMin().x+reset*.5f,pos.y+1.075f*e},1.24f*e,color(red));
        }
        end_card();
    };
    const bool triple = ImGui::GetContentRegionAvail().x >= 641.f;
    if (triple)
        ImGui::PushFont(nullptr, roundf(std::min(em() * .91f, ImGui::GetContentRegionAvail().x / 51.f)));
    const char *groups[] = {tr("Прицеливание и стрельба", "Aim and fire"),
                            tr("Кнопки", "Buttons"),
                            tr("Крестовина", "D-pad"),
                            tr("Движение", "Movement"),
                            tr("Действия на экране", "Screen actions"),
                            tr("Камера", "Camera"),
                            tr("Меню", "Menu")};
    const int actions[][9] = {
        {4, 5, 31, -1},           {3, 2, 30, 1, 0, 32, -1}, {8, 10, 11, 9, -1}, {23, 21, 22, 24, 29, 14, -1},
        {17, 16, 18, 20, 19, -1}, {25, 26, 27, 28, 15, -1}, {7, 6, 12, 13, -1}};
    auto binds = [&](int group) {
        ImGui::PushID(group);
        card("##assign");
        if (focus_group == group)
            ImGui::GetStateStorage()->SetBool(ImGui::GetID(groups[group]), true);
        static constexpr Icon groupIcons[] = {ico_aim, ico_face, ico_dpad, ico_move, ico_touch, ico_camera, ico_menu};
        static_assert(sizeof(groupIcons) / sizeof(*groupIcons) == sizeof(groups) / sizeof(*groups));
        if (fold(groups[group], groupIcons[group])) {
            for (int i : actions[group]) {
                if (i < 0)
                    break;
                if ((source && (i == CAS_PRONE || i == CAS_SPRINT)) || (i >= PBA_L2 && i <= PBA_R3) ||
                    (!source && i == PBA_DOWN))
                    continue;
                const int action = source && i == CAS_THROWBACK ? CAS_LETHAL : i;
                char key[96], value[96];
                cascade_key(key, sizeof key, source, action);
                const char *shown = settings_str(key, "none", value, sizeof value);
                bool standard = !strcmp(shown, "none");
                if (standard)
                    shown = effective_input(action, value);
                if (!shown || !*shown || !strcmp(shown, "none") || !strcmp(shown, "disabled"))
                    shown = "—";
                ImGui::PushID(i);
                const char *const titles[] = {"Прыжок",
                                              "Смена стойки",
                                              "Перезарядка (нажатие)",
                                              "Смена оружия",
                                              "Прицеливание",
                                              "Выстрел",
                                              "Пауза",
                                              "Выбор",
                                              "Вверх",
                                              "Вниз",
                                              "Влево",
                                              "Вправо",
                                              "L2",
                                              "R2",
                                              "L3",
                                              "R3",
                                              "Бросить тактическую гранату",
                                              "Бросить боевую гранату",
                                              "Ударить ножом",
                                              "Активировать серию убийств",
                                              "Отбросить гранату по подсказке",
                                              "Шаг влево",
                                              "Шаг вправо",
                                              "Вперёд",
                                              "Назад",
                                              "Взгляд влево",
                                              "Взгляд вправо",
                                              "Взгляд вверх",
                                              "Взгляд вниз",
                                              "Бег",
                                              "Взаимодействие (удержание)",
                                              "Задержка дыхания (нажатие в прицеле)",
                                              "Лечь"};

                static const char *const vita[] = {"cross",
                                                   "circle",
                                                   "square",
                                                   "triangle",
                                                   "shoulder:L",
                                                   "shoulder:R",
                                                   "shoulder:START",
                                                   "shoulder:SELECT",
                                                   "up",
                                                   "down",
                                                   "left",
                                                   "right",
                                                   "touch",
                                                   "touch",
                                                   "stick:LS",
                                                   "stick:RS",
                                                   "",
                                                   "",
                                                   "",
                                                   "",
                                                   "",
                                                   "stick:LS",
                                                   "stick:LS",
                                                   "stick:LS",
                                                   "stick:LS",
                                                   "stick:RS",
                                                   "stick:RS",
                                                   "stick:RS",
                                                   "stick:RS",
                                                   "down",
                                                   "square",
                                                   "touch",
                                                   "circle"};
                float row = ImGui::GetContentRegionAvail().x, e = em();
                auto p = ImGui::GetCursorScreenPos();
                auto *d = ImGui::GetWindowDrawList();
                const char *label = ru() ? (i == 31 && !source ? "Задержка дыхания (удержание в прицеле)" : titles[i]) : mosaic_action_label(i, source != 0);
                float left = group == 4 ? 2.36f * e : .4f * e;
                // Reserve the full keycap (including LSHFT) before wrapping the action.
                char buf[96];
                const char *capName = assigned_cap(shown, family, buf);
                const bool wideKey = !strncmp(capName, "key:", 4) && strlen(capName + 4) > 2;
                const float halfCap = (wideKey ? 1.62f : 1.22f) * e;
                const float assignedX = p.x + row - .26f * e - halfCap;
                const float originalRight = assignedX - halfCap - roundf(.32f * e);
                float labelW = std::max(e, (group == 4 ? assignedX - halfCap : originalRight - 2.18f * e)
                                           - p.x - left - .32f * e);
                float fs = e * .95f;
                auto *font = ImGui::GetFont();
                float th = font->CalcTextSizeA(fs, FLT_MAX, labelW, label).y;
                float h = std::max(2.18f * e, th + .62f * e);
                bool hit = ImGui::InvisibleButton("##bind", {row, h}, ImGuiButtonFlags_EnableNav);
                bool hover = ImGui::IsItemHovered();
                if (hit) {
                    mosaic_binding = action;
                    captured_source = source;
                }
                if (!standard && ImGui::IsItemClicked(ImGuiMouseButton_Right))
                    ImGui::OpenPopup("##binding-actions");
                auto end = ImGui::GetItemRectMax();
                bool focus = mosaic_binding == action || hover || ImGui::IsItemFocused();
                float glow = transition(ImGui::GetID("##binding-glow"), focus, .19f);
                d->AddRectFilled(p, end, color({.16f+.045f*glow, .165f+.045f*glow, .18f+.045f*glow, 1}), .35f * e);
                d->AddRect(p, end, color(white, .13f), .35f * e);
                if (glow > 0) d->AddRect(p, end, color(orange, glow), .35f * e);
                float y = p.y + h * .5f;
                if (group == 4) {
                    static ImFontAtlasRectId rect = ImFontAtlasRectId_Invalid;
                    ImFontAtlasRect r;
                    if (atlas_image(rect, r, touch_png, sizeof touch_png, 200, 40)) {
                        float u = (r.uv1.x - r.uv0.x) * .2f;
                        d->AddRectFilled({p.x + .23f * e, y - .91f * e}, {p.x + 2.05f * e, y + .91f * e},
                                         color({.10f, .105f, .12f, 1}), .27f * e);
                        d->AddImage(ImGui::GetIO().Fonts->TexRef, {p.x + .29f * e, y - .85f * e},
                                    {p.x + 1.99f * e, y + .85f * e}, {r.uv0.x + (i - 16) * u, r.uv0.y},
                                    {r.uv0.x + (i - 15) * u, r.uv1.y});
                    }
                } else
                    draw_cap(vita[i], {originalRight, y}, 1.45f * e, true);
                d->AddText(font, fs, {p.x + left, y - th * .5f}, color(white), label, nullptr, labelW);
                ImVec2 mid(assignedX, y);
                d->AddRectFilled({mid.x - halfCap, y - .86f * e}, {mid.x + halfCap, y + .86f * e},
                                 color({.1f, .105f, .12f, 1}), .3f * e);
                if (mosaic_binding == action ||
                    !draw_cap(capName, mid, 1.55f * e, false)) {
                    const char *text = mosaic_binding == action ? "…" : shown;
                    float sz = std::min(e, e * 2.15f * e / std::max(1.f, ImGui::CalcTextSize(text).x));
                    float tw = font->CalcTextSizeA(sz, FLT_MAX, 0, text).x;
                    d->AddText(font, sz, {mid.x - tw * .5f, y - sz * .5f}, color(white), text);
                }
                if (!standard && ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal))
                    ImGui::SetTooltip("%s", tr("ПКМ — сбросить назначение", "Right-click to reset binding"));
                if (ImGui::BeginPopup("##binding-actions")) {
                    ImGui::BeginDisabled(standard);
                    if (button(tr("Сбросить назначение", "Reset binding"), red)) {
                        put_string(key, "none", "none");
                        mosaic_binding = -1;
                        ImGui::CloseCurrentPopup();
                    }
                    ImGui::EndDisabled();
                    ImGui::EndPopup();
                }
                ImGui::PopID();
            }
        }
        end_card();
        if (focus_group == group) {
            ImGui::SetScrollHereY(.1f);
            focus_group = -1;
        }
        ImGui::PopID();
    };
    if (triple) {
        ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, {.26f * em(), 0});
        if (!ImGui::BeginTable("##controller", 3)) {
            ImGui::PopStyleVar();
            ImGui::PopFont();
            return;
        }
        ImGui::TableSetupColumn("##actions", ImGuiTableColumnFlags_WidthStretch, 1.05f);
        ImGui::TableSetupColumn("##views", ImGuiTableColumnFlags_WidthStretch, 1.55f);
        ImGui::TableSetupColumn("##touch", ImGuiTableColumnFlags_WidthStretch, 1.1f);
        ImGui::TableNextColumn();
        binds(0);
        binds(1);
        binds(2);
        binds(3);
        ImGui::TableNextColumn();
    }
    auto diagrams = [&]() {
        for (int side = 0; side < 2; side++) {
            if (!triple)
                ImGui::TableNextColumn();
            card(side ? "##rear" : "##front");
            if (fold(side ? tr("Задняя сторона", "Rear view") : tr("Передняя сторона", "Front view"), side ? ico_rear : ico_front))
                view(side);
            end_card();
        }
    };
    if (triple)
        diagrams();
    else if (ImGui::BeginTable("##views", 2)) {
        diagrams();
        ImGui::EndTable();
    }
    if (!triple && ImGui::BeginTable("##mapping", 2)) {
        for (int i : {0, 4, 1, 2, 3, 5, 6}) {
            if (!source && i == 5)
                continue;
            ImGui::TableNextColumn();
            binds(i);
            if (i == 6) shortcut();
        }
        ImGui::EndTable();
    }
    card("##analog");
    if (fold(source ? tr("Стики", "Sticks") : tr("Мышь", "Mouse"), source ? ico_sticks : ico_mouse)) {

        if (source == 0) {
            number(tr("Чувствительность мыши", "Mouse sensitivity"), "mouse_sens", 1, .1f, 5, 100);
            flag(tr("Инверсия мыши", "Invert mouse"), "mouse_invert", 0);
        } else {
            number(tr("Мёртвая зона", "Stick deadzone"), "stick_deadzone", 0, 0, .5f, 100);
            number(tr("Обзор по горизонтали", "Horizontal look"), "codbod_gamepad_look_x", 1, .25f, 3, 100);
            number(tr("Обзор по вертикали", "Vertical look"), "codbod_gamepad_look_y", 1, .25f, 3, 100);
        }
    }
    end_card();
    if (triple) {
        ImGui::TableNextColumn();
        binds(4);
    }
    if (source) {
        card("##vibration");
        if (fold(tr("Вибрация", "Vibration"), ico_vibrate)) {
            flag(tr("Вибрация", "Vibration"), "codbod_gamepad_rumble", 1);
            number(tr("Сила вибрации", "Rumble strength"), "codbod_gamepad_rumble_strength", 85, 0, 100);
            if (mosaic_pad && button(tr("Проверить вибрацию", "Test vibration"), white)) {
                Uint16 v = (Uint16)(settings_int("codbod_gamepad_rumble_strength", 85) * 655.35);
                SDL_RumbleGamepad(mosaic_pad, v, v, 320);
            }
        }
        end_card();
        card("##cursor");
        if (fold(tr("Скорость курсора касания", "Touch cursor speed"), ico_cursor))
            number(tr("Скорость курсора", "Touch cursor speed"), "touch_cursor_speed", 1, .25f, 3, 100);
        end_card();
        card("##gyro");
        if (fold(tr("Гироскоп", "Gyroscope"), ico_gyro)) {
            flag(tr("Гироскоп", "Gyroscope"), "gyro", 1);
            number(tr("Чувствительность гироскопа", "Gyro sensitivity"), "gyro_sens", 1, .25f, 3, 100);
        }
        end_card();
    }
    if (triple) {
        if (source)
            binds(5);
        binds(6);
        shortcut();
        ImGui::EndTable();
        ImGui::PopStyleVar();
        ImGui::PopFont();
    }
}
struct Notice {
    int id = -1, grade = 0;
    char title[96] = {}, text[256] = {};
};
static Notice queue[36], current;
static int head, tail;
static std::atomic<bool> pending{false};

static std::mutex guard;
static std::atomic<int> overrides{-1};
static bool practice() {
    static const char *env = getenv("RECOMP_CODBOD_CHEAT_SESSION");
    return env && !strcmp(env, "1") && !base();
}
static int initial_mask() {
    const char *names[] = {"HEALTH",   "AMMO",          "TRACE",  "ONEHIT",   "GRENADES",
                           "TACTICAL", "QUIET_ENEMIES", "ALLIES", "PRECISION"};
    int mask = 0;
    for (int i = 0; i < 9; i++) {
        char k[96];
        snprintf(k, sizeof k, "RECOMP_CODBOD_CHEAT_%s", names[i]);
        const char *value = getenv(k);
        if (value && !strcmp(value, "1"))
            mask |= 1 << i;
    }
    return mask;
}
static void save_practice(int mask, int changed_bits) {
    static const char *keys[] = {
        "codbod_cheat_health",        "codbod_cheat_ammo",     nullptr,
        "codbod_cheat_onehit",        "codbod_cheat_grenades", "codbod_cheat_tactical",
        "codbod_cheat_quiet_enemies", "codbod_cheat_allies",   "codbod_cheat_precision"};
    for (int i = 0; i < IM_ARRAYSIZE(keys); i++)
        if (keys[i] && (changed_bits & (1 << i)))
            settings_set_own(keys[i], (mask & (1 << i)) ? "1" : "0");
    overrides.store(mask);
    mark_dirty();
}
static void cheats() {
    if (!practice()) {
        ImGui::TextWrapped("%s", base() ? tr("Для тренировочного режима требуется обновление игры 1.02.",
                                             "Practice requires game update 1.02.")
                                        : tr("Запустите тренировку из раздела «Читы» в лаунчере. Прогресс и "
                                             "трофеи тренировки хранятся отдельно.",
                                             "Start practice from Cheats in the launcher. Practice uses "
                                             "separate saves and trophies."));
    }
    static const struct {
        int bit;
        const char *name[2], *detail[2];
    } options[] = {
        {0,
         {"Invulnerability", "Неуязвимость"},
         {"Protects the player from damage in single-player.", "Защищает от любого урона в одиночной игре."}},
        {1,
         {"Infinite ammo for weapons and attachments", "Бесконечные патроны"},
         {"Prevents shots from consuming ammo.", "Патроны не расходуются при стрельбе."}},
        {3,
         {"One-hit kills", "Убийство с одного попадания"},
         {"Defeats enemies with one hit in single-player.", "Противник погибает от одного попадания."}},
        {4,
         {"Infinite frag grenades", "Бесконечные боевые гранаты"},
         {"Keeps your stock of frag grenades when thrown.", "Боевые гранаты не расходуются при броске."}},
        {5,
         {"Infinite tactical equipment", "Бесконечное тактическое снаряжение"},
         {"Keeps your stock of tactical grenades when thrown.",
          "Тактические гранаты не расходуются при броске."}},
        {8,
         {"No recoil or spread", "Стрельба без отдачи и разброса"},
         {"Shots stay on target from the hip and down sights.",
          "При стрельбе от бедра и в прицеле пули летят в одну точку."}},
        {6,
         {"Suppress enemy fire", "Подавить огонь противников"},
         {"Blocks supported hostile attacks and keeps enemies present for mission objectives.",
          "Блокирует поддерживаемые атаки. Противники остаются на карте для выполнения задач."}},
        {7,
         {"Invulnerable allies", "Бессмертие союзников"},
         {"Protects friendly actors in Operations.", "Защищает союзников в операциях."}},
    };
    if (!practice()) {
        ImGui::BeginDisabled();
        for (const auto &item : options)
            switch_row(tr(item.name[1], item.name[0]), tr(item.detail[1], item.detail[0]), false);
        ImGui::EndDisabled();
        return;
    }
    int mask = overrides.load();
    if (mask < 0) {
        // Viewing the tab must not publish overrides to the game.
        static const int launch_mask = initial_mask();
        mask = launch_mask;
    }
    card("##practice");
    {
        for (const auto &item : options) {
            int bit = 1 << item.bit;
            if (switch_row(tr(item.name[1], item.name[0]), tr(item.detail[1], item.detail[0]), mask & bit)) {
                mask ^= bit;
                save_practice(mask, bit);
            }
        }
    }
    end_card();
}
static float menu_right;
// Shortcuts handled by window.c (SDL keyboard and gamepad events).

static void menu_cap(ImDrawList *draw, ImVec2 center, float size, float alpha) {
    char key[96], value[96];
    const int mode = window_kbm_active() ? 0 : custom_device() ? 2 : 1;
    const int family = mode ? window_prompt_family() : 0;
    const char *v = mode ? settings_str(cascade_overlay_keys[mode],"guide",value,sizeof value) : window_overlay_key_label();
    if (mode == 2 && !strncmp(v, "button", 6)) {
        snprintf(key, sizeof key, "key:B%d", atoi(v + 6) + 1);
        draw_cap(key, center, size, false, draw, alpha);
        return;
    }
    const char *cap = assigned_cap(v, family ? family : 1, key, mode);
    if (!draw_cap(cap,center,size,false,draw,alpha)) {
        snprintf(key,sizeof key,"key:%s",v);
        draw_cap(key,center,size,false,draw,alpha);
    }
}
// Shared by the HUD and overlay passes of the same ImGui frame.
static ImVec4 monitorBounds;
static int monitorFrame = -1;
// The launcher Undo palette. Walk the same chamfered polygon for both timers.
static void prompt_frame(ImDrawList *d, ImVec2 p, ImVec2 end, float e, float amount, float a) {
    // One clockwise outline for fill, border and progress, starting at bottom center.
    const float r = std::min(.34f * e, .5f * std::min(end.x - p.x, end.y - p.y));
    const ImVec2 mid((p.x + end.x) * .5f, end.y);
    constexpr int steps = 8;
    constexpr int n = 1 + 4 * (steps + 1);
    ImVec2 v[n + 1];
    v[0] = v[n] = mid;
    const ImVec2 centers[] = {{p.x+r,end.y-r},{p.x+r,p.y+r},{end.x-r,p.y+r},{end.x-r,end.y-r}};
    // Rotate the same quarter circle to keep symmetric corners and tangent edges.
    static const auto arc = [] {
        std::array<ImVec2, steps+1> points{};
        for (int i = 0; i <= steps; ++i) {
            const float angle = (IM_PI * .5f * i) / steps;
            points[i] = {cosf(angle), sinf(angle)};
        }
        return points;
    }();
    int k = 1;
    for (auto center : centers) {
        const int corner = (k - 1) / (steps + 1);
        for (auto q : arc) {
            const float x = corner == 0 ? -q.y : corner == 1 ? -q.x : corner == 2 ? q.y : q.x;
            const float y = corner == 0 ? q.x : corner == 1 ? -q.y : corner == 2 ? -q.x : q.y;
            v[k++] = {center.x + x*r, center.y + y*r};
        }
    }
    d->AddConvexPolyFilled(v, n, color({41/255.f,42/255.f,47/255.f,1}, a));
    d->AddPolyline(v, n, color({1,1,1,1}, a * 41/255.f), ImDrawFlags_Closed, 1.f);
    if (amount <= 0) return;
    const auto ink = color({234/255.f,229/255.f,226/255.f,1}, a * .78f);
    const float stroke = std::max(1.5f, .105f * e);
    if (amount >= 1) {
        d->AddPolyline(v, n, ink, ImDrawFlags_Closed, stroke);
        return;
    }
    static const float arcLength = 8.f * steps * sinf(IM_PI / (4.f * steps));
    float left = amount * (2 * (end.x - p.x + end.y - p.y) - (8.f - arcLength) * r);
    d->PathLineTo(v[0]);
    for (int i = 1; i <= n; ++i) {
        const auto from = v[i-1], to = v[i];
        const float dx = to.x - from.x, dy = to.y - from.y;
        const float length = hypotf(dx, dy);
        if (length <= 0) continue;
        if (left <= length) {
            d->PathLineTo({from.x + dx * left / length, from.y + dy * left / length});
            break;
        }
        d->PathLineTo(to);
        left -= length;
    }
    d->PathStroke(ink, 0, stroke);
}

static constexpr float prompt_height = 2.56f;
static constexpr float prompt_inset = .86f + .64f + .64f; // left, gap, right
static ImVec2 prompt_panel(ImDrawList *d, ImVec2 p, const char *label, float e,
                           float keyWidth, float amount, float a) {
    auto *font = ImGui::GetFont();
    const auto text = font->CalcTextSizeA(e, FLT_MAX, 0, label);
    const float mid = p.y + prompt_height * e * .5f;
    const ImVec2 end(p.x + prompt_inset * e + text.x + keyWidth, p.y + prompt_height * e);
    prompt_frame(d, p, end, e, amount, a);
    d->AddText(font, e, {roundf(p.x + .86f * e), roundf(mid - text.y * .5f)}, color(white, a), label);
    return {end.x - .64f * e - keyWidth * .5f, mid};
}
static float shortcut_hint(double now) {
    static double began = -1;
    static bool done = false;
    static bool was_open = false;
    if (g_open) {
        was_open = true;
        return 0;
    }
    if (was_open) {
        was_open = false;
        began = now;
        done = false;
    }
    if (done)
        return 0;
    if (began < 0)
        began = now;
    float t = float(now - began);
    constexpr float duration = 3.f;
    if (t >= duration) {
        done = true;
        return 0;
    }
    float a = std::min(ease(t / .255f, .2f, .8f, .24f, 1), ease((duration - t) / .18f));
    float e = em(), screen = ImGui::GetIO().DisplaySize.x;
    const char *title = tr("Оверлей", "Overlay");
    float width = ImGui::CalcTextSize(title).x + (prompt_inset + 2.65f) * e;
    float height = prompt_height * e;
    ImVec2 p((screen - width) * .5f, (.85f - .45f * (1 - a)) * e);
    if (monitorFrame == ImGui::GetFrameCount()) {
        const auto &m = monitorBounds;
        const float gap = .5f * e;
        if (p.y + height + gap > m.y && p.x + width + gap > m.x && p.x < m.z + gap) {
            if (m.x >= width + 2 * gap)
                p.x = (m.x - width) * .5f;
            else if (screen - m.z >= width + 2 * gap)
                p.x = (screen + m.z - width) * .5f;
            else
                p.y = std::min(m.w + gap, ImGui::GetIO().DisplaySize.y - height - gap);
        }
    }
    auto *d = ImGui::GetForegroundDrawList();
    const auto key = prompt_panel(d, p, title, e, 2.65f * e, 1.f - t / duration, a);
    menu_cap(d, key, 1.32f * e, a);
    return p.y + height + .48f * e;
}
// Shared chamfer, neutral progress stroke and timing with the overlay shortcut.
static void input_notice(const char *label, bool keyboard, int family, float left, float a, float hintBottom) {
    const float e = em(), gap = .85f * e;
    const auto screen = ImGui::GetIO().DisplaySize;
    auto *font = ImGui::GetFont();
    const float available = std::max(e, screen.x - 5.3f * e);
    const auto text = font->CalcTextSizeA(e, FLT_MAX, available, label);
    const float w = text.x + 3.35f * e;
    const float h = std::max(prompt_height * e, text.y + .96f * e);
    ImVec2 p(roundf(screen.x - gap - w), roundf(gap - .45f * (1 - a) * e));
    if (g_open && p.x < menu_right) return;
    if (hintBottom > 0 && p.x < screen.x * .5f + 10 * e) p.y = hintBottom;
    if (monitorFrame == ImGui::GetFrameCount() && p.x < monitorBounds.z + gap &&
        p.y < monitorBounds.w + gap && p.y + h > monitorBounds.y)
        p.y = std::min(monitorBounds.w + .5f * e, screen.y - gap - h);
    auto *dl = ImGui::GetForegroundDrawList();
    const auto tint = color(device_colors[family], a);
    prompt_frame(dl, p, {p.x + w, p.y + h}, e, left, a);
    glyph(dl, keyboard ? ico_controls : ico_game, {p.x + 1.27f * e, p.y + h * .5f}, 1.46f * e, tint);
    dl->AddText(font, e, {roundf(p.x + 2.5f * e), roundf(p.y + (h - text.y) * .5f)},
                tint, label, nullptr, available);
}
static void notifications() {
    static int input_family;
    static bool keyboard;
    static double until = 0, start = 0;
    static char last[256] = {};
    static int prior = -1;
    const double now = ImGui::GetTime();
    float hintBottom = shortcut_hint(now);
    int kbm = window_kbm_active();
    // Poll names for hotplug without querying the device registry on every frame.
    static double next_check;
    if (prior != kbm || now >= next_check) {
        const bool initial = prior < 0;
        next_check = now + .2;
        int family;
        const char *name = device(false, &family);
        if ((!current.grade || now >= until) && (prior != kbm || strcmp(last, name))) {
            snprintf(last, sizeof last, "%s", name);
            prior = kbm;
            current = Notice{};
            input_family = family;
            keyboard = kbm && !custom_device();
            snprintf(current.text, sizeof current.text, "%s", name);
            start = now;
            until = now + 2.7;
            if (initial)
                until = now;
        }
    }
    if (pending.load(std::memory_order_acquire) && (!current.grade || now >= until)) {
        std::lock_guard<std::mutex> lock(guard);
        if (head != tail) {
            current = queue[head];
            head = (head + 1) % 36;
            start = now;
            until = now + 4;
            pending.store(head != tail, std::memory_order_release);
        }
    }
    if (now >= until)
        return;
    const float a =
        std::min(ease(float(now - start) / .255f, .2f, .8f, .24f, 1), ease(float(until - now) / .235f));
    if (!current.grade) {
        input_notice(current.text, keyboard, input_family, float((until - now) / (until - start)), a, hintBottom);
        return;
    }
    float e = em(), w = std::min(21.8f * e, ImGui::GetIO().DisplaySize.x * .92f);
    auto *dl = ImGui::GetForegroundDrawList();
    const auto c = ranks[current.grade];
    const float inset = 5.3f * e;
    const float space = w - inset - 4.1f * e;
    auto *font = ImGui::GetFont();
    float fs = 1.2f * e;
    auto measure = [&]() { return font->CalcTextSizeA(fs, FLT_MAX, space, current.text); };
    if (measure().y > fs * 1.1f)
        fs = 1.06f * e;
    float title = .9f * e;
    float lines = title + .32f * e + measure().y;
    float height = std::max(5.25f * e, lines + 1.25f * e);
    ImVec2 p(ImGui::GetIO().DisplaySize.x - w - e + e * (1 - a), e);
    if (hintBottom > 0 && p.x < ImGui::GetIO().DisplaySize.x * .5f + 10 * e)
        p.y = hintBottom;
    if (g_open && p.x < menu_right) {
        p.y = ImGui::GetIO().DisplaySize.y - height - e;
        if (ImGui::IsMouseHoveringRect(p, {p.x + w, p.y + height}, false))
            return;
    }
    ImVec2 end(p.x + w, p.y + height);
    dl->AddRectFilled(p, end, color({.12f, .13f, .15f, .98f}, a), .84f * e);
    dl->AddRect(p, end, color(c, a * .86f), .84f * e);
    dl->PushClipRect(p, end, true);
    float y = p.y + .5f * (height - lines);
    {
        menu_cap(dl, {end.x - 2.1f * e, p.y + height * .5f}, 1.32f * e, a);
        art(current.id, dl, {p.x + .5f * e, p.y + height * .5f - 2.1f * e}, 4.2f * e, a);
        // The trophy occupies the middle 24 pixels of its 32px atlas cell.
        unsigned int first = 0;
        ImTextCharFromUtf8(&first, current.text, nullptr);
        auto *glyph = font->GetFontBaked(fs)->FindGlyph((ImWchar)first);
        const float ink = floorf(p.x + inset) + (glyph ? glyph->X0 : 0.f);
        cup(dl, {ink + 1.06f * 1.34f * .375f * e, y + title * .5f}, 1.06f * e, color(c, a));
    }
    dl->AddText(font, title, {p.x + inset + 1.52f * e, y}, color(c, a),
                tr("Трофей получен", "Trophy earned"));
    dl->AddText(font, fs, {p.x + inset, y + title + .32f * e}, color(white, a), current.text, nullptr, space);
    dl->PopClipRect();
}
static void mark(ImVec2 p, float s) {
    // Geometry from assets/brand/reclassified-app-icon.svg, in its 256-unit viewBox.
    auto *draw = ImGui::GetWindowDrawList();
    const float scale = s / 256.f;
    auto point = [&](float x, float y) { return ImVec2(p.x+x*scale, p.y+y*scale); };
    auto rect = [&](float x, float y, float x2, float y2, ImU32 ink) {
        auto a=point(x,y), b=point(x2,y2);
        draw->AddRectFilled({roundf(a.x),roundf(a.y)}, {roundf(b.x),roundf(b.y)},ink);
    };
    const ImU32 brand=color({251.f/255,111.f/255,1.f/255,1});
    const ImU32 line=color({243.f/255,242.f/255,239.f/255,1});
    draw->AddRectFilled(point(3,3),point(253,253),color({25.f/255,26.f/255,29.f/255,1}),43*scale);
    rect(25,41,231,49,line);
    rect(25,207,231,215,line);
    rect(25,80,46.6f,176,brand);
    const ImVec2 bowl[]={{32,0},{91,0},{119,16},{119,42},{91,58},{74,58},{119,100},
                         {90,100},{45,58},{32,58},{32,44},{85,44},{95,38},{95,20},{85,14},{32,14}};
    for (auto v : bowl) draw->PathLineTo(point(25+.9f*v.x,80+.96f*v.y));
    draw->PathFillConcave(brand);
    rect(141,80,155,176,brand);
    rect(155,80,231,94,brand);
    rect(155,121,231,135,brand);
    rect(155,162,231,176,brand);
}
static void symbol(int i, ImVec2 p, float e) {
    glyph(ImGui::GetWindowDrawList(), i, p, e * 1.49f, color(orange));
}
// Both the window close request and the live menu use this confirmation.
static void quit_card(bool popup) {
    if (popup && !ImGui::IsPopupOpen("##leave"))
        return;
    static int previousFrame = -2;
    static double shown;
    if (ImGui::GetFrameCount() != previousFrame + 1) shown = ImGui::GetTime();
    previousFrame = ImGui::GetFrameCount();
    float enter = ease(float(ImGui::GetTime() - shown) / .255f, .2f, .8f, .24f, 1);
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, ImGui::GetStyle().Alpha * (.18f + .82f * enter));
    const auto *vp = ImGui::GetMainViewport();
    const float e = em();
    const char *exitTitle = tr("Выйти из игры?", "Exit game?");
    const float titleWidth = ImGui::GetFont()->CalcTextSizeA(roundf(1.34f * e), FLT_MAX, 0, exitTitle).x;
    // Reserve room for the icon tile, gap, padding and pixel rounding.
    const float w = std::min(vp->Size.x - 2 * e, std::max(18.6f * e, titleWidth + 6.f * e));
    ImVec2 center = vp->GetCenter();
    if (popup) {
        auto origin = ImGui::GetWindowPos();
        auto size = ImGui::GetWindowSize();
        center = {origin.x + .5f * size.x, origin.y + .5f * size.y};
    }
    if (!popup)
        ImGui::GetBackgroundDrawList()->AddRectFilled(vp->Pos,
                                                      {vp->Pos.x + vp->Size.x, vp->Pos.y + vp->Size.y},
                                                      ImGui::GetColorU32(IM_COL32(4, 5, 7, 164)));
    ImGui::PushStyleColor(ImGuiCol_ModalWindowDimBg, ImVec4(.016f, .02f, .03f, .64f));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(.127f, .132f, .146f, 1));
    ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(.127f, .132f, .146f, 1));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(red.x, red.y, red.z, .68f));
    ImGui::PushStyleColor(ImGuiCol_Text, white);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {.62f * e, .51f * e});
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {.42f * e, .30f * e});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, e);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, .48f * e);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1);
    center.y += (1 - enter) * .45f * e;
    ImGui::SetNextWindowPos(center, ImGuiCond_Always, {.5f, .5f});
    ImGui::SetNextWindowSize({w, 0});
    const auto flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                       ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_AlwaysAutoResize;
    bool visible = popup ? ImGui::BeginPopupModal("##leave", nullptr, flags)
                         : ImGui::Begin("##quitcard", nullptr, flags);
    bool cancel = false, quit = false;
    if (visible) {
        if (popup)
            mosaic_modal = true;
        auto *d = ImGui::GetWindowDrawList();
        auto p = ImGui::GetCursorScreenPos();
        const float tileSide = roundf(3.12f * e);
        ImGui::Dummy({tileSide, tileSide});
        ImGui::SameLine(0, roundf(.84f * e));
        ImGui::BeginGroup();
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {0, roundf(.12f * e)});
        ImGui::PushFont(nullptr, roundf(1.34f * e));
        ImGui::TextUnformatted(exitTitle);
        ImGui::PopFont();
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(.81f, .81f, .83f, 1));
        ImGui::PushFont(nullptr, roundf(1.04f * e));
        ImGui::TextWrapped("%s", tr("Несохранённый прогресс\nбудет потерян.",
                                    "Unsaved progress will be lost."));
        ImGui::PopFont();
        ImGui::PopStyleColor();
        ImGui::PopStyleVar();
        ImGui::EndGroup();
        const float halfSide = tileSide * .5f;
        ImVec2 c(p.x + halfSide, p.y + roundf((ImGui::GetItemRectSize().y - tileSide) * .5f) + halfSide);
        const ImVec2 tileMin(c.x - halfSide, c.y - halfSide);
        const ImVec2 tileMax(c.x + halfSide, c.y + halfSide);
        const float rounding = .52f * e;
        d->AddRectFilled(tileMin, tileMax, color(red, .08f), rounding);
        d->AddRect(tileMin, tileMax, color(red), rounding, e * .12f);
        d->PathArcTo(c, e * .56f, -.94f, 4.08f, 36);
        d->PathStroke(color(red), 0, e * .11f);
        d->AddLine({c.x, c.y - e * .73f}, {c.x, c.y + .03f * e}, color(red), e * .11f);
        ImGui::Separator();
        ImGui::PushFont(nullptr, roundf(1.06f * e));
        float bw = (ImGui::GetContentRegionAvail().x - .42f * e) * .5f;
        if (ImGui::IsWindowAppearing())
            ImGui::SetKeyboardFocusHere();
        for (int i = 0; i < 2; ++i) {
            if (i)
                ImGui::SameLine();
            ImGui::PushStyleColor(ImGuiCol_Text, i ? red : white);
            ImGui::PushStyleColor(ImGuiCol_Border,
                                  i ? red : ImVec4(.30f, .31f, .33f, 1));
            ImGui::PushStyleColor(ImGuiCol_Button,
                                  i ? ImVec4(.23f, .16f, .17f, 1) : ImVec4(.17f, .18f, .19f, 1));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered,
                                  i ? ImVec4(.34f, .20f, .21f, 1) : ImVec4(.23f, .24f, .26f, 1));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive,
                                  i ? ImVec4(.41f, .23f, .24f, 1) : ImVec4(.27f, .28f, .3f, 1));
            const char *label = i ? tr("Выйти", "Exit") : tr("Отмена", "Cancel");
            const bool pressed = ImGui::Button(i ? "##exitGame" : "##cancelExit", {bw, 1.92f * e});
            const auto origin = ImGui::GetItemRectMin();
            const ImVec2 mid(origin.x + .5f * bw, origin.y + .5f * ImGui::GetItemRectSize().y);
            const auto extent = ImGui::CalcTextSize(label);
            const auto ink = color(i ? red : white);
            const float x = roundf(mid.x - (extent.x + .32f * e) * .5f);
            const float y = roundf(mid.y);
            const float r = .37f * e;
            if (i) {
                d->PathArcTo({x, y}, r, -.94f, 4.08f, 24);
                d->PathStroke(ink, 0, .09f * e);
                d->AddLine({x, y - 1.25f * r}, {x, y}, ink, .09f * e);
            } else {
                d->AddPolyline(std::array<ImVec2, 3>{{{x - .35f*r, y - r}, {x - r, y - .35f*r},
                                                      {x - .35f*r, y + .3f*r}}}.data(), 3, ink, 0, .09f * e);
                d->AddLine({x - r, y - .35f*r}, {x + .25f*r, y - .35f*r}, ink, .09f * e);
                d->PathArcTo({x + .25f*r, y + .3f*r}, .65f*r, -1.571f, 1.571f, 16);
                d->PathStroke(ink, 0, .09f * e);
                d->AddLine({x + .25f*r, y + .95f*r}, {x - .65f*r, y + .95f*r}, ink, .09f * e);
            }
            d->AddText({roundf(x + .82f * e), roundf(y - extent.y * .5f)}, ink, label);
            if (pressed) {
                if (i)
                    quit = true;
                else
                    cancel = true;
            }
            ImGui::PopStyleColor(5);
        }
        ImGui::PopFont();
        if (popup) {
            if (cancel || quit || mosaic_cancel)
                ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }
    }
    if (!popup)
        ImGui::End();
    ImGui::PopStyleVar(7);
    ImGui::PopStyleColor(5);
    if (cancel && !popup)
        overlay_close();
    if (quit) {
        mosaic_commit();
        g_want_quit = true;
    }
}
#include "mosaic_profiles.h"
// Launcher profile is selected before spawning the game and is fixed for this process.
struct Identity {
    std::string name;
    int face = 0, flag = 0;
    Identity() {
        const char *ini = getenv("RECOMP_SETTINGS");
        if (ini) {
            std::ifstream file(std::filesystem::u8path(ini).parent_path() / "profile-name.txt");
            std::getline(file, name);
            if (name.compare(0, 3, "\xef\xbb\xbf") == 0)
                name.erase(0, 3);
            if (!name.empty() && name.back() == '\r')
                name.pop_back();
        }
        if (name.empty())
            name = tr("Игрок", "Player");
        int code = settings_int("codbod_profile_avatar", 0);
        for (int i = 0; i < int(std::size(face_codes)); ++i)
            if (face_codes[i] == code)
                face = i;
        char language[16];
        auto lang = settings_str("launcher_language", "ru", language, sizeof language);
        for (int i = 0; i < int(std::size(flag_ids)); ++i)
            if (!strcmp(lang, flag_ids[i]))
                flag = i;
    }
};
static void identity_row(float width, float e) {
    static const Identity profile;
    static ImFontAtlasRectId rect = ImFontAtlasRectId_Invalid;
    auto d = ImGui::GetWindowDrawList();
    auto pos = ImGui::GetCursorScreenPos();
    float mid = pos.y + 1.075f * e;
    float x = pos.x + 2.82f * e;
    auto font = ImGui::GetFont();
    float fs = .91f * e;
    auto measure = [&](const char *s) { return font->CalcTextSizeA(fs, FLT_MAX, 0, s).x; };
    const char *name = profile.name.c_str();
    float nw = std::min(measure(name), width * .32f);
    float fx = x + nw + .54f * e;
    ImFontAtlasRect r;
    if (atlas_image(rect, r, faces_png, sizeof faces_png, 64 * std::size(face_codes), 96)) {
        auto picture = [&](int u, int v, int w, int h, float left, float scale, float radius) {
            auto uv = [&](int a, int b) {
                return ImVec2(r.uv0.x + a * (r.uv1.x - r.uv0.x) / r.w,
                              r.uv0.y + b * (r.uv1.y - r.uv0.y) / r.h);
            };
            d->AddImageRounded(ImGui::GetIO().Fonts->TexRef, {left, mid - scale * h * .5f},
                               {left + scale * w, mid + scale * h * .5f}, uv(u, v), uv(u + w, v + h),
                               color({1, 1, 1, 1}), radius);
        };
        picture(profile.face * 64, 0, 64, 64, pos.x, 2.f * e / 64, .4f * e);
        picture(profile.flag * 48, 64, 48, 32, fx, 1.42f * e / 48, .12f * e);
    }
    auto label = [&](float left, float right, const char *s) {
        d->PushClipRect({left, pos.y}, {right, pos.y + 2.15f * e}, true);
        d->AddText(font, fs, {left, mid - fs * .5f}, color(white), s);
        d->PopClipRect();
    };
    if (measure(name) > nw) {
        const char *limit = name;
        font->CalcTextSizeA(fs, std::max(1.f, nw - measure("...")), 0, name, nullptr, &limit);
        std::string shortened(name, limit);
        shortened += "...";
        label(x, fx - .25f * e, shortened.c_str());
    } else
        label(x, fx - .25f * e, name);
    float divider = fx + 2.12f * e;
    d->AddLine({divider, mid - .65f * e}, {divider, mid + .65f * e}, color(white, .18f));
    const bool keyboard = window_kbm_active() && !custom_device();
    const char *desc = device();
    float available = pos.x + width - divider;
    if (measure(desc) + 2.25f * e > available)
        desc = keyboard          ? tr("Клавиатура и мышь", "Keyboard & mouse")
                                 : device(true);
    float left = divider + std::max(.4f * e, (available - measure(desc) - 1.75f * e) * .5f);
    glyph(d, keyboard ? ico_controls : ico_game, {left + .7f * e, mid}, 1.42f * e, color(orange));
    label(left + 1.75f * e, pos.x + width, desc);
    ImGui::Dummy({width, 2.15f * e});
}
static void menu(bool closing = false) {
    mosaic_modal = false;
    auto &io = ImGui::GetIO();
    float e = em();
    if (!closing && g_select_tab >= 0) {
        select(g_select_tab == TAB_CONTROLS ? 3 : 1);
        g_select_tab = -1;
    }
    if (!closing && mosaic_binding < 0 &&
        !ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel) &&
        ImGui::IsKeyPressed(ImGuiKey_GamepadL1))
        select((page + 4) % 5);
    if (!closing && mosaic_binding < 0 &&
        !ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel) &&
        ImGui::IsKeyPressed(ImGuiKey_GamepadR1))
        select((page + 1) % 5);
    if (!closing && !panelMotion.visible) layersAt = ImGui::GetTime();
    layerIndex = 0;
    panelMotion.show(!closing, .255f, .235f, true);
    float reveal = panelMotion.sample(.255f, .235f, true);
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, reveal);
    const float widths[] = {40.4f, 42.f, 46.9f, 62.f, 40.4f};
    const float heights[] = {45.5f, 45.5f, base() ? 18.5f : 27.5f, 48.f, 40.f};
    // Keep the grab edge under the pointer even on the wider controls page.
    const float baseSize = e;
    const float limit = std::min(io.DisplaySize.x / (widths[page] + 2.f), io.DisplaySize.y / 21.f);
    const float minSize = std::max(12.f, .70f * baseSize);
    const float maxSize = std::max(minSize, std::min(limit, baseSize * 1.4f));
    const int percent = std::clamp(settings_int("codbod_overlay_scale", 100), 70, 140);
    e = std::clamp(baseSize * percent * .01f, minSize, maxSize);
    ImGui::PushFont(nullptr, e);
    float w = std::min(io.DisplaySize.x - 2 * e, widths[page] * e);
    float h = std::min(io.DisplaySize.y - 2 * e, heights[page] * e);
    menu_right = e + w;
    ImGui::SetNextWindowPos({e - (1 - reveal) * 1.25f * e, e + (1 - reveal) * 6});
    ImGui::SetNextWindowSize({w, h});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, e);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, e * .48f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {.55f * e, .48f * e});
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(.1f, .105f, .12f, .952f));
    ImGui::PushStyleColor(ImGuiCol_Text, white);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(.16f, .165f, .18f, 1));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(.23f, .23f, .25f, 1));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(.28f, .22f, .17f, 1));
    ImGui::PushStyleColor(ImGuiCol_SliderGrab, orange);
    ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, gold);
    ImGui::PushStyleColor(ImGuiCol_CheckMark, orange);
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, orange);
    ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(.155f, .16f, .18f, 1));
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(.22f, .22f, .24f, 1));
    ImGui::PushStyleColor(ImGuiCol_HeaderActive, ImVec4(.27f, .23f, .2f, 1));
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(.16f, .165f, .18f, 1));
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(.2f, .21f, .23f, 1));
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(.28f, .22f, .18f, 1));
    ImGui::Begin("##Mosaic", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                     (g_open ? 0 : ImGuiWindowFlags_NoInputs));
    const float gap = .38f * e;
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {gap, .32f * e});
    const float room = ImGui::GetContentRegionAvail().x;

    const char *full =
        window_get_fullscreen() ? tr("В окно", "Windowed") : tr("На весь экран", "Full screen");
    const char *exitLabel = tr("Выйти из игры", "Exit game");
    ImGui::PushFont(nullptr, roundf(.88f * e));
    float fullW = ImGui::CalcTextSize(full).x + 1.35f * e,
          exitW = ImGui::CalcTextSize(exitLabel).x + 1.35f * e;
    float logo = 2.15f * e;
    float logoGap = .92f * e;
    float infoW = room - fullW - exitW - 2 * gap - logo - logoGap;
    bool wrap = infoW < 19 * e;
    mark(ImGui::GetCursorScreenPos(), logo);
    ImGui::Dummy({logo, logo});
    ImGui::SameLine(0, logoGap);
    identity_row(wrap ? room - logo - logoGap : infoW, e);
    if (!wrap)
        ImGui::SameLine();
    float spare = wrap ? (room - fullW - exitW - gap) * .5f : 0;
    if (button(full, gold, fullW + spare))
        window_set_fullscreen(!window_get_fullscreen());
    ImGui::SameLine();
    if (button(exitLabel, red, exitW + spare))
        ImGui::OpenPopup("##leave");
    ImGui::PopFont();
    quit_card(true);
    ImGui::Separator();
    const char *tabs[] = {tr("Трофеи", "Trophies"), tr("Экран", "Display"), tr("Звук", "Audio"),
                          tr("Управление", "Controls"), tr("Читы", "Cheats")};
    const float tw = (room - 4 * gap) / 5;
    for (int i = 0; i < 5; ++i) {
        if (i)
            ImGui::SameLine();
        auto pos = ImGui::GetCursorScreenPos();
        ImGui::PushID(i);
        float tabAlpha = panelMotion.visible ? layer_alpha(panelMotion.when, i) : 1.f;
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, reveal * tabAlpha);
        if (button("##tab", white, tw, page == i, 4.f * e))
            select(i);
        auto font = ImGui::GetFont();
        float fs = .83f * e;
        float text = font->CalcTextSizeA(fs, FLT_MAX, 0, tabs[i]).x;
        if (text > tw - .3f * e) {
            fs *= (tw - .3f * e) / text;
            text = tw - .3f * e;
        }
        const float lift = transition(ImGui::GetID("##lift"), ImGui::IsItemHovered() || page == i, .2f);
        symbol(i, {pos.x + tw * .5f, pos.y + (1.28f - .08f*lift)*e}, (1.14f + .08f*lift)*e);
        ImGui::GetWindowDrawList()->AddText(font, fs, {pos.x + (tw - text) * .5f, pos.y + 2.53f * e},
                                            color(white), tabs[i]);
        ImGui::PopStyleVar();
        ImGui::PopID();
    }
    ImGui::Separator();
    ImGui::PushID(page);
    if (dirty && ImGui::GetTime() >= flush_at && !ImGui::IsAnyItemActive()) {
        settings_save();
        dirty = false;
    }
    const float entered = ease(float(ImGui::GetTime() - changed) / .255f, .2f, .8f, .24f, 1);
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, reveal * entered);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + .48f * e * (1 - entered));
    if (ImGui::BeginChild("##content", {0, 0})) {
        switch (page) {
        case 0:
            trophies();
            break;
        case 1:
            screen();
            break;
        case 2:
            sound();
            break;
        case 3:
            controls();
            break;
        case 4:
            cheats();
            break;
        }
    }
    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::PopID();
    auto corner = ImGui::GetWindowPos();
    ImGui::SetCursorScreenPos({corner.x + w - .56f * e, corner.y + e});
    ImGui::InvisibleButton("##resize-overlay", {.56f * e, h - 2 * e});
    if (ImGui::IsItemHovered() || ImGui::IsItemActive()) {
        ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeEW);
        static float grabX, grabSize;
        if (ImGui::IsItemActivated()) {
            grabX = io.MousePos.x;
            grabSize = e;
        }
        if (ImGui::IsMouseDoubleClicked(0))
            put_number("codbod_overlay_scale", 100, 100);
        else if (ImGui::IsItemActive() && ImGui::IsMouseDragging(0, 1.f)) {
            float desired =
                std::clamp(grabSize + (io.MousePos.x - grabX) / (1 + widths[page]), minSize, maxSize);
            int next = static_cast<int>(roundf(100 * desired / baseSize));
            if (next != percent)
                put_number("codbod_overlay_scale", next, 100);
        }
        ImGui::SetTooltip(
            tr("Масштаб %d%% · двойной щелчок для сброса", "Scale %d%% · double-click to reset"),
            int(roundf(100 * e / baseSize)));
    }
    float handle = corner.x + w - .25f * e;
    ImGui::GetWindowDrawList()->AddLine(
        {handle, corner.y + h * .45f}, {handle, corner.y + h * .55f},
        (ImGui::IsItemHovered() || ImGui::IsItemActive()) ? color(orange) : color(white, .38f), 3);
    bool outside = ImGui::IsMouseClicked(0) && ImGui::IsMousePosValid() &&
                   !ImGui::IsMouseHoveringRect({e, e}, {e + w, e + h}, false) &&
                   !ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel) &&
                   !ImGui::IsAnyItemActive();
    ImGui::PopStyleVar();
    ImGui::End();
    ImGui::PopFont();
    ImGui::PopStyleColor(15);
    ImGui::PopStyleVar(5);
    mosaic_cancel = false;
    mosaic_modal =
        mosaic_modal && ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel);
    if (outside && g_open && !gradeMotion.visible)
        overlay_close();
}
} // namespace mosaic
static void mosaic_commit() {
    mosaic::stop_audio();
    if (mosaic::dirty) {
        settings_save();
        mosaic::dirty = false;
    }
}
extern "C" int mosaic_practice(int original) {
    const int value = mosaic::overrides.load(std::memory_order_relaxed);
    return value < 0 ? original : value;
}
extern "C" void mosaic_award(int id, int grade, const char *title, const char *name) {
    using namespace mosaic;
    if (!enabled() || grade < 1 || grade > 4) {
        overlay_toast_titled(title, name, 4);
        return;
    }
    std::lock_guard<std::mutex> lock(guard);
    if ((tail + 1) % 36 == head)
        return;
    auto &r = queue[tail];
    tail = (tail + 1) % 36;
    r.id = id;
    r.grade = grade;
    snprintf(r.title, sizeof r.title, "%s", title);
    snprintf(r.text, sizeof r.text, "%s", name);
    pending.store(true, std::memory_order_release);
}
static bool mosaic_capture(const SDL_Event *event) {
    using namespace mosaic;
    char key[96], mouse[16];
    const char *v = nullptr;
    int source = captured_source;
    if (!source) {
        if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat)
            v = SDL_GetKeyName(event->key.key);
        if (event->type == SDL_EVENT_MOUSE_WHEEL && mosaic_binding == PBA_TRIANGLE)
            v = "wheel";
        if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
            snprintf(mouse, sizeof mouse, "mouse%d", event->button.button);
            v = mouse;
        }
    } else {
        if (source == 2 && event->type == SDL_EVENT_JOYSTICK_BUTTON_DOWN) {
            snprintf(mouse, sizeof mouse, "button%d", event->jbutton.button);
            v = mouse;
        }
        if (source == 2 && event->type == SDL_EVENT_JOYSTICK_AXIS_MOTION &&
            abs((int)event->jaxis.value) > 24576) {
            snprintf(mouse, sizeof mouse, "rawaxis%d%c", event->jaxis.axis,
                     event->jaxis.value > 0 ? '+' : '-');
            v = mouse;
        }
        if (event->type == SDL_EVENT_GAMEPAD_AXIS_MOTION && event->gaxis.axis < 4 &&
            abs((int)event->gaxis.value) > 24576) {
            snprintf(mouse, sizeof mouse, "axis%d%c", event->gaxis.axis, event->gaxis.value > 0 ? '+' : '-');
            v = mouse;
        }
        if (event->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
            v = pb_input_name(event->gbutton.button);
        if (event->type == SDL_EVENT_GAMEPAD_AXIS_MOTION && event->gaxis.value > 22000) {
            if (event->gaxis.axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER)
                v = pb_input_name(PBI_LTRIG);
            if (event->gaxis.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)
                v = pb_input_name(PBI_RTRIG);
        }
    }
    if (!v)
        return false;
    if (overlay_capturing_shortcut()) {
        if (event->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && !pb_input_valid(event->gbutton.button))
            v = SDL_GetGamepadStringForButton((SDL_GamepadButton)event->gbutton.button);
        if (v && cascade_accepts(cascade_overlay_keys[source],v)) {
            put_string(cascade_overlay_keys[source],v,"");
            window_reload_shortcut();
            mosaic_binding = -1;
        }
        return true;
    }
    cascade_key(key, sizeof key, source, mosaic_binding);
    if (cascade_accepts(key, v)) {
        put_string(key, v, "none");
        mosaic_binding = -1;
    } else if (event->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
        mosaic_binding = -1;
    return true;
}
