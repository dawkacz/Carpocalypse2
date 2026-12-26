/* Draw distance: see draw_distance.h and MOD.md. */
#include "draw_distance/draw_distance.h"

#include "mods.h"

#include "render/sdl3gpurend/gpu_options.h"

#include <stdlib.h>

float gDraw_distance = 1.f;

float C2_HOOK_FASTCALL ParseDrawDistance(const char* pText) {
    const char* p = pText;
    float value = 0.f;
    float frac = 0.1f;
    int digits = 0;

    if (p == NULL || *p == '\0') {
        return C2_DRAW_DISTANCE_DEFAULT;
    }
    while (*p >= '0' && *p <= '9') {
        value = value * 10.f + (float)(*p - '0');
        p++;
        digits++;
    }
    if (*p == '.') {
        p++;
        while (*p >= '0' && *p <= '9') {
            value += frac * (float)(*p - '0');
            frac *= 0.1f;
            p++;
            digits++;
        }
    }
    if (digits == 0 || *p != '\0' || value < 1.f) {
        return 1.f;
    }
    return value > 4.f ? 4.f : value;
}

void C2_HOOK_FASTCALL DrawDistance_RendererOpens(tGpu_options* pOptions) {
    gDraw_distance = Mods_SwitchedOn("C2_DRAW_DISTANCE") ? ParseDrawDistance(getenv("C2_DRAW_DISTANCE")) : 1.f;
    pOptions->draw_distance = gDraw_distance;
}
