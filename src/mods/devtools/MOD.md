# Developer tools

Tools for tuning and testing the game. The test drive, the way into a race, the smash log and the fixed clock are off
unless their environment variables are set, the collision overlay until F12 is pressed.

They are in every build with mods. The classic build can have them without the other mods
(`-DCARPOCALYPSE2_DEVTOOLS=ON`), so that both can do the same test drive.

## Test drive

- **Where:** wraps `PollCarControls` (0x00443e80, `src/original/game/controls.c`). The code is in `testdrive.c`;
  `testdrive.h` describes the variables, the manoeuvres and the telemetry columns.
- **What differs:** with `C2_TESTDRIVE=<manoeuvre>` an autopilot replaces the player's controls in each frame, after
  the original has read them. `C2_TELEMETRY=<file>` logs one row per frame, and `C2_CAMERA=internal` selects the
  car-mounted camera when the race starts. Without these variables the wrapper changes nothing.
- **Why:** `scripts/testdata/tools/autotune_handling.py` and `playtest_damage.py` measure how cars handle and take
  damage with it.
- **Pinned by:** `tests/mods/devtools_tests.c`.

## Runs that repeat

- **Where:** `fixed_clock.c`, `steady_order.c`. Seams `ClockRead` and `PictureShown` in the port's clock and screen
  (`src/port/sdl3/sdl3.c`), `PedestrianSeed` in `PedScanForObjects` and `GibletSeed` in `DoGiblets`
  (`src/original/game/pedestrn.c`), and `SmashSeed` in `FlushSmashQueue` (`src/original/game/smashing.c`). Wraps
  `CreateStainlessClasses` (0x0044ca40, `src/original/game/drmem.c`), which the game calls once, right after it has set
  its random numbers from the time of day, and `FacesCompare` (0x00520840), `TVCompare_MXYZUVN` (0x005208e0) and
  `TVCompare_MVN` (0x005209f0) of BRender (`src/original/brender/core/v1db/prepmesh.c`).
- **What differs:** with `C2_FRAME_TIME=<ms>` (1 to 1000) two runs of the game with the same input are the same, frame by
  frame. Without it nothing changes. With it:
  - the game's clock stands still during a picture and moves on by that many milliseconds when one is shown. A loop that
    waits for time to pass still ends: after 20,000 looks at the clock in one picture it moves on by itself.
  - random numbers start from the same seed.
  - a pedestrian's seed is its place in the list, and broken glass and giblets fly by the clock. The original takes
    addresses in memory for these, which differ from run to run.
  - BRender sorts the faces of a model by the names of their materials. The original goes by their addresses, and that
    order decides what a car hits first.
  - there is no sound (`gSound_override`, the original's own switch). Sounds end in real time, and starting one takes a
    random number, so all the game's later ones would be others.
- **Why:** to compare how two builds play. `scripts/testdata/tools/compare_runs.py` does that for the classic and the
  enhanced build, also in CI. The last column of the telemetry, `world`, is a checksum of everything that moves.
- **Pinned by:** `fixed_clock`, `fixed_random_numbers`, `steady_order_of_faces` and `world_checksum` in
  `tests/mods/devtools_tests.c`.

## Collision overlay

- **Where:** the code is in `collision_debug.c`. `DoARenderPass` (0x004e5680, `src/original/game/graphics.c`) calls it
  at two points: `RenderPassScene` for the lines and `RenderPassText` for the text. It also wraps `DoCollisions`
  (0x004ba6b0, `src/original/game/physics.c`).
- **What differs:** F12 switches it on and off. It draws the collision box of every car in the race, a test wall in
  front of the player's car, and a line of text. The physics is not changed.
- **Why:** to see why a car hits something, or does not.
- **Not connected:** nothing calls `CollisionDebug_Note` or `CollisionDebug_InjectWall`, and nothing ever has. So the
  text always says `contacts 0`, contact normals are not drawn, and cars drive through the test wall.
- **Pinned by:** `test_collision_overlay` in `tests/mods/devtools_tests.c`.

## Smash log

- **Where:** the code is in `object_log.c`; `object_log.h` lists the lines it writes. The game calls it at three points:
  `SmashInput` in `FUN_004ee290` (0x004ee290, `src/original/game/crush.c`), and `SmashApplied` in `FlushSmashQueue`
  (0x004ecfb0) and `GlassFragments` in `CreateSmashedGlassFragments` (0x004ec370), both in
  `src/original/game/smashing.c`.
- **What differs:** with `C2_OBJLOG` set to anything, hits on windows and panels, the damage levels they reach and the
  glass they make are written to the game's `DIAGNOST.TXT`. Nothing else changes, and without it nothing is written.
- **Why:** to find out why a window does not break, or breaks into the wrong glass.
- **Not part of it:** the OpenGL renderer writes a line of its own (`ALPHALOG`) with the same switch.
- **Pinned by:** `smash_log` and `smash_log_from_the_game` in `tests/mods/devtools_tests.c`.

## Into a race without the menus, and into any car

- **Where:** wraps `DoOpeningAnimation` (0x0043f330, `src/original/game/cutscene.c`), `DoMainScreen` (0x00494540,
  `src/original/game/mainmenu.c`) and `FillInRaceInfo` (0x0048d0e0, `src/original/game/loading.c`). The code is in
  `race_start.c`.
- **What differs:** with `C2_RACE=<race file>`, for example `C2_RACE=Newsumo.TXT`, the game starts with a race on that
  track instead of the opening films and the main menu: the one that the race list has there, with its opponents and
  laps, or the first race if the list does not have the track. The menu comes after the race, and a race chosen there
  loads the same file. The letters and car icons of the race screen, which the menu builds when it first opens, are
  built before the race. Without the variable the wrappers change nothing.
  With `C2_CAR=<car file>`, for example `C2_CAR=FIRETRK.TXT`, the player drives that car in every race and owns it from
  then on. It has to be a car of `OPPONENT.TXT`; any other name changes nothing.
- **Why:** the scripts that drive the test track (see the test drive) and tests of the picture need a race without going
  through the menus, and a new car can be tried without winning it first.
- **Pinned by:** `race_instead_of_the_films`, `race_instead_of_the_first_menu`, `race_file` and `race_car` in
  `tests/mods/devtools_tests.c`.
- **Left out when this moved here:** `CARMA2_TEST_TRACK`, which was to load a track, show one picture of it and quit. It
  never worked: it crashed while loading any track with pedestrians, because no race was chosen, and its camera could not
  have seen the track. `C2_RACE` shows a track.
