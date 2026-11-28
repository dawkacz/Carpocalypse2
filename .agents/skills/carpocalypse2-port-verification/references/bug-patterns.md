# Port bug patterns found in Carpocalypse2

Every one of these compiled cleanly and showed up only at runtime. When a crash, hang or odd behaviour leads into ported code, check this list first. Before you call a port done, grep for the same pattern across the whole tree, not just the file you touched.

## 1. Function cast to a shorter prototype (fastcall / fake-thiscall dummy argument)

The matching build uses `__fastcall` and fake `__thiscall`. In native builds `C2_HOOK_FASTCALL` is empty, so everything becomes cdecl. `CARPOCALYPSE2_THISCALL_EDX` expands to `, 0`, a dummy argument that stands in for EDX. A function declared `F(a, EDX_dummy, b)` that is called through a cast such as `((int(*)(void*, float))F)(a, b)` receives `b` in the dummy slot and garbage as `b`.

- Seen with `PointOutOfSight(ptr, 0, dist)` called through a 2-argument cast. The result was random visibility, and in one case a loop that never ended.
- Fix: call it directly with `CARPOCALYPSE2_THISCALL_EDX` / an explicit `0`, never through a cast.
- Find them: `grep -n "((.*(\*)(" src/carma2/common/*.c`, then check each target's real prototype.

## 2. An unsigned field holding "-1", and 1-based or inclusive loops

The asm compares with `jbe`/`jae` or loops to `<=`. Rewritten as `<` with a signed int, it is off by one, or the reverse. For example, `MungeTrackModel` loops `i <= pModel->nvertices`. Read the jump condition (signed `jl`/`jg` or unsigned `jb`/`ja`) and the loop bound off the asm before writing the C.

## 3. Arrays that overlap in the original's memory

The original game kept some separate arrays in one memory block, for example the PHIL removal queue and the add-queue headers. A C port that defines them as separate globals, or as one union, changes what happens when one overflows. An add queue writing past its end corrupted removal headers, which produced a list cycle and a hang. Size the arrays as in the original layout, bounds-check every append, and reset the counts where the original resets them (`FlushQueuedAddsAndRemoves`).

## 4. Naked asm that reads registers in the native build

A `C2_NAKED` function body, or inline asm that reads ECX/EDX for arguments, is only correct in the matching build. Keep the asm under `#if CARPOCALYPSE2_MATCHING` (as `DRMatrix34TApplyP` in utility.c is now), and give the native build the C body.

## 5. Offset asserts that are silently no-ops

`C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET` checks nothing outside the matching build. A field name typed wrong, or two fields swapped (as `this_players_time_stamp` / `last_heard_from_him` in `tNet_game_player_info` were), compiles fine. Check each offset read from the asm with `scripts/offsets.py`. A field the asm reads as a byte must be `tS8`/`tU8` in C, not a wider type.

## 6. A stand-in or approximation that leaves state stale

If a hard function is replaced by "good enough" code, find every field the original wrote. In this port the contact solver reloads `omega` from `rotate_omega`. A stand-in that never cleared `rotate_omega` meant the car kept spinning after a respawn. Respawn and reset paths (`InitialiseCar2`, `DoPullActorFromWorld`) must clear what the original clears, including flags such as `field_0x239`.

## 7. Different code paths for 32-bit and 64-bit

`#if UINTPTR_MAX == 0xffffffff` blocks, where 32-bit calls the real (asm-derived) routine and 64-bit uses a stand-in, mean the two builds behave differently. When a bug shows up in only one build, look for these blocks first.

## 8. Linked lists that share a `next` field

PHIL's `gList_collision_infos` uses the same `next` as the child-sibling chain. Adding an object twice, or removing it from the wrong list, makes a cycle. Head-removal code has to update the global head, as `CheckObjectsPostionInList` now does. A hang sample stuck in a list walk points here.

## 9. Pointers taken from a table slot that can be NULL

The original trusted slots that a port can now leave empty, such as the PHIL slot in removal state 2 or bone index `-1` (`MakeEmBleed` now skips `< 0`). If the crash register is 0 or small, follow the pointer back to the table it came from.

## 10. Separate scalar locals used as one vector

Ghidra-style ports declare `float local_114; float local_110; float local_10c;` and then pass `&local_114` to a callee that reads three floats. That only worked because the original compiler kept them adjacent on the stack. MSVC `/O2` places them anywhere, so the callee reads unrelated values.

- Seen in `FUN_00424270` (face edge vs body): the face-edge direction came out as `(-100, 0, -50)` with a garbage z. That gave a sideways contact normal on flat ground, and cars were launched off bumps.
- Find them: `python scripts/scalar_triples.py src/carma2/common/*.c`, then review each hit. Single `&t` outputs are fine, and so are locals kept in a `local_storage` struct.
- Fix: one `float v114[3]` per triple, with each use rewritten to `v114[i]`.

## 11. A comparison whose sign was flipped along with the variable

If the port computes a quantity with the opposite sign of the original (for example `beta = -b * f_d`), every comparison on it must flip too, bounds included. `CheckSingleFace` turned the original's `b < -0.0001 → reject` into `beta / f_d >= -0.0001 → reject` instead of `> 0.0001`. That rejected every ray hit within 0.0001 of a triangle edge, so bodies resting on a road diagonal fell through briefly. Found by `tests/physics_tests.c: ray_matches_original` (20000 random rays, C vs the original asm).

## 12. A NOT_IMPLEMENTED call site whose callee was ported later

A comment like `/* NOT_IMPLEMENTED: CARMA2_HW 0x004bddd0: RegisterCollisionPair(...) */` stays a no-op after someone ports `FUN_004bddd0` elsewhere. In `QuickHingeGen` this left colliding cars outside each other's collision group. The partner got impulses, but nothing integrated it, so its `rotate_omega` went stale and every re-solve pumped more speed into it. Cars were launched on contact. After porting a function, grep for `NOT_IMPLEMENTED: CARMA2_HW 0x<its address>`, and wire up every call site exactly as the asm does (order, conditions).

## 13. Physics: sign, mass and frame slips in two-body formulas

`RotateObjectFirstOrder` (friction) had five slips at once:
- body 2 pushed with the same sign as body 1 (friction created energy);
- the impulse `J` added as if it were a velocity (no `/ M`);
- the inertia left out of the effective mass;
- one direction vector used for both bodies' frames;
- a world-space vector added to `velocity_car_space`.

Checks for any two-body impulse code: equal and opposite on the two bodies, velocity change = J / M, spin change = I^-1 (r x J d), and each vector in the frame of the field it's added to. A one-tick energy check (`launch_probe`) catches the result; a differential test pins the line.

The same goes for cross products: `FlapBit` had `hinge x panel` where the original computes `panel x hinge`, so every flapping panel swung against the push. When decoding x87, `fsubp st(1), st(0)` is `st1 = st1 - st0`; write out which product is subtracted from which before trusting the operand order.

## 14. A port shortcut that leaves placeholder state behind

The `MoveJointedObject` port skipped the joint-constraint solve. That solve also replaced the `-1` placeholders `FUN_004b9650` writes into `field_0x1e4`. Nothing crashed until a later fix made other code reach those bodies, and then `FUN_004becf0` followed `-1` as a pointer. When you take a shortcut, list everything the skipped code writes, not only its main result.

## 15. List compaction that only counts the entries it moves

`if (keep && i != n) { list[n] = list[i]; n++; }` drops every kept entry that is already in place: the
first kept entry pins `n` at 0. The original advances `n` for every kept entry and copies only when
`i != n`. This broke `DoDetaching` (queued panels were thrown away, so panels hardly came off) and both
loops of `MungeDetachLists`. Grep for `i != new_count` and check where the increment is.

## 16. A float tolerance in a differential test that hides integers

Comparing structs as float blocks with an absolute tolerance accepts any small integer (a denormal) and
any pointer (~1e-38). A list count of 2 vs 3 "matched". Give the tolerance only to words with a normal
exponent; see `LooksLikeFloat` in `damage_tests.c`.

## 17. Angle constants written as BrDegreeToAngle(degrees)

The original often uses exact integers: `0x31c4` (3.5 x 3640, "about 70 degrees"), a step of 3640. `BrDegreeToAngle(70)` is 12743, three units off, so a clamped bend was not the original value and the clamp/snap boundaries moved. Copy angle constants from the asm, not from their meaning in degrees, and convert angles the way the asm does (`(int)(atan2(...) * gDOUBLE_00589ad0)`, a truncation, not `BrRadianToAngle`).

## Not bugs: the original's own quirks

`matching 1.0` in `reccmp-report/report.json`, for a function that is plain C even in the matching build, means the C is byte-identical to the original. Quirks there are original behaviour, so keep them. Examples: the `j >= i` insert-shift in `AddObjectObjectForce` (it copies the record before the slot), and `&= 0x1` where a flag was meant to be cleared, in `PHILSetObjectProperty`. For a C2_NAKED function, the score only covers the asm. Its C port is unverified until you test it.
