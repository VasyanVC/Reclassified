"""Create, select, export and import separate local PCSB00232 profiles."""

import argparse
import hashlib
import io
import json
import math
import os
from pathlib import Path
import re
import shutil
import stat
import struct
import tempfile
import unicodedata
import uuid
import zipfile
import zlib


TITLE_ID = "PCSB00232"
TITLE_FORMAT = "nativ-codbod-profile"
NAME_FILE = "profile-name.txt"
ACTIVE_FILE = "active.txt"
DEFAULT_DELETED = "default-deleted"
MANIFEST = "manifest.json"
TROPHIES = "fs/ux0/user/00/trophy/data/NPWR03875_00/nativ_trophies.txt"
PLAYTIME = "playtime-sessions.txt"
KILL_TOTAL = "fs/reclassified-kills.txt"
KILL_DELTA = "fs/reclassified-kills.log"
COMBAT = "fs/reclassified-combat.log"
COMBAT_MAX = 8 * 1024 * 1024
MAX_KILLS = (1 << 53) - 1
SAVE_FILES = ("fs/savedata0/.slot0", "fs/savedata0/level.dat", "fs/savedata0/profile.dat")
REQUIRED_SETTINGS = ("settings.ini", "launcher/settings.ini")
PRESET_FILES = tuple(f"settings.ini.{group}-{slot}.ini" for group, count in (("hud", 6), ("image", 5))
                     for slot in range(1, count + 1))
SETTING_FILES = REQUIRED_SETTINGS + PRESET_FILES
GAMEPLAY_CHEATS = frozenset("health ammo onehit grenades tactical precision quiet_enemies tutorial allies skip_intros skip_outros".split())
CHEAT_ACTIONS = tuple("unlock mission-stars special-stars mission-score special-score mission-time "
                      "special-time wave-stars wave-score wave-progress account trophies".split())
CHEAT_FILES = tuple(f"fs/.local-cheats/{action}.json" for action in CHEAT_ACTIONS)
HUD_PRESETS = "hud-presets.json"
SETTINGS_MAX = 32 * 1024
ARCHIVE_MAX = COMBAT_MAX + 2 * 1024 * 1024
MEMBER_SIZES = {file: SETTINGS_MAX for file in SETTING_FILES} | {
    **{file: 16 * 1024 for file in CHEAT_FILES}, HUD_PRESETS: 256 * 1024,
    MANIFEST: 8192, TROPHIES: 8192, PLAYTIME: 128 * 1024, KILL_TOTAL: 17, COMBAT: COMBAT_MAX,
    SAVE_FILES[0]: 844, SAVE_FILES[1]: 65536, SAVE_FILES[2]: 65536,
}
NAME_CHARS = 24
NAME_BYTES = 48
ID_FORMAT = re.compile(r"[0-9a-f]{32}\Z")
NUMBER = re.compile(r"[+-]?(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?\Z")
OPTION = re.compile(r"[a-z][a-z0-9_]{0,94}\Z")
CHOICES = {
    "codbod_world_grid": {"1", "2", "3", "4", "5"},
    "codbod_model_lod": {"1", "2", "3", "4", "5"},
    "codbod_fsr_mode": {"0", "1", "2", "3", "4"},
    "codbod_fsr_version": {"3.1.6", "2.3.4"},
    "codbod_specular": {"0", "0.25", "0.5", "0.75", "1"},
    "codbod_halo": {"0", "0.25", "0.5", "0.75", "1"},
    "codbod_bloom": {"0", "0.25", "0.5", "0.75", "1"},
    "codbod_shadow_atlas": {"0", "1", "2", "3"},
    "codbod_texture_lod": {"0", "1", "1.5", "2", "3", "4"},
    "codbod_smaa_quality": {"0", "1", "2", "3", "4", "8", "16"},
    "aspect": {"fit", "stretch", "fill"}, "aspect_ratio": {"native", "21:9", "32:9", "window"},
    "hud_layout": {"edges", "16:9", "stretch"}, "vsync": {"on", "off"},
    "input_mode": {"auto", "pad", "kbm"}, "controller_layout": {"0", "1", "2"},
    "shoulder_buttons": {"triggers", "bumpers"}, "gyro_pose": {"upright", "flat"},
    "camera": {"light", "dark", "webcam"}, "save_dialog": {"ask", "auto"},
    "codbod_mouse_fire_button": {"left", "middle", "right", "x1", "x2", "none"},
    "codbod_mouse_aim_button": {"left", "middle", "right", "x1", "x2", "none"},
    "codbod_profile_avatar": {str(i) for i in range(29)},
    "codbod_profile_avatar_tone": {"0", "1", "2", "3"},
    "codbod_mouse_wheel_up_switch": {"0", "1"}, "codbod_mouse_wheel_down_switch": {"0", "1"},
    "codbod_gamepad_rumble": {"0", "1"}, "launcher_language": {"ru", "en", "de", "fr", "it", "es", "pl", "ja"},
}
NUMERIC_SETTINGS = frozenset("""
    render_scale fullscreen frame_rate post_aa sharpen frame_gen frame_gen_motion frames_in_flight fsr
    codbod_shadow_quality codbod_light_quality codbod_lod_quality codbod_draw_distance
    anisotropy shadow_filter full_res_world ssao ssao_strength osd mouse_look raw_look mouse_sens mouse_invert
    mouse_deadzone stick_deadzone touch_cursor_speed touch_cursor_draw_directions touch_twist_speed gyro gyro_sens
    volume audio_sync_trim_ms audio_buffers codbod_audio_continuous codbod_audio_reserve_ms
    fov view_distance scenery_detail character_detail qte_time
    menu_hint_shown bindings_own touch_intro_shown codbod_frame_rate codbod_fov_degrees codbod_kill_marker
    codbod_menu_cursor
""".split())
NUMERIC_PREFIXES = ("codbod_hud_", "codbod_display_", "codbod_qol_")
SDL_PUNCTUATED_KEYS = {"Clear / Again", "Keypad &&", "Keypad +/-", "Keypad = (AS400)", "Keypad ||"}


def link(path):
    return path.is_symlink() or getattr(path, "is_junction", lambda: False)()


def member_path(root, member):
    path = root
    for part in Path(member).parts:
        path /= part
        if link(path):
            raise ValueError(f"profile member must be a real local file: {member}")
    return path if path.exists() else None


def regular_member(root, member):
    path = member_path(root, member)
    if path is not None and not path.is_file():
        raise ValueError(f"invalid profile member: {member}")
    return path


def read_member(root, member, limit):
    path = regular_member(root, member)
    if path is None:
        return None
    with path.open("rb") as stream:
        data = stream.read(limit + 1)
    if len(data) > limit:
        raise ValueError(f"profile member is too large: {member}")
    return data


def record_launch(profile, timestamp):
    # A spawn can outlive its launcher. Save the date independently of the exit duration.
    if 0 < timestamp < 10_000_000_000:
        append_playtime(profile, f"@{timestamp}\n".encode("ascii"))


def record_playtime(profile, seconds):
    if 0 < seconds < 1_000_000_000:
        append_playtime(profile, f"{seconds}\n".encode("ascii"))


def append_playtime(profile, row):
    root = Path(profile)
    journal = regular_member(root, PLAYTIME) or root / PLAYTIME
    with journal.open("a+b", buffering=0) as stream:
        size = stream.seek(0, os.SEEK_END)
        if size:
            stream.seek(-1, os.SEEK_END)
            if stream.read(1) != b"\n":
                row = b"\n" + row
        if size + len(row) > MEMBER_SIZES[PLAYTIME]:
            raise ValueError("profile playtime journal is full")
        if stream.write(row) != len(row):
            raise OSError("short write to profile playtime journal")


def profile_name(value):
    value = unicodedata.normalize("NFC", value.strip(" "))
    legacy = bool(value) and value[0].isalnum() and all(char.isalnum() or char in " -_.'()’" for char in value)
    cascade = re.fullmatch(r"[A-Za-z0-9!?._-]+(?: \([0-9]+\))?", value) and re.search(r"[A-Za-z0-9]", value)
    if (not value or len(value) > NAME_CHARS or len(value.encode("utf-8")) > NAME_BYTES or
            not (legacy or cascade)):
        raise ValueError(f"invalid profile name (maximum {NAME_CHARS} characters and {NAME_BYTES} UTF-8 bytes)")
    return value


def stored_name(root):
    data = read_member(root, NAME_FILE, 256)
    return profile_name(data.decode("utf-8-sig").rstrip("\r\n")) if data else "Default"


def distinguish_name(store, desired):
    names = {"default"}
    for path in store.iterdir():
        if ID_FORMAT.fullmatch(path.name) and path.is_dir() and not link(path):
            try:
                names.add(stored_name(path).casefold())
            except (OSError, ValueError):
                continue
    result = desired
    serial = 1
    while result.casefold() in names:
        serial += 1
        suffix = f" ({serial})"
        stem = desired[:NAME_CHARS - len(suffix)]
        while len((stem + suffix).encode("utf-8")) > NAME_BYTES:
            stem = stem[:-1]
        result = stem.rstrip() + suffix
    return result


def portable_option(key, value):
    if re.fullmatch(r"codbod_grade_name_[1-5]", key):
        return bool(value) and len(value.encode("utf-8")) <= 64 and all(char.isprintable() for char in value)
    if re.fullmatch(r"codbod_grade_[1-5]_[0-7]", key):
        return bool(NUMBER.fullmatch(value)) and math.isfinite(float(value))
    if key in {"codbod_osd_x", "codbod_osd_y"}:
        return bool(re.fullmatch(r"[0-9]{1,5}", value)) and int(value) <= 10000
    bounds = {"codbod_osd_size": (75, 150), "codbod_grade_active": (-1, 5),
              "codbod_audio_voice": (0, 100), "codbod_audio_music": (0, 100), "codbod_audio_effects": (0, 100)}
    bounds["codbod_gamepad_rumble_strength"] = (0, 100)
    if key in {"codbod_gamepad_look_x", "codbod_gamepad_look_y"}:
        return bool(NUMBER.fullmatch(value)) and .25 <= float(value) <= 3
    if key in bounds:
        low, high = bounds[key]
        return bool(re.fullmatch(r"-?\d{1,3}", value)) and low <= int(value) <= high
    if key in CHOICES:
        return value in CHOICES[key]
    if key.startswith("codbod_cheat_"):
        return key.removeprefix("codbod_cheat_") in GAMEPLAY_CHEATS and value in {"0", "1"}
    if key == "game_language":
        return bool(OPTION.fullmatch(value))
    if key.startswith(("bind_", "padbind_")):
        return (len(value) == 1 and value.isprintable() or re.fullmatch(r"[\w +().-]*", value) is not None or
                value.startswith("Keypad ") and len(value) == 8 and value[-1].isprintable() or
                value in SDL_PUNCTUATED_KEYS)
    return ((key in NUMERIC_SETTINGS or key.startswith(NUMERIC_PREFIXES)) and bool(NUMBER.fullmatch(value))
            and math.isfinite(float(value)))


def portable_config(data, member):
    values = {}
    for line in data.decode("utf-8-sig").splitlines():
        key, found, value = line.partition("=")
        key, value = key.strip(), value.strip()
        if found and key == "codbod_fsr_version" and not portable_option(key, value):
            raise ValueError("unsupported FSR version in profile")
        if found and OPTION.fullmatch(key) and len(value.encode("utf-8")) <= 95 and portable_option(key, value):
            values[key] = value
    if member in REQUIRED_SETTINGS:
        values["online"] = "0"
        values["online_overlay"] = "0"
    return "".join(f"{key} = {value}\n" for key, value in sorted(values.items())).encode("utf-8")


def mount_app0(baseline):
    fs = baseline / "fs"
    app = fs / "app0"
    if not app.is_dir():
        data = read_member(baseline, "fs/app0.link", 4096)
        if not data:
            raise ValueError("baseline profile has no game data mount")
        target = data.decode("utf-8-sig").rstrip("\r\n")
        if not target or any(char in target for char in "\0\r\n"):
            raise ValueError("invalid baseline game data mount")
        app = fs / target
    if not app.is_dir():
        # A fresh launcher writes this one placeholder before game preparation.
        # Permit profile setup and switching without manufacturing game data.
        # An arbitrary missing mount, a stale link or a standalone CLI still fails.
        library = os.environ.get("ATIV_DUMP")
        legacy = os.environ.get("ATIV_CODBOD_LEGACY_PROFILE")
        store = os.environ.get("ATIV_CODBOD_PROFILE_STORE")
        if library and legacy and store and not app.exists() and not link(app):
            root = baseline.resolve()
            local = (root == Path(legacy).resolve() or
                     (ID_FORMAT.fullmatch(root.name) and root.parent == Path(store).resolve()))
            placeholder = Path(library) / "decrypted" / TITLE_ID / "recomp/fs/app0"
            if local and Path(os.path.abspath(app)) == Path(os.path.abspath(placeholder)):
                return placeholder.absolute()
        raise ValueError("baseline game data is missing")
    return app.resolve(strict=True)


def validate_save(data, file):
    if file == SAVE_FILES[0]:
        if len(data) not in (0, 844):
            raise ValueError("unsupported PCSB00232 save slot record")
        return
    if len(data) != 65536:
        raise ValueError(f"unsupported PCSB00232 save length: {file}")
    version, used, _, count = struct.unpack_from("<4I", data)
    first = 16 + count * 32
    if version != 10 or count > 32 or not first <= used <= len(data):
        raise ValueError(f"unsupported PCSB00232 save layout: {file}")
    sections = set()
    spans = []
    for index in range(count):
        name, start, length = struct.unpack_from("<20sII", data, 20 + index * 32)
        name = name.split(b"\0", 1)[0]
        if not name or name in sections or not first <= start <= used or length > used - start:
            raise ValueError(f"invalid PCSB00232 section: {file}")
        sections.add(name)
        if length:
            spans.append((start, start + length))
    spans.sort()
    if any(right[0] < left[1] for left, right in zip(spans, spans[1:])):
        raise ValueError(f"overlapping PCSB00232 save sections: {file}")


def tracked_kills(data):
    if not re.fullmatch(rb"[0-9]{1,16}\n", data) or int(data) > MAX_KILLS:
        raise ValueError("invalid confirmed elimination count")
    return int(data)


def section_of(data, name):
    count = struct.unpack_from("<I", data, 12)[0]
    for index in range(count):
        raw, start, size = struct.unpack_from("<20sII", data, 20 + index * 32)
        if raw.split(b"\0", 1)[0] == name:
            return start, size
    raise ValueError("missing PCSB00232 record section")


def cheat_offsets(data, action):
    if action == "account":
        start, size = section_of(data, b"StatManager")
        if size < 0x28:
            raise ValueError("invalid single-player stat record")
        magic, version, first, count, dense_a, dense_b, payload = struct.unpack_from("<7I", data, start)
        groups = start + 0x28 + 4 * (dense_a + dense_b) + 8 * first
        if ((magic, version) != (0x5A7E6A3E, 26) or first > 1 or count > 124 or
                payload > size - 0x28 or groups + 8 * count > start + 0x28 + payload):
            raise ValueError("invalid single-player stat record")
        xp = [offset + 4 for offset in range(groups, groups + 8 * count, 8)
              if struct.unpack_from("<I", data, offset)[0] == 0]
        if len(xp) != 1:
            raise ValueError("invalid single-player XP record")
        return range(xp[0], xp[0] + 4)

    start, size = section_of(data, b"Profile")
    if size < 0xA8 + 4 * 20 or data[start:start + 8] != b"NPR\0\x08\x00\x01\x00":
        raise ValueError("invalid mission result record")
    if action == "unlock":
        return range(start + 8, start + 28)
    group, metric = action.split("-")
    first, last = {"mission": (0, 10), "special": (10, 15), "wave": (15, 20)}[group]
    offset, width = {"stars": (8, 1), "score": (0x28, 4), "time": (0xA8, 4), "progress": (0xA8, 4)}[metric]
    return range(start + offset + first * width, start + offset + last * width)


def trophy_record(line):
    if not isinstance(line, bytes):
        raise ValueError("invalid PCSB00232 trophy journal")
    match = re.fullmatch(rb"([0-9]{1,2})[ \t]+([0-9]{1,20})", line.strip())
    if not match:
        raise ValueError("invalid PCSB00232 trophy journal")
    trophy, tick = map(int, match.groups())
    if trophy >= 34 or not 0 < tick < 1 << 64:
        raise ValueError("invalid PCSB00232 trophy journal")
    return trophy


def validate_cheat_snapshot(action, snapshot, files):
    value = json.loads(snapshot, object_pairs_hook=unique_json)
    if not isinstance(value, dict):
        raise ValueError("invalid local cheat history")
    if action == "trophies":
        added = value.get("added")
        if set(value) != {"added"} or TROPHIES not in files or not isinstance(added, list) or len(added) > 34:
            raise ValueError("invalid local trophy history")
        ids = [trophy_record(line.encode("ascii")) for line in added if isinstance(line, str)]
        if len(ids) != len(added) or len(ids) != len(set(ids)):
            raise ValueError("invalid local trophy history")
        return

    fields = value.get("fields")
    profile = files.get(SAVE_FILES[2])
    if set(value) != {"fields"} or profile is None or not isinstance(fields, list) or len(fields) > 21:
        raise ValueError("invalid local mission history")
    offsets = cheat_offsets(profile, action)
    previous = -1
    for field in fields:
        if not isinstance(field, list) or len(field) != 3:
            raise ValueError("invalid local mission history field")
        address, old, new = field
        if (type(address) is not int or address % 4 or not previous < address <= len(profile) - 4 or
                not all(isinstance(word, str) and re.fullmatch(r"[a-f0-9]{8}", word) for word in (old, new)) or old == new):
            raise ValueError("invalid local mission history field")
        if any(address + i not in offsets for i, (a, b) in enumerate(zip(bytes.fromhex(old), bytes.fromhex(new))) if a != b):
            raise ValueError("local cheat history changes an unrelated field")
        previous = address


def validate_hud_presets(data):
    parsed = json.loads(data, object_pairs_hook=unique_json)
    if not isinstance(parsed, dict) or set(parsed) != {"presets", "activePreset"}:
        raise ValueError("invalid HUD preset file")
    presets, active = parsed["presets"], parsed["activePreset"]
    if not isinstance(presets, list) or len(presets) > 40 or not isinstance(active, str):
        raise ValueError("invalid HUD preset list")
    identifiers = set()
    for preset in presets:
        if not isinstance(preset, dict) or set(preset) != {"id", "name", "base", "layers", "slotLines", "qol"}:
            raise ValueError("invalid HUD preset")
        identifier, name, layers = preset["id"], preset["name"], preset["layers"]
        if (not isinstance(identifier, str) or identifier in identifiers or
                (identifier != "modern" and not re.fullmatch(r"[0-9a-f]{8}(-[0-9a-f]{4}){3}-[0-9a-f]{12}", identifier)) or
                not isinstance(name, str) or not name.strip() or len(name.encode("utf-16-le")) > 80 or
                any(unicodedata.category(char) == "Cc" for char in name) or
                preset["base"] not in ("original", "modern") or type(preset["slotLines"]) is not bool or
                not isinstance(preset["qol"], list) or len(preset["qol"]) != 4 or
                any(type(option) is not bool for option in preset["qol"]) or
                not isinstance(layers, dict) or set(layers) != {"operations"}):
            raise ValueError("invalid HUD preset metadata")
        identifiers.add(identifier)
        items = layers["operations"]
        if not isinstance(items, list) or len(items) not in (42, 43):
            raise ValueError("invalid HUD preset widget count")
        for item in items:
            if (not isinstance(item, dict) or set(item) != {"x", "y", "size", "visible"} or type(item["visible"]) is not bool or
                    any(type(item[key]) not in (int, float) or not low <= item[key] <= high
                        for key, low, high in (("x", -100, 200), ("y", -100, 200), ("size", 50, 150)))):
                raise ValueError("invalid HUD preset widget")
    if active != "modern" and active not in identifiers:
        raise ValueError("unknown active HUD preset")


def validate_progress(files):
    if KILL_TOTAL in files:
        tracked_kills(files[KILL_TOTAL])
    if any(file in files for file in SAVE_FILES) and not all(file in files for file in SAVE_FILES):
        raise ValueError("incomplete PCSB00232 save slot")
    for file in SAVE_FILES:
        if file in files:
            validate_save(files[file], file)
    if any(not re.fullmatch(rb"[1-9][0-9]{0,8}|@[1-9][0-9]{0,9}", line) for line in files.get(PLAYTIME, b"").splitlines()):
        raise ValueError("invalid profile playtime journal")
    seen = set()
    for line in files.get(TROPHIES, b"").splitlines():
        trophy = trophy_record(line)
        if trophy in seen:
            raise ValueError("duplicate PCSB00232 trophy journal entry")
        seen.add(trophy)
    for action, member in zip(CHEAT_ACTIONS, CHEAT_FILES):
        if member in files:
            validate_cheat_snapshot(action, files[member], files)
    if HUD_PRESETS in files:
        validate_hud_presets(files[HUD_PRESETS])


def portable_files(profile):
    files = {}
    for file in (*SETTING_FILES, *SAVE_FILES, TROPHIES, PLAYTIME, COMBAT, *CHEAT_FILES, HUD_PRESETS):
        data = read_member(profile, file, MEMBER_SIZES[file])
        if data is not None or file in REQUIRED_SETTINGS:
            files[file] = data or b""
    baseline = read_member(profile, KILL_TOTAL, MEMBER_SIZES[KILL_TOTAL])
    delta = regular_member(profile, KILL_DELTA)
    if baseline is not None or delta is not None:
        count = (tracked_kills(baseline) if baseline is not None else 0) + (delta.stat().st_size if delta else 0)
        if count > MAX_KILLS:
            raise ValueError("confirmed elimination count exceeds the supported range")
        files[KILL_TOTAL] = f"{count}\n".encode("ascii")
    return files


def write_profile_text(target, text, encoding="utf-8"):
    handle, temporary = tempfile.mkstemp(prefix=".profile-write-", dir=target.parent)
    temporary = Path(temporary)
    try:
        with os.fdopen(handle, "wb") as stream:
            stream.write(f"{text}\n".encode(encoding))
            stream.flush()
            os.fsync(stream.fileno())
        temporary.replace(target)
    finally:
        temporary.unlink(missing_ok=True)


def write_active(store, identifier):
    write_profile_text(store / ACTIVE_FILE, identifier, "ascii")


def existing_profile(store, baseline, identifier):
    if identifier == "default":
        if (store / DEFAULT_DELETED).exists():
            raise ValueError("the default profile was deleted")
        path = baseline
    elif ID_FORMAT.fullmatch(identifier) and not link(store):
        path = store / identifier
    else:
        raise ValueError("invalid profile ID")
    if link(path) or not path.is_dir() or read_member(path, "settings.ini", SETTINGS_MAX) is None:
        raise ValueError("expected an existing local profile")
    if identifier != "default" and read_member(path, NAME_FILE, 256) is None:
        raise ValueError("named profile does not exist")
    return path


def rename_profile(store, baseline, identifier, value):
    path = existing_profile(store, baseline, identifier)
    desired = profile_name(value)
    others = [baseline] if identifier != "default" else []
    if store.is_dir() and not link(store):
        others.extend(item for item in store.iterdir()
                      if item.name != identifier and ID_FORMAT.fullmatch(item.name) and not link(item) and item.is_dir())
    if any(stored_name(item).casefold() == desired.casefold() for item in others):
        raise ValueError("a profile with this name already exists")
    read_member(path, NAME_FILE, 256)
    write_profile_text(path / NAME_FILE, desired)


def move_members(root, backup, members):
    moved = []
    try:
        for member in members:
            source = member_path(root, member)
            if source is None:
                continue
            target = backup / member
            target.parent.mkdir(parents=True, exist_ok=True)
            source.rename(target)
            moved.append(member)
    except (OSError, ValueError):
        restore_members(root, backup, moved)
        raise
    return moved


def restore_members(root, backup, members):
    for member in reversed(members):
        (backup / member).rename(root / member)


def purge_owned_folder(parent, path, prefix):
    parent = parent.resolve(strict=True)
    resolved = path.resolve(strict=True)
    if link(path) or resolved.parent != parent or path.parent.resolve(strict=True) != parent or not resolved.name.startswith(prefix):
        raise ValueError("refusing to remove a folder outside the selected profile store")
    shutil.rmtree(resolved)


def reset_profile_progress(store, baseline, identifier):
    path = existing_profile(store, baseline, identifier)
    members = ("fs/savedata0", str(Path(TROPHIES).parent), "fs/.local-cheats", PLAYTIME, KILL_TOTAL, KILL_DELTA, COMBAT)
    if not any(member_path(path, member) is not None for member in members):
        return
    backup = Path(tempfile.mkdtemp(prefix=".progress-backup-", dir=path))
    move_members(path, backup, members)


def available_profiles(store, baseline):
    result = []
    if not (store / DEFAULT_DELETED).exists():
        try:
            existing_profile(store, baseline, "default")
            result.append("default")
        except (OSError, ValueError):
            pass
    if not store.is_dir():
        return result
    for entry in sorted(store.iterdir(), key=lambda path: path.name):
        if not ID_FORMAT.fullmatch(entry.name):
            continue
        try:
            path = existing_profile(store, baseline, entry.name)
            if (read_member(path, "launcher/settings.ini", SETTINGS_MAX) is not None and
                    (regular_member(path, "fs/app0.link") is not None or (path / "fs/app0").is_dir())):
                result.append(entry.name)
        except (OSError, ValueError):
            continue
    return result


def remove_profile(store, baseline, identifier):
    path = existing_profile(store, baseline, identifier)
    if link(store):
        raise ValueError("profile store must be a real local directory")
    alternatives = [candidate for candidate in available_profiles(store, baseline) if candidate != identifier]
    if not alternatives:
        raise ValueError("the last profile cannot be removed")
    active = read_member(store, ACTIVE_FILE, 128)
    old_selection = active.decode("ascii").strip() if active else None
    selection = old_selection if old_selection in alternatives else alternatives[0]
    # On a wizard cancellation, restore the previous player as part of this
    # operation. A second WebView request can be lost when closing the window.
    if identifier != "default" and old_selection == identifier:
        try:
            progress = read_member(path, "setup-step.txt", 16)
            if progress and progress.strip() in {str(n).encode("ascii") for n in range(13)}:
                previous = (read_member(path, "setup-return.txt", 32) or b"").decode("ascii")
                if previous in alternatives:
                    selection = previous
        except (OSError, ValueError):
            # A damaged optional return hint cannot override active selection
            # or prevent deletion of a verified, explicitly selected draft.
            pass
    selection_changed = selection != old_selection
    prefix = ".deleting-profile-"
    if identifier != "default":
        backup = store / (prefix + uuid.uuid4().hex)
        path.rename(backup)
        try:
            if selection_changed:
                write_active(store, selection)
        except OSError:
            backup.rename(path)
            raise
        purge_owned_folder(store, backup, prefix)
        return

    # Keep the legacy app0 mount and installation resources readable after retiring its player.
    members = (*SETTING_FILES, NAME_FILE, HUD_PRESETS, PLAYTIME, "fs/savedata0", "fs/.local-cheats",
               KILL_TOTAL, KILL_DELTA, COMBAT, str(Path(TROPHIES).parent),
               *(item.name for item in path.glob(".progress-backup-*")))
    backup = Path(tempfile.mkdtemp(prefix=prefix, dir=path))
    moved = move_members(path, backup, members)
    try:
        if selection_changed:
            write_active(store, selection)
        write_profile_text(store / DEFAULT_DELETED, "1", "ascii")
    except OSError:
        restore_members(path, backup, moved)
        if selection_changed:
            if old_selection is None:
                (store / ACTIVE_FILE).unlink(missing_ok=True)
            else:
                write_active(store, old_selection)
        purge_owned_folder(path, backup, prefix)
        raise
    purge_owned_folder(path, backup, prefix)


def add_profile(store, app0, name, files):
    if link(store):
        raise ValueError("profile store must be a real local directory")
    store.mkdir(parents=True, exist_ok=True)
    name = distinguish_name(store, name)
    identifier = uuid.uuid4().hex
    destination = store / identifier
    with tempfile.TemporaryDirectory(prefix=".profile-", dir=store) as temporary:
        staged = Path(temporary) / identifier
        saved = dict(files)
        for file in SETTING_FILES:
            if file in files or file in REQUIRED_SETTINGS:
                saved[file] = portable_config(files.get(file, b""), file)
        saved[NAME_FILE] = f"{name}\n".encode("utf-8")
        mount = os.path.relpath(app0, destination / "fs") if os.environ.get("ATIV_CASCADE_PORTABLE") == "1" else app0
        saved["fs/app0.link"] = f"{mount}\n".encode("utf-8")
        for member, data in saved.items():
            target = staged / member
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(data)
        staged.rename(destination)
        try:
            write_active(store, identifier)
        except OSError:
            destination.rename(staged)
            raise
    return identifier


def file_record(data):
    return {"bytes": len(data), "sha256": hashlib.sha256(data).hexdigest()}


def export(profile, archive):
    if not profile.is_dir() or link(profile):
        raise ValueError("profile folder is missing or linked")
    name = stored_name(profile)
    files = portable_files(profile)
    validate_progress(files)
    for file in SETTING_FILES:
        if file in files:
            files[file] = portable_config(files[file], file)
    manifest = {"format": TITLE_FORMAT, "version": 1, "title_id": TITLE_ID, "name": name,
                "files": {file: file_record(data) for file, data in files.items()}}
    output = io.BytesIO()
    with zipfile.ZipFile(output, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as bundle:
        files[MANIFEST] = (json.dumps(manifest, ensure_ascii=False, sort_keys=True, indent=2) + "\n").encode("utf-8")
        for file, data in sorted(files.items()):
            info = zipfile.ZipInfo(file)
            info.compress_type = zipfile.ZIP_DEFLATED
            bundle.writestr(info, data)
    with archive.open("xb") as stream:
        try:
            stream.write(output.getbuffer())
            stream.flush()
        except OSError:
            stream.close()
            archive.unlink()
            raise


def unique_json(entries):
    result = dict(entries)
    if len(result) != len(entries):
        raise ValueError("duplicate profile manifest key")
    return result


def load_archive(archive):
    if archive.stat().st_size > ARCHIVE_MAX:
        raise ValueError("profile archive is too large")
    files = {}
    with zipfile.ZipFile(archive) as bundle:
        for info in bundle.infolist():
            file = info.filename
            if (file not in MEMBER_SIZES or file in files or file != info.orig_filename or
                    info.file_size > MEMBER_SIZES[file] or info.flag_bits & 1 or
                    info.compress_type not in (zipfile.ZIP_STORED, zipfile.ZIP_DEFLATED) or
                    stat.S_IFMT(info.external_attr >> 16) not in (0, stat.S_IFREG)):
                raise ValueError("unexpected, duplicate, linked or oversized archive member")
            with bundle.open(info) as stream:
                data = stream.read(MEMBER_SIZES[file] + 1)
            if len(data) != info.file_size:
                raise ValueError("profile archive length mismatch")
            files[file] = data
    if MANIFEST not in files or not all(file in files for file in REQUIRED_SETTINGS):
        raise ValueError("profile archive manifest or settings are missing")
    manifest = json.loads(files.pop(MANIFEST), object_pairs_hook=unique_json)
    if (not isinstance(manifest, dict) or manifest.get("format") != TITLE_FORMAT or
            type(manifest.get("version")) is not int or manifest["version"] != 1 or manifest.get("title_id") != TITLE_ID or
            not isinstance(manifest.get("name"), str) or
            manifest.get("files") != {file: file_record(data) for file, data in files.items()}):
        raise ValueError("unsupported or inconsistent profile archive")
    validate_progress(files)
    return profile_name(manifest["name"]), files


def activate(store, identifier):
    if link(store):
        raise ValueError("profile store must be a real local directory")
    if identifier == "default" and (store / DEFAULT_DELETED).exists():
        raise ValueError("the default profile was deleted")
    if identifier != "default":
        path = store / identifier
        if not ID_FORMAT.fullmatch(identifier) or link(path) or not path.is_dir():
            raise ValueError("unknown profile")
        if not all(read_member(path, file, MEMBER_SIZES[file]) is not None for file in REQUIRED_SETTINGS):
            raise ValueError("profile settings are missing")
        mount_app0(path)
    store.mkdir(parents=True, exist_ok=True)
    write_active(store, identifier)
    return identifier


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="operation", required=True)
    for name, arguments in {
        "create": (("store", Path), ("baseline", Path), ("name", str)),
        "import": (("store", Path), ("baseline", Path), ("archive", Path)),
        "export": (("profile_root", Path), ("archive", Path)),
        "activate": (("store", Path), ("identifier", str)),
        "rename": (("store", Path), ("baseline", Path), ("identifier", str), ("name", str)),
        "reset": (("store", Path), ("baseline", Path), ("identifier", str)),
        "delete": (("store", Path), ("baseline", Path), ("identifier", str)),
    }.items():
        command = commands.add_parser(name)
        for key, type_ in arguments:
            command.add_argument(key, type=type_)
    args = parser.parse_args()
    try:
        if args.operation == "export":
            export(args.profile_root, args.archive)
            return
        if args.operation == "activate":
            print(activate(args.store, args.identifier))
            return
        if args.operation == "rename":
            rename_profile(args.store, args.baseline, args.identifier, args.name)
            return
        if args.operation in {"reset", "delete"}:
            modify = reset_profile_progress if args.operation == "reset" else remove_profile
            modify(args.store, args.baseline, args.identifier)
            return
        app0 = mount_app0(args.baseline)
        if args.operation == "create":
            name, files = profile_name(args.name), {"settings.ini": b"input_mode = kbm\n"}
            # Stage the wizard marker before selecting the new profile. Imports
            # and profiles created outside the desktop wizard stay complete.
            if os.environ.get("ATIV_CODBOD_DRAFT") == "1":
                files["setup-step.txt"] = b"0"
                previous = os.environ.get("ATIV_EXPECTED_PROFILE", "")
                if previous == "default" or re.fullmatch(r"[a-f0-9]{32}", previous):
                    files["setup-return.txt"] = previous.encode("ascii")
        else:
            name, files = load_archive(args.archive)
        print(add_profile(args.store, app0, name, files))
    except (OSError, ValueError, RuntimeError, zipfile.BadZipFile, zlib.error) as error:
        parser.exit(1, f"Cannot {args.operation} profile: {error}\n")


if __name__ == "__main__":
    main()
