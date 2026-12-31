#ifndef ATIV_CODBOD_PROFILES_UI_H
#define ATIV_CODBOD_PROFILES_UI_H

#include "imgui.h"
#include "ui_theme.h"
#include <algorithm>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

struct CodBodProfileChoice {
    std::string id;
    std::string name;
};

template <typename Action>
void codbod_profiles_page(bool russian, const std::vector<CodBodProfileChoice> &profiles,
                          const std::string &active, bool busy, const Action &action) {
    const auto local = [russian](const char *en, const char *ru) { return russian ? ru : en; };
    const auto heading = [russian](const char *label) {
        ImGui::PushFont(russian ? ImGui::GetFont() : ui::title_face, 1.14f * ImGui::GetFontSize());
        ImGui::TextUnformatted(label);
        ImGui::PopFont();
    };

    ImGui::PushID("codbod-profiles");
    ui::muted_wrapped(local("Choose the profile to use when launching single-player.",
                            "Выберите профиль для запуска одиночной игры."));
    ImGui::Spacing();
    const float em = ImGui::GetFontSize();
    const float width = std::min(ImGui::GetContentRegionAvail().x, 48.0f * em);
    const auto &style = ImGui::GetStyle();
    const char *verb = nullptr;
    std::string value;

    heading(local("Profile name", "Имя профиля"));
    static char name[49] = {};
    const char *create = local("Create", "Создать");
    const float create_width = ImGui::CalcTextSize(create).x + style.FramePadding.x * 2;
    const bool inline_form = width >= 19.0f * em;
    ImGui::BeginDisabled(busy);
    ImGui::SetNextItemWidth(inline_form ? std::min(width - create_width - style.ItemSpacing.x, 24.0f * em)
                                       : width);
    const bool submitted = ImGui::InputText("##profile-name", name, sizeof name, ImGuiInputTextFlags_EnterReturnsTrue);
    const std::string_view draft(name);
    const auto chars = std::count_if(draft.begin(), draft.end(), [](unsigned char c) { return (c & 0xc0) != 0x80; });
    const bool valid_name = chars <= 24 && draft.find_first_not_of(" \t\r\n") != std::string_view::npos;
    if (inline_form) ImGui::SameLine();
    ImGui::BeginDisabled(!valid_name);
    const bool clicked = ImGui::Button(create);
    ImGui::EndDisabled();
    ImGui::EndDisabled();
    if (!busy && valid_name && (submitted || clicked)) {
        verb = "create";
        value = name;
    }
    if (chars > 24) ImGui::TextColored(ui::error, "%s", local("Use at most 24 characters.", "Не больше 24 символов."));
    else ImGui::TextDisabled("%s", local("Up to 24 characters.", "До 24 символов."));

    ImGui::Dummy(ImVec2(0, em * .45f));
    heading(local("Your profiles", "Ваши профили"));
    if (profiles.empty()) {
        ImGui::TextDisabled("%s", local("No profiles available.", "Нет доступных профилей."));
    } else if (ImGui::BeginTable("profile-list", 2, ImGuiTableFlags_BordersOuter | ImGuiTableFlags_BordersInnerH |
            ImGuiTableFlags_RowBg, ImVec2(width, 0))) {
        const char *active_label = local("Active", "Активен");
        const char *use = local("Use profile", "Выбрать");
        const float status_width = std::max(ImGui::CalcTextSize(use).x, ImGui::CalcTextSize(active_label).x);
        ImGui::TableSetupColumn("name", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("action", ImGuiTableColumnFlags_WidthFixed, status_width + style.FramePadding.x * 2);
        for (const CodBodProfileChoice &profile : profiles) {
            const bool selected = profile.id == active;
            const char *label = profile.id == "default" ? local("Default", "По умолчанию") : profile.name.c_str();
            ImGui::PushID(profile.id.c_str());
            ImGui::TableNextRow(0, ImGui::GetFrameHeight() + style.CellPadding.y * 2);
            ImGui::TableNextColumn();
            if (selected) ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg1, ui::u32(ui::accent, .08f));
            ImGui::AlignTextToFramePadding();
            ImGui::TextWrapped("%s", label);
            ImGui::TableNextColumn();
            if (selected) {
                ImGui::AlignTextToFramePadding();
                ImGui::TextColored(ui::accent_hi, "%s", active_label);
            } else {
                ImGui::BeginDisabled(busy);
                if (ImGui::Button(use)) {
                    verb = "activate";
                    value = profile.id;
                }
                ImGui::EndDisabled();
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }

    ImGui::Dummy(ImVec2(0, em * .45f));
    heading(local("Profile archive", "Архив профиля"));
    ui::muted_wrapped(local("Archives include settings, saved games and trophies.",
                            "Архив включает настройки, сохранения и трофеи."));
    const char *import_label = local("Import profile…", "Импорт профиля…");
    const char *export_label = local("Export active profile…", "Экспорт активного профиля…");
    ImGui::BeginDisabled(busy);
    if (ImGui::Button(import_label)) {
        verb = "import";
        value.clear();
    }
    const float archive_width = ImGui::CalcTextSize(import_label).x + ImGui::CalcTextSize(export_label).x +
                                style.FramePadding.x * 4 + style.ItemSpacing.x;
    if (archive_width <= width) ImGui::SameLine();
    ImGui::BeginDisabled(active.empty());
    if (ImGui::Button(export_label)) {
        verb = "export";
        value.clear();
    }
    ImGui::EndDisabled();
    ImGui::EndDisabled();
    ImGui::PopID();

    if (verb) {
        bool accepted = true;
        if constexpr (std::is_void_v<decltype(action(verb, value))>) action(verb, value);
        else accepted = action(verb, value);
        if (accepted && std::string_view(verb) == "create") name[0] = '\0';
    }
}

#endif
