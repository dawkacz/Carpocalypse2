#!/usr/bin/env python3
"""Models, bakes and writes the pedestrians.

    python scripts/testdata/blender/peds/build.py [NAME ...] [--no-bake] [--show folder]

Needs Blender's Python (``bpy``), numpy, scipy and Pillow. Writes ``assets/peds/<name>/<name>.obj``: one ``o`` block
per bone in metres (x to the person's left, y up, z to the front, origin on the ground), ``# joint <bone> x y z`` lines
with the bones' joints, and ``skin.png``, the baked picture that all of it wears. ``--show`` renders the game's meshes
with that picture from the front and the side, to look at. Each person takes about a minute.
"""
import os
import sys

import bpy
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import figure  # noqa: E402
import people  # noqa: E402
from figure import c, to_blender  # noqa: E402

ASSETS = os.path.join(c.REPO, "assets", "peds")
SIZE = 512          # of the picture in the game; baked twice as large
BAKE = SIZE * 2
SAMPLES = 40
MIRROR = {"LARM": "RARM", "LFORE": "RFORE", "LLEG": "RLEG", "LSHIN": "RSHIN"}
BONES = ("PELVIS", "TORSO", "HEAD", "LARM", "LFORE", "RARM", "RFORE", "LLEG", "LSHIN", "RLEG", "RSHIN")
# The bones are baked in turns, each without the bones it is jointed to: where two overlap, the light of the rest pose
# would leave black rims that show as soon as the joint bends. Skirts come last, or everything under them is black.
TURNS = (("PELVIS", "HEAD", "LARM", "LSHIN"), ("TORSO", "LLEG", "LFORE"))
# How the limbs are held for the photograph, degrees outwards, so they do not darken what is next to them.
SPREAD = {"LARM": 38, "LFORE": 38, "LLEG": 9, "LSHIN": 9}


def spread(bone, p):
    """Points of the rest pose with the limb held away from the body."""
    if bone not in SPREAD:
        return p
    a = np.radians(SPREAD[bone])
    x0, y0, _ = people.JOINTS["LARM" if "ARM" in bone or "FORE" in bone else "LLEG"]
    x, y = p[..., 0] - x0, p[..., 1] - y0
    return np.stack([x0 + x * np.cos(a) - y * np.sin(a), y0 + x * np.sin(a) + y * np.cos(a), p[..., 2]], -1)


def bake(lofts, path):
    """Photograph the fine meshes into the texture layout."""
    s = c.reset(samples=SAMPLES, sky=0.72, sun=0.34, sun_dir=(0.0, -0.45, 0.9), sun_angle=40)
    s.cycles.max_bounces = 4
    c.mesh_object("ground", [(-5, -5, 0), (5, -5, 0), (5, 5, 0), (-5, 5, 0)], [(0, 1, 2, 3)], materials=[c.material("ground", (0.25, 0.24, 0.22))])
    target = bpy.data.images.new("bake", BAKE, BAKE, float_buffer=True, alpha=True)
    target.colorspace_settings.name = "Non-Color"
    objs, legs = [], []
    for k, loft in enumerate(lofts):
        nu, vs = figure.FINE_ROUND, np.linspace(0, 1, figure.FINE_ALONG)
        p, uv = loft.grid(nu, vs)
        # The colours: finer than the mesh, on their own picture over the loft's own 0..1.
        gu, gv = np.meshgrid((np.arange(384) + 0.5) / 384, (np.arange(384) + 0.5) / 384)
        q = loft.points(gu, gv, dent=False)
        turn = (2 * np.pi * gu + np.radians(loft.seam)) % (2 * np.pi)
        colours = np.clip(loft.paint(q, turn), 0.002, 0.93)
        m = c.material("m%d" % k, image=colours, rough=0.85, spec=0.15)
        nt = m.node_tree
        own = nt.nodes.new("ShaderNodeUVMap")
        own.uv_map = "own"
        tex = next(n for n in nt.nodes if n.type == "TEX_IMAGE")
        tex.extension = "EXTEND"
        nt.links.new(own.outputs[0], tex.inputs[0])
        into = nt.nodes.new("ShaderNodeTexImage")
        into.image = target
        nt.nodes.active = into
        x, y, w, h = loft.rect
        sheet = np.stack([(x * 2 + uv[..., 0] * w * 2) / BAKE, 1 - (y * 2 + uv[..., 1] * h * 2) / BAKE], -1).reshape(-1, 2)
        o = c.mesh_object(loft.name, to_blender(spread(loft.bone, p)).reshape(-1, 3), loft.faces(nu, len(vs)), uvs=sheet, materials=[m], smooth=True)
        layer = o.data.uv_layers.new(name="own")
        idx = np.empty(len(o.data.loops), np.int32)
        o.data.loops.foreach_get("vertex_index", idx)
        flipped = np.stack([uv[..., 0], 1 - uv[..., 1]], -1).reshape(-1, 2)
        layer.data.foreach_set("uv", flipped.astype(np.float32)[idx].ravel())
        o.data.uv_layers.active = o.data.uv_layers["UVMap"]
        turn_ = 2 if loft.name == "skirt" else 0 if loft.bone in TURNS[0] else 1
        objs.append((turn_, o))
        if loft.twin:           # the other arm and leg, for the shadows
            other = o.copy()
            other.scale = (-1, 1, 1)
            objs.append((turn_ + 10, c.link(other)))
            legs.append(other)
        if loft.bone in ("LLEG", "LSHIN"):
            legs.append(o)
    s.render.bake.margin = 6
    for turn_ in range(3):
        now = [o for k, o in objs if k == turn_]
        if not now:
            continue
        for k, o in objs:
            # The spread legs would come through the skirt.
            o.hide_render = o in legs if turn_ == 2 else k % 10 != turn_
            o.select_set(o in now)
        bpy.context.view_layer.objects.active = now[0]
        s.render.bake.use_clear = turn_ == 0
        bpy.ops.object.bake(type="COMBINED", pass_filter={"DIRECT", "INDIRECT", "DIFFUSE"})
    px = np.empty(BAKE * BAKE * 4, np.float32)
    target.pixels.foreach_get(px)
    px = px.reshape(BAKE, BAKE, 4)[::-1]
    small = px.reshape(SIZE, 2, SIZE, 2, 4).mean((1, 3))[..., :3]
    c.save_texture(path, np.clip(small * 1.12, 0, 1))


def triangles(name):
    """{bone: triangles} of the game's mesh, in metres of the finished body, and the joints."""
    body, lofts = people.person(name)
    figure.layout(lofts, SIZE)
    k = body.tall
    out = {b: [] for b in BONES}
    for loft in lofts:
        tris = figure.coarse(loft, SIZE)
        out[loft.bone] += tris
        if loft.twin:
            out[MIRROR[loft.bone]] += [[((-p[0], p[1], p[2]), t) for p, t in (tri[0], tri[2], tri[1])] for tri in tris]
    out = {b: [[(tuple(q * k for q in p), t) for p, t in tri] for tri in tris] for b, tris in out.items()}
    joints = {b: tuple(q * k for q in people.JOINTS[b]) for b in people.JOINTS}
    joints.update({MIRROR[b]: (-joints[b][0], joints[b][1], joints[b][2]) for b in MIRROR})
    return out, joints, lofts


def write_obj(path, name, parts, joints):
    lines = ["# %s: made by scripts/testdata/blender/peds/build.py" % name]
    lines += ["# joint %s %.4f %.4f %.4f" % ((b,) + tuple(joints[b])) for b in BONES]
    v = vt = 0
    for bone in BONES:
        lines += ["o " + bone, "usemtl SKIN", "s 1"]
        points, coords, faces = {}, {}, []
        for tri in parts[bone]:
            f = []
            for p, t in tri:
                p, t = "%.4f %.4f %.4f" % p, "%.5f %.5f" % t
                f.append("%d/%d" % (v + 1 + points.setdefault(p, len(points)), vt + 1 + coords.setdefault(t, len(coords))))
            if len({q.split("/")[0] for q in f}) == 3:
                faces.append("f " + " ".join(f))
        lines += ["v " + p for p in points] + ["vt " + t for t in coords] + faces
        v, vt = v + len(points), vt + len(coords)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="ascii") as f:
        f.write("\n".join(lines) + "\n")
    print(name, sum(len(p) for p in parts.values()), "triangles", flush=True)


def show(name, folder):
    """The game's mesh with its picture, front, side and back."""
    parts, _, _ = triangles(name)
    c.reset(samples=24, sky=0.8, sun=0.35, sun_dir=(0.4, -0.6, 0.8))
    m = c.material("skin", rough=1.0, spec=0.0)
    nt = m.node_tree
    tex = nt.nodes.new("ShaderNodeTexImage")
    tex.image = bpy.data.images.load(os.path.join(ASSETS, name.lower(), "skin.png"))
    nt.links.new(tex.outputs[0], nt.nodes["Principled BSDF"].inputs["Base Color"])
    for i, turn in enumerate((0, 55, 90, 180)):
        a = np.radians(turn)
        rot = np.array([[np.cos(a), 0, np.sin(a)], [0, 1, 0], [-np.sin(a), 0, np.cos(a)]])
        pts, uvs, faces = [], [], []
        for tris in parts.values():
            for tri in tris:
                faces.append(tuple(range(len(pts), len(pts) + 3)))
                pts += [rot @ np.array(p) + (i * 0.95, 0, 0) for p, _ in tri]
                uvs += [(t[0], 1 - t[1]) for _, t in tri]
        c.mesh_object("p%d" % i, to_blender(np.array(pts)), faces, uvs=uvs, materials=[m])
    c.ortho_camera((1.42, 0, 0.95), 3.8, "front", 1.95)
    img = c.render(1140, 585)
    from PIL import Image
    rgb = c.to_srgb(img[..., :3] + np.array([0.25, 0.3, 0.36]) * (1 - img[..., 3:]))
    os.makedirs(folder, exist_ok=True)
    Image.fromarray((rgb * 255).astype(np.uint8)).save(os.path.join(folder, name.lower() + ".png"))


def main(args):
    folder = args.pop(args.index("--show") + 1) if "--show" in args else None
    names = [a for a in args if not a.startswith("-")] or list(people.PEOPLE)
    for name in names:
        parts, joints, lofts = triangles(name)
        d = os.path.join(ASSETS, name.lower())
        write_obj(os.path.join(d, name.lower() + ".obj"), name, parts, joints)
        if "--no-bake" not in args:
            bake(lofts, os.path.join(d, "skin.png"))
        if folder:
            show(name, folder)


if __name__ == "__main__":
    main(sys.argv[1:])
