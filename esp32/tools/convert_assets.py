#!/usr/bin/env python3
"""Convert the game's RGBA PNG sprites into RGB565 PROGMEM arrays."""
from pathlib import Path
import struct
import zlib

ROOT = Path(__file__).resolve().parents[2]
OUT = Path(__file__).resolve().parents[1] / "SpaceShot" / "src" / "Assets.cpp"
TRANSPARENT = 0xF81F
ASSETS = {
    "background": ("assets/bgs/base_bg.png", 240, 320, False),
    "spaceship": ("assets/player/spaceship.png", 32, 32, True),
    "projectile": ("assets/player/projectile.png", 16, 16, True),
    "enemy": ("assets/enemies/enemy.png", 32, 32, True),
    "enemyProjectile": ("assets/enemies/enemy_projectile.png", 16, 16, True),
    "heart": ("assets/ui/heart.png", 16, 16, True),
}


def rgb565(r, g, b):
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)


def read_rgba_png(path):
    data = path.read_bytes()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError(f"{path}: not a PNG file")
    offset = 8
    compressed = bytearray()
    width = height = bit_depth = color_type = None
    while offset < len(data):
        length = struct.unpack_from(">I", data, offset)[0]
        kind = data[offset + 4:offset + 8]
        chunk = data[offset + 8:offset + 8 + length]
        offset += 12 + length
        if kind == b"IHDR":
            width, height, bit_depth, color_type, compression, filtering, interlace = struct.unpack(">IIBBBBB", chunk)
            if bit_depth != 8 or color_type != 6 or interlace != 0:
                raise ValueError(f"{path}: expected non-interlaced 8-bit RGBA PNG")
        elif kind == b"IDAT":
            compressed.extend(chunk)
        elif kind == b"IEND":
            break
    if width is None:
        raise ValueError(f"{path}: missing PNG header")

    raw = zlib.decompress(compressed)
    stride = width * 4
    pixels = bytearray(height * stride)
    source_offset = 0
    for row in range(height):
        filter_type = raw[source_offset]
        source_offset += 1
        encoded = raw[source_offset:source_offset + stride]
        source_offset += stride
        current = bytearray(stride)
        previous = pixels[(row - 1) * stride:row * stride] if row else bytearray(stride)
        for i, value in enumerate(encoded):
            left = current[i - 4] if i >= 4 else 0
            above = previous[i]
            upper_left = previous[i - 4] if i >= 4 else 0
            if filter_type == 1:
                value += left
            elif filter_type == 2:
                value += above
            elif filter_type == 3:
                value += (left + above) // 2
            elif filter_type == 4:
                estimate = left + above - upper_left
                distances = (abs(estimate - left), abs(estimate - above), abs(estimate - upper_left))
                predictor = left if distances[0] <= distances[1] and distances[0] <= distances[2] else (
                    above if distances[1] <= distances[2] else upper_left)
                value += predictor
            elif filter_type != 0:
                raise ValueError(f"{path}: unsupported PNG filter {filter_type}")
            current[i] = value & 0xFF
        pixels[row * stride:(row + 1) * stride] = current
    rgba = [tuple(pixels[i:i + 4]) for i in range(0, len(pixels), 4)]
    return width, height, rgba


def main():
    lines = ['#include "Assets.h"', "", "namespace Assets {"]
    for name, (relative_path, width, height, transparent) in ASSETS.items():
        image_width, image_height, rgba_pixels = read_rgba_png(ROOT / relative_path)
        if (image_width, image_height) != (width, height):
            raise ValueError(f"{relative_path}: expected {width}x{height}, got {image_width}x{image_height}")
        values = []
        for r, g, b, a in rgba_pixels:
            value = TRANSPARENT if transparent and a < 128 else rgb565(r, g, b)
            # The sentinel is reserved for transparency in sprite bitmaps.
            if transparent and value == TRANSPARENT and a >= 128:
                raise ValueError(f"{relative_path}: opaque pixel collides with reserved magenta key")
            values.append(f"0x{value:04X}")
        lines.append(f"const uint16_t {name}[{width * height}] PROGMEM = {{")
        for start in range(0, len(values), 12):
            lines.append("    " + ", ".join(values[start:start + 12]) + ",")
        lines.append("};")
        lines.append("")
    lines.append("} // namespace Assets")
    OUT.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"Wrote {OUT}")


if __name__ == "__main__":
    main()
