"""Exact local assets loaded only by the launcher surfaces that use them."""
import json
from pathlib import Path

ON_DEMAND = tuple("LauncherWeb/on-demand/" + name for name in (
    "black-standard.wav",
    "author-vasyanvc.png", "crimea.svg", "sevastopol.svg", "author-qr.svg",
    "hud-en.html", "hud-ru.html", "voice-en.wav", "voice-ru.wav", "effectsVolume.wav", "musicVolume.wav",
    *(f"trophy-{i}.png" for i in range(34)),
    *(f"{name}.webp" for name in json.loads(Path(__file__).with_name("avatars.json").read_bytes())),
))

# Stream the same validated frame set the WebView build consumes.
import runpy

_gallery = runpy.run_path(str(Path(__file__).with_name("graphics_gallery.py")))
_, _photos = _gallery["read_gallery"]()
ON_DEMAND += tuple(f"LauncherWeb/on-demand/{name}" for name in sorted(_photos))
