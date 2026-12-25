/* Grading: see grading.h and MOD.md. */
#include "grading/grading.h"

#include "mods.h"

#include "render/sdl3gpurend/gpu_options.h"

void C2_HOOK_FASTCALL Grading_RendererOpens(tGpu_options* pOptions) {
    pOptions->grading = Mods_SwitchedOn("C2_GRADING");
}
