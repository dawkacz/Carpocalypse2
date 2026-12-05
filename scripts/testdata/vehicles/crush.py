"""Crush (.WAM) text for synthetic vehicles."""
from datatree import v

from vehicles.specs import VEHICLE_PARTS

def crush_text(spec):
    """Lines of CARS/<car>/<car>.WAM, the crush data LoadCarCrush (crush.c)
    reads for a VERSION 1 car: no crush limits, no bending, the split height
    and driver position, then one entry per actor. The body is "boring"
    (dents only); each VEHICLE_PARTS entry is a box-shaped "detach" part with
    no smashable materials."""
    (_, _, z0), (_, y1, z1) = spec["min"], spec["max"]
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
        v(1 + len(VEHICLE_PARTS), "number of crush data entries"),
        spec["name"].lower(), "normal", "boring", v(0, "smashable materials"),
    ]
    for suffix, ease, kind in VEHICLE_PARTS:
        lines += [spec["name"].lower() + suffix, "soft", "detach", ease, kind, "box", v(0, "smashable materials")]
    return lines
