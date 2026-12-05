"""Crush (.WAM) text for synthetic vehicles."""
from datatree import v

from vehicles.lorry_cargo import lorry_cargo_parts
from vehicles.specs import VEHICLE_PARTS

def crush_text(spec):
    """Lines of CARS/<car>/<car>.WAM, the crush data LoadCarCrush (crush.c)
    reads for a VERSION 4 car: no crush limits, the bend and split positions,
    then one entry per actor. The body actor (the car's own name) is "boring"
    (dents only) — for a lorry that actor is the cab and chassis, not the
    freight. Each VEHICLE_PARTS entry is a box-shaped "detach" part with no
    smashable materials. A lorry appends the cargo-box and barn-door records
    from lorry_cargo_parts; other kinds do not, and their text is unchanged."""
    (_, _, z0), (_, y1, z1) = spec["min"], spec["max"]
    cargo = lorry_cargo_parts(spec)
    lines = ["VERSION 4"]
    for axis in "XYZ":
        lines += [v(0, "number of %s mins" % axis), v(0, "number of %s maxs" % axis)]
    lines += [
        v(1.5, "bendability factor"),
        v(z0, "bend point z min"),
        v(z1, "bend point z max"),
        v(1.0, "snappability factor"),
        v(y1 * 0.5, "y split position"),
        v("0,%.3f,0" % (y1 * 0.6), "driver position"),
        v(1 + len(VEHICLE_PARTS) + len(cargo), "number of crush data entries"),
        spec["name"].lower(), "normal", "boring", v(0, "smashable materials"),
    ]
    for suffix, ease, kind in VEHICLE_PARTS:
        lines += [spec["name"].lower() + suffix, "soft", "detach", ease, kind, "box", v(0, "smashable materials")]
    for _ident, _mesh, entry in cargo:
        lines += entry
    return lines
