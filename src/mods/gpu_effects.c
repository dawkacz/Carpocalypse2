/* The mods' part of the SDL3 GPU renderer, in the order in which it runs: see gpu_effects.h. */
#include "gpu_effects.h"

#include "ambient_occlusion/gpu_ambient_occlusion.h"
#include "eye_adaptation/gpu_eye_adaptation.h"
#include "lights/gpu_fire_shadows.h"
#include "sun_shadows/gpu_sun_shadows.h"

#include "c2_fn.h"

#include <stdlib.h>
#include <string.h>

/* The current scene is the view ahead: not the mirror, a menu, or 2D. */
static int gView_ahead;
/* The current frame has drawn one. */
static int gView_ahead_drawn;
/* The draws of the current scene wait for its end. */
static int gWaiting;
static tGpu_draw* gDraws;
static int gDraw_count;
static int gDraw_capacity;

void C2_HOOK_FASTCALL GpuEffects_DepthPipeline(HVIDEO hVideo, SDL_GPUGraphicsPipelineCreateInfo* pInfo) {
    memset(pInfo, 0, sizeof(*pInfo));
    pInfo->vertex_shader = hVideo->brenderVertShader;
    pInfo->fragment_shader = hVideo->brenderFragShader;
    pInfo->vertex_input_state = *SDL3GPUREND_BrenderVertexInput();
    pInfo->primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    pInfo->rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    pInfo->rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    pInfo->rasterizer_state.front_face = SDL_GPU_FRONTFACE_CLOCKWISE;
    pInfo->rasterizer_state.enable_depth_clip = true;
    pInfo->multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
    pInfo->depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_LESS;
    pInfo->depth_stencil_state.enable_depth_test = true;
    pInfo->depth_stencil_state.enable_depth_write = true;
    pInfo->target_info.depth_stencil_format = SDL_GPU_TEXTUREFORMAT_D16_UNORM;
    pInfo->target_info.has_depth_stencil_target = true;
}

void C2_HOOK_FASTCALL GpuEffects_ClearedDepth(SDL_GPUDepthStencilTargetInfo* pTarget, SDL_GPUTexture* pTexture) {
    memset(pTarget, 0, sizeof(*pTarget));
    pTarget->texture = pTexture;
    pTarget->clear_depth = 1.0f;
    pTarget->load_op = SDL_GPU_LOADOP_CLEAR;
    /* Also when nothing reads it: with DONT_CARE the pass of ambient occlusion reset the driver (GTX 1070, 3D WIDTH ZT
     * Violation). */
    pTarget->store_op = SDL_GPU_STOREOP_STORE;
    pTarget->stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
    pTarget->stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
}

float C2_HOOK_FASTCALL GpuEffects_FarPlane(const br_matrix4* pProjection) {
    /* BRender's row vectors: z' = A z + B, w' = -z */
    float A = pProjection->m[2][2];
    float B = pProjection->m[3][2];

    return A != -1.f ? B / (A + 1.f) : 0.f;
}

/* Binds what the shaders of the mods look at. They declare all of it, so every pass needs something bound, also with every
 * effect off. pMap: the shadow map holds this scene; pOcclusion: so does the depth texture of ambient occlusion. */
static void BindTextures(HVIDEO hVideo, int pMap, int pOcclusion) {
    GpuSunShadows_Bind(hVideo, pMap);
    GpuAmbientOcclusion_Bind(hVideo, pOcclusion);
}

/* Both effects pause the frame's pass, and go on with its depth. */
static void UpdateKeepDepth(HVIDEO hVideo) {
    hVideo->keepDepth = GpuSunShadows_MapSize() || GpuAmbientOcclusion_HasTargets();
}

/* The renderer has its shaders: pipelines, samplers and maps of a fixed size. *pOpened becomes 0 when the shaders could not
 * run at all; an effect that the graphics card cannot do is only off. */
void C2_HOOK_FASTCALL GpuEffects_Open(HVIDEO hVideo, int* pOpened) {
    *pOpened = GpuSunShadows_Open(hVideo) && GpuAmbientOcclusion_Open(hVideo);
    UpdateKeepDepth(hVideo);
}

void C2_HOOK_FASTCALL GpuEffects_Close(HVIDEO hVideo) {
    GpuAmbientOcclusion_Close(hVideo);
    GpuSunShadows_Close(hVideo);
    GpuEyeAdaptation_Reset();
    free(gDraws);
    gDraws = NULL;
    gDraw_count = gDraw_capacity = 0;
    gView_ahead = gView_ahead_drawn = gWaiting = 0;
}

/* The same for what is as large as the picture. These come and go with the size of the window. */
void C2_HOOK_FASTCALL GpuEffects_OpenTargets(HVIDEO hVideo) {
    GpuAmbientOcclusion_OpenTargets(hVideo);
    UpdateKeepDepth(hVideo);
}

void C2_HOOK_FASTCALL GpuEffects_CloseTargets(HVIDEO hVideo) {
    GpuAmbientOcclusion_CloseTargets(hVideo);
    UpdateKeepDepth(hVideo);
}

/* A pass on the frame starts, with nothing bound. */
void C2_HOOK_FASTCALL GpuEffects_PassBegins(HVIDEO hVideo) {
    BindTextures(hVideo, 1, 0);
}

/* A scene starts, with its lights and its target known. */
void C2_HOOK_FASTCALL GpuEffects_SceneBegins(HVIDEO hVideo, br_renderer* pRenderer, br_device_pixelmap* pTarget) {
    const state_stack* state = pRenderer->state.current;
    const br_matrix34* view_to_world = NULL;

    gDraw_count = 0;
    gWaiting = 0;
    /* Only the view ahead: as large as the screen, and with a depth buffer. */
    gView_ahead = pTarget != NULL && pTarget == hVideo->primaryColourTarget
        && (state->valid & BR_STATE_OUTPUT) && state->output.depth != NULL;
    if (!gView_ahead) {
        return;
    }
    gView_ahead_drawn = 1;
    if (state->matrix.view_to_environment_hint != BRT_DONT_CARE) {
        view_to_world = &state->matrix.view_to_environment; /* the game makes the world its environment */
    }
    if (GpuAmbientOcclusion_IsOn()) {
        gWaiting = 1;
    }
    if (GpuFireShadows_SceneBegins(&hVideo->sceneData)) {
        gWaiting = 1;
    }
    if (GpuSunShadows_SceneBegins(&hVideo->sceneData, view_to_world)) {
        gWaiting = 1;
    }
}

void C2_HOOK_FASTCALL GpuEffects_SceneEnds(void) {
    gView_ahead = 0;
    gWaiting = 0;
}

/* BRender asks whether a model is in view, and the renderer has said no (BRT_REJECT). One that casts a shadow into the view
 * has to be drawn all the same. The graphics card clips it out of the frame. */
void C2_HOOK_FASTCALL GpuEffects_OutOfView(br_renderer* pRenderer, const br_bounds3_f* pBounds, br_token* pAnswer) {
    if (gView_ahead && GpuSunShadows_CastsIntoView(&pRenderer->state.current->matrix, pBounds)) {
        *pAnswer = BRT_PARTIAL;
    }
}

/* The sky (DepthEffectSky in depth.c) is moved onto the camera in every frame. It is a backdrop at the far plane, not a
 * surface in the world: no shadows, no light of a fire. */
static int IsBackdrop(const shader_data_model* pModel) {
    const float* origin = pModel->model_view.m[3];

    return origin[0] * origin[0] + origin[1] * origin[1] + origin[2] * origin[2] < 1e-4f;
}

/* What the shaders have to know about a draw. Anything without a depth test is no part of the 3D view (HUD, dimmed areas). */
void C2_HOOK_FASTCALL GpuEffects_ModelData(shader_data_model* pModel, int pBlended, int pDepth_off) {
    shader_data_mods* mods = ModsOfModel(pModel);

    if (!gView_ahead || pDepth_off) {
        return;
    }
    mods->exposure_boost = GpuEyeAdaptation_Boost();
    mods->scene_grade = SDL3GPUREND_Options()->grading ? 1.f : 0.f;
    if (IsBackdrop(pModel)) {
        return;
    }
    /* Fires light everything but blended surfaces: their own sprites would light their faint texels into a visible quad. */
    mods->fire_glow = !pBlended;
    GpuSunShadows_ModelData(mods);
}

/* Keeps a draw for the end of the scene, when an effect needs that. *pKept: the caller does not have to draw it.
 *
 * Every draw is kept in the game's order, the solid ones as casters. Drawing the maps at the first blended draw instead left
 * everything after it out of them, so shadows came and went with the order of the track's columns as the camera turned. */
void C2_HOOK_FASTCALL GpuEffects_KeepDraw(const sdl3_draw* pDraw, const shader_data_model* pModel, const sdl3_groupinfo* pGroup, int pBlended, int pDepth_off, int* pKept) {
    tGpu_draw* draw;

    if (!gWaiting) {
        return;
    }
    if (gDraw_count == gDraw_capacity) {
        int capacity = gDraw_capacity != 0 ? gDraw_capacity * 2 : 64;
        tGpu_draw* grown = realloc(gDraws, capacity * sizeof(*grown));

        if (grown == NULL) {
            return;
        }
        gDraws = grown;
        gDraw_capacity = capacity;
    }
    draw = &gDraws[gDraw_count++];
    draw->draw = *pDraw;
    draw->model = *pModel;
    draw->caster = !pBlended && !pDepth_off && !IsBackdrop(pModel);
    GpuFireShadows_Bound(pGroup->group, &pModel->model_view, draw->bound);
    *pKept = 1;
}

void C2_HOOK_FASTCALL GpuEffects_DrawDepth(HVIDEO hVideo, SDL_GPUGraphicsPipeline* pPipeline, uint32_t pMode, const br_matrix4* pMatrix, tGpu_draw_filter* pFilter, int pPart) {
    static const float not_known[4] = { 0.f, 0.f, 0.f, -1.f };
    int i;

    SDL3GPUREND_ResetBindCache(hVideo);
    BindTextures(hVideo, 0, 0); /* a target cannot be looked at */
    for (i = 0; i < gDraw_count + hVideo->transparentCount; i++) {
        int kept = i < gDraw_count;
        const sdl3_deferred_draw* blended = kept ? NULL : &hVideo->transparent[i - gDraw_count];
        const sdl3_draw* draw = kept ? &gDraws[i].draw : &blended->draw;
        shader_data_model model;

        if (kept ? !gDraws[i].caster : blended->model.alpha < 0.99f) {
            continue;
        }
        if (pFilter != NULL && !pFilter(kept ? gDraws[i].bound : not_known, pPart)) {
            continue;
        }
        model = kept ? gDraws[i].model : blended->model;
        ModsOfModel(&model)->shadow_mode = pMode;
        if (pMatrix != NULL) {
            ModsOfModel(&model)->shadow_matrix = *pMatrix;
        }
        SDL3GPUREND_Draw(hVideo, pPipeline, draw, &model);
    }
}

/* Draws what waits, at the end of the scene or before something that has to stay on top of it: first the depth maps, then the
 * frame with them. */
void C2_HOOK_FASTCALL GpuEffects_DrawKept(HVIDEO hVideo) {
    int sun = 0;
    int fire = 0;
    int occlusion = 0;
    int i;

    if (!gWaiting) {
        return;
    }
    gWaiting = 0; /* the rest of the scene is drawn at once */
    if (hVideo->currentPass == NULL || hVideo->commandBuffer == NULL) {
        gDraw_count = 0;
    }
    if (gDraw_count != 0) {
        /* The far plane is only known from the draws: the game leaves the scene's at 0. */
        sun = GpuSunShadows_Aim(gDraws, gDraw_count, GpuEffects_FarPlane(&gDraws[0].model.projection));
        fire = GpuFireShadows_Light();
        occlusion = GpuAmbientOcclusion_Aim(hVideo);
    } else {
        GpuSunShadows_Aim(NULL, 0, 0.f);
    }

    /* Where the maps look is known now, and was not when the draws were made. */
    for (i = 0; i < gDraw_count; i++) {
        shader_data_mods* mods = ModsOfModel(&gDraws[i].model);

        GpuSunShadows_Aimed(mods);
        mods->fire_shadow = fire;
        /* Only what is in the depth texture. Anything else (glass, water, sparks) would be shaded by what is behind it. */
        if (occlusion && gDraws[i].caster) {
            GpuAmbientOcclusion_ModelData(mods);
        }
    }
    for (i = 0; i < hVideo->transparentCount; i++) {
        shader_data_mods* mods = ModsOfModel(&hVideo->transparent[i].model);

        GpuSunShadows_Aimed(mods);
        mods->fire_shadow = fire;
    }

    if (sun || fire || occlusion) {
        SDL3GPUREND_PausePass(hVideo);
        if ((sun || fire) && GpuSunShadows_BeginMap(hVideo)) {
            if (sun) {
                GpuSunShadows_DrawMap(hVideo);
            }
            if (fire) {
                GpuFireShadows_DrawMap(hVideo, GpuSunShadows_MapPipeline(), GpuSunShadows_MapSize());
            }
            SDL3GPUREND_PausePass(hVideo);
        }
        if (occlusion) {
            GpuAmbientOcclusion_DrawDepth(hVideo);
        }
        if (!SDL3GPUREND_ResumePass(hVideo)) {
            return;
        }
        BindTextures(hVideo, sun || fire, occlusion);
    }
    for (i = 0; i < gDraw_count; i++) {
        SDL3GPUREND_Draw(hVideo, gDraws[i].draw.pipeline, &gDraws[i].draw, &gDraws[i].model);
    }
    gDraw_count = 0;
}

/* The frame is about to be shown. */
void C2_HOOK_FASTCALL GpuEffects_FrameEnds(void) {
    GpuEyeAdaptation_FrameEnds(gView_ahead_drawn);
    gView_ahead_drawn = 0;
}
