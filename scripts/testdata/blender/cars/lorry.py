"""LORRY: a purple cab-over lorry with a white freight box. The box leaves in
a hard crash, its two barn doors swing open before that."""
import math

import numpy as np

import parts
from kit import Region, arc, curve, line, mirrored

NAME = "lorry"
PORTRAIT = (-10.0, 4.6, -12.5), (0.0, 1.6, 0.2)
MENU = (-10.6, 3.8, -13.4), (0.0, 1.65, 0.2)
FRONT, REAR, REAR2 = -3.105, 2.07, 3.105
R, TYRE, TRACK = 0.483, 0.330, 1.104
ARCH = 0.570
SILL, NOSE = 0.560, -3.90
BELT, RAIL = 1.72, 2.78
DOOR0, DOOR1, CAB = -3.52, -2.42, -2.10
CW = 1.350                                       # half width of the cab
# The freight box: ends, half width, floor and roof; the doors are behind BOX1.
BOX0, BOX1, BX, FLOOR, LID = -1.86, 3.90, 1.430, 1.14, 3.42

PAINTS = {**parts.PAINTS, "body": (0x6E3BBE, "paint"), "ivory": (0xF1EFE6, "paint"), "seat": (0x2A2A2C, "leather"), "carpet": (0x222222, "rubber"),
          "dash": (0x232426, "plastic"), "alu": (0xB4B8BB, "satin", {"rough": 0.42}), "tread": (0x8E9295, "steel"), "wood": (0x9A7445, "wood"),
          "lampglass": (0xEEF2F4, "lens"), "amberlens": (0xEE8410, "lens"), "badge": (0xD8DADC, "chrome"), "box": (0xECEBE4, "paint")}

GRID = {"z": [-3.67, -3.10, -2.54, -1.0, 0.1, 1.2, 2.07, 3.1], "y": [1.10, 2.2], "x": [-0.7, 0.0, 0.7]}

width = curve((-3.90, 1.250), (-3.72, 1.320), (-3.45, CW), (CAB, CW))
bulge = curve((SILL, -0.030), (0.75, 0.0), (1.30, 0.012), (BELT, 0.008), (RAIL, -0.055))
LEAD = curve((SILL, -3.860), (0.90, -3.905), (BELT, -3.895), (RAIL, -3.740))
BOW = 0.11


def side(z, y):
    return width(np.asarray(z, float)) + bulge(np.asarray(y, float))


def nose(x, y):
    z = LEAD(y)
    return z - BOW * (1 - np.clip(np.abs(x) / side(z, y), 0, 1) ** 2.6)


def rail(z):
    return side(z, np.full_like(np.asarray(z, float), RAIL))


def top(x, z):
    e = np.clip(np.abs(x) / rail(z), 0, 1)
    ends = np.clip((z - nose(x, np.full_like(np.asarray(z, float), RAIL))) / 0.45, 0, 1)
    return RAIL + 0.14 * (1 - e ** 3.6) * (1 - (1 - ends) ** 2.4)


def box_wall(z, y):
    return np.full_like(np.asarray(z, float), BX)


def box_lid(x, z):
    return np.full_like(np.asarray(z, float), LID)


def rear_end(x, y):
    return np.full_like(np.asarray(y, float), BOX1 + 0.07)


def chassis_end(x, y):
    return np.full_like(np.asarray(y, float), 3.92)


def regions():
    b = ("body", "bumpers")
    return {
        "L": Region("L", -4.06, -2.05, 0.44, 2.90, b, scale=0.95, gain=1.28, dust=0.9),
        "LB": Region("L", BOX0 - 0.02, BOX1 + 0.08, FLOOR - 0.06, LID + 0.04, ("cargo",), scale=0.62, gain=1.2, dust=0.0),
        "T": Region("T", 0.0, 1.46, -4.06, 3.98, b + ("cargo",), half=True, scale=0.42, turn=True),
        "F": Region("F", -1.42, 1.42, 0.40, 2.82, b, gain=1.30, dust=0.6),
        "B": Region("B", -1.45, 1.45, 0.40, LID + 0.04, b + ("cargo",), scale=0.60, gain=1.30, dust=0.8),
        "I": Region("T", 0.0, 1.25, -3.80, -2.10, ("interior",), half=True, scale=0.28, gain=1.1, turn=True),
        "S": Region("F", -1.25, 1.25, 0.90, 2.60, ("interior",), scale=0.28, gain=1.1),
        **parts.wheel_regions(R, TYRE, 0.95)}


def build(car):
    v = lambda f, *a: float(f(*[np.array([q], float) for q in a])[0])
    cab(car, v)
    chassis(car, v)
    cargo(car, v)
    if car.quality != "lod":
        design = parts.truck_wheel("silver")
        for s in (-1, 1):
            for axle, z in enumerate((FRONT, REAR, REAR2)):
                parts.wheel(car, (s * TRACK, R, z), R, TYRE, 0.290, design, "wheel_%d%s" % (axle, "LR"[s > 0]))
    for s in (-1, 1):
        parts.headlamp(car, "body", s * 0.980, 0.815, 0.135, v(nose, 0.98, 0.815) - 0.105, 0.080, 4)
    car.flap("doorl", "-x", (-1.36, 1.10, DOOR0), (-1.36, 2.62, DOOR0), (-1.36, 1.10, DOOR1))
    car.flap("doorr", "+x", (1.36, 1.10, DOOR0), (1.36, 2.62, DOOR0), (1.36, 1.10, DOOR1))
    car.flap("ldor", "-x", (-BX, FLOOR, BOX1 + 0.04), (-BX, LID, BOX1 + 0.04), (0.0, FLOOR, BOX1 + 0.04))
    car.flap("rdor", "+x", (BX, FLOOR, BOX1 + 0.04), (BX, LID, BOX1 + 0.04), (0.0, FLOOR, BOX1 + 0.04))
    parts.photo_wheel(car, R, TYRE, 0.290, parts.truck_wheel("silver"))


def cab(car, v):
    hit = math.degrees(math.acos((DOOR0 - FRONT) / ARCH))
    base = math.degrees(math.asin((SILL - R) / ARCH))
    low = math.degrees(math.asin((SILL + 0.06 - R) / ARCH))
    meet = R + ARCH * math.sin(math.radians(hit))
    edge = lambda y0, y1: line(*[(b, a) for a, b in car.follow(LEAD, y0, y1, "y", swap=True)[1]])
    head = 2.68
    glass = [(DOOR0 + 0.10, BELT + 0.08, 0.06), (DOOR0 + 0.10, head - 0.10, 0.06), (DOOR1 - 0.08, head - 0.10, 0.06), (DOOR1 - 0.08, BELT + 0.08, 0.06)]
    car.side("body", [edge(SILL, RAIL), (DOOR0, RAIL), (DOOR0, head), (DOOR0, meet), arc(FRONT, R, ARCH, hit, 180 - base)], side, "body", gap=0)
    for s in "lr":
        view = s.upper()
        car.panel("door" + s, view, [(DOOR0, meet), (DOOR0, head, 0.05), (DOOR1, head, 0.05), (DOOR1, SILL + 0.06, 0.03), arc(FRONT, R, ARCH, low, hit)], side,
                  "body", holes=[glass], gap=0.0055)
        car.panel("door" + s, view, glass, side, "glass", off=-0.015, material="WINDOW", layer="glass", gap=0, depth=0)
    car.side("body", [(DOOR0, head, 0.05), (DOOR0, RAIL), (DOOR1, RAIL), (DOOR1, head, 0.05)], side, "body", gap=0)
    car.side("body", [arc(FRONT, R, ARCH, base, low), (DOOR1, SILL + 0.06), (DOOR1, SILL)], side, "body", gap=0)
    car.side("body", [(DOOR1, SILL), (DOOR1, SILL + 0.06), (DOOR1, head), (DOOR1, RAIL), (CAB, RAIL), (CAB, SILL)], side, "body", gap=0)
    car.ring("LR", glass, side, 0.013, "rubber", -0.002)
    # front with a windscreen in two halves
    h = lambda y: v(side, v(LEAD, y), y)
    face = lambda y0, y1: line(*[(v(side, z, y), y) for z, y in edge(y0, y1)[1]])
    xs = [0.0, 0.52, 1.0] if not car.high else np.linspace(0, 1.0, 40)
    pane = [(0.035, BELT + 0.10, 0.04), (h(1.82) - 0.11, BELT + 0.10, 0.09), (h(2.6) - 0.105, 2.62, 0.09), (0.035, 2.62, 0.04)]
    panes = [pane, [(-x, y, r) for x, y, r in pane]]
    car.panel("body", "F", mirrored([(0, SILL), face(SILL, RAIL), (0, RAIL)]), nose, "body", holes=panes, gap=0)
    for p in panes:
        car.panel("winf", "F", p, nose, "glass", off=-0.010, material="WINDOW", layer="glass", gap=0, depth=0)
        car.ring("F", p, nose, 0.014, "rubber")
    car.panel("body", "T", mirrored([line(*[(x, v(nose, x, RAIL)) for x in xs]), car.follow(rail, v(LEAD, RAIL), CAB), (0, CAB)]), top, "body", gap=0)
    w = v(rail, CAB)
    up = [(-w, RAIL), (w, RAIL), *[(x, v(top, x, CAB)) for x in (0.95, 0.5, 0, -0.5, -0.95)]]
    car.faces("body", [(a, b, CAB) for a, b in up], [tuple(range(len(up)))], "body")
    wall = v(side, CAB, 1.2)
    car.faces("body", [(-wall, SILL, CAB), (wall, SILL, CAB), (wall, BELT, CAB), (w, RAIL, CAB), (-w, RAIL, CAB), (-wall, BELT, CAB)],
              [(0, 1, 2, 3, 4, 5)], "body")
    # bumper, arches, floor, ceiling
    section = [(-0.02, 0.500), (0.050, 0.508), (0.074, 0.560), (0.074, 0.660), (0.050, 0.712), (-0.02, 0.720)]
    if car.quality == "lod":
        section = [section[0], section[2], section[3], section[5]]
    n = lambda x: v(nose, x, 0.61) - 0.01
    parts.bumper(car, "fbmp", [(0, n(0)), (0.6, n(0.6)), (1.05, n(1.05)), (1.28, -3.84), (1.375, -3.68), (1.39, -3.45)], section, "trim", "F")
    parts.arches(car, "body", side, FRONT, R, ARCH, deep=0.42, y0=SILL)
    parts.floor(car, "body", SILL + 0.02, 1.30, [-3.80, FRONT - ARCH, FRONT + ARCH, CAB])
    parts.headliner(car, "body", lambda z: np.full_like(z, 2.80), rail, v(LEAD, RAIL) + 0.12, CAB)
    interior(car)
    for s in (-1, 1):                              # mirrors on their arms
        x = s * 1.50
        car.box("body", (x - 0.06, 1.78, -3.66), (x + 0.06, 2.30, -3.60), "trim", 0.03, layer="extras", turn=s * -12)
        car.tube([(s * 1.31, 1.70, -3.52), (s * 1.49, 1.80, -3.62), (s * 1.49, 2.34, -3.62), (s * 1.29, 2.46, -3.50)], 0.014, "trim", "extras",
                 actor="body", sides=3)
    # sun visor and wind deflector
    car.box("body", (-1.16, 2.64, v(LEAD, 2.66) - 0.26), (1.16, 2.70, v(LEAD, 2.66) - 0.06), "trim", 0.025, layer="extras", tilt=-12)
    how = dict(layer="extras", uv="photo", regions={"T": "T", "F": "F", "L": "L", "R": "L", "B": "B"})
    wedge = [(-1.20, 2.88, -3.05), (1.20, 2.88, -3.05), (1.20, 3.38, -2.14), (-1.20, 3.38, -2.14), (-1.20, 2.90, -2.14), (1.20, 2.90, -2.14)]
    car.faces("body", wedge, [(3, 2, 1, 0), (4, 5, 2, 3), (0, 4, 3), (1, 2, 5)], "body", **how)
    if car.high:
        cab_details(car, v)


def interior(car):
    how = dict(layer="interior", regions={"T": "I", "F": "S", "B": "S"}, uv="photo")
    if car.quality == "lod":
        return
    car.faces("body", [(-1.27, 1.14, -3.80), (1.27, 1.14, -3.80), (1.27, 1.14, CAB - 0.01), (-1.27, 1.14, CAB - 0.01)], [(0, 3, 2, 1)], "carpet", **how)
    car.faces("body", [(-1.27, 1.14, CAB - 0.01), (1.27, 1.14, CAB - 0.01), (1.22, RAIL, CAB - 0.01), (-1.22, RAIL, CAB - 0.01)], [(0, 3, 2, 1)], "alu",
              layer="interior")
    car.box("body", (-1.24, 1.28, -3.83), (1.24, 1.68, -3.55), "dash", 0.05, skip="ULRF", **how)
    for x in (-0.76, 0.76):
        parts.seat(car, "body", x, -2.66, 1.24, 0.56, back=0.66, head=True, depth=0.50)
    parts.steering_wheel(car, "body", -0.76, 1.78, -3.34, 0.25, tilt=60)


def cab_details(car, v):
    for a, b in (("L", -1), ("R", 1)):
        x = v(side, DOOR1 - 0.18, 1.50)
        car.panel(None, a, [(DOOR1 - 0.28, 1.46, 0.012), (DOOR1 - 0.10, 1.46, 0.012), (DOOR1 - 0.10, 1.54, 0.012), (DOOR1 - 0.28, 1.54, 0.012)], side,
                  "dark", gap=0, off=0.0006, depth=0.001)
        car.box(None, (b * (x + 0.018) - 0.009, 1.49, DOOR1 - 0.27), (b * (x + 0.018) + 0.009, 1.515, DOOR1 - 0.11), "chrome", 0.008)
        t = np.radians(np.linspace(3, 177, 80))
        car.tube(car.on(a, np.stack([FRONT + (ARCH + 0.008) * np.cos(t), R + (ARCH + 0.008) * np.sin(t)], 1), side, 0.004), 0.026, "trim")
        car.strip(a, [(z, 1.62) for z in np.linspace(-3.84, CAB, 90)], side, 0.030, 0.0025, "ivory")
        car.text("NSF", a, (DOOR0 + DOOR1) / 2, 1.40, 0.17, side, "ivory", 0.003)
    grille = [(-0.66, 0.92, 0.07), (0.66, 0.92, 0.07), (0.66, 1.55, 0.07), (-0.66, 1.55, 0.07)]
    car.panel(None, "F", grille, nose, "dark", gap=0, off=0.002, depth=0.004)
    car.ring("F", grille, nose, 0.016, "chrome", 0.012)
    for y in np.linspace(0.975, 1.495, 9):
        car.tube(car.on("F", [(x, y) for x in np.linspace(-0.63, 0.63, 50)], nose, 0.012), 0.012, "chrome")
    car.lathe([(0.10, 0.0), (0.095, -0.02), (0, -0.026)], "badge", (0, 1.235, v(nose, 0, 1.235) - 0.026), "z")
    car.text("NORTH SHORE", "F", 0, 1.655, 0.11, lambda x, y: nose(x, y) - 0.002, "ivory", 0.004)
    for s in (-1, 1):
        o = [(s * 0.80, 0.735, 0.03), (s * 1.16, 0.735, 0.03), (s * 1.16, 0.895, 0.03), (s * 0.80, 0.895, 0.03)]
        car.panel(None, "F", o, lambda x, y: nose(x, y) - 0.092, "reflector", gap=0, depth=0.02, layer="bumpers")
        car.ring("F", o, lambda x, y: nose(x, y) - 0.092, 0.012, "chrome", 0.008, layer="bumpers")
        car.panel(None, "F", o, lambda x, y: nose(x, y) - 0.103, "lampglass", gap=0, depth=0.002, layer="bumpers")
        car.panel(None, "F", [(s * 1.17, 0.74, 0.02), (s * 1.25, 0.74, 0.02), (s * 1.25, 0.89, 0.02), (s * 1.17, 0.89, 0.02)],
                  lambda x, y: nose(x, y) - 0.090, "amberlens", gap=0, depth=0.03, layer="bumpers")
        car.tube(car.on("F", [(s * 0.18, 1.80), (s * 0.30, 1.84), (s * 0.95, 1.93)], nose, 0.018), 0.010, "trim")
    parts.plate(car, "F", 0, 0.610, lambda x, y: nose(x, y) - 0.092, "LVE 0951", layer="bumpers")


def chassis(car, v):
    """Frame rails, tank, exhaust, mudguards and the rear bar with its lamps."""
    how = dict(layer="body", uv="swatch")
    for s in (-1, 1):
        car.box("body", (s * 0.52 - 0.07, 0.62, CAB), (s * 0.52 + 0.07, 0.94, 3.86), "dark", 0.015, **how)
    for z in (-1.2, 0.6, 2.58):
        car.box("body", (-0.46, 0.68, z - 0.06), (0.46, 0.86, z + 0.06), "dark", 0.012, skip="LR", **how)
    car.box("body", (-0.70, 0.90, -1.80), (0.70, 1.13, 3.80), "trim", 0.015, **how)
    # fuel tank on the left, air tanks and a tool box on the right
    car.lathe([(0.0, -1.15), (0.31, -1.14), (0.34, -1.06), (0.34, 0.06), (0.31, 0.14), (0.0, 0.15)], "alu", (-0.98, 0.72, 0.0), "z", layer="extras",
              actor="body", low=[(0.0, -1.15), (0.34, -1.10), (0.34, 0.10), (0.0, 0.15)], sides=8)
    for z in (-0.90, -0.10):
        car.lathe([(0.348, -0.03), (0.348, 0.03)], "dark", (-0.98, 0.72, z), "z", layer="extras")
    car.box("body", (0.68, 0.56, -1.10), (1.30, 1.02, -0.30), "trim", 0.05, layer="extras", skip="L")
    for y in (0.64, 0.92):                        # side guards between the axles
        for s in (-1, 1):
            car.box("body", (s * 1.34 - 0.03, y - 0.05, 0.35), (s * 1.34 + 0.03, y + 0.05, 1.35), "alu", 0.01, layer="extras")
    # exhaust stack behind the cab
    car.tube([(0.96, 0.66, -1.70), (1.14, 0.70, -1.99), (1.14, 3.20, -1.99), (1.14, 3.36, -1.93)], 0.075, "steel", "extras", actor="body", sides=6)
    if car.high:
        for y in np.linspace(1.3, 2.6, 14):
            car.lathe([(0.092, -0.035), (0.094, 0.035)], "tread", (1.14, y, -1.99), "y", layer="extras")
    # mudguards over the rear wheels and flaps behind them
    for s in (-1, 1):
        x0, x1 = sorted((s * 0.72, s * 1.36))
        car.box("body", (x0, 1.02, REAR - 0.56), (x1, 1.07, REAR2 + 0.56), "trim", 0.018, layer="extras")
        car.box("body", (x0, 0.34, REAR2 + 0.56), (x1, 1.02, REAR2 + 0.59), "rubber", 0.008, layer="extras", skip="LRU")
    lamp = (0.80, 1.20, 0.66, 0.82)
    car.tail_box = lamp
    x0, x1, y0, y1 = lamp
    for s in (-1, 1):
        o = [(s * 0.45, 0.60), (s * 1.34, 0.60), (s * 1.34, 0.88), (s * 0.45, 0.88)]
        glow = [(s * x0, y0, 0.012), (s * x1, y0, 0.012), (s * x1, y1, 0.012), (s * x0, y1, 0.012)]
        car.panel("rbmp", "B", o, chassis_end, "trim", holes=[] if car.quality == "lod" else [glow], gap=0, depth=0.10, layer="bumpers")
        if car.quality == "low":
            car.panel("rbmp", "B", glow, chassis_end, "tailred", material="TAIL", gap=0)
        elif car.high:
            car.panel(None, "B", glow, lambda x, y: chassis_end(x, y) - 0.02, "trim", gap=0, layer="bumpers")
            for k, paint in enumerate(("amberlens", "brakered", "backwhite")):
                a = x0 + 0.01 + k * 0.13
                car.panel(None, "B", [(s * a, y0 + 0.01, 0.006), (s * (a + 0.12), y0 + 0.01, 0.006), (s * (a + 0.12), y1 - 0.01, 0.006),
                                      (s * a, y1 - 0.01, 0.006)], chassis_end, paint, gap=0, off=0.012, depth=0.02)
    car.faces("rbmp", [(-0.45, 0.60, 3.92), (0.45, 0.60, 3.92), (0.45, 0.88, 3.92), (-0.45, 0.88, 3.92)], [(0, 1, 2, 3)], "dark", layer="bumpers")
    parts.plate(car, "B", 0, 0.740, chassis_end, "LVE 0951", layer="bumpers")


def cargo(car, v):
    """The freight box (actor ``cargo``) and its barn doors."""
    how = dict(layer="cargo", uv="swatch")
    for view in "LR":
        car.panel("cargo", view, [(BOX0, FLOOR), (BOX0, LID), (BOX1, LID), (BOX1, FLOOR)], box_wall, "box", region="LB", layer="cargo", gap=0)
    car.panel("cargo", "T", mirrored([(0, BOX0), (BX, BOX0), (BX, BOX1), (0, BOX1)]), box_lid, "box", layer="cargo", gap=0)
    car.faces("cargo", [(-BX, FLOOR, BOX0), (BX, FLOOR, BOX0), (BX, LID, BOX0), (-BX, LID, BOX0)], [(0, 3, 2, 1)], "box", **how)
    car.faces("cargo", [(-BX, FLOOR, BOX0), (BX, FLOOR, BOX0), (BX, FLOOR, BOX1), (-BX, FLOOR, BOX1)], [(0, 1, 2, 3)], "dark", **how)
    # the inside, seen when the doors are open
    i, f, l, a = BX - 0.05, FLOOR + 0.04, LID - 0.05, BOX0 + 0.05
    car.faces("cargo", [(-i, f, a), (i, f, a), (i, f, BOX1), (-i, f, BOX1)], [(0, 3, 2, 1)], "wood", **how)
    car.faces("cargo", [(-i, f, a), (i, f, a), (i, l, a), (-i, l, a)], [(0, 1, 2, 3)], "alu", **how)
    car.faces("cargo", [(-i, l, a), (i, l, a), (i, l, BOX1), (-i, l, BOX1)], [(0, 1, 2, 3)], "alu", **how)
    car.faces("cargo", [(-i, f, a), (-i, f, BOX1), (-i, l, BOX1), (-i, l, a)], [(0, 3, 2, 1)], "alu", **how)
    car.faces("cargo", [(i, f, a), (i, f, BOX1), (i, l, BOX1), (i, l, a)], [(0, 1, 2, 3)], "alu", **how)
    for s, name in ((-1, "ldor"), (1, "rdor")):
        door = [(s * 0.008, FLOOR), (s * BX, FLOOR), (s * BX, LID), (s * 0.008, LID)]
        car.panel(name, "B", door, rear_end, "box", gap=0.006, depth=0.05, layer="cargo")
        x0, x1 = sorted((s * 0.008, s * BX))
        car.faces(name, [(x0, FLOOR, BOX1 + 0.01), (x1, FLOOR, BOX1 + 0.01), (x1, LID, BOX1 + 0.01), (x0, LID, BOX1 + 0.01)], [(0, 3, 2, 1)], "alu", **how)
    if car.high:
        cargo_details(car)


def cargo_details(car):
    for a, b in (("L", -1), ("R", 1)):
        for z in np.arange(BOX0 + 0.40, BOX1 - 0.2, 0.48):       # pressed ribs
            car.strip(a, [(z, y) for y in np.linspace(FLOOR + 0.10, LID - 0.10, 40)], box_wall, 0.030, 0.010, "box", layer="cargo")
        for y, half, paint in ((FLOOR + 0.05, 0.05, "alu"), (LID - 0.05, 0.05, "alu"), (1.62, 0.09, "body"), (1.84, 0.035, "body")):
            car.strip(a, [(z, y) for z in np.linspace(BOX0 + 0.02, BOX1 - 0.02, 160)], box_wall, half, 0.014, paint, layer="cargo")
        car.text("NORTH SHORE FREIGHT", a, 1.0, 2.55, 0.34, lambda x, y: box_wall(x, y) + 0.014, "body", 0.004, layer="cargo")
        for z in np.linspace(BOX0 + 0.3, BOX1 - 0.3, 4):
            car.panel(None, a, [(z - 0.06, FLOOR + 0.02), (z + 0.06, FLOOR + 0.02), (z + 0.06, FLOOR + 0.07), (z - 0.06, FLOOR + 0.07)], box_wall,
                      "amberlens", gap=0, off=0.022, depth=0.02, layer="cargo")
    for s in (-1, 1):
        for x in (0.30, 1.05):                                      # locking bars
            car.tube([(s * x, FLOOR + 0.04, BOX1 + 0.095), (s * x, LID - 0.04, BOX1 + 0.095)], 0.018, "steel", "cargo")
            car.box(None, (s * x - 0.14, 1.66, BOX1 + 0.085), (s * x + 0.02, 1.71, BOX1 + 0.115), "steel", 0.008, "cargo")
        for y in (FLOOR + 0.30, 2.28, LID - 0.30):                  # hinges
            car.box(None, (s * (BX - 0.16), y - 0.04, BOX1 + 0.06), (s * BX, y + 0.04, BOX1 + 0.095), "tread", 0.01, "cargo")
    car.text("NSF", "B", -0.70, 2.60, 0.30, rear_end, "body", 0.003, layer="cargo")
    car.text("NSF", "B", 0.70, 2.60, 0.30, rear_end, "body", 0.003, layer="cargo")
