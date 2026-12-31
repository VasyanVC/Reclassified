#ifndef CODBOD_PROFILE_DASHBOARD_H
#define CODBOD_PROFILE_DASHBOARD_H
#include <numeric>

namespace codbod_profile_dashboard {

struct Summary {
    std::array<int, 4> earned{}, total{};
    int operations = -1, trials = -1, waves = -1;
    uint64_t played_seconds = 0;
    bool has_playtime = false;
};

struct View {
    bool statistics = false, trophies = false, appearance = false, rename = false;
    bool focus_name = false;
    char name[49] = {};
    int avatar_shape = 0, avatar_tone = 0;
    const char *confirmation = nullptr;
    double modal_opened = 0;
    double modal_closed = -1;
    float modal_close_from = 1;
    Uint64 confirm_after = 0;
};

enum class Command { Import, Export, Reset, Delete };

inline void command_icon(ImDrawList &draw, ImVec2 p, float size, ImU32 ink, Command command) {
    const auto at = [&](float x,float y) { return ImVec2(p.x+x*size,p.y+y*size); };
    if (command==Command::Reset) {
        draw.PathArcTo(at(.53f,.52f),size*.34f,-2.25f,3.12f,14);
        draw.PathStroke(ink,1.f);
        draw.AddLine(at(.13f,.13f),at(.13f,.43f),ink);
        draw.AddLine(at(.13f,.43f),at(.43f,.43f),ink);
    } else if (command==Command::Delete) {
        draw.AddLine(at(.14f,.29f),at(.86f,.29f),ink);
        draw.AddLine(at(.37f,.14f),at(.63f,.14f),ink);
        const ImVec2 points[] = {at(.24f,.39f),at(.29f,.83f),at(.71f,.83f),at(.76f,.39f)};
        draw.AddPolyline(points,4,ink,1.f,ImDrawFlags_None);
    } else {
        const bool up = command==Command::Import;
        const float tip = up ? .09f : .65f, arm = up ? .33f : .41f;
        const ImVec2 arrow[] = {at(.28f,arm),at(.5f,tip),at(.72f,arm)};
        const ImVec2 tray[] = {at(.16f,.6f),at(.16f,.86f),at(.84f,.86f),at(.84f,.6f)};
        draw.AddPolyline(arrow,3,ink,1.f,ImDrawFlags_None);
        draw.AddLine(at(.5f,.09f),at(.5f,.65f),ink);
        draw.AddPolyline(tray,4,ink,1.f,ImDrawFlags_None);
    }
}

inline bool command(const char *text, Command kind, bool motion) {
    const ImGuiID id = ImGui::GetID(text);
    const float em = ImGui::GetFontSize();
    const float width = std::max(1.f,ImGui::GetContentRegionAvail().x);
    const float text_width = std::max(1.f,width-em*1.72f), font_size = em*.89f;
    const auto label = ImGui::GetFont()->CalcTextSizeA(font_size,FLT_MAX,text_width,text);
    const float height = std::max(em*2.f,label.y+em*.48f);
    const bool clicked = ImGui::InvisibleButton(text, ImVec2(width,height),
                                               ImGuiButtonFlags_EnableNav);
    const bool focused = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
    const float hover = reclassified::animated(id^0x932c12au,ImGui::IsItemHovered() || focused,motion,.16f,reclassified::soften);
    const float down = reclassified::animated(id^0x36b748u,ImGui::IsItemActive(),motion,.16f,reclassified::arrive);
    ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
    const float dx = (b.x-a.x)*down*.0115f, dy = (b.y-a.y)*down*.0115f;
    a.x+=dx; a.y+=dy; b.x-=dx; b.y-=dy;
    auto &draw = *ImGui::GetWindowDrawList();
    const bool danger = kind==Command::Reset || kind==Command::Delete;
    const ImU32 ink = ui::u32(danger ? ImVec4(1,.72f,.655f,1) : reclassified::ink);
    draw.AddRectFilled(a,b,ui::u32(ImVec4(1,1,1,.02f+.05f*hover)),em*.44f);
    draw.AddRect(a,b,ui::u32(focused ? reclassified::amber_hint : ImVec4(.92f,.9f,.89f,.11f+.52f*hover)),em*.44f);
    draw.PushClipRect(a,b,true);
    command_icon(draw,ImVec2(a.x+em*.49f,a.y+(b.y-a.y-em*.71f)*.5f),em*.71f,ink,kind);
    draw.AddText(reclassified::emphasis,font_size,ImVec2(a.x+em*1.38f,a.y+(b.y-a.y-label.y)*.5f),ink,text,nullptr,text_width);
    draw.PopClipRect();
    return clicked;
}

inline void pencil(ImDrawList &draw, ImVec2 p, float size, ImU32 ink = IM_COL32(232,232,232,255)) {
    const auto at = [&](float x,float y) { return ImVec2(p.x+x*size,p.y+y*size); };
    const ImVec2 edge[] = {at(.12f,.88f),at(.16f,.66f),at(.69f,.12f),at(.88f,.31f),at(.34f,.84f)};
    draw.AddPolyline(edge,5,ink,1.05f,ImDrawFlags_Closed);
    draw.AddLine(at(.58f,.24f),at(.76f,.42f),ink,1.05f);
}

inline bool detail_begin(const char *id, bool shown, float height, bool motion) {
    const float visibility = reclassified::animated(ImGui::GetID(id),shown,motion,.295f,reclassified::unfold);
    if (visibility <= .001f) return false;
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha,ImGui::GetStyle().Alpha*visibility);
    ImGui::PushStyleVar(ImGuiStyleVar_DisabledAlpha,1.f);
    ImGui::BeginChild(id,ImVec2(0,std::max(2.f,height*visibility)),
                      ImGuiChildFlags_Borders | ImGuiChildFlags_AlwaysUseWindowPadding,
                      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    ImGui::BeginDisabled(!shown);
    return true;
}

inline void detail_end() {
    ImGui::EndDisabled();
    ImGui::EndChild();
    ImGui::PopStyleVar(2);
}

struct Scroll {
    float target = 0, queued = 0;

    void update(bool reset,bool motion,float em) {
        const float y = ImGui::GetScrollY();
        if (reset) {
            target = queued = 0;
            ImGui::SetScrollY(0);
            return;
        }
        if (std::abs(y-queued)>1.1f) target = y;
        const auto &io = ImGui::GetIO();
        if (io.MouseWheel && ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows)) target -= io.MouseWheel*em*3.4f;
        target = std::clamp(target,0.f,ImGui::GetScrollMaxY());
        const float difference = target-y;
        if (std::abs(difference)<.65f) queued = target;
        else queued = motion ? y+difference*(1.f-std::exp(-io.DeltaTime*18.f)) : target;
        ImGui::SetScrollY(queued);
    }
};

inline void scroll_edges(float em,bool motion) {
    auto &draw = *ImGui::GetWindowDrawList();
    const ImVec2 min = draw.GetClipRectMin(), max = draw.GetClipRectMax();
    if (max.x<=min.x || max.y<=min.y) return;
    const float edge = std::min(em * 1.4f, (max.y-min.y) * .25f);
    const float top = reclassified::animated(ImGui::GetID("top scroll fade"),ImGui::GetScrollY()>1,motion,.15f,reclassified::soften);
    const float bottom = reclassified::animated(ImGui::GetID("bottom scroll fade"),
        ImGui::GetScrollMaxY()-ImGui::GetScrollY()>1,motion,.15f,reclassified::soften);
    const ImVec4 shade(.082f,.086f,.098f,.92f);
    const ImU32 clear = IM_COL32(18,19,21,0);
    if (top>0) {
        const ImU32 ink = ui::u32(shade,top);
        draw.AddRectFilledMultiColor(min,ImVec2(max.x,min.y+edge),ink,ink,clear,clear);
    }
    if (bottom>0) {
        const ImU32 ink = ui::u32(shade,bottom);
        draw.AddRectFilledMultiColor(ImVec2(min.x,max.y-edge),max,clear,clear,ink,ink);
    }
}

inline std::string fraction(int value, int total) {
    return value < 0 ? "— / " + std::to_string(total)
                     : std::to_string(value) + " / " + std::to_string(total);
}

inline std::string played_time(uint64_t seconds, bool russian) {
    const auto hours = std::to_string(seconds/3600), minutes = std::to_string(seconds%3600/60);
    if (!seconds) return russian ? "0 мин" : "0 min";
    if (seconds<60) return russian ? "< 1 мин" : "< 1 min";
    if (seconds<3600) return minutes + (russian ? " мин" : " min");
    return hours + (russian ? " ч " : " h ") + minutes + (russian ? " мин" : " min");
}

inline std::string played_days(uint64_t seconds, bool russian) {
    const uint64_t hundredths = (seconds * 100 + 43200)/86400;
    if (!hundredths && seconds) return russian ? "< 0,01 суток" : "< 0.01 days";
    std::string days = std::to_string(hundredths/100);
    if (const auto fraction = hundredths%100) {
        days += russian ? "," : ".";
        days += std::to_string(fraction/10);
        if (fraction%10) days += std::to_string(fraction%10);
    }
    return (seconds*100%86400 ? "≈ " : "") + days + (russian ? " суток" : " days");
}

inline void cup(ImDrawList &draw, ImVec2 p, float size, ImU32 color) {
    const auto at = [&](float x,float y) { return ImVec2(p.x+x*size,p.y+y*size); };
    const ImVec2 bowl[] = {at(.23f,.1f),at(.77f,.1f),at(.71f,.49f),at(.5f,.64f),at(.29f,.49f)};
    draw.AddPolyline(bowl,5,color,1.1f,ImDrawFlags_Closed);
    draw.AddLine(at(.23f,.23f),at(.09f,.23f),color);
    draw.AddLine(at(.09f,.23f),at(.26f,.49f),color);
    draw.AddLine(at(.77f,.23f),at(.91f,.23f),color);
    draw.AddLine(at(.91f,.23f),at(.74f,.49f),color);
    draw.AddLine(at(.5f,.64f),at(.5f,.88f),color);
    draw.AddLine(at(.29f,.89f),at(.71f,.89f),color);
}

template <typename Action, typename SaveAvatar>
void draw(bool russian, View &view, const Summary &summary, const std::string &name,
          const std::string &identifier, int avatar_mode, int avatar_tone, bool busy, bool motion,
          const Action &action, const SaveAvatar &save_avatar) {
    const auto tr = [russian](const char *en,const char *ru) { return russian ? ru : en; };
    const float em = ImGui::GetFontSize();
    const float width = ImGui::GetContentRegionAvail().x;
    const bool wide = width >= 23*em;
    const int earned = std::accumulate(summary.earned.begin(),summary.earned.end(),0);
    const int total = std::accumulate(summary.total.begin(),summary.total.end(),0);
    bool confirm_requested = false;
    ImGui::PushID("profile-dashboard");
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding,em*.94f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding,em*.4f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,ImVec2(em*.83f,em*.85f));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,ImVec2(em*.54f,em*.42f));
    ImGui::PushStyleColor(ImGuiCol_ChildBg,ImVec4(.153f,.157f,.169f,.78f));
    ImGui::PushStyleColor(ImGuiCol_Border,ImVec4(.9f,.9f,.92f,.14f));
    ImGui::PushStyleColor(ImGuiCol_Separator,ImVec4(.29f,.292f,.31f,1));

    ImGui::BeginChild("profile",ImVec2(0,0),ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding,
                      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    ImGui::PushFont(nullptr,em*.83f);
    ImGui::TextColored(reclassified::amber_hint,"%s",tr("Profile","Профиль"));
    ImGui::PopFont();
    ImGui::BeginDisabled(busy);
    const float avatar_size = em*2.58f;
    const auto p = ImGui::GetCursorScreenPos();
    if (ImGui::InvisibleButton("##edit-avatar",ImVec2(avatar_size,avatar_size),ImGuiButtonFlags_EnableNav)) {
        if (!view.appearance) {
            view.avatar_shape = avatar_mode;
            view.avatar_tone = avatar_tone;
            view.rename = false;
        }
        view.appearance = !view.appearance;
    }
    auto &profile_art = *ImGui::GetWindowDrawList();
    const bool avatar_hover = ImGui::IsItemHovered() || ImGui::IsItemFocused() || view.appearance;
    reclassified::profile_avatar(profile_art,ImVec2(p.x+avatar_size*.5f,p.y+avatar_size*.5f),avatar_size*.49f,
                                  avatar_mode,avatar_tone,name,avatar_hover);
    const float badge = reclassified::animated(ImGui::GetID("avatar-pencil"),avatar_hover,motion,.15f,reclassified::soften);
    const ImVec2 badge_center(p.x+avatar_size*.88f,p.y+avatar_size*.88f);
    const ImVec4 badge_dark(.19f,.19f,.21f,1), badge_light(.93f,.92f,.91f,1);
    profile_art.AddCircleFilled(badge_center,em*.47f,ui::u32(reclassified::blend(badge_dark,badge_light,badge)));
    profile_art.AddCircle(badge_center,em*.47f,ui::u32(ImVec4(.5f,.5f,.53f,1)));
    pencil(profile_art,ImVec2(badge_center.x-em*.25f,badge_center.y-em*.25f),em*.5f,
           ui::u32(reclassified::blend(badge_light,badge_dark,badge)));
    ImGui::SetItemTooltip("%s",tr("Change avatar","Изменить аватар"));
    ImGui::SameLine(0,em*.88f);
    const auto edit_at = ImGui::GetCursorScreenPos();
    const float name_font = em*1.27f;
    const float name_width = std::clamp(ImGui::GetFont()->CalcTextSizeA(name_font,FLT_MAX,0,name.c_str()).x,
                                       1.f,std::max(1.f,ImGui::GetContentRegionAvail().x-em*1.65f));
    if (ImGui::InvisibleButton("##edit-name",ImVec2(name_width+em*1.65f,avatar_size),ImGuiButtonFlags_EnableNav)) {
        if (!view.rename) {
            std::snprintf(view.name,sizeof view.name,"%s",name.c_str());
            view.appearance = false;
            view.focus_name = true;
        }
        view.rename = !view.rename;
    }
    const bool name_hover = ImGui::IsItemHovered() || ImGui::IsItemFocused() || view.rename;
    const float edit_hover = reclassified::animated(ImGui::GetID("name highlight"),name_hover,motion,.16f,reclassified::soften);
    profile_art.AddRectFilled(edit_at,ImGui::GetItemRectMax(),ui::u32(ImVec4(1,1,1,.045f*edit_hover)),em*.45f);
    profile_art.AddRect(edit_at,ImGui::GetItemRectMax(),ui::u32(ImVec4(.92f,.90f,.89f,.60f*edit_hover)),em*.45f);
    profile_art.PushClipRect(edit_at,ImVec2(edit_at.x+name_width+em*.14f,edit_at.y+avatar_size),true);
    profile_art.AddText(ImGui::GetFont(),name_font,ImVec2(edit_at.x+em*.12f,edit_at.y+(avatar_size-name_font)*.5f),ui::u32(reclassified::ink),name.c_str());
    profile_art.PopClipRect();
    pencil(profile_art,ImVec2(edit_at.x+name_width+em*.46f,edit_at.y+(avatar_size-em*.72f)*.5f),em*.72f,ui::u32(ui::text));
    ImGui::SetItemTooltip("%s",tr("Edit name","Изменить имя"));
    ImGui::EndDisabled();
    ImGui::Spacing();
    ImGui::Separator();

    ImGui::PushStyleVar(ImGuiStyleVar_CellPadding,ImVec2(em*.48f,em*.08f));
    if (ImGui::BeginTable("profile-actions",2,ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_BordersInnerV |
                          ImGuiTableFlags_NoPadOuterX)) {
        ImGui::TableNextColumn();
        ImGui::BeginDisabled(busy);
        if (command(tr("Import profile","Импортировать"),Command::Import,motion)) action("import","");
        if (command(tr("Export profile","Экспортировать"),Command::Export,motion)) action("export","");
        ImGui::TableNextColumn();
        if (command(tr("Reset progress","Сбросить прогресс"),Command::Reset,motion)) {
            view.confirmation = "reset";
            confirm_requested = true;
        }
        if (command(tr("Delete profile","Удалить профиль"),Command::Delete,motion)) {
            view.confirmation = "delete";
            confirm_requested = true;
        }
        ImGui::EndDisabled();
        ImGui::EndTable();
    }
    ImGui::PopStyleVar();
    if (detail_begin("rename",view.rename,em*(wide ? 8.6f : 9.5f),motion)) {
        ImGui::TextUnformatted(tr("Edit name","Изменить имя"));
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::BeginDisabled(busy);
        if (view.focus_name) { ImGui::SetKeyboardFocusHere(); view.focus_name = false; }
        ImGui::PushStyleColor(ImGuiCol_FrameBg,ImVec4(.071f,.075f,.086f,1));
        const bool submitted = ImGui::InputText("##new-name",view.name,sizeof view.name,
            ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);
        ImGui::PopStyleColor();
        ImGui::PushFont(nullptr,em*.78f);
        ui::muted_wrapped(tr("Up to 24 characters. Start with a letter or digit. Choose a unique name.",
                             "До 24 символов. Начни с буквы или цифры. Имя должно быть уникальным."));
        ImGui::PopFont();
        if ((ui::primary_button(tr("Save","Сохранить")) || submitted) && action("rename",view.name)) view.rename = false;
        ImGui::SameLine();
        if (ImGui::Button(tr("Cancel","Отмена"))) view.rename = false;
        ImGui::EndDisabled();
        detail_end();
    }
    if (detail_begin("appearance",view.appearance,em*(wide ? 7.6f : 10.4f),motion)) {
        ImGui::BeginDisabled(busy);
        if (ImGui::BeginTable("avatar-choices",wide?2:1,ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_NoPadOuterX)) {
            for (bool color : {false,true}) {
                ImGui::TableNextColumn();
                ImGui::PushID(color);
                ImGui::TextColored(ui::accent_hi,"%s",color ? tr("Color","Цвет") : tr("Icon","Значок"));
                for (int i=0;i<4;i++) {
                    if (i) ImGui::SameLine(0,em*.42f);
                    ImGui::PushID(i);
                    const auto corner = ImGui::GetCursorScreenPos();
                    const ImVec2 center(corner.x+em*.87f,corner.y+em*.87f);
                    int &selected = color ? view.avatar_tone : view.avatar_shape;
                    if (ImGui::InvisibleButton("##avatar-choice",ImVec2(em*1.74f,em*1.74f),ImGuiButtonFlags_EnableNav)) selected=i;
                    auto &choices = *ImGui::GetWindowDrawList();
                    if (color) choices.AddCircleFilled(center,em*.72f,reclassified::avatar_fill(i));
                    else reclassified::profile_avatar(choices,center,em*.72f,i,view.avatar_tone,name);
                    if (i==selected || ImGui::IsItemFocused()) choices.AddCircle(center,em*.80f,ui::u32(ui::accent_hi));
                    const char *icons[] = {tr("Initial","Инициал"),tr("Circle","Круг"),tr("Diamond","Ромб"),tr("Bars","Полосы")};
                    const char *tones[] = {tr("Graphite","Графитовый"),tr("Olive","Оливковый"),tr("Steel","Серо-синий"),tr("Bronze","Бронзовый")};
                    ImGui::SetItemTooltip("%s",color ? tones[i] : icons[i]);
                    ImGui::PopID();
                }
                ImGui::PopID();
            }
            ImGui::EndTable();
        }
        if (ui::primary_button(tr("Save","Сохранить")) && save_avatar(view.avatar_shape,view.avatar_tone)) view.appearance = false;
        ImGui::SameLine();
        if (ImGui::Button(tr("Cancel","Отмена"))) view.appearance = false;
        ImGui::EndDisabled();
        detail_end();
    }
    ImGui::EndChild();

    const float summary_width = std::floor((width-ImGui::GetStyle().ItemSpacing.x)*.5f);
    auto card = [&](const char *id,const char *title,bool &expanded,const std::string &value,const std::string &secondary,bool progress) {
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,ImVec2(em*.72f,em*.60f));
        ImGui::BeginChild(id,ImVec2(summary_width,em*5.8f),ImGuiChildFlags_Borders | ImGuiChildFlags_AlwaysUseWindowPadding,
                          ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        ImGui::PopStyleVar();
        const auto corner = ImGui::GetCursorScreenPos();
        const float glyph = em*.8f;
        if (progress) cup(*ImGui::GetWindowDrawList(),corner,glyph,ui::u32(ui::accent_hi));
        else {
            const ImVec2 center(corner.x+glyph*.5f,corner.y+glyph*.53f);
            auto &clock = *ImGui::GetWindowDrawList();
            const auto ink = ui::u32(ui::accent_hi);
            clock.AddCircle(center,glyph*.41f,ink);
            clock.AddLine(ImVec2(center.x,center.y-glyph*.26f),center,ink);
            clock.AddLine(center,ImVec2(center.x+glyph*.21f,center.y+glyph*.12f),ink);
        }
        ImGui::Dummy(ImVec2(glyph,em*.84f));
        ImGui::SameLine(0,em*.32f);
        ImGui::PushFont(nullptr,em*.86f);
        ImGui::TextColored(reclassified::amber_hint,"%s",title);
        ImGui::PopFont();
        const float toggle_size = em*1.72f;
        ImGui::SameLine(ImGui::GetWindowWidth()-ImGui::GetStyle().WindowPadding.x-toggle_size);
        if (ImGui::InvisibleButton("##detail",ImVec2(toggle_size,toggle_size),ImGuiButtonFlags_EnableNav)) expanded = !expanded;
        ImGui::SetItemTooltip("%s", expanded ? tr("Collapse","Свернуть") : tr("Expand","Развернуть"));
        const auto min = ImGui::GetItemRectMin(), max = ImGui::GetItemRectMax();
        const ImVec2 center((min.x+max.x)*.5f,(min.y+max.y)*.5f);
        const bool current = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
        const float hover = reclassified::animated(ImGui::GetID("detail hover"),ImGui::IsItemHovered() || current,motion,.16f,reclassified::soften);
        auto &draw = *ImGui::GetWindowDrawList();
        draw.AddRectFilled(min,max,ui::u32(ImVec4(.85f,.85f,.88f,.045f+.075f*hover)),em*.45f);
        draw.AddRect(min,max,ui::u32(current ? reclassified::amber_hint : ImVec4(.91f,.9f,.89f,.13f+.47f*hover)),em*.45f);
        const float turn = reclassified::animated(ImGui::GetID("detail chevron"),expanded,motion,.16f,reclassified::soften);
        const float angle = 3.14159265f * turn;
        const float c = std::cos(angle), s = std::sin(angle);
        const auto point = [=](float x,float y) { return ImVec2(center.x+c*x-s*y,center.y+s*x+c*y); };
        const ImVec2 chevron[] = {point(-em*.19f,-em*.10f),point(0,em*.10f),point(em*.19f,-em*.10f)};
        draw.AddPolyline(chevron,3,ui::u32(ui::text),1.15f,ImDrawFlags_None);
        ImGui::PushFont(reclassified::emphasis,em*1.26f);
        ImGui::TextUnformatted(progress && total ? std::to_string(earned).c_str() : value.c_str());
        ImGui::PopFont();
        if (progress && total) {
            ImGui::SameLine(0,em*.24f);
            ImGui::PushFont(nullptr,em*.84f);
            ImGui::TextColored(ImVec4(.79f,.79f,.81f,1),"/ %d",total);
            ImGui::PopFont();
        }
        if (!secondary.empty()) {
            ImGui::PushFont(nullptr,em*.72f);
            const float right = ImGui::GetWindowWidth()-ImGui::GetStyle().WindowPadding.x-ImGui::CalcTextSize(secondary.c_str()).x;
            const bool beside = right>=ImGui::GetItemRectMax().x-ImGui::GetWindowPos().x+em*.55f;
            if (beside) ImGui::SameLine(right);
            ImGui::TextColored(reclassified::amber_hint,"%s",secondary.c_str());
            if (beside) {
                const auto p = ImGui::GetItemRectMin();
                draw.AddLine(ImVec2(p.x-em*.44f,p.y),ImVec2(p.x-em*.44f,ImGui::GetItemRectMax().y),ui::u32(ImVec4(1,1,1,.15f)));
            }
            ImGui::PopFont();
        }
        if (progress && total) {
            ImGui::PushStyleColor(ImGuiCol_PlotHistogram,ui::accent);
            ImGui::ProgressBar(float(earned)/float(total),ImVec2(-1,em*.23f),"");
            ImGui::PopStyleColor();
        }
        ImGui::EndChild();
    };
    card("time",tr("Time in game","Время в игре"),view.statistics,
         summary.has_playtime ? played_time(summary.played_seconds,russian) : "—",
         summary.has_playtime ? played_days(summary.played_seconds,russian) : "",false);
    ImGui::SameLine();
    card("trophies",tr("Trophies","Трофеи"),view.trophies,total ? fraction(earned,total) : "—",
         total ? std::to_string(int(100.f*earned/total+.5f))+"%" : "",true);

    if (detail_begin("trophy-details",view.trophies,em*6.4f,motion)) {
        ImGui::TextColored(ui::accent_hi,"%s",tr("Trophy details","Подробнее о трофеях"));
        if (ImGui::SmallButton(tr("All trophies","Все трофеи"))) action("trophies","");
        if (total && ImGui::BeginTable("grades",4)) {
            for (int i=0;i<4;i++) {
                ImGui::TableNextColumn();
                const auto color = codbod_trophy_ui::grade_color(i+1);
                cup(*ImGui::GetWindowDrawList(),ImGui::GetCursorScreenPos(),em*.71f,ui::u32(color));
                ImGui::Dummy(ImVec2(em*.78f,em*.73f)); ImGui::SameLine(0,2);
                ImGui::TextColored(color,"%s",fraction(summary.earned[i],summary.total[i]).c_str());
                ImGui::SetItemTooltip("%s",codbod_trophy_ui::grade_name(i+1,russian));
            }
            ImGui::EndTable();
        }
        detail_end();
    }
    if (detail_begin("play-details",view.statistics,em*(wide ? 10.1f : 13.4f),motion)) {
        ImGui::TextColored(ui::accent_hi,"%s",tr("Game statistics · Lifetime","Игровая статистика · За всё время"));
        ImGui::Separator();
        ImGui::TextColored(ui::accent_hi,"%s",tr("Operations","Операции"));
        if (ImGui::BeginTable("saved-statistics",2)) {
            const auto row = [](const char *title,const std::string &value) {
                ImGui::TableNextRow(); ImGui::TableNextColumn(); ImGui::TextWrapped("%s",title);
                ImGui::TableNextColumn(); ImGui::TextUnformatted(value.c_str());
            };
            row(tr("Completed operations","Операции завершены"),fraction(summary.operations,10));
            row(tr("Completed time trials","Испытания времени пройдены"),fraction(summary.trials,5));
            row(tr("Best wave count","Рекорд по волнам"),summary.waves<0 ? "—" : std::to_string(summary.waves));
            ImGui::EndTable();
        }
        detail_end();
    }

    if (confirm_requested) {
        view.modal_opened = ImGui::GetTime();
        view.modal_closed = -1;
        view.confirm_after = SDL_GetTicks()+5000;
        ImGui::OpenPopup("profile-confirmation");
    } else if (!ImGui::IsPopupOpen("profile-confirmation")) view.confirmation = nullptr;
    const bool closing = view.modal_closed>=0;
    const float elapsed = float(ImGui::GetTime()-(closing ? view.modal_closed : view.modal_opened));
    const float entered = !motion ? 1.f : closing ? view.modal_close_from*(1.f-reclassified::arrive(elapsed/.23f)) :
        reclassified::arrive(elapsed/.23f);
    auto center = ImGui::GetMainViewport()->GetCenter();
    center.y += (1.f-entered)*em*.44f;
    ImGui::SetNextWindowPos(center,ImGuiCond_Always,ImVec2(.5f,.5f));
    ImGui::SetNextWindowSize(ImVec2(std::min(em*21.25f,ImGui::GetIO().DisplaySize.x-em*2.f),0),ImGuiCond_Appearing);
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha,ImGui::GetStyle().Alpha*std::max(.005f,entered));
    ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding,em*.8f);
    ImGui::PushStyleColor(ImGuiCol_PopupBg,ImVec4(.137f,.137f,.149f,.985f));
    if (ImGui::BeginPopupModal("profile-confirmation",nullptr,ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar)) {
        ImGui::GetCurrentContext()->DimBgRatio = entered;
        const auto close = [&] {
            if (motion) {
                view.modal_close_from = entered;
                view.modal_closed = ImGui::GetTime();
            } else {
                view.confirmation = nullptr;
                ImGui::CloseCurrentPopup();
            }
        };
        ImGui::PushStyleVar(ImGuiStyleVar_DisabledAlpha,closing ? 1.f : .55f);
        ImGui::BeginDisabled(closing);
        const bool deleting = view.confirmation && !strcmp(view.confirmation,"delete");
        const bool blocked = deleting && identifier=="default";
        ui::heading(deleting ? tr("Delete this profile?","Удалить профиль?") : tr("Reset progress?","Сбросить прогресс?"),em*1.13f);
        if (blocked) ImGui::TextWrapped("%s",tr("The default profile is protected. Its progress can be reset.",
                                                "Основной профиль нельзя удалить. Его прогресс можно сбросить."));
        else {
            ImGui::TextWrapped(deleting ? tr("Profile %s and its progress will be deleted.","Профиль «%s» и его прогресс будут удалены.")
                                        : tr("Game progress, trophies and playtime for %s will be reset.",
                                             "Прогресс, трофеи и игровое время профиля «%s» будут сброшены."),name.c_str());
            ImGui::TextWrapped("%s",tr("This action cannot be undone in the launcher.","Действие нельзя отменить в лаунчере."));
        }
        const auto now = SDL_GetTicks();
        const auto remaining = now<view.confirm_after ? view.confirm_after-now : 0;
        if (!blocked) {
            const auto seconds = static_cast<unsigned>((remaining+999)/1000);
            if (remaining) ImGui::TextColored(ui::accent_hi,tr("Confirm in %u s","Подтверждение через %u с"),seconds);
            else ImGui::TextColored(ui::accent_hi,"%s",tr("Ready to confirm","Можно подтвердить"));
            ImGui::PushStyleColor(ImGuiCol_PlotHistogram,ImVec4(.88f,.53f,.47f,1));
            ImGui::ProgressBar(1.f-float(remaining)/5000.f,ImVec2(-FLT_MIN,em*.20f),"");
            ImGui::PopStyleColor();
        }
        if (!closing && (ImGui::Button(blocked ? tr("Close","Закрыть") : tr("Cancel","Отмена")) ||
                         ImGui::IsKeyPressed(ImGuiKey_Escape,false))) close();
        else if (closing) ImGui::Button(blocked ? tr("Close","Закрыть") : tr("Cancel","Отмена"));
        ImGui::SetItemDefaultFocus();
        if (!blocked) {
            ImGui::SameLine();
            ImGui::BeginDisabled(remaining!=0 || busy);
            ImGui::PushStyleColor(ImGuiCol_Button,ImVec4(.59f,.24f,.21f,1));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered,ImVec4(.72f,.31f,.26f,1));
            const bool confirmed = ImGui::Button(deleting ? tr("Delete","Удалить") : tr("Reset","Сбросить"));
            ImGui::PopStyleColor(2);
            ImGui::EndDisabled();
            if (confirmed && !closing && view.modal_closed<0 && !remaining && !busy && view.confirmation &&
                action(view.confirmation,identifier)) close();
        }
        ImGui::EndDisabled();
        ImGui::PopStyleVar();
        if (closing && elapsed>=.23f) {
            view.confirmation = nullptr;
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
    ImGui::PopStyleColor(4);
    ImGui::PopStyleVar(6);
    ImGui::PopID();
}

} // namespace codbod_profile_dashboard
#endif
