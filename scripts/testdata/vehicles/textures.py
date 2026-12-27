"""Material names and pixelmaps of the test cars.

The pictures are the designs' own (``vehicles/skinned.py``): the photographs
that every part wears, four of the rear lamps and the window glass.
``LoadCar`` loads every PIX under ``CARS/<name>/PIX8`` and ``PIX16`` before
the materials, so ``colour_map`` identifiers resolve with ``BrMapFind``.

Brake and reverse lamps (#86) use FUNK ``frames`` driven by ``texturebits``
``BV`` (``SetTextureBits`` in car.c: brake -> bit B, reverse -> bit V). The
TAIL material's colour map is swapped between four frames: off, brake,
reverse, both.
"""
from vehicles import skinned
from vehicles.specs import VEHICLES

# Frame order matches CalculateTextureBitsValue for the bit string "BV":
# bit0 = B (brake), bit1 = V (reverse) -> values 0..3.
TAIL_FRAME_SUFFIXES = ("OFF", "BRK", "REV", "BOTH")


def paint_map_name(spec):
    """Pixelmap identifier of ``spec``'s body paint (``BrMapFind`` / colour_map)."""
    return spec["name"] + "BODY"


def tail_map_name(spec, frame):
    """Pixelmap id of one TAIL FUNK frame (``frame`` in ``TAIL_FRAME_SUFFIXES``)."""
    if frame not in TAIL_FRAME_SUFFIXES:
        raise ValueError("unknown tail frame %r" % (frame,))
    return "%sTL%s" % (spec["name"], frame)  # "TL", as HATCHBACKTAILBOTH is over datatree.IMAGE_STEM_MAX


def vehicle_paint_materials(spec):
    """``brfile.material_chunks`` kwargs for ``spec``.

    The body and the headlamps sample the photographs; TAIL starts on the off
    lamp frame so FUNK can swap in brake/reverse frames; the windows are tinted
    glass. A reflective windscreen material
    (``images.reflective_material_name``) samples a soft sky map for #88.
    """
    from brfile import BR_MATF_LIGHT
    from vehicles.images import reflective_map_name, reflective_material_name
    from vehicles.specs import vehicle_colours

    maps = {"": paint_map_name(spec), "LIT": paint_map_name(spec), "TAIL": tail_map_name(spec, "OFF"),
            "WINDOW": skinned.glass_map(spec)}
    mats = [dict(name=spec["name"] + part + ".MAT", colour=vehicle_colours(spec)[spec["name"] + part + ".MAT"],
                 colour_map=colour_map, flags=BR_MATF_LIGHT, ka=0.7, kd=0.5) for part, colour_map in maps.items()]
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
    """Write the photographs, TAIL FUNK frames and glass under ``CARS/<name>/``."""
    skinned.write_pixelmaps(t, spec, paint_map_name(spec), {f: tail_map_name(spec, f) for f in TAIL_FRAME_SUFFIXES})


def write_all_vehicle_pixelmaps(t):
    """Pictures for every stem in ``VEHICLES``."""
    for spec in VEHICLES:
        write_vehicle_pixelmaps(t, spec)
