"""LOADER: an amber articulated wheel loader with lugged tyres, lift arms, a
glazed cab and a toothed bucket that tears off in a hard crash."""
import math

import numpy as np

import parts
import tractor
from kit import Low, Region, mirrored

NAME = "loader"
PORTRAIT = (-7.2, 4.0, -8.8), (0.0, 1.30, -0.1)
MENU = (-7.8, 3.3, -9.6), (0.0, 1.35, -0.1)
FRONT, REAR = -1.173, 1.311
R, TYRE, TRACK, RIM = 0.7245, 0.520, 1.035, 0.400
CAB0, CAB1, CX = -0.50, 0.80, 0.70               # the cab: front, back, half width
FLOOR, ROOF = 1.62, 2.92
BUCKET = 1.40                                    # half width of the bucket

PAINTS = {**parts.PAINTS, "body": (0xEFA312, "paint"), "seat": (0x23211F, "leather"), "carpet": (0x202020, "rubber"), "dash": (0x232426, "plastic"),
          "iron": (0x3C4044, "satin", {"rough": 0.55}), "tread": (0x55595B, "steel"), "lug": (0x1D1D1E, "rubber"), "lampglass": (0xEEF2F4, "lens"),
          "amberlens": (0xEE8410, "lens"), "badge": (0xD8DADC, "chrome"), "edge": (0x8A8F93, "steel")}

GRID = {"z": [-1.17, 0.15, 1.31, 2.0], "y": [1.45, 2.2], "x": [-0.5, 0.0, 0.5]}

EVERY = {"L": "L", "R": "L", "T": "T", "F": "F", "B": "B"}


def regions():
    b = ("body", "bumpers")
    return {
        "L": Region("L", -2.42, 2.95, 0.30, 3.20, b, gain=1.28, dust=0.9),
        "T": Region("T", 0.0, 1.42, -2.42, 2.95, b, half=True, scale=0.60, turn=True),
        "F": Region("F", -1.40, 1.40, 0.30, 3.20, b, scale=0.70, gain=1.30, dust=0.7),
        "B": Region("B", -1.40, 1.40, 0.30, 3.20, b, scale=0.80, gain=1.30, dust=0.9),
        "KF": Region("F", -BUCKET - 0.02, BUCKET + 0.02, 0.06, 1.34, ("bucket",), scale=0.55, gain=1.30, dust=0.8),
        "KL": Region("L", -3.24, -2.30, 0.06, 1.34, ("bucket",), scale=0.45, gain=1.25, dust=0.8),
        "I": Region("T", 0.0, 0.70, -0.50, 0.80, ("interior",), half=True, scale=0.35, gain=1.1, turn=True),
        "S": Region("F", -0.70, 0.70, 1.50, 2.70, ("interior",), scale=0.35, gain=1.1),
        **parts.wheel_regions(R, TYRE, 0.80)}


def rubber(car, centre, s, r, width, rim, layer):
    """The tractor's chevrons on a loader's tyre."""
    tractor.rubber(car, centre, s, r, width, rim, layer)


def wall(z, y):
    return np.full_like(np.asarray(z, float), CX)


def block(car, lo, hi, r=0.04, paint="body", layer="body", actor="body", skip="U", **kw):
    car.box(actor, lo, hi, paint, r, layer=layer, uv="photo", regions=EVERY, skip=skip, **kw)


def prism(car, actor, outline, x0, x1, paint, layer="body", uv="swatch", regions=None):
    """A plate of the side outline [(z, y), ...], from x0 to x1."""
    n = len(outline)
    area = sum(outline[k][0] * outline[(k + 1) % n][1] - outline[(k + 1) % n][0] * outline[k][1] for k in range(n))
    if area < 0:
        outline = outline[::-1]
    v = [(x, y, z) for x in (x0, x1) for z, y in outline]
    faces = [tuple(range(n)), tuple(range(2 * n - 1, n - 1, -1))]
    faces += [(k, n + k, n + (k + 1) % n, (k + 1) % n) for k in range(n)]
    mid = np.mean(v, axis=0)
    out = []
    for f in faces:
        a, b, c = (np.array(v[i]) for i in f[:3])
        out.append(f if np.cross(b - a, c - a) @ (np.mean([v[i] for i in f], axis=0) - mid) > 0 else f[::-1])
    car.faces(actor, v, out, paint, uv, layer, regions=regions)


def build(car):
    v = lambda f, *a: float(f(*[np.array([q], float) for q in a])[0])
    frames(car, v)
    cab(car)
    arms(car)
    bucket(car)
    if car.quality != "lod":
        design = parts.truck_wheel("body", 10)
        for s in (-1, 1):
            for z in (FRONT, REAR):
                actor = "wheel_%d%s" % (z > 0, "LR"[s > 0])
                parts.wheel(car, (s * TRACK, R, z), R - (0 if car.high else 0.022), TYRE, RIM, design, actor, rubber=rubber)
                if car.quality == "low":
                    tractor.lugs(car, (s * TRACK, R, z), s, R - 0.022, TYRE, RIM, "wheels", actor)
    else:
        for s in (-1, 1):
            for z in (FRONT, REAR):
                parts.wheel(car, (s * TRACK, R, z), R, TYRE, RIM, None, "body")
    car.flap("doorl", "-x", (-CX, FLOOR, -0.02), (-CX, ROOF - 0.10, -0.02), (-CX, FLOOR, 0.74))
    car.flap("doorr", "+x", (CX, FLOOR, -0.02), (CX, ROOF - 0.10, -0.02), (CX, FLOOR, 0.74))
    car.flap("trunk", "x-z", (-0.60, 1.94, 1.10), (0.60, 1.94, 1.10), (-0.60, 1.90, 2.34))
    parts.photo_wheel(car, R, TYRE, RIM, parts.truck_wheel("body", 10), rubber=rubber)


def mudguard(car, s, zc, t0, t1):
    n = {"high": 40, "low": 5, "lod": 2}[car.quality]
    r0, r1 = R + 0.11, R + 0.17
    v = []
    for t in np.radians(np.linspace(t0, t1, n + 1)):
        for x, r in ((0.72, r0), (1.36, r0), (1.36, r1), (0.72, r1)):
            v.append((s * x, R + r * math.sin(t), zc + r * math.cos(t)))
    quads = [(4 * k + j, 4 * k + (j + 1) % 4, 4 * k + 4 + (j + 1) % 4, 4 * k + 4 + j) for k in range(n) for j in range(4)]
    quads += [(3, 2, 1, 0), (4 * n, 4 * n + 1, 4 * n + 2, 4 * n + 3)]
    if s > 0:
        quads = [q[::-1] for q in quads]
    car.faces("body", v, quads, "body", "photo", "body", regions=EVERY)


def frames(car, v):
    """Both halves of the chassis, the engine hood and the counterweight."""
    block(car, (-0.48, 0.58, -1.95), (0.48, 1.16, -0.40), 0.06, skip="")
    block(car, (-0.52, 0.58, 0.10), (0.52, 1.20, 2.30), 0.06, skip="U")
    car.lathe([(0.0, -0.36), (0.16, -0.36), (0.16, 0.36), (0.0, 0.36)], "iron", (0.0, 0.90, -0.14), "y", layer="extras", actor="body",
              low=[(0.0, -0.36), (0.16, -0.36), (0.16, 0.36), (0.0, 0.36)], sides=8)
    near = car.quality != "lod"                    # small things are left out of the far model
    for z in (FRONT, REAR) if near else ():        # axles
        car.box("body", (-0.82, R - 0.12, z - 0.12), (0.82, R + 0.12, z + 0.12), "iron", 0.04, layer="extras", skip="LR")
    for s in (-1, 1):
        mudguard(car, s, FRONT, 50, 130)
        mudguard(car, s, REAR, 40, 140)
    # the deck the cab stands on, and steps up to it
    block(car, (-0.74, 1.20, -0.46), (0.74, FLOOR, 0.86), 0.04, skip="U")
    for s in (-1, 1) if near else ():
        for k, y in enumerate((0.55, 0.90, 1.25)):
            car.box("body", (s * 0.95 - 0.17, y, 0.02 - 0.02 * k), (s * 0.95 + 0.17, y + 0.05, 0.30), "trim", 0.012, layer="extras",
                    detail=car.quality == "lod")
    # engine hood: its sides and ends, with the lid on top as a flap
    block(car, (-0.70, 1.20, 0.86), (0.70, 1.88, 2.34), 0.10, skip="UT")
    car.panel("trunk", "T", mirrored([(0, 1.10), (0.66, 1.10, 0.05), (0.66, 2.34, 0.05), (0, 2.34)]),
              lambda x, z: 1.93 - 0.05 * (np.abs(x) / 0.66) ** 4, "body", gap=0.005, depth=0.06)
    car.faces("body", [(-0.64, 1.70, 0.90), (0.64, 1.70, 0.90), (0.64, 1.70, 2.30), (-0.64, 1.70, 2.30)], [(0, 3, 2, 1)], "iron")
    car.faces("body", [(-0.68, 1.88, 0.86), (0.68, 1.88, 0.86), (0.68, 1.88, 1.10), (-0.68, 1.88, 1.10)], [(0, 3, 2, 1)], "body", "photo", regions=EVERY)
    # counterweight with the rear lamps
    lamp = (0.74, 0.92, 1.08, 1.26)
    car.tail_box = lamp
    end = lambda x, y: np.full_like(np.asarray(y, float), 2.82) - 0.10 * (np.abs(x) / 1.0) ** 4
    x0, x1, y0, y1 = lamp
    for s in (-1, 1):
        o = [(0, 0.62), (s * 0.94, 0.62, 0.10), (s * 0.99, 1.00), (s * 0.99, 1.45, 0.08), (0, 1.45)]
        glow = [(s * x0, y0, 0.02), (s * x1, y0, 0.02), (s * x1, y1, 0.02), (s * x0, y1, 0.02)]
        car.panel("body", "B", o, end, "body", holes=[] if car.quality == "lod" else [glow], gap=0, depth=0.55)
        if car.quality == "low":
            car.panel("body", "B", glow, end, "tailred", material="TAIL", gap=0)
        elif car.high:
            car.panel(None, "B", glow, lambda x, y: end(x, y) - 0.02, "trim", gap=0)
            for paint, a, b in (("backwhite", y0 + 0.008, y0 + 0.052), ("amberlens", y0 + 0.062, y0 + 0.106), ("brakered", y0 + 0.116, y1 - 0.008)):
                car.panel(None, "B", [(s * (x0 + 0.008), a, 0.006), (s * (x1 - 0.008), a, 0.006), (s * (x1 - 0.008), b, 0.006), (s * (x0 + 0.008), b, 0.006)],
                          end, paint, gap=0, off=0.012, depth=0.02)
    side_of = lambda s: [(s * 0.99, 0.66, 2.20), (s * 0.99, 0.66, 2.74), (s * 0.99, 1.45, 2.74), (s * 0.99, 1.45, 2.20)]
    for s in (-1, 1):
        car.faces("body", side_of(s), [(0, 1, 2, 3)] if s < 0 else [(3, 2, 1, 0)], "body", "photo", regions=EVERY)
    car.faces("body", [(-0.99, 1.45, 2.20), (0.99, 1.45, 2.20), (0.94, 1.45, 2.74), (-0.94, 1.45, 2.74)], [(3, 2, 1, 0)], "body", "photo", regions=EVERY)
    car.faces("body", [(-0.99, 0.62, 2.20), (0.99, 0.62, 2.20), (0.94, 0.62, 2.74), (-0.94, 0.62, 2.74)], [(0, 1, 2, 3)], "iron")
    car.faces("body", [(-0.99, 0.62, 2.20), (0.99, 0.62, 2.20), (0.99, 1.45, 2.20), (-0.99, 1.45, 2.20)], [(0, 1, 2, 3)], "body", "photo", regions=EVERY)
    car.box("rbmp", (-0.90, 0.52, 2.62), (0.90, 0.72, 2.89), "iron", 0.06, layer="bumpers", uv="photo", regions=EVERY)
    car.box("fbmp", (-0.60, 0.62, -2.12), (0.60, 0.86, -1.94), "iron", 0.05, layer="bumpers", uv="photo", regions=EVERY)
    # exhaust, air cleaner
    car.tube([(0.46, 1.90, 1.00), (0.46, 2.55, 1.00), (0.46, 2.70, 1.10)], 0.075, "iron", "extras", actor="body", sides=6)
    car.lathe([(0.0, 0.0), (0.12, 0.0), (0.12, 0.30), (0.06, 0.38), (0.0, 0.38)], "trim", (-0.42, 1.90, 0.99), "y", layer="extras", actor="body",
              low=[(0.12, 0.0), (0.12, 0.30), (0.0, 0.38)], sides=6)
    # headlamps on stalks at the front
    for s in (-1, 1) if near else ():
        car.tube([(s * 0.44, 1.10, -1.70), (s * 0.66, 1.55, -1.82), (s * 0.66, 1.66, -1.86)], 0.028, "iron", "extras", actor="body", sides=3)
        car.box("body", (s * 0.66 - 0.11, 1.58, -1.96), (s * 0.66 + 0.11, 1.78, -1.82), "trim", 0.035, layer="extras", uv="photo", regions=EVERY)
        if car.high:
            parts.round_lamp(car, s * 0.66, 1.68, -1.975, 0.072, layer="extras")
        parts.headlamp(car, "body", s * 0.66, 1.68, 0.070, -1.985, None, 8)
    if car.high:
        for y in np.linspace(0.80, 1.34, 8):       # the radiator grille in the counterweight
            car.strip("B", [(x, y) for x in np.linspace(-0.62, 0.62, 40)], end, 0.018, 0.012, "dark")
        for a, b in (("L", -1), ("R", 1)):
            for z in np.linspace(1.35, 2.05, 8):   # louvres in the hood's sides
                car.box(None, (b * 0.70 - 0.008, 1.40, z), (b * 0.70 + 0.008, 1.72, z + 0.04), "dark", 0.006)
            car.text("HL 130", a, 1.0, 1.55, 0.12, lambda x, y: np.full_like(np.asarray(y, float), 0.702), "ink", 0.003)
        for k in range(9):                          # warning stripes on the counterweight
            x = -0.86 + k * 0.215
            car.panel(None, "B", [(x, 0.66), (x + 0.10, 0.66), (x + 0.17, 0.76), (x + 0.07, 0.76)], end, "ink", gap=0, off=0.004, depth=0.004)


def cab(car):
    """A glass house on four posts, its doors as flaps."""
    for s in (-1, 1):
        for z in (CAB0, -0.02, CAB1 - 0.06):
            car.box("body", (s * CX - 0.05, FLOOR, z - 0.035), (s * CX + 0.05, ROOF, z + 0.035), "iron", 0.015, layer="extras", skip="UT")
        x = s * (CX + 0.012)
        a = (CAB0 + 0.04, -0.06)
        pane = [(x, FLOOR + 0.14, a[0]), (x, FLOOR + 0.14, a[1]), (x, ROOF - 0.12, a[1]), (x, ROOF - 0.12, a[0])]
        name = "win" + "lr"[s > 0]
        order = [(0, 1, 2, 3)] if s < 0 else [(3, 2, 1, 0)]
        glass(car, name, pane, order, "L" if s < 0 else "R")
        view = "L" if s < 0 else "R"
        hole = [(0.07, FLOOR + 0.16, 0.06), (0.65, FLOOR + 0.16, 0.06), (0.65, ROOF - 0.22, 0.06), (0.07, ROOF - 0.22, 0.06)]
        door = [(0.01, FLOOR), (CAB1 - 0.08, FLOOR), (CAB1 - 0.08, ROOF - 0.08, 0.05), (0.01, ROOF - 0.08, 0.05)]
        car.panel("door" + "lr"[s > 0], view, door, lambda z, y: wall(z, y) + 0.04, "body", holes=[hole], gap=0.005, depth=0.04)
        car.panel("door" + "lr"[s > 0], view, hole, lambda z, y: wall(z, y) + 0.04, "glass", off=-0.012, material="WINDOW", layer="glass", gap=0, depth=0)
    for z, name, order in ((CAB0 - 0.012, "winf", [(3, 2, 1, 0)]), (CAB1 - 0.015, "winb", [(0, 1, 2, 3)])):
        pane = [(-CX + 0.06, FLOOR + 0.14, z), (CX - 0.06, FLOOR + 0.14, z), (CX - 0.06, ROOF - 0.12, z), (-CX + 0.06, ROOF - 0.12, z)]
        glass(car, name, pane, order, "F" if name == "winf" else "B")
        y = FLOOR + 0.02
        car.box("body", (-CX, y, z - 0.025), (CX, y + 0.12, z + 0.025), "body", 0.012, uv="photo", regions=EVERY, skip="LR")
    block(car, (-CX - 0.09, ROOF - 0.08, CAB0 - 0.14), (CX + 0.09, ROOF + 0.12, CAB1 + 0.08), 0.07, skip="")
    car.faces("body", [(-CX, ROOF - 0.085, CAB0), (CX, ROOF - 0.085, CAB0), (CX, ROOF - 0.085, CAB1), (-CX, ROOF - 0.085, CAB1)], [(0, 1, 2, 3)], "seat")
    car.lathe([(0.075, 0.0), (0.072, 0.09), (0.040, 0.125), (0.0, 0.13)], "amber", (0.42, ROOF + 0.12, 0.55), "y", layer="extras", actor="body",
              low=[(0.078, 0.0), (0.065, 0.10), (0.0, 0.13)], sides=6)
    if car.quality == "lod":
        return
    how = dict(layer="interior", regions={"T": "I", "F": "S", "B": "S"}, uv="photo")
    car.faces("body", [(-CX, FLOOR + 0.01, CAB0), (CX, FLOOR + 0.01, CAB0), (CX, FLOOR + 0.01, CAB1), (-CX, FLOOR + 0.01, CAB1)], [(0, 3, 2, 1)],
              "carpet", **how)
    car.box("body", (-0.34, FLOOR, -0.46), (0.34, FLOOR + 0.34, -0.26), "dash", 0.05, skip="ULRF", **how)
    parts.seat(car, "body", 0.0, 0.36, FLOOR + 0.04, 0.50, back=0.60, head=False, depth=0.44)
    parts.steering_wheel(car, "body", 0.0, FLOOR + 0.52, -0.16, 0.18, tilt=45)


def glass(car, name, pane, order, view):
    if car.high:
        car.faces(name, pane, order, "glass", layer="glass")
        return
    p = [pane[i] for i in order[0]]
    for tri in ((0, 1, 2), (0, 2, 3)):
        a = [p[i] for i in tri]
        axis = 2 if view in "LR" else 0
        lo, hi = min(q[axis] for q in p), max(q[axis] for q in p)
        low = car.actors.setdefault(name, Low())
        low.tri(a, [(0.02 + 0.96 * (q[axis] - lo) / (hi - lo), 0.98 - 0.96 * (q[1] - FLOOR) / (ROOF - FLOOR)) for q in a], "WINDOW")


def arms(car):
    """Lift arms from the front frame to the bucket, and their rams."""
    near = car.quality != "lod"
    for s in (-1, 1):
        x0, x1 = sorted((s * 0.50, s * 0.66))
        arm = [(-0.60, 1.18), (-0.56, 1.52), (-1.45, 1.36), (-2.46, 0.62), (-2.40, 0.42), (-2.20, 0.46), (-1.38, 1.04)]
        prism(car, "body", arm if near else [arm[k] for k in (0, 1, 3, 4)], x0, x1, "body", uv="photo", regions=EVERY)
        car.box("body", (x0, 0.95, -0.80), (x1, 1.25, -0.52), "body", 0.04, uv="photo", regions=EVERY, skip="T")
        if not near:
            continue
        car.tube([(s * 0.42, 0.90, -0.70), (s * 0.42, 1.02, -1.45)], 0.075, "iron", "extras", actor="body", sides=5)
        car.tube([(s * 0.42, 1.02, -1.45), (s * 0.42, 1.09, -1.80)], 0.045, "chrome", "extras", actor="body", sides=4)
    car.box("body", (-0.50, 1.03, -1.90), (0.50, 1.18, -1.74), "body", 0.04, uv="photo", regions=EVERY, skip="LR")
    car.tube([(0.0, 1.20, -0.66), (0.0, 1.52, -1.52), (0.0, 1.14, -2.34)], 0.055, "iron", "extras", actor="body", sides=5)


def bucket(car):
    """The bucket (actor ``bckt``): a curved shell, side plates and teeth."""
    back = [(-2.96, 0.12), (-2.52, 0.14), (-2.40, 0.30), (-2.37, 0.62), (-2.42, 0.96), (-2.58, 1.16), (-2.86, 1.28)]
    inner = [(z - 0.055 if k else z, y + (0.06 if k < 3 else -0.02)) for k, (z, y) in enumerate(back)]
    xs = (-BUCKET, -0.47, 0.47, BUCKET)
    n = len(back)
    regions_ = {"F": "KF", "B": "KF", "L": "KL", "R": "KL"}
    for curve_, flip, paint in ((back, False, "body"), (inner, True, "iron")):
        v = [(x, y, z) for x in xs for z, y in curve_]
        quads = [(j * n + k, j * n + k + 1, (j + 1) * n + k + 1, (j + 1) * n + k) for j in range(len(xs) - 1) for k in range(n - 1)]
        # the outside faces away from the hollow
        a, b, c = (np.array(v[i]) for i in quads[0][:3])
        outward = np.cross(b - a, c - a)[1] < 0
        if outward == flip:
            quads = [q[::-1] for q in quads]
        car.faces("bckt", v, quads, paint, "photo" if not flip else "swatch", "bucket", regions=regions_)
    plate = back + [(-2.96, 0.30)]
    for s in (-1, 1):
        x0, x1 = sorted((s * BUCKET, s * (BUCKET + 0.05)))
        prism(car, "bckt", [(z, y) for z, y in plate], x0, x1, "body", "bucket", "photo", regions_)
    if car.quality != "lod":                       # the cutting edge and the lip
        prism(car, "bckt", [(-3.04, 0.09), (-2.90, 0.09), (-2.90, 0.20), (-2.99, 0.16)], -BUCKET, BUCKET, "edge", "bucket")
        prism(car, "bckt", [(-2.90, 1.24), (-2.80, 1.25), (-2.80, 1.31), (-2.90, 1.30)], -BUCKET, BUCKET, "iron", "bucket")
    teeth = 7 if car.quality != "lod" else 3
    for k in range(teeth):
        x = -BUCKET + 0.13 + k * (2 * BUCKET - 0.26) / (teeth - 1)
        prism(car, "bckt", [(-3.20, 0.09), (-3.02, 0.09), (-3.02, 0.17)], x - 0.065, x + 0.065, "edge", "bucket")
