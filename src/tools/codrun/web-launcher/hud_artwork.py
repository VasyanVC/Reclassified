"""Reviewed CoD-BOD HUD artwork shared by the editor and native texture pack."""
from dataclasses import dataclass
from functools import lru_cache
from io import BytesIO
from pathlib import Path
import re
import sys

from PIL import Image, ImageChops, ImageFilter, ImageOps

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(HERE))
from hud_source_art import data_uri, equipment_foreground, hud_texture, png_image

NATIVE_CONTROL = 1
NO_ICON_SHADOW = 2

BUTTONS = {
    **{f'button_equipment{i}': label for i, label in enumerate(
        ('Граната', 'Граната II', 'Томагавк', 'Мина', 'Светошумовая', 'Тактическая'))},
    **{f'button_killstreak{i}': label for i, label in enumerate(
        ('Разведчик', 'Контрразведчик', 'Контейнер', 'Миномёт', 'Турель', 'Вертолёт', 'Blackbird'))},
    'button_killstreak4drop': 'Комплект турели',
}
PROMPTS = {
    'nightvisiongoggles': 'ПНВ',
    'ammo_grenadelauncher': 'Подствольный боезапас',
    'button_melee_up_a': 'Нож',
    'button_throwback': 'Отбросить гранату',
    'grenadeindicator_grenade': 'Опасность гранаты',
    'directional_grenade': 'Граната вне кадра',
    'grenadeindicator_arrow': 'Указатель гранаты',
    'directional_arrow': 'Указатель направления',
    'directional_crossbow': 'Стрела арбалета',
    'crossbowstuck': 'Застрявшая стрела',
    'hitindicator': 'Попадание',
    'waypoint': 'Маркер в мире',
    'offscreen': 'Цель вне кадра',
    'button_cancel': 'Отмена',
    'death': 'Место гибели',
    'replace': 'Замена оружия',
}
RETICLES = {
    'bbetty': 'Мина', 'bknife': 'Баллистический нож', 'crosshair': 'Перекрестие',
    'lethal': 'Боевая граната', 'rpg': 'РПГ', 'tactical': 'Тактическая граната',
    'tomahawk': 'Томагавк',
}
COLORS = {'green': 'зелёный', 'red': 'красный', 'white': 'белый'}
MAP_LABELS = {
    'dropzone_neutal': 'Точка сброса · нейтральная', 'dropzone_team0': 'Точка сброса · союзники',
    'dropzone_team1': 'Точка сброса · противники', 'enemy': 'Противник',
    'enemyadvanced': 'Направление противника', 'enemyattack': 'Авиация противника',
    'enemycarepackage': 'Контейнер противника', 'enemydogtag': 'Жетон противника',
    'enemyescort': 'Вертолёт противника', 'enemysentry': 'Турель противника',
    'friendlyadvanced': 'Направление союзника', 'friendlyattack': 'Авиация союзника',
    'friendlycarepackage': 'Контейнер союзника', 'friendlydogtag': 'Жетон союзника',
    'friendlyescort': 'Вертолёт союзника', 'friendlysentry': 'Турель союзника',
    'mig': 'Истребитель', 'mortaricon': 'Миномёт', 'mortarring': 'Зона обстрела',
    'objective': 'Цель', 'playeradvanced': 'Игрок',
}
EFFECTS = {
    'damage': 'Направление урона', 'damage_sidea': 'Урон · край I', 'damage_sideb1': 'Урон · край II',
    'damage_sideb2': 'Урон · край III', 'damage_spot1': 'Урон · пятно I',
    'damage_spot2': 'Урон · пятно II', 'nightvision': 'Маска ПНВ', 'scope': 'Маска прицела',
    'playerlabel_enemy': 'Метка противника', 'medal': 'Эффект награды',
}
OVERLAYS = {
    'ammo': 'Панель счётчика патронов',
    'minimap': 'Подложка мини-карты',
    'map_scanlines': 'Полосы мини-карты',
    'map_static': 'Помехи мини-карты',
    'map_sweep': 'Сканирование мини-карты',
    'button_melee_up_b': 'Боковая рамка',
    'button_melee_down_b': 'Боковая рамка при нажатии',
    'button_melee_down_a': 'Рамка ножа при нажатии',
    'button_equipment0_up': 'Рамка первого слота',
    'button_equipment0_down': 'Рамка первого слота при нажатии',
    'button_equipment1_up': 'Рамка второго слота',
    'button_equipment1_down': 'Рамка второго слота при нажатии',
    'button_killstreak_up': 'Рамка серии',
    'button_killstreak_down': 'Рамка серии при нажатии',
    'killscreen_button_up': 'Подложка кнопки на экране гибели',
    'killscreen_button_down': 'Подложка кнопки на экране гибели при нажатии',
    'killstreakavailable': 'Рамка готовой серии',
}
STARS = {
    'ui_mnu_star_0': 'Пустая звезда', 'ui_mnu_star_1': 'Золотая звезда',
    'ui_mnu_star_unearned': 'Неначисленная звезда', 'ui_mnu_star_reveal': 'Появление звезды',
    'ui_mnu_star_earned': 'Начисленная звезда',
}
# HUD slots, compact cards, and obituary icons have different numbering.
COMPACT_STREAK_TO_MENU = (0, 2, 1, 3, 4, 6, 5)
FEED_STREAK_TO_MENU = {1: 1, 3: 3, 4: 4, 6: 6}
FEED_STREAK_LABELS = {1: 'Контейнер', 3: 'Миномёт', 4: 'Турель', 6: 'Вертолёт'}
FEED_WEAPON_TO_HUD = {
    **{i: i for i in (*range(10), *range(18, 22), *range(23, 28))},
    10: 13, 11: 14, 12: 15, 13: 16, 14: 17, 15: 10, 16: 11, 17: 12,
}
SECTION = {
    'equipment': 'Снаряжение и серии',
    'signals': 'ПНВ, управление и предупреждения',
    'streaks': 'Компактные значки серий и припасов',
    'reticles': 'Прицелы и варианты цвета',
    'maps': 'Карты и маркеры',
    'weapons': 'Оружие',
    'feed': 'Лента событий',
    'effects': 'Эффекты, стойки и результаты',
}

def feed_palette(image):
    alpha = image.getchannel('A')
    tone = ImageOps.autocontrast(image.convert('L'), mask=alpha.point(lambda a: 255 if a >= 170 else 0))
    pale = ImageOps.colorize(tone, '#192228', '#e5f4fb').convert('RGBA')
    pale.putalpha(alpha)
    return pale


def read_art(base, name, original):
    replacement = None
    mirror = False
    tilt = 0
    tint = False
    if re.fullmatch(r'killstreak[0-6]', name):
        replacement = f'ui_mnu_killstreak{COMPACT_STREAK_TO_MENU[int(name[-1])]}_icon'
    elif name.startswith('obit_killstreak_'):
        index = int(name[-2:])
        replacement = f'ui_mnu_killstreak{FEED_STREAK_TO_MENU[index]}_icon'
        mirror = index == 4
        tint = True
    elif name.startswith('obit_equipment_'):
        replacement = 'ui_mnu_equipment_' + name[-2:]
        tilt = {2: -36, 4: -14, 5: -14}.get(int(name[-2:]), 0)
        tint = True
    elif name.startswith('obit_weapon_') and (index := int(name[-2:])) in FEED_WEAPON_TO_HUD:
        replacement = f'ui_hud_weapon_{FEED_WEAPON_TO_HUD[index]:02d}'
        mirror = True
    if not replacement:
        return prepare(name, original)
    image = png_image(base / f'{replacement}.p2t')
    if mirror:
        image = ImageOps.mirror(image)
    if tilt:
        image = image.rotate(tilt, resample=Image.Resampling.BICUBIC, expand=True)
    return feed_palette(image) if tint else image


def prepare(name, original):
    if name in BUTTONS or name == 'button_throwback':
        return equipment_foreground(original, name == 'button_throwback', name in BUTTONS)
    if name == 'button_cancel':
        icon = equipment_foreground(original, False, True)
        # The source ring contains isolated BC3 color dots on its bright bevel.
        # Clean the bevel while retaining the circular rim and slash coverage.
        median = icon.convert('RGB').filter(ImageFilter.MedianFilter(3)).filter(ImageFilter.GaussianBlur(.55))
        coverage = icon.getchannel('A').filter(ImageFilter.MaxFilter(3)).filter(ImageFilter.MinFilter(3))
        coverage = coverage.filter(ImageFilter.MinFilter(3)).filter(ImageFilter.MaxFilter(3))
        median.putalpha(coverage)
        return median
    if name == 'button_melee_up_a':
        return equipment_foreground(original.crop((0, 22, 128, 96)), False)
    if name == 'crossbowstuck':
        original.putalpha(original.getchannel('A').point(lambda a: max(0, round((a - 55) * 255 / 200))))
    if name == 'replace':
        original.putalpha(original.getchannel('A').point(lambda a: min(255, max(0, (a - 5) * 2))))
    if name in ('nightvisiongoggles', 'ammo_grenadelauncher'):
        left = 32 if name == 'nightvisiongoggles' else 34
        return original.crop((left, 0, original.width, original.height))
    if name.startswith(('map_mission_', 'map_mp_')):
        # Leave geometry and its translucent fill, remove only near-black pixels.
        brightness = original.convert('RGB').getchannel('R')
        for color in ('G', 'B'):
            brightness = ImageChops.lighter(brightness, original.getchannel(color))
        original.putalpha(ImageChops.multiply(original.getchannel('A'), brightness.point(
            lambda p: min(255, max(0, (p - 6) * 24)))))
    if name in ('scope', 'nightvision'):
        if name == 'nightvision':
            green = Image.new('RGBA', original.size, '#62c970')
            green.putalpha(original.getchannel('A').point(lambda a: round(max(0, a - 42) * .68)))
            original = green
        joined = Image.new('RGBA', (original.width * 2, original.height))
        joined.paste(original, (0, 0))
        joined.paste(ImageOps.mirror(original), (original.width, 0))
        return joined
    return original


def entry(name):
    if name in BUTTONS:
        return 'equipment', BUTTONS[name]
    if name in PROMPTS:
        return 'signals', PROMPTS[name]
    if re.fullmatch(r'killstreak[0-6]', name):
        return 'streaks', BUTTONS['button_' + name] + ' · компактный'
    if name.startswith('care_'):
        suffix = name.removeprefix('care_')
        if suffix.startswith('killstreak_'):
            return 'streaks', 'Припасы · ' + BUTTONS['button_killstreak' + suffix[-1]]
        return 'streaks', {'ammo': 'Припасы · патроны', 'weapon': 'Припасы · оружие'}[suffix]
    if name.startswith(('reticle_', 'grenadelauncher_')):
        if name == 'reticle_drag':
            return 'reticles', 'Маркер перетаскивания'
        prefix, color = name.rsplit('_', 1)
        label = RETICLES.get(prefix.removeprefix('reticle_').replace('bknifel', 'bknife'), 'Подствольный модуль')
        return 'reticles', f'{label} · {COLORS[color]}'
    if name.startswith('map_'):
        suffix = name.removeprefix('map_')
        if suffix.startswith('mission_'):
            return 'maps', 'Карта операции · ' + suffix[-2:]
        if suffix.startswith('mp_'):
            return 'maps', 'Карта сетевого режима · ' + suffix[-2:]
        return 'maps', MAP_LABELS[suffix]
    if name == 'compass':
        return 'maps', 'Компас'
    if name.startswith('dropzonelabel_'):
        return 'maps', MAP_LABELS[name.replace('dropzonelabel_', 'dropzone_')]
    if name.startswith('weapon_'):
        return 'weapons', 'Силуэт оружия · ' + name[-2:]
    if name.startswith('obit_'):
        suffix = name.removeprefix('obit_')
        group, _, variant = suffix.partition('_')
        if group == 'weapon':
            return 'feed', 'Оружие · ' + variant
        if group == 'equipment':
            return 'feed', BUTTONS['button_equipment' + str(int(variant))]
        if group == 'killstreak':
            return 'feed', FEED_STREAK_LABELS[int(variant)]
        return 'feed', {
            'grenadelauncher': 'Подствольный модуль', 'grenaderound': 'Подствольная граната',
            'headshot': 'Попадание в голову', 'melee': 'Ближний бой', 'suicide': 'Гибель игрока',
        }[group]
    if name.startswith('classic_'):
        suffix = name.removeprefix('classic_')
        label = {'percent': 'Знак процента', 'health': 'Здоровье', 'skull': 'Череп'}
        return 'effects', label.get(suffix, 'Цифра ' + suffix.removeprefix('n'))
    return 'effects', EFFECTS[name]


def resolve_icon(image, group, stem):
    # Suppress the low alpha haze on small authored icons before enlargement.
    # Preserve soft transitions in the dedicated map and damage effect layers.
    is_map_marker = group == 'maps' and not stem.startswith(('ui_hud_map_mission_', 'ui_hud_map_mp_'))
    is_score_icon = stem.startswith(('ui_hud_classic_', 'ui_mnu_star_', 'stance_'))
    is_small_icon = (group in ('equipment', 'signals', 'streaks', 'reticles', 'weapons', 'feed')
                     or is_map_marker or is_score_icon)
    if not is_small_icon:
        return image, False
    alpha = image.getchannel('A')
    if stem == 'ui_hud_waypoint':
        # Its source includes an old black drop shadow. Isolate the ring so the
        # new layered shadow does not stack with the source haze.
        r, g, b, _ = image.split()
        light = ImageChops.lighter(ImageChops.lighter(r, g), b)
        edge = light.point(lambda p: min(255, max(0, (p - 24) * 4)))
        alpha = ImageChops.multiply(alpha, edge)
    floor = 18 if stem in ('ui_hud_nightvisiongoggles', 'ui_hud_waypoint',
                           'ui_hud_ammo_grenadelauncher') else 9
    resolved_alpha = alpha.point(lambda a: max(0, round((a - floor) * 255 / (255 - floor))))
    if not resolved_alpha.getbbox():
        return image, False
    image.putalpha(resolved_alpha)
    return image, True



def finish_icon(stem, image, sharpen, scale):
    if sharpen:
        # Sharpening the alpha plane introduces opaque dots beside compressed
        # edges. Reconstruct coverage separately, then sharpen only color.
        source_width, source_height = image.size
        is_low_detail = min(source_width, source_height) < 40
        factor = max(1, min(6, 2 * scale))
        size = tuple(round(dimension * factor) for dimension in image.size)
        if stem in ('ui_hud_nightvisiongoggles', 'ui_hud_ammo_grenadelauncher'):
            # Restore contrast from the native sprite before enlarging it.
            # Keep the source positions and colors of the lens and frame.
            coverage = image.getchannel('A').point(lambda a: min(255, max(0, round((a - 35) * 1.35))))
            tone = image.convert('RGB').filter(ImageFilter.UnsharpMask(radius=.85, percent=70, threshold=9))
            tone.putalpha(coverage)
            image = tone
        image = image.resize(size, Image.Resampling.BICUBIC)
        alpha = image.getchannel('A')
        if is_low_detail or stem == 'ui_hud_button_cancel':
            alpha = alpha.filter(ImageFilter.MedianFilter(3))
            alpha = alpha.point(lambda a: max(0, round((a - 7) * 255 / 248)))
        percent = 42 if is_low_detail else 28
        color = image.convert('RGB').filter(ImageFilter.UnsharpMask(radius=1.2, percent=percent, threshold=6))
        color.putalpha(alpha)
        image = color
    return image


@dataclass
class Artwork:
    name: str
    group: str
    label: str
    image: Image.Image
    original: Image.Image
    payload: bytes = b""
    footprint: tuple | None = None
    runtime_flags: int = 0


def texture_footprint(name, original, visibility, replaced):
    """Keep the replacement inside the old sprite's normalized texture coordinates."""
    left, top, right, bottom = original.getbbox()
    if re.fullmatch(r"killstreak[0-6]", name):
        # The right half of the compact card is reserved for the guest counter.
        return left + 5, top + 3, min(left + 33, right), min(top + 29, bottom)
    if replaced:
        shape = original.getchannel("A").point(lambda a: 255 if a > 44 else 0)
        return shape.getbbox() or (left, top, right, bottom)
    shift_x, shift_y = {
        "nightvisiongoggles": (32, 0), "ammo_grenadelauncher": (34, 0),
        "button_melee_up_a": (0, 22),
    }.get(name, (0, 0))
    x, y, width_end, height_end = visibility
    return left + shift_x + x, top + shift_y + y, left + shift_x + width_end, top + shift_y + height_end


@lru_cache(maxsize=1)
def load_artwork(archive):
    base = archive / "textures/ui"
    paths = sorted(asset for asset in base.glob("ui_hud_*.p2t")
                   if asset.stem.removeprefix("ui_hud_") not in OVERLAYS)
    paths.extend(base / f"{name}.p2t" for name in STARS)
    result = {}
    for path in paths:
        stem = path.stem
        name = stem.removeprefix("ui_hud_")
        group, label = ("effects", STARS[stem]) if stem in STARS else entry(name)
        original, payload, fmt, mips = hud_texture(path)
        if fmt != 0x87000000 or mips != 1 or len(payload) != original.width * original.height:
            raise ValueError(f"Unexpected HUD texture storage: {path}")
        image = read_art(base, name, original.crop(original.getbbox()))
        image, sharpen = resolve_icon(image, group, stem)
        visible = image.getbbox()
        if not visible:
            raise ValueError(f"Missing foreground: {stem}")
        image = image.crop(visible)
        scale = min(3.6, 126 / image.width, 78 / image.height)
        image = finish_icon(stem, image, sharpen, scale)
        replaced = (re.fullmatch(r"killstreak[0-6]", name) or
                    name.startswith(("obit_killstreak_", "obit_equipment_")) or
                    (name.startswith("obit_weapon_") and int(name[-2:]) in FEED_WEAPON_TO_HUD))
        # Scope/NVG are authored half-screen masks that the game mirrors and tints.
        footprint = None if name in ("scope", "nightvision") else texture_footprint(name, original, visible, replaced)
        flags = NATIVE_CONTROL if name in ("nightvisiongoggles", "ammo_grenadelauncher") else 0
        if (group == "reticles" or name in EFFECTS or name in ("compass", "hitindicator") or
                name.startswith(("map_mission_", "map_mp_"))):
            flags |= NO_ICON_SHADOW
        result[stem] = Artwork(stem, group, label, image, original, payload, footprint, flags)

    with Image.open(ROOT / "port/nativ/assets/controls/codbod-stance-white.png") as board:
        for index, label in enumerate(("Стойка · стоя", "Стойка · присев", "Стойка · лёжа")):
            pose = board.crop((112*index, 168, 112*(index+1), 252)).convert("RGBA")
            name = f"stance_{index}"
            result[name] = Artwork(name, "effects", label, pose.crop(pose.getbbox()), pose)
    return result


def shadow_within_canvas(image, scale=1):
    alpha = image.getchannel("A")
    surface = Image.new("RGBA", image.size)
    for dx, dy, radius, strength in ((1, 2, 1.4, .26), (0, 1, .65, .21)):
        shadow = Image.new("RGBA", image.size)
        shadow.putalpha(alpha.filter(ImageFilter.GaussianBlur(radius * scale))
                        .point(lambda a: round(a * strength)))
        surface.alpha_composite(shadow, (round(dx * scale), round(dy * scale)))
    surface.alpha_composite(image)
    return surface


def image_uri(image):
    stream = BytesIO()
    image.save(stream, format="PNG", optimize=True)
    return data_uri("png", stream.getvalue())


def thumbnails(assets):
    entries = []
    for item in assets.values():
        icon = item.image.copy()
        icon.thumbnail((152, 108), Image.Resampling.LANCZOS)
        entries.append((item.name, item.group, item.label, image_uri(icon), not bool(item.runtime_flags & NO_ICON_SHADOW)))
    return entries


def native_image(item, *, include_control=False):
    """Resample the artwork into the same logical placement at a higher physical resolution."""
    width, height = item.original.size
    if item.footprint is None:
        # The guest mirrors this original half and applies the tint itself.
        return item.original.resize((width * 2, height * 2), Image.Resampling.BICUBIC), 2
    scale = 2 if max(width, height) <= 256 else 1
    if item.name == "ui_hud_nightvisiongoggles":
        scale = 4
    canvas = Image.new("RGBA", (width * scale, height * scale))
    left, top, right, bottom = item.footprint
    available = ((right - left) * scale, (bottom - top) * scale)
    target = ImageOps.contain(item.image, available, Image.Resampling.LANCZOS)
    x = left * scale + (available[0] - target.width) // 2
    y = top * scale + (available[1] - target.height) // 2
    canvas.alpha_composite(target, (x, y))
    if include_control and item.runtime_flags & NATIVE_CONTROL:
        glyph_width = 32 if item.name == "ui_hud_nightvisiongoggles" else 34
        cut = item.original.getbbox()[0] + glyph_width
        glyph = item.original.crop((0, 0, cut, height)).resize((cut * scale, height * scale), Image.Resampling.BICUBIC)
        canvas.alpha_composite(glyph)
    return canvas, scale
