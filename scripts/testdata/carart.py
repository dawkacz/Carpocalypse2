"""Procedural art for the synthetic test cars.

Everything here is drawn from scratch with polygons, gradients and a small
deterministic noise function: no pixel, colour table or shape comes from the
original game's art.

``car_picture_pixels`` is the side view the front end shows for each car
(MenuSetCarImage in interface.c). There are five vehicle styles in ``STYLES``
(coupe, hatchback, pickup, off-roader, lorry, loader). Each outline is the
orthographic right-side elevation of that stem's race mesh, so the bonnet,
doors, trunk or tailgate, glass, bumpers and wheels sit where the 3D parts
sit. ``TESTCAR`` uses the coupe style because it shares that deck-lid mesh.
A livery band can be drawn inside the silhouette so two stems that share a
mesh still differ on the menu; the band does not change the outline.

The same drawing code can also show a crash: ``damage="ajar"`` swings the door
open and ``damage="detached"`` removes it, drops it on the ground and exposes
the interior (seat, steering wheel, dash) through the empty doorway. The game
only ever shows the intact picture; the crashed states are previews
(``python3 carart.py out.png`` writes a contact sheet). The lorry has no
separate cab-door actor; the preview cuts a door into the cab side, sized to
the side glass, so those states still have an opening; the loader likewise
uses its cab platform. See ``README.md``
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
    # Construction-machine amber for the LOADER.
    "amber": ((240, 168, 24), (255, 214, 100), (150, 96, 10)),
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
    # Soft contact shadow. Not part of the silhouette (the mesh has no arch).
    a.ellipse(cx, cy, r + 2, r + 2, (8, 8, 10), solid=False)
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


SEAM = (24, 26, 32)
CABIN_DARK = (34, 36, 44)
CABIN_FLOOR = (14, 15, 20)
SEAT = (74, 78, 92)
DOOR_DAMAGE_STATES = ("intact", "ajar", "detached")


# Side elevation of the race mesh onto the 192 x 128 menu card.
# Model y is up and the nose is -z. Picture x grows toward the nose (right)
# and picture y grows downward. Tyre contact (model y = 0) sits on GROUND_Y.
GROUND_Y = 112
TOP_Y = 8
MARGIN_X = 6
# Cab-door sill for the lorry preview, just above its chassis (y = 0.10).
# The lorry mesh has no cab-door actor; this opening is menu-only and sits
# inside the cab, so the intact silhouette is still the cab and the cargo box.
LORRY_DOOR_SILL = 0.12
# Menu-only door sill by kind, for vehicles without a door actor. The loader's
# opening is the painted cab platform under its side glass (y 0.15 .. 0.23).
MENU_DOOR_SILL = {"lorry": LORRY_DOOR_SILL, "loader": 0.16}

# Style key -> (vehicle stem, default paint). The stem's mesh is the outline.
# ``coupe`` is the deck-lid car shared by TESTCAR and COUPE, not a separate
# sports-car shape.
_STYLE_SOURCE = (
    ("coupe", "COUPE", "red"),
    ("hatchback", "HATCHBACK", "blue"),
    ("pickup", "PICKUP", "yellow"),
    ("offroad", "OFFROAD", "orange"),
    ("lorry", "LORRY", "purple"),
    ("loader", "LOADER", "amber"),
)
_STYLE_STEM = {key: stem for key, stem, _paint in _STYLE_SOURCE}


def _role(material):
    """Shade bucket for one BRender material name on the side elevation."""
    name = material.upper()
    if name.endswith("WINDOW.MAT") or name.endswith("GLASS.MAT"):
        return "glass"
    if name.endswith("LIGHTS.MAT"):
        return "light"
    if name.endswith("TAIL.MAT"):
        return "tail"
    if name.endswith("HUB.MAT"):
        return "bumper"
    if name.endswith("CARGO.MAT"):
        return "cargo"
    if name.endswith("BARN.MAT"):
        return "barn"
    if name.endswith("TYRE.MAT"):
        return "dark"
    return "body"


def _side_primitives(spec):
    """Right-side boxes, triangles and tyre centres of ``spec``.

    Each box is ``(mn, mx, role, suffix)`` in model units (y up, nose at -z).
    Hinge posts (shorter than 1.2 cm on their longest side) and the left side
    are left out: they would speckle the outline or draw the far door.
    Each triangle is ``(p0, p1, p2, role, suffix)`` from a mesh part
    recorded with ``brfile.Mesh.triangles`` (the Blender bodies); a mesh
    part smaller than 1.2 cm (a hinge post) and triangles wholly on the left
    (x <= 0) are left out the same way.
    Tyres are ``(z, radius)`` for the +x wheel on each axle. The hub is
    drawn with that wheel.
    """
    from vehicles.mesh import vehicle_mesh
    from vehicles.parts import vehicle_parts
    from vehicles.wheels import vehicle_wheels

    prefix = spec["name"].lower()
    boxes, wheels, tris = [], [], []
    seen_z = set()
    meshes = [("body", vehicle_mesh(spec))]
    meshes.extend(vehicle_parts(spec).items())
    # The tyres are separate wheel actors now (vehicles/wheels.py); keep
    # drawing their triangles as before.
    meshes.extend(vehicle_wheels(spec).items())
    for actor, mesh in meshes:
        suffix = "body" if actor == "body" else actor[len(prefix):]
        if suffix in ("doorl", "winl", "ldor"):
            continue
        for part in mesh.parts:
            if part[0] == "box":
                mn, mx, material = part[1], part[2], part[3]
                if max(mx[i] - mn[i] for i in range(3)) < 0.012:
                    continue
                if mx[0] <= 0.0:
                    continue
                boxes.append((mn, mx, _role(material), suffix))
            elif part[0] == "tris":
                verts, faces, materials = part[1], part[2], part[3]
                span = max(max(p[k] for p in verts) - min(p[k] for p in verts) for k in range(3))
                if span < 0.012:
                    continue
                for (a, b, c), material in zip(faces, materials):
                    pa, pb, pc = verts[a], verts[b], verts[c]
                    if max(pa[0], pb[0], pc[0]) <= 0.0:
                        continue
                    tris.append((pa, pb, pc, _role(material), suffix))
            elif part[0] == "cylinder_x":
                centre, radius, _half, material = part[1], part[2], part[3], part[4]
                if centre[0] <= 0 or not material.upper().endswith("TYRE.MAT"):
                    continue
                key = round(centre[2], 5)
                if key in seen_z:
                    continue
                seen_z.add(key)
                wheels.append((centre[2], radius))
    if not (boxes or tris) or not wheels:
        raise ValueError("%s side view is missing boxes or wheels" % spec["name"])
    return boxes, wheels, tris


def _frame(spec):
    """``(boxes, wheels, scale, X, Y, tris)`` fitting ``spec`` into the menu card.

    ``scale`` is pixels per model unit. ``X(z)`` and ``Y(y)`` map model
    coordinates onto the picture.
    """
    boxes, wheels, tris = _side_primitives(spec)
    zs, ys = [], []
    for mn, mx, _role_name, _suffix in boxes:
        zs += [mn[2], mx[2]]
        ys += [mn[1], mx[1]]
    for tri in tris:
        zs += [p[2] for p in tri[:3]]
        ys += [p[1] for p in tri[:3]]
    for z, radius in wheels:
        zs += [z - radius, z + radius]
        ys.append(2.0 * radius)
    z_min, z_max = min(zs), max(zs)
    y_max = max(max(ys), 1e-6)
    scale = min((192 - 2 * MARGIN_X) / (z_max - z_min), (GROUND_Y - TOP_Y) / y_max)

    def X(z):
        return MARGIN_X + (z_max - z) * scale

    def Y(y):
        return GROUND_Y - y * scale

    return boxes, wheels, scale, X, Y, tris


def _irect(x_a, y_a, x_b, y_b):
    """Integer picture rect ``(x0, y0, x1, y1)``, exclusive of the far edges.

    A panel thinner than a pixel (the upright hatch, a tailgate) is kept at
    one pixel so the part is still visible.
    """
    x0, x1 = int(round(min(x_a, x_b))), int(round(max(x_a, x_b)))
    y0, y1 = int(round(min(y_a, y_b))), int(round(max(y_a, y_b)))
    if x1 <= x0:
        x1 = x0 + 1
    if y1 <= y0:
        y1 = y0 + 1
    return x0, y0, x1, y1


def _model_rect(mn, mx, X, Y):
    """Picture rect of one model box. The nose (-z) is to the right."""
    return _irect(X(mn[2]), Y(mn[1]), X(mx[2]), Y(mx[1]))


def _tri_rect(tri, X, Y):
    """Picture bounding rect of one side-view triangle (see ``_irect``)."""
    xs = [X(p[2]) for p in tri[:3]]
    ys = [Y(p[1]) for p in tri[:3]]
    return _irect(min(xs), min(ys), max(xs), max(ys))


def _first_box(boxes, suffix):
    """The first box recorded for ``suffix`` (the hinged panel, not extras)."""
    for mn, mx, _role_name, suf in boxes:
        if suf == suffix:
            return mn, mx
    return None


def _union_rect(rects):
    """Bounding rect of ``rects``, or None when the list is empty."""
    if not rects:
        return None
    return (min(r[0] for r in rects), min(r[1] for r in rects),
            max(r[2] for r in rects), max(r[3] for r in rects))


def side_landmarks(spec):
    """Pixel landmarks of ``spec``'s right-side elevation.

    Rects are ``(x0, y0, x1, y1)`` with the far edges exclusive. ``wheels``
    is ``(cx, cy, radius)`` per axle. ``roof_y`` and ``peak_x`` name a column
    whose top pixel is the highest point of the mesh (a roof bar counts).
    ``bonnet``, ``rear`` and ``cargo`` are those parts, or None. ``door`` is
    the right-hand door panel, or, on a lorry or loader, the cab panel under
    the side glass (``MENU_DOOR_SILL``). ``window`` is the right side glass.
    """
    boxes, wheels, scale, X, Y, tris = _frame(spec)
    rects = [_model_rect(mn, mx, X, Y) for mn, mx, _role_name, _suffix in boxes]
    rects += [_tri_rect(tri, X, Y) for tri in tris]
    wheel_px = [(X(z), Y(radius), radius * scale) for z, radius in wheels]

    def rect_for(suffix):
        found = _first_box(boxes, suffix)
        return _model_rect(found[0], found[1], X, Y) if found else None

    door_box = _first_box(boxes, "doorr")
    win_box = _first_box(boxes, "winr")
    if win_box is None:
        raise ValueError("%s has no right side window" % spec["name"])
    if door_box:
        door = _model_rect(door_box[0], door_box[1], X, Y)
    else:
        mn, mx = win_box
        door = _model_rect((mn[0], MENU_DOOR_SILL[spec["kind"]], mn[2]), (mx[0], mn[1], mx[2]), X, Y)
    window = _model_rect(win_box[0], win_box[1], X, Y)
    cargo = _union_rect([_model_rect(mn, mx, X, Y) for mn, mx, _r, suf in boxes if suf == "cargo"])
    roof_y = min(r[1] for r in rects)
    peak = rects[[r[1] for r in rects].index(roof_y)]
    peak_x = (peak[0] + peak[2]) // 2
    if tris:
        # A triangle's bounding rect can start a row above the first pixel
        # centre it covers, so take the peak from the rasterised outline.
        roof_y, peak_x = _raster_peak(spec)
    return {
        "door": door,
        "window": window,
        "wheels": wheel_px,
        "bonnet": rect_for("bonnet"),
        "rear": rect_for("trunk") or rect_for("tailgate"),
        "cargo": cargo,
        "roof_y": roof_y,
        "peak_x": peak_x,
        "nose_x": max(r[2] for r in rects),
        "tail_x": min(r[0] for r in rects),
    }


def _quad(rect):
    """Rectangle ``rect`` as a four-point polygon, top edge first."""
    x0, y0, x1, y1 = rect
    return [(x0, y0), (x1, y0), (x1, y1), (x0, y1)]


def _handle(door, window):
    """A small handle on the lower part of the door, inboard of the nose edge."""
    x0, y0, x1, y1 = door
    hx1 = x1 - 3
    hx0 = max(x0 + 2, hx1 - 10)
    belt = window[3]
    hy0 = min(y1 - 4, max(y0 + 2, belt + 1))
    hy1 = min(y1 - 1, hy0 + 3)
    if hx1 - hx0 < 4 or hy1 - hy0 < 2:
        return (x0 + 2, y0 + 2, min(x1 - 1, x0 + 8), min(y1 - 1, y0 + 5))
    return (hx0, hy0, hx1, hy1)


def _style_dict(spec, paint):
    """``STYLES`` entry whose polygons are ``spec``'s side elevation."""
    mark = side_landmarks(spec)
    wx0, wy0, wx1, wy1 = mark["window"]
    nose = mark["nose_x"]
    return {
        "doors": 1,
        "paint": paint,
        "door": _quad(mark["door"]),
        "window": _quad(mark["window"]),
        "quarter": [],
        # The side glass is on the one door. The back window is a thin rear
        # face, not a second door, so there is no quarter light behind it.
        "handle": _handle(mark["door"], mark["window"]),
        "wheels": [(cx, cy, r) for cx, cy, r in mark["wheels"]],
        "windscreen": [(wx0, wy0), (wx1, wy1)],
        "nose_dent": [(nose - 18, wy0), (nose - 2, wy0 + 6),
                      (nose - 2, min(108, wy1 + 18)), (nose - 14, min(112, wy1 + 26))],
        "bonnet": mark["bonnet"],
        "rear": mark["rear"],
        "landmarks": mark,
    }


def _spec_for_style(style):
    """The vehicle spec whose mesh defines ``style``."""
    from vehicles.specs import VEHICLES
    stem = _STYLE_STEM[style]
    for spec in VEHICLES:
        if spec["name"] == stem:
            return spec
    raise KeyError(style)


def _build_styles():
    """The five menu styles, one per distinct race-mesh silhouette."""
    return {key: _style_dict(_spec_for_style(key), paint) for key, _stem, paint in _STYLE_SOURCE}



def _shaders(colours, top, bottom):
    """Role name -> shader, in the picture's vertical span."""
    cargo = ((244, 244, 244), (255, 255, 255), (176, 176, 184))
    barn = ((216, 216, 224), (244, 244, 250), (140, 140, 152))

    def light(x, y):
        wobble = _noise(x, y, 4) * 8
        return (255, 228 + wobble, 150 + wobble)

    def bumper(x, y):
        wobble = _noise(x, y, 5) * 6
        return (198 + wobble, 204 + wobble, 216 + wobble)

    def dark(x, y):
        wobble = _noise(x, y, 6) * 4
        return (28 + wobble, 30 + wobble, 36 + wobble)

    def tail(x, y):
        wobble = _noise(x, y, 7) * 8
        return (220 + wobble, 40 + wobble, 36 + wobble)

    return {
        "body": _paint_shader(colours, top, bottom, 1),
        "glass": _glass_shader(top, min(bottom, top + 36)),
        "light": light,
        "bumper": bumper,
        "cargo": _paint_shader(cargo, top, bottom, 2),
        "barn": _paint_shader(barn, top, bottom, 3),
        "dark": dark,
        "tail": tail,
    }


def _fill_rect(a, rect, paint, depth, zbuf):
    """Paint ``rect`` where ``depth`` (model x of the right face) is nearest."""
    x0, y0, x1, y1 = rect
    for y in range(max(0, y0), min(a.height, y1)):
        row = y * a.width
        for x in range(max(0, x0), min(a.width, x1)):
            i = row + x
            if depth >= zbuf[i]:
                zbuf[i] = depth
                a._put(x, y, paint(x, y) if callable(paint) else paint)


def _fill_tri(a, pts, depths, paint, zbuf):
    """Paint one projected triangle, depth-tested per pixel.

    ``pts`` are three picture points and ``depths`` their model x (the
    right side is nearest, as in ``_fill_rect``). Pixel centres inside the
    triangle (edges included) are covered; depth is interpolated
    barycentrically, so a sloped panel occludes correctly.
    """
    (x0, y0), (x1, y1), (x2, y2) = pts
    area = (x1 - x0) * (y2 - y0) - (x2 - x0) * (y1 - y0)
    if abs(area) < 1e-9:
        return  # edge-on to the viewer: nothing to fill
    inv = 1.0 / area
    px0 = max(0, int(math.floor(min(x0, x1, x2))))
    px1 = min(a.width - 1, int(math.ceil(max(x0, x1, x2))))
    py0 = max(0, int(math.floor(min(y0, y1, y2))))
    py1 = min(a.height - 1, int(math.ceil(max(y0, y1, y2))))
    d0, d1, d2 = depths
    eps = -1e-7
    for py in range(py0, py1 + 1):
        cy = py + 0.5
        row = py * a.width
        for px in range(px0, px1 + 1):
            cx = px + 0.5
            w0 = ((x1 - cx) * (y2 - cy) - (x2 - cx) * (y1 - cy)) * inv
            w1 = ((x2 - cx) * (y0 - cy) - (x0 - cx) * (y2 - cy)) * inv
            w2 = 1.0 - w0 - w1
            if w0 < eps or w1 < eps or w2 < eps:
                continue
            depth = w0 * d0 + w1 * d1 + w2 * d2
            i = row + px
            if depth >= zbuf[i]:
                zbuf[i] = depth
                a._put(px, py, paint(px, py) if callable(paint) else paint)


def _raster_peak(spec):
    """``(roof_y, peak_x)``: top row of the rasterised side view and the middle of its run.

    Uses the same ``_raster`` the picture does, so the landmark matches the
    drawn mask pixel for pixel.
    """
    probe = Art(192, 128)
    flat = {role: (255, 255, 255) for role in ("body", "glass", "light", "bumper", "cargo", "barn", "dark", "tail")}
    _raster(probe, spec, flat, set())
    for y in range(probe.height):
        row = [x for x in range(probe.width) if probe.mask[y * probe.width + x]]
        if row:
            return y, row[len(row) // 2]
    raise ValueError("%s side view is empty" % spec["name"])


def _raster(a, spec, shaders, skip):
    """Draw ``spec``'s boxes and mesh triangles. ``skip`` is a set of part
    suffixes to leave out (the open door and its glass)."""
    boxes, _wheels, _scale, X, Y, tris = _frame(spec)
    zbuf = [-1e9] * (a.width * a.height)
    for mn, mx, role, suffix in boxes:
        if suffix in skip:
            continue
        _fill_rect(a, _model_rect(mn, mx, X, Y), shaders[role], mx[0], zbuf)
    for pa, pb, pc, role, suffix in tris:
        if suffix in skip:
            continue
        _fill_tri(a, [(X(p[2]), Y(p[1])) for p in (pa, pb, pc)], (pa[0], pb[0], pc[0]), shaders[role], zbuf)


def _seam(a, rect):
    """One-pixel panel edge. ``solid=False`` so a seam cannot grow the silhouette."""
    if not rect:
        return
    x0, y0, x1, y1 = rect
    a.line(x0, y0, x1 - 1, y0, SEAM, 0.9, solid=False)
    a.line(x0, y1 - 1, x1 - 1, y1 - 1, SEAM, 0.9, solid=False)
    a.line(x0, y0, x0, y1 - 1, SEAM, 0.9, solid=False)
    a.line(x1 - 1, y0, x1 - 1, y1 - 1, SEAM, 0.9, solid=False)


def _draw_livery(a, door, livery, colours):
    """Shoulder band inside the door. Livery 0 draws nothing.

    Clipped to the silhouette, so TESTCAR and COUPE (one mesh, one paint)
    can be told apart on the menu without a different outline.
    """
    if not livery:
        return
    x0, y0, x1, y1 = door
    span = max(1, y1 - y0)
    band0 = y0 + max(2, span // 5)
    band1 = min(y1 - 1, band0 + max(4, span // 3))
    held = a.clip
    a.clip = list(a.mask)
    a.rect(x0 + 2, band0, max(x0 + 3, x1 - 2), band1, colours[1])
    a.clip = held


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


def car_picture_pixels(width, height, paint="red", style="coupe", damage="intact", livery=0, spec=None):
    """RGB pixels (row-major list of (r, g, b)) of ``car_picture``."""
    return car_picture(width, height, paint, style, damage, livery, spec).px


def car_picture(width, height, paint="red", style="coupe", damage="intact", livery=0, spec=None):
    """The ``Art`` for the car picture. Its ``mask`` is the car's silhouette.

    The silhouette is the orthographic right-side view of ``spec`` (or of the
    stem that defines ``style``): body, flap panels, glass, bumpers, lights,
    cargo and wheels, scaled onto the 192 x 128 card with the nose to the
    right. Shading, glass streaks and wheel spokes are procedural. Other
    sizes are not scaled.

    ``damage`` is one of ``DOOR_DAMAGE_STATES``: "intact"; "ajar", the door
    swung open about its front hinge with the interior showing behind it; or
    "detached", the door torn off and lying on the ground. Both crashed
    states also have a crumpled nose and a cracked side window. ``livery``
    1 paints a shoulder band inside the door and does not change the mask.
    """
    if damage not in DOOR_DAMAGE_STATES:
        raise ValueError("damage must be one of %r" % (DOOR_DAMAGE_STATES,))
    if spec is None:
        spec = _spec_for_style(style)
    st = _style_dict(spec, paint)
    colours = PAINTS[paint]
    a = Art(width, height)
    a.gradient((50, 60, 86), (20, 26, 40))
    a.rect(0, 106, width, height, lambda x, y: _mix((26, 32, 46), (12, 15, 24), (y - 106) / 22.0), solid=False)
    a.line(0, 106, width - 1, 106, (70, 82, 110), 0.6, solid=False)
    for rx, ry, al in ((92, 9, 0.18), (84, 7, 0.22), (74, 5, 0.3)):
        a.ellipse(96, 110, rx, ry, (4, 5, 8), al, solid=False)

    mark = st["landmarks"]
    shaders = _shaders(colours, mark["roof_y"], GROUND_Y - 6)
    skip = set() if damage == "intact" else {"doorr", "winr"}
    _raster(a, spec, shaders, skip)
    body, glass = shaders["body"], shaders["glass"]
    door_polys = (st["door"], st["window"])
    dx0, dy0, dx1, dy1 = _bbox(st["door"])
    door_len = max(1.0, dx1 - dx0)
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
    # Panel edges of the flap parts, drawn inside the mesh outline.
    _seam(a, mark["bonnet"])
    _seam(a, mark["rear"])
    _seam(a, mark["window"])
    for cx, cy, r in st["wheels"]:
        _wheel(a, cx, cy, r)
    if damage == "intact":
        _draw_livery(a, mark["door"], livery, colours)
    if damage != "intact":
        held = a.clip
        a.clip = list(a.mask)
        _draw_crash(a, st, colours)
        a.clip = held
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


# Built last: the side views need every rasteriser above.
STYLES = _build_styles()


if __name__ == "__main__":
    import sys

    if len(sys.argv) != 2:
        sys.exit("usage: carart.py <output.png>   (contact sheet: vehicles x door states)")
    with open(sys.argv[1], "wb") as f:
        f.write(contact_sheet())
