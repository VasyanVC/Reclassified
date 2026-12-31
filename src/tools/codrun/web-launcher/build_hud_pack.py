"""Pack reviewed artwork alongside the Windows game without modifying the title archive."""
import argparse
from pathlib import Path
import struct
import sys
import zlib

sys.path.insert(0, str(Path(__file__).resolve().parent))
from PIL import Image
from hud_artwork import NATIVE_CONTROL, NO_ICON_SHADOW, ROOT, load_artwork, native_image, shadow_within_canvas


HEADER = struct.Struct("<8sII")
RECORD = struct.Struct("<Q4H5I")


def texture_hash(data):
    """Match gfx_gpu.c's hash_bytes for the guest's compressed texture."""
    lanes = [0x243F6A8885A308D3 ^ len(data), 0x13198A2E03707344, 0xA4093822299F31D0,
             0x082EFA98EC4E6C89, 0x452821E638D01377, 0xBE5466CF34E90C6C,
             0xC0AC29B7C97C50DD, 0x3F84D5B5B5470917]
    mask = (1 << 64) - 1

    def step(old, word):
        value = ((old ^ word) * 0x9E3779B97F4A7C15) & mask
        return value ^ (value >> 29)

    whole = len(data) // 64 * 64
    for words in struct.iter_unpack("<8Q", data[:whole]):
        for i, word in enumerate(words):
            lanes[i] = step(lanes[i], word)
    tail = data[whole:]
    aligned = len(tail) // 8 * 8
    for (word,) in struct.iter_unpack("<Q", tail[:aligned]):
        lanes[0] = step(lanes[0], word)
    for byte in tail[aligned:]:
        lanes[1] = step(lanes[1], byte)
    result = lanes[0]
    for lane in lanes[1:]:
        result = step(result, lane)
    return result


def build(archive, output):
    artwork = load_artwork(archive)
    records = {}

    def encode(item, include_control=False):
        image, scale = native_image(item, include_control=include_control)
        if not item.runtime_flags & NO_ICON_SHADOW:
            image = shadow_within_canvas(image, scale)
        return image.size, zlib.compress(image.tobytes(), 6)

    for item in artwork.values():
        if not item.payload:
            continue
        flags = item.runtime_flags
        size, primary = encode(item)
        alternative = encode(item, include_control=True)[1] if flags & NATIVE_CONTROL else b""
        identity = (texture_hash(item.payload), *item.original.size)
        value = (*size, flags, primary, alternative)
        if identity in records and records[identity] != value:
            raise ValueError(f"Conflicting art for texture alias: {item.name}")
        records[identity] = value

    index = bytearray()
    payload = bytearray()
    start = HEADER.size + RECORD.size * len(records)
    for identity, (width, height, flags, primary, alternative) in sorted(records.items()):
        primary_offset = start + len(payload)
        payload.extend(primary)
        alternative_offset = start + len(payload) if alternative else 0
        payload.extend(alternative)
        index.extend(RECORD.pack(*identity, width, height, flags, primary_offset, len(primary),
                                 alternative_offset, len(alternative)))
    output.parent.mkdir(parents=True, exist_ok=True)
    temporary = output.with_suffix(".tmp")
    temporary.write_bytes(HEADER.pack(b"RC_HUD02", len(records), RECORD.size) + index + payload)
    temporary.replace(output)
    sheet = Image.new("RGBA", (784, 192))
    for index in range(28):
        sprite = artwork[f"ui_hud_weapon_{index:02d}"].image.copy()
        sprite.thumbnail((104, 42), Image.Resampling.LANCZOS)
        sheet.alpha_composite(sprite, (index % 7 * 112 + (112 - sprite.width) // 2,
                                       index // 7 * 48 + (48 - sprite.height) // 2))
    sheet.save(output.with_name("codbod-weapon-slots.png"), optimize=True)
    print(f"HUD artwork: {len(artwork)} editor variants, {len(records)} unique native textures, {output.stat().st_size} bytes")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("--archive", type=Path, default=ROOT / "library/nativ/decrypted/PCSB00232/app0_patched/archive")
    args = parser.parse_args()
    build(args.archive, args.output)
