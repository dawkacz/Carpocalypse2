# Lakeside village (`LAKEVIL`)

A race through a village on the shore of a lake. The road circles the lake clockwise: through the cobbled
village street, past the boathouse, over a stone bridge at the lake's outflow, past a campsite, through the
woods, past a farm and a beach, and back. 1.5 km a lap, two laps. A plank bridge by way of the island cuts the lap
short; it is narrow, and its railings break.

Start it with `C2_RACE=LAKEVIL.TXT`, or pick "Lakeside Village" in the race menu. The six opponents are
villagers in the vehicles of [`assets/vehicles`](../../vehicles/README.md) made for this track.

## What is in here

| Files | What | Made by (`scripts/testdata/blender/lakeside/`) |
| --- | --- | --- |
| `ground.obj` | The land with its roads, pavements, shore and lake bed, in game units | `terrain.py` |
| `textures/` | Grounds, walls and trims | `ground.py`, `trims.py` |
| `textures/HOUSE*.png` … | A sheet of facades for every building | `buildings.py`, `facade.py` |
| `textures/SKY.png` | Half the horizon: clouds, haze, wooded hills | `sky.py` |
| `models/` | Buildings, trees, reeds, street furniture, boats, tents, signs, in metres | `buildings.py`, `plants.py`, `props.py` |

Textures are photographs of detailed models, not drawings. A facade, for instance, is a wall with real window
reveals, frames, sills and shutters that Cycles renders from the front. The house in the game is a flat wall
that wears the picture. Cobbles, planks, tiles, grass blades and leaves are made the same way.

Everything is an original design. No picture, model or text comes from the retail game or from a library, and
the names on shops and signs are made up.

## How it becomes a track

`scripts/testdata/lakeside/` turns these files into `DATA/RACES/LAKEVIL` with nothing but Python's standard
library:

| Module | What it decides |
| --- | --- |
| `layout.py` | Where roads, shore, buildings and woods are: the one plan that the Blender scripts, the track and the tests share |
| `paths.py` | The grid, the opponents' start points, five checkpoint gates, the opponents' ways |
| `props.py` | Things to hit: which are solid, fall over (lamps, benches, tents, …) or break (fences, railings, panes) |
| `scatter.py` | Trees, bushes, reeds and flowers, the same ones every time |
| `bridges.py` | The plank bridge and the stone bridge |
| `scene.py` | Sorts all of it into the track's columns, and builds the lake's mirror image |
| `write.py` | Writes the files |

Some things are done in an unusual way:

- **The lake is a mirror.** The engine has no reflections. Upside-down copies of the shore, trees and houses,
  and of the sky, lie under a translucent, drifting sheet of water.
- **Scale.** One unit is 6.9 m, but the vehicles are drawn 1.3 times life size (`VEHICLE_SCALE`), so the
  village is too (`METRE` in `constants.py`).
- **Named opponents need start points.** The engine puts an opponent that `RACES.TXT` names on the network
  start point of its number, not on the grid. In a track without such points all of them start in one spot at
  the origin, which here is the bottom of the lake.
- **Opponents' ways are coarse.** The engine takes a car to its next path section within a third of the section's
  length from the node, so `opponent_paths.py` makes the sections as long as the bends allow. Their speed limits are in
  metres a second. Opponents turn off at random, so the narrow cross lanes and the plank bridge are left out.
- **Few, big models.** Every column of the map is one model with all that is solid in it, so the whole village
  can be in view at once.

## Changing it

After a change to `layout.py` that moves a road, the shore or a house, shape the ground again; after a change to
a Blender script run that script, with the names of what to redo:

```sh
python scripts/testdata/blender/lakeside/terrain.py
python scripts/testdata/blender/lakeside/buildings.py HOUSE1 INN
```

They need Blender's Python module (`pip install bpy`, for the Python version that wheel targets), numpy and
Pillow. Then run `python3 scripts/testdata/test_lakeside.py` (ctest: `lakeside_track_tests`). It checks that
houses and trees keep clear of the roads, that gates and opponents' ways are drivable, that the plank bridge
has no steps, and that the track stays within the engine's limits.
