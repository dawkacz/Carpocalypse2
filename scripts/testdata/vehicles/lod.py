"""Low-detail and SHELL stand-ins for the test cars (#87).

Retail cars ship a ``simple_*`` extra LOD (``LinkCrushModel`` pairs
``<stem>.1`` with the body actor) and a single-mesh ``SHELL`` model
(``LoadCar`` looks it up by identifier). The former is the design's coarse
``far`` mesh, so distant cars stay cheap.

``SHELL`` is not a stand-in for the distance, though: while a car is
undamaged, ``DoLODCarModels`` hides its parts and draws this one mesh in
their place, however close it is. So it is the whole car but the wheels.
"""
from vehicles.skinned import far_mesh, shell_mesh
from vehicles.specs import game_spec

# Linear distance (design units) at which the body switches to the ``.1``
# LOD. About 15 units (~100 m at WORLD_SCALE) keeps the detailed mesh for
# chase-cam distances and drops to the coarse one for far opponents. The car
# file stores distance squared in game units (after ``VEHICLE_SCALE``).
LOD_DISTANCE = 15.0


def lod_model_name(spec):
    """Model identifier of the extra LOD (``LinkCrushModel`` digit suffix)."""
    return spec["name"] + ".1"


def lod_and_shell_meshes(spec):
    """``{lod_name: mesh, \"SHELL\": mesh}`` in design units for ``spec``."""
    return {lod_model_name(spec): far_mesh(spec), "SHELL": shell_mesh(spec)}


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
