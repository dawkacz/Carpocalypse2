"""FIRETRK: the volunteer brigade's engine: a round-cornered crew cab, a
body with roller shutters, blue lamps and a ladder on the roof."""
import math

import numpy as np

import parts
from kit import Region, arc, curve, line, mirrored
from parts import arch_cut

NAME = "firetrk"
PORTRAIT = (-7.4, 3.3, -9.6), (0.0, 1.38, 0.1)
MENU = (-8.2, 2.7, -10.6), (0.0, 1.45, 0.1)
FRONT, REAR = -2.05, 1.55
R, TYRE = 0.470, 0.255
ARCH = 0.560
SILL, NOSE = 0.500, -3.20
BELT, RAIL = 1.56, 2.36
DOOR0, POST, DOOR1 = -2.56, -1.47, -0.80
CAB = -0.735                                    # the cab's back wall
BOX0, BOX1, WALL, LID = -0.69, 3.18, 1.150, 2.56   # the body behind it: ends, half width, roof

PAINTS = {**parts.PAINTS, "body": (0xB3150F, "paint"), "ivory": (0xF1EFE6, "paint"), "seat": (0x2A2A2C, "leather"), "carpet": (0x222222, "rubber"),
          "dash": (0x232426, "plastic"), "panel": (0xB9BCBF, "satin"), "alu": (0xB4B8BB, "satin", {"rough": 0.42}), "tread": (0x9A9EA1, "steel"),
          "bluelens": (0x1550C8, "lens"), "hose": (0xD8CDB0, "cloth"), "brass": (0xC79A45, "satin"), "lampglass": (0xEEF2F4, "lens"),
          "amberlens": (0xEE8410, "lens"), "badge": (0xD9B24C, "satin"), "wood": (0xA9793F, "wood")}

GRID = {"z": [-2.95, -2.56, -2.05, -1.47, -1.10, -0.10, 0.55, 1.00, 1.55, 2.10, 2.65], "y": [0.78, 1.10, 1.56, 2.0], "x": [-0.85, -0.42, 0.0, 0.42, 0.85]}

width = curve((-3.20, 1.000), (-3.05, 1.075), (-2.75, 1.110), (-2.0, 1.120), (-0.7, 1.120))
bulge = curve((0.50, -0.035), (0.66, 0.0), (1.10, 0.012), (1.56, 0.008), (2.36, -0.060))
LEAD = curve((0.50, -3.150), (0.80, -3.195), (1.56, -3.185), (2.36, -2.985))
BOW = 0.13


def side(z, y):
    return width(np.asarray(z, float)) + bulge(np.asarray(y, float))


def nose(x, y):
    z = LEAD(y)
    return z - BOW * (1 - np.clip(np.abs(x) / side(z, y), 0, 1) ** 2.6)


def rail(z):
    return side(z, np.full_like(np.asarray(z, float), RAIL))


def top(x, z):
    e = np.clip(np.abs(x) / rail(z), 0, 1)
    ends = np.clip((z - nose(x, np.full_like(np.asarray(z, float), RAIL))) / 0.50, 0, 1)
    return RAIL + 0.155 * (1 - e ** 3.6) * (1 - (1 - ends) ** 2.4)


def wall(z, y):
    return np.full_like(np.asarray(z, float), WALL)


def lid(x, z):
    return np.full_like(np.asarray(z, float), LID)


def stern(x, y):
    return np.full_like(np.asarray(y, float), BOX1)


def regions():
    b = ("body", "bumpers")
    return {
        "L": Region("L", -3.42, -0.70, 0.44, 2.42, b, gain=1.28, dust=0.8),
        "LB": Region("L", -0.72, 3.30, 0.44, 2.60, b, scale=0.92, gain=1.22, dust=0.9),
        "T": Region("T", 0.0, 1.20, -3.40, 3.26, b + ("load",), half=True, scale=0.62, turn=True),
        "F": Region("F", -1.20, 1.20, 0.44, 2.42, b, gain=1.30, dust=0.6),
        "B": Region("B", -1.20, 1.20, 0.44, 2.60, b, scale=0.92, gain=1.30, dust=0.9),
        "I": Region("T", 0.0, 1.05, -3.10, -0.75, ("interior",), half=True, scale=0.28, gain=1.1, turn=True),
        "S": Region("F", -1.05, 1.05, 0.80, 2.20, ("interior",), scale=0.28, gain=1.1),
        **parts.wheel_regions(R, TYRE, 0.95)}


def build(car):
    v = lambda f, *a: float(f(*[np.array([q], float) for q in a])[0])
    cut = dict(gap=0.0055)
    hit = math.degrees(math.acos((DOOR0 - FRONT) / ARCH))
    base = math.degrees(math.asin((SILL - R) / ARCH))
    low = math.degrees(math.asin((SILL + 0.06 - R) / ARCH))
    meet = R + ARCH * math.sin(math.radians(hit))
    edge = lambda y0, y1: line(*[(b, a) for a, b in car.follow(LEAD, y0, y1, "y", swap=True)[1]])
    # -- cab sides ---------------------------------------------------------------
    glass0 = [(DOOR0 + 0.09, BELT + 0.08, 0.05), (DOOR0 + 0.09, 2.255, 0.05), (POST - 0.08, 2.255, 0.05), (POST - 0.08, BELT + 0.08, 0.05)]
    glass1 = [(POST + 0.10, BELT + 0.08, 0.05), (POST + 0.10, 2.255, 0.05), (DOOR1 - 0.07, 2.255, 0.05), (DOOR1 - 0.07, BELT + 0.08, 0.05)]
    head = 2.315
    car.side("body", [edge(SILL, RAIL), (DOOR0, RAIL), (DOOR0, head), (DOOR0, meet), arc(FRONT, R, ARCH, hit, 180 - base)], side, "body", gap=0)
    for s in "lr":
        view = s.upper()
        car.panel("door" + s, view, [(DOOR0, meet), (DOOR0, head, 0.05), (POST, head, 0.05), (POST, SILL + 0.06, 0.03), arc(FRONT, R, ARCH, low, hit)], side, "body", holes=[glass0], **cut)
        car.panel("door" + s, view, glass0, side, "glass", off=-0.015, material="WINDOW", layer="glass", gap=0, depth=0)
        car.panel("win" + s, view, glass1, side, "glass", off=-0.015, material="WINDOW", layer="glass", gap=0, depth=0)
    car.side("body", [(DOOR0, head, 0.05), (DOOR0, RAIL), (POST, RAIL), (POST, head, 0.05)], side, "body", gap=0)
    car.side("body", [arc(FRONT, R, ARCH, base, low), (POST, SILL + 0.06), (POST, SILL)], side, "body", gap=0)
    car.side("body", [(POST, SILL), (POST, SILL + 0.06), (POST, head), (POST, RAIL), (CAB, RAIL), (CAB, SILL)], side, "body", holes=[glass1], gap=0)
    for g in (glass0, glass1):
        car.ring("LR", g, side, 0.013, "rubber", -0.002)
    # -- cab front, with a windscreen in two halves -------------------------------------
    h = lambda y: v(side, v(LEAD, y), y)
    face = lambda y0, y1: line(*[(v(side, z, y), y) for z, y in edge(y0, y1)[1]])
    xs = [0.0, 0.42, 0.85] if not car.high else np.linspace(0, 0.85, 40)
    pane = [(0.030, BELT + 0.10, 0.03), (h(1.66) - 0.10, BELT + 0.10, 0.08), (h(2.2) - 0.095, 2.235, 0.08), (0.030, 2.235, 0.03)]
    panes = [pane, [(-x, y, r) for x, y, r in pane]]
    car.panel("body", "F", mirrored([(0, SILL), face(SILL, RAIL), (0, RAIL)]), nose, "body", holes=panes, gap=0)
    for p in panes:
        car.panel("winf", "F", p, nose, "glass", off=-0.010, material="WINDOW", layer="glass", gap=0, depth=0)
        car.ring("F", p, nose, 0.013, "rubber")
    y = RAIL
    car.panel("body", "T", mirrored([line(*[(x, v(nose, x, y)) for x in xs]), car.follow(rail, v(LEAD, y), CAB), (0, CAB)]), top, "ivory", gap=0)
    # the cab's back wall and the body's front, seen above each other's roofs
    up = [(-v(rail, -1.0), RAIL), (v(rail, -1.0), RAIL), *[(x, v(top, x, CAB)) for x in ((0.85, 0.42, 0, -0.42, -0.85) if not car.high else np.linspace(0.98, -0.98, 40))]]
    car.panel("body", "B", up, lambda x, q: np.full_like(q, CAB), "ivory", gap=0, region="T") if car.high else \
        car.faces("body", [(a, b, CAB) for a, b in up], [tuple(range(len(up)))], "ivory")
    car.faces("body", [(-WALL, SILL, BOX0), (WALL, SILL, BOX0), (WALL, LID, BOX0), (-WALL, LID, BOX0)], [(0, 3, 2, 1)], "body")
    # -- the body: sides with a wheel arch, roof, stern with its shutter ------------------
    car.side("body", [(BOX0, SILL), (BOX0, LID), (BOX1, LID), (BOX1, SILL), arch_cut(REAR, R, ARCH, SILL)], wall, "body", region="LB", gap=0)
    car.panel("body", "T", mirrored([(0, BOX0), (WALL, BOX0), (WALL, BOX1), (0, BOX1)]), lid, "tread", gap=0)
    gate = mirrored([(0, 0.98), (0.66, 0.98), (0.66, 2.40), (0, 2.40)])
    car.panel("trunk", "B", gate, stern, "alu", **cut)
    lamp = (0.885, 1.025, 0.800, 1.180)
    car.tail_box = lamp
    glow = lambda s: [(s * lamp[0], lamp[2], 0.02), (s * lamp[1], lamp[2], 0.02), (s * lamp[1], lamp[3], 0.02), (s * lamp[0], lamp[3], 0.02)]
    for s in (-1, 1):
        o = [(0, SILL), (s * WALL, SILL), (s * WALL, LID), (0, LID), (0, 2.40), (s * 0.66, 2.40), (s * 0.66, 0.98), (0, 0.98)]
        car.panel("body", "B", o, stern, "body", holes=[] if car.quality == "lod" else [glow(s)], gap=0)
        if car.quality == "low":
            car.panel("body", "B", glow(s), stern, "tailred", material="TAIL", gap=0)
        elif car.high:
            car.panel(None, "B", glow(s), lambda x, q: stern(x, q) - 0.02, "trim", gap=0)
            for paint, y0, y1 in (("amberlens", 1.092, 1.172), ("brakered", 0.930, 1.084), ("backwhite", 0.808, 0.922)):
                car.panel(None, "B", [(s * 0.893, y0, 0.006), (s * 1.017, y0, 0.006), (s * 1.017, y1, 0.006), (s * 0.893, y1, 0.006)], stern, paint, gap=0, off=0.014, depth=0.02)
            car.ring("B", glow(s), stern, 0.008, "trim", 0.006)
    # -- bumpers ---------------------------------------------------------------------------
    section = [(-0.02, 0.520), (0.050, 0.528), (0.072, 0.570), (0.072, 0.690), (0.050, 0.732), (-0.02, 0.740)]
    if car.quality == "lod":
        section = [section[0], section[2], section[3], section[5]]
    n = lambda x: v(nose, x, 0.63) - 0.02
    parts.bumper(car, "fbmp", [(0, n(0)), (0.5, n(0.5)), (0.85, n(0.85)), (1.05, -3.14), (1.135, -2.98), (1.150, -2.74)], section, "ivory", "F")
    tread = [(-0.03, 0.500), (0.20, 0.505), (0.21, 0.52), (0.21, 0.555), (-0.03, 0.560)]
    parts.bumper(car, "rbmp", [(0, BOX1), (0.6, BOX1), (1.12, BOX1)], tread, "tread", "B")
    parts.arches(car, "body", side, FRONT, R, ARCH, deep=0.42, y0=SILL)
    parts.arches(car, "body", wall, REAR, R, ARCH, deep=0.60, y0=SILL)
    parts.floor(car, "body", SILL + 0.02, 1.08, [-3.10, FRONT - ARCH, FRONT + ARCH, REAR - ARCH, REAR + ARCH, 3.15])
    parts.headliner(car, "body", lambda z: np.full_like(z, 2.40), rail, v(LEAD, y) + 0.12, CAB)
    interior(car)
    roof_load(car, v)
    if car.high:
        details(car, v)
    for s in (-1, 1):
        x = s * 1.285
        car.box("body", (x - 0.075, 1.62, -2.90), (x + 0.075, 1.98, -2.84), "trim", 0.03, layer="extras", turn=s * -10)
        car.tube([(s * 1.08, 1.50, -2.78), (s * 1.26, 1.56, -2.86), (s * 1.27, 2.02, -2.86), (s * 1.06, 2.10, -2.76)], 0.011, "trim", "extras")
    if car.quality != "lod":
        design = parts.truck_wheel("ivory")
        for s in (-1, 1):
            for z in (FRONT, REAR):
                parts.wheel(car, (s * (1.085 - TYRE / 2), R, z), R, TYRE, 0.285, design, "wheel_%d%s" % (z > 0, "LR"[s > 0]))
    car.flap("doorl", "-x", (-1.12, 1.05, DOOR0), (-1.12, 2.26, DOOR0), (-1.12, SILL, POST))
    car.flap("doorr", "+x", (1.12, 1.05, DOOR0), (1.12, 2.26, DOOR0), (1.12, SILL, POST))
    car.flap("trunk", "x+y", (-0.66, 2.40, BOX1), (0.66, 2.40, BOX1), (-0.66, 0.98, BOX1))
    for s in (-1, 1):
        parts.headlamp(car, "body", s * 0.800, 1.045, 0.108, float(nose(np.array([0.800]), np.array([1.045]))[0]) - 0.052)
    parts.photo_wheel(car, R, TYRE, 0.285, parts.truck_wheel("ivory"))


def interior(car):
    how = dict(layer="interior", regions={"T": "I", "F": "S", "B": "S"}, uv="photo")
    if car.quality == "lod":
        return
    car.faces("body", [(-1.05, 1.06, -3.10), (1.05, 1.06, -3.10), (1.05, 1.06, CAB - 0.01), (-1.05, 1.06, CAB - 0.01)], [(0, 3, 2, 1)], "carpet", **how)
    car.faces("body", [(-1.05, 1.06, CAB - 0.01), (1.05, 1.06, CAB - 0.01), (1.0, RAIL, CAB - 0.01), (-1.0, RAIL, CAB - 0.01)], [(0, 3, 2, 1)], "panel", layer="interior")
    car.box("body", (-1.02, 1.20, -3.12), (1.02, 1.58, -2.86), "dash", 0.05, skip="ULRF", **how)
    for x in (-0.62, 0.62):
        parts.seat(car, "body", x, -2.08, 1.16, 0.54, back=0.62, head=False, depth=0.50)
    car.box("body", (-1.0, 1.06, -1.32), (1.0, 1.44, -0.86), "seat", 0.05, skip="UBLR", **how)
    car.box("body", (-1.0, 1.44, -0.93), (1.0, 2.02, -0.80), "seat", 0.05, skip="UBLR", **how)
    parts.steering_wheel(car, "body", -0.62, 1.66, -2.66, 0.23, tilt=58)


def roof_load(car, v):
    how = dict(layer="load", regions={"T": "T"}, uv="photo")
    y = LID + (0.12 if car.high else 0.02)
    for x in (-0.52, -0.06, 0.06, 0.52):         # a wooden ladder in two parts, side by side
        car.box("body", (x - 0.022, y, -0.95), (x + 0.022, y + 0.075, 3.05), "wood", 0.006, layer="load", skip="U")
    if car.high:
        for s in (-1, 1):
            for z in np.arange(-0.80, 3.0, 0.30):
                car.tube([(s * 0.06, y + 0.040, z), (s * 0.52, y + 0.040, z)], 0.018, "wood", "load")
            for z in (-0.40, 1.2, 2.8):
                car.box(None, (s * 0.60 - 0.02, LID - 0.02, z - 0.03), (s * 0.60 + 0.02, y + 0.03, z + 0.03), "steel", 0.006, "load")
                car.box(None, (s * 0.04 - 0.02, y - 0.05, z - 0.03), (s * 0.60 + 0.02, y, z + 0.03), "steel", 0.006, "load")
            rail_ = [(s * 0.98, LID, -0.55), (s * 0.98, LID + 0.10, -0.52), (s * 0.98, LID + 0.10, 3.02), (s * 0.98, LID, 3.05)]
            car.tube(rail_, 0.014, "steel", "load")
    # blue lamps and a horn on the cab
    for s in (-1, 1):
        at = (s * 0.72, v(top, 0.72, -2.55) - 0.01, -2.55)
        car.lathe([(0.105, 0.0), (0.100, 0.045), (0.078, 0.050)], "trim", at, "y", layer="extras")
        car.lathe([(0.082, 0.045), (0.080, 0.150), (0.062, 0.190), (0.030, 0.205), (0.0, 0.207)], "bluelens", at, "y", layer="extras", actor="body",
                  low=[(0.095, 0.0), (0.085, 0.150), (0.045, 0.205), (0.0, 0.210)], sides=6)
    at = (0.0, v(top, 0, -2.60) + 0.055, -2.55)
    car.lathe([(0.020, 0.30), (0.024, 0.0), (0.045, -0.14), (0.085, -0.20), (0.080, -0.20), (0.0, -0.05)], "brass", at, "z", layer="extras")


def details(car, v):
    both = (("L", -1), ("R", 1))
    band = [(z, 1.440) for z in np.linspace(-3.17, CAB, 140)]
    car.strip("LR", band, side, 0.040, 0.0025, "ivory")
    car.strip("F", [(x, 1.440) for x in np.linspace(-0.99, 0.99, 120)], nose, 0.040, 0.0025, "ivory")
    for q in (1.396, 1.484):
        car.strip("LR", [(z, q) for z in np.linspace(-3.17, CAB, 140)], side, 0.005, 0.007, "chrome")
        car.strip("F", [(x, q) for x in np.linspace(-0.99, 0.99, 120)], nose, 0.005, 0.007, "chrome")
    for a, b in both:
        for z in (POST - 0.14, POST + 0.17):
            x = v(side, z, 1.30)
            car.panel(None, a, [(z - 0.08, 1.275, 0.012), (z + 0.08, 1.275, 0.012), (z + 0.08, 1.345, 0.012), (z - 0.08, 1.345, 0.012)], side, "dark", gap=0, off=0.0006, depth=0.001)
            car.box(None, (b * (x + 0.018) - 0.009, 1.300, z - 0.07), (b * (x + 0.018) + 0.009, 1.322, z + 0.07), "chrome", 0.008)
        # the crew door (it stays shut)
        for seam in ([(DOOR1, y) for y in np.linspace(SILL + 0.06, 2.315, 60)], [(z, 2.315) for z in np.linspace(POST + 0.02, DOOR1, 30)]):
            car.strip("LR", seam, side, 0.0028, 0.0012, "dark")
        for z in (POST + 0.03, DOOR1 - 0.025):
            car.tube([(b * (v(side, z, y) + 0.030), y, z) for y in np.linspace(1.52, 2.2, 20)] if z > -1 else [(b * (v(side, z, 1.1) + 0.022), y, z) for y in (0.80, 1.20)], 0.012, "chrome")
        # crest on the driver's door: the same seen from either side
        crest = [(DOOR0 + 0.545 + 0.105 * math.sin(t) * (1.0 if math.cos(t) > -0.2 else 0.86), 1.160 + 0.125 * math.cos(t) - (0.03 if abs(math.sin(t)) < 0.15 and math.cos(t) < 0 else 0))
                 for t in np.linspace(0, 2 * math.pi, 48, endpoint=False)]
        car.panel(None, a, crest, side, "badge", gap=0, off=0.004, depth=0.004)
        car.panel(None, a, [(p + (DOOR0 + 0.545 - p) * 0.13, q + (1.160 - q) * 0.13) for p, q in crest], side, "body", gap=0, off=0.0055, depth=0.002)
        c0 = DOOR0 + 0.545
        flame = [(c0 - 0.045, 1.100), (c0 + 0.045, 1.100), (c0 + 0.058, 1.150), (c0 + 0.028, 1.190), (c0, 1.250), (c0 - 0.028, 1.190), (c0 - 0.058, 1.150)]
        car.panel(None, a, flame, side, "badge", gap=0, off=0.0075, depth=0.002)
        car.panel(None, a, [(-2.90, 1.06, 0.03), (-2.80, 1.06, 0.03), (-2.80, 1.12, 0.03), (-2.90, 1.12, 0.03)], side, "amberlens", gap=0, off=0.012, depth=0.016)
        for zc, f in ((FRONT, side), (REAR, wall)):
            t = np.radians(np.linspace(3, 177, 80))
            car.tube(car.on(a, np.stack([zc + (ARCH + 0.008) * np.cos(t), R + (ARCH + 0.008) * np.sin(t)], 1), f, 0.004), 0.020, "body")
        z = np.linspace(-2.97, CAB, 80)
        car.tube(car.on(a, np.stack([z, np.full(80, RAIL - 0.006)], 1), side, 0.010), 0.013, "ivory")
        lockers(car, a, b)
    # front: slotted grille, lamps, lettering
    grille = [(-0.56, 0.86, 0.09), (0.56, 0.86, 0.09), (0.56, 1.25, 0.09), (-0.56, 1.25, 0.09)]
    car.panel(None, "F", grille, nose, "dark", gap=0, off=0.002, depth=0.004)
    car.ring("F", grille, nose, 0.014, "chrome", 0.010)
    for y in np.linspace(0.905, 1.205, 9):
        x1 = 0.535 if 0.94 < y < 1.17 else 0.500
        car.tube(car.on("F", [(x, y) for x in np.linspace(-x1, x1, 50)], nose, 0.010), 0.0095, "chrome")
    car.lathe([(0.075, 0.0), (0.072, -0.016), (0.055, -0.022), (0, -0.022)], "body", (0, 1.055, v(nose, 0, 1.055) - 0.018), "z")
    car.lathe([(0.045, -0.020), (0.043, -0.030), (0, -0.032)], "badge", (0, 1.055, v(nose, 0, 1.055) - 0.018), "z")
    car.text("FIRE", "F", 0, 1.565, 0.13, lambda x, y: nose(x, y) - 0.002, "ivory", 0.004)
    for s in (-1, 1):
        parts.round_lamp(car, s * 0.800, 1.045, v(nose, 0.80, 1.045) - 0.025, 0.112)
        car.panel(None, "F", [(s * 0.70, 0.815, 0.02), (s * 0.90, 0.815, 0.02), (s * 0.90, 0.875, 0.02), (s * 0.70, 0.875, 0.02)], nose, "amberlens", gap=0, off=0.014, depth=0.02)
        car.tube(car.on("F", [(s * 0.16, 1.635), (s * 0.24, 1.665), (s * 0.80, 1.74)], nose, 0.018), 0.008, "trim")
        car.lathe([(0.075, 0.0), (0.073, -0.05), (0.05, -0.065), (0, -0.068)], "chrome", (s * 0.62, 0.635, v(nose, 0.62, 0.63) - 0.09), "z", layer="bumpers")
        car.lathe([(0.066, -0.052), (0, -0.074)], "lampglass", (s * 0.62, 0.635, v(nose, 0.62, 0.63) - 0.09), "z", layer="bumpers")
    parts.plate(car, "F", 0, 0.632, lambda x, y: nose(x, y) - 0.094, "OSP 112", layer="bumpers")
    # stern: slats, reel, steps
    slats(car, -0.64, 0.64, 1.00, 2.385, lambda q, y0, y1: ((q[0], y0, BOX1 - 0.004), (q[1], y1, BOX1 + 0.008)))
    car.box(None, (-0.60, 1.035, BOX1), (0.60, 1.065, BOX1 + 0.022), "chrome", 0.008)
    parts.plate(car, "B", 0, 0.755, stern, "OSP 112")
    car.text("FIRE", "B", 0, 2.480, 0.12, stern, "ivory", 0.003)
    for s in (-1, 1):
        for y in np.linspace(1.34, 2.34, 5):
            car.box(None, (s * 0.955 - 0.12, y, BOX1), (s * 0.955 + 0.12, y + 0.022, BOX1 + 0.055), "steel", 0.006)
        for x in (0.84, 1.07):
            car.tube([(s * x, 1.28, BOX1 + 0.045), (s * x, 2.44, BOX1 + 0.045)], 0.012, "steel")
    car.panel(None, "B", [(-0.78, 0.60, 0.02), (-0.34, 0.60, 0.02), (-0.34, 0.92, 0.02), (-0.78, 0.92, 0.02)], stern, "alu", gap=0, off=0.004, depth=0.008)
    for x in (-0.68, -0.44):                     # pump outlets with their caps
        car.lathe([(0.062, 0.0), (0.060, 0.035), (0.040, 0.045), (0, 0.045)], "brass", (x, 0.77, BOX1 + 0.004), "z", 40)


def slats(car, a0, a1, y0, y1, corners, pitch=0.045):
    """A roller shutter: rounded aluminium slats."""
    for y in np.arange(y0, y1 - pitch * 0.5, pitch):
        lo, hi = corners((a0, a1), y + 0.0025, y + pitch - 0.0025)
        car.box(None, lo, hi, "alu", 0.004)


def lockers(car, a, b):
    """Roller shutters, trims and the lockers below them."""
    x0, x1 = sorted((b * (WALL - 0.004), b * (WALL + 0.007)))
    for z0, z1, y0 in ((-0.56, 0.78, 0.64), (0.92, 2.20, 1.16), (2.34, 3.06, 0.64)):
        o = [(z0 - 0.03, y0 - 0.03, 0.012), (z1 + 0.03, y0 - 0.03, 0.012), (z1 + 0.03, 2.405, 0.012), (z0 - 0.03, 2.405, 0.012)]
        car.panel(None, a, o, wall, "dark", gap=0, off=0.0006, depth=0.001)
        car.ring(a, o, wall, 0.009, "alu", 0.004)
        slats(car, z0, z1, y0, 2.375, lambda q, p0, p1: ((x0, p0, q[0]), (x1, p1, q[1])))
        car.box(None, (min(x0, b * (WALL + 0.022)), y0 + 0.020, z0 + 0.05), (max(x1, b * (WALL + 0.022)), y0 + 0.048, z1 - 0.05), "chrome", 0.006)
    car.strip(a, [(z, 2.485) for z in np.linspace(BOX0 + 0.02, BOX1 - 0.02, 120)], wall, 0.040, 0.002, "ivory")
    for z in (BOX0 + 0.012, BOX1 - 0.012):
        car.box(None, (min(b * WALL, b * (WALL + 0.004)), SILL, z - 0.014), (max(b * WALL, b * (WALL + 0.004)), LID, z + 0.014), "alu", 0.002)
    car.box(None, (min(b * WALL, b * (WALL + 0.004)), LID - 0.028, BOX0), (max(b * WALL, b * (WALL + 0.004)), LID, BOX1), "alu", 0.002)
