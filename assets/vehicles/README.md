# Vehicle bodies (Blender)

The classic test vehicles come first, [the realistic ones](#the-realistic-vehicles) below. Each of these folders
is one body design for the synthetic test vehicles, modelled in Blender:

| Design | Stems (`scripts/testdata/vehicles/specs.py`) | Look |
| --- | --- | --- |
| `coupe/` | `TESTCAR`, `COUPE` | Low wedge coupe: flared arches, ducktail, twin exhausts, side skirts |
| `hatchback/` | `HATCHBACK` | The coupe tub with the tall cabin, upright hatch and a roof-end spoiler lip |
| `pickup/` | `PICKUP`, `FLATBED` | Long-nose pickup: open bed with wheel tubs, sports bar, chrome grille, side steps |
| `offroad/` | `OFFROAD` | Upright 4x4: dark flares, bull bar, snorkel, roof rack with four spot lamps, steps |
| `lorry/` | `LORRY` | Cab-over tractor: chrome grille, sun visor, wind deflector, fuel tank, exhaust stack, mudguards |
| `loader/` | `LOADER` | Articulated wheel loader: big lugged tyres, lift arms with rams and a Z-bar tilt linkage, ROPS cab with beacon and work lamps, engine hood, counterweight; the bucket (with teeth) is its own actor |

Files in each folder:

- `<design>.blend` — the editable scene. Collection **BODY (exported)** is what the game gets; its
  shell keeps live Bevel/Boolean modifiers (cutters in the hidden **CUTTERS** collection).
  **GAMEPLAY PARTS (procedural reference)** holds the bonnet, doors, lids, bumpers, panes and lorry
  freight as the game builds them, for context only: they are not exported.
- `<design>.obj` — the evaluated body, triangulated, in design units (model units, 1 unit = 6.9 m,
  before `VEHICLE_SCALE` in `scripts/testdata/vehicles/specs.py`; the DATA generator writes every car
  model that much bigger, so the engine and the retail cars keep their own size), y up, nose
  at -z, right at +x, counter-clockwise = outward). `usemtl` names a role (`BODY`, `TYRE`, `HUB`,
  `GLASS`, `WINDOW`, `LIGHTS`, `TAIL`) that becomes that car's own material. Each vertex has a
  cylindrical `vt` (u around Y from the nose, v up the design height) so the BODY paint colour map
  from `scripts/testdata/vehicles/textures.py` wraps without growing the crush vertex count. The
  `# spec:` header is the spec it was built for.
- `<design>.png` — a Cycles preview of the whole car (body plus the procedural parts).
- `<design>_<suffix>.obj` — only for designs that also model a detachable actor in Blender: the loader's
  bucket is `loader/loader_bckt.obj` (collection **ACTOR bckt (exported)**). It follows the same
  conventions and contract (its own 1000-vertex budget, since each actor is its own crushable model)
  and is read by `scripts/testdata/vehicles/loader.py`.

The `.blend` and `.png` are generated together with the `.obj` by
`scripts/testdata/blender/build_vehicles.py`; keep the three in step by re-running it rather than
editing one by hand:

```sh
blender -b -P scripts/testdata/blender/build_vehicles.py -- [design ...]
# or, with the bpy wheel (pip install bpy; needs the Python version that wheel targets):
python scripts/testdata/blender/build_vehicles.py [design ...] [--no-render]
```

The game reads only the OBJ, through `scripts/testdata/vehicles/body_asset.py` (no Blender needed to
generate `DATA/`). Contract, checked by the script and by `scripts/testdata/test_body_assets.py`:

- at most 1000 vertices per body or extra actor (the crush code aborts above 1024 per model);
- inside the vehicle's collision box (1 cm slack) and never below the ground;
- clear of every flap, bumper and pane box, with a small post by each flap hinge so the crush loader
  pins the flap to its own edge;
- every part closed and wound outward.

## The realistic vehicles

Six more vehicles race round the [lakeside village](../tracks/lakeside/README.md). They are made in another way,
which gives them curved bodywork, chrome, number plates, interiors and dirt:

| Folder | Stem | Name in the game | Look |
| --- | --- | --- | --- |
| `estate/` | `ESTATE` | Viator Estate | Boxy dark green family estate of the eighties with a roof rack |
| `micro/` | `MICRO` | Kropka 650 | Tiny yellow rear-engined runabout of the seventies |
| `camper/` | `CAMPER` | Wanderer Camper | Two-tone camper van with curtains and a kayak on the roof |
| `roadster/` | `ROADSTER` | Lagune Roadster | Open blue sports car of the sixties, wire wheels, a suitcase on the boot |
| `firetrk/` | `FIRETRK` | Lakeside Fire Engine | The village's fire engine: ladders, roller shutters, blue lamps |
| `tractor/` | `TRACTOR` | Bocian 28 | Old orange farm tractor, open seat, big ribbed rear tyres |

Each is one Python module in `scripts/testdata/blender/cars/` that describes the bodywork once. The kit makes three
models of it: a detailed one that Cycles photographs from every side, the one that the game draws and dents
(a few hundred vertices per part), and a coarse one for the distance. The game's models wear the photographs.

- `<name>.obj`: every part of the vehicle, in metres, with the hinges of doors and lids in comment lines.
- `skin.png`: the photographs, all on one 1024 x 1024 picture.
- `tail_off.png`, `tail_brk.png`, `tail_rev.png`, `tail_both.png`: the rear lamp in its four states.
- `menu.png`: the picture in the menus. `<name>.png`: a portrait, for people only.

```sh
python scripts/testdata/blender/cars/build.py [name ...] [--draft] [--no-bake | --pictures]
```

`--draft` renders quickly and roughly, `--no-bake` only writes the meshes and `--pictures` adds the last two
pictures to them. `scripts/testdata/vehicles/skinned.py` reads the files, without Blender.

The rules are those above, with two exceptions: mirrors and lamps may stick out of the collision box by 24 cm,
and the parts are open shells. `scripts/testdata/test_skinned.py` (ctest: `vehicle_skin_tests`) checks them.

`C2_CAR=ESTATE.TXT` starts a race in any of them.

Everything here is an original design; nothing is taken from retail game data.
