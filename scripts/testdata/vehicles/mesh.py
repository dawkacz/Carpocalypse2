"""In-race vehicle body meshes."""
import brfile

from vehicles.specs import LIGHT_Y

# How far the lorry cab extends back from the nose (min z), in model units.
# The cargo actors in lorry_cargo.py start just behind this so the freight
# mesh does not intersect the cab that stays on the body crush entry.
LORRY_CAB_LENGTH = 0.25

def vehicle_cabin(spec):
    """(min, max) corners of the vehicle's glass cabin box, by kind."""
    (_, _, z0), (_, y1, z1) = spec["min"], spec["max"]
    bx = spec["body_x"]
    return {
        "car": ((-0.1, 0.09, -0.08), (0.1, y1 - 0.015, 0.17)),
        "pickup": ((-0.11, 0.11, -0.17), (0.11, 0.21, 0.02)),
        "offroad": ((-0.12, 0.16, -0.1), (0.12, 0.255, z1 - 0.02)),
        "lorry": ((-bx + 0.01, 0.24, z0 + 0.01), (bx - 0.01, 0.34, z0 + 0.24)),
    }[spec["kind"]]
def vehicle_mesh(spec):
    """The visible vehicle as one brfile.Mesh, roughly inside its collision
    box: a body shaped by its kind, two headlights at the front (-z) and an
    octagonal tyre with a hub at both ends of each axle, touching the ground
    (y = 0) and sticking out of the body sides. Lengths in model units."""
    n = spec["name"]
    body, glass, dark = n + ".MAT", n + "GLASS.MAT", n + "TYRE.MAT"
    (_, _, z0), (_, y1, z1) = spec["min"], spec["max"]
    bx, r = spec["body_x"], spec["radius"]
    mesh = brfile.Mesh()
    kind = spec["kind"]
    if kind == "car":
        # Low slab with a glass cabin and a body-coloured roof.
        mesh.box((-bx, r * 0.6, z0), (bx, 0.09, z1), body)
        mesh.box(*vehicle_cabin(spec), glass)
        mesh.box((-0.105, y1 - 0.015, -0.085), (0.105, y1, 0.175), body)
    elif kind == "pickup":
        # Cab at the front, an open bed with low walls behind it.
        mesh.box((-bx, 0.035, z0), (bx, 0.11, z1), body)
        mesh.box(*vehicle_cabin(spec), glass)
        mesh.box((-0.115, 0.21, -0.175), (0.115, y1, 0.025), body)
        for side in (-1, 1):
            mesh.box((side * bx - (0.015 if side > 0 else 0), 0.11, 0.03),
                     (side * bx + (0.015 if side < 0 else 0), 0.16, z1), body)
        mesh.box((-bx, 0.11, z1 - 0.015), (bx, 0.16, z1), body)
        mesh.box((-bx, 0.11, 0.03), (bx, 0.16, 0.045), body)
    elif kind == "offroad":
        # High ground clearance, a long boxy cabin, roof bars, a bull bar
        # and a spare wheel on the tailgate.
        mesh.box((-bx, 0.05, z0 + 0.01), (bx, 0.16, z1 - 0.01), body)
        mesh.box(*vehicle_cabin(spec), glass)
        mesh.box((-0.125, 0.255, -0.105), (0.125, 0.275, z1 - 0.015), body)
        for z in (-0.05, 0.2):
            mesh.box((-0.11, 0.275, z - 0.01), (0.11, y1, z + 0.01), dark)
        mesh.box((-0.12, 0.03, z0), (0.12, 0.08, z0 + 0.01), dark)
        mesh.box((-0.055, 0.08, z1 - 0.01), (0.055, 0.19, z1), dark)
    else:  # lorry
        # Dark chassis and a cab with a windscreen band. The white cargo
        # volume is not part of this mesh: it is a child actor (lorry_cargo)
        # so it can detach without removing the cab's boring crush entry.
        cab_back = z0 + LORRY_CAB_LENGTH
        mesh.box((-0.15, 0.05, z0), (0.15, 0.1, z1), dark)
        mesh.box((-bx, 0.06, z0), (bx, 0.24, cab_back), body)
        mesh.box(*vehicle_cabin(spec), glass)
        mesh.box((-bx, 0.34, z0), (bx, 0.38, cab_back), body)
    for side in (-1, 1):
        mesh.box((side * 0.09 - 0.02, LIGHT_Y[kind], z0 - 0.005), (side * 0.09 + 0.02, LIGHT_Y[kind] + 0.02, z0), n + "LIGHTS.MAT")
    half_w = r * 0.45  # tyre half width grows with the wheel
    for z in spec["axles"]:
        for side in (-1, 1):
            mesh.cylinder_x((side * (bx + half_w), r, z), r, half_w, dark)
            mesh.cylinder_x((side * (bx + 2 * half_w), r, z), r * 0.45, 0.006, n + "HUB.MAT")
    return mesh
