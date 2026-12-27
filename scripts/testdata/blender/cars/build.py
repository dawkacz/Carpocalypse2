"""Build the realistic vehicles with Blender.

    python scripts/testdata/blender/cars/build.py [names] [--draft] [--no-bake | --pictures]

For every vehicle writes assets/vehicles/<name>/: ``<name>.obj`` with every
part of the game model (and one coarse mesh for cars far away), ``skin.png``
with its photographs, ``tail_*.png`` with the lamps, ``menu.png`` and the
portrait ``<name>.png``. ``--draft`` renders with few samples; ``--no-bake``
only writes the meshes, ``--pictures`` only the last two pictures besides.
"""
import importlib
import os
import sys

import numpy as np

import kit
import parts
import studio
from kit import c

NAMES = ("coupe", "coupegt", "hatchback", "pickup", "flatbed", "offroad", "lorry", "loader",
         "estate", "micro", "camper", "roadster", "firetrk", "tractor")
ASSETS = os.path.join(c.REPO, "assets", "vehicles")
CREASE = 38.0          # degrees between faces that light separately


def smoothing(points, faces):
    """A smoothing-group mask per face: faces that meet at a gentle angle
    share a group, across texture seams too; sharp edges split them."""
    p = np.array(points)
    n = np.cross(p[[f[1] for f in faces]] - p[[f[0] for f in faces]], p[[f[2] for f in faces]] - p[[f[0] for f in faces]])
    n /= np.maximum(np.linalg.norm(n, axis=1), 1e-12)[:, None]
    at = {}
    for k, f in enumerate(faces):
        for i in f:
            at.setdefault(tuple(np.round(p[i], 3)), []).append(k)
    limit = np.cos(np.radians(CREASE))
    clash = [set() for _ in faces]
    for ks in at.values():
        for a in ks:
            clash[a] |= {b for b in ks if n[a] @ n[b] < limit}
    group = [0] * len(faces)
    for k in range(len(faces)):
        taken = {group[j] for j in clash[k] if j < k}
        group[k] = next(g for g in range(1, 17) if g not in taken) if len(taken) < 16 else 16
    return [1 << (g - 1) for g in group]


def sound(points, faces):
    """Numbers of the faces that keep an area once rounded to the file's 0.1 mm."""
    p = np.round(np.array(points), 4)
    n = [np.cross(p[b] - p[a], p[c_] - p[a]) for a, b, c_ in faces]
    return [k for k in range(len(faces)) if np.linalg.norm(n[k]) > 1e-7]


def write_obj(path, name, parts_, hinges, header):
    """Every part as one ``o`` block; ``# hinge part: kind i j k`` names the
    corners (counted within the part) that a flap swings on."""
    lines = ["# %s: written by scripts/testdata/blender/cars/build.py" % name, "# metres, x right, y up, nose at -z, origin on the ground"]
    lines += ["# %s" % h for h in header]
    lines += ["# hinge %s: %s %d %d %d" % (part, kind, *ids) for part, (kind, ids) in sorted(hinges.items())]
    base = 1
    for part, low in parts_:
        lines.append("o " + part)
        lines += ["v %.4f %.4f %.4f" % p for p in low.v]
        lines += ["vt %.5f %.5f" % t for t in low.t]
        masks = smoothing(low.v, low.f)
        state = None
        for m, s, f in sorted((low.m[k], masks[k], low.f[k]) for k in sound(low.v, low.f)):
            if (m, s) != state:
                lines += ["usemtl " + m, "s %d" % s]
                state = (m, s)
            lines.append("f " + " ".join("%d/%d" % (base + i, base + i) for i in f))
        base += len(low.v)
    with open(path, "w", encoding="ascii") as f:
        f.write("\n".join(lines) + "\n")


def merge(actors):
    """All parts of the coarse car in one mesh."""
    out = kit.Low()
    for low in actors.values():
        for f, m in zip(low.f, low.m):
            out.tri([low.v[i] for i in f], [low.t[i] for i in f], m)
    return out


def build(name, draft=False, bake=True, photographs=True):
    car = importlib.import_module(name)
    folder = os.path.join(ASSETS, name)
    os.makedirs(folder, exist_ok=True)
    atlas = kit.Atlas(car.regions(), getattr(car, "SIZE", 1024))
    low = kit.Car("low", atlas, car.GRID, car.PAINTS)
    car.build(low)
    far = kit.Car("lod", atlas, getattr(car, "FAR_GRID", {k: v[1::3] for k, v in car.GRID.items()}), car.PAINTS)
    car.build(far)
    lod = merge(far.actors)
    order = sorted(low.actors.items(), key=lambda kv: (kv[0] != "body", kv[0]))
    write_obj(os.path.join(folder, name + ".obj"), name, order + [("far", lod)], low.hinges, ["tail: %.4f %.4f %.4f %.4f" % low.tail_box])
    print(name, "%d px/m;" % atlas.ppm, ", ".join("%s %d/%d" % (k, len(a.v), len(a.f)) for k, a in order + [("far", lod)]),
          "total %d triangles" % sum(len(a.f) for _, a in order), flush=True)
    if not bake:
        return
    studio.scene(samples=16 if draft else 96)
    high = kit.Car("high", atlas, car.GRID, car.PAINTS)
    car.build(high)
    if photographs:
        studio.bake(high, os.path.join(folder, "skin.png"))
        studio.lamps(high, high.tail_box, folder)
    eye, at = car.PORTRAIT if hasattr(car, "PORTRAIT") else ((-5.4, 2.4, -6.6), (0.0, 0.66, 0.05))
    studio.picture(high, os.path.join(folder, name + ".png"), (960, 600), eye, at, samples=24 if draft else 160)
    eye, at = car.MENU if hasattr(car, "MENU") else ((-5.2, 1.7, -6.4), (0.0, 0.66, 0.05))
    studio.picture(high, os.path.join(folder, "menu.png"), (384, 256), eye, at, lens=58, samples=48 if draft else 256, shrink=2)


if __name__ == "__main__":
    flags = [a for a in sys.argv[1:] if a.startswith("--")]
    for n in [a for a in sys.argv[1:] if not a.startswith("--")] or NAMES:
        build(n, "--draft" in flags, "--no-bake" not in flags, "--pictures" not in flags)
