"""Detachable bumper and window part meshes, plus lorry freight actors."""
import brfile

from vehicles.lorry_cargo import lorry_cargo_parts
from vehicles.mesh import vehicle_cabin
from vehicles.specs import LIGHT_Y, VEHICLE_PARTS

def vehicle_parts(spec):
    """{identifier: brfile.Mesh} of the detachable parts in VEHICLE_PARTS:
    chrome bumpers across the front (-z) and rear ends below the lights, and a
    pale window pane on each face of the cabin (windscreen at -z, back
    window, both sides), standing 5 mm proud of it. Identifiers are the
    lower-case car name plus the suffix, so cars sharing the opponents'
    model storage never clash, and LoadCarCrushDataEntry's 4-character
    minimum is always met. A lorry also gets the cargo box and barn doors
    from lorry_cargo_parts; every other kind is exactly the six shared parts."""
    n = spec["name"]
    (_, _, z0), (_, _, z1) = spec["min"], spec["max"]
    bx, ly = spec["body_x"], LIGHT_Y[spec["kind"]]
    (cx0, cy0, cz0), (cx1, cy1, cz1) = vehicle_cabin(spec)
    bump, pane, t, m = n + "HUB.MAT", n + "WINDOW.MAT", 0.005, 0.012
    boxes = {
        "fbmp": ((-bx - 0.01, ly - 0.04, z0), (bx + 0.01, ly - 0.005, z0 + 0.02), bump),
        "rbmp": ((-bx - 0.01, ly - 0.04, z1 - 0.02), (bx + 0.01, ly - 0.005, z1), bump),
        "winf": ((cx0 + m, cy0 + m, cz0 - t), (cx1 - m, cy1 - m, cz0), pane),
        "winb": ((cx0 + m, cy0 + m, cz1), (cx1 - m, cy1 - m, cz1 + t), pane),
        "winl": ((cx0 - t, cy0 + m, cz0 + m), (cx0, cy1 - m, cz1 - m), pane),
        "winr": ((cx1, cy0 + m, cz0 + m), (cx1 + t, cy1 - m, cz1 - m), pane),
    }
    meshes = {}
    for suffix, *_ in VEHICLE_PARTS:
        mesh = brfile.Mesh()
        mesh.box(*boxes[suffix])
        meshes[n.lower() + suffix] = mesh
    for ident, mesh, _lines in lorry_cargo_parts(spec):
        meshes[ident] = mesh
    return meshes
