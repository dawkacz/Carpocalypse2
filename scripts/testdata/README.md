# Synthetic test data

`make_boot_data.py` writes a small `DATA/` tree, made from scratch, that takes the SDL3 port from start-up
through `InitialiseApplication` to the interactive front end, with data for every menu. It is for
smoke-testing the engine without the retail game files. It also writes one track (`RACES/TESTTRK`: a
sunny cartoon day, with a sky texture, grass, a winding road with esses, a hairpin, an infield shortcut and red and white kerbs,
and a few box houses and trees), eight vehicles (`VEHICLES`: the player's red car
`CARS/TESTCAR`, with an analogue tacho because the digital one overruns `gRevs`, plus a blue pickup,
an orange off-roader, a purple lorry, three extra cars — `COUPE`, `HATCHBACK` and `FLATBED` — and an
amber wheel loader, `LOADER`). A second, realistic track and six more vehicles are described under
[The lakeside village](#the-lakeside-village). All fourteen are modelled in Blender
([`assets/vehicles/README.md`](../../assets/vehicles/README.md)). The generator also writes
the race effects they need, so a race starts: run with `C2_RACE=TESTTRK.TXT` to skip the front end. The track file is
`VERSION 1` because the lighting block it adds is what lights 16-bit track materials; without it the
world renders almost black.

The track also has things to hit and collect:

- **Loose props** (`NON_CARS`, read from `NONCARS/<model>.TXT`): street lamps, road signs, striped
  poles and trash bins along the road. The car knocks them over and keeps going.
- **Breakables** (`SMASHABLES`): two shops with glass fronts, two barns with plank walls, and a picket
  fence along the bottom straight. All break into shards.
- **Collectibles:** spinning coins on the road and in the barns (cash, powerup 66), and toolboxes in
  the shops (repair, powerup 67).
- **Small things need open edges.** A car touches a collectible or a breakable by its edges. When the game
  loads a track it shuts the edges of flat and hollow surfaces, and it takes everything on a very small thing
  for flat. `Mesh.open_edges` (`brfile.py`) tells which edges are left, and the tests check it for both
  tracks. That is why the faces of the coins stand out over their edge by a hair.
- **Detachable car parts:** each part of a vehicle is its own model actor named in the car's `.WAM`. Bumpers,
  window panes and mudguards are `detach` entries; bonnets, doors, boot lids and tailgates are `flap` entries
  (hinge vertex indices into that part's mesh, kev-o-flap 0 so a hard hit can still tear them off). Door names
  contain `door` or `dor`, which is how the loader marks `is_door`. The lorry also has a cargo box
  (`lorrycargo`) with two barn doors on it (`lorryldor`, `lorryrdor`); the cab and chassis stay on the body
  actor. The loader's bucket (`loaderbckt`) is a `hard`, `normal`-ease `detach` entry.
- **Pedestrians:** eight people ([`assets/peds/README.md`](../../assets/peds/README.md)) walk about on the grass of
  the test track and in the village's streets. They dodge or panic when a car comes, bleed and lose lumps when hit,
  and get up again if they can.
- **Effects:** cars blow up, burn and smoke, wheels raise dust, rivers and lakes splash
  ([`assets/effects/README.md`](../../assets/effects/README.md)).
- **Menus:** the village at dusk and its workshop behind dark panels, a face for every driver, and a loading screen
  ([`assets/menu/README.md`](../../assets/menu/README.md)).

## Package layout (generators)

Gate 0 split the former monolithic `make_boot_data.py` into modules so parallel work can own disjoint
files without merge conflicts. The CLI entry is still `make_boot_data.py`; it registers writers from
`generators/registry.py`.

| Module | Role |
| --- | --- |
| `datatree.py` | `DataTree`, text-line helpers (`v`, `bunch`, crush settings splice) |
| `vehicles/` | `specs`, `handling` (tuned grip and power, written by `tools/autotune_handling.py`), `skinned` (reads the Blender designs), `crush`, `carfile`, `textures`, `images`, `wheels`, `lod` |
| `track/` | `layout.py` (centreline geometry), `surface.py` (arched road and pavement ribbons), `elevation.py` (hills, camber, verge ripple), `river.py` (river bed, water sheet, bridges), `water.py` (the sheet's texture size, FUNK drift, underwater volumes), `constants`, `props`, `perimeter`, `mesh`, `write` |
| `lakeside/` | The lakeside village track, from `assets/tracks/lakeside` |
| `effects.py` | Explosions, flames, smoke, dust, splashes and blood, from `assets/effects` |
| `peds.py` | The pedestrians, from `assets/peds`, and their moves |
| `menuart.py` | Backdrops, loading screen and portraits from `assets/menu`; the logo, buttons, arrows, mouse pointer and panels |
| `generators/` | `core`, `races`, `world`, and the `GENERATORS` registry |
| `blender/` | What needs Blender (bpy) and only writes to `assets/`: `cars/` (the vehicles), `lakeside/` (land, textures and models of the village), `peds/` (the pedestrians), `menu/` (the pictures behind the menus, the drivers), `effects/` (explosions, smoke, water; needs numpy and scipy but not bpy) |
| `opponent_paths.py` | Opponents' path nodes, sections and speed limits, from a track's roads |
| `geom.py` | Vectors, arc/fillet sampling, `sample_arc_road`, `height_at`, `seeded_rng` |
| `meshkit.py` | `loft_strip`, `panel_box` (flap hinge indices), `loft_road_edges`, `extrude_quad_ring` |

Leaf modules (`brfile.py`, `hud.py`, `hudfont.py`, `menus.py`, `replay_controls.py`, `sounds.py`, …) are unchanged.

`python3 scripts/testdata/test_geom_meshkit.py` exercises the geometry helpers only.
`python3 scripts/testdata/test_skinned.py` checks the vehicles' designs (also CTest `vehicle_skin_tests`).
`python3 scripts/testdata/test_vehicle_files.py` checks wheels, suspension, scale and lamp animation (also CTest
`vehicle_file_tests`).
`python3 scripts/testdata/test_lakeside.py` checks the lakeside village (also CTest `lakeside_track_tests`).
`test_effects.py` and `test_peds.py` check the effects and the pedestrians (`testdata_effects_tests`, `testdata_peds_tests`).
`python3 scripts/testdata/test_opponent_paths.py` checks the opponents' paths on both tracks (also CTest `opponent_paths_tests`).
`python3 scripts/testdata/test_handling.py` checks the vehicles' tuned handling (also CTest `vehicle_handling_tests`).

## The lakeside village

`RACES/LAKEVIL` ("Lakeside Village" in the race menu, `C2_RACE=LAKEVIL.TXT`) is a realistic track: a village
of 39 houses on a lake that mirrors them, with textures photographed from Blender models.
[`assets/tracks/lakeside/README.md`](../../assets/tracks/lakeside/README.md) describes it. The six opponents,
whom `RACES.TXT` names, are villagers in realistic vehicles: an estate car, a tiny runabout, a camper van, a
roadster, a fire engine and a tractor ([`assets/vehicles/README.md`](../../assets/vehicles/README.md)).
`C2_CAR=ROADSTER.TXT` puts the player in one of them, on any track.

A race on the test track is against as many opponents as before, drawn from the whole list.

## The test track's layout

`track/layout.py` holds the whole layout (import as `track` for tests), so the road, the ground, the
gates and the opponents' routes cannot drift apart. Run `python3 scripts/testdata/track_preview.py out.png [px-per-unit]` to draw it (road,
kerbs, finish line, gates, opponent path graph and scenery) without starting the game.

- **Road.** A clockwise loop of straights joined by tangent arcs (~167 units): a long start straight
  on the left, a sweeping bend onto the top straight, a three-bend S-curve (esses), a short approach
  into a tight hairpin (radius 4, ~120°) that dips into the infield then exits onto the right-hand
  straight, a bottom straight and a corner back to the start. Radii run from 4 to 9. A second road, the
  shortcut, leaves the top straight after the barns, curves through the infield and rejoins the
  right-hand straight after the hairpin. It skips the esses and hairpin and is about 20% shorter than
  that section. The drivable paint is a pair of mesh ribbons per road (`track/surface.py`): carriageway
  out to `ROAD_HALF_WIDTH`, red/white kerb stripes out to `REACH`, and a checkered finish band at the
  last gate. Samples follow the arc, so a bend is round rather than a stair of half-unit squares.
  The grass grid keeps half-unit tiles for the field, the woods and the rock. A tile inside the
  carriageway is left out so the racing line has one floor; pavement tiles stay, with the kerb ribbon
  `SURFACE_LIFT` above them, so a square of the old paint cannot show past the arc. The lift is a
  z-bias on top of `geom.height_at`, not a hill. `track/elevation.py` installs that height function:
  long hills of a few metres, camber that lifts the outer kerb of a bend, and a ripple on the grass
  past the kerb. The start grid is exactly flat. The field is exactly zero from ring 26.2 out, so the
  cliff still rises from y = 0. Props, gate feet, path nodes and scenery bases use the same height.
  `track/river.py` cuts a river into that field. The shortcut is the underwater road: its middle
  drops to −0.48, 0.54 under a non-solid `!WATER.MAT` sheet at 0.06, and climbs back out before either
  junction. The main loop stays dry and crosses the same river on two bridges (the carriageway held
  up, with rails). A short infield span also crosses above the underwater stretch; the rest of that
  stretch has only the water overhead, so a car on the shortcut drives under the sheet instead of
  being limited to the bridges. The second character of the material name is not `!`, so the
  driver is not drowned.
  `track/water.py` dresses the river. The sheet maps a tileable 64×64 caustic-ripple texture
  (`WATERTEX`) in world space, two-sided and translucent, and a FUNK "roll" entry drifts it slowly.
  BOX special volumes fill the river under the sheet (gravity 0.85, viscosity 4, camera effect 0), so a
  car on the bed is in water: a car only finds the water plane through a `!` face around it, and one
  wholly under the sheet found none. Inside them the camera gets the underwater tint and wobble.
  The DEFAULT volume, with the same physics, is what a car touching the sheet gets.
  The chase camera rides at least `CAMERA_PUSH` (3 × 2 × the GENERAL.TXT camera hither, now 0.06)
  above the nearest track face. At the old 0.1 hither that was 0.6, which lifted the camera from the
  old 0.34-deep bed through the water sheet; the bed is now deeper than the push.
  The minimap and `track_preview.py` still colour each pixel by distance to the centre line, which is
  the same edge the ribbons use. The perimeter walls themselves are unchanged.
- **Checkpoints.** Five gates (the engine's maximum: `tRace_info.checkpoints[5]` is not bounds checked):
  on the start straight past the grid, on the top straight before the shortcut junction, on the
  right-hand straight after the shortcut rejoins (so both routes cross every gate), on the bottom
  straight, and the finish gate on the start straight just behind the grid. Gates are spaced around
  the lap for race flow. Each gate foot sits on the terrain under it (the finish, on the flat grid,
  stays at y = 0) and the sides stay vertical, so the normal still points along the direction of
  travel. Gates must be crossed in order (a gate out of order shows "wrong checkpoint"). The last gate is the
  finish: `gCheckpoint` must reach the count for a lap to end. The race asks for two laps
  (`TRACK_LAPS`), so CP and lap counters both roll over.
- **Opponent paths.** `track.path_graph()` cuts the roads into sections with `opponent_paths.py`, which the
  lakeside village uses too. The engine takes a car to its next section within a third of the shorter section
  from the node between them, so sections are as long as the bends allow: 1 to 3 units, as they once were in
  bends, made opponents miss nodes and pile up. Speed limits are in metres a second: 45 on straights (30 on
  the shortcut), in a bend what a slow vehicle can hold, and before a bend what it can still brake from. A car
  that chases the player on their trail or in a straight line has no limit. A node's y is `geom.height_at`, so the
  section follows the hill. The two junction nodes have three sections, so opponents choose between the main
  route and the shortcut.
- **Scenery** is placed deterministically (seed in `track.SEED`) relative to the road. Shops sit
  beside the right-hand straight; barns beside the top straight; fences along the bottom outer verge.
- **Perimeter** (woods, cliff, mountains) is unchanged: `track/perimeter.py` (`add_perimeter`) still
  closes the square so cars cannot leave the map. Elevation is zero across that ring.

Checks without the game: `python3 scripts/testdata/test_track.py` (also CTest `testdata_track_tests`: road shape
and smoothness, hairpin, shortcut length, gate normals/order/spacing, five-gate limit, path graph connectivity,
hills, camber and verge height, the underwater shortcut, the bridges, scenery clearance, ground materials, and the generated
`TESTTRK.TXT`), `python3 scripts/testdata/test_opponent_paths.py` (section lengths and speed limits) and `python3 tests/testdata_boundary_tests.py` (perimeter still closed;
gameplay inside the cliff; woods ground flush with the wall).

To check in the game (under Xvfb, `C2_RACE=TESTTRK.TXT C2_RENDERER=software`; the race starts ~15 s in):
the HUD should read `CP 1/5 LAP 1/2` at the grid; the grid itself is flat, then the road drops away
toward the first gate. Drive up the start straight past that gate (CP 2/5), and follow the loop or
take the shortcut, which runs under the river while the loop crosses on the bridges; the hairpin is banked and the verges ripple. The minimap shows the road and the
checkered finish line; opponents drive the road and some take the shortcut.

Everything is built to real-world size at the engine's scale of 1 unit = 6.9 m: a 4 m car, an 8 m
lorry, a 14 m road, 10 m houses. `OPPONENT.TXT` entry 0 is the player's own car, because a new game
owns opponent 0's car and `ChooseOpponent` never picks that entry. A race asking for more opponents
than the other entries makes `ChooseOpponent` loop forever; the test track asks for seven, and the lakeside
race names its six.
Arrow keys drive and Space is the handbrake. The full stop key opens the Action Replay; its control panel is drawn by
`replay_controls.py`, and `python3 scripts/testdata/test_replay_controls.py` checks it against the game's own tables.

```sh
python3 scripts/testdata/make_boot_data.py <out-dir> [--clean]   # writes <out-dir>/DATA
cd <out-dir> && /path/to/carpocalypse2                            # DATA is resolved from the cwd
```

`smoke_test.sh` generates the tree into a temporary directory and runs the game, under `xvfb-run` when
there is no `DISPLAY`. It passes when the game is still running after N seconds and `DIAGNOST.TXT` has no
fatal error. It can also save a screenshot (this needs `xwd` and ImageMagick):

```sh
scripts/testdata/smoke_test.sh build/carpocalypse2 15 menu.png
```

Generation takes about half a minute and writes about 165 MB (35 MB when compressed), so the output is not committed.
Two thirds of that are the textures of the lakeside village, which are written in both colour depths.

## Where the content comes from

Everything is written by these scripts from the file *formats* the decompiled loaders expect. No bytes,
strings, tables or images are copied from, converted from or derived from the original game data:

| Content | Source |
| --- | --- |
| Text files (`GENERAL.TXT`, `RACES.TXT`, menus…) | Placeholder values chosen only to be valid: zero counts where a list may be empty |
| Palette (`palette.py`) | Own layout: named colours, a 6×6×6 cube and a grey ramp. Indices 4, 0x34, 0x84 and 0xff are the map arrows (player red, live opponent yellow, cop blue, white border) because the engine addresses them by number |
| Menu backdrops, loading screen, driver portraits (`assets/menu/`) | Own design, modelled and rendered in Blender by `blender/menu/`, with the vehicles from `assets/vehicles/` |
| Logo, buttons, arrows, panels, mouse pointer (`menuart.py`) | Own design, drawn from the letters of `hudfont.py`, polygons and gradients |
| Crush settings (`crush_settings.txt`) | Synthetic race force scale (wall hit ≈ 0.16–0.26): flaps open before they detach, and both happen before the car splits |
| Fonts (`glyphs.py`, `hudfont.py`) | A hand-drawn 5×7 bitmap font for the `.FNT` fonts; own letters made of lines for the menus and the race screen |
| Race screen (`hud.py`) | Own design, drawn from circles, boxes and polygons. Only the quads' places and sizes, which the engine fixes, are given |
| Images, models, materials | Flat colours, gradients, quads and boxes |
| Vehicles and their menu pictures (`assets/vehicles/`) | Own design, modelled and rendered in Blender by `blender/cars/`. Some look like their time but copy no make |
| Lakeside village (`assets/tracks/lakeside/`) | Own design, modelled and rendered in Blender by `blender/lakeside/` |
| Pedestrians (`assets/peds/`) | Own design, modelled and baked in Blender by `blender/peds/` |
| Explosions, fire, smoke, splashes, blood, ripples (`assets/effects/`) | Simulated or drawn by `blender/effects/` |
| Names and descriptions of races, drivers and cars (`races.py`, `vehicles/specs.py`) | Made up. The files keep generic names (`TESTCAR.TXT`, `COUPE.TXT`, `FLATBED.TXT`…) |
| Menu text and layouts (`menus.py`) | Labels named after what each item does; positions chosen for this data |
| Key names (`KEYNAMES.TXT`) | The SDL3 port's own tables of keys (`sdl3_input.c`) and gamepad buttons (`joysticks.c`) |
| Names in the Controls menu (`menus.py`) | Named after what each action does in `controls.c` |

Keep it that way. Don't paste values or names from retail files into a generator, even if the engine
would accept them. No legal review has been done on any of this.

## How it is built

- `brfile.py` writes BRender binary datafiles: pixelmaps (indexed, RGB565, RGBX888, RGBA4444), models,
  materials, and `.FNT` bitmap fonts.
- `menus.py` has one layout function per `tFrontend_spec`, the interface strings they show, and the
  `INTRFACE/<name>.TXT` writer.
- `generators/` has one `gen_*` function per loader (via `make_boot_data.py`). Each one's docstring names the engine function
  that reads its files, so when a loader changes, the generator to update is easy to find. `GENERATORS`
  lists them in the order the engine reads the files.

Things worth knowing when extending it:

- **Plain-text files.** `OldDRfopen` (`loading1.c`) rejects most unencrypted `.TXT` files. The first
  line of `DATA/ACTORS/PROG.ACT` is `i am fiddling`, which turns that check off (`LoadGeneralParameters`),
  so every text file here is plain.
- **Both colour depths.** The game loads some images while the screen is 8-bit and others once it is
  16-bit. `DataTree.image` therefore writes each image twice, as `PIX8/<stem>.PIX` and
  `PIX16/<stem>.PIX`.
- **Lookups by identifier.** `BrMapFind`, `BrModelFind` and `BrMaterialFind` match the identifier inside
  the file, not the file name.
- **Polygon fonts** are loose per-glyph `<ascii>.P16` files (RGBA4444) under `<mode>/FONTS/<NAME>/`.
  Retail data packs them in `.TWT` archives instead.
- **Model chunk order.** `MATERIAL_INDEX` must come straight before `FACE_MATERIAL`, after `FACES`,
  because of how the loader uses its datafile stack.
- **Menus.** Each `INTRFACE/<name>.TXT` must have exactly the item count compiled into its
  `tFrontend_spec`; `menus.menu_file` refuses to write one that doesn't. The file also supplies the radio
  groups, scrollers and level bars the menu's handlers index into: `SelectThisItemIn(menu, g, item)` uses
  radio group `g`, and the network menu fills `scrollers[0..2]`. Each layout's docstring lists the item
  indices its handlers touch.
- **Menu pictures are RGBA_4444.** The front end copies car and driver pictures byte-for-byte into
  RGBA_4444 textures, so their 16-bit files are written as ARGB4444 (`DataTree.image(..., argb4444=True)`),
  not RGB565.
- **Clicking.** The front end shrinks each item's hit box to its text, so click on the label itself.
- **Menu panels** (`MENUMODELS.TXT`). Each menu names up to three models, drawn in translucent black. On the way to the
  next menu the game moves every vertex to its place in that menu's model, so all models have the same faces: five
  panels, of which those that a menu does not need wait beside the screen. They wait in different places, because BRender
  makes one vertex of two that are at the same point.
- **Panels cover pictures.** The game draws the items' pictures, then the panels, then the text. So pictures, buttons,
  arrows and sliders are beside the panels, and the dark frames of the pictures (`menus.FRAMES`) are part of the backdrop.
- **Item pictures** are shown pixel for pixel and at half strength, at full strength when the item is selected. That is why
  `menuart.lifted` gives the pictures of cars and drivers more light.
- **Button text.** The game starts a text at the left edge of its item and drops spaces at the start of a line in
  `interface.txt`. `menus.PAD`, a character without a glyph, is as wide as a space and stays.
- **Mouse pointer.** The game looks for the maps `mse_line` and `mse_cros` when it makes the pointer. They are in
  `<graf>/POWERUPS`, a directory that it has loaded as a whole by then.
- **Race start.** A race with no opponents never starts (the cars don't move), so test races keep at
  least one. The race starts about 15 s after launch, so input sent before then is ignored.
- **Non-car props.** A prop is a direct child of the `"0 0"` column actor, named `&NNx####` (NN =
  non-car index). The root actor's identifier ends with the non-car count, and each prop actor needs a
  full `MATRIX34` transform: `FindNonCarsCB` reads the matrix rows, and a translation-only transform
  reads as scaled to zero and the prop is moved 2000 units away. The `NONCARS` shape must be a
  `polyhedron`: with a `box` the prop never moves. Snap (joint) angles are 0 because a jointed prop
  acts as an immovable wall in the port at any torque.
- **Car crush scale.** In this world a crash into a wall makes a crush force of about 0.16 to 0.26
  (a solid hit up to full speed). `crush_settings.txt` (spliced into `GENERAL.TXT`) is scaled to that.
  Min crush is 0.05. `CrushCarActorCbfn` adds the hit times the nearest-vertex weight (at most 1) to a
  part's detach accumulator, and a flap starts swinging as soon as that hit dents it. Normal detach is
  0.30, so one wall hit swings a `normal` flap and leaves it on. Bumpers and glass are `easy` (0.15) and
  come off; the loader bucket is `normal` (0.30, only a hard crash tears it off); the lorry cargo box is
  `difficult` (0.60). The lightest car (1.2 t, softness and snappability
  1) splits at impulse 1.2, above all of those. A `.WAM` "bendability factor" of 0 turns crushing off
  completely, because `CrushBendFlapRend` multiplies every crush by it.
- **Pedestrians** (`peds.py`). All eight share a form (`PEDS/FORMS/PEOPLE.TXT`: bones and moves), the default moves
  (`PEDS/MOVES/PEOPLE.TXT`), one binary animation per move (`PEDS/MOVES/M<id>.MOV`) and the sound list
  (`PEDS/SOUND/PEOPLE.TXT`); each has a personality with models and a picture (`PEDS/PEEPS/<name>/`). The moves are
  worked out from poses. Things that are easy to get wrong:
  - `BuildPedestrian` needs a texture called `<personality>B`, or loading stops with a fatal error.
  - The ped FSM falls back to a fixed set of core move IDs (0, 30, 40, 72, 74, 80, 81, 91, 94, 95,
    111, 112), so all of them must exist. Peds start on move 30, and only the travelling moves (30,
    40, 72, 74, 111, 112) move the ped, through the root bone's translation per frame.
  - Animations are stored in 3DS axes; the loader maps (x, y, z) to (x, z, −y). Only the root's
    translation and each bone's rotation are used.
  - The root bone stands a "grounding offset" over the ground, and the ground is looked for from there down. With an
    offset of 0 the search starts on the ground itself and misses it now and then: people fell over as they walked.
    `peds.ROOT_HEIGHT` lifts the root by 14 cm and lowers the models by as much.
- **Effects** (`effects.py`). Things that are easy to get wrong:
  - An explosion sprite plays at most ten pictures, and is as many metres wide as its picture has pixels, divided by
    128, times the "scaling". There are fifty sprites for everything. The opacity in the file is read and not used.
  - The flames must be exactly twenty pictures of exactly the sizes in `gFlame_frame_size` (`spark.c`).
  - Pictures with soft edges are ARGB4444, which the hardware renderers blend. The software renderer only knows clear
    and solid, so there the edges are hard. A visible texel must not be pure black: that is the "clear" colour.
  - Smoke and flames come out of twelve vertices of the body, one per damage unit, which the car file names. With
    zeros there the game takes any vertex, often one inside the car; `carfile.fire_vertices` picks some on top.
  - Dust depends on the first character of the material under the wheel: `0` is entry 1 of the track's "material
    modifiers", whose smoke type (2 and up) is a shade table. The game draws dust thin, so
    the colours in `effects.DUST` are much lighter than the ground; the ground's own colour cannot be seen in front of it.
- **Race-load splash** (`loadscrn.py`). `StartLoadingScreen` (`cutscene.c`) calls
  `SplashScreenWith("LOADSCRN.PIX")`, which loads from `<graf>/PIXELMAP` via `LoadPixelmap`.
  Synthesised DATA writes a full-screen 640x480 splash (`assets/menu/loading.png`, the logo and a "LOADING" caption)
  into both PIX8 and PIX16 under every `GRAF_DIRS` mode.
  `prepare-android-assets.sh` packs that tree into the APK, so sideload smoke builds show the
  splash instead of freezing on the last frontend frame. Retail installs still need their own
  `LOADSCRN.PIX`.
- **In-race HUD** (`hud.py`). The hardware HUD is textured quads at fixed 640x480 positions
  (`globvrbm.c`), so each image is the size of its quad. They are RGBA_4444 with real alpha, because
  the engine paints images into each other byte for byte (`DRPixelmapRectangleMaskedCopy` skips 0,
  so transparent pixels are exactly 0). An RGB565 image there turns into stripes of wrong colours.
  - **Layout.** The top of the screen is one panel: rev dial, strip, timer, strip, damage diagram. The engine fills
    the two strips itself with a translucent blue; the images at their ends carry the same blue on (`GLASS`, rows
    10 to 48), so nothing floats. `HEADUP_SLOTS` puts the counters on the strips (checkpoints, laps and wasted
    opponents on the left, credits and kills on the right) and the messages in the middle under them.
    `python3 hud.py out.png` draws the whole race screen with everything in its place, without running the game.
  - The rev dial (`rev1..13.tif`, 128x128, top left) is also the speedometer: `DoInstruments` paints
    the speedo digits and the gear into it, so their positions in the cockpit file are dial pixels.
    The digit cells are opaque, because the dial texture is reused every frame.
  - The damage diagram (`greytop5.tif`, 64x128, top right) is the car from above. `DAMAGE_DIAGRAM` says where the
    engine, gearbox, steering, brakes and wheels sit on it; each kind has its own image (`DAMENGIN.PIX`…) with ten
    pictures, from green to flashing red.
  - The APO meters (`powerbar.tif` plus icon and block images) are drawn by `DoTestPowerHeadup`.
  - The opponent's status at the bottom left stands on `INTRFACE/BOTHUP.DAT`, a model in pixels (`oppo_plate`). The game
    draws it over the health bar and the picture of the opponent's car, so it has windows there.
    `CARICONS.PIX` holds those pictures, 16x12 each, one per opponent (`vehicles/images.py`, from the cars' models).
  - `SCROLLERS.TXT` holds the messages that slide across the screen (`SLIDING_MESSAGES`): `DoFancyHeadup` shows entry
    number + 10.
  - The letters come from `hudfont.py`: strokes, drawn with soft edges at each font's size. `text_width` measures like
    the engine, and the tests use it to check that the longest counters, names and moods fit.
  - `TEXT.TXT` holds readable labels for the
    strings that a race and the menus show (`MISC_STRINGS`, of which a test checks that none is missing);
    the rest stay `TEXT <n>`. Opponent mood lines live in
    `STATUS.TXT` (`MOOD_MESSAGES`, one block per `tOpponent_Status` 0..8) with clear racing labels
    such as `HUNTING YOU` / `FROZEN` / `WASTED`; `%` / `&` expand to the HE/SHE and HIM/HER misc
    strings (indices 256..259). No line may start with `%`: the game's line reader skips it as a
    comment, and `ReadMoodMessages` then reads past its table and crashes at race start.
- **Minimap.** `MapOverlay` copies a window around the player out of the track's map image, using
  the map matrix in the track file, and blanks it when the player is off the image. So the map
  image (`TESTMAP`, 640x480) covers the whole track at `MAP_SCALE` pixels per unit. Its screen
  position comes from `OPTIONS.TXT` (`HeadupMapX/Y/W/H`, `hud.MAP_PLACE`: right of the opponent's plate). Without that file the engine puts it at
  (228, 150), in the middle of the view.
- **Perimeter blockers** (`add_perimeter` in `track/perimeter.py`). The test map's ground is a
  square with an edge a car would fall off, so a square ring of scenery closes it, in rings measured
  as `max(|x|, |z|)` from the centre (all part of `GROUND.DAT`, so cars collide with it):
  - **Woods** (`WOODS_INNER`..`WALL_INNER`, 27..28): two staggered rows of 4-sided pine pyramids on
    `FOREST.MAT` ground. They slow a car and read as the edge of the map; the rows leave no gap a car
    can drive through, except beside a house (a house's own box fills it).
  - **Cliff** (`WALL_INNER`..`WALL_OUTER`, 28..32): solid rock boxes `WALL_HEIGHT` (1.5 units, 10 m)
    high, built from pieces of at most `WALL_SEGMENT` because the renderer drops huge polygons. It
    reaches past the ground's edge (30), so no drivable ground lies behind it. This is the part that
    actually stops a car; the woods and peaks are extra.
  - **Mountains**: snow-capped pyramids (`ROCK.MAT`, `SNOW.MAT`) standing on the cliff, up to 3.9
    units, so the ring reads as a mountain range and a car thrown by a crash cannot clear it.
  - Rock and forest ground tiles are not `GRASS2.MAT`, so peds never spawn in the thicket or under the
    mountains. The minimap image paints both rings, and the whole perimeter stays inside it.
  - The five checkpoint gates stay across the road, with their feet on the terrain; driving around them
    off the map is blocked by the cliff. The start grid is flat. Path nodes, props, shops and barns
    use the same ground height, which is zero by the time the woods start.
    Shops sit near ring 26.8, so their footprints reach into the woods band; pines leave a gap there
    (the shed and then the cliff fill it), the same way they do beside a house.
  - `tests/testdata_boundary_tests.py` (ctest `testdata_boundary_tests`) checks that the cliff
    is gap-free at every height, thick, tall and past the ground's edge, that the woods leave no straight
    gap (except beside houses/sheds), that gameplay stays inside the cliff, and that every gate stays
    inside the woods.
  - To check the cliff alone in game, run with `perimeter_pines` returning an empty list (see the
    validation notes in the PR); a full-speed car stops at ring 27.7, half a car length short of the cliff face.
- **Text colours are applied once.** A poly font slot's colours in `FontCol.TXT` become the vertex colours of each
  letter's quad (top and bottom may differ), so `POLY_FONT_COLOURS` holds what the screen shows of a white letter.
- **Font metrics.** The menu fonts (`menus.FACES`) are strokes from `hudfont.py`, as on the race screen. FONT.TXT's
  height is also the line step of multi-line text, so it includes leading. There is no space glyph: an
  empty glyph would measure 1 px wide, while a missing one advances by the blank width.
- **Sound** (`sounds.py`, `gen_sound`). Without `DATA/SOUND/SOUND.TXT`, `InitSound` leaves the S3 audio
  engine off and the game is completely silent, so the generator writes a soundbank and a WAV for every
  id the game can ask for: the ids hard-coded in C (UI, crunches, scrapes, skids, siren, explosion,
  countdown and announcer, powerups), plus the ones the generated data files reference (car engine
  noises `5100..5102` in `CARS/*.TXT`, `PEDS/SOUND/PEOPLE.TXT` voice slots `6000..6021`, the wasted-car
  explosion and powerup pickup/respawn ids in `GENERAL.TXT`, the underwater special volume splashes
  `5300/5301`, and the two ambient sound generators in `TESTTRK` that play drips, birds and wind).
  - Every sample is synthesised from sine/saw/noise oscillators, resonant filters and envelopes with fixed
    seeds (mono, 16-bit, 22050 Hz), so the output is reproducible and copyright-free. They are stand-ins:
    they only suggest the sound's role. Real audio drops in by replacing the WAV (same name) or editing the
    file name in `SOUND.TXT`.
  - `SOUND.TXT` has one record per sound, one field per line: id; `type,flags`; file; priority; repeat
    rate (0 loops, 1 once); `minvol,maxvol` (0..255, min == max means no randomisation; `-1` would pick
    128); pitch ratios; speed ratios; effects index; low-memory alternatives. Comments must be whole
    lines. Preload (`flags` bit 0) is off, so a missing sample only matters when that sound plays.
  - Music uses CDA ids `9600..9607`, which the SDL3 port maps to `MUSIC/Track<NN>.ogg` in the working
    directory (not inside `DATA/`). `gen_music` renders seven short chiptune loops (`Track02..Track08`)
    when `ffmpeg` (libvorbis) or `oggenc` is installed, and prints a note and skips them otherwise.
  - `python3 scripts/testdata/sounds.py` checks the catalogue against the `eSoundId_*` enum and the known
    hard-coded ids; `smoke_test.sh` runs it first. When code starts using a new id, add it to
    `build_catalogue` (and to `HARD_CODED_IDS` if it is not in the enum).
  - To hear or capture the game's audio headlessly, run with `SDL_AUDIO_DRIVER=disk` (writes
    `sdlaudio.raw`, S16 stereo 44.1 kHz, in the working directory). Without the soundbank the device is
    never opened.

## Test vehicles: handling and the autotuner

Each stem's mechanics come from two places. `vehicles/specs.py` holds the design inputs: mass, red-line
speed (`speed`, mph), the full-lock turning radius (`turn`) and a handling class whose targets are in
`HANDLING_CLASSES` (peak skid-pad lateral g, launch acceleration from 3 to 10 m/s, full-brake deceleration,
rear grip bias). `vehicles/handling.py` holds the tuned outputs (`accel`, the front and rear friction angles
`grip`, the rear `traction` multiplier, the `brake` multiplier) and, in `MEASURED`, what the game measured
with them; the autotuner writes both. Edit the targets, not the tuned numbers. Only the data is tuned; the
engine is used as it is.

How the engine reads them (`ReadMechanics`, `CalcEngineForce`, `CalcForce`):

- **Grip.** A wheel's grip is `sqrt(load) * tan(friction angle) / 4 * sqrt(5 * mass * axle share)`, so it
  scales with tan(angle). The steered wheels use the front angle, the driven (rear) wheels the rear pair.
  The rear traction multiplier divides the driven wheels' longitudinal demand before it is compared with
  their grip, so it adds drive and brake grip but no cornering grip. Sliding wheels keep 75%
  (`friction reduction when slipping`).
- **Power.** The drive is `mass * accel * gears / gear * torque`, with full-throttle torque
  `1.2 - 0.2 - 1e-8 revs^2` (1.0 at rest, 0.64 at 6000 revs), so first gear pulls four times as hard as
  top. Rolling resistance is 0.05 g and `AddDrag` takes `0.0005 v^2 / mass` (m/s, tonnes).
  The engine also has inertia: `MoveAndCollideCar` integrates the revs from the torque left over after the
  drive, and `CalcEngineForce` adds a rev-matching term
  `(torque * dt * 5000 + revs - target_revs) / ((1 / (speed_revs_ratio * M) / gear + gear / (force_torque_ratio * 0.0002)) * dt)`
  that pulls the car back while the revs lag the road speed. In first gear the revs trail by about 400, and the
  car gets only 60 to 80% of the drive above (issue #64; the C matches the asm, so this is retail behaviour —
  locked in by `c2_car_tests` `calc_engine_force_rev_match_launch` and
  `test_handling.EngineModelTests.test_rev_match_cuts_first_gear_drive`).
  From second gear up the effect is small. The tuner measures the launch in the game, so its power already
  includes it; only its first guess (`--fresh`) and printed model numbers leave it out.
- **Why the old values were unbalanced.** First gear asked for up to 3.2 g against about 0.6 g of rear grip.
  The port's `CalcForce` traction control then left the slipping rear wheels 1% over their grip (fixed since,
  issue #63: it now cuts the drive to 99% of the grip circle, as retail does), and the box only changes up
  while they are not slipping (`wheel_slip & 2`). So every stem spun its wheels in first gear to about 100 km/h, and on paper top gear would have run far past the
  red line (194 to 313 km/h). The tuned power follows the launch target instead, and the traction
  multiplier keeps first gear's peak drive at 85% of the rear grip, so the box changes up and the power
  shows.
- **Red line.** The engine has no hard rev limit: past 6000 revs the torque just fades, to nothing at
  10000. A stem with more power than its red line needs runs its tacho past it, which the off-roader, lorry
  and loader did (issue #67). Their launch targets came down a little and their red lines went up
  (off-roader 130 to 150 mph, lorry 110 to 125, loader 80 to 95; the pickups 140 to 150), and
  `test_handling.py` checks that every stem's model top speed stays under its red line.
- **Brakes.** `ReadMechanics` scales the `brake multiplier` and `braking strength multiplier` by 12 times
  the mass: full brakes ask for `brake * 1.2 g` at once and ramp up by `strength * 1.2 g` per second, for a
  second. With both at 1.0 that is 2.4 g, far past the tyres, and the wheels locked for most of a stop (the
  traction multiplier also lets the rear take more brake). Each class now has a `brake_g` target (1.0 to
  1.25 g for the cars, 0.7 to 0.75 g for the lorry and the loader; issue #65), the strength is half the
  brake multiplier (`BRAKE_RAMP`), and the tuner sets the multiplier so that a stop is on target with the
  wheels locked for at most `MAX_BRAKE_LOCK` (35%) of it.
- **Turning.** `turn` is a radius in model units: full lock is the path curvature `1 / (turn * 6.9 m)`.
  It used to be 6 (a 41 m radius, wider than the 27.6 m hairpin); it is now `TURN_WHEELBASES[kind]`
  wheelbases: 1.1 for cars, pickups and the off-roader, which turn about as tight as the engine's own
  road cars (4.3 m for a car at `VEHICLE_SCALE`), and 2.0 for the lorry and loader (14.9 m for the lorry).
- **Ride layout.** `ReadMechanics` ignores the wheels' y: the suspension mounts sit at the ride height,
  the collision box's bottom + 0.01, and the springs settle with the model origin on the ground. The
  design box starts at y = 0, and a car file box from there rode on its floor and caught on any dip. So
  `car_text` lifts the box's bottom to `RIDE_CLEARANCE` (0.65) wheel radii, puts the wheel mounts at the
  axle (inside the box, which `InitPhysModCrushData` needs), the centre of mass at
  `CENTRE_OF_MASS_HEIGHT` (30%) of the box's top so the car leans and shifts weight, and gives every
  wheel the shared `SUSPENSION_GIVE` / `SUSPENSION_DAMPING` (0.01 / 1.0: firm and settled; the old
  0.05 / 0.05 was five times softer and barely damped), `SLIDING_GRIP` 1.0 and `DOWNFORCE_SPEED` 50.
  These follow the proportions of the engine's own cars; the grip, power and brakes are retuned on them.
- **Damage programs.** `specs.DAMAGE_PROGRAMS` says which systems a hit damages, per side of the
  collision box (`ApplyDamage` measures the hit point as a 0-1 share of the box): the front hits the
  engine, the rear the gearbox, the sides and roof the driver, and each corner its own wheel and brake
  (the front ones the steering too). `car_text` writes them (`damage_text`) for every car. Every
  condition line ends in `// condition`: `GetDamageProgram` reads up to two tests and asks `strtok` for
  the next word, and after a lone test (`z<0.3`) that is NULL, which it dereferences; the game crashed
  loading such a car. The comment's first word is what stops it.
- **Camera positions.** Each car file ends in a `CAMERA_POSITIONS` block (`carfile.camera_positions`):
  the cockpit camera at the driver's eye in the glass cabin, the bumper camera at that height just
  inside the nose. `PositionCarMountedCamera` (Action Replay's internal camera) slides between them;
  without the block both are the car's origin, on the ground.
- **Suspension animation.** The steered wheels' pivots and the unsteered wheels follow their springs
  (`vehicles/wheels.py` `suspension_refs`): each has a straight y path in absolute mode on its corner's
  suspension ref, which `MungeCarGraphics` feeds with the spring travel. Refs go in slot 0 of each
  corner's line (odd slots are driven negated). The lorry's rear has two axles and each rear corner one
  usable ref, so its rear wheels stay fixed.

The autotuner (`tools/autotune_handling.py`) measures each stem in the running game. It generates the
DATA tree with no opponents, puts the stem's mechanics into the player's car file, and lets the port's
test-drive autopilot (`C2_TESTDRIVE`, `src/mods/devtools/testdrive.c`, off unless the variable is set) drive
while it logs telemetry (`C2_TELEMETRY`). `launch` is full throttle down the start straight holding the
heading, then full brakes. `circle` is full left lock from the right-hand kerb with the speed ramped up
until the car slides off its circle. Each round it scales tan(friction angle) by the lateral-g error (damped:
`GRIP_GAIN`), scales the power by the launch error once the wheels no longer spin through the launch,
sizes the traction multiplier from the measured rear grip (and raises it while the wheels lock too much,
up to `MAX_TRACTION`; issue #93) and scales the brake multiplier by the braking error (only down while
the wheels lock too much). The skid pad reads 5 to 15% differently from run to run:
some runs wash the front out early (yaw ratio about 0.8), others hold full lock to a higher peak. So each
measurement takes the median of three skid-pad runs, and the tuner writes the measured round nearest the
targets with first gear inside the grip, not the last one. A stem whose launch, braking and skid pad are
all within `TOLERANCE` (4 to 5%) stops early. A rejected trace is run again, and the tuner says why
(a frame gap, no launch through 10 m/s, no cornering):

```sh
python3 scripts/testdata/tools/autotune_handling.py --game build/carpocalypse2 --fresh --write
```

It needs a built SDL3 binary, `xvfb-run` and Mesa (it uses the GL renderer at 320x240; llvmpipe is fine). On Windows it
needs only the binary: the game runs hidden on SDL's offscreen video driver with the software renderer.
A run takes about 30 s, mostly start-up; a measurement is one launch and three skid-pad runs. Leave the
machine otherwise idle while it tunes: a stalled frame spoils a trace, which the tuner then runs again.
`--measure-only` prints the current values' measurements, `--vehicles` limits it to some stems (with `--write`
the others keep their values) and
`--fresh` starts the power and the brakes from the model's guesses. The printed `a20-25` column compares the measured 20
to 25 m/s acceleration with the power model, the check on the top speeds it prints.

The damage/camera/suspension playtest (`tools/playtest_damage.py`, GitHub #94) uses the same autopilot
with three more manoeuvres and the extra telemetry columns they need (per-system damage, suspension
`oldd`, loaded bumper/cockpit offsets, live camera mode). `crash` aims the grid at the map cliff and
accelerates into it; `ram` aims yaw 90° at the neighbour in the next grid slot; `bumps` cruises the
rippled grass verge. Every run also sets `C2_CAMERA=internal` so the Action Replay car-mounted view is
exercised without opening a replay:

```sh
python3 scripts/testdata/tools/playtest_damage.py --game build/carpocalypse2
```

`tools/compare_runs.py` drives all five manoeuvres in two builds of the game and compares the telemetry frame by frame.
It is for changes that must not change how the game plays, such as the mods: the classic and the enhanced build have to
be the same to the last digit, and CI checks that. The game runs with a fixed clock and fixed random numbers for this
(`C2_FRAME_TIME`, `src/mods/devtools/MOD.md`), without sound and without a display. With one build it compares all mods
off (`C2_CLASSIC=1`) with all mods on. It takes about a minute:

```sh
cmake --preset classic -DCARPOCALYPSE2_DEVTOOLS=ON && cmake --build build-classic --target carpocalypse2
python3 scripts/testdata/tools/compare_runs.py build-classic/carpocalypse2 build-enhanced/carpocalypse2
```

Player wall/car hits are `PercentageChance`-gated in `DamageCarInDirection`, so the tool repeats
`crash`/`ram` several times and keeps the run with the most damage. Wall hits never latch
`last_impact_location` (original behaviour: only car-car does); the report infers the side from which
systems rose. Unit checks for its summaries live in `test_playtest_damage.py` (CTest
`vehicle_playtest_damage_tests`).

## Test vehicles: models and crush

What the generator produces for vehicles:

- **In-race models.** Every entry in `VEHICLES` gets a body, its parts, wheels, materials, a car file and a `.WAM`
  from its Blender design (`vehicles/skinned.py`, `assets/vehicles/<skin>/`). The OBJ is read with plain Python, so
  generating DATA needs no Blender.
- **Vehicle scale.** The specs and Blender OBJs are in *design units* (OBJs in metres, 6.9 m to the unit).
  `gen_car` writes every car `VEHICLE_SCALE` (1.3) times bigger: models, collision box, wheel positions and
  diameters, turning radius and the crush file's bend and split positions (`specs.game_spec`). The engine's chase
  camera sits at a fixed distance, so real-size designs looked small next to the retail cars. Keeping the scale in
  the DATA rather than the engine leaves the retail cars at their own size.
- **Wheels.** The tyres are their own objects (`wheel_<axle><side>`), and `vehicles/wheels.py` makes of them the
  actors the engine animates: `FLWHEEL.ACT`/`FRWHEEL.ACT` under `FLPIVOT.ACT`/`FRPIVOT.ACT`,
  `RLWHEEL.ACT`/`RRWHEEL.ACT` (and the lorry's `IRLWHEEL.ACT`/`IRRWHEEL.ACT`). The car file gives each pivot a
  "rock" groove about y bound to a steering ref and each wheel a "spin" groove about x bound to a spin ref, which
  `MungeCarGraphics` feeds every frame. Each of those actors needs an explicit matrix transform: one loaded without a
  transform chunk is drawn at its parent's origin.
- **Menu art.** `gen_car_images` cuts the design's `menu.png` (192x128) into the menu's six tiles.
- **Crush tuning.** `crush_settings.txt` is spliced into `GENERAL.TXT` and read by the damage tests.
  It uses the synthetic race force scale (wall hit ≈ 0.16–0.26; min crush 0.05; normal force to detach
  0.30). Ease multiplies that force: bumpers and glass are `easy` (0.15, off on a wall hit), every flap
  (bonnet, doors, tail, lorry barn doors) and the loader bucket are `normal` (0.30, a wall hit swings a
  flap and leaves it on), and the lorry cargo box is `difficult` (0.60). The lightest car splits at impulse 1.2. The two *chance*
  fields are whole percentages (25 and 35): they go through `PercentageChance((int)x)`, and the old
  `0.5` truncated to 0%. `GetALineAndInterpretCommand` splits ease words on spaces, so `very easy`
  would not match and would fall through to normal.

To find the next missing file after changing the engine, run with `CARPOCALYPSE2_FOPEN_DEBUG=1`, which logs
failed opens. Read `DIAGNOST.TXT` in the working directory for the fatal error.
