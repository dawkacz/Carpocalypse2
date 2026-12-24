"""The realistic vehicles: modelled and photographed in Blender.

``scripts/testdata/blender/cars/build.py`` writes one folder per design
under ``assets/vehicles/<skin>/``:

- ``<skin>.obj``: every part of the vehicle as one ``o`` block, in metres
  (x right, y up, nose at -z, origin on the ground): ``body``, the hinged
  ``bonnet``, ``doorl``, ``doorr`` and ``trunk``, the bumpers ``fbmp`` and
  ``rbmp``, the panes ``winf`` ``winb`` ``winl`` ``winr``, the mudguards
  ``wingl`` ``wingr`` (each vehicle has some of these), the wheels
  ``wheel_<axle><L|R>`` and ``far``, one coarse mesh for the distance.
  ``# hinge <part>: <kind> i j k`` lines name the corners a flap swings on;
- ``skin.png``: the photographs every part wears, on one picture;
- ``tail_off.png`` ``tail_brk.png`` ``tail_rev.png`` ``tail_both.png``: the
  right-hand rear lamp unlit, braking, reversing and both;
- ``menu.png``: the picture in the car menus.

A vehicle uses such a design when its spec has a ``skin`` entry. Here the
files become the meshes, materials and crush records that ``gen_car``
writes for every vehicle; nothing in here needs Blender.
"""
import functools
import os

import brfile
from datatree import v
from lakeside.assets import read_png, write_texture
from vehicles.body_asset import ASSET_ROOT, WORLD_SCALE

# Material names in the OBJ and the ending of the vehicle's own material.
MATERIALS = {"SKIN": ".MAT", "WINDOW": "WINDOW.MAT", "TAIL": "TAIL.MAT"}
FLAPS = ("bonnet", "doorl", "doorr", "trunk")
# Parts that come off in a crash, in the order of the crush file.
LOOSE = ("fbmp", "rbmp", "winf", "winb", "winl", "winr", "wingl", "wingr")
FAR = "far"
WHEEL = "wheel_"
GLASS_SIZE = 32


class Part:
    """One ``o`` block: vertices in metres, uvs, triangles with material and
    smoothing mask, and the hinge (kind, three vertex numbers) or None."""

    def __init__(self):
        self.verts, self.uvs, self.tris, self.materials, self.smoothing, self.hinge = [], [], [], [], [], None


def asset(design, name):
    return os.path.join(ASSET_ROOT, design, name)


@functools.lru_cache(maxsize=None)
def read(design):
    """{part name: Part} of one design."""
    parts, hinges, texcoords, base, part, material, smooth = {}, {}, [], 0, None, None, 0
    with open(asset(design, design + ".obj"), encoding="ascii") as f:
        for ln in f:
            word, _, rest = ln.strip().partition(" ")
            if word == "#" and rest.startswith("hinge "):
                name, _, how = rest[6:].partition(":")
                kind, *ids = how.split()
                hinges[name] = (kind, tuple(map(int, ids)))
            elif word == "o":
                base = len(texcoords)
                part = parts[rest] = Part()
            elif word == "v":
                part.verts.append(tuple(map(float, rest.split())))
            elif word == "vt":
                texcoords.append(tuple(map(float, rest.split())))
                part.uvs.append(texcoords[-1])
            elif word == "usemtl":
                material = rest
                if material not in MATERIALS:
                    raise ValueError("%s: unknown material %r" % (design, material))
            elif word == "s":
                smooth = int(rest)
            elif word == "f":
                part.tris.append(tuple(int(q.split("/")[0]) - 1 - base for q in rest.split()))
                part.materials.append(material)
                part.smoothing.append(smooth)
    for name, hinge in hinges.items():
        parts[name].hinge = hinge
    return parts


def _add(mesh, spec, part):
    mesh.triangles([tuple(q / WORLD_SCALE for q in p) for p in part.verts], part.tris,
                   [spec["name"] + MATERIALS[m] for m in part.materials], part.smoothing, uvs=part.uvs)
    return mesh


def part_mesh(spec, name):
    """One part as a ``brfile.Mesh`` in design units."""
    return _add(brfile.Mesh(), spec, read(spec["skin"])[name])


def loose_parts(spec):
    """Names of the flaps, bumpers and panes that this design has."""
    parts = read(spec["skin"])
    return [p for p in FLAPS + LOOSE if p in parts]


def vehicle_parts(spec):
    """{actor identifier: mesh} of everything that hinges or comes off."""
    return {spec["name"].lower() + p: part_mesh(spec, p) for p in loose_parts(spec)}


def wheel_meshes(spec):
    """{(axle, "L" or "R"): mesh}, like ``body_asset.body_wheel_meshes``."""
    return {(int(p[len(WHEEL)]), p[-1]): part_mesh(spec, p) for p in read(spec["skin"]) if p.startswith(WHEEL)}


def far_mesh(spec):
    """The whole vehicle, coarsely, for the far level of detail."""
    return part_mesh(spec, FAR)


def shell_mesh(spec):
    """The undamaged vehicle without its wheels, in one mesh."""
    mesh = part_mesh(spec, "body")
    for p in loose_parts(spec):
        _add(mesh, spec, read(spec["skin"])[p])
    return mesh


def crush_lines(spec):
    """(number of records, their lines) for the crush file: flaps that swing
    open and can tear off, bumpers and panes that drop off."""
    parts, lines, names = read(spec["skin"]), [], loose_parts(spec)
    for p in names:
        ident = spec["name"].lower() + p
        if p in FLAPS:
            _, (a, b, c) = parts[p].hinge
            lines += [ident, "soft", "flap", v(a, "hinge vertex 0"), v(b, "hinge vertex 1"), v(c, "hinge vertex 2"),
                      v(0, "kev-o-flap (0 = fully detachable flap)"), "normal", "box", v(0, "smashable materials")]
        else:
            lines += [ident, "soft", "detach", "easy", "fully_detach", "box", v(0, "smashable materials")]
    return len(names), lines


def glass_pixels(size=GLASS_SIZE):
    """Window glass: see-through, with the sky mirrored towards its top and
    a slanted streak of light. Row-major (r, g, b, alpha)."""
    out = []
    for j in range(size):
        t = j / (size - 1)
        for i in range(size):
            sky = max(0.0, 1.0 - 1.35 * t)
            streak = max(0.0, 1.0 - abs((i / size + 0.55 * t) % 0.62 - 0.30) / 0.09)
            k = 0.62 * sky + 0.22 * streak
            out.append(tuple(round(a + (b - a) * k) for a, b in ((38, 196), (48, 214), (50, 226))) + (round(96 + 74 * k),))
    return out


def glass_map(spec):
    return spec["name"] + "GLASS"


def write_pixelmaps(t, spec, paint_name, tail_names):
    """The skin, the four lamp pictures and the glass below CARS/<name>/."""
    d, skin = "CARS/" + spec["name"], spec["skin"]
    write_texture(t, d, paint_name, asset(skin, "skin.png"))
    for suffix, name in tail_names.items():
        write_texture(t, d, name, asset(skin, "tail_%s.png" % suffix.lower()))
    t.image(d, glass_map(spec), GLASS_SIZE, GLASS_SIZE, rgb=glass_pixels(), argb4444=True)


def menu_pixels(spec):
    """The menu picture: (r, g, b) of 192 x 128 pixels."""
    width, height, pal, indices = read_png(asset(spec["skin"], "menu.png"))
    if (width, height) != (192, 128):
        raise ValueError("%s: menu.png is %d x %d" % (spec["skin"], width, height))
    return [pal[i][:3] for i in indices]
