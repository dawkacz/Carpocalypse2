"""TRACTOR: a small farm tractor of the fifties: orange bonnet, cast iron
below, a tall exhaust and big lugged rear tyres. The driver sits outside."""
import math

import numpy as np

import parts
from kit import Region, curve, line, mirrored

NAME = "tractor"
PORTRAIT = (-4.5, 2.3, -5.2), (0.0, 0.80, 0.05)
MENU = (-5.0, 2.0, -5.8), (0.0, 0.84, 0.05)
FRONT, REAR = -1.12, 0.74
R, TYRE = 0.655, 0.300                    # the rear, driven pair
R2, TYRE2 = 0.310, 0.135                  # the steered pair
TRACK, TRACK2 = 0.680, 0.560
FOOT, NOSE, DASH = 0.735, -1.40, -0.16    # the bonnet: its lower edge and its ends
GUARD = 0.745                             # radius of the mudguards
IN, OUT = 0.515, 0.855                    # their inner and outer edges

PAINTS = {**parts.PAINTS, "body": (0xD2561B, "paint"), "iron": (0x4A5054, "satin", {"rough": 0.55}), "iron2": (0x5C6367, "satin", {"rough": 0.5}),
          "ivory": (0xEDE4CC, "paint"), "seat": (0x23211F, "leather"), "rust": (0x5A3A28, "steel", {"rough": 0.7}), "tread": (0x55595B, "steel"),
          "brass": (0xB98F42, "satin"), "copper": (0xB06A3A, "satin"), "belt": (0x151515, "rubber"), "lampglass": (0xEEF2F4, "lens"),
          "amberlens": (0xEE8410, "lens"), "badge": (0xD8DADC, "chrome"), "lug": (0x1D1D1E, "rubber"), "dial": (0x101012, "plastic")}

GRID = {"z": [-1.10, -0.80, -0.48], "y": [0.92], "x": [-0.13, 0.0, 0.13]}

half = curve((-1.40, 0.205), (-1.25, 0.232), (-0.60, 0.250), (-0.16, 0.262))
crest = curve((-1.40, 1.080), (-1.20, 1.128), (-0.70, 1.165), (-0.16, 1.195))
SHOULDER = 0.085                          # the bonnet's rounded edge


def shoulder(z):
    return crest(z) - SHOULDER


def flank(z, y):
    return half(np.asarray(z, float)) + 0.0 * np.asarray(y, float)


def hood(x, z):
    e = np.clip(1 - (half(z) - np.abs(x)) / 0.11, 0, 1)
    return crest(z) - SHOULDER * (1 - np.sqrt(np.clip(1 - e * e, 0, 1))) - 0.012 * (np.abs(x) / half(z)) ** 2


def front(x, y):
    return NOSE - 0.045 * (1 - np.clip(np.abs(x) / 0.21, 0, 1) ** 2.4) + 0.10 * np.clip((y - 0.95) / 0.13, 0, 1) ** 2


def regions():
    b = ("body", "bumpers")
    return {
        "L": Region("L", -1.64, 1.36, 0.24, 1.22, b, gain=1.30, dust=0.8),
        "T": Region("T", 0.0, 0.52, -1.64, 1.36, b, half=True, scale=0.55, turn=True),
        "F": Region("F", -0.45, 0.45, 0.24, 1.22, b, gain=1.32, dust=0.6),
        "B": Region("B", -0.45, 0.45, 0.24, 1.22, b, gain=1.30, dust=0.8),
        "GL": Region("L", REAR - 0.80, REAR + 0.80, 0.60, 1.44, ("guard",), scale=0.45, gain=1.2, dust=0.4),
        "GT": Region("T", 0.50, 0.87, REAR - 0.80, REAR + 0.80, ("guard",), half=True, scale=0.55, turn=True),
        "GF": Region("F", 0.50, 0.87, 0.60, 1.44, ("guard",), half=True, scale=0.45, gain=1.2, dust=0.4),
        "I": Region("T", -0.32, 0.32, 0.30, 1.05, ("interior",), scale=0.45, gain=1.1),
        "S": Region("B", -0.32, 0.32, 0.80, 1.40, ("interior",), scale=0.40, gain=1.2),
        "SF": Region("F", -0.32, 0.32, 0.80, 1.40, ("interior",), scale=0.45, gain=1.2),
        "D": Region("B", -0.28, 0.28, 0.72, 1.20, ("dash",), scale=0.60, gain=1.2),
        **parts.wheel_regions(R, TYRE, 0.80),
        **parts.wheel_regions(R2, TYRE2, 0.95, "2")}


def lugs(car, centre, s, r, width, rim, layer, actor=None):
    """The chevron bars of a driven tyre, two staggered rows."""
    n = 20
    for row in (0, 1):
        for k in range(n):
            t0 = 2 * math.pi * (k + 0.5 * row) / n
            m = -1 if row else 1
            v = []
            for u, dt in ((0.02, 0.0), (0.46, 0.30)):          # from the middle of the tread to its shoulder
                for d in (-0.030, 0.030):
                    for top in (0, 1):
                        t = t0 + dt + d / r * (1.0 if not top else 0.72)
                        q = r + ((-0.055, -0.006)[top] if u > 0.4 else (-0.014, 0.022)[top])
                        v.append((centre[0] + m * u * width, centre[1] + q * math.cos(t), centre[2] + q * math.sin(t)))
            f = [(1, 3, 7, 5), (0, 1, 5, 4), (2, 6, 7, 3), (4, 5, 7, 6), (0, 2, 3, 1)]
            mid = np.mean(v, axis=0)
            faces = []
            for q in f:
                a, b, c_ = (np.array(v[i]) for i in q[:3])
                faces.append(q if np.cross(b - a, c_ - a) @ (np.mean([v[i] for i in q], axis=0) - mid) > 0 else q[::-1])
            car.faces(actor, v, faces if car.high else faces[:4], "lug", layer=layer)


def rubber(car, centre, s, r, width, rim, layer):
    parts.tyre(car, centre, s, r - 0.022, width, rim, layer, tread=False)
    lugs(car, centre, s, r - 0.022, width, rim, layer)


def ribbed(car, centre, s, r, width, rim, layer):
    """A front tyre: three ribs round it."""
    parts.tyre(car, centre, s, r - 0.008, width, rim, layer, tread=False)
    for a in (-0.27, 0.0, 0.27):
        w = 0.05 * width
        car.lathe([(r - 0.012, a * width - w), (r, a * width - w * 0.6), (r, a * width + w * 0.6), (r - 0.012, a * width + w)], "tyre", centre, layer=layer)


def build(car):
    v = lambda f, *a: float(f(*[np.array([q], float) for q in a])[0])
    # -- bonnet: one shell that tips up at its rear edge -----------------------------
    zf = NOSE + 0.045
    for s in "LR":
        car.panel("bonnet", s, [(zf, FOOT), (zf, v(shoulder, zf)), car.follow(shoulder, zf, DASH, swap=True), (DASH, FOOT)], flank, "body", gap=0, depth=0.004)
    xs = np.linspace(-1, 1, 41) if car.high else np.array([-1, -0.62, 0, 0.62, 1.0])
    ridge = lambda z: line(*[(x * v(half, z), z) for x in xs])
    car.panel("bonnet", "T", [ridge(zf), car.follow(half, zf, DASH), line(*reversed(ridge(DASH)[1])), line(*[(-x, z) for x, z in reversed(car.follow(half, zf, DASH)[1])])], hood, "body", gap=0, depth=0.004)
    # -- grille: a shield with rounded shoulders ---------------------------------------
    w0 = v(half, zf)
    up = [(x * w0, v(hood, x * w0, zf)) for x in xs]
    shield = [(-w0, FOOT - 0.10), (w0, FOOT - 0.10), line(*reversed(up))]
    car.panel("body", "F", shield, lambda x, y: np.minimum(front(x, y), zf), "body", gap=0)
    # -- dash panel, facing the driver ----------------------------------------------------
    w1 = v(half, DASH)
    up = [(x * w1, v(hood, x * w1, DASH)) for x in xs]
    car.panel("body", "B", [(-w1, FOOT), (w1, FOOT), line(*reversed(up))], lambda x, y: np.full_like(y, DASH), "body", gap=0, region="D", layer="dash")
    # -- cast iron: engine, clutch housing, gearbox, axles ----------------------------------
    how = dict(uv="photo", regions={"L": "L", "R": "L"})
    car.box("body", (-w0 + 0.004, FOOT - 0.10, zf + 0.004), (w0 - 0.004, FOOT + 0.02, -1.236), "body", 0.0, **how)
    car.box("body", (-0.150, 0.385, -1.24), (0.150, FOOT + 0.02, -0.42), "iron", 0.02, **how)
    car.box("body", (-0.205, 0.420, -0.42), (0.205, FOOT + 0.02, -0.14), "iron", 0.05, **how)
    car.box("body", (-0.165, 0.440, -0.14), (0.165, 0.760, 0.42), "iron", 0.04, skip="F", **how)
    car.box("body", (-0.225, 0.430, 0.42), (0.225, 0.850, 1.00), "iron", 0.05, uv="photo", regions={"L": "L", "R": "L", "T": "T", "B": "B"})
    car.box("body", (-0.520, 0.560, REAR - 0.10), (0.520, 0.750, REAR + 0.10), "iron", 0.06, skip="LR", uv="photo", regions={"T": "T", "B": "B"})
    car.box("body", (-0.480, 0.275, FRONT - 0.045), (0.480, 0.365, FRONT + 0.045), "body", 0.015, skip="LR", uv="photo", regions={"F": "F", "T": "T"})
    car.box("body", (-0.075, 0.345, FRONT - 0.07), (0.075, 0.420, FRONT + 0.07), "iron", 0.01, detail=True)
    for s in (-1, 1):
        car.box("body", (min(s * 0.17, s * 0.50), 0.505, -0.18), (max(s * 0.17, s * 0.50), 0.530, 0.20), "tread", 0.004, uv="photo")
    # -- front weight and rear linkage ---------------------------------------------------------
    car.box("fbmp", (-0.190, 0.420, -1.575), (0.190, 0.640, NOSE + 0.01), "body", 0.03, layer="bumpers", uv="photo", skip="B")
    car.box("rbmp", (-0.300, 0.385, 1.02), (0.300, 0.435, 1.09), "iron2", 0.01, layer="bumpers", uv="photo")
    car.box("rbmp", (-0.045, 0.395, 0.98), (0.045, 0.425, 1.30), "iron2", 0.006, layer="bumpers", uv="photo")
    for s in (-1, 1):
        car.box("rbmp", (s * 0.27 - 0.018, 0.40, 0.90), (s * 0.27 + 0.018, 0.44, 1.24), "iron2", 0.006, layer="bumpers", uv="photo", skip="F")
    guards(car, v)
    post(car, v)
    lamps(car, v)
    if car.high:
        details(car, v)
    if car.quality != "lod":
        for s in (-1, 1):
            actor = "wheel_1%s" % "LR"[s > 0]
            parts.wheel(car, (s * TRACK, R, REAR), R - (0 if car.high else 0.022), TYRE, 0.375, parts.truck_wheel("ivory", 8), actor, rubber=rubber)
            if car.quality == "low":
                lugs(car, (s * TRACK, R, REAR), s, R - 0.022, TYRE, 0.375, "wheels", actor)
            parts.wheel(car, (s * TRACK2, R2, FRONT), R2, TYRE2, 0.190, parts.truck_wheel("ivory", 5), "wheel_0%s" % "LR"[s > 0], key="2", rubber=ribbed)
    else:
        for s in (-1, 1):                          # the far model keeps its big wheels
            parts.wheel(car, (s * TRACK, R, REAR), R, TYRE, 0.375, None, "body")
            parts.wheel(car, (s * TRACK2, R2, FRONT), R2, TYRE2, 0.190, None, "body", key="2")
    car.flap("bonnet", "x+z", (-w1, FOOT, DASH), (w1, FOOT, DASH), (-w0, FOOT, zf))
    parts.photo_wheel(car, R, TYRE, 0.375, parts.truck_wheel("ivory", 8), rubber=rubber)
    parts.photo_wheel(car, R2, TYRE2, 0.190, parts.truck_wheel("ivory", 5), "2", ribbed)


def guards(car, v):
    """Mudguards: a band over the wheel, a wall towards the driver."""
    n = {"high": 50, "low": 7, "lod": 4}[car.quality]
    a = np.radians(np.linspace(22, 172, n + 1))
    at = lambda t, r: (R + r * math.sin(t), REAR + r * math.cos(t))
    how = dict(layer="guard", uv="photo", regions={"L": "GL", "R": "GL", "T": "GT", "F": "GF", "B": "GF"}, smooth=True)
    for s in (-1, 1):
        actor = "wing" + "lr"[s > 0]
        p, q = [], []
        for t in a:
            y, z = at(t, GUARD)
            p += [(s * IN, y, z), (s * OUT, y, z)]
        for t in a:
            y, z = at(t, GUARD - 0.012)
            p += [(s * IN, y, z), (s * OUT, y, z)]
        m = 2 * (n + 1)
        for k in range(n):
            o = [(2 * k, 2 * k + 1, 2 * k + 3, 2 * k + 2)]
            q += o + [tuple(m + i for i in o[0][::-1])]
        # the wall down to the footplate's height
        base = len(p)
        for t in a:
            y, z = at(t, GUARD)
            p += [(s * IN, y, z), (s * IN, min(0.80, y - 0.01), z)]
        back = [(a_ + s * 0.008, b_, c_) for a_, b_, c_ in p]            # its other side
        inner = [(base + 2 * k, base + 2 * k + 1, base + 2 * k + 3, base + 2 * k + 2) for k in range(n)]
        up = np.cross(np.subtract(p[1], p[0]), np.subtract(p[3], p[0]))[1] > 0
        band = q if up else [f[::-1] for f in q]
        car.faces(actor, p, band, "body", **how)
        n0 = np.cross(np.subtract(p[inner[n // 2][1]], p[inner[n // 2][0]]), np.subtract(p[inner[n // 2][2]], p[inner[n // 2][0]]))[0]
        towards = [f if n0 * s < 0 else f[::-1] for f in inner]
        car.faces(actor, p, towards, "body", **how)
        if car.high:
            for r_, x in ((GUARD, OUT), (GUARD + 0.002, IN)):
                car.tube([(s * x, *at(t, r_)) for t in a], 0.011, "body", "guard")
            car.box(None, (s * IN - 0.02, 1.18, REAR - 0.18), (s * IN + 0.02, 1.215, REAR + 0.20), "trim", 0.01, "guard")
        else:
            car.faces(actor, back, [f[::-1] for f in towards], "iron", layer="guard")


def post(car, v):
    """Seat, steering wheel, levers."""
    how = dict(layer="interior", regions={"T": "I", "B": "S", "F": "SF"}, uv="photo")
    car.box("body", (-0.215, 0.965, 0.46), (0.215, 1.040, 0.86), "seat", 0.035, **how)
    car.box("body", (-0.200, 1.030, 0.82), (0.200, 1.300, 0.885), "seat", 0.03, tilt=12, skip="U", **how)
    car.box("body", (-0.045, 0.84, 0.62), (0.045, 0.97, 0.72), "iron", 0.01, layer="extras", skip="UT")
    if car.quality == "lod":
        return
    parts.steering_wheel(car, "body", 0.0, 1.305, 0.205, 0.205, tilt=62)
    car.tube([(0.0, 1.00, DASH - 0.02), (0.0, 1.31, 0.225)], 0.018, "trim", "extras", actor="body", sides=4)
    for x, y, z in ((-0.10, 1.02, 0.30), (0.085, 0.99, 0.34)):
        car.tube([(x * 0.6, 0.74, 0.18), (x, y, z)], 0.009, "steel", "extras", actor="body", sides=3)
        car.lathe([(0.0, -0.02), (0.019, -0.008), (0.019, 0.010), (0.0, 0.022)], "trim", (x, y + 0.01, z), "y", 20, layer="extras")


def lamps(car, v):
    how = dict(layer="body", uv="photo", regions={"F": "F", "B": "B", "L": "L", "R": "L", "T": "T"})
    for s in (-1, 1):
        at = (s * 0.335, 0.985, -1.235)
        parts.headlamp(car, "body", at[0], at[1], 0.068, at[2] - 0.060)
        if car.high:
            parts.round_lamp(car, at[0], at[1], at[2] - 0.05, 0.078)
            car.lathe([(0.0, 0.105), (0.035, 0.100), (0.070, 0.055), (0.088, -0.010), (0.090, -0.040)], "body", at, "z")
            car.tube([(s * 0.225, 0.935, -1.20), (s * 0.30, 0.930, -1.20), (s * 0.335, 0.905, -1.215)], 0.013, "iron")
        elif car.quality == "low":
            n = 8
            ring = lambda r, z: [(at[0] + r * math.cos(2 * math.pi * k / n), at[1] + r * math.sin(2 * math.pi * k / n), at[2] + z) for k in range(n)]
            p = ring(0.090, -0.055) + ring(0.075, 0.045) + [(at[0], at[1], at[2] + 0.10)]
            car.faces("body", p, [tuple(range(n))[::-1]], "chrome", **how)
            car.faces("body", p, [(k, (k + 1) % n, n + (k + 1) % n, n + k) for k in range(n)] + [(n + k, n + (k + 1) % n, 2 * n) for k in range(n)], "body", **how)
    # rear lamps on the mudguards' slope
    lamp = (0.655, 0.775, 1.010, 1.090)
    car.tail_box = lamp
    z = 1.455
    flat = lambda x, y: np.full_like(np.asarray(y, float), z)
    for s in (-1, 1):
        actor = "wing" + "lr"[s > 0]
        a, b = sorted((s * (lamp[0] - 0.008), s * (lamp[1] + 0.008)))
        car.box(actor, (a, lamp[2] - 0.008, 1.36), (b, lamp[3] + 0.008, z - 0.001), "trim", 0.008, layer="body", skip="" if car.quality == "low" else "U")
        if car.quality == "low":
            car.panel(actor, "B", [(s * lamp[0], lamp[2]), (s * lamp[1], lamp[2]), (s * lamp[1], lamp[3]), (s * lamp[0], lamp[3])], flat, "tailred", material="TAIL", gap=0)
        elif car.high:
            for paint, x0, x1 in (("amberlens", 0.738, 0.771), ("brakered", 0.692, 0.734), ("backwhite", 0.659, 0.688)):
                car.panel(None, "B", [(s * x0, lamp[2] + 0.004, 0.005), (s * x1, lamp[2] + 0.004, 0.005), (s * x1, lamp[3] - 0.004, 0.005), (s * x0, lamp[3] - 0.004, 0.005)],
                          flat, paint, gap=0, off=0.012, depth=0.012)
    # exhaust and air cleaner stand up through the bonnet
    y = v(hood, 0.10, -0.86) - 0.02
    car.lathe([(0.018, y), (0.018, 1.300), (0.036, 1.315), (0.036, 1.560), (0.018, 1.580), (0.018, 1.770), (0.014, 1.770), (0.014, 1.60)], "rust", (0.10, 0, -0.86), "y",
              layer="extras", actor="body", low=[(0.022, y), (0.022, 1.300), (0.040, 1.320), (0.040, 1.560), (0.022, 1.580), (0.022, 1.770), (0.0, 1.770)], sides=6)
    y = v(hood, 0.09, -0.55) - 0.02
    car.lathe([(0.022, y), (0.022, 1.330), (0.055, 1.350), (0.060, 1.420), (0.050, 1.465), (0.0, 1.475)], "iron2", (-0.09, 0, -0.55), "y",
              layer="extras", actor="body", low=[(0.025, y), (0.025, 1.330), (0.060, 1.350), (0.060, 1.430), (0.0, 1.475)], sides=6)


def details(car, v):
    # bonnet: a chrome bead down the middle, louvres, a moulded line
    car.strip("T", [(0.0, z) for z in np.linspace(NOSE + 0.06, DASH - 0.04, 80)], hood, 0.007, 0.007, "chrome")
    car.lathe([(0.042, 0.0), (0.040, 0.020), (0.014, 0.028), (0, 0.028)], "chrome", (0.0, v(hood, 0, -0.36), -0.36), "y", 40)
    for a, b in (("L", -1), ("R", 1)):
        x = lambda z: b * v(half, z)
        for k in range(9):
            z = -1.12 + 0.052 * k
            car.box(None, (min(x(z), x(z) + b * 0.010), 0.800, z), (max(x(z), x(z) + b * 0.010), 0.960, z + 0.024), "body", 0.005)
            car.box(None, (min(x(z), x(z) + b * 0.002), 0.803, z + 0.024), (max(x(z), x(z) + b * 0.002), 0.957, z + 0.036), "dark", 0.001)
        car.strip(a, [(z, v(shoulder, z) - 0.02) for z in np.linspace(NOSE + 0.05, DASH - 0.005, 90)], flank, 0.0055, 0.006, "ivory")
        car.strip(a, [(z, FOOT + 0.022) for z in np.linspace(NOSE + 0.05, DASH - 0.005, 90)], flank, 0.0055, 0.006, "ivory")
        for z in (-0.52, -0.30):
            car.box(None, (min(x(z), x(z) + b * 0.014), 0.80, z), (max(x(z), x(z) + b * 0.014), 0.84, z + 0.03), "chrome", 0.006)
        engine(car, a, b)
    # front: vertical bars, badge, name
    for q in np.linspace(-0.155, 0.155, 13):
        top_ = 1.015 - 0.9 * q * q
        car.tube([(q, y, v(front, q, y) - 0.008) for y in np.linspace(0.700, top_, 14)], 0.0052, "ivory")
        car.tube([(q + 0.013, y, v(front, q, y) - 0.001) for y in np.linspace(0.700, top_, 14)], 0.0070, "dark")
    ring = [(-0.178, 0.680, 0.03), (0.178, 0.680, 0.03), (0.178, 0.960, 0.04), (0.10, 1.030, 0.06), (-0.10, 1.030, 0.06), (-0.178, 0.960, 0.04)]
    car.ring("F", ring, lambda x, y: np.minimum(front(x, y), NOSE + 0.045), 0.008, "chrome", 0.005)
    car.box(None, (-0.135, 0.835, v(front, 0, 0.86) - 0.022), (0.135, 0.890, v(front, 0, 0.86) - 0.004), "body", 0.008)
    car.text("Bocian 28", "F", 0, 0.862, 0.052, lambda x, y: front(x * 0, y) - 0.020, "badge", 0.003)
    # the starting handle's dog, tow eye on the weight
    car.lathe([(0.030, 0.0), (0.028, -0.02), (0.012, -0.022), (0, -0.01)], "iron2", (0, 0.530, -1.575), "z", 30, layer="bumpers")
    for s in (-1, 1):
        car.lathe([(0.020, 0.0), (0.018, -0.016), (0, -0.018)], "steel", (s * 0.13, 0.58, -1.575), "z", 6, layer="bumpers", smooth=False)
        car.lathe([(0.020, 0.0), (0.018, -0.016), (0, -0.018)], "steel", (s * 0.13, 0.47, -1.575), "z", 6, layer="bumpers", smooth=False)
        for z in np.linspace(-0.14, 0.16, 9):         # ribs of the footplates
            car.box(None, (min(s * 0.20, s * 0.49), 0.529, z), (max(s * 0.20, s * 0.49), 0.535, z + 0.012), "steel", 0.002)
        car.box(None, (s * 0.32 - 0.045, 0.60, -0.17), (s * 0.32 + 0.045, 0.615, -0.08), "steel", 0.006)
        car.tube([(s * 0.32, 0.605, -0.13), (s * 0.24, 0.52, -0.02)], 0.010, "steel")
    dash(car)
    # rear of the gearbox: power take-off, plate, top link
    car.lathe([(0.055, 0.0), (0.052, 0.018), (0.022, 0.022), (0.020, 0.085), (0, 0.088)], "steel", (0, 0.545, 1.00), "z", 40)
    for x in (-0.17, 0.17):
        for y in (0.47, 0.81):
            car.lathe([(0.016, 0.0), (0.015, 0.012), (0, 0.013)], "steel", (x, y, 1.0), "z", 6, smooth=False)
    parts.plate(car, "B", 0, 0.720, lambda x, y: np.full_like(np.asarray(y, float), 1.0), "BC 28", w=0.26, h=0.105, size=0.085)
    car.box(None, (-0.20, 0.835, 0.90), (0.20, 0.865, 1.035), "iron2", 0.01)


def dash(car):
    flat = lambda x, y: np.full_like(np.asarray(y, float), DASH)
    car.panel(None, "B", [(-0.20, 0.90, 0.03), (0.20, 0.90, 0.03), (0.20, 1.12, 0.04), (-0.20, 1.12, 0.04)], flat, "trim", gap=0, off=0.004, depth=0.004, layer="dash")
    for x, r in ((-0.125, 0.036), (0.0, 0.050), (0.125, 0.036)):
        car.lathe([(r * 1.14, 0.0), (r * 1.10, 0.012), (r, 0.012), (r, 0.006)], "chrome", (x, 1.035, DASH + 0.004), "z", 40, layer="dash")
        car.lathe([(r, 0.007), (0, 0.007)], "dial", (x, 1.035, DASH + 0.004), "z", 40, layer="dash")
        for t in np.radians(np.arange(-120, 121, 30)):
            car.tube([(x + r * 0.72 * math.sin(t), 1.035 + r * 0.72 * math.cos(t), DASH + 0.012), (x + r * 0.92 * math.sin(t), 1.035 + r * 0.92 * math.cos(t), DASH + 0.012)], 0.0014, "white", "dash")
        car.tube([(x, 1.035, DASH + 0.013), (x + r * 0.5, 1.035 + r * 0.45, DASH + 0.013)], 0.0018, "white", "dash")
    for x in (-0.15, -0.09, 0.09, 0.15):
        car.lathe([(0.011, 0), (0.010, 0.022), (0, 0.024)], "chrome", (x, 0.935, DASH + 0.004), "z", 20, layer="dash")


def engine(car, a, b):
    """The left flank's plumbing; both sides wear its picture."""
    x = b * 0.150
    box = lambda y0, z0, y1, z1, d, paint, r=0.008: car.box(None, (min(x, x + b * d), y0, z0), (max(x, x + b * d), y1, z1), paint, r)
    box(0.56, -1.10, 0.735, -0.52, 0.035, "iron2", 0.012)                         # cylinder block
    for k in range(4):                                                             # exhaust manifold
        z = -1.02 + 0.145 * k
        car.tube([(x + b * 0.03, 0.690, z), (x + b * 0.07, 0.685, z), (x + b * 0.075, 0.665, z + 0.03)], 0.020, "rust")
        car.lathe([(0.015, 0.0), (0.014, b * 0.014), (0, b * 0.015)], "steel", (x + b * 0.035, 0.600, z), n=6, smooth=False)
    car.tube([(x + b * 0.075, 0.665, -1.05), (x + b * 0.075, 0.665, -0.52)], 0.026, "rust")
    box(0.395, -1.18, 0.475, -0.46, 0.012, "iron2", 0.02)                          # sump
    for z in np.linspace(-1.14, -0.50, 9):
        car.lathe([(0.011, 0.0), (0.010, b * 0.010), (0, b * 0.011)], "steel", (x + b * 0.012, 0.485, z), n=6, smooth=False)
    car.lathe([(0.0, -0.10), (0.042, -0.095), (0.045, 0.0), (0.045, 0.06), (0.030, 0.07), (0.0, 0.07)], "body", (x + b * 0.060, 0.565, -0.60), "y", 40)      # oil filter
    car.lathe([(0.055, -0.07), (0.058, -0.05), (0.058, 0.05), (0.050, 0.07), (0, 0.07)], "trim", (x + b * 0.075, 0.560, -0.94), "z", 40)                     # dynamo
    car.lathe([(0.062, -0.10), (0.066, -0.095), (0.058, -0.088), (0.066, -0.080), (0.062, -0.075), (0, -0.075)], "steel", (x + b * 0.075, 0.560, -0.94), "z", 40)
    for q in ((0.56, -1.19), (0.58, -1.19)):
        car.tube([(x + b * 0.075, q[0] + 0.05, -1.025), (x * 0.4, q[0] + 0.10, -1.255)], 0.005, "belt")
    car.tube([(x + b * 0.02, 0.72, -1.20), (x + b * 0.05, 0.62, -1.18), (x + b * 0.04, 0.50, -1.20)], 0.022, "belt")                                        # hose
    for p in ([(x + b * 0.06, 0.63, -0.60), (x + b * 0.09, 0.66, -0.48), (x + b * 0.06, 0.60, -0.36)], [(x + b * 0.03, 0.52, -0.80), (x + b * 0.05, 0.50, -0.62), (x + b * 0.06, 0.52, -0.40)]):
        car.tube(p, 0.006, "copper")
    # clutch housing and gearbox: ribs, bolts, filler
    for z, w in ((-0.415, 0.205), (-0.145, 0.205), (0.425, 0.225)):
        for y in (0.47, 0.56, 0.65, 0.73):
            car.lathe([(0.013, -0.012), (0.013, 0.012), (0, 0.012)], "steel", (b * (w - 0.02), y, z), "z", 6, smooth=False)
    for z in (0.0, 0.14, 0.28):
        car.box(None, (min(b * 0.165, b * 0.178), 0.46, z - 0.008), (max(b * 0.165, b * 0.178), 0.74, z + 0.008), "iron", 0.004)
    car.lathe([(0.10, 0.0), (0.095, b * 0.016), (0.06, b * 0.02), (0.055, b * 0.045), (0, b * 0.05)], "iron2", (b * 0.225, 0.655, REAR), n=50)
