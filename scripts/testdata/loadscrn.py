"""Synthesised race-load splash: LOADSCRN.PIX for StartLoadingScreen.

Composed only from existing testdata art (menu backdrop gradient, menu
pictures of the cars, 5x7 glyphs, dimmed track-map wash). No retail Carmageddon II pixels.
SplashScreenWith blits the pixmap at its native size onto the 640x480 back
buffer, so this image is full-screen hi-res.
"""

import struct
import zlib

import glyphs

from generators.world import backdrop_pixels
from track.write import map_pixels
from vehicles.skinned import menu_pixels
from vehicles.specs import VEHICLES

# Matches the frontend / back-buffer graf size SplashScreenWith targets.
LOADSCRN_W = 640
LOADSCRN_H = 480

# The cars whose menu pictures parade across the splash.
_SPLASH_CARS = ("TESTCAR", "HATCHBACK", "OFFROAD", "FLATBED", "LOADER")

_TITLE = "CARPOCALYPSE2"
_CAPTION = "LOADING"


def _blend_map(dst, mappx, width, height, alpha=0.22):
    """Tint the splash with a dimmed top-down TESTMAP wash."""
    for i, (r, g, b) in enumerate(mappx):
        dr, dg, db = dst[i]
        dst[i] = (
            int(dr + (r - dr) * alpha),
            int(dg + (g - dg) * alpha),
            int(db + (b - db) * alpha),
        )


def _blit_card(dst, width, picture, dx, dy):
    """Draw a 192x128 menu picture at half size, with a frame round it."""
    w, h = 96, 64
    for y in range(-2, h + 2):
        for x in range(-2, w + 2):
            inside = 0 <= x < w and 0 <= y < h
            dst[(dy + y) * width + dx + x] = picture[2 * y * 192 + 2 * x] if inside else (180, 140, 40)


def _draw_text(px, width, text, x0, y0, colour, scale=4):
    """Paint upper-case ``text`` with the 5x7 glyph table, scaled."""
    table = glyphs.glyph_table()
    for n, ch in enumerate(text):
        rows = table.get(ord(ch), table[ord(" ")])
        for gy, row in enumerate(rows):
            for gx, cell in enumerate(row):
                if cell != "#":
                    continue
                for dy in range(scale):
                    for dx in range(scale):
                        x = x0 + n * (glyphs.GLYPH_W + 1) * scale + gx * scale + dx
                        y = y0 + gy * scale + dy
                        if 0 <= x < width and 0 <= y < LOADSCRN_H:
                            px[y * width + x] = colour


def _text_width(text, scale):
    return len(text) * (glyphs.GLYPH_W + 1) * scale - scale


def loadscrn_pixels(width=LOADSCRN_W, height=LOADSCRN_H):
    """Row-major RGB tuples for the full-screen LOADSCRN.PIX splash.

    Layers (bottom to top): menu backdrop gradient, dimmed TESTMAP tint,
    the pictures of five cars, title and LOADING caption.
    """
    if width != LOADSCRN_W or height != LOADSCRN_H:
        raise ValueError("LOADSCRN is fixed at %dx%d" % (LOADSCRN_W, LOADSCRN_H))

    px = list(backdrop_pixels(width, height))
    # Dim the map so cars and caption stay readable over the track wash.
    _blend_map(px, map_pixels(), width, height, alpha=0.14)

    draw_w, gap = 96, 12
    x0 = (width - (len(_SPLASH_CARS) * draw_w + (len(_SPLASH_CARS) - 1) * gap)) // 2
    for i, name in enumerate(_SPLASH_CARS):
        spec = next(v for v in VEHICLES if v["name"] == name)
        _blit_card(px, width, menu_pixels(spec), x0 + i * (draw_w + gap), 180)

    title_scale = 5
    title_w = _text_width(_TITLE, title_scale)
    _draw_text(px, width, _TITLE, (width - title_w) // 2, 48, (236, 220, 180), title_scale)

    cap_scale = 6
    cap_w = _text_width(_CAPTION, cap_scale)
    _draw_text(px, width, _CAPTION, (width - cap_w) // 2, 360, (255, 210, 64), cap_scale)

    rule_y = 360 + glyphs.GLYPH_H * cap_scale + 10
    for x in range((width - 280) // 2, (width + 280) // 2):
        px[rule_y * width + x] = (180, 140, 40)
        px[(rule_y + 1) * width + x] = (120, 90, 24)

    return px


def loadscrn_png():
    """PNG bytes of the splash, for previews."""
    rows = b"".join(b"\0" + bytes(c for p in loadscrn_pixels()[y * LOADSCRN_W:(y + 1) * LOADSCRN_W] for c in p) for y in range(LOADSCRN_H))

    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    header = struct.pack(">IIBBBBB", LOADSCRN_W, LOADSCRN_H, 8, 2, 0, 0, 0)
    return b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header) + chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b"")


if __name__ == "__main__":
    import sys

    if len(sys.argv) != 2:
        sys.exit("usage: loadscrn.py <output.png>")
    with open(sys.argv[1], "wb") as f:
        f.write(loadscrn_png())
