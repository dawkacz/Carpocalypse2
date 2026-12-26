"""Original paint and light pixelmaps for the synthetic test cars.

Every retail car archive carries ``.P08`` / ``.P16`` textures on the body;
the Blender bodies are UV-mapped (``build_vehicles.export_obj``) and these
maps are what those UVs sample. Nothing here is taken from retail files:
each stem gets a small procedural livery derived from its body colour and
``menu_livery`` mark.

``LoadCar`` loads every PIX under ``CARS/<name>/PIX8`` and ``PIX16`` before
the materials, so ``colour_map`` identifiers resolve with ``BrMapFind``.

Brake and reverse lamps (#86) use FUNK ``frames`` driven by ``texturebits``
``BV`` (``SetTextureBits`` in car.c: brake → bit B, reverse → bit V). The
TAIL material's colour map is swapped between four frames: off, brake,
reverse, both.
"""
import math

from vehicles import skinned
from vehicles.specs import VEHICLES

# Power-of-two paint map. Large enough that panel lines stay sharp when the
# car fills the chase camera; small enough to keep the smoke DATA tree light.
PAINT_SIZE = 64
# Tail lamp frames for FUNK texturebits; square and tiny.
LIGHT_SIZE = 16

# Frame order matches CalculateTextureBitsValue for the bit string "BV":
# bit0 = B (brake), bit1 = V (reverse) → values 0..3.
TAIL_FRAME_SUFFIXES = ("OFF", "BRK", "REV", "BOTH")


def _rgb(colour):
    """0xRRGGBB -> (r, g, b)."""
    return ((colour >> 16) & 0xFF, (colour >> 8) & 0xFF, colour & 0xFF)


def _mix(a, b, t):
    return tuple(int(round(a[i] + (b[i] - a[i]) * t)) for i in range(3))


def _shade(c, k):
    """Scale RGB by ``k`` (clamped)."""
    return tuple(max(0, min(255, int(round(c[i] * k)))) for i in range(3))


def paint_map_name(spec):
    """Pixelmap identifier of ``spec``'s body paint (``BrMapFind`` / colour_map)."""
    return spec["name"] + "BODY"


def paint_pixels(spec, size=PAINT_SIZE):
    """Row-major (r, g, b) body paint for ``spec``, ``size`` square.

    UVs from the Blender export are cylindrical around Y (u around the car,
    v up the height), so horizontal bands are belt lines and vertical bands
    are pillars / door cuts. ``menu_livery`` 1 (COUPE) adds a shoulder stripe.
    """
    base = _rgb(spec["colour"])
    dark = _shade(base, 0.55)
    light = _mix(base, (255, 255, 255), 0.28)
    accent = _shade(base, 0.35) if spec.get("menu_livery", 0) else dark
    out = []
    for j in range(size):
        v = (j + 0.5) / size
        for i in range(size):
            u = (i + 0.5) / size
            # Soft metallic shade along the belt so a flat map still reads as paint.
            tone = 0.88 + 0.12 * math.sin(u * math.pi * 2.0)
            c = _shade(base, tone)
            # Panel / door seam every quarter turn (four "sides").
            frac = (u * 4.0) % 1.0
            seam = min(frac, 1.0 - frac)
            if seam < 0.035:
                c = _mix(c, dark, 1.0 - seam / 0.035)
            # Rocker / sill darker band near the bottom of the UV.
            if v < 0.18:
                c = _mix(c, dark, 0.55 * (1.0 - v / 0.18))
            # Roof highlight near the top.
            if v > 0.78:
                c = _mix(c, light, 0.4 * ((v - 0.78) / 0.22))
            # Optional shoulder livery (COUPE band).
            if spec.get("menu_livery", 0) and 0.42 <= v <= 0.55:
                c = _mix(c, accent, 0.85)
                if abs(v - 0.485) < 0.012:
                    c = _mix(c, (255, 255, 255), 0.35)
            # Fine noise so neighbouring cars of the same colour still differ.
            n = ((i * 37 + j * 91 + len(spec["name"]) * 13) % 17) / 17.0
            c = _mix(c, light if n > 0.5 else dark, 0.06 * abs(n - 0.5) * 2.0)
            out.append(c)
    return out


def tail_map_name(spec, frame):
    """Pixelmap id of one TAIL FUNK frame (``frame`` in ``TAIL_FRAME_SUFFIXES``)."""
    if frame not in TAIL_FRAME_SUFFIXES:
        raise ValueError("unknown tail frame %r" % (frame,))
    return "%sTL%s" % (spec["name"], frame)  # "TL", as HATCHBACKTAILBOTH is over datatree.IMAGE_STEM_MAX


def tail_pixels(spec, frame, size=LIGHT_SIZE):
    """Lamp tile for one TAIL FUNK frame (off / brake / reverse / both)."""
    brake = frame in ("BRK", "BOTH")
    reverse = frame in ("REV", "BOTH")
    if brake and reverse:
        colour = (255, 200, 180)
    elif brake:
        colour = (255, 48, 40)
    elif reverse:
        colour = (240, 240, 255)
    else:
        colour = (72, 16, 14)
    edge = _shade(colour, 0.45)
    out = []
    mid = (size - 1) / 2.0
    for j in range(size):
        for i in range(size):
            r = math.hypot(i - mid, j - mid) / max(1.0, mid)
            if r > 1.0:
                out.append(edge)
            else:
                out.append(_mix(colour, edge, r * r * 0.55))
    return out


def vehicle_paint_materials(spec):
    """``brfile.material_chunks`` kwargs for ``spec``, with BODY and TAIL mapped.

    BODY samples the paint colour map. TAIL starts on the off lamp frame so
    FUNK can swap in brake/reverse frames. A reflective windscreen material
    (``images.reflective_material_name``) samples a soft sky map for #88.
    Other parts stay flat colours.
    """
    from brfile import BR_MATF_LIGHT
    from vehicles.images import reflective_map_name, reflective_material_name
    from vehicles.specs import vehicle_colours

    mats = []
    body = spec["name"] + ".MAT"
    tail = spec["name"] + "TAIL.MAT"
    for name, colour in vehicle_colours(spec).items():
        entry = dict(name=name, colour=colour, flags=BR_MATF_LIGHT, ka=0.7, kd=0.5)
        if name == body:
            # White modulate so the paint map carries the livery colour;
            # SmoothificateCarMaterial still lights at ka/kd.
            entry["colour"] = 0xFFFFFF
            entry["colour_map"] = paint_map_name(spec)
        elif name == tail:
            entry["colour"] = 0xFFFFFF
            entry["colour_map"] = tail_map_name(spec, "OFF")
        elif "skin" in spec:
            entry["colour_map"] = skinned.glass_map(spec)
        mats.append(entry)
    mats.append(dict(
        name=reflective_material_name(spec), colour=0xC8E0F0, colour_map=reflective_map_name(spec),
        flags=BR_MATF_LIGHT, ka=0.85, kd=0.25, opacity=180))
    return mats


def funk_lines(spec):
    """Lines between ``START OF FUNK`` and ``END OF FUNK`` for ``spec``.

    AddFunkotronics (world.c) read order for a frames/texturebits entry:
    material, nature, matrix type (\"none\" → eMatrix_mod_none), lighting
    (\"none\" → eMove_none), texture animation \"frames\", time mode,
    move mode \"texturebits\", bit string, frame count, then one pixelmap
    identifier per frame. \"BV\" matches SetTextureBits: brake bit B, reverse
    bit V, so the four TAIL frames are selected as 0..3. The time mode has to be
    \"accurate\": in \"approximate\" mode the engine (FunkThoseTronics, 0x00477230)
    goes to the next frame whenever a period has passed, and what it takes for
    the period is the pointer to the bits, so the lamps cycled or stayed off.
    """
    lines = [
        spec["name"] + "TAIL.MAT",
        "constant\t// funk nature",
        "none\t// matrix modification",
        "none\t// lighting animation",
        "frames\t// texture animation",
        "accurate\t// time mode: the other one takes the bits for a period",
        "texturebits\t// frame select from car texture bits",
        "BV\t// brake (B) + reverse (V)",
        "%d\t// frame count" % len(TAIL_FRAME_SUFFIXES),
    ]
    lines += [tail_map_name(spec, frame) for frame in TAIL_FRAME_SUFFIXES]
    return lines


def write_vehicle_pixelmaps(t, spec):
    """Write paint and TAIL FUNK frame PIX under ``CARS/<name>/`` for ``spec``."""
    if "skin" in spec:
        skinned.write_pixelmaps(t, spec, paint_map_name(spec), {f: tail_map_name(spec, f) for f in TAIL_FRAME_SUFFIXES})
        return
    d = "CARS/" + spec["name"]
    t.image(d, paint_map_name(spec), PAINT_SIZE, PAINT_SIZE, rgb=paint_pixels(spec))
    for frame in TAIL_FRAME_SUFFIXES:
        t.image(d, tail_map_name(spec, frame), LIGHT_SIZE, LIGHT_SIZE,
                rgb=tail_pixels(spec, frame))


def write_all_vehicle_pixelmaps(t):
    """Paint + lamp PIX for every stem in ``VEHICLES``."""
    for spec in VEHICLES:
        write_vehicle_pixelmaps(t, spec)
