"""Menu car pictures, portraits, cockpit overlays, and grid art (#88)."""
import carart
import glyphs

from track.write import rgb_tuple
from vehicles import skinned
from vehicles.specs import OPPONENTS, PORTRAIT_COLOURS, VEHICLES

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
def car_picture_pixels(width, height, colour):
    """RGB pixels for a car picture: a side view of a box car in body colour
    ``colour`` (0xRRGGBB) with two-pane windows, lights and hubcaps, on a
    slate card with a floor shadow. Drawn for 192 x 128 (the 3x2 grid of
    64x64 tiles). A vehicle without a menu_style still uses this flat drawing."""
    c = Canvas(width, height, (0, 0, 0))
    c.gradient((44, 54, 78), (22, 28, 42))
    c.rect(0, 108, width, height, (16, 20, 30))                    # floor
    c.ellipse(96, 110, 88, 7, (8, 10, 16))                          # shadow
    body = rgb_tuple(colour)
    dark = tuple(c * 7 // 10 for c in body)
    light = tuple(min(255, c + 60) for c in body)
    c.rect(54, 34, 138, 62, body)                                   # cabin
    c.rect(54, 34, 138, 36, light)
    c.rect(62, 40, 94, 60, (150, 204, 238))                         # windows
    c.rect(100, 40, 130, 60, (150, 204, 238))
    c.rect(62, 40, 94, 44, (206, 234, 250))
    c.rect(100, 40, 130, 44, (206, 234, 250))
    c.rect(14, 62, 178, 96, body)                                   # body
    c.rect(14, 62, 178, 65, light)
    c.rect(14, 88, 178, 96, dark)
    c.rect(170, 68, 178, 76, (255, 232, 140))                       # headlight
    c.rect(14, 68, 20, 76, (255, 70, 60))                           # tail light
    for cx in (52, 140):
        c.ellipse(cx, 96, 16, 16, (18, 18, 22))                     # tyre
        c.ellipse(cx, 96, 7, 7, (156, 162, 176))                    # hubcap
    return c.px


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


# Grid portraits in the car file's order: the car's own opponent, Frank, Annie.
GRID_PORTRAITS = ("OPP", "FRNK", "ANNE")
# LoadCar copies each name with strcpy into tCar_spec.grid_icon_names[3][14].
GRID_NAME_MAX = 13


def grid_portrait_name(spec, which):
    """Pixelmap id for one grid portrait: ``which`` is one of ``GRID_PORTRAITS``.

    Raises ``ValueError`` for a name longer than ``GRID_NAME_MAX``: LoadCar
    would write past its buffer (``HATCHBACKANNIE`` did, and a build with
    ``_FORTIFY_SOURCE`` aborted while loading the opponents).
    """
    name = spec["name"] + which
    if len(name) > GRID_NAME_MAX:
        raise ValueError("grid image name %r is over %d characters" % (name, GRID_NAME_MAX))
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


def write_car_view_pixelmaps(t, spec):
    """Grid portraits + windscreen reflection PIX under ``CARS/<name>/``."""
    d = "CARS/" + spec["name"]
    colours = {
        "OPP": PORTRAIT_COLOURS[0],
        "FRNK": (240, 200, 120),
        "ANNE": (220, 120, 180),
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
    192x128 image, left to right then top to bottom). A ``menu_style``
    (a carart.STYLES key) draws the side elevation of that stem's race mesh
    in ``menu_paint``. ``menu_livery`` is an optional mark inside the
    outline (TESTCAR plain, COUPE a shoulder band). A vehicle with a
    ``skin`` has its portrait from Blender. A stem with no style
    keeps the flat box drawing. Each driver has a 64x64 portrait
    <abbreviation>64. A missing file falls back to 64by64.tif."""
    for spec in VEHICLES:
        stem = spec["name"]
        style = spec.get("menu_style")
        if "skin" in spec:
            pixels = skinned.menu_pixels(spec)
        elif style:
            pixels = carart.car_picture_pixels(
                192, 128, spec.get("menu_paint", "red"), style,
                livery=spec.get("menu_livery", 0), spec=spec)
        else:
            pixels = car_picture_pixels(192, 128, spec["colour"])
        for tile in range(6):
            tx, ty = 64 * (tile % 3), 64 * (tile // 3)
            tile_px = [pixels[(ty + y) * 192 + tx + x] for y in range(64) for x in range(64)]
            t.image("INTRFACE/CARIMAGE/%sCI" % stem, "%s%c.TIF" % (stem, "ABCDEF"[tile]), 64, 64, rgb=tile_px, argb4444=True)
    for n, (_, abbrev, _, car_file) in enumerate(OPPONENTS):
        pack = "INTRFACE/CARIMAGE/%sCI" % car_file.rsplit(".", 1)[0]
        t.image(pack, "%s64.TIF" % abbrev, 64, 64, argb4444=True,
                rgb=portrait_pixels(PORTRAIT_COLOURS[n % len(PORTRAIT_COLOURS)]))
    write_cockpit_pixelmaps(t)
