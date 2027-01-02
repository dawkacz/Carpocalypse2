# Carpocalypse2 tests

Every suite is one executable, `c2_<name>_tests`, built from `<name>_tests.c` (or from
`mods/<name>_tests.c` or `port/<name>_tests.c`) and registered with CTest as `<name>_tests`. All suites link `c2_common` and BRender and run without game data, a window, a renderer, an
audio device or a socket.

```sh
cmake --build <build-dir> --target c2_all_tests
ctest --test-dir <build-dir> --output-on-failure
```

CI runs every suite on Linux x86_64 and Windows x64, again under AddressSanitizer and UBSan on Linux (a UBSan
report fails the suite), and as 32-bit code (`gcc -m32`, the `tests-i386` job). A test therefore has to pass
with 4-byte and with 8-byte pointers: never let it depend on a pointer or owner value being truncated, or on a
struct having its x64 size. Nor may it read through a misaligned pointer: a test that records replay sessions
gives its pipe buffers the game's alignment (`ALIGNED_PIPE_BUFFER` in `replay_tests.c`). The C-vs-asm
benches are not run in CI (see below).

## Suites

One suite per subsystem. Put a test in the suite of the source module it exercises.

| Suite | Covers |
| --- | --- |
| `physics` | PHIL rigid-body simulation: forces, gravity, friction, joints, the solver (`physics.c`) |
| `collision` | ray casts, box/sphere/polyhedron/face intersections, bounds, hulls, contact builders (`finteray.c`, `raycast.c`, `hull.c`, `physics_collision.c`) |
| `damage` | car crush, dents, detaching, flaps, bending, splitting (`crush.c`, `crush1.c`, `flap.c`); also the crush tuning of the synthetic test data (`scripts/testdata/crush_settings.txt`, read through `C2_TEST_CRUSH_SETTINGS_FILE`: ranges, dent size and shape, and the wall-hit ladder where flaps open before they detach and before the car splits) |
| `car` | damage units, suspension, bounds, skids, APO upgrades, pointer-holding `tCar_spec` fields (`car.c`, `apo.c`) |
| `ai` | opponent routes, pursuit, respawn, cops, drone paths, navigation arithmetic (`opponent.c`, `oppoproc.c`, `drone.c`) |
| `pedestrn` | pedestrian bones, movement, scaling, tables and callbacks (`pedestrn.c`) |
| `powerup_spark` | powerups and repulse links, sparks, flames, smoke columns, replay splashes (`powerups.c`, `powerup.c`, `spark.c`) |
| `smash` | smash targets and materials, glass fragments, repair animations, collectibles (`smashing.c`, `smash.c`) |
| `world_fx` | world and actor helpers, oil spills, depth and sky, explosions, skid marks, lighting, graphics, frame timing (`world*.c`, `oil.c`, `depth.c`, `explosions.c`, `skidmark.c`, `lighting.c`, `graphics.c`, `mainloop.c`) |
| `net` | wire-message layouts and sizes, guaranteed messages, scores, player bookkeeping (`network.c`, `netgame.c`, `win95net.c`) |
| `replay` | action-replay pipe chunks, sessions, car-position replay, replay workers (`piping.c`, `replay*.c`) |
| `controls` | joystick index cycling, actor-list callbacks, nearest-pedestrian search, key polling, headup text lists, the check for an attached debugger (`controls.c`, `input.c`, `joystick.c`, `sdl3_debugger.h`) |
| `hud` | headups and opponent status, cockpit hands, DR font widths, fonts in pack files, the pictures of the map, graf data, 2D pixelmap copies and fades, shadow clip planes, frame timers (`displays.c`, `font.c`, `grafdata.c`, `graphics.c` / `graphics2.c` 2D leaves, `graphics3.c`, `timer.c`) |
| `frontend` | front-end menu specs (`tFrontend_spec` tables in `interface-*.c`) and menu handler helpers (`frontend_*.c`) |
| `s3` | S3 audio engine: 3D, channels, outlets, samples, sound sources, DRS3 dispatch (`s3/src/*.c`, `sound.c`) |
| `math_util` | fast trig, matrix rotations, BRender core math, string/path/random/timer helpers (`trig.c`, `utility.c`, `brender/core/math`) |
| `brender_v1db` | BRender scene graph, mesh prep, order tables, pixelmap clipping/memops, and fw/std leaves (`brender/core/v1db`, `brender/core/pixelmap`, `brender/core/fw`, `brender/core/std`) |
| `layout` | cross-module struct layout and callback-signature (ABI) checks, and that a 32-bit x86 build compiles the checks of sizes and offsets in the original code (`c2_hooks.h`) |
| `loading` | pack files and VFS streams, text-line readers, file encoding, save records, gzip skipping, option key names (`packfile.c`, `loading.c`, `loading1.c`, `loadsave.c`, `loadtif_zlib.c`, `drfile.c`, `options.c`) |

Code of the port has its suites in `tests/port`, built with every build that can run tests:

| Suite | Covers |
| --- | --- |
| `port/directx` | what the original did through DirectX, but for joysticks: force feedback, which there is none of (`force_feedback.c`), and playing a sound (`sdl3_audio.c`, on SDL's pretend sound card) |
| `port/joysticks` | gamepads, on SDL's pretend ones: the table of them while they come and go, the stick as steering, gas and brake, the buttons as keys, and the settings that `JOYSTICK.TXT` keeps (`joysticks.c`) |
| `port/display` | what the display settings in environment variables stand for (`display_settings.h`), which part of the window menus and races fill (`display_layout.c`), a computer's answers to `host.h`, and that the game takes what the launcher offers (`launcher_choices.h`) |
| `port/launcher` | the launcher's picture, drawn into memory: it stays inside the frame, controls show their state, the few colours of the original look, and the icon and the title bar of the window (`src/port/launcher/scene*.c`). Only built with `CARPOCALYPSE2_LAUNCHER` |
| `port/films` | the film player that stands in for RAD's DLL (`smackw32.c`), on small Smacker films that the tests write (`test_film.h`): the pictures and palettes frame by frame, parts of a picture, when the next one is due, and the sound, which SDL writes to a file |
| `port/files` | the game's files in any mix of upper and lower case: whether they are there, their dates and their contents, and the exact name first (`any_case.c`); the pictures that material files name with their extension (`map_names.c`); packs in a folder of their own (`pack_in_folder.c`); encoded text (`encoded_text.c`); the game's log (`diagnostics.c`) |
| `port/fonts` | the quads that the letters of the game's fonts are drawn on (`glyph_quads.c`), for a small font (`test_font.h`) that the game's own `CreatePolyFont` loads |
| `port/movie` | Action Replay movie export: QuickTime Animation codec, `.MOV` container written through SDL3's `SDL_IOStream` (`sdlmovie.c`), the recorder (`recorder.c`), and the game's state machine and frame pacing around it (`video.c`, `movie.c`) |
| `port/network` | where the messages in a packet of a network game begin: at a multiple of 4, whatever the lengths of those before them (`aligned_messages.c`) |
| `port/pica_pixels` | Nintendo 3DS texture formats, tile order, transparency, clearing the overlay, clipping shadow triangles and mirrored winding |
| `port/scene` | what BRender tells the hardware renderers about a scene: its start, its one flush at the end, the depth buffer, the material of each model, the palette that a texture brings along (`scene.c`), and the numbers of our BRender tokens (`port_tokens.h`) |
| `port/speed` | track edge flags compared with the original, physics time after a slow start |
| `port/software` | the software renderer (BRender's `softrend` with the triangles of `sdl3_plib.c`), drawing into memory: which faces and texels it draws, a film as the game shows it (`PlaySmackerFile`), and that the game can end after it has drawn |
| `port/winapi` | what the original code asks Windows for (`c2_windows.h`): memory, BRender's settings in the registry and in ini files, DLLs. On Windows against Windows itself, elsewhere against our stand-ins (`winapi.c`), with the same results. Also giving back no memory (`memory.c`) and the folder of the game's data (`source_location.c`) |

The 3DS suite `n3ds/panel` runs on a computer. It checks driving, touch, the map and the lower screen.
CTest runs the driving test again with `C2_SECOND_SCREEN=0` as `mirrored_screen_tests`.

The Android app's code (`src/android`) has its suites in `tests/android`. They run on computers:

| Suite | Covers |
| --- | --- |
| `android/touch` | the on-screen controls (`touch.c`): split throttle, inventory taps and swipes, independent steering, artwork, layout, key mapping and the menu mouse |
| `android/startup` | how the app starts (`host.c`, `first_run_data.c`, `apk_manifest.h`, `launch_window.h`), on a pretend phone: storage folders, first-run extract, the player's own data, broken APKs, the window and the wait for its surface. Not on Windows |

Each mod in `src/mods` has its own suite in `tests/mods`, built only when the mods are (`CARPOCALYPSE2_MODS`):

| Suite | Covers |
| --- | --- |
| `mods/devtools` | the test-drive autopilot (`testdrive.c`): steering helpers, and how it wraps `PollCarControls`; the F12 collision overlay (`collision_debug.c`): what it draws, and how it wraps `DoCollisions`; the smash log (`object_log.c`): what it writes, and that the game's own functions reach it; starting in a race with `C2_RACE` and in a car with `C2_CAR` (`race_start.c`): the films and the first menu it skips, which file a race loads, and which car the player gets; runs that repeat with `C2_FRAME_TIME` (`fixed_clock.c`, `steady_order.c`): the clock, the random numbers, the order of a model's faces, and the checksum of the world in the telemetry. Also built for the classic game when it has the tools (`CARPOCALYPSE2_DEVTOOLS`) |
| `mods/ambient_occlusion` | ambient occlusion (`ambient_occlusion.c`): its switches, what the GPU renderer is told, and the numbers that its shader works with (`ao_math.h`) |
| `mods/draw_distance` | the draw distance (`draw_distance.c`): what `C2_DRAW_DISTANCE` stands for, its switches, and what the GPU renderer is told |
| `mods/eye_adaptation` | eye adaptation (`eye_adaptation.c`): how much roof is over the camera, how fast the eye gets used to it (`eye_math.h`), its switches, how it attaches to `MungeExplosions` and what the GPU renderer is told (`attach.c`) |
| `mods/gpu_effects` | the mods' part of the SDL3 GPU renderer (`gpu_effects.c` and the `gpu_*.c` of the mods): which draws an effect applies to, the passes that a scene is drawn in, what is left out when the graphics card cannot do it, and the look of the original when nothing is asked for. SDL's calls lead to stand-ins that write down what they are asked, so it needs no graphics card. What the pictures look like is not checked |
| `mods/grading` | grading (`grading.c`): its switches, and what the GPU renderer is told |
| `mods/lights` | the fire and car lights (`lights.c`): which fires and cars get one and where, how they attach to `MungeExplosions` and `Explode`, where the shadow maps of a fire look and what shows in them (`fire_shadow_math.h`), and the switches, `C2_CLASSIC` included (`mods.c`) |
| `mods/smooth_fonts` | smooth fonts (`smooth_fonts.c`): the switches, the filtering of letters, and the clear texels of every page of a font (`test_font.h`) that the game's own `CreatePolyFont` loads |
| `mods/sun_shadows` | sun shadows (`sun_shadows.c`): what `C2_SHADOWS` stands for, its switches, the flat car shadows that give way, the track around the camera, through the game's own `RenderShadows` and `RenderTrack`, and where the shadow map looks (`shadow_math.h`) |
| `mods/texture_filtering` | texture filtering (`texture_filtering.c`): what the switches for mipmaps, anisotropy and multisampling stand for, and what the two renderers for graphics cards are told |
| `mods/widescreen` | which race views get wider and reach further (`attach.c`), how the sky and the screen-wide tints follow, and the switches (`widescreen.c`); a stand-in renderer (`stand_in_renderer.h`) records the scenes that the original drawing functions start |

`layout` is only for checks that span modules. A layout check that belongs to one subsystem (for example
the `tCar_spec` pointer fields) goes in that subsystem's suite.

Plain-Python ctest entries sit beside the C suites (registered only where a Python 3 interpreter exists):
`asm_extract_tests` (the C-vs-asm bench generator), `overrides_tests` (`src/overrides.h` against the original
functions it lists and the mods that define them), `original_only_tests` (our code stays out of `src/original`; what is
still there is in `original_only_list.txt`, which `python3 tests/original_only_tests.py --update` rewrites),
`extract_asm_tests` (the original assembly in
`src/original/asm`), `score_c_tests` (`scripts/score_c.py`, which scores the C of functions that have such assembly; the
part that disassembles needs `pip install capstone`), `appimage_icon_tests` (the AppImage's icon fits the packaging tool's size limit),
`testdata_boundary_tests`
(`testdata_boundary_tests.py`: the synthetic test map's perimeter woods, cliff and mountains, and that the
gameplay objects and checkpoint gate stay inside them; see `scripts/testdata/README.md`),
`testdata_track_tests` (`scripts/testdata/test_track.py`: that map's roads, gates, opponent paths, hills and river),
`opponent_paths_tests` (`scripts/testdata/test_opponent_paths.py`: that opponents can find every node, hold every
corner and brake in time, on the test map and in the lakeside village),
`testdata_screens_tests` (`scripts/testdata/test_testdata.py`: the race screen, menus, loading screen, fonts, names
and tables, and that they fit the numbers in the game),
`testdata_replay_controls_tests` (`scripts/testdata/test_replay_controls.py`: the synthetic Action Replay pictures
against the names, places and click areas in `replay.c` and `grafdata.c`),
`vehicle_skin_tests` (the vehicles' Blender designs,
`scripts/testdata/test_skinned.py`), `vehicle_file_tests` (their wheels, suspension, scale and lamp animation,
`scripts/testdata/test_vehicle_files.py`), `lakeside_track_tests` (the lakeside village,
`scripts/testdata/test_lakeside.py`), `vehicle_handling_tests` (the synthetic vehicles'
tuned grip and power, `scripts/testdata/test_handling.py`), `compare_runs_tests` (what
`scripts/testdata/tools/compare_runs.py` says about two builds of the game that drive the same or not; CI also runs the
comparison itself) and `android_apk_assets_tests` (LOADSCRN
splash under every graf tree, APK manifest DATA/-only paths, host first-run extract simulation — no
device or retail data; see `packaging/android/README.md`), and `matching_inline_tests` (no plain `inline`
in sources the matching build compiles: Visual C++ 5 only knows `__inline`). Its other common break, a
declaration after a statement, is a compile error in the gcc and clang builds
(`c2_forbid_mixed_declarations` in the top `CMakeLists.txt`).

## Kinds of tests

- **Behavioural tests** (most tests): hand-computed expectations for the C port. Where a port could
  truncate a pointer on 64-bit targets, the inputs use pointers above 4 GiB (`C2TestHighPointer`,
  `C2TestTaggedPointer`, or the damage suite's `P_Alloc` arena), so the truncation fails the test.
- **Differential benches** (`asm_*` and `*_matches_original` tests): run a `C2_NAKED` function's C body
  and the original asm on the same randomised inputs and compare everything either can write. The asm is
  x86 code, so these only run in 32-bit x86 builds (`#if defined(_M_IX86)`). Some suites build them in
  dry-run mode elsewhere, comparing the C port with itself, which ASan can still check. The asm comes from
  `regen_asm_*.sh`, which extracts it from the original executable.
  - The committed `asm_*.c` files are listed per suite in `c2_add_test_suite(... ASM ...)`.
  - `asm_net_leaves.c`, `asm_wave4_f_*.c` and `asm_utility_leaves.c` are generated only on machines that
    have the original executable. They are linked (with their `C2_HAVE_ASM_*` define) only when present:
    `OPTIONAL_ASM` in `c2_add_test_suite`.
  - `.agents/skills/carpocalypse2-port-verification/scripts/clang32_benches.sh` runs the benches on Linux
    with clang targeting i386.

## Writing a test

Each suite uses `test_harness.h`:

```c
#include "test_harness.h"

/* Invariant: <what the code under test guarantees>. */
static void test_free_fall(void) {
    ...
    ExpectNear("height after 1 s", pos.v[1], 5.1f, 1e-3);
    ExpectPtr("owner kept", obj->owner, car);
}

static const tC2_test g_tests[] = {
    C2_TEST(free_fall),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("physics", g_tests, argc, argv, NULL);
}
```

- Start each test with a comment stating the invariant it checks.
- `ExpectTrue`, `ExpectInt`, `ExpectNear`, `ExpectAtMost`, `ExpectPtr` and `ExpectStr` report a failure as
  `FAIL <test>: <what>: <details>` and let the test continue. Each returns 0 on failure, so a test can stop
  with `if (!ExpectTrue(...)) return;`. `C2TestFail` reports a free-form failure.
- Differential tests count their random cases in `g_cases`, which is printed next to the result. A
  `before_each` hook (`tC2_test_hooks`) reseeds the generator, so a test's inputs do not depend on which
  tests ran before it.
- Keep fixtures and helpers next to the tests that use them. A helper that several suites need goes in
  `test_harness.{h,c}`, but only if it knows nothing about the game.
- Guard x86-only code with `#if defined(_M_IX86)`. Guard tests that need an optional generated file with
  its `C2_HAVE_ASM_*` define as well, in the test table too.

Every executable takes the same command line:

```sh
c2_physics_tests              # run every test
c2_physics_tests head bump    # run the tests whose name contains "head" or "bump"
c2_physics_tests --list       # print the test names
```

## Adding a suite

1. Create `<name>_tests.c` with a header comment that says which modules it covers, a `g_tests[]` table
   and a `main` that calls `C2_RUN_TESTS("<name>", ...)`.
2. Add one line to `tests/CMakeLists.txt`: `c2_add_test_suite(<name>)`, with `ASM` /
   `OPTIONAL_ASM` / `MAP` as needed. The function adds the executable, the CTest entry, the
   `c2_all_tests` dependency and the Linux `--wrap` link options. CI's AddressSanitizer job builds
   `c2_all_tests`, so it picks up the new suite automatically.
3. Add the suite to the table above and to the list in `AGENTS.md`.
