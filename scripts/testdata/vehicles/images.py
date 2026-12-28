"""Menu car pictures, portraits, cockpit overlays, and grid art (#88)."""
import glyphs

from track.write import rgb_tuple
from vehicles import skinned
from vehicles.specs import OPPONENTS, PORTRAIT_COLOURS, VEHICLES
from vehicles.wheels import vehicle_wheels

# Shared cockpit overlay stem (forward / left / right) in each graf PIXELMAP.
COCKPIT_VIEWS = ("COCKPITF", "COCKPITL", "COCKPITR")
# Render hole inside the overlay (matches car_screen_text rectangles).
COCKPIT_W, COCKPIT_H = 320, 200
COCKPIT_RENDER = (40, 20, 280, 140)  # left, top, right, bottom inside the overlay


class Canvas:
    """A ``width`` x ``height`` image built from simple shapes.

    ``px`` is row-major (r, g, b) or (r, g, b, a) tuples; alpha is optional
    and only set when the caller passes a 4-tuple colour.
    """

    def __init__(self, width, height, colour):
        self.width, self.height = width, height
        self.px = [colour] * (width * height)

    def gradient(self, top, bottom):
        """Fill with a vertical gradient from colour ``top`` to ``bottom``."""
        for y in range(self.height):
            f = y / max(1, self.height - 1)
            n = min(len(top), len(bottom))
            c = tuple(int(a + (b - a) * f) for a, b in zip(top[:n], bottom[:n]))
            self.px[y * self.width:(y + 1) * self.width] = [c] * self.width

    def rect(self, x0, y0, x1, y1, colour):
        """Fill the box x0 <= x < x1, y0 <= y < y1 (clipped)."""
        for y in range(max(0, y0), min(self.height, y1)):
            for x in range(max(0, x0), min(self.width, x1)):
                self.px[y * self.width + x] = colour

    def ellipse(self, cx, cy, rx, ry, colour):
        """Fill the ellipse centred on (cx, cy) with radii rx, ry."""
        for y in range(max(0, int(cy - ry)), min(self.height, int(cy + ry) + 1)):
            for x in range(max(0, int(cx - rx)), min(self.width, int(cx + rx) + 1)):
                if ((x + 0.5 - cx) / rx) ** 2 + ((y + 0.5 - cy) / ry) ** 2 <= 1.0:
                    self.px[y * self.width + x] = colour
def placeholder_pixels():
    """RGB pixels for 64by64.tif, the stand-in for a missing car or driver
    picture: an empty slate card with a lighter one-pixel border."""
    c = Canvas(64, 64, (0, 0, 0))
    c.rect(0, 0, 64, 64, (96, 110, 140))
    c.rect(1, 1, 63, 63, (0, 0, 0))
    inner = Canvas(62, 62, (0, 0, 0))
    inner.gradient((44, 54, 78), (22, 28, 42))
    for y in range(62):
        c.px[(y + 1) * 64 + 1:(y + 1) * 64 + 63] = inner.px[y * 62:(y + 1) * 62]
    return c.px


# Helmet colour per driver portrait (cycled).
PORTRAIT_COLOURS = [(64, 200, 120), (250, 150, 40), (200, 90, 220), (240, 220, 60), (80, 150, 250)]


def portrait_pixels(colour):
    """RGB pixels for a 64 x 64 driver portrait: a helmeted head and
    shoulders in ``colour`` on a slate background."""
    c = Canvas(64, 64, (0, 0, 0))
    c.gradient((44, 54, 78), (22, 28, 42))
    shade = tuple(v * 3 // 4 for v in colour)
    c.ellipse(32, 64, 26, 18, shade)                                # shoulders
    c.rect(26, 40, 38, 50, (196, 150, 116))                         # neck
    c.ellipse(32, 26, 16, 18, colour)                               # helmet
    c.rect(20, 22, 44, 32, (28, 36, 56))                            # visor
    c.rect(20, 22, 44, 24, (120, 150, 190))
    return c.px


def cockpit_pixels(view):
    """RGBA cockpit overlay for ``view`` in ``COCKPIT_VIEWS``.

    Opaque dash / pillars frame a transparent render hole
    (``COCKPIT_RENDER``). Left/right views bias the pillars.
    """
    clear = (0, 0, 0, 0)
    dash = (28, 32, 40, 255)
    pillar = (18, 20, 26, 255)
    c = Canvas(COCKPIT_W, COCKPIT_H, clear)
    l, t, r, b = COCKPIT_RENDER
    # A-pillars and roof band.
    c.rect(0, 0, COCKPIT_W, t, pillar)
    c.rect(0, b, COCKPIT_W, COCKPIT_H, dash)
    left_w, right_w = 40, 40
    if view == "COCKPITL":
        left_w, right_w = 70, 24
    elif view == "COCKPITR":
        left_w, right_w = 24, 70
    c.rect(0, 0, left_w, COCKPIT_H, pillar)
    c.rect(COCKPIT_W - right_w, 0, COCKPIT_W, COCKPIT_H, pillar)
    # Steering boss hint on the forward view only.
    if view == "COCKPITF":
        c.ellipse(COCKPIT_W // 2, COCKPIT_H - 28, 36, 18, (36, 40, 48, 255))
        c.ellipse(COCKPIT_W // 2, COCKPIT_H - 28, 10, 10, (60, 64, 72, 255))
    return c.px


# The three portraits a car file names, in its order: driven by an opponent, by Frank, by Annie.
GRID_PORTRAITS = ("OPP", "FRK", "ANN")
GRID_NAME_MAX = 13  # LoadCar copies each name into tCar_spec.grid_icon_names[3][14] without looking at its length


def grid_portrait_name(spec, which):
    """Pixelmap id for one grid portrait: ``which`` is one of ``GRID_PORTRAITS``."""
    name = spec["name"] + which
    if len(name) > GRID_NAME_MAX:
        raise ValueError("%s is longer than the game's %d letters for a grid image" % (name, GRID_NAME_MAX))
    return name


def grid_image_line(spec):
    """Comma-separated grid image names for the car file (opponent, frank, annie)."""
    return ",".join(grid_portrait_name(spec, w) for w in GRID_PORTRAITS)


def reflective_material_name(spec):
    """Material identifier named in the car file's reflective-screen line."""
    return spec["name"] + "REFL.MAT"


def reflective_map_name(spec):
    """Colour-map identifier for the windscreen reflection."""
    return spec["name"] + "REFL"


def reflective_pixels(size=32):
    """Soft sky-gradient tile used as the windscreen reflection map."""
    out = []
    for j in range(size):
        v = j / max(1, size - 1)
        for i in range(size):
            u = i / max(1, size - 1)
            # Pale sky with a brighter horizon band — original, not retail.
            sky = (int(120 + 80 * (1.0 - v)), int(160 + 60 * (1.0 - v)), int(200 + 40 * (1.0 - v)))
            if 0.45 < v < 0.55:
                sky = tuple(min(255, c + 40) for c in sky)
            # Soft vertical streak so the map reads when scrolled/reflected.
            if abs(u - 0.5) < 0.04:
                sky = tuple(min(255, c + 25) for c in sky)
            out.append(sky)
    return out


# ConvertCarIcons (graphics3.c) cuts CARICONS.PIX into pictures of car_icon_height rows for 640x480 (grafdata.c), one per
# opponent in the order of OPPONENT.TXT. It shows them on 16x16 quads, whose last rows stay black, like everything
# around the car.
ICON_W, ICON_H = 16, 12
ICON_CAR_H = 10  # rows for the tallest car
_ICON_FINE = 4  # samples across a pixel


def paint_colour(spec):
    """The (r, g, b) that most of the car's bodywork has in its menu picture, a little brighter."""
    count = {}
    pixels = skinned.menu_pixels(spec)
    for y in range(45, 110):  # below the sky
        for r, g, b in pixels[y * 192:(y + 1) * 192]:
            if max(r, g, b) - min(r, g, b) > 0.3 * max(r, g, b) > 15:
                key = (r // 32, g // 32, b // 32)
                n, *total = count.get(key, (0, 0, 0, 0))
                count[key] = (n + 1, total[0] + r, total[1] + g, total[2] + b)
    n, *total = max(count.values())
    return tuple(min(255, int(1.25 * q / n)) for q in total)


def car_icon_pixels(spec):
    """A small picture of the car from its left side, from its own model: paint, glass and wheels, in the middle
    of the quad that shows it, or as low in it as the picture goes."""
    paint, glass, tyre = paint_colour(spec), (170, 210, 240), (110, 114, 124)
    parts = [(skinned.shell_mesh(spec), None)] + [(mesh, tyre) for mesh in vehicle_wheels(spec).values()]
    points = [p for mesh, _ in parts for p in mesh.vertices]
    z0, z1 = min(p[2] for p in points), max(p[2] for p in points)
    top = max(p[1] for p in points)
    w, h = ICON_W * _ICON_FINE, ICON_H * _ICON_FINE
    scale = min((w - 1) / (z1 - z0), ICON_CAR_H * _ICON_FINE / top)
    left = (w - scale * (z1 - z0)) / 2
    ground = min(h, _ICON_FINE * round((16 + scale * top / _ICON_FINE) / 2))
    fine = [None] * (w * h)

    def triangle(corners, colour):
        (ax, ay), (bx, by), (cx, cy) = corners
        area = (bx - ax) * (cy - ay) - (by - ay) * (cx - ax)
        if abs(area) < 1e-9:
            return
        for y in range(max(0, int(min(ay, by, cy))), min(h, int(max(ay, by, cy)) + 1)):
            for x in range(max(0, int(min(ax, bx, cx))), min(w, int(max(ax, bx, cx)) + 1)):
                px, py = x + 0.5, y + 0.5
                u = ((bx - px) * (cy - py) - (by - py) * (cx - px)) / area
                v = ((cx - px) * (ay - py) - (cy - py) * (ax - px)) / area
                if u >= 0 and v >= 0 and u + v <= 1:
                    fine[y * w + x] = colour

    for mesh, colour in parts:
        # Glass after the paint: the picture has no depth.
        for panes in (False, True):
            for face, material in zip(mesh.faces, mesh.face_materials):
                if ("WINDOW" in mesh.materials[material - 1]) == panes:
                    triangle([(left + (mesh.vertices[i][2] - z0) * scale, ground - mesh.vertices[i][1] * scale) for i in face],
                             colour or (glass if panes else paint))
    out = []
    for y in range(ICON_H):
        for x in range(ICON_W):
            seen = [c for j in range(_ICON_FINE) for c in fine[(y * _ICON_FINE + j) * w + x * _ICON_FINE:][:_ICON_FINE] if c]
            if 2 * len(seen) >= _ICON_FINE ** 2:
                out.append(tuple(sum(c[k] for c in seen) // len(seen) for k in range(3)) + (255,))
            else:
                out.append((0, 0, 0, 0))
    return out


def gen_car_icons(t):
    """CARICONS.PIX: a picture of each opponent's car, which the race screen shows beside the opponent's name
    (DoOpponentStatusHeadup, displays.c) and network games beside the players'. The game does not check that an
    opponent has one: without, it draws a cube one pixel wide."""
    from vehicles.specs import GRAF_DIRS
    cars = {spec["name"] + ".TXT": spec for spec in VEHICLES}
    icons = {name: car_icon_pixels(spec) for name, spec in cars.items()}
    pixels = [p for *_, car_file in OPPONENTS for p in icons[car_file]]
    for g in GRAF_DIRS:
        t.image("%s/PIXELMAP" % g, "CARICONS.PIX", ICON_W, ICON_H * len(OPPONENTS), rgb=pixels)


def write_car_view_pixelmaps(t, spec):
    """Grid portraits + windscreen reflection PIX under ``CARS/<name>/``."""
    d = "CARS/" + spec["name"]
    colours = {
        "OPP": PORTRAIT_COLOURS[0],
        "FRK": (240, 200, 120),
        "ANN": (220, 120, 180),
    }
    for which, colour in colours.items():
        t.image(d, grid_portrait_name(spec, which), 64, 64,
                rgb=portrait_pixels(colour), argb4444=True)
    t.image(d, reflective_map_name(spec), 32, 32, rgb=reflective_pixels())


def write_cockpit_pixelmaps(t):
    """Shared cockpit overlays into every graf ``PIXELMAP`` tree."""
    from vehicles.specs import GRAF_DIRS
    for g in GRAF_DIRS:
        pix = "%s/PIXELMAP" % g
        for view in COCKPIT_VIEWS:
            t.image(pix, view, COCKPIT_W, COCKPIT_H, rgb=cockpit_pixels(view), argb4444=True)


def gen_car_images(t):
    """DATA/INTRFACE/CARIMAGE/<car stem>CI/: the pictures MenuSetCarImage and
    MenuSetDriverImage (interface.c) show on the main and change-car menus.
    The car's picture is six 64x64 tiles, <stem>A..F (a 3x2 grid of one
    192x128 image, left to right then top to bottom): the design's portrait
    from Blender. Each driver has a 64x64 portrait <abbreviation>64. A missing
    file falls back to 64by64.tif."""
    for spec in VEHICLES:
        stem = spec["name"]
        pixels = skinned.menu_pixels(spec)
        for tile in range(6):
            tx, ty = 64 * (tile % 3), 64 * (tile // 3)
            tile_px = [pixels[(ty + y) * 192 + tx + x] for y in range(64) for x in range(64)]
            t.image("INTRFACE/CARIMAGE/%sCI" % stem, "%s%c.TIF" % (stem, "ABCDEF"[tile]), 64, 64, rgb=tile_px, argb4444=True)
    for n, (_, abbrev, _, car_file) in enumerate(OPPONENTS):
        pack = "INTRFACE/CARIMAGE/%sCI" % car_file.rsplit(".", 1)[0]
        t.image(pack, "%s64.TIF" % abbrev, 64, 64, argb4444=True,
                rgb=portrait_pixels(PORTRAIT_COLOURS[n % len(PORTRAIT_COLOURS)]))
    write_cockpit_pixelmaps(t)
