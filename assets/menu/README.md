# Menu pictures (Blender)

What stands behind the menus of the synthetic test data. `scripts/testdata/menuart.py` puts the logo and the dark frames
on them, and `scripts/testdata/menus.py` says which menu shows which.

| File | Shown | Picture |
| --- | --- | --- |
| `street.png` | Main menu | The village street at dusk after rain, the opponents' headlights |
| `chase.png` | Options, new game, quit | The same street from behind the player's car, sky for the logo |
| `garage.png` | Change car, controls, graphics, load game, network, wreck gallery, credits | A brick workshop with cars at both sides |
| `loading.png` | While a race loads | The cars coming down the street |
| `<driver>.png` | Main menu, change car, start grid | 64x64 portraits, named after the driver's abbreviation in `vehicles/specs.py`. `frank` and `annie` are the player's |

The large ones are 640x480, the size of the menus. The cars are those of [`assets/vehicles`](../vehicles/README.md).

`scripts/testdata/blender/menu/build.py` renders them. It needs Blender's Python module (`pip install bpy`) and takes
two minutes for each large picture:

```sh
python scripts/testdata/blender/menu/build.py                   # everything
python scripts/testdata/blender/menu/build.py garage player     # only these
python scripts/testdata/blender/menu/build.py street --draft --out /tmp/look
```

`scripts/testdata/test_testdata.py` (ctest: `testdata_screens_tests`) checks that each driver has a portrait and
that nothing in the menus covers a picture.

Everything here is an original design; nothing is taken from retail game data.
