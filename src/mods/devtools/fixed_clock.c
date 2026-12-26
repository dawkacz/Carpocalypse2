/* Runs that repeat: C2_FRAME_TIME. See fixed_clock.h and MOD.md. */
#include "devtools/fixed_clock.h"
#include "devtools/steady_order.h"

#include "c2_fn.h"
#include "globvars.h"

#include <stdlib.h>

/* The game waits for things in loops that only look at the clock. A picture of a race reads it a few hundred times; after
 * this many reads it is such a loop, and time passes with every read. */
#define FIXED_CLOCK_READS_PER_PICTURE 20000

static tU32 g_now = 1000; /* not 0, which the game takes for "never" in places */
static int g_reads;

/* The length of a picture in milliseconds, or 0 when the game runs on the real clock. */
static int FrameTime(void) {
    const char* s = getenv("C2_FRAME_TIME");
    int frame_time = s != NULL ? atoi(s) : 0;

    return frame_time >= 1 && frame_time <= 1000 ? frame_time : 0;
}

void C2_HOOK_FASTCALL FixedClock_Read(tU32* pTime) {
    if (FrameTime() == 0) {
        return;
    }
    if (g_reads >= FIXED_CLOCK_READS_PER_PICTURE) {
        g_now++;
    } else {
        g_reads++;
    }
    *pTime = g_now;
}

void C2_HOOK_FASTCALL FixedClock_PictureShown(void) {
    g_now += FrameTime();
    g_reads = 0;
}

void C2_HOOK_FASTCALL FixedClock_PedestrianSeed(tU32* pSeed, const tPedestrian* pPed) {
    extern tPedestrian* gPedestrian_array;

    if (FrameTime() != 0) {
        *pSeed = (tU32)(pPed - gPedestrian_array);
    }
}

void C2_HOOK_FASTCALL FixedClock_SeedFromClock(tU32* pSeed) {
    if (FrameTime() != 0) {
        *pSeed = g_now;
    }
}

/* Wraps the original (0x0044ca40), which sets up the game's kinds of memory, because the game calls it once, just after it
 * has seeded the random numbers with the time of day. */
void C2_HOOK_FASTCALL CreateStainlessClasses(void) {
    if (FrameTime() != 0) {
        srand(1);
        /* Sounds end in real time, and the game draws random numbers when it starts one in their place. */
        gSound_override = 1;
    }
    SteadyOrder_Switch(FrameTime() != 0);
    CreateStainlessClasses__original();
}
