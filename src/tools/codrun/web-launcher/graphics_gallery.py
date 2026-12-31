"""The offline, per-setting gallery consumed by both WebView staging and packaging."""
from pathlib import Path
import hashlib
import itertools
import json
import math
import os
import re

SOURCE = Path(__file__).resolve().parents[3] / "library/launcher-artwork/graphics-gallery"
FSR_SOURCE = SOURCE.with_name("graphics-gallery-fsr")
VALIDATION_CACHE = Path(__file__).resolve().parents[3] / "x/cache/graphics-gallery-validation.json"
FILE = re.compile(r"[a-f0-9]{24}")
GRIDS = (1, 2, 4, 5)
STRENGTH = (0, 25, 50, 75, 100)
PRESETS = ("minimum", "low", "medium", "high", "maximum")
KEYS = {
    *(f"s{s}a{a}" for s in range(1, 5) for a in range(5)),
    *(f"g{g}f{f}" for g in GRIDS for f in range(4)),
    *(f"t{tier}" for tier in (1, 1.5, 2, 3, 4)),
    *(f"m{tier}" for tier in range(1, 6)),
    *(f"filter{value}" for value in (1, 2, 4, 8, 16)),
    *(f"h{atlas}e{edge}m{mask}" for atlas in (1, 2, 3) for edge in (0, 1, 2)
      for mask in ((0, 1) if edge else (0,))),
    *(f"{name}{value}" for name in ("specular", "lampHalo", "lightBloom") for value in STRENGTH),
    "sharp0", "sharp35", "sharp50", "sharp100", "source", *PRESETS
}
SETTINGS = ("quality", "scale", "worldGrid", "fsrMode", "antiAlias", "filter", "textureLod",
            "modelLod", "shadowAtlas", "shadowEdge", "shadowMask", "specular", "lampHalo",
            "lightBloom", "sharp")


def read_base_gallery(source=SOURCE):
    manifest = source / "index.json"
    if not manifest.is_file():
        return [], {}
    data = json.loads(manifest.read_text(encoding="utf-8"))
    scenes = data["scenes"]
    if data["version"] != 1 or len(scenes) != 10 or data["hud"] is not False:
        raise ValueError("Expected ten full HUD-free operation previews")
    assets = {}
    for number, scene in enumerate(scenes, 1):
        if scene["op"] != number or set(scene["frames"]) != KEYS:
            raise ValueError(f"Incomplete graphics preview matrix for operation {number}")
        if not isinstance(scene.get("hints"), dict):
            raise ValueError(f"Invalid navigation table for operation {number}")
        for pair, target in scene["hints"].items():
            keys = pair.split("/")
            if (len(keys) != 2 or not set(keys) <= KEYS or keys[0] == keys[1]
                    or type(target) is not int or not 0 <= target <= 10 or target == number):
                raise ValueError(f"Invalid comparison hint for operation {number}")
            if target:
                other = scenes[target - 1]
                if pair in other["hints"] or other["frames"][keys[0]] == other["frames"][keys[1]]:
                    raise ValueError(f"Uninformative suggestion for {number}/{pair}")
        if not (math.isfinite(scene["trim"]) and 0 <= scene["trim"] <= 1):
            raise ValueError(f"Invalid CAS parameters for operation {number}")
        if set(scene["focus"]) != set(SETTINGS) or any(
                len(xy) != 2 or not all(type(v) is int and 0 <= v <= 100 for v in xy)
                for xy in scene["focus"].values()):
            raise ValueError(f"Invalid focus point for operation {number}")
        for key, ref in [("thumb", scene["thumb"]), *scene["frames"].items()]:
            # A '+' refers to a lossless transparent patch against the same
            # operation's unmodified reference. References are never recursive.
            base = "m1" if key[0] in "tm" and key[1:2].isdigit() else "s2a2"
            if ref.startswith("+") and (key == base or key in (*PRESETS, "thumb", "source")):
                raise ValueError(f"Invalid delta reference at {number}/{key}")
            stem = ref.removeprefix("+")
            if not FILE.fullmatch(stem):
                raise ValueError(f"Invalid graphics preview path at {number}/{key}")
            assets["graphics-" + stem + ".webp"] = source / (stem + ".webp")
        frames = scene["frames"]
        if len({frames[key] for key in ("s2a2", "g2f0", "h2e1m0", "sharp35", "specular100",
                                         "lampHalo100", "lightBloom0", "filter16")}) != 1 or frames["t1"] != frames["m1"]:
            raise ValueError(f"Reference captures disagree for operation {number}")
    if any(not path.is_file() or path.stat().st_size == 0 for path in assets.values()):
        raise ValueError("Missing or empty graphics preview")
    return scenes, assets


def _load_validation_cache():
    try:
        data = json.loads(VALIDATION_CACHE.read_text(encoding="utf-8"))
        return data if isinstance(data, dict) else {}
    except (OSError, ValueError):
        return {}


def _cached_digest(path, cache, dirty):
    try:
        st = path.stat()
        key = str(path)
        entry = cache.get(key)
        if entry and entry.get("bytes") == st.st_size and entry.get("mtime_ns") == st.st_mtime_ns and isinstance(entry.get("sha256"), str):
            return entry["sha256"]
        with path.open("rb") as stream:
            digest = hashlib.file_digest(stream, "sha256").hexdigest()
        cache[key] = {"bytes": st.st_size, "mtime_ns": st.st_mtime_ns, "sha256": digest}
        dirty.append(True)
        return digest
    except OSError:
        raise


def _save_validation_cache(cache, dirty):
    if not dirty:
        return
    try:
        VALIDATION_CACHE.parent.mkdir(parents=True, exist_ok=True)
        temp = VALIDATION_CACHE.with_name(VALIDATION_CACHE.name + f".{os.getpid()}.tmp")
        temp.write_text(json.dumps(cache, indent=1, sort_keys=True) + "\n", encoding="utf-8")
        os.replace(temp, VALIDATION_CACHE)
    except OSError:
        pass


def read_gallery(source=SOURCE, fsr_source=FSR_SOURCE):
    """Replace the entire old scene comparison group, including Off.

    All comparisons of FSR and scene resolution use a matched replay. Other
    settings still refer to their original pairs. No image crosses groups.
    """
    scenes, assets = read_base_gallery(source)
    if not scenes:
        return [], {}
    with (fsr_source / "index.json").open(encoding="utf-8") as stream:
        overlay = json.load(stream)
    if (overlay.get("version") != 3 or overlay.get("hud") is not False
            or overlay.get("providers") != ["3.1.6", "2.3.4"] or len(overlay.get("scenes", [])) != 10
            or overlay.get("base") != hashlib.sha256((source / "index.json").read_bytes()).hexdigest()):
        raise ValueError("Mismatched FSR comparison set")
    # Both versions share an Off image only after paired Off replays agree.
    keys, pairs = set(), set()
    modes = (0, 1, 3, 4, 2)
    for suffix in ("", "v2"):
        def frame(g, m):
            return f"g{g}{suffix if m else ''}f{m}"
        keys.update(frame(g, m) for g in GRIDS for m in modes)
        pairs.update(f"{frame(g, i)}/{frame(g, j)}" for g in GRIDS for i, j in itertools.combinations(modes, 2))
        pairs.update(f"{frame(1, m)}/{frame(g, m)}" for m in modes for g in GRIDS[1:])
    pairs.update(f"g{g}f{m}/g{g}v2f{m}" for g in GRIDS for m in modes if m)
    cache = _load_validation_cache()
    dirty = []
    for row, scene in zip(overlay["scenes"], scenes):
        if (row["op"] != scene["op"] or set(row["frames"]) != keys or
                not isinstance(row.get("pairFocus"), dict) or set(row["pairFocus"]) != pairs or
                set(row["focus"]) != {"fsrMode", "fsrVersion", "worldGrid"}):
            raise ValueError("Incomplete FSR comparison group")
        for g in GRIDS:
            for m in modes[1:]:
                if row["frames"][f"g{g}f{m}"] == row["frames"][f"g{g}v2f{m}"]:
                    raise ValueError("Both active FSR versions reference one capture")
        for xy in itertools.chain(row["focus"].values(), row["pairFocus"].values()):
            if not isinstance(xy, list) or len(xy) != 2 or not all(type(v) is int and 0 <= v <= 100 for v in xy):
                raise ValueError("Invalid FSR focus")
        for ref in set(row["frames"].values()):
            if not FILE.fullmatch(ref):
                raise ValueError("Invalid FSR asset name")
            path = fsr_source / (ref + ".webp")
            if _cached_digest(path, cache, dirty)[:24] != ref:
                raise ValueError(f"FSR capture mismatch: {ref}")
            assets["graphics-" + ref + ".webp"] = path
        scene["frames"].update(row["frames"])
        scene["focus"].update(row["focus"])
        scene["pairFocus"] = row["pairFocus"]
        scene["hints"] = {pair: v for pair, v in scene["hints"].items() if not keys.intersection(pair.split("/"))}
    _save_validation_cache(cache, dirty)
    used = {"graphics-" + ref.removeprefix("+") + ".webp"
            for scene in scenes for ref in [scene["thumb"], *scene["frames"].values()]}
    return scenes, {name: assets[name] for name in sorted(used)}

