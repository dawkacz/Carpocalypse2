"""Model the synthetic vehicle bodies in Blender and export them to assets/vehicles/.

Run with Blender::

    blender -b -P scripts/testdata/blender/build_vehicles.py -- [design ...]

or with the ``bpy`` module from PyPI (same Blender, no GUI; it needs the
Python version that ``bpy`` release was built for)::

    python -m pip install bpy
    python scripts/testdata/blender/build_vehicles.py [design ...] [--no-render]

With no design names every design in ``DESIGNS`` is built. Each one writes
``assets/vehicles/<design>/<design>.blend`` (the editable scene),
``<design>.obj`` (the evaluated body in design units, read by
``vehicles/body_asset.py``) and ``<design>.png`` (a Cycles preview of the
whole car). The Cursor / MCP Blender servers can open the ``.blend`` and keep
iterating; re-run this script (or export the same way) to refresh the OBJ.

A design may also model extra detachable actors (the loader's bucket): each
goes in its own ``ACTOR <suffix> (exported)`` collection and is written to
``<design>_<suffix>.obj`` (``body_asset.actor_obj_path``), with the same
conventions and its own vertex budget.

What Blender owns here is the *body actor*: the painted shell with wheel
arches and openings, pillars, roof, interior, engine bay, lights, grille,
mirrors, exhaust, flares, bars and the tyres with rims (each tyre is its own
``wheel_<axle><side>`` object, which ``vehicles/wheels.py`` moves into a
separate wheel actor so the engine can steer and spin it). The hinged and
detachable actors (bonnet, doors, trunk or tailgate, bumpers, glass panes,
lorry freight) keep their procedural boxes, because their sizes and hinge
vertices are crush data. The shell is cut around those boxes (``_openings``)
and ``_validate`` refuses a body that pokes into one of them, that leaves the
collision box, that goes under the ground, or that loses the small hinge
posts the crush loader pins each flap to.

Modelling is done in game coordinates (``P``: model units, y up, nose at -z)
and placed in Blender in metres (1 unit = 6.9 m) with Blender's usual axes:
z up, nose toward -Y (the Front view looks at the nose). Everything here is
in design units: ``vehicles/specs.py`` sizes, before ``VEHICLE_SCALE``, which
``vehicles/carfile.py`` applies when it writes the car's DATA. A scale change
needs no rebuild here.
"""
import math
import os
import sys
import warnings

import bpy  # first: bmesh and mathutils load with it
import bmesh
from mathutils import Vector

HERE = os.path.dirname(os.path.abspath(__file__))
TESTDATA = os.path.dirname(HERE)
if TESTDATA not in sys.path:
    sys.path.insert(0, TESTDATA)

import brfile  # noqa: E402
from vehicles.body_asset import (ROLES, VERTEX_BUDGET, WORLD_SCALE, actor_obj_path, asset_paths,  # noqa: E402
                                 spec_fingerprint)
from vehicles.loader import BUCKET_SUFFIX  # noqa: E402
from vehicles.mesh import LORRY_CAB_LENGTH, _add_hinge_posts, flap_panels, vehicle_cabin  # noqa: E402
from vehicles.parts import vehicle_parts  # noqa: E402
from vehicles.specs import LIGHT_Y, VEHICLES, vehicle_colours  # noqa: E402

# Design folder -> the stem whose spec it is built around. Stems that share a
# design must have the same spec_fingerprint (checked in _check_shared_specs).
DESIGNS = {
    "coupe": "TESTCAR",
    "hatchback": "HATCHBACK",
    "pickup": "PICKUP",
    "offroad": "OFFROAD",
    "lorry": "LORRY",
    "loader": "LOADER",
}

S = WORLD_SCALE  # metres per model unit


# --------------------------------------------------------------------------
# Coordinates, materials, objects
# --------------------------------------------------------------------------

def to_blender(p):
    """Game model point (x right, y up, z back) -> Blender metres (x left, y back, z up).

    The map is a proper rotation (determinant +1), so triangle winding and
    outward normals survive the round trip through ``to_game``.
    """
    x, y, z = p
    return Vector((-x * S, z * S, y * S))


def to_game(v):
    """Inverse of ``to_blender``: Blender metres -> game model units."""
    return (-v.x / S, v.z / S, v.y / S)


def _enable_nodes(block):
    """Turn on shader nodes for a material or world.

    Blender 5 always uses nodes and deprecates ``use_nodes``; older 4.x
    releases still need it set. Either way the node tree exists afterwards.
    """
    with warnings.catch_warnings():
        warnings.simplefilter("ignore", DeprecationWarning)
        block.use_nodes = True


def _srgb_to_linear(c):
    c /= 255.0
    return c / 12.92 if c <= 0.04045 else ((c + 0.055) / 1.055) ** 2.4


def make_materials(spec):
    """One Blender material per role, coloured like the game material.

    The material *name* is the role (``BODY``, ``TYRE``...): the exporter
    writes it as ``usemtl`` and ``body_asset.role_material`` maps it back to
    the vehicle's own ``.MAT``. Shading values only affect the preview.
    """
    colours = vehicle_colours(spec)
    mats = {}
    for role in ROLES:
        key = spec["name"] + (".MAT" if role == "BODY" else role + ".MAT")
        rgb = colours.get(key, 0xFF00FF)
        mat = bpy.data.materials.new(role)
        _enable_nodes(mat)
        bsdf = mat.node_tree.nodes.get("Principled BSDF")
        lin = [_srgb_to_linear(float((rgb >> s) & 0xFF)) for s in (16, 8, 0)]
        bsdf.inputs["Base Color"].default_value = (*lin, 1.0)
        rough, metal = {"BODY": (0.28, 0.0), "HUB": (0.18, 1.0), "TYRE": (0.85, 0.0),
                        "GLASS": (0.05, 0.2), "WINDOW": (0.05, 0.2)}.get(role, (0.3, 0.0))
        bsdf.inputs["Roughness"].default_value = rough
        bsdf.inputs["Metallic"].default_value = metal
        if role in ("LIGHTS", "TAIL"):
            bsdf.inputs["Emission Color"].default_value = (*lin, 1.0)
            bsdf.inputs["Emission Strength"].default_value = 1.5
        mat.diffuse_color = (*lin, 1.0)
        mats[role] = mat
    return mats


def reference_material(name, rgb):
    """Preview-only material for the procedural reference parts."""
    mat = bpy.data.materials.get(name) or bpy.data.materials.new(name)
    _enable_nodes(mat)
    bsdf = mat.node_tree.nodes.get("Principled BSDF")
    lin = [_srgb_to_linear(float((rgb >> s) & 0xFF)) for s in (16, 8, 0)]
    bsdf.inputs["Base Color"].default_value = (*lin, 1.0)
    bsdf.inputs["Roughness"].default_value = 0.3
    return mat


class Builder:
    """Creates the body objects of one design in the current scene.

    ``body`` holds exported objects, ``cutters`` the hidden boolean
    operands, ``reference`` the procedural gameplay parts (preview only).
    Every helper takes game-unit coordinates.
    """

    def __init__(self, spec, mats):
        self.spec = spec
        self.mats = mats
        scene = bpy.context.scene
        self.body = self._collection("BODY (exported)", scene.collection)
        self.cutters = self._collection("CUTTERS", scene.collection)
        self.cutters.hide_render = True
        self.cutters.hide_viewport = True
        self.reference = self._collection("GAMEPLAY PARTS (procedural reference)", scene.collection)
        self.cutter_sets = {}
        # Extra exported actors: suffix -> collection (see ``actor``).
        self.actors = {}

    def actor(self, suffix):
        """Start modelling the detachable actor ``suffix``; returns the body collection.

        Objects created after this call go into ``ACTOR <suffix> (exported)``
        until the caller restores ``b.body`` to the returned collection.
        """
        col = self._collection("ACTOR %s (exported)" % suffix, bpy.context.scene.collection)
        self.actors[suffix] = col
        body, self.body = self.body, col
        return body

    @staticmethod
    def _collection(name, parent):
        col = bpy.data.collections.new(name)
        parent.children.link(col)
        return col

    def _object(self, name, bm, role, collection=None):
        bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
        mesh = bpy.data.meshes.new(name)
        bm.to_mesh(mesh)
        bm.free()
        obj = bpy.data.objects.new(name, mesh)
        (collection or self.body).objects.link(obj)
        if role is not None:
            obj.data.materials.append(self.mats[role])
        return obj

    # -- primitives ------------------------------------------------------

    def box(self, name, mn, mx, role, bevel=0.0, collection=None):
        """Axis-aligned box from game corner ``mn`` to ``mx``; ``bevel`` rounds its edges (model units)."""
        bm = bmesh.new()
        verts = [bm.verts.new(to_blender((x, y, z))) for x in (mn[0], mx[0]) for y in (mn[1], mx[1]) for z in (mn[2], mx[2])]
        for quad in ((0, 1, 3, 2), (4, 6, 7, 5), (0, 4, 5, 1), (2, 3, 7, 6), (0, 2, 6, 4), (1, 5, 7, 3)):
            bm.faces.new([verts[i] for i in quad])
        obj = self._object(name, bm, role, collection)
        if bevel:
            self.bevel(obj, bevel, segments=1)
        return obj

    def loft(self, name, sections, role, bevel=0.0, cap=True):
        """Closed skin through cross-sections ``[(z, [(x, y), ...]), ...]`` ordered by z.

        Every outline has the same point count, going round the section in
        the same direction. The two ends are capped with n-gons.
        """
        bm = bmesh.new()
        rings = [[bm.verts.new(to_blender((x, y, z))) for x, y in outline] for z, outline in sections]
        n = len(rings[0])
        for a, b in zip(rings, rings[1:]):
            for i in range(n):
                j = (i + 1) % n
                bm.faces.new((a[i], a[j], b[j], b[i]))
        if cap:
            bm.faces.new(rings[0])
            bm.faces.new(list(reversed(rings[-1])))
        obj = self._object(name, bm, role)
        if bevel:
            self.bevel(obj, bevel)
        return obj

    def cylinder(self, name, a, b, radius, role, segments=16, bevel=0.0, phase=0.0):
        """Closed cylinder between game points ``a`` and ``b``."""
        pa, pb = to_blender(a), to_blender(b)
        axis = (pb - pa).normalized()
        helper = Vector((0, 0, 1)) if abs(axis.z) < 0.9 else Vector((1, 0, 0))
        u = axis.cross(helper).normalized()
        w = axis.cross(u).normalized()
        bm = bmesh.new()
        rings = []
        for centre in (pa, pb):
            ring = []
            for k in range(segments):
                ang = phase + 2 * math.pi * k / segments
                ring.append(bm.verts.new(centre + (u * math.cos(ang) + w * math.sin(ang)) * radius * S))
            rings.append(ring)
        for k in range(segments):
            j = (k + 1) % segments
            bm.faces.new((rings[0][k], rings[0][j], rings[1][j], rings[1][k]))
        bm.faces.new(rings[0])
        bm.faces.new(list(reversed(rings[1])))
        obj = self._object(name, bm, role)
        if bevel:
            self.bevel(obj, bevel, segments=1, angle=60)
        return obj

    def tetra(self, name, centre, half, role):
        """A tiny tetrahedron (4 vertices) around game ``centre``, ``half`` units across."""
        cx, cy, cz = centre
        pts = [(cx + half, cy + half, cz + half), (cx - half, cy - half, cz + half),
               (cx - half, cy + half, cz - half), (cx + half, cy - half, cz - half)]
        bm = bmesh.new()
        verts = [bm.verts.new(to_blender(p)) for p in pts]
        for tri in ((0, 1, 2), (0, 3, 1), (0, 2, 3), (1, 3, 2)):
            bm.faces.new([verts[i] for i in tri])
        return self._object(name, bm, role)

    def prism_x(self, name, poly_zy, x0, x1, roles, cap_role=None):
        """A side-view polygon extruded across x from ``x0`` to ``x1``.

        ``poly_zy`` is a simple polygon of game ``(z, y)`` points (either
        direction; concave is fine, the exporter triangulates the caps).
        ``roles`` is one role for every side face, or a list with the role
        of the face from point i to point i+1. ``cap_role`` fills both ends
        (default: the first side role). Used for the bucket shell, side
        plates and teeth, whose shapes are not boxes.
        """
        n = len(poly_zy)
        side_roles = [roles] * n if isinstance(roles, str) else list(roles)
        cap_role = cap_role or side_roles[0]
        used = []
        for role in side_roles + [cap_role]:
            if role not in used:
                used.append(role)
        bm = bmesh.new()
        ends = [[bm.verts.new(to_blender((x, y, z))) for z, y in poly_zy] for x in (x0, x1)]
        for i in range(n):
            j = (i + 1) % n
            face = bm.faces.new((ends[0][i], ends[0][j], ends[1][j], ends[1][i]))
            face.material_index = used.index(side_roles[i])
        for ring in (ends[0], list(reversed(ends[1]))):
            face = bm.faces.new(ring)
            face.material_index = used.index(cap_role)
        obj = self._object(name, bm, None)
        for role in used:
            obj.data.materials.append(self.mats[role])
        return obj

    def lathe_x(self, name, centre_yz, profile, bands, cap_roles, segments, lugs=None):
        """Solid of revolution about the x axis through (y, z) = ``centre_yz``.

        ``profile`` is ``[(x, radius), ...]``; ``bands[i]`` is the role of the
        faces between profile points i and i+1 (``"SPOKES"`` alternates HUB
        and TYRE round the ring); ``cap_roles`` fill the first and last ring.
        ``lugs`` optionally gives each ring ``(depth, parity)`` or ``None``:
        ring vertices with ``k % 2 == parity`` sit ``depth`` (a fraction of
        the radius) lower, so alternating parities on neighbouring rings make
        a zig-zag tread without extra vertices.
        The object gets one material slot per role used.
        """
        cy, cz = centre_yz
        roles = []
        for role in list(bands) + list(cap_roles):
            for r in (("HUB", "TYRE") if role == "SPOKES" else (role,)):
                if r not in roles:
                    roles.append(r)
        bm = bmesh.new()
        rings = []
        for i, (x, rad) in enumerate(profile):
            lug = lugs[i] if lugs else None
            ring = []
            for k in range(segments):
                rk = rad * (1.0 - lug[0]) if lug and k % 2 == lug[1] else rad
                ang = 2 * math.pi * k / segments
                ring.append(bm.verts.new(to_blender((x, cy + rk * math.sin(ang), cz + rk * math.cos(ang)))))
            rings.append(ring)
        for band, (a, c) in zip(bands, zip(rings, rings[1:])):
            for k in range(segments):
                j = (k + 1) % segments
                face = bm.faces.new((a[k], a[j], c[j], c[k]))
                role = ("HUB", "TYRE")[k % 2] if band == "SPOKES" else band
                face.material_index = roles.index(role)
        first = bm.faces.new(rings[0])
        first.material_index = roles.index(cap_roles[0])
        last = bm.faces.new(list(reversed(rings[-1])))
        last.material_index = roles.index(cap_roles[1])
        obj = self._object(name, bm, None)
        for role in roles:
            obj.data.materials.append(self.mats[role])
        return obj

    def arc_band(self, name, centre_yz, x0, x1, r_in, r_out, a0, a1, role, steps=4):
        """Curved strip over a wheel (a fender flare or mudguard).

        The strip lies between radii ``r_in`` and ``r_out`` around the axle
        at (y, z) = ``centre_yz``, from ``x0`` to ``x1``, swept from angle
        ``a0`` to ``a1`` degrees (0 = toward +z, 90 = straight up).
        """
        cy, cz = centre_yz
        bm = bmesh.new()
        rings = []
        for k in range(steps + 1):
            ang = math.radians(a0 + (a1 - a0) * k / steps)
            dy, dz = math.sin(ang), math.cos(ang)
            ring = [bm.verts.new(to_blender((x, cy + r * dy, cz + r * dz)))
                    for x, r in ((x0, r_in), (x1, r_in), (x1, r_out), (x0, r_out))]
            rings.append(ring)
        for a, b in zip(rings, rings[1:]):
            for i in range(4):
                j = (i + 1) % 4
                bm.faces.new((a[i], a[j], b[j], b[i]))
        bm.faces.new(rings[0])
        bm.faces.new(list(reversed(rings[-1])))
        return self._object(name, bm, role)

    def torus(self, name, centre, axis, radius, tube, role, major=14, minor=4):
        """A ring (steering wheel) around game ``axis`` through game ``centre``."""
        c = to_blender(centre)
        ax = (to_blender(axis) - to_blender((0, 0, 0))).normalized()
        helper = Vector((0, 0, 1)) if abs(ax.z) < 0.9 else Vector((1, 0, 0))
        u = ax.cross(helper).normalized()
        w = ax.cross(u).normalized()
        bm = bmesh.new()
        rings = []
        for i in range(major):
            a = 2 * math.pi * i / major
            radial = u * math.cos(a) + w * math.sin(a)
            centre_i = c + radial * radius * S
            rings.append([bm.verts.new(centre_i + (radial * math.cos(2 * math.pi * j / minor)
                                                   + ax * math.sin(2 * math.pi * j / minor)) * tube * S)
                          for j in range(minor)])
        for i in range(major):
            a, b = rings[i], rings[(i + 1) % major]
            for j in range(minor):
                k = (j + 1) % minor
                bm.faces.new((a[j], a[k], b[k], b[j]))
        return self._object(name, bm, role)

    # -- modifiers -------------------------------------------------------

    @staticmethod
    def bevel(obj, width, segments=2, angle=35):
        """Live Bevel modifier (``width`` in model units) on edges sharper than ``angle``."""
        mod = obj.modifiers.new("Bevel", "BEVEL")
        mod.width = width * S
        mod.segments = segments
        mod.limit_method = "ANGLE"
        mod.angle_limit = math.radians(angle)
        mod.harden_normals = False
        return mod

    def cut(self, obj, cutter_name, mn, mx=None, cylinder=None):
        """Subtract a hidden box (``mn``..``mx``) or cylinder (``(a, b, r)``) from ``obj``.

        Cutters of one object share a collection and one Exact boolean, so
        the shell stays a single editable object with live modifiers.
        """
        key = obj.name
        if key not in self.cutter_sets:
            col = self._collection("cut " + obj.name, self.cutters)
            self.cutter_sets[key] = col
            mod = obj.modifiers.new("Openings", "BOOLEAN")
            mod.operation = "DIFFERENCE"
            mod.operand_type = "COLLECTION"
            mod.collection = col
            mod.solver = "EXACT"
        col = self.cutter_sets[key]
        if cylinder is not None:
            a, b, r = cylinder
            cutter = self.cylinder(cutter_name, a, b, r, None, segments=10, phase=math.pi / 10)
        else:
            cutter = self.box(cutter_name, mn, mx, None)
        self.body.objects.unlink(cutter)
        col.objects.link(cutter)
        cutter.display_type = "WIRE"
        return cutter


# --------------------------------------------------------------------------
# Shared body pieces
# --------------------------------------------------------------------------

def outline(hw_bot, hw_top, y0, y1, ch_top, ch_bot):
    """Eight-point cross-section (x, y): a trapezoid with chamfered corners.

    ``hw_bot`` / ``hw_top`` are the half widths at the bottom and top edge
    (``hw_top < hw_bot`` gives tumblehome); ``ch_*`` cut the corners.
    """
    return [
        (hw_bot - ch_bot, y0), (hw_bot, y0 + ch_bot), (hw_top, y1 - ch_top), (hw_top - ch_top, y1),
        (-(hw_top - ch_top), y1), (-hw_top, y1 - ch_top), (-hw_bot, y0 + ch_bot), (-(hw_bot - ch_bot), y0),
    ]


def tub(b, table, bevel=0.0):
    """The lower shell from a section table ``[(z, hw_bot, hw_top, y0, y1, ch_top, ch_bot)]``."""
    sections = [(z, outline(hb, ht, y0, y1, ct, cb)) for z, hb, ht, y0, y1, ct, cb in table]
    return b.loft("shell", sections, "BODY", bevel=bevel)


def _openings(b, shell, spec, cabin_cut=True, bays=True):
    """Cut the shell where the procedural actors go.

    Each flap panel gets an opening 2 mm larger than its box, open on its
    outward side (lids upward, doors sideways, rear panels backward). Top
    lids also get a bay under them (engine, boot). The cabin is hollowed
    from the door sills up, so the glass panes and doors close it.
    """
    panels = flap_panels(spec)
    gap = 0.002
    for p in panels:
        mn, mx = list(p["mn"]), list(p["mx"])
        dims = [mx[k] - mn[k] for k in range(3)]
        axis = dims.index(min(dims))
        lo = [mn[k] - gap for k in range(3)]
        hi = [mx[k] + gap for k in range(3)]
        outward = 1 if axis == 1 or (mn[axis] + mx[axis]) > 0 else -1
        if outward > 0:
            lo[axis], hi[axis] = mn[axis] - 0.003, 1.0
        else:
            lo[axis], hi[axis] = -1.0, mx[axis] + 0.003
        if p["suffix"] in ("doorl", "doorr"):
            lo[1] = p["mn"][1] - 0.002  # down to the sill
        b.cut(shell, "open " + p["suffix"], tuple(lo), tuple(hi))
        if bays and axis == 1:
            inset = 0.008
            floor = b.spec["radius"] * 0.6 + 0.016
            b.cut(shell, "bay " + p["suffix"], (mn[0] + inset, floor, mn[2] + inset),
                  (mx[0] - inset, 1.0, mx[2] - inset))
    if cabin_cut and panels:
        (cx0, _cy0, cz0), (cx1, _cy1, cz1) = vehicle_cabin(spec)
        sill = _sill(spec)
        b.cut(shell, "cabin", (cx0, sill, cz0), (cx1, 1.0, cz1))


def _arches(b, shell, spec, clearance=0.006, drop=0.004, from_x=None):
    """Wheel wells: a cylinder per axle and side, a little larger than the tyre."""
    r = spec["radius"]
    x_in = from_x if from_x is not None else spec["body_x"] * 0.6
    for i, z in enumerate(spec["axles"]):
        for side in (-1, 1):
            b.cut(shell, "arch %d%s" % (i, "LR"[side > 0]), None,
                  cylinder=((side * x_in, r - drop, z), (side * 0.4, r - drop, z), r + clearance))


def _sill(spec):
    """Height the cabin floor and door openings start at (just under the doors)."""
    return [p for p in flap_panels(spec) if p["suffix"] == "doorl"][0]["mn"][1] - 0.002


def wheels(b, spec, segments=10):
    """Tyres turned on a lathe: chamfered tread, sidewall, five-spoke rim and cap.

    One object per wheel, so the ring shared by tyre and rim is stored once
    (vertices are the budget: see ``VERTEX_BUDGET``). The rim face alternates
    chrome and dark segments, which reads as five spokes with ten segments.
    The tyre spans x = body_x .. body_x + 0.9 r (like the old octagons), so
    the collision wheels and the visible ones still line up.
    """
    r, bx = spec["radius"], spec["body_x"]
    w = r * 0.9
    for i, z in enumerate(spec["axles"]):
        for side in (-1, 1):
            tag = "%d%s" % (i, "LR"[side > 0])
            # (x offset from the body side, radius) from the inner face outward.
            profile = [(0.0, 0.84 * r), (0.15 * w, r), (0.85 * w, r), (w, 0.82 * r),
                       (w + 0.0012, 0.64 * r), (w + 0.0028, 0.22 * r)]
            bands = ["TYRE", "TYRE", "TYRE", "TYRE", "SPOKES"]
            b.lathe_x("wheel " + tag, (r, z), [(side * (bx + dx), rad) for dx, rad in profile], bands,
                      cap_roles=("TYRE", "HUB"), segments=segments)


def hinge_posts(b, spec):
    """The crush loader's flap anchors, at exactly the procedural positions.

    ``InitPhysCrushDataCB`` pins each flap to the body vertex nearest its
    hinge vertices; these small tetrahedra, centred on the cubes
    ``vehicles.mesh._add_hinge_posts`` places, keep that vertex on the
    panel's own edge rather than on a wheel. Four vertices each instead of
    a cube's eight keeps them cheap against ``VERTEX_BUDGET``.
    """
    probe = brfile.Mesh()
    _add_hinge_posts(probe, spec, spec["name"] + ".MAT")
    for i, part in enumerate(probe.parts):
        _kind, mn, mx, _mat = part
        c = [(mn[k] + mx[k]) / 2 for k in range(3)]
        h = (mx[0] - mn[0]) / 2
        b.tetra("pin_%02d" % i, c, h, "BODY")


def cabin_interior(b, spec, rear_bench=False):
    """Carpet, two bucket seats, a dash with a gauge pod and a steering wheel."""
    (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    sill = _sill(spec)
    length, width, height = cz1 - cz0, cx1 - cx0, cy1 - cy0
    b.box("carpet", (cx0 + 0.006, sill, cz0 + 0.006), (cx1 - 0.006, sill + 0.003, cz1 - 0.006), "TYRE")
    seat_x, seat_w = width * 0.24, width * 0.15
    cushion = (cz0 + 0.40 * length, cz0 + 0.62 * length)
    if length > 0.3:
        cushion = (cz0 + 0.22 * length, cz0 + 0.38 * length)
    back_top = sill + 0.72 * height
    for side in (-1, 1):
        x = side * seat_x
        b.box("seat %s" % "LR"[side > 0], (x - seat_w, sill, cushion[0]), (x + seat_w, sill + 0.22 * height, cushion[1]),
              "TYRE")
        b.box("seatback %s" % "LR"[side > 0], (x - seat_w * 0.95, sill + 0.1 * height, cushion[1]),
              (x + seat_w * 0.95, back_top, cushion[1] + 0.012), "TYRE")
        b.box("headrest %s" % "LR"[side > 0], (x - seat_w * 0.55, back_top, cushion[1] + 0.002),
              (x + seat_w * 0.55, back_top + 0.12 * height, cushion[1] + 0.01), "TYRE")
    if rear_bench:
        z0, z1 = cz0 + 0.62 * length, cz0 + 0.80 * length
        b.box("bench", (-width * 0.4, sill, z0), (width * 0.4, sill + 0.2 * height, z1), "TYRE")
        b.box("bench back", (-width * 0.4, sill, z1), (width * 0.4, sill + 0.62 * height, z1 + 0.014), "TYRE")
    dash_z = (cz0 + 0.006, cz0 + 0.006 + max(0.022, 0.11 * length))
    dash_top = sill + 0.45 * height
    b.box("dash", (cx0 + 0.004, sill, dash_z[0]), (cx1 - 0.004, dash_top, dash_z[1]), "TYRE")
    b.box("gauges", (-seat_x - seat_w * 0.8, dash_top, dash_z[0] + 0.004), (-seat_x + seat_w * 0.8, dash_top + 0.006,
          dash_z[1] - 0.002), "HUB")
    b.torus("steering wheel", (-seat_x, dash_top + 0.04 * height, dash_z[1] + 0.006), (0, 0.55, 1.0),
            seat_w * 0.75, 0.0018, "TYRE", major=8, minor=3)


def windscreen_frames(b, spec):
    """Body-colour frames round the front and back panes, inside the cabin box.

    The panes (``winf`` / ``winb``) are detachable actors on the cabin faces;
    a header and two pillars per pane fill the strip between pane and roof
    and the pane edges, so the cabin reads as closed with the panes in place.
    """
    (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    sill = _sill(spec)
    t, m = 0.006, 0.012  # frame depth; pane margin (parts._classic_boxes)
    for tag, z0, z1 in (("front", cz0, cz0 + t), ("back", cz1 - t, cz1)):
        b.box("header " + tag, (cx0, cy1 - m, z0), (cx1, cy1, z1), "BODY")
        for side in (-1, 1):
            x0, x1 = sorted((side * (cx1 - m), side * cx1))
            b.box("pillar %s %s" % (tag, "LR"[side > 0]), (x0, sill, z0), (x1, cy1, z1), "BODY")


def roof(b, spec, z0, z1, top, overhang=0.006, chamfer=0.006):
    """Roof slab over the cabin with tumblehome and raked front and back edges."""
    (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    hw = cx1 + overhang
    y0 = cy1
    full = outline(hw, hw - 0.007, y0, top, 0.006, 0.001)
    low = outline(hw - 0.003, hw - 0.01, y0, y0 + (top - y0) * 0.45, 0.004, 0.001)
    return b.loft("roof", [(z0, low), (z0 + chamfer, full), (z1 - chamfer * 0.6, full), (z1, low)], "BODY")


def mirrors(b, spec, z, y, reach):
    """Door mirrors on the A pillars: a stalk, a painted head and the glass facing back."""
    (cx0, _cy0, _cz0), (cx1, _cy1, _cz1) = vehicle_cabin(spec)
    for side in (-1, 1):
        tag = "LR"[side > 0]
        x0, x1 = sorted((side * cx1, side * (cx1 + reach * 0.45)))
        b.box("mirror stalk " + tag, (x0, y, z - 0.003), (x1, y + 0.004, z), "TYRE")
        hx0, hx1 = sorted((side * (cx1 + reach * 0.4), side * (cx1 + reach)))
        b.box("mirror " + tag, (hx0, y - 0.004, z - 0.008), (hx1, y + 0.011, z + 0.0015), "BODY")


def nose_and_tail(b, spec, front_z, rear_z, light_w=0.04, grille_w=None, tail_y=None, round_lamps=False):
    """Headlights, a grille with a chrome bar, and tail-light clusters."""
    ly = LIGHT_Y[spec["kind"]]
    bx = spec["body_x"]
    gw = grille_w if grille_w is not None else bx - light_w - 0.016
    for side in (-1, 1):
        tag = "LR"[side > 0]
        xi, xo = sorted((side * (gw + 0.008), side * (gw + 0.008 + light_w)))
        if round_lamps:
            xc = (xi + xo) / 2
            b.cylinder("headlight " + tag, (xc, ly + 0.01, front_z + 0.003), (xc, ly + 0.01, front_z - 0.0035), 0.011,
                       "LIGHTS", segments=8)
        else:
            b.box("headlight " + tag, (xi, ly, front_z - 0.0035), (xo, ly + 0.018, front_z + 0.003), "LIGHTS")
        ty = tail_y if tail_y is not None else ly + 0.004
        b.box("tail light " + tag, (xi, ty, rear_z - 0.003), (xo, ty + 0.016, rear_z + 0.0035), "TAIL")
    b.box("grille", (-gw, ly + 0.001, front_z - 0.0015), (gw, ly + 0.017, front_z + 0.004), "TYRE")
    for k, gy in enumerate((ly + 0.006, ly + 0.012)):
        b.box("grille bar %d" % k, (-gw + 0.003, gy, front_z - 0.0025), (gw - 0.003, gy + 0.002, front_z), "HUB")


def exhaust(b, spec, x, y, z_from, z_to, radius=0.0045):
    """Tail pipe along z (chrome)."""
    b.cylinder("exhaust", (x, y, z_from), (x, y, z_to), radius, "HUB", segments=6)


def engine(b, spec):
    """Engine block, rocker cover and air filter in the bay under the bonnet."""
    bonnet = [p for p in flap_panels(spec) if p["suffix"] == "bonnet"][0]
    (bx0, by0, bz0), (bx1, _by1, bz1) = bonnet["mn"], bonnet["mx"]
    top = by0 - 0.006
    floor = spec["radius"] * 0.6 + 0.016
    w = (bx1 - bx0) * 0.24
    b.box("engine", (-w, floor, bz0 + 0.03), (w, top - 0.006, bz1 - 0.03), "TYRE")
    b.box("rocker cover", (-w * 0.7, top - 0.006, bz0 + 0.04), (w * 0.7, top - 0.001, bz1 - 0.05), "HUB")
    b.box("radiator", (bx0 + 0.012, floor, bz0 + 0.012), (bx1 - 0.012, top - 0.002, bz0 + 0.02), "TYRE")


# --------------------------------------------------------------------------
# Designs
# --------------------------------------------------------------------------

def design_coupe(b, spec, hatch=False):
    """Low wedge coupe (TESTCAR, COUPE) or, with ``hatch``, the HATCHBACK.

    Fenders flare to body_x round the wheels and pull in to the door skins
    (|x| = 0.1135) along the cabin, so the doors sit flush. Bonnet and boot
    lid drop into openings level with the fender tops.
    """
    (_x0, _y0, z0), (_x1, y1, z1) = spec["min"], spec["max"]
    bx, r = spec["body_x"], spec["radius"]
    yb = r * 0.6
    top = 0.097
    rear_top = 0.0985 if hatch else 0.0995
    dw = 0.1135  # door-skin half width (doors are 0.101..0.113)
    table = [
        (z0 + 0.002, bx - 0.022, bx - 0.026, 0.047, 0.086, 0.006, 0.004),
        (z0 + 0.021, bx - 0.008, bx - 0.012, yb + 0.001, top - 0.004, 0.008, 0.006),
        (z0 + 0.038, bx, bx - 0.004, yb, top, 0.008, 0.007),
        (-0.17, bx, bx - 0.004, yb, top, 0.008, 0.007),
        (-0.135, dw, dw - 0.0025, yb, top, 0.006, 0.007),
        (0.135, dw, dw - 0.0025, yb, top, 0.006, 0.007),
        (0.17, bx, bx - 0.004, yb, rear_top, 0.008, 0.007),
        (z1 - 0.038, bx, bx - 0.004, yb, rear_top, 0.008, 0.007),
        (z1 - 0.021, bx - 0.006, bx - 0.01, yb + 0.001, rear_top + (0.0 if hatch else 0.003), 0.006, 0.006),
        (z1 - 0.002, bx - 0.016, bx - 0.02, 0.047, rear_top - 0.003, 0.004, 0.004),
    ]
    shell = tub(b, table)
    _openings(b, shell, spec)
    _arches(b, shell, spec)
    for i, z in enumerate(spec["axles"]):
        for side in (-1, 1):
            b.arc_band("flare %d%s" % (i, "LR"[side > 0]), (r - 0.004, z), side * (bx - 0.003), side * (bx + 0.012),
                       r + 0.006, r + 0.011, 18, 162, "BODY")
    (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    roof(b, spec, cz0 - 0.004, cz1, y1)
    windscreen_frames(b, spec)
    cabin_interior(b, spec, rear_bench=True)
    engine(b, spec)
    nose_and_tail(b, spec, z0, z1)
    mirrors(b, spec, cz0 - 0.0015, 0.104, 0.03)
    b.box("side skirt L", (-bx - 0.002, yb, -0.16), (-dw + 0.002, yb + 0.01, 0.16), "TYRE")
    b.box("side skirt R", (dw - 0.002, yb, -0.16), (bx + 0.002, yb + 0.01, 0.16), "TYRE")
    exhaust(b, spec, -0.07, yb + 0.006, z1 - 0.03, z1 + 0.004)
    if hatch:
        # Roof-end spoiler lip. It stops short of the upright hatch (z >= 0.172)
        # so the hatch still sets the outline on its own column of the menu art.
        b.loft("roof spoiler", [
            (cz1 - 0.02, outline(cx1, cx1 - 0.004, y1 - 0.003, y1 + 0.001, 0.001, 0.0)),
            (cz1 + 0.0012, outline(cx1 + 0.002, cx1 - 0.002, y1 - 0.004, y1 + 0.005, 0.002, 0.0)),
        ], "BODY")
    else:
        exhaust(b, spec, 0.07, yb + 0.006, z1 - 0.03, z1 + 0.004)
        # Ducktail lip on the boot's trailing edge.
        b.loft("ducktail", [
            (z1 - 0.013, outline(bx - 0.012, bx - 0.016, rear_top - 0.001, rear_top + 0.004, 0.002, 0.0)),
            (z1 - 0.003, outline(bx - 0.016, bx - 0.02, rear_top - 0.003, rear_top + 0.006, 0.002, 0.0)),
        ], "BODY")
    wheels(b, spec)
    hinge_posts(b, spec)


def design_hatchback(b, spec):
    """HATCHBACK: the coupe tub with a taller cabin, upright hatch and a roof-end spoiler lip."""
    design_coupe(b, spec, hatch=True)


def design_pickup(b, spec):
    """PICKUP / FLATBED: cab with a long bonnet, an open bed with wheel tubs and a sports bar."""
    (_x0, _y0, z0), (_x1, y1, z1) = spec["min"], spec["max"]
    bx, r = spec["body_x"], spec["radius"]
    yb = 0.035
    top = 0.1155
    bed_top = 0.158
    dw = 0.1235
    (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    table = [
        (z0 + 0.002, bx - 0.017, bx - 0.021, 0.072, 0.108, 0.006, 0.004),
        (z0 + 0.021, bx - 0.007, bx - 0.011, yb + 0.003, top - 0.003, 0.007, 0.006),
        (z0 + 0.04, bx, bx - 0.004, yb, top, 0.007, 0.007),
        (-0.19, bx, bx - 0.004, yb, top, 0.007, 0.007),
        (-0.168, dw, dw - 0.002, yb, top, 0.006, 0.007),
        (cz1 + 0.006, dw, dw - 0.002, yb, top, 0.006, 0.007),
        (cz1 + 0.014, bx, bx - 0.002, yb, bed_top, 0.004, 0.007),
        (z1 - 0.0225, bx, bx - 0.002, yb, bed_top, 0.004, 0.007),
        (z1 - 0.002, bx - 0.004, bx - 0.006, 0.075, 0.110, 0.003, 0.004),
    ]
    shell = tub(b, table)
    _openings(b, shell, spec)
    floor = 0.106
    b.cut(shell, "bed", (-bx + 0.015, floor, cz1 + 0.02), (bx - 0.015, 1.0, z1 - 0.019))
    _arches(b, shell, spec)
    # Wheel tubs inside the bed over the rear axle.
    rz = spec["axles"][-1]
    for side in (-1, 1):
        x0, x1 = sorted((side * (bx - 0.015), side * (bx - 0.04)))
        b.box("wheel tub " + "LR"[side > 0], (x0, floor, rz - r - 0.004), (x1, floor + 0.024, rz + r + 0.004), "BODY")
        b.arc_band("flare 1" + "LR"[side > 0], (r - 0.004, rz), side * (bx - 0.002), side * (bx + 0.01),
                   r + 0.006, r + 0.012, 15, 165, "BODY")
    b.arc_band("flare 0L", (r - 0.004, spec["axles"][0]), -(bx - 0.002), -(bx + 0.01), r + 0.006, r + 0.012, 15, 165, "BODY")
    b.arc_band("flare 0R", (r - 0.004, spec["axles"][0]), bx - 0.002, bx + 0.01, r + 0.006, r + 0.012, 15, 165, "BODY")
    # Sports bar behind the cab (dark tube hoop on the bed rails).
    bar_z = cz1 + 0.05
    for side in (-1, 1):
        b.cylinder("bar post " + "LR"[side > 0], (side * (bx - 0.008), bed_top, bar_z), (side * (bx - 0.012), cy1 + 0.004, bar_z),
                   0.0045, "TYRE", segments=6)
    b.cylinder("bar top", (-(bx - 0.012), cy1 + 0.004, bar_z), (bx - 0.012, cy1 + 0.004, bar_z), 0.0045, "TYRE", segments=6)
    roof(b, spec, cz0 - 0.006, cz1 + 0.004, y1)
    windscreen_frames(b, spec)
    cabin_interior(b, spec)
    engine(b, spec)
    nose_and_tail(b, spec, z0, z1 - 0.019, light_w=0.032, tail_y=0.118, round_lamps=True)
    # Chrome grille surround on the tall pickup nose.
    ly = LIGHT_Y[spec["kind"]]
    b.box("grille surround", (-0.068, ly - 0.004, z0 - 0.001), (0.068, ly + 0.022, z0 + 0.004), "HUB")
    mirrors(b, spec, cz0 - 0.0015, 0.128, 0.032)
    exhaust(b, spec, 0.08, yb + 0.006, z1 - 0.06, z1 - 0.0215)
    for side in (-1, 1):
        x0, x1 = sorted((side * (dw - 0.002), side * (bx + 0.012)))
        b.box("step " + "LR"[side > 0], (x0, yb + 0.004, cz0 + 0.01), (x1, yb + 0.012, cz1 - 0.01), "TYRE")
    wheels(b, spec)
    hinge_posts(b, spec)


def design_offroad(b, spec):
    """OFFROAD: upright 4x4 with flares, side steps, bull bar, snorkel and a lamp-laden roof rack."""
    z0 = spec["min"][2]
    r = spec["radius"]
    yb = 0.05
    top = 0.163
    dw = 0.1335  # doors reach 0.133, past body_x
    (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    tail = [p for p in flap_panels(spec) if p["suffix"] == "tailgate"][0]
    table = [
        (z0 + 0.001, dw - 0.016, dw - 0.02, 0.097, 0.152, 0.006, 0.004),
        (z0 + 0.021, dw - 0.003, dw - 0.006, yb, top - 0.002, 0.006, 0.006),
        (z0 + 0.04, dw, dw - 0.003, yb, top, 0.006, 0.006),
        (tail["mn"][2] - 0.012, dw, dw - 0.003, yb, top, 0.006, 0.006),
        (tail["mn"][2] - 0.001, dw - 0.005, dw - 0.008, yb + 0.004, top, 0.005, 0.006),
    ]
    shell = tub(b, table)
    _openings(b, shell, spec)
    _arches(b, shell, spec, clearance=0.008, drop=0.004)
    for i, z in enumerate(spec["axles"]):
        for side in (-1, 1):
            b.arc_band("flare %d%s" % (i, "LR"[side > 0]), (r - 0.004, z), side * (dw - 0.004), side * (dw + 0.018),
                       r + 0.008, r + 0.018, 8, 172, "TYRE")
    roof(b, spec, cz0 - 0.006, tail["mn"][2], 0.275, chamfer=0.008)
    windscreen_frames(b, spec)
    cabin_interior(b, spec)
    engine(b, spec)
    nose_and_tail(b, spec, z0, tail["mn"][2] - 0.001, light_w=0.03, tail_y=0.11, round_lamps=True)
    mirrors(b, spec, cz0 - 0.0015, 0.17, 0.03)
    # Roof rack: two cross bars and four spot lamps facing forward.
    rack_y = 0.279
    for k, z in enumerate((-0.05, 0.2)):
        b.box("rack bar %d" % k, (-0.122, 0.275, z - 0.006), (0.122, 0.285, z + 0.006), "TYRE")
    for k, x in enumerate((-0.075, -0.028, 0.028, 0.075)):
        b.cylinder("spot lamp %d" % k, (x, rack_y + 0.004, -0.054), (x, rack_y + 0.004, -0.066), 0.008, "LIGHTS",
                   segments=6, phase=math.pi / 6)
    # Bull bar ahead of the bumper (bumper box is z -0.33..-0.31, y 0.06..0.095).
    bz = z0 - 0.0055
    for x in (-0.07, 0.07):
        b.cylinder("bull bar post %+.2f" % x, (x, 0.045, bz), (x, 0.15, bz), 0.0045, "TYRE", segments=6)
    b.cylinder("bull bar top", (-0.085, 0.15, bz), (0.085, 0.15, bz), 0.0045, "TYRE", segments=6)
    # Snorkel up the right A pillar (outside the door, ahead of the door's front edge).
    sx, sz = dw - 0.004, cz0 - 0.012
    b.cylinder("snorkel", (sx, top - 0.004, sz), (sx, 0.268, sz), 0.0045, "TYRE", segments=6)
    b.box("snorkel head", (sx - 0.006, 0.264, sz - 0.012), (sx + 0.006, 0.274, sz + 0.005), "TYRE")
    for side in (-1, 1):
        x0, x1 = sorted((side * (dw - 0.004), side * (dw + 0.014)))
        b.box("step " + "LR"[side > 0], (x0, yb, -0.125), (x1, yb + 0.008, 0.125), "TYRE")
    exhaust(b, spec, 0.085, yb + 0.006, tail["mn"][2] - 0.04, tail["mn"][2] + 0.004)
    wheels(b, spec)
    hinge_posts(b, spec)


def design_lorry(b, spec):
    """LORRY: cab-over tractor with grille, visor, wind deflector, tanks, stack and mudguards.

    The cargo box and barn doors are procedural actors (lorry_cargo.py)
    behind the cab; everything here stays clear of them except the tyres,
    which have always tucked under the box sides.
    """
    (_x0, _y0, z0), (_x1, y1, z1) = spec["min"], spec["max"]
    bx, r = spec["body_x"], spec["radius"]
    cab_back = z0 + LORRY_CAB_LENGTH
    (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    # Chassis rails and cross members (under the cargo floor at y 0.1).
    for side in (-1, 1):
        x0, x1 = sorted((side * 0.07, side * 0.115))
        b.box("rail " + "LR"[side > 0], (x0, 0.05, z0 + 0.03), (x1, 0.095, z1 - 0.021), "TYRE")
    for k, z in enumerate((-0.2, 0.0, 0.2, 0.38, 0.52)):
        b.box("cross member %d" % k, (-0.07, 0.06, z - 0.01), (0.07, 0.09, z + 0.01), "TYRE")
    # Cab lower body: a chamfered block whose nose stays behind the bumper (z0..z0+0.02, y < 0.105).
    table = [
        (z0 + 0.001, bx - 0.006, bx - 0.008, 0.107, cy0, 0.006, 0.004),
        (z0 + 0.0205, bx, bx - 0.002, 0.062, cy0, 0.004, 0.006),
        (cab_back, bx, bx - 0.002, 0.062, cy0, 0.004, 0.006),
    ]
    shell = tub(b, table)
    b.cut(shell, "arch front", None, cylinder=((-0.2, r - 0.004, spec["axles"][0]), (0.2, r - 0.004, spec["axles"][0]), r + 0.008))
    # Glass-house core (tinted) with body pillars at the four corners.
    b.box("cab glass", (cx0, cy0, cz0), (cx1, cy1, cz1), "GLASS")
    for zt, (za, zb) in (("front", (z0 + 0.002, cz0 + 0.012)), ("back", (cz1 - 0.012, cab_back))):
        for side in (-1, 1):
            xa, xb = sorted((side * cx1, side * bx))
            b.box("pillar %s %s" % (zt, "LR"[side > 0]), (xa, cy0, za), (xb, cy1, zb), "BODY")
    b.box("back wall", (cx0, cy0, cz1 + 0.006), (cx1, cy1, cab_back), "BODY")
    b.box("windscreen header", (cx0, cy1 - 0.012, z0 + 0.002), (cx1, cy1, cz0), "BODY")
    b.box("windscreen sill", (cx0, cy0, z0 + 0.002), (cx1, cy0 + 0.012, cz0), "BODY")
    # Roof with a wind deflector rising toward the cargo box (box top is y 0.5).
    b.loft("roof", [
        (z0 + 0.002, outline(bx - 0.004, bx - 0.012, cy1, 0.372, 0.006, 0.0)),
        (z0 + 0.014, outline(bx, bx - 0.008, cy1, 0.38, 0.008, 0.0)),
        (cab_back, outline(bx, bx - 0.008, cy1, 0.38, 0.008, 0.0)),
    ], "BODY")
    b.loft("wind deflector", [
        (z0 + 0.08, outline(bx - 0.02, bx - 0.03, 0.379, 0.383, 0.002, 0.0)),
        (cab_back - 0.01, outline(bx - 0.006, bx - 0.016, 0.379, y1 - 0.035, 0.01, 0.0)),
        (cab_back, outline(bx - 0.006, bx - 0.016, 0.379, y1 - 0.035, 0.01, 0.0)),
    ], "BODY")
    b.box("sun visor", (-bx + 0.006, cy1 - 0.008, z0 - 0.009), (bx - 0.006, cy1 + 0.004, z0 + 0.004), "TYRE")
    # Front: chrome grille with dark slats, square lamps above the bumper.
    gz = z0 + 0.001
    b.box("grille", (-0.085, 0.118, gz - 0.004), (0.085, 0.228, gz + 0.004), "HUB")
    for k in range(6):
        y = 0.128 + k * 0.016
        b.box("slat %d" % k, (-0.075, y, gz - 0.0055), (0.075, y + 0.008, gz), "TYRE")
    ly = LIGHT_Y["lorry"]
    for side in (-1, 1):
        xa, xb = sorted((side * 0.1, side * 0.15))
        b.box("headlight " + "LR"[side > 0], (xa, ly, gz - 0.005), (xb, ly + 0.022, gz + 0.004), "LIGHTS")
        b.box("marker " + "LR"[side > 0], (xa + (0.03 if side > 0 else 0.0), cy1 + 0.006, z0 - 0.004),
              (xb - (0.0 if side > 0 else 0.03), cy1 + 0.012, z0 + 0.002), "LIGHTS")
    # Big mirrors on arms at the front corners.
    for side in (-1, 1):
        tag = "LR"[side > 0]
        xa, xb = sorted((side * bx, side * (bx + 0.025)))
        b.box("mirror arm " + tag, (xa, 0.29, z0 + 0.012), (xb, 0.296, z0 + 0.018), "TYRE")
        xa, xb = sorted((side * (bx + 0.02), side * (bx + 0.032)))
        b.box("mirror " + tag, (xa, 0.255, z0 + 0.01), (xb, 0.325, z0 + 0.024), "TYRE")
        b.box("mirror glass " + tag, (xa + 0.002, 0.26, z0 + 0.024), (xb - 0.002, 0.32, z0 + 0.0255), "WINDOW")
    # Cab steps behind the front wheel; fuel tank and exhaust stack between cab and freight.
    for side in (-1, 1):
        xa, xb = sorted((side * (bx - 0.004), side * (bx + 0.016)))
        b.box("step " + "LR"[side > 0], (xa, 0.075, cab_back - 0.04), (xb, 0.083, cab_back - 0.006), "TYRE")
    b.cylinder("fuel tank", (0.15, 0.07, -0.29), (0.15, 0.07, -0.12), 0.024, "HUB", segments=16)
    b.cylinder("battery box", (-0.15, 0.07, -0.29), (-0.15, 0.07, -0.2), 0.022, "TYRE", segments=4, phase=math.pi / 4)
    b.cylinder("exhaust stack", (-0.148, 0.09, cab_back + 0.014), (-0.148, 0.47, cab_back + 0.014), 0.0065, "HUB", segments=12)
    b.cylinder("stack cap", (-0.148, 0.47, cab_back + 0.014), (-0.148, 0.478, cab_back + 0.014), 0.0085, "TYRE", segments=12)
    # Mudguards over the trailer axles, just outside the freight box (|x| > 0.17).
    for i, z in enumerate(spec["axles"][1:], start=1):
        for side in (-1, 1):
            b.arc_band("mudguard %d%s" % (i, "LR"[side > 0]), (r, z), side * 0.172, side * (bx + 0.064),
                       r + 0.006, r + 0.011, 10, 170, "TYRE")
    for side in (-1, 1):
        xa, xb = sorted((side * 0.1, side * 0.15))
        b.box("tail light " + "LR"[side > 0], (xa, 0.05, z1 - 0.024), (xb, 0.066, z1 - 0.012), "TAIL")
    b.box("light bar", (-0.15, 0.052, z1 - 0.03), (0.15, 0.064, z1 - 0.024), "TYRE")
    wheels(b, spec)


def _offset_chain(points, thickness):
    """Offset an open (z, y) polyline by ``thickness`` to its right-hand side.

    Walking the chain from the bucket's cutting edge to its top lip, the
    right-hand side is the outside (below the floor, behind the back), so
    this gives the outer skin of a plate whose inner face is ``points``.
    Each vertex moves along the average of its neighbouring edge normals,
    scaled so the plate keeps its thickness through the bends.
    """
    out = []
    n = len(points)
    normals = []
    for i in range(n - 1):
        (z0, y0), (z1, y1) = points[i], points[i + 1]
        length = math.hypot(z1 - z0, y1 - y0)
        # Right-hand normal of the edge direction (dz, dy) in the (z, y) plane.
        normals.append(((y1 - y0) / length, -(z1 - z0) / length))
    for i, (z, y) in enumerate(points):
        if i == 0:
            nz, ny = normals[0]
        elif i == n - 1:
            nz, ny = normals[-1]
        else:
            az, ay = normals[i - 1]
            bz, by = normals[i]
            nz, ny = az + bz, ay + by
            scale = math.hypot(nz, ny)
            nz, ny = nz / scale, ny / scale
            # Mitre: keep the offset distance along each edge normal.
            mitre = max(0.5, nz * az + ny * ay)
            nz, ny = nz / mitre, ny / mitre
        out.append((z + nz * thickness, y + ny * thickness))
    return out


# Loader layout, model units (1 = 6.9 m). The bucket hinge (on the lift arm
# tips) and the boom pivot (on the front-frame towers) are shared by the body
# and the bucket actor, so the arms meet the bucket's lugs.
LOADER_BUCKET_PIVOT = (-0.338, 0.075)  # (z, y), just behind the bucket's back plate
LOADER_BOOM_PIVOT = (-0.125, 0.255)
LOADER_ARM_ELBOW = (-0.27, 0.2)
LOADER_ARM_X = (0.058, 0.082)          # |x| of each lift arm's faces
LOADER_LINK_END = (-0.342, 0.14)        # bucket top bracket, where the tilt link pins
LOADER_BUCKET_HALF_X = 0.205


def loader_bucket(b, spec):
    """The bucket actor: curved shell, side plates, cutting edge, teeth and lugs.

    Modelled in its own collection (``b.actor``) so it exports to
    ``loader_bckt.obj``. Inner face (worn steel) is ``HUB``, the outside is
    paint (``BODY``), the cutting edge and the hinge pins are dark (``TYRE``).
    It spans the whole front of the collision box, a little wider than the
    tyres, and sits clear of the ground (y > 0) so it never drags.
    """
    hx = LOADER_BUCKET_HALF_X
    # Inner face from the cutting edge, back along the floor, up the back and
    # forward into the spill guard, as (z, y).
    inner = [(-0.456, 0.011), (-0.41, 0.012), (-0.38, 0.018), (-0.362, 0.036), (-0.354, 0.062),
             (-0.355, 0.095), (-0.362, 0.125), (-0.376, 0.146), (-0.398, 0.158)]
    outer = _offset_chain(inner, 0.009)
    shell = inner + list(reversed(outer))
    roles = ["HUB"] * (len(inner) - 1) + ["BODY"] + ["BODY"] * (len(outer) - 1) + ["BODY"]
    b.prism_x("bucket shell", shell, -hx + 0.007, hx - 0.007, roles, cap_role="BODY")
    # Side plates: the outer profile closed by the sloping front edge.
    plate = [(-0.462, 0.003)] + outer[1:] + [(-0.404, 0.166)]
    for side in (-1, 1):
        x0, x1 = sorted((side * hx, side * (hx - 0.008)))
        b.prism_x("side plate " + "LR"[side > 0], plate, x0, x1, "BODY")
    # Bolt-on cutting edge and seven teeth (dark steel).
    b.prism_x("cutting edge", [(-0.464, 0.002), (-0.43, 0.002), (-0.43, 0.012), (-0.458, 0.012)],
              -hx + 0.004, hx - 0.004, "TYRE")
    for k in range(7):
        x = -0.165 + k * 0.055
        b.prism_x("tooth %d" % k, [(-0.476, 0.006), (-0.452, 0.002), (-0.44, 0.008), (-0.452, 0.014)],
                  x - 0.009, x + 0.009, "HUB")
    # Wear strips under the floor.
    for side in (-1, 1):
        x0, x1 = sorted((side * 0.06, side * 0.1))
        b.box("wear strip " + "LR"[side > 0], (x0, 0.004, -0.42), (x1, 0.009, -0.37), "TYRE")
    # Hinge lugs either side of each lift arm, and the tilt-link bracket on top.
    pz, py = LOADER_BUCKET_PIVOT
    ax0, ax1 = LOADER_ARM_X
    for side in (-1, 1):
        for tag, (x0, x1) in (("in", (ax0 - 0.007, ax0 - 0.001)), ("out", (ax1 + 0.001, ax1 + 0.007))):
            xa, xb = sorted((side * x0, side * x1))
            b.box("lug %s %s" % (tag, "LR"[side > 0]), (xa, py - 0.024, pz - 0.014), (xb, py + 0.02, pz + 0.01), "BODY")
        b.cylinder("hinge pin " + "LR"[side > 0], (side * (ax0 - 0.009), py, pz), (side * (ax1 + 0.009), py, pz),
                   0.0065, "TYRE", segments=6)
    lz, ly = LOADER_LINK_END
    for k, x in enumerate((-0.016, 0.01)):
        b.box("link bracket %d" % k, (x, ly - 0.018, lz - 0.01), (x + 0.006, ly + 0.014, lz + 0.008), "BODY")
    b.cylinder("link pin", (-0.019, ly, lz), (0.019, ly, lz), 0.005, "TYRE", segments=6)


def loader_wheels(b, spec, segments=12):
    """Big earth-mover tyres: zig-zag tread lugs, deep sidewalls, painted rims.

    Like ``wheels`` but with a lug pattern from ``lathe_x(lugs=...)``: the
    shoulder rings drop every other vertex and the centre ring the others,
    which reads as a chevron tread. The rim is recessed into the tyre and
    painted (``BODY``), with a chrome hub (``HUB``). Same x span as the
    collision wheels (body_x .. body_x + 0.9 r).
    """
    r, bx = spec["radius"], spec["body_x"]
    w = r * 0.9
    profile = [(0.0, 0.74 * r), (0.08 * w, 0.96 * r), (0.5 * w, r), (0.92 * w, 0.96 * r), (w, 0.74 * r),
               (w - 0.006, 0.6 * r), (w - 0.012, 0.3 * r)]
    lugs = [None, (0.07, 0), (0.07, 1), (0.07, 0), None, None, None]
    bands = ["TYRE", "TYRE", "TYRE", "TYRE", "TYRE", "BODY"]
    for i, z in enumerate(spec["axles"]):
        for side in (-1, 1):
            tag = "%d%s" % (i, "LR"[side > 0])
            b.lathe_x("wheel " + tag, (r, z), [(side * (bx + dx), rad) for dx, rad in profile], bands,
                      cap_roles=("TYRE", "HUB"), segments=segments, lugs=lugs)


def _bar(b, name, a, c, half, role):
    """A square-section bar (four-sided cylinder) between game points ``a`` and ``c``."""
    return b.cylinder(name, a, c, half * math.sqrt(2), role, segments=4, phase=math.pi / 4)


def design_loader(b, spec):
    """LOADER: articulated wheel loader with a big bucket, lift arms and a ROPS cab.

    Front frame (between the front wheels) carries the boom towers, the two
    lift arms with their lift rams, and a Z-bar tilt linkage (tilt ram, bell
    crank, link) down to the bucket. The bucket itself is a separate actor
    (``loader_bucket``). The rear frame carries the cab on its platform, the
    engine hood with exhaust and pre-cleaner, and a heavy counterweight with
    the radiator grille and tail lamps. The procedural bumpers stay: the
    front one is a guard on the front frame (``front_bumper_z``), the rear
    one a tow hitch under the counterweight.
    """
    (_x0, _y0, z0), (_x1, y1, z1) = spec["min"], spec["max"]
    bx, r = spec["body_x"], spec["radius"]
    (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    fz = spec["front_bumper_z"] + 0.02  # front frame face, just behind the guard
    # ---- frames, articulation, axles
    b.box("front frame", (-0.062, 0.075, fz), (0.062, 0.15, -0.025), "BODY")
    b.box("rear frame", (-0.085, 0.065, 0.02), (0.085, 0.15, z1 - 0.02), "BODY")
    b.box("articulation", (-0.045, 0.08, -0.03), (0.045, 0.14, 0.03), "TYRE")
    b.cylinder("articulation pin", (0.0, 0.07, 0.0), (0.0, 0.152, 0.0), 0.012, "HUB", segments=6)
    for i, z in enumerate(spec["axles"]):
        b.cylinder("axle %d" % i, (-bx, r, z), (bx, r, z), 0.022, "TYRE", segments=6)
    # ---- boom towers and the lift arms
    pz, py = LOADER_BOOM_PIVOT
    ax0, ax1 = LOADER_ARM_X
    for side in (-1, 1):
        xa, xb = sorted((side * 0.04, side * ax0))
        b.box("tower " + "LR"[side > 0], (xa, 0.1, pz - 0.03), (xb, py + 0.018, pz + 0.025), "BODY")
    b.box("tower beam", (-0.04, 0.17, pz - 0.024), (0.04, 0.205, pz + 0.02), "BODY")
    for side in (-1, 1):
        xa, xb = sorted((side * 0.03, side * 0.056))
        b.box("headlight " + "LR"[side > 0], (xa, py + 0.004, pz - 0.034), (xb, py + 0.016, pz - 0.03), "LIGHTS")
    tz, ty = LOADER_BUCKET_PIVOT
    ez, ey = LOADER_ARM_ELBOW

    def arm_section(z, y, h):
        # Rectangle at depth z around height y (half height h), wound the same way every time.
        return (z, [(ax0, y - h), (ax1, y - h), (ax1, y + h), (ax0, y + h)])

    for side in (-1, 1):
        sections = [arm_section(tz + 0.002, ty, 0.016), arm_section(ez, ey, 0.022),
                    arm_section(pz, py, 0.018), arm_section(pz + 0.014, py, 0.014)]
        if side < 0:
            sections = [(z, [(-x, y) for x, y in reversed(o)]) for z, o in sections]
        b.loft("lift arm " + "LR"[side > 0], sections, "BODY")
        b.cylinder("boom pin " + "LR"[side > 0], (side * 0.036, py, pz), (side * (ax1 + 0.006), py, pz), 0.008,
                   "HUB", segments=6)
    # Cross tube between the arms, carrying the bell crank.
    cz_, cy_ = -0.235, 0.216
    b.cylinder("cross tube", (-ax0, cy_, cz_), (ax0, cy_, cz_), 0.011, "BODY", segments=6)
    # Lift rams: frame low behind the towers -> under the arms.
    for side in (-1, 1):
        x = side * (ax0 + ax1) / 2
        b.cylinder("lift ram " + "LR"[side > 0], (x, 0.115, pz + 0.01), (x, 0.168, -0.19), 0.011, "BODY", segments=6)
        b.cylinder("lift rod " + "LR"[side > 0], (x, 0.168, -0.19), (x, 0.19, -0.222), 0.0055, "HUB", segments=6)
    # Z-bar tilt linkage: ram from the tower beam up to the bell crank's top,
    # crank through the cross tube, link down to the bucket's top bracket.
    crank_top = (-0.222, 0.275)
    crank_low = (-0.25, 0.175)
    lz, ly = LOADER_LINK_END
    b.cylinder("tilt ram", (0.0, 0.205, pz - 0.01), (0.0, 0.24, -0.18), 0.013, "BODY", segments=6)
    b.cylinder("tilt rod", (0.0, 0.24, -0.18), (0.0, crank_top[1], crank_top[0]), 0.006, "HUB", segments=6)
    for k, x in enumerate((-0.012, 0.012)):
        _bar(b, "bell crank %d" % k, (x, crank_top[1], crank_top[0]), (x, crank_low[1], crank_low[0]), 0.006, "BODY")
    _bar(b, "tilt link", (0.0, crank_low[1], crank_low[0]), (0.0, ly, lz + 0.006), 0.0065, "BODY")
    # ---- fenders
    for i, (z, a0, a1) in enumerate(((spec["axles"][0], 25, 160), (spec["axles"][1], 20, 160))):
        for side in (-1, 1):
            b.arc_band("fender %d%s" % (i, "LR"[side > 0]), (r, z), side * 0.098, side * (bx + 0.1),
                       r + 0.008, r + 0.015, a0, a1, "BODY", steps=3)
    # ---- cab: platform, glass core, frame bands, corner posts, ROPS roof
    b.box("cab platform", (-0.098, 0.15, cz0 - 0.012), (0.098, cy0, cz1 + 0.012), "BODY")
    b.box("cab glass", (cx0, cy0, cz0), (cx1, cy1, cz1), "GLASS")
    m = 0.012  # pane margin (parts._classic_boxes)
    b.box("cab sill", (cx0 - 0.004, cy0, cz0 - 0.004), (cx1 + 0.004, cy0 + m, cz1 + 0.004), "BODY")
    b.box("cab header", (cx0 - 0.004, cy1 - m, cz0 - 0.004), (cx1 + 0.004, cy1, cz1 + 0.004), "BODY")
    for zt, (za, zb) in (("front", (cz0 - 0.004, cz0 + m - 0.001)), ("back", (cz1 - m + 0.001, cz1 + 0.004))):
        for side in (-1, 1):
            xa, xb = sorted((side * (cx1 - m + 0.001), side * (cx1 + 0.004)))
            b.box("post %s %s" % (zt, "LR"[side > 0]), (xa, cy0 + m, za), (xb, cy1 - m, zb), "TYRE")
    b.loft("roof", [
        (cz0 - 0.016, outline(cx1 + 0.008, cx1 + 0.002, cy1, cy1 + 0.014, 0.004, 0.0)),
        (cz0 - 0.008, outline(cx1 + 0.014, cx1 + 0.008, cy1, cy1 + 0.022, 0.008, 0.0)),
        (cz1 + 0.01, outline(cx1 + 0.014, cx1 + 0.008, cy1, cy1 + 0.022, 0.008, 0.0)),
        (cz1 + 0.016, outline(cx1 + 0.008, cx1 + 0.002, cy1, cy1 + 0.014, 0.004, 0.0)),
    ], "BODY")
    roof_top = cy1 + 0.022
    for side in (-1, 1):
        xa, xb = sorted((side * 0.05, side * 0.078))
        b.box("work lamp " + "LR"[side > 0], (xa, roof_top - 0.016, cz0 - 0.022), (xb, roof_top - 0.004, cz0 - 0.014), "LIGHTS")
    b.cylinder("beacon", (0.055, roof_top, cz1 - 0.02), (0.055, roof_top + 0.02, cz1 - 0.02), 0.009, "LIGHTS", segments=6)
    for side in (-1, 1):
        # Mirror head on the corner post; its top touches the post so no arm is needed.
        xa, xb = sorted((side * (cx1 + 0.004), side * (cx1 + 0.03)))
        b.box("mirror " + "LR"[side > 0], (xa, cy1 - 0.07, cz0 - 0.004), (xb, cy1 - 0.026, cz0 + 0.002), "TYRE")
    # Ladder up the left side, in the gap between the wheels.
    for k, z in enumerate((0.0, 0.044)):
        b.box("ladder rail %d" % k, (-0.118, 0.06, z), (-0.112, cy0, z + 0.006), "TYRE")
    for k, y in enumerate((0.115, 0.175)):
        b.box("ladder rung %d" % k, (-0.118, y, 0.0), (-0.098, y + 0.005, 0.05), "HUB")
    # ---- engine hood, counterweight
    hood_front, cw_front = cz1 + 0.012, z1 - 0.055
    b.loft("hood", [
        (hood_front, outline(0.1, 0.086, 0.15, 0.255, 0.016, 0.0)),
        (cw_front, outline(0.1, 0.086, 0.15, 0.245, 0.016, 0.0)),
    ], "BODY")
    b.box("hood grille", (-0.05, 0.25, 0.2), (0.05, 0.2535, 0.31), "TYRE")
    for side in (-1, 1):
        xa, xb = sorted((side * 0.0985, side * 0.1005))
        b.box("side louvre " + "LR"[side > 0], (xa, 0.165, 0.24), (xb, 0.205, 0.34), "TYRE")
    cw = outline(0.13, 0.118, 0.1, 0.25, 0.022, 0.012)
    b.loft("counterweight", [
        (cw_front, cw),
        (z1 - 0.012, cw),
        (z1, outline(0.122, 0.11, 0.106, 0.244, 0.018, 0.01)),
    ], "BODY")
    b.box("radiator grille", (-0.07, 0.14, z1 - 0.002), (0.07, 0.228, z1 + 0.003), "TYRE")
    for k, gy in enumerate((0.16, 0.182, 0.204)):
        b.box("grille bar %d" % k, (-0.066, gy, z1 + 0.003), (0.066, gy + 0.005, z1 + 0.005), "HUB")
    for side in (-1, 1):
        xa, xb = sorted((side * 0.085, side * 0.11))
        b.box("tail light " + "LR"[side > 0], (xa, 0.2, z1 - 0.002), (xb, 0.222, z1 + 0.004), "TAIL")
    b.cylinder("exhaust stack", (0.055, 0.24, 0.3), (0.055, y1 - 0.025, 0.3), 0.0065, "HUB", segments=6)
    b.cylinder("stack cap", (0.055, y1 - 0.025, 0.3), (0.055, y1 - 0.018, 0.3), 0.0085, "TYRE", segments=6)
    b.cylinder("pre-cleaner", (-0.055, 0.24, 0.17), (-0.055, 0.305, 0.17), 0.012, "TYRE", segments=6)
    b.cylinder("pre-cleaner cap", (-0.055, 0.305, 0.17), (-0.055, 0.312, 0.17), 0.015, "HUB", segments=6)
    loader_wheels(b, spec)
    # ---- the bucket is its own actor
    body = b.actor(BUCKET_SUFFIX)
    loader_bucket(b, spec)
    b.body = body


DESIGN_BUILDERS = {
    "coupe": design_coupe,
    "hatchback": design_hatchback,
    "pickup": design_pickup,
    "offroad": design_offroad,
    "lorry": design_lorry,
    "loader": design_loader,
}


# --------------------------------------------------------------------------
# Reference parts, export, validation, preview
# --------------------------------------------------------------------------

def add_reference_parts(b, spec):
    """The procedural actors (flaps, bumpers, panes, freight) as preview-only objects.

    Actors this scene models itself (``b.actors``) are skipped.
    """
    colours = vehicle_colours(spec)
    meshes = dict(vehicle_parts(spec))
    blender_actors = {spec["name"].lower() + suffix for suffix in b.actors}
    for ident, mesh in meshes.items():
        if ident in blender_actors:
            continue  # modelled in this scene already
        bm = bmesh.new()
        verts = [bm.verts.new(to_blender(p)) for p in mesh.vertices]
        for face in mesh.faces:
            try:
                bm.faces.new([verts[i] for i in face])
            except ValueError:
                pass  # duplicate face from a fanned polygon
        me = bpy.data.meshes.new(ident)
        bm.to_mesh(me)
        bm.free()
        obj = bpy.data.objects.new(ident, me)
        b.reference.objects.link(obj)
        for mat_name in mesh.materials:
            obj.data.materials.append(reference_material("ref " + mat_name, colours.get(mat_name, 0xFF00FF)))
        for poly, mat_index in zip(obj.data.polygons, mesh.face_materials):
            poly.material_index = mat_index - 1


# Faces meeting at more than this angle get different smoothing groups.
CREASE_ANGLE = math.radians(40)


def _smoothing_groups(bm):
    """Per-face smoothing bit masks (u16) for a triangulated bmesh.

    Edges sharper than ``CREASE_ANGLE`` are marked sharp, then Blender's
    ``Mesh.calc_smooth_groups`` assigns bit-flag groups such that groups
    touching across a sharp edge or a shared vertex never share a bit.
    """
    for edge in bm.edges:
        sharp = len(edge.link_faces) != 2 or edge.calc_face_angle(math.pi) > CREASE_ANGLE
        edge.smooth = not sharp
    for face in bm.faces:
        face.smooth = True
    bm.faces.index_update()
    temp = bpy.data.meshes.new("smoothing probe")
    bm.to_mesh(temp)
    # Blender 5.x accepts use_boundary_vertices_for_bitflags; 4.2 only
    # takes use_bitflags. Prefer the 5.x form when available.
    try:
        result = temp.calc_smooth_groups(use_bitflags=True, use_boundary_vertices_for_bitflags=True)
    except TypeError:
        result = temp.calc_smooth_groups(use_bitflags=True)
    bits = list(result[0])
    bpy.data.meshes.remove(temp)
    if any(b < 0 or b > 0xFFFF for b in bits):
        raise ValueError("smoothing groups do not fit BRender's 16 bits")
    return bits


def _body_uv(x, y, z, y0, y1):
    """Cylindrical paint UV for a game-space vertex (nose at -z, y up).

    ``u`` wraps once around the car (0 at the nose); ``v`` climbs the design
    height. One UV per vertex, so the crush vertex budget does not grow.
    """
    u = math.atan2(x, -z) / (2.0 * math.pi) + 0.5
    if u < 0.0:
        u += 1.0
    elif u >= 1.0:
        u -= 1.0
    v = (y - y0) / max(1e-6, y1 - y0)
    return (u, max(0.0, min(1.0, v)))


def export_obj(collection, path, spec, design, actor=None):
    """Write the evaluated objects of ``collection`` as a triangulated OBJ in design units.

    ``collection`` is ``b.body`` for the body actor, or one of ``b.actors``
    with ``actor`` its suffix (only changes the header comments).

    Each object is one ``o`` block with its vertices stored once, then a
    ``usemtl`` run per role, so a wheel's tyre and rim share their seam
    ring. Returns ``(object_name, vertices, triangles, roles, smoothing, uvs)``
    groups, the shape ``body_asset.read_body_obj`` returns, for validation.

    Each triangle also carries a smoothing-group bit mask (OBJ ``s``):
    BRender only averages vertex normals between faces whose masks share a
    bit (``prepmesh.c``), and the game forces smooth shading on car
    materials (``SmoothificateCarMaterial``), so this is what keeps a crease
    sharp while a wheel or a rounded shoulder still shades round.

    Each vertex also gets a cylindrical ``vt`` (see ``_body_uv``) so the
    BODY paint colour map samples a coherent wrap without splitting verts.
    """
    depsgraph = bpy.context.evaluated_depsgraph_get()
    y0, y1 = float(spec["min"][1]), float(spec["max"][1])
    groups = []
    for obj in sorted(collection.objects, key=lambda o: o.name):
        evaluated = obj.evaluated_get(depsgraph)
        mesh = evaluated.to_mesh()
        bm = bmesh.new()
        bm.from_mesh(mesh)
        evaluated.to_mesh_clear()
        bm.transform(obj.matrix_world)
        bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=1e-5)
        bmesh.ops.triangulate(bm, faces=bm.faces)
        bm.verts.index_update()
        smoothing = _smoothing_groups(bm)
        slots = [s.material.name if s.material else "BODY" for s in obj.material_slots] or ["BODY"]
        faces, roles, groups_of = [], [], []
        for face in bm.faces:
            a, bb, c = (v.co for v in face.verts)
            if (bb - a).cross(c - a).length < 1e-10:
                continue  # zero-area sliver from a boolean
            faces.append([v.index for v in face.verts])
            roles.append(slots[min(face.material_index, len(slots) - 1)])
            groups_of.append(smoothing[face.index])
        coords = [to_game(v.co) for v in bm.verts]
        bm.free()
        used = sorted({i for f in faces for i in f})
        remap = {old: new for new, old in enumerate(used)}
        order = sorted(range(len(faces)), key=lambda k: (ROLES.index(roles[k]), groups_of[k], k))
        local_verts = [coords[i] for i in used]
        local_uvs = [_body_uv(p[0], p[1], p[2], y0, y1) for p in local_verts]
        groups.append((obj.name, local_verts,
                       [tuple(remap[i] for i in faces[k]) for k in order], [roles[k] for k in order],
                       [groups_of[k] for k in order], local_uvs))
    vert_total = sum(len(g[1]) for g in groups)
    tri_total = sum(len(g[2]) for g in groups)
    what = "body" if actor is None else "actor %s" % actor
    lines = [
        "# Carpocalypse2 vehicle %s: %s" % (what, design),
        "# generator: scripts/testdata/blender/build_vehicles.py (Blender %s)" % bpy.app.version_string,
        "# source: assets/vehicles/%s/%s.blend (collection '%s')" % (design, design, collection.name),
        "# units: design units (model units before VEHICLE_SCALE, 1 = %.1f m), y up, nose at -z, right at +x; CCW = outward" % S,
        "# uv: cylindrical around Y (u=atan2(x,-z), v=height); paint colour_map samples BODY",
        "# spec: %s" % spec_fingerprint(spec),
        "# vertices: %d" % vert_total,
        "# triangles: %d" % tri_total,
    ]
    # vt indices match v indices within each object (one UV per vertex).
    vt_base = 1
    v_base = 1
    for name, verts, faces, roles, smooth, uvs in groups:
        lines.append("o %s" % name.replace(" ", "_"))
        lines += ["v %.6f %.6f %.6f" % p for p in verts]
        lines += ["vt %.6f %.6f" % uv for uv in uvs]
        current, current_s = None, None
        for f, role, bits in zip(faces, roles, smooth):
            if role != current:
                lines.append("usemtl %s" % role)
                current = role
            if bits != current_s:
                lines.append("s %d" % bits if bits else "s off")
                current_s = bits
            lines.append("f %d/%d %d/%d %d/%d" % (
                v_base + f[0], vt_base + f[0],
                v_base + f[1], vt_base + f[1],
                v_base + f[2], vt_base + f[2]))
        v_base += len(verts)
        vt_base += len(uvs)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="ascii", newline="\n") as fh:
        fh.write("\n".join(lines) + "\n")
    return groups


def keepout_boxes(spec):
    """Boxes the body may not enter: every flap, bumper and pane (not the lorry freight or loader bucket).

    Each is shrunk by 0.5 mm so a vertex on the shared boundary of an
    opening (where the boolean cut sits) is allowed.
    """
    boxes = []
    for ident, mesh in vehicle_parts(spec).items():
        if ident.endswith(("cargo", "ldor", "rdor", BUCKET_SUFFIX)):
            continue
        for part in mesh.parts:
            if part[0] == "box":
                mn, mx = part[1], part[2]
                boxes.append((ident, tuple(c + 0.0005 for c in mn), tuple(c - 0.0005 for c in mx)))
    return boxes


def _validate(spec, groups, keep=None, what="body"):
    """Raise ``ValueError`` if an exported actor breaks a gameplay contract.

    ``keep`` is the keep-out box list (default ``keepout_boxes(spec)``; an
    extra actor passes ``[]``); ``what`` names the actor in the message.
    """
    mn, mx = spec["min"], spec["max"]
    keep = keepout_boxes(spec) if keep is None else keep
    problems = []
    total = sum(len(g[1]) for g in groups)
    if total > VERTEX_BUDGET:
        heavy = sorted(((len(g[1]), g[0]) for g in groups), reverse=True)[:8]
        problems.append("%d vertices; the crush code aborts above 1024 (budget %d). Heaviest: %s"
                        % (total, VERTEX_BUDGET, ", ".join("%s %d" % (n, c) for c, n in heavy)))
    for name, verts, *_rest in groups:
        for p in verts:
            if p[1] < -1e-6:
                problems.append("%s is below the ground: %s" % (name, p))
            if any(p[k] < mn[k] - 0.01 or p[k] > mx[k] + 0.01 for k in range(3)):
                problems.append("%s leaves the collision box: %s" % (name, p))
            if name.startswith("pin_"):
                continue
            for ident, a, c in keep:
                if all(a[k] < p[k] < c[k] for k in range(3)):
                    problems.append("%s pokes into %s: %s" % (name, ident, p))
                    break
    if problems:
        raise ValueError("%s %s:\n  %s" % (spec["name"], what, "\n  ".join(sorted(set(problems))[:40])))


# Camera distance in vehicle lengths, where the default 2.0 crops the design
# (the loader's bucket is wide and right in front of the 3/4 camera).
PREVIEW_DISTANCE = {"loader": 2.3}


def setup_preview(b, spec, design):
    """Camera, sun, sky and a ground plane for a 3/4 front preview (Cycles, CPU)."""
    scene = bpy.context.scene
    length = (spec["max"][2] - spec["min"][2]) * S
    height = spec["max"][1] * S
    target = Vector((0.0, 0.0, height * 0.42))
    cam_data = bpy.data.cameras.new("preview camera")
    cam_data.lens = 50
    cam = bpy.data.objects.new("preview camera", cam_data)
    scene.collection.objects.link(cam)
    direction = Vector((-1.05, -1.25, 0.55)).normalized()
    cam.location = target + direction * length * PREVIEW_DISTANCE.get(design, 2.0)
    cam.rotation_euler = (target - cam.location).to_track_quat("-Z", "Y").to_euler()
    scene.camera = cam
    sun_data = bpy.data.lights.new("sun", "SUN")
    sun_data.energy = 3.5
    sun_data.angle = math.radians(8)
    sun = bpy.data.objects.new("sun", sun_data)
    sun.rotation_euler = (math.radians(50), math.radians(10), math.radians(-35))
    scene.collection.objects.link(sun)
    world = bpy.data.worlds.new("sky")
    _enable_nodes(world)
    world.node_tree.nodes["Background"].inputs["Color"].default_value = (0.55, 0.65, 0.8, 1.0)
    world.node_tree.nodes["Background"].inputs["Strength"].default_value = 0.8
    scene.world = world
    me = bpy.data.meshes.new("ground")
    bm = bmesh.new()
    bmesh.ops.create_grid(bm, x_segments=1, y_segments=1, size=length * 4)
    bm.to_mesh(me)
    bm.free()
    ground = bpy.data.objects.new("ground", me)
    ground.data.materials.append(reference_material("ground", 0x8A8F96))
    scene.collection.objects.link(ground)
    scene.render.engine = "CYCLES"
    scene.cycles.device = "CPU"
    scene.cycles.samples = 64
    scene.cycles.use_denoising = True
    scene.render.resolution_x = 720
    scene.render.resolution_y = 450
    scene.render.film_transparent = False
    scene.render.image_settings.color_mode = "RGB"
    scene.render.image_settings.compression = 100
    scene.view_settings.view_transform = "Standard"
    scene.unit_settings.system = "METRIC"


def build(design, render=True):
    """Build, validate and save one design; returns the body's ``(vertices, triangles)``."""
    stem = DESIGNS[design]
    spec = [s for s in VEHICLES if s["name"] == stem][0]
    bpy.ops.wm.read_factory_settings(use_empty=True)
    mats = make_materials(spec)
    b = Builder(spec, mats)
    DESIGN_BUILDERS[design](b, spec)
    paths = asset_paths(design)
    # Extra actors first: vehicle_parts (reference parts, keep-out boxes)
    # reads their OBJs back through vehicles/loader.py.
    for suffix, col in b.actors.items():
        actor_groups = export_obj(col, actor_obj_path(design, suffix), spec, design, actor=suffix)
        _validate(spec, actor_groups, keep=[], what=suffix)
    add_reference_parts(b, spec)
    groups = export_obj(b.body, paths["obj"], spec, design)
    _validate(spec, groups)
    setup_preview(b, spec, design)
    bpy.ops.wm.save_as_mainfile(filepath=paths["blend"], compress=True)
    if render:
        bpy.context.scene.render.filepath = paths["png"]
        bpy.ops.render.render(write_still=True)
    return sum(len(g[1]) for g in groups), sum(len(g[2]) for g in groups)


def _check_shared_specs():
    """Every stem names a design, and stems that reuse one match the stem it was built for."""
    for spec in VEHICLES:
        design = spec.get("body_asset")
        if design not in DESIGNS:
            raise ValueError("%s needs a body_asset from DESIGNS (got %r)" % (spec["name"], design))
        base = [s for s in VEHICLES if s["name"] == DESIGNS[design]][0]
        if spec_fingerprint(spec) != spec_fingerprint(base):
            raise ValueError("%s shares design %s with %s but has different dimensions" % (spec["name"], design, base["name"]))


def main(argv):
    """Entry point: ``[design ...] [--no-render]``."""
    render = "--no-render" not in argv
    names = [a for a in argv if not a.startswith("--")] or list(DESIGNS)
    _check_shared_specs()
    for design in names:
        verts, tris = build(design, render=render)
        print("%-10s %4d vertices %5d triangles -> %s" % (design, verts, tris, os.path.relpath(asset_paths(design)["obj"])))


if __name__ == "__main__":
    args = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else sys.argv[1:]
    main(args)
