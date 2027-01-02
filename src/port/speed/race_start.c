/* What goes wrong at the start of a race when a picture takes long. */
#include "car.h"

#include "c2_fn.h"

/* car.c, 0x00416340. The race's clock starts (gRace_start) a moment after the game has read the time for the first picture:
 * the camera is worked out in between. Where that takes 16 ms or more, the time of the last picture is before the start of
 * the race. As an unsigned number that is late, and the physics (PHILDoPhysics) waits for it for good: no car ever moves.
 * Such a picture begins with the race. */
void C2_HOOK_FASTCALL ApplyPhysicsToCars(tU32 pLast_tick_time, tU32 pFrame_period) {
    if ((tS32)pLast_tick_time < 0) {
        pLast_tick_time = 0;
    }
    ApplyPhysicsToCars__original(pLast_tick_time, pFrame_period);
}
