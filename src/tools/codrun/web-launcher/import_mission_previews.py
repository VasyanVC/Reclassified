
"""Stage verified, local mission captures for the Reclassified launcher."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import sys

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mission_previews import MODES, ROOT, SOURCE


def checksum(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def read(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def local_file(manifest, relative):
    parent = manifest.parent.resolve()
    path = (parent / relative).resolve()
    if not path.is_relative_to(parent) or not path.is_file():
        raise ValueError(f"Capture is missing or outside its manifest directory: {relative}")
    return path


def scene_label(row):
    if row < 10:
        return "operations", f"operation-{row + 1}", {"ru": f"Операция {row + 1}", "en": f"Operation {row + 1}"}
    if row < 15:
        return "trials", f"trial-{row - 9}", {"ru": f"Испытание {row - 9}", "en": f"Trial {row - 9}"}
    return "hostiles", f"hostiles-{row - 14}", {"ru": f"Арена {row - 14}", "en": f"Arena {row - 14}"}


def publish(path, destination):
    pending = destination.with_suffix(".pending")
    if path.suffix.casefold() == ".webp":
        shutil.copyfile(path, pending)
    else:
        with Image.open(path) as raw:
            raw.convert("RGB").save(pending, "WEBP", quality=94, method=5)
    pending.replace(destination)
    return destination.name


def build_index(fov, hud, output, runtime, *, partial=False):
    selected = checksum(runtime)
    lens = read(fov)
    originals = read(hud)
    if originals["baseRuntimeSha256"] != selected:
        raise ValueError("Original HUD reference belongs to a different runtime")
    by_fov = {entry["row"]: entry for entry in lens["scenes"]}
    by_hud = {entry["row"]: entry for entry in originals["scenes"]}
    if list(lens["angles"]) != [67.21, *range(40, 121, 8)]:
        raise ValueError("Expected the original camera and eleven measured preview angles")
    if set(by_fov) - set(range(10)) or set(by_hud) - set(range(20)):
        raise ValueError("Unexpected mission selector row")
    if any(entry["runtime_sha256"] != selected for entry in by_fov.values()):
        raise ValueError("FOV previews belong to a different runtime")
    if not partial and (set(by_fov) != set(range(10)) or set(by_hud) != set(range(20))):
        raise ValueError(f"Missing captures: operations {len(by_fov)}/10, original HUD {len(by_hud)}/20")
    if len(by_fov) != len(lens["scenes"]) or len(by_hud) != len(originals["scenes"]):
        raise ValueError("Duplicate mission selector row")

    output.mkdir(parents=True, exist_ok=True)
    records = {mode: [] for mode in MODES}
    for row in sorted(set(by_fov) | set(by_hud)):
        mode, identifier, label = scene_label(row)
        record = {"id": identifier, "title": label}
        camera = by_fov.get(row)
        stock = by_hud.get(row)
        if camera:
            samples = camera["samples"]
            if [sample["requested_hfov"] for sample in samples] != lens["angles"] or any(
                not sample["measured_hfov"] or any(abs(angle - sample["requested_hfov"]) > 0.02
                    for angle in sample["measured_hfov"]) for sample in samples
            ):
                raise ValueError(f"Incomplete FOV traces: {identifier}")
            if stock and camera["level"].casefold() != stock["level"].casefold():
                raise ValueError(f"Mismatched level: {identifier}")
            atlas = local_file(fov, camera["atlas"])
            if checksum(atlas) != camera["atlas_sha256"]:
                raise ValueError(f"FOV atlas checksum changed: {identifier}")
            record["fov"] = {
                "file": publish(atlas, output / f"{identifier}-fov.webp"),
                "angles": [None, *lens["angles"][1:]],
                **camera["tile"],
            }
            for field, asset_key, angle in (("clean", "original", 67.21), ("custom", "modern", 80)):
                path = local_file(fov, camera[asset_key])
                sample = samples[lens["angles"].index(angle)]
                if checksum(path) != sample["sha256"] or sample["dimensions"] != [1920, 1088]:
                    raise ValueError(f"Invalid full-resolution FOV frame: {identifier} at {angle}")
                record[field] = publish(path, output / f"{identifier}-{field}.webp")
        if stock:
            if stock["mode"] != mode or not stock["ok"] or abs(float(stock["fov"]) - 67.21) > 0.02:
                raise ValueError(f"Invalid original HUD capture: {identifier}")
            path = local_file(hud, stock["stock"])
            if checksum(path) != stock["sha256"]:
                raise ValueError(f"Original HUD checksum changed: {identifier}")
            record["stock"] = publish(path, output / f"{identifier}-stock.webp")
            if not camera and stock.get("clean"):
                path = local_file(hud, stock["clean"])
                if checksum(path) != stock["cleanSha256"] or abs(float(stock["cleanFov"]) - 80) > 0.02:
                    raise ValueError(f"Invalid custom HUD background: {identifier}")
                record["custom"] = publish(path, output / f"{identifier}-custom.webp")
            if not partial and not record.get("custom"):
                raise ValueError(f"Missing custom HUD background: {identifier}")
        records[mode].append(record)

    index = output / "index.json"
    pending = index.with_suffix(".pending")
    pending.write_text(json.dumps({"version": 1, "runtimeSha256": selected, "scenes": records},
                                  ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    pending.replace(index)
    return records


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--fov", required=True, type=Path)
    parser.add_argument("--hud", required=True, type=Path)
    parser.add_argument("--output", default=SOURCE, type=Path)
    parser.add_argument("--runtime", default=ROOT / "library/previews/reclassified/game_cascade.exe", type=Path)
    parser.add_argument("--partial", action="store_true", help="stage the scenes already captured")
    args = parser.parse_args()
    records = build_index(args.fov, args.hud, args.output, args.runtime, partial=args.partial)
    print("Staged " + ", ".join(f"{mode}={len(scenes)}" for mode, scenes in records.items()))


if __name__ == "__main__":
    main()

