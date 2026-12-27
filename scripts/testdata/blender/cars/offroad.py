"""OFFROAD: a tall orange four-wheel drive with black arch flares, a bull
bar, a snorkel, a roof rack with four lamps and the spare on its tailgate."""
import math

import numpy as np

import parts
import road
from kit import curve

NAME = "offroad"
PAINTS = {**parts.PAINTS, "body": (0xE8700F, "paint"), "seat": (0x34322E, "cloth"), "carpet": (0x262421, "rubber"), "dash": (0x27262A, "plastic"),
          "lampglass": (0xEEF2F4, "lens"), "amberlens": (0xEE8410, "lens"), "badge": (0xD8DADC, "chrome"), "ivory": (0xF1EFE6, "paint")}
GRID = {"z": [-1.80, -1.45, -1.10, -0.35, 0.40, 1.10, 1.45, 1.90], "y": [0.95, 1.50], "x": [-0.65, 0.0, 0.65]}


def details(D, car):
    road.grille(car, D, 0.54, 0.78, 1.04, 2, "trim", "trim", upright=6)
    for s in (-1, 1):
        o = [(s * 0.62, 0.78, 0.025), (s * 0.98, 0.78, 0.025), (s * 0.98, 1.04, 0.025), (s * 0.62, 1.04, 0.025)]
        car.panel(None, "F", o, lambda x, y: D.nose(x, y) - 0.003, "trim", gap=0, depth=0.01)
        parts.round_lamp(car, s * 0.775, 0.91, D.v(D.nose, 0.775, 0.91) - 0.014, 0.098, ring="silver")
        car.panel(None, "F", [(s * 0.90, 0.87, 0.01), (s * 0.965, 0.87, 0.01), (s * 0.965, 0.95, 0.01), (s * 0.90, 0.95, 0.01)],
                  lambda x, y: D.nose(x, y) - 0.008, "amberlens", gap=0, depth=0.02)
    car.text("4x4", "F", 0, 1.085, 0.075, D.nose, "badge", 0.004)
    parts.plate(car, "F", 0, 0.70, lambda x, y: D.nose(x, y) - 0.066, "LVE 6011", layer="bumpers")
    parts.plate(car, "B", -0.62, 0.76, D.tail, "LVE 6011", off=0.02)
    car.text("RIDGE 3.0", "L", 1.0, 1.02, 0.075, D.side, "ivory", 0.002)
    car.text("RIDGE 3.0", "R", 1.0, 1.02, 0.075, D.side, "ivory", 0.002)


def extras(D, car):
    R, ARCH = D.R, D.ARCH
    # arch flares: broad black bands standing off the body
    n = {"high": 24, "low": 6, "lod": 3}[car.quality]
    for s in (-1, 1):
        for zc in (D.FRONT, D.REAR):
            t = np.radians(np.linspace(12, 168, n + 1))
            v = []
            for a in t:
                z, y = zc + (ARCH + 0.005) * math.cos(a), R + (ARCH + 0.005) * math.sin(a)
                zo, yo = zc + (ARCH + 0.085) * math.cos(a), R + (ARCH + 0.085) * math.sin(a)
                x = D.v(D.side, z, min(y, D.w(z))) - 0.01
                v += [(s * x, y, z), (s * (x + 0.10), y, z), (s * (x + 0.09), yo, zo), (s * x, yo, zo)]
            quads = []
            for k in range(n):
                for j in range(3):
                    q = (4 * k + j, 4 * k + j + 1, 4 * k + 4 + j + 1, 4 * k + 4 + j)
                    quads.append(q if s < 0 else q[::-1])
            car.faces("body", v, quads, "trim", layer="extras")
    # side steps
    for s in (-1, 1):
        x = D.v(D.side, 0.0, 0.60)
        car.box("body", (s * x - 0.07, 0.40, D.FRONT + ARCH + 0.02), (s * x + 0.11, 0.475, D.REAR - ARCH - 0.02), "trim", 0.025, layer="extras")
    # bull bar
    zb = D.NOSE - 0.135
    if car.quality == "lod":
        zb = D.NOSE
    for y in (0.72, 1.00):
        car.tube([(-0.80, y, zb + 0.09), (-0.55, y, zb), (0.55, y, zb), (0.80, y, zb + 0.09)], 0.030, "chrome", "extras", actor="body", sides=4)
    for x in (-0.55, 0.55):
        car.tube([(x, 0.62, zb + 0.10), (x, 0.72, zb), (x, 1.08, zb), (x, 1.14, zb + 0.10)], 0.028, "chrome", "extras", actor="body", sides=4)
    # snorkel up the right windscreen pillar
    xs = D.v(D.side, -1.05, 1.0) + 0.05
    car.tube([(xs - 0.04, 1.06, -1.15), (xs + 0.01, 1.14, -0.98), (xs - 0.09, D.w(D.COWL) + 0.20, -0.74), (D.v(D.rail, D.HEAD) + 0.07, D.h(D.HEAD), D.HEAD - 0.03)],
             0.045, "trim", "extras", actor="body", sides=5)
    top = D.h(D.HEAD) + 0.075
    car.box("body", (D.v(D.rail, D.HEAD) + 0.015, top - 0.06, D.HEAD - 0.12), (D.v(D.rail, D.HEAD) + 0.135, top + 0.05, D.HEAD + 0.02), "trim", 0.025, layer="extras")
    # roof rack with four lamps
    y = D.roof_max + 0.005
    z0, z1 = D.HEAD + 0.20, D.roof_end - 0.15
    if car.quality != "lod":
        for s in (-1, 1):
            car.tube([(s * 0.78, y - 0.07, z0), (s * 0.78, y, z0 + 0.04), (s * 0.78, y, z1 - 0.04), (s * 0.78, y - 0.07, z1)], 0.022, "trim", "extras",
                     actor="body", sides=4)
            for z in (z0 + 0.04, z1 - 0.04):
                car.box("body", (s * 0.78 - 0.02, y - 0.09, z - 0.02), (s * 0.78 + 0.02, y, z + 0.02), "trim", 0.006, layer="extras", skip="UT")
    for z in np.linspace(z0 + 0.04, z1 - 0.04, 4 if car.quality != "lod" else 0):
        car.box("body", (-0.78, y - 0.018, z - 0.022), (0.78, y + 0.008, z + 0.022), "trim", 0.008, layer="extras", skip="LR")
    for x in (-0.54, -0.20, 0.20, 0.54):
        car.box("body", (x - 0.09, y - 0.01, z0 - 0.03), (x + 0.09, y + 0.15, z0 + 0.06), "trim", 0.03, layer="extras")
        if car.high:
            parts.round_lamp(car, x, y + 0.07, z0 - 0.04, 0.062, layer="extras")
        elif car.quality == "low":
            car.faces("body", [(x - 0.062, y + 0.01, z0 - 0.033), (x + 0.062, y + 0.01, z0 - 0.033), (x + 0.062, y + 0.13, z0 - 0.033),
                               (x - 0.062, y + 0.13, z0 - 0.033)], [(3, 2, 1, 0)], "reflector")
    # the spare, on the tailgate
    zs = D.v(D.tail, 0.10, 1.05) + 0.02
    how = dict(axis="z", layer="extras", actor="trunk", sides=8, smooth=True)
    car.lathe([(0.16, 0.0), (0.30, 0.0), (0.345, 0.04), (0.35, 0.13), (0.31, 0.18), (0.22, 0.175)], "tyre", (0.10, 1.05, zs), **how,
              low=[(0.16, 0.0), (0.33, 0.02), (0.345, 0.14), (0.22, 0.18)])
    car.lathe([(0.23, 0.175), (0.20, 0.135), (0.08, 0.145), (0.05, 0.19), (0.0, 0.19)], "silver", (0.10, 1.05, zs), **how,
              low=[(0.23, 0.175), (0.08, 0.14), (0.0, 0.185)])


D = road.Road(
    style="hatch", SILL=0.50, NOSE=-2.17, TAIL=2.08, FRONT=-1.449, REAR=1.449, R=0.470, TYRE=0.315, ARCH=0.555, rim=0.270, TRACK=0.966,
    COWL=-0.86, HEAD=-0.42, DOOR0=-0.78, DOOR1=0.46, roof_end=1.90, cabin_back=1.95, cabin_floor=0.66, roof_max=1.93, lean=0.16, gate_foot=0.66,
    bow=0.045,
    width_points=((-2.17, 1.040), (-1.95, 1.100), (-1.45, 1.120), (-0.8, 1.095), (1.0, 1.095), (1.45, 1.120), (2.08, 1.085)),
    waist_points=((-2.17, 1.130), (-1.90, 1.180), (-1.45, 1.200), (-0.86, 1.230), (0.4, 1.235), (2.08, 1.240)),
    roof_points=((-0.42, 1.845), (0.30, 1.885), (1.40, 1.880), (1.90, 1.850)),
    rake_=curve((0.50, -0.01), (0.75, 0.04), (1.0, 0.035), (1.15, 0.0)),
    tail_lamp=(0.84, 1.00, 0.82, 1.14), bumper_y=(0.585, 0.750), bumper_paint="trim",
    wheel_design=parts.steel_wheel("trim", "silver", 8), head_lamps=((0.775, 0.91, 0.13, 0.13),), dust=1.0)
D.details, D.extras = details, extras
D.lamp_corners = 8
regions, build = D.regions, D.build
