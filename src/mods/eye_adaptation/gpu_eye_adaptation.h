#ifndef C2_MODS_GPU_EYE_ADAPTATION_H
#define C2_MODS_GPU_EYE_ADAPTATION_H

/* Eye adaptation in the SDL3 GPU renderer: how much brighter the view ahead is, from one frame to the next (eye_math.h). The
 * mod's other part says how much roof is over the camera (tGpu_options.eye_cover). */

#include "gpu_effects.h"

/* The colours of the view ahead are scaled by 1 + this. */
float C2_HOOK_FASTCALL GpuEyeAdaptation_Boost(void);

/* The frame is about to be shown: the eye adapts a little further. pView_ahead: whether the frame has a view ahead. */
void C2_HOOK_FASTCALL GpuEyeAdaptation_FrameEnds(int pView_ahead);

/* Back to a rested eye. */
void C2_HOOK_FASTCALL GpuEyeAdaptation_Reset(void);

#endif
