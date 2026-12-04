"""In-race HUD images for the synthetic test data, drawn from scratch.

The hardware HUD (InitHeadups / DoTestHeadup, displays.c and graphics1.c) is
a set of textured 2D quads at fixed 640x480 positions. Their colour maps are
RGBA_4444, and the engine paints some of the images into others with
DRPixelmapRectangleMaskedCopy, which skips pixels equal to 0. So every image
here is RGBA: ``(r, g, b, a)`` per pixel, with ``TRANSPARENT`` (all zero)
where the quad should show the world behind it.

Each ``*_image`` function returns ``(width, height, pixels)``; the sizes match
the quads they are mapped onto (globvrbm.c ``g*_dim_w`` / ``g*_dim_h``) so
textures land 1:1 on screen.
"""
import math

import glyphs

TRANSPARENT = (0, 0, 0, 0)
DIAL = (16, 24, 44, 255)  # opaque: digit cells are painted over it every frame
PANEL = (16, 24, 44, 200)
BORDER = (80, 150, 230, 255)
LABEL = (150, 170, 200, 255)
WHITE = (255, 255, 255, 255)
AMBER = (255, 190, 40, 255)
GREEN = (60, 220, 90, 255)
RED = (240, 60, 50, 255)
UNLIT = (45, 55, 75, 255)

REV_SEGMENTS = 12  # DoInstruments picks gRevs[0..11] for an analogue tacho
REV_FRAMES = 13  # InitHeadups loads rev1.tif .. rev13.tif
REV_SIZE = 128  # gStatbarHUD1_dim_w / _h

# Where the cockpit file puts the digital speedo and the gear indicator, in
# rev-dial pixels: DoInstruments paints both into the current rev image.
DIGIT_W, DIGIT_H = 12, 16
SPEEDO_X, SPEEDO_Y, SPEEDO_PITCH = 46, 44, DIGIT_W
GEAR_X, GEAR_Y = 58, 78
GEAR_LABELS = "RN123456"  # cell = gear + 1, reverse is -1

# Damage diagram (greytop5.tif, gStatbarHUD5: 64x128) and its unit lights.
DAMAGE_W, DAMAGE_H = 64, 128
DAMAGE_CELL = 8  # DAMAGE.PIX: 5 steps x (steady, flash) cells of 8x8
# (x, y) of each damage unit's light, top-left, by tCar_spec.damage_units
# index; the driver (2) has no light.
DAMAGE_UNIT_POS = {
    0: (28, 22),   # engine
    1: (28, 72),   # transmission
    3: (28, 42),   # steering
    4: (20, 30),   # left-front brake
    5: (36, 30),   # right-front brake
    6: (20, 92),   # left-rear brake
    7: (36, 92),   # right-rear brake
    8: (8, 30),    # left-front wheel
    9: (48, 30),   # right-front wheel
    10: (8, 92),   # left-rear wheel
    11: (48, 92),  # right-rear wheel
}


class Canvas:
    """A small RGBA raster with the few drawing helpers the HUD needs."""

    def __init__(self, w, h, fill=TRANSPARENT):
        self.w, self.h = w, h
        self.px = [fill] * (w * h)

    def set(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y * self.w + x] = c

    def rect(self, x, y, w, h, c):
        for yy in range(y, y + h):
            for xx in range(x, x + w):
                self.set(xx, yy, c)

    def outline(self, x, y, w, h, c):
        for xx in range(x, x + w):
            self.set(xx, y, c)
            self.set(xx, y + h - 1, c)
        for yy in range(y, y + h):
            self.set(x, yy, c)
            self.set(x + w - 1, yy, c)

    def panel(self, x, y, w, h, r, fill, edge):
        """Rounded rectangle (corner radius r) with a 1-px edge."""
        for yy in range(y, y + h):
            for xx in range(x, x + w):
                # Distance outside the inner (un-rounded) rectangle.
                dx = max(x + r - xx - 0.5, 0, xx + 0.5 - (x + w - r))
                dy = max(y + r - yy - 0.5, 0, yy + 0.5 - (y + h - r))
                d = math.hypot(dx, dy)
                if d <= r:
                    on_edge = d > r - 1.2 or xx in (x, x + w - 1) or yy in (y, y + h - 1)
                    self.set(xx, yy, edge if on_edge else fill)

    def text(self, x, y, s, c, scale=1):
        """5x7 test-font text, top-left at (x, y)."""
        table = glyphs.glyph_table()
        for n, ch in enumerate(s):
            for gy, row in enumerate(table.get(ord(ch), table[ord(" ")])):
                for gx, cell in enumerate(row):
                    if cell == "#":
                        self.rect(x + (n * (glyphs.GLYPH_W + 1) + gx) * scale, y + gy * scale, scale, scale, c)

    def centred_text(self, cx, y, s, c, scale=1):
        width = (len(s) * (glyphs.GLYPH_W + 1) - 1) * scale
        self.text(cx - width // 2, y, s, c, scale)

    def image(self):
        return self.w, self.h, self.px


def _segment_colour(i):
    """Tacho segment colour: green, then amber, then red at the top end."""
    return GREEN if i < 7 else AMBER if i < 10 else RED


def rev_image(frame):
    """rev<frame+1>.tif: the round tacho dial with segments 0..frame lit.
    The speedo digits and gear are painted over it at run time."""
    c = Canvas(REV_SIZE, REV_SIZE)
    cx = cy = REV_SIZE / 2
    sweep_start, sweep = 225.0, 270.0  # degrees, clockwise from lower left
    step = sweep / REV_SEGMENTS
    for y in range(REV_SIZE):
        for x in range(REV_SIZE):
            dx, dy = x + 0.5 - cx, cy - (y + 0.5)
            r = math.hypot(dx, dy)
            if r > 62:
                continue
            if r > 59.5:
                c.set(x, y, BORDER)
                continue
            colour = DIAL
            if 44 <= r <= 56:
                a = (sweep_start - math.degrees(math.atan2(dy, dx))) % 360.0
                i = int(a // step)
                # 3-degree gap between segments; nothing past the sweep.
                if i < REV_SEGMENTS and a - i * step > 3.0:
                    colour = _segment_colour(i) if i <= frame else UNLIT
            c.set(x, y, colour)
    c.centred_text(64, 64, "MPH", LABEL)
    c.outline(GEAR_X - 2, GEAR_Y - 2, DIGIT_W + 4, DIGIT_H + 4, BORDER)
    c.centred_text(64, 104, "RPM", LABEL)
    return c.image()


def digit_strip(labels, colour):
    """A vertical strip of DIGIT_W x DIGIT_H cells, one per label, on the
    opaque dial colour (the cells replace what was painted last frame)."""
    c = Canvas(DIGIT_W, DIGIT_H * len(labels), DIAL)
    for n, ch in enumerate(labels):
        c.text(1, n * DIGIT_H + 1, ch, colour, scale=2)
    return c.image()


def speedo_image():
    """SPEEDO.PIX: digits 0-9 (DrawNumberAt takes the cell height as h / 10)."""
    return digit_strip("0123456789", WHITE)


def gears_image():
    """GEARS.PIX: R, N, 1-6 (DoInstruments: cell height = h / 8)."""
    return digit_strip(GEAR_LABELS, AMBER)


def damage_background():
    """greytop5.tif: panel with a top-down car outline; DoDamageScreen copies
    it into the damage texture and paints each unit's light on top."""
    c = Canvas(DAMAGE_W, DAMAGE_H)
    c.panel(0, 0, DAMAGE_W, DAMAGE_H, 8, PANEL, BORDER)
    c.centred_text(32, 5, "DAMAGE", LABEL)
    c.panel(17, 17, 30, 98, 6, (30, 40, 64, 220), (110, 125, 150, 255))
    return c.image()


def damage_lights():
    """DAMAGE.PIX: 10 cells of 8x8; step s (0 = fine .. 4 = wrecked) uses
    cell 2s steadily and alternates with 2s+1 at the unit's flash rate."""
    steps = [GREEN, (180, 220, 60, 255), AMBER, (255, 120, 30, 255), RED]
    c = Canvas(DAMAGE_CELL, DAMAGE_CELL * 10)
    for s, colour in enumerate(steps):
        dim = tuple(v // 2 for v in colour[:3]) + (255,)
        for k, fill in enumerate((colour, colour if s == 0 else dim)):
            c.panel(0, (2 * s + k) * DAMAGE_CELL, DAMAGE_CELL, DAMAGE_CELL, 2, fill, (10, 10, 10, 255))
    return c.image()


def timer_half(side):
    """timerlhs.tif / timerrhs.tif: the two 64x64 halves of a panel behind
    the race timer, rounded on the outer corners and transparent below."""
    c = Canvas(64, 64)
    full = Canvas(128, 64)
    full.panel(0, 0, 128, 30, 8, PANEL, BORDER)
    x0 = 0 if side == "l" else 64
    for y in range(64):
        for x in range(64):
            c.set(x, y, full.px[y * 128 + x0 + x])
    return c.image()


def power_bar():
    """powerbar.tif: the 128x16 plate behind one APO meter."""
    c = Canvas(128, 16)
    c.panel(0, 0, 128, 16, 4, PANEL, BORDER)
    return c.image()


def apo_icon(kind):
    """iconarmour / iconpower / iconoffense.tif: 16x16 symbols on a
    transparent background (painted into the bar with a masked copy)."""
    c = Canvas(16, 16)
    if kind == "armour":  # shield
        for y in range(2, 15):
            half = 6 if y < 9 else max(0, 6 - (y - 8))
            c.rect(8 - half, y, 2 * half, 1, (80, 200, 255, 255))
        c.rect(7, 4, 2, 8, WHITE)
    elif kind == "power":  # lightning bolt
        for y, (x0, x1) in enumerate([(9, 12), (8, 11), (7, 10), (6, 9), (5, 12), (8, 11), (7, 10), (6, 9), (5, 8), (4, 7)]):
            c.rect(x0, 3 + y, x1 - x0, 1, AMBER)
    else:  # crosshair
        for r in range(16):
            for s in range(16):
                d = math.hypot(r - 7.5, s - 7.5)
                if 5 <= d <= 6.6:
                    c.set(r, s, RED)
        c.rect(7, 1, 2, 14, RED)
        c.rect(1, 7, 14, 2, RED)
    return c.image()


def apo_block(colour):
    """greybloc1 / grnblock1 / litbloc1.tif: one 8x4 meter cell (rows are
    5 px apart in DoTestPowerHeadup) with a transparent 1-px gap."""
    c = Canvas(8, 4)
    c.rect(0, 0, 7, 4, colour)
    return c.image()


def corner_curve():
    """hudcurve1-3.tif: a translucent quarter-round corner piece."""
    c = Canvas(32, 32)
    for y in range(32):
        for x in range(32):
            if math.hypot(x + 0.5, y + 0.5) <= 31:
                c.set(x, y, PANEL)
    return c.image()


def hud_images():
    """Every HUD image InitHeadups (displays.c) loads by name:
    ``{file name: (w, h, rgba pixels)}``."""
    images = {"rev%d.tif" % (f + 1): rev_image(min(f, REV_SEGMENTS - 1)) for f in range(REV_FRAMES)}
    images.update({
        "powerbar.tif": power_bar(),
        "icontest.tif": apo_icon("power"),
        "hudcurve1.tif": corner_curve(),
        "hudcurve2.tif": corner_curve(),
        "hudcurve3.tif": corner_curve(),
        "greytop5.tif": damage_background(),
        "timerlhs.tif": timer_half("l"),
        "timerrhs.tif": timer_half("r"),
        "iconarmour.tif": apo_icon("armour"),
        "iconpower.tif": apo_icon("power"),
        "iconoffense.tif": apo_icon("offense"),
        "greybloc1.tif": apo_block((95, 108, 135, 255)),  # lighter than UNLIT: it sits on PANEL
        "grnblock1.tif": apo_block(GREEN),
        "litbloc1.tif": apo_block((255, 230, 90, 255)),
    })
    return images


def checkpoint_digits():
    """CPNUMB.PIX: 10 white digits in 8x8 cells on transparent black, drawn
    onto the map at each checkpoint (InitMap: cell height = h / 10)."""
    c = Canvas(8, 80)
    for n in range(10):
        c.text(1, n * 8, str(n), WHITE)
    return c.image()


def smash_dot():
    """SMASHY.PIX: an orange dot marking a smash target on the map."""
    c = Canvas(8, 8)
    for y in range(8):
        for x in range(8):
            if math.hypot(x - 3.5, y - 3.5) <= 3.6:
                c.set(x, y, (255, 140, 30, 255))
    return c.image()


if __name__ == "__main__":
    # Self-check: sizes match the quads, and transparent pixels are exactly 0.
    imgs = hud_images()
    assert imgs["rev1.tif"][:2] == (REV_SIZE, REV_SIZE)
    assert imgs["greytop5.tif"][:2] == (DAMAGE_W, DAMAGE_H)
    assert imgs["powerbar.tif"][:2] == (128, 16)
    assert speedo_image()[:2] == (DIGIT_W, DIGIT_H * 10) and gears_image()[:2] == (DIGIT_W, DIGIT_H * 8)
    for x, y in DAMAGE_UNIT_POS.values():
        assert 0 <= x <= DAMAGE_W - DAMAGE_CELL and 0 <= y <= DAMAGE_H - DAMAGE_CELL
    assert imgs["rev1.tif"][2][0] == TRANSPARENT
    print("hud.py ok")
