#ifndef ATIV_CODBOD_CHEAT_UI_H
#define ATIV_CODBOD_CHEAT_UI_H

#include "imgui.h"
#include "ui_theme.h"
#include <algorithm>

namespace codbod_cheat_ui {

inline constexpr char health[] = "codbod_cheat_health";
inline constexpr char ammo[] = "codbod_cheat_ammo";
inline constexpr char onehit[] = "codbod_cheat_onehit";
inline constexpr char grenades[] = "codbod_cheat_grenades";
inline constexpr char tactical[] = "codbod_cheat_tactical";
inline constexpr char unlock[] = "codbod_cheat_unlock";
inline constexpr char ranks[] = "codbod_cheat_ranks";
inline constexpr char scores[] = "codbod_cheat_scores";
inline constexpr char best_time[] = "codbod_cheat_best_time";
inline constexpr char account[] = "codbod_cheat_account";
inline constexpr char reset_progress[] = "codbod_cheat_reset_progress";
inline constexpr char reset_trophies[] = "codbod_cheat_reset_trophies";

struct Text {
    const char *english;
    const char *russian;

    const char *in(bool use_russian) const { return use_russian ? russian : english; }
};

enum class Section { Gameplay, Missions, Profile };

struct Option {
    Section section;
    const char *key;
    Text title;
    Text detail;
};

inline constexpr Option options[] = {
    {Section::Gameplay, health, {"Invulnerability", "Неуязвимость"},
        {"Protects the player from damage in single-player.", "Защищает игрока от урона в одиночной игре."}},
    {Section::Gameplay, ammo, {"Infinite ammo for weapons and attachments", "Бесконечные патроны для оружия и модулей"},
        {"Prevents shots from consuming ammo.", "Патроны не расходуются при стрельбе."}},
    {Section::Gameplay, onehit, {"One-hit kills", "Убийство с одного попадания"},
        {"Defeats enemies with one hit in single-player.", "Одного попадания достаточно, чтобы победить противника в одиночной игре."}},
    {Section::Gameplay, grenades, {"Infinite frag grenades", "Бесконечные боевые гранаты"},
        {"Keeps your stock of frag grenades when thrown.", "Боевые гранаты не расходуются при броске."}},
    {Section::Gameplay, tactical, {"Infinite tactical equipment", "Бесконечное тактическое снаряжение"},
        {"Keeps your stock of tactical grenades when thrown.", "Тактические гранаты не расходуются при броске."}},
    {Section::Gameplay, "codbod_cheat_precision", {"No recoil or spread", "Стрельба без отдачи и разброса"},
        {"Shots stay on target from the hip and down sights.", "При стрельбе от бедра и в прицеле пули летят в одну точку."}},
    {Section::Gameplay, "codbod_cheat_quiet_enemies", {"Suppress enemy fire", "Подавить огонь противников"},
        {"Blocks supported hostile attacks and keeps enemies present for mission objectives.", "Блокирует поддерживаемые атаки. Противники остаются на карте для выполнения задач."}},
    {Section::Gameplay, "codbod_cheat_allies", {"Invulnerable allies", "Бессмертие союзников"},
        {"Protects friendly actors in Operations.", "Защищает союзников в операциях."}},
    {Section::Missions, "codbod_cheat_skip_intros", {"Skip videos", "Пропуск роликов"},
        {"Skips all videos.", "Пропускает все ролики."}},
    {Section::Missions, unlock, {"Unlock missions and modes", "Открыть все миссии и режимы"},
        {"Opens Operations, Time Trials and Hostiles.", "Открывает операции, испытания на время и режим «Противники»."}},
    {Section::Missions, ranks, {"Three stars in every mission", "Три звезды во всех миссиях"},
        {"Applies the highest rank to mission results.", "Присваивает высший ранг результатам миссий."}},
    {Section::Missions, scores, {"Maximum mission score", "Максимальные очки миссий"},
        {"Sets each mission record to 2,147,483,647 points.", "Устанавливает рекорд каждой миссии на 2 147 483 647 очков."}},
    {Section::Missions, best_time, {"Best time of one second", "Лучшее время 1 секунда"},
        {"Sets the Operations and Time Trials records to 00:01.0.", "Задаёт рекорд 00:01.0 в операциях и испытаниях на время."}},
    {Section::Profile, "codbod_cheat_tutorial", {"Always offer training", "Всегда предлагать обучение"},
        {"Shows the game's training prompt regardless of progress.", "Показывает предложение пройти обучение независимо от прогресса."}},
    {Section::Profile, account, {"Maximum account level", "Максимальный уровень аккаунта"},
        {"Sets the local single-player profile to level 50.", "Устанавливает 50-й уровень локального профиля одиночной игры."}},
    {Section::Profile, reset_progress, {"Reset single-player progress", "Сбросить прогресс одиночной игры"},
        {"Starts this session with a fresh save before applying your other switches.", "Начинает сеанс с чистого сохранения и применяет остальные выбранные читы."}},
    {Section::Profile, reset_trophies, {"Reset trophies", "Сбросить трофеи"},
        {"Clears earned trophies in this session's profile copy.", "Очищает список полученных трофеев во временной копии профиля."}},
    {Section::Profile, "codbod_cheat_reset_missions", {"Reset mission results", "Сбросить результаты миссий"},
        {"Restores default mission records for this session.", "Восстанавливает исходные результаты миссий на сеанс."}},
};

inline constexpr struct {
    Section id;
    Text title;
} sections[] = {
    {Section::Gameplay, {"Gameplay", "Игровой процесс"}},
    {Section::Missions, {"Mission progression", "Прохождение миссий"}},
    {Section::Profile, {"Local profile", "Локальный профиль"}},
};

template <typename Get, typename Set>
void switch_option(const Option &option, bool russian, bool motion, const Get &get, const Set &set) {
    const bool current = get(option.key);
    if (reclassified::toggle(option.key, current, motion, russian)) set(option.key, !current);
}

inline void option_text(const Option &option, bool russian) {
    ImGui::TextWrapped("%s", option.title.in(russian));
    ImGui::PushFont(nullptr, ImGui::GetFontSize() * .88f);
    ui::muted_wrapped(option.detail.in(russian));
    ImGui::PopFont();
}

} // namespace codbod_cheat_ui

template <typename Get, typename Set, typename Available>
void codbod_cheat_page(bool russian, bool motion, const Get &get, const Set &set, const Available &available) {
    using namespace codbod_cheat_ui;
    const float em = ImGui::GetFontSize();
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(.8f * em, .6f * em));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ui::surface);
    if (ImGui::BeginChild("cheat-session-note", ImVec2(0, 0),
                         ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY, ImGuiWindowFlags_NoScrollbar)) {
        ImGui::TextWrapped("%s", russian ? "Читы действуют в офлайн-сеансе. Прогресс этого сеанса сбрасывается при выходе."
                                         : "Cheats apply in an offline session. Progress from that session is discarded on exit.");
    }
    ImGui::EndChild();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();

    const bool narrow = ImGui::GetContentRegionAvail().x < 19.f * em;
    for (const auto &section : sections) {
        const auto shows = [&](const Option &option) { return option.section == section.id && available(option.key); };
        if (std::none_of(options, options + IM_ARRAYSIZE(options), shows)) continue;
        ImGui::PushID(static_cast<int>(section.id));
        ImGui::Spacing();
        ImGui::PushFont(russian ? ImGui::GetFont() : ui::title_face, 1.15f * em);
        ImGui::TextUnformatted(section.title.in(russian));
        ImGui::PopFont();

        if (narrow) {
            for (const Option &option : options) {
                if (!shows(option)) continue;
                ImGui::Separator();
                option_text(option, russian);
                switch_option(option, russian, motion, get, set);
                ImGui::Spacing();
            }
        } else if (ImGui::BeginTable("cheat-options", 2, ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_PadOuterX)) {
            ImGui::TableSetupColumn("option", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("switch", ImGuiTableColumnFlags_WidthFixed, 9.5f * em);
            for (const Option &option : options) {
                if (!shows(option)) continue;
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                option_text(option, russian);
                ImGui::TableNextColumn();
                switch_option(option, russian, motion, get, set);
            }
            ImGui::EndTable();
        }
        ImGui::PopID();
    }
}

#endif
