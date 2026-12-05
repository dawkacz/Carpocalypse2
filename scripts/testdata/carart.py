"""Procedural art for the synthetic test cars.

Everything here is drawn from scratch with polygons, gradients and a small
deterministic noise function: no pixel, colour table or shape comes from the
original game's art.

``car_picture_pixels`` is the side view the front end shows for each car
(MenuSetCarImage in interface.c). There are five vehicle styles in ``STYLES``
(a coupe, a hatchback, a pickup, an off-roader and a lorry). Each is a
two-door body with one long door, a different nose from its tail, and a
livery in ``PAINTS``, so the cars can be told apart in the Change Car and
main menus.

The same drawing code can also show a crash: ``damage="ajar"`` swings the door
open and ``damage="detached"`` removes it, drops it on the ground and exposes
the interior (seat, steering wheel, dash) through the empty doorway. The game
only ever shows the intact picture; the crashed states are previews of what a
real car model with door flaps should look like (``python3 carart.py out.png``
writes a contact sheet). The pictures are flat 2D menu stand-ins. In-race, car, pickup and off-road
stems also have bonnet, trunk or tailgate and side-door actors
(``vehicles/parts.py``). The lorry's cargo box and barn doors are separate
actors (``vehicles/lorry_cargo.py``).
``TESTCAR``'s menu picture is still the flat box drawing. See ``README.md``
("Test vehicles: menu art and crush").
"""

import math

# (name, body mid, body light, body dark). Chosen to be easy to tell apart on
# the slate menu backdrop, also after the 8-bit palette quantisation.
PAINTS = {
    "red": ((206, 52, 46), (246, 120, 96), (122, 28, 30)),
    "blue": ((44, 104, 214), (120, 176, 250), (24, 56, 130)),
    "yellow": ((226, 184, 36), (255, 232, 120), (136, 104, 20)),
    # Match the orange OFFROAD and purple LORRY body colours in VEHICLES.
    "orange": ((230, 120, 28), (255, 178, 78), (140, 60, 16)),
    "purple": ((142, 92, 217), (190, 150, 250), (70, 40, 120)),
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
        # When not None, a per-pixel permission list: drawing outside it is
        # ignored. Used to keep the interior inside the door opening.
        self.clip = None

    def _put(self, x, y, colour, alpha=1.0, solid=True):
        if 0 <= x < self.width and 0 <= y < self.height:
            i = y * self.width + x
            if self.clip is not None and not self.clip[i]:
                return
            self.px[i] = _clamp(_mix(self.px[i], colour, alpha)) if alpha < 1.0 else _clamp(colour)
            if solid:
                self.mask[i] = True

    def gradient(self, top, bottom):
        """Fill the whole image with a vertical gradient."""
        for y in range(self.height):
            c = _clamp(_mix(top, bottom, y / max(1, self.height - 1)))
            self.px[y * self.width:(y + 1) * self.width] = [c] * self.width

    def region(self, *polygons):
        """Per-pixel boolean list covering the union of ``polygons`` (the
        same even-odd rasterisation as ``polygon``), for ``clip``."""
        saved = (self.px, self.mask, self.clip)
        self.px, self.mask, self.clip = list(self.px), [False] * len(self.mask), None
        for p in polygons:
            self.polygon(p, (0, 0, 0))
        out = self.mask
        self.px, self.mask, self.clip = saved
        return out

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


def _wheel(a, cx, cy, r=15):
    """Tyre of radius ``r`` with a tread ring, a bright rim and five spokes."""
    k = r / 15.0
    a.ellipse(cx, cy, r + 2, r + 2, (8, 8, 10))                 # arch shadow
    a.ellipse(cx, cy, r, r, TYRE)
    a.ellipse(cx, cy, r, r, lambda x, y: _mix(TYRE, (52, 52, 58), 0.5 + 0.5 * _noise(x, y, 7)), 0.55)
    a.ellipse(cx, cy, 11 * k, 11 * k, (40, 40, 46))             # sidewall
    a.ellipse(cx, cy, 9 * k, 9 * k, lambda x, y: _mix((200, 206, 218), (112, 118, 132), (y - cy + 9) / 18.0))
    for n in range(5):
        ang = n * 1.2566370614359172 + 0.3
        dx, dy = 8.0 * k * math.cos(ang), 8.0 * k * math.sin(ang)
        a.line(cx, cy, cx + dx, cy + dy, (70, 74, 88))
    a.ellipse(cx, cy, 3, 3, (232, 236, 244))                    # hub
    a.ellipse(cx, cy, 1.2, 1.2, (60, 64, 76))


SILL = (112, 118, 132)
SILL_HI = (176, 182, 196)
CHROME = (214, 220, 232)
SEAM = (30, 14, 16)
CABIN_DARK = (34, 36, 44)
CABIN_FLOOR = (14, 15, 20)
SEAT = (74, 78, 92)
DOOR_DAMAGE_STATES = ("intact", "ajar", "detached")


def _fx_coupe(a, c):
    """Coupe ends. Front: low, long and pointed, with a slim wedge headlight,
    a low intake and a splitter. Rear: a high ducktail with a spoiler on struts,
    a horizontal lamp bar, a twin exhaust and a dark diffuser."""
    a.ellipse(174, 74, 10, 6, (255, 236, 150), 0.2, solid=False)
    a.polygon([(165, 69), (181, 75), (167, 78)], (255, 240, 170))
    a.line(166, 70, 180, 75, (255, 255, 235))
    a.rect(176, 85, 187, 93, (14, 16, 20))
    for gy in (87, 89, 91):
        a.line(177, gy, 186, gy, (96, 102, 116))
    a.rect(168, 96, 190, 98, (40, 42, 50))                      # splitter
    a.line(108, 69, 140, 70, c[2], 0.8)                         # bonnet vent
    a.line(108, 71, 138, 72, c[1], 0.4)
    a.polygon([(4, 60), (34, 58), (35, 61), (9, 65)], c[2])     # spoiler blade
    a.line(5, 60, 33, 58, c[1], 0.7)
    a.rect(12, 62, 14, 66, (30, 30, 36))                        # struts
    a.rect(26, 60, 28, 64, (30, 30, 36))
    a.rect(8, 67, 14, 73, (255, 62, 56))                        # lamp bar
    a.rect(8, 67, 14, 68, (255, 150, 140))
    a.rect(8, 71, 14, 73, (140, 24, 28))
    a.rect(6, 88, 14, 98, (30, 32, 38))                         # diffuser
    for gx in (7, 9, 11):
        a.line(gx, 90, gx, 97, (70, 74, 86))
    a.ellipse(6, 93, 2.5, 2.5, CHROME)
    a.ellipse(6, 93, 1.2, 1.2, (20, 20, 24))
    a.ellipse(50, 76, 4, 4, c[2], 0.9)                          # fuel flap
    a.ellipse(50, 76, 3, 3, c[0], 0.9)


def _fx_hatchback(a, c):
    """Hatchback ends. Front: short, blunt, with a round headlight and a small
    low grille. Rear: a near-vertical hatch under a roof spoiler, a tall
    vertical lamp and a plain black bumper."""
    a.ellipse(177, 73, 11, 9, (255, 236, 150), 0.2, solid=False)
    a.ellipse(177, 73, 6, 6, (255, 240, 170))
    a.ellipse(177, 73, 3, 3, (255, 255, 240))
    a.ellipse(177, 73, 6, 6, (170, 140, 70), 0.3)
    a.rect(181, 83, 187, 91, (14, 16, 20))
    a.line(181, 87, 186, 87, (96, 102, 116))
    a.rect(172, 94, 189, 98, (30, 32, 38))
    a.polygon([(18, 37), (36, 38), (34, 41), (22, 42)], c[2])   # roof spoiler
    a.line(19, 37, 35, 38, c[1], 0.6)
    a.rect(8, 68, 13, 84, (255, 62, 56))                        # tall lamp
    a.rect(8, 68, 13, 70, (255, 150, 140))
    a.rect(8, 80, 13, 84, (140, 24, 28))
    a.rect(8, 74, 10, 77, (255, 190, 60))
    a.rect(5, 86, 15, 98, (22, 24, 30))                         # rear bumper
    a.rect(5, 86, 15, 88, (70, 74, 86))
    a.line(14, 66, 26, 44, c[2], 0.8)                           # hatch edge


def _fx_pickup(a, c):
    """Pickup ends. Front: tall and square, with a slatted grille, round
    headlight and a chrome bull bar. Rear: an open load bed with a dark inner
    wall, a tailgate, a vertical lamp and a chrome step bumper."""
    a.ellipse(176, 72, 9, 8, (255, 236, 150), 0.2, solid=False)
    a.ellipse(176, 72, 5, 5, (255, 240, 170))
    a.ellipse(176, 72, 2.5, 2.5, (255, 255, 240))
    a.rect(178, 77, 187, 92, (14, 16, 20))
    for gy in (79, 82, 85, 88, 91):
        a.line(178, gy, 186, gy, CHROME)
    a.rect(184, 74, 188, 96, (150, 156, 170))                   # bull bar
    a.rect(184, 74, 185, 96, CHROME)
    a.rect(170, 94, 190, 98, SILL)
    a.polygon([(10, 60), (68, 60), (70, 64), (8, 64)], (30, 30, 34))   # bed wall
    a.line(10, 60, 68, 60, (90, 94, 106))
    a.line(12, 64, 12, 92, SEAM, 0.85)                          # tailgate
    a.line(13, 64, 13, 92, (255, 255, 255), 0.18)
    a.rect(8, 69, 12, 79, (255, 62, 56))                        # lamp
    a.rect(8, 69, 12, 70, (255, 150, 140))
    a.rect(3, 90, 17, 98, SILL)                                 # step bumper
    a.rect(3, 90, 17, 92, SILL_HI)
    a.rect(20, 74, 40, 76, c[2], 0.6)                           # bed-side press
    a.line(20, 77, 40, 77, c[1], 0.45)
    a.rect(48, 70, 52, 74, c[2], 0.8)                           # tie-down


def _fx_offroad(a, c):
    """Off-roader ends. Front: high square nose with a mesh grille, round
    headlight, snorkel and a tube brush guard. Rear: a high tailgate with a
    spare tyre, jerry can, tall lamp and a step bumper."""
    a.ellipse(174, 66, 10, 9, (255, 236, 150), 0.22, solid=False)
    a.ellipse(174, 66, 6, 6, (255, 240, 170))
    a.ellipse(174, 66, 2.8, 2.8, (255, 255, 240))
    a.rect(178, 72, 187, 90, (18, 20, 26))                      # mesh grille
    for gy in range(74, 90, 3):
        a.line(179, gy, 186, gy, (90, 96, 110))
    for gx in (180, 183, 186):
        a.line(gx, 73, gx, 89, (70, 76, 90))
    a.rect(184, 62, 190, 96, (120, 126, 140))                   # brush guard
    a.rect(184, 62, 185, 96, CHROME)
    a.line(186, 64, 189, 70, CHROME)
    a.line(186, 88, 189, 96, CHROME)
    a.rect(168, 94, 190, 98, SILL)
    a.rect(160, 28, 166, 62, (40, 44, 54))                      # snorkel
    a.ellipse(163, 26, 5, 4, (50, 54, 66))
    a.ellipse(163, 26, 3, 2.5, (20, 22, 28))
    a.rect(70, 24, 130, 30, c[2])                               # roof rack rails
    a.rect(72, 22, 76, 32, (30, 32, 40))
    a.rect(124, 22, 128, 32, (30, 32, 40))
    a.rect(80, 20, 118, 24, (36, 38, 46))                       # roof box
    a.ellipse(22, 78, 14, 14, (18, 18, 22))                     # spare tyre
    a.ellipse(22, 78, 10, 10, (42, 42, 48))
    a.ellipse(22, 78, 4, 4, CHROME)
    a.ellipse(22, 78, 1.5, 1.5, (30, 30, 36))
    a.rect(36, 70, 48, 90, (48, 52, 40))                        # jerry can
    a.rect(38, 68, 46, 72, (70, 74, 58))
    a.rect(6, 58, 12, 78, (255, 62, 56))                        # tall lamp
    a.rect(6, 58, 12, 60, (255, 150, 140))
    a.rect(6, 72, 12, 78, (140, 24, 28))
    a.rect(2, 90, 18, 98, SILL)                                 # step bumper
    a.rect(2, 90, 18, 92, SILL_HI)
    a.line(8, 48, 8, 56, c[2], 0.8)                             # rear wiper stub


def _fx_lorry(a, c):
    """Lorry ends. Front: tall cab-forward face with a wide grille, stacked
    headlamps and a chrome bumper bar. Rear: a tall cargo box with barn doors,
    a vertical lamp cluster and an underrun bar."""
    a.ellipse(176, 58, 8, 6, (255, 236, 150), 0.2, solid=False)
    a.ellipse(176, 58, 4.5, 3.5, (255, 240, 170))
    a.ellipse(176, 68, 4.5, 3.5, (255, 220, 140))               # stacked lamps
    a.ellipse(176, 58, 2, 1.6, (255, 255, 240))
    a.ellipse(176, 68, 2, 1.6, (255, 240, 180))
    a.rect(178, 74, 187, 94, (16, 18, 24))                      # wide grille
    for gy in (76, 80, 84, 88, 92):
        a.line(179, gy, 186, gy, CHROME)
    a.rect(168, 94, 190, 99, SILL)
    a.rect(184, 92, 190, 98, CHROME)                            # bumper bar
    a.rect(8, 22, 96, 86, (236, 236, 240))                      # cargo box face
    a.line(52, 24, 52, 84, (180, 180, 188))                     # barn-door split
    a.line(10, 54, 94, 54, (180, 180, 188))
    a.ellipse(40, 52, 2.5, 2.5, CHROME)                         # door handles
    a.ellipse(64, 52, 2.5, 2.5, CHROME)
    a.rect(8, 22, 96, 26, (200, 200, 208))                      # roof rail
    a.rect(4, 48, 10, 72, (255, 62, 56))                        # lamp cluster
    a.rect(4, 48, 10, 50, (255, 150, 140))
    a.rect(4, 58, 10, 62, (255, 190, 60))
    a.rect(4, 66, 10, 72, (140, 24, 28))
    a.rect(2, 88, 20, 96, (40, 42, 50))                         # underrun bar
    a.rect(2, 88, 20, 90, SILL_HI)
    a.rect(100, 70, 108, 78, c[2], 0.7)                         # fuel tank
    a.ellipse(104, 74, 5, 5, (30, 32, 38))
    a.rect(110, 34, 118, 42, (255, 200, 60))                    # cab marker lamp


# Per-style geometry in the 192 x 128 picture, x to the right = front of the car.
# door: the one door per side, hinged at its front (largest x) edge. window and
# quarter: the door glass and the glass behind the door. Every polygon is a list
# of (x, y). nose_dent: the area crumpled when the car is crashed.
STYLES = {
    "coupe": {
        "doors": 1,
        "paint": "red",
        "body": [(8, 98), (8, 74), (11, 66), (30, 62), (70, 64), (146, 66), (172, 70),
                 (183, 78), (187, 86), (187, 98)],
        "cabin": [(34, 63), (84, 41), (120, 41), (150, 67), (60, 67)],
        "door": [(80, 66), (143, 66), (147, 92), (80, 92)],
        "window": [(80, 64), (90, 44), (118, 44), (142, 64)],
        "quarter": [[(56, 63), (76, 48), (86, 43), (79, 63)]],
        "handle": (86, 70, 98, 72),
        "mirror": [(139, 57), (149, 56), (150, 62), (141, 64)],
        "wheels": [(44, 98, 15), (146, 98, 15)],
        "roof": [(84, 41), (120, 41)],
        "windscreen": [(120, 44), (141, 64)],
        "nose_dent": [(166, 69), (183, 77), (187, 90), (186, 98), (175, 98), (171, 86)],
        "ends": _fx_coupe,
    },
    "hatchback": {
        "doors": 1,
        "paint": "blue",
        "body": [(8, 98), (8, 70), (11, 66), (60, 66), (146, 67), (170, 69), (182, 76),
                 (187, 84), (187, 98)],
        "cabin": [(11, 67), (26, 41), (110, 41), (143, 67)],
        "door": [(70, 66), (140, 66), (143, 92), (70, 92)],
        "window": [(72, 64), (79, 44), (110, 44), (137, 64)],
        "quarter": [[(18, 64), (28, 44), (66, 44), (68, 64)]],
        "handle": (76, 70, 86, 72),
        "mirror": [(137, 57), (146, 56), (147, 62), (139, 64)],
        "wheels": [(40, 98, 14), (148, 98, 14)],
        "roof": [(26, 41), (110, 41)],
        "windscreen": [(110, 44), (137, 64)],
        "nose_dent": [(164, 68), (182, 76), (187, 88), (186, 98), (174, 98), (170, 84)],
        "ends": _fx_hatchback,
    },
    "pickup": {
        "doors": 1,
        "paint": "yellow",
        "body": [(8, 98), (8, 64), (70, 64), (138, 66), (172, 68), (184, 74), (187, 84), (187, 98)],
        "cabin": [(70, 66), (80, 42), (120, 42), (139, 66)],
        "door": [(86, 66), (138, 66), (140, 92), (86, 92)],
        "window": [(88, 64), (90, 45), (118, 45), (134, 64)],
        "quarter": [[(72, 64), (80, 45), (86, 45), (86, 64)]],
        "handle": (92, 70, 102, 72),
        "mirror": [(136, 58), (146, 57), (147, 63), (138, 65)],
        "wheels": [(44, 98, 16), (148, 98, 16)],
        "roof": [(80, 42), (120, 42)],
        "windscreen": [(120, 45), (134, 64)],
        "nose_dent": [(166, 68), (184, 74), (187, 90), (186, 98), (174, 98), (170, 84)],
        "ends": _fx_pickup,
    },
    # Tall 4x4: high ride, short overhangs, cabin over the middle, chunky tyres.
    "offroad": {
        "doors": 1,
        "paint": "orange",
        "body": [(8, 98), (8, 58), (14, 52), (60, 50), (150, 52), (172, 56), (184, 64),
                 (188, 76), (188, 98)],
        "cabin": [(58, 52), (68, 28), (128, 28), (148, 54)],
        "door": [(78, 52), (142, 52), (144, 90), (78, 90)],
        "window": [(80, 50), (86, 32), (124, 32), (138, 50)],
        "quarter": [[(60, 50), (68, 32), (78, 32), (78, 50)]],
        "handle": (86, 56, 98, 58),
        "mirror": [(140, 44), (150, 43), (151, 50), (142, 52)],
        "wheels": [(40, 98, 18), (150, 98, 18)],
        "roof": [(68, 28), (128, 28)],
        "windscreen": [(128, 32), (138, 50)],
        "nose_dent": [(164, 56), (184, 64), (188, 86), (186, 98), (172, 98), (168, 78)],
        "ends": _fx_offroad,
    },
    # Cab-forward box lorry: short tall cab at the nose, long cargo body aft.
    "lorry": {
        "doors": 1,
        "paint": "purple",
        "body": [(6, 98), (6, 86), (8, 22), (96, 22), (98, 48), (118, 48), (130, 30),
                 (168, 30), (182, 42), (188, 58), (188, 98)],
        "cabin": [(118, 48), (130, 30), (168, 30), (180, 50), (118, 70)],
        "door": [(122, 48), (172, 48), (174, 90), (122, 90)],
        "window": [(124, 46), (132, 34), (164, 34), (170, 46)],
        "quarter": [],
        "handle": (128, 54, 140, 56),
        "mirror": [(170, 40), (182, 38), (184, 48), (172, 50)],
        "wheels": [(34, 98, 14), (78, 98, 14), (156, 98, 14)],
        "roof": [(130, 30), (168, 30)],
        "windscreen": [(164, 34), (170, 46)],
        "nose_dent": [(168, 42), (182, 50), (188, 70), (186, 98), (174, 98), (170, 78)],
        "ends": _fx_lorry,
    },
}


def _bbox(points):
    xs, ys = [p[0] for p in points], [p[1] for p in points]
    return min(xs), min(ys), max(xs), max(ys)


def _swing(points, hinge_x, door_len, angle, centre_y):
    """Project ``points`` of a door that has swung open by ``angle`` radians
    about its vertical front hinge at ``hinge_x``, seen from the side: the door
    shortens by cos(angle), and its free edge comes toward the viewer, so it is
    magnified about ``centre_y``."""
    out = []
    for x, y in points:
        back = hinge_x - x
        scale = 1.0 + 0.2 * math.sin(angle) * back / door_len
        out.append((hinge_x - back * math.cos(angle), centre_y + (y - centre_y) * scale))
    return out


def _lay_flat(points, box, x0, y0, width):
    """Map ``points`` of the door (bounding ``box``) onto a door lying on the
    ground in front of the viewer: squashed to a low parallelogram that starts
    at (x0, y0)."""
    bx0, by0, bx1, by1 = box
    out = []
    for x, y in points:
        u = (x - bx0) / (bx1 - bx0)
        v = (y - by0) / (by1 - by0)
        out.append((x0 + u * width + v * 8, y0 + v * 13 - u * 4))
    return out


def _draw_interior(a, style):
    """Fill the door opening (door area plus its window) with a cabin: a dark
    shell with a sliver of the far window, a seat with a headrest, a steering
    wheel and column, a dash and a belt. Clipped to the opening, so whatever
    does not fit is hidden behind the pillars."""
    door, window = style["door"], style["window"]
    ox0, oy0, ox1, oy1 = _bbox(door + window)
    a.clip = a.region(door, window)
    a.rect(ox0, oy0, ox1 + 1, oy1 + 1, lambda x, y: _mix(CABIN_DARK, CABIN_FLOOR, (y - oy0) / (oy1 - oy0)))
    # The window of the far door, seen through the cabin.
    a.polygon(window, _glass_shader(oy0, oy0 + 22), 0.55)
    a.rect(ox0, oy1 - 8, ox1 + 1, oy1 + 1, (22, 22, 28))         # floor and sill
    w = ox1 - ox0
    sx = ox0 + 0.30 * w
    cy = oy1 - 14                                                # seat cushion top
    top = oy0 + 10
    a.polygon([(sx - 4, cy + 2), (sx + 9, cy), (sx + 6, top), (sx - 5, top + 3)], SEAT)       # backrest
    a.line(sx + 9, cy, sx + 6, top, (96, 100, 112), 0.8)
    a.polygon([(sx - 4, cy + 2), (sx + 30, cy - 1), (sx + 32, cy + 6), (sx - 4, cy + 7)],
              lambda x, y: _mix((84, 86, 98), (44, 46, 54), (y - cy) / 7.0))                # cushion
    a.ellipse(sx + 0.5, top - 4, 5, 5, (74, 76, 88))                                       # headrest
    a.line(sx + 2, top - 6, sx + 3, top - 2, (110, 114, 128), 0.8)
    wx, wy = sx + 0.62 * (ox1 - sx), oy0 + 17
    a.ellipse(wx, wy, 4.0, 10.0, (10, 10, 12))                                            # steering wheel
    a.ellipse(wx, wy, 2.6, 7.2, (60, 62, 72))
    a.line(wx, wy, wx + 7, wy + 7, (10, 10, 12))                                          # column
    a.polygon([(ox1 - 20, oy0 + 24), (ox1 + 4, oy0 + 6), (ox1 + 4, oy1 - 10), (ox1 - 20, oy1 - 10)],
              lambda x, y: _mix((86, 88, 100), (38, 40, 48), (y - oy0) / (oy1 - oy0)))        # dash
    a.line(ox1 - 20, oy0 + 24, ox1 + 4, oy0 + 6, (140, 146, 160), 0.8)
    a.line(sx + 5, top + 1, sx + 26, cy + 1, (240, 140, 40), 0.9)                          # belt
    a.line(sx + 6, top + 1, sx + 27, cy + 1, (150, 80, 20), 0.6)
    a.clip = None
    # Bare door frame: a dark rim round the opening, in place of the seams.
    for poly in (door, window):
        n = len(poly)
        for i in range(n):
            (x0, y0), (x1, y1) = poly[i], poly[(i + 1) % n]
            a.line(x0, y0, x1, y1, (8, 8, 12), 0.55)


def _draw_door(a, style, polys, body_shader, glass, colours, handle=True):
    """Paint a door (``polys`` = its panel and window) in the body paint with
    glass, a pressed seam round the panel and, optionally, the handle."""
    panel, window = polys
    a.polygon(panel, body_shader)
    a.polygon(window, glass)
    n = len(panel)
    for i in range(n):
        (x0, y0), (x1, y1) = panel[i], panel[(i + 1) % n]
        a.line(x0, y0, x1, y1, SEAM, 0.85)
    if handle:
        hx0, hy0, hx1, hy1 = style["handle"]
        a.rect(hx0, hy0, hx1, hy1, (232, 236, 244))


def car_picture_pixels(width, height, paint="red", style="coupe", damage="intact"):
    """RGB pixels (row-major list of (r, g, b)) of ``car_picture``."""
    return car_picture(width, height, paint, style, damage).px


def car_picture(width, height, paint="red", style="coupe", damage="intact"):
    """The ``Art`` for the car picture (its ``mask`` is the car's silhouette): a two-door side view of vehicle ``style``
    (a key of ``STYLES``) in the livery ``paint`` (a key of ``PAINTS``). It has
    shaded and grained bodywork, glass with reflections, one long door with a
    handle and mirror, a nose that differs from the tail, lights with a glow,
    wheel arches and detailed wheels, over a soft floor shadow, with a darkened
    outline. Drawn for 192 x 128 (the 3x2 grid of 64x64 tiles); other sizes are
    not scaled.

    ``damage`` is one of ``DOOR_DAMAGE_STATES``: "intact"; "ajar", the door
    swung open about its front hinge with the interior showing behind it; or
    "detached", the door torn off and lying on the ground with the whole
    doorway open to the interior. Both crashed states also have a crumpled nose
    and a cracked windscreen."""
    if damage not in DOOR_DAMAGE_STATES:
        raise ValueError("damage must be one of %r" % (DOOR_DAMAGE_STATES,))
    st = STYLES[style]
    colours = PAINTS[paint]
    a = Art(width, height)
    a.gradient((50, 60, 86), (20, 26, 40))
    a.rect(0, 106, width, height, lambda x, y: _mix((26, 32, 46), (12, 15, 24), (y - 106) / 22.0), solid=False)
    a.line(0, 106, width - 1, 106, (70, 82, 110), 0.6, solid=False)
    for rx, ry, al in ((92, 9, 0.18), (84, 7, 0.22), (74, 5, 0.3)):
        a.ellipse(96, 110, rx, ry, (4, 5, 8), al, solid=False)

    body = _paint_shader(colours, 38, 98, 1)
    glass = _glass_shader(41, 63)
    crashed = damage != "intact"
    a.polygon(st["body"], body)
    a.polygon(st["cabin"], body)
    a.rect(24, 92, 172, 98, lambda x, y: _mix(colours[2], (10, 10, 14), 0.4))   # sill
    for quarter in st["quarter"]:
        a.polygon(quarter, glass)
    a.line(st["roof"][0][0] + 1, st["roof"][0][1] - 1, st["roof"][1][0], st["roof"][1][1] - 1,
           (255, 255, 255), 0.4)
    st["ends"](a, colours)
    # The quarter-panel seam behind the door and the character lines.
    dx0, dy0, dx1, dy1 = _bbox(st["door"])
    a.line(dx0, 79, dx0 - 24, 79, colours[1], 0.5)
    a.line(dx0 + 10, 80, dx1 - 8, 80, colours[1], 0.5)

    door_polys = (st["door"], st["window"])
    door_len = dx1 - dx0
    if damage == "intact":
        _draw_door(a, st, door_polys, body, glass, colours)
    else:
        _draw_interior(a, st)
        if damage == "ajar":
            angle = math.radians(55)
            cy = (dy0 + dy1) / 2.0
            swung = tuple(_swing(p, dx1, door_len, angle, cy) for p in door_polys)
            a.polygon([(dx1, dy0), (dx1, dy1), (dx1 - 3, dy1 + 2), (dx1 - 3, dy0 - 2)], (8, 8, 12), 0.6)
            _draw_door(a, st, swung, body, glass, colours, handle=False)
            a.line(swung[0][0][0], swung[0][0][1] + 2, swung[0][3][0], swung[0][3][1] - 2,
                   (255, 255, 255), 0.25)
    # Mirror sits on the door in the intact and ajar states.
    if damage != "detached":
        a.polygon(st["mirror"], colours[2])
        a.line(st["mirror"][0][0], st["mirror"][0][1], st["mirror"][1][0], st["mirror"][1][1],
               colours[1], 0.6)

    for cx, cy, r in st["wheels"]:
        _wheel(a, cx, cy, r)

    if crashed:
        _draw_crash(a, st, colours)
    if damage == "detached":
        box = _bbox(door_polys[0] + door_polys[1])
        lying = tuple(_lay_flat(p, box, 3, 114, 58) for p in door_polys)
        a.polygon([(0, 126), (70, 120), (70, 125), (0, 128)], (4, 5, 8), 0.55, solid=False)
        a.polygon(lying[0], _paint_shader(colours, 112, 128, 5))
        a.polygon(lying[1], _glass_shader(112, 126))
        n = len(lying[0])
        for i in range(n):
            (x0, y0), (x1, y1) = lying[0][i], lying[0][(i + 1) % n]
            a.line(x0, y0, x1, y1, SEAM, 0.7)
        a.polygon(_lay_flat(st["mirror"], box, 3, 114, 58), colours[2])

    a.outline((6, 8, 14), OUTLINE_STRENGTH)
    return a


def silhouette_asymmetry(art):
    """How much the car's outline differs front to back: the mean absolute
    difference, in pixels, between the top edge of the silhouette and the same
    edge mirrored about the car's centre line (0 for a car that is symmetric
    nose to tail). Tyres and bumpers count, so the figure is for the whole car."""
    w, h = art.width, art.height
    top = {}
    for x in range(w):
        for y in range(h):
            if art.mask[y * w + x]:
                top[x] = y
                break
    lo, hi = min(top), max(top)
    return sum(abs(top[x] - top[lo + hi - x]) for x in range(lo, hi + 1)) / (hi - lo + 1)


def _draw_crash(a, st, colours):
    """Front-end crash damage: a crumpled, darkened nose with a ragged edge and
    a broken headlight, and a cracked windscreen. Painted over the body."""
    dent = st["nose_dent"]
    a.polygon(dent, lambda x, y: _mix(colours[2], (10, 10, 14), 0.35 + 0.25 * (_noise(x, y, 3) + 1) / 2), 0.78)
    n = len(dent)
    for i in range(n):
        (x0, y0), (x1, y1) = dent[i], dent[(i + 1) % n]
        a.line(x0, y0, x1, y1, (255, 255, 255), 0.25)
    for k in range(4):                                       # creases
        y = dent[0][1] + 4 + k * 6
        a.line(dent[0][0] + 3 + k, y, dent[0][0] + 14, y + 3 - k, (6, 6, 10), 0.6)
    ws0, ws1 = st["windscreen"]
    a.line(ws0[0], ws0[1], ws1[0] - 4, ws1[1] - 2, (255, 255, 255), 0.75)
    mx, my = (ws0[0] + ws1[0]) / 2.0, (ws0[1] + ws1[1]) / 2.0
    for ex, ey in ((-6, -6), (6, -5), (-5, 6), (8, 4)):
        a.line(mx, my, mx + ex, my + ey, (255, 255, 255), 0.6)
    a.line(mx - 3, my - 1, mx + 5, my + 7, (30, 40, 56), 0.6)


def _png(width, height, pixels, scale=1):
    """Encode RGB ``pixels`` (row-major tuples) as a PNG, enlarged ``scale``
    times with nearest-neighbour sampling. Pure standard library."""
    import struct
    import zlib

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


def contact_sheet(scale=2):
    """PNG bytes of every vehicle (rows) in every door state (columns)."""
    w, h = 192, 128
    cols = len(DOOR_DAMAGE_STATES)
    sheet = [(0, 0, 0)] * (w * cols * h * len(STYLES))
    for r, (name, st) in enumerate(STYLES.items()):
        for c, state in enumerate(DOOR_DAMAGE_STATES):
            px = car_picture_pixels(w, h, st["paint"], name, state)
            for y in range(h):
                o = (r * h + y) * w * cols + c * w
                sheet[o:o + w] = px[y * w:(y + 1) * w]
    return _png(w * cols, h * len(STYLES), sheet, scale)


if __name__ == "__main__":
    import sys

    if len(sys.argv) != 2:
        sys.exit("usage: carart.py <output.png>   (contact sheet: vehicles x door states)")
    with open(sys.argv[1], "wb") as f:
        f.write(contact_sheet())
