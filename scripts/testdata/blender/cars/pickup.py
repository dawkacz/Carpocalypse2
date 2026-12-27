"""PICKUP: a long-nosed blue pickup with a big chrome grille, round lamps,
side steps, a sports bar and an open bed."""
import numpy as np

import parts
import road
from kit import curve

NAME = "pickup"
PAINTS = {**parts.PAINTS, "body": (0x2A78D6, "paint"), "seat": (0x6E5942, "cloth"), "carpet": (0x3A2F25, "cloth"), "dash": (0x2A2520, "plastic"),
          "lampglass": (0xEEF2F4, "lens"), "amberlens": (0xEE8410, "lens"), "badge": (0xD8DADC, "chrome"), "wood": (0xA9793F, "wood")}
GRID = {"z": [-2.30, -1.95, -1.72, -1.45, -1.15, -0.60, -0.10, 0.40, 0.90, 1.35, 1.72, 2.10, 2.40], "y": [0.55, 0.85, 1.30], "x": [-0.75, -0.40, 0.0, 0.40, 0.75]}


def details(D, car):
    road.grille(car, D, 0.56, 0.62, 0.93, 7, "chrome", "chrome", upright=1)
    car.lathe([(0.062, 0.0), (0.058, -0.016), (0, -0.020)], "badge", (0, 0.775, D.v(D.nose, 0, 0.775) - 0.020), "z")
    for s in (-1, 1):
        o = [(s * 0.62, 0.66, 0.03), (s * 0.96, 0.66, 0.03), (s * 0.96, 0.89, 0.03), (s * 0.62, 0.89, 0.03)]
        car.panel(None, "F", o, lambda x, y: D.nose(x, y) - 0.003, "silver", gap=0, depth=0.01)
        car.ring("F", o, D.nose, 0.008, "chrome", 0.006)
        parts.round_lamp(car, s * 0.735, 0.775, D.v(D.nose, 0.735, 0.775) - 0.014, 0.085)
        car.panel(None, "F", [(s * 0.86, 0.74, 0.01), (s * 0.93, 0.74, 0.01), (s * 0.93, 0.81, 0.01), (s * 0.86, 0.81, 0.01)],
                  lambda x, y: D.nose(x, y) - 0.008, "amberlens", gap=0, depth=0.02)
    parts.plate(car, "F", 0, 0.545, lambda x, y: D.nose(x, y) - 0.060, "LVE 7265", layer="bumpers")
    parts.plate(car, "B", -0.40, 0.55, D.tail, "LVE 7265", off=0.06)
    car.text("HAULER", "B", 0, 0.90, 0.11, D.tail, "badge", 0.004)
    car.box(None, (-0.12, 0.985, D.TAIL + 0.02), (0.12, 1.015, D.TAIL + 0.07), "chrome", 0.008)
    for s in (-1, 1):                                  # fuel cap and bed stake pockets
        car.lathe([(0.055, 0.0), (0.050, s * 0.014), (0, s * 0.016)], "chrome", (s * (D.v(D.side, 0.85, 0.90) + 0.001), 0.90, 0.85), n=28)
        for z in (0.80, 1.60, 2.25):
            car.box(None, (s * 0.96 - 0.03, D.w(z) + 0.012, z - 0.04), (s * 0.96 + 0.03, D.w(z) + 0.018, z + 0.04), "dark", 0.004)
    for x in np.linspace(-0.72, 0.72, 9):              # ribs of the bed floor
        car.box(None, (x - 0.03, D.bed_floor, D.cab_end + 0.08), (x + 0.03, D.bed_floor + 0.016, D.TAIL - 0.10), "liner", 0.008)


def extras(D, car):
    C, F = D.cab_end, D.bed_floor
    y = D.h(C) - 0.02
    for s in (-1, 1):                                  # sports bar
        car.tube([(s * 0.90, D.w(C) - 0.02, C + 0.62), (s * 0.78, y + 0.04, C + 0.20)], 0.038, "chrome", "extras", actor="body", sides=5)
        car.tube([(s * 0.90, D.w(C) - 0.02, C + 0.12), (s * 0.78, y + 0.04, C + 0.20)], 0.030, "chrome", "extras", actor="body", sides=4)
    car.tube([(-0.78, y + 0.04, C + 0.20), (0.78, y + 0.04, C + 0.20)], 0.038, "chrome", "extras", actor="body", sides=5)
    how = dict(layer="extras", uv="photo", regions={"T": "T", "F": "F", "B": "B", "L": "L", "R": "L"})
    for s in (-1, 1):
        x = D.v(D.side, 0.0, 0.40)
        car.box("body", (s * x - 0.09, 0.28, D.FRONT + D.ARCH + 0.02), (s * x + 0.08, 0.335, D.cab_end + 0.02), "steel", 0.02, **how)
        car.box("body", (min(s * 0.70, s * 1.0), 0.33, D.REAR + D.ARCH + 0.02), (max(s * 0.70, s * 1.0), 0.64, D.REAR + D.ARCH + 0.05), "rubber", 0.006,
                layer="extras", skip="LR")


D = road.Road(
    style="bed", SILL=0.33, NOSE=-2.50, TAIL=2.49, FRONT=-1.725, REAR=1.725, R=0.345, TYRE=0.265, ARCH=0.420, rim=0.215, TRACK=0.897,
    COWL=-1.12, HEAD=-0.62, DOOR0=-1.00, DOOR1=0.26, cab_end=0.56, roof_end=0.56, cabin_back=0.50, cabin_floor=0.52, roof_max=1.64, lean=0.24,
    bed_floor=0.66, bed_x=0.90,
    width_points=((-2.50, 0.990), (-2.20, 1.055), (-1.72, 1.075), (-1.0, 1.035), (0.6, 1.035), (1.72, 1.075), (2.49, 1.030)),
    waist_points=((-2.50, 0.945), (-2.20, 1.015), (-1.72, 1.050), (-1.12, 1.075), (0.3, 1.085), (2.49, 1.085)),
    roof_points=((-0.62, 1.570), (-0.10, 1.610), (0.56, 1.585)),
    rake_=curve((0.33, 0.0), (0.55, 0.05), (0.85, 0.045), (0.97, 0.0)),
    tail_lamp=(0.90, 1.00, 0.70, 0.99), bumper_y=(0.415, 0.565), bumper_paint="chrome",
    wheel_design=parts.steel_wheel("chrome", "silver", 8), head_lamps=((0.735, 0.775, 0.115, 0.115),), dust=0.9, head_rests=True)
D.details, D.extras = details, extras
D.lamp_corners = 8
regions, build = D.regions, D.build
