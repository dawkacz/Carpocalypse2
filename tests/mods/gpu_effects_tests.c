/* Tests of the mods' part of the SDL3 GPU renderer (src/mods/gpu_effects.c, and gpu_*.c next to the mods): which draws an
 * effect applies to, the passes that a scene is drawn in, and the look of the original when nothing is asked for. Runs without
 * a graphics card: the renderer calls SDL through pointers (sdl3_dyn.h), and here they lead to functions that write down what
 * they are asked for. What the pictures look like is not checked. */
#include "gpu_effects.h"

#include "ambient_occlusion/ao_math.h"
#include "eye_adaptation/eye_math.h"
#include "lights/fire_shadow_math.h"

#include "c2_fn.h"

#include "test_harness.h"

#include <string.h>

/* What the renderer has asked SDL for, in order. */
typedef struct tPass {
    SDL_GPUTexture* colour; /* NULL: only depth */
    SDL_GPUTexture* depth;
    SDL_GPULoadOp colour_load;
    SDL_GPULoadOp depth_load;
    SDL_GPUStoreOp depth_store;
} tPass;

typedef struct tDrawn {
    int pass; /* index in gPasses */
    SDL_GPUGraphicsPipeline* pipeline;
    float alpha; /* tells the draws of a test apart */
    SDL_GPUViewport viewport;
    SDL_GPUTexture* textures[3];
    shader_data_mods mods;
} tDrawn;

static tPass gPasses[32];
static int gPass_count;
static tDrawn gDrawn[128];
static int gDrawn_count;
static int gCreated; /* textures, samplers and pipelines that are not released */
static Uint64 gTicks;
static shader_data_model gPushed;
static SDL_GPUGraphicsPipeline* gBound_pipeline;
static SDL_GPUTexture* gBound_textures[3];
static SDL_GPUViewport gBound_viewport;
static int gFail_pipelines; /* the graphics card can make none */
static int gFail_size;      /* nor a texture of this width */

/* A pointer that is not NULL and not any other one. */
static void* NewThing(void) {
    static char things[1024];
    static size_t count;

    gCreated++;
    return &things[++count % sizeof(things)];
}

static SDL_GPUTexture* SDLCALL FakeCreateTexture(SDL_GPUDevice* pDevice, const SDL_GPUTextureCreateInfo* pInfo) {
    return gFail_size != 0 && (int)pInfo->width == gFail_size ? NULL : NewThing();
}

static SDL_GPUSampler* SDLCALL FakeCreateSampler(SDL_GPUDevice* pDevice, const SDL_GPUSamplerCreateInfo* pInfo) {
    return NewThing();
}

static SDL_GPUGraphicsPipeline* SDLCALL FakeCreatePipeline(SDL_GPUDevice* pDevice, const SDL_GPUGraphicsPipelineCreateInfo* pInfo) {
    return gFail_pipelines ? NULL : NewThing();
}

static void SDLCALL FakeReleaseTexture(SDL_GPUDevice* pDevice, SDL_GPUTexture* pTexture) {
    gCreated--;
}

static void SDLCALL FakeReleaseSampler(SDL_GPUDevice* pDevice, SDL_GPUSampler* pSampler) {
    gCreated--;
}

static void SDLCALL FakeReleasePipeline(SDL_GPUDevice* pDevice, SDL_GPUGraphicsPipeline* pPipeline) {
    gCreated--;
}

static SDL_GPURenderPass* SDLCALL FakeBeginPass(SDL_GPUCommandBuffer* pBuffer, const SDL_GPUColorTargetInfo* pColours, Uint32 pCount, const SDL_GPUDepthStencilTargetInfo* pDepth) {
    tPass* pass = &gPasses[gPass_count++];

    pass->colour = pCount != 0 ? pColours[0].texture : NULL;
    pass->colour_load = pCount != 0 ? pColours[0].load_op : SDL_GPU_LOADOP_DONT_CARE;
    pass->depth = pDepth->texture;
    pass->depth_load = pDepth->load_op;
    pass->depth_store = pDepth->store_op;
    /* a pass starts with nothing bound */
    gBound_pipeline = NULL;
    memset(gBound_textures, 0, sizeof(gBound_textures));
    return (SDL_GPURenderPass*)pass;
}

static void SDLCALL FakeEndPass(SDL_GPURenderPass* pPass) {
}

static void SDLCALL FakeBindPipeline(SDL_GPURenderPass* pPass, SDL_GPUGraphicsPipeline* pPipeline) {
    gBound_pipeline = pPipeline;
}

static void SDLCALL FakeBindVertices(SDL_GPURenderPass* pPass, Uint32 pFirst, const SDL_GPUBufferBinding* pBindings, Uint32 pCount) {
}

static void SDLCALL FakeBindIndices(SDL_GPURenderPass* pPass, const SDL_GPUBufferBinding* pBinding, SDL_GPUIndexElementSize pSize) {
}

static void SDLCALL FakeBindSamplers(SDL_GPURenderPass* pPass, Uint32 pFirst, const SDL_GPUTextureSamplerBinding* pBindings, Uint32 pCount) {
    gBound_textures[pFirst] = pBindings[0].texture;
}

static void SDLCALL FakePushUniforms(SDL_GPUCommandBuffer* pBuffer, Uint32 pSlot, const void* pData, Uint32 pLength) {
    if (pSlot == SDL3GPUREND_MODEL_UNIFORM_SLOT) {
        memcpy(&gPushed, pData, sizeof(gPushed));
    }
}

static void SDLCALL FakeSetViewport(SDL_GPURenderPass* pPass, const SDL_GPUViewport* pViewport) {
    gBound_viewport = *pViewport;
}

static void SDLCALL FakeSetScissor(SDL_GPURenderPass* pPass, const SDL_Rect* pScissor) {
}

static void SDLCALL FakeDraw(SDL_GPURenderPass* pPass, Uint32 pIndices, Uint32 pInstances, Uint32 pFirst, Sint32 pVertex_offset, Uint32 pFirst_instance) {
    tDrawn* drawn = &gDrawn[gDrawn_count++];

    drawn->pass = gPass_count - 1;
    drawn->pipeline = gBound_pipeline;
    drawn->alpha = gPushed.alpha;
    drawn->viewport = gBound_viewport;
    memcpy(drawn->textures, gBound_textures, sizeof(drawn->textures));
    drawn->mods = *ModsOfModel(&gPushed);
}

static Uint64 SDLCALL FakeTicks(void) {
    return gTicks;
}

/* The renderer, as far as the effects look at it. The picture is 1280 x 720, and the view fills it. */
#define WIDTH 1280
#define HEIGHT 720
#define MAP_SIZE 512

static VIDEO gVideo;
static br_renderer gRenderer;
static state_stack gState;
static tGpu_options gOptions;
/* pictures that a scene can be drawn on, told apart by their address */
static int gScreen, gMirror, gScreen_depth;

/* The draws of the test scene, told apart by their alpha. */
#define ROAD 1.f      /* solid, 10 ahead of the camera */
#define ROCK 0.999f   /* solid, 10 behind the camera */
#define SKY 0.998f    /* solid, on the camera */
#define HUD 0.997f    /* solid, without a depth test */
#define FENCE 0.995f  /* blended, but only its holes let anything through */
#define GLASS 0.5f    /* blended */

/* Opens the effects as gOptions asks, on a renderer that is otherwise empty, with the light of a track and of a fire. */
static void OpenRenderer(void) {
    shader_data_scene* scene = &gVideo.sceneData;
    int opened = -1;

    SDL3_CreateGPUTexture = FakeCreateTexture;
    SDL3_CreateGPUSampler = FakeCreateSampler;
    SDL3_CreateGPUGraphicsPipeline = FakeCreatePipeline;
    SDL3_ReleaseGPUTexture = FakeReleaseTexture;
    SDL3_ReleaseGPUSampler = FakeReleaseSampler;
    SDL3_ReleaseGPUGraphicsPipeline = FakeReleasePipeline;
    SDL3_BeginGPURenderPass = FakeBeginPass;
    SDL3_EndGPURenderPass = FakeEndPass;
    SDL3_BindGPUGraphicsPipeline = FakeBindPipeline;
    SDL3_BindGPUVertexBuffers = FakeBindVertices;
    SDL3_BindGPUIndexBuffer = FakeBindIndices;
    SDL3_BindGPUFragmentSamplers = FakeBindSamplers;
    SDL3_PushGPUVertexUniformData = FakePushUniforms;
    SDL3_PushGPUFragmentUniformData = FakePushUniforms;
    SDL3_SetGPUViewport = FakeSetViewport;
    SDL3_SetGPUScissor = FakeSetScissor;
    SDL3_DrawGPUIndexedPrimitives = FakeDraw;
    SDL3_GetTicks = FakeTicks;
    SDL3GPUREND_SetOptions(&gOptions);

    memset(&gVideo, 0, sizeof(gVideo));
    gVideo.windowWidth = WIDTH;
    gVideo.windowHeight = HEIGHT;
    gVideo.isRecording = 1;
    gVideo.commandBuffer = NewThing();
    gVideo.transferTexture = NewThing();
    gVideo.depthTexture = NewThing();
    gVideo.defaultTexture = NewThing();
    gVideo.primaryColourTarget = (br_device_pixelmap*)&gScreen;
    gVideo.sceneViewport.w = WIDTH;
    gVideo.sceneViewport.h = HEIGHT;
    gCreated = 0;

    scene->num_lights = 2;
    /* The track's: from the left and above, without a position. */
    scene->lights[0].direction.v[0] = -1.f;
    scene->lights[0].direction.v[1] = 1.f;
    /* A fire's: 3 ahead, and reaching 8. */
    scene->lights[1].position.v[2] = -3.f;
    scene->lights[1].position.v[3] = 1.f;
    scene->lights[1].iclq.v[3] = 8.f;

    memset(&gState, 0, sizeof(gState));
    gState.valid = BR_STATE_OUTPUT;
    gState.output.depth = (br_device_pixelmap*)&gScreen_depth;
    gState.matrix.view_to_environment_hint = BRT_DONT_CARE;
    gRenderer.state.current = &gState;

    GpuEffects_Open(&gVideo, &opened);
    ExpectInt("the renderer runs", opened, 1);
    GpuEffects_OpenTargets(&gVideo);
}

/* Closes them again. Whatever was created has to be released. */
static void CloseRenderer(void) {
    GpuEffects_CloseTargets(&gVideo);
    GpuEffects_Close(&gVideo);
    ExpectInt("all released", gCreated, 0);
}

/* Begins the frame's pass, and a scene on pTarget. */
static void BeginScene(void* pTarget) {
    gPass_count = gDrawn_count = 0;
    gVideo.renderPassActive = 0;
    SDL3GPUREND_BeginRenderPass(&gVideo);
    GpuEffects_SceneBegins(&gVideo, &gRenderer, (br_device_pixelmap*)pTarget);
}

/* The projection of the draws has a far plane, at 101. */
static int gHas_far_plane = 1;

/* Makes a draw as modelrender.c does: a small triangle at (0, 0, pZ) in view space. Returns the mods' data of its model. */
static shader_data_mods DrawModel(float pAlpha, float pZ) {
    static fmt_vertex vertices[3];
    struct v11group group;
    sdl3_groupinfo info;
    shader_data_model model;
    sdl3_draw draw;
    int blended = pAlpha == FENCE || pAlpha == GLASS;
    int depth_off = pAlpha == HUD;
    int kept = 0;

    memset(&group, 0, sizeof(group));
    memset(&info, 0, sizeof(info));
    memset(&draw, 0, sizeof(draw));
    memset(&model, 0, sizeof(model));
    vertices[1].p.v[0] = vertices[2].p.v[1] = 0.1f;
    group.vertices = (void*)vertices;
    group.nvertices = 3;
    info.group = &group;
    draw.pipeline = (SDL_GPUGraphicsPipeline*)&gVideo;
    draw.indexCount = 3;
    model.alpha = pAlpha;
    model.model_view.m[0][0] = model.model_view.m[1][1] = model.model_view.m[2][2] = model.model_view.m[3][3] = 1.f;
    model.model_view.m[3][2] = pZ;
    model.projection.m[0][0] = model.projection.m[1][1] = 1.f;
    model.projection.m[2][2] = gHas_far_plane ? -1.01f : -1.f;
    model.projection.m[2][3] = -1.f;
    model.projection.m[3][2] = -1.01f;

    GpuEffects_ModelData(&model, blended, depth_off);
    if (blended) {
        kept = SDL3GPUREND_QueueTransparent(&gVideo, &draw, &model, pZ);
    } else {
        GpuEffects_KeepDraw(&draw, &model, &info, blended, depth_off, &kept);
    }
    if (!kept) {
        SDL3GPUREND_Draw(&gVideo, draw.pipeline, &draw, &model);
    }
    return *ModsOfModel(&model);
}

/* The whole test scene, on pTarget. */
static void DrawScene(void* pTarget) {
    BeginScene(pTarget);
    DrawModel(SKY, 0.f);
    DrawModel(GLASS, -5.f);
    DrawModel(ROAD, -10.f);
    DrawModel(FENCE, -8.f);
    DrawModel(ROCK, 10.f);
    DrawModel(HUD, -1.f);
    SDL3GPUREND_FlushTransparent(&gVideo);
    GpuEffects_SceneEnds();
}

static void AllOff(void) {
    memset(&gOptions, 0, sizeof(gOptions));
}

static void AllOn(void) {
    AllOff();
    gOptions.sun_shadow_map = MAP_SIZE;
    gOptions.ambient_occlusion = 1;
    gOptions.grading = 1;
    gOptions.eye_adaptation = 1;
    gOptions.eye_cover = 1.f;
}

/* Checks that the picture's pass has the scene's draws in the order that the original has them in: solid ones as the game
 * makes them, and then blended ones from back to front. pFirst: the first of them in gDrawn. */
static void ExpectPicture(int pFirst, int pPass) {
    static const float order[] = { SKY, ROAD, ROCK, HUD, FENCE, GLASS };
    int i;

    ExpectInt("draws", gDrawn_count, pFirst + 6);
    for (i = 0; i < 6; i++) {
        ExpectNear("order", gDrawn[pFirst + i].alpha, order[i], 1e-6);
        ExpectInt("pass", gDrawn[pFirst + i].pass, pPass);
    }
}

/* Is there something in a draw's data that a shader of the mods would act on? */
static int Marked(const shader_data_mods* pMods) {
    return pMods->shadow_mode != SHADOW_MODE_OFF || pMods->ao_strength != 0.f || pMods->fire_glow != 0 || pMods->fire_shadow != 0
        || pMods->exposure_boost != 0.f || pMods->scene_grade != 0.f;
}

/* Invariant: with nothing asked for, the scene is drawn in one pass and at once, the depth is not kept, and the only thing the
 * shaders are told is that fires light what they reach. The game has no such lights then. */
static void test_nothing_asked_for(void) {
    int i;

    AllOff();
    OpenRenderer();
    ExpectInt("depth not kept", gVideo.keepDepth, 0);
    DrawScene(&gScreen);
    ExpectInt("one pass", gPass_count, 1);
    ExpectInt("depth not stored", gPasses[0].depth_store, SDL_GPU_STOREOP_DONT_CARE);
    ExpectPicture(0, 0);
    for (i = 0; i < gDrawn_count; i++) {
        gDrawn[i].mods.fire_glow = 0;
        ExpectInt("not marked", Marked(&gDrawn[i].mods), 0);
        ExpectTrue("a stand-in for the shadow map", gDrawn[i].textures[1] != NULL);
        ExpectTrue("a stand-in for the distances", gDrawn[i].textures[2] != NULL);
    }
    CloseRenderer();
}

/* Invariant: scenes that are not the view ahead look as in the original also with every effect on: the mirror, and a menu's car,
 * which has no depth buffer. */
static void test_other_scenes(void) {
    int scene;
    int i;

    AllOn();
    OpenRenderer();
    /* a frame of the race, so that the effects have something to remember */
    DrawScene(&gScreen);
    gTicks += 1000;
    GpuEffects_FrameEnds();
    DrawScene(&gScreen);
    gTicks += 1000;
    GpuEffects_FrameEnds();
    for (scene = 0; scene < 2; scene++) {
        if (scene == 1) {
            gState.output.depth = NULL;
        }
        DrawScene(scene == 0 ? &gMirror : &gScreen);
        ExpectInt("one pass", gPass_count, 1);
        ExpectPicture(0, 0);
        for (i = 0; i < gDrawn_count; i++) {
            ExpectInt("not marked", Marked(&gDrawn[i].mods), 0);
        }
    }
    CloseRenderer();
}

/* Invariant: with everything on, the scene's solid draws and fences go into the shadow map first (the sun's near and far part,
 * then what the fire can see in each direction), then into the texture of distances, and then the picture is drawn in the same
 * order as ever, on top of what it had. Sky, HUD and glass cast nothing. */
static void test_passes_of_the_view_ahead(void) {
    int near_part = 0, far_part = 0, faces = 0, distances = 0;
    int first;
    int i;

    AllOn();
    OpenRenderer();
    ExpectInt("depth kept", gVideo.keepDepth, 1);
    DrawScene(&gScreen);
    ExpectInt("passes", gPass_count, 4);
    ExpectInt("the frame begins clear", gPasses[0].colour_load, SDL_GPU_LOADOP_CLEAR);
    ExpectInt("depth stored", gPasses[0].depth_store, SDL_GPU_STOREOP_STORE);
    ExpectTrue("then a map of depths alone", gPasses[1].colour == NULL && gPasses[1].depth != gVideo.depthTexture);
    ExpectInt("cleared", gPasses[1].depth_load, SDL_GPU_LOADOP_CLEAR);
    ExpectInt("and kept", gPasses[1].depth_store, SDL_GPU_STOREOP_STORE);
    /* discarded, this buffer reset the driver of a GTX 1070 */
    ExpectInt("the depth of ambient occlusion too", gPasses[2].depth_store, SDL_GPU_STOREOP_STORE);
    ExpectTrue("then the distances", gPasses[2].colour != NULL && gPasses[2].colour != gVideo.transferTexture);
    ExpectTrue("then the frame again", gPasses[3].colour == gVideo.transferTexture && gPasses[3].depth == gVideo.depthTexture);
    ExpectInt("its colours", gPasses[3].colour_load, SDL_GPU_LOADOP_LOAD);
    ExpectInt("its depth", gPasses[3].depth_load, SDL_GPU_LOADOP_LOAD);

    for (i = 0; gDrawn[i].pass < 3; i++) {
        const tDrawn* drawn = &gDrawn[i];

        ExpectTrue("casts", drawn->alpha == ROAD || drawn->alpha == ROCK || drawn->alpha == FENCE);
        ExpectTrue("looks at no target", drawn->textures[1] != gPasses[1].depth && drawn->textures[2] != gPasses[2].colour);
        ExpectTrue("with a pipeline of the effect", drawn->pipeline != NULL && drawn->pipeline != (SDL_GPUGraphicsPipeline*)&gVideo);
        if (drawn->pass == 2) {
            distances++;
            ExpectInt("mode", drawn->mods.shadow_mode, SHADOW_MODE_AO_DEPTH);
            ExpectNear("half the size", drawn->viewport.w, WIDTH / 2, 1e-3);
        } else if (drawn->mods.shadow_mode == SHADOW_MODE_CASTER) {
            ExpectNear("the sun has the top half", drawn->viewport.y, 0, 1e-3);
            ExpectNear("of the map", drawn->viewport.h, MAP_SIZE, 1e-3);
            if (drawn->viewport.x == 0.f) {
                near_part++;
            } else {
                far_part++;
                ExpectInt("the far part's matrix", memcmp(&drawn->mods.shadow_matrix, &drawn->mods.shadow_matrix_far, sizeof(br_matrix4)), 0);
            }
        } else {
            faces++;
            ExpectInt("mode", drawn->mods.shadow_mode, SHADOW_MODE_FIRE_CASTER);
            ExpectTrue("the fire has the bottom half", drawn->viewport.y >= (float)MAP_SIZE);
            ExpectNear("in 4 x 2 parts", drawn->viewport.w, MAP_SIZE / 2, 1e-3);
            ExpectTrue("ROCK is out of its reach", drawn->alpha != ROCK);
        }
    }
    first = i;
    ExpectInt("near part", near_part, 3);
    ExpectInt("far part", far_part, 3);
    ExpectInt("distances", distances, 3);
    /* ROAD shows in the direction ahead. Where a fence is, is not known: it is drawn in all six. */
    ExpectInt("faces", faces, 7);
    ExpectPicture(first, 3);
    CloseRenderer();
}

/* Invariant: what the shaders are told about each kind of draw of the view ahead. The HUD is no part of the view. The sky is
 * only as bright as the rest. Glass gets no light of a fire, and no darkness of what is behind it. */
static void test_marks_of_the_view_ahead(void) {
    static const struct {
        float alpha;
        int shadows, occlusion, fire, exposure;
    } cases[] = {
        { SKY, 0, 0, 0, 1 },
        { ROAD, 1, 1, 1, 1 },
        { ROCK, 1, 1, 1, 1 },
        { HUD, 0, 0, 0, 0 },
        { FENCE, 1, 0, 0, 1 },
        { GLASS, 1, 0, 0, 1 },
    };
    int first;
    int i;

    AllOn();
    OpenRenderer();
    for (i = 0; i < 100; i++) { /* until the eye has got used to the dark */
        gTicks += 100;
        DrawScene(&gScreen);
        GpuEffects_FrameEnds();
    }
    DrawScene(&gScreen);
    first = gDrawn_count - (int)BR_ASIZE(cases);
    for (i = 0; i < (int)BR_ASIZE(cases); i++) {
        const tDrawn* drawn = &gDrawn[first + i];
        const shader_data_mods* mods = &drawn->mods;

        ExpectNear("draw", drawn->alpha, cases[i].alpha, 1e-6);
        ExpectInt("shadows of the sun", mods->shadow_mode, cases[i].shadows ? SHADOW_MODE_RECEIVE : SHADOW_MODE_OFF);
        ExpectNear("occlusion", mods->ao_strength, cases[i].occlusion ? C2_AO_STRENGTH : 0.f, 1e-6);
        ExpectNear("whole texture", mods->ao_rect.v[2], cases[i].occlusion ? 1.f : 0.f, 1e-6);
        ExpectInt("light of a fire", mods->fire_glow != 0, cases[i].fire);
        ExpectNear("brighter", mods->exposure_boost, cases[i].exposure ? C2_EYE_MAX_BOOST : 0.f, 1e-3);
        ExpectNear("graded", mods->scene_grade, cases[i].exposure, 1e-6);
        ExpectTrue("the shadow map", drawn->textures[1] != NULL && drawn->textures[1] == gPasses[1].depth);
        ExpectTrue("the distances", drawn->textures[2] != NULL && drawn->textures[2] == gPasses[2].colour);
        if (cases[i].shadows) {
            ExpectInt("where the map looks", memcmp(&mods->shadow_matrix, &gDrawn[0].mods.shadow_matrix, sizeof(br_matrix4)), 0);
        }
    }
    CloseRenderer();
}

/* Invariant: once the kept draws are down (the depth buffer is cleared for the next scene, say), the rest is drawn at once. */
static void test_nothing_waits_twice(void) {
    int before;

    AllOn();
    OpenRenderer();
    BeginScene(&gScreen);
    DrawModel(ROAD, -10.f);
    ExpectInt("waits", gDrawn_count, 0);
    SDL3GPUREND_FlushTransparent(&gVideo);
    before = gDrawn_count;
    ExpectTrue("drawn", before != 0);
    SDL3GPUREND_FlushTransparent(&gVideo);
    ExpectInt("once", gDrawn_count, before);
    DrawModel(ROAD, -10.f);
    ExpectInt("at once", gDrawn_count, before + 1);
    CloseRenderer();
}

/* Invariant: each effect alone, and only the passes that it needs. Without anything to draw there are none. */
static void test_passes_of_each_effect(void) {
    AllOff();
    gOptions.ambient_occlusion = 1;
    OpenRenderer();
    ExpectInt("depth kept", gVideo.keepDepth, 1);
    DrawScene(&gScreen);
    ExpectInt("ambient occlusion: distances", gPass_count, 3);
    BeginScene(&gScreen);
    SDL3GPUREND_FlushTransparent(&gVideo);
    ExpectInt("empty scene", gPass_count, 1);
    CloseRenderer();

    AllOff();
    gOptions.sun_shadow_map = MAP_SIZE;
    OpenRenderer();
    DrawScene(&gScreen);
    ExpectInt("shadows: the map", gPass_count, 3);
    gVideo.sceneData.num_lights = 0;
    DrawScene(&gScreen);
    ExpectInt("in the dark", gPass_count, 1);
    ExpectInt("nothing to compare with", gDrawn[1].mods.shadow_mode, SHADOW_MODE_OFF);
    /* a lamp that shines somewhere is no sun, but casts shadows as a fire does */
    gVideo.sceneData.num_lights = 1;
    gVideo.sceneData.lights[0] = gVideo.sceneData.lights[1];
    gVideo.sceneData.lights[0].direction.v[1] = 1.f;
    DrawScene(&gScreen);
    ExpectInt("by the light of a lamp", gPass_count, 3);
    ExpectInt("no sun", gDrawn[gDrawn_count - 1].mods.shadow_mode, SHADOW_MODE_OFF);
    CloseRenderer();

    AllOff();
    gOptions.grading = 1;
    gOptions.eye_adaptation = 1;
    OpenRenderer();
    DrawScene(&gScreen);
    ExpectInt("grading and eye adaptation: none", gPass_count, 1);
    ExpectNear("graded", gDrawn[1].mods.scene_grade, 1, 1e-6);
    CloseRenderer();
}

/* Invariant: without a far plane nobody knows how large the map of the sun has to be, so there are no shadows. Those that the
 * draws were promised are taken back. */
static void test_no_far_plane(void) {
    int i;

    AllOff();
    gOptions.sun_shadow_map = MAP_SIZE;
    gHas_far_plane = 0;
    OpenRenderer();
    gVideo.sceneData.num_lights = 1;
    DrawScene(&gScreen);
    ExpectInt("no map", gPass_count, 1);
    ExpectPicture(0, 0);
    for (i = 0; i < gDrawn_count; i++) {
        ExpectInt("no shadows", gDrawn[i].mods.shadow_mode, SHADOW_MODE_OFF);
    }
    CloseRenderer();
    gHas_far_plane = 1;
}

/* Invariant: an effect that the graphics card cannot do is off, and the game runs without it. */
static void test_what_the_card_cannot_do(void) {
    AllOn();
    gFail_pipelines = 1;
    OpenRenderer();
    DrawScene(&gScreen);
    ExpectInt("no pipelines", gPass_count, 1);
    ExpectPicture(0, 0);
    CloseRenderer();
    gFail_pipelines = 0;

    gFail_size = MAP_SIZE * 2;
    OpenRenderer();
    DrawScene(&gScreen);
    ExpectInt("no shadow map: distances", gPass_count, 3);
    ExpectInt("no shadows", gDrawn[gDrawn_count - 1].mods.shadow_mode, SHADOW_MODE_OFF);
    CloseRenderer();

    gFail_size = WIDTH / 2;
    OpenRenderer();
    DrawScene(&gScreen);
    ExpectInt("no distances: the map", gPass_count, 3);
    ExpectNear("no occlusion", gDrawn[gDrawn_count - 5].mods.ao_strength, 0.f, 1e-6);
    CloseRenderer();
    gFail_size = 0;
}

/* Asks about a model of 2 x 2 x 2 at (pX, pY, pZ) in view space that the renderer has found out of view. */
static br_token OutOfView(float pX, float pY, float pZ) {
    br_bounds3_f bounds = { { { -1.f, -1.f, -1.f } }, { { 1.f, 1.f, 1.f } } };
    br_token answer = BRT_REJECT;

    BrMatrix34Translate(&gState.matrix.model_to_view, pX, pY, pZ);
    gState.matrix.view_to_screen.m[2][2] = -1.01f;
    gState.matrix.view_to_screen.m[3][2] = -1.01f;
    GpuEffects_OutOfView(&gRenderer, &bounds, &answer);
    return answer;
}

/* Invariant: a model out of view is drawn all the same when it stands between the sun (left, above) and what is in view, also in
 * the first frame, and in no other scene. */
static void test_casters_out_of_view(void) {
    int frame;

    AllOn();
    OpenRenderer();
    for (frame = 0; frame < 2; frame++) {
        BeginScene(&gScreen);
        ExpectInt("just behind the camera", OutOfView(0.f, 0.f, 5.f), BRT_PARTIAL);
        ExpectInt("far behind", OutOfView(0.f, 0.f, 400.f), BRT_REJECT);
        DrawModel(ROAD, -10.f);
        SDL3GPUREND_FlushTransparent(&gVideo);
        GpuEffects_SceneEnds();
        ExpectInt("after the scene", OutOfView(0.f, 0.f, 5.f), BRT_REJECT);
    }
    /* Now it is known where the far part of the map looks. */
    BeginScene(&gScreen);
    ExpectInt("towards the sun", OutOfView(-100.f, 120.f, -50.f), BRT_PARTIAL);
    ExpectInt("away from it", OutOfView(100.f, -120.f, -50.f), BRT_REJECT);
    GpuEffects_SceneEnds();
    BeginScene(&gMirror);
    ExpectInt("in the mirror", OutOfView(0.f, 0.f, 5.f), BRT_REJECT);
    GpuEffects_SceneEnds();
    CloseRenderer();

    gOptions.sun_shadow_map = 0;
    OpenRenderer();
    BeginScene(&gScreen);
    ExpectInt("without shadows", OutOfView(0.f, 0.f, 5.f), BRT_REJECT);
    CloseRenderer();
}

/* The exposure of the next frame's road, after one with pCover above the camera that took pMilliseconds. */
static float ExposureAfter(float pCover, int pMilliseconds) {
    gOptions.eye_cover = pCover;
    gTicks += pMilliseconds;
    BeginScene(&gScreen);
    GpuEffects_SceneEnds();
    GpuEffects_FrameEnds();
    BeginScene(&gScreen);
    return DrawModel(ROAD, -10.f).exposure_boost;
}

/* Invariant: the eye takes its time, a long pause counts as a quarter of a second, and it starts fresh after a menu. */
static void test_the_eye_takes_its_time(void) {
    float quarter = C2EyeAdaptStep(0.f, C2_EYE_MAX_BOOST, 0.25f);

    AllOff();
    gOptions.eye_adaptation = 1;
    OpenRenderer();
    ExpectNear("the first frame", ExposureAfter(1.f, 100), 0.f, 1e-6);
    ExpectNear("a quarter of a second", ExposureAfter(1.f, 250), quarter, 1e-5);
    ExpectNear("a minute", ExposureAfter(1.f, 60000), C2EyeAdaptStep(quarter, C2_EYE_MAX_BOOST, 0.25f), 1e-5);
    /* a menu */
    GpuEffects_FrameEnds();
    BeginScene(&gMirror);
    GpuEffects_SceneEnds();
    GpuEffects_FrameEnds();
    ExpectNear("after a menu", ExposureAfter(1.f, 250), 0.f, 1e-6);
    gOptions.eye_adaptation = 0;
    ExpectNear("switched off", ExposureAfter(1.f, 250), 0.f, 1e-6);
    CloseRenderer();
}

/* Invariant: a fire casts shadows, a headlight and a brake light do not, and of two fires it is the one that reaches the farthest
 * past the camera. Without a map of the sun there is no room for it. */
static void test_the_fire_that_casts_shadows(void) {
    static const struct {
        const char* what;
        float x, reach, cone, second_x, second_reach;
        int light;
    } cases[] = {
        { "a fire", 3.f, 8.f, 0.f, 0.f, 0.f, 2 },
        { "a headlight", 3.f, 8.f, 0.9f, 0.f, 0.f, 0 },
        { "a brake light", 0.f, C2_FIRE_SHADOW_MIN_RADIUS * 0.9f, 0.f, 0.f, 0.f, 0 },
        { "out of reach", 9.f, 8.f, 0.f, 0.f, 0.f, 0 },
        { "the second is nearer", 5.f, 8.f, 0.f, 3.f, 8.f, 3 },
        { "the second is weaker", 5.f, 8.f, 0.f, 3.f, 5.f, 2 },
    };
    size_t i;

    AllOff();
    gOptions.sun_shadow_map = MAP_SIZE;
    OpenRenderer();
    for (i = 0; i < BR_ASIZE(cases); i++) {
        shader_data_light* lights = gVideo.sceneData.lights;

        gVideo.sceneData.num_lights = cases[i].second_reach != 0.f ? 3 : 2;
        lights[2] = lights[1];
        lights[1].position.v[0] = cases[i].x;
        lights[1].position.v[2] = 0.f;
        lights[1].iclq.v[3] = cases[i].reach;
        lights[1].spot_angles.v[0] = lights[1].spot_angles.v[1] = cases[i].cone;
        lights[2].position.v[0] = cases[i].second_x;
        lights[2].position.v[2] = 0.f;
        lights[2].iclq.v[3] = cases[i].second_reach;
        lights[2].spot_angles.v[0] = lights[2].spot_angles.v[1] = 0.f;
        BeginScene(&gScreen);
        DrawModel(ROAD, -10.f);
        SDL3GPUREND_FlushTransparent(&gVideo);
        ExpectInt(cases[i].what, gDrawn[gDrawn_count - 1].mods.fire_shadow, cases[i].light);
    }
    CloseRenderer();
}

static const tC2_test g_tests[] = {
    C2_TEST(nothing_asked_for),
    C2_TEST(other_scenes),
    C2_TEST(passes_of_the_view_ahead),
    C2_TEST(marks_of_the_view_ahead),
    C2_TEST(nothing_waits_twice),
    C2_TEST(passes_of_each_effect),
    C2_TEST(no_far_plane),
    C2_TEST(what_the_card_cannot_do),
    C2_TEST(casters_out_of_view),
    C2_TEST(the_eye_takes_its_time),
    C2_TEST(the_fire_that_casts_shadows),
};

int main(int argc, char** argv) {
    return C2_RUN_TESTS("gpu_effects", g_tests, argc, argv, NULL);
}
