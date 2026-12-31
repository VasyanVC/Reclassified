"""Run PCSB00232 practice options in a disposable, offline save session."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile
import time


EDITION = os.getenv("ATIV_CODBOD_EDITION")
TITLE = EDITION if EDITION in ("PCSE00097", "PCSB00213", "PCSG00135") else "PCSB00232"
COMBAT = ("health", "ammo", "onehit", "grenades", "tactical", "precision", "quiet_enemies", "allies")
MISSION_OPTIONS = frozenset(("unlock", "ranks", "scores", "best_time"))
PROGRESSION = MISSION_OPTIONS | {"account"}
OPTIONS = COMBAT + tuple(sorted(PROGRESSION)) + ("reset_progress", "reset_trophies", "reset_missions", "all_trophies")
MISSION_COUNT = 20
TIMED_MISSION_COUNT = 15  # Hostiles uses the same record words for wave counts.
BEST_TIME_MS = 1000
MAX_SCORE = 2_147_483_647  # The guest's mission menu consumes a signed ActionScript int.
MAX_SP_XP = 260_000  # The authored level-50 threshold in gamedata/loadout.xml.


def profile_sections(profile):
    if len(profile) != 65536:
        raise ValueError("unsupported PCSB00232 profile size")
    version, length, _, count = struct.unpack_from("<4I", profile)
    minimum = 16 + 32 * count
    if version != 10 or not 1 <= count <= 32 or not minimum <= length <= len(profile):
        raise ValueError("unsupported PCSB00232 profile archive")
    sections = {}
    for row in range(count):
        name, start, size = struct.unpack_from("<20sII", profile, 20 + 32 * row)
        name = name.split(b"\0", 1)[0]
        if name in sections or not minimum <= start <= length or size > length - start:
            raise ValueError("invalid PCSB00232 profile section bounds")
        sections[name] = (start, size)
    spans = sorted((start, start + size) for start, size in sections.values() if size)
    if any(right[0] < left[1] for left, right in zip(spans, spans[1:])):
        raise ValueError("overlapping PCSB00232 profile sections")
    return sections


def apply_missions(profile, section, options):
    start, size = section
    if size < 0xA8 + 4 * MISSION_COUNT or profile[start:start + 8] != b"NPR\0\x08\x00\x01\x00":
        raise ValueError("unsupported mission record layout")
    first_rank = start + 8
    ranks = profile[first_rank:first_rank + MISSION_COUNT]
    if any(rank not in (0, 1, 2, 3, 4, 255) for rank in ranks):
        raise ValueError("invalid native mission rank")
    if "ranks" in options:
        profile[first_rank:first_rank + MISSION_COUNT] = bytes([4] * MISSION_COUNT)
    elif "unlock" in options:
        for index, rank in enumerate(ranks):
            if rank == 255:
                profile[first_rank + index] = 0
    if "scores" in options:
        for mission in range(MISSION_COUNT):
            struct.pack_into("<I", profile, start + 0x28 + 4 * mission, MAX_SCORE)
    if "best_time" in options:
        for mission in range(TIMED_MISSION_COUNT):
            struct.pack_into("<I", profile, start + 0xA8 + 4 * mission, BEST_TIME_MS)


def apply_account(profile, section, reset=False):
    start, size = section
    if size < 0x28:
        raise ValueError("missing native single-player stats")
    magic, version, first, second, dense_a, dense_b, payload = struct.unpack_from("<7I", profile, start)
    groups = start + 0x28 + 4 * (dense_a + dense_b) + 8 * first
    if ((magic, version) != (0x5A7E6A3E, 26) or first > 1 or second > 124 or
            payload > size - 0x28 or groups + 8 * second > start + 0x28 + payload):
        raise ValueError("unsupported native single-player stats")
    xp_fields = [offset + 4 for offset in range(groups, groups + 8 * second, 8)
                 if struct.unpack_from("<I", profile, offset)[0] == 0]
    if len(xp_fields) != 1:
        raise ValueError("native single-player XP is missing or ambiguous")
    offset = xp_fields[0]
    xp = struct.unpack_from("<I", profile, offset)[0]
    struct.pack_into("<I", profile, offset, 0 if reset else max(xp, MAX_SP_XP))


def apply_profile(data, options):
    profile = bytearray(data)
    sections = profile_sections(profile)
    if options & MISSION_OPTIONS:
        if b"Profile" not in sections:
            raise ValueError("missing native mission results")
        apply_missions(profile, sections[b"Profile"], options)
    if "account" in options:
        if b"StatManager" not in sections:
            raise ValueError("missing native single-player stats")
        apply_account(profile, sections[b"StatManager"])
    return profile


def resolve_app0(source):
    app0 = source / "app0"
    if not app0.is_dir():
        with (source / "app0.link").open(encoding="utf-8-sig") as link:
            target = link.readline(4096).strip()
        if not target:
            raise ValueError("empty app0 mount in the selected profile")
        app0 = source / target
    if not app0.is_dir():
        raise ValueError("the selected profile's game data is missing")
    return app0.resolve(strict=True)


def copy_if_present(source, destination):
    if source and source.is_file():
        destination.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(source, destination)


def skipped_links(directory, entries):
    result = []
    for entry in entries:
        path = Path(directory) / entry
        if path.is_symlink() or getattr(path, "is_junction", lambda: False)():
            result.append(entry)
    return result


TROPHY_JOURNAL = Path("ux0/user/00/trophy/data/NPWR03875_00/nativ_trophies.txt")


def grant_local_trophies(profile_fs):
    journal = profile_fs.resolve(strict=True) / TROPHY_JOURNAL
    journal.parent.mkdir(parents=True, exist_ok=True)
    prior = journal.read_bytes() if journal.is_file() else b""
    if len(prior) > 32768:
        raise ValueError("unexpected trophy journal size")
    earned = set()
    for line in prior.splitlines():
        fields = line.split()
        if len(fields) == 2 and all(field.isdigit() for field in fields) and int(fields[1]) > 0:
            earned.add(int(fields[0]))
    missing = sorted(set(range(34)) - earned)
    if not missing:
        return
    tick = 62135596800000000 + time.time_ns() // 1000
    additions = "".join(f"{trophy_id} {tick}\n" for trophy_id in missing).encode("ascii")
    with tempfile.NamedTemporaryFile(dir=journal.parent, delete=False) as staging:
        path = Path(staging.name)
        try:
            staging.write(prior)
            if prior and not prior.endswith(b"\n"):
                staging.write(b"\n")
            staging.write(additions)
            staging.close()
            os.replace(path, journal)
        finally:
            staging.close()
            path.unlink(missing_ok=True)


LOCAL_RECORD_ACTIONS = {
    "unlock", "mission-stars", "special-stars", "mission-score",
    "special-score", "mission-time", "special-time", "wave-stars", "wave-score",
    "wave-progress", "account",
}


def write_atomic(path, data, *, expected=None):
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as staging:
        temporary = Path(staging.name)
        try:
            staging.write(data)
            staging.close()
            if expected is not None and read_profile(path) != expected:
                raise ValueError("save changed during practice")
            os.replace(temporary, path)
        finally:
            staging.close()
            temporary.unlink(missing_ok=True)


def apply_local_record(profile_fs, clean_bundle, action):
    save = profile_fs.resolve(strict=True) / "savedata0" / "profile.dat"
    exists = save.is_file()
    profile = bytearray((save if exists else clean_bundle / "clean-profile.dat").read_bytes())
    sections = profile_sections(profile)
    if action == "account":
        apply_account(profile, sections[b"StatManager"])
    else:
        section = sections[b"Profile"]
        if action == "unlock":
            apply_missions(profile, section, {"unlock"})
        else:
            start, size = section
            if size < 0xA8 + 4 * MISSION_COUNT or profile[start:start+8] != b"NPR\0\x08\x00\x01\x00":
                raise ValueError("unsupported mission record layout")
            group, metric = action.split("-")
            first, last = {"mission": (0,10), "special": (10,15), "wave": (15,20)}[group]
            if metric == "stars":
                profile[start+8+first:start+8+last] = bytes([4] * (last-first))
            else:
                offset, value = {"score": (0x28, MAX_SCORE), "time": (0xA8, BEST_TIME_MS),
                                 "progress": (0xA8, 12)}[metric]
                for index in range(first,last):
                    position = start+offset+4*index
                    if metric == "progress":
                        value = max(12, struct.unpack_from("<I", profile, position)[0])
                    struct.pack_into("<I", profile, position, value)
    save.parent.mkdir(parents=True, exist_ok=True)
    if not exists:
        for source, target in (("clean-level.dat","level.dat"), ("clean-slot.dat",".slot0")):
            destination = save.parent / target
            if not destination.exists():
                write_atomic(destination, (clean_bundle / source).read_bytes())
    write_atomic(save, profile)


def reset_local_record(clean_bundle, action, target):
    if not target.is_file():
        return
    if action == "trophies":
        write_atomic(target, b"")
        return
    profile = bytearray(target.read_bytes())
    sections = profile_sections(profile)
    if action == "account":
        apply_account(profile, sections[b"StatManager"], reset=True)
    else:
        baseline = (clean_bundle / "clean-profile.dat").read_bytes()
        start, size = sections[b"Profile"]
        clean, clean_size = profile_sections(baseline)[b"Profile"]
        header = b"NPR\0\x08\x00\x01\x00"
        if min(size, clean_size) < 0xA8 + 4 * MISSION_COUNT or profile[start:start+8] != header or baseline[clean:clean+8] != header:
            raise ValueError("unsupported mission record layout")
        if action == "unlock":
            for index in range(MISSION_COUNT):
                offset = 8 + index
                if profile[start+offset] == 0:
                    profile[start+offset] = baseline[clean+offset]
        else:
            group, metric = action.split("-")
            first, last = {"mission": (0,10), "special": (10,15), "wave": (15,20)}[group]
            offset, width = {"stars": (8,1), "score": (0x28,4), "time": (0xA8,4), "progress": (0xA8,4)}[metric]
            first, last = offset + first*width, offset + last*width
            profile[start+first:start+last] = baseline[clean+first:clean+last]
    write_atomic(target, profile)


def change_local_cheat(profile_fs, clean_bundle, action, reset):
    profile_fs = profile_fs.resolve(strict=True)
    state = profile_fs / ".local-cheats" / (action + ".json")
    target = profile_fs / (TROPHY_JOURNAL if action == "trophies" else Path("savedata0/profile.dat"))
    if reset:
        if not state.is_file():
            reset_local_record(clean_bundle, action, target)
            return
        record = json.loads(state.read_text(encoding="utf-8"))
        current = target.read_bytes()
        if action == "trophies":
            added = set(record["added"])
            restored = b"".join(line for line in current.splitlines(keepends=True)
                                if line.decode("ascii", errors="replace").strip() not in added)
        else:
            restored = bytearray(current)
            profile_sections(restored)
            for offset, old, new in record["fields"]:
                old_bytes, new_bytes = bytes.fromhex(old), bytes.fromhex(new)
                if restored[offset:offset+len(new_bytes)] != new_bytes:
                    raise ValueError("These results have changed since activation. Reset the overlapping action first.")
                restored[offset:offset+len(old_bytes)] = old_bytes
        if restored != current:
            write_atomic(target, restored)
        state.unlink()
        return
    if state.exists():
        return
    state.parent.mkdir(parents=True, exist_ok=True)
    if action == "trophies":
        original = target.read_bytes() if target.is_file() else b""
        grant_local_trophies(profile_fs)
        added = set(target.read_bytes().splitlines()) - set(original.splitlines())
        record = {"added": [line.decode("ascii") for line in sorted(added)]}
    else:
        original = (target if target.is_file() else clean_bundle / "clean-profile.dat").read_bytes()
        apply_local_record(profile_fs, clean_bundle, action)
        applied = target.read_bytes()
        record = {"fields": [(i, original[i:i+4].hex(), applied[i:i+4].hex())
                             for i in range(0, len(original), 4) if original[i:i+4] != applied[i:i+4]]}
    write_atomic(state, json.dumps(record).encode("ascii"))


def prepare_session(profile_fs, game_settings, shared_settings, session, options, clean_bundle=None):
    # Practice sessions are prepared before vitarecomp selects a binary.
    edition = Path(os.environ.get("ATIV_DUMP", "")) / "decrypted" / TITLE
    marker = edition / "version"
    if marker.is_file() and marker.read_text().strip() == "1.00":
        app0 = (edition / "app0").resolve(strict=True)
    elif TITLE == "PCSB00232":
        app0 = resolve_app0(profile_fs)
    else:
        app0 = (edition / "app0_patched").resolve(strict=True)
    fs = session / "fs"
    fs.mkdir()
    (fs / "app0.link").write_text(str(app0), encoding="utf-8")
    original_save = profile_fs / "savedata0"
    if original_save.is_dir() and "reset_progress" not in options:
        shutil.copytree(original_save, fs / "savedata0", ignore=skipped_links)
    unlocks = Path("ux0/user/00/trophy/data/NPWR03875_00/nativ_trophies.txt")
    if "all_trophies" in options:
        journal = fs / unlocks
        journal.parent.mkdir(parents=True, exist_ok=True)
        tick = 62135596800000000 + time.time_ns() // 1000
        journal.write_text("".join(f"{trophy_id} {tick}\n" for trophy_id in range(34)), encoding="ascii")
    elif "reset_trophies" not in options:
        copy_if_present(profile_fs / unlocks, fs / unlocks)
    copy_if_present(game_settings, session / "settings.ini")
    copy_if_present(shared_settings, session / "shared.ini")
    save = fs / "savedata0" / "profile.dat"
    if "reset_progress" in options or ((options & (PROGRESSION | {"reset_missions"})) and not save.is_file()):
        if clean_bundle is None:
            raise ValueError("clean campaign template is missing from the selected build")
        saves = fs / "savedata0"
        saves.mkdir(exist_ok=True)
        for source, name in (("clean-profile.dat", "profile.dat"), ("clean-level.dat", "level.dat"), ("clean-slot.dat", ".slot0")):
            shutil.copyfile(clean_bundle / source, saves / name)
    if options & (PROGRESSION | {"reset_missions"}):
        with save.open("rb") as stream:
            profile = bytearray(stream.read(65537))
        if "reset_missions" in options:
            if clean_bundle is None:
                raise ValueError("clean mission template is missing from the selected build")
            clean_profile = (clean_bundle / "clean-profile.dat").read_bytes()
            target, target_size = profile_sections(profile).get(b"Profile", (0, 0))
            source, source_size = profile_sections(clean_profile).get(b"Profile", (0, 0))
            end = 0xA8 + 4 * MISSION_COUNT
            header = b"NPR\0\x08\x00\x01\x00"
            if min(target_size, source_size) < end or profile[target:target+8] != header or clean_profile[source:source+8] != header:
                raise ValueError("unsupported mission record layout")
            for start, count in ((8, MISSION_COUNT), (0x28, 4 * MISSION_COUNT), (0xA8, 4 * MISSION_COUNT)):
                profile[target+start:target+start+count] = clean_profile[source+start:source+start+count]
        save.write_bytes(apply_profile(profile, options))
    return fs


# Guest v10 archives use NPR 7.1 (base game) or 8.1 (update 1.02).
# Both place the five Campaign > Settings controls at the same section offsets.
# Flags share a byte with unrelated state. Never copy a practice section wholesale.
MENU_FLAGS = 0x01 | 0x04 | 0x10  # inverted look, left-handed layout, always run


def menu_offset(data):
    start, size = profile_sections(data).get(b"Profile", (0, 0))
    if (size, bytes(data[start:start + 8])) not in (
            (336, b"NPR\0\x07\x00\x01\x00"), (3708, b"NPR\0\x08\x00\x01\x00")):
        raise ValueError("unsupported in-game options layout")
    offset = start + 0x138
    if not 0 <= struct.unpack_from("<f", data, offset + 12)[0] <= 1:
        raise ValueError("invalid look sensitivity")
    return offset


def read_profile(path):
    if path.resolve(strict=True) != path or path.stat().st_size != 65536:
        raise ValueError("unexpected save file or path")
    with path.open("rb") as stream:
        return stream.read(65537)


def clean_slot(bundle):
    """Verify all three factory files before seeding a player's first slot."""
    manifest = json.loads((bundle / "manifest.json").read_bytes())["files"]
    files = {}
    for name, clean, size in (("profile.dat", "clean-profile.dat", 65536), ("level.dat", "clean-level.dat", 65536),
                              (".slot0", "clean-slot.dat", 844)):
        path = bundle / clean
        if path.resolve(strict=True) != path or path.stat().st_size != size:
            raise ValueError("invalid clean slot template")
        data = path.read_bytes()
        if len(data) != size or hashlib.sha256(data).hexdigest() != manifest[clean]["sha256"]:
            raise ValueError("clean save does not match the installed build")
        files[name] = data
    return files


def keep_menu_options(source, private, before, bundle, owner, initial_slot):
    """Keep only the five options from a completed gameplay practice session."""
    if not private.exists():
        return
    after = read_profile(private)
    if after == before:
        return
    fresh = before is None
    if fresh:
        if not bundle:
            return
        factory = clean_slot(bundle)
        before = factory["profile.dat"]
    src, dst = menu_offset(after), menu_offset(before)
    merged = bytearray(before)
    for shift, mask in ((0, MENU_FLAGS), (4, 0x01)):  # controls and subtitles
        merged[dst + shift] = (before[dst + shift] & ~mask) | (after[src + shift] & mask)
    merged[dst + 12:dst + 16] = after[src + 12:src + 16]  # sensitivity
    if merged == before:
        return
    slot = source / "savedata0"
    target = slot / "profile.dat"
    if not os.path.samestat(owner, source.stat()) or slot.resolve() != slot:
        raise ValueError("profile location changed during practice")
    if initial_slot is not None:
        if not os.path.samestat(initial_slot, slot.stat()):
            raise ValueError("save folder changed during practice")
    elif slot.exists():
        raise ValueError("new save folder appeared during practice")
    if not fresh:
        # Gameplay-only preparation copied this file verbatim. If it has changed
        # on disk since then, preserve the newer save rather than overwriting it.
        write_atomic(target, merged, expected=before)
        return

    # First launch. Only the factory checkpoint and slot marker may accompany
    # the new options. Never replace a partial or concurrently created save.
    with tempfile.TemporaryDirectory(dir=source, prefix=".options-") as folder:
        staged = Path(folder) / "savedata0"
        staged.mkdir()
        factory["profile.dat"] = merged
        for name, data in factory.items():
            (staged / name).write_bytes(data)
        if initial_slot is not None:
            slot.rmdir()  # Windows cannot rename over an existing directory. Fails if populated.
        try:
            staged.rename(slot)
        except OSError:
            if initial_slot is not None:
                slot.mkdir(exist_ok=True)
            raise


def run(options):
    dump = Path(os.environ["ATIV_DUMP"]).resolve(strict=True)
    recomp = dump / "decrypted" / TITLE / "recomp"
    source = Path(os.getenv("RECOMP_FS") or recomp / "fs").resolve(strict=True)
    settings = Path(os.getenv("RECOMP_SETTINGS") or recomp / "settings.ini")
    shared = os.getenv("RECOMP_SETTINGS_SHARED")
    clean = os.getenv("RECOMP_FROZEN_BUILD")
    sessions = dump / "cheat-sessions"
    sessions.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="PCSB00232-", dir=sessions) as folder:
        session = Path(folder)
        owner = source.stat()
        slot = source / "savedata0"
        initial_slot = slot.stat() if slot.exists() else None
        bundle = Path(clean).resolve() if clean else None
        fs = prepare_session(source, None, None, session, options, bundle)
        private = fs / "savedata0" / "profile.dat"
        # Reset and progression tools deliberately alter the seed. Only the
        # launcher's gameplay toggles start with an unmodified player save.
        keep_options = bool(options) and set(options).issubset(COMBAT)
        before = None
        if keep_options and not private.exists() and initial_slot is not None:
            keep_options = not any(slot.iterdir())
        if keep_options and private.exists():
            try:
                before = read_profile(private)
            except (OSError, ValueError):
                keep_options = False
        # Practice isolates the save and trophy tree. F10 still edits the selected player's settings and presets.
        overrides = dict(RECOMP_FS=str(fs), RECOMP_SETTINGS=str(settings),
                         RECOMP_SETTINGS_SHARED=shared or str(session / "shared.ini"), RECOMP_ONLINE="0", RECOMP_ONLINE_OVERLAY="0",
                         RECOMP_CODBOD_CHEAT_SESSION="1", RECOMP_CODBOD_STATS_FS=str(source))
        overrides.update({f"RECOMP_CODBOD_CHEAT_{option.upper()}": "1" if option in options else "0" for option in COMBAT})
        env = dict(os.environ, **overrides)
        env["EXTRA_ENV"] = " ".join(word for word in env.get("EXTRA_ENV", "").split()
                                   if word.partition("=")[0].upper() not in overrides)
        print("codbod cheats: temporary offline profile; options=" + ",".join(sorted(options)), flush=True)
        runner = Path(__file__).with_name("vitarecomp.py")
        result = subprocess.run([sys.executable, "-I", str(runner), "run", TITLE], env=env)
        if result.returncode == 0 and keep_options:
            try:
                keep_menu_options(source, private, before, bundle, owner, initial_slot)
            except (OSError, ValueError, KeyError, TypeError) as error:
                print(f"Practice options were not saved: {error}", file=sys.stderr)
        return result.returncode


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--grant-local", type=Path)
    parser.add_argument("--local-record", choices=sorted(LOCAL_RECORD_ACTIONS | {"trophies"}))
    parser.add_argument("--reset-local", action="store_true")
    parser.add_argument("--profile-fs", type=Path)
    parser.add_argument("options", nargs="*", choices=OPTIONS)
    args = parser.parse_args()
    try:
        if args.local_record and args.profile_fs and not args.options and not args.grant_local:
            change_local_cheat(args.profile_fs, Path(os.environ["RECOMP_FROZEN_BUILD"]), args.local_record, args.reset_local)
            sys.exit(0)
        if args.local_record or args.profile_fs or args.reset_local:
            parser.error("Choose one local record action and its profile")
        if args.grant_local is not None and not args.options:
            grant_local_trophies(args.grant_local)
            sys.exit(0)
        if args.grant_local is not None or not args.options:
            parser.error("Choose either offline options or a local trophy grant")
        sys.exit(run(frozenset(args.options)))
    except (OSError, KeyError, ValueError) as error:
        parser.exit(1, f"Unable to start an offline cheat session: {error}\n")
