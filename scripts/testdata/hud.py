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
import struct
import zlib

import glyphs

TRANSPARENT = (0, 0, 0, 0)
DIAL = (12, 18, 36, 255)  # opaque: digit cells are painted over it every frame
PANEL = (14, 22, 40, 220)
PANEL_INNER = (22, 34, 58, 230)
BORDER = (120, 190, 255, 255)
BORDER_DIM = (70, 110, 160, 255)
LABEL = (200, 220, 245, 255)
WHITE = (255, 255, 255, 255)
AMBER = (255, 200, 50, 255)
GREEN = (70, 235, 100, 255)
RED = (255, 70, 55, 255)
UNLIT = (36, 48, 68, 255)
CAR_BODY = (48, 62, 92, 240)
CAR_EDGE = (150, 175, 210, 255)
WHEEL = (28, 32, 40, 255)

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


def _blend(a, b, t):
    """Linear blend of two RGBA colours; ``t`` in 0..1."""
    return tuple(int(round(x + (y - x) * t)) for x, y in zip(a, b))


class Canvas:
    """A small RGBA raster with the few drawing helpers the HUD needs."""

    def __init__(self, w, h, fill=TRANSPARENT):
        self.w, self.h = w, h
        self.px = [fill] * (w * h)

    def set(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y * self.w + x] = c

    def get(self, x, y):
        if 0 <= x < self.w and 0 <= y < self.h:
            return self.px[y * self.w + x]
        return TRANSPARENT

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

    def disc(self, cx, cy, radius, fill, edge=None, edge_w=1.4):
        """Filled disc with optional rim for sharper on-screen edges."""
        r0 = int(math.floor(cx - radius - 2))
        r1 = int(math.ceil(cx + radius + 2))
        for y in range(max(0, r0), min(self.h, r1 + 1)):
            for x in range(max(0, r0), min(self.w, r1 + 1)):
                d = math.hypot(x + 0.5 - cx, y + 0.5 - cy)
                if d > radius:
                    continue
                if edge is not None and d > radius - edge_w:
                    t = (d - (radius - edge_w)) / edge_w
                    self.set(x, y, _blend(fill, edge, t))
                else:
                    self.set(x, y, fill)

    def text(self, x, y, s, c, scale=1, shadow=None):
        """5x7 test-font text, top-left at (x, y). Optional 1-px drop shadow."""
        table = glyphs.glyph_table()
        for n, ch in enumerate(s):
            rows = table.get(ord(ch), table[ord(" ")])
            ox = x + n * (glyphs.GLYPH_W + 1) * scale
            if shadow is not None:
                for gy, row in enumerate(rows):
                    for gx, cell in enumerate(row):
                        if cell == "#":
                            self.rect(ox + gx * scale + scale // 2, y + gy * scale + scale // 2,
                                      scale, scale, shadow)
            for gy, row in enumerate(rows):
                for gx, cell in enumerate(row):
                    if cell == "#":
                        self.rect(ox + gx * scale, y + gy * scale, scale, scale, c)

    def centred_text(self, cx, y, s, c, scale=1, shadow=None):
        width = (len(s) * (glyphs.GLYPH_W + 1) - 1) * scale
        self.text(cx - width // 2, y, s, c, scale, shadow)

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
    # Soft outer rim, then face.
    for y in range(REV_SIZE):
        for x in range(REV_SIZE):
            dx, dy = x + 0.5 - cx, cy - (y + 0.5)
            r = math.hypot(dx, dy)
            if r > 63.2:
                continue
            if r > 60.0:
                t = (63.0 - r) / 3.0
                c.set(x, y, _blend(TRANSPARENT, BORDER, max(0.0, min(1.0, t))))
                continue
            if r > 58.2:
                c.set(x, y, BORDER)
                continue
            # Slight radial darkening toward the hub so digits stay readable.
            shade = 0.85 + 0.15 * (r / 58.0)
            face = tuple(min(255, int(v * shade)) if i < 3 else v for i, v in enumerate(DIAL))
            c.set(x, y, face)

    sweep_start, sweep = 225.0, 270.0  # degrees, clockwise from lower left
    step = sweep / REV_SEGMENTS
    for y in range(REV_SIZE):
        for x in range(REV_SIZE):
            dx, dy = x + 0.5 - cx, cy - (y + 0.5)
            r = math.hypot(dx, dy)
            if not (42.5 <= r <= 56.5):
                continue
            a = (sweep_start - math.degrees(math.atan2(dy, dx))) % 360.0
            if a > sweep:
                continue
            i = int(a // step)
            if i >= REV_SEGMENTS:
                continue
            # Narrow gap between segments keeps the lit arc crisp.
            if a - i * step < 2.2:
                continue
            # Soft radial edges on the arc band.
            if r < 43.5 or r > 55.5:
                base = _segment_colour(i) if i <= frame else UNLIT
                edge_t = 0.55 if (r < 43.5 or r > 55.5) else 1.0
                colour = _blend(DIAL, base, edge_t)
            else:
                colour = _segment_colour(i) if i <= frame else UNLIT
            c.set(x, y, colour)

    # Tick marks at each segment boundary (readable at a glance).
    for i in range(REV_SEGMENTS + 1):
        a = math.radians(sweep_start - i * step)
        for rr in (57.0, 58.0, 59.0):
            x = int(cx + rr * math.cos(a))
            y = int(cy - rr * math.sin(a))
            c.set(x, y, BORDER if i % 3 == 0 else BORDER_DIM)

    # Inner hub ring behind the speedo / gear paint targets.
    c.disc(64, 58, 22, PANEL_INNER, BORDER_DIM, edge_w=1.5)
    c.centred_text(64, 64, "MPH", LABEL, shadow=(8, 12, 20, 200))
    c.rect(GEAR_X - 3, GEAR_Y - 3, DIGIT_W + 6, DIGIT_H + 6, PANEL)
    c.outline(GEAR_X - 3, GEAR_Y - 3, DIGIT_W + 6, DIGIT_H + 6, BORDER)
    c.centred_text(64, 106, "RPM", LABEL, shadow=(8, 12, 20, 200))
    return c.image()


def digit_strip(labels, colour):
    """A vertical strip of DIGIT_W x DIGIT_H cells, one per label, on the
    opaque dial colour (the cells replace what was painted last frame)."""
    c = Canvas(DIGIT_W, DIGIT_H * len(labels), DIAL)
    table = glyphs.glyph_table()
    for n, ch in enumerate(labels):
        rows = table.get(ord(ch), table[ord(" ")])
        # Scale-2 glyph is 10x14; centre it in the 12x16 cell.
        ox = (DIGIT_W - glyphs.GLYPH_W * 2) // 2
        oy = n * DIGIT_H + (DIGIT_H - glyphs.GLYPH_H * 2) // 2
        # Dark under-stroke then bright ink: stays sharp on the dial face.
        for gy, row in enumerate(rows):
            for gx, cell in enumerate(row):
                if cell == "#":
                    c.rect(ox + gx * 2 + 1, oy + gy * 2 + 1, 2, 2, (0, 0, 0, 255))
        for gy, row in enumerate(rows):
            for gx, cell in enumerate(row):
                if cell == "#":
                    c.rect(ox + gx * 2, oy + gy * 2, 2, 2, colour)
    return c.image()


def speedo_image():
    """SPEEDO.PIX: digits 0-9 (DrawNumberAt takes the cell height as h / 10)."""
    return digit_strip("0123456789", WHITE)


def gears_image():
    """GEARS.PIX: R, N, 1-6 (DoInstruments: cell height = h / 8)."""
    return digit_strip(GEAR_LABELS, AMBER)


def _draw_car_topdown(c):
    """Top-down silhouette whose wheel/brake lights land on DAMAGE_UNIT_POS."""
    # Body (nose at top of the panel).
    c.panel(18, 18, 28, 96, 5, CAR_BODY, CAR_EDGE)
    # Cabin
    c.panel(22, 40, 20, 28, 3, (30, 42, 70, 255), (100, 130, 170, 255))
    # Bonnet / boot stripes for orientation.
    c.rect(24, 22, 16, 3, BORDER_DIM)
    c.rect(24, 104, 16, 3, BORDER_DIM)
    # Wheel wells (dark pads under the damage lights).
    for x, y in (DAMAGE_UNIT_POS[8], DAMAGE_UNIT_POS[9], DAMAGE_UNIT_POS[10], DAMAGE_UNIT_POS[11]):
        c.panel(x, y, DAMAGE_CELL, DAMAGE_CELL, 2, WHEEL, (10, 10, 12, 255))
    # Brake pads sit just inboard of the wheels.
    for x, y in (DAMAGE_UNIT_POS[4], DAMAGE_UNIT_POS[5], DAMAGE_UNIT_POS[6], DAMAGE_UNIT_POS[7]):
        c.rect(x + 1, y + 2, DAMAGE_CELL - 2, DAMAGE_CELL - 4, (40, 48, 60, 255))
    # Engine / transmission / steering markers (centrelines).
    for x, y in (DAMAGE_UNIT_POS[0], DAMAGE_UNIT_POS[1], DAMAGE_UNIT_POS[3]):
        c.outline(x, y, DAMAGE_CELL, DAMAGE_CELL, BORDER_DIM)


def damage_background():
    """greytop5.tif: panel with a top-down car outline; DoDamageScreen copies
    it into the damage texture and paints each unit's light on top."""
    c = Canvas(DAMAGE_W, DAMAGE_H)
    c.panel(0, 0, DAMAGE_W, DAMAGE_H, 8, PANEL, BORDER)
    c.centred_text(32, 4, "DAMAGE", LABEL, shadow=(6, 10, 18, 220))
    _draw_car_topdown(c)
    return c.image()


def damage_lights():
    """DAMAGE.PIX: 10 cells of 8x8; step s (0 = fine .. 4 = wrecked) uses
    cell 2s steadily and alternates with 2s+1 at the unit's flash rate."""
    steps = [GREEN, (190, 230, 70, 255), AMBER, (255, 130, 35, 255), RED]
    c = Canvas(DAMAGE_CELL, DAMAGE_CELL * 10)
    for s, colour in enumerate(steps):
        dim = tuple(max(0, v // 2) for v in colour[:3]) + (255,)
        for k, fill in enumerate((colour, colour if s == 0 else dim)):
            y0 = (2 * s + k) * DAMAGE_CELL
            c.panel(0, y0, DAMAGE_CELL, DAMAGE_CELL, 2, fill, (8, 8, 10, 255))
            # Inner highlight so steady/flash cells stay distinct when scaled.
            c.rect(2, y0 + 2, DAMAGE_CELL - 4, 1, _blend(fill, WHITE, 0.35))
    return c.image()


def timer_half(side):
    """timerlhs.tif / timerrhs.tif: the two 64x64 halves of a panel behind
    the race timer, rounded on the outer corners and transparent below."""
    c = Canvas(64, 64)
    full = Canvas(128, 64)
    full.panel(0, 0, 128, 30, 8, PANEL, BORDER)
    full.rect(8, 6, 112, 18, PANEL_INNER)
    full.centred_text(64, 10, "TIME", LABEL)
    x0 = 0 if side == "l" else 64
    for y in range(64):
        for x in range(64):
            c.set(x, y, full.px[y * 128 + x0 + x])
    return c.image()


def power_bar():
    """powerbar.tif: the 128x16 plate behind one APO meter."""
    c = Canvas(128, 16)
    c.panel(0, 0, 128, 16, 4, PANEL, BORDER)
    c.rect(4, 4, 120, 8, PANEL_INNER)
    # Subtle tick marks every 8 px so filled blocks read as a meter.
    for x in range(8, 120, 8):
        c.rect(4 + x, 5, 1, 6, BORDER_DIM)
    return c.image()


def apo_icon(kind):
    """iconarmour / iconpower / iconoffense.tif: 16x16 symbols on a
    transparent background (painted into the bar with a masked copy)."""
    c = Canvas(16, 16)
    if kind == "armour":  # shield with a bright boss, not a vertical bar
        for y in range(1, 15):
            half = 7 if y < 9 else max(0, 7 - (y - 8))
            c.rect(8 - half, y, 2 * half, 1, (90, 210, 255, 255))
            if half > 2:
                c.rect(8 - half + 1, y, 2 * half - 2, 1, (40, 120, 180, 255))
        c.rect(6, 5, 4, 4, WHITE)
        c.rect(7, 6, 2, 2, (90, 210, 255, 255))
    elif kind == "power":  # lightning bolt with outline
        for y, (x0, x1) in enumerate([(10, 14), (9, 13), (8, 12), (7, 11), (6, 14), (9, 13),
                                      (8, 12), (7, 11), (6, 10), (5, 9), (4, 8)]):
            c.rect(x0 - 1, 2 + y, x1 - x0 + 2, 1, (40, 30, 0, 255))
            c.rect(x0, 2 + y, x1 - x0, 1, AMBER)
    else:  # crosshair
        for r in range(16):
            for s in range(16):
                d = math.hypot(r - 7.5, s - 7.5)
                if 5.2 <= d <= 7.0:
                    c.set(r, s, RED)
                elif 4.4 <= d < 5.2:
                    c.set(r, s, (120, 20, 20, 255))
        c.rect(7, 0, 2, 16, RED)
        c.rect(0, 7, 16, 2, RED)
        c.rect(7, 7, 2, 2, WHITE)
    return c.image()


def apo_block(colour):
    """greybloc1 / grnblock1 / litbloc1.tif: one 8x4 meter cell (rows are
    5 px apart in DoTestPowerHeadup) with a transparent 1-px gap."""
    c = Canvas(8, 4)
    c.rect(0, 0, 7, 4, colour)
    c.rect(0, 0, 7, 1, _blend(colour, WHITE, 0.25))
    c.rect(6, 0, 1, 4, _blend(colour, (0, 0, 0, 255), 0.35))
    return c.image()


def corner_curve():
    """hudcurve1-3.tif: a translucent quarter-round corner piece."""
    c = Canvas(32, 32)
    for y in range(32):
        for x in range(32):
            d = math.hypot(x + 0.5, y + 0.5)
            if d <= 30.5:
                if d > 28.5:
                    c.set(x, y, BORDER)
                else:
                    t = d / 30.5
                    c.set(x, y, _blend(PANEL_INNER, PANEL, t))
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
        "greybloc1.tif": apo_block((110, 124, 150, 255)),  # lighter than UNLIT: it sits on PANEL
        "grnblock1.tif": apo_block(GREEN),
        "litbloc1.tif": apo_block((255, 235, 100, 255)),
    })
    return images


def checkpoint_digits():
    """CPNUMB.PIX: 10 white digits in 8x8 cells on transparent black, drawn
    onto the map at each checkpoint (InitMap: cell height = h / 10)."""
    c = Canvas(8, 80)
    for n in range(10):
        # Centre the 5x7 glyph in the 8x8 cell with a dark under-stroke.
        c.text(1, n * 8 + 1, str(n), (0, 0, 0, 255))
        c.text(1, n * 8, str(n), WHITE)
    return c.image()


def smash_dot():
    """SMASHY.PIX: an orange dot marking a smash target on the map."""
    c = Canvas(8, 8)
    for y in range(8):
        for x in range(8):
            d = math.hypot(x - 3.5, y - 3.5)
            if d <= 2.8:
                c.set(x, y, (255, 170, 40, 255))
            elif d <= 3.7:
                c.set(x, y, (200, 90, 20, 255))
    return c.image()


def _rgba_to_rgb(px):
    """Composite RGBA over a dark HUD backdrop for previews."""
    out = []
    bg = (8, 12, 20)
    for r, g, b, a in px:
        if a == 0:
            out.append(bg)
        elif a >= 255:
            out.append((r, g, b))
        else:
            t = a / 255.0
            out.append(tuple(int(round(bg[i] * (1 - t) + c * t)) for i, c in enumerate((r, g, b))))
    return out


def _png(width, height, pixels, scale=1):
    """Encode RGB pixels as PNG (stdlibrary), nearest-neighbour scaled."""
    raw = bytearray()
    for y in range(height * scale):
        raw.append(0)
        row = pixels[(y // scale) * width:(y // scale + 1) * width]
        for p in row:
            raw += bytes(p) * scale

    def chunk(kind, data):
        body = kind + data
        return struct.pack(">I", len(data)) + body + struct.pack(">I", zlib.crc32(body) & 0xFFFFFFFF)

    return (b"\x89PNG\r\n\x1a\n"
            + chunk(b"IHDR", struct.pack(">IIBBBBB", width * scale, height * scale, 8, 2, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(bytes(raw), 9))
            + chunk(b"IEND", b""))


def contact_sheet(scale=3):
    """PNG bytes of the main HUD pieces laid out for a quick visual check."""
    imgs = hud_images()
    tiles = [
        imgs["rev7.tif"],
        imgs["rev13.tif"],
        imgs["greytop5.tif"],
        imgs["powerbar.tif"],
        imgs["timerlhs.tif"],
        imgs["timerrhs.tif"],
        imgs["iconarmour.tif"],
        imgs["iconpower.tif"],
        imgs["iconoffense.tif"],
        speedo_image(),
        gears_image(),
        damage_lights(),
    ]
    cols = 4
    rows_n = (len(tiles) + cols - 1) // cols
    # Cell fits the tallest tile (damage diagram / digit strips).
    cell_w = max(t[0] for t in tiles) + 16
    cell_h = max(t[1] for t in tiles) + 16
    sheet_w, sheet_h = cell_w * cols, cell_h * rows_n
    sheet = [(8, 12, 20)] * (sheet_w * sheet_h)
    for i, (w, h, px) in enumerate(tiles):
        col, row = i % cols, i // cols
        rgb = _rgba_to_rgb(px)
        ox = col * cell_w + (cell_w - w) // 2
        oy = row * cell_h + (cell_h - h) // 2
        for y in range(h):
            for x in range(w):
                sheet[(oy + y) * sheet_w + ox + x] = rgb[y * w + x]
    return _png(sheet_w, sheet_h, sheet, scale)


if __name__ == "__main__":
    import sys

    # Self-check: sizes match the quads, and transparent pixels are exactly 0.
    imgs = hud_images()
    assert imgs["rev1.tif"][:2] == (REV_SIZE, REV_SIZE)
    assert imgs["greytop5.tif"][:2] == (DAMAGE_W, DAMAGE_H)
    assert imgs["powerbar.tif"][:2] == (128, 16)
    assert speedo_image()[:2] == (DIGIT_W, DIGIT_H * 10) and gears_image()[:2] == (DIGIT_W, DIGIT_H * 8)
    for x, y in DAMAGE_UNIT_POS.values():
        assert 0 <= x <= DAMAGE_W - DAMAGE_CELL and 0 <= y <= DAMAGE_H - DAMAGE_CELL
    assert imgs["rev1.tif"][2][0] == TRANSPARENT
    # Lit tacho has more saturated pixels than the empty dial.
    def mean_sat(name):
        px = imgs[name][2]
        return sum(max(p[0], p[1], p[2]) for p in px if p[3]) / max(1, sum(1 for p in px if p[3]))

    assert mean_sat("rev13.tif") > mean_sat("rev1.tif")
    if len(sys.argv) == 2:
        with open(sys.argv[1], "wb") as f:
            f.write(contact_sheet())
        print("wrote", sys.argv[1])
    else:
        print("hud.py ok")
