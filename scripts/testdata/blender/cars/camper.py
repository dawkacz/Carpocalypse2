"""CAMPER: a rounded two-tone camper van, turquoise under ivory, with
curtains in its windows and a kayak on the roof."""
import math

import numpy as np

import parts
from kit import Region, arc, curve, line, mirrored
from parts import arch_cut

NAME = "camper"
PORTRAIT = (-5.9, 2.5, -7.4), (0.0, 0.98, 0.05)
MENU = (-6.6, 2.1, -8.2), (0.0, 1.02, 0.05)
FRONT, REAR = -1.30, 1.12
R, TYRE = 0.325, 0.185
ARCH = 0.385
SILL, NOSE, TAIL = 0.300, -2.16, 2.13
BELT, RAIL = 1.04, 1.70
DOOR0, DOOR1 = -1.64, -0.76

PAINTS = {**parts.PAINTS, "body": (0x2F8C88, "paint", {"above": (BELT, 0xEFE8D3)}), "ivory": (0xEFE8D3, "paint"), "seat": (0xB56A2C, "cloth"),
          "carpet": (0x4A3A2C, "cloth"), "dash": (0x24211E, "plastic"), "panel": (0xC9B48C, "wood"), "curtain": (0xE59A3C, "cloth", {"grain": 0.08}),
          "check": (0xC8551E, "cloth", {"grain": 0.08}), "kayak": (0xD9381E, "plastic"), "deckline": (0x20201F, "matt"), "webbing": (0x2E4A7A, "cloth"),
          "wood": (0x9A6A3C, "wood"), "lampglass": (0xEEF2F4, "lens"), "amberlens": (0xEE8410, "lens"), "badge": (0xC9CCD0, "chrome")}

GRID = {"z": [-1.95, -1.70, -1.42, -1.10, -0.76, -0.35, 0.05, 0.46, 0.85, 1.12, 1.50, 1.82, 2.00], "y": [0.48, 0.74, 1.04, 1.40], "x": [-0.62, -0.32, 0.0, 0.32, 0.62]}

width = curve((-2.16, 0.770), (-2.0, 0.835), (-1.7, 0.862), (-1.0, 0.870), (1.3, 0.870), (1.85, 0.852), (2.13, 0.790))
bulge = curve((0.30, -0.030), (0.42, 0.0), (0.80, 0.010), (1.04, 0.004), (1.70, -0.085))
LEAD = curve((0.30, -2.130), (0.55, -2.160), (1.04, -2.130), (1.70, -1.790))        # the front corner's z by height
STERN = curve((0.30, 2.085), (0.60, 2.130), (1.04, 2.115), (1.70, 1.985))           # and the rear's
BOW, SWELL = 0.13, 0.07


def side(z, y):
    return width(np.asarray(z, float)) + bulge(np.asarray(y, float))


def nose(x, y):
    """The whole front, bumper to roof."""
    z = LEAD(y)
    return z - BOW * (1 - np.clip(np.abs(x) / side(z, y), 0, 1) ** 2.4)


def tail(x, y):
    z = STERN(y)
    return z + SWELL * (1 - np.clip(np.abs(x) / side(z, y), 0, 1) ** 2.4)


def rail(z):
    return side(z, np.full_like(np.asarray(z, float), RAIL))


def top(x, z):
    e = np.clip(np.abs(x) / rail(z), 0, 1)
    y = np.full_like(np.asarray(z, float), RAIL)
    ends = np.clip(np.minimum(z - nose(x, y), tail(x, y) - z) / 0.55, 0, 1)
    return RAIL + 0.215 * (1 - e ** 3.2) * (1 - (1 - ends) ** 2.6)


def regions():
    b = ("body", "bumpers")
    return {
        "L": Region("L", -2.36, 2.30, 0.26, 1.80, b, gain=1.28, dust=0.7),
        "T": Region("T", 0.0, 0.92, -2.34, 2.28, b, half=True, scale=0.62, turn=True),
        "F": Region("F", -0.93, 0.93, 0.26, 1.80, b, gain=1.30, dust=0.55),
        "B": Region("B", -0.93, 0.93, 0.26, 1.80, b, gain=1.30, dust=0.8),
        "K": Region("L", -1.62, 1.82, 1.90, 2.30, ("load",), scale=0.62, gain=1.25),
        "KT": Region("T", 0.0, 0.32, -1.62, 1.82, ("load",), half=True, scale=0.62, gain=1.1, turn=True),
        "I": Region("T", 0.0, 0.80, -1.95, 1.95, ("interior",), half=True, scale=0.30, gain=1.1, turn=True),
        "S": Region("F", -0.80, 0.80, 0.40, 1.65, ("interior",), scale=0.34, gain=1.1),
        "C": Region("L", -0.66, 1.76, 1.04, 1.68, ("curtain",), scale=0.45, gain=1.2),
        **parts.wheel_regions(R, TYRE, 0.95)}


def build(car):
    v = lambda f, *a: float(f(*[np.array([q], float) for q in a])[0])
    cut = dict(gap=0.0042)
    belt = [(z, BELT) for z in np.linspace(-2.11, 2.10, 70)]
    front_arch, rear_arch = arch_cut(FRONT, R, ARCH, SILL), arch_cut(REAR, R, ARCH, SILL)
    hit = math.degrees(math.acos((DOOR0 - FRONT) / ARCH))                       # where the door's edges meet the wheel arch
    low = math.degrees(math.asin((SILL + 0.045 - R) / ARCH))
    meet = R + ARCH * math.sin(math.radians(hit))
    ahead = FRONT + ARCH * math.cos(math.radians(low))
    edge = lambda f, y0, y1: line(*[(b, a) for a, b in car.follow(f, y0, y1, "y", swap=True)[1]])
    # -- sides -------------------------------------------------------------
    quarter = [(-1.93, BELT + 0.075, 0.02), (DOOR0 - 0.045, BELT + 0.075, 0.02), (DOOR0 - 0.045, 1.565, 0.02)]
    glass0 = [(DOOR0 + 0.075, BELT + 0.075, 0.04), (DOOR0 + 0.075, 1.605, 0.04), (DOOR1 - 0.07, 1.605, 0.04), (DOOR1 - 0.07, BELT + 0.075, 0.04)]
    glass1 = [(-0.62, BELT + 0.070, 0.07), (-0.62, 1.610, 0.07), (0.44, 1.610, 0.07), (0.44, BELT + 0.070, 0.07)]
    glass2 = [(0.58, BELT + 0.070, 0.07), (0.58, 1.610, 0.07), (1.66, 1.610, 0.07), (1.74, BELT + 0.070, 0.07)]
    car.side("body", [edge(LEAD, SILL, RAIL), (DOOR0, RAIL), (DOOR0, 1.66), (DOOR0, meet), arc(FRONT, R, ARCH, hit, 180 - math.degrees(math.asin((SILL - R) / ARCH)))], side, "body", holes=[quarter], features=[[(-2.125, BELT), (DOOR0, BELT)]], gap=0)
    for s in "lr":
        view = s.upper()
        car.panel("door" + s, view, [(DOOR0, meet), (DOOR0, 1.66, 0.05), (DOOR1, 1.66, 0.05), (DOOR1, SILL + 0.045, 0.03), arc(FRONT, R, ARCH, low, hit)], side, "body",
                  holes=[glass0], features=[belt[8:-30]], **cut)
        car.panel("door" + s, view, glass0, side, "glass", off=-0.012, material="WINDOW", layer="glass", gap=0, depth=0)
        car.panel("win" + s, view, glass1, side, "glass", off=-0.012, material="WINDOW", layer="glass", gap=0, depth=0)
        car.panel("win" + s, view, glass2, side, "glass", off=-0.012, material="WINDOW", layer="glass", gap=0, depth=0)
        car.panel("body", view, quarter, side, "glass", off=-0.012, material="WINDOW", layer="glass", gap=0, depth=0)
    car.side("body", [(DOOR0, 1.66), (DOOR0, RAIL), (DOOR1, RAIL), (DOOR1, 1.66)], side, "body", gap=0)
    car.side("body", [arc(FRONT, R, ARCH, math.degrees(math.asin((SILL - R) / ARCH)), low), (DOOR1, SILL + 0.045), (DOOR1, SILL)], side, "body", gap=0)
    car.side("body", [(DOOR1, SILL), (DOOR1, SILL + 0.045), (DOOR1, 1.66), (DOOR1, RAIL), line(*reversed(edge(STERN, SILL, RAIL)[1])), rear_arch], side, "body", holes=[glass1, glass2],
             features=[[(DOOR1, BELT), (2.115, BELT)]], gap=0)
    for g in (quarter, glass0, glass1, glass2):
        car.ring("LR", g, side, 0.011, "rubber", -0.002)
        big = [(p + 0.013 * (1 if i >= len(g) / 2 else -1), q + 0.013 * (1 if q > 1.3 else -1), 0.07) for i, (p, q, *_) in enumerate(g)]
        if len(g) == 4:
            car.ring("LR", big, side, 0.0045, "chrome", 0.004)
    # -- front: one face with the split windscreen -----------------------------
    h = lambda y: v(side, v(LEAD, y), y)
    face = lambda y0, y1: line(*[(v(side, z, y), y) for z, y in edge(LEAD, y0, y1)[1]])
    xs = [0.0, 0.32, 0.62] if not car.high else np.linspace(0, 0.62, 32)
    pane = [(0.022, BELT + 0.075, 0.03), (h(1.12) - 0.085, BELT + 0.075, 0.07), (h(1.6) - 0.085, 1.615, 0.07), (0.022, 1.615, 0.03)]
    panes = [pane, [(-x, y, r) for x, y, r in pane]]
    car.panel("body", "F", mirrored([(0, SILL), face(SILL, RAIL), (0, RAIL)]), nose, "body", holes=panes, features=[[(x, BELT) for x in np.linspace(-0.86, 0.86, 9)]], gap=0)
    for p in panes:
        car.panel("winf", "F", p, nose, "glass", off=-0.008, material="WINDOW", layer="glass", gap=0, depth=0)
        car.ring("F", p, nose, 0.011, "rubber")
    # -- rear: a tailgate with a window --------------------------------------------
    h = lambda y: v(side, v(STERN, y), y)
    face = lambda y0, y1: line(*[(v(side, z, y), y) for z, y in edge(STERN, y0, y1)[1]])
    gate0, gate1 = 0.600, 1.655
    gate = mirrored([(0, gate0), (0.60, gate0, 0.05), (0.64, BELT), (0.62, gate1, 0.07), (0, gate1)])
    light = mirrored([(0, BELT + 0.085), (0.545, BELT + 0.085, 0.07), (0.525, 1.585, 0.07), (0, 1.585)])
    car.panel("trunk", "B", gate, tail, "body", holes=[light], features=[[(x, BELT) for x in np.linspace(-0.66, 0.66, 9)]], **cut)
    car.panel("winb", "B", light, tail, "glass", off=-0.008, material="WINDOW", layer="glass", gap=0, depth=0)
    car.ring("B", light, tail, 0.011, "rubber")
    lamp = (0.675, 0.775, 0.640, 0.940)
    car.tail_box = lamp
    glow = lambda s: [(s * lamp[0], lamp[2], 0.045), (s * lamp[1], lamp[2], 0.045), (s * lamp[1], lamp[3], 0.045), (s * lamp[0], lamp[3], 0.045)]
    for s in (-1, 1):
        o = [(0, SILL), line(*[(s * x, y) for x, y in face(SILL, RAIL)[1]]), (0, RAIL), (0, gate1), (s * 0.62, gate1, 0.07), (s * 0.64, BELT), (s * 0.60, gate0, 0.05), (0, gate0)]
        car.panel("body", "B", o, tail, "body", holes=[] if car.quality == "lod" else [glow(s)], features=[[(s * 0.64, BELT), (s * 0.874, BELT)]], gap=0)
        if car.quality == "low":
            car.panel("body", "B", glow(s), tail, "tailred", material="TAIL", gap=0)
        elif car.high:
            car.panel(None, "B", glow(s), lambda x, y: tail(x, y) - 0.02, "trim", gap=0)
            for paint, y0, y1, r0, r1 in (("amberlens", 0.850, 0.934, 0.006, 0.042), ("brakered", 0.728, 0.844, 0.006, 0.006), ("backwhite", 0.646, 0.722, 0.042, 0.006)):
                car.panel(None, "B", [(s * 0.681, y0, r0), (s * 0.769, y0, r0), (s * 0.769, y1, r1), (s * 0.681, y1, r1)], tail, paint, gap=0, off=0.012, depth=0.02)
            car.ring("B", glow(s), tail, 0.007, "chrome", 0.005)
    # -- roof ------------------------------------------------------------------
    y = RAIL
    ends = lambda f: line(*[(x, v(f, x, y)) for x in xs])
    car.panel("body", "T", mirrored([ends(nose), car.follow(rail, v(LEAD, y), v(STERN, y)), line(*reversed(ends(tail)[1]))]), top, "body", gap=0)
    # -- bumpers -----------------------------------------------------------------
    section = [(-0.02, 0.385), (0.030, 0.392), (0.048, 0.430), (0.048, 0.490), (0.030, 0.522), (-0.02, 0.528)]
    if car.quality == "lod":
        section = [section[0], section[2], section[3], section[5]]
    n, t = (lambda x: v(nose, x, 0.45) - 0.025), (lambda x: v(tail, x, 0.45) + 0.025)
    parts.bumper(car, "fbmp", [(0, n(0)), (0.36, n(0.36)), (0.62, n(0.62)), (0.78, n(0.78) + 0.005), (0.872, -2.05), (0.892, -1.90)], section, "white", "F")
    parts.bumper(car, "rbmp", [(0, t(0)), (0.36, t(0.36)), (0.62, t(0.62)), (0.79, t(0.79) - 0.005), (0.875, 2.03), (0.892, 1.80)], section, "white", "B")
    parts.arches(car, "body", side, FRONT, R, ARCH, y0=SILL)
    parts.arches(car, "body", side, REAR, R, ARCH, y0=SILL)
    parts.floor(car, "body", SILL + 0.02, 0.80, [-2.10, FRONT - ARCH, FRONT + ARCH, REAR - ARCH, REAR + ARCH, 2.06])
    parts.headliner(car, "body", lambda z: np.full_like(z, 1.80), rail, v(LEAD, y) + 0.10, v(STERN, y) - 0.06)
    interior(car)
    load(car, v)
    if car.high:
        details(car, v)
    for s in (-1, 1):
        x = s * 0.985
        car.box("body", (x - 0.055, 1.12, -1.87), (x + 0.055, 1.30, -1.83), "chrome", 0.02, layer="extras", turn=s * -12)
    if car.quality != "lod":
        for s in (-1, 1):
            for z in (FRONT, REAR):
                parts.wheel(car, (s * (0.835 - TYRE / 2), R, z), R, TYRE, 0.195, parts.steel_wheel("chrome", "cream", 8), "wheel_%d%s" % (z > 0, "LR"[s > 0]))
    car.flap("doorl", "-x", (-0.86, 0.60, DOOR0), (-0.86, 1.62, DOOR0), (-0.86, 0.60, DOOR1))
    car.flap("doorr", "+x", (0.86, 0.60, DOOR0), (0.86, 1.62, DOOR0), (0.86, 0.60, DOOR1))
    car.flap("trunk", "x+y", (-0.62, gate1, 2.0), (0.62, gate1, 2.0), (-0.60, gate0, 2.12))
    for s in (-1, 1):
        parts.headlamp(car, "body", s * 0.590, 0.790, 0.088, float(nose(np.array([0.590]), np.array([0.790]))[0]) - 0.042, n=4)
    parts.photo_wheel(car, R, TYRE, 0.195, parts.steel_wheel("chrome", "cream", 8))


PAINTS["cream"] = (0xE9E0C8, "paint")


def interior(car):
    how = dict(layer="interior", regions={"T": "I", "F": "S", "B": "S"}, uv="photo")
    if car.quality == "lod":
        return
    car.faces("body", [(-0.80, 0.42, -1.95), (0.80, 0.42, -1.95), (0.80, 0.42, 1.95), (-0.80, 0.42, 1.95)], [(0, 3, 2, 1)], "carpet", **how)
    car.box("body", (-0.78, 0.80, -1.98), (0.78, 1.06, -1.76), "dash", 0.05, skip="ULRF", **how)
    for x in (-0.40, 0.40):
        parts.seat(car, "body", x, -1.12, 0.73, 0.50, back=0.52, head=False, depth=0.48)
    car.box("body", (-0.54, 0.42, 0.95), (0.54, 0.86, 1.60), "seat", 0.05, skip="UB", **how)              # the bench that folds into a bed
    car.box("body", (-0.78, 0.80, 1.52), (0.78, 1.28, 1.66), "seat", 0.05, tilt=8, skip="U", **how)
    car.box("body", (-0.78, 0.42, -0.55), (-0.38, 1.02, 0.75), "panel", 0.01, skip="UL", **how)              # the kitchen
    parts.steering_wheel(car, "body", -0.40, 1.04, -1.62, 0.20, tilt=60)
    # Curtains: gathered at both ends of each window.
    folds = dict(layer="curtain", uv="photo", regions={"L": "C", "R": "C"})
    for z0, z1 in ((-0.64, -0.34), (0.16, 0.46), (0.56, 0.86), (1.42, 1.72)):
        n = 40 if car.high else 1
        z = np.linspace(z0, z1, n + 1)
        for s in (-1, 1):
            x = s * (0.795 + (0.012 * np.sin(np.arange(n + 1) * 1.6) if car.high else 0.0) * np.ones(n + 1))
            p = [(x[k] - s * 0.05 * (q > 1.3), q, z[k]) for k in range(n + 1) for q in (1.06, 1.665)]
            f = [(2 * k, 2 * k + 2, 2 * k + 3, 2 * k + 1) for k in range(n)]
            f = [q if s > 0 else q[::-1] for q in f]
            f = [q[::-1] for q in f]
            if car.high:
                for k in range(n):
                    car.faces("body", p, f[k:k + 1], "check" if k % 10 > 7 else "curtain", smooth=True, **folds)
            else:
                car.faces("body", p, f, "curtain", smooth=True, **folds)


HULL = [(-1.58, 0.0), (-1.50, 0.16), (-1.25, 0.52), (-0.75, 0.86), (0.10, 1.0), (0.90, 0.88), (1.42, 0.54), (1.69, 0.16), (1.78, 0.0)]


def load(car, v):
    """Two roof bars and the kayak, which lies on its hull."""
    how = dict(layer="load", regions={"L": "K", "R": "K", "F": "K", "B": "K", "T": "KT"}, uv="photo")
    for z in (-0.85, 0.95):
        car.box("body", (-0.78, 1.945, z - 0.025), (0.78, 1.980, z + 0.025), "steel", 0.008, layer="load", skip="" if car.quality == "low" else "U")
        for s in (-1, 1):
            car.box("body", (s * 0.76 - 0.02, 1.70, z - 0.03), (s * 0.76 + 0.02, 1.965, z + 0.03), "steel", 0.008, layer="load", skip="UT")
    f = curve(*HULL)
    zs = np.linspace(-1.58, 1.78, 70) if car.high else np.array([p[0] for p in (HULL if car.quality == "low" else HULL[::2])])
    n = {"high": 40, "low": 6, "lod": 4}[car.quality]
    p, q = [], []
    for z in zs:
        k = max(float(f(np.array([z]))[0]), 0.02)
        lift = 0.10 * abs((z - 0.1) / 1.68) ** 3
        for j in range(n):
            t = 2 * math.pi * j / n + math.pi / n
            p.append((0.29 * k * math.sin(t), 2.085 + lift + (0.105 if math.cos(t) < 0 else 0.075) * k ** 0.6 * math.cos(t), z))
    for i in range(len(zs) - 1):
        q += [(i * n + j, (i + 1) * n + j, (i + 1) * n + (j + 1) % n, i * n + (j + 1) % n)[::-1] for j in range(n)]
    car.faces("body", p, q, "kayak", smooth=True, **how)
    if car.high:
        rim = [(0.20 * math.sin(t), 2.165 + 0.005 * math.cos(t), 0.18 + 0.40 * math.cos(t)) for t in np.linspace(0, 2 * math.pi, 60, endpoint=False)]
        car.tube(rim, 0.016, "deckline", "load", closed=True)
        car.faces(None, [(0, 2.163, 0.18)] + [(x, y - 0.002, z) for x, y, z in rim], [(0, k + 1, (k + 1) % 60 + 1) for k in range(60)] + [(0, (k + 1) % 60 + 1, k + 1) for k in range(60)],
                  "deckline", layer="load")
        for a, b in (((-0.17, 2.150, -0.65), (0.20, 2.150, -0.95)), ((0.17, 2.150, -0.65), (-0.20, 2.150, -0.95))):
            car.tube([a, (0, 2.172, -0.80), b], 0.005, "deckline", "load")
        for z in (-0.85, 0.95):
            k = float(f(np.array([z]))[0])
            loop = [(0.305 * k * math.sin(t), 2.088 + 0.112 * k ** 0.6 * math.cos(t), z) for t in np.linspace(0, 2 * math.pi, 50, endpoint=False)]
            for d in (-0.014, -0.007, 0, 0.007, 0.014):
                car.tube([(x, y, q + d) for x, y, q in loop], 0.004, "webbing", "load", closed=True)


def details(car, v):
    both = (("L", -1), ("R", 1))
    car.strip("LR", [(z, BELT) for z in np.linspace(-2.10, 2.09, 160)], side, 0.011, 0.008, "chrome")
    car.strip("F", [(x, BELT) for x in np.linspace(-0.85, 0.85, 90)], nose, 0.011, 0.008, "chrome")
    car.strip("B", [(x, BELT) for x in np.linspace(0.655, 0.86, 20)], tail, 0.011, 0.008, "chrome")
    car.strip("B", [(-x, BELT) for x in np.linspace(0.655, 0.86, 20)], tail, 0.011, 0.008, "chrome")
    car.strip("B", [(x, BELT) for x in np.linspace(-0.625, 0.625, 60)], tail, 0.011, 0.008, "chrome")
    for a, b in both:
        z = DOOR1 - 0.13
        car.panel(None, a, [(z - 0.08, 0.930, 0.012), (z + 0.06, 0.930, 0.012), (z + 0.06, 0.985, 0.012), (z - 0.08, 0.985, 0.012)], side, "dark", gap=0, off=0.0006, depth=0.001)
        x = v(side, z, 0.95)
        car.box(None, (b * (x + 0.014) - 0.008, 0.950, z - 0.075), (b * (x + 0.014) + 0.008, 0.968, z + 0.05), "chrome", 0.007)
        car.panel(None, a, [(-1.86, 0.74, 0.025), (-1.78, 0.74, 0.025), (-1.78, 0.79, 0.025), (-1.86, 0.79, 0.025)], side, "amberlens", gap=0, off=0.010, depth=0.014)
        car.panel(None, a, [(1.62, 0.74, 0.03), (1.80, 0.74, 0.03), (1.80, 0.90, 0.03), (1.62, 0.90, 0.03)], side, "body", gap=0, off=0.003, depth=0.008)
        for zc in (FRONT, REAR):
            t = np.radians(np.linspace(-3, 183, 70))
            car.tube(car.on(a, np.stack([zc + (ARCH + 0.004) * np.cos(t), R + (ARCH + 0.004) * np.sin(t)], 1), side, -0.002), 0.009, "body")
        # the sliding door's track and seams (it stays shut)
        car.strip("LR", [(q, 0.985) for q in np.linspace(0.52, 1.80, 60)], side, 0.010, 0.004, "dark")
        seam = [(0.505, y) for y in np.linspace(SILL + 0.05, 1.66, 50)]
        car.strip("LR", seam, side, 0.0022, 0.0012, "dark")
        for k in range(9):                    # breathers behind the last window
            y = 1.20 + 0.042 * k
            car.box(None, (b * (v(side, 1.90, y) + 0.001) - 0.006, y, 1.83), (b * (v(side, 1.90, y) + 0.001) + 0.006, y + 0.014, 1.95), "dark", 0.004)
        z = np.linspace(-1.77, 1.96, 100)
        car.tube(car.on(a, np.stack([z, np.full(100, RAIL - 0.004)], 1), side, 0.010), 0.011, "ivory")
    # front: lamps, grille, wipers
    for s in (-1, 1):
        parts.round_lamp(car, s * 0.590, 0.790, v(nose, 0.59, 0.79) - 0.018, 0.092)
        car.panel(None, "F", [(s * 0.50, 0.575, 0.02), (s * 0.66, 0.575, 0.02), (s * 0.66, 0.625, 0.02), (s * 0.50, 0.625, 0.02)], nose, "amberlens", gap=0, off=0.012, depth=0.02)
        car.tube(car.on("F", [(s * 0.10, 1.10), (s * 0.16, 1.125), (s * 0.60, 1.165)], nose, 0.016), 0.006, "trim")
        car.lathe([(0.018, 0), (0.016, -0.015), (0, -0.018)], "trim", (s * 0.10, 1.095, v(nose, 0.10, 1.095)), "z", 20)
    car.box(None, (-0.012, BELT + 0.04, v(nose, 0, 1.11) - 0.012), (0.012, BELT + 0.06, v(nose, 0, 1.11)), "ivory", 0.004)
    grille = [(-0.40, 0.700, 0.07), (0.40, 0.700, 0.07), (0.40, 0.880, 0.07), (-0.40, 0.880, 0.07)]
    car.panel(None, "F", grille, nose, "dark", gap=0, off=0.002, depth=0.004)
    car.ring("F", grille, nose, 0.009, "chrome", 0.008)
    for y in np.linspace(0.728, 0.852, 6):
        x1 = 0.375 if 0.74 < y < 0.84 else 0.345
        car.tube(car.on("F", [(x, y) for x in np.linspace(-x1, x1, 40)], nose, 0.008), 0.0055, "chrome")
    car.lathe([(0.052, 0.0), (0.050, -0.014), (0.040, -0.020), (0, -0.020)], "ivory", (0, 0.79, v(nose, 0, 0.79) - 0.012), "z")
    car.lathe([(0.030, -0.018), (0.028, -0.026), (0, -0.028)], "badge", (0, 0.79, v(nose, 0, 0.79) - 0.012), "z")
    parts.plate(car, "F", 0, 0.457, lambda x, y: nose(x, y) - 0.076, "KA 7712", layer="bumpers")
    # rear: plate, handle, name, steps
    parts.plate(car, "B", 0, 0.760, tail, "KA 7712")
    car.box(None, (-0.09, 0.850, v(tail, 0, 0.86) - 0.01), (0.09, 0.876, v(tail, 0, 0.86) + 0.030), "chrome", 0.010)
    car.text("Wanderer", "B", 0.36, 0.950, 0.070, tail, "badge", 0.004)
    for x in np.linspace(-0.30, 0.30, 13):         # vents in the engine lid
        car.box(None, (x - 0.006, 0.640, v(tail, x, 0.66) - 0.01), (x + 0.006, 0.685, v(tail, x, 0.66) + 0.004), "dark", 0.002)
    car.tube([(-0.45, 0.33, 1.9), (-0.45, 0.325, 2.24)], 0.025, "steel")
    car.lathe([(0.022, 0), (0.022, -0.05), (0, -0.05)], "dark", (-0.45, 0.325, 2.241), "z", 24)
    for z in (-1.0, 0.0, 1.0):                      # ribs of the roof
        car.strip("T", [(x, z) for x in np.linspace(-0.62, 0.62, 60)], top, 0.014, 0.006, "ivory")
