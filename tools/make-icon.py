#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""Draws the application icon: a scope screen with a yellow sine and a cyan pulse.

Writes src/gui/icons/app.png (256 px, the window icon) and src/gui/icons/app.ico (16..256 px,
the .exe icon). Plain Python, no image library: each pixel is supersampled for smooth edges.
"""

import math
import pathlib
import struct
import zlib

SIZES = [16, 24, 32, 48, 64, 128, 256]
OVERSAMPLE = 4

BACKGROUND = (0x14, 0x17, 0x1C)
BEZEL = (0x3A, 0x40, 0x48)
GRID = (0x2E, 0x34, 0x3B)
YELLOW = (0xF7, 0xE0, 0x1C)
CYAN = (0x2C, 0xD5, 0xFF)


def sine(x, center, amp):
    """Yellow trace: one and a half periods across the screen."""
    return center - amp * math.sin((x - 0.12) / 0.76 * 3 * math.pi)


def sine_slope(x, amp):
    return -amp * math.cos((x - 0.12) / 0.76 * 3 * math.pi) * 3 * math.pi / 0.76


def pulse(x):
    """Cyan trace: a logic pulse in the lower half."""
    return 0.62 if 0.38 < x < 0.62 else 0.76


def sample(u, v, size):
    """Colour and coverage of one point; u, v in 0..1 across the icon."""
    # rounded square: the screen with a bezel, inset so small sizes keep a margin
    inset, radius = 0.06, 0.16
    dx = max(abs(u - 0.5) - (0.5 - inset - radius), 0)
    dy = max(abs(v - 0.5) - (0.5 - inset - radius), 0)
    edge = math.hypot(dx, dy) - radius
    if edge > 0:
        return None
    bezel = 0.03 if size >= 32 else 0.0
    if edge > -bezel:
        return BEZEL

    # traces get thicker relative to the icon as it gets smaller, to stay visible
    width = max(0.024, 1.6 / size)
    # tiny sizes: one bold sine in the middle, two traces would merge into a blob
    small = size <= 24
    center, amp = (0.5, 0.2) if small else (0.36, 0.14)
    if 0.12 <= u <= 0.88:
        d = abs(v - sine(u, center, amp)) / math.sqrt(1 + sine_slope(u, amp) ** 2)
        if d < width:
            return YELLOW
    if not small and 0.12 <= u <= 0.88:
        y = pulse(u)
        on_level = abs(v - y) < width
        on_edge = any(abs(u - e) < width and 0.62 - width <= v <= 0.76 + width for e in (0.38, 0.62))
        if on_level or on_edge:
            return CYAN

    # grid, only where it can be seen
    if size >= 48:
        for g in (0.25, 0.5, 0.75):
            if abs(u - g) < 0.006 or abs(v - g) < 0.006:
                return GRID
    return BACKGROUND


def render(size):
    rows = b""
    for y in range(size):
        row = b"\0"
        for x in range(size):
            r = g = b = a = 0
            for sy in range(OVERSAMPLE):
                for sx in range(OVERSAMPLE):
                    c = sample((x + (sx + 0.5) / OVERSAMPLE) / size,
                               (y + (sy + 0.5) / OVERSAMPLE) / size, size)
                    if c:
                        r, g, b, a = r + c[0], g + c[1], b + c[2], a + 1
            n = OVERSAMPLE * OVERSAMPLE
            row += bytes([r // a, g // a, b // a, 255 * a // n] if a else [0, 0, 0, 0])
        rows += row
    return png(size, rows)


def chunk(kind, data):
    body = kind + data
    return struct.pack(">I", len(data)) + body + struct.pack(">I", zlib.crc32(body))


def png(size, rows):
    header = struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0)
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header)
            + chunk(b"IDAT", zlib.compress(rows, 9)) + chunk(b"IEND", b""))


def ico(images):
    """An .ico holding PNG images (supported since Windows Vista)."""
    head = struct.pack("<HHH", 0, 1, len(images))
    offset = len(head) + 16 * len(images)
    entries, data = b"", b""
    for size, image in images:
        edge = 0 if size >= 256 else size
        entries += struct.pack("<BBBBHHII", edge, edge, 0, 0, 1, 32, len(image), offset)
        offset += len(image)
        data += image
    return head + entries + data


def main():
    out = pathlib.Path(__file__).resolve().parent.parent / "src" / "gui" / "icons"
    images = [(s, render(s)) for s in SIZES]
    (out / "app.png").write_bytes(images[-1][1])
    (out / "app.ico").write_bytes(ico(images))


if __name__ == "__main__":
    main()
