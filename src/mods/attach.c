/* Where several mods attach to the same place (src/overrides.h): each place calls them in a fixed order. */
#include "ambient_occlusion/ambient_occlusion.h"
#include "draw_distance/draw_distance.h"
#include "eye_adaptation/eye_adaptation.h"
#include "grading/grading.h"
#include "lights/lights.h"
#include "sun_shadows/sun_shadows.h"
#include "texture_filtering/texture_filtering.h"
#include "widescreen/widescreen.h"

#include "c2_fn.h"
#include "explosions.h"
#include "globvars.h"
#include "globvrpb.h"
#include "graphics.h"

#include "brender/brender.h"

/* Wraps the original (0x004e5680), which draws one view of the race. pYon_factor is 1 in every call of the original. */
void C2_HOOK_FASTCALL DoARenderPass(br_matrix34* pMat34, br_actor* pCamera, br_pixelmap* pColour, br_pixelmap* pDepth, float pYon_factor, int pShadows, int pEffects, int pEffects_extra) {
    /* Only the view ahead has effects: not the mirror, and not the textures that show what another camera sees. In a
     * cockpit it can be narrower than the screen, and then it stays as it is. */
    int whole_screen = pEffects && pColour->width == gBack_screen->width;

    /* The mirror reaches as far as the view ahead. The sky is rebuilt whenever the far plane changes, so with two
     * distances that would happen twice per frame. */
    if (whole_screen || gRendering_mirror) {
        pYon_factor *= gDraw_distance;
    }
    if (whole_screen) {
        Widescreen_BeginView(pCamera->type_data);
    }
    DoARenderPass__original(pMat34, pCamera, pColour, pDepth, pYon_factor, pShadows, pEffects, pEffects_extra);
    if (whole_screen) {
        Widescreen_EndView(pCamera->type_data);
    }
}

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
    DrawDistance_RendererOpens(pOptions);
    SunShadows_RendererOpens(pOptions);
    AmbientOcclusion_RendererOpens(pOptions);
    Grading_RendererOpens(pOptions);
    TextureFiltering_RendererOpens(pOptions);
}
