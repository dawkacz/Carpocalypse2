/* Tests of what the port's renderers for graphics cards get to know about a scene (src/port/render/scene), through
 * BRender's own scene functions and a stand-in for the renderer. Runs without a window or a real renderer. */
#include "carpocalypse2_macros.h"
#include "c2_hooks.h"
#include "core/fw/token.h"
#include "core/math/matrix4.h"
#include "core/v1db/modrend.h"
#include "core/v1db/render.h"
#include "render/commonrend/clip_space.h"
#include "render/commonrend/port_tokens.h"
#include "render/scene/scene.h"

#include "stand_in_renderer.h"
#include "test_harness.h"

#include <brender/brender.h>

#include <string.h>

/* What the renderer was told, in order. */
static struct {
    int count;
    int first_scene_begin;  /* the number of the call that started the scene, from 1; 0 for none */
    int last_part;          /* the number of the last call that set something */
    int scene_begins;
    int flushes;
    uintptr_t depth_buffer; /* as it is when the scene starts */
} gTold;

static uintptr_t gDepth_buffer;

static br_error C2_HOOK_CDECL RecordPart(br_renderer* pRenderer, br_token pPart, br_int_32 pIndex, br_token pToken, uintptr_t pValue) {
    (void)pRenderer, (void)pIndex;
    gTold.last_part = ++gTold.count;
    if (pPart == BRT_OUTPUT && pToken == BRT_DEPTH_BUFFER_O) {
        gDepth_buffer = pValue;
    }
    return 0;
}

static br_error C2_HOOK_CDECL RecordFlush(br_renderer* pRenderer, br_boolean pWait) {
    (void)pRenderer, (void)pWait;
    gTold.flushes++;
    return 0;
}

static void C2_HOOK_CDECL RecordBegin(br_renderer* pRenderer) {
    ExpectTrue("the scene's own renderer", pRenderer == v1db.renderer);
    gTold.scene_begins++;
    gTold.first_scene_begin = ++gTold.count;
    gTold.depth_buffer = gDepth_buffer;
}

/* A renderer whose driver wants to know when a scene starts. */
static void UseRecorder(void) {
    UseStandInRenderer(RecordBegin, NULL);
    v1db.renderer->dispatch->_partSet = RecordPart;
    v1db.renderer->dispatch->_flush = RecordFlush;
    memset(&gTold, 0, sizeof(gTold));
}

typedef struct {
    br_actor* world;
    br_actor* camera;
    br_pixelmap* screen;
    br_pixelmap* depth;
} tTest_scene;

/* An empty world with a camera in it. */
static tTest_scene MakeScene(void) {
    tTest_scene scene;

    scene.world = BrActorAllocate(BR_ACTOR_NONE, NULL);
    scene.camera = BrActorAdd(scene.world, BrActorAllocate(BR_ACTOR_CAMERA, NULL));
    ((br_camera*)scene.camera->type_data)->hither_z = 0.5f;
    ((br_camera*)scene.camera->type_data)->yon_z = 24.f;
    ((br_camera*)scene.camera->type_data)->aspect = 1.f;
    ((br_camera*)scene.camera->type_data)->field_of_view = BR_ANGLE_DEG(90);
    scene.screen = BrPixelmapAllocate(BR_PMT_INDEX_8, 64, 48, NULL, 0);
    scene.depth = BrPixelmapAllocate(BR_PMT_DEPTH_16, 64, 48, NULL, 0);
    return scene;
}

static void FreeScene(tTest_scene* pScene) {
    BrActorFree(pScene->world);
    BrPixelmapFree(pScene->depth);
    BrPixelmapFree(pScene->screen);
}

/* Invariant: the driver hears of a scene once, when BRender has set up everything for it. */
static void test_a_scene_starts(void) {
    tTest_scene scene = MakeScene();

    UseRecorder();
    BrZbsSceneRenderBegin(scene.world, scene.camera, scene.screen, scene.depth);
    ExpectInt("once", gTold.scene_begins, 1);
    ExpectTrue("after the camera and the lights", gTold.last_part > 0 && gTold.first_scene_begin > gTold.last_part);
    BrZbsSceneRenderEnd();
    ExpectInt("not at the end", gTold.scene_begins, 1);
    BrZbSceneRender(scene.world, scene.camera, scene.screen, scene.depth);
    ExpectInt("again in the next scene", gTold.scene_begins, 2);
    FreeScene(&scene);
}

/* Invariant: a renderer of another driver, like the software renderer, is left alone, and so is one without a driver that
 * asked. */
static void test_other_renderers(void) {
    tTest_scene scene = MakeScene();
    br_renderer_dispatch other;

    UseRecorder();
    other = *v1db.renderer->dispatch;
    v1db.renderer->dispatch = &other;
    BrZbSceneRender(scene.world, scene.camera, scene.screen, scene.depth);
    ExpectInt("another driver's scene", gTold.scene_begins, 0);
    ExpectTrue("which still takes place", gTold.last_part > 0 && gTold.flushes == 1);
    Scene_OnBegin(&other, NULL);
    BrZbSceneRender(scene.world, scene.camera, scene.screen, scene.depth);
    ExpectInt("nobody asked", gTold.scene_begins, 0);
    FreeScene(&scene);
}

/* Invariant (0x00522c80): BrZbsSceneRenderBegin first takes the depth buffer away and then gives the renderer the one of
 * the scene. Without it whatever is drawn last is in front. */
static void test_depth_buffer(void) {
    tTest_scene scene = MakeScene();

    UseRecorder();
    BrZbsSceneRenderBegin(scene.world, scene.camera, scene.screen, scene.depth);
    ExpectTrue("known when the scene starts", gTold.depth_buffer == (uintptr_t)scene.depth);
    BrZbsSceneRenderEnd();
    BrZbsSceneRenderBegin(scene.world, scene.camera, scene.screen, NULL);
    ExpectTrue("a scene without one", gTold.depth_buffer == 0);
    BrZbsSceneRenderEnd();
    FreeScene(&scene);
}

/* Invariant: BRender flushes the renderer once per scene, at its end. The drivers finish the scene there
 * (commonrend/renderer.c), so neither more nor fewer will do. */
static void test_one_flush_ends_a_scene(void) {
    tTest_scene scene = MakeScene();

    UseRecorder();
    BrZbSceneRenderBegin(scene.world, scene.camera, scene.screen, scene.depth);
    BrZbSceneRenderAdd(scene.world);
    ExpectInt("Zb: not before the end", gTold.flushes, 0);
    BrZbSceneRenderEnd();
    ExpectInt("Zb: at the end", gTold.flushes, 1);
    BrZbSceneRender(scene.world, scene.camera, scene.screen, scene.depth);
    ExpectInt("Zb in one go", gTold.flushes, 2);
    BrZsSceneRenderBegin(scene.world, scene.camera, scene.screen);
    BrZsSceneRenderAdd(scene.world);
    ExpectInt("Zs: not before the end", gTold.flushes, 2);
    BrZsSceneRenderEnd();
    ExpectInt("Zs: at the end", gTold.flushes, 3);
    BrZsSceneRender(scene.world, scene.camera, scene.screen);
    ExpectInt("Zs in one go", gTold.flushes, 4);
    BrZbsSceneRenderBegin(scene.world, scene.camera, scene.screen, scene.depth);
    BrZbsSceneRenderAdd(scene.world);
    ExpectInt("Zbs: not before the end", gTold.flushes, 4);
    BrZbsSceneRenderEnd();
    ExpectInt("Zbs: at the end", gTold.flushes, 5);
    BrZbsSceneRender(scene.world, scene.camera, scene.screen, scene.depth);
    ExpectInt("Zbs in one go", gTold.flushes, 6);
    ExpectInt("as many starts", gTold.scene_begins, 6);
    FreeScene(&scene);
}

static br_renderer_state_stored* gDrawn_with;
static int gDrawn;

static br_error C2_HOOK_CDECL RecordDraw(br_geometry_stored* pGeometry, br_renderer* pRenderer) {
    (void)pGeometry;
    ExpectTrue("the renderer in use", pRenderer == v1db.renderer);
    gDrawn_with = Scene_ModelDefaultState();
    gDrawn++;
    return 0;
}

/* Invariant: while BRender draws a model that is on the graphics card, the driver can ask for the state of the actor's
 * material. Each model has its own, and none when its material has none or there is no material. */
static void test_default_state_of_a_model(void) {
    static br_geometry_stored_dispatch dispatch;
    br_geometry_stored geometry = { &dispatch };
    br_model model = { 0 };
    br_material red = { 0 };
    br_material blue = { 0 };
    br_material not_ready = { 0 };
    int red_state;
    int blue_state;

    UseRecorder();
    dispatch._render = dispatch._renderOnScreen = RecordDraw;
    model.stored = (br_object*)&geometry;
    red.stored = (void*)&red_state;
    blue.stored = (void*)&blue_state;
    renderFaces(NULL, &model, &red, NULL, BR_RSTYLE_FACES, BRT_ACCEPT);
    ExpectTrue("on screen", gDrawn == 1 && gDrawn_with == (void*)&red_state);
    RenderStyleCalls[BR_RSTYLE_FACES](NULL, &model, &blue, NULL, BR_RSTYLE_FACES, BRT_PARTIAL);
    ExpectTrue("partly on screen, the way actors are drawn", gDrawn == 2 && gDrawn_with == (void*)&blue_state);
    renderFaces(NULL, &model, NULL, NULL, BR_RSTYLE_FACES, BRT_ACCEPT);
    ExpectTrue("no material", gDrawn == 3 && gDrawn_with == NULL);
    renderFaces(NULL, &model, &red, NULL, BR_RSTYLE_FACES, BRT_ACCEPT);
    renderFaces(NULL, &model, &not_ready, NULL, BR_RSTYLE_FACES, BRT_ACCEPT);
    ExpectTrue("a material that no renderer knows yet", gDrawn == 5 && gDrawn_with == NULL);
}

/* Invariant: a texture has colours of its own when it brings a palette for the hardware along, of 256 colours. The game's
 * films do. Other textures leave it at the palette of the screen. */
static void test_palette_of_a_texture(void) {
    static const struct {
        const char* name;
        int type, width, height, own;
    } palettes[] = {
        { "as films have it", BR_PMT_RGBX_888, 1, 256, 1 },
        { "in 16 rows", BR_PMT_RGBX_888, 16, 16, 1 },
        { "too few colours", BR_PMT_RGBX_888, 1, 128, 0 },
        { "in 16 bits", BR_PMT_RGB_565, 1, 256, 0 },
    };
    br_pixelmap* texture = BrPixelmapAllocate(BR_PMT_INDEX_8, 4, 4, NULL, 0);
    size_t i;

    ExpectTrue("no palette", Scene_TexturePalette(texture) == NULL);
    for (i = 0; i < BR_ASIZE(palettes); i++) {
        br_pixelmap* palette = BrPixelmapAllocate((br_uint_8)palettes[i].type, palettes[i].width, palettes[i].height, NULL, 0);

        texture->map = palette;
        ExpectTrue(palettes[i].name, (const void*)Scene_TexturePalette(texture) == (palettes[i].own ? palette->pixels : NULL));
        BrPixelmapFree(palette);
    }
    texture->map = NULL;
    BrPixelmapFree(texture);
}

/* Invariant: no two of our tokens share a number, and none has that of an original token or of one that BRender makes up
 * while the game runs. Those start right after the original ones, as in 1998. */
static void test_our_tokens(void) {
    static const br_token ours[] = {
        BRT_ALL, BRT_AMBIENT, BRT_BLEND_PREMULTIPLIED, BRT_COLOUR_KEY_B, BRT_DEPTH_BIAS_F, BRT_DEPTH_BIAS_X, BRT_DIVERT_T,
        BRT_FACE_GROUP_COUNT_U32, BRT_FOG_B, BRT_FORCE_BACK_B, BRT_HITHER_Z_F, BRT_HITHER_Z_X, BRT_MSAA_SAMPLES_I32,
        BRT_OPENGL_CALLBACKS_P, BRT_OPENGL_FRAGMENT_SHADER_STR, BRT_OPENGL_PROFILE_CORE, BRT_OPENGL_PROFILE_T,
        BRT_OPENGL_RENDERER_CSTR, BRT_OPENGL_VENDOR_CSTR, BRT_OPENGL_VERSION_CSTR, BRT_OPENGL_VERSION_MAJOR_U8,
        BRT_OPENGL_VERSION_MINOR_U8, BRT_OPENGL_VERTEX_SHADER_STR, BRT_PRELIGHTING_B, BRT_SDL3GPU_CALLBACKS_P,
        BRT_SDL3GPU_DEBUG_MODE, BRT_STORED_ONLY_B, BRT_TRIANGLES_DRAWN_COUNT_U32, BRT_TRIANGLES_RENDERED_COUNT_U32,
        BRT_VERTICES_RENDERED_COUNT_U32, BRT_WINDOW_MONITOR_I32, BRT_YON_Z_F, BRT_YON_Z_X,
    };
    br_token made_up = BrTokenCreate("SCENE_TESTS_B", BRT_BOOLEAN);
    int same = 0;
    int low = 0;
    int i;
    int j;

    ExpectInt("the original's last token", _BRT_LAST_BUILTIN_TOKEN, 462);
    ExpectTrue("made up after it", made_up > _BRT_LAST_BUILTIN_TOKEN);
    for (i = 0; i < (int)BR_ASIZE(ours); i++) {
        low += (int)ours[i] <= (int)made_up + 256;
        for (j = 0; j < i; j++) {
            same += ours[i] == ours[j];
        }
    }
    ExpectInt("the same number twice", same, 0);
    ExpectInt("too close to the original's", low, 0);
}

/* Invariant: for SDL3's GPU interface each point has the same x and w as in BRender's own matrix, and the opposite y and z,
 * also when the middle of the picture is not in the middle of its pixelmap. The wreck gallery's is 36 lines above it, and its
 * cars were drawn 72 lines too low. */
static void test_clip_space(void) {
    static const br_vector4 points[] = { BR_VECTOR4(0, 0, -1, 1), BR_VECTOR4(0.5, -0.25, -3, 1), BR_VECTOR4(-2, 1, -20, 1) };
    br_matrix4 matrix;
    br_matrix4 gpu;
    int i;

    BrMatrix4Perspective(&matrix, BR_ANGLE_DEG(55), 1.6f, -1.f, -100.f);
    matrix.m[2][0] = 0.1f;
    matrix.m[2][1] = -36.f / 156.f;
    gpu = matrix;
    ClipSpaceFromScreen(&gpu, 1);
    for (i = 0; i < (int)BR_ASIZE(points); i++) {
        br_vector4 screen;
        br_vector4 clip;

        BrMatrix4Apply(&screen, (br_vector4*)&points[i], &matrix);
        BrMatrix4Apply(&clip, (br_vector4*)&points[i], &gpu);
        ExpectNear("x", clip.v[0], screen.v[0], 1e-5f);
        ExpectNear("y", clip.v[1], -screen.v[1], 1e-5f);
        ExpectNear("z", clip.v[2], -screen.v[2], 1e-4f);
        ExpectNear("w", clip.v[3], screen.v[3], 1e-5f);
    }
    gpu = matrix;
    ClipSpaceFromScreen(&gpu, 0);
    ExpectNear("the depth is left alone", gpu.m[2][2], matrix.m[2][2], 0.f);
}

static const tC2_test g_tests[] = {
    C2_TEST(a_scene_starts),
    C2_TEST(other_renderers),
    C2_TEST(depth_buffer),
    C2_TEST(one_flush_ends_a_scene),
    C2_TEST(default_state_of_a_model),
    C2_TEST(palette_of_a_texture),
    C2_TEST(our_tokens),
    C2_TEST(clip_space),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("scene", g_tests, argc, argv, NULL);
}
