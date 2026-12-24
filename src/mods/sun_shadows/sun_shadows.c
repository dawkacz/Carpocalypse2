/* Sun shadows: see sun_shadows.h and MOD.md. */
#include "sun_shadows/sun_shadows.h"

#include "mods.h"

#include "sdl3/gpu_options.h"

#include "brucetrk.h"
#include "c2_fn.h"
#include "graphics.h"

#include <stdlib.h>

int gSun_shadows_on;

int C2_HOOK_FASTCALL ParseSunShadowMap(const char* pText) {
    const char* p = pText;
    int value = 0;
    int size;

    if (p == NULL || *p == '\0') {
        return C2_SUN_SHADOW_MAP_DEFAULT;
    }
    while (*p >= '0' && *p <= '9' && value <= 100000) { /* no larger: it must not overflow */
        value = value * 10 + (*p - '0');
        p++;
    }
    if (*p != '\0' || value == 0) {
        return 0;
    }
    if (value < 512) {
        return C2_SUN_SHADOW_MAP_DEFAULT;
    }
    for (size = 512; size * 2 <= value && size < 8192; size *= 2) {
    }
    return size;
}

void C2_HOOK_FASTCALL SunShadows_RendererOpens(tGpu_options* pOptions) {
    const char* range = getenv("C2_SHADOW_RANGE");

    pOptions->sun_shadow_map = Mods_SwitchedOn("C2_SHADOWS") ? ParseSunShadowMap(getenv("C2_SHADOWS")) : 0;
    pOptions->sun_shadow_range = range != NULL ? (float)atof(range) : 0.f;
    /* shortcut: if the renderer then has no memory for the map, cars have no shadow at all. It would have to say so. */
    gSun_shadows_on = pOptions->sun_shadow_map > 0;
}

/* Wraps the original (0x004e74d0), which draws the flat shadows of cars: with both kinds a car would have two shadows. */
void C2_HOOK_FASTCALL RenderShadows(br_actor* pWorld, tTrack_spec* pTrack_spec, br_actor* pCamera, br_matrix34* pCamera_to_world_transform) {
    if (gSun_shadows_on) {
        return;
    }
    RenderShadows__original(pWorld, pTrack_spec, pCamera, pCamera_to_world_transform);
}

void C2_HOOK_FASTCALL WidenColumnRange(tU8* pMin, tU8* pMax, int pCentre, int pExtra, int pCount) {
    int lo = pCentre - pExtra;
    int hi = pCentre + pExtra;

    if (lo < 0) {
        lo = 0;
    }
    if (hi > pCount - 1) {
        hi = pCount - 1;
    }
    if (lo < *pMin) {
        *pMin = (tU8)lo;
    }
    if (hi > *pMax) {
        *pMax = (tU8)hi;
    }
}

void C2_HOOK_FASTCALL SunShadows_WidenColumns(tU8* pMin_x, tU8* pMax_x, tU8* pMin_z, tU8* pMax_z, float pReach, br_matrix34* pCamera_to_world, tTrack_spec* pTrack_spec) {
    tU8 column_x;
    tU8 column_z;

    if (!gSun_shadows_on) {
        return;
    }
    /* An overhead sign or a building behind the camera is out of view, but its shadow need not be. The far part of the
     * shadows reaches as far as the camera sees (render/commonrend/shadowmath.h). The renderer drops the objects whose
     * shadow cannot land there. */
    XZToColumnXZ(&column_x, &column_z, pCamera_to_world->m[3][0], pCamera_to_world->m[3][2], pTrack_spec);
    WidenColumnRange(pMin_x, pMax_x, column_x, (int)(pReach / pTrack_spec->column_size_x) + 1, pTrack_spec->ncolumns_x);
    WidenColumnRange(pMin_z, pMax_z, column_z, (int)(pReach / pTrack_spec->column_size_z) + 1, pTrack_spec->ncolumns_z);
}
