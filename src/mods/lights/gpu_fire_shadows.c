/* Shadows of a fire in the SDL3 GPU renderer: see gpu_fire_shadows.h. */
#include "lights/gpu_fire_shadows.h"

#include "lights/fire_shadow_math.h"
#include "sun_shadows/gpu_sun_shadows.h"

#include <string.h>

static int gLight;         /* 1 + index in the scene's lights, 0 for none */
static float gPosition[3]; /* in view space */
static float gRadius;      /* how far it reaches */

int C2_HOOK_FASTCALL GpuFireShadows_SceneBegins(const shader_data_scene* pScene) {
    float best = 0.f;
    uint32_t i;

    gLight = 0;
    if (!GpuSunShadows_MapSize()) {
        return 0;
    }
    for (i = 0; i < pScene->num_lights && i < SHADER_MAX_LIGHTS; i++) {
        const shader_data_light* light = &pScene->lights[i];
        const float* position = light->position.v;
        float reach = light->iclq.v[3];
        float score;

        /* Point lights only (headlights are spots), and big ones (not brake lights). */
        if (light->colour.v[3] != 0.f || position[3] == 0.f || light->spot_angles.v[0] != 0.f || light->spot_angles.v[1] != 0.f
            || reach < C2_FIRE_SHADOW_MIN_RADIUS) {
            continue;
        }
        /* how far it reaches past the camera */
        score = reach - sqrtf(position[0] * position[0] + position[1] * position[1] + position[2] * position[2]);
        if (score > best) {
            best = score;
            gLight = (int)i + 1;
            memcpy(gPosition, position, sizeof(gPosition));
            gRadius = reach;
        }
    }
    return gLight != 0;
}

int C2_HOOK_FASTCALL GpuFireShadows_Light(void) {
    return gLight;
}

void C2_HOOK_FASTCALL GpuFireShadows_Bound(const struct v11group* pGroup, const br_matrix4* pModel_view, float pBound[4]) {
    float lo[3];
    float hi[3];
    float centre[3];
    float radius2 = 0.f;
    float scale = 0.f;
    int i;
    int k;

    pBound[0] = pBound[1] = pBound[2] = 0.f;
    pBound[3] = -1.f;
    if (gLight == 0 || pGroup->nvertices == 0) {
        return;
    }
    for (k = 0; k < 3; k++) {
        lo[k] = hi[k] = pGroup->vertices[0].p.v[k];
    }
    for (i = 1; i < pGroup->nvertices; i++) {
        for (k = 0; k < 3; k++) {
            float x = pGroup->vertices[i].p.v[k];

            lo[k] = x < lo[k] ? x : lo[k];
            hi[k] = x > hi[k] ? x : hi[k];
        }
    }
    for (k = 0; k < 3; k++) {
        const float* row = pModel_view->m[k];
        float length = row[0] * row[0] + row[1] * row[1] + row[2] * row[2];

        centre[k] = (lo[k] + hi[k]) * 0.5f;
        radius2 += (hi[k] - centre[k]) * (hi[k] - centre[k]);
        scale = length > scale ? length : scale; /* the largest scale of an axis, squared */
    }
    for (k = 0; k < 3; k++) { /* BRender's row vectors: view = model * model_view */
        pBound[k] = centre[0] * pModel_view->m[0][k] + centre[1] * pModel_view->m[1][k] + centre[2] * pModel_view->m[2][k]
            + pModel_view->m[3][k];
    }
    pBound[3] = sqrtf(radius2 * scale);
}

/* tGpu_draw_filter: whether a draw shows in one of the six directions. */
static int ShowsInFace(const float pBound[4], int pFace) {
    return C2FireCasterInFace(pFace, gPosition, gRadius, pBound, pBound[3]);
}

void C2_HOOK_FASTCALL GpuFireShadows_DrawMap(HVIDEO hVideo, SDL_GPUGraphicsPipeline* pPipeline, int pSize) {
    float cell = (float)(pSize / 2); /* 4 x 2 of them */
    int i;

    for (i = 0; i < 6; i++) {
        SDL_GPUViewport viewport = { (float)(i % 4) * cell, (float)pSize + (float)(i / 4) * cell, cell, cell, 0.f, 1.f };
        br_matrix4 face;

        if (!C2FireFaceMatrix(i, gPosition, C2_FIRE_SHADOW_NEAR, gRadius, (float*)&face)) {
            return;
        }
        SDL3_SetGPUViewport(hVideo->currentPass, &viewport);
        GpuEffects_DrawDepth(hVideo, pPipeline, SHADOW_MODE_FIRE_CASTER, &face, ShowsInFace, i);
    }
}
