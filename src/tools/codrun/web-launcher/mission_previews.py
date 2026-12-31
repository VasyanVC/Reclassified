
"""Build the local mission preview catalog and stage only its declared game captures."""
import json
from pathlib import Path
import re
import shutil

ROOT = Path(__file__).resolve().parents[3]
SOURCE = ROOT / "library/launcher-artwork/mission-previews"
MODES = ("operations", "trials", "hostiles")
ASSET_FIELDS = ("clean", "stock", "custom")
BASENAME = re.compile(r"[a-z0-9][a-z0-9-]*\.webp")


def read_catalog():
    manifest = SOURCE / "index.json"
    if not manifest.is_file():
        return None, {}
    data = json.loads(manifest.read_text(encoding="utf-8"))
    if data["version"] != 1 or not re.fullmatch(r"[a-f0-9]{64}", data["runtimeSha256"]):
        raise ValueError("Invalid mission preview catalog version or runtime identity")
    assets = {}
    scenes = {mode: [] for mode in MODES}
    identifiers = set()

    def asset(name):
        if not isinstance(name, str) or not BASENAME.fullmatch(name):
            raise ValueError(f"Invalid mission preview asset: {name}")
        path = SOURCE / name
        if not path.is_file() or path.stat().st_size == 0:
            raise ValueError(f"Missing mission preview asset: {name}")
        assets[name] = path
        return "/mission-previews/" + name

    for mode in MODES:
        for record in data["scenes"][mode]:
            identifier = record["id"]
            if not re.fullmatch(r"[a-z0-9-]+", identifier) or identifier in identifiers:
                raise ValueError(f"Invalid mission preview scene: {identifier}")
            identifiers.add(identifier)
            if set(record["title"]) != {"ru", "en"} or not all(record["title"].values()):
                raise ValueError(f"Missing localized title: {identifier}")
            scene = {"id": identifier, "title": record["title"]}
            scene.update({field: asset(record[field]) for field in ASSET_FIELDS if record.get(field)})
            if atlas := record.get("fov"):
                if not record.get("clean") or atlas["angles"][0] is not None or len(atlas["angles"]) < 2:
                    raise ValueError(f"Missing reference FOV frame: {identifier}")
                angles = atlas["angles"][1:]
                if sorted(set(angles)) != angles or angles[0] != 40 or angles[-1] != 120:
                    raise ValueError(f"Invalid FOV coverage: {identifier}")
                if any(type(atlas[key]) is not int or atlas[key] <= 0 for key in ("width", "height", "columns")):
                    raise ValueError(f"Invalid FOV atlas dimensions: {identifier}")
                scene["fov"] = dict(atlas, file=asset(atlas["file"]))
            scenes[mode].append(scene)
    return scenes, assets


def stage_assets(web_folder):
    _, assets = read_catalog()
    destination = web_folder / "mission-previews"
    if assets:
        destination.mkdir(parents=True, exist_ok=True)
        for name, source in assets.items():
            shutil.copyfile(source, destination / name)
        (destination / "files.json").write_text(json.dumps(sorted(assets)) + "\n", encoding="utf-8")
    elif (destination / "files.json").is_file():
        (destination / "files.json").unlink()

