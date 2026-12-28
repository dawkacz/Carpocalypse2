"""In-race HUD images for the synthetic test data, drawn from scratch.

The hardware HUD (InitHeadups / DoTestHeadup, displays.c and graphics1.c) is
a set of textured 2D quads at fixed 640x480 positions. Their colour maps are
RGBA_4444, and the engine paints some of the images into others with
DRPixelmapRectangleMaskedCopy, which skips pixels equal to 0. So every image
here is RGBA: ``(r, g, b, a)`` per pixel, with ``TRANSPARENT`` (all zero)
where the quad should show the world behind it.

The quads meet edge to edge across the top of the screen (``PLACES``):

    rev dial | strip | timer | strip | damage diagram

The engine fills the two strips itself with one translucent blue and writes
the counters on them. The images at their ends carry that blue on (``GLASS``,
from ``STRIP_TOP`` to ``STRIP_BOTTOM``), so the five read as one panel, and the
instruments sit in it. ``HEADUP_SLOTS`` puts the counters on the strips.

Each ``*_image`` function returns ``(width, height, pixels)``; the sizes match
the quads they are mapped onto (globvrbm.c ``g*_dim_w`` / ``g*_dim_h``) so
textures land 1:1 on screen. ``python3 hud.py out.png`` draws the whole screen.
"""
import functools
import math
import struct
import zlib

import hudfont
from hudfont import coverage

TRANSPARENT = (0, 0, 0, 0)
# The strips are BR_COLOUR_RGB(4, 14, 74) at an opacity of 0x70 (Init2DStuff, init.c). GLASS is that in 4 bits a channel.
STRIP_COLOUR = (4, 14, 74, 0x70)
GLASS = (0, 17, 68, 0x77)
FACE = (0, 17, 34, 0xCC)  # behind an instrument, dark enough to read it against the sky
RIM_LIGHT = (204, 221, 238, 255)
RIM_DARK = (51, 68, 85, 255)
WHITE = (255, 255, 255, 255)
YELLOW = (255, 221, 68, 255)
GREEN = (68, 238, 85, 255)
AMBER = (255, 187, 34, 255)
RED = (255, 51, 34, 255)
LABEL = (153, 187, 221, 255)

# x, y, width and height of each quad on the 640x480 screen (globvrbm.c).
PLACES = {
    "rev": (0, 0, 128, 128),        # gStatbarHUD1
    "strip_left": (128, 10, 142, 38),   # gStatbarHUD3
    "timer_left": (270, 0, 64, 64),     # gTimerLeftHUD
    "timer_right": (334, 0, 64, 64),    # gTimerRightHUD
    "strip_right": (398, 10, 178, 38),  # gStatbarRightHUD
    "damage": (576, 0, 64, 128),    # gStatbarHUD5
    "armour": (149, 49, 128, 16),   # gArmour
    "power": (298, 49, 128, 16),    # gPower
    "offence": (448, 49, 128, 16),  # gOffence
}
STRIP_TOP, STRIP_BOTTOM = 10, 48

# The lettering: the race screen's polygon fonts by directory (InitPolyFonts, font.c). Speedo and gear are images.
FACES = {
    "TINYFONT": hudfont.Face(5, 7, 1, 1),
    "MEDIUM_HEADUP": hudfont.Face(6, 12, 2, 2),
    "NETPOSFONT": hudfont.Face(8, 13, 2, 2),
    "BIG_ITALIC": hudfont.Face(12, 22, 4, 4, slant=0.18),
    "BIGYELLOWTIMER": hudfont.Face(20, 26, 4, 5),
}
SPEEDO_FACE = hudfont.Face(14, 22, 4, 4)
GEAR_FACE = hudfont.Face(10, 14, 2, 3)
SMALL_FACE = FACES["TINYFONT"]
SPACE_WIDTH = {"TINYFONT": 4, "MEDIUM_HEADUP": 5, "NETPOSFONT": 6, "BIG_ITALIC": 9, "BIGYELLOWTIMER": 11}
# CreatePolyFontWithTimerFix gives every timer character this advance, whatever its picture.
TIMER_ADVANCE, TIMER_COLON_ADVANCE = 27, 11

REV_SEGMENTS = 12  # DoInstruments picks gRevs[0..11] for an analogue tacho
REV_FRAMES = 13  # InitHeadups loads rev1.tif .. rev13.tif
REV_SIZE = 128  # gStatbarHUD1_dim_w / _h
REV_TICKS = 3  # thin bars per segment
REV_RADIUS = 62.0  # of the dial's outer edge

# Where the cockpit file puts the digital speedo and the gear indicator, in
# rev-dial pixels: DoInstruments paints both into the current rev image.
DIGIT_W, DIGIT_H = 18, 24
SPEEDO_X, SPEEDO_Y, SPEEDO_PITCH = 64 - 3 * DIGIT_W // 2, 46, DIGIT_W
GEAR_W, GEAR_H = 14, 18
GEAR_X, GEAR_Y = 57, 95
GEAR_LABELS = "RN123456"  # cell = gear + 1, reverse is -1

# Damage diagram (greytop5.tif, gStatbarHUD5: 64x128): the car seen from above, nose up.
DAMAGE_W, DAMAGE_H = 64, 128
# (x, y, image) of each damage unit's part, top-left, by tCar_spec.damage_units
# index; the driver (2) has none.
DAMAGE_DIAGRAM = {
    0: (25, 24, "DAMENGIN"),    # engine
    1: (28, 62, "DAMTRANS"),    # transmission
    3: (24, 44, "DAMSTEER"),    # steering
    4: (18, 27, "DAMBRAKE"),    # left-front brake
    5: (42, 27, "DAMBRAKE"),    # right-front brake
    6: (18, 87, "DAMBRAKE"),    # left-rear brake
    7: (42, 87, "DAMBRAKE"),    # right-rear brake
    8: (8, 22, "DAMWHEEL"),     # left-front wheel
    9: (48, 22, "DAMWHEEL"),    # right-front wheel
    10: (8, 82, "DAMWHEEL"),    # left-rear wheel
    11: (48, 82, "DAMWHEEL"),   # right-rear wheel
}
# Size of each part's picture. A picture file has ten of them above each other.
DAMAGE_PARTS = {"DAMENGIN": (14, 14), "DAMTRANS": (8, 34), "DAMSTEER": (16, 5), "DAMBRAKE": (4, 8), "DAMWHEEL": (8, 18)}
DAMAGE_STEPS = [(68, 187, 85, 255), (170, 204, 51, 255), (255, 204, 34, 255), (255, 119, 17, 255), (238, 34, 17, 255)]

# x, y and justification (l, c, r) of each HUD text slot; loading.c's LoadHeadups lists what each is for. The timer's
# place is also in DoHeadups, which moves it there, but the justification comes from here.
STRIP_LINES = (14, 30)
STRIP_LEFT_X, STRIP_RIGHT_X = 134, 570
HEADUP_SLOTS = [
    (8, 136, "l"),                              # 0 development information
    (STRIP_RIGHT_X, STRIP_LINES[0], "r"),       # 1 credits
    (STRIP_RIGHT_X, STRIP_LINES[1], "r"),       # 2 pedestrians killed
    (320, 172, "c"),                            # 3 pedestrian warning
    (320, 78, "c"),                             # 4 messages: up to two lines, always centred
    (320, 172, "c"),                            # 5 countdown
    (320, 138, "c"),                            # 6 bonuses that slide across the screen
    (389, 13, "r"),                             # 7 timer
    (STRIP_LEFT_X, STRIP_LINES[0], "l"),        # 8 checkpoints and laps
    (320, 172, "c"),                            # 9 bonus at the end of the race
    (320, 202, "c"),                            # 10 time bonus
    (334, 68, "c"),                             # 11 time won, under the timer
    (STRIP_LEFT_X, STRIP_LINES[1], "l"),        # 12 opponents wasted
    (430, 60, "l"),                             # 13 cash in a network game (netgame.c moves these two)
    (430, 20, "l"),                             # 14 score in a network game
]

# The opponent's plate at the bottom left. DoOpponentStatusHeadup writes on it at fixed places (gGraf_data), from
# x = 32 to the minimap; Init2DStuff puts the model's origin at OPPO_ORIGIN and gives it the strips' colour.
OPPO_ORIGIN = (270, 454)
OPPO_PLATE = (22, 433, 534, 40)  # x, y, width, height
OPPO_CUT = 8  # its corners
OPPO_BAR = (108, 460, 100, 7)  # the health bar at its longest (BuildOppoBar)
OPPO_ICON = (236, 438, 16, 16)  # the picture of the opponent's car (vehicles.images.gen_car_icons)
MAP_PLACE = (568, 409, 64, 64)  # the minimap, with its bottom edge on the plate's


def _blend(a, b, t):
    """Linear blend of two RGBA colours; ``t`` in 0..1."""
    return tuple(int(round(x + (y - x) * t)) for x, y in zip(a, b))


def _over(top, share, below):
    """``top`` covering ``share`` (0 to 1) of a pixel that showed ``below``: straight RGBA, like the images."""
    a = top[3] / 255.0 * share
    b = below[3] / 255.0 * (1 - a)
    if a + b <= 0:
        return TRANSPARENT
    return tuple(int(round((t * a + u * b) / (a + b))) for t, u in zip(top[:3], below[:3])) + (int(round((a + b) * 255)),)


def _box(x, y, w, h, r):
    """Distance function (pixels, negative inside) of a rectangle with corners of radius ``r``."""
    cx, cy = x + w / 2.0, y + h / 2.0

    def at(px, py):
        dx, dy = abs(px - cx) - w / 2.0 + r, abs(py - cy) - h / 2.0 + r
        return math.hypot(max(dx, 0), max(dy, 0)) + min(max(dx, dy), 0) - r

    return at


def _circle(cx, cy, r):
    return lambda x, y: math.hypot(x - cx, y - cy) - r


def _polygon(points):
    """Distance function of a convex polygon, its corners clockwise on the screen."""
    edges = []
    for (x0, y0), (x1, y1) in zip(points, points[1:] + points[:1]):
        d = math.hypot(x1 - x0, y1 - y0)
        edges.append((x0, y0, (y1 - y0) / d, -(x1 - x0) / d))
    return lambda x, y: max((x - x0) * nx + (y - y0) * ny for x0, y0, nx, ny in edges)


class Canvas:
    """A small RGBA raster that shapes are painted on with soft edges. A shape is a function (x, y) -> distance from
    its edge in pixels, negative inside."""

    def __init__(self, w, h, fill=TRANSPARENT):
        self.w, self.h = w, h
        self.px = [fill] * (w * h)

    def copy(self):
        c = Canvas(self.w, self.h)
        c.px = list(self.px)
        return c

    def fill(self, shape, colour, replace=False):
        """Paint ``shape``. ``colour`` is RGBA or a function (x, y) -> RGBA. ``replace`` puts it in place of what is
        there instead of over it: a translucent colour stays as translucent as it is."""
        for y in range(self.h):
            for x in range(self.w):
                share = coverage(shape(x + 0.5, y + 0.5))
                if share <= 0:
                    continue
                c = colour(x + 0.5, y + 0.5) if callable(colour) else colour
                i = y * self.w + x
                if replace and share >= 1:
                    self.px[i] = c
                elif replace and self.px[i][3]:
                    self.px[i] = _blend(self.px[i], c, share)
                else:
                    self.px[i] = _over(c, share, self.px[i])

    def ring(self, shape, inset, width, colour):
        """Paint a line of ``width`` pixels along the inside of ``shape``, ``inset`` pixels from its edge."""
        self.fill(lambda x, y: max(shape(x, y) + inset, -shape(x, y) - inset - width), colour)

    def text(self, face, s, x, y, colour, outline=0.0):
        """Write ``s`` with its first box at (x, y)."""
        def put(px, py, ink, alpha):
            if 0 <= px < self.w and 0 <= py < self.h:
                i = py * self.w + px
                self.px[i] = _over(_blend((0, 0, 0, 255), colour, ink), alpha, self.px[i])

        for ch in s:
            if ch != " ":
                hudfont.paint(face, ch, put, x, y, outline)
                x += face.ink_width(ch) + 1
            else:
                x += face.width // 2 + 1

    def paste(self, image, x, y):
        """Draw ``image`` over this one as the renderer blends a quad."""
        w, h, px = image
        for j in range(h):
            for i in range(w):
                if 0 <= x + i < self.w and 0 <= y + j < self.h:
                    at = (y + j) * self.w + x + i
                    self.px[at] = _over(px[j * w + i], 1, self.px[at])

    def image(self):
        return self.w, self.h, self.px


def _metal(x, y, h):
    """The colour of an instrument's rim: light from above."""
    return _blend(RIM_LIGHT, RIM_DARK, min(1.0, max(0.0, y / h)))


def _strip_end(side, w):
    """The strip's continuation into a ``w`` pixel wide image, from its left or right edge to the middle."""
    x0 = -8 if side == "l" else w / 2.0
    return _box(x0, STRIP_TOP, w / 2.0 + 8, STRIP_BOTTOM - STRIP_TOP, 0)


def _tick_colour(t):
    """Colour of the rev counter at ``t`` (0 idle .. 1 red line): green, then amber, then red."""
    if t < 0.55:
        return _blend(GREEN, YELLOW, t / 0.55)
    return _blend(YELLOW, RED, min(1.0, (t - 0.55) / 0.25))


@functools.lru_cache(maxsize=None)
def _rev_dial():
    """The dial without its bars, and per pixel of the ring of bars its (bar number, share of the pixel)."""
    c = Canvas(REV_SIZE, REV_SIZE)
    cx = cy = REV_SIZE / 2.0
    dial = _circle(cx, cy, REV_RADIUS)
    c.fill(lambda x, y: max(_strip_end("r", REV_SIZE)(x, y), -dial(x, y)), GLASS, replace=True)
    c.fill(dial, FACE, replace=True)
    c.ring(dial, 0, 2.5, lambda x, y: _metal(x, y, REV_SIZE))
    c.ring(dial, 2.5, 1, (0, 0, 0, 255))

    start, sweep = 225.0, 270.0  # degrees, clockwise from lower left
    count = REV_SEGMENTS * REV_TICKS
    step = sweep / count
    bars = {}
    for y in range(REV_SIZE):
        for x in range(REV_SIZE):
            dx, dy = x + 0.5 - cx, cy - (y + 0.5)
            r = math.hypot(dx, dy)
            if not 38 < r < 60:
                continue
            a = (start - math.degrees(math.atan2(dy, dx))) % 360.0
            n = min(count - 1, int(a // step))
            if a > sweep + 5:
                continue
            # The bars grow towards the red line.
            inner = 49.0 - 6.0 * n / (count - 1)
            off = abs(a - (n + 0.5) * step) * math.pi / 180.0 * r - (step * math.pi / 180.0 * r / 2 - 0.8)
            share = coverage(max(off, inner - r, r - 56.5))
            if share > 0:
                bars[y * REV_SIZE + x] = (n, share)
    label = "MPH"
    width = sum(SMALL_FACE.ink_width(ch) + 1 for ch in label) - 1
    c.text(SMALL_FACE, label, int(cx - width / 2), 76, LABEL)
    return c, bars


def rev_image(frame):
    """rev<frame+1>.tif: the round tacho dial with segments 0..frame lit.
    The speedo digits and gear are painted over it at run time."""
    dial, bars = _rev_dial()
    c = dial.copy()
    lit = (frame + 1) * REV_TICKS
    for i, (n, share) in bars.items():
        colour = _tick_colour(n / float(REV_SEGMENTS * REV_TICKS - 1))
        c.px[i] = _over(colour if n < lit else _blend(colour, (17, 34, 51, 255), 0.8), share, c.px[i])
    return c.image()


def digit_strip(labels, colour, face, w, h):
    """A vertical strip of w x h cells, one per label, on the dial's own
    background (the cells replace what was painted last frame)."""
    c = Canvas(w, h * len(labels), FACE)
    for n, ch in enumerate(labels):
        c.text(face, ch, (w - face.ink_width(ch)) // 2, n * h + (h - face.height) // 2, colour)
    return c.image()


def speedo_image():
    """SPEEDO.PIX: digits 0-9 (DrawNumberAt takes the cell height as h / 10)."""
    return digit_strip("0123456789", WHITE, SPEEDO_FACE, DIGIT_W, DIGIT_H)


def gears_image():
    """GEARS.PIX: R, N, 1-6 (DoInstruments: cell height = h / 8)."""
    return digit_strip(GEAR_LABELS, YELLOW, GEAR_FACE, GEAR_W, GEAR_H)


def damage_background():
    """greytop5.tif: the diagram's panel with the car's outline; DoDamageScreen copies
    it into the damage texture and paints each unit's part on top."""
    c = Canvas(DAMAGE_W, DAMAGE_H)
    panel = _box(2, 2, 60, 124, 16)
    c.fill(lambda x, y: max(_strip_end("l", DAMAGE_W)(x, y), -panel(x, y)), GLASS, replace=True)
    c.fill(panel, FACE, replace=True)
    c.ring(panel, 0, 2.5, lambda x, y: _metal(x, y, DAMAGE_H))
    c.ring(panel, 2.5, 1, (0, 0, 0, 255))
    # The body: narrower at the nose, then bumpers, bonnet, glass, roof and boot lid.
    body, line, glass = (51, 68, 102, 255), (136, 170, 204, 255), (17, 34, 68, 255)

    def shell(x, y):
        taper = max(0.0, 26 - y) * 0.12 + max(0.0, y - 100) * 0.08
        return _box(17 + taper, 13, 30 - 2 * taper, 102, 7)(x, y)

    c.fill(shell, body)
    c.fill(_polygon([(21, 53), (43, 53), (40, 60), (24, 60)]), glass)     # windscreen
    c.fill(_polygon([(24, 90), (40, 90), (42, 96), (22, 96)]), glass)     # rear window
    c.ring(_box(23, 59, 18, 32, 3), 0, 1, line)                           # roof
    c.ring(shell, 0, 1.2, line)
    c.fill(_box(20, 16, 5, 2, 0.5), YELLOW)
    c.fill(_box(39, 16, 5, 2, 0.5), YELLOW)
    c.fill(_box(19, 111, 6, 2, 0.5), RED)
    c.fill(_box(39, 111, 6, 2, 0.5), RED)
    return c.image()


def _damage_part(name, c, top, colour):
    """Draw part ``name`` in ``colour`` with its cell's top at ``top``. The masked copy puts its pixels in place of the
    car's, so there are no soft edges."""
    w, h = DAMAGE_PARTS[name]
    dark, light = _blend(colour, (0, 0, 0, 255), 0.55), _blend(colour, WHITE, 0.35)

    def rect(x, y, rw, rh, col):
        for j in range(y, y + rh):
            for i in range(x, x + rw):
                c.px[(top + j) * w + i] = col

    if name == "DAMWHEEL":       # a tyre with its tread
        rect(1, 0, w - 2, h, dark)
        rect(0, 1, w, h - 2, dark)
        rect(1, 1, w - 2, h - 2, colour)
        for y in range(3, h - 2, 3):
            rect(1, y, w - 2, 1, dark)
    elif name == "DAMBRAKE":     # a disc on its edge
        rect(0, 0, w, h, colour)
        rect(1, 1, 1, h - 2, light)
    elif name == "DAMENGIN":     # a block with four cylinders
        rect(0, 1, w, h - 2, dark)
        rect(1, 0, w - 2, h, dark)
        rect(1, 1, w - 2, h - 2, colour)
        for x, y in ((3, 3), (8, 3), (3, 8), (8, 8)):
            rect(x, y, 3, 3, dark)
            rect(x + 1, y + 1, 1, 1, light)
    elif name == "DAMSTEER":     # the rack
        rect(0, 1, w, 3, colour)
        rect(6, 0, 4, h, colour)
        rect(7, 1, 2, 3, light)
    else:                        # the gearbox, the prop shaft and the axle's gears
        rect(0, 0, w, 10, colour)
        rect(2, 2, w - 4, 6, dark)
        rect(3, 10, 2, h - 16, colour)
        rect(1, h - 6, w - 2, 6, colour)


def damage_part_image(name):
    """<name>.PIX: 10 pictures of a part; step s (0 = fine .. 4 = wrecked) uses
    picture 2s steadily and alternates with 2s+1 at the unit's flash rate."""
    w, h = DAMAGE_PARTS[name]
    c = Canvas(w, h * 10)
    for s, colour in enumerate(DAMAGE_STEPS):
        _damage_part(name, c, 2 * s * h, colour)
        _damage_part(name, c, (2 * s + 1) * h, colour if s == 0 else _blend(colour, (0, 0, 0, 255), 0.5))
    return c.image()


@functools.lru_cache(maxsize=None)
def timer_panel():
    """The panel behind the race timer, 128x64: the strips with a raised middle, and a dark window for the digits."""
    c = Canvas(128, 64)
    c.fill(lambda x, y: min(_box(-8, STRIP_TOP, 144, STRIP_BOTTOM - STRIP_TOP, 0)(x, y),
                            _polygon([(12, 3), (116, 3), (128, 10), (128, 12), (0, 12), (0, 10)])(x, y)),
           GLASS, replace=True)
    window = _box(2, 7, 124, 39, 7)
    c.fill(window, FACE, replace=True)
    c.ring(window, 0, 1.5, lambda x, y: _metal(x, y - 7, 39))
    return c


def timer_half(side):
    """timerlhs.tif / timerrhs.tif: the two 64x64 halves of the timer's panel."""
    full = timer_panel()
    x0 = 0 if side == "l" else 64
    return 64, 64, [full.px[y * 128 + x0 + x] for y in range(64) for x in range(64)]


def power_bar():
    """powerbar.tif: the 128x16 plate behind one APO meter. Its ends lean like the
    rows of blocks, which DoTestPowerHeadup starts 2 px further left each time."""
    c = Canvas(128, 16)
    c.fill(_polygon([(5, 0), (127, 0), (121, 16), (0, 16)]), FACE, replace=True)
    return c.image()


def apo_icon(kind):
    """iconarmour / iconpower / iconoffense.tif: 16x16 symbols. The masked copy puts them in
    place of the meter's plate, so their soft edges are mixed with its colour here."""
    c = Canvas(16, 16)
    if kind == "armour":  # a shield, its left half in the light
        def shield(x, y):
            return max(abs(x - 7.5) - 6, 1 - y, (abs(x - 7.5) + (y - 15) * 0.9) * 0.74)

        c.fill(shield, (204, 221, 238, 255))
        c.fill(lambda x, y: shield(x, y) + 1.6, lambda x, y: (68, 153, 238, 255) if x < 7.5 else (34, 85, 170, 255))
    elif kind == "power":  # a lightning bolt
        c.fill(lambda x, y: min(_polygon([(8.5, 0), (12.5, 0), (7.5, 9), (2, 9)])(x, y),
                                _polygon([(8, 6.5), (13.5, 6.5), (4, 16)])(x, y)), YELLOW)
    else:  # a burst with a hot core
        def burst(x, y):
            a = math.atan2(y - 8, x - 7.5)
            return math.hypot(x - 7.5, y - 8) - 5.2 - 2.4 * math.cos(8 * a)

        c.fill(burst, RED)
        c.fill(_circle(7.5, 8, 2.6), YELLOW)
    c.px = [TRANSPARENT if p[3] < 64 else _over(p, 1, FACE) for p in c.px]
    return c.image()


APO_BLOCK_W, APO_BLOCK_H = 10, 4


def apo_block(colour):
    """greybloc1 / grnblock1 / litbloc1.tif: one leaning meter block (rows are
    5 px apart in DoTestPowerHeadup, blocks as far as they are wide)."""
    c = Canvas(APO_BLOCK_W, APO_BLOCK_H)
    for y in range(APO_BLOCK_H):
        lean = (APO_BLOCK_H - y) // 2
        for x in range(lean, lean + APO_BLOCK_W - 2):
            c.px[y * APO_BLOCK_W + x] = _blend(colour, WHITE, 0.35) if y == 0 else colour
    return c.image()


def corner_curve():
    """hudcurve1-3.tif: a quarter-round corner of the strips' glass. The game loads it but never draws it."""
    c = Canvas(32, 32)
    c.fill(_circle(0, 0, 30.5), GLASS, replace=True)
    return c.image()


@functools.lru_cache(maxsize=None)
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
        "greybloc1.tif": apo_block((68, 85, 102, 255)),    # a slot that is not there yet
        "grnblock1.tif": apo_block((34, 119, 68, 255)),    # an empty slot
        "litbloc1.tif": apo_block((255, 204, 34, 255)),    # a filled one
    })
    return images


@functools.lru_cache(maxsize=None)
def cockpit_images():
    """The images that a car's cockpit file names (``vehicles.carfile``) and the
    engine paints into the dial and the diagram: ``{stem: (w, h, rgba pixels)}``."""
    images = {"SPEEDO": speedo_image(), "GEARS": gears_image()}
    images.update((name, damage_part_image(name)) for name in DAMAGE_PARTS)
    return images


def checkpoint_digits():
    """CPNUMB.PIX: 10 white digits in 8x8 cells on transparent black, drawn
    onto the map at each checkpoint (InitMap: cell height = h / 10)."""
    c = Canvas(8, 80)
    for n in range(10):
        c.text(SMALL_FACE, str(n), 2, n * 8 + 1, (0, 0, 0, 255))
        c.text(SMALL_FACE, str(n), 1, n * 8, WHITE)
    return c.image()


def smash_dot():
    """SMASHY.PIX: an orange dot marking a smash target on the map."""
    c = Canvas(8, 8)
    for y in range(8):
        for x in range(8):
            d = math.hypot(x - 3.5, y - 3.5)
            if d <= 2.8:
                c.px[y * 8 + x] = (255, 170, 40, 255)
            elif d <= 3.7:
                c.px[y * 8 + x] = (200, 90, 20, 255)
    return c.image()


def font_cell(name, ch, size):
    """The ``size`` x ``size`` RGBA_4444 cell of ``ch`` in the race font ``name`` (``FACES``)."""
    face = FACES[name]
    left = 1
    if name == "BIGYELLOWTIMER":
        # The engine's advance leaves room on both sides: the middle is where digits look evenly spaced.
        left = max(1, ((TIMER_COLON_ADVANCE if ch == ":" else TIMER_ADVANCE) - face.ink_width(ch)) // 2)
    # The tiny letters fill their cell from top to bottom but for one row, and go without the outline above them.
    return hudfont.cell(face, ch, size, left=left, top=0 if name == "TINYFONT" else 1)


def text_width(name, s):
    """Pixels that ``s`` takes in the race font ``name``, as PolyFontTextWidth (font.c) adds them up. The bytes from
    0x80 up change the colour and take none."""
    if name == "BIGYELLOWTIMER":
        return sum(TIMER_COLON_ADVANCE if ch in " :" else TIMER_ADVANCE for ch in s)
    # One pixel of outline on either side of the ink.
    return sum(SPACE_WIDTH[name] if ch == " " else FACES[name].ink_width(ch) + 2 for ch in s if ord(ch) < 0x80)


def oppo_plate():
    """The plate behind the opponent's status, as convex pieces that do not overlap: lists of
    (x, y) on the screen, clockwise. The game draws the plate over the health bar and the car's
    picture, which it would dim, so there are windows around them."""
    x0, y0, w, h = OPPO_PLATE
    x1, y1, cut = x0 + w, y0 + h, OPPO_CUT
    x, y, bw, bh = OPPO_BAR
    windows = [(x - 1, y - 1, x + bw + 1, y + bh + 1)]
    x, y, iw, ih = OPPO_ICON
    windows.append((x, y, x + iw, y + ih))
    pieces = [[(x0, y0), (windows[0][0], y0), (windows[0][0], y1), (x0 + cut, y1), (x0, y1 - cut)]]
    for n, (left, top, right, bottom) in enumerate(windows):
        pieces.append([(left, y0), (right, y0), (right, top), (left, top)])
        pieces.append([(left, bottom), (right, bottom), (right, y1), (left, y1)])
        if n + 1 < len(windows):
            after = windows[n + 1][0]
            pieces.append([(right, y0), (after, y0), (after, y1), (right, y1)])
    left = windows[-1][2]
    pieces.append([(left, y0), (x1 - cut, y0), (x1, y0 + cut), (x1, y1), (left, y1)])
    return pieces


def oppo_plate_mesh():
    """``oppo_plate`` as a BRender model's vertices, in pixels from ``OPPO_ORIGIN`` with y up, and its faces,
    anticlockwise like the engine's own HUD quads."""
    vertices, faces = [], []
    for piece in oppo_plate():
        first = len(vertices)
        vertices += [(x - OPPO_ORIGIN[0], OPPO_ORIGIN[1] - y, 0.0) for x, y in piece]
        faces += [(first, first + i + 1, first + i) for i in range(1, len(piece) - 1)]
    return vertices, faces


def _write(c, name, s, x, y, just, colour):
    """Text in a race font at a slot's place, as DRPixelmapCleverText draws it. ``s`` is a list of (text, colour)
    pairs, or one text in ``colour``."""
    parts = s if isinstance(s, list) else [(s, colour)]
    width = sum(text_width(name, part) for part, _ in parts)
    x -= width if just == "r" else width // 2 if just == "c" else 0
    size = 32 if name.startswith("BIG") else 8 if name == "TINYFONT" else 16
    for part, tint in parts:
        for ch in part:
            if ch != " ":
                cell = font_cell(name, ch, size)
                c.paste((size, size, [(tint[0] * (p & 15) // 15, tint[1] * (p & 15) // 15, tint[2] * (p & 15) // 15,
                                       (p >> 12) * 17) for p in cell]), x, y)
            x += text_width(name, ch)


def screen():
    """The race screen with everything in its place: what the engine puts together from these images."""
    images, parts = hud_images(), cockpit_images()
    blue, orange, yellow = (136, 187, 255), (255, 170, 51), (255, 221, 68)
    c = Canvas(640, 480)
    for y in range(480):  # a sky and a road to see the glass against
        c.px[y * 640:(y + 1) * 640] = [_blend((90, 150, 220, 255), (200, 215, 225, 255), y / 230.0) if y < 230
                                       else _blend((120, 120, 116, 255), (92, 92, 90, 255), (y - 230) / 250.0)] * 640
    for name in ("strip_left", "strip_right"):
        x, y, w, h = PLACES[name]
        c.paste((w, h, [STRIP_COLOUR] * (w * h)), x, y)
    for piece in oppo_plate():
        c.fill(_polygon(piece), STRIP_COLOUR)
    x, y, w, h = OPPO_BAR
    c.fill(_box(x, y, w * 0.72, h, 0), lambda px, py: _blend(RED, GREEN, (px - x) / w))
    c.fill(_box(*OPPO_ICON, 0), (0, 0, 0, 255))

    dial = Canvas(REV_SIZE, REV_SIZE)
    dial.px = list(images["rev8.tif"][2])
    for source, index, x, y, cells in (("SPEEDO", 0, SPEEDO_X, SPEEDO_Y, 10), ("SPEEDO", 8, SPEEDO_X + SPEEDO_PITCH, SPEEDO_Y, 10),
                                       ("SPEEDO", 7, SPEEDO_X + 2 * SPEEDO_PITCH, SPEEDO_Y, 10), ("GEARS", 4, GEAR_X, GEAR_Y, 8)):
        _masked_copy(dial, parts[source], index, cells, x, y)
    c.paste(dial.image(), *PLACES["rev"][:2])
    damage = Canvas(DAMAGE_W, DAMAGE_H)
    damage.px = list(images["greytop5.tif"][2])
    for unit, (x, y, name) in DAMAGE_DIAGRAM.items():
        _masked_copy(damage, parts[name], 2 * {0: 2, 8: 4, 4: 1}.get(unit, 0), 10, x, y)
    c.paste(damage.image(), *PLACES["damage"][:2])
    c.paste(images["timerlhs.tif"], *PLACES["timer_left"][:2])
    c.paste(images["timerrhs.tif"], *PLACES["timer_right"][:2])

    for name, icon, level, slots in (("armour", "iconarmour.tif", 7, 15), ("power", "iconpower.tif", 12, 20),
                                     ("offence", "iconoffense.tif", 3, 10)):
        bar = Canvas(128, 16)
        bar.px = list(images["powerbar.tif"][2])
        _masked_copy(bar, images[icon], 0, 1, 2, 0)
        for n in range(30):
            block = "litbloc1.tif" if n < level else "grnblock1.tif" if n < slots else "greybloc1.tif"
            _masked_copy(bar, images[block], 0, 1, 20 - 2 * (n // 10) + n % 10 * APO_BLOCK_W, n // 10 * 5)
        c.paste(bar.image(), *PLACES[name][:2])

    for slot, name, s, colour in (
            (8, "MEDIUM_HEADUP", [("CP ", blue), ("2", orange), ("/", blue), ("5 ", orange), ("LAP ", blue),
                                  ("1", orange), ("/", blue), ("3", orange)], blue),
            (12, "MEDIUM_HEADUP", [("WASTED ", blue), ("1", orange), ("/", blue), ("6", orange)], blue),
            (1, "MEDIUM_HEADUP", [("12450", orange), (" CREDITS", blue)], blue),
            (2, "MEDIUM_HEADUP", [("37", orange), ("/", blue), ("420", orange), (" KILLS", blue)], blue),
            (7, "BIGYELLOWTIMER", "2:45", yellow),
            (11, "TINYFONT", "+0:30", (160, 204, 255)),
            (4, "BIG_ITALIC", "1500 CREDITS", yellow)):
        x, y, just = HEADUP_SLOTS[slot]
        _write(c, name, s, x, y, just, colour)
    for x, y, s in ((32, 438, "OPPONENT"), (108, 438, "THE FIRE CHIEF"), (32, 454, "HEALTH"), (236, 454, "72%"),
                    (290, 454, "STATE"), (352, 454, "HEADING YOUR WAY")):
        _write(c, "MEDIUM_HEADUP", s, x, y, "l", blue)
    x, y, w, h = MAP_PLACE
    c.fill(_box(x, y, w, h, 0), (70, 130, 60, 255))
    return c


def _masked_copy(c, image, index, cells, x, y):
    """DRPixelmapRectangleMaskedCopy: cell ``index`` of a column of ``cells`` in place of what ``c`` has at (x, y),
    but for the pixels that are 0."""
    w, h, px = image
    h //= cells
    for j in range(h):
        for i in range(w):
            p = px[(index * h + j) * w + i]
            if p != TRANSPARENT and 0 <= x + i < c.w and 0 <= y + j < c.h:
                c.px[(y + j) * c.w + x + i] = p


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


def screen_png(scale=1):
    """PNG bytes of ``screen()``."""
    c = screen()
    return _png(c.w, c.h, [p[:3] for p in c.px], scale)


if __name__ == "__main__":
    import sys

    if len(sys.argv) != 2:
        sys.exit("usage: hud.py <out.png>")
    with open(sys.argv[1], "wb") as f:
        f.write(screen_png(2))
    print("wrote", sys.argv[1])
