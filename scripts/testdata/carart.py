"""Procedural art for the synthetic test cars.

Everything here is drawn from scratch with polygons, gradients and a small
deterministic noise function: no pixel, colour table or shape comes from the
original game's art. ``car_picture_pixels`` is the side view the front end
shows for each car (MenuSetCarImage in interface.c); ``PAINTS`` gives every
synthetic opponent its own livery so the cars can be told apart in the
Change Car and main menus.

The picture is a flat 2D stand-in. A real in-race car needs a 3D model with
crush data, which this generator does not produce; see ``README.md`` in this
directory ("Test car: what exists and what is missing").
"""

import math

# (name, body mid, body light, body dark). Chosen to be easy to tell apart on
# the slate menu backdrop, also after the 8-bit palette quantisation.
PAINTS = {
    "red": ((206, 52, 46), (246, 120, 96), (122, 28, 30)),
    "blue": ((44, 104, 214), (120, 176, 250), (24, 56, 130)),
    "yellow": ((226, 184, 36), (255, 232, 120), (136, 104, 20)),
}

GLASS_TOP = (176, 220, 244)
GLASS_BOTTOM = (60, 98, 132)
TYRE = (20, 20, 24)
OUTLINE_STRENGTH = 0.55


def _clamp(c):
    return tuple(max(0, min(255, int(round(v)))) for v in c)


def _mix(a, b, f):
    """Linear blend of two colours: ``f`` = 0 gives ``a``, 1 gives ``b``."""
    return tuple(x + (y - x) * f for x, y in zip(a, b))


def _noise(x, y, seed=0):
    """Deterministic value in [-1, 1) for pixel (x, y): an integer hash, so
    the output is the same on every platform and every run."""
    h = (x * 374761393 + y * 668265263 + seed * 2147483647) & 0xFFFFFFFF
    h = ((h ^ (h >> 13)) * 1274126177) & 0xFFFFFFFF
    h ^= h >> 16
    return (h & 0xFFFF) / 32768.0 - 1.0


class Art:
    """A ``width`` x ``height`` RGB image with shape painting.

    ``px`` is the row-major list of (r, g, b) tuples. Shapes take either a
    flat colour or a ``shader(x, y) -> (r, g, b)`` callable. ``mask`` records
    which pixels belong to the car's silhouette (body, tyres and lights, not
    the backdrop or shadow), used to draw the outline last.
    """

    def __init__(self, width, height):
        self.width, self.height = width, height
        self.px = [(0, 0, 0)] * (width * height)
        self.mask = [False] * (width * height)

    def _put(self, x, y, colour, alpha=1.0, solid=True):
        if 0 <= x < self.width and 0 <= y < self.height:
            i = y * self.width + x
            self.px[i] = _clamp(_mix(self.px[i], colour, alpha)) if alpha < 1.0 else _clamp(colour)
            if solid:
                self.mask[i] = True

    def gradient(self, top, bottom):
        """Fill the whole image with a vertical gradient."""
        for y in range(self.height):
            c = _clamp(_mix(top, bottom, y / max(1, self.height - 1)))
            self.px[y * self.width:(y + 1) * self.width] = [c] * self.width

    def polygon(self, points, paint, alpha=1.0, solid=True):
        """Fill a simple polygon (even-odd rule). ``paint`` is a colour or a
        shader(x, y) -> colour."""
        ys = [p[1] for p in points]
        n = len(points)
        for y in range(max(0, int(min(ys))), min(self.height, int(max(ys)) + 1)):
            yc = y + 0.5
            xs = []
            for i in range(n):
                (x0, y0), (x1, y1) = points[i], points[(i + 1) % n]
                if (y0 <= yc < y1) or (y1 <= yc < y0):
                    xs.append(x0 + (yc - y0) * (x1 - x0) / (y1 - y0))
            xs.sort()
            for a, b in zip(xs[0::2], xs[1::2]):
                for x in range(int(a + 0.5), int(b + 0.5)):
                    self._put(x, y, paint(x, y) if callable(paint) else paint, alpha, solid)

    def rect(self, x0, y0, x1, y1, paint, alpha=1.0, solid=True):
        self.polygon([(x0, y0), (x1, y0), (x1, y1), (x0, y1)], paint, alpha, solid)

    def ellipse(self, cx, cy, rx, ry, paint, alpha=1.0, solid=True):
        for y in range(max(0, int(cy - ry)), min(self.height, int(cy + ry) + 1)):
            for x in range(max(0, int(cx - rx)), min(self.width, int(cx + rx) + 1)):
                if ((x + 0.5 - cx) / rx) ** 2 + ((y + 0.5 - cy) / ry) ** 2 <= 1.0:
                    self._put(x, y, paint(x, y) if callable(paint) else paint, alpha, solid)

    def line(self, x0, y0, x1, y1, colour, alpha=1.0, solid=True):
        """One-pixel line (DDA)."""
        steps = max(abs(x1 - x0), abs(y1 - y0), 1)
        for s in range(int(steps) + 1):
            f = s / steps
            self._put(int(round(x0 + (x1 - x0) * f)), int(round(y0 + (y1 - y0) * f)), colour, alpha, solid)

    def outline(self, colour, strength):
        """Darken the silhouette's edge pixels: every masked pixel with an
        unmasked 4-neighbour."""
        w, h = self.width, self.height
        edge = []
        for y in range(h):
            for x in range(w):
                if not self.mask[y * w + x]:
                    continue
                for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
                    if not (0 <= nx < w and 0 <= ny < h) or not self.mask[ny * w + nx]:
                        edge.append((x, y))
                        break
        for x, y in edge:
            self._put(x, y, colour, strength)


def _paint_shader(paint, top, bottom, seed):
    """Body shader: light at the roof/shoulder line, dark at the sill, with a
    specular band near the shoulder and a faint grain, like a clear-coated
    sheet-metal texture."""
    mid, light, dark = paint

    def shade(x, y):
        f = (y - top) / max(1.0, bottom - top)
        if f < 0.18:
            c = _mix(light, mid, f / 0.18)
        elif f < 0.62:
            c = mid
        else:
            c = _mix(mid, dark, (f - 0.62) / 0.38)
        # Soft highlight stripe along the shoulder.
        band = max(0.0, 1.0 - abs(f - 0.10) / 0.05)
        c = _mix(c, (255, 255, 255), 0.35 * band)
        g = _noise(x, y, seed) * 4.0
        return (c[0] + g, c[1] + g, c[2] + g)

    return shade


def _glass_shader(top, bottom):
    """Window glass: sky-to-dark gradient with a diagonal reflection streak."""

    def shade(x, y):
        f = (y - top) / max(1.0, bottom - top)
        c = _mix(GLASS_TOP, GLASS_BOTTOM, f)
        streak = ((x + y * 0.8) % 22) / 22.0
        if streak < 0.18:
            c = _mix(c, (255, 255, 255), 0.35)
        return c

    return shade


def _wheel(a, cx, cy):
    """Tyre with a tread ring, a bright rim and five spokes."""
    a.ellipse(cx, cy, 17, 17, (8, 8, 10))                       # arch shadow
    a.ellipse(cx, cy, 15, 15, TYRE)
    a.ellipse(cx, cy, 15, 15, lambda x, y: _mix(TYRE, (52, 52, 58), 0.5 + 0.5 * _noise(x, y, 7)), 0.55)
    a.ellipse(cx, cy, 11, 11, (40, 40, 46))                     # sidewall
    a.ellipse(cx, cy, 9, 9, lambda x, y: _mix((200, 206, 218), (112, 118, 132), (y - cy + 9) / 18.0))
    for k in range(5):
        ang = k * 1.2566370614359172 + 0.3
        dx, dy = 8.0 * math.cos(ang), 8.0 * math.sin(ang)
        a.line(cx, cy, cx + dx, cy + dy, (70, 74, 88))
    a.ellipse(cx, cy, 3, 3, (232, 236, 244))                    # hub
    a.ellipse(cx, cy, 1.2, 1.2, (60, 64, 76))


def car_picture_pixels(width, height, paint="red"):
    """RGB pixels for the car picture: a side view of a three-box saloon in
    the livery ``paint`` (a key of ``PAINTS``): shaded and grained bodywork,
    glass with reflections, door and panel seams, handles, a slatted grille,
    bumpers, lights with a glow, wheel arches and detailed wheels, over a
    soft floor shadow and reflection, with a darkened outline. Drawn for
    192 x 128 (the 3x2 grid of 64x64 tiles); other sizes are not scaled."""
    colours = PAINTS[paint]
    a = Art(width, height)
    a.gradient((50, 60, 86), (20, 26, 40))
    # Floor, with a faint horizon line, and a soft multi-layer shadow.
    a.rect(0, 106, width, height, lambda x, y: _mix((26, 32, 46), (12, 15, 24), (y - 106) / 22.0), solid=False)
    a.line(0, 106, width - 1, 106, (70, 82, 110), 0.6, solid=False)
    for rx, ry, al in ((92, 9, 0.18), (84, 7, 0.22), (74, 5, 0.3)):
        a.ellipse(96, 110, rx, ry, (4, 5, 8), al, solid=False)

    body = _paint_shader(colours, 38, 98, 1)
    # Lower body: nose, flanks and tail; the tail is a little shorter than
    # the nose, with a sloped bonnet and a short boot.
    a.polygon([(10, 98), (10, 74), (16, 68), (58, 64), (150, 64), (172, 66), (182, 74), (184, 84), (184, 98)], body)
    # Cabin: a three-box roofline.
    a.polygon([(56, 65), (72, 39), (118, 39), (146, 65)], body)
    # Sill, darker, and bumpers.
    a.rect(24, 92, 172, 98, lambda x, y: _mix(colours[2], (10, 10, 14), 0.4))
    a.rect(6, 84, 14, 98, (112, 118, 132))                       # rear bumper
    a.rect(180, 86, 190, 98, (112, 118, 132))                    # front bumper
    a.rect(6, 84, 14, 86, (176, 182, 196))
    a.rect(180, 86, 190, 88, (176, 182, 196))

    # Glass: a rear/front window split by the B pillar, and the screen.
    glass = _glass_shader(41, 63)
    a.polygon([(62, 63), (74, 42), (94, 42), (94, 63)], glass)
    a.polygon([(99, 63), (99, 42), (116, 42), (138, 63)], glass)
    a.line(75, 41, 117, 41, (255, 255, 255), 0.4)               # roof highlight

    # Panel seams and door detail. Each seam is a dark line with a light
    # neighbour, which reads as a pressed gap.
    for sx, y0, y1 in ((96, 42, 96), (60, 66, 96), (140, 66, 96)):
        a.line(sx, y0, sx, y1, (30, 14, 16), 0.85)
        a.line(sx + 1, y0, sx + 1, y1, (255, 255, 255), 0.18)
    a.line(60, 96, 140, 96, (30, 14, 16), 0.7)                   # sill seam
    a.rect(84, 72, 92, 74, (232, 236, 244))                      # door handles
    a.rect(106, 72, 114, 74, (232, 236, 244))
    a.line(100, 79, 138, 79, colours[1], 0.5)                    # character line
    a.line(18, 79, 56, 79, colours[1], 0.5)

    # Front: slatted grille and a lit headlight with a glow.
    a.rect(176, 84, 184, 92, (14, 16, 20))
    for gy in (86, 88, 90):
        a.line(176, gy, 183, gy, (96, 102, 116))
    a.ellipse(176, 74, 9, 7, (255, 236, 150), 0.22, solid=False)
    a.rect(170, 70, 180, 78, (255, 240, 170))
    a.rect(170, 70, 180, 72, (255, 255, 235))
    a.rect(170, 77, 180, 78, (170, 140, 70))
    # Rear: red lamp cluster with an amber indicator and a plate.
    a.rect(10, 70, 18, 80, (255, 62, 56))
    a.rect(10, 70, 18, 72, (255, 150, 140))
    a.rect(10, 78, 18, 80, (140, 24, 28))
    a.rect(10, 74, 12, 76, (255, 190, 60))

    # Wheels last so the arch shadow cuts into the body.
    for cx in (50, 142):
        _wheel(a, cx, 98)

    a.outline((6, 8, 14), OUTLINE_STRENGTH)
    return a.px
