/* Texture filtering: see texture_filtering.h and MOD.md. */
#include "texture_filtering/texture_filtering.h"

#include "mods.h"

#include "render/sdl3gpurend/gpu_options.h"

#include "c2_fn.h"

#include <stdlib.h>

/* The plain whole number that a text is, 0 when it is none. */
static int PlainNumber(const char* pText) {
    int value = 0;

    while (*pText >= '0' && *pText <= '9' && value <= 100000) { /* no larger: it must not overflow */
        value = value * 10 + (*pText - '0');
        pText++;
    }
    return *pText == '\0' ? value : 0;
}

int C2_HOOK_FASTCALL ParseAnisotropy(const char* pText) {
    int value;

    if (pText == NULL || *pText == '\0') {
        return C2_ANISOTROPY_DEFAULT;
    }
    value = PlainNumber(pText);
    if (value <= 1) {
        return 0;
    }
    return value > 16 ? 16 : value;
}

int C2_HOOK_FASTCALL ParseMultisampling(const char* pText) {
    int value;
    int samples;

    if (pText == NULL || *pText == '\0') {
        return C2_MSAA_DEFAULT;
    }
    value = PlainNumber(pText);
    for (samples = 8; samples > value; samples /= 2) {
    }
    return samples > 1 ? samples : 0;
}

void C2_HOOK_FASTCALL TextureFiltering_GlRendererOpens(int* pLevel) {
    *pLevel = Mods_SwitchedOn("C2_ANISOTROPY") ? ParseAnisotropy(getenv("C2_ANISOTROPY")) : 0;
}

void C2_HOOK_FASTCALL TextureFiltering_RendererOpens(tGpu_options* pOptions) {
    pOptions->mipmaps = Mods_SwitchedOn("C2_MIPMAPS");
    pOptions->samples = Mods_SwitchedOn("C2_MSAA") ? ParseMultisampling(getenv("C2_MSAA")) : 0;
    TextureFiltering_GlRendererOpens(&pOptions->anisotropy);
}
