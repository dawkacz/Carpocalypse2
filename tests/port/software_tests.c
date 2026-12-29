/* Tests of the software renderer: BRender's own (softrend) with the triangles of src/port/sdl3/sdl3_plib.c. It draws into
 * a screen in memory (sdl3_rend.c), so these run without a window, and look at the pixels. */
#include "c2_hooks.h"
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "cutscene.h"
#include "globvars.h"
#include "globvrbm.h"
#include "input.h"
#include "platform.h"
#include "utility.h"

#include "test_film.h"
#include "test_harness.h"

#include <SDL3/SDL.h>
#include <brender/brender.h>

#include <string.h>

/* sdl3_rend.c */
extern void carpocalypse2_RegisterSDLRenderer(void);
/* init.c */
extern int gBr_initialized;
/* input.c */
extern tU32 gLast_poll_keys;
/* graphics.c */
extern br_actor* g2d_camera;

#define GREY  BR_COLOUR_RGB(0x40, 0x40, 0x40)
#define RED   BR_COLOUR_RGB(0xff, 0, 0)
#define GREEN BR_COLOUR_RGB(0, 0xff, 0)
#define BLUE  BR_COLOUR_RGB(0, 0, 0xff)

/* The same as pixels of the screen, which has 5, 6 and 5 bits for a colour. */
#define BEHIND_565 0x1234
#define RED_565    0xf800
#define GREEN_565  0x07e0
#define BLUE_565   0x001f
#define DARK_565   0x0020 /* what is left of the dark grey that films have for black, or less */

static br_pixelmap* gScreen_in_memory;
static br_pixelmap* gDepth;
static br_actor* gFlat_camera;
static br_actor* gQuad;
static br_model* gModel;
static br_material* gPaint;
static br_pixelmap* gTexture;
static br_pixelmap* gPalette;

/* Opens the screen as PDAllocateScreenAndBack does, with a camera like the game's for flat pictures (g2d_camera): x goes
 * right and y up, in pixels, from the top left corner. The camera's only child is a quad of 64x64 pixels whose faces have
 * a texture of 2x2 texels, with a palette. The actor has no material. */
static void OpenScreen(void) {
    static char primitive_heap[100000];
    br_camera* camera;
    int i;

    BrV1dbBeginWrapper_Float();
    gBr_initialized = 1;
    carpocalypse2_RegisterSDLRenderer();
    BrDevBeginVar(&gScreen_in_memory, "SDLREND", BRT_WIDTH_I32, 640, BRT_HEIGHT_I32, 480, BRT_PIXEL_BITS_I32, 16,
        BRT_PIXEL_TYPE_U8, BR_PMT_RGB_565, BR_NULL_TOKEN);
    gDepth = BrPixelmapMatch(gScreen_in_memory, BR_PMMATCH_DEPTH_16);
    BrZbsBegin(gScreen_in_memory->type, gDepth->type, primitive_heap, sizeof(primitive_heap));

    gFlat_camera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
    camera = gFlat_camera->type_data;
    camera->type = BR_CAMERA_PARALLEL;
    camera->hither_z = 1.f;
    camera->yon_z = 3.f;
    camera->width = 640.f;
    camera->height = 480.f;

    gPalette = BrPixelmapAllocate(BR_PMT_RGBX_888, 1, 256, NULL, 0);
    gTexture = BrPixelmapAllocate(BR_PMT_INDEX_8, 2, 2, NULL, 0);
    gTexture->map = gPalette;
    gPaint = BrMaterialAllocate("paint");
    gPaint->colour_map = gTexture;
    gModel = BrModelAllocate("quad", 4, 2);
    gModel->flags |= BR_MODF_KEEP_ORIGINAL;
    for (i = 0; i < 4; i++) {
        BrVector3Set(&gModel->vertices[i].p, i & 1 ? 164.f : 100.f, i & 2 ? -164.f : -100.f, -2.f);
        BrVector2Set(&gModel->vertices[i].map, i & 1 ? .99f : .01f, i & 2 ? .99f : .01f);
    }
    /* seen from the back */
    gModel->faces[0].vertices[0] = 0, gModel->faces[0].vertices[1] = 1, gModel->faces[0].vertices[2] = 2;
    gModel->faces[1].vertices[0] = 1, gModel->faces[1].vertices[1] = 3, gModel->faces[1].vertices[2] = 2;
    gModel->faces[0].material = gModel->faces[1].material = gPaint;
    BrMapAdd(gPalette);
    BrMapAdd(gTexture);
    BrMaterialAdd(gPaint);
    BrModelAdd(gModel);
    gQuad = BrActorAdd(gFlat_camera, BrActorAllocate(BR_ACTOR_MODEL, NULL));
    gQuad->model = gModel;
    gQuad->render_style = BR_RSTYLE_FACES;
}

/* Draws the quad with these flags for the material of its faces. */
static void Draw(br_uint_32 pFlags) {
    gPaint->flags = pFlags;
    BrMapUpdate(gTexture, BR_MAPU_ALL);
    BrMaterialUpdate(gPaint, BR_MATU_ALL);
    BrPixelmapFill(gScreen_in_memory, BEHIND_565);
    BrPixelmapFill(gDepth, 0xffffffff);
    BrZbSceneRender(gFlat_camera, gFlat_camera, gScreen_in_memory, gDepth);
}

/* The pixel in the middle of a texel of the quad. */
static int Texel(int pX, int pY) {
    return ((br_uint_16*)gScreen_in_memory->pixels)[(116 + 32 * pY) * (gScreen_in_memory->row_bytes / 2) + 116 + 32 * pX];
}

/* Before each test: texels 0 to 3, which are red, green, blue and grey. */
static void Reset(size_t pIndex) {
    static const br_uint_32 colours[] = { RED, GREEN, BLUE, GREY };
    int i;

    (void)pIndex;
    memcpy(gPalette->pixels, colours, sizeof(colours));
    for (i = 0; i < 4; i++) {
        ((br_uint_8*)gTexture->pixels)[i % 2 + i / 2 * gTexture->row_bytes] = (br_uint_8)i;
    }
}

/* Invariant: the material of the faces says whether they are seen from the back, not that of the actor: a film's screen
 * was not, for it has materials on its faces and none on the actor. */
static void test_faces_from_the_back(void) {
    br_material* front_only = BrMaterialAllocate("front only");

    BrMaterialAdd(front_only);
    Draw(BR_MATF_ALWAYS_VISIBLE);
    ExpectInt("always visible", Texel(1, 0), GREEN_565);
    Draw(0);
    ExpectInt("front only", Texel(1, 0), BEHIND_565);
    gQuad->material = front_only;
    Draw(BR_MATF_ALWAYS_VISIBLE);
    ExpectInt("the actor's material does not count", Texel(1, 0), GREEN_565);
    gQuad->material = NULL;
    BrMaterialRemove(front_only);
    BrMaterialFree(front_only);
}

/* Invariant: a texture shows the colours of its own palette, all of them. Only black at index 0 is not drawn. The films
 * change black to a very dark grey for that reason, and left traces of the frame before where they used index 0. */
static void test_palette_of_the_texture(void) {
    Draw(BR_MATF_ALWAYS_VISIBLE);
    ExpectInt("0", Texel(0, 0), RED_565);
    ExpectInt("1", Texel(1, 0), GREEN_565);
    ExpectInt("2", Texel(0, 1), BLUE_565);
    ((br_uint_32*)gPalette->pixels)[0] = 0;
    ((br_uint_32*)gPalette->pixels)[1] = 0;
    Draw(BR_MATF_ALWAYS_VISIBLE);
    ExpectInt("black at 0", Texel(0, 0), BEHIND_565);
    ExpectInt("black at 1", Texel(1, 0), 0);
}

/* Invariant: each pixel of a half transparent picture is drawn once, wherever the picture stands. Where the edge between
 * its two faces ran through the middles of pixels both drew them, and the pictures in the menus had bright lines. */
static void test_faces_side_by_side(void) {
    static br_token_value half[] = {
        { BRT_BLEND_B, { .b = 1 } },
        { BRT_OPACITY_X, { .x = BR_FIXED_INT(128) } },
        { BR_NULL_TOKEN },
    };
    static const br_uint_16 diagonals[2][2][3] = {
        { { 0, 1, 2 }, { 1, 3, 2 } },
        { { 0, 1, 3 }, { 0, 3, 2 } },
    };
    const br_uint_16* pixels = gScreen_in_memory->pixels;
    int stride = gScreen_in_memory->row_bytes / 2;
    int place, d, f, x, y;

    ((br_uint_32*)gPalette->pixels)[1] = ((br_uint_32*)gPalette->pixels)[2] = ((br_uint_32*)gPalette->pixels)[3] = RED;
    gPaint->extra_prim = half;
    for (d = 0; d < 2; d++) {
        for (f = 0; f < 2; f++) {
            memcpy(gModel->faces[f].vertices, diagonals[d][f], sizeof(diagonals[d][f]));
        }
        BrModelUpdate(gModel, BR_MODU_ALL);
        /* At first on whole pixels, one of them where the main menu has the player's car, y = 262, which BRender's
         * arithmetic hits to the last bit. Then half a pixel further: the sides also run through middles of pixels. */
        for (place = 0; place < 12; place++) {
            int left = 100 + 40 * place;
            int top = 100 + 54 * (place % 6);
            float part = place < 6 ? 0.f : .5f;
            int drawn = 0;
            int other = 0;

            BrVector3Set(&gQuad->t.t.translate.t, (float)(left - 100) + part, (float)(100 - top) - part, 0.f);
            Draw(BR_MATF_ALWAYS_VISIBLE);
            for (y = 0; y < gScreen_in_memory->height; y++) {
                for (x = 0; x < gScreen_in_memory->width; x++) {
                    drawn += pixels[y * stride + x] != BEHIND_565;
                    other += pixels[y * stride + x] != BEHIND_565 && pixels[y * stride + x] != pixels[(top + 32) * stride + left + 20];
                }
            }
            if (place < 6) {
                ExpectInt("pixels", drawn, 64 * 64);
            }
            ExpectInt("drawn twice", other, 0);
        }
    }
    /* as before */
    gPaint->extra_prim = NULL;
    BrVector3Set(&gQuad->t.t.translate.t, 0.f, 0.f, 0.f);
    for (f = 0; f < 2; f++) {
        memcpy(gModel->faces[f].vertices, diagonals[0][f], sizeof(diagonals[0][f]));
    }
    BrModelUpdate(gModel, BR_MODU_ALL);
}

/* What a film showed: two pixels of each frame, at the places of a black block of frame 0 and of the block below it. */
static struct {
    int frames;
    int pixels[8][2];
    Uint64 when[8]; /* in ms */
} gSeen;

/* The game draws a film as the first child of its camera for flat pictures. This is the "model" of the second. */
static void C2_HOOK_CDECL LookAtTheFilm(br_actor* pActor, br_model* pModel, br_material* pMaterial, void* pRender_data, br_uint_8 pStyle, int pOn_screen) {
    const br_uint_16* pixels = gBack_screen->pixels;
    int stride = gBack_screen->row_bytes / 2;

    (void)pActor;
    (void)pModel;
    (void)pMaterial;
    (void)pRender_data;
    (void)pStyle;
    (void)pOn_screen;
    if (gSeen.frames < 8) {
        /* The film is twice as large on the screen, and 48 pixels below its top. */
        gSeen.pixels[gSeen.frames][0] = pixels[(48 + 84) * stride + 84];
        gSeen.pixels[gSeen.frames][1] = pixels[(48 + 92) * stride + 84];
        gSeen.when[gSeen.frames] = SDL_GetTicks();
        gSeen.frames++;
    }
}

/* Invariant: the game shows a film from CUTSCENE frame by frame, the last one too, in the film's own colours and at its
 * pace, and leaves a black screen. Black, which would not be drawn, is a very dark grey instead. Without sound, or with
 * -NOCUTSCENES, the game shows no films, as the original. */
static void test_film_on_the_screen(void) {
    static const char* const folder = "c2_software_tests_data";
    static const tTest_film film = { 320, 200, 5, 60, 0, 0 };
    static const int colours[] = { RED_565, RED_565, GREEN_565, GREEN_565, BLUE_565 };
    static const char* const separator = "/";
    const char* old_separator = gDir_separator;
    br_model* look = BrModelAllocate("look", 3, 1); /* BRender wants something in a model */
    br_actor* watcher;
    char path[128];
    int f;

    sprintf(path, "%s/CUTSCENE", folder);
    SDL_CreateDirectory(path);
    strcat(path, "/TEST.SMK");
    if (!WriteTestFilm(path, &film)) {
        return;
    }
    strcpy(gApplication_path, folder);
    gDir_separator = separator;
    gNbPixelBits = 16;
    gBack_screen = gScreen_in_memory;
    gDepth_buffer = gDepth;
    g2d_camera = gFlat_camera;
    BrActorRemove(gQuad);
    look->vertices[1].p.v[0] = look->vertices[2].p.v[1] = 1.f;
    look->faces[0].vertices[1] = 1;
    look->faces[0].vertices[2] = 2;
    look->flags = BR_MODF_CUSTOM;
    look->custom = LookAtTheFilm;
    BrModelAdd(look);
    watcher = BrActorAdd(gFlat_camera, BrActorAllocate(BR_ACTOR_MODEL, NULL));
    watcher->model = look;
    watcher->t.t.translate.t.v[2] = -2.f;
    PDInitTimer();

    gSound_override = 1;
    PlaySmackerFile("TEST.SMK");
    gSound_override = 0;
    gNoCutscenes = 1;
    PlaySmackerFile("TEST.SMK");
    gNoCutscenes = 0;
    PlaySmackerFile("NONE.SMK");
    ExpectInt("no film", gSeen.frames, 0);
    PlaySmackerFile("TEST.SMK");
    if (ExpectInt("frames", gSeen.frames, 5)) {
        for (f = 0; f < 5; f++) {
            ExpectInt("a pixel", gSeen.pixels[f][0] & ~DARK_565, TestFilmPixel(40, 40, f) ? colours[f] & ~DARK_565 : 0);
            ExpectInt("one below", gSeen.pixels[f][1] & ~DARK_565, TestFilmPixel(40, 44, f) ? colours[f] & ~DARK_565 : 0);
        }
        ExpectTrue("its pace", gSeen.when[4] - gSeen.when[0] >= 4 * 60 - 16);
    }
    ExpectInt("black at the end", Texel(0, 0), 0);

    gSeen.frames = 0;
    gLast_poll_keys = PDGetTotalTime(); /* just read: a key is down */
    gKey_array[1] = 1;
    PlaySmackerFile("TEST.SMK");
    gKey_array[1] = 0;
    ExpectInt("a key ends the film", gSeen.frames, 1);
    ExpectTrue("nothing left of it", gFlat_camera->children == watcher && watcher->next == NULL);

    BrActorRemove(watcher);
    BrActorFree(watcher);
    BrModelRemove(look);
    BrModelFree(look);
    BrActorAdd(gFlat_camera, gQuad);
    gDir_separator = old_separator;
    SDL_RemovePath(path);
    sprintf(path, "%s/CUTSCENE", folder);
    SDL_RemovePath(path);
    SDL_RemovePath(folder);
}

/* What was in the first two faces of the shadow when it was drawn. */
static struct {
    int nfaces;
    int smoothing[2];
    int flags[2];
} gShadow_seen;

static void C2_HOOK_CDECL LookAtTheShadow(br_actor* pActor, br_model* pModel, br_material* pMaterial, void* pRender_data, br_uint_8 pStyle, int pOn_screen) {
    int i;

    (void)pActor;
    (void)pMaterial;
    (void)pRender_data;
    (void)pStyle;
    (void)pOn_screen;
    gShadow_seen.nfaces = pModel->nfaces;
    for (i = 0; i < 2 && i < pModel->nfaces; i++) {
        gShadow_seen.smoothing[i] = pModel->faces[i].smoothing;
        gShadow_seen.flags[i] = pModel->faces[i].flags;
    }
}

/* Leaves the stack full of something that is not zero, for the next function to find. */
static int DirtyStack(void) {
    volatile unsigned char stack[32768];
    size_t i;

    for (i = 0; i < sizeof(stack); i++) {
        stack[i] = 0xa5;
    }
    return stack[sizeof(stack) / 2];
}

/* Invariant: the faces of the shadow under a car say what BRender has to know. The original leaves their smoothing groups
 * and flags as the stack has them, so their light depended on what the game did before. */
static void test_faces_of_a_shadow(void) {
    extern void C2_HOOK_FASTCALL ProcessShadow(tCar_spec * pCar, br_actor * pWorld, tTrack_spec * pTrack_spec, br_actor * pCamera, br_matrix34 * pCamera_to_world_transform, br_scalar pDistance_factor);
    extern br_actor* gShadow_actor;
    extern br_model* gShadow_model;
    extern br_material* gShadow_material;
    extern tClip_details gShadow_clip_planes[8];
    extern br_vector3 gShadow_light_ray;
    extern tFace_ref gFace_list__car[300];
    extern int gFace_num__car;
    extern int gFancy_shadow;
    static tCar_spec car;
    static tPhysics_object physics;
    static tUser_crush_data crush;
    static br_vector2 texture_place;
    br_actor* old_universe = gUniverse_actor;
    br_actor* old_camera = gCamera;
    br_model* body = BrModelAllocate("body", 3, 1);
    size_t i;
    int kept_fancy = gFancy_shadow;
    int f;

    gFancy_shadow = 0; /* all faces have gShadow_material */
    gUniverse_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    gCamera = BrActorAdd(gUniverse_actor, BrActorAllocate(BR_ACTOR_CAMERA, NULL));
    gRender_screen = gScreen_in_memory;
    gDepth_buffer = gDepth;
    for (i = 0; i < CARPOCALYPSE2_ASIZE(gShadow_clip_planes); i++) {
        gShadow_clip_planes[i].clip = BrActorAdd(gUniverse_actor, BrActorAllocate(BR_ACTOR_CLIP_PLANE, NULL));
    }
    BrVector3Set(&gShadow_light_ray, 0.f, -1.f, 0.f);
    gShadow_material = gPaint;
    gShadow_model = BrModelAllocate("", 0, 0);
    gShadow_model->flags = BR_MODF_KEEP_ORIGINAL | BR_MODF_UPDATEABLE | BR_MODF_CUSTOM;
    gShadow_model->custom = LookAtTheShadow;
    gShadow_actor = BrActorAdd(gUniverse_actor, BrActorAllocate(BR_ACTOR_MODEL, NULL));
    gShadow_actor->model = gShadow_model;

    /* a car over two faces of the road */
    BrVector3Set(&body->bounds.min, -.2f, 0.f, -.4f);
    BrVector3Set(&body->bounds.max, .2f, .2f, .4f);
    crush.models[0] = body;
    car.car_model_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    car.car_model_actor->user = &crush;
    car.car_master_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrMatrix34Identity(&car.car_master_actor->t.t.mat);
    car.collision_info = &physics;
    car.number_of_wheels_on_ground = 4;
    physics.box_face_ref = gFace_num__car;
    physics.box_face_start = 0;
    physics.box_face_end = 2;
    for (f = 0; f < 2; f++) {
        memset(&gFace_list__car[f], 0, sizeof(gFace_list__car[f]));
        BrVector3Set(&gFace_list__car[f].v[0], -1.f, -.1f, -1.f);
        BrVector3Set(&gFace_list__car[f].v[1], f != 0 ? 1.f : -1.f, -.1f, 1.f);
        BrVector3Set(&gFace_list__car[f].v[2], 1.f, -.1f, f != 0 ? -1.f : 1.f);
        BrVector3Set(&gFace_list__car[f].normal, 0.f, 1.f, 0.f);
        gFace_list__car[f].map[0] = gFace_list__car[f].map[1] = gFace_list__car[f].map[2] = &texture_place;
    }

    ExpectInt("dirty", DirtyStack(), 0xa5);
    ProcessShadow(&car, gUniverse_actor, NULL, gCamera, &gCamera->t.t.mat, 0.f);
    if (ExpectInt("faces", gShadow_seen.nfaces, 2)) {
        for (f = 0; f < 2; f++) {
            ExpectInt("smoothing", gShadow_seen.smoothing[f], 0);
            ExpectInt("flags", gShadow_seen.flags[f], 0);
        }
    }

    BrActorFree(gUniverse_actor);
    BrActorFree(car.car_model_actor);
    BrActorFree(car.car_master_actor);
    BrModelFree(body);
    gUniverse_actor = old_universe;
    gCamera = old_camera;
    gFancy_shadow = kept_fancy;
    gShadow_actor = NULL;
    gShadow_material = NULL;
    memset(gShadow_clip_planes, 0, sizeof(gShadow_clip_planes));
}

/* Invariant: the game can end after it has drawn something. The renderer's blocks of triangles counted as BRender objects,
 * which they are not, and ending the game from its menu crashed. Has to be the last test. */
static void test_the_end(void) {
    br_device* device = NULL;

    Draw(BR_MATF_ALWAYS_VISIBLE);
    ExpectTrue("open", BrDevFind(&device, "SDLREND") == 0 && device != NULL);
    DRBrEnd();
    ExpectInt("BRender has ended", gBr_initialized, 0);
}

static const tC2_test g_tests[] = {
    C2_TEST(faces_from_the_back),
    C2_TEST(palette_of_the_texture),
    C2_TEST(faces_side_by_side),
    C2_TEST(film_on_the_screen),
    C2_TEST(faces_of_a_shadow),
    C2_TEST(the_end),
};

int main(int argc, char** argv) {
    static const tC2_test_hooks hooks = { Reset };

    OpenScreen();
    return C2_RUN_TESTS("software", g_tests, argc, argv, &hooks);
}
