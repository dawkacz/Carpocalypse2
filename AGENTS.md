# Carpocalypse2 Agent Guidelines

## Regression Testing Policy (Default Behavior)

Whenever you fix a bug, port a function, or modify game logic, you MUST add or update unit tests to serve as regression tests:

1. **Write a failing test first (when fixing a bug)** or add targeted behavioural/differential tests covering the fixed behaviour and its edge cases.
2. **Place tests in the matching subsystem suite** under `src/carma2/tests/` (one `<name>_tests.c` → `c2_<name>_tests` per subsystem; `src/carma2/tests/README.md` has the details):
   - `physics_tests.c`: PHIL rigid-body simulation, forces, gravity, friction, and differential tests for `physics.c`.
   - `collision_tests.c`: raycasts, AABB/sphere/polyhedron/face intersections, bounds, and hull helpers (`finteray.c`, `raycast.c`, `hull.c`, `physics_collision.c`).
   - `damage_tests.c`: car crush, dent, detach, flap, and bend differential and portable tests (`crush.c`, `crush1.c`, `flap.c`).
   - `car_tests.c`: car damage units, suspension, bounds, skids, and APO upgrades (`car.c`, `apo.c`).
   - `ai_tests.c`: opponent pursuit/respawn/routes, drone paths, cops, and navigation arithmetic (`opponent.c`, `oppoproc.c`, `drone.c`).
   - `pedestrn_tests.c`: pedestrian bones, movement, tables, and callbacks (`pedestrn.c`).
   - `powerup_spark_tests.c`: powerups, repulse links, sparks, flames, smoke, and splashes (`powerups.c`, `powerup.c`, `spark.c`).
   - `smash_tests.c`: smash targets, glass, repair animations, and collectibles (`smashing.c`, `smash.c`).
   - `world_fx_tests.c`: world/actor helpers, oil, depth/sky, explosions, skid marks, lighting, graphics, frame timing, and the automated-run frame budget (`world*.c`, `oil.c`, `depth.c`, `explosions.c`, `skidmark.c`, `lighting.c`, `graphics.c`, `mainloop.c`, `checkrun.c`).
   - `net_tests.c`: network message layouts, guaranteed messages, scores, and player bookkeeping (`network.c`, `netgame.c`, `win95net.c`).
   - `replay_tests.c`: action-replay pipe chunks, sessions, and replay workers (`piping.c`, `replay*.c`).
   - `controls_tests.c`: controls, key polling, and joystick helpers (`controls.c`, `input.c`, `joystick.c`).
   - `hud_tests.c`: headups, cockpit hands, fonts, graf data, 2D pixelmap copies/fades, shadow clip planes, and frame timers (`displays.c`, `font.c`, `grafdata.c`, `graphics.c`/`graphics2.c` 2D leaves, `timer.c`).
   - `frontend_tests.c`: front-end menu specs, links between menus, and menu handler helpers (`interface-*.c`, `frontend_*.c`).
   - `s3_tests.c`: S3 audio engine and sound dispatch (`s3/src/*.c`, `sound.c`).
   - `math_util_tests.c`: fast trig, matrix rotations, BRender math, and string/path/random helpers (`trig.c`, `utility.c`, BRender core math).
   - `brender_v1db_tests.c`: BRender scene graph, mesh prep, order tables, pixelmap clipping/memops, datafile chunk sizes, and fw/std leaves (`brender/core/v1db`, `brender/core/pixelmap`, `brender/core/fw`, `brender/core/std`).
   - `layout_tests.c`: cross-module struct layout and callback-signature (ABI) checks; a check that belongs to one subsystem goes in that subsystem's suite.
   - `loading_tests.c`: pack files and VFS streams, text-line readers, file encoding, save records, and gzip skipping (`packfile.c`, `loading.c`, `loading1.c`, `loadsave.c`, `loadtif_zlib.c`, `drfile.c`, `options.c`).
   Write tests with the shared `test_harness.h` (`C2_TEST`, `Expect*`, `C2_RUN_TESTS`). A new subsystem gets its own suite: one `c2_add_test_suite(<name>)` line in `src/carma2/platform/CMakeLists.txt`.
3. **Keep tests self-contained and portable**: tests must run via `ctest` without game data, a window, or a renderer, and compile cleanly on both 32-bit and 64-bit targets (guard x86-only inline asm differential tests with `#if defined(_M_IX86)`).
4. **Verify before finishing**: build the `c2_all_tests` target and run `ctest --test-dir <build-dir> --output-on-failure` after your final edit.

## Original Game Data Compatibility (Must Have)

The port MUST keep running on the original retail game data. Synthetic test data (`scripts/testdata`) exists to test the engine without it, never to redefine what the engine accepts:

1. **The engine follows the original game, never the synthetic data.** Do not change a loader, parser or file-format handling to make synthetic data work; change the generator to produce what the original data has. Engine changes must be justified by the original's behaviour (`// FUNCTION: CARMA2_HW` code and its `__asm`).
2. **Synthetic data uses only original formats.** `testdata_formats` (CTest) parses every generated file and, once `scripts/compat/original_fingerprint.json` exists, fails on any format or feature the original data never uses. Never edit that fingerprint by hand to make the comparison pass; it is regenerated from the original data only.
3. **Check against the original data when you can.** Before pushing changes to loading, file formats, BRender, the front end or race start-up, run `scripts/compat/check_original_data.py` (or `C2_ORIGINAL_DATA=<game folder> ctest -R original_data`) where the original data is available, and say in the commit or PR whether it was run. `scripts/compat/README.md` has the details.

## Code Documentation Policy (Default Behavior)

Whenever you add, port, or modify code, you MUST document it clearly:

1. **Functions & Types**: Give each new or significantly modified function, struct, and enum a concise comment/docstring describing its purpose, parameters, return value, and units or coordinate space where relevant.
2. **Explain the *why***: Add inline comments for non-obvious invariants, edge-case guards, hardware/x86-matching quirks, or physics/math assumptions — avoid narrating obvious line-by-line *what*.
3. **Headers & Tests**: Keep public declarations in `.h` files documented with their contract, and briefly state the expected invariant in each unit test.
4. **Preserve existing docs**: Do not remove or alter unrelated existing comments, original function address annotations (`// FUNCTION: CARMA2_HW ...`), or docstrings.

