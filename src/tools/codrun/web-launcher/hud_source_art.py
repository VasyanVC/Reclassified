"""Build browser HUD artwork from local GXT textures and GFx glyph outlines."""
from base64 import b64encode
from io import BytesIO
from pathlib import Path
import struct
import sys

from PIL import Image, ImageChops, ImageFilter

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools/hudx"))
from gfxx import BitReader, parse_body, _tag_payloads
from p2tx import decode_blocks


def data_uri(kind, data):
    return f"data:image/{kind};base64," + b64encode(data).decode("ascii")


def hud_texture(path):
    data = path.read_bytes()
    gxt = data.index(b"GXT\0", 312, 1100)
    count, data_offset, data_size = struct.unpack_from("<III", data, gxt + 8)
    offset, size, palette, flags, kind, fmt, width, height, mips = struct.unpack_from(
        "<III III HH I", data, gxt + 32
    )
    if count != 1 or kind != 0 or fmt not in (0x85000000, 0x87000000):
        raise ValueError(f"Unsupported GXT texture: {path.name}")
    start = gxt + offset
    block_size = 8 if fmt == 0x85000000 else 16
    level_size = width * height * block_size // 16
    if offset < data_offset or level_size > size or offset + size > data_offset + data_size or start + size > len(data):
        raise ValueError(f"Invalid GXT bounds: {path.name}")
    payload = data[start:start + level_size]
    pixels = decode_blocks(payload, 257 if block_size == 8 else 259,
                           width // 4, height // 4, "MORTON")
    return Image.fromarray(pixels), payload, fmt, mips


def png_image(path):
    image, _, _, _ = hud_texture(path)
    return image.crop(image.getbbox())


def equipment_foreground(image, throwback, cutout=False):
    """Match the native HUD texture cleanup on the original artwork."""
    pixels = []
    for r, g, b, alpha in image.get_flattened_data():
        foreground = (max(r, g, b) - 12) / 17
        if cutout:
            foreground = max(foreground, (alpha - 79) / 20)
        if throwback and 5 * r > 8 * g:
            foreground = max((alpha - 145) / 55, (r - 195) / 24)
        opacity = ((4 if throwback else 12) * alpha + 2) // 5
        pixels.append((r, g, b, round(min(210, opacity) * max(0, min(1, foreground)))))
    image.putdata(pixels)
    return image


def outline(data):
    bits = BitReader(data)
    fill, line = bits.read_ub(4), bits.read_ub(4)
    x = y = 0
    commands = []
    contour = False
    while True:
        if bits.read_ub(1):
            straight, width = bits.read_ub(1), bits.read_ub(4) + 2
            if not contour:
                commands.append(f"M{x} {y}")
                contour = True
            if straight:
                if bits.read_ub(1):
                    x += bits.read_sb(width)
                    y += bits.read_sb(width)
                elif bits.read_ub(1):
                    y += bits.read_sb(width)
                else:
                    x += bits.read_sb(width)
                commands.append(f"L{x} {y}")
            else:
                cx, cy = x + bits.read_sb(width), y + bits.read_sb(width)
                x, y = cx + bits.read_sb(width), cy + bits.read_sb(width)
                commands.append(f"Q{cx} {cy} {x} {y}")
            continue
        flags = bits.read_ub(5)
        if not flags:
            if contour:
                commands.append("Z")
            return "".join(commands)
        if flags & 16:
            raise ValueError("Unexpected new style table in GFx glyph")
        if flags & 1:
            if contour:
                commands.append("Z")
                contour = False
            width = bits.read_ub(5)
            x, y = bits.read_sb(width), bits.read_sb(width)
        for flag, width in ((2, fill), (4, fill), (8, line)):
            if flags & flag:
                bits.read_ub(width)


def read_font(path, name):
    data = path.read_bytes()
    for font in _tag_payloads(data, parse_body(data)["tags"])[75]:
        flags, name_length = font[2], font[4]
        if name not in font[5:5 + name_length]:
            continue
        header = 5 + name_length
        count, = struct.unpack_from("<H", font, header)
        origin = header + 2
        offset_type = "I" if flags & 8 else "H"
        offsets = struct.unpack_from(f"<{count + 1}{offset_type}", font, origin)
        codes_start = origin + offsets[-1]
        code_type = "H" if flags & 4 else "B"
        codes = struct.unpack_from(f"<{count}{code_type}", font, codes_start)
        advances = struct.unpack_from(f"<{count}h", font,
                                      codes_start + struct.calcsize(f"<{count}{code_type}") + 6)
        return {chr(code): (font[origin + offsets[i]:origin + offsets[i + 1]], advances[i])
                for i, code in enumerate(codes)}
    raise ValueError(f"Missing GFx font {name!r}")


def build_art(archive, english, *, grenade_count_dx, lethal_count_dx, streak_count_dx, streak_art_dx, reviewed=None):
    paths = {p.stem.lower(): p for p in (archive / "textures/ui").rglob("*.p2t")}
    glyphs = read_font(archive / "frontend/en/fonts.gfx", b"Helvetica Medium Condensed")
    nlu = next(p for p in archive.rglob("game.nlu") if p.parent.name == "ru")
    translations = dict(line.split(" ", 1) for line in nlu.read_text(encoding="utf-16").splitlines() if " " in line)

    def label(key, en):
        return en if english else translations[key]

    def text(value, x, y, height, color="#b4d1de", *, centered=False, shadow=False):
        scale = height / 20480
        pen = 0
        paths = []
        for char in value:
            shape, advance = glyphs[char]
            path = outline(shape)
            if path:
                paths.append(f'<path transform="translate({pen})" d="{path}"/>')
            pen += advance
        if centered:
            x -= pen * scale / 2
        glyph_paths = "".join(paths)
        foreground = f'<g fill="{color}" transform="translate({x:.3f} {y}) scale({scale})">{glyph_paths}</g>'
        backdrop = (f'<g fill="#121619" transform="translate({x+1:.3f} {y+1.5}) scale({scale})">'
                    f'{glyph_paths}</g>') if shadow else ""
        return f'<g fill-rule="evenodd">{backdrop}{foreground}</g>'

    def replacement(name, crop=None):
        art = reviewed.get(name) if reviewed else None
        if not art or not art.footprint:
            return None
        from hud_artwork import native_image, shadow_within_canvas
        image, scale = native_image(art)
        if not art.runtime_flags & 2:
            image = shadow_within_canvas(image, scale)
        left, top, right, bottom = art.original.getbbox()
        if crop:
            left, top, right, bottom = left + crop[0], top + crop[1], left + crop[2], top + crop[3]
        return image.crop((left * scale, top * scale, right * scale, bottom * scale))

    def sprite(name, x, y, width, height, *, crop=None, opacity=1, fill=False, foreground=False, tight=False, alpha_gain=1):
        image = replacement(name, crop)
        if image is None:
            image = png_image(paths[name])
            if crop:
                image = image.crop(crop)
            if foreground:
                image = equipment_foreground(image, name=="ui_hud_button_throwback",
                                             name.startswith(("ui_hud_button_equipment", "ui_hud_button_killstreak")))
        if alpha_gain != 1:
            image.putalpha(image.getchannel("A").point(lambda value: min(255, round(value * alpha_gain))))
        if tight:
            bounds = image.getchannel("A").point(lambda value: 255 if value >= 40 else 0).getbbox()
            if bounds:
                image = image.crop(bounds)
        return embed_sprite(image, x, y, width, height, opacity=opacity, fill=fill)

    def embed_sprite(image, x, y, width, height, *, opacity=1, fill=False):
        buffer = BytesIO()
        image.save(buffer, format="PNG")
        fit = "none" if fill else "xMidYMid meet"
        return (f'<image preserveAspectRatio="{fit}" x="{x}" y="{y}" width="{width}" height="{height}" '
                f'opacity="{opacity}" href="{data_uri("png", buffer.getvalue())}"/>')

    def svg(width, height, *parts):
        data = (f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
                f'viewBox="0 0 {width} {height}">' + "".join(parts) + "</svg>")
        return data_uri("svg+xml", data.encode())

    def ammo(magazine, reserve, low=False):
        # The plate fills the same bounds as the recorded game draw. Each digit
        # sits in a native HUD cell, including narrow digits such as 1.
        plate = sprite("ui_hud_ammo", 0, 2, 164, 67, crop=(5, 26, 170, 98), fill=True)
        loaded = [text(digit, 80.5 - 28.5 * index, 62, 58, centered=True)
                  for index, digit in enumerate(reversed(magazine))]
        stored = [text(digit, 108.2 + 14.4 * index, 40, 28, "#fa2827" if low else "#b4d1de", centered=True)
                  for index, digit in enumerate(reserve)]
        return svg(164, 69, plate, *loaded, *stored)

    tactical_sprite = "ui_hud_button_equipment4"
    lethal_sprite = "ui_hud_button_equipment0"
    throwback_sprite = "ui_hud_button_throwback"
    streak_sprite = "ui_hud_button_killstreak0"

    def equipment(name, number=None, frame=None):
        if name == tactical_sprite:
            width, height, area = 144, 116, (9, 7, 128, 96)
        elif name == lethal_sprite:
            width, height, area = 132, 119, (6, 8, 128, 96)
        elif name == throwback_sprite:
            width, height, area = 128, 128, (1, 0, 126, 128)
        else:
            width, height, area = 169, 122, (45 + streak_art_dx, 28, 83, 83)
        layers = [sprite(frame, 0, 0, width, height, opacity=.55)] if frame else []
        layers.append(sprite(name, *area, foreground=True))
        if number is not None:
            if name == streak_sprite:
                layers.append(text(number, 135 + streak_count_dx, 97, 29))
            else:
                count_x = 89 + grenade_count_dx if name == tactical_sprite else 92 + lethal_count_dx
                layers.append(text(number, count_x, 83, 29))
        return svg(width, height, *layers)

    knife_crop = (0, 16, 128, 101)
    nvg = "ui_hud_nightvisiongoggles"
    nvg_crop = (32, 0, 72, 34)
    launcher_crop = (30, 0, 86, 32)
    nvg_control = replacement(nvg, nvg_crop)
    if nvg_control is None:
        nvg_control = png_image(paths[nvg]).crop(nvg_crop)
        nvg_control = nvg_control.resize((nvg_control.width * 4, nvg_control.height * 4), Image.Resampling.LANCZOS)
        channels = nvg_control.convert("RGB").filter(ImageFilter.UnsharpMask(radius=1.6, percent=90, threshold=4))
        channels.putalpha(nvg_control.getchannel("A"))
        nvg_control = channels

    def knife(outlined):
        name = "ui_hud_button_melee_up_a"
        if outlined:
            return svg(128, 113, sprite(name, 0, 0, 128, 113, foreground=True))
        return svg(128, 113, sprite(name, 0, 16, 128, 81, crop=knife_crop, opacity=.8, foreground=True))

    def optic(name, *, night=False):
        left = sprite(name, 0, 0, 480, 544, fill=True)
        background = '<rect width="960" height="544" fill="#087e12" opacity=".23"/>' if night else ""
        return svg(960, 544, background, left, f'<g transform="translate(960) scale(-1 1)">{left}</g>')

    def optic_thumbnail(name, *, night=False):
        half = png_image(paths[name])
        alpha = half.getchannel("A")
        if night:
            ink = alpha.point(lambda value: round(max(0, value - 42) * .68))
            color = "#62c970"
        else:
            highlights = half.convert("L").point(lambda value: min(255, max(0, value - 12) * 5))
            ink = ImageChops.multiply(alpha, highlights)
            # Add the native horizontal reticle where its alpha rises above the surrounding lens.
            strip = ImageChops.subtract(alpha.crop((0, 250, half.width, 261)), alpha.crop((0, 239, half.width, 250)))
            reticle = Image.new("L", half.size)
            reticle.paste(strip, (0, 250))
            ink = ImageChops.lighter(ink, reticle).filter(ImageFilter.MaxFilter(5))
            color = "#08090b"
        layer = Image.new("RGBA", half.size, color)
        layer.putalpha(ink)
        left = embed_sprite(layer, 0, 0, 48, 54, fill=True)
        return svg(96, 54, left, f'<g transform="translate(96) scale(-1 1)">{left}</g>')

    def damage_directions(size):
        center = size / 2
        arc = sprite("ui_hud_damage", size * .025, size * .29, size * .115, size * .42,
                     alpha_gain=1.5 if size < 100 else 1)
        return svg(size, size, *(f'<g transform="rotate({angle} {center} {center})">{arc}</g>'
                                 for angle in (0, 90, 180, 270)))

    def stance_thumbnail():
        # Match the default agent row of the game atlas, including its white ink.
        board = ROOT / "port/nativ/assets/controls/codbod-stance-white.png"
        with Image.open(board) as image:
            tiles = []
            for index in range(3):
                pose = image.crop((112*index, 168, 112*(index+1), 252)).convert("RGBA")
                pose = pose.crop(pose.getbbox())
                pose.thumbnail((128, 128), Image.Resampling.LANCZOS)
                tiles.append(embed_sprite(pose, index * 36 + 2, 2, 32, 36))
        return svg(108, 40, *tiles)

    def message(value, width, height, font, color="#dceaf1"):
        return svg(width, height, text(value, 3, min(height - 3, font + 1), font, color))

    timer = label("UI_STAT_TIMEPLAYED", "Time elapsed") + "  00:03"
    status = label("UI_STAT_HOSTILES", "Hostiles:") + "  12"
    interaction = label("UI_PROMPT_COLLECTINTEL", "Hold □ to collect the intel")
    subtitle = label("VO_CIN_CS01_JAC_010", "Special Agent Jackson. Office of the Inspector General.").split("¶")[0].strip()
    weapon = label("UI_WEAPON_UZI", "Uzi")
    reload = label("UI_HUD_NOTIFY_RELOAD", "□ RELOAD")
    steady = label("UI_TUT_HD_BREATH", "Hold breath")
    launcher = "ui_hud_ammo_grenadelauncher"
    common = {
        2: message(timer, 143, 29, 19, "#b4d1de"),
        4: equipment(tactical_sprite, "4"),
        5: equipment(lethal_sprite, "4"),
        6: knife(False),
        7: svg(26, 327, sprite("ui_hud_button_melee_up_b", 0, 0, 26, 327, opacity=.57)),
        8: svg(94, 94, *(sprite("ui_hud_reticle_crosshair_white", x, y, 16, 16)
                           for x, y in ((39, 8), (39, 70))),
               '<g transform="rotate(90 47 47)">' +
               sprite("ui_hud_reticle_crosshair_white", 39, 4, 16, 16) +
               sprite("ui_hud_reticle_crosshair_white", 39, 74, 16, 16) + '</g>'),
        9: svg(66, 66, sprite("ui_hud_hitindicator", 14, 14, 38, 38)),
        10: svg(960, 544, sprite("ui_hud_damage_sideb2", 0, 0, 184, 544, opacity=.55, fill=True),
                '<g transform="translate(960) scale(-1 1)">' +
                sprite("ui_hud_damage_sideb2", 0, 0, 184, 544, opacity=.55, fill=True) + '</g>'),
        11: damage_directions(500),
        12: svg(210, 69, text("00:00.00", 26, 47, 31, "#ffffff")),
        13: svg(160, 115, text("+100xp", 80, 66, 32, "#d1e695", centered=True, shadow=True)),
        14: svg(520, 76, text(label("UI_HUD_OBJECTIVE_NEW", "New objective"), 10, 28, 27, "#f7e894"),
                text(label("UI_OBJ04_INTEL", "Collect the intel"), 10, 57, 22)),
        15: message(label("UI_HUD_HOSTILES_WAVE", "Wave") + "  1", 340, 76, 35),
        16: svg(456, 88, text(interaction, 228, 48, 28, "#ffffff", centered=True, shadow=True)),
        17: svg(640, 33, text(subtitle, 320, 25, 23, "#ffffff", centered=True, shadow=True)),
        18: message(status, 228, 112, 21, "#b4d1de"),
        19: equipment(throwback_sprite),
        20: equipment(streak_sprite, "1"),
        21: svg(960, 544, sprite("ui_hud_grenadeindicator_grenade", 452, 242, 56, 56)),
        22: svg(80, 80, sprite("ui_hud_waypoint", 11, 11, 58, 58)),
        23: svg(75, 37, embed_sprite(nvg_control, 33, 0, 41, 37)),
        24: optic("ui_hud_scope"),
        25: svg(210, 35, text(reload, 105, 26, 27, "#ffffff", centered=True, shadow=True)),
        43: svg(680, 120, text("Hostage killed" if english else "Заложник убит", 340, 70, 29, "#ffffff", centered=True, shadow=True)),
        26: svg(832, 77, text(steady, 416, 64, 30, "#ffffff", centered=True, shadow=True)),
        27: svg(540, 135, text(label("UI_TUT_INTEL_HEAD_NOVA7", "Intel acquired"), 12, 30, 30),
                text(label("UI_OBJ04_INTEL", "Collect the intel"), 12, 62, 22)),
        28: svg(130, 34, sprite(launcher, 30, 1, 56, 32, crop=launcher_crop), text("3", 94, 28, 30)),
        29: svg(399, 33, text(weapon, 280, 25, 29, "#b4d1de", shadow=True)),
        30: optic("ui_hud_nightvision", night=True),
    }
    stars = [sprite("ui_mnu_star_1", x, 12, 49, 49) for x in (45, 105, 165)]
    common[41] = svg(228, 112, *stars)
    common[42] = svg(94, 52,
        sprite("ui_hud_weapon_00", 14, 4, 47, 20),
        sprite("ui_hud_weapon_18", 14, 28, 47, 20, opacity=.61))
    trial_status = svg(228, 112,
                       text("Kills  0" if english else "Убито  0", 95, 78, 20),
                       text("Civilians  0" if english else "Гражданские  0", 43, 99, 20))
    def catalog_icon(name, *, foreground=True, crop=None, height=40):
        return svg(72, height, sprite(name, 2, 1, 68, height - 2, crop=crop, foreground=foreground, tight=True))

    def caption_preview(*lines, color="#b4d1de"):
        # Size the catalog SVG to the localized glyph advances, independent of in-game bounds.
        width = 8 + max(sum(glyphs[ch][1] for ch in line) * 21 / 20480 for line in lines)
        width = int(width) + 1
        return svg(width, 25 * len(lines) + 6, *(
            text(line, width / 2, 20 + 25 * i, 21, color if i == 0 else "#b4d1de", centered=True)
            for i, line in enumerate(lines)))

    thumbnails = {
        4: catalog_icon(tactical_sprite, height=46),
        5: catalog_icon(lethal_sprite, height=46),
        6: catalog_icon("ui_hud_button_melee_up_a", crop=knife_crop),
        9: svg(56, 56, sprite("ui_hud_hitindicator", 0, 0, 56, 56, tight=True)),
        11: damage_directions(64),
        13: svg(112, 42, text("+100xp", 56, 32, 35, "#d1e695", centered=True, shadow=True)),
        14: caption_preview(label("UI_HUD_OBJECTIVE_NEW", "New objective"),
                            label("UI_OBJ04_INTEL", "Collect the intel"), color="#f7e894"),
        15: message(label("UI_HUD_HOSTILES_WAVE", "Wave") + "  1", 125, 35, 29),
        18: message(status, 140, 30, 21, "#b4d1de"),
        16: caption_preview("Hold □" if english else "Удерживайте □",
                            "to collect the intel" if english else "чтобы взять данные", color="#fff"),
        17: caption_preview("Special Agent Jackson." if english else "Спецагент Джексон.",
                            "Office of the Inspector" if english else "Управление генерального",
                            "General." if english else "инспектора."),
        19: catalog_icon(throwback_sprite, height=46),
        20: catalog_icon("ui_hud_button_killstreak0"),
        21: catalog_icon("ui_hud_grenadeindicator_grenade", foreground=False),
        23: svg(72, 40, embed_sprite(nvg_control, 9, 2, 54, 36)),
        24: optic_thumbnail("ui_hud_scope"),
        30: optic_thumbnail("ui_hud_nightvision", night=True),
        31: stance_thumbnail(),
        41: svg(228, 65, *stars),
        42: common[42],
        43: message("Hints" if english else "Подсказки", 146, 37, 22),
        26: message(steady, 146, 37, 24),
        29: message(weapon, 100, 34, 30),
        27: caption_preview(label("UI_TUT_INTEL_HEAD_NOVA7", "Intel acquired"),
                            label("UI_OBJ04_INTEL", "Collect the intel")),
    }
    def outlined(tactical, lethal):
        return {4: equipment(tactical_sprite, tactical, "ui_hud_button_equipment0_up"),
                5: equipment(lethal_sprite, lethal, "ui_hud_button_equipment1_up"), 6: knife(True)}

    streak_frame = {20: equipment(streak_sprite, "1", frame="ui_hud_button_killstreak_up")}
    outlined_art = {"operations": outlined("4", "4") | streak_frame,
                    "trials": {6: knife(True)} | streak_frame, "hostiles": outlined("2", "2") | streak_frame}
    stock_lines = {}
    boxes = {4: ("ui_hud_button_equipment0_up", 816, 54, 144, 116),
             5: ("ui_hud_button_equipment1_up", 828, 166, 132, 119),
             6: ("ui_hud_button_melee_down_a", 832, 289, 128, 113),
             7: ("ui_hud_button_melee_up_b", 806, 92, 26, 327)}
    for mode, assets in outlined_art.items():
        stock_lines[mode] = svg(960, 544, *(sprite(*boxes[i], opacity=.57) for i in assets if i in boxes))
    frame_art = {
        "rail": svg(960, 544, sprite(*boxes[7], opacity=.57)),
        "thumbnail": svg(180, 328, *(sprite(name, x - 792, y - 64, width, height, opacity=.9)
                                     for name, x, y, width, height in boxes.values())),
    }
    before, after = (part.strip() for part in interaction.split("□", 1))
    prompt_font = 23
    before_width = sum(glyphs[char][1] for char in before) * prompt_font / 20480
    bound_interaction = svg(456, 88, text(before, 200 - before_width, 49, prompt_font, shadow=True),
                            text(after, 256, 49, prompt_font, shadow=True))
    reload_text = reload.removeprefix("□").strip()
    reload_font = 27
    reload_width = round(sum(glyphs[char][1] for char in reload_text) * reload_font / 20480) + 5
    bound_reload = svg(reload_width, 35, text(reload_text, 2, 26, reload_font, "#ffffff", shadow=True))
    bound_prompts = {"boundInteraction": bound_interaction, "boundReload": bound_reload}
    return common, thumbnails, outlined_art, stock_lines, frame_art, bound_prompts, {
        "operations": {1: ammo("32", "256")},
        "trials": {1: ammo("10", "59"), 18: trial_status},
        "hostiles": {1: ammo("6", "12", True),
                     4: equipment(tactical_sprite, "2"),
                     5: equipment(lethal_sprite, "2")},
    }
