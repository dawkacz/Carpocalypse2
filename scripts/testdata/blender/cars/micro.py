"""MICRO: a tiny rear-engined runabout of the seventies, sunflower yellow,
with louvres over the engine and a suitcase's worth of boot in front."""
import numpy as np

import parts
from kit import Region, curve, line, mirrored
from parts import arch_cut

NAME = "micro"
PORTRAIT = (-3.4, 1.7, -4.1), (0.0, 0.56, 0.0)
MENU = (-3.8, 1.4, -4.7), (0.0, 0.58, 0.0)
FRONT, REAR = -0.98, 0.90
R, TYRE = 0.258, 0.145
ARCH = 0.312
SILL, NOSE, TAIL = 0.215, -1.44, 1.46
COWL, HEAD, END = -0.66, -0.17, 0.93

PAINTS = {**parts.PAINTS, "body": (0xE9B21C, "paint"), "seat": (0x3A2A20, "leather"), "carpet": (0x2B2A28, "cloth"), "dash": (0x1E1D1C, "plastic"),
          "panel": (0xE9B21C, "matt"), "lampglass": (0xEEF2F4, "lens"), "amberlens": (0xEE8410, "lens"), "badge": (0xC9CCD0, "chrome")}

GRID = {"z": [-1.25, -0.98, -0.72, -0.45, -0.17, 0.10, 0.36, 0.62, 0.90, 1.15, 1.32], "y": [0.42, 0.60, 1.05], "x": [-0.46, -0.28, 0.0, 0.28, 0.46]}

waist = curve((-1.44, 0.640), (-1.2, 0.735), (-0.66, 0.805), (0.0, 0.825), (0.9, 0.835), (1.25, 0.815), (1.46, 0.775))
width = curve((-1.44, 0.560), (-1.28, 0.625), (-0.95, 0.655), (-0.4, 0.665), (0.7, 0.665), (1.15, 0.650), (1.46, 0.585))
bulge = curve((0.0, -0.045), (0.12, 0.0), (0.40, 0.022), (0.70, 0.026), (0.88, 0.022), (1.0, 0.0))
roof = curve((-0.17, 1.275), (0.15, 1.303), (0.6, 1.295), (0.93, 1.255))
LEAN = 0.30
BOW = 0.055                       # how far the screens bow out in the middle
BX = 0.60


def side(z, y):
    z, y = np.asarray(z, float), np.asarray(y, float)
    w, h = width(z), waist(z)
    return np.where(y <= h + 1e-6, w + bulge((y - SILL) / (h - SILL)), w - 0.010 - LEAN * (y - h))


def rail(z):
    return side(z, roof(z))


def deck(x, z):
    """The boot lid in front and the engine lid behind the cabin."""
    e = np.clip(1 - (width(z) - np.abs(x)) / 0.07, 0, 1)
    crown = curve((-1.50, 0.0), (-1.30, 0.045), (-0.66, 0.040), (0.9, 0.03), (1.46, 0.0))(z)
    return waist(z) + 0.022 * (1 - e * e) * np.clip((z + 1.50) / 0.10, 0, 1) + crown * (1 - np.clip(np.abs(x) / width(z), 0, 1) ** 2.2)


def nose(x, y):
    back = curve((SILL, 0.03), (0.36, 0.09), (0.52, 0.085), (0.645, 0.03))(y)
    return NOSE - back * (1 - np.clip(np.abs(x) / side(np.full_like(y, NOSE), y), 0, 1) ** 3)


def half_width(y):
    """The rear end's half width: the body, then the leaning cabin."""
    y = np.asarray(y, float)
    h = float(waist(TAIL))
    return np.where(y > h, width(TAIL) - 0.010 - LEAN * (y - h) + 0.05 * np.clip((y - h) / 0.1, 0, 1), side(np.full_like(y, TAIL), np.minimum(y, h)))


def tail(x, y):
    """The upright rear: the engine lid and lamps below the sloping window."""
    y = np.asarray(y, float)
    back = curve((SILL, 0.02), (0.36, 0.06), (0.60, 0.05), (0.775, 0.0))(np.minimum(y, 0.775))
    return TAIL + back * (1 - np.clip(np.abs(x) / side(np.full_like(y, TAIL), np.minimum(y, 0.775)), 0, 1) ** 3)


def top(x, z):
    e = np.clip(1 - (rail(z) - np.abs(x)) / 0.07, 0, 1)
    start = HEAD - BOW * (1 - np.clip(np.abs(x) / BX, 0, 1) ** 2)
    ends = np.clip(np.minimum(z - start, END + 0.04 - z) / 0.20, 0, 1)
    return roof(z) + (0.024 * (1 - e * e) + 0.028 * (1 - np.clip(np.abs(x) / 0.5, 0, 1) ** 2)) * (1 - (1 - ends) ** 2)


def screen(x, z):
    e = np.clip(np.abs(x) / BX, 0, 1)
    return np.interp(z + BOW * (1 - e * e), (COWL, HEAD), (float(waist(COWL)), float(roof(HEAD))))


REAR_FOOT = 1.24                  # where the rear window meets the engine lid


def back_screen(x, z):
    e = np.clip(np.abs(x) / BX, 0, 1)
    return np.interp(z - 0.04 * (1 - e * e), (END, REAR_FOOT), (float(roof(END)), float(waist(REAR_FOOT))))


def regions():
    b = ("body", "bumpers")
    return {
        "L": Region("L", -1.58, 1.60, 0.18, 1.33, b, gain=1.28, dust=0.55),
        "T": Region("T", 0.0, 0.72, -1.60, 1.62, b, half=True, scale=0.90, turn=True),
        "F": Region("F", -0.72, 0.72, 0.18, 0.84, b, gain=1.30, dust=0.5),
        "B": Region("B", -0.72, 0.72, 0.18, 1.33, b, gain=1.30, dust=0.65),
        "I": Region("T", 0.0, 0.60, -0.72, 1.20, ("interior",), half=True, scale=0.42, gain=1.1, turn=True),
        "S": Region("F", -0.60, 0.60, 0.26, 1.10, ("interior",), scale=0.42, gain=1.1),
        **parts.wheel_regions(R, TYRE, 0.95)}


DOOR0, DOOR1 = -0.60, 0.36


def build(car):
    v = lambda f, *a: float(f(*[np.array([q]) for q in a])[0])
    w = lambda z: v(waist, z)
    cut = dict(gap=0.0040)
    waistline = [(z, w(z)) for z in np.linspace(-1.44, 1.46, 60)]
    front_arch, rear_arch = arch_cut(FRONT, R, ARCH, SILL), arch_cut(REAR, R, ARCH, SILL)
    rail_ = lambda z: v(roof, z) - 0.028
    # -- sides -------------------------------------------------------------
    car.side("body", [(NOSE, SILL), car.follow(waist, NOSE, COWL, swap=True), (DOOR0, w(DOOR0)), (DOOR0, SILL + 0.045), (DOOR0, SILL), front_arch], side, "body", gap=0)
    car.side("body", [(COWL, w(COWL)), car.follow(roof, HEAD, DOOR1, swap=True), (DOOR1, rail_(DOOR1)), (HEAD + 0.10, rail_(HEAD + 0.10)),
                      (DOOR0 + 0.02, w(DOOR0) + 0.02), (DOOR0, w(DOOR0))], side, "body", gap=0)
    glass0 = [(DOOR0 + 0.11, w(-0.5) + 0.025, 0.02), (HEAD + 0.145, rail_(-0.05) - 0.030, 0.03), (DOOR1 - 0.045, rail_(0.3) - 0.030, 0.03), (DOOR1 - 0.045, w(0.3) + 0.025, 0.03)]
    glass1 = [(DOOR1 + 0.055, w(0.4) + 0.030, 0.04), (DOOR1 + 0.055, rail_(0.4) - 0.022, 0.04), (END - 0.075, rail_(0.8) - 0.022, 0.06), (REAR_FOOT - 0.20, w(1.0) + 0.030, 0.05)]
    for s in "lr":
        view = s.upper()
        car.panel("door" + s, view, [(DOOR0, SILL + 0.045), (DOOR0, w(DOOR0)), (DOOR0 + 0.02, w(DOOR0) + 0.02), (HEAD + 0.10, rail_(HEAD + 0.10), 0.03),
                                     (DOOR1, rail_(DOOR1)), (DOOR1, SILL + 0.045)], side, "body", holes=[glass0], features=[waistline], **cut)
        car.panel("door" + s, view, glass0, side, "glass", off=-0.010, material="WINDOW", layer="glass", gap=0, depth=0)
        car.panel("win" + s, view, glass1, side, "glass", off=-0.010, material="WINDOW", layer="glass", gap=0, depth=0)
    car.side("body", [(DOOR0, SILL), (DOOR0, SILL + 0.045), (DOOR1, SILL + 0.045), (DOOR1, SILL)], side, "body", gap=0)
    car.side("body", [(DOOR1, SILL), (DOOR1, SILL + 0.045), (DOOR1, w(DOOR1)), (DOOR1, rail_(DOOR1)), car.follow(roof, DOOR1, END, swap=True), (REAR_FOOT, w(REAR_FOOT)),
                      car.follow(waist, REAR_FOOT, TAIL, swap=True), (TAIL, SILL), rear_arch], side, "body", holes=[glass1], features=[waistline], gap=0)
    for g in (glass0, glass1):
        car.ring("LR", g, side, 0.008, "rubber", -0.002)
        car.ring("LR", [(a, b + (0.011 if i in (1, 2) else -0.011), 0.03) for i, (a, b, *_) in enumerate(g)], side, 0.0035, "chrome", 0.004)
    # -- front boot lid, wing tops --------------------------------------------
    xs = [0.0, 0.28, 0.46] if not car.high else np.linspace(0, 0.46, 26)
    lip = line(*[(x, v(nose, x, 0.640)) for x in xs])
    back = lambda x: COWL - BOW * (1 - min(1, x / BX) ** 2)
    foot = line(*[(x, back(x) - 0.035) for x in xs])
    car.panel("bonnet", "T", mirrored([lip, *reversed(foot[1])]), deck, "body", **cut)
    for s in (-1, 1):
        o = [(s * 0.46, v(nose, 0.46, 0.640)), (s * v(width, NOSE), NOSE), line(*[(s * x, z) for x, z in car.follow(width, NOSE, COWL)[1]]), (s * 0.46, back(0.46) - 0.035)]
        car.panel("body", "T", o, deck, "body", gap=0)
    car.panel("body", "T", mirrored([foot, (v(width, COWL), COWL), *reversed([(x, back(x)) for x in xs])]), lambda x, z: deck(x, z) - 0.010, "trim", gap=0)
    # -- windscreen --------------------------------------------------------------
    g = lambda z: v(rail, HEAD) + (HEAD - z) / (HEAD - COWL) * (v(width, COWL) - v(rail, HEAD))
    bow = lambda x, z: z - BOW * (1 - min(1, x / BX) ** 2)
    outer = mirrored([line(*[(x, bow(x, COWL)) for x in xs]), (g(COWL), COWL), (g(HEAD), HEAD), line(*[(x, bow(x, HEAD)) for x in reversed(list(xs))])])
    pane = mirrored([line(*[(x, bow(x, COWL + 0.030)) for x in xs]), (g(COWL) - 0.060, COWL + 0.030, 0.03), (g(HEAD) - 0.050, HEAD - 0.040, 0.05),
                     line(*[(x, bow(x, HEAD - 0.040)) for x in reversed(list(xs)) if x < 0.42])])
    car.panel("body", "T", outer, screen, "body", holes=[pane], gap=0)
    car.panel("winf", "T", pane, screen, "glass", off=-0.007, material="WINDOW", layer="glass", gap=0, depth=0)
    car.ring("T", pane, screen, 0.010, "rubber")
    # -- roof, rear window, engine deck -----------------------------------------
    rbow = lambda x, z: z + 0.04 * (1 - min(1, x / BX) ** 2)
    car.panel("body", "T", mirrored([line(*[(x, bow(x, HEAD)) for x in xs]), car.follow(rail, HEAD, END), line(*[(x, rbow(x, END)) for x in reversed(list(xs))])]), top, "body", gap=0)
    h = lambda z: v(rail, END) + (z - END) / (REAR_FOOT - END) * (v(width, REAR_FOOT) - v(rail, END))
    outer = mirrored([line(*[(x, rbow(x, END)) for x in xs]), (h(END), END), (h(REAR_FOOT), REAR_FOOT), line(*[(x, rbow(x, REAR_FOOT)) for x in reversed(list(xs))])])
    pane = mirrored([line(*[(x, rbow(x, END + 0.045)) for x in xs if x < 0.42]), (h(END) - 0.06, END + 0.045, 0.05), (h(REAR_FOOT) - 0.10, REAR_FOOT - 0.045, 0.05),
                     line(*[(x, rbow(x, REAR_FOOT - 0.045)) for x in reversed(list(xs)) if x < 0.42])])
    car.panel("body", "T", outer, back_screen, "body", holes=[pane], gap=0)
    car.panel("winb", "T", pane, back_screen, "glass", off=-0.007, material="WINDOW", layer="glass", gap=0, depth=0)
    car.ring("T", pane, back_screen, 0.010, "rubber")
    # The engine lid opens from the ledge down to the bumper; it is the "trunk".
    hem = lambda x: v(tail, x, 0.775)
    car.panel("body", "T", mirrored([line(*[(x, rbow(x, REAR_FOOT)) for x in xs]), (v(width, REAR_FOOT), REAR_FOOT), car.follow(width, REAR_FOOT, TAIL),
                                     line(*[(x, hem(x)) for x in reversed(list(xs))])]), deck, "body", gap=0)
    # -- front and rear ends -------------------------------------------------------
    edge = lambda y: v(side, NOSE, y)
    car.panel("body", "F", mirrored([(0, SILL + 0.02), (edge(SILL + 0.02), SILL + 0.02), (edge(0.42), 0.42), (edge(0.60), 0.60), (edge(0.640), 0.640), line(*[(x, v(deck, x, v(nose, x, 0.640))) for x in reversed(list(xs))])]), nose, "body", gap=0)
    e = lambda y: v(side, TAIL, y)
    lid = mirrored([(0, 0.400), (0.40, 0.400, 0.04), (0.43, 0.755, 0.04), (0, 0.755)])
    car.panel("trunk", "B", lid, tail, "body", **cut)
    lamp = (0.455, 0.555, 0.500, 0.735)
    car.tail_box = lamp
    glow = lambda s: [(s * lamp[0], lamp[2], 0.02), (s * lamp[1], lamp[2], 0.02), (s * lamp[1], lamp[3], 0.02), (s * lamp[0], lamp[3], 0.02)]
    for s in (-1, 1):
        o = [(0, SILL + 0.03), (s * e(SILL + 0.03), SILL + 0.03), (s * e(0.42), 0.42), (s * e(0.60), 0.60), (s * e(0.775), 0.775), line(*[(s * x, v(deck, x, hem(x))) for x in reversed(list(xs))]), (0, 0.755), (s * 0.43, 0.755), (s * 0.40, 0.400),
             (0, 0.400)]
        car.panel("body", "B", o, tail, "body", holes=[] if car.quality == "lod" else [glow(s)], gap=0)
        if car.quality == "low":
            car.panel("body", "B", glow(s), tail, "tailred", material="TAIL", gap=0)
        elif car.high:
            car.panel(None, "B", glow(s), lambda x, y: tail(x, y) - 0.02, "trim", gap=0)
            for paint, y0, y1 in (("amberlens", 0.665, 0.730), ("brakered", 0.560, 0.660), ("backwhite", 0.505, 0.555)):
                car.panel(None, "B", [(s * 0.461, y0, 0.008), (s * 0.549, y0, 0.008), (s * 0.549, y1, 0.008), (s * 0.461, y1, 0.008)], tail, paint, gap=0, off=0.012, depth=0.02)
            car.ring("B", glow(s), tail, 0.006, "chrome", 0.004)
    # -- bumpers: slim chrome blades ------------------------------------------------
    section = [(-0.012, 0.355), (0.026, 0.362), (0.036, 0.392), (0.026, 0.424), (-0.012, 0.430)]
    if car.quality == "lod":
        section = section[::2]
    plan = lambda f, z, s: [(0, f(0.0) + s * 0.022), (0.28, f(0.28) + s * 0.022), (0.46, f(0.46) + s * 0.022), (0.600, z + s * 0.0), (0.665, z - s * 0.10), (0.685, z - s * 0.17)]
    parts.bumper(car, "fbmp", plan(lambda x: v(nose, x, 0.40), NOSE, -1), section, "chrome", "F")
    parts.bumper(car, "rbmp", plan(lambda x: v(tail, x, 0.40), TAIL, 1), section, "chrome", "B")
    parts.arches(car, "body", side, FRONT, R, ARCH, deep=0.24, y0=SILL)
    parts.arches(car, "body", side, REAR, R, ARCH, deep=0.24, y0=SILL)
    parts.floor(car, "body", SILL + 0.03, 0.62, [NOSE + 0.03, FRONT - ARCH, FRONT + ARCH, REAR - ARCH, REAR + ARCH, TAIL - 0.03])
    parts.headliner(car, "body", roof, rail, HEAD, END)
    interior(car)
    if car.high:
        details(car, v, w)
    for s in (-1, 1):
        x = s * 0.735
        car.box("body", (x - 0.055, 0.845, -0.52), (x + 0.055, 0.925, -0.475), "chrome", 0.022, layer="extras", turn=s * -10)
        car.box("body", (s * 0.67 - 0.03, 0.830, -0.505), (s * 0.67 + 0.03, 0.852, -0.480), "chrome", 0.008, layer="extras", detail=True)
    for s in (-1, 1):
        parts.headlamp(car, "body", s * 0.415, 0.545, 0.075, float(nose(np.array([0.415]), np.array([0.545]))[0]) - 0.046)
    if car.quality != "lod":
        for s in (-1, 1):
            for z in (FRONT, REAR):
                parts.wheel(car, (s * (0.655 - TYRE / 2), R, z), R, TYRE, 0.158, parts.steel_wheel("chrome", "white", 8), "wheel_%d%s" % (z > 0, "LR"[s > 0]))
    car.flap("bonnet", "x+z", (-0.46, w(COWL), COWL), (0.46, w(COWL), COWL), (-0.46, w(NOSE), NOSE))
    car.flap("doorl", "-x", (-0.67, SILL, DOOR0), (-0.67, w(DOOR0), DOOR0), (-0.67, SILL, DOOR1))
    car.flap("doorr", "+x", (0.67, SILL, DOOR0), (0.67, w(DOOR0), DOOR0), (0.67, SILL, DOOR1))
    car.flap("trunk", "x+y", (-0.43, 0.755, TAIL), (0.43, 0.755, TAIL), (-0.40, 0.40, TAIL))
    parts.photo_wheel(car, R, TYRE, 0.158, parts.steel_wheel("chrome", "white", 8))


def interior(car):
    how = dict(layer="interior", regions={"T": "I", "F": "S", "B": "S"}, uv="photo")
    if car.quality == "lod":
        return
    car.faces("body", [(-0.60, 0.32, -0.70), (0.60, 0.32, -0.70), (0.60, 0.32, 1.15), (-0.60, 0.32, 1.15)], [(0, 3, 2, 1)], "carpet", **how)
    car.box("body", (-0.60, 0.60, -0.70), (0.60, 0.785, -0.50), "dash", 0.04, skip="ULRF", **how)
    for x in (-0.28, 0.28):
        parts.seat(car, "body", x, -0.02, 0.33, 0.44, back=0.52, head=False, depth=0.44)
    car.box("body", (-0.52, 0.40, 0.45), (0.52, 0.54, 0.80), "seat", 0.04, skip="UB", **how)
    car.box("body", (-0.52, 0.48, 0.80), (0.52, 0.88, 0.88), "seat", 0.04, tilt=14, skip="U", **how)
    parts.steering_wheel(car, "body", -0.28, 0.76, -0.40, 0.18)
    if car.high:
        for x in (-0.28, 0.28):
            for z in np.linspace(-0.20, 0.14, 6):
                car.box(None, (x - 0.17, 0.478, z), (x + 0.17, 0.485, z + 0.008), "dark", 0.002, "interior")


def details(car, v, w):
    for a, b in (("L", -1), ("R", 1)):
        x = v(side, 0.24, 0.735)
        car.panel(None, a, [(0.17, 0.708, 0.012), (0.31, 0.708, 0.012), (0.31, 0.762, 0.012), (0.17, 0.762, 0.012)], side, "dark", gap=0, off=0.0006, depth=0.001)
        car.box(None, (b * (x + 0.012) - 0.008, 0.728, 0.18), (b * (x + 0.012) + 0.008, 0.745, 0.30), "chrome", 0.006)
        car.panel(None, a, [(-1.33, 0.52, 0.02), (-1.26, 0.52, 0.02), (-1.26, 0.56, 0.02), (-1.33, 0.56, 0.02)], side, "amberlens", gap=0, off=0.008, depth=0.012)
        for zc in (FRONT, REAR):
            t = np.radians(np.linspace(-8, 188, 60))
            car.tube(car.on(a, np.stack([zc + (ARCH + 0.004) * np.cos(t), R + (ARCH + 0.004) * np.sin(t)], 1), side, -0.001), 0.007, "body")
        # a pressed line below the windows and louvres in the rear quarter
        for k in range(6):
            z = 0.98 + 0.045 * k
            car.panel(None, a, [(z, 0.655, 0.006), (z + 0.020, 0.655, 0.006), (z + 0.020, 0.755, 0.006), (z, 0.755, 0.006)], side, "dark", gap=0, off=0.0008, depth=0.001)
            car.box(None, (b * (v(side, z, 0.7) + 0.004) - 0.006, 0.655, z - 0.008), (b * (v(side, z, 0.7) + 0.004) + 0.006, 0.755, z + 0.004), "body", 0.003)
        z = np.linspace(HEAD, END, 50)
        car.tube(car.on(a, np.stack([z, [v(roof, q) - 0.004 for q in z]], 1), side, 0.003), 0.006, "chrome")
    car.strip("LR", [(z, 0.60) for z in np.linspace(FRONT + ARCH - 0.06, REAR - ARCH + 0.06, 70)], side, 0.006, 0.006, "chrome")
    car.strip("LR", [(z, 0.268) for z in np.linspace(FRONT + ARCH + 0.02, REAR - ARCH - 0.02, 70)], side, 0.012, 0.006, "chrome")
    # front: two round lamps, a small badge and a horn slot
    for s in (-1, 1):
        parts.round_lamp(car, s * 0.415, 0.545, v(nose, 0.415, 0.545) - 0.022, 0.078)
        car.lathe([(0.030, 0.0), (0.030, -0.012), (0.022, -0.020), (0, -0.022)], "amberlens", (s * 0.415, 0.440 - 0.0, v(nose, 0.415, 0.44) - 0.002), "z", 32)
        car.strip("T", [(s * x, z) for x, z in zip(np.linspace(0.16, 0.24, 50), np.linspace(-1.36, -0.80, 50))], deck, 0.010, 0.006, "body")
    car.lathe([(0.034, 0.0), (0.032, -0.010), (0.024, -0.014), (0, -0.014)], "badge", (0, 0.545, v(nose, 0, 0.545)), "z")
    car.box(None, (-0.20, 0.541, v(nose, 0.1, 0.545) - 0.010), (0.20, 0.549, v(nose, 0.1, 0.545) + 0.01), "chrome", 0.003)
    parts.plate(car, "F", 0, 0.300, lambda x, y: nose(x, y) - 0.005, "MJ 0650", w=0.40, h=0.095, size=0.078)
    # rear: louvred engine lid, plate, twin badges, exhaust
    for k in range(9):
        y = 0.660 + 0.0095 * k
        car.box(None, (-0.30, y, v(tail, 0.15, y) - 0.012), (0.30, y + 0.0045, v(tail, 0.15, y) + 0.006), "trim", 0.002)
    parts.plate(car, "B", 0, 0.545, tail, "MJ 0650", w=0.40, h=0.095, size=0.078)
    car.box(None, (-0.10, 0.606, v(tail, 0, 0.61) - 0.01), (0.10, 0.626, v(tail, 0, 0.61) + 0.025), "chrome", 0.008)
    car.text("Kropka 650", "B", 0.27, 0.445, 0.040, tail, "badge", 0.003)
    car.tube([(-0.30, 0.25, 1.30), (-0.30, 0.245, 1.55)], 0.020, "steel")
    car.lathe([(0.017, 0), (0.017, -0.05), (0, -0.05)], "dark", (-0.30, 0.245, 1.551), "z", 24)
    for x0, x1 in ((-0.42, 0.02), (0.06, 0.46)):
        car.tube(car.on("T", [(x0, COWL + 0.0), (x0 + 0.08, COWL + 0.012), (x1, COWL + 0.040)], screen, 0.012), 0.005, "trim")
    for k in range(12):                          # engine deck louvres
        car.box(None, (-0.34, v(deck, 0.1, 1.40) + 0.001, 1.322 + 0.011 * k), (0.34, v(deck, 0.1, 1.40) + 0.008, 1.327 + 0.011 * k), "trim", 0.002)
