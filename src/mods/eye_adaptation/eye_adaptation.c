/* Eye adaptation: see eye_adaptation.h and MOD.md. */
#include "eye_adaptation/eye_adaptation.h"

#include "mods.h"

#include "c2_fn.h"
#include "finteray.h"
#include "globvars.h"
#include "render/sdl3gpurend/gpu_options.h"

#include "brender/brender.h"

int gEye_adaptation_on;
float gEye_cover;

void C2_HOOK_FASTCALL EyeAdaptation_RendererOpens(tGpu_options* pOptions) {
    gEye_adaptation_on = Mods_SwitchedOn("C2_EYE_ADAPT");
    pOptions->eye_adaptation = gEye_adaptation_on;
}

void C2_HOOK_FASTCALL EyeAdaptation_FrameShown(tGpu_options* pOptions) {
    pOptions->eye_cover = gEye_cover;
}

/* Rays cast up from the camera for the roof test: straight up and four tilted 20 degrees off vertical
 * (unit length; scaled by C2_EYE_ROOF_REACH). Tilted ones stay short of the buildings across a street. */
static const br_vector3 gEye_roof_rays[C2_EYE_ROOF_RAYS] = {
    { { 0.f, 1.f, 0.f } },
    { { 0.342f, 0.94f, 0.f } },
    { { -0.342f, 0.94f, 0.f } },
    { { 0.f, 0.94f, 0.342f } },
    { { 0.f, 0.94f, -0.342f } },
};

float C2_HOOK_FASTCALL EyeCoverFraction(const br_scalar* pT, int pCount) {
    int hits = 0;
    int i;

    for (i = 0; i < pCount; i++) {
        if (pT[i] <= 1.f) { /* FindFace: hit within the ray's length */
            hits++;
        }
    }
    return pCount > 0 ? (float)hits / (float)pCount : 0.f;
}

void C2_HOOK_FASTCALL UpdateEyeCover(void) {
    br_scalar t[C2_EYE_ROOF_RAYS];
    br_vector3 dir;
    br_vector3 normal;
    br_material* material;
    int i;

    if (!gEye_adaptation_on || gTrack_actor == NULL) {
        gEye_cover = 0.f;
        return;
    }
    for (i = 0; i < C2_EYE_ROOF_RAYS; i++) {
        BrVector3Scale(&dir, &gEye_roof_rays[i], C2_EYE_ROOF_REACH);
        FindFace((br_vector3*)gCamera_to_world.m[3], &dir, &normal, &t[i], &material);
    }
    gEye_cover = EyeCoverFraction(t, C2_EYE_ROOF_RAYS);
}
