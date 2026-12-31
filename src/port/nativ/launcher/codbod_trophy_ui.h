#ifndef ATIV_CODBOD_TROPHY_UI_H
#define ATIV_CODBOD_TROPHY_UI_H

#include "codbod_trophy_catalog.h"
#include "imgui.h"
#include "ui_theme.h"
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_surface.h>
#include <algorithm>
#include <array>
#include <cfloat>
#include <cstdio>
#include <ctime>
#include <limits>
#include <string>

enum class CodBodTrophyMetric { Count, BestAttempt, WavesCleared };

struct CodBodTrophyProgress {
    int current = 0;
    int target = 0;
    CodBodTrophyMetric kind = CodBodTrophyMetric::Count;
};

namespace codbod_trophy_ui {
using codbod_trophies::Catalog;
using codbod_trophies::Trophy;

inline SDL_Surface *load_art(const Trophy &trophy) {
    if (trophy.icon_png.empty()) return nullptr;
    SDL_IOStream *bytes = SDL_IOFromConstMem(trophy.icon_png.data(), trophy.icon_png.size());
    SDL_Surface *source = bytes ? SDL_LoadPNG_IO(bytes, true) : nullptr;
    if (!source || trophy.earned_tick) return source;

    SDL_Surface *gray = SDL_ConvertSurface(source, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(source);
    if (!gray) return nullptr;
    if (!SDL_LockSurface(gray)) {
        SDL_DestroySurface(gray);
        return nullptr;
    }
    for (int y = 0; y < gray->h; ++y) {
        auto *pixel = static_cast<Uint8 *>(gray->pixels) + size_t(y) * gray->pitch;
        for (int x = 0; x < gray->w; ++x, pixel += 4) {
            const auto shade = static_cast<Uint8>((54u * pixel[0] + 183u * pixel[1] + 19u * pixel[2] + 128u) >> 8u);
            pixel[0] = pixel[1] = pixel[2] = shade;
        }
    }
    SDL_UnlockSurface(gray);
    return gray;
}

inline const char *localized(bool russian, const char *english, const char *russian_text) {
    return russian ? russian_text : english;
}

inline const char *grade_name(int grade, bool russian) {
    switch (grade) {
    case 1: return localized(russian, "Platinum", "Платина");
    case 2: return localized(russian, "Gold", "Золото");
    case 3: return localized(russian, "Silver", "Серебро");
    case 4: return localized(russian, "Bronze", "Бронза");
    default: return "";
    }
}

inline ImVec4 grade_color(int grade) {
    switch (grade) {
    case 1: return ImVec4(.73f, .85f, .93f, 1);
    case 2: return ImVec4(.95f, .76f, .43f, 1);
    case 3: return ImVec4(.78f, .80f, .84f, 1);
    case 4: return ImVec4(.83f, .59f, .45f, 1);
    default: return ui::muted;
    }
}

inline bool concealed(const Trophy &trophy, bool reveal) {
    return trophy.hidden && !trophy.earned_tick && !reveal;
}

inline const char *name(const Trophy &trophy, bool reveal, bool russian) {
    return concealed(trophy, reveal) ? localized(russian, "Hidden trophy", "Скрытый трофей") : trophy.name.c_str();
}

inline const char *status(const Trophy &trophy, bool russian) {
    return trophy.earned_tick ? localized(russian, "Earned", "Получен") : localized(russian, "Locked", "Не получен");
}

inline const char *progress_format(CodBodTrophyMetric kind, bool russian) {
    switch (kind) {
    case CodBodTrophyMetric::BestAttempt: return localized(russian, "Best attempt %d / %d", "Рекорд %d из %d");
    case CodBodTrophyMetric::WavesCleared: return localized(russian, "Waves cleared %d / %d", "Пройдено волн %d из %d");
    default: return localized(russian, "Progress %d / %d", "Прогресс %d из %d");
    }
}

inline std::string earned_date(uint64_t tick, bool russian) {
    constexpr uint64_t unix_epoch = 62135596800000000ULL;
    if (tick < unix_epoch) return {};
    const uint64_t seconds = (tick - unix_epoch) / 1000000;
    if (seconds > static_cast<uint64_t>(std::numeric_limits<std::time_t>::max())) return {};
    const std::time_t timestamp = static_cast<std::time_t>(seconds);
    std::tm date{};
#ifdef _WIN32
    if (localtime_s(&date, &timestamp)) return {};
#else
    if (!localtime_r(&timestamp, &date)) return {};
#endif
    char text[32];
    return std::strftime(text, sizeof text, russian ? "%d.%m.%Y" : "%Y-%m-%d", &date) ? text : "";
}

inline CodBodTrophyProgress platinum_progress(const Catalog &catalog, const Trophy &trophy) {
    CodBodTrophyProgress result;
    for (const Trophy &required : catalog.trophies) {
        if (required.id == trophy.id || required.pid != trophy.id) continue;
        ++result.target;
        if (required.earned_tick) ++result.current;
    }
    return result;
}

inline void progress_bar(int current, int target, float height, const char *label) {
    const float fraction = target > 0 ? static_cast<float>(std::clamp(current, 0, target)) / target : 0.0f;
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, ui::accent);
    ImGui::ProgressBar(fraction, ImVec2(-1, height), label);
    ImGui::PopStyleColor();
}

inline void summary(const Catalog &catalog, bool russian, float em) {
    std::array<int, 5> counts{}, earned_by_grade{};
    int earned = 0;
    for (const Trophy &trophy : catalog.trophies) {
        const int unlocked = trophy.earned_tick ? 1 : 0;
        earned += unlocked;
        if (trophy.grade < 1 || trophy.grade > 4) continue;
        ++counts[trophy.grade];
        earned_by_grade[trophy.grade] += unlocked;
    }
    const int total = static_cast<int>(catalog.trophies.size());
    const int percent = total > 0 ? (100 * earned + total / 2) / total : 0;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(.8f * em, .66f * em));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(.6f * em, .32f * em));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ui::surface);
    const bool shown = ImGui::BeginChild("trophy-overview", ImVec2(0, 0),
        ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY, ImGuiWindowFlags_NoScrollbar);
    if (shown) {
        const float width = ImGui::GetContentRegionAvail().x;
        ImGui::AlignTextToFramePadding();
        ImGui::PushFont(russian ? ImGui::GetFont() : ui::title_face, (width < 18 * em ? 1.f : 1.28f) * em);
        ImGui::Text(localized(russian, "Earned %d / %d", "Получено %d из %d"), earned, total);
        ImGui::PopFont();
        char percentage[8];
        std::snprintf(percentage, sizeof percentage, "%d%%", percent);
        const float percent_begin = ImGui::GetWindowWidth() - ImGui::CalcTextSize(percentage).x - .9f * em;
        if (percent_begin + ImGui::GetWindowPos().x >= ImGui::GetItemRectMax().x + .4f * em)
            ImGui::SameLine(percent_begin);
        ImGui::TextColored(ui::accent_hi, "%s", percentage);
        progress_bar(earned, total, .42f * em, "");
        const int columns = width >= 32 * em ? 4 : 2;
        ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(0, .17f * em));
        ImGui::PushFont(nullptr, (width < 18 * em ? .89f : 1.f) * em);
        if (ImGui::BeginTable("trophy-grades", columns, ImGuiTableFlags_SizingStretchSame)) {
            for (int grade = 1; grade <= 4; ++grade) {
                ImGui::TableNextColumn();
                const char *label = grade_name(grade, russian);
                char count[20];
                std::snprintf(count, sizeof count, "%d/%d", earned_by_grade[grade], counts[grade]);
                const bool share_line = ImGui::CalcTextSize(label).x + ImGui::CalcTextSize(count).x + .55f * em
                    <= ImGui::GetContentRegionAvail().x;
                ImGui::TextColored(grade_color(grade), "%s", label);
                if (share_line) ImGui::SameLine(0, .37f * em);
                ImGui::TextUnformatted(count);
            }
            ImGui::EndTable();
        }
        ImGui::PopFont();
        ImGui::PopStyleVar();
    }
    ImGui::EndChild();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(2);
}

inline void fallback_art(ImDrawList *draw, ImVec2 center, float size, bool hidden, ImU32 color) {
    const auto at = [center, size](float x, float y) { return ImVec2(center.x + x * size, center.y + y * size); };
    const float stroke = std::max(1.0f, .038f * size);
    if (hidden) {
        constexpr float pi = 3.14159265358979323846f;
        draw->AddRect(at(-.21f, -.035f), at(.21f, .24f), color, 0.0f, 0, stroke);
        draw->PathArcTo(at(0, -.035f), .125f * size, pi, pi * 2, 12);
        draw->PathStroke(color, 0, stroke);
        draw->AddCircleFilled(at(0, .096f), .025f * size, color);
        return;
    }
    const ImVec2 outline[] = {at(-.18f, -.25f), at(.18f, -.25f), at(.16f, -.021f),
        at(.08f, .087f), at(-.08f, .087f), at(-.16f, -.021f)};
    draw->AddPolyline(outline, 6, color, ImDrawFlags_Closed, stroke);
    draw->AddLine(at(0, .087f), at(0, .24f), color, stroke);
    draw->AddLine(at(-.16f, .24f), at(.16f, .24f), color, stroke);
    draw->AddLine(at(-.18f, -.18f), at(-.26f, -.18f), color, stroke);
    draw->AddLine(at(-.26f, -.18f), at(-.16f, -.022f), color, stroke);
    draw->AddLine(at(.18f, -.18f), at(.26f, -.18f), color, stroke);
    draw->AddLine(at(.26f, -.18f), at(.16f, -.022f), color, stroke);
}

inline void locked_badge(ImDrawList *draw, ImVec2 corner, float size) {
    const float extent = .39f * size, inset = .055f * size;
    const ImVec2 max(corner.x - inset, corner.y - inset);
    const ImVec2 min(max.x - extent, max.y - extent);
    const float radius = .11f * extent;
    draw->AddRectFilled(min, max, ui::u32(ui::bg), radius);
    draw->AddRect(min, max, ui::u32(ui::text, .85f), radius);
    fallback_art(draw, ImVec2(max.x - .5f * extent, max.y - .48f * extent), extent * 1.15f, true, ui::u32(ui::text));
}

template <typename Icon>
void art(ImDrawList *draw, ImVec2 min, float size, const Trophy &trophy, bool hide, const Icon &icon) {
    const ImVec2 max(min.x + size, min.y + size), center(min.x + size * .5f, min.y + size * .5f);
    draw->AddRectFilled(min, max, ui::u32(ui::bg));
    if (!hide) {
        const auto image = icon(trophy);
        if (image.t && image.w > 0 && image.h > 0) {
            const float scale = (size - 2) / std::max(image.w, image.h);
            const ImVec2 half(.5f * scale * image.w, .5f * scale * image.h);
            draw->AddImage(tex_ref(image), ImVec2(center.x - half.x, center.y - half.y),
                ImVec2(center.x + half.x, center.y + half.y));
            if (!trophy.earned_tick) locked_badge(draw, max, size);
            draw->AddRect(min, max, ui::u32(ui::border));
            return;
        }
    }
    fallback_art(draw, center, size, hide, ui::u32(hide ? ui::muted : grade_color(trophy.grade)));
    draw->AddRect(min, max, ui::u32(ui::border));
}

template <typename Icon, typename Progress>
void row(const Catalog &catalog, const Trophy &trophy, bool reveal, bool russian,
         float em, const Icon &icon, const Progress &progress) {
    const float width = ImGui::GetContentRegionAvail().x;
    const bool wide = width >= 38 * em;
    const float padding = .66f * em, gap = .33f * em;
    const float icon_size = (width < 18 * em ? 2.8f : 4.16f) * em;
    const float text_x = padding + icon_size + .85f * em;
    const float side_x = wide ? width - 11.6f * em : text_x;
    const float text_width = (wide ? side_x - .9f * em : width - padding) - text_x;
    const float side_width = width - padding - side_x;
    const float title_size = (width < 18 * em ? 1.f : 1.16f) * em, body_size = .94f * em;
    const float title_x = text_x + 1.30f * em;
    const float title_width = text_width - (title_x - text_x);
    ImFont *body_font = ImGui::GetFont();
    ImFont *title_font = !russian && ui::title_face ? ui::title_face : body_font;
    const bool hide = concealed(trophy, reveal);
    const char *title = name(trophy, reveal, russian);
    const char *description = hide ? localized(russian, "Description hidden", "Описание скрыто") : trophy.detail.c_str();
    const std::string grade_status = std::string(grade_name(trophy.grade, russian)) + " · " + status(trophy, russian);
    const std::string date = earned_date(trophy.earned_tick, russian);
    CodBodTrophyProgress measured = hide ? CodBodTrophyProgress{} : progress(trophy);
    if (!hide && trophy.grade == 1 && measured.target <= 0) measured = platinum_progress(catalog, trophy);
    const bool has_progress = measured.target > 0 && measured.current >= 0;
    const int value = has_progress ? (trophy.earned_tick ? measured.target : std::min(measured.current, measured.target)) : 0;
    char amount[64]{};
    if (has_progress) std::snprintf(amount, sizeof amount, progress_format(measured.kind, russian), value, measured.target);

    const float safe_title_width = std::max(1.f, title_width);
    const float safe_text_width = std::max(1.f, text_width), safe_side_width = std::max(1.f, side_width);
    const float title_end = padding + title_font->CalcTextSizeA(title_size, FLT_MAX, safe_title_width, title).y;
    const float description_y = title_end + gap;
    const float text_end = description_y + body_font->CalcTextSizeA(body_size, FLT_MAX, safe_text_width, description).y;
    const float side_y = wide ? padding : text_end + .55f * em;
    const float lock_space = trophy.earned_tick ? 0.f : .87f * em;
    const float status_width = std::max(1.f, safe_side_width - lock_space);
    const float status_end = side_y + body_font->CalcTextSizeA(body_size, FLT_MAX, status_width, grade_status.c_str()).y;
    const float date_y = status_end + .23f * em;
    const float progress_y = date.empty() ? status_end + gap : date_y + body_size + gap;
    const float meter_y = progress_y + body_font->CalcTextSizeA(body_size, FLT_MAX, safe_side_width, amount).y + .24f * em;
    const float side_end = has_progress ? meter_y + .27f * em : (date.empty() ? status_end : date_y + body_size);
    const float height = std::max({text_end, side_end, icon_size + padding}) + padding;
    const ImVec2 start = ImGui::GetCursorScreenPos();
    ImGui::Dummy(ImVec2(width, height));
    if (!ImGui::IsItemVisible()) return;

    ImDrawList *draw = ImGui::GetWindowDrawList();
    const auto at = [start](float x, float y) { return ImVec2(start.x + x, start.y + y); };
    const ImVec4 metal = grade_color(trophy.grade);
    draw->AddRectFilled(start, at(width, height), ui::u32(ui::surface));
    draw->AddRectFilled(start, at(2, height), ui::u32(metal, .75f));
    art(draw, at(padding, padding), icon_size, trophy, hide, icon);
    fallback_art(draw, at(text_x + .48f * em, padding + .55f * title_size), 1.54f * em, false, ui::u32(metal));
    draw->AddText(title_font, title_size, at(title_x, padding), ui::u32(ui::text), title, nullptr, safe_title_width);
    draw->AddText(body_font, body_size, at(text_x, description_y), ui::u32(ui::muted), description, nullptr, safe_text_width);
    if (wide) draw->AddLine(at(side_x - .52f * em, padding), at(side_x - .52f * em, height - padding), ui::u32(ui::border, .6f));
    if (!trophy.earned_tick) fallback_art(draw, at(side_x + .33f * em, side_y + .48f * body_size), 1.32f * em, true, ui::u32(ui::muted));
    draw->AddText(body_font, body_size, at(side_x + lock_space, side_y), ui::u32(trophy.earned_tick ? ui::ready : ui::text),
        grade_status.c_str(), nullptr, status_width);
    if (!date.empty()) draw->AddText(body_font, body_size, at(side_x, date_y), ui::u32(ui::muted), date.c_str());
    if (has_progress) {
        draw->AddText(body_font, body_size, at(side_x, progress_y), ui::u32(ui::muted), amount, nullptr, safe_side_width);
        const float bar_end = side_x + safe_side_width * static_cast<float>(value) / measured.target;
        draw->AddRectFilled(at(side_x, meter_y), at(side_x + safe_side_width, meter_y + .27f * em), ui::u32(ui::card_hi));
        if (value > 0) draw->AddRectFilled(at(side_x, meter_y), at(bar_end, meter_y + .27f * em), ui::u32(ui::accent));
    }
}
} // namespace codbod_trophy_ui

template <typename Icon, typename Progress>
void codbod_trophy_page(const codbod_trophies::Catalog &catalog, bool russian, const Icon &icon, const Progress &progress) {
    using namespace codbod_trophy_ui;
    if (catalog.trophies.empty()) {
        ui::muted_wrapped(localized(russian, "Trophy information is unavailable for this copy.",
            "Данные о трофеях для этой копии недоступны."));
        return;
    }

    const float em = ImGui::GetFontSize();
    static int filter = 0;
    static bool reveal = false;
    summary(catalog, russian, em);
    const float width = ImGui::GetContentRegionAvail().x;
    const char *const filters[] = {localized(russian, "All trophies", "Все трофеи"),
        localized(russian, "Earned", "Получены"), localized(russian, "Locked", "Не получены")};
    bool filter_changed = false;
    ImGui::SetNextItemWidth(std::min(width, 10.1f * em));
    if (ImGui::BeginCombo("##trophy-filter", filters[filter])) {
        for (int index = 0; index < 3; ++index) {
            if (ImGui::Selectable(filters[index], filter == index) && filter != index) {
                filter = index;
                filter_changed = true;
            }
        }
        ImGui::EndCombo();
    }
    const char *show_hidden = localized(russian, "Reveal hidden trophies", "Показать скрытые трофеи");
    if (std::any_of(catalog.trophies.begin(), catalog.trophies.end(),
        [](const Trophy &trophy) { return trophy.hidden && !trophy.earned_tick; })) {
        if (width > (13.7f * em + ImGui::CalcTextSize(show_hidden).x)) ImGui::SameLine(0, .8f * em);
        ImGui::Checkbox(show_hidden, &reveal);
    }

    const auto list = [&] {
        if (filter_changed) ImGui::SetScrollY(0);
        bool any = false;
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(ImGui::GetStyle().ItemSpacing.x, .38f * em));
        for (const Trophy &trophy : catalog.trophies) {
            if ((filter == 1 && !trophy.earned_tick) || (filter == 2 && trophy.earned_tick)) continue;
            any = true;
            row(catalog, trophy, reveal, russian, em, icon, progress);
        }
        if (!any) ui::muted_wrapped(localized(russian, "No trophies match this filter.", "Трофеев с таким статусом нет."));
        ImGui::PopStyleVar();
    };
    if (width < 38 * em) {
        list();
    } else {
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(.52f * em, .52f * em));
        if (ImGui::BeginChild("trophy-list", ImVec2(0, std::max(8.f * em, ImGui::GetContentRegionAvail().y)), ImGuiChildFlags_Borders))
            list();
        ImGui::EndChild();
        ImGui::PopStyleVar();
    }
}

#endif
