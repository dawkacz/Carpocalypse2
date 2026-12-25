#ifndef CARPOCALYPSE2_TESTDRIVE_H
#define CARPOCALYPSE2_TESTDRIVE_H

#include "carpocalypse2_types.h"

/*
 * Test-drive autopilot and handling telemetry (not in the original game).
 * Both are off unless their environment variable is set, so a normal game never
 * takes this path. testdrive.c wraps the game's PollCarControls (see
 * src/overrides.h).
 *
 *   C2_TESTDRIVE=<manoeuvre>  drives the player's car once the race clock runs:
 *       launch  full throttle from the grid holding the start heading, then a
 *               full brake to a stop (straight-line power, traction, braking);
 *       circle  full left lock with the speed ramped up slowly until the car
 *               slides off its circle or spins (steady-state cornering grip);
 *       crash   full throttle into a solid wall (the playtest script aims the
 *               grid at the map cliff). Ends after a hit registers damage or
 *               the car loses most of its speed after having had some;
 *       ram     full throttle holding heading (the playtest aims yaw at the
 *               neighbour in the next grid slot; needs a race with opponents);
 *       bumps   holds a heading while driving the rippled grass verge so the
 *               springs cycle (suspension travel shows up in the oldd columns).
 *   C2_TELEMETRY=<file>       one CSV row per frame for the player's car (the
 *       file's header row names the columns; speeds in m/s, forces in CalcForce's
 *       tonne * m/s^2), then "# done" once the manoeuvre is over. Without
 *       C2_TESTDRIVE it logs whatever the human driver does. Damage unit levels
 *       (engine..rr_wheel), suspension oldd/susp_height, last impact side, and
 *       car-mounted camera offsets are always included so crash/bumps/camera
 *       playtests are measurable. The last column, world, is a checksum of
 *       everything that moves: two runs that differ anywhere differ here.
 *   C2_CAMERA=internal        forces the Action Replay internal (car-mounted)
 *       camera once the race is live, so bumper/cockpit offsets are exercised
 *       without needing the replay UI (replay screens are not in test data).
 *
 * scripts/testdata/tools/autotune_handling.py runs launch/circle on every
 * synthetic vehicle and tunes their mechanics from the log.
 * scripts/testdata/tools/playtest_damage.py runs crash/ram/bumps (+ camera).
 */

/* Overrides the player's controls for the manoeuvre named by C2_TESTDRIVE and
 * appends a telemetry row when C2_TELEMETRY is set. Called after the original
 * PollCarControls with the controls it just stored; pKeys/pJoystick are
 * modified in place. pTime_difference is the frame period in milliseconds.
 * Does nothing when neither variable is set. */
void C2_HOOK_FASTCALL TestDrive_Poll(tCar_spec* pCar, tCar_controls* pKeys, tJoystick* pJoystick, tU32 pTime_difference);

/* Desired path curvature (1/m, positive = left) that steers the car back to
 * the heading pHeading_error_rad away (positive = car is rotated left of the
 * target) at forward speed pSpeed_ms, with pYaw_rate (rad/s, positive = left)
 * as damping. Clamped to +/-pMax_curvature. Pure: exposed for tests. */
float C2_HOOK_FASTCALL TestDrive_HeadingHoldCurvature(float pHeading_error_rad, float pYaw_rate, float pSpeed_ms, float pMax_curvature);

/* Analogue steering value (0..65535) that ControlCar's joystick path turns
 * into curvature pCurvature_fraction * maxcurve: it squares the stick,
 * curvature = (stick^2 / 2^32) * maxcurve. pCurvature_fraction is clamped to
 * [0, 1]. Pure: exposed for tests. */
tS32 C2_HOOK_FASTCALL TestDrive_SteerStick(float pCurvature_fraction);

/* A checksum of where everything in the race is and how it moves: cars, loose
 * objects and pedestrians, not only near the player. */
tU32 C2_HOOK_FASTCALL TestDrive_WorldChecksum(void);

/* Wraps an angle difference into (-pi, pi]. */
float C2_HOOK_FASTCALL TestDrive_WrapAngle(float pAngle);

#endif
