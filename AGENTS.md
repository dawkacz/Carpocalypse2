# Carpocalypse2 Agent Guidelines

## Source Layout (Default Behavior)

| Directory | Holds |
|---|---|
| `src/original/` | the reimplemented 1998 game: `game/`, `s3/`, `brender/`, `win32/`, `include/`, `asm/` |
| `src/port/` | what runs it on today's machines: `sdl3/` (platform layer), `render/` (hardware drivers, and in `scene/` what BRender has to tell them), `files/` (files and pictures by name), `fonts/` (text on large and multisampled screens), `movie/` (replay movies without QuickTime, films without RAD's DLL), `launcher/` (the optional window that starts the game, in C++ with FLTK), `network/` (where messages begin in a packet), `winapi/` (the Windows calls of the original code, for other systems) |
| `src/mods/` | what we changed on purpose, one directory each with a `MOD.md` |
| `src/android/` | what makes it an Android app: touch controls, first-run data, the window. The port asks for these through `src/port/sdl3/host.h` and `touch.h` |
| `src/overrides.h` | the list of original functions that a mod or the port wraps, replaces or adds to |
| `tests/` | the ctest suites; a mod's suite is in `tests/mods/`, one for port code in `tests/port/`, one for Android in `tests/android/` |

A function whose C does not match the original yet has a second body, the original assembly, in
`src/original/asm/<source without .c>/<address>_<name>.c`. The exact build compiles that one
(`C2_USE_ASM`); every other build compiles the C, the preset `exact-c` with the same compiler: `scripts/score_c.py` compares
the two bodies (`--show <name>` for one function). Keep both signatures the same. Add new assembly
in the usual two-body form and run `scripts/extract_asm.py` on the file. When the C matches,
delete the assembly file and its `#ifdef C2_USE_ASM`, and mark the C `// FUNCTION: CARMA2_HW`.
A mistake in such a C body is fixed in place, with a line in [`docs/porting-mistakes.md`](docs/porting-mistakes.md).

What a mod does inside the SDL3 GPU renderer is in its own directory too (`gpu_*.c` and `*.glsl`), compiled into that library and called by
`src/mods/gpu_effects.c`. The renderer in `src/port/render/` draws the original's look, and does not know the mods: it has seams for them,
and `##ifdef MODS` in two shaders.

To change what an original function does, do not edit it. Mark its definition `C2_FN(<name>)`
(`src/original/include/c2_fn.h`), add it to `src/overrides.h`, and define `<name>` in a mod, which can
call `<name>__original`. Prefer calling the original over copying it. `src/mods/devtools/testdrive.c`
is an example. When the change has to act in the middle of the function, put `C2_SEAM(<name>);` there and
name the mod's function in `src/overrides.h`, as for the collision overlay. The classic build
(`cmake --preset classic`) leaves the mods out, so it has to keep working. A mod may change how the game looks, not how
it plays: `scripts/testdata/tools/compare_runs.py` drives both builds and compares them frame by frame, also in CI. So a
mod does not call the game's random functions, and does not store data in the original's structs.

When the original cannot work on today's machines, the replacement goes to `src/port/`, with `C2_BY_PORT` or
`C2_IN_PORT` in `src/overrides.h` (`C2_BY_SDL3` when it is in `src/port/sdl3/`, which a build for the original platform
leaves out). It is part of every build but the exact one. `src/port/movie/recorder.c` is
an example.

What differs between a computer and a phone goes into `tHost` or a `Host_*` function (`src/port/sdl3/host.h`), with an
answer in both `src/port/sdl3/host_desktop.c` and `src/android/host.c`. Do not write `#if` for Android in `src/port/`.

`src/original/` never includes from `src/port/`, `src/mods/` or `src/android/`: it reaches the platform only through
`src/original/include/platform.h`. Where the 1998 code calls Windows itself, it includes `c2_windows.h`: do not put `#ifdef _WIN32`
around such calls, but add what is missing to that header and to `src/port/winapi/winapi.c`. `c2_dinput.h` is the same for what the game
uses of the joystick code in `win32/`. Some port code is still inside `src/original/`
([`docs/source-layout-plan.md`](docs/source-layout-plan.md) has the steps that move it out); do not add more.
`tests/original_only_list.txt` lists what is left, and the `original_only_tests` test fails when something new appears or
a line is out of date. For a function that the original compiler inlined, or a fix that has to be inside an original
function, run `python3 tests/original_only_tests.py --update` and commit the list.

## Android vs C reimplementation boundary (Default Behavior)

Android **runs the same C game code** as the desktop SDL3 port (the shared
`carpocalypse2` library built from `src/`). It is not a separate game
fork. What must stay out of the C reimplementation tree is
**Android-specific custom code**:

1. **Shared C** (`src/original/game/`, matching/`CARPOCALYPSE2_MATCHING`
   ports, physics/collision/damage, reccmp): portable game logic only. Do
   not park Android-only UI, packaging, touch overlays, or store/path hacks
   there. Do not “fix” Android packaging by re-porting core C unless a
   compile break forces a one-line fix.
2. **Android-specific work belongs outside that directory**: `packaging/`
   (especially `packaging/android/`, `bundle-android.sh`,
   `prepare-android-assets.sh`), Android CI jobs/actions,
   `AndroidManifest.xml`, optional `packaging/android/java/`, and
   `src/android/` (`touch.c` for the on-screen controls, `first_run_data.c` for
   the synthesised DATA extract, `host.c` for the data path, the window and the
   settings that differ from a computer's).
   Prefer overlays and bundler scripts over editing `src/original/`.
3. Store / Play Console / **retail**-in-APK legality stay out of the
   sideload path; synthesised `scripts/testdata` in APK assets is allowed.
   See `packaging/android/README.md` and `packaging/android/aab-sketch.md`.
4. When changing APK packaging, keep **per-ABI** artifacts clear (or document
   any multi-ABI change), preserve the debug-signing path (`-debug` APK
   suffix + cert sidecars), and update the sideload smoke checklist in
   `packaging/android/README.md` / `README.md`.

## Binary Equivalence Goal (Default Behavior)

The goal is to keep the reimplemented C game core as close as possible to **binary equality** with the original binaries (`CARMA2_HW.EXE`, sha256 in `reccmp-project.yml`). Matching/reccmp scores are the measure of that goal.

1. **Default is exact.** New or changed C in the game core should reproduce the original's behaviour and, where reccmp can score it, its code.
2. **Every deviation is documented.** Any intentional difference from the original binary (replacing an original subsystem such as QuickTime movie export with a modern codec, fixing a bug in original game code, a port-written stand-in, a platform substitution) must be recorded in [`docs/deviations.md`](docs/deviations.md) with: the original address or symbol, what differs, why it is kept, and the test that pins the new behaviour. A mod records the same in its `MOD.md`, linked from there.
3. **Undocumented deviations are bugs.** When you find a non-exact match you did not cause or intend, add it to `docs/reccmp-gaps.md` (generated) and give its reason once it is known.

## Regression Testing Policy (Default Behavior)

Whenever you fix a bug, port a function, or modify game logic, you MUST add or update unit tests to serve as regression tests:

1. **Write a failing test first (when fixing a bug)** or add targeted behavioural/differential tests covering the fixed behaviour and its edge cases.
2. **Place tests in the matching subsystem suite** under `tests/` (one `<name>_tests.c` → `c2_<name>_tests` per subsystem; `tests/README.md` has the details):
   - `physics_tests.c`: PHIL rigid-body simulation, forces, gravity, friction, and differential tests for `physics.c`.
   - `collision_tests.c`: raycasts, AABB/sphere/polyhedron/face intersections, bounds, and hull helpers (`finteray.c`, `raycast.c`, `hull.c`, `physics_collision.c`).
   - `damage_tests.c`: car crush, dent, detach, flap, and bend differential and portable tests (`crush.c`, `crush1.c`, `flap.c`).
   - `car_tests.c`: car damage units, suspension, the forces on the wheels, bounds, skids, the cameras, and APO upgrades (`car.c`, `apo.c`).
   - `ai_tests.c`: opponent pursuit/respawn/routes, traffic on its paths, cops, and navigation arithmetic (`opponent.c`, `oppoproc.c`, `drone.c`).
   - `pedestrn_tests.c`: pedestrian bones, movement, tables, and callbacks (`pedestrn.c`).
   - `powerup_spark_tests.c`: powerups, repulse links, sparks, flames, smoke, and splashes (`powerups.c`, `powerup.c`, `spark.c`).
   - `smash_tests.c`: smash targets, glass, repair animations, and collectibles (`smashing.c`, `smash.c`).
   - `world_fx_tests.c`: world/actor helpers, oil, depth/sky, explosions, skid marks, lighting, graphics, and frame timing (`world*.c`, `oil.c`, `depth.c`, `explosions.c`, `skidmark.c`, `lighting.c`, `graphics.c`, `mainloop.c`).
   - `net_tests.c`: network message layouts, what is sent to whom (through sockets of this computer, not on Windows), guaranteed messages, scores, headups, and player bookkeeping (`network.c`, `netgame.c`, `win95net.c`).
   - `replay_tests.c`: action-replay pipe chunks, sessions, and replay workers (`piping.c`, `replay*.c`).
   - `controls_tests.c`: controls, key polling, and joystick helpers (`controls.c`, `input.c`, `joystick.c`).
   - `hud_tests.c`: headups, cockpit hands, fonts, graf data, 2D pixelmap copies/fades, shadow clip planes, and frame timers (`displays.c`, `font.c`, `grafdata.c`, `graphics.c`/`graphics2.c` 2D leaves, `timer.c`).
   - `frontend_tests.c`: front-end menu specs, links between menus, going through a menu and back to one, and menu handler helpers (`interface-*.c`, `frontend_*.c`).
   - `port/directx_tests.c`: what the original did through DirectX, but for joysticks: force feedback (there is none), and playing a sound (`src/port/sdl3/force_feedback.c`, `sdl3_audio.c`).
   - `port/joysticks_tests.c`: gamepads: the table of them, the stick and the buttons as the game reads them, and their settings in `JOYSTICK.TXT` (`src/original/include/c2_dinput.h`, `src/port/sdl3/joysticks.c`).
   - `port/display_tests.c`: what the display settings in environment variables stand for, which part of the window menus and races fill, a computer's answers to `host.h`, and that the game takes what the launcher offers (`src/port/sdl3`, `src/port/render/glrend/display_layout.c`, `src/port/launcher`).
   - `port/launcher_tests.c`: the launcher's picture, drawn into memory: it stays inside the frame, and controls show their state, and the icon and the title bar of the window (`src/port/launcher/scene*.c`). Only built with `CARPOCALYPSE2_LAUNCHER`.
   - `port/films_tests.c`: the film player in place of RAD's DLL, on small Smacker films that the tests write (`tests/test_film.h`): pictures, palettes, time and sound (`src/port/movie/smackw32.c`).
   - `port/files_tests.c`: the game's files in any mix of upper and lower case, the pictures that material files name with their extension, packs in a folder of their own, encoded text, and the game's log (`src/port/files`).
   - `port/fonts_tests.c`: the quads that letters are drawn on, for a font that `CreatePolyFont` loads (`src/port/fonts`).
   - `port/movie_tests.c`: Action Replay movie export, i.e. the SDL3 QuickTime `.MOV` writer (Animation/raw codec, container, sample tables) the recorder on top of it (`src/port/movie`), and the game's state machine around both (`video.c`, `movie.c`).
   - `port/network_tests.c`: where the messages in a packet of a network game begin (`src/port/network`).
   - `port/winapi_tests.c`: what the original code asks Windows for: memory, the registry, ini files and DLLs, the same on every system, and where the game's data is (`src/original/include/c2_windows.h`, `src/port/winapi`, `src/port/files/source_location.c`).
   - `port/scene_tests.c`: what BRender tells the hardware renderers about a scene and its models, the rule for the palette of a texture, and the numbers of our BRender tokens (`src/port/render/scene`, `src/port/render/commonrend/port_tokens.h`).
   - `port/software_tests.c`: the software renderer, drawing into memory: which faces and texels it draws, a film as the game shows it (`cutscene.c`), the faces of a car's shadow, and the end of the game after it has drawn (BRender's `softrend`, `src/port/sdl3/sdl3_plib.c`, `sdl3_rend.c`).
   - `s3_tests.c`: S3 audio engine and sound dispatch (`s3/src/*.c`, `sound.c`).
   - `math_util_tests.c`: fast trig, matrix rotations, BRender math, and string/path/random helpers (`trig.c`, `utility.c`, BRender core math).
   - `brender_v1db_tests.c`: BRender scene graph, mesh prep, order tables, pixelmap clipping/memops, and fw/std leaves (`brender/core/v1db`, `brender/core/pixelmap`, `brender/core/fw`, `brender/core/std`).
   - `layout_tests.c`: cross-module struct layout and callback-signature (ABI) checks; a check that belongs to one subsystem goes in that subsystem's suite.
   - `android/touch_tests.c`: the on-screen controls: layout, hit-test, the keys they press, a finger as the mouse (`src/android/touch.c`, `touch_layout.h`).
   - `android/startup_tests.c`: how the app starts, with Android's own files running on a pretend phone: storage folders, first-run data, the window (`src/android/host.c`, `first_run_data.c`, `apk_manifest.h`, `launch_window.h`).
   - `mods/devtools_tests.c`: the test-drive autopilot, the F12 collision overlay, the smash log (`C2_OBJLOG`), starting in a race with `C2_RACE`, without films and menu, and in a car with `C2_CAR`, runs that repeat with `C2_FRAME_TIME`, and how they attach to the game (`src/mods/devtools`).
   - `mods/ambient_occlusion_tests.c`: its switches, what the GPU renderer is told, and the numbers of its shader (`src/mods/ambient_occlusion`).
   - `mods/draw_distance_tests.c`: what `C2_DRAW_DISTANCE` stands for, its switches, and what the GPU renderer is told (`src/mods/draw_distance`).
   - `mods/eye_adaptation_tests.c`: the roof test over the camera, how fast the eye gets used to it, its switches, and what the GPU renderer is told (`src/mods/eye_adaptation`, `src/mods/attach.c`).
   - `mods/gpu_effects_tests.c`: the mods' part of the SDL3 GPU renderer, without a graphics card: which draws an effect applies to, the passes of a scene, and the original's look when nothing is asked for (`src/mods/gpu_effects.c`, `src/mods/*/gpu_*.c`).
   - `mods/grading_tests.c`: its switches, and what the GPU renderer is told (`src/mods/grading`).
   - `mods/lights_tests.c`: the fire and car lights, how they attach to the game, where the shadow maps of a fire look, and the switches that turn mods off (`src/mods/lights`, `src/mods/mods.c`).
   - `mods/smooth_fonts_tests.c`: the switches, the filtering of letters, and the clear texels of font pages (`src/mods/smooth_fonts`).
   - `mods/sun_shadows_tests.c`: what `C2_SHADOWS` stands for, its switches, the flat car shadows that give way, the track around the camera, and where the shadow map looks (`src/mods/sun_shadows`).
   - `mods/texture_filtering_tests.c`: what the switches for mipmaps, anisotropy and multisampling stand for, and what the two renderers for graphics cards are told (`src/mods/texture_filtering`).
   - `mods/widescreen_tests.c`: which race views get wider and reach further, how the sky and the screen-wide tints follow, and the widescreen switches (`src/mods/widescreen`, `src/mods/attach.c`).
   - `shaders_tests.py`: how the renderers' shaders are put together, with the mods' parts and without, and the C side of their data (`cmake/FilterShader.cmake`, `src/mods/gpu_model_data.h`).
   - `overrides_tests.py`: `src/overrides.h` against the original functions it lists and the mods that define them.
   - `original_only_tests.py`: our code stays out of `src/original`; `original_only_list.txt` has what is still there.
   - `extract_asm_tests.py`: the original assembly in `src/original/asm` and the script that moves it there (`scripts/extract_asm.py`).
   - `score_c_tests.py`: the scores of the C bodies against that assembly (`scripts/score_c.py`).
   - `scripts/testdata/test_compare_runs.py`: what the comparison of two builds of the game says (`scripts/testdata/tools/compare_runs.py`).
   - `scripts/testdata/test_effects.py`: the synthetic explosions, flames, smoke, dust, splashes and water (`scripts/testdata/effects.py`, `assets/effects`).
   - `scripts/testdata/test_testdata.py`: the synthetic race screen, menus, loading screen, fonts and names (`scripts/testdata/hud.py`, `menus.py`, `menuart.py`, `assets/menu`).
   - `scripts/testdata/test_peds.py`: the synthetic pedestrians and their moves (`scripts/testdata/peds.py`, `assets/peds`).
   - `appimage_icon_tests.py`: the Linux AppImage's icon against the size limit of the packaging tool (`packaging/make-appimage.sh`).
   - `loading_tests.c`: pack files and VFS streams, text-line readers, file encoding, save records, and gzip skipping (`packfile.c`, `loading.c`, `loading1.c`, `loadsave.c`, `loadtif_zlib.c`, `drfile.c`, `options.c`).
   Write tests with the shared `test_harness.h` (`C2_TEST`, `Expect*`, `C2_RUN_TESTS`). A new subsystem gets its own suite: one `c2_add_test_suite(<name>)` line in `tests/CMakeLists.txt`.
3. **Keep tests self-contained and portable**: tests must run via `ctest` without game data, a window, or a renderer, and compile cleanly on both 32-bit and 64-bit targets (guard x86-only inline asm differential tests with `#if defined(_M_IX86)`).
4. **Verify before finishing**: build the `c2_all_tests` target and run `ctest --test-dir <build-dir> --output-on-failure` after your final edit.

## Code Documentation Policy (Default Behavior)

Whenever you add, port, or modify code, you MUST document it clearly:

1. **Functions & Types**: Give each new or significantly modified function, struct, and enum a concise comment/docstring describing its purpose, parameters, return value, and units or coordinate space where relevant.
2. **Explain the *why***: Add inline comments for non-obvious invariants, edge-case guards, hardware/x86-matching quirks, or physics/math assumptions — avoid narrating obvious line-by-line *what*.
3. **Headers & Tests**: Keep public declarations in `.h` files documented with their contract, and briefly state the expected invariant in each unit test.
4. **Preserve existing docs**: Do not remove or alter unrelated existing comments, original function address annotations (`// FUNCTION: CARMA2_HW ...`), or docstrings.

## Art Assets and Blender MCP (Default Behavior)

Prefer **Blender (MCP / bpy)** over pure procedural Python for art-heavy assets (cars, track detailing, props). Keep procedural generators under `scripts/testdata/` only where they still beat hand/Blender work for simple layout data or deterministic smoke DATA.

1. **Read the skill** whenever you touch Blender, the `blender` / `willitblender` MCP servers, modelling for vehicles/tracks/props, or choosing Blender vs procedural generators: [`.agents/skills/carpocalypse2-blender-mcp/SKILL.md`](.agents/skills/carpocalypse2-blender-mcp/SKILL.md).
2. **Drive Blender via Cursor MCP** when those tools are loaded (see [`.cursor/mcp.json`](.cursor/mcp.json)); on headless cloud VMs, use the addon socket / Xvfb path described in that skill when MCP tools are unavailable.
3. **Handoff**: Blender GLB/OBJ/FBX still needs conversion into Carmageddon II meshes (`.DAT` / `.ACT` / `.TXT` / `.WAM`). Put exporters under `scripts/testdata/` once chosen; do not replace the procedural package until a Blender path is proven for one vehicle or track prop.
4. **Never commit** Blender binaries, home-dir installs, or smoke caches from `~/blender` / `~/.config/blender`.

