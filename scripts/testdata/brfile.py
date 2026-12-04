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

import struct

# Chunk ids (src/brender/core/v1db/chunkids.h).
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
    """A NUL-terminated string as ``DF_TYPE_ASCIZ`` expects (max 255 chars)."""
    data = text.encode("ascii")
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
    ``br_pixelmap_FM`` in src/brender/core/pixelmap/pmfile.c.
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


def model_chunks(name, vertices, faces, uvs=None, materials=None, face_materials=None):
    """Chunks for one model, in the order BrModelLoadMany (v1dbfile.c) needs:
    MODEL (pushes an empty br_model), VERTICES, VERTEX_UV, FACES,
    MATERIAL_INDEX, FACE_MATERIAL, END.

    ``vertices`` are (x, y, z) floats in model space; ``faces`` are vertex
    index triples; ``uvs`` optional (u, v) per vertex; ``materials`` an
    optional list of material names (resolved with BrMaterialFind at load);
    ``face_materials`` per-face 1-based indices into ``materials`` (0 = none).
    Scalars are written as IEEE floats, which is what models loaded with
    BRT_FLOAT expect.
    """
    out = chunk(CHUNK_MODEL, struct.pack(">H", 0) + asciz(name))
    out += chunk(CHUNK_MODEL_VERTICES, struct.pack(">I", len(vertices))
                 + b"".join(struct.pack(">fff", *p) for p in vertices))
    if uvs is not None:
        out += chunk(CHUNK_MODEL_VERTEX_UV, struct.pack(">I", len(uvs))
                     + b"".join(struct.pack(">ff", *uv) for uv in uvs))
    # br_face_FM: three u16 vertex indices, u16 smoothing group, u8 flags.
    out += chunk(CHUNK_MODEL_FACES, struct.pack(">I", len(faces))
                 + b"".join(struct.pack(">HHHHB", a, b, c, 1, 0) for a, b, c in faces))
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


def box_model_chunks(name, min_xyz, max_xyz, material=None):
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
    return model_chunks(name, verts, faces, uvs=uvs, materials=[material] if material else None)


def box_model(name, min_xyz, max_xyz, material=None):
    """A complete .DAT file with one box model (see ``box_model_chunks``)."""
    return file_info(FILE_TYPE_MODEL) + box_model_chunks(name, min_xyz, max_xyz, material)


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
