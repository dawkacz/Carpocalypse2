# Writing physics tests (`src/carma2/tests/physics_tests.c`)

`build32/c2_physics_tests.exe` links the real game library (`c2_common`) and runs the real PHIL
simulation on simple bodies in a world the test builds. It needs no game data, window or renderer,
runs in about a second, and is registered with CTest (`physics_tests`).

```powershell
build32\c2_physics_tests.exe            # all tests
build32\c2_physics_tests.exe bump       # tests whose name contains "bump"
$env:C2_PHYS_TRACE=1; build32\c2_physics_tests.exe bump   # every body, every tick
```

## What the harness already sets up (`main`)

The game normally does these at startup; a test world needs them too:

| Call | Why |
|---|---|
| `BrV1dbBeginWrapper_Float()` + `CreateStainlessClasses()` | BRender + the game's memory classes (`BrMemAllocate`, actors) |
| `InitPhysicsWorkspace(buffer, size)` | the solver's matrix buffers (without it `FUN_004bf490` writes through NULL) |
| `gTrack_actor = BrActorAllocate(BR_ACTOR_NONE, NULL)` | `ResetCarSpecialVolume` looks for water under each new body |
| ground material with an `identifier` | contact code reads `material->identifier[0]` |

## Building blocks

| Helper | Does |
|---|---|
| `ResetWorld(y, ground_on)` | `PHILInit`, clears bodies, optional flat ground at height `y`, gravity on |
| `AddStrip(z0, y0, z1, y1)` | a quad of two world-space triangles across x = -50..50 (ramps, steps) |
| `MarkCoplanarEdges()` | sets `BR_FACEF_COPLANAR_*` flags like BRender: call after adding strips. Without it the internal diagonal of every quad is a real edge and produces bogus edge contacts |
| `AddBox(hx, hy, hz, mass, &pos, &vel, &omega)` | a box body via the game's `MungeBoxObject`, added and woken, gravity factor 1 (`PHILSetObjectProperty(obj, 0, 1.0)`) |
| `Step(ticks)` | `PHILDoPhysics` in 40 ms ticks |
| `Pos(o)`, `Len(&v)`, `Energy(o)` | position (actor matrix), vector length, linear + rotational kinetic energy |
| `ExpectAtMost`, `ExpectNear`, `Fail` | record a failure with the numbers, keep going |

The world's faces come from the `find_faces_in_box` callback `GroundFacesInBox`. It returns only faces
whose triangle overlaps the query box, like the game's `FindFacesInBox`. Returning every face makes
far-away faces act as infinite planes.

## Writing a behaviour test

State ONE physical expectation per assertion, with a bound you can justify. Write the bound from
physics, not from what the code currently does:

```c
/* A box resting on flat ground stays there: no bounce, no creep, no spin. */
static void test_rest_on_ground(void) {
    br_vector3 pos = { { 0.f, .0505f, 0.f } };
    ...
    ExpectAtMost("never rises (max height above start)", max_y - pos.v[1], 0.005);
}
```

Good invariants: energy never grows without a source (`e_max / e_start <= 1.05`); momentum is kept in
collisions; nothing is launched (max height bounded by what the bump could give); spin is bounded
by what the impulse could give (compute it: `|J| * lever / I`). If a bound fails, first check the
bound: a centred hit settled by corner contacts may legitimately spin a little, and a strict "no spin"
was wrong there (the energy test was the right one).

## Writing a differential test (C port vs original asm)

For one function whose C port is unverified (its `matching` score in `reccmp-report/report.json`
only covers the asm of a C2_NAKED function):

1. Extract the asm into a test-only file (the `asm_*.c` files next to the test are examples):
   ```powershell
   cd src\carma2\common
   python ..\..\..\.agents\skills\carpocalypse2-port-verification\scripts\asm_extract.py physics.c RotateObjectFirstOrder --closure --entry RotateObjectFirstOrder=0 -o ..\tests\asm_friction.c
   ```
   Wrap it in `#if defined(_M_IX86)` and add it to `c2_physics_tests` in `src/carma2/platform/CMakeLists.txt`.
2. Generate thousands of random but valid inputs (`RandomBody`, `RandomRotation`, `Rand`, fixed seed).
3. Run the C function and `CALL_ASM_<fn>` on **separate copies of every input they write to**
   (bodies, actors, the contact record). A shared record let the C write `type |= 0x100` before the
   asm read `type`, and made matching code look different.
4. Compare whole structs with `SameFloatBlock` (1e-4 relative: x87 vs SSE rounding) and print the
   first few differing fields with offsets. Map offsets to fields with `offsets.py`. It applies the
   tolerance only to words that look like floats: read as floats, ints and pointers are tiny and would
   pass any tolerance.
5. If the asm calls a callback through a pointer (`call eax`, `call dword ptr [...]`), give the asm
   side a `__fastcall` version of the callback and the C side the normal one.
6. Pass `--exe ../../../CARMA2_HW.EXE` to the extractor. Matching-only symbols the asm reads
   (`gMatchData_*`, `gMatchFloat_*`) are dummy arrays in the native build (often zeros, or the bytes of
   an unrelated string), and some asm reaches tables by raw original address; `--exe` points both at
   copies of the exe's bytes.

Existing: `ray_matches_original` (`CheckSingleFace`), `apply_impulse_matches_original`
(`FUN_004b7960`), `rotate_matches_original` (`RotateObject`), `friction_matches_original`
(`RotateObjectFirstOrder`).

For many small functions at once, use the world bench `asm_physics_leaves` (25 physics.c routines,
regenerated by `sh src/carma2/tests/regen_asm_physics_leaves.sh`): one world of linked objects, one
`PHYS_DIFF` line per routine. `C2_PHYS_TRACE=1` also prints each routine's name, so a crash shows which
one. How to extend it, and how to tell a real difference from rounding: port-verification
`references/asm-benches.md`.

## Reproducing an in-game problem here

Build the smallest world that shows it (a ramp, two boxes, a centre-of-mass offset), then make the test
fail first. Then shadow the functions in the path (see the port-verification skill) with the shadow hooks
compiled into `c2_common`. The physics test exe runs the same hooks, so `C2_CONTACTS=shadow` works here
too. A deterministic failing test turns a "drive around until it happens" bug into minutes of work.
