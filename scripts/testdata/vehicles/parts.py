"""Detachable bumper, window, flap and lorry-freight part meshes."""
import brfile

from vehicles import skinned
from vehicles.loader import loader_parts
from vehicles.lorry_cargo import lorry_cargo_parts
from vehicles.mesh import flap_mesh_and_hinges, flap_panels, vehicle_cabin
from vehicles.specs import LIGHT_Y, VEHICLE_PARTS

def _classic_boxes(spec):
    """Bumper and window boxes every vehicle has had: chrome bumpers across
    the front (-z) and rear ends below the lights, and a pale window pane on
    each face of the cabin (windscreen at -z, back window, both sides),
    standing 5 mm proud of it."""
    n = spec["name"]
    (_, _, z0), (_, _, z1) = spec["min"], spec["max"]
    # A loader's bucket fills the front of its box, so its bumper is on the
    # front frame behind the bucket instead of at min z.
    z0 = spec.get("front_bumper_z", z0)
    bx, ly = spec["body_x"], LIGHT_Y[spec["kind"]]
    (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    bump, pane, t, m = n + "HUB.MAT", n + "WINDOW.MAT", 0.005, 0.012
    return {
        "fbmp": ((-bx - 0.01, ly - 0.04, z0), (bx + 0.01, ly - 0.005, z0 + 0.02), bump),
        "rbmp": ((-bx - 0.01, ly - 0.04, z1 - 0.02), (bx + 0.01, ly - 0.005, z1), bump),
        "winf": ((cx0 + m, cy0 + m, cz0 - t), (cx1 - m, cy1 - m, cz0), pane),
        "winb": ((cx0 + m, cy0 + m, cz1), (cx1 - m, cy1 - m, cz1 + t), pane),
        "winl": ((cx0 - t, cy0 + m, cz0 + m), (cx0, cy1 - m, cz1 - m), pane),
        "winr": ((cx1, cy0 + m, cz0 + m), (cx1 + t, cy1 - m, cz1 - m), pane),
    }


def _side_window(door, side):
    """Glass strip just outside the upper part of a side door.

    The pane stays its own actor (it still pops off on its own). Sitting it
    on the door skin is what makes the closed door look glazed.
    """
    outer = door["mn"][0] if side < 0 else door["mx"][0]
    span = door["mx"][1] - door["mn"][1]
    y0 = door["mn"][1] + span * 0.52
    y1 = door["mx"][1] - 0.004
    z0 = door["mn"][2] + 0.012
    z1 = door["mx"][2] - 0.012
    if side < 0:
        return (outer - 0.006, y0, z0), (outer - 0.001, y1, z1)
    return (outer + 0.001, y0, z0), (outer + 0.006, y1, z1)


def _rear_glass_on_panel(spec, panel):
    """Back window on the outer face of an upright hatch or tailgate."""
    (cx0, cy0, _cz0), (cx1, cy1, _cz1) = vehicle_cabin(spec)
    z = panel["mx"][2]
    belt = cy0 + (cy1 - cy0) * 0.42
    top = min(panel["mx"][1] - 0.006, cy1 - 0.006)
    return (cx0 + 0.016, belt, z), (cx1 - 0.016, top, z + 0.005)


def vehicle_parts(spec):
    """{identifier: brfile.Mesh} of the detachable parts.

    Every vehicle gets the ``VEHICLE_PARTS`` bumpers and windows. Car, pickup
    and off-road stems also get the ``flap_panels`` actors (bonnet, trunk or
    tailgate, ``doorl`` and ``doorr``). A lorry also gets the cargo box and
    barn doors from ``lorry_cargo_parts``, and does not get those flap panels;
    a loader gets its Blender bucket from ``loader_parts`` and no flap panels.
    Identifiers are the lower-case car name plus the suffix, so cars sharing
    the opponents' model storage never clash. ``LoadCarCrushDataEntry``
    requires at least 4 characters and copies the name into
    ``tCar_crush_buffer_entry.actor_name`` (16 bytes), so the identifier is
    at most 15 characters. A vehicle with a ``skin`` has the parts that its
    design has (``vehicles/skinned.py``).
    """
    if "skin" in spec:
        return skinned.vehicle_parts(spec)
    n = spec["name"]
    pane = n + "WINDOW.MAT"
    boxes = _classic_boxes(spec)
    panels = flap_panels(spec)
    if panels:
        by_suffix = {panel["suffix"]: panel for panel in panels}
        for suffix, side in (("winl", -1), ("winr", 1)):
            mn, mx = _side_window(by_suffix["door" + ("l" if side < 0 else "r")], side)
            boxes[suffix] = (mn, mx, pane)
        if spec.get("menu_style") == "hatchback" or spec["kind"] == "offroad":
            rear = by_suffix.get("trunk", by_suffix.get("tailgate"))
            mn, mx = _rear_glass_on_panel(spec, rear)
            boxes["winb"] = (mn, mx, pane)
    meshes = {}
    for suffix, *_ in VEHICLE_PARTS:
        mesh = brfile.Mesh()
        mesh.box(*boxes[suffix])
        meshes[n.lower() + suffix] = mesh
    for ident, mesh, _lines in lorry_cargo_parts(spec) + loader_parts(spec):
        meshes[ident] = mesh
    for panel in panels:
        mesh, _hinges = flap_mesh_and_hinges(panel)
        meshes[n.lower() + panel["suffix"]] = mesh
    return meshes
