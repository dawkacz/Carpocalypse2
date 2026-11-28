# Car-damage test bench (`src/carma2/tests/damage_tests.c`)

`build32\c2_damage_tests.exe` runs each ported C function of the crush / detach / damage code next to
its original asm on the same random but valid inputs, and compares everything either side can write.
It needs no game data, runs in a few seconds, and is registered with CTest (`damage_tests`).

```powershell
build32\c2_damage_tests.exe                  # all tests, 3000 cases each
build32\c2_damage_tests.exe flap             # tests whose name contains "flap"
$env:C2_DAMAGE_CASES=20000; build32\c2_damage_tests.exe   # more cases
$env:C2_DAMAGE_SHOW=40; build32\c2_damage_tests.exe flap  # more differing words of the first failure
```

The build64 exe only prints a notice: the original asm is 32-bit.

## What it covers

| Test | Function (original address) | What it decides in game |
|---|---|---|
| `munge_detach_lists` | `MungeDetachLists` 0x42f3d0 | which loose panels are hanging / detached |
| `do_detaching` | `DoDetaching` 0x436ad0 | the per-frame pass over panels queued to come off |
| `damage_car_in_direction` | `DamageCarInDirection` 0x43fb70 | which side was hit and which damage-program clauses fire (engine, wheels, ...) |
| `crush_car_shapes` | `CrushCar` 0x4363f0 | dents in the collision shape |
| `queue_smash` | `FUN_004ee290` 0x4ee290 | which smash level (windows, lights) a hit reaches |
| `mesh_dent` | `FUN_00432b80` 0x432b80 + `DistSq` & helpers | the visible dent of one model |
| `flap_buckle` | `FUN_004321d0` 0x4321d0 | doors / bonnets buckling about their hinge |
| `crush_actor` | `CrushCarActorCbfn` 0x431e20, with all the above it calls | one body part per hit: dent, smash, detach force, flap |
| `flap_bit` | `FlapBit` 0x4384c0 | a hanging panel swinging with the car's acceleration |
| `do_flapping` | `DoFlapping` 0x4381b0 | doors toggled open / shut this frame, then every car's swinging panels |
| `do_fully_detaching` | `DoFullyDetaching` 0x438900 + `BitObjectIsSufficientlyOutsideCarObjectToDetach` | hanging panels swung far enough or long enough fall off |
| `fully_detach_snapped_bits` | `FullyDetachSnappedBits` 0x431310 | a hard enough hit snaps a hinged panel off |
| `do_bending` | `DoBending` 0x438a90 (with the port's `BendCarOneForce` / `QuantizeAngle`) | which end of the car bends, by what angle, and the bend sound |
| `queue_crush` | `FUN_0042d400` 0x42d400 | a hit turned into a crush entry (force, point, direction) |
| `car_hit` | `FUN_0041deb0` 0x41deb0 (+ `DamageCarInDirection`, `FUN_0042d400`) | a collision reaching a car: skill / armour / offensive / softness scaling, who hit whom, damage, crush queue, screen shake |
| `bend_point`, `bend_shape`, `bend_setup` | `FUN_00434f60`, `FUN_00435110`, `FUN_00435550` | the bend maths: moving a point, a collision shape, and working out the bend |

Not covered: `BendCar` itself, `FUN_00435310` (wheels / suspension after a bend), `FUN_00435960` (bending a
model), `SwapShapesIfPossible`, `TotallySpamTheModel`, and `DoPullActorFromWorld` (0x41ff20: a world
object such as a lamp post becoming a physics object when hit). The last one is a port-written stub (reccmp
0.16, no asm in the source): it needs the original exe to port.

Shared C callees (bridged from the asm with `--thunk`): `SetBitForDetachment`, `FUN_004ee250`,
`DoDamage`, the `CrushShape*` helpers, `TooFarToCrush`, `StopFlapping`, `ScaleCollisionImpulses`,
`MungeDetachLists`. They are plain C with reccmp 1.0, or tested directly above.

Redirected (see below), so only *how they are called* is tested: `BendCar`, `DetachBit`, `SemiDetachBit`,
`ReAttachBit`, `FullyDetachBit`, `SendFullyDetachBit`, `DRS3StartSound3D`, `PDGetTotalTime`. Their
own bodies need a whole loaded car and are not covered yet.

## Redirected callees (`RedirectAll`)

Some callees need a whole loaded car (BendCar, DetachBit, ...), read the clock, or play a sound. The
C calls the native function, and the asm calls it through its `--thunk` bridge, so both sides end up
at the same native address. `Redirect` overwrites its first 5 bytes with a `jmp` to a recorder
(`Rec_*`). The recorder logs the call (arguments, and vectors by value, since a pointer to a caller's
local differs between the two sides) into the running world's `calls[]`. The comparison then covers
*how* each side calls it. `Rec_SemiDetachBit` also sets `*pKeep`, so both outcomes are exercised;
`Rec_PDGetTotalTime` returns the world's fixed time. To redirect another function, add a `Rec_` with
the native (cdecl) prototype and a line in `RedirectAll`. Check that the function is not inlined into
its caller: an inlined copy bypasses the redirect.

Anything that uses `rand()` (`PercentageChance`, `IRandomBetween`, sound pitches) needs
`srand(world seed)` at the start of the run function. Otherwise the second side starts from the state
the first one left, and the results differ for no reason.

## How a test works

One self-contained input "world" struct holds everything the function touches: cars, crush specs,
actors, models, vertices, crush data, plus copies of the game globals it reads and writes (detach list,
smash queue, toggled doors). `RunTest`:

1. builds a world from the fixed per-test seed,
2. snapshots it, runs the C, keeps the result,
3. restores the snapshot **into the same memory** and runs the asm,
4. compares the two results word by word.

Running both on the same memory means the pointers inside the world are identical, so pointer fields
compare exactly too. (A copy at another address doesn't work: its pointers still point into the
original. That cost an hour of debugging.)

The comparison: equal words pass. Words that look like real floats (zero, or a normal exponent) pass
within 1e-4 relative or 1e-5 absolute. Two 16-bit angles one unit apart pass too. Everything else must
be exact. **Don't give integers or pointers a float tolerance.** Read as floats, small counts are
denormals and pointers are ~1e-38, which any absolute tolerance accepts. That hid a whole class of bugs
(a list count 2 vs 3 passed) until the check was tightened. `physics_tests.c`'s `SameFloatBlock` had
the same hole.

## Checking that the bench catches bugs

When you add a test, put a known bug back and check that the test fails. The five fixed damage bugs,
each caught by its own test (detach compaction, munge compaction, `CrushCar` axis swap, morph
component, LOD model in `CrushCarActorCbfn`), were checked this way.

## Rounding: when a difference is not a bug

The original rounds through 80-bit x87 registers, the port through SSE floats. Where the maths is
ill-conditioned, the two can legitimately differ:

- **0/0 on a hinge.** For a vertex on the flap's hinge line the angle is `atan2(~0, ~0)`, and a hit
  exactly on a hinge vertex gives a hinge distance of 0 ± rounding. The inputs keep the hinge
  vertices distinct, off the impact, and out of the dent's reach.
- **Cancellation.** `sqrt((d + D)^2 - d^2)` with D ≪ d loses most digits in floats. The port now
  computes it in double, like the x87 original.
- **Truncation ties.** A flap angle landing on an integer can truncate either way, one angle unit
  (0.005°). Over 20000 cases a few such cascades remain. A real bug shows up in hundreds of cases.

To tell noise from a bug, find the first value that differs, then check whether it is ill-conditioned
there: print the C's intermediate values, and for the asm insert a temporary `call` to a logging
stub after the instruction of interest in `asm_damage.c` (`pushad` / `popad` around it). Regenerate
`asm_damage.c` afterwards.

## Regenerating the asm

`sh src/carma2/tests/regen_asm_damage.sh`. Besides `asm_extract.py` it post-processes three things the
generic tool can't know:

- `CrushCar` passes `offset CrushCarActorCbfn` to the native enumerator: that must stay the native C
  callback.
- `SRandomBetween` takes only floats, which the original pops callee-side: the asm calls the bridge
  `FCF_SRandomBetween` defined in the test.
- `FUN_00432b80` stores the original `JitModelUpdate` address (0x431590) as a plain number in
  `model->custom`: it is replaced with `offset JitModelUpdate`.
- `PipeSingleLocalCarIncident`, `FRandomBetween` and `NewScreenWobble` are `__stdcall` in the original
  (the callee pops its arguments) but cdecl natively (`C2_HOOK_STDCALL` is empty there). The asm calls
  `FCS_` bridges in the test that pop them. Without one, the asm returns into garbage. Every float-only
  or stdcall callee the asm actually runs needs such a bridge (`FCF_SRandomBetween` is the same idea).
- `DoFlapping` passes `offset FlapBit` to the enumerator (kept native, like `CrushCarActorCbfn`), and
  reads `last_flap_bits`, which is declared for the asm (it is a real global, so not `static` in flap.c).

Watch for immediates like that last one (original code addresses stored as data): the extractor only
flags addresses it uses as memory operands.
