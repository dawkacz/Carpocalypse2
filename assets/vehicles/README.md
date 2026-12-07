# Vehicle bodies (Blender)

Each folder is one body design for the synthetic test vehicles, modelled in Blender:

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

Everything here is an original design; nothing is taken from retail game data.
