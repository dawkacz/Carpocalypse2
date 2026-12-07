"""Blender-authored vehicle bodies: the asset contract and the OBJ reader.

The body actor of every synthetic vehicle (the mesh named after the car,
not its bonnet, doors, lids, bumpers, windows or lorry freight) is modelled
in Blender by ``scripts/testdata/blender/build_vehicles.py``. That script
saves one design per folder under ``assets/vehicles/<design>/``:

- ``<design>.blend``: the editable Blender scene (body objects with live
  bevel / boolean modifiers, plus the procedural gameplay parts as a
  reference collection that is not exported);
- ``<design>.obj``: the evaluated body, triangulated, in design units;
- ``<design>.png``: a preview render of the whole car;
- ``<design>_<suffix>.obj``: optional extra actors a design also models in
  Blender (the loader's bucket, ``vehicles/loader.py``), one OBJ per actor.

The OBJ is the hand-off: this module reads it with plain Python, so
``make_boot_data.py`` and the tests never need Blender. Ownership is one
source per actor: Blender owns the body actor, ``vehicles/mesh.py``
``flap_panels`` / ``vehicles/parts.py`` / ``vehicles/lorry_cargo.py`` still
own the hinged and detachable actors, whose sizes are gameplay data.

OBJ conventions (written by the Blender script, checked here):

- coordinates are design units: model units (1 unit = ``WORLD_SCALE``
  metres) before ``specs.VEHICLE_SCALE``, which ``carfile.gen_car`` applies
  to every model it writes (the OBJ matches the spec as authored), y up,
  nose at -z, the car's right at +x, the actor origin on the ground;
- triangles wind counter-clockwise seen from outside (right-hand normal
  points out), which is the BRender winding ``brfile.Mesh.convex`` writes;
- ``usemtl`` names a role from ``ROLES``; the role maps to the vehicle's own
  material (``BODY`` -> ``<name>.MAT``, ``TYRE`` -> ``<name>TYRE.MAT``, ...);
- ``vt`` are per-vertex UVs (cylindrical around Y from the Blender export);
  ``f`` may be ``v`` or ``v/vt`` / ``v/vt/vn`` (normals ignored);
- ``s`` is a BRender smoothing-group bit mask (creases sharper than 40
  degrees split groups), written to each face of the model;
- a ``# spec`` header records the spec fields the shape was built around
  (``spec_fingerprint``). A spec edit without re-running Blender fails here
  instead of shipping a body that no longer fits its collision box or flaps.
"""
import os
import re

import brfile

# Metres per game model unit (see vehicles/specs.py: 1 unit = 6.9 m).
WORLD_SCALE = 6.9

REPO_ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
ASSET_ROOT = os.path.join(REPO_ROOT, "assets", "vehicles")

# Material roles an OBJ may use, and the vehicle material suffix of each.
# BODY is the paint (<name>.MAT); the rest are <name><role>.MAT.
ROLES = ("BODY", "GLASS", "WINDOW", "TYRE", "HUB", "LIGHTS", "TAIL")

# Crushable models abort the game above 0x400 vertices ("there's a lot of
# vertices on that model" in crush.c / crush1.c / flap.c). The Blender
# script keeps every body a little under that so a later tweak has room.
MAX_CRUSH_VERTICES = 0x400
VERTEX_BUDGET = 1000

# Spec keys a body design depends on. Stems that share a design (TESTCAR and
# COUPE, PICKUP and FLATBED) must agree on all of them.
FINGERPRINT_KEYS = ("kind", "min", "max", "body_x", "radius", "axles")


def spec_fingerprint(spec):
    """One-line description of the spec fields a body design is built around.

    Numbers are rounded to 1e-4 model units (0.7 mm) so float formatting
    differences between Blender's Python and the system Python do not matter.
    """
    def fmt(value):
        if isinstance(value, (tuple, list)):
            return "(" + ",".join(fmt(x) for x in value) + ")"
        if isinstance(value, float):
            return "%.4f" % value
        return str(value)
    return " ".join("%s=%s" % (key, fmt(spec[key])) for key in FINGERPRINT_KEYS)


def asset_paths(design):
    """``{"blend", "obj", "png"}`` absolute paths of one design's files."""
    folder = os.path.join(ASSET_ROOT, design)
    return {ext: os.path.join(folder, "%s.%s" % (design, ext)) for ext in ("blend", "obj", "png")}


def actor_obj_path(design, suffix):
    """Absolute path of a design's extra Blender actor (``<design>_<suffix>.obj``).

    Some designs model a detachable part in Blender as well (the loader's
    bucket). Each such actor is its own crushable model, so it has its own
    ``VERTEX_BUDGET`` and its own OBJ next to the body's.
    """
    return os.path.join(ASSET_ROOT, design, "%s_%s.obj" % (design, suffix))


def read_body_obj(path):
    """Parse a body OBJ written by ``build_vehicles.py``.

    Returns ``(header, groups)``: ``header`` maps ``# key: value`` comment
    lines to their values; ``groups`` is one
    ``(object_name, vertices, triangles, roles, smoothing, uvs)`` per ``o``
    block, with ``vertices`` (x, y, z) floats, ``triangles`` 0-based index
    triples into them, ``roles`` the ``usemtl`` role of each triangle,
    ``smoothing`` its smoothing-group bit mask (``s``; ``off`` or absent is
    0, a flat face), and ``uvs`` a (u, v) per vertex (``(0, 0)`` when the
    OBJ has no ``vt``). Only the subset of OBJ the script writes is
    supported (``o``, ``usemtl``, ``s``, ``v``, ``vt`` and triangular ``f``
    with plain or ``v/vt/vn`` indices); vertices are renumbered per object,
    so an object's faces may only use its own. A vertex that appears with
    more than one UV is split so each UV keeps its own copy (BRender stores
    one UV per vertex).
    """
    header = {}
    positions = []
    texcoords = []
    groups = []
    current = None
    role = None
    smooth = 0
    with open(path, "r", encoding="ascii") as fh:
        for raw in fh:
            line = raw.strip()
            if not line:
                continue
            if line.startswith("#"):
                key, sep, value = line[1:].partition(":")
                if sep:
                    header[key.strip()] = value.strip()
                continue
            word, _, rest = line.partition(" ")
            if word == "v":
                positions.append(tuple(float(x) for x in rest.split()[:3]))
            elif word == "vt":
                parts = rest.split()
                texcoords.append((float(parts[0]), float(parts[1]) if len(parts) > 1 else 0.0))
            elif word == "o":
                # remap: (pos_index, uv_or_None) -> local vertex index
                current = (rest.strip(), {}, [], [], [], [], [])
                groups.append(current)
                role, smooth = None, 0
            elif word == "usemtl":
                role = rest.strip()
                if role not in ROLES:
                    raise ValueError("%s: unknown material role %r" % (path, role))
            elif word == "s":
                value = rest.strip()
                smooth = 0 if value in ("off", "0") else int(value)
                if not 0 <= smooth <= 0xFFFF:
                    raise ValueError("%s: smoothing group %r does not fit 16 bits" % (path, value))
            elif word == "f":
                if current is None or role is None:
                    raise ValueError("%s: face before o / usemtl" % path)
                corners = rest.split()
                if len(corners) != 3:
                    raise ValueError("%s: face is not a triangle: %r" % (path, line))
                _name, remap, verts, tris, roles, smooths, uvs = current
                tri = []
                for tok in corners:
                    bits = tok.split("/")
                    # OBJ indices are 1-based and global; negative ones are relative.
                    vi = int(bits[0])
                    absolute = vi - 1 if vi > 0 else len(positions) + vi
                    uv = None
                    # ``f v/vt/vn`` may name a vt even when the file has none
                    # (legacy fixtures); missing or out-of-range vt → no UV.
                    if len(bits) > 1 and bits[1] and texcoords:
                        ti = int(bits[1])
                        t_abs = ti - 1 if ti > 0 else len(texcoords) + ti
                        if 0 <= t_abs < len(texcoords):
                            uv = texcoords[t_abs]
                    key = (absolute, uv)
                    if key not in remap:
                        remap[key] = len(verts)
                        verts.append(positions[absolute])
                        uvs.append(uv if uv is not None else (0.0, 0.0))
                    tri.append(remap[key])
                tris.append(tuple(tri))
                roles.append(role)
                smooths.append(smooth)
    return header, [(name, verts, tris, roles, smooths, uvs)
                    for name, _remap, verts, tris, roles, smooths, uvs in groups if tris]


def role_material(spec, role):
    """The vehicle material a role maps to (``BODY`` -> ``<name>.MAT``)."""
    if role == "BODY":
        return spec["name"] + ".MAT"
    return "%s%s.MAT" % (spec["name"], role)


# OBJ objects that are road wheels (tyre, rim and cap of one wheel), named
# ``wheel_<axle><side>`` by build_vehicles.py ``wheels``: axle 0 is the
# front-most (nose at -z), side L is -x. ``steering_wheel`` and the
# pickup's ``wheel_tub_*`` are body parts and do not match.
WHEEL_OBJECT = re.compile(r"^wheel_(\d+)([LR])$")


def _checked_groups(spec, path, design):
    """``read_body_obj`` groups of one design OBJ, after checking its ``# spec`` header.

    Raises ``ValueError`` when the OBJ was built for different spec numbers.
    """
    header, groups = read_body_obj(path)
    expected = spec_fingerprint(spec)
    if header.get("spec") != expected:
        raise ValueError("%s was built for %r, but %s is %r; re-run scripts/testdata/blender/build_vehicles.py %s"
                         % (path, header.get("spec"), spec["name"], expected, design))
    return groups


def _mesh_of(spec, groups):
    """``brfile.Mesh`` of OBJ ``groups``; each becomes one ``("tris", ...)``
    mesh part (the menu side view in ``carart`` draws those). UVs from the
    OBJ land in ``mesh.vertex_uvs`` for the paint colour map."""
    mesh = brfile.Mesh()
    for _name, verts, tris, roles, smoothing, uvs in groups:
        mesh.triangles(verts, tris, [role_material(spec, role) for role in roles],
                       smoothing, uvs=uvs)
    return mesh


def _checked_mesh(spec, path, design):
    """``brfile.Mesh`` of every group of one design OBJ (see ``_checked_groups``)."""
    return _mesh_of(spec, _checked_groups(spec, path, design))


def body_asset_mesh(spec):
    """The Blender body of ``spec`` as a ``brfile.Mesh``.

    ``spec["body_asset"]`` names the design folder. Raises ``ValueError``
    when the OBJ was built for different spec numbers (re-run the Blender
    script after changing a vehicle's size, wheels or axles).

    The road wheels (``WHEEL_OBJECT``) are left out: ``body_wheel_meshes``
    returns them as separate actors. Besides the triangles, the mesh records
    one ``("tris", ...)`` part per OBJ group for the menu side view
    (``carart``) and one ``cylinder_x``
    part per tyre, from the spec's axles, so ``carart`` still knows where
    to draw the wheels.
    """
    design = spec["body_asset"]
    groups = _checked_groups(spec, asset_paths(design)["obj"], design)
    # The road wheels are their own actors (body_wheel_meshes) so the
    # engine's steering and spin grooves can turn them; a wheel left in the
    # body mesh could never move.
    mesh = _mesh_of(spec, [g for g in groups if not WHEEL_OBJECT.match(g[0])])
    # Wheel records for the menu picture (carart draws tyres from these).
    r, bx = spec["radius"], spec["body_x"]
    half_w = r * 0.45
    for z in spec["axles"]:
        for side in (-1, 1):
            mesh.parts.append(("cylinder_x", (float(side * (bx + half_w)), float(r), float(z)),
                               float(r), float(half_w), role_material(spec, "TYRE")))
    return mesh


def body_wheel_meshes(spec):
    """The road wheels of ``spec``'s Blender body, one ``brfile.Mesh`` each.

    Returns ``{(axle, side): mesh}`` with ``axle`` the 0-based axle index
    (0 is the front-most) and ``side`` ``"L"`` (-x) or ``"R"`` (+x). The
    vertices stay in body model space: the engine recentres each wheel
    model on its bounding box and moves the actor there when it loads the
    car (LoadCar, loading.c), so the actor needs no transform of its own.
    """
    design = spec["body_asset"]
    wheels = {}
    for group in _checked_groups(spec, asset_paths(design)["obj"], design):
        match = WHEEL_OBJECT.match(group[0])
        if match:
            wheels[(int(match.group(1)), match.group(2))] = _mesh_of(spec, [group])
    return wheels


def actor_asset_mesh(spec, suffix):
    """A Blender-authored detachable actor of ``spec`` (``actor_obj_path``) as a ``brfile.Mesh``.

    Same contract as the body (design units, roles, smoothing, ``# spec``
    fingerprint); raises ``ValueError`` on a stale OBJ.
    """
    design = spec["body_asset"]
    return _checked_mesh(spec, actor_obj_path(design, suffix), design)
