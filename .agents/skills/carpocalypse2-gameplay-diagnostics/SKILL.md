---
name: carpocalypse2-gameplay-diagnostics
description: >-
  Diagnose wrong game behaviour that does not crash in Carpocalypse2 (the
  Carmageddon 2 port): physics (launches, bouncing, spinning, sliding, sinking),
  collisions, powerups and consumables, AI, damage, crush, sound or any other
  subsystem that "does nothing", "is always on", "is too strong" or "feels
  wrong". Use whenever the user reports how something plays, rather than a crash
  or freeze. Covers file-based in-game tracing (c2_trace.h), event detectors, the
  offline physics test harness, and finding which ported function differs from
  the original.
---

# Carpocalypse2 Gameplay Diagnostics

For behaviour bugs: the game runs but something plays wrong. For crashes and freezes use
`carpocalypse2-runtime-debugging`. To compare a C port with the original asm, and for the catalogue
of port bug patterns, use `carpocalypse2-port-verification`.

You cannot play the game. The user can, so every in-game step is: you build, the user plays a
*specific* scenario, and you read what the build wrote down. Keep those rounds few and informative.

## The method

### 1. Turn the symptom into a value on an object

"Afterburner does nothing" becomes "the engine multiplier `car->field_0x4d4` of the player's car is
1 while alt is held". Find the field and its whole path, from every writer to every reader:

```powershell
rg -n "field_0x4d4" src/carma2/common
```

Write the chain down: data file → got/lose functions → storage field → consumer (engine, solver,
HUD). The bug is at one link.

### 2. Check which links are verified

- `reccmp-report/report.json`: `matching 1.0` on a function that is plain C even in the matching
  build means that C is the original. For a `C2_NAKED` function the score only covers the asm, and
  its C port is **unverified**.
- In the path, grep for `NOT_IMPLEMENTED`, `shortcut:` and "approximat". A port that skips work
  (a missing call, a stubbed solve) is the most common root cause here.
- A port that looks much simpler than its asm (half the branches, no inventory handling) is suspect.

### 3. Observe in game, once per link

Copy [assets/c2_trace.h](assets/c2_trace.h) into `src/carma2/common/`, include it where needed, and
add one line per link of the chain:

```c
C2_TRACE("powerup", "SetEngineFactor car %p factor %g value %d", (void*)car, car->field_0x4d4, powerup->value);
C2_TRACE_EVERY(25, "engine", "boost %g acc %d gear %d", pCar->field_0x4d4, pCar->keys.acc, pCar->gear);
```

Launch it for the user with the categories on, then resolve who called each logged function:

```powershell
python .agents/skills/carpocalypse2-runtime-debugging/scripts/crashdbg.py build32\carpocalypse2.exe --map build32\carpocalypse2.map --env C2_TRACE=powerup,engine
python .agents/skills/carpocalypse2-gameplay-diagnostics/scripts/resolve_trace.py build32\c2_trace.log build32\carpocalypse2.map
```

Every line carries a millisecond time and the caller (`rva ... (MungeKeyboardPowerup+0x51)`).
Timing and caller answer most questions: "set then reset 300 ms later, by whom?"

Rules learned the hard way:
- **Trace to a file.** The game is a windowed program, and `stderr` goes nowhere. Two trace rounds
  were lost to that.
- Log the object pointer, so you know it's the same car or object on every line.
- Rate-limit per-frame code (`C2_TRACE_EVERY`). Log state *and* inputs (keys, flags), not only results.
- Ask for one concrete scenario: "pick up an afterburner, hold alt for 3 s while accelerating,
  close the game". If the log has no lines from that path, the scenario didn't happen. Ask again;
  don't conclude.
- Confirm the build succeeded **before** launching. A failed build silently runs the old exe.
- `LNK1104` means the game is still running; ask the user to close it. Another session may have
  its own copy open too.

### 4. For "sometimes" problems, use an event detector

When the problem is an event (a launch, a sudden spin), don't log everything. Snapshot the state
before and after the pass that should conserve something (one collision pass, one tick), and dump
the details only when an invariant breaks (energy jumps, spin jumps). Use phase markers inside the
pass to find *which step* changed it.
[references/example_launch_probe.c](references/example_launch_probe.c) did exactly that for car
launches: energy per tick, rows per solve, motion per phase.

### 5. Reproduce offline

Turn the scenario into a failing test as soon as you can see it. For physics:
`src/carma2/tests/physics_tests.c` runs the real simulation on boxes, with no game data, in a second.
See [references/physics-tests.md](references/physics-tests.md) for the helpers, how to write
behaviour tests and C-vs-asm differential tests, and the pitfalls. For car damage (dents, detaching
panels, flaps, smashes, damage programs): `src/carma2/tests/damage_tests.c` runs the ported C next to
the original asm, see [references/damage-tests.md](references/damage-tests.md). For other subsystems, add to
the matching suite listed in `src/carma2/tests/README.md` (one `c2_<subsystem>_tests` per subsystem, all on the
shared `test_harness.h`).

### 6. Find the function that differs from the original

With a reproducer: shadow the C functions on the path against their original asm (nested shadows
pin the innermost one), or write a differential test for a single function. Both are in
`carpocalypse2-port-verification`. Remember that a C-only callee used by both sides is not
covered: test it on its own.

### 7. Fix, document, keep the test

Port the faithful version from the asm. Explain in a header comment what the function does in game
terms, what was wrong and the original address. Keep the reproducer test. **Remove every
`C2_TRACE` line, the include and the copied header** (`rg -n "C2_TRACE|c2_trace" src`), and check the
temporary code is gone before you report done.

## Where problems have come from

[references/case-studies.md](references/case-studies.md) has six real symptom → path → cause
stories. The recurring causes:

| Symptom | Usually |
|---|---|
| Effect never happens, or always happens | a `NOT_IMPLEMENTED` call site; a simplified port of the "decide" function (pickup, activation) |
| Effect happens but is undone at once | something resets the state on every frame or every solve (log the reset's caller) |
| Energy appears (launches, spin-up) | a two-body formula with a sign, mass or frame slip; a stale cached value reloaded each re-solve; a body missing from the group it is solved with |
| Contacts against nothing, or sideways normals | separate scalar locals read as one vector; a sign-flipped boundary test |
| Corruption crash later | an unbounded walk over a fixed array (writes past its end) |

The full catalogue of port bug patterns is in
`carpocalypse2-port-verification/references/bug-patterns.md`.
