---
name: carpocalypse2-port-verification
description: >-
  Port and verify Carpocalypse2 C code against the original x86 asm (the
  CARPOCALYPSE2_MATCHING __asm blocks). Use whenever porting a
  NOT_IMPLEMENTED / asm-only function to C, reviewing a port, chasing a bug
  that leads into ported code, comparing asm vs C outputs (differential test,
  in-game shadow hook), checking struct field offsets or 32/64-bit layout,
  mapping jump tables, or looking up the catalogue of port bug patterns.
---

# Carpocalypse2 Port Verification

Related skills: `carpocalypse2-gameplay-diagnostics` (finding *which* function misbehaves from a gameplay symptom), `carpocalypse2-runtime-debugging` (crashes, hangs, `listing.py` / `map_lookup.py`).

Use these scripts when porting functions from `#else __asm { ... }` blocks (`CARPOCALYPSE2_MATCHING`) to C, or when verifying struct layouts and field offsets.

## Extracting Original Assembly

[asm_extract.py](./scripts/asm_extract.py) extracts `#else __asm { ... }` blocks from a C source file into a compilable `.c` file where each function becomes `__declspec(naked) void ASM_<name>(void)` and calls between extracted functions are renamed to `ASM_*`.

- **Harness mode (default):** Declares touched data symbols as `extern char g...[]` to link against native-build globals (`c2_common.lib`). Calls to non-extracted functions are reported; extract them too or ensure they take no register arguments. Matching-only symbols (e.g., `gTooManyLoopsText`, `gMatchData_*`) must be defined in your driver.
  ```powershell
  python .agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py src\carma2\common\physics.c FUN_004c3b60 FUN_004c4850 -o asm_solver.c
  ```
- **Listing mode (`--mode listing`):** Declares everything referenced so nothing needs to link. Compile with `/FAc` (or use `listing.py --plain`) to get exact byte offsets for jump-table targets or raw `_emit 0xe8` calls (`original address = function address + listing offset`).
  ```powershell
  python .agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py src\carma2\common\network.c ReceivedMessage --mode listing -o rm_listing.c
  python .agents/skills/carpocalypse2-runtime-debugging/scripts/listing.py . rm_listing.c ASM_ReceivedMessage 0x2c4 --plain
  ```

- **`--exe CARMA2_HW.EXE` (needs pefile + capstone):** the asm reaches some data by its *original* absolute address: raw numbers (`mov eax, 0x661938`), operands hidden in `_emit` runs (`dc 0d 18 b2 58 00` = `fmul qword ptr [0x58b218]`), and matching-only `gMatch*_ADDR` symbols, which are dummy arrays in the native build. Without `--exe` the harness silently reads garbage or zeros there. With it, each such address becomes `ORIG_<addr> + 0x800`, the middle of a +/-2 KB copy of the exe's bytes, so tables reached through an interior pointer (`[eax*4 + 0x6610c8]` = sine table - 180 entries) index correctly in both directions. Copies are fine for constants and tables only; a *native* global that the original placed inside a table (e.g. `gTrig_006617d0`) still needs a `sed` to the copy, as in `src/carma2/tests/regen_asm_trig.sh`.

## Checking constants against the exe

`python .agents/skills/carpocalypse2-port-verification/scripts/check_constants.py` compares every `// GLOBAL` float/double constant with the exe's bytes. reccmp's function scores never see a wrong constant, and the asm in a differential test links the same native symbol, so both sides would be wrong together. It found `gUNK_0058a038 = -0.002f` (original -0.005). Run it after adding constants.

## Bulk C-vs-asm benches (verified naked functions)

A naked function's C body is what the native game runs, but reccmp scores only its asm. These benches run the C next to the extracted asm on thousands of random valid inputs (one "world" struct, snapshot, C, restore into the same memory, asm, compare word by word with float slack only for float-looking words):

| Bench | Regenerate | Functions |
|---|---|---|
| `math_util_tests asm_*` | `sh src/carma2/tests/regen_asm_trig.sh` | all 20 naked trig.c functions (fast trig, DRMatrix rotations) |
| `collision_tests asm_collision_leaves` | `sh src/carma2/tests/regen_asm_collision.sh` | 18 leaf collision routines of finteray.c / raycast.c |
| `physics_tests asm_physics_leaves` | `sh src/carma2/tests/regen_asm_physics_leaves.sh` | 25 physics.c routines (+ `DRVector3Diminish`): torque/brake, bounds update and merge, levelling, interpolation, regrouping, joint translation/friction/classification, 3x3 inverse, joint axes, solver velocity terms, RQ decomposition + back-substitution, tree flatten/walks, drag, `PHILGetObjectProperty` |
| `collision_tests asm_hull` | `sh src/carma2/tests/regen_asm_hull.sh` | convex-hull builders: `ConvexHull3D` (+ tetrahedron, add-point, plane builder), vertex reduction `FUN_00422030`, model to hull `FUN_00422400`, budgeted hull `FUN_004222c0` |
| `damage_tests`, `physics_tests` | see gameplay-diagnostics references | car damage, solver pieces |

Found so far: the hull builders took plane normals from a float cross product, which cancels for nearly parallel edges and fell back to (1,0,0) where the original (80-bit) still found the plane, so car/object collision hulls kept different points (`HullCrossNormalise` in physics.c); `tPhysics_object` had `radius` / `radius_squared` swapped (0x13c is the radius, 0x140 its square; `UpdateCollisionObject` wrote them crossed, so pedestrians avoided objects using r instead of r^2); `DRMatrix34Rotate` used `s*x` for `m[0][1]` (skewed every arbitrary-axis rotation); `FUN_0045e020` rounded x87-register intermediates to float (contact normals off ~1e-4). `FUN_0045d920` keeps a documented ~1e-4 residual (looser tolerance in the bench). When a test disagrees with the C, check the asm before "fixing" the C: several test expectations written from intuition were wrong (inward plane normals, `DRstrlwr` upper-cases, 1-degree trig tables).

Layout: VC5 encoded `[esp]` as `[esp + 0]` (disp8). `asm_extract.py` emits those bytes for `mov [esp], reg` / `mov reg, [esp]` and for padding `lea`s, otherwise a function with a jump table comes out shorter and `ASM_RelocateJumpTables()` returns non-zero (the physics bench fails on that). Precision: where a C port rounds an intermediate to float that the asm keeps on the x87 stack, values on a truncation edge (a `br_angle`, an int cast) can flip; compute it in double like the asm (`InterpolateSingleObject` |omega|).

To add a batch: pick leaf functions (few callees), extract with `--closure --exe`, bridge C-only fastcall callees with `--thunk NAME=N`, declare `CALL_ASM_` prototypes (a float return is still in st(0)), build the world, add `COLL_DIFF`-style comparisons.

## Functions with no `__asm` block (port-written stubs)

reccmp marks some functions `"stub": true` with a low score (e.g. `DoPullActorFromWorld` 0x41ff20 was
0.16): the C is a stand-in and there is no original code in the source. Disassemble the original exe and
lift it to C with `carpocalypse2-capstone-lift` (`capstone_disasm.py`). A call target's name can be wrong
(0x5334a0 is labelled `BrMatrix34Multiply` but is `BrMatrix34ApplyP`), so look the address up in the source.

## Checking Struct Sizes and Offsets

`C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET` is a no-op outside the matching build, so a wrong field name compiles silently. Use [offsets.py](./scripts/offsets.py) to compile a small MSVC probe against `carpocalypse2_types.h` and print exact hex offsets and sizes.

- Check 32-bit layout (default, uses VS 2019 `vcvars32.bat`):
  ```powershell
  python .agents/skills/carpocalypse2-port-verification/scripts/offsets.py tRace_list_spec.count_opponents tRace_list_spec.group sizeof:tRace_list_spec
  ```
- Check 64-bit layout (`--x64`, or specify `--vcvars <path>`):
  ```powershell
  python .agents/skills/carpocalypse2-port-verification/scripts/offsets.py "tPhysics_object.transform_matrix" "tCar_spec.car_crush_spec" --x64
  ```
- What is already ported to named fields, and the raw x86 offsets still left in C, is [references/x64-remaining.md](references/x64-remaining.md). Read it before "fixing" a 64-bit-only crash by adding a second code path.
- Nested fields (`a.b.c`) are supported. Array element indexing (`[i]`) is not constant in MSVC `offsetof`, so take the array's offset and add `i * element_size` manually.

## Porting checklist

1. Read the asm before you write the C. Note every jump condition (signed or unsigned), loop bound, struct offset and register argument.
2. Write the C. Check each offset you used with `offsets.py`, and check each call's real prototype. Never cast a function to a shorter prototype.
3. Compare the port against [references/bug-patterns.md](references/bug-patterns.md). It lists the bug classes that broke this port at runtime. Grep the whole tree for the same pattern, and run `scripts/scalar_triples.py` on the file.
4. For math-heavy or branchy code (physics, solvers, compression), run a differential test (below) before trusting it in game.

## Differential test: original asm vs C port

The original exe is missing, but the matching `__asm` blocks are the original code. Run both on the same inputs and compare outputs bit for bit:

1. **Record real inputs.** Add a temporary env-gated dump to the C function, e.g. `C2_DUMP_LCP=path`, that writes its inputs (arguments plus the globals it reads) to a file for the first N calls. Have the user play a race. Don't use random inputs: the original code assumes valid game state and crashes on random data.
2. **Build a harness.** `asm_extract.py <file> <fn> [callees...] -o asm_fn.c` gives `ASM_<fn>`. Write a small driver that loads each recorded input, runs `ASM_<fn>` and the C `<fn>` on copies, and `memcmp`s the outputs (print the first differing field). Link it against `build32`'s libs. Define any matching-only globals the link reports missing.
3. **Read the result.** 0/N different means the port matches. If some differ, print the first differing call's inputs, and step through the asm listing (`--mode listing`) next to the C.
4. **Or shadow it in game.** In the C function, save the inputs, run `ASM_<fn>` on a copy, compare, and log mismatches under an env var. This tests the inputs that real play produces. Remove it afterwards.

Results so far: `FUN_004c3b60`, 0/5000 recorded calls different (offline); `FUN_004bf490`, 0/5000 different (in-game shadow).

Calling the asm from native code: the harness asm takes its arguments the way the original did (ECX/EDX for fastcall). Call it from a small `__declspec(naked)` thunk, or inline `__asm` that loads the registers, then calls `ASM_<fn>`.

## Differential tests in the physics test suite

The cheapest differential test for a single physics function lives in `src/carma2/tests/physics_tests.c`: random valid inputs, the C port vs `CALL_ASM_<fn>` on separate copies, whole structs compared (`*_matches_original`). How to write one, and the pitfalls (shared input records, callbacks through pointers, matching-only constants), is in `carpocalypse2-gameplay-diagnostics/references/physics-tests.md`.

## Shadowing a function in place (C vs original asm, live)

[references/example_contact_shadow.c](references/example_contact_shadow.c) is a complete example, with its generator command in `example_contact_shadow.regen.sh`. It was temporary code in `src/carma2/common`, removed once everything matched. Copy it back the same way when you need it. (The matching in-game energy detector is in `carpocalypse2-gameplay-diagnostics/references/example_launch_probe.c`.) A one-line hook at the top of a C body, `CONTACT_SHADOW(ContactShadow_X(args..., &shadow_result_))`, does five things: snapshot the memory the function writes, run C, restore, run `CALL_ASM_X`, and log any differences, then keep the C result. Nested hooks pin a difference to the innermost function. The generator needs these flags:

- `--closure`: pulls every callee that has an asm body.
- `--thunk NAME=N`: a fastcall→cdecl bridge for C-only callees, where N is the number of stack dwords. The generator verifies push counts at the call sites (see the docstring).
- `--entry NAME=N`: a cdecl `CALL_ASM_NAME(...)` for calling the asm from C.
- `--raw 0xADDR=NAME`: maps a raw original data address (one with no `// GLOBAL` marker) to a symbol you define.
- Handled automatically: jump tables (relocated copies; `ASM_RelocateJumpTables()` returns non-zero if the layout drifted), the original's 3-byte `lea r, [r+0]` padding, raw global addresses with a `// GLOBAL: CARMA2_HW` marker, and recursive `call L<own address>`.

Putting it back: the example's `contact_shadow.h` is not saved. It is the seven `ContactShadow_*`
prototypes (as in the `.c`) plus `#define CONTACT_SHADOW(call) do { int shadow_result_; if (call) { return shadow_result_; } } while (0)`,
placed as the first statement of each hooked C body. Camera collision (`CollideCamera2`) calls the
same track functions with small stack buffers, and the shadow's fixed 0x28-contact snapshot overwrites
them and crashes: restrict `Begin` to what you are chasing (for object-vs-object, only while inside
`ContactShadow_00425ca0`). Its mode comes from `C2_CONTACTS`; a launch that loses the environment
silently runs without the shadow, so check that the log's date is new.

Watch for C-only callees shared by both sides (anything passed to `--thunk`), and for `call eax` callbacks, which are cdecl in native code. A shared callee is not covered by the comparison. Test it on its own, as `ray_matches_original` does for `CheckSingleFace`.

## Mapping jump tables and raw calls

Matching asm often has `jmp dword ptr [eax*4 + table]` or `_emit 0xe8` calls with hard-coded targets. Run `asm_extract.py --mode listing`, then `listing.py --plain` on the result. The listing offset plus the function's original address gives the original address of each case label, so you can map each case to its target.
