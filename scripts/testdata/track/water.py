"""How the river's water looks, and how the engine knows a car is under it.

``track.river`` lays out the water sheet. This module dresses it and keeps
the underwater stretch behaving like water:

- ``TEXTURE``: tileable wind ripples for the sheet, the picture ``water`` of
  ``assets/effects`` (blender/effects/build.py). A flat translucent colour
  read as a sheet of blue plastic; the original tracks use a textured,
  moving surface.
- ``funk_lines``: a FUNK entry that rolls the texture across the sheet
  (``eMatrix_mod_roll``: ProcessFunkotronics writes the material's
  map_transform translation every frame), so the surface drifts.
- ``underwater_volumes``: BOX special volumes under the sheet.

Why the volumes: a car only finds the water plane (``water_d``) through
the ``!`` face that GetFacesInBox collects around it (NewFacesListCallback,
car.c). A car on the bed of the underwater shortcut is wholly below the
sheet, so it found no water face and was not in water at all. Its chase
camera floats about a third of a unit above the car, which put it right on
the water plane: the "camera looks from the water surface" view. With the
deeper bed (``river.BED_Y``) the camera stays under the sheet, and inside
these volumes the car gets water physics, SetTintedFromSpecialVolume
(tintedpoly.c) tints the screen with the water colour, and the camera
wobbles (camera effect index 0, depth.c), as under the original games'
water.

Heights are model units (1 unit = 6.9 m), like the rest of ``track``.
"""
import math

from . import river

# Pixelmap identifier of the ripple texture (BrMapFind finds it by name).
TEXTURE = "WATERTEX"
# World units per texture repeat, about 10 m.
TEXTURE_TILE = 1.5
# Texture repeats per second along u and v (FUNK "roll", linear). Slow and
# not equal, so the drift is not a plain diagonal. A drift across one tile
# takes ~25 s: a lazy current, not a waterfall.
ROLL_SPEED = (0.04, 0.025)
# Sheet opacity (0..255). Opaque enough that the green banks under the sheet's
# edges do not turn it green; the bed and the shortcut road still show through.
OPACITY = 210

# Underwater volume physics, shared with the DEFAULT volume (``track.write``):
# viscosity above 2 is what the physics treats as deep water, and a gravity
# multiplier under 1 is what SetTintedFromSpecialVolume / UpdateTintedPolys
# need before they tint the screen.
GRAVITY = 0.85
VISCOSITY = 4.0
# Muffled engine pitch while submerged (engine noise index 2).
ENGINE_NOISE = 2
# A volume box covers at most this much river centreline (units). Short
# enough that a straight box stays under the sheet round the river's bends.
VOLUME_STEP = 2.4
# Box bottom below the bed, so a car on the bed (and one sitting a little
# into it after a landing) is well inside.
VOLUME_FLOOR = river.BED_Y - 0.3

# The sheet without its texture (0xRRGGBB): the mean of the ripples.
COLOUR = 0x2C6C8E


def sheet_uv(x, z):
    """Texture coordinates of a water-sheet vertex at world (x, z).

    Planar in world space, so neighbouring quads and the separate chains
    meet without a seam and the ripples keep one size along the bends.
    """
    return (x / TEXTURE_TILE, z / TEXTURE_TILE)


def material():
    """The ``!`` water material (``brfile.material_chunks`` arguments).

    ``!`` first is the engine's non-solid water; the second character is not
    ``!``, so a car under the sheet is not drowned. Two-sided, so the sheet
    is visible from the bed. Lit, with the ripple texture.
    """
    from brfile import BR_MATF_LIGHT, BR_MATF_TWO_SIDED
    return dict(name=river.WATER_MATERIAL, colour=COLOUR,
                colour_map=TEXTURE, flags=BR_MATF_LIGHT | BR_MATF_TWO_SIDED,
                opacity=OPACITY, ka=0.75, kd=0.35)


def funk_lines():
    """Lines between ``START OF FUNK`` and ``END OF FUNK`` (AddFunkotronics, world.c).

    Material, nature ("constant": always running), matrix modification
    "roll" moved "linear" at ``ROLL_SPEED`` (repeats per second; the
    reader stores 1000 / speed as the period in ms), no lighting animation
    and no texture animation. "none" is not a command name, so the reader
    maps it to eMove_none / eTexture_animation_none.
    """
    return [
        river.WATER_MATERIAL,
        "constant\t// funk nature",
        "roll\t// matrix modification: scroll the texture",
        "linear\t// roll movement",
        "%s,%s\t// roll speed u,v (repeats per second)" % ROLL_SPEED,
        "none\t// lighting animation",
        "none\t// texture animation",
    ]


def underwater_volumes():
    """Box matrices for the water under the sheet, one per stretch of each chain.

    Each is ``(row0, row1, row2, row3)``: the images of the unit cube's x, y
    and z half-axes and its centre, which ReadSpecialVolumes reads as the
    box's matrix (a point is inside when the inverse maps it into
    [-1, 1]^3). x runs along the river, y up from ``VOLUME_FLOOR`` to the
    water plane, z across the sheet's width. The top is the water plane
    itself, so a car on a bridge deck (``river.DECK_Y``) is never inside.
    """
    half_h = (river.WATER_Y - VOLUME_FLOOR) / 2.0
    cy = VOLUME_FLOOR + half_h
    boxes = []
    for chain in river.water_chains():
        if len(chain) < 2:
            continue
        start = 0
        while start < len(chain) - 1:
            # Grow the stretch while it stays within VOLUME_STEP of its start.
            end = start + 1
            while end + 1 < len(chain) and math.hypot(chain[end + 1][0] - chain[start][0],
                                                        chain[end + 1][1] - chain[start][1]) <= VOLUME_STEP:
                end += 1
            (x0, z0), (x1, z1) = chain[start], chain[end]
            length = math.hypot(x1 - x0, z1 - z0) or 1e-3
            ax, az = (x1 - x0) / length, (z1 - z0) / length
            # Overlap the next box a little so a car never drops out at a seam.
            half_l = length / 2.0 + 0.2
            boxes.append((
                (ax * half_l, 0.0, az * half_l),
                (0.0, half_h, 0.0),
                (-az * river.WATER_HALF, 0.0, ax * river.WATER_HALF),
                ((x0 + x1) / 2.0, cy, (z0 + z1) / 2.0),
            ))
            start = end
    return boxes


def special_volume_lines(boxes, sounds):
    """``ReadSpecialVolumes`` lines for ``boxes`` (each a ``BOX`` entry).

    After the matrix rows, ParseSpecialVolume reads the volume itself:
    gravity, viscosity, car and pedestrian damage per ms, camera effect
    index (0: wobble), sky colour (-1: keep the sky), windscreen material,
    entry and exit noises, engine noise index, material modifier index and,
    for a BOX, a sound-effect type ("none": no ambient sound).
    """
    lines = []
    for k, rows in enumerate(boxes):
        lines.append("BOX\t// underwater volume %d" % k)
        lines += ["%.4f,%.4f,%.4f" % row for row in rows]
        lines += [
            "%s\t// gravity multiplier" % GRAVITY,
            "%s\t// viscosity multiplier" % VISCOSITY,
            "0\t// car damage per millisecond",
            "0\t// pedestrian damage per millisecond",
            "0\t// camera effect index (wobble)",
            "-1\t// sky colour (keep the sky)",
            "none\t// windscreen material",
            "%d\t// entry noise" % sounds.VOLUME_ENTRY,
            "%d\t// exit noise" % sounds.VOLUME_EXIT,
            "%d\t// engine noise index" % ENGINE_NOISE,
            "0\t// material index",
            "none\t// sound effect type",
        ]
    return lines
