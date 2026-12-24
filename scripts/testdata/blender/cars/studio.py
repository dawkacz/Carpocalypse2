"""The photographer's studio of the vehicle kit: materials, light, pictures.

Every photograph on a vehicle's atlas is an orthographic Cycles render of
the high-poly model under an open sky, over grey ground. The light is
mirrored left and right, because one side's picture is worn by both. The
game adds its own sun on top, so the light is soft and sums to about 1.
"""
import math
import os

import bpy
import numpy as np
from mathutils import Matrix, Vector

from kit import VIEWS, c
from common import fft_noise, mix, smoothstep, srgb

SKY = ((0.00, (0.10, 0.095, 0.085)), (0.44, (0.23, 0.22, 0.20)), (0.495, (0.33, 0.33, 0.31)), (0.515, (0.95, 0.97, 1.0)),
       (0.60, (0.90, 0.95, 1.0)), (1.0, (0.62, 0.74, 0.92)))


def material(name, look):
    """A Cycles material from a paint entry: (0xRRGGBB, kind[, options])."""
    colour, kind = look[:2]
    opt = look[2] if len(look) > 2 else {}
    rough, metal, coat, spec = {
        "paint": (0.42, 0.0, 1.0, 0.45), "matt": (0.75, 0.0, 0.0, 0.25), "plastic": (0.45, 0.0, 0.0, 0.4), "rubber": (0.8, 0.0, 0.0, 0.2),
        "chrome": (0.10, 1.0, 0.0, 0.5), "steel": (0.38, 1.0, 0.0, 0.5), "satin": (0.30, 0.55, 0.3, 0.5), "cloth": (0.95, 0.0, 0.0, 0.1),
        "leather": (0.5, 0.0, 0.0, 0.35), "lens": (0.08, 0.0, 1.0, 0.6), "wood": (0.5, 0.0, 0.3, 0.3), "glass": (0.02, 0.0, 0.0, 0.5),
        "glow": (0.3, 0.0, 0.0, 0.3)}[kind]
    m = c.material(name, tuple(srgb(colour)), rough=opt.get("rough", rough), metal=metal, spec=spec, emit=opt.get("emit", 0.0))
    nt = m.node_tree
    bsdf = nt.nodes.get("Principled BSDF")
    out = next(n for n in nt.nodes if n.type == "OUTPUT_MATERIAL")
    bsdf.inputs["Coat Weight"].default_value = coat
    bsdf.inputs["Coat Roughness"].default_value = 0.04
    if kind in ("paint", "plastic", "matt", "steel", "satin", "wood", "leather"):
        bevel = nt.nodes.new("ShaderNodeBevel")      # light catches every edge
        bevel.samples = 4
        bevel.inputs["Radius"].default_value = 0.004
        nt.links.new(bevel.outputs[0], bsdf.inputs["Normal"])
        nt.links.new(bevel.outputs[0], bsdf.inputs["Coat Normal"])
    if "above" in opt:                               # two-tone: another colour above some height
        height, other = opt["above"]
        geo = nt.nodes.new("ShaderNodeNewGeometry")
        sep = nt.nodes.new("ShaderNodeSeparateXYZ")
        gt = nt.nodes.new("ShaderNodeMath")
        gt.operation = "GREATER_THAN"
        gt.inputs[1].default_value = height
        two = nt.nodes.new("ShaderNodeMix")
        two.data_type = "RGBA"
        sockets = {q.identifier: q for q in two.inputs}
        sockets["A_Color"].default_value, sockets["B_Color"].default_value = (*srgb(colour), 1), (*srgb(other), 1)
        nt.links.new(geo.outputs["Position"], sep.inputs[0])
        nt.links.new(sep.outputs["Z"], gt.inputs[0])
        nt.links.new(gt.outputs[0], sockets["Factor_Float"])
        nt.links.new({q.identifier: q for q in two.outputs}["Result_Color"], bsdf.inputs["Base Color"])
    grain = opt.get("grain", {"cloth": 0.18, "rubber": 0.12, "leather": 0.10, "steel": 0.10}.get(kind, 0.0))
    if grain or kind == "wood":
        tc = nt.nodes.new("ShaderNodeTexCoord")
        mp = nt.nodes.new("ShaderNodeMapping")
        mp.inputs["Scale"].default_value = opt.get("stretch", (1.5, 40, 40) if kind == "wood" else (1, 1, 1))
        no = nt.nodes.new("ShaderNodeTexNoise")
        no.inputs["Scale"].default_value = opt.get("scale", 3 if kind == "wood" else 60)
        no.inputs["Detail"].default_value = 5
        hs = nt.nodes.new("ShaderNodeHueSaturation")
        hs.inputs["Color"].default_value = (*srgb(colour), 1)
        ma = nt.nodes.new("ShaderNodeMapRange")
        g = grain or 0.35
        ma.inputs["From Min"].default_value, ma.inputs["From Max"].default_value = 0.3, 0.7
        ma.inputs["To Min"].default_value, ma.inputs["To Max"].default_value = 1 - g, 1 + g
        nt.links.new(tc.outputs["Object"], mp.inputs[0])
        nt.links.new(mp.outputs[0], no.inputs["Vector"])
        nt.links.new(no.outputs[0], ma.inputs[0])
        nt.links.new(ma.outputs[0], hs.inputs["Value"])
        nt.links.new(hs.outputs[0], bsdf.inputs["Base Color"])
    if kind == "lens":                               # ribbed moulding of a lamp glass
        tc = nt.nodes.new("ShaderNodeTexCoord")
        wa = nt.nodes.new("ShaderNodeTexWave")
        wa.wave_type, wa.bands_direction = "BANDS", opt.get("ribs", "X")
        wa.inputs["Scale"].default_value = opt.get("scale", 22)
        bu = nt.nodes.new("ShaderNodeBump")
        bu.inputs["Strength"].default_value, bu.inputs["Distance"].default_value = 0.35, 0.004
        nt.links.new(tc.outputs["Object"], wa.inputs["Vector"])
        nt.links.new(wa.outputs["Fac"], bu.inputs["Height"])
        nt.links.new(bu.outputs[0], bsdf.inputs["Normal"])
        m["colour"] = [float(q) for q in srgb(colour)]
    if kind == "glass":
        tr = nt.nodes.new("ShaderNodeBsdfTransparent")
        tr.inputs[0].default_value = (*srgb(colour), 1)
        gl = nt.nodes.new("ShaderNodeBsdfGlossy")
        gl.inputs["Roughness"].default_value = 0.02
        fr = nt.nodes.new("ShaderNodeFresnel")
        fr.inputs[0].default_value = 1.55
        mx = nt.nodes.new("ShaderNodeMixShader")
        nt.links.new(fr.outputs[0], mx.inputs[0])
        nt.links.new(tr.outputs[0], mx.inputs[1])
        nt.links.new(gl.outputs[0], mx.inputs[2])
        nt.links.new(mx.outputs[0], out.inputs[0])
    return m


def scene(samples=64, ground=0.0, visible=False):
    """An empty studio: sky, a high soft sun and the ground."""
    s = c.reset(samples=samples, sky=1.0, sun=0.30, sun_dir=(0.0, 0.10, 1.0), sun_angle=50)
    s.cycles.max_bounces = 8
    nt = s.world.node_tree
    bg = nt.nodes["Background"]
    tc = nt.nodes.new("ShaderNodeTexCoord")
    sx = nt.nodes.new("ShaderNodeSeparateXYZ")
    ma = nt.nodes.new("ShaderNodeMapRange")
    ma.inputs["From Min"].default_value = -1.0
    ra = nt.nodes.new("ShaderNodeValToRGB")
    el = ra.color_ramp.elements
    while len(el) < len(SKY):
        el.new(0.5)
    for e, (at, rgb) in zip(el, SKY):
        e.position, e.color = at, (*rgb, 1)
    nt.links.new(tc.outputs["Generated"], sx.inputs[0])
    nt.links.new(sx.outputs["Z"], ma.inputs[0])
    nt.links.new(ma.outputs[0], ra.inputs[0])
    nt.links.new(ra.outputs[0], bg.inputs[0])
    bg.inputs[1].default_value = 0.78
    g = c.mesh_object("ground", [(-30, -30, ground), (30, -30, ground), (30, 30, ground), (-30, 30, ground)], [(0, 1, 2, 3)],
                      materials=[c.material("ground", (0.20, 0.195, 0.185) if not visible else (0.30, 0.30, 0.29), rough=0.9)])
    g.visible_camera = visible
    return s


def look_at(eye, target, ortho=None, lens=50):
    """A camera in vehicle space."""
    e, t = (Vector((p[0], -p[2], p[1])) for p in (eye, target))
    cam = bpy.data.cameras.new("cam")
    cam.lens, cam.clip_end = lens, 400
    if ortho:
        cam.type, cam.ortho_scale = "ORTHO", ortho
    o = c.link(bpy.data.objects.new("cam", cam))
    o.matrix_world = Matrix.Translation(e) @ (t - e).to_track_quat("-Z", "Y").to_matrix().to_4x4()
    bpy.context.scene.camera = o


def show(car, layers):
    for layer, objs in car.layers.items():
        for o in objs:
            o.hide_render = layer not in layers


def shoot(region, res):
    """Render one region; linear [h, w, 4]."""
    view = region.view
    a, b = (region.a0 + region.a1) / 2, (region.b0 + region.b1) / 2
    a_axis, b_axis, up, sign = VIEWS[view]
    p = np.zeros(3)
    p[a_axis], p[b_axis] = a, b
    e = p.copy()
    e[up] = sign * 40.0
    width, height = region.a1 - region.a0, region.b1 - region.b0
    if region.turn:
        width, height = height, width
    cam = bpy.data.cameras.new("cam")
    cam.type, cam.ortho_scale, cam.clip_end = "ORTHO", max(width, height), 100
    # Exactly the region, whatever the rounding of its size in pixels.
    s = bpy.context.scene.render
    s.pixel_aspect_x, s.pixel_aspect_y = 1.0, 1.0
    px, py = width / res[0], height / res[1]
    if px > py:
        s.pixel_aspect_x = px / py
    else:
        s.pixel_aspect_y = py / px
    cam.sensor_fit = "HORIZONTAL" if width >= height else "VERTICAL"
    cam.ortho_scale = width if width >= height else height
    o = c.link(bpy.data.objects.new("cam", cam))
    right, top = {"L": ((0, 0, 1), (0, 1, 0)), "R": ((0, 0, -1), (0, 1, 0)), "F": ((-1, 0, 0), (0, 1, 0)),
                  "B": ((1, 0, 0), (0, 1, 0)), "T": ((0, 0, 1), (1, 0, 0)) if region.turn else ((1, 0, 0), (0, 0, -1))}[view]
    r, u, at = (Vector((q[0], -q[2], q[1])) for q in (right, top, e))
    o.matrix_world = Matrix.Translation(at) @ Matrix((r, u, r.cross(u))).transposed().to_4x4()
    bpy.context.scene.camera = o
    out = c.render(*res)
    s.pixel_aspect_x = s.pixel_aspect_y = 1.0
    return out


def weather(img, region, seed):
    """Road dust thrown up along the bottom of the bodywork."""
    if not region.dust or region.view == "T":
        return img
    h, w = img.shape[:2]
    y = region.b1 - (np.arange(h) + 0.5) / h * (region.b1 - region.b0)
    n = 0.8 * fft_noise((h, w), seed, 2.4, 1, 24) + 0.35 * fft_noise((h, w), seed + 9, 0.6, 20, 200)
    k = np.exp(-np.maximum(y - 0.22, 0) / 0.15)[:, None] * (0.50 + 0.12 * n) * region.dust
    k = np.clip(k + 0.02 * region.dust * (1 + n), 0, 0.8)
    return np.dstack([mix(img[..., :3], np.broadcast_to(srgb(0x8A7B66), (h, w, 3)) * 0.75, k), img[..., 3]])


def bake(car, path, samples=64):
    """Photograph every region and write the atlas."""
    atlas = car.atlas
    n = atlas.size
    sheet, mask = np.zeros((n, n, 3)), np.zeros((n, n))
    for k, (name, region) in enumerate(atlas.regions.items()):
        show(car, region.layers)
        w, h = region.pixels(atlas.ppm)
        img = shoot(region, (w, h))
        a = img[..., 3]
        img[..., :3] /= np.maximum(a, 1e-3)[..., None]
        img = weather(img, region, 60 + k)
        sheet[region.y:region.y + h, region.x:region.x + w] = img[..., :3] * region.gain
        mask[region.y:region.y + h, region.x:region.x + w] = a
    for name, k in atlas.swatches.items():
        sheet[n - 16:, 16 * k:16 * k + 16] = srgb(car.paints[name][0]) * 0.62
        mask[n - 16:, 16 * k:16 * k + 16] = 1
    sheet = c.bleed(sheet, mask)
    c.save_texture(path, sheet)
    print("baked", path, os.path.getsize(path) // 1024, "KB, %d px/m" % atlas.ppm, flush=True)


def lamps(car, box, folder, size=64):
    """Four pictures of the rear lamps: off, braking, reversing, both.

    ``box`` is (x0, x1, y0, y1) of the right-hand lamp. Lamp glasses named
    brake* and back* light up.
    """
    from kit import Region
    region = Region("B", box[0], box[1], box[2], box[3], ("body",))
    show(car, ("body",))
    for name, on in (("OFF", ()), ("BRK", ("brake",)), ("REV", ("back",)), ("BOTH", ("brake", "back"))):
        for key, m in car.materials.items():
            if key.startswith(("brake", "back")):
                b = m.node_tree.nodes["Principled BSDF"]
                b.inputs["Emission Color"].default_value = (*m["colour"], 1)
                b.inputs["Emission Strength"].default_value = 2.2 if key.startswith(tuple(on) or ("-",)) else 0.0
        img = shoot(region, (size, size))
        a = img[..., 3]
        c.save_texture(os.path.join(folder, "tail_%s.png" % name.lower()), c.bleed(img[..., :3] / np.maximum(a, 1e-3)[..., None] * 1.15, a))
    for key, m in car.materials.items():
        if key.startswith(("brake", "back")):
            m.node_tree.nodes["Principled BSDF"].inputs["Emission Strength"].default_value = 0.0


def lake(size=(1280, 800)):
    """A soft backdrop for the pictures: sky over dark woods."""
    h, w = size[1], size[0]
    y = (np.arange(h) + 0.5)[:, None] / h * np.ones((1, w))
    sky = mix(np.broadcast_to(srgb(0x7FA6CC), (h, w, 3)), np.broadcast_to(srgb(0xE6E9E6), (h, w, 3)), smoothstep(0.0, 0.5, y))
    edge = 0.42 + 0.03 * fft_noise((1, w), 5, 1.6, 1, 40)
    return mix(sky, np.broadcast_to(srgb(0x46563A), sky.shape), 0.85 * smoothstep(-0.02, 0.02, y - edge))


def picture(car, path, size, eye, target, lens=60, samples=128, shrink=1):
    """A portrait of the whole high-poly vehicle by the lake. With ``shrink``
    it is made that many times smaller and stored like a texture."""
    from PIL import Image
    show(car, tuple(q for q in car.layers if q not in ("wheel", "wheel2")))      # they stand up in the air
    look_at(eye, target, lens=lens)
    bpy.context.scene.objects["ground"].visible_camera = True
    bpy.context.scene.cycles.samples = samples
    img = c.render(*size)
    bpy.context.scene.objects["ground"].visible_camera = False
    back = lake(size)
    a = img[..., 3:4]
    out = img[..., :3] + back * (1 - a)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    if shrink > 1:
        h, w = size[1] // shrink, size[0] // shrink
        c.save_texture(path, out[:h * shrink, :w * shrink].reshape(h, shrink, w, shrink, 3).mean(axis=(1, 3)))
        return
    out = c.to_srgb(out)
    Image.fromarray(np.round(out * 255).astype(np.uint8)).save(path)
