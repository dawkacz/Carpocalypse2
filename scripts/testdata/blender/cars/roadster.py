"""ROADSTER: a small open two-seater of the sixties in midnight blue, with
wire wheels, tan leather and a suitcase strapped to its boot."""
import math

import numpy as np

import parts
from kit import Region, curve, line, mirrored
from parts import arch_cut

NAME = "roadster"
PORTRAIT = (-4.7, 2.2, -5.6), (0.0, 0.46, 0.0)
MENU = (-4.5, 1.8, -5.4), (0.0, 0.50, 0.0)
FRONT, REAR = -1.18, 1.12
R, TYRE = 0.302, 0.165
ARCH = 0.340
SILL, NOSE, TAIL = 0.195, -1.94, 1.90
DOOR0, DOOR1 = -0.36, 0.50
COWL, BACK = -0.50, 0.66                  # the bonnet's rear edge, the rear end of the cockpit
OPEN = 0.555                              # the cockpit's half width
BONNET, BOOT = 0.43, 0.40                 # half widths of the lids

PAINTS = {**parts.PAINTS, "body": (0x1B3A6B, "paint"), "seat": (0xA8683A, "leather"), "carpet": (0x2A2320, "cloth"), "dash": (0x5A3620, "wood"),
          "hood": (0x17171A, "cloth", {"grain": 0.10}), "piping": (0xE8DFCB, "leather"), "case": (0x8A4F28, "leather"), "strap": (0x3A2417, "leather"),
          "brass": (0xC79A45, "satin"), "wood": (0x8A5226, "wood"), "dial": (0x101012, "plastic"), "lampglass": (0xEEF2F4, "lens"),
          "amberlens": (0xEE8410, "lens"), "badge": (0xC9CCD0, "chrome")}

GRID = {"z": [-1.75, -1.52, -1.30, -1.06, -0.80, -0.50, -0.20, 0.10, 0.50, 0.80, 1.00, 1.28, 1.52, 1.74], "y": [0.32, 0.46, 0.60], "x": [-0.55, -0.43, -0.22, 0.0, 0.22, 0.43, 0.55]}

waist = curve((-1.94, 0.590), (-1.80, 0.650), (-1.50, 0.715), (-1.18, 0.735), (-0.70, 0.725), (0.0, 0.690), (0.45, 0.700), (0.90, 0.750), (1.20, 0.755), (1.60, 0.705), (1.90, 0.620))
width = curve((-1.94, 0.560), (-1.80, 0.650), (-1.55, 0.710), (-1.18, 0.735), (-0.40, 0.720), (0.30, 0.722), (0.85, 0.752), (1.20, 0.758), (1.60, 0.715), (1.80, 0.650), (1.90, 0.560))
bulge = curve((0.0, -0.060), (0.15, -0.012), (0.45, 0.0), (0.75, -0.006), (1.0, -0.030))


def side(z, y):
    z, y = np.asarray(z, float), np.asarray(y, float)
    return width(z) + bulge((y - SILL) / (waist(z) - SILL))


def edge(z):
    """Half width of the deck: where the sides end."""
    return width(z) - 0.030


def deck(x, z):
    """Everything seen from above: wing ridges with the lids between them."""
    x = np.abs(x)
    e = np.clip(1 - (edge(z) - x) / 0.11, 0, 1)
    ridge = 0.028 * (1 - e * e)
    sink = curve((-1.94, 0.0), (-1.70, 0.020), (-1.2, 0.045), (-0.5, 0.010), (0.6, 0.0), (1.1, 0.040), (1.6, 0.020), (1.9, 0.0))(z)
    s = np.clip((edge(z) - 0.10 - x) / 0.16, 0, 1)
    crown = curve((-1.94, 0.0), (-1.7, 0.030), (-1.2, 0.055), (-0.5, 0.050), (0.6, 0.02), (1.2, 0.045), (1.9, 0.0))(z)
    fade = np.clip(np.minimum(z - NOSE + 0.12, TAIL + 0.08 - z) / 0.16, 0, 1)
    return waist(z) + (ridge - sink * s * s * (3 - 2 * s)) * fade + crown * (1 - np.clip(x / 0.46, 0, 1) ** 2) * fade


def nose(x, y):
    back = curve((SILL, 0.10), (0.30, 0.03), (0.46, 0.0), (0.60, 0.03))(y)
    z = NOSE + back
    return z - 0.115 * (1 - np.clip(np.abs(x) / side(np.full_like(np.asarray(y, float), NOSE), y), 0, 1) ** 2.6)


def tail(x, y):
    back = curve((SILL, 0.08), (0.34, 0.02), (0.50, 0.0), (0.62, 0.015))(y)
    return TAIL - back + 0.085 * (1 - np.clip(np.abs(x) / side(np.full_like(np.asarray(y, float), TAIL), y), 0, 1) ** 2.6)


def shield(x, y):
    """The windscreen, bowed and leaning back."""
    return -0.42 + 0.50 * (y - 0.72) - 0.055 * (1 - np.clip(np.abs(x) / 0.6, 0, 1) ** 2)


def regions():
    b = ("body", "bumpers")
    return {
        "L": Region("L", -2.10, 2.04, 0.17, 0.80, b, gain=1.30, dust=0.45),
        "T": Region("T", 0.0, 0.79, -2.12, 2.06, b, half=True, scale=0.92, turn=True),
        "F": Region("F", -0.76, 0.76, 0.17, 0.76, b, gain=1.32, dust=0.4),
        "B": Region("B", -0.76, 0.76, 0.17, 0.80, b, gain=1.32, dust=0.5),
        "I": Region("T", -0.60, 0.60, -0.46, 0.72, ("interior",), scale=0.80, gain=1.1),
        "S": Region("F", -0.60, 0.60, 0.24, 0.92, ("interior",), scale=0.55, gain=1.2),
        "D": Region("B", -0.60, 0.60, 0.42, 0.76, ("dash",), scale=0.75, gain=1.15),
        "CT": Region("T", 0.0, 0.30, 1.06, 1.58, ("load",), half=True, scale=0.7, turn=True),
        "CB": Region("B", -0.30, 0.30, 0.76, 1.00, ("load",), scale=0.7, gain=1.25),
        "CL": Region("L", 1.06, 1.58, 0.76, 1.00, ("load",), scale=0.7, gain=1.25),
        **parts.wheel_regions(R, TYRE, 1.0)}


def build(car):
    v = lambda f, *a: float(f(*[np.array([q], float) for q in a])[0])
    w = lambda z: v(waist, z)
    cut = dict(gap=0.0036)
    front_arch, rear_arch = arch_cut(FRONT, R, ARCH, SILL), arch_cut(REAR, R, ARCH, SILL)
    foot = SILL + 0.075
    # -- sides ---------------------------------------------------------------
    car.side("body", [(NOSE, SILL), car.follow(waist, NOSE, DOOR0, swap=True), (DOOR0, foot), (DOOR0, SILL), front_arch], side, "body", gap=0)
    car.side("body", [(DOOR0, SILL), (DOOR0, foot), (DOOR1, foot), (DOOR1, SILL)], side, "body", gap=0)
    car.side("body", [(DOOR1, SILL), (DOOR1, foot), car.follow(waist, DOOR1, TAIL, swap=True), (TAIL, SILL), rear_arch], side, "body", gap=0)
    for s, m in (("l", -1), ("r", 1)):
        car.panel("door" + s, s.upper(), [(DOOR0, foot), car.follow(waist, DOOR0, DOOR1, swap=True), (DOOR1, foot)], side, "body", **cut)
    # -- top: lids, wings and the rim of the cockpit --------------------------------
    xs = [0.0, 0.22, BONNET] if not car.high else np.linspace(0, BONNET, 24)
    ys = [0.0, 0.20, BOOT] if not car.high else np.linspace(0, BOOT, 24)
    lip = lambda x: v(nose, x, 0.59)
    hem = lambda x: v(tail, x, 0.62)
    back = lambda x: COWL - 0.055 * (1 - (x / 0.6) ** 2)
    rim = lambda x: -0.40 - 0.055 * (1 - (x / 0.6) ** 2)
    car.panel("bonnet", "T", mirrored([line(*[(x, lip(x) + 0.03) for x in xs]), line(*[(x, back(x)) for x in reversed(list(xs))])]), deck, "body", **cut)
    outer = lambda f, z0, z1, m: line(*[(m * x, z) for x, z in car.follow(f, z0, z1)[1]])
    nx = [x for x in (list(np.linspace(0, v(edge, NOSE), 30)) if car.high else [0.0, 0.22, BONNET, v(edge, NOSE)])]
    car.panel("body", "T", mirrored([line(*[(x, lip(x)) for x in nx]), (nx[-1], lip(nx[-1]) + 0.001), (BONNET, lip(BONNET) + 0.03), line(*[(x, lip(x) + 0.03) for x in reversed(list(xs))])]), deck, "body", gap=0)
    for m in (-1, 1):
        car.panel("body", "T", [(m * BONNET, lip(BONNET) + 0.03), outer(edge, NOSE, COWL, m), (m * BONNET, back(BONNET))], deck, "body", gap=0)
        car.panel("body", "T", [(m * OPEN, rim(OPEN)), (m * v(edge, COWL), COWL), (m * v(edge, DOOR0), DOOR0), (m * OPEN, DOOR0)], deck, "body", gap=0)
        car.panel("door" + "lr"[m > 0], "T", [(m * OPEN, DOOR0), outer(edge, DOOR0, DOOR1, m), (m * OPEN, DOOR1)], deck, "body", **cut)
        car.panel("body", "T", [(m * OPEN, DOOR1), outer(edge, DOOR1, 0.98, m), (m * BOOT, 0.98), (m * OPEN, BACK)], deck, "body", gap=0)
        car.panel("body", "T", [(m * BOOT, 0.98), outer(edge, 0.98, TAIL, m), (m * BOOT, hem(BOOT) - 0.03)], deck, "body", gap=0)
    car.panel("body", "T", mirrored([line(*[(x, back(x)) for x in xs]), (v(edge, COWL), COWL), (OPEN, rim(OPEN)), line(*[(x, rim(x)) for x in reversed(list(xs))])]), deck, "body", gap=0)
    car.panel("body", "T", mirrored([(0, BACK), (OPEN, BACK), (BOOT, 0.98), line(*[(x, 0.98) for x in reversed(list(ys))])]), deck, "body", gap=0)
    car.panel("trunk", "T", mirrored([line(*[(x, 0.98) for x in ys]), line(*[(x, hem(x) - 0.03) for x in reversed(list(ys))])]), deck, "body", **cut)
    tx = list(np.linspace(0, v(edge, TAIL), 30)) if car.high else [0.0, 0.20, BOOT, v(edge, TAIL)]
    car.panel("body", "T", mirrored([line(*[(x, hem(x) - 0.03) for x in ys]), (tx[-1], hem(tx[-1]) - 0.001), line(*[(x, hem(x)) for x in reversed(tx)])]), deck, "body", gap=0)
    # -- ends ------------------------------------------------------------------
    e = lambda z, y: v(side, z, y)
    yy = lambda z, y1: [(e(z, y), y) for y in (SILL + 0.02, 0.32, 0.46)] + [(e(z, y1), y1)]
    mouth = mirrored([(0, 0.335), (0.27, 0.335, 0.075), (0.27, 0.500, 0.075), (0, 0.500)])
    car.panel("body", "F", mirrored([(0, SILL + 0.02), *yy(NOSE, 0.59), line(*[(x, v(deck, x, lip(x))) for x in reversed(nx)])]), nose, "body", gap=0)
    lamp = (0.435, 0.525, 0.395, 0.560)
    car.tail_box = lamp
    glow = lambda s: [(s * lamp[0], lamp[2], 0.03), (s * lamp[1], lamp[2], 0.03), (s * lamp[1], lamp[3], 0.03), (s * lamp[0], lamp[3], 0.03)]
    car.panel("body", "B", mirrored([(0, SILL + 0.02), *yy(TAIL, 0.62), line(*[(x, v(deck, x, hem(x))) for x in reversed(tx)])]), tail, "body",
              holes=[] if car.quality == "lod" else [glow(-1), glow(1)], gap=0)
    for s in (-1, 1):
        if car.quality == "low":
            car.panel("body", "B", glow(s), tail, "tailred", material="TAIL", gap=0)
        elif car.high:
            car.panel(None, "B", glow(s), lambda x, y: tail(x, y) - 0.02, "trim", gap=0)
            for paint, y0, y1, r0, r1 in (("amberlens", 0.512, 0.554, 0.005, 0.026), ("brakered", 0.446, 0.507, 0.005, 0.005), ("backwhite", 0.401, 0.441, 0.026, 0.005)):
                car.panel(None, "B", [(s * 0.441, y0, r0), (s * 0.519, y0, r0), (s * 0.519, y1, r1), (s * 0.441, y1, r1)], tail, paint, gap=0, off=0.014, depth=0.02)
            car.ring("B", glow(s), tail, 0.006, "chrome", 0.004)
    # -- windscreen, its frame and the cockpit ------------------------------------
    pane = mirrored([(0, 0.735), (0.545, 0.725), (0.500, 1.105, 0.06), (0, 1.115)])
    car.panel("winf", "F", pane, shield, "glass", material="WINDOW", layer="glass", gap=0, depth=0)
    if not car.high:
        car.panel("winf", "B", pane, lambda x, y: shield(x, y) + 0.004, "glass", material="WINDOW", layer="glass", gap=0, depth=0)
    frame = car.on("F", car._points(pane)[0], shield)
    if car.high:
        car.ring("F", pane, shield, 0.012, "chrome", layer="extras")
    elif car.quality == "low":
        car.tube([*frame, frame[0]], 0.013, "chrome", actor="winf", sides=3)
    cockpit(car, v)
    # -- bumpers ---------------------------------------------------------------
    section = [(-0.010, 0.300), (0.022, 0.306), (0.032, 0.335), (0.022, 0.366), (-0.010, 0.372)]
    if car.quality == "lod":
        section = section[::2]
    n, t = (lambda x: v(nose, x, 0.34) - 0.035), (lambda x: v(tail, x, 0.34) + 0.035)
    parts.bumper(car, "fbmp", [(0, n(0)), (0.26, n(0.26)), (0.46, n(0.46)), (0.61, NOSE + 0.03), (0.72, NOSE + 0.18)], section, "chrome", "F")
    parts.bumper(car, "rbmp", [(0, t(0)), (0.26, t(0.26)), (0.46, t(0.46)), (0.61, TAIL - 0.03), (0.73, TAIL - 0.18)], section, "chrome", "B")
    for s in (-1, 1):
        for f, z, b, a in ((n, -1, "fbmp", 0.30), (t, 1, "rbmp", 0.33)):
            at = f(a) + z * 0.035
            car.box(b, (s * a - 0.022, 0.270, at - 0.022), (s * a + 0.022, 0.430, at + 0.022), "chrome", 0.018, layer="bumpers", uv="photo", skip="UFB"[0] + ("B" if z < 0 else "F"))
    parts.arches(car, "body", side, FRONT, R, ARCH, deep=0.24, y0=SILL)
    parts.arches(car, "body", side, REAR, R, ARCH, deep=0.24, y0=SILL)
    parts.floor(car, "body", SILL + 0.01, 0.62, [-1.85, FRONT - ARCH, FRONT + ARCH, REAR - ARCH, REAR + ARCH, 1.82])
    suitcase(car, v)
    for s in (-1, 1):
        car.box("door" + "lr"[s > 0], (s * 0.715 - 0.045, 0.755, -0.235), (s * 0.715 + 0.045, 0.825, -0.200), "chrome", 0.018, layer="extras", turn=s * -10)
    if car.high:
        details(car, v, mouth)
    if car.quality != "lod":
        for s in (-1, 1):
            for z in (FRONT, REAR):
                parts.wheel(car, (s * (0.700 - TYRE / 2), R, z), R, TYRE, 0.196, parts.wire_wheel(), "wheel_%d%s" % (z > 0, "LR"[s > 0]))
    car.flap("bonnet", "x+z", (-BONNET, w(COWL), COWL), (BONNET, w(COWL), COWL), (-BONNET, w(NOSE), NOSE))
    car.flap("doorl", "-x", (-0.70, foot, DOOR0), (-0.70, w(DOOR0), DOOR0), (-0.70, foot, DOOR1))
    car.flap("doorr", "+x", (0.70, foot, DOOR0), (0.70, w(DOOR0), DOOR0), (0.70, foot, DOOR1))
    car.flap("trunk", "x-z", (-BOOT, w(0.98), 0.98), (BOOT, w(0.98), 0.98), (-BOOT, w(TAIL), TAIL))
    for s in (-1, 1):
        parts.headlamp(car, "body", s * 0.435, 0.490, 0.077, float(nose(np.array([0.435]), np.array([0.490]))[0]) - 0.044)
    parts.photo_wheel(car, R, TYRE, 0.196, parts.wire_wheel())


def cockpit(car, v):
    how = dict(layer="interior", regions={"T": "I", "F": "S", "B": "S"}, uv="photo")
    x, y0, z0, z1 = OPEN, 0.270, -0.40, BACK
    tub = [(sx, y, z) for y in (y0, 0.735) for z in (z0, z1) for sx in (-x, x)]
    top = [v(deck, x, z) for z in (z0, z1)]
    tub = [(a, b if b < 0.5 else top[int(k >= 6)], c_) for k, (a, b, c_) in enumerate(tub)]
    car.faces("body", tub, [(0, 2, 3, 1)], "carpet", **how)                          # floor
    car.faces("body", tub, [(0, 4, 6, 2), (3, 7, 5, 1)], "seat", layer="interior")       # door cards
    car.faces("body", tub, [(2, 6, 7, 3)], "seat", **how)                               # bulkhead
    if car.quality == "lod":
        car.box("body", (-0.45, 0.45, 0.15), (0.45, 0.80, 0.50), "seat", skip="U", **how)
        return
    for s in (-0.27, 0.27):
        parts.seat(car, "body", s, 0.24, 0.30, 0.42, back=0.46, head=False, depth=0.46, rake=16)
    car.box("body", (-0.065, 0.27, -0.38), (0.065, 0.46, 0.60), "carpet", 0.03, skip="UFB", **how)      # tunnel
    # the dash faces the driver
    board = [(-x, 0.50, -0.29), (x, 0.50, -0.29), (x, 0.725, -0.325), (-x, 0.725, -0.325)]
    car.faces("body", board, [(0, 1, 2, 3)], "dash", layer="dash", uv="photo", regions={"B": "D"})
    pad = [(-x, 0.725, -0.325), (x, 0.725, -0.325), (x, 0.74, -0.46), (-x, 0.74, -0.46)]
    car.faces("body", pad, [(0, 1, 2, 3)], "trim", layer="interior")
    parts.steering_wheel(car, "body", -0.27, 0.70, -0.16, 0.185, tilt=22, paint="wood")
    # the hood lies folded behind the seats
    m = [(0.0, 0.0), (0.03, 0.055), (0.12, 0.085), (0.21, 0.060), (0.26, 0.0)]
    pts = [(s * (x + 0.02 - 0.05 * (k in (0, 4))), 0.735 + h, BACK - 0.10 + d) for k, (d, h) in enumerate(m) for s in (-1, 1)]
    if car.high:
        for j in range(3):
            car.box(None, (-x - 0.02, 0.735, BACK - 0.09 + 0.075 * j), (x + 0.02, 0.800 + 0.012 * (j == 1), BACK - 0.005 + 0.075 * j), "hood", 0.035, layer="body")
        for s in (-0.42, 0.42):
            car.box(None, (s - 0.015, 0.735, BACK - 0.10), (s + 0.015, 0.818, BACK + 0.15), "strap", 0.02, layer="body")
    else:
        car.faces("body", pts, [(2 * k, 2 * k + 2, 2 * k + 3, 2 * k + 1) for k in range(4)] + [(0, 2, 4, 6, 8), (9, 7, 5, 3, 1)], "hood")
    if car.high:
        for s in (-0.27, 0.27):                      # pleats and piping
            for q in np.linspace(-0.13, 0.13, 7):
                car.box(None, (s + q - 0.003, 0.445, 0.04), (s + q + 0.003, 0.456, 0.44), "strap", 0.001, "interior")
                car.tube([(s + q, 0.50, 0.418), (s + q, 0.80, 0.505)], 0.0035, "strap", "interior")
        dials = ((-0.36, 0.045), (-0.18, 0.045), (-0.035, 0.030), (0.045, 0.030), (0.125, 0.030))
        for a, r in dials:
            z = -0.306
            car.lathe([(r * 1.15, 0.0), (r * 1.12, 0.010), (r, 0.010), (r, 0.004)], "chrome", (a, 0.625, z), "z", 40, layer="dash")
            car.lathe([(r, 0.005), (0, 0.005)], "dial", (a, 0.625, z), "z", 40, layer="dash")
            for t in np.radians(np.arange(-130, 131, 26)):
                car.tube([(a + r * 0.75 * math.sin(t), 0.625 + r * 0.75 * math.cos(t), z + 0.007), (a + r * 0.92 * math.sin(t), 0.625 + r * 0.92 * math.cos(t), z + 0.007)], 0.0013, "white", "dash")
            car.tube([(a, 0.625, z + 0.008), (a - r * 0.55, 0.625 - r * 0.45, z + 0.008)], 0.0016, "white", "dash")
        car.panel(None, "B", [(0.20, 0.54, 0.02), (0.50, 0.54, 0.02), (0.50, 0.68, 0.02), (0.20, 0.68, 0.02)], lambda q, y: np.full_like(q, -0.300), "dash", gap=0.003, depth=0.01, layer="dash")
        for a in np.linspace(-0.06, 0.15, 5):
            car.lathe([(0.008, 0), (0.007, 0.02), (0, 0.021)], "chrome", (a, 0.545, -0.297), "z", 16, layer="dash")
        car.tube([(0.0, 0.46, -0.05), (0.0, 0.58, -0.09)], 0.006, "chrome", "interior")
        car.lathe([(0.0, -0.018), (0.016, -0.008), (0.018, 0.0), (0.016, 0.010), (0, 0.018)], "wood", (0.0, 0.595, -0.095), "y", 20, layer="interior")


def suitcase(car, v):
    how = dict(layer="load", regions={"T": "CT", "B": "CB", "F": "CB", "L": "CL", "R": "CL"}, uv="photo")
    y = v(deck, 0.2, 1.32) + 0.045
    car.box("trunk" if car.quality == "low" else "body", (-0.275, y - (0 if car.high else 0.045), 1.10), (0.275, y + 0.165, 1.52), "case", 0.022, skip="U", **how)
    if not car.high:
        return
    for x in (-0.16, 0.16):
        car.box(None, (x - 0.016, y - 0.02, 1.095), (x + 0.016, y + 0.170, 1.525), "strap", 0.004, "load")
        car.box(None, (x - 0.022, y + 0.075, 1.523), (x + 0.022, y + 0.115, 1.533), "brass", 0.004, "load")
    for x in (-0.262, 0.262):
        for z in (1.113, 1.507):
            car.box(None, (x - 0.022, y - 0.003, z - 0.022), (x + 0.022, y + 0.168, z + 0.022), "strap", 0.012, "load")
    car.box(None, (-0.278, y + 0.104, 1.096), (0.278, y + 0.110, 1.524), "strap", 0.002, "load")
    car.tube([(-0.06, y + 0.11, 1.525), (-0.05, y + 0.11, 1.552), (0.05, y + 0.11, 1.552), (0.06, y + 0.11, 1.525)], 0.007, "strap", "load")
    for x in (-0.30, -0.15, 0.0, 0.15, 0.30):         # the rack
        car.tube([(x, y - 0.012, 1.03), (x, y - 0.012, 1.60)], 0.006, "chrome")
    car.tube([(-0.33, y - 0.012, 1.03), (0.33, y - 0.012, 1.03), (0.33, y - 0.012, 1.60), (-0.33, y - 0.012, 1.60)], 0.008, "chrome", closed=True)


def details(car, v, mouth):
    for a, b in (("L", -1), ("R", 1)):
        z = DOOR1 - 0.10
        x = v(side, z, 0.60)
        car.box(None, (b * (x + 0.018) - 0.007, 0.598, z - 0.075), (b * (x + 0.018) + 0.007, 0.614, z + 0.03), "chrome", 0.006)
        car.lathe([(0.012, 0.0), (0.011, b * 0.02), (0, b * 0.02)], "chrome", (b * x, 0.606, z + 0.045), n=20)
        for zc in (FRONT, REAR):
            t = np.radians(np.linspace(-17, 197, 70))
            car.tube(car.on(a, np.stack([zc + (ARCH + 0.004) * np.cos(t), R + (ARCH + 0.004) * np.sin(t)], 1), side, -0.002), 0.008, "body")
        # vent behind the front wheel, chrome line along the flank
        for k in range(3):
            z = -0.62 + 0.05 * k
            car.panel(None, a, [(z, 0.44, 0.01), (z + 0.028, 0.44, 0.01), (z + 0.018, 0.56, 0.01), (z - 0.010, 0.56, 0.01)], side, "dark", gap=0, off=0.0008, depth=0.001)
            car.tube(car.on(a, [(z + 0.030, 0.438), (z + 0.020, 0.562)], side, 0.004), 0.004, "chrome")
        car.panel(None, a, [(-1.74, 0.45, 0.018), (-1.68, 0.45, 0.018), (-1.68, 0.49, 0.018), (-1.74, 0.49, 0.018)], side, "amberlens", gap=0, off=0.008, depth=0.012)
    car.strip("LR", [(z, 0.600 + 0.03 * math.sin((z + 0.45) * 1.1)) for z in np.linspace(-0.44, 1.50, 120)], side, 0.005, 0.007, "chrome")
    car.strip("LR", [(z, 0.232) for z in np.linspace(FRONT + ARCH + 0.02, REAR - ARCH - 0.02, 80)], side, 0.009, 0.006, "chrome")
    # front: oval mouth with a mesh, lamps, indicators
    car.panel(None, "F", mouth, nose, "dark", gap=0, off=0.002, depth=0.004)
    car.ring("F", mouth, nose, 0.011, "chrome", 0.008)
    for x in np.linspace(-0.24, 0.24, 15):
        car.tube(car.on("F", [(x, y) for y in np.linspace(0.350, 0.486, 12)], nose, 0.007), 0.0035, "chrome")
    car.tube(car.on("F", [(x, 0.418) for x in np.linspace(-0.265, 0.265, 40)], nose, 0.011), 0.007, "chrome")
    car.lathe([(0.030, 0.0), (0.028, -0.010), (0, -0.012)], "badge", (0, 0.545, v(nose, 0, 0.545)), "z")
    for s in (-1, 1):
        parts.round_lamp(car, s * 0.435, 0.490, v(nose, 0.435, 0.49) - 0.020, 0.080)
        car.lathe([(0.026, 0.0), (0.026, -0.012), (0.018, -0.022), (0, -0.024)], "amberlens", (s * 0.435, 0.345, v(nose, 0.435, 0.345)), "z", 32)
        car.box(None, (s * 0.10 - 0.012, v(deck, 0.1, -0.62), -0.63), (s * 0.10 + 0.012, v(deck, 0.1, -0.62) + 0.012, -0.61), "trim", 0.004)
        for k in range(7):                    # louvres in the bonnet
            z = -1.18 + 0.055 * k
            car.box(None, (s * 0.25 - 0.075, v(deck, 0.25, z) - 0.004, z), (s * 0.25 + 0.075, v(deck, 0.25, z) + 0.007, z + 0.018), "body", 0.003)
            car.box(None, (s * 0.25 - 0.070, v(deck, 0.25, z) - 0.004, z + 0.018), (s * 0.25 + 0.070, v(deck, 0.25, z) + 0.002, z + 0.026), "dark", 0.001)
    car.strip("T", [(0, z) for z in np.linspace(-1.92, -0.58, 90)], deck, 0.006, 0.008, "chrome")
    parts.plate(car, "F", 0, 0.270, lambda x, y: nose(x, y) - 0.030, "RD 1964", w=0.42, h=0.090, size=0.074)
    for x0, x1 in ((-0.36, -0.04), (0.04, 0.38)):
        car.tube(car.on("F", [(x0, 0.745), (x0 + 0.04, 0.765), (x1, 0.795)], shield, 0.012), 0.005, "trim")
    # rear: plate, name, filler cap, exhaust
    parts.plate(car, "B", 0, 0.470, tail, "RD 1964", w=0.42, h=0.090, size=0.074)
    car.text("Lagune", "B", 0.0, 0.572, 0.050, tail, "badge", 0.003)
    car.lathe([(0.035, 0.0), (0.033, 0.018), (0.012, 0.024), (0, 0.024)], "chrome", (0.50, v(deck, 0.50, 0.86), 0.86), "y", 40)
    for x in (0.36, 0.42):
        car.tube([(x, 0.232, 1.7), (x, 0.230, 2.00)], 0.019, "chrome")
        car.lathe([(0.016, 0), (0.016, -0.05), (0, -0.05)], "dark", (x, 0.230, 2.001), "z", 24)
