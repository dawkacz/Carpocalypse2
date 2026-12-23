/* Where several mods attach to the same place (src/overrides.h): each place calls them in a fixed order. */
#include "eye_adaptation/eye_adaptation.h"
#include "lights/lights.h"

#include "c2_fn.h"
#include "explosions.h"

/* Wraps the original (0x004eaaf0), which moves the explosion sprites, for what we add once per race frame. By now the
 * cars and the camera are where this frame shows them. */
void C2_HOOK_FASTCALL MungeExplosions(void) {
    MungeExplosions__original();
    UpdateFireLights(); /* after the original: the lights follow the sprites of this frame */
    UpdateCarLights();
    UpdateEyeCover();
}

/* The SDL3 GPU renderer is about to open: each mod that needs it reads its switches and says what it asks for. */
void C2_HOOK_FASTCALL Mods_GpuRendererOpens(struct tGpu_options* pOptions) {
    Lights_RendererOpens();
    EyeAdaptation_RendererOpens(pOptions);
}
