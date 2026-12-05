#!/usr/bin/env python3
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
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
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
