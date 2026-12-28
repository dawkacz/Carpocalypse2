#!/usr/bin/env python3
"""Photograph the menus' backdrops, the loading picture and the drivers' portraits.

    python scripts/testdata/blender/menu/build.py [NAME ...] [--draft] [--out folder]

Needs Blender's Python (``pip install bpy``), numpy, scipy and Pillow. Writes ``assets/menu/<name>.png``: the pictures
of ``SCENES`` at 640 x 480 and those of ``drivers.py`` at 64 x 64. The scenes are the lakeside village after sunset, with
its houses and with the detailed models of the vehicles, which the game never sees. ``--draft`` renders quickly.

Space: metres, z up, like Blender's. A street runs along y; a car at yaw 0 looks along +y.
"""
import importlib
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
for folder in ("lakeside", "cars", "peds"):
    sys.path.insert(0, os.path.join(HERE, "..", folder))
sys.path.insert(0, HERE)

import bpy  # noqa: E402
import numpy as np  # noqa: E402
from mathutils import Matrix, Vector  # noqa: E402

import common as c  # noqa: E402
import drivers  # noqa: E402
import kit  # noqa: E402
import modelkit  # noqa: E402
from common import mix, smoothstep, srgb  # noqa: E402

ASSETS = os.path.join(c.REPO, "assets", "menu")
SIZE = (640, 480)
WARM = (1.0, 0.68, 0.38)


# --- what stands in the pictures ---------------------------------------------

def dusk(strength=1.0, glow=0xF07A2C, zenith=0x16203C, seed=11, turn=0.0):
    """The sky after sunset as the world's light: a glow over the horizon (towards +y, turned by ``turn`` degrees) and
    streaks of cloud lit from below."""
    h, w = 512, 1024
    el = (0.5 - (np.arange(h) + 0.5) / h)[:, None] * np.pi * np.ones((1, w))
    az = ((np.arange(w) + 0.5) / w * 2 * np.pi)[None] * np.ones((h, 1))
    towards = 0.5 + 0.5 * np.cos(az - np.pi / 2 - math.radians(turn))
    up = np.clip(el / (np.pi / 2), 0, 1)
    sky = mix(np.broadcast_to(srgb(0x8A90B4), (h, w, 3)), np.broadcast_to(srgb(zenith), (h, w, 3)), smoothstep(0.0, 0.45, up))
    sky = mix(sky, np.broadcast_to(srgb(glow) * 1.7, sky.shape), (towards ** 3) * np.exp(-up / 0.10))
    sky = mix(sky, np.broadcast_to(srgb(0xA8504A) * 0.6, sky.shape), 0.7 * (towards ** 2) * np.exp(-((up - 0.15) / 0.10) ** 2))
    n = c.fft_noise((h, w), seed, 2.6, 3, 90)
    n = 0.6 * n + 0.4 * c.fft_noise((h, w), seed + 1, 2.2, 8, 200)
    streak = smoothstep(0.15, 1.3, n + 0.5 * np.sin(up * 30)) * smoothstep(0.02, 0.10, up)
    lit = mix(np.broadcast_to(srgb(0x23263A), sky.shape), np.broadcast_to(srgb(0xF08A56) * 1.2, sky.shape), towards ** 2 * np.exp(-up / 0.22))
    sky = mix(sky, lit, 0.75 * streak)
    sky[el < 0] = srgb(0x15161C)
    nt = bpy.context.scene.world.node_tree
    tex = nt.nodes.new("ShaderNodeTexEnvironment")
    tex.image = c.image_from("dusk", sky)
    nt.links.new(tex.outputs[0], nt.nodes["Background"].inputs[0])
    nt.nodes["Background"].inputs[1].default_value = strength


def floor(texture, metres, half=60.0, wet=0.6, seed=3, tint=1.0, y=0.0):
    """The ground: a stored texture ``metres`` wide per repeat, with puddles over the share ``wet``."""
    im = modelkit.picture(texture)[..., :3] * tint
    m = c.material("floor", image=im, rough=0.8, spec=0.5)
    nt = m.node_tree
    bsdf = nt.nodes["Principled BSDF"]
    tex = next(n for n in nt.nodes if n.type == "TEX_IMAGE")
    noise = nt.nodes.new("ShaderNodeTexNoise")
    noise.inputs["Scale"].default_value, noise.inputs["Detail"].default_value = 0.35, 6
    coord = nt.nodes.new("ShaderNodeNewGeometry")
    nt.links.new(coord.outputs["Position"], noise.inputs["Vector"])
    ramp = nt.nodes.new("ShaderNodeMapRange")
    ramp.inputs["From Min"].default_value, ramp.inputs["From Max"].default_value = 0.62 - 0.3 * wet, 0.78 - 0.3 * wet
    ramp.inputs["To Min"].default_value, ramp.inputs["To Max"].default_value = 0.55, 0.07
    nt.links.new(noise.outputs[0], ramp.inputs[0])
    nt.links.new(ramp.outputs[0], bsdf.inputs["Roughness"])
    grey = nt.nodes.new("ShaderNodeRGBToBW")
    bump = nt.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value, bump.inputs["Distance"].default_value = 0.5, 0.03
    nt.links.new(tex.outputs[0], grey.inputs[0])
    nt.links.new(grey.outputs[0], bump.inputs["Height"])
    nt.links.new(bump.outputs[0], bsdf.inputs["Normal"])
    n = half / metres
    c.mesh_object("floor", [(-half, y - half, 0), (half, y - half, 0), (half, y + half, 0), (-half, y + half, 0)], [(0, 1, 2, 3)],
                  uvs=[(-n, -n), (n, -n), (n, n), (-n, n)], materials=[m])


def put(name, x, y, yaw=0.0, z=0.0, scale=1.0):
    """A model of the village; ``yaw`` in degrees."""
    modelkit.place(name, (x, y, z), math.radians(yaw), scale)


def lamp(x, y, yaw=0.0, power=260.0):
    """A street lamp that is lit."""
    put("LAMP", x, y, yaw)
    light("POINT", (x, y, 4.05), power, WARM, 0.12)


def light(kind, at, power, colour=WARM, size=0.1, towards=None, angle=50, blend=0.6):
    d = bpy.data.lights.new("light", kind)
    d.energy, d.color = power, colour
    if kind == "AREA":
        d.size = size
    else:
        d.shadow_soft_size = size
    if kind == "SPOT":
        d.spot_size, d.spot_blend = math.radians(angle), blend
    o = c.link(bpy.data.objects.new("light", d))
    o.location = at
    if towards is not None:
        o.rotation_euler = (Vector(towards) - Vector(at)).to_track_quat("-Z", "Y").to_euler()
    o.visible_camera = False
    return o


def vehicle(name, x, y, yaw=0.0, lights=True, brake=False, roll=0.0):
    """The detailed model of a vehicle, on its wheels, with its lamps lit. Returns its actor-less parent."""
    car = importlib.import_module(name)
    atlas = kit.Atlas(car.regions(), getattr(car, "SIZE", 1024))
    high = kit.Car("high", atlas, car.GRID, car.PAINTS)
    car.build(high)
    parent = c.link(bpy.data.objects.new(name, None))
    parent.matrix_world = Matrix.Translation((x, y, 0)) @ Matrix.Rotation(math.radians(yaw), 4, "Z") @ Matrix.Rotation(math.radians(roll), 4, "Y")
    for layer, objs in high.layers.items():
        for o in objs:
            if layer in ("wheel", "wheel2"):        # the one that is photographed for the game stands up in the air
                bpy.data.objects.remove(o)
            else:
                o.parent = parent
    glow = {"lampglass": (1.0, 0.86, 0.62)} if lights else {}
    for key, m in high.materials.items():
        colour = glow.get(key)
        strength = 9.0
        if (brake or lights) and key.startswith("brake"):
            colour, strength = (1.0, 0.03, 0.02), 9.0 if brake else 2.5
        if colour:
            bsdf = m.node_tree.nodes["Principled BSDF"]
            bsdf.inputs["Emission Color"].default_value = (*colour, 1)
            bsdf.inputs["Emission Strength"].default_value = strength
    if lights:
        # Each lamp glass throws a beam from just before its middle.
        for layer, objs in high.layers.items():
            for o in objs if layer not in ("wheel", "wheel2") else ():
                if not any(s.material and s.material == high.materials.get("lampglass") for s in o.material_slots):
                    continue
                bpy.context.view_layer.update()
                box = [o.matrix_world @ Vector(q) for q in o.bound_box]
                mid = sum(box, Vector()) / 8
                ahead = parent.matrix_world.to_3x3() @ Vector((0, 1, 0))
                light("SPOT", mid + ahead * 0.25, 75.0, (1.0, 0.84, 0.6), 0.05, mid + ahead * 12 - Vector((0, 0, 0.8)), 46)
    return parent


def camera(eye, target, lens=35.0, focus=None, fstop=2.0, roll=0.0, move=(0, 0)):
    """``move`` slides the picture by pixels of 640 x 480, right and down, to where the menus' panels leave it free."""
    d = bpy.data.cameras.new("cam")
    d.lens, d.clip_end = lens, 500
    d.shift_x, d.shift_y = -move[0] / 640, move[1] / 640
    o = c.link(bpy.data.objects.new("cam", d))
    o.matrix_world = (Matrix.Translation(Vector(eye)) @ (Vector(target) - Vector(eye)).to_track_quat("-Z", "Y").to_matrix().to_4x4()
                      @ Matrix.Rotation(math.radians(roll), 4, "Z"))
    if focus is not None:
        d.dof.use_dof, d.dof.focus_distance, d.dof.aperture_fstop = True, focus, fstop
    bpy.context.scene.camera = o


# --- the pictures ------------------------------------------------------------

def village(length=3):
    """Both sides of the street, the church at its end, and lamps."""
    floor("COBBLE", 3.0, wet=0.75)
    for k, (left, right) in enumerate((("HOUSE1", "HOUSE2B"), ("HOUSE3", "SHOP"), ("HOUSE2", "HOUSE1B"), ("COTTAGE", "HOUSE3"))[:length + 1]):
        put(left, -11.0, 6 + 14 * k, 90)
        put(right, 11.0, 2 + 14 * k, -90)
    for y in (2, 17, 32):
        lamp(-5.2, y, 90)
        lamp(5.2, y + 6, -90)
    put("CHURCH", -3.0, 72.0, 180)
    for k in range(14):
        put("SPRUCE1" if k % 3 else "LIME1", -46 + 7 * k, 90 + 6 * math.sin(k * 2.3), 40 * k, 0, 1.2)


def street():
    """The coupe leads, the off-roader and the fire engine are after it."""
    dusk(0.9)
    village()
    vehicle("coupe", 0.9, 1.0, 180 - 24)
    vehicle("offroad", -2.2, 10.5, 180 + 6)
    vehicle("firetrk", 2.6, 17.5, 180 - 3)
    light("AREA", (-7, -9, 6), 900, (0.55, 0.66, 1.0), 4, (0.5, 1, 0.5))
    camera((-2.6, -6.4, 0.75), (0.1, 3.0, 1.35), 28, focus=7.6, fstop=2.8, roll=-3, move=(140, -112))


def chase():
    """From behind: the coupe brakes for the bend, into the evening sky."""
    dusk(1.0)
    village()
    vehicle("coupe", 0.4, 1.0, -12, brake=True)
    vehicle("roadster", -2.4, 13.0, -4)
    light("AREA", (6, -9, 6), 900, (0.55, 0.66, 1.0), 4, (0.5, 1, 0.5))
    camera((2.6, -6.0, 1.0), (-0.3, 3.0, 1.5), 30, focus=6.6, fstop=2.8, roll=2, move=(-118, 20))


def garage():
    """An old brick workshop at night, with room in the middle for the picture of a car."""
    dusk(0.05)
    floor("SLABS", 2.6, 14.0, wet=0.35, tint=0.75)
    wall = [c.material("wall", image=modelkit.picture("BRICK")[..., :3] * 0.8, rough=0.9), c.material("beam", (0.10, 0.07, 0.05), rough=0.7)]
    for name, a, b in (("back", (-9, 7), (9, 7)), ("left", (-7, -9), (-7, 7)), ("right", (7, 7), (7, -9))):
        n = math.dist(a, b) / 1.6
        c.mesh_object(name, [(*a, 0), (*b, 0), (*b, 5), (*a, 5)], [(0, 1, 2, 3)], uvs=[(0, 0), (n, 0), (n, 3), (0, 3)], materials=[wall[0]])
    for k in range(5):
        y = -5 + 2.8 * k
        c.mesh_object("beam", [(x, y + d, z) for z in (3.7, 4.0) for x in (-7, 7) for d in (0, 0.25)],
                      [(0, 1, 3, 2), (4, 6, 7, 5), (0, 2, 6, 4), (1, 5, 7, 3)], materials=[wall[1]])
    c.mesh_object("roof", [(-9, -9, 5), (9, -9, 5), (9, 9, 5), (-9, 9, 5)], [(0, 3, 2, 1)], materials=[wall[1]])
    for x, y, name, yaw in ((-5.6, 5.9, "BARREL", 0), (-4.8, 6.2, "BARREL", 50), (-5.3, 5.0, "BARREL", 20), (5.7, 5.9, "CRATE", 12), (4.8, 6.1, "CRATE", -8),
                            (5.8, 4.7, "CRATE", 30), (-6.2, 3.4, "WOODPILE", 90), (4.0, 6.2, "TOOLBOX", 15), (6.2, 3.3, "TOOLBOX", 70), (2.9, 6.5, "BIN", 0)):
        put(name, x, y, yaw)
    put("CRATE", 5.3, 5.9, 25, 0.62)
    vehicle("roadster", -4.6, 1.0, 180 + 38, lights=False)
    vehicle("tractor", 5.1, 1.4, 180 - 34, lights=False)
    for x, y, power in ((0, 2.6, 700), (-4.4, 0.8, 520), (4.6, 1.0, 520)):
        light("SPOT", (x, y, 3.6), power, WARM, 0.10, (x, y + 0.2, 0), 88, 0.8)
        c.mesh_object("bulb", [(x + 0.14 * math.cos(q), y + 0.14 * math.sin(q), 3.62) for q in np.linspace(0, 6.28, 13)[:-1]], [tuple(range(12))[::-1]],
                      materials=[c.material("bulb", WARM, emit=25)])
    for x in (-4, 0, 4):
        light("AREA", (x, 4.6, 3.4), 190, WARM, 1.5, (x, 7, 1.6))
    light("AREA", (0, -8, 4), 420, (0.5, 0.62, 1.0), 5, (0, 3, 0.6))
    camera((0, -6.4, 1.55), (0, 3.0, 1.35), 26)


def loading():
    """The whole field comes at us, the sky above them free for the title."""
    dusk(1.0)
    village()
    for name, x, y, yaw in (("coupe", -0.3, 0.0, 180 - 8), ("offroad", -2.9, 4.6, 180 + 5), ("micro", 2.0, 5.0, 180 - 6), ("firetrk", -0.9, 13.0, 180 + 2),
                            ("camper", 2.9, 12.0, 180 - 4), ("tractor", -4.0, 14.5, 180 + 8)):
        vehicle(name, x, y, yaw)
    light("AREA", (-6, -10, 6), 900, (0.55, 0.66, 1.0), 4, (0.0, 1, 0.5))
    camera((-1.0, -6.6, 0.85), (-0.45, 3.0, 2.3), 29, focus=8.0, fstop=4.0)


SCENES = {"street": street, "chase": chase, "garage": garage, "loading": loading}


def grade(img, exposure=1.0, bloom=0.10, vignette=0.45, sat=1.08):
    """From light to picture: the glow round lamps, a film's shoulder, darker corners."""
    from scipy.ndimage import gaussian_filter
    img = np.maximum(img[..., :3], 0) * exposure
    h, w = img.shape[:2]
    bright = np.minimum(np.maximum(img - 0.9, 0), 12)
    halo = sum(np.dstack([gaussian_filter(bright[..., k], s * w / 640) for k in range(3)]) * f for s, f in ((3, 1.0), (12, 1.6), (40, 2.2)))
    img = img + bloom * halo
    y, x = np.mgrid[0:h, 0:w]
    r = np.hypot((x + 0.5) / w - 0.5, (y + 0.5) / h - 0.5) / 0.707
    img = img * (1 - vignette * smoothstep(0.35, 1.05, r))[..., None]
    grey = img.mean(-1, keepdims=True)
    img = np.maximum(grey + (img - grey) * sat, 0)
    return np.clip(img * (2.51 * img + 0.03) / (img * (2.43 * img + 0.59) + 0.14), 0, 1)     # ACES, fitted by Narkowicz


def write(path, lin):
    """An RGB picture; the generator turns it into the game's formats."""
    from PIL import Image
    os.makedirs(os.path.dirname(path), exist_ok=True)
    Image.fromarray(np.round(c.to_srgb(lin) * 255).astype(np.uint8)).save(path, optimize=True)
    print("wrote", path, os.path.getsize(path) // 1024, "KB", flush=True)


def main(args):
    draft = "--draft" in args
    out = args[args.index("--out") + 1] if "--out" in args else ASSETS
    names = [a for a in args if not a.startswith("--") and a != out]
    for name in names or list(SCENES) + list(drivers.DRIVERS):
        if name in drivers.DRIVERS:
            write(os.path.join(out, name.lower() + ".png"), np.clip(drivers.portrait(name, 24 if draft else 128), 0, 1))
            continue
        s = c.reset(samples=24 if draft else 96, sun=0)
        s.cycles.max_bounces = 5
        s.cycles.sample_clamp_indirect = 4.0
        s.render.film_transparent = False
        SCENES[name]()
        size = (320, 240) if draft else (1280, 960)
        img = grade(c.render(*size))
        if not draft:
            img = img.reshape(480, 2, 640, 2, 3).mean(axis=(1, 3))
        write(os.path.join(out, name + ".png"), img)


if __name__ == "__main__":
    main(sys.argv[1:])
