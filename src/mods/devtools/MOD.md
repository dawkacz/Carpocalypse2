# Developer tools

Tools for tuning and testing the game. All of them are off unless their environment variable is set.

## Test drive

- **Where:** wraps `PollCarControls` (0x00443e80, `src/original/game/controls.c`). The code is in `testdrive.c`;
  `testdrive.h` describes the variables, the manoeuvres and the telemetry columns.
- **What differs:** with `C2_TESTDRIVE=<manoeuvre>` an autopilot replaces the player's controls in each frame, after
  the original has read them. `C2_TELEMETRY=<file>` logs one row per frame, and `C2_CAMERA=internal` selects the
  car-mounted camera when the race starts. Without these variables the wrapper changes nothing.
- **Why:** `scripts/testdata/tools/autotune_handling.py` and `playtest_damage.py` measure how cars handle and take
  damage with it.
- **Pinned by:** `tests/mods/devtools_tests.c`.
