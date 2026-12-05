"""Synthesised race-load splash: LOADSCRN.PIX for StartLoadingScreen.

Composed only from existing testdata art (menu backdrop gradient, carart side
views, 5x7 glyphs, dimmed track-map wash). No retail Carmageddon II pixels.
SplashScreenWith blits the pixmap at its native size onto the 640x480 back
buffer, so this image is full-screen hi-res.
"""

import carart
import glyphs

from generators.world import backdrop_pixels
from track.write import map_pixels
from vehicles.specs import VEHICLES

# Matches the frontend / back-buffer graf size SplashScreenWith targets.
LOADSCRN_W = 640
LOADSCRN_H = 480

# Side-view cards to parade across the splash (paint + carart style).
# Chosen so colours stay distinct after RGB565 quantisation.
_SPLASH_CARS = (
    ("red", "coupe"),
    ("blue", "hatchback"),
    ("orange", "offroad"),
    ("yellow", "pickup"),
    ("amber", "loader"),
)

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


def _blit_masked(dst, width, picture, dx, dy, step=1):
    """Blit a carart ``Art`` silhouette onto ``dst``.

    ``step`` > 1 downsamples (nearest): step=2 draws a 96x64 card from 192x128.
    Soft tyre-shadow pixels under the mask are blended so cars sit on the
    splash without the slate card.
    """
    sw, sh = picture.width, picture.height
    for y in range(0, sh, step):
        for x in range(0, sw, step):
            j = y * sw + x
            colour = None
            masked = picture.mask[j]
            if masked:
                colour = picture.px[j]
            else:
                r, g, b = picture.px[j]
                if r + g + b < 40 and (r, g, b) != (0, 0, 0):
                    colour = (r, g, b)
            if colour is None:
                continue
            px = dx + x // step
            py = dy + y // step
            if not (0 <= px < width and 0 <= py < LOADSCRN_H):
                continue
            i = py * width + px
            if masked:
                dst[i] = colour
            else:
                dr, dg, db = dst[i]
                r, g, b = colour
                dst[i] = (int((dr + r) / 2), int((dg + g) / 2), int((db + b) / 2))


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
    five carart side elevations, title and LOADING caption.
    """
    if width != LOADSCRN_W or height != LOADSCRN_H:
        raise ValueError("LOADSCRN is fixed at %dx%d" % (LOADSCRN_W, LOADSCRN_H))

    px = list(backdrop_pixels(width, height))
    # Dim the map so cars and caption stay readable over the track wash.
    _blend_map(px, map_pixels(), width, height, alpha=0.14)

    # carart cards are 192x128; five at 1:1 overflow 640, so downsample 2x
    # (96x64) and parade them across the mid band.
    card_w, card_h = 192, 128
    step = 2
    draw_w, draw_h = card_w // step, card_h // step
    gap = 12
    total_w = len(_SPLASH_CARS) * draw_w + (len(_SPLASH_CARS) - 1) * gap
    x0 = (width - total_w) // 2
    y_cars = 180
    for i, (paint, style) in enumerate(_SPLASH_CARS):
        spec = next((v for v in VEHICLES if v.get("menu_style") == style), None)
        if spec is not None:
            paint = spec.get("menu_paint", paint)
            livery = spec.get("menu_livery", 0)
        else:
            livery = 0
        picture = carart.car_picture(card_w, card_h, paint, style, livery=livery, spec=spec)
        _blit_masked(px, width, picture, x0 + i * (draw_w + gap), y_cars, step=step)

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


def loadscrn_png(scale=1):
    """PNG bytes of the splash (for previews; uses carart's encoder)."""
    return carart._png(LOADSCRN_W, LOADSCRN_H, loadscrn_pixels(), scale)


if __name__ == "__main__":
    import sys

    if len(sys.argv) != 2:
        sys.exit("usage: loadscrn.py <output.png>")
    with open(sys.argv[1], "wb") as f:
        f.write(loadscrn_png())
