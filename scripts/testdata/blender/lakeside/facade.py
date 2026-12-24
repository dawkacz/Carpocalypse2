"""Facades for the lakeside houses, modelled in full and baked to pictures.

A facade is a wall with real openings: windows sit in their reveals with
frames, glazing bars, sills and shutters, doors have panels and handles. All
facades of a house are laid out side by side on one sheet, rendered from the
front by Cycles and stored as the house's texture; the low-poly house then
only needs a flat quad per wall.

Facade space: x to the right, z up (metres), the wall at y = 0, the viewer at
negative y. ``Sheet`` places facades on the texture and remembers where.
"""
import math

import numpy as np

import common as c
import modelkit
from common import fft_noise, mix, smoothstep, srgb

# Metres per repeat of the baked wall textures.
TILE = {"PLASTER": (4.0, 4.0), "BRICK": (2.6, 2.6), "BOARDS": (3.0, 3.0), "PLANKS": (3.0, 3.0), "FIELDSTONE": (3.2, 1.6),
        "TILES": (3.0, 3.0), "THATCH": (3.0, 3.0), "SLATE": (2.5, 2.5), "SLABS": (3.0, 3.0)}
GAP = 0.25            # metres of wall continued past each facade on the sheet


def pane(seed, curtains=True):
    """A window's glass as a picture: a dark room, net curtains, and the sky
    and trees mirrored in it. [192, 128, 3] linear, row 0 at the top."""
    r = c.rng(seed)
    h, w = 192, 128
    y, x = np.mgrid[0:h, 0:w]
    y, x = (y + 0.5) / h, (x + 0.5) / w
    room = np.array([0.020, 0.022, 0.024]) * (0.6 + 1.2 * y)[..., None]
    if curtains:
        folds = 0.62 + 0.25 * np.sin(2 * np.pi * (x * (9 + 3 * r.random()) + 0.10 * np.sin(6 * y + 6 * r.random())) + 6 * r.random())
        lace = np.array([0.60, 0.59, 0.55]) * folds[..., None]
        edge = 0.24 + 0.10 * r.random() + 0.10 * np.sin(np.pi * y)
        side = np.maximum(smoothstep(edge, edge - 0.05, x), smoothstep(1 - edge, 1 - edge + 0.05, x))
        top = smoothstep(0.17, 0.14, y + 0.012 * np.cos(2 * np.pi * x * 7))
        room = mix(room, lace, 0.80 * np.maximum(side, top) + 0.12)
    sky = mix(np.broadcast_to(srgb(0x9DB6C6), (h, w, 3)), np.broadcast_to(srgb(0x5F7F9C), (h, w, 3)), smoothstep(0.7, 0.0, y))
    n = fft_noise((h, w), seed, 1.4, 1, 30)
    cloud = smoothstep(0.1, 0.9, n)
    sky = mix(sky, np.broadcast_to(srgb(0xDDE2E4), sky.shape), cloud * 0.8)
    trees = smoothstep(0.03, -0.03, 0.62 + 0.10 * fft_noise((1, w), seed + 1, 1.2, 1, 20) - y)
    mirror = mix(sky, np.broadcast_to(srgb(0x2E3B26), sky.shape), trees)
    k = 0.16 + 0.22 * smoothstep(0.9, 0.1, y + 0.35 * x)
    return room * (1 - k)[..., None] + mirror * k[..., None]


class Sheet:
    """Collects the geometry of several facades, then renders them."""

    def __init__(self, seed=1):
        self.seed = seed
        self.mats = {}
        self.parts = {}              # material key -> (verts, uvs, faces)
        self.rects = {}              # facade name -> (x0, z0, w, h) on the sheet
        self.streaks = []            # (x0, x1, z, length): dirt washed down below sills
        self.grime = []              # (x0, x1, z0, height): splashed walls
        self.o = (0.0, 0.0)
        self.texts = []
        self.blocks = 0

    # -- materials --
    def paint(self, hexcolour, rough=0.6, metal=0.0):
        key = "paint%06X" % hexcolour
        self.mats.setdefault(key, ("paint", hexcolour, rough, metal))
        return key

    def tiled(self, texture, tint=None):
        key = texture + ("" if tint is None else "%06X" % tint)
        self.mats.setdefault(key, ("tiled", texture, tint))
        return key

    def picture(self, name, image):
        self.mats.setdefault(name, ("picture", image))
        return name

    # -- geometry (facade coordinates) --
    def faces(self, mat, verts, uvs, faces):
        v, t, f = self.parts.setdefault(mat, ([], [], []))
        n = len(v)
        v += [(x + self.o[0], y, z + self.o[1]) for x, y, z in verts]
        t += uvs
        f += [tuple(n + i for i in q) for q in faces]

    def _uv(self, mat, x, z):
        kind = self.mats[mat]
        if kind[0] != "tiled":
            return x, z
        w, h = TILE[kind[1]]
        return x / w, z / h

    def rect(self, mat, x0, z0, x1, z1, y=0.0, uv=None, turn=False):
        """An upright quad facing the viewer."""
        q = [(x0, z0), (x1, z0), (x1, z1), (x0, z1)]
        t = uv or [self._uv(mat, *(p[::-1] if turn else p)) for p in q]
        self.faces(mat, [(x, y, z) for x, z in q], t, [(0, 1, 2, 3)])

    def box(self, mat, x0, z0, x1, z1, y0, y1, turn=False, tilt=0.0):
        """A block from y0 (front) to y1; ``tilt`` leans its top forwards."""
        # Two faces in one plane come out black: no two blocks share a front.
        self.blocks += 1
        y0 -= self.blocks % 61 * 0.00012
        v = [(x0, y0, z0), (x1, y0, z0), (x1, y0 - tilt, z1), (x0, y0 - tilt, z1),
             (x0, y1, z0), (x1, y1, z0), (x1, y1 - tilt, z1), (x0, y1 - tilt, z1)]
        f = [(0, 1, 2, 3), (1, 5, 6, 2), (4, 0, 3, 7), (3, 2, 6, 7), (4, 5, 1, 0)]
        t = [self._uv(mat, *((p[2], p[0] + p[1]) if turn else (p[0] + p[1], p[2]))) for p in v]
        self.faces(mat, v, t, f)

    def beam(self, mat, x0, z0, x1, z1, width, y0=-0.03, y1=0.02):
        """A straight timber between two points."""
        self.blocks += 1
        y0 -= self.blocks % 61 * 0.00012
        d = math.dist((x0, z0), (x1, z1))
        ax, az = (x1 - x0) / d, (z1 - z0) / d
        nx, nz = -az * width / 2, ax * width / 2
        q = [(x0 - nx, z0 - nz), (x1 - nx, z1 - nz), (x1 + nx, z1 + nz), (x0 + nx, z0 + nz)]
        v = [(x, y0, z) for x, z in q] + [(x, y1, z) for x, z in q]
        off = self.seed * 0.37 + x0 + z0
        w, h = TILE["BOARDS"]
        t = [(off, 0), (off, d / h), (off + width / w, d / h), (off + width / w, 0)] * 2
        self.faces(mat, v, t, [(0, 1, 2, 3), (1, 0, 4, 5), (2, 1, 5, 6), (3, 2, 6, 7), (0, 3, 7, 4)])

    def fan(self, mat, pts, y):
        """A flat polygon facing the viewer."""
        self.faces(mat, [(x, y, z) for x, z in pts], [self._uv(mat, x, z) for x, z in pts], [tuple(range(len(pts)))])

    def ring(self, mat, outer, inner, y0, y1):
        """The band between two outlines of equal length, standing proud."""
        n = len(outer)
        v = [(x, y0, z) for x, z in outer] + [(x, y0, z) for x, z in inner] + [(x, y1, z) for x, z in outer] + [(x, y1, z) for x, z in inner]
        f = []
        for k in range(n):
            j = (k + 1) % n
            f += [(k, j, n + j, n + k), (j, k, 2 * n + k, 2 * n + j), (n + k, n + j, 3 * n + j, 3 * n + k)]
        self.faces(mat, v, [self._uv(mat, p[0], p[2]) for p in v], f)

    # -- facades --
    def facade(self, name, w, h, wall, at, openings=(), tint=None, plinth=0.0, low=0.0):
        """Start a facade ``w`` x ``h`` metres with its lower left corner at
        ``at`` on the sheet. ``openings`` are (x0, z0, x1, z1) holes."""
        self.o = at
        self.rects[name] = (at[0], at[1], w, h)
        m = self.tiled(wall, tint)
        g = GAP
        xs = sorted({-g, w + g, *(q for o in openings for q in (o[0], o[2]))})
        zs = sorted({-g, h + g, *(q for o in openings for q in (o[1], o[3]))})
        for x0, x1 in zip(xs, xs[1:]):
            for z0, z1 in zip(zs, zs[1:]):
                cx, cz = (x0 + x1) / 2, (z0 + z1) / 2
                if not any(o[0] < cx < o[2] and o[1] < cz < o[3] for o in openings):
                    self.rect(m, x0, z0, x1, z1)
        for x0, z0, x1, z1 in openings:         # reveals
            d = 0.16
            for q in ([(x0, 0, z0), (x0, d, z0), (x0, d, z1), (x0, 0, z1)], [(x1, d, z0), (x1, 0, z0), (x1, 0, z1), (x1, d, z1)],
                      [(x0, 0, z1), (x0, d, z1), (x1, d, z1), (x1, 0, z1)], [(x0, d, z0), (x0, 0, z0), (x1, 0, z0), (x1, d, z0)]):
                self.faces(m, q, [self._uv(m, p[0] + p[1], p[2]) for p in q], [(0, 1, 2, 3)])
        if plinth:
            self.box(self.tiled("FIELDSTONE"), -g, -g, w + g, plinth, -0.05, 0.02)
        if low is not None:
            self.grime.append((at[0] - g, at[0] + w + g, at[1] + max(plinth, low), 0.9))

    def window(self, x, z, w, h, seed, frame=0xE9E6DC, bars=(2, 3), surround=None, sill=0xB9B2A4, shutters=None,
               flowers=False, lintel=None, open_shutters=True, curtains=True):
        """A casement window; the hole (x, z)-(x+w, z+h) is in the facade."""
        f = self.paint(frame)
        glass = self.picture("pane%d" % (seed % 7 + (10 if not curtains else 0)), pane(seed % 7 + 40, curtains))
        flip = seed % 2
        self.rect(glass, x, z, x + w, z + h, 0.13, uv=[(flip, 0), (1 - flip, 0), (1 - flip, 1), (flip, 1)])
        b = 0.075
        for q in ((x, z, x + b, z + h), (x + w - b, z, x + w, z + h), (x, z, x + w, z + b), (x, z + h - b, x + w, z + h)):
            self.box(f, *q, 0.075, 0.15)
        nx, nz = bars
        for k in range(1, nx):
            px = x + w * k / nx
            t = 0.045 if nx == 2 or k == nx // 2 else 0.016
            self.box(f, px - t, z, px + t, z + h, 0.070, 0.14)
        for k in range(1, nz):
            pz = z + h * k / nz if nz != 3 else z + h * (0.36 * k + 0.0)
            t = 0.040 if nz > 1 and k == nz - 1 else 0.014
            self.box(f, x, pz - t, x + w, pz + t, 0.085, 0.14)
        if surround is not None:
            s, m = 0.13, self.paint(surround, 0.8)
            for q in ((x - s, z - 0.02, x, z + h + s), (x + w, z - 0.02, x + w + s, z + h + s), (x, z + h, x + w, z + h + s)):
                self.box(m, *q, -0.03, 0.02)
        if lintel == "brick":
            m = self.tiled("BRICK")
            n = max(4, int((w + 0.3) / 0.075))
            for k in range(n):                 # a flat arch of standing bricks
                a = x - 0.12 + (w + 0.24) * k / n
                self.box(m, a + 0.005, z + h + 0.005, a + (w + 0.24) / n - 0.005, z + h + 0.25, -0.02, 0.02, turn=True)
        if sill is not None:
            self.box(self.paint(sill, 0.8), x - 0.10, z - 0.07, x + w + 0.10, z, -0.10, 0.10)
            self.streaks.append((self.o[0] + x - 0.10, self.o[0] + x + w + 0.10, self.o[1] + z - 0.07, 0.8))
        if shutters is not None:
            m = self.paint(shutters)
            sw = w / 2 * 0.96
            for x0 in (x - sw - 0.05, x + w + 0.05):
                for q in ((x0, z, x0 + 0.06, z + h), (x0 + sw - 0.06, z, x0 + sw, z + h), (x0, z, x0 + sw, z + 0.07),
                          (x0, z + h - 0.07, x0 + sw, z + h), (x0, z + h * 0.52, x0 + sw, z + h * 0.52 + 0.06)):
                    self.box(m, *q, -0.065, 0.0)
                n = int(h / 0.055)
                for k in range(1, n - 1):
                    zz = z + h * k / n
                    self.box(m, x0 + 0.05, zz, x0 + sw - 0.05, zz + 0.045, -0.025, -0.01, tilt=0.022)
        if flowers:
            self.flowers(x, z, w, seed)

    def flowers(self, x, z, w, seed):
        """A window box with geraniums."""
        self.box(self.paint(0x5B4632), x - 0.02, z, x + w + 0.02, z + 0.20, -0.26, -0.06)
        r = c.rng(900 + seed)
        for count, colours, spread, size in ((260, (0x3F6B2A, 0x57822F, 0x2F5422), 0.16, 0.055), (90, (0xC7372F, 0xD9566B, 0xB52B3C), 0.17, 0.045)):
            for k in range(count):
                cx = x + w * r.random()
                cz = z + 0.17 + abs(r.normal()) * spread * (1.0 if r.random() < 0.7 else -0.9)
                a = r.random() * math.pi
                s = size * (0.6 + 0.8 * r.random())
                y = -0.27 - 0.06 * r.random()
                q = [(cx + s * math.cos(a + j * math.pi / 2), y + 0.02 * r.normal(), cz + s * math.sin(a + j * math.pi / 2)) for j in range(4)]
                self.faces(self.paint(colours[k % 3]), q, [(0, 0)] * 4, [(0, 1, 2, 3)])

    def door(self, x, z, w, h, colour, style="panel", glass=True, surround=None, light=0.0):
        """A door leaf in its hole; ``light`` is the height of a fanlight."""
        m = self.paint(colour, 0.45)
        dark = self.paint(0x3A2C1E)
        y = 0.10
        if light:
            g = self.picture("pane12", pane(52, False))
            self.rect(g, x, z + h - light, x + w, z + h, y + 0.03, uv=[(0, 0.2), (1, 0.2), (1, 0.6), (0, 0.6)])
            self.box(m, x, z + h - light - 0.05, x + w, z + h - light + 0.05, y - 0.02, y + 0.05)
        top = z + h - (light or 0)
        self.box(m, x, z, x + w, top, y, y + 0.05)
        if style == "boards":
            n = max(4, int(w / 0.14))
            for k in range(n):
                self.box(m, x + w * k / n + 0.006, z, x + w * (k + 1) / n - 0.006, top, y - 0.02, y + 0.02)
            for zz in (z + 0.25, top - 0.35):
                self.box(m, x + 0.03, zz, x + w - 0.03, zz + 0.14, y - 0.045, y)
        else:
            leaves = 2 if w > 1.25 else 1
            for k in range(leaves):
                a, b = x + w * k / leaves + 0.10, x + w * (k + 1) / leaves - 0.10
                rows = [(0.10, 0.40, False), (0.45, 0.93, glass)]
                for lo, hi, pane_ in rows:
                    z0, z1 = z + (top - z) * lo, z + (top - z) * hi
                    if pane_:
                        self.rect(self.picture("pane12", pane(52, False)), a, z0, b, z1, y - 0.004, uv=[(0, 0), (1, 0), (1, 1), (0, 1)])
                    for q in ((a - 0.02, z0 - 0.02, a + 0.03, z1 + 0.02), (b - 0.03, z0 - 0.02, b + 0.02, z1 + 0.02),
                              (a, z0 - 0.02, b, z0 + 0.03), (a, z1 - 0.03, b, z1 + 0.02)):
                        self.box(m, *q, y - 0.035, y)
                    if not pane_:
                        self.box(m, a + 0.07, z0 + 0.07, b - 0.07, z1 - 0.07, y - 0.02, y)
            if leaves == 2:
                self.box(m, x + w / 2 - 0.03, z, x + w / 2 + 0.03, top, y - 0.03, y)
        self.box(self.paint(0x9A8A62, 0.3, 0.9), x + w * (0.90 if w < 1.25 else 0.56), z + (top - z) * 0.45, x + w * (0.90 if w < 1.25 else 0.56) + 0.05,
                 z + (top - z) * 0.45 + 0.16, y - 0.07, y)
        self.box(dark, x, z - 0.02, x + w, z + 0.04, 0.0, y)
        if surround is not None:
            s, sm = 0.15, self.paint(surround, 0.8)
            for q in ((x - s, z, x, z + h + s), (x + w, z, x + w + s, z + h + s), (x, z + h, x + w, z + h + s)):
                self.box(sm, *q, -0.04, 0.02)

    def big_doors(self, x, z, w, h, colour, windows=False):
        """Garage or barn doors of boards with diagonal braces."""
        m, y = self.paint(colour, 0.55), 0.10
        self.box(m, x, z, x + w, z + h, y, y + 0.05)
        for leaf in range(2):
            a, b = x + w * leaf / 2 + 0.02, x + w * (leaf + 1) / 2 - 0.02
            n = int((b - a) / 0.17)
            for k in range(n):
                self.box(m, a + (b - a) * k / n + 0.006, z + 0.03, a + (b - a) * (k + 1) / n - 0.006, z + h - 0.03, y - 0.025, y)
            for zz in (z + 0.12, z + h * 0.5, z + h - 0.30):
                self.box(m, a, zz, b, zz + 0.16, y - 0.055, y)
            for z0, z1 in ((z + 0.2, z + h * 0.5), (z + h * 0.5 + 0.1, z + h - 0.25)):
                if windows and z0 > z + h * 0.4:
                    g = self.picture("pane12", pane(52, False))
                    for k in range(2):
                        p = a + (b - a) * (0.10 + 0.44 * k)
                        self.rect(g, p, z0 + 0.10, p + (b - a) * 0.36, z1 - 0.10, y - 0.036, uv=[(0, 0), (1, 0), (1, 1), (0, 1)])
                    continue
                self.beam(m, a + 0.05, z0, b - 0.05, z1, 0.14, y - 0.050, y)
            for zz in (z + 0.2, z + h - 0.22):
                self.box(self.paint(0x26221E, 0.5, 0.6), a if leaf == 0 else b - 0.6, zz - 0.03, a + 0.6 if leaf == 0 else b, zz + 0.03, y - 0.07, y - 0.05)

    def text(self, body, x, z, size, colour, y=-0.02, depth=0.015):
        """Raised lettering centred on (x, z)."""
        self.texts.append((body, x + self.o[0], z + self.o[1], size, self.paint(colour, 0.5), y, depth))

    def sign(self, x0, z0, x1, z1, colour, body, ink, size, border=None):
        self.box(self.paint(colour, 0.5), x0, z0, x1, z1, -0.07, 0.0)
        if border is not None:
            m, b = self.paint(border, 0.5), 0.05
            for q in ((x0, z0, x1, z0 + b), (x0, z1 - b, x1, z1), (x0, z0, x0 + b, z1), (x1 - b, z0, x1, z1)):
                self.box(m, *q, -0.09, -0.06)
        self.text(body, (x0 + x1) / 2, (z0 + z1) / 2, size, ink, y=-0.07)

    # -- output --
    def _materials(self):
        out = {}
        for key, kind in self.mats.items():
            if kind[0] == "paint":
                out[key] = c.material(key, srgb(kind[1]), rough=kind[2], metal=kind[3])
            elif kind[0] == "tiled":
                im = modelkit.picture(kind[1])[..., :3]
                if kind[2] is not None:
                    im = im * srgb(kind[2]) / np.array(srgb(0xD4CBB6))
                out[key] = c.material(key, image=np.clip(im, 0, 1), rough=0.9, spec=0.1)
            else:
                out[key] = c.material(key, image=kind[1], rough=1.0, spec=0.0)
        return out

    def bake(self, name, size_m, res, samples=96):
        """Render the sheet, weather it and store it as texture ``name``."""
        import bpy
        c.reset(samples=samples, sky=0.70, sun=0.36, sun_dir=(-0.40, -0.62, 0.68), sun_angle=12)
        mats = self._materials()
        for key, (v, t, f) in self.parts.items():
            c.mesh_object(key, v, f, t, [mats[key]])
        for body, x, z, size, key, y, depth in self.texts:
            cu = bpy.data.curves.new("text", "FONT")
            cu.body, cu.size, cu.extrude = body, size, depth
            cu.align_x, cu.align_y = "CENTER", "CENTER"
            cu.materials.append(mats[key])
            o = c.link(bpy.data.objects.new("text", cu))
            o.location, o.rotation_euler = (x, y, z), (math.pi / 2, 0, 0)
        w, h = size_m
        c.ortho_camera((w / 2, 0, h / 2), w, "front", h)
        img = c.render(*res)[..., :3]
        img = self._weather(img, size_m)
        import os
        path = os.path.join(c.TRACK_ASSETS, "textures", name + ".png")
        c.save_texture(path, img)
        print("baked", name, os.path.getsize(path) // 1024, "KB", flush=True)

    def _weather(self, img, size_m):
        """Splashed mud along the ground and rain streaks below the sills."""
        h, w = img.shape[:2]
        x = (np.arange(w) + 0.5) / w * size_m[0]
        z = size_m[1] - (np.arange(h) + 0.5) / h * size_m[1]
        fine = fft_noise((h, w), self.seed + 70, 0.9, 4, 120)
        column = fft_noise((1, w), self.seed + 71, 0.5, 8, 200)
        for x0, x1, z0, tall in self.grime:
            m = ((x >= x0) & (x <= x1))[None] * ((z >= z0 - 0.02))[:, None] * np.exp(-np.maximum(z - z0, 0) / (tall * 0.33))[:, None]
            img = mix(img, img * np.array([0.60, 0.55, 0.46]), np.clip(m * (0.55 + 0.35 * fine), 0, 1))
        for x0, x1, z1, tall in self.streaks:
            m = ((x >= x0) & (x <= x1))[None] * ((z < z1) & (z > z1 - tall))[:, None] * np.clip(1 - (z1 - z) / tall, 0, 1)[:, None]
            img = mix(img, img * np.array([0.68, 0.66, 0.62]), np.clip(m * smoothstep(-0.2, 1.4, column) * 0.8, 0, 1))
        return img
