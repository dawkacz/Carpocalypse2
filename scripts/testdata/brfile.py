"""Minimal writers for the BRender binary data files the game loads.

Every BRender binary file is a sequence of big-endian chunks::

    u32 id, u32 length, <length bytes of payload>

starting with a FILE_INFO chunk (whose 8-byte header doubles as the file
magic checked by ``DfFileIdentify``) and ending with an END chunk. Struct
members are written field by field, big-endian, with strings as
NUL-terminated ASCII (``DfStructReadBinary``); pixel/vertex arrays are
"blocks": ``u32 count, u32 element_size`` followed by the raw elements
(``DfBlockReadBinary``).

Only the subset of chunks the generator needs is implemented. Each writer
returns ``bytes``; callers decide where to put them.
"""

import math
import struct

# Chunk ids (src/original/brender/core/v1db/chunkids.h).
CHUNK_END = 0x00
CHUNK_FILE_INFO = 0x12
CHUNK_MATERIAL_INDEX = 0x16
CHUNK_MODEL_VERTICES = 0x17
CHUNK_MODEL_VERTEX_UV = 0x18
CHUNK_MODEL_FACE_MATERIAL = 0x1A
CHUNK_MATERIAL_COLOUR_MAP = 0x1C
CHUNK_MATERIAL_INDEX_SHADE = 0x1F
CHUNK_PIXELMAP_PIXELS = 0x21
CHUNK_MODEL_FACES = 0x35
CHUNK_MODEL = 0x36
CHUNK_MATERIAL = 0x3C
CHUNK_PIXELMAP = 0x3D

# FILE_INFO types (BRender's FILE_TYPE_*). The loader skips FILE_INFO, so
# these are informational only, but they match what BRender itself writes.
FILE_TYPE_PIXELMAP = 0x02
FILE_TYPE_MODEL = 0xFACE
FILE_TYPE_MATERIAL = 0x05

# br_material flags (BR_MATF_* in br_types.h).
BR_MATF_LIGHT = 0x01
BR_MATF_SMOOTH = 0x04
BR_MATF_PERSPECTIVE = 0x20
BR_MATF_TWO_SIDED = 0x1000

# br_pixelmap types (BR_PMT_*).
BR_PMT_INDEX_8 = 3
BR_PMT_RGB_565 = 5
BR_PMT_RGBX_888 = 7
# 16-bit 4:4:4:4 with alpha in the top nibble (0xARGB); used by the poly fonts.
BR_PMT_RGBA_4444 = 18

# Bytes per element on disk (pmTypeInfo[].file_size in pmmem.c).
_FILE_SIZE = {BR_PMT_INDEX_8: 1, BR_PMT_RGB_565: 2, BR_PMT_RGBX_888: 4, BR_PMT_RGBA_4444: 2}


def chunk(chunk_id, payload=b""):
    """Return one chunk: big-endian id and payload length, then the payload."""
    return struct.pack(">II", chunk_id, len(payload)) + payload


def file_info(file_type):
    """FILE_INFO chunk (type, version 2); its header is the file magic."""
    return chunk(CHUNK_FILE_INFO, struct.pack(">II", file_type, 2))


def end():
    """END chunk that terminates a file (``FopRead_END`` stops the reader)."""
    return chunk(CHUNK_END)


def asciz(text):
    """A NUL-terminated string as ``DF_TYPE_ASCIZ`` expects (max 255 chars).
    Latin-1, because placed collectibles are named with a pound sign (0xA3)."""
    data = text.encode("latin-1")
    if len(data) > 255:
        raise ValueError("BRender identifiers are limited to 255 bytes")
    return data + b"\0"


def pixelmap_chunks(name, width, height, pixels, pm_type=BR_PMT_INDEX_8):
    """PIXELMAP + PIXELMAP_PIXELS chunks for one pixelmap.

    ``pixels`` is the raw row-major image: one byte per pixel for
    BR_PMT_INDEX_8 (palette indices), or a sequence of integer pixel values
    for the wider types (RGB565 as 16-bit, RGBX888 as 0x00RRGGBB). Wide
    elements are stored big-endian; the loader byte-swaps each element
    (BrSwapBlock) back to native order. The header layout is
    ``br_pixelmap_FM`` in src/original/brender/core/pixelmap/pmfile.c.
    """
    if pm_type not in _FILE_SIZE:
        raise ValueError("unsupported pixelmap type %d" % pm_type)
    elem_size = _FILE_SIZE[pm_type]
    if elem_size == 1:
        raw = bytes(pixels)
    else:
        fmt = ">H" if elem_size == 2 else ">I"
        raw = b"".join(struct.pack(fmt, p) for p in pixels)
    if len(raw) != width * height * elem_size:
        raise ValueError("%s: expected %d pixels, got %d" % (name, width * height, len(raw) // elem_size))
    header = struct.pack(">BHHHHHH", pm_type, width * elem_size, width, height, 0, 0, 0) + asciz(name)
    block = struct.pack(">II", width * height, elem_size) + raw
    return chunk(CHUNK_PIXELMAP, header) + chunk(CHUNK_PIXELMAP_PIXELS, block)


def pixelmap_file_raw16(name, width, height, raw, pm_type=BR_PMT_RGB_565):
    """A .PIX file with one 16-bit map from ready big-endian pixel bytes, for
    large textures that would be slow to pack pixel by pixel."""
    if len(raw) != 2 * width * height:
        raise ValueError("%s: expected %d bytes, got %d" % (name, 2 * width * height, len(raw)))
    header = struct.pack(">BHHHHHH", pm_type, 2 * width, width, height, 0, 0, 0) + asciz(name)
    return (file_info(FILE_TYPE_PIXELMAP) + chunk(CHUNK_PIXELMAP, header)
            + chunk(CHUNK_PIXELMAP_PIXELS, struct.pack(">II", width * height, 2) + raw) + end())


def pixelmap_file(maps):
    """A complete .PIX file holding ``maps``: a list of
    ``(name, width, height, pixels[, pm_type])`` tuples.

    Each pixelmap is closed by its own END chunk: BrPixelmapLoadMany
    (pmfile.c) interprets chunks up to an END, pops the finished pixelmap and
    starts over, so the END is what separates one map from the next."""
    out = file_info(FILE_TYPE_PIXELMAP)
    for m in maps:
        out += pixelmap_chunks(*m) + end()
    return out


def model_chunks(name, vertices, faces, uvs=None, materials=None, face_materials=None, flags=0, smoothing=None):
    """Chunks for one model, in the order BrModelLoadMany (v1dbfile.c) needs:
    MODEL (pushes an empty br_model), VERTICES, VERTEX_UV, FACES,
    MATERIAL_INDEX, FACE_MATERIAL, END.

    ``vertices`` are (x, y, z) floats in model space; ``faces`` are vertex
    index triples; ``uvs`` optional (u, v) per vertex; ``materials`` an
    optional list of material names (resolved with BrMaterialFind at load);
    ``face_materials`` per-face 1-based indices into ``materials`` (0 = none).
    Scalars are written as IEEE floats, which is what models loaded with
    BRT_FLOAT expect. ``flags`` are br_model flags; FopRead_MODEL keeps only
    DONT_WELD, KEEP_ORIGINAL, GENERATE_TAGS and QUICK_UPDATE. ``smoothing``
    is an optional per-face u16 smoothing-group mask (default 1 for every
    face): BrModelUpdate only shares a vertex normal between faces whose
    masks have a bit in common, so 0 is a flat face.
    """
    out = chunk(CHUNK_MODEL, struct.pack(">H", flags) + asciz(name))
    out += chunk(CHUNK_MODEL_VERTICES, struct.pack(">I", len(vertices))
                 + b"".join(struct.pack(">fff", *p) for p in vertices))
    if uvs is not None:
        out += chunk(CHUNK_MODEL_VERTEX_UV, struct.pack(">I", len(uvs))
                     + b"".join(struct.pack(">ff", *uv) for uv in uvs))
    # br_face_FM: three u16 vertex indices, u16 smoothing group, u8 flags.
    groups = smoothing if smoothing is not None else [1] * len(faces)
    out += chunk(CHUNK_MODEL_FACES, struct.pack(">I", len(faces))
                 + b"".join(struct.pack(">HHHHB", a, b, c, g, 0) for (a, b, c), g in zip(faces, groups)))
    if materials:
        # MATERIAL_INDEX pushes onto the datafile stack and FACE_MATERIAL pops
        # it, while FACES needs the model on top (DfTop), so the index must
        # come after FACES and immediately before FACE_MATERIAL.
        out += chunk(CHUNK_MATERIAL_INDEX, struct.pack(">I", len(materials))
                     + b"".join(asciz(m) for m in materials))
        fm = face_materials or [1] * len(faces)
        out += chunk(CHUNK_MODEL_FACE_MATERIAL, struct.pack(">II", len(fm), 2)
                     + b"".join(struct.pack(">H", i) for i in fm))
    return out + end()


def model_file(models):
    """A complete .DAT model file; ``models`` is a list of keyword-argument
    dicts for ``model_chunks``."""
    out = file_info(FILE_TYPE_MODEL)
    for m in models:
        out += model_chunks(**m)
    return out


def quad_model(name, width=1.0, height=1.0):
    """A flat width x height rectangle in the XY plane (4 vertices, 2 faces)
    with 0..1 UVs, the shape the engine uses for 2D/HUD overlays."""
    verts = [(0.0, 0.0, 0.0), (0.0, height, 0.0), (width, height, 0.0), (width, 0.0, 0.0)]
    uvs = [(0.0, 0.0), (0.0, 1.0), (1.0, 1.0), (1.0, 0.0)]
    return model_file([dict(name=name, vertices=verts, faces=[(0, 1, 2), (0, 2, 3)], uvs=uvs)])


def box_model_chunks(name, min_xyz, max_xyz, material=None, flags=0):
    """Chunks for an axis-aligned box (8 vertices, 12 outward-facing
    triangles) spanning ``min_xyz``..``max_xyz`` in model space."""
    (x0, y0, z0), (x1, y1, z1) = min_xyz, max_xyz
    verts = [(x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0),
             (x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1)]
    faces = [(0, 2, 1), (0, 3, 2),   # -z
             (4, 5, 6), (4, 6, 7),   # +z
             (0, 1, 5), (0, 5, 4),   # -y
             (3, 7, 6), (3, 6, 2),   # +y
             (0, 4, 7), (0, 7, 3),   # -x
             (1, 2, 6), (1, 6, 5)]   # +x
    uvs = [(0.0, 0.0), (1.0, 0.0), (1.0, 1.0), (0.0, 1.0)] * 2
    return model_chunks(name, verts, faces, uvs=uvs, materials=[material] if material else None, flags=flags)


def box_model(name, min_xyz, max_xyz, material=None, flags=0):
    """A complete .DAT file with one box model (see ``box_model_chunks``)."""
    return file_info(FILE_TYPE_MODEL) + box_model_chunks(name, min_xyz, max_xyz, material, flags)


class Mesh:
    """Builds one model out of simple convex parts (boxes, prisms, diamonds),
    each with its own material. Faces of every part are wound so their
    normals point away from the part's centre, which is what back-face
    culling and the engine's floor test (normals up) need."""

    def __init__(self):
        self.vertices, self.faces, self.face_materials, self.materials = [], [], [], []
        # Smoothing-group mask by face index, only for faces that are not the
        # default group 1 (``triangles``). Kept sparse because the track
        # builders append to ``faces`` directly.
        self.face_smoothing = {}
        # Texture coordinates by vertex index, only for vertices that carry a
        # texture (the river's water sheet). Sparse for the same reason as
        # ``face_smoothing``; every other vertex is written as (0, 0), which
        # the flat-colour materials never sample.
        self.vertex_uvs = {}
        # (kind, ...) in build order. ``box`` is (mn, mx, material); ``cylinder_x``
        # is (centre, radius, half_width, material). The menu side view reads this
        # instead of reconstructing panels from the triangle list. roof/diamond
        # primitives are not recorded; the vehicle meshes do not use them.
        self.parts = []

    def convex(self, verts, faces, material):
        """Add a convex part: ``faces`` index into ``verts``; each triangle
        is flipped if needed to face outward. Polygons with more than three
        indices are fanned into triangles."""
        n = len(verts)
        centre = [sum(p[k] for p in verts) / n for k in range(3)]
        if material not in self.materials:
            self.materials.append(material)
        mat = self.materials.index(material) + 1  # face materials are 1-based
        base = len(self.vertices)
        self.vertices += [tuple(map(float, p)) for p in verts]
        for poly in faces:
            for k in range(1, len(poly) - 1):
                a, b, c = poly[0], poly[k], poly[k + 1]
                pa, pb, pc = verts[a], verts[b], verts[c]
                u = [pb[i] - pa[i] for i in range(3)]
                w = [pc[i] - pa[i] for i in range(3)]
                nrm = (u[1] * w[2] - u[2] * w[1], u[2] * w[0] - u[0] * w[2], u[0] * w[1] - u[1] * w[0])
                out = [(pa[i] + pb[i] + pc[i]) / 3 - centre[i] for i in range(3)]
                if sum(nrm[i] * out[i] for i in range(3)) < 0:
                    b, c = c, b
                self.faces.append((base + a, base + b, base + c))
                self.face_materials.append(mat)

    def triangles(self, verts, tris, material, smoothing=None, uvs=None):
        """Add an already-wound triangle soup (e.g. a Blender export).

        Unlike ``convex`` nothing is flipped: ``tris`` index into ``verts``
        and must already wind counter-clockwise seen from outside, which a
        non-convex shape (a car body with wheel arches) needs. ``material``
        is one name for every triangle or a list with one name per
        triangle; ``smoothing`` is an optional per-triangle smoothing-group
        mask (default 1). ``uvs`` is an optional (u, v) per vertex (same
        length as ``verts``); stored in ``vertex_uvs`` so textured materials
        sample the paint map. Records a ``("tris", verts, tris, materials)``
        part (one material per triangle) for the menu side view.
        """
        if isinstance(material, str):
            material = [material] * len(tris)
        if smoothing is None:
            smoothing = [1] * len(tris)
        if len(material) != len(tris) or len(smoothing) != len(tris):
            raise ValueError("one material and one smoothing mask per triangle")
        if uvs is not None and len(uvs) != len(verts):
            raise ValueError("one uv per vertex")
        base = len(self.vertices)
        verts = [tuple(map(float, p)) for p in verts]
        self.vertices += verts
        if uvs is not None:
            for i, uv in enumerate(uvs):
                self.vertex_uvs[base + i] = (float(uv[0]), float(uv[1]))
        for (a, b, c), mat_name, bits in zip(tris, material, smoothing):
            if mat_name not in self.materials:
                self.materials.append(mat_name)
            self.faces.append((base + a, base + b, base + c))
            self.face_materials.append(self.materials.index(mat_name) + 1)  # 1-based
            if int(bits) != 1:
                self.face_smoothing[len(self.faces) - 1] = int(bits)
        self.parts.append(("tris", tuple(verts), tuple(tuple(t) for t in tris), tuple(material)))

    def box(self, mn, mx, material):
        """Axis-aligned box from corner ``mn`` to ``mx``."""
        (x0, y0, z0), (x1, y1, z1) = mn, mx
        verts = [(x, y, z) for x in (x0, x1) for y in (y0, y1) for z in (z0, z1)]
        # vertex index = 4*xi + 2*yi + zi
        self.convex(verts, [(0, 1, 3, 2), (4, 5, 7, 6), (0, 1, 5, 4), (2, 3, 7, 6),
                            (0, 2, 6, 4), (1, 3, 7, 5)], material)
        self.parts.append(("box", (float(mn[0]), float(mn[1]), float(mn[2])),
                           (float(mx[0]), float(mx[1]), float(mx[2])), material))

    def cylinder_x(self, centre, radius, half_width, material, sides=8):
        """A ``sides``-gon prism along the x axis (a wheel)."""
        cx, cy, cz = centre
        ring = [(cy + radius * math.cos(2 * math.pi * k / sides),
                 cz + radius * math.sin(2 * math.pi * k / sides)) for k in range(sides)]
        verts = [(cx + s * half_width, y, z) for s in (-1, 1) for y, z in ring]
        faces = [tuple(range(sides)), tuple(range(sides, 2 * sides))]
        faces += [(k, (k + 1) % sides, sides + (k + 1) % sides, sides + k) for k in range(sides)]
        self.convex(verts, faces, material)
        self.parts.append(("cylinder_x", (float(cx), float(cy), float(cz)),
                           float(radius), float(half_width), material))

    def open_edges(self, two_sided=()):
        """The edges that a car can bump into, as (face, edge) pairs.

        When the game loads a track, it marks the edges that lie inside a flat
        or hollow surface, so that nothing gets caught on them
        (``MungeTrackModel``, world3.c). It takes a corner for flat when a
        product of three lengths there is under 0.0001, so a small thing can
        lose all its edges, and then cars mostly go through it.

        ``two_sided`` names the materials that are seen from both sides."""
        def sub(p, q):
            return [p[k] - q[k] for k in range(3)]

        at, first = [], []  # vertices in the same place count as one
        for p in self.vertices:
            same = [i for i in first if sum(d * d for d in sub(p, self.vertices[i])) < 1e-8]
            at.append(same[0] if same else len(at))
            first += [] if same else [at[-1]]
        faces = [[at[v] for v in face] for face in self.faces]
        two = [self.materials[m - 1] in two_sided for m in self.face_materials]
        edges = {}
        for f, face in enumerate(faces):
            for e in range(3):
                edges.setdefault(frozenset((face[e], face[(e + 1) % 3])), []).append((f, e))
        shut = set()
        for shared in edges.values():
            for n, (f, e) in enumerate(shared):
                for g, h in shared[n + 1:]:
                    shut.add((g, h))
                    a, b, c = (self.vertices[faces[g][(h + k) % 3]] for k in range(3))
                    u, w = sub(c, a), sub(b, a)
                    v = sub(self.vertices[faces[f][(e + 2) % 3]], c)
                    corner = (v[0] * (u[1] * w[2] - u[2] * w[1]) + v[1] * (u[2] * w[0] - u[0] * w[2])
                              + v[2] * (u[0] * w[1] - u[1] * w[0]))
                    if corner < 1e-4 and (corner >= -1e-4 or not (two[f] or two[g])):
                        shut.add((f, e))
        return [(f, e) for f in range(len(faces)) for e in range(3) if (f, e) not in shut]

    def roof_x(self, mn, mx, peak, material):
        """A gable roof: triangular prism over the x0..x1, z0..z1 rectangle
        at height ``mn[1]``, ridge along x at height ``peak``."""
        (x0, y0, z0), (x1, _, z1) = mn, mx
        zm = (z0 + z1) / 2
        verts = [(x, y0, z0) for x in (x0, x1)] + [(x, y0, z1) for x in (x0, x1)] + [(x, peak, zm) for x in (x0, x1)]
        self.convex(verts, [(0, 1, 3, 2), (0, 2, 4), (1, 3, 5), (0, 1, 5, 4), (2, 3, 5, 4)], material)

    def diamond(self, centre, radius, height, material):
        """An octahedron (a tree crown): four points around ``centre`` at
        ``radius``, apexes ``height`` above and below."""
        cx, cy, cz = centre
        verts = [(cx + radius, cy, cz), (cx, cy, cz + radius), (cx - radius, cy, cz), (cx, cy, cz - radius),
                 (cx, cy + height, cz), (cx, cy - height, cz)]
        self.convex(verts, [(k, (k + 1) % 4, apex) for apex in (4, 5) for k in range(4)], material)

    def append(self, other):
        """Add a copy of ``other``'s faces to this mesh."""
        names = [other.materials[m - 1] for m in other.face_materials]
        bits = [other.face_smoothing.get(k, 1) for k in range(len(other.faces))]
        uvs = [other.vertex_uvs.get(k, (0.0, 0.0)) for k in range(len(other.vertices))] if other.vertex_uvs else None
        self.triangles(other.vertices, other.faces, names, bits, uvs)

    def scaled(self, factor):
        """A copy of this mesh with every vertex multiplied by ``factor``
        about the model origin.

        Faces, materials, smoothing groups and texture coordinates are
        copied as they are. ``parts`` is left empty: it records the
        unscaled build steps (the menu side view and the Blender reference
        collection read it), not the vertices written to the model file.
        """
        out = Mesh()
        out.vertices = [tuple(c * factor for c in p) for p in self.vertices]
        out.faces = list(self.faces)
        out.face_materials = list(self.face_materials)
        out.materials = list(self.materials)
        out.face_smoothing = dict(self.face_smoothing)
        out.vertex_uvs = dict(self.vertex_uvs)
        return out

    def chunks(self, name, flags=0):
        """Model chunks for everything added so far (see ``model_chunks``)."""
        uvs = [self.vertex_uvs.get(i, (0.0, 0.0)) for i in range(len(self.vertices))]
        return model_chunks(name, self.vertices, self.faces, uvs=uvs,
                            materials=self.materials, face_materials=self.face_materials, flags=flags,
                            smoothing=[self.face_smoothing.get(i, 1) for i in range(len(self.faces))])


def material_chunks(name, colour=0xFFFFFF, colour_map=None, index_shade=None,
                    flags=BR_MATF_LIGHT | BR_MATF_SMOOTH, opacity=255,
                    ka=0.5, kd=0.5, ks=0.0, power=20.0, index_base=0, index_range=0):
    """Chunks for one material (br_material_FM in v1dbfile.c, all scalars as
    floats, which BrMaterialLoad's BRT_FLOAT datafile expects), followed by
    optional colour map / shade table references (by identifier, resolved
    with BrMapFind / BrTableFind at load time) and END."""
    r, g, b = (colour >> 16) & 0xFF, (colour >> 8) & 0xFF, colour & 0xFF
    body = struct.pack(">BBBB", r, g, b, opacity)
    body += struct.pack(">ffff", ka, kd, ks, power)
    body += struct.pack(">I", flags)
    body += struct.pack(">ffffff", 1.0, 0.0, 0.0, 1.0, 0.0, 0.0)  # identity map_transform
    body += struct.pack(">BB", index_base, index_range)
    body += struct.pack(">ff", 0.0, 0.0)                          # fog_min, fog_max
    body += struct.pack(">BBB", 0, 0, 0)                          # fog_colour
    body += struct.pack(">i", 0)                                  # subdivide_tolerance
    body += asciz(name)
    out = chunk(CHUNK_MATERIAL, body)
    if colour_map:
        out += chunk(CHUNK_MATERIAL_COLOUR_MAP, asciz(colour_map))
    if index_shade:
        out += chunk(CHUNK_MATERIAL_INDEX_SHADE, asciz(index_shade))
    return out + end()


def material_file(materials):
    """A complete .MAT file; ``materials`` is a list of keyword-argument
    dicts for ``material_chunks``."""
    out = file_info(FILE_TYPE_MATERIAL)
    for m in materials:
        out += material_chunks(**m)
    return out


# br_model flags (BR_MODF_* in br_types.h).
BR_MODF_KEEP_ORIGINAL = 0x0002  # keep faces/vertices after BrModelUpdate

CHUNK_ACTOR = 0x23
CHUNK_ACTOR_MODEL = 0x24
CHUNK_ACTOR_TRANSFORM = 0x25
CHUNK_ACTOR_MATERIAL = 0x26
CHUNK_ACTOR_ADD_CHILD = 0x2A
CHUNK_TRANSFORM_MATRIX34 = 0x2B
FILE_TYPE_ACTORS = 0x01
BR_ACTOR_NONE = 0
BR_ACTOR_MODEL = 1


def actor_chunks(name, model=None, material=None, translation=None, children=(), actor_type=None, rotation=None):
    """Chunks for one actor and its subtree, as BrActorLoad (v1dbfile.c)
    reads them: ACTOR (u8 type, u8 render_style 0 = default, identifier)
    pushes the actor; ACTOR_MODEL / ACTOR_MATERIAL name a model / material
    found by identifier; a TRANSFORM chunk followed by ACTOR_TRANSFORM sets
    its transform; each child is written in full and then attached to the
    actor below it on the stack by ACTOR_ADD_CHILD. ``rotation`` is the nine
    numbers of the matrix rows that turn the actor (default: not turned)."""
    if actor_type is None:
        actor_type = BR_ACTOR_MODEL if model else BR_ACTOR_NONE
    out = chunk(CHUNK_ACTOR, struct.pack(">BB", actor_type, 0) + asciz(name))
    if model:
        out += chunk(CHUNK_ACTOR_MODEL, asciz(model))
    if material:
        out += chunk(CHUNK_ACTOR_MATERIAL, asciz(material))
    if translation is not None:
        # A full matrix (identity rotation): the engine reads t.t.mat of
        # placed props directly, and a translation-only transform leaves those
        # rows zero, which FindNonCarsCB takes for a scaled-down non-car.
        out += chunk(CHUNK_TRANSFORM_MATRIX34, struct.pack(">12f", *(rotation or (1, 0, 0, 0, 1, 0, 0, 0, 1)), *translation))
        out += chunk(CHUNK_ACTOR_TRANSFORM)
    for child in children:
        out += actor_chunks(**child) + chunk(CHUNK_ACTOR_ADD_CHILD)
    return out


def actor_file(root):
    """A complete .ACT file with one actor hierarchy (``root`` is a dict of
    ``actor_chunks`` arguments, children as nested dicts)."""
    return file_info(FILE_TYPE_ACTORS) + actor_chunks(**root) + end()


BR_FONTF_PROPORTIONAL = 0x1


def font_file(glyph_w, glyph_h, glyphs, spacing_x=1, spacing_y=1, proportional=False):
    """A BRender bitmap font (.FNT) as LoadBRFont (font.c) reads it.

    Layout, all big-endian: the 24-byte 32-bit ``br_font`` struct (flags,
    glyph_x, glyph_y, spacing_x, spacing_y, then three pointer slots the
    loader overwrites), 256 signed width bytes, 256 u16 glyph offsets, a u32
    glyph-data size and the glyph data. Each glyph is a 1-bit-per-pixel
    bitmap, ``ceil(width / 8)`` bytes per row, most significant bit leftmost.

    ``glyphs`` maps a character code (0..255) to a list of ``glyph_h`` row
    strings using ``#`` for set pixels; missing characters get width 0.
    """
    widths = [0] * 256
    offsets = [0] * 256
    data = bytearray()
    for code in range(256):
        rows = glyphs.get(code)
        if rows is None:
            continue
        w = max((len(r) for r in rows), default=0) if proportional else glyph_w
        widths[code] = w
        offsets[code] = len(data)
        row_bytes = (w + 7) // 8
        for y in range(glyph_h):
            row = rows[y] if y < len(rows) else ""
            bits = 0
            for x in range(row_bytes * 8):
                bits <<= 1
                if x < len(row) and row[x] == "#":
                    bits |= 1
            data += bits.to_bytes(row_bytes, "big") if row_bytes else b""
    if len(data) > 0xFFFF:
        raise ValueError("font glyph data exceeds 16-bit offsets")
    flags = BR_FONTF_PROPORTIONAL if proportional else 0
    out = struct.pack(">IHHhh", flags, glyph_w, glyph_h, spacing_x, spacing_y) + b"\0" * 12
    out += bytes(w & 0xFF for w in widths)
    out += b"".join(struct.pack(">H", o) for o in offsets)
    out += struct.pack(">I", len(data)) + bytes(data)
    return out


def solid_pixelmap(name, width, height, index):
    """Convenience: one 8-bit pixelmap filled with palette ``index``."""
    return pixelmap_file([(name, width, height, bytes([index]) * (width * height))])
