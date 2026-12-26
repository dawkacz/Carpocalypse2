/* Eye adaptation in the SDL3 GPU renderer: see gpu_eye_adaptation.h. */
#include "eye_adaptation/gpu_eye_adaptation.h"

#include "eye_adaptation/eye_math.h"

static float gBoost;
static Uint64 gLast_step; /* SDL_GetTicks, 0 at the first frame with a view ahead */

float C2_HOOK_FASTCALL GpuEyeAdaptation_Boost(void) {
    return gBoost;
}

void C2_HOOK_FASTCALL GpuEyeAdaptation_FrameEnds(int pView_ahead) {
    const tGpu_options* options = SDL3GPUREND_Options();
    Uint64 now;
    float seconds;

    if (!pView_ahead) {
        GpuEyeAdaptation_Reset(); /* menus and other screens: the eye starts fresh in the next race */
        return;
    }
    if (!options->eye_adaptation) {
        return;
    }
    now = SDL3_GetTicks();
    seconds = gLast_step != 0 ? (float)(now - gLast_step) / 1000.f : 0.f;
    if (seconds > 0.25f) {
        seconds = 0.25f; /* a long pause (menu, load) must not jump the eye */
    }
    gBoost = C2EyeAdaptStep(gBoost, C2EyeTargetBoost(options->eye_cover), seconds);
    gLast_step = now;
}

void C2_HOOK_FASTCALL GpuEyeAdaptation_Reset(void) {
    gBoost = 0.f;
    gLast_step = 0;
}
