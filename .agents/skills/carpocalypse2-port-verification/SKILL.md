---
name: carpocalypse2-port-verification
description: >-
  Port and verify Carpocalypse2 C code against the original x86 asm (the
  CARPOCALYPSE2_MATCHING __asm blocks and the original CARMA2_HW.EXE). Use
  whenever porting a NOT_IMPLEMENTED / asm-only function to C, verifying the
  C bodies of naked (C2_NAKED) functions or "getting the game to run on C
  only", writing or extending a C-vs-asm bench, reviewing a port, chasing a
  bug that leads into ported code, comparing asm vs C outputs (differential
  test, in-game shadow hook), checking constants or struct field offsets or
  32/64-bit layout, mapping jump tables, or looking up the catalogue of port
  bug patterns and the original's quirks.
---

# Carpocalypse2 Port Verification

Related skills: `carpocalypse2-gameplay-diagnostics` (finding *which* function misbehaves from a gameplay symptom), `carpocalypse2-runtime-debugging` (crashes, hangs, `listing.py` / `map_lookup.py`).

Use these scripts when porting functions from their original assembly to C, or when verifying struct layouts and field offsets. The assembly of a function is in `src/original/asm/<source without .c>/<address>_<name>.c`, included by the C file under `#ifdef C2_USE_ASM`; a few functions still have it in an `#else __asm { ... }` block next to the C (`KEEP` in `scripts/extract_asm.py` says why).

**Where the port stands.** build32 and build64 already compile only C (the asm bodies exist for the
matching build). What is left: the C bodies of ~1000 naked functions that nothing has compared with
the original yet (`python .agents/skills/carpocalypse2-port-verification/scripts/naked_status.py`), a
few unreachable `NOT_IMPLEMENTED()` sites, and data that only the exe has. The original
`CARMA2_HW.EXE` sits untracked in the repo root: never commit it.

## Extracting Original Assembly

[asm_extract.py](./scripts/asm_extract.py) extracts the original assembly of functions into a compilable `.c` file. Name the C source file: it finds the assembly either way. The result is a file where each function becomes `__declspec(naked) void ASM_<name>(void)` and calls between extracted functions are renamed to `ASM_*`.

- **Harness mode (default):** Declares touched data symbols as `extern char g...[]` to link against native-build globals (`c2_common.lib`). Calls to non-extracted functions are reported; extract them too or ensure they take no register arguments. Matching-only symbols (e.g., `gTooManyLoopsText`, `gMatchData_*`) must be defined in your driver.
  ```powershell
  python .agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py src\original\game\physics.c FUN_004c3b60 FUN_004c4850 -o asm_solver.c
  ```
- **Listing mode (`--mode listing`):** Declares everything referenced so nothing needs to link. Compile with `/FAc` (or use `listing.py --plain`) to get exact byte offsets for jump-table targets or raw `_emit 0xe8` calls (`original address = function address + listing offset`).
  ```powershell
  python .agents/skills/carpocalypse2-port-verification/scripts/asm_extract.py src\original\game\network.c ReceivedMessage --mode listing -o rm_listing.c
  python .agents/skills/carpocalypse2-runtime-debugging/scripts/listing.py . rm_listing.c ASM_ReceivedMessage 0x2c4 --plain
  ```

- **`--exe CARMA2_HW.EXE` (needs pefile + capstone):** the asm reaches some data by its *original* absolute address: raw numbers (`mov eax, 0x661938`), operands hidden in `_emit` runs (`dc 0d 18 b2 58 00` = `fmul qword ptr [0x58b218]`), and matching-only `gMatch*_ADDR` symbols, which are dummy arrays in the native build. Without `--exe` the harness silently reads garbage or zeros there. With it, each such address becomes `ORIG_<addr> + 0x800`, the middle of a +/-2 KB copy of the exe's bytes, so tables reached through an interior pointer (`[eax*4 + 0x6610c8]` = sine table - 180 entries) index correctly in both directions. Copies are fine for constants and tables only; a *native* global that the original placed inside a table (e.g. `gTrig_006617d0`) still needs a `sed` to the copy, as in `tests/regen_asm_trig.sh`.
- **`--orig-from-benches 'tests/asm_*.c'` (no exe needed):** takes the `ORIG_` byte copies from the committed benches instead of the exe. Every window there is a verbatim slice of the exe, so the output is the same, provided each address lies in some harvested window. Any address that doesn't (in 0x580000..0x800000) aborts the run and is listed, and nothing is written. The bytes of every `gMatch*_<addr>` array in `src/original/game/matching_globals.c` (`--orig-globals FILE` to override) are used too. Two harvested files that disagree abort the run naming both; exclude the bad one with `--orig-exclude GLOB` (repeatable; `asm_pedestrn.c` holds zero bytes that contradict the other benches, so the Wave 4 F script excludes it). A register-indexed read into a gMatch table (`[esi + gMatchData_X]`) prints a warning, because the harvest knows only that array's declared bytes and reads zeros beyond them: use `--exe`, or `--raw 0xX=NativeTable` to point the asm at a full native table (this makes the bench blind to errors in that table beyond what is harvested; `regen_asm_wave4_f.sh` does it for the Euler `OrderAxes` and says so). `regen_asm_collision.sh` and `regen_asm_physics_leaves.sh` use the exe when it is in the repo root and harvest otherwise. Quote the glob, and `set -f` in shell scripts.

## Checking constants against the exe

`python .agents/skills/carpocalypse2-port-verification/scripts/check_constants.py` compares every `// GLOBAL` float/double constant with the exe's bytes. reccmp's function scores never see a wrong constant, and the asm in a differential test links the same native symbol, so both sides would be wrong together. It found `gUNK_0058a038 = -0.002f` (original -0.005). Run it after adding constants.

## Bulk C-vs-asm benches (verifying naked C bodies)

A naked function's C body is what the game runs, but reccmp scores only its asm. The benches run the C
next to the extracted asm on thousands of random valid "worlds" (snapshot, C, restore into the same
memory, asm, compare word by word). **How to write one, how to tell a bug from rounding noise from a
wrong test, and the harness pitfalls are in [references/asm-benches.md](references/asm-benches.md):
read it before adding a batch.**

| Bench | Regenerate | Functions |
|---|---|---|
| `math_util_tests asm_*` | `sh tests/regen_asm_trig.sh` | all 20 naked trig.c functions (fast trig, DRMatrix rotations) |
| `collision_tests asm_collision_leaves` | `sh tests/regen_asm_collision.sh` | 18 leaf collision routines of finteray.c / raycast.c |
| `collision_tests asm_contact_builders` | same script | 11 contact builders: `FUN_00422fe0` (contact insert/merge), face-list ray casts `FUN_004226d0` / `FUN_004227a0` / `FUN_0041e3f0`, `FillInBounds`, placement culling `FUN_00423320`, edge/face contacts `FUN_004236a0` / `FUN_00423ed0`, sphere sweep `FUN_00423ce0`, edge-edge `FUN_00424990` / `FUN_00425630` |
| `collision_tests asm_hull` | `sh tests/regen_asm_hull.sh` | convex-hull builders: `ConvexHull3D` (+ tetrahedron, add-point, plane builder), vertex reduction `FUN_00422030`, model to hull `FUN_00422400`, budgeted hull `FUN_004222c0` |
| `physics_tests asm_physics_leaves` | `sh tests/regen_asm_physics_leaves.sh` | 25 physics.c routines (+ `DRVector3Diminish`): torque/brake, bounds update and merge, levelling, interpolation, regrouping, joint translation/friction/classification, 3x3 inverse, joint axes, solver velocity terms, RQ decomposition + back-substitution, tree flatten/walks, drag, `PHILGetObjectProperty` |
| `physics_tests asm_physics_batch` | same script | contact correction factors `FUN_004c0430`, `CullPlacementFaces`, `TestPairOverlap`, group marks `FUN_004bddd0`, joint frames `FUN_004b73a0`, the scratch allocator (`Get`/`IncreasePhysicsScratchPointer`) |
| `physics_tests asm_physics_solver` | same script | the joint solver's row updates `FUN_004c4850`, `FUN_004c4f40`, `FUN_004c5220` (100-wide systems, 1500 seeds) |
| `loading_tests asm_*` | `sh tests/regen_asm_loading_leaves.sh` | 25 loading leaves: the pack-file VFS (`InitPackFiles`, `OpenPackFile`, `PFfopen`, `PFfgetc`/`fgets`/`ungetc`/`fread`/`ftell`/`fseek`/`rewind`/`feof`, `PFForEveryFile(2)`, `PackFileRevertTiffLoading`), `DRfgetpos`/`DRclearerr`/`DRfgetc2`/`DRfsetpos`, `GetFiveScalars`, `ReadF32`, `GetALineWithNoPossibleService`, `EncodeFile`, `MakeSavedGame`, `ZlibFsAdvance`, `FUN_004b4070`. The asm runs on `gAsmPackLayout` (the original's back-to-back pack tables), and PFfeof's inlined VC5 `feof` macro is redirected to `feof` |
| `damage_tests`, `physics_tests` | see gameplay-diagnostics references | car damage, solver pieces |
| `hud_tests asm_*`, `controls_tests asm_*` | `sh tests/regen_asm_hud_leaves.sh` | 18 displays/font/grafdata/graphics/graphics2/timer leaves (opponent status, headups, cockpit hands, clever text width, 2D pixelmap copies, faded palette, shadow clip plane, rotated map copies, frame timers) and 4 input/joystick leaves (key polling, edge-triggered keys, headup text lists) |

**No Windows / MSVC at hand?** `sh .agents/skills/carpocalypse2-port-verification/scripts/clang32_benches.sh [targets]`
builds and runs the x86 benches on Linux with `clang -m32 -fasm-blocks` (MSVC-style inline asm). It
needs gcc-multilib and an i386 SDL3 (see the script header). It rewrites a scratch copy of the
`asm_*.c` for clang's MS-asm dialect, supplies `_ftol` / `_chkstk` / `_CIsqrt`, and sets the x87 to the
53-bit precision the MSVC CRT starts with. Without that last step, sign tests on near-zero sums differ.
`asm_damage.c` crashes clang 18, so `c2_damage_tests` is not among the default targets. CI never runs
the x86 benches. Run them locally (build32 or this script) after touching a benched function.

Real port bugs these found (details in `references/bug-patterns.md` 18-22): hull plane normals from a
float cross product (car/object collision hulls kept different points), `tPhysics_object`
`radius` / `radius_squared` swapped (pedestrian avoidance distance), a `DRMatrix34Rotate` typo, a wrong
constant (`gUNK_0058a038`), x87-precision losses in `FUN_0045e020`, `InterpolateSingleObject` and
`FUN_00422030`. Patterns 23-25 add three more: `FUN_004236a0`'s contact normal was taken into the
actor's frame instead of `transform_matrix`, and when the reverse hit won it named the reverse face
instead of the forward one; `CullPlacementFaces` had an approximate C body that culled all flat
ground. About as many *test* expectations were wrong as code: check the asm first.

## Functions with no `__asm` block (port-written stubs)

reccmp marks some functions `"stub": true` with a low score (e.g. `DoPullActorFromWorld` 0x41ff20 was
0.16): the C is a stand-in and there is no original code in the source. Disassemble the original exe and
lift it to C with `carpocalypse2-capstone-lift` (`capstone_disasm.py`). A call target's name can be wrong
(0x5334a0 is labelled `BrMatrix34Multiply` but is `BrMatrix34ApplyP`), so look the address up in the source.

## Checking Struct Sizes and Offsets

The checks in the source (`C2_HOOK_BUG_ON`, `C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET`, and `..._NESTED_OFFSET` for a member of a member; see `c2_hooks.h`) are empty in a 64-bit build. The exact build compiles most of them, a 32-bit gcc or clang build (`-m32`, as the "CI Linux i386 tests" job) all of them. To look an offset up, use [offsets.py](./scripts/offsets.py) to compile a small MSVC probe against `carpocalypse2_types.h` and print exact hex offsets and sizes.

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

The matching `__asm` blocks are the original code (and the original exe is in the repo root for data and for anything the source lacks). Run both on the same inputs and compare outputs bit for bit. For leaf routines, random valid inputs in a bench (above) are quicker; record real inputs when the function needs whole game state:

1. **Record real inputs.** Add a temporary env-gated dump to the C function, e.g. `C2_DUMP_LCP=path`, that writes its inputs (arguments plus the globals it reads) to a file for the first N calls. Have the user play a race. Purely random inputs crash code that assumes valid game state; random but *valid* worlds (the benches) are fine.
2. **Build a harness.** `asm_extract.py <file> <fn> [callees...] -o asm_fn.c` gives `ASM_<fn>`. Write a small driver that loads each recorded input, runs `ASM_<fn>` and the C `<fn>` on copies, and `memcmp`s the outputs (print the first differing field). Link it against `build32`'s libs. Define any matching-only globals the link reports missing.
3. **Read the result.** 0/N different means the port matches. If some differ, print the first differing call's inputs, and step through the asm listing (`--mode listing`) next to the C.
4. **Or shadow it in game.** In the C function, save the inputs, run `ASM_<fn>` on a copy, compare, and log mismatches under an env var. This tests the inputs that real play produces. Remove it afterwards.

Results so far: `FUN_004c3b60`, 0/5000 recorded calls different (offline); `FUN_004bf490`, 0/5000 different (in-game shadow).

Calling the asm from native code: the harness asm takes its arguments the way the original did (ECX/EDX for fastcall). Call it from a small `__declspec(naked)` thunk, or inline `__asm` that loads the registers, then calls `ASM_<fn>`.

## Differential tests in the physics test suite

The cheapest differential test for a single physics function lives in `tests/physics_tests.c`: random valid inputs, the C port vs `CALL_ASM_<fn>` on separate copies, whole structs compared (`*_matches_original`). How to write one, and the pitfalls (shared input records, callbacks through pointers, matching-only constants), is in `carpocalypse2-gameplay-diagnostics/references/physics-tests.md`.

## Shadowing a function in place (C vs original asm, live)

[references/example_contact_shadow.c](references/example_contact_shadow.c) is a complete example, with its generator command in `example_contact_shadow.regen.sh`. It was temporary code in `src/original/game`, removed once everything matched. Copy it back the same way when you need it. (The matching in-game energy detector is in `carpocalypse2-gameplay-diagnostics/references/example_launch_probe.c`.) A one-line hook at the top of a C body, `CONTACT_SHADOW(ContactShadow_X(args..., &shadow_result_))`, does five things: snapshot the memory the function writes, run C, restore, run `CALL_ASM_X`, and log any differences, then keep the C result. Nested hooks pin a difference to the innermost function. The generator needs these flags:

- `--closure`: pulls every callee that has an asm body.
- `--thunk NAME=N`: a fastcall→cdecl bridge for C-only callees, where N is the number of stack dwords. The generator verifies push counts at the call sites (see the docstring).
- `--entry NAME=N[:cdecl|:callee]`: a cdecl `CALL_ASM_NAME(...)` for calling the asm from C. The original's callee-pops functions (fastcall / stdcall, `ret 4n`) clean their own stack arguments, but BRender math and comparators are cdecl (bare `ret`): the generator reads the asm's `ret`s and, for cdecl, emits `add esp, 4n` after the call, otherwise every call leaves N dwords on the caller's stack. The suffix only forces a convention (an error if it contradicts the asm); with neither, the asm decides and a note says which it chose. A function with N=0 never needs cleanup.
- `--raw 0xADDR=NAME[+K]`: maps an original data address (a raw number with no `// GLOBAL` marker, or a `gMatch*_ADDR` symbol) to a native symbol, optionally plus a byte offset, that you or the port define.
- Handled automatically: jump tables (relocated copies; `ASM_RelocateJumpTables()` returns non-zero if the layout drifted), the original's 3-byte `lea r, [r+0]` padding, raw global addresses with a `// GLOBAL: CARMA2_HW` marker, and recursive `call L<own address>` (rewritten to `call ASM_<fn>`: clang's MS inline asm cannot resolve a label that belongs to another block).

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
