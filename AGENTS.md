# Carpocalypse2 Agent Guidelines

## Regression Testing Policy (Default Behavior)

Whenever you fix a bug, port a function, or modify game logic, you MUST add or update unit tests to serve as regression tests:

1. **Write a failing test first (when fixing a bug)** or add targeted behavioural/differential tests covering the fixed behaviour and its edge cases.
2. **Place tests in the matching subsystem suite** under `src/carma2/tests/`:
   - `physics_tests.c` (`c2_physics_tests`): PHIL rigid-body simulation, forces, gravity, friction, and differential tests for `physics.c`.
   - `collision_tests.c` (`c2_collision_tests`): raycasts, AABB/sphere/polyhedron/face intersections, bounds, and hull helpers (`finteray.c`, `raycast.c`, `hull.c`, `physics_collision.c`).
   - `damage_tests.c` (`c2_damage_tests`): car crush, dent, detach, flap, and bend differential tests.
   - `car_tests.c` (`c2_car_tests`): car damage units, suspension, bounds, and APO upgrades (`car.c`, `apo.c`).
   - `math_util_tests.c` (`c2_math_util_tests`): fast trig, matrix rotations, string/path/random/actor helpers (`trig.c`, `utility.c`).
   - `gameplay_tests.c` (`c2_gameplay_tests`): smashing, shrapnel fragments, and crush helpers (`smashing.c`, `crush.c`).
   - `element_tests.c` (`c2_element_tests`): other subsystem element tests (or add a new executable registered with `add_test()` in `src/carma2/platform/CMakeLists.txt`).
3. **Keep tests self-contained and portable**: tests must run via `ctest` without game data, a window, or a renderer, and compile cleanly on both 32-bit and 64-bit targets (guard x86-only inline asm differential tests with `#if defined(_M_IX86)`).
4. **Verify before finishing**: build and run `ctest --test-dir <build-dir> --output-on-failure` after your final edit.

## Code Documentation Policy (Default Behavior)

Whenever you add, port, or modify code, you MUST document it clearly:

1. **Functions & Types**: Give each new or significantly modified function, struct, and enum a concise comment/docstring describing its purpose, parameters, return value, and units or coordinate space where relevant.
2. **Explain the *why***: Add inline comments for non-obvious invariants, edge-case guards, hardware/x86-matching quirks, or physics/math assumptions — avoid narrating obvious line-by-line *what*.
3. **Headers & Tests**: Keep public declarations in `.h` files documented with their contract, and briefly state the expected invariant in each unit test.
4. **Preserve existing docs**: Do not remove or alter unrelated existing comments, original function address annotations (`// FUNCTION: CARMA2_HW ...`), or docstrings.

