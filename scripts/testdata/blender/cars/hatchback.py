"""HATCHBACK: a small, tall blue three-door with square lamps, a black
grille and a lip over its hatch."""
import numpy as np

import parts
import road
from kit import curve

NAME = "hatchback"
PAINTS = {**parts.PAINTS, "body": (0x1F6FD8, "paint"), "seat": (0x2B3040, "cloth"), "carpet": (0x26262A, "cloth"), "dash": (0x232427, "plastic"),
          "lampglass": (0xEEF2F4, "lens"), "amberlens": (0xEE8410, "lens"), "badge": (0xD8DADC, "chrome")}
GRID = {"z": [-1.80, -1.52, -1.25, -0.95, -0.75, -0.30, 0.10, 0.55, 0.90, 1.20, 1.52, 1.75], "y": [0.42, 0.62, 0.95], "x": [-0.70, -0.40, 0.0, 0.40, 0.70]}


def details(D, car):
    for s in (-1, 1):
        road.rect_lamp(car, D, s, 0.66, 0.585, 0.135, 0.072)
        car.panel(None, "F", [(s * 0.815, 0.53, 0.01), (s * 0.89, 0.53, 0.01), (s * 0.89, 0.65, 0.01), (s * 0.815, 0.65, 0.01)],
                  lambda x, y: D.nose(x, y) - 0.010, "amberlens", gap=0, depth=0.02)
    road.grille(car, D, 0.48, 0.525, 0.645, 4, "trim", "trim")
    road.grille(car, D, 0.55, 0.27, 0.355, 3, "trim", "trim")
    car.lathe([(0.040, 0.0), (0.038, -0.012), (0, -0.014)], "badge", (0, 0.585, D.v(D.nose, 0, 0.585) - 0.016), "z")
    parts.plate(car, "F", 0, 0.445, lambda x, y: D.nose(x, y) - 0.052, "LVE 3090", layer="bumpers")
    parts.plate(car, "B", 0, 0.66, D.tail, "LVE 3090")
    car.text("1.4 GL", "B", -0.36, 0.60, 0.048, D.tail, "badge", 0.003)
    car.box(None, (-0.14, 0.755, D.v(D.tail, 0, 0.77) - 0.01), (0.14, 0.79, D.v(D.tail, 0, 0.77) + 0.028), "trim", 0.012)
    car.tube([(0.0, 1.04, D.v(D.tail, 0, 1.04) + 0.015), (0.30, 0.92, D.v(D.tail, 0.3, 0.92) + 0.02)], 0.006, "trim")
    for a in "LR":                                     # a fat rubbing strip
        for z0, z1 in ((D.FRONT + D.ARCH + 0.02, D.DOOR0 - 0.01), (D.DOOR0 + 0.012, D.DOOR1 - 0.012), (D.DOOR1 + 0.012, D.REAR - D.ARCH - 0.02)):
            car.strip(a, [(z, 0.48) for z in np.linspace(z0, z1, 24)], D.side, 0.028, 0.012, "trim")


def extras(D, car):
    end = D.roof_end
    y = D.h(end) + 0.012
    car.box("body", (-0.62, y - 0.022, end - 0.10), (0.62, y + 0.018, end + 0.13), "trim", 0.015, layer="extras", tilt=-6, skip="F")
    if car.quality != "lod":
        car.tube([(0.45, y - 0.02, 0.9), (0.45, y + 0.02, 1.0), (0.45, y + 0.20, 1.22)], 0.008, "trim", "extras", actor="body", sides=3)


D = road.Road(
    style="hatch", SILL=0.20, NOSE=-1.98, TAIL=1.99, FRONT=-1.518, REAR=1.518, R=0.310, TYRE=0.225, ARCH=0.362, rim=0.205, TRACK=0.897,
    COWL=-0.86, HEAD=-0.20, DOOR0=-0.74, DOOR1=0.55, roof_end=1.42, cabin_back=1.75, cabin_floor=0.30, roof_max=1.26, lean=0.30, gate_foot=0.54,
    width_points=((-1.98, 0.900), (-1.75, 0.968), (-1.50, 0.990), (-0.9, 0.965), (0.6, 0.970), (1.5, 0.990), (1.99, 0.935)),
    waist_points=((-1.98, 0.670), (-1.75, 0.740), (-1.52, 0.765), (-0.86, 0.805), (0.3, 0.820), (1.5, 0.835), (1.99, 0.830)),
    roof_points=((-0.20, 1.190), (0.30, 1.225), (1.0, 1.220), (1.42, 1.180)),
    rake_=curve((0.20, 0.02), (0.34, 0.065), (0.52, 0.060), (0.68, 0.02)),
    tail_lamp=(0.66, 0.86, 0.57, 0.80), bumper_y=(0.345, 0.470), bumper_paint="trim",
    wheel_design=parts.alloy_wheel("silver", 8), head_lamps=((0.66, 0.585, 0.18, 0.09),))
D.details, D.extras = details, extras
regions, build = D.regions, D.build
