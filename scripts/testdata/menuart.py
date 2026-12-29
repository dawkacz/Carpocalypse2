"""The pictures of the front end: backdrops, the panels over them, buttons, sliders, the drivers and the loading screen.

The scenes and the people are photographs from Blender, 24-bit PNGs in ``assets/menu`` (``blender/menu/build.py``). What
is drawn here needs only Python's standard library. Pictures are row-major lists of (r, g, b) or (r, g, b, alpha).
"""
import math
import os
import struct
import zlib

import hudfont

ASSETS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "assets", "menu")
SCREEN = (640, 480)
PORTRAIT = (64, 64)
TITLE = "CARPOCALYPSE 2"
AMBER = (255, 176, 40)
# 4x4 ordered-dither thresholds (0..15): they break up the bands that a sky gets in 16-bit colours.
_BAYER4 = (0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5)


def read_png(path):
    """(width, height, [(r, g, b)]) of a 24-bit PNG."""
    with open(path, "rb") as f:
        data = f.read()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("%s is not a PNG" % path)
    at, idat, head = 8, [], None
    while at < len(data):
        size, tag = struct.unpack(">I4s", data[at:at + 8])
        if tag == b"IHDR":
            head = struct.unpack(">IIBBBBB", data[at + 8:at + 8 + size])
        elif tag == b"IDAT":
            idat.append(data[at + 8:at + 8 + size])
        at += size + 12
    width, height, depth, kind, _, _, interlace = head
    if (depth, kind, interlace) != (8, 2, 0):
        raise ValueError("%s: only plain 24-bit PNGs are supported" % path)
    raw, stride = zlib.decompress(b"".join(idat)), 3 * width
    out, above = [], bytes(stride)
    for y in range(height):
        how = raw[y * (stride + 1)]
        row = bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        if how == 1:
            for i in range(3, stride):
                row[i] = (row[i] + row[i - 3]) & 255
        elif how == 2:
            row = bytearray((a + b) & 255 for a, b in zip(row, above))
        elif how == 3:
            for i in range(stride):
                row[i] = (row[i] + ((row[i - 3] if i > 2 else 0) + above[i]) // 2) & 255
        elif how == 4:
            for i in range(stride):
                a, b, c = (row[i - 3], above[i], above[i - 3]) if i > 2 else (0, above[i], 0)
                pa, pb, pc = abs(b - c), abs(a - c), abs(a + b - 2 * c)
                row[i] = (row[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        above = row
        out += zip(row[0::3], row[1::3], row[2::3])
    return width, height, out


def photograph(name, size=SCREEN):
    """The pixels of ``assets/menu/<name>.png``, which has to be ``size`` large."""
    width, height, px = read_png(os.path.join(ASSETS, name + ".png"))
    if (width, height) != size:
        raise ValueError("%s.png is %d x %d" % (name, width, height))
    return px


def dithered(px, width):
    """``px`` in the colours that RGB565 has, with an ordered pattern in place of the steps between them."""
    def level(v, bits, d):
        top = (1 << bits) - 1
        return min(top, int(v * top / 255 + d)) * 255 // top
    out = []
    for i, (r, g, b) in enumerate(px):
        d = (_BAYER4[(i // width % 4) * 4 + i % width % 4] + 0.5) / 16
        out.append((level(r, 5, d), level(g, 6, d), level(b, 5, d)))
    return out


def _mix(a, b, t):
    return tuple(int(p + (q - p) * t + 0.5) for p, q in zip(a, b))


def _logo_letters(face, gap=3):
    """(letter, x) of the title from x = 0, and its width without the outline."""
    lean, x, out = math.ceil(face.slant * face.height), 0, []
    for n, ch in enumerate(TITLE):
        if ch != " ":
            out.append((ch, x))
        x += face.width // 2 if ch == " " else face.ink_width(ch) - lean + gap
        if TITLE[n:n + 2] == "LY":      # both leave room between them
            x -= face.width // 4
    return out, x - gap + lean


def logo_width(face):
    """Pixels from the first letter of the title to the last, without its outline."""
    return _logo_letters(face)[1]


def draw_logo(px, width, left, top, face):
    """The title in slanted letters, from yellow down to red, on a black edge that is thicker towards the lower right."""
    edge = max(2, face.stroke // 3)
    stops = ((255, 236, 130), AMBER, (232, 60, 24))
    letters = [(ch, left + x) for ch, x in _logo_letters(face)[0]]
    height = len(px) // width
    for shade in (True, False):         # all edges first, so that none lies on the letter before
        for ch, x in letters:
            distance = face.distance(ch)
            for j in range(-edge - 1, face.height + 2 * edge + 2):
                for i in range(-edge - 1, face.ink_width(ch) + 2 * edge + 2):
                    if not (0 <= x + i < width and 0 <= top + j < height):
                        continue
                    at = (top + j) * width + x + i
                    if shade:
                        a = max(hudfont.coverage(min(distance(i + 0.5 - k, j + 0.5 - k) for k in range(edge + 1)) - edge), 0.0)
                        px[at] = _mix(px[at], (12, 4, 8), a)
                    else:
                        t = 2 * min(1.0, max(0.0, j / (face.height - 1)))
                        colour = _mix(stops[0], stops[1], t) if t < 1 else _mix(stops[1], stops[2], t - 1)
                        px[at] = _mix(px[at], colour, hudfont.coverage(distance(i + 0.5, j + 0.5)))


def draw_text(px, width, text, left, top, face, colour):
    """A line of outlined letters."""
    for ch in text:
        if ch == " ":
            left += face.width // 2
            continue

        def put(x, y, ink, alpha):
            at = y * width + x
            px[at] = _mix(px[at], tuple(int(q * ink) for q in colour), alpha)
        hudfont.paint(face, ch, put, left, top)
        left += face.ink_width(ch) + 2


SMALL_LOGO = hudfont.Face(20, 32, 6, 7, slant=0.18)
LARGE_LOGO = hudfont.Face(38, 62, 11, 13, slant=0.18)
CAPTION = hudfont.Face(12, 18, 3, 4)


def backdrop(name, frames=()):
    """The pixels of the backdrop ``name`` (``menus.STREET`` and the others, without the extension), with dark ``frames``
    (x, y, width, height) for pictures."""
    px = photograph({"STREET": "street", "DUSK": "chase", "GARAGE": "garage", "SHOWROOM": "garage", "GALLERY": "garage"}[name])
    for x0, y0, w, h in frames:
        for y in range(y0, y0 + h):
            for x in range(x0, x0 + w):
                edge = x in (x0, x0 + w - 1) or y in (y0, y0 + h - 1)
                px[y * SCREEN[0] + x] = (190, 120, 60) if edge else (6, 6, 9)
    if name == "DUSK":
        draw_logo(px, SCREEN[0], 20, 36, SMALL_LOGO)
    return dithered(px, SCREEN[0])


def loading_screen():
    """The whole field comes down the street, with the title in the sky and LOADING at the bottom."""
    width, height = SCREEN
    px = photograph("loading")
    draw_logo(px, width, (width - logo_width(LARGE_LOGO)) // 2, 34, LARGE_LOGO)
    for y in range(height - 46, height):
        for x in range(width):
            px[y * width + x] = _mix(px[y * width + x], (0, 0, 0), 0.62)
    for x in range(width):
        px[(height - 46) * width + x] = AMBER
    draw_text(px, width, "LOADING", 24, height - 33, CAPTION, (255, 224, 150))
    return dithered(px, width)


def portrait(name):
    """The 64 x 64 picture of a driver: an abbreviation of ``vehicles/specs.py``, FRANK or ANNIE."""
    return photograph(name.lower(), PORTRAIT)


def lifted(px):
    """Pixels with more light, contrast and colour. The menus show pictures half transparent over a dark frame, which
    takes half of each."""
    out = []
    for r, g, b in px:
        grey = (r + g + b) / 3
        out.append(tuple(int(min(255, max(0, 1.75 * (grey + 1.25 * (q - grey) - 18)))) for q in (r, g, b)))
    return out


# --- buttons, arrows, sliders ------------------------------------------------

def cut_box(width, height, cut):
    """(x, y) -> how far inside a box is whose upper left and lower right corners are cut off, in pixels."""
    def at(x, y):
        return min(x, y, width - x, height - y, (x + y - cut) / math.sqrt(2), (width + height - x - y - cut) / math.sqrt(2))
    return at


def _sampled(width, height, colour_at):
    """A picture from ``colour_at(x, y)`` -> (r, g, b, alpha 0 to 1)."""
    out = []
    for y in range(height):
        for x in range(width):
            *rgb, alpha = colour_at(x + 0.5, y + 0.5)
            out.append(tuple(int(min(255, max(0, q)) + 0.5) for q in rgb) + (int(255 * min(1, max(0, alpha)) + 0.5),))
    return out


def button_pixels(width=128, height=32):
    """A red plate with cut corners, a light edge and an amber stripe at its left."""
    inside = cut_box(width, height, 9)

    def at(x, y):
        d = inside(x, y)
        colour = _mix((214, 62, 30), (112, 20, 16), y / height)
        if d < 1.5:
            colour = _mix(colour, (255, 170, 110), 0.7)
        elif x < 6:
            colour = AMBER
        return colour + (hudfont.coverage(-d),)
    return _sampled(width, height, at)


def arrow_pixels(name, width, height):
    """A plain triangle: MPREV and MNEXT point sideways, MUP and MDOWN up and down."""
    sideways = name in ("MPREV", "MNEXT")
    far, half = (width, height / 2) if sideways else (height, width / 2)

    def at(x, y):
        along, across = (x, abs(y - half)) if sideways else (y, abs(x - half))
        if name in ("MNEXT", "MDOWN"):
            along = far - along
        slope = (half - 2) / (far - 4)
        d = min(far - 2 - along, ((along - 2) * slope - across) / math.hypot(1, slope))
        ink = hudfont.coverage(-d + 1.5)
        return _mix((20, 6, 4), (255, 200, 90), ink) + (hudfont.coverage(-d - 0.5),)
    return _sampled(width, height, at)


def slider_pixels(name, width=8, height=16):
    """8 x 16 pixels that repeat along a slider, 12 rows of which show: MTRACK is the groove, MFILL the part that is
    filled, MKNOB the handle at its end."""
    def at(x, y):
        if name == "MKNOB":
            return _mix((255, 255, 255), (190, 196, 210), y / 12) + (1.0,)
        if not 3 < y < 9:
            return 0, 0, 0, 0.0
        if name == "MFILL":
            return _mix((255, 210, 90), (240, 120, 20), (y - 3) / 6) + (1.0,)
        return 96, 104, 124, 1.0
    return _sampled(width, height, at)


def image_pixels(name, size):
    """The picture of one of ``menus.IMAGES``."""
    if name == "MBUTTON":
        return button_pixels(*size)
    if name in ("MTRACK", "MFILL", "MKNOB"):
        return slider_pixels(name, *size)
    return arrow_pixels(name, *size)


def cursor_pixels(name, size=16):
    """The mouse pointer, two lines across the screen and a square where they meet (AllocateCursorActors, graphics2.c):
    mse_line is stretched over a line, faint at both edges, mse_cros is the square."""
    def at(x, y):
        if name == "mse_line":
            return AMBER + (0.75 * max(0.0, 1 - abs(y - size / 2) / (size / 2)) ** 1.5,)
        r = math.hypot(x - size / 2, y - size / 2)
        return (255, 236, 180) + (max(hudfont.coverage(abs(r - 6) - 1.2), hudfont.coverage(r - 2)),)
    return _sampled(size, size, at)


# --- panels ------------------------------------------------------------------

PANEL_CUT = 14       # how much the upper left and the lower right corner lose
PANELS_PER_MODEL = 5
# Where the panels are that a menu does not need: beside the screen, from where they slide in. Not in one place: BRender
# makes one vertex of those that are at the same point.
PARKED = [(700 + 80 * n, 200, 60, 60) for n in range(PANELS_PER_MODEL)]


def panel_model(rects):
    """(vertices, faces) of ``PANELS_PER_MODEL`` panels, (x, y, width, height) on the screen.

    The game moves each vertex of one menu's model to the same vertex of the next one's (MorphBlob), so all models
    have the same faces. LoadMenuModels (interface.c) puts them at (300, 250) and makes them 1.25 times as large.
    """
    if len(rects) > PANELS_PER_MODEL:
        raise ValueError("a model has only %d panels" % PANELS_PER_MODEL)
    verts, faces = [], []
    for x, y, w, h in list(rects) + PARKED[len(rects):]:
        n, c = len(verts), min(PANEL_CUT, h // 3)
        # Counter-clockwise as one sees them.
        shape = [(x, y + c), (x, y + h), (x + w - c, y + h), (x + w, y + h - c), (x + w, y), (x + c, y)]
        verts += [((px - 300) / 1.25, (250 - py) / 1.25, 0.0) for px, py in shape]
        faces += [(n, n + k, n + k + 1) for k in range(1, 5)]
    return verts, faces
