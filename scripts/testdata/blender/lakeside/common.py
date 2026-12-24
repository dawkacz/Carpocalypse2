"""Shared helpers of the lakeside scripts: noise, Cycles renders, PNG output.

These scripts need Blender's Python (``bpy``), numpy and Pillow. They only
produce what is committed below ``assets/``; generating DATA never runs them.

Units in here are metres of the modelled thing ("design metres"). The track
code turns them into game units with ``lakeside.constants.METRE``.
"""
import math
import os
import struct
import sys
import tempfile
import zlib

import bpy
import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
TESTDATA = os.path.dirname(os.path.dirname(HERE))
REPO = os.path.dirname(os.path.dirname(TESTDATA))
TRACK_ASSETS = os.path.join(REPO, "assets", "tracks", "lakeside")
sys.path.insert(0, TESTDATA)


# --- periodic noise -------------------------------------------------------

def rng(seed):
    """A reproducible random generator."""
    return np.random.default_rng(seed)


def fft_noise(size, seed, beta=2.0, low=1, high=None):
    """Tileable noise with a 1/f^(beta/2) spectrum, scaled to mean 0, std 1.

    ``low`` and ``high`` limit the waves per tile, so the caller picks the
    scale of the pattern. ``size`` is one side or (height, width).
    """
    h, w = (size, size) if np.isscalar(size) else size
    fy = np.fft.fftfreq(h) * h
    fx = np.fft.rfftfreq(w) * w
    f = np.hypot(fy[:, None], fx[None, :])
    amp = np.where(f > 0, 1.0 / np.maximum(f, 1e-6) ** (beta / 2), 0.0)
    amp[f < low] = 0
    if high:
        amp[f > high] = 0
    r = rng(seed)
    spec = amp * np.exp(2j * np.pi * r.random(f.shape))
    out = np.fft.irfft2(spec, s=(h, w))
    return (out - out.mean()) / (out.std() + 1e-12)


def worley(size, points, k=2, stretch=(1.0, 1.0)):
    """Distances from every pixel to its ``k`` nearest points on a torus.

    ``points`` are (x, y) in 0..1. Returns (distances [h, w, k] in tile
    lengths, index of the nearest point [h, w]).
    """
    from scipy.spatial import cKDTree
    h, w = (size, size) if np.isscalar(size) else size
    pts = np.asarray(points) * stretch
    tree = cKDTree(np.mod(pts, stretch), boxsize=stretch)
    ys, xs = np.mgrid[0:h, 0:w]
    q = np.stack([(xs + 0.5) / w * stretch[0], (ys + 0.5) / h * stretch[1]], -1)
    d, i = tree.query(q.reshape(-1, 2), k=k, workers=-1)
    return d.reshape(h, w, k), i.reshape(h, w, k)[..., 0]


def relaxed_points(n, seed, steps=6):
    """``n`` evenly spread random points on the unit torus (Lloyd steps)."""
    pts = rng(seed).random((n, 2))
    res = 384
    ys, xs = np.mgrid[0:res, 0:res]
    q = np.stack([(xs + 0.5) / res, (ys + 0.5) / res], -1).reshape(-1, 2)
    from scipy.spatial import cKDTree
    for _ in range(steps):
        _, i = cKDTree(pts % 1.0, boxsize=1.0).query(q, workers=-1)
        d = (q - pts[i] + 0.5) % 1.0 - 0.5
        cnt = np.maximum(np.bincount(i, minlength=n), 1)
        pts = (pts + np.stack([np.bincount(i, d[:, c], n) / cnt for c in (0, 1)], -1)) % 1.0
    return pts


def smoothstep(a, b, x):
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


def srgb(hex_colour):
    """0xRRGGBB (as seen on a screen) -> linear RGB array."""
    c = np.array([(hex_colour >> s) & 0xFF for s in (16, 8, 0)], float) / 255
    return np.where(c <= 0.04045, c / 12.92, ((c + 0.055) / 1.055) ** 2.4)


def to_srgb(lin):
    """Linear float image -> sRGB 0..1."""
    lin = np.clip(lin, 0, 1)
    return np.where(lin <= 0.0031308, lin * 12.92, 1.055 * lin ** (1 / 2.4) - 0.055)


def mix(a, b, t):
    """Blend colours or images; ``t`` is an [h, w] mask."""
    t = np.asarray(t)[..., None]
    return np.asarray(a) * (1 - t) + np.asarray(b) * t


# --- Blender --------------------------------------------------------------

def reset(samples=48, sky=0.75, sun=0.3, sun_dir=(-0.35, 0.45, 0.82), sun_angle=25):
    """Empty scene with Cycles, a white sky and a wide soft sun.

    The light sums to about 1, so a flat face comes out in its own albedo:
    the game adds its sunlight on top of the texture, and the bake only
    contributes the shading of the relief (gaps, eaves, recesses).
    """
    bpy.ops.wm.read_factory_settings(use_empty=True)
    s = bpy.context.scene
    s.render.engine = "CYCLES"
    s.cycles.device = "CPU"
    s.cycles.samples = samples
    s.cycles.use_adaptive_sampling = True
    s.cycles.use_denoising = True
    s.cycles.max_bounces = 6
    s.cycles.transparent_max_bounces = 24
    s.view_settings.view_transform = "Raw"
    s.render.film_transparent = True
    s.render.threads_mode = "AUTO"
    s.render.image_settings.file_format = "OPEN_EXR"
    s.render.image_settings.color_mode = "RGBA"
    s.render.image_settings.color_depth = "32"
    w = bpy.data.worlds.new("sky")
    s.world = w
    w.use_nodes = True
    bg = w.node_tree.nodes.get("Background") or w.node_tree.nodes.new("ShaderNodeBackground")
    bg.inputs[0].default_value = (0.96, 0.98, 1.0, 1)
    bg.inputs[1].default_value = sky
    out = w.node_tree.nodes.get("World Output") or w.node_tree.nodes.new("ShaderNodeOutputWorld")
    w.node_tree.links.new(bg.outputs[0], out.inputs[0])
    if sun:
        d = bpy.data.lights.new("sun", "SUN")
        d.energy = sun * math.pi / (np.array(sun_dir)[2] / np.linalg.norm(sun_dir))
        d.angle = math.radians(sun_angle)
        d.color = (1.0, 0.97, 0.9)
        o = bpy.data.objects.new("sun", d)
        from mathutils import Vector
        o.rotation_euler = Vector(sun_dir).to_track_quat("Z", "Y").to_euler()
        s.collection.objects.link(o)
    return s


def link(obj):
    bpy.context.scene.collection.objects.link(obj)
    return obj


def mesh_object(name, verts, faces, uvs=None, materials=(), face_materials=None, smooth=False):
    """A mesh object from lists; ``uvs`` is one (u, v) per vertex."""
    me = bpy.data.meshes.new(name)
    me.from_pydata([tuple(map(float, v)) for v in verts], [], [tuple(map(int, f)) for f in faces])
    for m in materials:
        me.materials.append(m)
    if face_materials is not None:
        me.polygons.foreach_set("material_index", np.asarray(face_materials, np.int32))
    if uvs is not None:
        layer = me.uv_layers.new(name="UVMap")
        idx = np.empty(len(me.loops), np.int32)
        me.loops.foreach_get("vertex_index", idx)
        layer.data.foreach_set("uv", np.asarray(uvs, np.float32)[idx].ravel())
    if smooth:
        me.polygons.foreach_set("use_smooth", np.ones(len(me.polygons), bool))
    me.update()
    return link(bpy.data.objects.new(name, me))


def material(name, colour=(0.5, 0.5, 0.5), rough=0.8, metal=0.0, image=None, spec=0.3, emit=0.0,
             alpha_image=False, translucent=0.0):
    """A principled material. ``image`` is an [h, w, 3|4] linear float array
    or a bpy image; ``translucent`` adds light shining through (leaves)."""
    m = bpy.data.materials.new(name)
    m.use_nodes = True
    nt = m.node_tree
    bsdf = nt.nodes.get("Principled BSDF")
    if bsdf is None:
        nt.nodes.clear()
        bsdf = nt.nodes.new("ShaderNodeBsdfPrincipled")
        o = nt.nodes.new("ShaderNodeOutputMaterial")
        nt.links.new(bsdf.outputs[0], o.inputs[0])
    out = next(n for n in nt.nodes if n.type == "OUTPUT_MATERIAL")
    bsdf.inputs["Base Color"].default_value = (*colour, 1)
    bsdf.inputs["Roughness"].default_value = rough
    bsdf.inputs["Metallic"].default_value = metal
    bsdf.inputs["Specular IOR Level"].default_value = spec
    if emit:
        bsdf.inputs["Emission Color"].default_value = (*colour, 1)
        bsdf.inputs["Emission Strength"].default_value = emit
    tex = None
    if image is not None:
        tex = nt.nodes.new("ShaderNodeTexImage")
        tex.image = image if isinstance(image, bpy.types.Image) else image_from(name, image)
        nt.links.new(tex.outputs[0], bsdf.inputs["Base Color"])
        if alpha_image:
            nt.links.new(tex.outputs[1], bsdf.inputs["Alpha"])
    if translucent:
        tr = nt.nodes.new("ShaderNodeBsdfTranslucent")
        tr.inputs[0].default_value = (*(np.clip(np.array(colour) * (1.1, 1.25, 0.6), 0, 1)), 1)
        if tex:
            nt.links.new(tex.outputs[0], tr.inputs[0])
        mx = nt.nodes.new("ShaderNodeMixShader")
        mx.inputs[0].default_value = translucent
        nt.links.new(bsdf.outputs[0], mx.inputs[1])
        nt.links.new(tr.outputs[0], mx.inputs[2])
        nt.links.new(mx.outputs[0], out.inputs[0])
        if tex and alpha_image:
            tp = nt.nodes.new("ShaderNodeBsdfTransparent")
            m2 = nt.nodes.new("ShaderNodeMixShader")
            nt.links.new(tex.outputs[1], m2.inputs[0])
            nt.links.new(tp.outputs[0], m2.inputs[1])
            nt.links.new(mx.outputs[0], m2.inputs[2])
            nt.links.new(m2.outputs[0], out.inputs[0])
    return m


def image_from(name, array):
    """A linear float bpy image from an [h, w, 3|4] array, row 0 at the top."""
    h, w = array.shape[:2]
    im = bpy.data.images.new(name, w, h, alpha=True, float_buffer=True)
    im.colorspace_settings.name = "Non-Color"
    px = np.ones((h, w, 4), np.float32)
    px[..., :array.shape[2]] = array
    im.pixels.foreach_set(px[::-1].ravel())
    im.pack()
    return im


def ortho_camera(centre, width, direction="top", height=None, dist=50.0):
    """An orthographic camera looking at ``centre``.

    ``direction``: "top" looks down with +y up in the picture; "front" looks
    along +y with +z up (a facade standing in the xz plane, seen from -y).
    ``width`` is the picture's longer side in metres.
    """
    cam = bpy.data.cameras.new("cam")
    cam.type = "ORTHO"
    cam.ortho_scale = max(width, height or width)
    cam.clip_end = dist * 4
    o = link(bpy.data.objects.new("cam", cam))
    x, y, z = centre
    if direction == "top":
        o.location = (x, y, z + dist)
        o.rotation_euler = (0, 0, 0)
    elif direction == "front":
        o.location = (x, y - dist, z)
        o.rotation_euler = (math.pi / 2, 0, 0)
    else:
        raise ValueError(direction)
    bpy.context.scene.camera = o
    return o


def render(width, height):
    """Render the scene; returns a linear [h, w, 4] array, row 0 at the top."""
    s = bpy.context.scene
    s.render.resolution_x, s.render.resolution_y = width, height
    s.render.resolution_percentage = 100
    with tempfile.TemporaryDirectory() as tmp:
        s.render.filepath = os.path.join(tmp, "r.exr")
        bpy.ops.render.render(write_still=True)
        im = bpy.data.images.load(s.render.filepath)
        im.colorspace_settings.name = "Non-Color"
        px = np.empty(width * height * 4, np.float32)
        im.pixels.foreach_get(px)
        bpy.data.images.remove(im)
    return px.reshape(height, width, 4)[::-1].copy()


def render_relief(height, albedo, size_m, res, samples=48, rough=0.9, spec=0.2, **light):
    """Render a tileable height map from above.

    ``height`` [h, w] in metres and ``albedo`` [h, w, 3] linear, both
    periodic; ``size_m`` is the tile's (width, depth) in metres and ``res``
    the output (width, height) in pixels. The relief is repeated a little
    past the tile, so light and shadows also wrap around. Returns [h, w, 3].
    """
    reset(samples=samples, **light)
    w_m, h_m = size_m
    hh, ww = height.shape
    py, px = hh // 8, ww // 8
    z = np.pad(height, ((py, py), (px, px)), mode="wrap")
    a = np.pad(albedo, ((py, py), (px, px), (0, 0)), mode="wrap")
    rows, cols = z.shape
    xs = (np.arange(cols) + 0.5 - px) / ww * w_m
    ys = h_m - (np.arange(rows) + 0.5 - py) / hh * h_m
    co = np.empty((rows, cols, 3), np.float32)
    co[..., 0], co[..., 1], co[..., 2] = xs[None], ys[:, None], z
    me = bpy.data.meshes.new("relief")
    me.vertices.add(rows * cols)
    me.vertices.foreach_set("co", co.ravel())
    idx = np.arange(rows * cols, dtype=np.int32).reshape(rows, cols)
    quads = np.stack([idx[1:, :-1], idx[1:, 1:], idx[:-1, 1:], idx[:-1, :-1]], -1).reshape(-1, 4)
    me.loops.add(quads.size)
    me.loops.foreach_set("vertex_index", quads.ravel())
    me.polygons.add(len(quads))
    me.polygons.foreach_set("loop_start", np.arange(0, quads.size, 4, dtype=np.int32))
    me.polygons.foreach_set("loop_total", np.full(len(quads), 4, np.int32))
    uv = np.stack([(np.arange(cols) + 0.5)[None].repeat(rows, 0) / cols,
                   1 - (np.arange(rows) + 0.5)[:, None].repeat(cols, 1) / rows], -1).reshape(-1, 2)
    layer = me.uv_layers.new(name="UVMap")
    layer.data.foreach_set("uv", uv[quads.ravel()].astype(np.float32).ravel())
    me.polygons.foreach_set("use_smooth", np.ones(len(quads), bool))
    me.update()
    me.materials.append(material("relief", image=a, rough=rough, spec=spec))
    link(bpy.data.objects.new("relief", me))
    ortho_camera((w_m / 2, h_m / 2, 0), w_m, "top", h_m)
    return render(*res)[..., :3]


# --- output ---------------------------------------------------------------

def _png(path, width, height, rows, colour_type, palette=None, alphas=None):
    """Write a PNG with filter 0 on every row, which a few lines of standard
    Python can read back quickly (lakeside.assets.read_png)."""
    def chunk(tag, data):
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data))
    raw = b"".join(b"\0" + r for r in rows)
    out = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, colour_type, 0, 0, 0))
    if palette is not None:
        out += chunk(b"PLTE", palette)
    if alphas is not None:
        out += chunk(b"tRNS", alphas)
    out += chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b"")
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        f.write(out)


def _snap(rgb, levels):
    """Round 0..255 colours to ``levels`` steps per channel."""
    n = np.asarray(levels) - 1.0
    return np.round(np.round(np.asarray(rgb, float) / 255 * n) * 255 / n).astype(np.uint8)


RGB565, ARGB4444 = (32, 64, 32), (16, 16, 16)


def save_texture(path, lin, alpha=None, dither=True, gamma=True):
    """Write ``lin`` ([h, w, 3] linear, or sRGB 0..1 with ``gamma=False``) as
    a palette PNG whose colours are exact in the game's pixel format.

    Solid pictures get 256 colours of RGB565. With ``alpha`` [h, w] the
    picture is a cut-out (ARGB4444 in the game): 128 colours, then the same
    128 again fully clear for the holes. A hole keeps the colour of the
    nearest solid pixel, or smooth filtering would draw a dark rim.
    """
    img = to_srgb(lin[..., :3]) if gamma else np.clip(lin[..., :3], 0, 1)
    if alpha is not None:
        img = bleed(img, alpha)
    img8 = np.round(img * 255).astype(np.uint8)
    h, w = img8.shape[:2]
    n, levels = (256, RGB565) if alpha is None else (128, ARGB4444)
    sample = img8.reshape(-1, 3) if alpha is None else img8[alpha >= 0.5]
    if len(sample) > 65000:
        sample = sample[rng(0).choice(len(sample), 65000, replace=False)]
    src = Image.fromarray(sample.reshape(-1, 1, 3))
    pal = np.array(src.quantize(n, method=Image.Quantize.MEDIANCUT, kmeans=2).getpalette()).reshape(-1, 3)
    pal = np.unique(_snap(pal, levels), axis=0)
    pimg = Image.new("P", (1, 1))
    pimg.putpalette([int(c) for c in list(pal.ravel()) + list(pal[-1]) * (256 - len(pal))])
    idx = np.array(Image.fromarray(img8).quantize(
        palette=pimg, dither=Image.Dither.FLOYDSTEINBERG if dither else Image.Dither.NONE))
    idx = np.minimum(idx, len(pal) - 1)
    alphas = None
    if alpha is not None:
        from scipy.ndimage import binary_dilation
        hole = alpha < 0.5
        idx = np.where(hole & ~binary_dilation(~hole, iterations=3), 0, idx) + np.where(hole, len(pal), 0)
        alphas = b"\xff" * len(pal) + b"\0" * len(pal)
        pal = np.concatenate([pal, pal])
    idx = idx.astype(np.uint8)
    _png(path, w, h, [idx[y].tobytes() for y in range(h)], 3, pal.astype(np.uint8).tobytes(), alphas)
    return idx, pal


def bleed(rgb, alpha):
    """Spread the colour of solid pixels into the holes around them."""
    from scipy.ndimage import distance_transform_edt
    holes = alpha < 0.5
    if not holes.any() or holes.all():
        return rgb
    _, (iy, ix) = distance_transform_edt(holes, return_indices=True)
    return rgb[iy, ix]
