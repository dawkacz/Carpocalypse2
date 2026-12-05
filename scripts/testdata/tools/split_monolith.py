#!/usr/bin/env python3
"""Extract make_boot_data.py into Gate 0 package modules (run once from scripts/testdata)."""
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "tools", "monolith_source.py")

with open(SRC, encoding="utf-8") as f:
    L = f.readlines()


def body(start, end):
    return "".join(L[start - 1 : end])


def w(rel, text):
    path = os.path.join(ROOT, rel)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8") as f:
        f.write(text)


w(
    "datatree.py",
    '''"""DATA/ tree writer and shared text-line helpers."""
import os

import brfile
import palette

'''
    + body(42, 166),
)

w("vehicles/__init__.py", '"""Vehicle mesh, parts, and car-file writers."""\n')
w("track/__init__.py", '"""Track mesh assembly and DATA/RACES/TESTTRK writer."""\n')
w("generators/__init__.py", '"""Registered DATA/ generator functions."""\n')

w(
    "vehicles/specs.py",
    '''"""Vehicle stems, opponents, and shared colour tables."""
'''
    + body(475, 475)
    + body(802, 815)
    + body(1517, 1613)
    + body(1824, 1824)
    + body(1864, 1868)
    + body(2420, 2421)
    + body(1580, 1586),
)

w(
    "vehicles/mesh.py",
    '''"""In-race vehicle body meshes."""
import brfile

from vehicles.specs import LIGHT_Y

'''
    + body(1589, 1598)
    + body(1670, 1721),
)

w(
    "vehicles/parts.py",
    '''"""Detachable bumper and window part meshes."""
import brfile

from vehicles.mesh import vehicle_cabin
from vehicles.specs import LIGHT_Y, VEHICLE_PARTS

'''
    + body(1616, 1642),
)

w(
    "vehicles/crush.py",
    '''"""Crush (.WAM) text for synthetic vehicles."""
from datatree import v

from vehicles.specs import VEHICLE_PARTS

'''
    + body(1645, 1667),
)

w(
    "vehicles/carfile.py",
    '''"""Car mechanics/cockpit text files and DATA/CARS writer."""
import brfile
import hud
import sounds

from datatree import v
from vehicles.crush import crush_text
from vehicles.mesh import vehicle_mesh
from vehicles.parts import vehicle_parts
from vehicles.specs import (
    DAMAGE_UNITS,
    GRAF_DIRS,
    HEADUP_SLOTS,
    HEADUP_TOP,
    VEHICLES,
    vehicle_colours,
)

'''
    + body(1727, 1821)
    + body(1871, 1916),
)

w(
    "vehicles/images.py",
    '''"""Menu car pictures, portraits, and front-end placeholder art."""
import carart
import glyphs

from track.write import rgb_tuple
from vehicles.specs import OPPONENTS, PORTRAIT_COLOURS, VEHICLES

'''
    + body(2349, 2375)
    + body(2378, 2435)
    + body(2438, 2461),
)

w(
    "track/constants.py",
    '''"""Track-related constants (layout pointers into track.py)."""
import track

'''
    + body(903, 984)
    + body(1035, 1084)
    + body(1344, 1346)
    + body(1376, 1380)
    + body(857, 857),
)

w(
    "track/props.py",
    '''"""Prop models and mesh bounds for track actors."""
import brfile

from track.constants import SHED_HALF

'''
    + body(987, 1032),
)

w(
    "track/perimeter.py",
    '''"""Perimeter blockers and per-tile ground materials."""
import math

import track

from track.constants import (
    PINE_HOUSE_CLEARANCE,
    PINE_ROWS,
    PINE_SPACING,
    PINE_TREE_CLEARANCE,
    TRACK_BARNS,
    TRACK_HOUSES,
    TRACK_SHOPS,
    TRACK_TREES,
    WALL_HEIGHT,
    WALL_INNER,
    WALL_OUTER,
    WOODS_INNER,
)

'''
    + body(1087, 1180),
)

w(
    "track/mesh.py",
    '''"""Ground/scenery track mesh and material table."""
import brfile

from track.constants import (
    PROP_COLOURS,
    SHED_HALF,
    SHED_HEIGHT,
    TRACK_BARNS,
    TRACK_COLOURS,
    TRACK_HALF,
    TRACK_HOUSES,
    TRACK_SHOPS,
    TRACK_TILES,
    TRACK_TREES,
    UNLIT_GROUND,
)
from track.perimeter import add_perimeter, track_ground_material

'''
    + body(1183, 1241),
)

w(
    "track/write.py",
    '''"""Assemble and write DATA/RACES/TESTTRK and NONCARS specs."""
import brfile
import sounds
import track

from datatree import v
from track.constants import (
    CHECKPOINT_TIMER,
    MAP_H,
    MAP_OUTSIDE,
    MAP_SCALE,
    MAP_W,
    NON_CARS,
    PATH_WIDTH,
    SKY_SIZE,
    SMASHABLES,
    TRACK_BARNS,
    TRACK_COLOURS,
    TRACK_HALF,
    TRACK_NAME,
    TRACK_NON_CARS,
    TRACK_SHOPS,
    TRACK_START,
    WALL_OUTER,
)
from track.mesh import track_materials, track_mesh
from track.perimeter import track_ground_material
from track.props import mesh_bounds, prop_mesh

'''
    + body(1244, 1265)
    + body(1268, 1319)
    + body(1322, 1373)
    + body(1383, 1514),
)

w(
    "generators/core.py",
    '''"""Generators for general settings, fonts, audio, powerups, and opponents' models."""
import math
import os
import shutil
import subprocess
import sys

import brfile
import glyphs
import hud
import menus
import palette
import sounds

from datatree import (
    NET_TYPES,
    bunch,
    crush_settings_block,
    empty_smashable_connotations,
    repeat,
    v,
)
from track.constants import COLLECTIBLE_CASH, COLLECTIBLE_REPAIR
from vehicles.specs import GRAF_DIRS, PLAYER_VEHICLE

'''
    + body(169, 474)
    + body(476, 799),
)

w(
    "generators/races.py",
    '''"""OPPONENT.TXT and career/network/ped race lists."""
from datatree import v
from track.constants import TRACK_LAPS
from vehicles.specs import OPPONENTS, RACE_OPPONENTS

'''
    + body(843, 853)
    + body(818, 840)
    + body(860, 900),
)

world_body = body(1919, 2346)
w(
    "generators/world.py",
    '''"""Peds, depth tables, front-end, credits, and shared race FX assets."""
import math
import struct

import brfile
import glyphs
import menus
import palette
import sounds

from datatree import v
from vehicles.images import placeholder_pixels
from vehicles.specs import GRAF_DIRS

'''
    + world_body,
)

registry = '''"""Registry of all DATA/ writers and CLI entry."""
from generators import core, races, world
from track.write import gen_track
from vehicles.carfile import gen_car
from vehicles.images import gen_car_images

GENERATORS = [
    core.gen_prog_act,
    core.gen_general,
    core.gen_keymaps,
    world.gen_key_names,
    core.gen_fonts,
    core.gen_misc_strings,
    core.gen_options,
    core.gen_registry,
    core.gen_status_messages,
    core.gen_misc_pixelmaps,
    core.gen_interface_models,
    core.gen_scrollers,
    core.gen_powerups,
    core.gen_powerup_models,
    races.gen_opponents,
    races.gen_races,
    gen_track,
    world.gen_race_effects,
    gen_car,
    world.gen_ffb,
    world.gen_drones,
    world.gen_shade_tables,
    world.gen_materials,
    world.gen_peds,
    world.gen_interface_strings,
    core.gen_poly_fonts,
    core.gen_dr_fonts,
    world.gen_frontend,
    world.gen_credits,
    gen_car_images,
    core.gen_sound,
]

'''
w("generators/registry.py", registry)

shim = '''#!/usr/bin/env python3
"""Generate a synthetic, copyright-free DATA/ tree that boots the game.

Usage::

    python3 scripts/testdata/make_boot_data.py <out-dir> [--clean]

writes ``<out-dir>/DATA/...`` (``--clean`` first deletes an existing DATA/). Run the game with ``<out-dir>`` as the working
directory (the SDL3 port resolves DATA relative to the current directory).

Package layout (Gate 0): ``datatree``, ``vehicles/``, ``track/``, ``generators/``.
This module keeps the historical CLI and re-exports symbols tests import.
"""
import argparse
import os
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from datatree import DataTree, crush_settings_block  # noqa: E402
from generators.registry import GENERATORS  # noqa: E402
from generators import races  # noqa: E402
from generators import world  # noqa: E402
from track import constants as track_constants  # noqa: E402
from track import mesh as track_mesh_mod  # noqa: E402
from track import perimeter as track_perimeter  # noqa: E402
from track.write import gen_track  # noqa: E402
from generators import core as generators_core  # noqa: E402
from vehicles import specs as vehicle_specs  # noqa: E402

POLY_FONT_COLOURS = generators_core.POLY_FONT_COLOURS

# Re-export public names used by tests and boundary checks.
for _name in (
    "CHECKPOINT_TIMER",
    "COLLECTIBLE_CASH",
    "COLLECTIBLE_REPAIR",
    "MAP_H",
    "MAP_OUTSIDE",
    "MAP_SCALE",
    "MAP_W",
    "NON_CARS",
    "PATH_WIDTH",
    "PINE_HOUSE_CLEARANCE",
    "PINE_ROWS",
    "PINE_SPACING",
    "PINE_TREE_CLEARANCE",
    "PROP_COLOURS",
    "SHED_HALF",
    "SHED_HEIGHT",
    "SKY_SIZE",
    "SMASHABLES",
    "TRACK_BARNS",
    "TRACK_COLOURS",
    "TRACK_COLLECTIBLES",
    "TRACK_HALF",
    "TRACK_HOUSES",
    "TRACK_LAPS",
    "TRACK_NAME",
    "TRACK_NON_CARS",
    "TRACK_SHOPS",
    "TRACK_SMASHABLES",
    "TRACK_START",
    "TRACK_TILES",
    "TRACK_TREES",
    "UNLIT_GROUND",
    "WALL_HEIGHT",
    "WALL_INNER",
    "WALL_OUTER",
    "WALL_SEGMENT",
    "WOODS_INNER",
):
    globals()[_name] = getattr(track_constants, _name)

OPPONENTS = vehicle_specs.OPPONENTS
RACE_OPPONENTS = vehicle_specs.RACE_OPPONENTS
VEHICLES = vehicle_specs.VEHICLES
PLAYER_VEHICLE = vehicle_specs.PLAYER_VEHICLE
VEHICLE_PART_COLOURS = vehicle_specs.VEHICLE_PART_COLOURS
VEHICLE_PARTS = vehicle_specs.VEHICLE_PARTS
LIGHT_Y = vehicle_specs.LIGHT_Y
DAMAGE_UNITS = vehicle_specs.DAMAGE_UNITS
GRAF_DIRS = vehicle_specs.GRAF_DIRS

gen_races = races.gen_races
gen_opponents = races.gen_opponents

track_mesh = track_mesh_mod.track_mesh
track_materials = track_mesh_mod.track_materials
track_ground_material = track_perimeter.track_ground_material
ring_points = track_perimeter.ring_points
perimeter_pines = track_perimeter.perimeter_pines
add_perimeter = track_perimeter.add_perimeter


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.split("\\n\\n")[0])
    parser.add_argument("out_dir", help="directory that will receive DATA/")
    parser.add_argument("--clean", action="store_true", help="delete an existing DATA/ first")
    args = parser.parse_args(argv)
    tree = DataTree(args.out_dir)
    if args.clean and os.path.isdir(tree.root):
        shutil.rmtree(tree.root)
    for gen in GENERATORS:
        gen(tree)
    return 0


if __name__ == "__main__":
    sys.exit(main())
'''

w("make_boot_data.py", shim)
w("__init__.py", '"""Synthetic DATA/ generators for Carpocalypse2 smoke tests."""\n')

print("split complete")