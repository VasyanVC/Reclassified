"""Package the approved local Classic Cascade artwork, layout and interaction code for WebView2."""
import argparse
import hashlib
import json
import re
from base64 import b64decode, b64encode
from pathlib import Path
import runpy
import shutil
import sys

HERE = Path(__file__).resolve().parent
PALETTE = (HERE / "launcher-palette.css").read_text(encoding="utf-8")
ROOT = HERE.parents[2]
REFERENCE = ROOT / "report/launcher-corner-panel-2026-12-05/index.html"
ARCHIVE = ROOT / "library/nativ/decrypted/PCSB00232/app0_patched/archive"
sys.path.insert(0, str(HERE))
from hud_artwork import load_artwork
from sound_previews import sound_previews
from mission_previews import read_catalog, stage_assets
from graphics_gallery import read_gallery


def build_hud_editor(missions=None):
    html = (ROOT / "report/hud-editor-10.html").read_text(encoding="utf-8")
    # The outer translator owns stock labels. Preserve user text in the iframe,
    # including a preset whose name matches an action such as "Save".
    for before, after in (
        ("$('#hud-preset-toggle').setAttribute('aria-label','Пресет HUD: '+label);",
         """const toggle=$('#hud-preset-toggle');
  toggle.toggleAttribute('data-preset-name',!Object.hasOwn(builtInPresets,presetId));
  toggle.setAttribute('aria-label',(desktop?.presetCaption??'Пресет HUD')+': '+label);"""),
        ("button.dataset.preset=id;",
         """button.dataset.preset=id;
    if(!Object.hasOwn(builtInPresets,id))button.dataset.presetName='';"""),
    ):
        if html.count(before) != 1:
            raise ValueError(f"HUD preset template changed near {before}")
        html = html.replace(before, after, 1)
    layout = (ROOT / "port/nativ/runtime/ui/codbod_hud_layout.h").read_text(encoding="utf-8")
    widgets = re.findall(r'\{"([a-z_]+)",\s*"([^"]+)",\s*"[^"]+",\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+)\}', layout)
    content = json.loads(re.search(r"^const content=(.*);$", html, re.M)[1])
    if [[int(n) for n in widget[2:]] for widget in widgets] != [entry[1] for entry in content["widgets"]]:
        raise ValueError("HUD editor widgets must match native HUD order and bounds")
    native_ids = re.findall(r"CODBOD_[A-Z_]+", layout.split("enum CodBodHudElement {", 1)[1].split("CODBOD_HUD_COUNT", 1)[0])
    anchors = re.findall(r"\{(CODBOD_[A-Z_]+),\s*(\d+),\s*(\d+),\s*(-?\d+)\}",
                         layout.split("codbod_hud_prompt_anchors[] = {", 1)[1].split("};", 1)[0])
    if len(anchors) != native_ids.index("CODBOD_STEADY_KEY") - native_ids.index("CODBOD_TACTICAL_KEY") + 1:
        raise ValueError("Missing HUD prompt anchors")
    content["promptAnchors"] = {native_ids.index("CODBOD_TACTICAL_KEY") + i: [native_ids.index(owner), int(x), int(y), int(side)]
                                for i, (owner, x, y, side) in enumerate(anchors)}
    content["postureKey"] = {
        axis: int(re.search(rf"\bCODBOD_POSTURE_KEY_{suffix}\s*=\s*(-?\d+)", layout)[1])
        for axis, suffix in (("x", "X"), ("y", "OFFSET"), ("halfHeight", "HALF_HEIGHT"))
    }
    content["weaponSlotsKeyX"] = int(re.search(r"\bCODBOD_WEAPON_SLOTS_KEY_X\s*=\s*(\d+)", layout)[1])
    labels = {
        "Интерфейс (HUD)": "Interface (HUD)",
        "Пресет HUD": "HUD preset",
        "Современный": "Modern", "Без HUD": "No HUD",
        "Создать пресет": "Create preset",
        "Создать": "Create",
        "Название": "Name",
        "Отмена": "Cancel",
        "Сброс": "Reset",
        "Пресет создан": "Preset created",
        "Удобства": "Quality of life",
        "Элементы интерфейса (HUD)": "Interface elements (HUD)",
        "Подсказка к кнопке": "Button prompt",
        "Подсказка: ": "Button prompt: ",
        "Подс.": "Hint",
        "Элемент": "Element",
        "Категории удобств": "Quality-of-life categories",
        "Убийства": "Eliminations",
        "Стойка": "Stance",
        "Кнопки снаряжения": "Equipment buttons",
        "Смена оружия": "Weapon switching",
        "Положение задаёт маркер попадания": "Position follows the hit marker",
        "Сообщения и действия": "Messages and actions",
        "Миссия и счёт": "Mission and score",
        "Боевые индикаторы": "Combat indicators",
        "Текст": "Text",
        "Оружие и боеприпасы": "Weapons and ammunition",
        "Боевые сигналы": "Combat indicators",
        "Маркер убийства": "Elimination marker",
        "Индикатор стойки": "Stance indicator",
        "Подсказки кнопок снаряжения": "Equipment button prompts",
        "Подсказка смены оружия": "Switch weapon prompt",
        "Последнее изменение отменено": "Last change undone",
        "Отменить последнее действие": "Undo last change",
        "↶ Назад": "↶ Undo",
        "Браузер заблокировал локальное сохранение": "Local storage is unavailable",
        "Элементы HUD": "HUD elements",
        "Поиск по элементам HUD": "Search HUD elements",
        "Сохранить": "Save",
        "Сбросить": "Reset",
        "Категории": "Categories",
        "Параметры и просмотр HUD": "HUD settings and preview",
        "Игровой кадр": "Gameplay frame",
        "Масштаб элемента": "Resize element",
        "верхний левый угол": "top left",
        "верхний правый угол": "top right",
        "нижний левый угол": "bottom left",
        "нижний правый угол": "bottom right",
        "Оригинал": "Original",
        "Настроенный": "Custom",
        "Граница сравнения": "Comparison divider",
        "Граница сравнения: настроенный слева, оригинал справа": "Comparison divider, custom on the left and original on the right",
        "Кадры предпросмотра": "Preview frames",
        "Вывести во весь экран": "Full-screen preview",
        "Выйти из полноэкранного просмотра": "Exit full-screen preview",
        "Предыдущий кадр": "Previous frame",
        "Следующий кадр": "Next frame",
        "Режим предпросмотра": "Preview mode",
        "Сравнение": "Compare",
        "Операции (Сюжетные миссии)": "Operations (Story missions)",
        "Испытание на время (Спецоперации)": "Time Trials (Special operations)",
        "Противники (Выживание)": "Hostiles (Survival)",
        "Навигация": "Navigation",
        "Задачи и ход матча": "Objectives and match progress",
        "Боеприпасы": "Ammunition",
        "Снаряжение": "Equipment",
        "Боевые уведомления": "Combat notifications",
        "Текст и взаимодействие": "Text and interaction",
        "Прицел": "Crosshair",
        "Подсказки ПК": "PC prompts",
        "Счётчик противников": "Hostile counter",
        "Счёт испытания": "Trial score",
        "Режим игры": "Game mode",
        "Режимы игры": "Game modes",
        "Действия с общим пресетом HUD": "Shared HUD preset actions",
        "Сохранить общий пресет HUD": "Save shared HUD preset",
        "Отменить последнее изменение HUD": "Undo the last HUD change",
        "Сбросить общий пресет HUD": "Reset shared HUD preset",
        "Действия с HUD": "HUD actions",
        "Сохранить текущий пресет HUD": "Save current HUD preset",
        "Сбросить выбранный элемент": "Reset selected element",
        "Отменить": "Undo",
        "Операции": "Operations",
        "Испытание на время": "Time Trials",
        "Противники": "Hostiles",
        "Скрыть ": "Hide ",
        "Показать ": "Show ",
        "Вкл": "On",
        "Выкл": "Off",
        "Элементы не найдены в этом режиме": "No matching elements in this mode",
        "Масштаб": "Scale",
        "Показывать элемент": "Show element",
        " вручную": " value",
        "Настройки просмотра": "Preview settings",
        "Сетка 1%": "1% grid",
        "Рамки снаряжения": "Equipment frames",
        "Частично": "Partial",
        "Сбросить элемент": "Reset element",
        "Этот элемент появляется по событию. Здесь показан пример.": "This element appears during gameplay events. This is a sample.",
        "элемент показан": "shown",
        "элемент скрыт": "hidden",
        "Элемент сброшен": "Element reset",
        "Восстановлен оригинальный HUD": "Original HUD restored",
        "HUD сохранён для активного профиля": "HUD saved for the active profile",
        "Режимы меняют кадр предпросмотра. Настройки HUD общие для всех режимов профиля.": "Game modes select the preview scene. The profile uses one HUD layout across modes.",
    }
    hud_source = runpy.run_path(str(HERE / "hud_source_art.py"))
    source_art = hud_source["build_art"]
    artwork = load_artwork(ARCHIVE)
    grenade_count_dx = int(re.search(r"\bCODBOD_GRENADE_COUNT_DX\s*=\s*(-?\d+)", layout)[1])
    lethal_count_dx = int(re.search(r"\bCODBOD_LETHAL_GRENADE_COUNT_DX\s*=\s*(-?\d+)", layout)[1])
    streak_count_dx = int(re.search(r"\bCODBOD_STREAK_COUNT_DX\s*=\s*(-?\d+)", layout)[1])
    streak_art_dx = int(re.search(r"\bCODBOD_STREAK_ART_DX\s*=\s*(-?\d+)", layout)[1])
    versions = {}
    for language in ("ru", "en"):
        english = language == "en"
        localized = dict(content)
        for updated in (False, True):
            shared_art, thumbs, outlines, stock_lines, frame_art, bound_prompts, mode_art = source_art(
                ARCHIVE, english, grenade_count_dx=grenade_count_dx, lethal_count_dx=lethal_count_dx,
                streak_count_dx=streak_count_dx,
                streak_art_dx=streak_art_dx, reviewed=artwork if updated else None)
            visual = {
                "art": {**content["art"], **{str(i): art for i, art in shared_art.items()}},
                "thumbnails": thumbs, "modeArt": mode_art, "outlinedArt": outlines,
            }
            if not updated:
                localized.update(visual, stockLines=stock_lines, frameDecoration=frame_art, **bound_prompts)
            else:
                localized["reviewedArt"] = {
                    "art": {key: value for key, value in visual["art"].items() if value != localized["art"].get(key)},
                    "thumbnails": {key: value for key, value in thumbs.items() if value != localized["thumbnails"].get(key)},
                    **{name: {mode: {key: value for key, value in group.items()
                                    if value != localized[name][mode].get(key)}
                              for mode, group in visual[name].items()}
                       for name in ("modeArt", "outlinedArt")},
                }
        localized["frameArt"] = {
            mode: [
                {i: art for i, art in frame.items() if i in ("0", "3")}
                for frame in content["frameArt"][mode]
            ]
            for mode in mode_art
        }
        if missions:
            for mode, scenes in missions.items():
                frames = [scene for scene in scenes if scene.get("stock") and (scene.get("custom") or scene.get("clean"))]
                if not frames:
                    continue
                localized["scenes"] = {**localized["scenes"], mode: [scene.get("custom") or scene["clean"] for scene in frames]}
                localized["stockScenes"] = {**localized["stockScenes"], mode: [scene["stock"] for scene in frames]}
                localized["outlinedStockScenes"] = {**localized.get("outlinedStockScenes", {}), mode: []}
                localized["frameArt"][mode] = []
                localized.setdefault("capturedModes", []).append(mode)
        localized["widgets"][16][0] = "Подбор и взаимодействие"
        localized["widgets"][25][0] = "Мало патронов"
        localized["widgets"][26][0] = "Задержка дыхания"
        localized["widgets"][28][0] = "Боезапас модуля"
        version = html
        if english:
            version = version.replace('lang="ru"', 'lang="en"', 1)
            localized["widgets"] = [[widget[1], entry[1]] for widget, entry in zip(widgets, content["widgets"])]
            localized["widgets"][25][0] = "Low ammo"
            localized["widgets"][26][0] = "Hold breath"
            localized["widgets"][28][0] = "Underbarrel ammo"
            version = re.sub("|".join(map(re.escape, sorted(labels, key=len, reverse=True))),
                             lambda match: labels[match[0]], version)
        panel_css = (HERE / "hud-panel.css").read_text(encoding="utf-8")
        panel_js = (HERE / "hud-panel.js").read_text(encoding="utf-8")
        version = version.replace("</head>", f"<style>{panel_css}\n{PALETTE}</style></head>")
        version = version.replace("</script>", f"{panel_js}</script>")
        versions[language] = re.sub(r"^const content=.*;$",
                                    lambda _: "const content=" + json.dumps(localized) + ";", version, flags=re.M)
    return versions, [widget[0] for widget in widgets]


def build(assets=None):
    if assets is None:
        assets = {}

    def optional_asset(name, data):
        path = "on-demand/" + name
        assets[path] = data
        return path

    html = REFERENCE.read_text(encoding="utf-8")
    missions, _ = read_catalog()
    for adapter in ("profile", "settings", "controls"):
        html = runpy.run_path(str(HERE / f"cascade_{adapter}.py"))["transform"](html)

    start = html.index("function findResults(")
    end = html.index("function enabledCheats()", start)
    html = html[:start] + (HERE / "search.js").read_text(encoding="utf-8-sig") + "\n" + html[end:]

    def replace(before, after):
        nonlocal html
        if html.count(before) != 1:
            raise ValueError(f"Updated desktop template needs review near {before[:80]}")
        html = html.replace(before, after, 1)

    def between(start, end, contents):
        first = html.index(start)
        last = html.index(end, first + len(start))
        replace(html[first:last], contents.rstrip() + "\n")

    replace("let homeLanguage = 'ru';\ntry { if (localStorage.getItem(homeLanguageKey)==='en') homeLanguage='en'; } catch {}",
            """let legacyLauncherLanguage=null;
try {
  const savedLanguage=localStorage.getItem(homeLanguageKey);
  if (savedLanguage==='ru' || savedLanguage==='en') legacyLauncherLanguage=savedLanguage;
} catch {}
let homeLanguage=legacyLauncherLanguage??'ru';""")
    replace("try { localStorage.setItem(homeLanguageKey,homeLanguage); } catch {}",
            "commitRaw({launcher_language:launcherLocale},false);")

    # Match the setup wizard and the help section in all launcher languages.
    replace("setupHeading:['Подготовка игры','Game preparation']", "setupHeading:['Подготовка игры','Game setup']")
    # Keep large optional content out of the initial document and JS heap.
    catalog = json.JSONDecoder().raw_decode(html.split("const catalogue = ", 1)[1])[0]
    for trophy in catalog["trophies"]:
        image = trophy["image"]
        if not image.startswith("data:image/png;base64,"):
            raise ValueError("Unexpected trophy icon format")
        path = optional_asset(f"trophy-{int(trophy['id'])}.png", b64decode(image.split(",", 1)[1], validate=True))
        html = html.replace(image, path)

    # The unified portraits are already framed for the full square.
    between("const portraitScale = {", "};", "const portraitScale = {")
    catalog_text = (HERE / 'avatars.json').read_text(encoding='utf8').strip()
    between("const avatarTypes = {", "};", "const avatarTypes = " + catalog_text[:-1])
    artwork = {
        file.stem: optional_asset(file.name, file.read_bytes())
        for file in sorted((HERE / "avatar-artwork").glob("*.webp"))
    }
    expected_avatars = set(json.loads(catalog_text))
    # The profile grid is independent of persistent codes and native atlas slots.
    portrait_order = (
        "sprinter engineer surveyor radio-tech strategist scout mechanic pathfinder "
        "taylor karma marshall hendricks salazar farid steiner kravchenko dragovich "
        "belinski richtofen dempsey takeo misty marlton stuhlinger russman maxis weaver"
    ).split()
    if sorted(portrait_order) != sorted(expected_avatars):
        raise ValueError("Profile grid must include every portrait exactly once")
    replace("Object.entries(avatarTypes).map(([id,[,ru,en]])=>",
            json.dumps(portrait_order) + ".map(id=>[id,avatarTypes[id]]).map(([id,[,ru,en]])=>")
    if not expected_avatars or set(artwork) != expected_avatars:
        raise ValueError("Launcher avatar artwork must match the profile avatar catalogue")
    replace("const avatarArtwork = {};", "const avatarArtwork = " + json.dumps(artwork) + ";")

    vita_logo = "library/nativ/decrypted/PCSB00232/app0_patched/sce_sys/livearea/contents/startup.png"
    from io import BytesIO
    from hud_source_art import png_image
    # Embed the game's title artwork without the LiveArea card or letter masks.
    artwork_png = BytesIO()
    png_image(ARCHIVE / "textures/ui/ui_mnu_logo_callofduty.p2t").save(artwork_png, format="PNG")
    logo = b64encode(artwork_png.getvalue()).decode("ascii")
    replace(f'../../{vita_logo}', f'data:image/png;base64,{logo}')
    if missions:
        catalog = json.dumps(missions, ensure_ascii=False).replace("<", r"\u003c")
        replace("const launcherMissionPreviews=null;", "const launcherMissionPreviews=" + catalog + ";")
    if missions and any(scene.get("clean") for scene in missions["operations"]):
        # The template also carries five base64 demo frames. Their fallback
        # branch is unreachable when the packaged scene list is populated.
        start = "const calibrationFrames=displayMissionScenes.length ? displayMissionScenes.map(scene=>scene.clean) : ["
        between(start, "function calibrationValue(", "const calibrationFrames=displayMissionScenes.map(scene=>scene.clean);")
    if missions and any(scene.get("fov") for scene in missions["operations"]):
        replace("../../library/launcher-artwork/fov-operation-2.webp", "")
    else:
        fov_frames = "library/launcher-artwork/fov-operation-2.webp"
        frames = b64encode((ROOT / fov_frames).read_bytes()).decode("ascii")
        replace(f'../../{fov_frames}', f'data:image/webp;base64,{frames}')

    replace("<head>", """<head>
<meta http-equiv="Content-Security-Policy" content="default-src 'none'; script-src 'unsafe-inline'; style-src 'unsafe-inline'; img-src 'self' data:; frame-src 'self'; font-src data:; media-src 'self' data:; form-action 'none'; base-uri 'none'">""")
    title = html[html.index("<title>"):html.index("</title>")+8]
    replace(title, "<title>Reclassified</title>")
    replace("</head>", """<style>
html,body {padding:0; margin:0; overflow:hidden; scrollbar-gutter:auto}
reclassified-hud-editor {display:block}
reclassified-hud-editor iframe:popover-open {
  position:fixed;inset:0;width:100vw!important;height:100dvh!important;margin:0;background:#090a0d;color-scheme:dark
}
.review {margin:0; width:100%; max-width:none}
#launcher.shell {height:100dvh; min-height:0; max-height:none; width:100%; border:0; border-radius:0}
html:not([data-window-maximized]) #launcher.shell {border-radius:9px;overflow:hidden}
.home-preview-controls,.update-lab,.account-preview-note {display:none!important}
#profile-panel[data-design="columns"] {--layout-width:540px}
#profile-panel[data-portrait-layout] {
  --identity-size:60px; --identity-name-size:21px; --identity-label-size:13px;
  --identity-gap:20px; --identity-action-gap:12px; --identity-edit-width:105px;
}
#profile-panel #profile-page-title {font-size:clamp(17px,2.1cqw,20px)}
#profile-panel[data-portrait-layout] .live-player .profile-section-label {margin-bottom:7px}
#profile-panel[data-portrait-layout] .profile-manager {padding-block-start:8px}
#profile-panel .dashboard-summaries .grid-card {min-height:74px;padding:8px 10px}
#profile-panel .dashboard-summaries .stat-value {font-size:clamp(20px,2.5cqw,25px)}
#profile-panel .live-player .live-edit-trigger {min-height:32px}
@media(max-width:495px) {
  #profile-panel[data-portrait-layout] {--identity-edit-width:0px;--identity-action-gap:6px;--identity-gap:6px}
}

@media(max-height:540px) { #content .tg {grid-template-rows:auto auto minmax(72px,1fr)} }
@supports selector(details::details-content) and (interpolate-size:allow-keywords) {
  #content details.display-section {interpolate-size:allow-keywords}
  #content details.display-section::details-content {
    block-size:0;opacity:0;overflow:clip;
    transition:block-size 240ms cubic-bezier(.2,.8,.24,1),opacity 180ms ease,content-visibility 240ms allow-discrete;
  }
  #content details.display-section[open]::details-content {block-size:auto;opacity:1}
}
:is(#dialog,#game-setup) {
  opacity:0;transform:translateY(7px) scale(.98);
  transition:opacity 190ms ease,transform 240ms cubic-bezier(.2,.8,.24,1),
    display 240ms allow-discrete,overlay 240ms allow-discrete;
}
:is(#dialog,#game-setup)[open] {opacity:1;transform:none}
:is(#dialog,#game-setup)::backdrop {
  opacity:0;transition:opacity 190ms ease,display 240ms allow-discrete,overlay 240ms allow-discrete;
}
:is(#dialog,#game-setup)[open]::backdrop {opacity:1}
@starting-style {
  :is(#dialog,#game-setup)[open] {opacity:0;transform:translateY(7px) scale(.98)}
  :is(#dialog,#game-setup)[open]::backdrop {opacity:0}
}
@media(prefers-reduced-motion:reduce) {
  #content details.display-section::details-content,:is(#dialog,#game-setup),:is(#dialog,#game-setup)::backdrop {transition:none}
}
body[data-boot]:not([data-boot=painted]) .review {visibility:hidden}
#boot-state {position:fixed; z-index:999; inset:0; display:grid; place-content:center; gap:12px; text-align:center; background:#141516; color:#dedede; font:500 15px Onest, sans-serif}
#boot-state[hidden],#boot-state span:empty {display:none}
#boot-state > svg {display:block; justify-self:center; width:clamp(64px,10vmin,92px); height:auto}
#boot-state button {justify-self:center; padding:8px 18px; border-radius:7px}
</style></head>""")
    boot_icon = (ROOT / "port/nativ/assets/brand/reclassified-app-icon.svg").read_text(encoding="utf-8").strip()
    replace("<body>", f"""<body data-boot><div id="boot-state" role="status" aria-label="Reclassified">{boot_icon}<span></span><button hidden type="button">Повторить</button></div>""")
    between("const defaultState =", "let hudIndex", "let state = {profiles:[newProfile('')],selected:0};")
    between("const demoGameStats =", "const combatItems", "")
    between("const persist = ", "const letter =", "")
    replace("startProfilePreview();", "// Desktop bootstrap runs after all components register.")
    replace("['Выкл.', 'FPS', 'Подробно']", "['Выкл.', 'FPS', 'Подробно', 'Ритм кадров', 'Система', 'Компактный']")
    replace("'Подробно':'graphicsDetailed'", "'Подробно':'graphicsDetailed','FPS':'osdOnly','Ритм кадров':'osdPacing','Система':'osdSystem','Компактный':'osdCompact'")
    replace("graphicsDetailed:['Подробно','Detailed'],", "graphicsDetailed:['Подробно','Detailed'], osdOnly:['Только FPS','FPS only'], osdPacing:['Ритм кадров','Frame pacing'], osdSystem:['Система','System'], osdCompact:['Компактный','Compact'],")
    between("function syncGraphicsMonitor() {", "function stepGraphicsScene(", (HERE / "monitor-profiles.js").read_text(encoding="utf-8"))
    replace("const iconPaths = {", """const iconPaths = {
  unlocked: '<rect x="2" y="10" width="14" height="10" rx="2"/><path d="M13 10V7a4.5 4.5 0 0 1 9 0v1M9 14v2"/>',""")
    replace("[['earned',tr('Полученные','Earned')],['locked',tr('Закрытые','Locked')]]",
            "[['locked',tr('Закрытые','Locked')],['earned',tr('Открытые','Earned')]]")
    replace('aria-pressed="${trophyFilter===key}">${label}</button>',
            """aria-pressed="${trophyFilter===key}">${icon(key==='earned'?'unlocked':'lock','status-lock')}${label}</button>""")
    replace("function trophyProgress(id, earned, lang) {", """
const trophyCount=(value,total)=>`<span class="earned-count" data-complete="${total>0&&value===total}"><em>${value}</em> <span>/</span> <em>${total}</em></span>`;
function trophyProgress(id, earned, lang) {""")
    replace("<small>${count} / ${total}</small></span>", "<small>${trophyCount(count,total)}</small></span>")
    replace("${count} / ${group.length}", "${trophyCount(count,group.length)}")
    for tag in ("span", "strong"):
        replace("<"+tag+">${earned.size} / ${records.length}</"+tag+">",
                "<"+tag+">${trophyCount(earned.size,records.length)}</"+tag+">")
    replace("${icon('check','account-row-check')}", "")
    # A modal dialog sits above the page feedback layer. Reuse its notice
    # animation with a separate live region and timer inside the dialog.
    replace("#feedback { position: fixed;", "#feedback,#setup-feedback { position: fixed;")
    replace("#feedback:empty {", "#feedback:empty,#setup-feedback:empty {")
    replace("if (location.hash !== '#content') render(true);", "if (location.hash !== '#content') routeWithSettingsCheck();")
    replace("null:nativeSnapshot?.trophyProgress?.[id];",
            "null:(nativeSnapshot?.trackedTrophyProgress?.[id]??nativeSnapshot?.trophyProgress?.[id]);")
    replace("let feedbackTimer;", "const feedbackTimers=new WeakMap();")
    replace("  const feedback = byId('feedback');", "  const feedback = gameSetup.open?byId('setup-feedback'):main.querySelector('.intro-feedback')??byId('feedback');")
    replace("clearTimeout(feedbackTimer);", "clearTimeout(feedbackTimers.get(feedback));")
    replace("feedbackTimer = setTimeout(() => {", "feedbackTimers.set(feedback,setTimeout(() => {")
    replace("  },3140);", "  },3140));")
    # During a cancelled exit previousPage names the destination of the old
    # animation. The mounted surface still owns the frames until replacement.
    replace("    main.innerHTML=settingsPanel(page);", """    const proof=main.querySelector('[data-graphics-frame]')?detachGraphicsComparison(page):null;
    if(page==='graphics' && (entering || previousPage!==page)) settingsFolds.delete('graphics-render');
    main.innerHTML=settingsPanel(page);
    if (proof) attachGraphicProof(proof);
    if(page==='hud' && (entering || previousPage!==page) && !reduceMotion.matches)
      main.querySelector('reclassified-hud-editor')?.setAttribute('data-enter','');""")
    replace("settings: ['display', 'graphics', 'controls', 'hud', 'sound']",
            "settings: ['sound', 'display', 'graphics', 'controls', 'hud']")
    replace("</head>", "<style>" + (HERE / "setup.css").read_text(encoding="utf-8") + "</style></head>")
    replace("['playstation','PlayStation'],['xbox','Xbox'],['nintendo','Nintendo']",
            "['playstation','Gaming Station'],['xbox','Play Box'],['nintendo','Portable Console']")
    html = html.replace('class="vita-layout-field"', '''class="vita-layout-field" data-pad-theme="'+chosenLayout+'"''')
    replace("const control=row(homeText('sharp'),slider('sharp',homeText('sharp'),",
            "const label='AMD FidelityFX ('+homeText('sharp')+')'; const control=row(label,slider('sharp',label,")
    replace("</head>", "<style>" + (HERE / "controller-preview.css").read_text(encoding="utf-8") + "</style></head>")
    replace("antiAlias:['Сглаживание','Anti-aliasing']", "antiAlias:['Сглаживание (SMAA)','Anti-aliasing (SMAA)']")
    replace("antiAlias: ['Сглаживание','SMAA 1'", "antiAlias: ['Сглаживание (SMAA)','SMAA 1'")
    replace("['SMAA 1','SMAA 2','SMAA 3','SMAA 4']", "['Выкл.','SMAA 1','SMAA 2','SMAA 3','SMAA 4']")
    between("  const prepStatus=prep.querySelector('.home-child-status');",
            "function applyPreviewSources(", """
  syncPreparationStatus(prep,gameSetup.dataset.busy?'working':filesReady?'complete':'idle');
  syncPreparationStatus(shaders,shaderStage);
}

function syncPreparationStatus(button,stage) {
  const status=button.querySelector('.home-child-status');
  const working=stage==='working';
  button.setAttribute('aria-busy',String(working));
  status.toggleAttribute('data-spin',working);
  const ready=stage==='complete';
  status.classList.toggle('is-ready',ready);
  if (ready) {
    status.innerHTML=icon('check');
  } else if (!status.querySelector('.pending-ring')) {
    const glyph=byId('release-refresh').querySelector('svg').cloneNode(true);
    glyph.classList.add('pending-ring','shader-refresh');
    status.replaceChildren(glyph);
  }
}

""")
    # Keep the stored scale and filter keys intact. Compact only the visible labels.
    replace("width+' × '+height", "width+'x'+height")
    for size in ("960 × 544", "1920 × 1088", "2880 × 1632", "3840 × 2176"):
        html = html.replace(size, size.replace(" × ", "x"))
    # Keep one picker for the original profile fields, the shadow bundle and OSD.
    between("function graphicsPicker(", "function setGraphicsPickerOpen(", "")
    replace("""    panel.querySelector('[aria-pressed="true"]').focus({preventScroll:true});""",
            """    (panel.querySelector('[aria-pressed="true"]') ?? panel.querySelector('[data-graphics-option]')).focus({preventScroll:true});""")
    replace("homeText(control.dataset.setting)+' · '+label", "homeText(trigger.dataset.graphicsMenu)+' · '+label")
    replace("""return '<div class="graphics-page">'+graphicsRender()+graphicsSharpness()+graphicsMonitor()+'</div>';""",
            "return mosaicPage();")
    replace("const proof=main.querySelector('[data-graphics-frame]')", """const blank=page===previousPage && main.querySelector('.mosaic-blank');
    const proof=main.querySelector('[data-graphics-frame]')""")
    replace("if (proof) attachGraphicProof(proof);", """if (proof) attachGraphicProof(proof);
    else if(blank && blank.owner===nativeSnapshot?.active && main.querySelector('.mosaic-view')) {
      main.querySelector('.quality-select').dataset.initialized='';
      emptyMosaic();
    }""")
    replace("const settingControl=Object.hasOwn(fields,focusId)",
            "const settingControl=graphicsFocus(focusId) ?? (page==='cheats' && focusId ? main.querySelector('[data-local-cheat='+CSS.escape(focusId)+']') : null) ?? (Object.hasOwn(fields,focusId)")
    replace(": null;\n    const control=settingControl ??", ": null);\n    const control=settingControl ??")
    replace("if(control){\n      revealSetting(control);", """if(control?.closest('.graphics-page')) focusGraphicsControl(control);
    else if(control){
      revealSetting(control);""")
    replace("graphicsAaNote:['Сглаживает края объектов и тонкие линии.','Smooths jagged edges and thin lines.']",
            "graphicsAaNote:['Чем выше уровень, тем больше слабоконтрастных границ сглаживается.','Higher levels smooth more low-contrast edges.']")
    # Resolve the heavy captures only when copying or validating them.
    gallery, gallery_assets = read_gallery()
    for name, path in gallery_assets.items():
        optional_asset(name, path)
    between("function syncGraphicsSharpness() {", "// Coordinates are fractions", "")
    between("function stepGraphicsScene(frame,direction) {", "// Vita art attribution", "")
    # Keep a single CAS implementation for the Vulkan and WebGL preview paths.
    cas = (ROOT / "port/nativ/runtime/gfx/shaders/cas.frag").read_text(encoding="utf-8")
    cas = """#version 300 es
precision highp float;
uniform sampler2D t;
struct PostU { vec2 rcp; vec2 origin; vec4 k; vec4 grade; vec4 color; vec4 tones; };
uniform PostU u;
out vec4 o;
vec3 tap(vec2 uv) { return textureLod(t, uv, 0.0).rgb; }
""" + cas[cas.index("void main() {"):]
    between("function graphicsRender() {", "function graphicsMonitor() {",
            "const graphicsCasSource = " + json.dumps(cas) + ";\n" +
            "const graphicsGallery = " + json.dumps(gallery, separators=(",", ":")) + ";\n" +
            (HERE / "graphics-presets.js").read_text(encoding="utf-8") + "\n" +
            (HERE / "graphics-gallery.js").read_text(encoding="utf-8"))
    replace("    setGraphicsPickerOpen(picker,false,true);\n  } else if (control.hasAttribute('data-graphics-reset'))",
            "    setGraphicsPickerOpen(picker,false,true);\n    syncGraphicsPreset(trigger.dataset.graphicsMenu);\n  } else if (control.hasAttribute('data-graphics-reset'))")
    replace("params().sharp=value;\n    syncGraphicsSharpness();", "params().sharp=value;\n    syncGraphicsSharpness(true);")
    replace("params().sharp=fields.sharp[1];\n    persist();\n    syncGraphicsSharpness();",
            "params().sharp=fields.sharp[1];\n    persist();\n    syncGraphicsSharpness(true);")
    replace("frames:{sharp:0,monitor:0},split:50", "frames:{sharp:0,monitor:0,gallery:0},split:50,gallerySplit:50")
    replace("fov:'--compare-pos',sharp:'--graphics-split'", "fov:'--compare-pos',sharp:'--graphics-split',gallery:'--graphics-split'")
    replace("  else graphicsPreviewState.split=position;", "  else if(kind==='gallery') graphicsPreviewState.gallerySplit=position;\n  else graphicsPreviewState.split=position;")
    replace(".graphics-effect { filter:url(#graphics-sharp-filter); }", "")
    replace("</head>", "<style>" + (HERE / "graphics-presets.css").read_text(encoding="utf-8") + "</style></head>")
    replace("</head>", """<style>
/* Common rhythm for overlay actions and form controls; leave the HUD canvas in game units. */
:root {--ui-unit:4px;--ui-gap:calc(2 * var(--ui-unit));--ui-control:32px;--ui-corner:7px;
       --ui-idle-bg:#292a2f;--ui-idle-line:#ffffff29;--ui-idle-text:#eae5e2}
.settings-page-actions,.settings-body .row,.tg .filters,#game-setup .game-edition-list,
#game-setup .game-setup-head,.profile-page-top {gap:var(--ui-gap)}
.settings-page-actions button,.tg .filters button,.tg .trophy-guides:not(.trophy-row-guide),
#game-setup .game-setup-tool,.settings-body .row .secondary {
 min-height:var(--ui-control);border-radius:var(--ui-corner);box-sizing:border-box}
.settings-body .row>*,.tg .filters>*,#game-setup .game-edition-list>* {min-width:0}
.settings-body .row>div:first-child,.tg .filters button,#game-setup .game-edition-list>* {
 overflow-wrap:anywhere;white-space:normal}
#content .tg {gap:var(--ui-gap);align-content:start}
#content .tg>.filters {margin:0;padding:0;gap:var(--ui-gap);align-items:center}
#content .tg>:is(.stats,.trophy-scroll-frame) {margin:0}
#content .tg .stats {padding:calc(3 * var(--ui-unit))}
#content .tg .trophy-guides:not(.trophy-row-guide) {display:inline-flex;align-items:center;padding:4px 10px}
#content .tg .items {padding:var(--ui-unit)}
#primary-menu .home-soon:disabled,#corner-menu #home-language-options #locale-soon:disabled,
.settings-page-actions button:disabled {
 background:var(--ui-idle-bg);border:1px solid var(--ui-idle-line);color:var(--ui-idle-text);
 opacity:.55;cursor:default;box-shadow:none}
#primary-menu .home-soon:disabled small,#corner-menu #home-language-options #locale-soon:disabled span {color:inherit}
@media(max-height:600px),(max-width:640px) {
 :root {--ui-unit:3px;--ui-control:30px}
 .settings-page-actions {flex-wrap:wrap}
 #content .tg .stats {padding:var(--ui-gap)}
}
</style></head>""")
    # Keep view preferences separate from the game's settings and undo history.
    for update in ("calibrationScene=(index+calibrationFrames.length)%calibrationFrames.length;",
                   "fovScene=(index+fovScenes.length)%fovScenes.length;",
                   "graphicsPreviewState.frames[kind]=scene;",
                   "displayDisclosure[group.dataset.displaySection]=group.open;\n    syncSettingsScrollFade();",
                   "settingsFolds.set(key,section.open);",
                   "openHomeSection=openHomeSection===group?undefined:group;"):
        replace(update, update + " rememberLauncherView();")
    replace("      displayDisclosure.window=true;\n      displayDisclosure.color=true;","")
    checkpoint = "for (const group of main.querySelectorAll('details[data-settings-fold]')) settingsFolds.set(group.dataset.settingsFold,group.open);"
    replace(checkpoint, checkpoint + "\n  restoreLauncherView();")
    replace("  quiet_enemies: ['Подавить огонь противников', false, 'switch'],",
            """  quiet_enemies: ['Подавить огонь противников', false, 'switch'],
  allies: ['Бессмертие союзников', false, 'switch'],
  precision: ['Стрельба без отдачи и разброса', false, 'switch'],
  skip_intros: ['Пропуск роликов', false, 'switch'],""")
    replace("const cheatCombat=['health','ammo','onehit'", "const cheatCombat=['health','onehit','ammo'")
    replace("const cheatMissions=['unlock','ranks','scores','bestTime']", "const cheatMissions=['unlock','ranks','scores','bestTime','skip_intros','allies']")
    replace("Подавить огонь противников", "Отключить огонь противников")
    replace("'tactical','quiet_enemies']", "'tactical','precision','quiet_enemies']")
    replace("quiet_enemies:'Suppress enemy fire'", "precision:'No recoil or spread',quiet_enemies:'Suppress enemy fire'")
    replace("Suppress enemy fire", "Disable enemy fire")
    replace("Бесконечные патроны для оружия и модулей", "Бесконечные патроны")
    replace("Infinite ammo for weapons and attachments", "Infinite ammo")
    replace("group(text('Операции','Operations'),operations.map(args=>permanent(...args)))",
            """group(text('Операции','Operations'),[
      ...operations.map(args=>permanent(...args)),
      setting('skip_intros',settingHint('skip_intros'),text(fields.skip_intros[0],'Skip videos')),
      setting('allies',settingHint('allies'),text(fields.allies[0],'Invulnerable allies'))])""")
    replace("cheatCombat.map(id=>setting(id,'',", "cheatCombat.map(id=>setting(id,settingHint(id),")
    replace("Boolean(active||complete),'local-cheat'));", "Boolean(active||complete),'local-cheat'),settingHint(id));")
    replace("about: ['О проекте', 'info']", "about: ['Информация', 'info']")
    replace("'About Reclassified':'О проекте'", "'Information':'Информация'")
    replace("['fullscreen','vsync'].map(id=>setting(id))",
            "['fullscreen','vsync'].map(id=>setting(id,settingHint(id),homeLanguage==='en'?"
            "(id==='fullscreen'?'Fullscreen':'Vertical sync'):fields[id][0]))")
    # Keep one display picker in settings and onboarding, with one refresh action.
    between(".join('')\n    +row(homeText('deviceGeometry'),", "  return '<div class=\"display-layout\">'", ".join('');")
    between("function displayGeometryText() {", "function wholeFov(angle) {",
            "function updateDisplayDevice(device) { window.launcherDisplayDevice=device; }")
    replace("angle.toLocaleString(homeLanguage==='en'?'en':'ru',", "angle.toLocaleString(launcherLocale,")
    replace("return '<div class=\"display-layout\">'", "return outputControl('display')+'<div class=\"display-layout\">'")
    replace("function displayDeviceValues() {", "function displayDeviceValues(device=displayOutputDevice()) {")
    replace("window.launcherDisplayDevice?.width", "device?.width")
    replace("window.launcherDisplayDevice?.height", "device?.height")
    replace("В оригинале — 30 FPS','Original setting — 30 FPS",
            "30 FPS — как в оригинале. При 60 FPS движение плавнее, но нагрузка выше.','30 FPS matches the original. 60 FPS looks smoother but needs more processing power.")
    # Translate the complete sentence before splitting out the two frame rates.
    replace("homeText('displayFpsNote')",
            """escapeHtml(translateLauncher(homeText('displayFpsNote'))).replace(/(?:30|60) FPS/g,'<span class="fps-value">$&</span>')""")
    replace("basicCalibrationIds.includes(key)?undefined:", "basicCalibrationIds.includes(key)?settingHint(key):")
    replace("'+control+test+reset+'</div>');", "'+control+test+reset+'</div>',settingHint(id));")
    replace("region.textContent=label?'('+homeText(label)+')':'';", "region.textContent=label?'('+translateLauncher(homeText(label))+')':'';")
    replace("function loadGameSetupDraft() {",
            "let gameSetupOwner;\nfunction loadGameSetupDraft() {\n  gameSetupOwner=nativeSnapshot?.active;")
    replace("  gameSetupInitialLanguage=settings?.game_language ?? '';",
            "  gameSetupInitialLanguage=gameSetupLanguages.includes(settings?.game_language)?settings.game_language:gameSetupLanguages[0]??'';")
    html = html.replace("Хранилище файлов","База данных").replace("File storage","Database")
    between("function gameStorageGroups(", "const viewPages =", "")
    between("function refreshGameStorage()", "function showGameSetupStorage(", "")
    replace("  status.textContent=message;\n  status.dataset.ok=String(ok);",
            "  status.textContent=message;\n  status.dataset.ok=String(ok);\n  paintSetup(readiness);")
    replace("  if(input.id==='game-setup-language') gameSetupLanguage=input.value;",
            "  if(input.id==='game-setup-language'){gameSetupLanguage=input.value;previewSetupLanguage();updateGameSetup()}")
    replace("updateGameSetup(homeLanguage==='en'?'Select Check to apply the edition.':'Нажмите «Проверить», чтобы применить регион.');", "previewSetupLanguage();updateGameSetup();")

    for marker, key in [
        ("'<figure class=\"calibration-preview display-fov-comparison", "fov"),
        ("imagePresetBar()+'<div class=\"calibration-workbench", "color"),
        ("'<figure class=\"graphics-preview\" aria-label=\"'+homeText('stats')", "stats"),
    ]:
        replace(marker, f"panelHint('{key}')+" + marker)
    replace("</head>", """<style>
#content .panel-hint, #content .row-label small:not(:has(output)) {
  display:block;color:var(--secondary);font-size:12px;font-weight:410;line-height:1.4;
  white-space:normal;overflow-wrap:break-word;margin-top:3px;
}
#content .panel-hint {margin:0 0 7px}
#content .panel-hint {min-width:0;max-width:100%;margin:0;box-sizing:border-box}
#content .display-fov .panel-hint {padding-inline:8px}
#content .display-section-title:focus-visible {outline-offset:-3px;border-radius:8px}
#content .preview-rail button span {font:550 8px/1.1 Onest,sans-serif;bottom:2px;left:2px;padding:1px 2px;background:#10111499;border-radius:2px}
#content .preview-rail button {min-width:0;overflow:hidden}
</style></head>""")
    # Keep the upstream credit independent of navigation tree re-renders.
    nav = '<nav id="primary-menu" class="home-tree" aria-label="Главное меню"></nav>'
    qr = b64encode((HERE / "project-nativ-qr.svg").read_bytes()).decode("ascii")
    replace(nav, nav + f"""
      <footer class="nativ-credit">
        <img src="data:image/svg+xml;base64,{qr}" alt="">
        <div><img class="credit-wordmark" src="../../port/nativ/assets/brand/reclassified-wordmark.svg" alt="Reclassified">
          <span data-home-copy="nativCredit"></span>
          <a href="https://github.com/TheLostPantheon/nativ" target="_blank" rel="noopener noreferrer">TheLostPantheon/nativ ↗</a>
        </div>
      </footer>""")
    replace("calibrationScene:['Кадр','Frame'],",
            "nativCredit:['Работает на базе Project Nativ','is built on Project Nativ'], calibrationScene:['Кадр','Frame'],")
    for guard in ("currentPage()!=='play'", "Boolean(layer)"):
        replace(f"menu.inert={guard};", f"menu.inert=document.querySelector('.nativ-credit').inert={guard};")
    about = next(line for line in html.splitlines() if "about: () =>" in line)
    replace(about, """  about: () => projectInformation('<div class="about-brand"><img class="about-wordmark" src="../../port/nativ/assets/brand/reclassified-wordmark.svg" alt="Reclassified"></div>'),""")
    replace("</head>", "<style>" + (HERE / "project-info.css").read_text(encoding="utf-8") + "</style></head>")
    replace("</head>", "<style>" + (HERE / "monitor-profiles.css").read_text(encoding="utf-8") + "</style></head>")
    between("updateHomeControls();\n\nbyId('home-demo-state')", "let settingsMotion;", "")
    between("function updateHomeControls()", "let settingsMotion;", "")
    # Desktop profile creation and the embedded HUD editor replace these preview-only views.
    between("function createProfile() {", "const vitaKeyboardCodes=", "")
    between("function cleanImagePresets(input) {", "function imagePresetBar()", "")
    between("function hudPreview(direct=false,context=null)", "function changeHudFrame(", "")
    between("function hudCategoryControls(", "function hudVisibility(", "")
    between("function hudElements(style)", "function hudDirectTargets(", "")
    between('  <section class="home-preview-controls" aria-labelledby="preview-title">', '</div>\n<dialog id="game-setup"', "")
    between("<script>\n(() => {\n  const form = document.getElementById('layout-controls');", "</script>", "<script>")
    between('<p class="account-preview-note" data-home-copy="demoNote">', '<dialog id="account-dialog"', '')
    between("function gameLaunch(", "document.addEventListener('keydown',event=>", "")
    between("const simulatedTasks =", "document.addEventListener('click', event => {\n  const command", "")
    for name in ("reclassified-wordmark.svg",):
        asset = "port/nativ/assets/brand/" + name
        url = "../../" + asset
        if html.count(url) != 3:
            raise ValueError(f"Unexpected launcher brand references for {name}")
        html = html.replace(url, "data:image/svg+xml;base64," + b64encode((ROOT / asset).read_bytes()).decode("ascii"))
    replace("'Демонстрационная компиляция','Simulated shader compilation'", "'Подготовить шейдеры игры','Prepare game shaders'")
    utility = "  main.innerHTML=page==='profiles'||page==='play'?'':utility(page);"
    replace("+homeText(page)+'</h1></header>'",
            "+homeText(page)+'</h1>'+desktopSettingsActions(page)+'</header>'")
    # The guide is already parsed for cross-references. Adopt its nodes directly.
    replace("</header>${viewPages[page]()}</section>", "</header>${page==='about'?'':viewPages[page]()}</section>")
    replace(utility, "  if (main.querySelector('[data-graphics-frame]')) detachGraphicsComparison(page);\n"+utility + "\n  if(page==='about') main.querySelector('.shell-page').append(viewPages.about());"
            "\n  if (page!=='profiles' && page!=='play') localizeDesktopUtility(main);")
    replace("  dialogAction = action;\n  dialog.showModal();",
            "  dialogAction = action;\n  byId('cancel').textContent=homeText('cancel');\n  localizeDesktopUtility(dialog);\n  dialog.showModal();")
    # All file paths stay inside the desktop picker. The renderer only receives display names.
    html, count = re.subn(r'<label class="game-source-pick">([^\r\n]+?)<input [^>]+data-game-input="([^"]+)"></label>',
                          r'<button class="game-source-pick" type="button" data-pick-source="\2">\1</button>', html)
    if count != 3:
        raise ValueError("Expected three local source pickers")
    between("let previewGameFiles =", "let gameSetupDraft;", """let previewGameFiles={game:'',firmware:''};
let shaderStage='waiting';""")
    between("function applyPreviewSources(", "function syncGameSetupReadiness", "")
    replace("  updateHomeControls();\n", "")
    replace("  sound: () => group('',soundSettings.map(id=>setting(id,'',homeText(id)))),",
            "  sound: () => soundSettingsPage(),")
    replace("  const previousPage=launcher.dataset.page;",
            "  const previousPage=launcher.dataset.page;\n  if (previousPage==='sound') stopSoundPreview();")
    replace("</head>", """<style>
.sound-preview-control {display:flex;align-items:center;gap:8px}
.sound-preview-button.glass-icon {width:32px;height:32px;min-width:32px;padding:6px}
.sound-preview-button[aria-pressed="true"] {border-color:#fb9b60;color:#ffc098;background:#ff933c26}
</style></head>""")
    # Break each track at the ring so its centre shows the menu background.
    replace('<path d="M4 7h16M4 17h16"/><circle cx="9" cy="7" r="2" fill="white"/><circle cx="15" cy="17" r="2" fill="white"/>',
            '<path d="M4 7h3m4 0h9M4 17h9m4 0h3"/><circle cx="9" cy="7" r="2"/><circle cx="15" cy="17" r="2"/>')
    # Reuse navigation artwork. Keep localized copy separate from the SVG.
    replace("tabindex=\"-1\">'+homeText(page)", "tabindex=\"-1\">'+icon(pages[page][1],'page-symbol')+homeText(page)")
    replace("<h2>${page==='about'", "<h2>${icon(pages[page][1],'page-symbol')}${page==='about'")
    replace('>Настройки профиля</h2>', ">${icon('gear','page-symbol')}Настройки профиля</h2>")
    replace('id="nick-editor-title">', """id="nick-editor-title">${icon(creating?'plus':'pencil','page-symbol')}""")
    for title, key, glyph, label in (
        ('game-setup-title','setupHeading','gear','Подготовка игры'),
        ('game-storage-title','setupStorage','storage','База данных'),
    ):
        replace(f'<h2 id="{title}" data-home-copy="{key}">{label}</h2>',
                f'<h2 id="{title}"><span class="page-symbol" data-setup-icon="{glyph}"></span>'
                f'<span data-home-copy="{key}">{label}</span></h2>')
    replace("</head>", "<style>" + (HERE / "onboarding.css").read_text(encoding="utf-8") + "</style></head>")
    # A same-page refresh can rebuild inputs during a pending settings write.
    replace("  main.inert=page==='play'||page==='profiles';",
            "  main.inert=page==='play'||page==='profiles'||main.dataset.pendingExit===page;")
    # Preserve the outgoing page's CSS geometry until the exit finishes.
    replace("  const previousPage=launcher.dataset.page;",
            "  if(launcher.dataset.leaving===page)return;\n  const previousPage=launcher.dataset.leaving || launcher.dataset.page;")
    replace("  const leavingPanel=page==='play' && previousPage!==page && main.firstElementChild!==null;",
            """  const leavingPanel=!reduceMotion.matches && (page==='play'||page==='profiles') &&
    previousPage!==page && !!main.firstElementChild && !document.body.dataset.intro && !document.body.dataset.introMotion;""")
    # The wizard supplies its own directional animations instead of the page entrance.
    replace("  if (section==='settings' || page==='cheats') {\n    main.setAttribute",
            "  const wizardMotion=!!document.body.dataset.introMotion;\n  if (section==='settings' || page==='cheats') {\n    main.setAttribute")
    between("    if (entering && !reduceMotion.matches) {", "    return;\n  }\n\n  if (exitFrame",
            "    if (!wizardMotion && page!==previousPage && !reduceMotion.matches) enterLauncherSurface();")
    between("  if (page!==previousPage && !reduceMotion.matches) {\n    main.querySelector('.shell-page')",
            "function utility(page) {", """  if (!wizardMotion && page!==previousPage && !reduceMotion.matches &&
      page!=='play' && page!=='profiles') enterLauncherSurface();
}""")
    between("function enterProfilePanel() {", "function leaveProfilePanel() {", """function enterProfilePanel() {
  const style=getComputedStyle(glassPanel);
  const from=panelMotion?.playState==='running' ? {opacity:style.opacity,transform:style.transform} : null;
  panelMotion?.cancel();
  if (!reduceMotion.matches) panelMotion=animateLauncherSurface(glassPanel,false,from);
}""")
    between("  const animation = glassPanel.animate(", "  panelMotion = animation;",
            "  const animation = animateLauncherSurface(glassPanel,true,from);")
    replace("  launcher.dataset.page=page;", """  if(exitFrame) launcher.dataset.leaving=page;
  else {
    delete launcher.dataset.leaving;
    launcher.dataset.page=page;
  }""")
    replace("  overlayObserver.observe(launcher,{attributeFilter:['data-page']});",
            "  overlayObserver.observe(launcher,{attributeFilter:['data-page','data-leaving']});")
    replace("    scroller.scrollTop=0;\n    const settingControl=", "    if(!exitFrame) scroller.scrollTop=0;\n    const settingControl=")
    between("  if (exitFrame && !reduceMotion.matches) {", "  main.removeAttribute('data-settings-panel');\n  main.removeAttribute('aria-labelledby');",
            """  if (exitFrame) {
    closeLauncherSurface(page,exitFrame);
    return;
  }""")
    replace("function showGameSetupStorage(open,focus=true) {", """function showGameSetupStorage(open,focus=true) {
  if (!open && focus && gameSetup.open && !reduceMotion.matches && !byId('game-setup-storage').hidden) {
    closeStorageSurface();
    return;
  }""")
    replace("  renderPageContent(page,previousPage,section,exitFrame);", "  renderPageContent(page,previousPage,section,exitFrame);\n  mountOnboarding(page);")
    replace("  if (creating) root.showModal();", "  if (creating) { setupIdentity(session); root.showModal(); }")
    replace("function closeNickEditor(restore=true,immediate=false) {",
            "function closeNickEditor(restore=true,immediate=false) {\n  if(nickSession?.kind==='create' && !immediate) return confirmStopIdentity(nickSession);")
    replace("duplicateNickname(value,kind==='create')", "duplicateNickname(value,kind==='create' && !onboardingId)")
    replace("location.hash = route(page, index);", "if (onboardingStep) { if(page==='play') onboardingMove(adjacentStep(-1)); return; } location.hash = route(page, index);")
    code = "\n".join((HERE / f"cascade-{name}.js").read_text(encoding="utf-8")
                     for name in ("locale", "core", "setup", "settings", "stick-preview", "controls", "profile", "settings-actions", "hints", "sound", "project-info", "onboarding", "motion"))
    # Bundle notices from this checkout verbatim. Escape script terminators in JSON.
    nativ = ROOT / "port/nativ"
    notices = {
        "Project Nativ · GNU GPL v2+": "LICENSE",
        "Onest · SIL OFL 1.1": "runtime/ui/fonts/Onest-OFL.txt",
        "Roboto Condensed · SIL OFL 1.1": "runtime/ui/fonts/OFL.txt",
        "Outfit · SIL OFL 1.1": "assets/brand/fonts/OFL.txt",
        "Dear ImGui": "third_party/imgui/LICENSE.txt",
        "LibAtrac9": "third_party/libatrac9/LICENSE",
        "Kenney · Input Prompts": "third_party/kenney-prompts/License.txt",
        "Monocypher": "third_party/monocypher/LICENCE.md",
        "AMD FidelityFX": "third_party/fidelityfx/LICENSE.txt",
        "AMD FSR 3.1.6": "third_party/fidelityfx/LICENSE-2026.txt",
        "AMD FSR 2.3.4": "third_party/fidelityfx/LICENSE-2026.txt",
    }
    texts = {label: (nativ / path).read_text(encoding="utf-8-sig") for label, path in notices.items()}
    extra_notices = {
        "LLVM · Apache 2.0 with LLVM Exceptions": "LLVM.txt",
        "Python 3.14 · llvm-mingw": "Python-3.14.txt",
        "libffi · llvm-mingw": "libffi.txt",
        "Microsoft WebView2 SDK 1.0.4370.26 · License": "WebView2-LICENSE.txt",
        "Microsoft WebView2 SDK 1.0.4370.26 · Notice": "WebView2-NOTICE.txt",
        ".NET 8.0.34 · License": "NET8-LICENSE.txt",
        ".NET 8.0.34 · Third-party notices": "NET8-THIRD-PARTY-NOTICES.txt",
        "7-Zip 26.05 · External": "7-Zip-26.05.txt",
        "zlib 1.3.1": "zlib-1.3.1.txt",
        "vgmstream · HE-VAG · ISC": "HE-VAG.txt",
        "stb_image": "stb_image.txt",
        "stb_image_write": "stb_image_write.txt",
    }
    for label, filename in extra_notices.items():
        texts[label] = (HERE / "notices" / filename).read_text(encoding="utf-8")
    texts["SDL3"] = (HERE / "SDL3-LICENSE.txt").read_text(encoding="utf-8-sig")
    smaa = (nativ / "runtime/gfx/shaders/smaa_post.glsl").read_text(encoding="utf-8")
    start = smaa.index("// Copyright")
    texts["SMAA"] = "\n".join(line.removeprefix("//").removeprefix(" ") for line in
                               smaa[start:smaa.index("// Port notes", start)].splitlines())
    links = json.loads((HERE / "project-links.json").read_text(encoding="utf-8"))
    # Resolve each family once at build time. Keep image bytes out of repeated
    # references and never load a third-party resource to display the guide.
    marks = json.loads((HERE / "project-marks.json").read_text(encoding="utf-8"))
    by_label = {labels[0]: labels for labels in links.values()}
    tokens, flags, rules = {}, {}, []
    for key, mark in marks.items():
        if not re.fullmatch(r"[a-zA-Z0-9-]+", key):
            raise ValueError(f"Invalid guide mark {key}")
        for first in mark["links"]:
            for name in by_label.pop(first):
                tokens[name] = key
        for word in mark["words"]:
            if word in tokens:
                raise ValueError(f"Ambiguous guide mark {word}")
            tokens[word] = key
        if "flag" in mark:
            flags[key] = mark["flag"]
            continue
        if key == "author":
            continue
        image = mark["image"]
        if not re.fullmatch(r"data:image/(?:svg\+xml|png|jpeg|webp|x-icon);base64,[A-Za-z0-9+/=]+", image):
            raise ValueError(f"Invalid guide image {key}")
        b64decode(image.split(",", 1)[1], validate=True)
        style = (f"mask:url({image}) center/80% 80% no-repeat;background-color:var(--mark-ink,#f6f6f7)"
                 if mark.get("mono") else f"background-image:url({image})")
        rules.append(f'.project-info [data-mark="{key}"] > .guide-mini::before{{{style}}}')
    if by_label:
        raise ValueError(f"Missing contextual marks for {list(by_label)}")
    replace("</head>", "<style>" + "\n".join(rules) + "</style></head>")
    code += "\nconst [guideMarks, guideFlags] = " + json.dumps([tokens, flags]).replace("<", r"\u003c") + ";\n"
    code += "\nconst projectLinks = " + json.dumps(links, ensure_ascii=False).replace("<", r"\u003c") + ";\n"
    code += "\nconst projectLicenses = " + json.dumps(texts, ensure_ascii=False).replace("<", r"\u003c") + ";\n"
    project_qr = b64encode((HERE / "reclassified-qr.svg").read_bytes()).decode("ascii")
    code += f'const projectQr = "data:image/svg+xml;base64,{project_qr}";\n'
    for variable, file in (("authorAvatar", "author-vasyanvc.png"), ("crimeaArms", "crimea.svg"),
                           ("sevastopolArms", "sevastopol.svg"), ("authorQr", "author-qr.svg")):
        path = optional_asset(file, (HERE / file).read_bytes())
        code += f'const {variable} = "{path}";\n'
    locale_data = json.loads((HERE / "launcher-locales.json").read_text(encoding="utf-8"))
    graphics = json.loads((HERE / "graphics-presets.json").read_text(encoding="utf-8"))
    for key, translations in graphics.items():
        for language, text in zip(("de","fr","es","it","pl","ja"), translations[2:], strict=True):
            existing = locale_data["messages"][language].setdefault(translations[1], text)
            if existing != text:
                raise ValueError(f"Conflicting graphics translation for {key} in {language}: {translations[1]!r}")
    replace("const homeCopy = {", "const homeCopy = {\n  ..." +
            json.dumps({key: pair[:2] for key, pair in graphics.items()}, ensure_ascii=False) + ",")
    locales = {"de", "es", "fr", "it", "pl", "ja"}
    if set(locale_data["messages"]) != locales or set(locale_data["trophies"]) != locales | {"ru", "en"}:
        raise ValueError("Incomplete launcher locale set")
    for language, rows in locale_data["trophies"].items():
        if set(rows) != {str(i) for i in range(34)} or not all(len(pair) == 2 and all(pair) for pair in rows.values()):
            raise ValueError(f"Incomplete trophy text for {language}")
    for language, messages in locale_data["messages"].items():
        if not all(messages.get(key) for key in ("Play", "Settings", "Trophies", "Cheats", "Skip videos", "Language")):
            raise ValueError(f"Missing menu strings for {language}")
    # Keep one decoded dictionary. Locale switches are synchronous, including
    # inside the HUD iframe. Russian and English use the source strings.
    def js_json(value):
        return json.dumps(value, ensure_ascii=False, separators=(",", ":")).replace("<", r"\u003c")

    dictionaries = ",".join(f"{lang}:()=>JSON.parse({js_json(js_json(values))})"
                            for lang, values in locale_data["messages"].items())
    code = ("const launcherTranslations={trophies:" + js_json(locale_data["trophies"]) +
            ",messages:(()=>{const load={" + dictionaries + "};let current,dict;"
            "return Object.fromEntries(Object.keys(load).map(lang=>[lang,()=>{"
            "if(lang!==current){dict=load[lang]();current=lang;}return dict;}]))})()};\n" + code)
    native_errors = json.loads((HERE / "native-errors.json").read_text(encoding="utf-8-sig"))
    code = "const nativeErrorEnglish=" + js_json(native_errors) + ";\n" + code
    code += (HERE / "launcher-locales.js").read_text(encoding="utf-8")
    replace("</head>", f"<style>{PALETTE}</style></head>")
    replace("</head>", "<style>" + (HERE / "motion.css").read_text(encoding="utf-8") + "</style></head>")
    hud_html, hud_keys = build_hud_editor(missions)
    hud_html["en"] = hud_html["en"].replace("tr=(ru,en)=>EN?en:ru", "tr=(ru,en)=>EN?parent.translateLauncher(en):ru").replace("normalized(name+' '+searchAliases[index])", "normalized(parent.translateLauncher(name)+' '+name+' '+searchAliases[index])")
    policy = re.search(r'<meta http-equiv="Content-Security-Policy"[^>]+>', html)[0]
    for lang, document in hud_html.items():
        optional_asset(f"hud-{lang}.html", document.replace("<head>", "<head>" + policy, 1).encode("utf-8"))
    hud_assets = "const desktopHudKeys=" + json.dumps(hud_keys) + ";\n"
    clips = {name: optional_asset(name + ".wav", data) for name, data in sound_previews(ARCHIVE.parent / "audio").items()}
    audio_assets = "const desktopSoundPreviews=" + json.dumps(clips) + ";\n"
    optional_asset("black-standard.wav", HERE / "black-standard.wav")
    replace("media-src 'self' data:;", "media-src 'self' data:; connect-src https://reclassified.local/on-demand/black-standard.wav;")
    replace("</head>", "<style>" + (HERE / "menu-music.css").read_text(encoding="utf-8") + "</style></head>")
    code += "\n" + (HERE / "menu-music.js").read_text(encoding="utf-8")
    # Restrict the supporter feed to one public, read-only JSON resource.
    feed = "https://gist.githubusercontent.com/VasyanVC/275efb0fd693638622f4875708f8f3ae/raw/supporters.json"
    replace("black-standard.wav;", "black-standard.wav " + feed + ";")
    guide = (HERE / "cascade-project-info.js").read_text(encoding="utf-8")
    assets = re.findall(r'<img class="support-(?:logo|qr)"[^>]*src="(data:image/svg\+xml;base64,[^"]+)"', guide)
    if len(assets) != 2:
        raise ValueError("Missing Boosty logo or QR")
    board = (HERE / "supporters.js").read_text(encoding="utf-8")
    css = (HERE / "supporters.css").read_text(encoding="utf-8")
    code += "\n;(() => {\nconst [boardFeed, boardStyle, logo, qr] = " + json.dumps([feed, css, *assets]) + ";\n"
    code += board + "\nwindow.startSupporters = startSupporters;\n})();\n"

    replace("</body>", f"<script>\n{hud_assets}{audio_assets}{code}\nstartDesktop();\n</script>\n</body>")
    replace("  reset.disabled=panel.hidden || !(x||y||size!==100);","""  reset.disabled=panel.hidden || !(x||y||size!==100);
  const sizeInput=main.querySelector('.mosaic-size input[type=range]');
  if(sizeInput){
    sizeInput.disabled=panel.hidden;
    sizeInput.value=size;
    syncSliderExact(sizeInput);
  }""")
    # Match stable section IDs so localization never changes the chosen SVG.
    symbols = json.loads((HERE / "category-icons.json").read_text(encoding="utf-8"))
    replace("const iconPaths = {", "const iconPaths = {"+ "".join(
        f"\n  {name}: '{svg}'," for name, svg in symbols.items()))
    replace("  return '<details class=\"display-section'+", """  glyph=({
    calibrationColorGroup:'toneColor',calibrationLight:'toneLight',
    'vita-shooting':'aim','vita-face':'face','vita-dpad':'dpad','vita-moveGroup':'move',
    'vita-cameraGroup':'camera','vita-systemGroup':'menu','vita-overlayGroup':'overlayKey',
    'vita-rumble':'vibrate','vita-mouse':'mouse','vita-touch-cursor':'cursor',
    'vita-sticks':'sticks','vita-gyro':'gyro','vita-screen':'touch',
    'vita-front':'front','vita-rear':'rear','graphics-monitor':'gfxMonitor'
  })[key]||glyph;
  return '<details class="display-section'+""")
    for section, title, old, symbol in [
        ("window","displayWindow","display","windowFrame"), ("fps","displayFps","display","frameRate"),
        ("fov","displayFov","display","fov"), ("color","displayColor","spark","calibrate")]:
        prefix=f"disclosure('{section}','{title}',"
        replace(prefix+f"'{old}'",prefix+f"'{symbol}'")
    replace(">'+hudText('presets')+icon('down'", ">'+icon('hudLayout')+hudText('presets')+icon('down'")
    for title, symbol in [('Игровой процесс','practiceMode'),('Профиль','playerBadge'),
                          ('Операции','operationFlag'),('Испытание на время','trialClock'),('Противники','hostilesMode')]:
        replace(f"group(text('{title}',",f"group(icon('{symbol}','category-symbol')+text('{title}',")
    replace("""<h3 id="color-preset-title">'+title""","""<h3 id="color-preset-title">'+icon("gradePreset","category-symbol")+title""")
    replace("</head>", """<style>
#content .category-symbol,.vita-test-heading .category-symbol,.vita-test-body .category-symbol{
  width:15px;height:15px;vertical-align:-.17em;flex:none;margin-right:7px;color:var(--orange-text)
}
#content .calibration-group .display-section-title{justify-content:flex-start}
#content .display-section-title>span{min-width:0;overflow-wrap:anywhere}
</style></head>""")
    return html


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("destination", type=Path)
    target = parser.parse_args().destination
    target.parent.mkdir(parents=True, exist_ok=True)
    assets = {}
    document = build(assets)
    for name, data in assets.items():
        path = target.parent / name
        path.parent.mkdir(parents=True, exist_ok=True)
        if isinstance(data, Path):
            # Gallery names are content-addressed. A staged development preview
            # may share these immutable bytes. Never truncate an existing image.
            if path.is_file() and path.stat().st_size == data.stat().st_size:
                with path.open('rb') as current, data.open('rb') as original:
                    if hashlib.file_digest(current, 'sha256').digest() == hashlib.file_digest(original, 'sha256').digest():
                        continue
            pending = path.with_suffix(path.suffix + '.new')
            with data.open('rb') as src, pending.open('xb') as dst:
                shutil.copyfileobj(src, dst, 1024 * 1024)
            pending.replace(path)
        else:
            path.write_bytes(data)
    target.write_text(document, encoding="utf-8")
    stage_assets(target.parent)
