#ifndef CARPOCALYPSE2_FIXED_CLOCK_H
#define CARPOCALYPSE2_FIXED_CLOCK_H

#include "carpocalypse2_types.h"

/* C2_FRAME_TIME=<ms>, 1 to 1000: every picture takes exactly that long for the game, however long it really takes, the
 * random numbers start from the same seed each time, nothing goes by where things are in memory (steady_order.h), and
 * there is no sound, because sounds end in real time and new ones take random numbers.
 * Two runs with the same input then do the same, picture by picture. scripts/testdata/tools/compare_runs.py compares
 * runs with it. */

/* PDGetTotalTime: replaces *pTime, the milliseconds of the real clock. */
void C2_HOOK_FASTCALL FixedClock_Read(tU32* pTime);

/* PDScreenBufferSwap: a picture is shown, so the time moves on. */
void C2_HOOK_FASTCALL FixedClock_PictureShown(void);

/* PedScanForObjects: replaces *pSeed, which is the address of pPed and another one in each run, with the pedestrian's
 * place in the list. */
void C2_HOOK_FASTCALL FixedClock_PedestrianSeed(tU32* pSeed, const tPedestrian* pPed);

/* FlushSmashQueue, DoGiblets: how broken glass and giblets fly goes by the clock alone, instead of by the clock and
 * addresses. */
void C2_HOOK_FASTCALL FixedClock_SeedFromClock(tU32* pSeed);

#endif
