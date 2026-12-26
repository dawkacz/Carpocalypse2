/* Sun shadows in the SDL3 GPU renderer: see gpu_sun_shadows.h. */
#include "sun_shadows/gpu_sun_shadows.h"

#include "sun_shadows/shadow_math.h"

#include <string.h>

static SDL_GPUTexture* gMap;
static SDL_GPUTexture* gNo_map; /* 1x1 */
static SDL_GPUSampler* gSampler;
static SDL_GPUGraphicsPipeline* gPipeline;
static int gSize;

/* The view ahead has a sun, and a map for its shadows. */
static int gSun;
static float gLight[3]; /* view-space direction towards the track's light */
static float gUp[3];    /* view-space up of the world */
static int gUp_known;
/* View space -> clip of the two parts, for the current scene once it is aimed. */
static br_matrix4 gNear;
static br_matrix4 gFar;
/* gFar is that of this scene or an earlier one. */
static int gAimed_once;

int C2_HOOK_FASTCALL GpuSunShadows_Open(HVIDEO hVideo) {
    SDL_GPUSamplerCreateInfo si = {0};
    SDL_GPUTextureCreateInfo ti = {0};
    SDL_GPUGraphicsPipelineCreateInfo ci;

    si.min_filter = SDL_GPU_FILTER_LINEAR; /* the graphics card compares with 2x2 texels, and blends the answers */
    si.mag_filter = SDL_GPU_FILTER_LINEAR;
    si.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
    si.address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    si.address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    si.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    si.enable_compare = true;
    si.compare_op = SDL_GPU_COMPAREOP_LESS_OR_EQUAL;
    gSampler = SDL3_CreateGPUSampler(hVideo->device, &si);

    /* D16 is the one depth format every SDL3 GPU backend can both render and sample. */
    ti.type = SDL_GPU_TEXTURETYPE_2D;
    ti.format = SDL_GPU_TEXTUREFORMAT_D16_UNORM;
    ti.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
    ti.width = 1;
    ti.height = 1;
    ti.layer_count_or_depth = 1;
    ti.num_levels = 1;
    ti.sample_count = SDL_GPU_SAMPLECOUNT_1;
    gNo_map = SDL3_CreateGPUTexture(hVideo->device, &ti);
    if (gSampler == NULL || gNo_map == NULL) {
        return 0;
    }

    gSize = SDL3GPUREND_Options()->sun_shadow_map;
    if (gSize <= 0) {
        gSize = 0;
        return 1;
    }
    ti.width = (Uint32)gSize * 2;
    ti.height = (Uint32)gSize * 2;
    gMap = SDL3_CreateGPUTexture(hVideo->device, &ti);

    GpuEffects_DepthPipeline(hVideo, &ci);
    ci.rasterizer_state.enable_depth_bias = true;
    /* Small and clamped: a large slope bias on faces steep to the light pushed a box's depth far behind
     * it, so its shadow started away from its base and looked shifted (peter-panning). */
    ci.rasterizer_state.depth_bias_constant_factor = 2.0f;
    ci.rasterizer_state.depth_bias_slope_factor = 1.0f;
    ci.rasterizer_state.depth_bias_clamp = 0.0005f;
    gPipeline = SDL3_CreateGPUGraphicsPipeline(hVideo->device, &ci);

    if (gMap == NULL || gPipeline == NULL) {
        /* Not fatal: the game still runs, with only its own shadows. */
        BrLogPrintf("SDL3GPU: sun shadows unavailable (%s)\n", SDL_GetError());
        if (gPipeline != NULL) {
            SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, gPipeline);
            gPipeline = NULL;
        }
        if (gMap != NULL) {
            SDL3_ReleaseGPUTexture(hVideo->device, gMap);
            gMap = NULL;
        }
        gSize = 0;
    } else {
        BrLogPrintf("SDL3GPU: sun shadows on, 2 cascades of %dx%d\n", gSize, gSize);
    }
    return 1;
}

void C2_HOOK_FASTCALL GpuSunShadows_Close(HVIDEO hVideo) {
    if (gPipeline != NULL) {
        SDL3_ReleaseGPUGraphicsPipeline(hVideo->device, gPipeline);
        gPipeline = NULL;
    }
    if (gMap != NULL) {
        SDL3_ReleaseGPUTexture(hVideo->device, gMap);
        gMap = NULL;
    }
    if (gNo_map != NULL) {
        SDL3_ReleaseGPUTexture(hVideo->device, gNo_map);
        gNo_map = NULL;
    }
    if (gSampler != NULL) {
        SDL3_ReleaseGPUSampler(hVideo->device, gSampler);
        gSampler = NULL;
    }
    gSize = 0;
    gSun = 0;
    gAimed_once = 0;
}

int C2_HOOK_FASTCALL GpuSunShadows_MapSize(void) {
    return gSize;
}

SDL_GPUGraphicsPipeline* C2_HOOK_FASTCALL GpuSunShadows_MapPipeline(void) {
    return gPipeline;
}

void C2_HOOK_FASTCALL GpuSunShadows_Bind(HVIDEO hVideo, int pMap) {
    SDL_GPUTextureSamplerBinding binding;

    if (hVideo->currentPass == NULL || gSampler == NULL) {
        return;
    }
    binding.texture = pMap && gMap != NULL ? gMap : gNo_map;
    binding.sampler = gSampler;
    SDL3_BindGPUFragmentSamplers(hVideo->currentPass, SDL3GPUREND_FRAGMENT_SAMPLER_SLOT + 1, &binding, 1);
}

int C2_HOOK_FASTCALL GpuSunShadows_SceneBegins(const shader_data_scene* pScene, const br_matrix34* pView_to_world) {
    uint32_t i;

    gSun = 0;
    gUp_known = pView_to_world != NULL;
    if (gMap == NULL) {
        return 0;
    }
    if (gUp_known) {
        /* column 1 of view -> world is the world's up as seen from the view */
        gUp[0] = pView_to_world->m[0][1];
        gUp[1] = pView_to_world->m[1][1];
        gUp[2] = pView_to_world->m[2][1];
    }
    for (i = 0; i < pScene->num_lights && i < SHADER_MAX_LIGHTS; i++) {
        const shader_data_light* light = &pScene->lights[i];

        /* The first directional one: not ambient (colour.w), and without a position (position.w), as in brender.vert.glsl. */
        if (light->colour.v[3] != 0.f || light->position.v[3] != 0.f) {
            continue;
        }
        if (light->direction.v[0] == 0.f && light->direction.v[1] == 0.f && light->direction.v[2] == 0.f) {
            continue;
        }
        memcpy(gLight, light->direction.v, sizeof(gLight));
        gSun = 1;
        break;
    }
    return gSun;
}

void C2_HOOK_FASTCALL GpuSunShadows_ModelData(shader_data_mods* pMods) {
    if (gSun) {
        pMods->shadow_matrix = gNear;
        pMods->shadow_matrix_far = gFar;
        pMods->shadow_mode = SHADOW_MODE_RECEIVE;
    }
}

/* The half-width of the near part in view units, for a camera that sees as far as pFar. */
static float NearRange(float pFar) {
    const tGpu_options* options = SDL3GPUREND_Options();

    if (!(pFar > 0.f)) {
        return 0.f;
    }
    if (options->sun_shadow_range > 0.f) {
        return options->sun_shadow_range;
    }
    /* From the game's own far plane: a longer draw distance must not blur the near shadows. */
    return pFar / (options->draw_distance > 1.f ? options->draw_distance : 1.f) * C2_SHADOW_RANGE_OF_FAR;
}

/* The world's up by vote, for a scene that does not tell: every column of the track is drawn with the same model-view (the
 * world's), while each car or prop has its own. So the Y row that most draws share is the world's up. (That of the largest draw
 * could be a tilted car's, and the sun would swing as it moved.) */
static const float* UpByVote(const tGpu_draw* pDraws, int pCount) {
    int candidates[8];
    int votes[8];
    int count = 0;
    int best = 0;
    int i;
    int k;

    for (i = 0; i < pCount; i++) {
        for (k = 0; k < count; k++) {
            if (memcmp(pDraws[candidates[k]].model.model_view.m[1], pDraws[i].model.model_view.m[1], 3 * sizeof(float)) == 0) {
                break;
            }
        }
        if (k < count) {
            votes[k]++;
        } else if (count < 8) {
            candidates[count] = i;
            votes[count++] = 1;
        }
    }
    for (k = 1; k < count; k++) {
        if (votes[k] > votes[best]) {
            best = k;
        }
    }
    return pDraws[candidates[best]].model.model_view.m[1];
}

int C2_HOOK_FASTCALL GpuSunShadows_Aim(const tGpu_draw* pDraws, int pCount, float pFar) {
    static float logged_range = -1.f;
    float range = NearRange(pFar);
    float near_map[16];
    float far_map[16];
    float sun[3];

    if (!gSun || pCount == 0) {
        gSun = 0;
        return 0;
    }
    if (range != logged_range && range > 0.f) {
        logged_range = range;
        BrLogPrintf("SDL3GPU: sun shadow box %.2f view units (far plane %.2f)\n", range, pFar);
    }
    gSun = range > 0.f && C2ShadowSunDirection(gLight, gUp_known ? gUp : UpByVote(pDraws, pCount), sun)
        && C2ShadowMatrix(sun, range, near_map)
        && C2ShadowMatrixAhead(sun, pFar * C2_SHADOW_FAR_RANGE_OF_FAR, C2_SHADOW_AHEAD, far_map);
    if (gSun) {
        memcpy(&gNear, near_map, sizeof(near_map));
        memcpy(&gFar, far_map, sizeof(far_map));
        gAimed_once = 1;
    }
    return gSun;
}

void C2_HOOK_FASTCALL GpuSunShadows_Aimed(shader_data_mods* pMods) {
    if (gSun) {
        pMods->shadow_matrix = gNear;
        pMods->shadow_matrix_far = gFar;
    } else {
        pMods->shadow_mode = SHADOW_MODE_OFF; /* the map is that of an earlier scene */
    }
}

int C2_HOOK_FASTCALL GpuSunShadows_BeginMap(HVIDEO hVideo) {
    SDL_GPUDepthStencilTargetInfo depth;

    GpuEffects_ClearedDepth(&depth, gMap, 1);
    hVideo->currentPass = SDL3_BeginGPURenderPass(hVideo->commandBuffer, NULL, 0, &depth);
    return hVideo->currentPass != NULL;
}

void C2_HOOK_FASTCALL GpuSunShadows_DrawMap(HVIDEO hVideo) {
    SDL_GPUViewport viewport = { 0.f, 0.f, (float)gSize, (float)gSize, 0.f, 1.f };

    SDL3_SetGPUViewport(hVideo->currentPass, &viewport);
    GpuEffects_DrawDepth(hVideo, gPipeline, SHADOW_MODE_CASTER, NULL, NULL, 0);
    viewport.x = (float)gSize;
    SDL3_SetGPUViewport(hVideo->currentPass, &viewport);
    GpuEffects_DrawDepth(hVideo, gPipeline, SHADOW_MODE_CASTER, &gFar, NULL, 0);
}

int C2_HOOK_FASTCALL GpuSunShadows_CastsIntoView(const state_matrix* pMatrices, const br_bounds3_f* pBounds) {
    const br_matrix34* model_to_view = &pMatrices->model_to_view;
    float far_plane = GpuEffects_FarPlane(&pMatrices->view_to_screen);
    float half[3];
    float centre[3];
    float radius;
    float scale = 0.f;
    int i;

    if (!gSun) {
        return 0;
    }
    /* The bounding sphere, in view space. */
    for (i = 0; i < 3; i++) {
        const br_scalar* row = model_to_view->m[i];
        float length = row[0] * row[0] + row[1] * row[1] + row[2] * row[2];

        if (length > scale) {
            scale = length; /* the largest scale of an axis, squared */
        }
        half[i] = (pBounds->max.v[i] - pBounds->min.v[i]) * 0.5f;
    }
    for (i = 0; i < 3; i++) { /* BRender's row vectors: view = model * model_to_view */
        centre[i] = model_to_view->m[0][i] * (pBounds->min.v[0] + half[0]) + model_to_view->m[1][i] * (pBounds->min.v[1] + half[1])
            + model_to_view->m[2][i] * (pBounds->min.v[2] + half[2]) + model_to_view->m[3][i];
    }
    radius = sqrtf(scale * (half[0] * half[0] + half[1] * half[1] + half[2] * half[2]));

    /* Shadows can land anywhere up to the far plane, so the far part of the map decides: that of the last scene, because this
     * one's is not aimed yet, with some slack for the camera's motion. */
    if (gAimed_once) {
        return C2ShadowCasterInBox((const float*)&gFar, centre, radius, far_plane * C2_SHADOW_FAR_RANGE_OF_FAR, 0.1f);
    }
    return C2ShadowCasterInReach(centre, radius, NearRange(far_plane));
}
