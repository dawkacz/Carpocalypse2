"""Sizes and names shared by the lakeside track's Blender and DATA scripts."""

TRACK_NAME = "LAKEVIL"

# Game units per metre of the modelled world. One unit is 6.9 m, but the test
# vehicles are drawn 1.3 times life size (vehicles.specs.VEHICLE_SCALE), so
# houses, trees and road widths follow, or the cars would look like lorries.
METRE = 1.3 / 6.9

# The sky picture: half the horizon wide, wrapped twice; degrees above and
# below the horizon that its rows cover (linear, as MungeSkyModel maps them).
SKY_WIDTH, SKY_HEIGHT = 2048, 512
SKY_TOP, SKY_BOTTOM = 37.0, -8.0
SKY_REPETITIONS = 2
