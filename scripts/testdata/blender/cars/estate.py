"""ESTATE: a boxy family estate car of the eighties, dark green, with a
roof rack that has seen a few holidays by the lake."""
import numpy as np

import parts
from kit import Region, curve, line, mirrored
from parts import arch_cut

NAME = "estate"
FRONT, REAR = -1.40, 1.30           # axles
R, TYRE = 0.315, 0.195              # wheel radius and width
ARCH = 0.375
SILL, NOSE, TAIL = 0.235, -2.16, 2.18
COWL, HEAD, END = -1.02, -0.36, 1.96   # windscreen foot, its top, roof end

PAINTS = {**parts.PAINTS, "body": (0x1F4A35, "paint"), "seat": (0x8A6F52, "cloth"), "carpet": (0x4A3B2C, "cloth"), "dash": (0x33291F, "plastic"),
          "lampglass": (0xEEF2F4, "lens"), "amberlens": (0xEE8410, "lens"), "badge": (0xC9CCD0, "chrome"), "wood": (0xA87B45, "wood")}

GRID = {"z": [-1.95, -1.65, -1.40, -1.15, -0.95, -0.45, 0.12, 0.60, 0.90, 1.10, 1.30, 1.50, 1.75, 2.02],
        "y": [0.42, 0.66, 1.18], "x": [-0.72, -0.40, 0.0, 0.40, 0.72]}

waist = curve((-2.16, 0.765), (-1.9, 0.83), (-1.02, 0.925), (0.0, 0.945), (1.3, 0.955), (2.2, 0.945))
width = curve((-2.16, 0.735), (-1.95, 0.785), (-1.4, 0.815), (-0.9, 0.825), (0.6, 0.830), (1.7, 0.815), (2.2, 0.785))
bulge = curve((0.0, -0.030), (0.10, 0.004), (0.35, 0.026), (0.60, 0.034), (0.62, 0.030), (0.94, 0.018), (1.0, 0.0))
roof = curve((-0.36, 1.375), (0.2, 1.398), (1.2, 1.395), (1.96, 1.360))
LEAN = 0.36                         # how far the side windows lean in


def side(z, y):
    """Half width of the body at (z, y), sills to rain gutter."""
    z, y = np.asarray(z, float), np.asarray(y, float)
    w, h = width(z), waist(z)
    return np.where(y <= h + 1e-6, w + bulge((y - SILL) / (h - SILL)), w - 0.012 - LEAN * (y - h))


def rail(z):
    """Half width at the roof's edge."""
    return side(z, roof(z))


def deck(x, z):
    """Bonnet and wing tops."""
    e = np.clip(1 - (width(z) - np.abs(x)) / 0.05, 0, 1)
    crown = curve((-2.25, 0.0), (-1.95, 0.022), (-1.02, 0.030))(z)
    return waist(z) + 0.018 * (1 - e * e) + crown * (1 - np.clip(np.abs(x) / 0.80, 0, 1) ** 2.5) - 0.018 * (z < -2.10) * np.clip((-2.10 - z) / 0.08, 0, 1)


def nose(x, y):
    """Front end: grille and lamps between the wings."""
    back = curve((SILL, 0.05), (0.42, 0.10), (0.60, 0.10), (0.775, 0.045))(y)
    return NOSE - back * (1 - np.clip(np.abs(x) / side(np.full_like(y, NOSE), y), 0, 1) ** 4)


def tail(x, y):
    """Rear end. Above the waist it leans with the tailgate."""
    y = np.asarray(y, float)
    lean = np.where(y > 0.93, -(y - 0.93) * 0.50, 0.0)
    e = np.where(y > 0.93, 0.80 - LEAN * (y - 0.93), side(np.full_like(y, TAIL), np.minimum(y, 0.93)))
    return TAIL + lean + 0.05 * (1 - np.clip(np.abs(x) / e, 0, 1) ** 4)


def top(x, z):
    """The roof."""
    e = np.clip(1 - (rail(z) - np.abs(x)) / 0.06, 0, 1)
    start = HEAD - 0.075 * (1 - np.clip(np.abs(x) / 0.72, 0, 1) ** 2)
    ends = np.clip(np.minimum(z - start, END + 0.05 - z) / 0.22, 0, 1)
    return roof(z) + (0.022 * (1 - e * e) + 0.030 * (1 - np.clip(np.abs(x) / 0.66, 0, 1) ** 2)) * (1 - (1 - ends) ** 2)


def screen(x, z):
    """The windscreen, bowed forward in the middle."""
    e = np.clip(np.abs(x) / 0.72, 0, 1)
    return np.interp(z + 0.075 * (1 - e * e), (COWL, HEAD), (float(waist(COWL)), float(roof(HEAD))))


def regions():
    b = ("body", "bumpers")
    return {
        "L": Region("L", -2.34, 2.34, 0.20, 1.45, b, gain=1.28, dust=0.7),
        "T": Region("T", 0.0, 0.88, -2.36, 2.36, b, half=True, scale=0.85, gain=1.0, turn=True),
        "F": Region("F", -0.88, 0.88, 0.20, 0.98, b, gain=1.30, dust=0.5),
        "B": Region("B", -0.88, 0.88, 0.20, 1.45, b, gain=1.30, dust=0.8),
        "I": Region("T", 0.0, 0.72, -1.05, 2.05, ("interior",), half=True, scale=0.42, gain=1.1, turn=True),
        "S": Region("F", -0.72, 0.72, 0.28, 1.20, ("interior",), scale=0.45, gain=1.1),
        **parts.wheel_regions(R, TYRE, 1.1)}


DOOR0, POST, DOOR1 = -0.93, 0.13, 0.90


def build(car):
    v = lambda f, *a: float(f(*[np.array([q]) for q in a])[0])
    w = lambda z: v(waist, z)
    cut = dict(gap=0.0042)
    waistline = [(z, w(z)) for z in np.linspace(-2.16, 2.2, 60)]
    # -- sides -------------------------------------------------------------
    front_arch, rear_arch = arch_cut(FRONT, R, ARCH, SILL), arch_cut(REAR, R, ARCH, SILL)
    car.side("body", [(NOSE, SILL), car.follow(waist, NOSE, COWL, swap=True), (DOOR0, w(DOOR0)), (DOOR0, SILL), front_arch], side, "body", gap=0)
    # the A-pillar and the rail over the doors
    car.side("body", [(COWL, w(COWL)), car.follow(roof, HEAD, DOOR1, swap=True), (DOOR1, v(roof, DOOR1) - 0.03), (HEAD + 0.13, v(roof, HEAD + 0.13) - 0.03),
                      (DOOR0 + 0.03, w(DOOR0) + 0.03), (DOOR0, w(DOOR0))], side, "body", gap=0)
    top_ = lambda z: v(roof, z) - 0.03
    glass0 = [(DOOR0 + 0.17, w(-0.8) + 0.03, 0.02), (HEAD + 0.19, top_(-0.2) - 0.035, 0.03), (POST - 0.05, top_(0) - 0.035, 0.03), (POST - 0.05, w(0) + 0.03, 0.03)]
    glass1 = [(POST + 0.05, w(0.2) + 0.03, 0.03), (POST + 0.05, top_(0.2) - 0.035, 0.03), (DOOR1 - 0.05, top_(0.8) - 0.035, 0.03), (DOOR1 - 0.05, w(0.8) + 0.03, 0.03)]
    glass2 = [(DOOR1 + 0.06, w(1) + 0.03, 0.04), (DOOR1 + 0.06, top_(1) - 0.02, 0.04), (END - 0.13, top_(1.8) - 0.02, 0.05), (TAIL - 0.24, w(2) + 0.03, 0.04)]
    for s in "lr":
        view = s.upper()
        car.panel("door" + s, view, [(DOOR0, SILL + 0.045), (DOOR0, w(DOOR0)), (DOOR0 + 0.03, w(DOOR0) + 0.03), (HEAD + 0.13, top_(HEAD + 0.13), 0.03),
                                     (POST, top_(POST)), (POST, SILL + 0.045)], side, "body", holes=[glass0], features=[waistline], **cut)
        car.panel("door" + s, view, glass0, side, "glass", off=-0.012, material="WINDOW", layer="glass", gap=0, depth=0)
        car.panel("body", view, [(POST, SILL + 0.045), (POST, top_(POST)), (DOOR1, top_(DOOR1)), (DOOR1, SILL + 0.045)], side, "body", holes=[glass1],
                  features=[waistline], **cut)
        car.panel("win" + s, view, glass1, side, "glass", off=-0.012, material="WINDOW", layer="glass", gap=0, depth=0)
        car.panel("win" + s, view, glass2, side, "glass", off=-0.012, material="WINDOW", layer="glass", gap=0, depth=0)
    car.side("body", [(DOOR0, SILL), (DOOR0, SILL + 0.045), (POST, SILL + 0.045), (DOOR1, SILL + 0.045), (DOOR1, SILL)], side, "body", gap=0)
    tz = lambda y: TAIL - max(0.0, (y - 0.93) * 0.50)
    car.side("body", [(DOOR1, SILL), (DOOR1, w(DOOR1)), (DOOR1, v(roof, DOOR1) - 0.03), car.follow(roof, DOOR1, END, swap=True), (tz(0.95), 0.945), (TAIL, 0.90), (TAIL, 0.42),
                      (TAIL, SILL), rear_arch], side, "body", holes=[glass2], features=[waistline], gap=0)
    for g in (glass0, glass1, glass2):
        car.ring("LR", g, side, 0.009, "rubber", -0.002)
        car.ring("LR", [(a + (0.0 if i in (0, 3) else 0), b + (0.012 if i in (1, 2) else -0.012), 0.03) for i, (a, b, *_) in enumerate(g)], side, 0.004, "chrome", 0.004)
    # -- top ---------------------------------------------------------------
    front = lambda x: nose(x, np.full_like(x, 0.765))
    xs = [0.0, 0.40, 0.70] if not car.high else np.linspace(0, 0.70, 36)
    lip = line(*[(x, v(front, x)) for x in xs])
    wide = lambda z: width(z)
    back = lambda x: COWL - 0.075 * (1 - min(1, x / 0.72) ** 2)
    foot = line(*[(x, back(x) - 0.03) for x in xs])
    car.panel("bonnet", "T", mirrored([lip, *[(x, z) for x, z in reversed(foot[1])]]), deck, "body", **cut)
    for s in (-1, 1):
        o = [(s * 0.70, v(front, 0.70)), (s * v(width, NOSE), NOSE), line(*[(s * x, z) for x, z in car.follow(width, NOSE, COWL)[1]]), (s * 0.70, back(0.70) - 0.03)]
        car.panel("body", "T", o, deck, "body", gap=0)
    # cowl, windscreen frame and glass
    car.panel("body", "T", mirrored([foot, (v(width, COWL), COWL), *[(x, z) for x, z in reversed([(x, back(x)) for x in xs])]]),
              lambda x, z: deck(x, z) - 0.012, "trim", gap=0)
    g = lambda z: v(rail, HEAD) + (HEAD - z) / (HEAD - COWL) * (v(width, COWL) - v(rail, HEAD))
    bow = lambda x, z: z - 0.075 * (1 - min(1, x / 0.72) ** 2)
    outer = mirrored([line(*[(x, bow(x, COWL)) for x in xs]), (g(COWL), COWL), (g(HEAD), HEAD), line(*[(x, bow(x, HEAD)) for x in (reversed(xs) if not car.high else xs[::-1]) if x < 0.6])])
    pane = mirrored([line(*[(x, bow(x, COWL + 0.035)) for x in xs if x < 0.69]), (g(COWL) - 0.075, COWL + 0.035, 0.03), (g(HEAD) - 0.055, HEAD - 0.045, 0.05),
                     line(*[(x, bow(x, HEAD - 0.045)) for x in (list(reversed(xs)) if not car.high else xs[::-1]) if x < 0.53])])
    car.panel("body", "T", outer, screen, "body", holes=[pane], gap=0)
    car.panel("winf", "T", pane, screen, "glass", off=-0.008, material="WINDOW", layer="glass", gap=0, depth=0)
    car.ring("T", pane, screen, 0.011, "rubber")
    # roof
    ridge = lambda x: HEAD - 0.075 * (1 - min(1, x / 0.72) ** 2)
    rear = lambda x: v(tail, x, v(roof, END))
    rx = [x for x in xs if x < 0.6]
    car.panel("body", "T", mirrored([line(*[(x, ridge(x)) for x in rx]), car.follow(rail, HEAD, END), line(*[(x, rear(x)) for x in reversed(rx)])]), top, "body", gap=0)
    # -- front -------------------------------------------------------------
    edge = lambda y: v(side, NOSE, y)
    ys = [0.42, 0.60]
    car.panel("body", "F", mirrored([(0, SILL + 0.02), (edge(SILL + 0.02), SILL + 0.02), *[(edge(y), y) for y in ys], (edge(0.765), 0.765), (0, 0.765)]), nose, "body", gap=0)
    # -- rear --------------------------------------------------------------
    e = lambda y: 0.80 - LEAN * (y - 0.93) if y > 0.93 else v(side, TAIL, y)
    gate_top, gate_foot = v(roof, END) - 0.03, 0.555
    gate = mirrored([(0, gate_foot), (0.60, gate_foot, 0.03), (0.60, 0.92), (e(gate_top) - 0.05, gate_top, 0.03), (0, gate_top)])
    light = mirrored([(0, 0.965), (e(0.965) - 0.115, 0.965, 0.04), (e(gate_top - 0.06) - 0.095, gate_top - 0.06, 0.05), (0, gate_top - 0.06)])
    car.panel("trunk", "B", gate, tail, "body", holes=[light], features=[[(-0.7, 0.93), (0.7, 0.93)]], **cut)
    car.panel("winb", "B", light, tail, "glass", off=-0.006, material="WINDOW", layer="glass", gap=0, depth=0)
    car.ring("B", light, tail, 0.010, "rubber")
    lamp = (0.625, 0.785, 0.575, 0.905)
    car.tail_box = lamp
    glow = lambda s: [(s * lamp[0], lamp[2], 0.012), (s * (lamp[1] - 0.012), lamp[2], 0.012), (s * lamp[1], lamp[3], 0.012), (s * lamp[0], lamp[3], 0.012)]
    for s in (-1, 1):
        o = [(s * 0.60, 0.42), (s * e(0.42), 0.42), (s * e(0.66), 0.66), (s * e(0.93), 0.93), (s * e(v(roof, END)), v(roof, END)),
             (s * (e(gate_top) - 0.05), gate_top), (s * 0.60, 0.92), (s * 0.60, gate_foot)]
        car.panel("body", "B", o, tail, "body", holes=[] if car.quality == "lod" else [glow(s)], gap=0, features=[[(0.5 * s, 0.93), (0.9 * s, 0.93)]])
        if car.quality == "low":
            car.panel("body", "B", glow(s), tail, "tailred", material="TAIL", gap=0)
        elif car.high:
            car.panel(None, "B", glow(s), lambda x, y: tail(x, y) - 0.02, "trim", gap=0)
            for paint, y0, y1 in (("brakered", 0.785, 0.898), ("amberlens", 0.712, 0.780), ("backwhite", 0.650, 0.707), ("tailred", 0.582, 0.645)):
                car.panel(None, "B", [(s * 0.632, y0, 0.006), (s * (0.775 + 0.05 * (y0 - 0.6)), y0, 0.006), (s * (0.775 + 0.05 * (y1 - 0.6)), y1, 0.006), (s * 0.632, y1, 0.006)],
                          tail, paint, gap=0, off=0.010, depth=0.02)
    car.panel("body", "B", mirrored([(0, gate_top), (e(gate_top) - 0.05, gate_top), (e(v(roof, END)), v(roof, END)), (0, v(roof, END))]), tail, "body", gap=0)
    car.panel("body", "B", mirrored([(0, SILL + 0.04), (e(SILL + 0.04), SILL + 0.04), (e(0.42), 0.42), (0.60, 0.42), (0.60, gate_foot), (0, gate_foot)]), tail, "body", gap=0)
    # -- bumpers -----------------------------------------------------------
    section = [(-0.02, 0.400), (0.030, 0.405), (0.044, 0.440), (0.044, 0.510), (0.028, 0.540), (-0.02, 0.545)]
    if car.quality == "lod":
        section = [section[0], section[2], section[3], section[5]]
    plan = lambda f, z, s: [(0, f(0.0, 0.47) + s * 0.018), (0.42, f(0.42, 0.47) + s * 0.018), (0.66, f(0.66, 0.47) + s * 0.018), (0.79, z - s * 0.01), (0.828, z - s * 0.10), (0.842, z - s * 0.36)]
    vn, vt = (lambda x, y: v(nose, x, y)), (lambda x, y: v(tail, x, y))
    parts.bumper(car, "fbmp", plan(vn, NOSE, -1), section, "trim", "F")
    parts.bumper(car, "rbmp", plan(vt, TAIL, 1), section, "trim", "B")
    parts.arches(car, "body", side, FRONT, R, ARCH, y0=SILL)
    parts.arches(car, "body", side, REAR, R, ARCH, y0=SILL)
    parts.floor(car, "body", SILL + 0.03, 0.78, [NOSE + 0.02, FRONT - ARCH, FRONT + ARCH, REAR - ARCH, REAR + ARCH, TAIL - 0.02])
    parts.headliner(car, "body", roof, rail, HEAD, END)
    interior(car)
    if car.high:
        details(car, v, w, glass0, glass1, glass2)
    # door mirrors and roof rack
    for s in (-1, 1):
        x = s * 0.93
        car.box("body", (x - 0.075, 0.955, -0.80), (x + 0.075, 1.065, -0.72), "trim", 0.03, layer="extras", tilt=-8, turn=s * -10)
        car.box("body", (s * 0.82 - 0.05, 0.945, -0.785), (s * 0.82 + 0.05, 0.985, -0.735), "trim", 0.012, layer="extras", detail=True)
        car.box("body", (x - 0.064, 0.968, -0.722), (x + 0.064, 1.054, -0.716), "mirror", 0.02, layer="extras", detail=True, turn=s * -10)
    rack(car, v)
    for s in (-1, 1):
        for x in (0.542, 0.672):
            parts.headlamp(car, "body", s * x, 0.660, 0.054, v(nose, x, 0.66) - 0.036)
    if car.quality != "lod":
        for s in (-1, 1):
            for z in (FRONT, REAR):
                parts.wheel(car, (s * (0.830 - TYRE / 2), R, z), R, TYRE, 0.185, parts.steel_wheel(), "wheel_%d%s" % (z > 0, "LR"[s > 0]))
    car.flap("bonnet", "x+z", (-0.70, w(COWL), COWL), (0.70, w(COWL), COWL), (-0.70, w(NOSE), NOSE))
    car.flap("doorl", "-x", (-0.83, SILL, DOOR0), (-0.83, w(DOOR0), DOOR0), (-0.83, SILL, POST))
    car.flap("doorr", "+x", (0.83, SILL, DOOR0), (0.83, w(DOOR0), DOOR0), (0.83, SILL, POST))
    car.flap("trunk", "x+y", (-0.6, gate_top, END), (0.6, gate_top, END), (-0.6, gate_foot, TAIL))
    parts.photo_wheel(car, R, TYRE, 0.185, parts.steel_wheel())


def interior(car):
    how = dict(layer="interior", regions={"T": "I", "F": "S", "B": "S"}, uv="photo")
    if car.quality == "lod":
        return
    car.faces("body", [(-0.76, 0.36, -1.02), (0.76, 0.36, -1.02), (0.76, 0.36, 2.1), (-0.76, 0.36, 2.1)], [(0, 3, 2, 1)], "carpet", **how)
    car.box("body", (-0.76, 0.64, -1.06), (0.76, 0.90, -0.70), "dash", 0.05, skip="ULRF", **how)
    for x in (-0.36, 0.36):
        parts.seat(car, "body", x, -0.18, 0.40, 0.52)
    car.box("body", (-0.64, 0.42, 0.42), (0.64, 0.60, 0.92), "seat", 0.05, skip="UB", **how)
    car.box("body", (-0.64, 0.50, 0.90), (0.64, 1.02, 1.02), "seat", 0.05, tilt=12, skip="U", **how)
    car.box("body", (-0.68, 0.58, 1.06), (0.68, 0.64, 2.04), "carpet", 0.01, skip="ULRF", **how)
    parts.steering_wheel(car, "body", -0.36, 0.86, -0.62)
    if car.high:
        car.box(None, (-0.56, 0.88, -0.98), (-0.16, 0.95, -0.74), "dash", 0.03, "interior")
        car.box(None, (-0.05, 0.36, -0.75), (0.05, 0.50, 0.10), "dash", 0.03, "interior")
        for x in (-0.36, 0.36):
            for z in np.linspace(-0.38, 0.02, 6):
                car.box(None, (x - 0.20, 0.545, z), (x + 0.20, 0.553, z + 0.012), "carpet", 0.003, "interior")


def rack(car, v):
    """Two rails and four bars of varnished ash."""
    y = 1.50
    if car.quality == "lod":
        return
    for s in (-1, 1):
        car.tube([(s * 0.50, y - 0.045, 0.02), (s * 0.50, y, 0.08), (s * 0.50, y, 1.60), (s * 0.50, y - 0.045, 1.66)], 0.014, "chrome", "extras", actor="body", sides=4)
        for z in (0.10, 0.85, 1.58):
            car.box("body", (s * 0.50 - 0.012, 1.41, z - 0.015), (s * 0.50 + 0.012, y, z + 0.015), "silver", 0.004, "extras", detail=True)
    for z in (0.20, 0.62, 1.04, 1.46):
        car.box("body", (-0.50, y - 0.030, z - 0.022), (0.50, y - 0.006, z + 0.022), "wood", 0.006, "extras", skip="ULR")


def details(car, v, w, *glazing):
    """What only the photographs show."""
    # rubbing strips, belt line and sill
    for z0, z1 in ((FRONT + ARCH + 0.015, DOOR0 - 0.01), (DOOR0 + 0.012, POST - 0.012), (POST + 0.012, DOOR1 - 0.012)):
        car.strip("LR", [(z, 0.515) for z in np.linspace(z0, z1, 24)], side, 0.021, 0.012, "trim")
        car.strip("LR", [(z, 0.515) for z in np.linspace(z0 + 0.01, z1 - 0.01, 24)], side, 0.005, 0.0135, "chrome")
    car.strip("LR", [(z, w(z) - 0.028) for z in np.linspace(-0.9, 2.10, 90)], side, 0.005, 0.007, "chrome")
    for a, b in (("L", -1), ("R", 1)):
        for z in (POST - 0.13, DOOR1 - 0.14):
            car.panel(None, a, [(z - 0.095, 0.775, 0.012), (z + 0.055, 0.775, 0.012), (z + 0.055, 0.835, 0.012), (z - 0.095, 0.835, 0.012)], side, "dark", gap=0, off=0.0006, depth=0.001)
            car.box(None, (b * 0.861 - 0.012, 0.800, z - 0.085), (b * 0.861 + 0.012, 0.822, z + 0.045), "chrome", 0.008)
            car.lathe([(0.011, 0.0), (0.010, b * 0.006), (0, b * 0.006)], "chrome", (b * 0.857, 0.768, z + 0.075), n=20)
        car.panel(None, a, [(1.66, 0.70, 0.02), (1.84, 0.70, 0.02), (1.84, 0.86, 0.02), (1.66, 0.86, 0.02)], side, "body", gap=0, off=0.0022, depth=0.006)
        car.panel(None, a, [(-1.96, 0.62, 0.01), (-1.86, 0.62, 0.01), (-1.86, 0.66, 0.01), (-1.96, 0.66, 0.01)], side, "amberlens", gap=0, off=0.007, depth=0.01)
        # wheel arch lips
        for zc in (FRONT, REAR):
            t = np.radians(np.linspace(-11, 191, 60))
            car.tube(car.on(a, np.stack([zc + (ARCH + 0.004) * np.cos(t), R + (ARCH + 0.004) * np.sin(t)], 1), side, -0.002), 0.008, "body")
        for z0, z1 in ((HEAD, END),):
            z = np.linspace(z0, z1, 60)
            car.tube(car.on(a, np.stack([z, [v(roof, q) - 0.006 for q in z]], 1), side, 0.004), 0.007, "chrome")
    # front: grille between twin lamps
    grille = [(-0.46, 0.585, 0.02), (0.46, 0.585, 0.02), (0.46, 0.735, 0.02), (-0.46, 0.735, 0.02)]
    car.panel(None, "F", grille, lambda x, y: nose(x, y) - 0.004, "dark", gap=0, depth=0.01)
    car.ring("F", grille, nose, 0.007, "chrome", 0.006)
    for y in np.linspace(0.605, 0.715, 6):
        car.box(None, (-0.45, y - 0.004, v(nose, 0.2, y) - 0.016), (0.45, y + 0.004, v(nose, 0.2, y) + 0.01), "silver", 0.002)
    car.box(None, (-0.012, 0.59, v(nose, 0, 0.66) - 0.020), (0.012, 0.73, v(nose, 0, 0.66)), "silver", 0.004)
    car.lathe([(0.036, 0.0), (0.034, -0.012), (0.026, -0.016), (0, -0.016)], "badge", (0, 0.66, v(nose, 0, 0.66) - 0.018), "z")
    for s in (-1, 1):
        o = [(s * 0.475, 0.585, 0.015), (s * 0.735, 0.585, 0.015), (s * 0.735, 0.735, 0.015), (s * 0.475, 0.735, 0.015)]
        car.panel(None, "F", o, lambda x, y: nose(x, y) - 0.003, "trim", gap=0, depth=0.01)
        car.ring("F", o, nose, 0.006, "chrome", 0.006)
        for x in (0.542, 0.672):
            parts.round_lamp(car, s * x, 0.660, v(nose, x, 0.66) - 0.012, 0.056)
        car.panel(None, "F", [(s * 0.50, 0.425, 0.01), (s * 0.68, 0.425, 0.01), (s * 0.68, 0.475, 0.01), (s * 0.50, 0.475, 0.01)],
                  lambda x, y: nose(x, y) - 0.062, "amberlens", gap=0, depth=0.02, layer="bumpers")
    car.panel(None, "F", [(-0.42, 0.275, 0.02), (0.42, 0.275, 0.02), (0.42, 0.375, 0.02), (-0.42, 0.375, 0.02)], nose, "dark", gap=0, off=0.002, depth=0.004)
    for y in np.linspace(0.29, 0.36, 5):
        car.box(None, (-0.41, y - 0.003, v(nose, 0.2, y) - 0.008), (0.41, y + 0.003, v(nose, 0.2, y)), "trim", 0.001)
    parts.plate(car, "F", 0, 0.468, lambda x, y: nose(x, y) - 0.060, "LVE 4127", layer="bumpers")
    # rear: plate, handle, badge, exhaust
    parts.plate(car, "B", 0, 0.665, tail, "LVE 4127")
    car.box(None, (-0.30, 0.755, v(tail, 0, 0.77) - 0.01), (0.30, 0.790, v(tail, 0, 0.77) + 0.028), "trim", 0.012)
    car.lathe([(0.013, 0), (0.012, 0.010), (0, 0.010)], "chrome", (0, 0.845, v(tail, 0, 0.845)), "z", 24)
    car.text("Viator 1.8", "B", 0.46, 0.862, 0.052, tail, "badge", 0.003)
    car.tube([(0.42, 0.27, 1.9), (0.42, 0.265, 2.28)], 0.024, "steel")
    car.lathe([(0.021, 0), (0.021, -0.05), (0, -0.05)], "dark", (0.42, 0.265, 2.281), "z", 24)
    # wipers
    for x0, x1 in ((-0.50, 0.02), (0.06, 0.55)):
        p = [(x0, COWL + 0.0), (x0 + 0.1, COWL + 0.015), (x1, COWL + 0.045)]
        car.tube(car.on("T", p, screen, 0.014), 0.006, "trim")
    car.tube([(0.07, 1.20, 2.075), (0.42, 1.06, 2.150)], 0.006, "trim")
    # bonnet: washer jets and a stiffening fold
    for s in (-1, 1):
        car.strip("T", [(s * x, z) for x, z in zip(np.linspace(0.50, 0.58, 60), np.linspace(-2.12, -1.10, 60))], deck, 0.012, 0.007, "body")
        car.box(None, (s * 0.25 - 0.012, v(deck, 0.25, -1.2), -1.21), (s * 0.25 + 0.012, v(deck, 0.25, -1.2) + 0.012, -1.185), "trim", 0.004)
        for x in (0.22, 0.44):
            car.strip("T", [(s * x, z) for z in np.linspace(-0.22, 1.82, 60)], top, 0.012, 0.006, "body")
