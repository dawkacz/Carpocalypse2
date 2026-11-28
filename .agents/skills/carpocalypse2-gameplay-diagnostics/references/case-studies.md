# Case studies (November 2026)

Each one is a symptom from playing, the path that found the cause, and the cause. Use them to
recognise the shape of a new problem.

## Cars launched off small bumps

- **Symptom:** driving over a curb or a slope throws the car into the air, spinning.
- **Path:** contact generation was shadowed against the original asm, and it matched. A
  `drive_over_bump` physics test reproduced it in under a second. A contact dump (type, normal,
  depth) showed *edge* contacts with a horizontal normal on flat ground. A shadow hook one level down
  (`FUN_00424270`) differed from the original.
- **Cause:** decompiler-style locals `float local_114, local_110, local_10c;` passed as `&local_114`
  to a function that reads three floats. The compiler did not keep them adjacent (bug pattern 10).
  Found more of the same with `scalar_triples.py`.

## Cars launched on contact with another car

- **Symptom:** a light touch sends one car flying.
- **Path:** an energy-jump detector (`example_launch_probe.c`) logged the player car's state per
  solve phase. Each re-solve reset the spin to the tick start while keeping the velocity, and the car
  was `in_group 0` for the group it was solved in.
- **Cause:** a `NOT_IMPLEMENTED` comment at the call site of the group-merge function
  (`FUN_004bddd0`), although the function itself had been ported (bug pattern 12). Fixing it exposed a
  skipped joint solve that left `-1` placeholders (bug pattern 14).

## Remaining launches after the grouping fix

- **Path:** phase logging showed the motion changing *after* the last solve, between solve and
  tick end. A `DoCollisions` read listed the steps there; the friction step had a C port.
  `friction_matches_original` failed on every case.
- **Cause:** five slips in one two-body formula. Body 2 was pushed the same way as body 1, mass and
  inertia were ignored, and the frames were mixed (bug pattern 13).

## Consumable powerups always on

- **Symptom:** picking up an afterburner turns it on permanently, and the use key does nothing.
- **Path:** followed the data. `initial_value` (the charge) → who uses it (`MungeKeyboardPowerup`,
  correct) → who fills the inventory (only `GotPowerupEarwig`). Compared with its asm.
- **Cause:** a simplified port of the pickup function that activated every powerup. Its neighbour
  `GotPowerupX` had the timed duration backwards, so every timed powerup expired instantly in single
  player.

## Afterburner charge drains but no boost

- **Path:** traced `SetEngineFactor` / `ResetEngineFactor` and the engine force for the player car.
  The boost was set with the right value (9.5×) and reset within half a second, while the engine
  never saw it. Logging the *caller* of the reset is the next step. That is why `c2_trace.h` records
  the caller RVA on every line. (Fixed in another session.)
- **Lesson:** the first two trace attempts produced nothing, because they used `fprintf(stderr, ...)`
  in a windowed program. Trace to a file.

## Crash in `CrushBendFlapRend` after many crashes

- **Path:** crash catcher → `listing.py` showed `car->car_crush_spec` read as garbage on a faithful
  line. So the corruption came from somewhere else. A grep for every walk over the same array found the
  culprit.
- **Cause:** six loops over an 8-slot list stopped only at a NULL entry. When all 8 slots were used,
  one of them **wrote zeros past the array**.
