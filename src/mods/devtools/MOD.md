# Developer tools

Tools for tuning and testing the game. The test drive is off unless its environment variables are set, the collision
overlay until F12 is pressed.

## Test drive

- **Where:** wraps `PollCarControls` (0x00443e80, `src/original/game/controls.c`). The code is in `testdrive.c`;
  `testdrive.h` describes the variables, the manoeuvres and the telemetry columns.
- **What differs:** with `C2_TESTDRIVE=<manoeuvre>` an autopilot replaces the player's controls in each frame, after
  the original has read them. `C2_TELEMETRY=<file>` logs one row per frame, and `C2_CAMERA=internal` selects the
  car-mounted camera when the race starts. Without these variables the wrapper changes nothing.
- **Why:** `scripts/testdata/tools/autotune_handling.py` and `playtest_damage.py` measure how cars handle and take
  damage with it.
- **Pinned by:** `tests/mods/devtools_tests.c`.

## Collision overlay

- **Where:** the code is in `collision_debug.c`. `DoARenderPass` (0x004e5680, `src/original/game/graphics.c`) calls it
  at two points: `RenderPassScene` for the lines and `RenderPassText` for the text. It also wraps `DoCollisions`
  (0x004ba6b0, `src/original/game/physics.c`).
- **What differs:** F12 switches it on and off. It draws the collision box of every car in the race, a test wall in
  front of the player's car, and a line of text. The physics is not changed.
- **Why:** to see why a car hits something, or does not.
- **Not connected:** nothing calls `CollisionDebug_Note` or `CollisionDebug_InjectWall`, and nothing ever has. So the
  text always says `contacts 0`, contact normals are not drawn, and cars drive through the test wall.
- **Pinned by:** `test_collision_overlay` in `tests/mods/devtools_tests.c`.
