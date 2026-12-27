"""FLATBED: the pickup's cab in works yellow, with a wooden deck, drop sides
and a headboard behind it."""
import copy

import numpy as np

import parts
import pickup

NAME = "flatbed"
PAINTS = {**pickup.PAINTS, "body": (0xE8B414, "paint")}
GRID = pickup.GRID


def details(D, car):
    road_grille = pickup.road.grille
    road_grille(car, D, 0.56, 0.62, 0.93, 6, "trim", "trim", upright=3)
    for s in (-1, 1):
        o = [(s * 0.62, 0.66, 0.03), (s * 0.96, 0.66, 0.03), (s * 0.96, 0.89, 0.03), (s * 0.62, 0.89, 0.03)]
        car.panel(None, "F", o, lambda x, y: D.nose(x, y) - 0.003, "trim", gap=0, depth=0.01)
        parts.round_lamp(car, s * 0.735, 0.775, D.v(D.nose, 0.735, 0.775) - 0.014, 0.085, ring="trim")
        car.panel(None, "F", [(s * 0.86, 0.74, 0.01), (s * 0.93, 0.74, 0.01), (s * 0.93, 0.81, 0.01), (s * 0.86, 0.81, 0.01)],
                  lambda x, y: D.nose(x, y) - 0.008, "amberlens", gap=0, depth=0.02)
    parts.plate(car, "F", 0, 0.545, lambda x, y: D.nose(x, y) - 0.060, "OSP 540", layer="bumpers")
    parts.plate(car, "B", -0.45, 0.55, D.tail, "OSP 540", off=0.06)
    car.text("WORKS", "L", -0.36, 0.72, 0.10, D.side, "ink", 0.002)
    car.text("WORKS", "R", -0.36, 0.72, 0.10, D.side, "ink", 0.002)


def extras(D, car):
    y = D.h(-0.10) + 0.035
    for x in (-0.30, 0.30):                            # amber beacons
        car.lathe([(0.085, 0.0), (0.075, 0.085), (0.045, 0.110), (0.0, 0.114)], "amber", (x, y - 0.02, -0.05), "y", layer="extras",
                  actor="body", low=[(0.085, 0.0), (0.070, 0.090), (0.0, 0.115)], sides=6)
    car.box("body", (-0.44, y - 0.035, -0.14), (0.44, y - 0.005, 0.04), "trim", 0.008, layer="extras")


D = copy.copy(pickup.D)
D.style, D.bed_floor, D.bumper_paint = "flat", 0.88, "trim"
D.tail_lamp = (0.62, 0.92, 0.60, 0.74)
D.details, D.extras = details, extras


def regions():
    return D.regions()


def build(car):
    D.build(car)
