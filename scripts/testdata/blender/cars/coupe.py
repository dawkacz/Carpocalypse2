"""COUPE: a low, wide wedge of a sports coupe, red, with slim lamps, a black
vent in the tail and five-spoke alloys."""
import numpy as np

import parts
import road
from kit import curve

NAME = "coupe"
PAINTS = {**parts.PAINTS, "body": (0xC3160F, "paint"), "seat": (0x1E1E20, "leather"), "carpet": (0x222224, "cloth"), "dash": (0x1D1D1F, "plastic"),
          "lampglass": (0xEEF2F4, "lens"), "amberlens": (0xEE8410, "lens"), "badge": (0xD8DADC, "chrome"), "stripe": (0xF2F0EA, "paint")}
GRID = {"z": [-1.80, -1.52, -1.25, -0.95, -0.70, -0.30, 0.10, 0.55, 0.90, 1.20, 1.52, 1.75], "y": [0.40, 0.60], "x": [-0.70, -0.40, 0.0, 0.40, 0.70]}


def details(D, car):
    for s in (-1, 1):
        road.rect_lamp(car, D, s, 0.66, 0.485, 0.165, 0.042)
        car.panel(None, "F", [(s * 0.62, 0.30, 0.015), (s * 0.86, 0.30, 0.015), (s * 0.86, 0.36, 0.015), (s * 0.62, 0.36, 0.015)],
                  lambda x, y: D.nose(x, y) - 0.004, "dark", gap=0, depth=0.01)
    road.grille(car, D, 0.42, 0.27, 0.37, 3, "trim", "trim")
    car.lathe([(0.034, 0.0), (0.032, -0.010), (0, -0.012)], "badge", (0, 0.515, D.v(D.nose, 0, 0.515) - 0.014), "z")
    parts.plate(car, "F", 0, 0.445, lambda x, y: D.nose(x, y) - 0.052, "LVE 8802", layer="bumpers")
    parts.plate(car, "B", 0, 0.60, D.tail, "LVE 8802")
    for y in np.linspace(0.69, 0.75, 3):               # vents between the lamps
        car.strip("B", [(x, y) for x in np.linspace(-0.40, 0.40, 40)], D.tail, 0.012, 0.008, "trim")
    car.text("GT 2.5", "B", 0.34, 0.50, 0.050, D.tail, "badge", 0.003)
    for s in (-1, 1):
        for a in ("L" if s < 0 else "R",):
            z = D.DOOR1 + 0.06
            for y in (0.50, 0.55, 0.60):               # side strakes before the rear wheel
                car.strip(a, [(q, y + (q - z) * 0.12) for q in np.linspace(z, z + 0.20, 12)], D.side, 0.010, 0.006, "dark")


def extras(D, car):
    how = dict(layer="extras", uv="photo", regions={"T": "T", "F": "F", "B": "B", "L": "L", "R": "L"})
    # a ducktail on the boot lid, and side skirts
    car.box("trunk", (-0.80, D.w(1.93) - 0.005, 1.86), (0.80, D.w(1.93) + 0.065, 1.99), "body", 0.025, tilt=14, **how)
    for s in (-1, 1):
        x = D.v(D.side, 0.0, 0.25)
        car.box("body", (s * x - 0.05, 0.155, D.FRONT + D.ARCH + 0.01), (s * x + 0.04, 0.235, D.REAR - D.ARCH - 0.01), "trim", 0.02, **how)


def stripes(D, car):
    """COUPE's two stripes over bonnet, roof and lid."""
    if not car.high:
        return
    for s in (-1, 1):
        for x in (0.11, 0.27):
            for z0, z1, f in ((D.NOSE + 0.04, D.COWL - 0.14, D.deck_top), (D.HEAD + 0.02, D.roof_end - 0.02, D.top), (D.deck + 0.10, D.TAIL - 0.20, D.deck_top)):
                half = 0.062 if x == 0.11 else 0.030
                car.strip("T", [(s * x, z) for z in np.linspace(z0, z1, 60)], f, half, 0.0035, "stripe")


D = road.Road(
    style="boot", SILL=0.19, NOSE=-1.99, TAIL=2.00, FRONT=-1.518, REAR=1.518, R=0.310, TYRE=0.235, ARCH=0.362, rim=0.215, TRACK=0.897,
    COWL=-0.78, HEAD=0.06, DOOR0=-0.72, DOOR1=0.56, roof_end=0.86, deck=1.48, cabin_back=1.40, cabin_floor=0.26, roof_max=1.11, lean=0.50,
    width_points=((-1.99, 0.905), (-1.75, 0.975), (-1.50, 1.000), (-0.9, 0.955), (0.4, 0.960), (1.25, 1.000), (1.60, 1.005), (2.0, 0.935)),
    waist_points=((-1.99, 0.565), (-1.75, 0.690), (-1.52, 0.740), (-0.78, 0.775), (0.3, 0.800), (1.45, 0.840), (2.0, 0.835)),
    roof_points=((0.06, 1.050), (0.40, 1.070), (0.86, 1.040)),
    rake_=curve((0.19, 0.01), (0.30, 0.055), (0.44, 0.060), (0.58, 0.0)),
    tail_lamp=(0.50, 0.90, 0.67, 0.775), bumper_y=(0.345, 0.455), bumper_paint="body",
    wheel_design=parts.alloy_wheel("silver", 5), head_lamps=((0.66, 0.485, 0.22, 0.052),), head_rests=True)



D.extras = extras
D.details = details
regions, build = D.regions, D.build
