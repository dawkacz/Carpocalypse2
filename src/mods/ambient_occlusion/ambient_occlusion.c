/* Ambient occlusion: see ambient_occlusion.h and MOD.md. */
#include "ambient_occlusion/ambient_occlusion.h"

#include "mods.h"

#include "render/sdl3gpurend/gpu_options.h"

void C2_HOOK_FASTCALL AmbientOcclusion_RendererOpens(tGpu_options* pOptions) {
    pOptions->ambient_occlusion = Mods_SwitchedOn("C2_SSAO");
}
