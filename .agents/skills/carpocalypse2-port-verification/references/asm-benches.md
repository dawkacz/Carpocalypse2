# C-vs-asm benches: verifying naked C bodies

The non-matching builds (build32, build64) compile **only** C: every `C2_NAKED` function's `#else __asm`
body exists for the matching (VC5) build, and its `#ifndef CARPOCALYPSE2_MATCHING` C body is what the
game runs. reccmp scores the asm, so a naked C body is unverified until a bench runs it next to the
original. `scripts/naked_status.py` lists what is covered; leaves (few callees) are the cheapest to do.

## Contents
- Anatomy of a bench
- Writing one, step by step
- When C and asm differ: bug, noise, or a bad test
- Test-expectation traps (the C was right)
- Harness pitfalls

## Anatomy of a bench

Existing ones to copy:
- `test_asm_collision_leaves`, `test_asm_hull` and `test_asm_contact_builders` (collision_tests.c)
- `test_asm_physics_leaves`, `test_asm_physics_batch` and `test_asm_physics_solver` (physics_tests.c)
- `test_asm_fast_trig` (math_util_tests.c)

`PB_DIFF` (physics_tests.c) shows how to add inputs beyond the shared world. A per-routine prepare
step reseeds its own RNG, because `g_rng` is not part of the snapshot, and runs on both sides.

1. **A world struct** holding everything the routines read or write: objects, actors, shapes, joints,
   vectors, matrices, output slots, the return value. Pointers inside it point into it.
2. **`Build*World(seed)`**: a deterministic random but *valid* world (unit normals, finite parent
   chains, bounds with min < max, joint types the routine accepts). Vary structure with seed bits
   (parent present or not, list length, shape list, degenerate geometry now and then).
3. **The diff macro** (`COLL_DIFF` / `PHYS_DIFF` / `HULL_DIFF`): build, snapshot, run the C, keep a
   copy, restore the snapshot **into the same memory**, run the asm, compare word by word. Same memory
   means pointer fields compare exactly. Globals the routine reads are reset before each side, and
   globals it writes are copied into the world after each side (`ResetPhysGlobals` / `CapturePhysGlobals`).
4. **The comparison**: equal words pass; words that look like floats (zero, or exponent 0x20..0x9f) pass
   within 1e-5 absolute + 1e-4 relative; everything else must be identical. Never give integers or
   pointers a float tolerance (bug pattern 16). Print the field name/offset, both values, `ret` and `t`.
5. **One regen script** per bench (`src/carma2/tests/regen_asm_*.sh`) that runs `asm_extract.py` and
   any post-processing `sed`, so the asm file can be rebuilt from source.

## Writing one, step by step

1. `python scripts/naked_status.py <file>.c` and pick 5-15 leaves.
2. Extract: `asm_extract.py <files,comma,separated> FNs... --closure --exe ../../../CARMA2_HW.EXE
   --entry FN=N ... --thunk Callee=N ...` (N = stack dwords after ECX/EDX; the thunk pops them itself
   when the asm is cdecl, see SKILL.md `--entry`; `FAKE_THISCALL` takes ECX,
   a dummy EDX, then stack). Read the "calls to functions not extracted" line:
   - BRender / CRT cdecl functions (`BrMatrix34ApplyV`, `BrMemAllocate`, `qsort`, `_chkstk`): fine.
   - C-only fastcall callees (`Collinear`, `PointSphereCollision`, `PhysicsError`): `--thunk`.
   - `L004xxxxx`: the function's own entry label (recursion): rewritten to `ASM_<fn>` automatically.
   - A callee with its own asm body elsewhere: add its file to the source list or extract it too.
3. Declare the `CALL_ASM_` prototypes in the test (cdecl, ECX/EDX args first; a float result is still
   in st(0), so declare it `float`). Call `ASM_RelocateJumpTables()` once and fail if it is non-zero.
4. Make stdout unbuffered (`setvbuf(stdout, NULL, _IONBF, 0)`) and print each routine's name under a
   trace env var (`C2_TRACE` in collision_tests, `C2_PHYS_TRACE` in physics_tests): a crash otherwise
   eats every line and you cannot tell which routine died.
5. Build build32 and run the bench alone (`c2_<suite>_tests.exe asm_`). Then the full build of both
   trees and `ctest` on both (the x64 build compiles the bench out). On Linux with no MSVC, run
   `scripts/clang32_benches.sh c2_<suite>_tests` instead of build32.
6. Count coverage once: how many worlds each routine actually changes, and the spread of its return
   value. `CB_DIFF` prints "N/3000 worlds changed" under `C2_TRACE`. A routine that matches on every
   seed but never returns 1 (`TestPairOverlap` before its worlds put bodies next to each other) or
   never reaches its special case (`FUN_00425630`, edges touching at t = 1) has verified nothing.
   Build inputs that reach the special case on purpose.

## When C and asm differ: bug, noise, or a bad test

- **Big or structural differences** (a count, an index, a value that is plainly different): a real
  port bug. Read the asm at that store. Found this way: `DRMatrix34Rotate` typo, swapped `radius` /
  `radius_squared`, the hull normals, `gUNK_0058a038`.
- **Tiny differences on a few seeds**: check conditioning before calling it noise. Nudge one input by
  one float ulp and rerun the C: if the output moves as much as the C-vs-asm gap, it is
  ill-conditioned (near-tangent contact, near-singular matrix) and noise; feed better-conditioned
  inputs. If one ulp moves it 100x less than the gap, the C computes at lower precision than the asm:
  find which intermediates the asm keeps on the x87 stack (no `fst`/`fstp` to memory) and make those
  `double` in C, keeping `float` exactly where the asm stores (`FUN_0045e020`, `HullCrossNormalise`).
- **A value sitting on a truncation edge** (a br_angle of 2996.0001, an `(int)` cast): a precision
  difference upstream flips it by one unit. Same fix: match where the asm rounds
  (`InterpolateSingleObject`).
- **Ties in exact arithmetic** (sums of distances on collinear points): rounding decides, and only an
  x87 emulation would match. Exclude that degenerate input in the test with a comment; don't loosen
  the whole comparison. Examples:
  - `CB_DIFF_SKIP` with `CbNearTangentEdges` drops near-tangent edge pairs, where the quadratic's
    discriminant is about 1e-7 of b^2.
  - `FUN_00425630`'s worlds put edge B a set margin off edge A's plane. Exactly touching edges leave
    the normal's final sign flip to a dot product of about 1e-8.
- **x87 precision control.** The original ran with the x87 at 53 bits (the MSVC CRT default). A
  harness on Linux i386 starts at 64 bits and must set 0x27f first, as `clang32_benches.sh` does,
  or the asm's in-register sums differ from the game's.
- **Can't fix cheaply**: keep the C, add a `shortcut:` comment in the port and a documented looser
  tolerance for that routine only (`FUN_0045d920`).
- **Crash or `exit`**: usually the world, not the port. `PhysicsError` calls `exit(code)`, so an exit
  code of 8 is error 8; the original rejects the same input. Give the routine only inputs the game
  gives it (a parent when a parent matrix is passed, no translation joint in `physics_joint1`).

## Test-expectation traps (the C was right)

Tests written from intuition were wrong as often as the code. Check the asm, or reccmp 1.0 for a
non-naked function, before "fixing" a port to satisfy a test.

| Expectation | What the original does |
|---|---|
| `BR_ANGLE_DEG(90)` is 90 degrees | it is d*182 = 16380, which the fast trig truncates to 89; use 65536*d/360 |
| fast trig is exact | 1-degree tables; `FastFloatArcSin` is a binary search to 1 degree |
| collision normals point outward | polyhedron/box normals point inward (`n.p + d >= 0` inside) |
| `DRstrlwr` lower-cases | it upper-cases (0x5158d0 calls `toupper`) |
| both `PickBoundsTestRay` copies take the same ray | the raycast.c one wants the direction negated |
| `CastRayDownThruFaces` finds any face below | it casts a unit-length ray (plus one retry raised by the offset) |
| `PointSphereCollision` reports a point inside the sphere | only a point in the shell r < d < r + 0.002 |
| a two-sided face hit from below gives the geometric t | t clamps to 1 (start distance not flipped) |
| `PHILGetObjectProperty` works while PHIL runs | it returns 0 whenever `gPHIL_enabled` |

These are recorded as original quirks in `bug-patterns.md` too.

## Harness pitfalls

- **Original addresses in the asm.** Always pass `--exe`, or `--orig-from-benches 'src/carma2/tests/asm_*.c'`
  when the exe is not at hand. Raw immediates, `_emit` operands and `gMatch*` symbols then point at
  copies of the exe's bytes. A native global the original placed
  inside a table (`gTrig_006617d0` = sine table + 270 entries) still needs a `sed` in the regen script.
- **Instruction lengths.** The extractor now emits VC5's 4-byte `mov [esp], reg` and 3-byte padding
  `lea`; any other length change shifts jump tables. `ASM_RelocateJumpTables()` != 0 means the layout
  drifted: diff the bytes of the extracted function against the exe with capstone to find where.
- **Structs with a flexible array** (`tPhysics_joint`) cannot be world members: back them with a
  `float raw[...]` buffer and cast.
- **`do { } while (0)` macros** (`BrVector3Sub`, `BrVector3Normalise`) cannot sit in a comma
  expression inside a diff-macro argument: precompute in the world builder instead.
- **Globals the game sets at startup** (`gDir_separator`, `gNon_track_actor`, `gTrack_actor`) are
  NULL in tests: set them in the test.
- **Original over-reads.** `ConvexHull3D` copies all 300 scratch points: give the world buffers the
  original's sizes.
- **Callbacks** handed to `qsort` or an enumerator are cdecl both ways: keep the native one. The game's own
  fastcall callbacks (`PFForEveryFile`'s action routine) are called with the path in ecx: give the asm a
  naked adapter that pushes ecx/edx and calls the cdecl recorder (`RecordFileAsm` in `loading_tests.c`).
- **Globals laid out back to back.** Loops bounded by the next global (`cmp eax, offset
  gDisableTiffConversionStackPos`, `cmp esi, offset gINT_00691b34`) run off a native global. Point the asm
  at a test struct with the original layout (`gAsmPackLayout`), or rewrite the bound as `table+size`.
- **Inlined MSVC CRT macros.** VC5 inlines `feof` (`FILE->_flag & 0x10`) and `isalnum` (`__mb_cur_max`,
  `_pctype`). They read CRT internals that no other CRT has: map the data with `--raw` and replace the FILE
  access with a call (`AsmFeof`, see `regen_asm_loading_leaves.sh`), or the asm loops or misclassifies.
- **Existing coverage outside the benches**: `FUN_004c3b60` / `FUN_004bf490` were checked with
  recorded in-game inputs (0/5000 different). `FUN_004c4850` / `FUN_004c4f40` were too, and they now
  have a bench (`asm_physics_solver`).
- **Valid state, not just valid values.** Some routines walk structures that only make sense whole.
  `FUN_004bddd0` walks rings through `field183_0x1d8`, so every object sharing a non-zero mark must
  sit in one ring. Random pointers there crash the C and the asm alike.
- **NULLs the original never checks.** A crash inside the extracted asm on some seed is often the
  original dereferencing something the game never passes as NULL (`face->material` in
  `FUN_00423320`, `pObject2` in `FUN_004bddd0`). Confirm it in the asm, keep those inputs non-NULL,
  and note the quirk.
