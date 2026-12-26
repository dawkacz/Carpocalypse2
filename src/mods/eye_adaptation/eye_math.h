#ifndef C2_MODS_EYE_MATH_H
#define C2_MODS_EYE_MATH_H

/* How the eye adapts (gpu_eye_adaptation.c). Pure arithmetic, so the unit tests can check it. */

#include <math.h>

/*
 * Eye adaptation (C2_EYE_ADAPT): the main 3D view is brightened by (1 + boost) under a roof, as if the eye
 * opened up in a tunnel. It follows how much of the sky above the camera is roofed over (the game casts rays
 * up through the track), not the picture's brightness: a shady street under open sky must not pump, while a
 * tunnel with bright lamps still should. The eye takes C2_EYE_DARK_SECONDS to open up and
 * C2_EYE_BRIGHT_SECONDS to close again, so driving out of a tunnel glares for a moment.
 */
#define C2_EYE_MAX_BOOST 0.6f
#define C2_EYE_DARK_SECONDS 1.2f
#define C2_EYE_BRIGHT_SECONDS 0.7f

/* Boost wanted for a camera whose sky is pCover (0 open .. 1 fully roofed) covered. */
static inline float C2EyeTargetBoost(float pCover) {
    if (!(pCover > 0.f))
        return 0.f;
    return C2_EYE_MAX_BOOST * (pCover < 1.f ? pCover : 1.f);
}

/* Moves pBoost toward pTarget over pSeconds of game time: slowly when opening up, quickly when closing. */
static inline float C2EyeAdaptStep(float pBoost, float pTarget, float pSeconds) {
    float tau = pTarget > pBoost ? C2_EYE_DARK_SECONDS : C2_EYE_BRIGHT_SECONDS;

    if (pSeconds <= 0.f)
        return pBoost;
    return pBoost + (pTarget - pBoost) * (1.f - expf(-pSeconds / tau));
}

#endif
