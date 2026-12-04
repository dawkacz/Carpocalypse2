# Synthetic test data

`make_boot_data.py` writes a small `DATA/` tree, made from scratch, that takes the SDL3 port from start-up
through `InitialiseApplication` to the interactive front end, with data for every menu. It is for
smoke-testing the engine without the retail game files. It also writes one track (`RACES/TESTTRK`: a
sunny cartoon day, with a sky texture, grass, a winding road loop with a chicane, bends of different radii, a bypass and red and white kerbs,
and a few box houses and trees), four vehicles built from boxes and wheels (`VEHICLES`: the player's red car
`CARS/TESTCAR`, with an analogue tacho because the digital one overruns `gRevs`, plus a blue pickup,
an orange off-roader and a purple lorry that the three opponents drive) and the race effects they
need, so a race starts: run with `C2_RACE=TESTTRK.TXT` to skip the front end. The track file is
`VERSION 1` because the lighting block it adds is what lights 16-bit track materials; without it the
world renders almost black.

The track also has things to hit and collect:

- **Loose props** (`NON_CARS`, read from `NONCARS/<model>.TXT`): street lamps, road signs, striped
  poles and trash bins along the road. The car knocks them over and keeps going.
- **Breakables** (`SMASHABLES`): two shops with glass fronts, two barns with plank walls, and a picket
  fence along the bottom straight. All break into shards.
- **Collectibles:** spinning coins on the road and in the barns (cash, powerup 66), and toolboxes in
  the shops (repair, powerup 67).
- **Detachable car parts:** every vehicle has chrome bumpers and four pale window panes. Each one is its
  own model actor, named in the car's `.WAM` crush file, and comes off in a hard hit.

- **Pedestrians:** one boxy character (`PEDS/PEEPS/TESTPED`: purple shirt, dark trousers, pelvis,
  torso, head, two arms and two legs) spawns on the grass all over the track. Peds walk with a
  swinging-limb animation, dodge or panic when a car comes, and splatter when hit.

## The track layout

`track.py` holds the whole layout, so the road, the ground, the gates and the opponents' routes cannot
drift apart. Run `python3 scripts/testdata/track_preview.py out.png [px-per-unit]` to draw it (road,
kerbs, finish line, gates, opponent path graph and scenery) without starting the game.

- **Road.** A clockwise loop made of straights joined by tangent arcs: a 40-unit start straight, a wide
  bend (radius 11) into the top straight, a chicane (two 45 degree bends), a 90 degree corner
  (radius 6) onto the right-hand straight, a sweeping bottom-right bend (radius 10) and a tight
  corner (radius 4) back onto the start straight. A second road, the bypass, leaves the top straight at a
  junction, curves through the infield and joins the right-hand straight at a T junction. It skips the
  chicane and the right corner and is about as long as the part it skips. Ground tiles are half a unit
  and are textured by distance to the nearest road (road, kerb stripes by distance along the road,
  checkered finish line).
- **Checkpoints.** Five gates (the engine's maximum: `tRace_info.checkpoints[5]` is not bounds checked):
  on the start straight past the grid, on the top straight before the junction, on the right-hand straight (past
  the bypass junction, so both routes cross it), on the bottom straight, and the finish gate on the start
  straight just behind the grid. Quad winding sets the gate's normal, which must point along the
  direction of travel, and gates must be crossed in order (a gate out of order shows "wrong checkpoint").
  The last gate is the finish: `gCheckpoint` must reach the count for a lap to end. The race asks for
  two laps (`TRACK_LAPS`), so CP and lap counters both roll over.
- **Opponent paths.** `track.path_graph()` places a node every few units (on both ends of every bend)
  and joins them with sections. The two junction nodes have three sections, so opponents choose
  between the main route and the bypass. Straights allow full speed (255), bends limit it to 170; both
  are in the engine's 0 to 255 speed-limit units and have not been tuned against lap times.
- **Scenery** is placed deterministically (seed in `track.SEED`) relative to the road.

Checks without the game: `python3 scripts/testdata/test_track.py` (road shape and smoothness, gate
normals and order, five-gate limit, path graph connectivity and on-road sections, scenery clearance,
ground materials, and the generated `TESTTRK.TXT`).

To check in the game (under Xvfb, `C2_RACE=TESTTRK.TXT C2_RENDERER=software`; the race starts ~15 s in):
the HUD should read `CP 1/5 LAP 1/2` at the grid; drive up the start straight past the first gate
(CP 2/5), and follow the loop; the minimap shows the road and the checkered finish line; opponents drive
the road and some take the bypass.

Everything is built to real-world size at the engine's scale of 1 unit = 6.9 m: a 4 m car, an 8 m
lorry, a 14 m road, 10 m houses. `OPPONENT.TXT` entry 0 is the player's own car, because a new game
owns opponent 0's car and `ChooseOpponent` never picks that entry. A race asking for more opponents
than the other entries makes `ChooseOpponent` loop forever, so races ask for exactly that many.
Arrow keys drive and Space is the handbrake. Action Replay images are not generated, so don't press the
replay key.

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

Generation takes about two seconds and writes about 11 MB, so the output is not committed.

## Where the content comes from

Everything is written by these scripts from the file *formats* the decompiled loaders expect. No bytes,
strings, tables or images are copied from, converted from or derived from the original game data:

| Content | Source |
| --- | --- |
| Text files (`GENERAL.TXT`, `RACES.TXT`, menus…) | Placeholder values chosen only to be valid: zero counts where a list may be empty |
| Palette (`palette.py`) | Own layout: named colours, a 6×6×6 cube and a grey ramp |
| Menu colour scheme, backdrop, driver pictures | Own design, drawn from rectangles, ellipses and gradients |
| Car pictures (`carart.py`) | Own design: polygons, gradients and a deterministic grain, in three liveries |
| Crush settings (`crush_settings.txt`) | Own values, derived from the engine's damage formulas (see below) |
| Fonts (`glyphs.py`) | A hand-drawn 5×7 bitmap font, used for the `.FNT` fonts and the polygon fonts |
| Images, models, materials | Flat colours, gradients, quads and boxes |
| Names | Generic (`Test Race One`, `Test Driver One`, `TESTCAR.TXT`, `TESTCAR2.TXT`…) |
| Menu text and layouts (`menus.py`) | Labels named after what each item does; positions chosen for this data |
| Key names (`KEYNAMES.TXT`) | The SDL3 port's own key-code table (`sdl3_input.c`) |

Keep it that way. Don't paste values or names from retail files into a generator, even if the engine
would accept them. No legal review has been done on any of this.

## How it is built

- `brfile.py` writes BRender binary datafiles: pixelmaps (indexed, RGB565, RGBX888, RGBA4444), models,
  materials, and `.FNT` bitmap fonts.
- `menus.py` has one layout function per `tFrontend_spec`, the interface strings they show, and the
  `INTRFACE/<name>.TXT` writer.
- `make_boot_data.py` has one `gen_*` function per loader. Each one's docstring names the engine function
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
- **Backdrop panels** (`MENUMODELS.TXT`) are kept off screen. The engine draws them in black behind the
  menu and expects blending to make them translucent. The software renderer draws them opaque, which
  hides the dark item plates and slider tracks.
- **Race start.** A race with no opponents never starts (the cars don't move), so test races keep at
  least one. The race starts about 15 s after launch, so input sent before then is ignored.
- **Non-car props.** A prop is a direct child of the `"0 0"` column actor, named `&NNx####` (NN =
  non-car index). The root actor's identifier ends with the non-car count, and each prop actor needs a
  full `MATRIX34` transform: `FindNonCarsCB` reads the matrix rows, and a translation-only transform
  reads as scaled to zero and the prop is moved 2000 units away. The `NONCARS` shape must be a
  `polyhedron`: with a `box` the prop never moves. Snap (joint) angles are 0 because a jointed prop
  acts as an immovable wall in the port at any torque.
- **Car crush scale.** In this world a full-speed crash into a wall makes a crush force of about 0.26,
  so `GENERAL.TXT`'s crush settings are scaled down to match (min crush force 0.05, normal force to
  detach 0.005). A `.WAM` "bendability factor" of 0 turns crushing off completely, because
  `CrushBendFlapRend` multiplies every crush by it.
- **Pedestrians.** `gen_ped_character` writes the form (`PEDS/FORMS/TESTFORM.TXT`: bones and moves),
  the personality and its models (`PEDS/PEEPS/TESTPED/`), the default moves
  (`PEDS/MOVES/TESTMOVE.TXT`), one binary animation per move (`PEDS/MOVES/M<id>.MOV`) and the sound
  list (`PEDS/SOUND/TESTPED.TXT`). Things that are easy to get wrong:
  - `BuildPedestrian` needs a texture called `<personality>B`, or loading stops with a fatal error.
  - The ped FSM falls back to a fixed set of core move IDs (0, 30, 40, 72, 74, 80, 81, 91, 94, 95,
    111, 112), so all of them must exist. Peds start on move 30, and only the travelling moves (30,
    40, 72, 74, 111, 112) move the ped, through the root bone's translation per frame.
  - Animations are stored in 3DS axes; the loader maps (x, y, z) to (x, z, −y). Only the root's
    translation and each bone's rotation are used.
  - The engine stands the root bone's origin on the ground, so the body is modelled upwards from the
    hips and the legs hang down from there.
- **In-race HUD** (`hud.py`). The hardware HUD is textured quads at fixed 640x480 positions
  (`globvrbm.c`), so each image is the size of its quad. They are RGBA_4444 with real alpha, because
  the engine paints images into each other byte for byte (`DRPixelmapRectangleMaskedCopy` skips 0,
  so transparent pixels are exactly 0). An RGB565 image there turns into stripes of wrong colours.
  - The rev dial (`rev1..13.tif`, 128x128, top left) is also the speedometer: `DoInstruments` paints
    the speedo digits and the gear into it, so their positions in the cockpit file are dial pixels.
    The digit cells are opaque, because the dial texture is reused every frame.
  - The damage diagram (`greytop5.tif`, 64x128, top right) gets one `DAMAGE.PIX` light per unit, at
    the positions in the cockpit file.
  - The APO meters (`powerbar.tif` plus icon and block images) are drawn by `DoTestPowerHeadup`.
  - HUD text slots (`HEADUP.TXT`) start below the dial. `TEXT.TXT` holds readable labels for the
    strings a race shows (`MISC_STRINGS`); the rest stay `TEXT <n>`.
- **Minimap.** `MapOverlay` copies a window around the player out of the track's map image, using
  the map matrix in the track file, and blanks it when the player is off the image. So the map
  image (`TESTMAP`, 640x480) covers the whole track at `MAP_SCALE` pixels per unit. Its screen
  position comes from `OPTIONS.TXT` (`HeadupMapX/Y/W/H`). Without that file the engine puts it at
  (228, 150), in the middle of the view.
- **Text colours are applied twice.** A poly font slot's FontCol colour tints the glyph texels and then
  the text quads' vertex colours, so the screen shows tint²/255. `POLY_FONT_COLOURS` holds the colours
  meant for the screen and `font_tint` stores their square roots.
- **Font metrics.** The menu fonts draw the 5x7 glyphs at 2x with a 1-px drop shadow. FONT.TXT's
  height is also the line step of multi-line text, so it includes leading. There is no space glyph: an
  empty glyph would measure 1 px wide, while a missing one advances by the blank width. Word wrap
  measures lines without the inter-character spacing, so wrapped boxes are narrowed
  (`menus.wrap_width`).

## Test car: what exists and what is missing

What the generator produces for the test cars:

- **Pictures.** `carart.py` draws a three-box saloon in profile with shaded and grained bodywork, glass with
  reflections, panel seams, door handles, a slatted grille, bumpers, lit head and tail lamps, wheel arches
  and detailed wheels (tread ring, rim, spokes). Each opponent has its own car file stem
  (`TESTCAR`, `TESTCAR2`, `TESTCAR3`) and livery (red, blue, yellow, `OPPONENT_PAINTS`), so the cars differ in the
  main and Change Car menus. The picture is a flat 2D stand-in for the six `<stem>A..F` menu tiles.
- **Damage tuning.** `crush_settings.txt` is spliced into `GENERAL.TXT` (see below).

What is *not* there, and is needed before a car can be driven or visibly crushed in a race:

| Missing input | Why it is needed |
| --- | --- |
| The car file named in `OPPONENT.TXT` (`TESTCAR.TXT`; wheels, suspension, engine, camera and crush data), found where `LoadCar` looks for it | `LoadCar` is still an asm-only function, so its file format has to be taken from the original code or exe with Capstone first (see `.agents/skills/carpocalypse2-capstone-lift`). |
| Car body, wheel and part meshes (`.DAT`) with BRender materials | Geometry to draw and to crush. The crush code moves vertices of these meshes, so they need enough vertices (a few hundred per panel) for a dent to show. |
| Car textures (`.PIX`, 8-bit and 16-bit) and shade tables | Paint, glass, lights, tyres. The 2D picture in `carart.py` could be used as the texture source once the meshes have UVs. |
| Crush data per part (limits, softness, flap hinges, detach classes) | Without it no panel dents, hangs or detaches. `crush_settings.txt` only sets the global thresholds. |
| A track (`RACES.TXT` entries, track model, materials, `.ACT` world) | Starting a race needs one; the boot data has none. |

## Crush tuning

`crush_settings.txt` holds the `START OF CRUSH SETTINGS` block that `ReadCrushSettings` (`crush1.c`) reads. It
used to be placeholder numbers; the old values made damage almost invisible (a 0.1 m dent at the very hardest
hit, over a 0.1 m radius) and switched two effects off: the two *chance* fields are percentages passed to
`PercentageChance((int)x)`, and `0.5` truncates to 0, so a hard hit could never bend a nose or tail and no flap ever buckled the wrong way.

The new values assume one model unit = 1 m, masses in tonnes and speeds in m/s, and are derived from the
formulas in `car.c` / `crush.c` / `flap.c` (the file's header gives the force scale). They are estimates, not
measurements of a running race, so re-check them when a real car exists. The generator and the damage test
suite (`c2_damage_tests`, `test_data_*`) read the same file, so they cannot drift apart:

```sh
cmake --build <build-dir> --target c2_damage_tests && ctest --test-dir <build-dir> -R damage_tests
python3 scripts/testdata/test_testdata.py        # car art and crush block checks (no game needed)
```

The look: off-white menu items, amber highlights, orange headings and blue-grey labels on a dark slate
backdrop (a dithered RGB565 gradient with a faint grid).

What has been checked in the game (clicking through under Xvfb): Main, Options, Graphics, Controls, Load
Game (no saves), Change Car, New Game, Quit, Network and Network Options, and Credits (through a temporary
patch, because it only appears after the last race group). NetSync, Network Summary and Wrecks need a
network game or a finished race, so their layouts are plain grids that have not been seen in the game.
Network play itself does not start in a sandbox without sockets; the menus still open.

To find the next missing file after changing the engine, run with `CARPOCALYPSE2_FOPEN_DEBUG=1`, which logs
failed opens. Read `DIAGNOST.TXT` in the working directory for the fatal error.
