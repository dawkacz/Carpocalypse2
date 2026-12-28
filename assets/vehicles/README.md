# Vehicles (Blender)

Each folder is one vehicle design for the synthetic test data. Eight of them are the stems of the test track, six
race round the [lakeside village](../tracks/lakeside/README.md):

| Folder | Stem (`scripts/testdata/vehicles/specs.py`) | Name in the game | Look |
| --- | --- | --- | --- |
| `coupe/` | `TESTCAR` | Striga GT | Low two-door coupe with flared arches and a boot lid |
| `coupegt/` | `COUPE` | Zefir Coupe | The same coupe with two stripes |
| `hatchback/` | `HATCHBACK` | Pliszka 1100 | Tall two-door hatchback |
| `pickup/` | `PICKUP` | Burza Pickup | Long-nose pickup with an open bed and a tailgate |
| `flatbed/` | `FLATBED` | Mulina Flatbed | Yellow works truck with a wooden deck |
| `offroad/` | `OFFROAD` | Kozica 4x4 | Upright 4x4: flares, bull bar, snorkel, roof rack, spare wheel on the tailgate |
| `lorry/` | `LORRY` | Tytan 12 | Cab-over lorry with a cargo box and two barn doors |
| `loader/` | `LOADER` | Borsuk Loader | Articulated wheel loader with lugged tyres and a bucket |
| `estate/` | `ESTATE` | Viator Estate | Boxy dark green family estate of the eighties with a roof rack |
| `micro/` | `MICRO` | Kropka 650 | Tiny yellow rear-engined runabout of the seventies |
| `camper/` | `CAMPER` | Wanderer Camper | Two-tone camper van with curtains and a kayak on the roof |
| `roadster/` | `ROADSTER` | Lagune Roadster | Open blue sports car of the sixties, wire wheels, a suitcase on the boot |
| `firetrk/` | `FIRETRK` | Lakeside Fire Engine | The village's fire engine: ladders, roller shutters, blue lamps |
| `tractor/` | `TRACTOR` | Bocian 28 | Old orange farm tractor, open seat, big ribbed rear tyres |

Each is one Python module in `scripts/testdata/blender/cars/` that describes the bodywork once (`road.py` holds what
the two-door road cars share). The kit makes three models of it: a detailed one that Cycles photographs from every
side, the one that the game draws and dents (a few hundred vertices per part), and a coarse one for the distance.
The game's models wear the photographs.

- `<name>.obj`: every part of the vehicle, in metres (x right, y up, nose at -z), with the hinges of doors and lids
  in comment lines.
- `skin.png`: the photographs, all on one 1024 x 1024 picture.
- `tail_off.png`, `tail_brk.png`, `tail_rev.png`, `tail_both.png`: the rear lamp in its four states.
- `menu.png`: the picture in the menus. `<name>.png`: a portrait, for people only.

```sh
python scripts/testdata/blender/cars/build.py [name ...] [--draft] [--no-bake | --pictures]
```

This needs Blender's Python module (`pip install bpy`). `--draft` renders quickly and roughly, `--no-bake` only
writes the meshes and `--pictures` adds the last two pictures to them. `scripts/testdata/vehicles/skinned.py` reads
the files, without Blender: generating `DATA/` needs no Blender.

## Damage and lights

- Each part is its own `o` block, and becomes its own crushable actor. Doors, bonnets and lids swing on their hinges
  and can tear off; bumpers, window panes, mudguards, the lorry's cargo box and the loader's bucket come off.
- At most 1000 vertices per part (the crush code aborts above 1024 per model).
- Faces with the material `LIT` (headlamp glass) and `TAIL` are what the lights mod puts its lamps on; `TAIL` also
  swaps pictures when the car brakes or reverses.
- A part stays inside the vehicle's collision box, but mirrors and lamps may stick out by 24 cm, and never goes
  below the ground.

`scripts/testdata/test_skinned.py` (ctest: `vehicle_skin_tests`) checks all this.

`C2_CAR=ESTATE.TXT` starts a race in any of them.

Everything here is an original design; nothing is taken from retail game data.
