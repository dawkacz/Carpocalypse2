"""Low-detail and SHELL stand-ins for the synthetic test cars (#87).

Retail cars ship a ``simple_*`` extra LOD (``LinkCrushModel`` pairs
``<stem>.1`` with the body actor) and a single-mesh ``SHELL`` model
(``LoadCar`` looks it up by identifier). The former is an intentionally
crude pair of boxes, so distant cars stay cheap.

``SHELL`` is not a stand-in for the distance, though: while a car is
undamaged, ``DoLODCarModels`` hides its parts and draws this one mesh in
their place, however close it is. So it is the whole car but the wheels.
A vehicle with a ``skin`` brings its own coarse mesh from Blender.
"""
import brfile

from vehicles import skinned
from vehicles.mesh import vehicle_mesh
from vehicles.parts import vehicle_parts
from vehicles.specs import game_spec

# Linear distance (design units) at which the body switches to the ``.1``
# LOD. About 15 units (~100 m at WORLD_SCALE) keeps the detailed mesh for
# chase-cam distances and drops to the box for far opponents. The car file
# stores distance squared in game units (after ``VEHICLE_SCALE``).
LOD_DISTANCE = 15.0


def lod_model_name(spec):
    """Model identifier of the extra LOD (``LinkCrushModel`` digit suffix)."""
    return spec["name"] + ".1"


def simple_mesh(spec):
    """A low-detail body: one box for the tub and one for the cabin.

    Built in design units (same as ``vehicle_mesh``); ``gen_car`` scales it.
    Uses the BODY material so paint still reads at range. Far fewer vertices
    than the Blender body so ``LinkCrushModel`` ranks it as detail level 1.
    """
    if "skin" in spec:
        return skinned.far_mesh(spec)
    n = spec["name"]
    body = n + ".MAT"
    (x0, y0, z0), (x1, y1, z1) = spec["min"], spec["max"]
    mesh = brfile.Mesh()
    # Tub: full footprint up to about cabin sill height.
    sill = y0 + 0.55 * (y1 - y0)
    mesh.box((x0 + 0.01, y0, z0 + 0.01), (x1 - 0.01, sill, z1 - 0.01), body)
    # Cabin block on top (skip for very flat stems — still fine as a second box).
    cabin_y0 = sill - 0.01
    if y1 - cabin_y0 > 0.02:
        inset = 0.04 * (x1 - x0)
        mesh.box((x0 + inset, cabin_y0, z0 + 0.15 * (z1 - z0)),
                 (x1 - inset, y1 - 0.01, z1 - 0.15 * (z1 - z0)), body)
    return mesh


def shell_mesh(spec):
    """Single-mesh ``SHELL``: the body with every hinged and loose part.

    ``LoadCar`` finds this by identifier ``SHELL`` and stores it on
    ``tCar_spec.shell_model``. It is never crushed, so the vertex limit of
    the crushable models does not apply.
    """
    if "skin" in spec:
        return skinned.shell_mesh(spec)
    mesh = brfile.Mesh()
    for part in [vehicle_mesh(spec), *vehicle_parts(spec).values()]:
        mesh.append(part)
    return mesh


def lod_and_shell_meshes(spec):
    """``{lod_name: mesh, \"SHELL\": mesh}`` in design units for ``spec``."""
    return {lod_model_name(spec): simple_mesh(spec), "SHELL": shell_mesh(spec)}


def lod_car_text_lines(spec):
    """Car-file lines for one extra LOD (count + min distance squared).

    Replaces the old ``0`` extra-levels line. Distances are in game units
    (the loaded car), matching ``detail_levels`` in LoadCar.
    """
    from datatree import v
    game = game_spec(spec)
    dist_sq = round((LOD_DISTANCE * game["scale"]) ** 2, 4)
    return [
        v(1, "extra levels of detail"),
        v(dist_sq, "LOD 1 min distance squared"),
    ]
