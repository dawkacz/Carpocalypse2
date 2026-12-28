"""The lettering of the race screen, drawn from strokes for the synthetic test data.

The 5x7 bitmap font of ``glyphs.py`` is fine for menus, but three times its size it is a heap of blocks. The letters
here are lines: each one is a few polylines in a box of its own, with cut-off corners, so one drawing serves every size
and slant with soft edges. Coordinates run from 0 to 1 across the box and from 0 to 1 down it, measured between the
middles of the outermost strokes, so a letter fills its box exactly.
"""
import math

import glyphs

# Corners marked with C are cut off at 45 degrees.
C = True

_O = [(0, 0, C), (1, 0, C), (1, 1, C), (0, 1, C), (0, 0, C)]
_P = [(0, 1), (0, 0), (1, 0, C), (1, .5, C), (0, .5)]

# character: (width of its box relative to the font's, polylines). A polyline of one point is a square dot.
STROKES = {
    "A": (1, [[(0, 1), (0, 0, C), (1, 0, C), (1, 1)], [(0, .5), (1, .5)]]),
    "B": (1, [[(0, .5), (0, 0), (1, 0, C), (1, .5, C), (0, .5)], [(0, .5), (1, .5, C), (1, 1, C), (0, 1), (0, .5)]]),
    "C": (1, [[(1, .2), (1, 0, C), (0, 0, C), (0, 1, C), (1, 1, C), (1, .8)]]),
    "D": (1, [[(0, 0), (1, 0, C), (1, 1, C), (0, 1), (0, 0)]]),
    "E": (1, [[(1, 0), (0, 0), (0, 1), (1, 1)], [(0, .5), (.75, .5)]]),
    "F": (1, [[(1, 0), (0, 0), (0, 1)], [(0, .5), (.75, .5)]]),
    "G": (1, [[(1, .2), (1, 0, C), (0, 0, C), (0, 1, C), (1, 1, C), (1, .5), (.6, .5)]]),
    "H": (1, [[(0, 0), (0, 1)], [(1, 0), (1, 1)], [(0, .5), (1, .5)]]),
    "I": (0, [[(0, 0), (0, 1)]]),
    "J": (1, [[(1, 0), (1, 1, C), (0, 1, C), (0, .75)]]),
    "K": (1, [[(0, 0), (0, 1)], [(1, 0), (.1, .5), (1, 1)]]),
    "L": (1, [[(0, 0), (0, 1), (1, 1)]]),
    "M": (1.5, [[(0, 1), (0, 0), (.5, .55), (1, 0), (1, 1)]]),
    "N": (1.25, [[(0, 1), (0, 0), (1, 1), (1, 0)]]),
    "O": (1, [_O]),
    "P": (1, [_P]),
    "Q": (1, [_O, [(.5, .7), (1, 1)]]),
    "R": (1, [_P, [(.35, .5), (1, 1)]]),
    "S": (1, [[(1, .2), (1, 0, C), (0, 0, C), (0, .5, C), (1, .5, C), (1, 1, C), (0, 1, C), (0, .8)]]),
    "T": (1, [[(0, 0), (1, 0)], [(.5, 0), (.5, 1)]]),
    "U": (1, [[(0, 0), (0, 1, C), (1, 1, C), (1, 0)]]),
    "V": (1, [[(0, 0), (.5, 1), (1, 0)]]),
    "W": (1.5, [[(0, 0), (0, 1), (.5, .45), (1, 1), (1, 0)]]),
    "X": (1, [[(0, 0), (1, 1)], [(1, 0), (0, 1)]]),
    "Y": (1, [[(0, 0), (.5, .5), (1, 0)], [(.5, .5), (.5, 1)]]),
    "Z": (1, [[(0, 0), (1, 0), (0, 1), (1, 1)]]),
    # Digits are all as wide as each other, so that a running counter does not wobble.
    "0": (1, [_O]),
    "1": (1, [[(.1, .2), (.5, 0), (.5, 1)]]),
    "2": (1, [[(0, .2), (0, 0, C), (1, 0, C), (1, .5, C), (0, .5, C), (0, 1), (1, 1)]]),
    "3": (1, [[(0, .2), (0, 0, C), (1, 0, C), (1, .5, C), (.3, .5)],
              [(.3, .5), (1, .5, C), (1, 1, C), (0, 1, C), (0, .8)]]),
    "4": (1, [[(0, 0), (0, .6), (1, .6)], [(1, 0), (1, 1)]]),
    "5": (1, [[(1, 0), (0, 0), (0, .5), (1, .5, C), (1, 1, C), (0, 1, C), (0, .8)]]),
    "6": (1, [[(1, .2), (1, 0, C), (0, 0, C), (0, 1, C), (1, 1, C), (1, .5, C), (0, .5)]]),
    "7": (1, [[(0, 0), (1, 0), (1, .15), (.35, 1)]]),
    "8": (1, [[(0, 0, C), (1, 0, C), (1, .5, C), (0, .5, C), (0, 0, C)],
              [(0, .5, C), (1, .5, C), (1, 1, C), (0, 1, C), (0, .5, C)]]),
    "9": (1, [[(0, .8), (0, 1, C), (1, 1, C), (1, 0, C), (0, 0, C), (0, .5, C), (1, .5)]]),
    "!": (0, [[(0, 0), (0, .65)], [(0, 1)]]),
    '"': (.6, [[(0, 0), (0, .2)], [(1, 0), (1, .2)]]),
    "#": (1.5, [[(.3, 0), (.3, 1)], [(.7, 0), (.7, 1)], [(0, .3), (1, .3)], [(0, .7), (1, .7)]]),
    "$": (1, [[(1, .2), (1, .1), (0, .1), (0, .5), (1, .5), (1, .9), (0, .9), (0, .8)], [(.5, 0), (.5, 1)]]),
    "%": (1.5, [[(0, 0), (0, .2)], [(1, .8), (1, 1)], [(.85, 0), (.15, 1)]]),
    "&": (1.5, [[(1, 1), (.1, .25), (.1, 0, C), (.65, 0, C), (.65, .25), (0, .6), (0, 1, C), (.65, 1, C), (1, .55)]]),
    "'": (0, [[(0, 0), (0, .2)]]),
    "(": (.3, [[(1, 0), (0, .2), (0, .8), (1, 1)]]),
    ")": (.3, [[(0, 0), (1, .2), (1, .8), (0, 1)]]),
    "*": (1, [[(0, .2), (1, .6)], [(1, .2), (0, .6)], [(.5, .1), (.5, .7)]]),
    "+": (1, [[(0, .5), (1, .5)], [(.5, .25), (.5, .75)]]),
    ",": (0, [[(0, .9), (0, 1)]]),
    "-": (.75, [[(0, .5), (1, .5)]]),
    ".": (0, [[(0, 1)]]),
    "/": (.75, [[(1, 0), (0, 1)]]),
    ":": (0, [[(0, .27)], [(0, .77)]]),
    ";": (0, [[(0, .27)], [(0, .77), (0, 1)]]),
    "<": (.75, [[(1, .15), (0, .5), (1, .85)]]),
    "=": (1, [[(0, .33), (1, .33)], [(0, .67), (1, .67)]]),
    ">": (.75, [[(0, .15), (1, .5), (0, .85)]]),
    "?": (1, [[(0, .2), (0, 0, C), (1, 0, C), (1, .5, C), (.5, .5), (.5, .65)], [(.5, 1)]]),
    "@": (1.5, [[(.7, .7), (.3, .7), (.3, .3), (.7, .3), (.7, .7), (1, .7), (1, 0, C), (0, 0, C), (0, 1, C), (1, 1)]]),
    "_": (1, [[(0, 1), (1, 1)]]),
}
# Small letters look like capitals, as in glyphs.py.
STROKES.update({ch.lower(): strokes for ch, strokes in STROKES.items()})


class Face:
    """One size of the lettering, in pixels: ``width`` and ``height`` of a normal letter's box, ``stroke``, the width of
    its lines, ``cut``, how much a cut corner loses, and ``slant``, how far the top leans to the right per pixel."""

    def __init__(self, width, height, stroke, cut, slant=0.0):
        self.width, self.height, self.stroke, self.cut, self.slant = width, height, stroke, cut, slant

    def ink_width(self, ch):
        """Pixels that ``ch`` takes from left to right, its slant included."""
        # Whole steps of two pixels, so that a stroke in the middle of the box sits on whole pixels too.
        across = 2 * int(round(STROKES[ch][0] * (self.width - self.stroke) / 2.0))
        return across + self.stroke + int(math.ceil(self.slant * self.height))

    def _segments(self, ch):
        """The strokes of ``ch`` as (x, y, unit x, unit y, half length, reach past the ends) in pixels."""
        half = self.stroke / 2.0
        across = self.ink_width(ch) - self.stroke - int(math.ceil(self.slant * self.height))
        down = self.height - self.stroke
        for line in STROKES[ch][1]:
            pts = [(half + p[0] * across, half + p[1] * down, len(p) > 2) for p in line]
            closed = len(pts) > 1 and pts[0][:2] == pts[-1][:2]
            path = []  # (x, y, reach): how far a stroke runs on past this point
            for i, (x, y, is_cut) in enumerate(pts):
                if not is_cut:
                    path.append((x, y, half))
                    continue
                before = pts[-2] if closed and i == 0 else pts[i - 1]
                after = pts[1] if closed and i == len(pts) - 1 else pts[i + 1]
                for other in (before, after):
                    d = math.hypot(other[0] - x, other[1] - y)
                    cut = min(self.cut, d / 2)
                    path.append((x + (other[0] - x) * cut / d, y + (other[1] - y) * cut / d,
                                 half * math.tan(math.pi / 8)))
            if len(path) == 1:
                # A dot between two rows would be a blur in the small fonts.
                yield path[0][0], half + round(path[0][1] - half), 1.0, 0.0, 0.0, half, half
            for (x0, y0, r0), (x1, y1, r1) in zip(path, path[1:]):
                d = math.hypot(x1 - x0, y1 - y0)
                if d > 1e-6:
                    yield x0, y0, (x1 - x0) / d, (y1 - y0) / d, d, r0, r1

    def distance(self, ch):
        """A function (x, y) -> pixels from the edge of ``ch``'s ink, negative inside, for a box that starts at 0, 0."""
        segments = list(self._segments(ch))
        half, width, height = self.stroke / 2.0, self.ink_width(ch), self.height
        lean = int(math.ceil(self.slant * height))

        def at(x, y):
            x -= self.slant * (height - y)
            best = 1e9
            for x0, y0, ux, uy, length, r0, r1 in segments:
                dx, dy = x - x0, y - y0
                along, off = dx * ux + dy * uy, abs(dx * uy - dy * ux) - half
                past = max(-r0 - along, along - length - r1)
                best = min(best, math.hypot(off, past) if off > 0 and past > 0 else max(off, past))
            # The box cuts the ends of sloping strokes level.
            return max(best, -x, x - (width - lean), -y, y - height)

        return at


def coverage(distance):
    """How much of a pixel lies inside an edge ``distance`` pixels from its middle, 0 to 1."""
    return min(1.0, max(0.0, 0.5 - distance))


def paint(face, ch, put, left, top, outline=1.0):
    """Draw ``ch`` with its box at (left, top): ``put(x, y, ink, alpha)`` for each pixel that it touches, both 0 to 1.
    ``ink`` is how much of the letter's colour the pixel shows against its black outline, ``outline`` pixels wide."""
    distance = face.distance(ch)
    reach = int(math.ceil(outline))
    for y in range(-reach, face.height + reach):
        for x in range(-reach, face.ink_width(ch) + reach):
            d = distance(x + 0.5, y + 0.5)
            ink = coverage(d)
            alpha = ink + (1 - ink) * coverage(d - outline)
            if alpha > 0.2:
                put(left + x, top + y, ink / alpha, alpha)


def cell(face, ch, size, left=1, top=1):
    """``ch`` in a ``size`` x ``size`` RGBA_4444 cell of a polygon font: white ink, which the engine tints, with a black
    outline, and 0 elsewhere. The outline may run off the cell's edge, the ink not."""
    out = [0] * (size * size)

    def put(x, y, ink, alpha):
        if not (0 <= x < size and 0 <= y < size):
            if ink > 0:
                raise ValueError("%r does not fit a cell of %d" % (ch, size))
            return
        out[y * size + x] = int(round(alpha * 15)) << 12 | int(round(ink * 15)) * 0x111

    paint(face, ch, put, left, top)
    return out


# The characters of the polygon fonts: the same as the menus have.
CHARACTERS = [chr(code) for code in sorted(glyphs.glyph_table()) if chr(code) in STROKES]
