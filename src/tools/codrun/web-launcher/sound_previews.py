"""Extract short launcher listening samples from the local game installation."""

from array import array
from io import BytesIO
import os
from pathlib import Path
import shutil
import subprocess
import wave


def _vgmstream_executable():
    # The agent shells usually lack the WinGet package directories on PATH and
    # CreateProcess resolves the bare name against the caller's PATH only, so
    # fall back to the standard WinGet layout before giving up.
    located = shutil.which("vgmstream-cli")
    if located:
        return located
    winget = Path(os.environ.get("LOCALAPPDATA", "")) / "Microsoft" / "WinGet"
    for directory in (winget / "Links", *winget.glob("Packages/vgmstream*")):
        candidate = directory / "vgmstream-cli.exe"
        if candidate.is_file():
            return str(candidate)
    return "vgmstream-cli"


def sound_previews(banks):
    # Stream indices in the EU/RUS 1.02 sound banks.
    sources = {
        "effectsVolume": ("ak47.fsb", 8, 1, 0.65),
        "musicVolume": ("music_ui.fsb", 4, 4, 1),
        "voice-ru": ("vo/vo_ops_ru.fsb", 2, 4, 1),
        "voice-en": ("vo/vo_sp_chatter_english_ru.fsb", 25, 4, 1),
    }
    previews = {}
    for key, (bank, index, duration, level) in sources.items():
        decoded = subprocess.check_output([
            _vgmstream_executable(), "-i", "-p", "-s", str(index), str(banks / bank),
        ])
        with wave.open(BytesIO(decoded), "rb") as source:
            channels, rate = source.getnchannels(), source.getframerate()
            if source.getsampwidth() != 2:
                raise ValueError(f"Expected 16-bit PCM: {bank} stream {index}")
            samples = array("h")
            samples.frombytes(source.readframes(rate * duration))
        # Taper the splice and keep the effect at the game's default trim.
        frames = len(samples) // channels
        for frame in range(frames):
            gain = level * min(1, frame / (rate * .01), (frames - 1 - frame) / (rate * .18))
            for offset in range(frame * channels, (frame + 1) * channels):
                samples[offset] = round(samples[offset] * gain)
        if key == "effectsVolume":
            # Space three shots so the listener can hear a level change mid-sample.
            gap = array("h", [0]) * int(rate * .25) * channels
            samples = (samples + gap) * 2 + samples
        output = BytesIO()
        with wave.open(output, "wb") as clip:
            clip.setparams((channels, 2, rate, 0, "NONE", "not compressed"))
            clip.writeframes(samples.tobytes())
        previews[key] = output.getvalue()
    return previews
