/* Widescreen tests (src/mods/widescreen), and how the changes to the race view attach to the game (src/mods/attach.c,
 * src/overrides.h): which views get wider and reach further, how the sky and the screen-wide tints follow, and what the
 * switches do. Runs without game data, a window or a real renderer: a stand-in for the BRender renderer records the
 * scenes that the original drawing functions start, and a stand-in for the port says how wide the window is. */
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "c2_fn.h"
#include "depth.h"
#include "globvars.h"
#include "globvrkm.h"
#include "globvrpb.h"
#include "graphics.h"
#include "netgame.h"
#include "tinted.h"
#include "draw_distance/draw_distance.h"
#include "widescreen/widescreen.h"

#include "core/v1db/dbsetup.h"

#include "test_harness.h"

#include <brender/brender.h>

#include <stdlib.h>
#include <string.h>

extern br_actor* gTintedPolyCamera;
extern br_actor* gOther_selfs[4];
extern int gHud_tinted1; /* the underwater tint */
extern int gHud_tinted2; /* the pulse tint */

/* Sets an environment variable; an empty value counts as not set. */
static void SetVariable(const char* pName, const char* pValue) {
#ifdef _WIN32
    _putenv_s(pName, pValue);
#else
    setenv(pName, pValue, 1);
#endif
}

/* The window of these tests is 16:9. */
#define WIDER (4.f / 3.f)

static float gWindow_factor = WIDER;
static int gWide; /* whether scenes go across the full window now */

/* Stands in for the port's PDSetWidescreenWorld (platform.h). */
static float C2_HOOK_FASTCALL SetWide(int pOn) {
    gWide = pOn && gWindow_factor > 1.f;
    return gWide ? gWindow_factor : 1.f;
}

/* One scene that the game started: across the full window or in the 4:3 area, what the race camera was like, and
 * which of the tinted polys were showing (a bit for each slot). */
typedef struct tScene {
    int wide;
    float aspect;
    float yon;
    unsigned tints;
} tScene;

static tScene gScenes[16];
static int gScene_count;

static void C2_HOOK_CDECL RecordScene(br_renderer* pRenderer) {
    tScene* scene = &gScenes[gScene_count++ % CARPOCALYPSE2_ASIZE(gScenes)];
    int i;

    (void)pRenderer;
    scene->wide = gWide;
    scene->aspect = scene->yon = 0.f;
    if (gCamera != NULL) {
        scene->aspect = ((br_camera*)gCamera->type_data)->aspect;
        scene->yon = ((br_camera*)gCamera->type_data)->yon_z;
    }
    scene->tints = 0;
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gTintedPolys); i++) {
        if (gTintedPolys[i].used && gTintedPolys[i].actor->render_style != BR_RSTYLE_NONE) {
            scene->tints |= 1u << i;
        }
    }
}

static br_error C2_HOOK_CDECL IgnorePart(br_renderer* pRenderer, br_token pPart, br_int_32 pIndex, br_token pToken, uintptr_t pValue) {
    (void)pRenderer, (void)pPart, (void)pIndex, (void)pToken, (void)pValue;
    return 0;
}

static br_error C2_HOOK_CDECL IgnoreParts(br_renderer* pRenderer, br_token pPart, br_int_32 pIndex, br_token_value* pValues, br_int_32* pCount) {
    (void)pRenderer, (void)pPart, (void)pIndex, (void)pValues, (void)pCount;
    return 0;
}

/* No material gets a stored state. */
static br_error C2_HOOK_CDECL StoreNothing(br_renderer* pRenderer, br_renderer_state_stored** pStored, br_uint_32 pMask, br_token_value* pValues) {
    (void)pRenderer, (void)pStored, (void)pMask, (void)pValues;
    return 0;
}

/* Every query reads as zeros. */
static br_error C2_HOOK_CDECL QueryZeros(br_renderer* pRenderer, br_token pPart, br_int_32 pIndex, br_uint_32* pExtra, br_uint_32* pBuffer, br_size_t pSize, br_token pToken) {
    (void)pRenderer, (void)pPart, (void)pIndex, (void)pExtra, (void)pToken;
    memset(pBuffer, 0, pSize);
    return 0;
}

static br_error C2_HOOK_CDECL IgnoreInvert(br_renderer* pRenderer) {
    (void)pRenderer;
    return 0;
}

static br_error C2_HOOK_CDECL IgnoreNumber(br_renderer* pRenderer, br_uint_32 pNumber) {
    (void)pRenderer, (void)pNumber;
    return 0;
}

static br_error C2_HOOK_CDECL IgnoreMatrix(br_renderer* pRenderer, br_matrix34_f* pMatrix) {
    (void)pRenderer, (void)pMatrix;
    return 0;
}

static br_error C2_HOOK_CDECL IgnoreFlush(br_renderer* pRenderer, br_boolean pWait) {
    (void)pRenderer, (void)pWait;
    return 0;
}

/* Puts the stand-in renderer in place: enough for scenes without any model in them. */
static void UseSceneRecorder(void) {
    static br_renderer_dispatch dispatch;
    static br_renderer renderer;
    static br_order_table order_table;
    static int buckets;

    dispatch._partSet = IgnorePart;
    dispatch._partSetMany = IgnoreParts;
    dispatch._partQueryBuffer = QueryZeros;
    dispatch._modelInvert = IgnoreInvert;
    dispatch._modelMulF = IgnoreMatrix;
    dispatch._modelPopPushMulF = IgnoreMatrix;
    dispatch._statePush = IgnoreNumber;
    dispatch._statePop = IgnoreNumber;
    dispatch._stateDefault = IgnoreNumber;
    dispatch._stateStoredNew = StoreNothing;
    dispatch._flush = IgnoreFlush;
    dispatch._sceneBegin = RecordScene;
    renderer.dispatch = &dispatch;
    v1db.renderer = &renderer;
    v1db.format_buckets = (void*)&buckets;
    v1db.default_order_table = &order_table;
}

/* A camera under a world of its own, like the game's race camera: 4:3, seeing 50 units far. */
static br_actor* MakeCamera(br_actor* pWorld) {
    br_actor* actor = BrActorAdd(pWorld, BrActorAllocate(BR_ACTOR_CAMERA, NULL));
    br_camera* camera = actor->type_data;

    camera->aspect = 4.f / 3.f;
    camera->hither_z = 0.5f;
    camera->yon_z = 50.f;
    camera->field_of_view = BR_ANGLE_DEG(55);
    return actor;
}

/* The wide view itself. Invariant: the aspect grows by as much as the window is wider than 4:3, only in between; on a
 * 4:3 window or without a renderer that offers it, nothing changes. */
static void test_view_gets_wider(void) {
    br_camera camera;

    memset(&camera, 0, sizeof(camera));
    camera.aspect = 1.5f;
    SetVariable("C2_CLASSIC", "");
    SetVariable("C2_WIDESCREEN", "");
    gWindow_factor = WIDER;
    Widescreen_ScreenOpened(SetWide);
    Widescreen_BeginView(&camera);
    ExpectNear("wider", camera.aspect, 2.0, 1e-6);
    ExpectInt("across the window", gWide, 1);
    Widescreen_EndView(&camera);
    ExpectNear("as before", camera.aspect, 1.5, 0.0);
    ExpectInt("back in the 4:3 area", gWide, 0);

    gWindow_factor = 1.f;
    Widescreen_BeginView(&camera);
    ExpectNear("4:3 window", camera.aspect, 1.5, 0.0);
    ExpectInt("4:3 area", gWide, 0);
    Widescreen_EndView(&camera);

    gWindow_factor = WIDER;
    Widescreen_ScreenOpened(NULL);
    Widescreen_BeginView(&camera);
    ExpectNear("the renderer cannot", camera.aspect, 1.5, 0.0);
    Widescreen_EndView(&camera);
}

/* The switch as it is read when the hardware renderer has opened. Invariant: on unless C2_WIDESCREEN says 0, or
 * C2_CLASSIC=1 is set and C2_WIDESCREEN is not. */
static void test_switches(void) {
    static const struct {
        const char *what, *classic, *wide;
        int on;
    } cases[] = {
        { "nothing set", "", "", 1 },
        { "off", "", "0", 0 },
        { "classic", "1", "", 0 },
        { "classic, but wide", "1", "1", 1 },
        { "not classic", "0", "", 1 },
    };
    size_t i;

    gWindow_factor = WIDER;
    for (i = 0; i < CARPOCALYPSE2_ASIZE(cases); i++) {
        br_camera camera;

        camera.aspect = 1.f;
        SetVariable("C2_CLASSIC", cases[i].classic);
        SetVariable("C2_WIDESCREEN", cases[i].wide);
        Widescreen_ScreenOpened(SetWide);
        Widescreen_BeginView(&camera);
        ExpectNear(cases[i].what, camera.aspect, cases[i].on ? WIDER : 1.f, 1e-6);
        Widescreen_EndView(&camera);
    }
    SetVariable("C2_CLASSIC", "");
    SetVariable("C2_WIDESCREEN", "");
}

/* Draws one view with the game's DoARenderPass, as DoACompleteRenderPass calls it, into a screen pWidth wide. Expects
 * every scene in it to be drawn as pWide, pAspect and pYon say, and the camera to be as before afterwards. */
static void ExpectView(const char* pWhat, int pMirror, int pEffects, int pWidth, int pWide, float pAspect, float pYon) {
    br_pixelmap* screen = BrPixelmapAllocate(BR_PMT_INDEX_8, pWidth, 4, NULL, 0);
    br_pixelmap* depth = BrPixelmapAllocate(BR_PMT_DEPTH_16, pWidth, 4, NULL, 0);
    br_camera* camera = gCamera->type_data;
    br_matrix34 mat;
    int i;

    BrMatrix34Identity(&mat);
    gScene_count = 0;
    gRendering_mirror = pMirror;
    DoARenderPass(&mat, gCamera, screen, depth, 1.f, pEffects, pEffects, pEffects);
    gRendering_mirror = 0;
    ExpectTrue(pWhat, gScene_count > 0);
    for (i = 0; i < gScene_count && i < (int)CARPOCALYPSE2_ASIZE(gScenes); i++) {
        ExpectInt("across the window", gScenes[i].wide, pWide);
        ExpectNear("aspect", gScenes[i].aspect, pAspect, 1e-5);
        ExpectNear("far plane", gScenes[i].yon, pYon, 1e-4);
    }
    ExpectInt("4:3 area afterwards", gWide, 0);
    ExpectNear("aspect afterwards", camera->aspect, 4.f / 3.f, 0.0);
    ExpectNear("far plane afterwards", camera->yon_z, 50.0, 0.0);
    BrPixelmapFree(depth);
    BrPixelmapFree(screen);
}

/* The player's car of these tests. */
static tCar_spec gCar;

/* Sets up as much of a race as DoARenderPass needs: a world with nothing visible in it, a camera, a 640-wide screen in a
 * 16:9 window, and the player's car, in no water. */
static void StartRace(void) {
    static tPhysics_object collision_info;
    int i;

    /* The view ahead turns these two tints on and off. Their slots are free, so nothing shows. */
    memset(gTintedPolys, 0, sizeof(gTintedPolys));
    gHud_tinted1 = 0;
    gHud_tinted2 = 1;
    memset(&gCar, 0, sizeof(gCar));
    gCar.collision_info = &collision_info; /* read for the underwater tint */
    gCar_to_view = &gCar;
    gUniverse_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    gNon_track_actor = BrActorAdd(gUniverse_actor, BrActorAllocate(BR_ACTOR_NONE, NULL));
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gOther_selfs); i++) {
        gOther_selfs[i] = BrActorAdd(gUniverse_actor, BrActorAllocate(BR_ACTOR_NONE, NULL));
    }
    gCamera = MakeCamera(gUniverse_actor);
    gBack_screen = BrPixelmapAllocate(BR_PMT_INDEX_8, 640, 4, NULL, 0);
    gWindow_factor = WIDER;
    Widescreen_ScreenOpened(SetWide);
}

static void EndRace(void) {
    BrPixelmapFree(gBack_screen);
    gBack_screen = NULL;
    gCamera = NULL;
    gCar_to_view = NULL;
    memset(gTintedPolys, 0, sizeof(gTintedPolys));
    gHud_tinted1 = gHud_tinted2 = -1;
}

/* Each kind of view, through the game's own DoARenderPass. Invariant: the view ahead that fills the screen is wide and
 * reaches further; the mirror only reaches further; a cockpit window and a texture that shows another camera's view are
 * as in the original. */
static void test_views_of_the_race(void) {
    StartRace();
    gDraw_distance = 2.f;
    ExpectView("the view ahead", 0, 1, 640, 1, 16.f / 9.f, 100.f);
    ExpectView("a cockpit window", 0, 1, 400, 0, 4.f / 3.f, 50.f);
    ExpectView("the mirror", 1, 0, 160, 0, 4.f / 3.f, 100.f);
    ExpectView("a texture", 0, 0, 128, 0, 4.f / 3.f, 50.f);
    gDraw_distance = 1.f;
    ExpectView("the original distance", 0, 1, 640, 1, 16.f / 9.f, 50.f);
    Widescreen_ScreenOpened(NULL);
    ExpectView("the original view", 0, 1, 640, 0, 4.f / 3.f, 50.f);
    EndRace();
}

/* The curtain of the sky. The original rebuilds it when gOld_fov is not the camera's field of view. Invariant: that is so
 * after each change of the race camera's aspect, not without one, not for the mirror (it has a curtain of its own), and
 * not when there is no wide view. The original itself is left idle here (no cockpit, no replay). */
static void test_sky_follows_the_aspect(void) {
    static const struct {
        const char* what;
        float aspect;
        int mirror, available, rebuild;
    } steps[] = {
        { "first wide view", 1.7f, 0, 1, 1 },
        { "same again", 1.7f, 0, 1, 0 },
        { "mirror", 1.3f, 1, 1, 0 },
        { "narrower", 1.3f, 0, 1, 1 },
        { "wider", 1.7f, 0, 1, 1 },
        { "widescreen off", 1.5f, 0, 0, 0 },
    };
    br_actor* old_camera = gCamera;
    br_matrix34 mat;
    size_t i;

    BrMatrix34Identity(&mat);
    gCamera = MakeCamera(BrActorAllocate(BR_ACTOR_NONE, NULL));
    for (i = 0; i < CARPOCALYPSE2_ASIZE(steps); i++) {
        br_camera* camera = gCamera->type_data;

        Widescreen_ScreenOpened(steps[i].available ? SetWide : NULL);
        camera->aspect = steps[i].aspect;
        gRendering_mirror = steps[i].mirror;
        gOld_fov = camera->field_of_view;
        DepthEffectSky(NULL, NULL, gCamera, &mat);
        ExpectInt(steps[i].what, gOld_fov != camera->field_of_view, steps[i].rebuild);
    }
    gRendering_mirror = 0;
    gCamera = old_camera;
}

/* Fills tinted-poly slot pIndex with a quad model spanning x0..x1, screen y0..y1 (model y is -screen y,
 * as BuildTintedPolyModel writes it), moved by (tx, ty). */
static void SetTintedQuad(int pIndex, float x0, float x1, float y0, float y1, float tx, float ty) {
    static br_model models[CARPOCALYPSE2_ASIZE(gTintedPolys)];
    static br_vertex vertices[CARPOCALYPSE2_ASIZE(gTintedPolys)][4];
    br_vertex* v = vertices[pIndex];
    br_actor* actor = BrActorAllocate(BR_ACTOR_NONE, NULL);

    memset(v, 0, sizeof(vertices[pIndex]));
    memset(&models[pIndex], 0, sizeof(models[pIndex]));
    BrVector3Set(&v[0].p, x0, -y0, -1.02f);
    BrVector3Set(&v[1].p, x1, -y0, -1.02f);
    BrVector3Set(&v[2].p, x0, -y1, -1.02f);
    BrVector3Set(&v[3].p, x1, -y1, -1.02f);
    models[pIndex].vertices = v;
    models[pIndex].nvertices = 4;
    BrVector3Set(&actor->t.t.translate.t, tx, ty, 0.f);
    actor->render_style = BR_RSTYLE_FACES;
    gTintedPolys[pIndex].used = 1;
    gTintedPolys[pIndex].model = &models[pIndex];
    gTintedPolys[pIndex].actor = actor;
}

/* Invariant: only a tint whose model (plus its actor's translation) covers the whole 640x480 screen is
 * screen-wide; that is the underwater and pulse tint (CreateTintedPoly(0, 0, 640, 480, ...)). The map cursor's lines
 * and squares, a moved full-size quad and an unused slot are not. */
static void test_tinted_poly_covers_screen(void) {
    memset(gTintedPolys, 0, sizeof(gTintedPolys));
    SetTintedQuad(0, 0.f, 640.f, 0.f, 480.f, 0.f, 0.f);
    ExpectInt("full-screen tint", TintedPolyCoversScreen(0), 1);
    SetTintedQuad(1, 0.f, 16.f, 0.f, 16.f, 300.f, -200.f);
    ExpectInt("cursor square", TintedPolyCoversScreen(1), 0);
    SetTintedQuad(2, 0.f, 640.f, 0.f, 480.f, 40.f, 0.f);
    ExpectInt("full-size quad moved right", TintedPolyCoversScreen(2), 0);
    SetTintedQuad(3, 0.f, 640.f, 0.f, 480.f, -40.f, 0.f);
    ExpectInt("full-size quad moved left", TintedPolyCoversScreen(3), 0);
    SetTintedQuad(4, 0.f, 640.f, 0.f, 480.f, 0.f, 40.f);
    ExpectInt("full-size quad moved up", TintedPolyCoversScreen(4), 0);
    SetTintedQuad(5, 0.f, 640.f, 0.f, 480.f, 0.f, -40.f);
    ExpectInt("full-size quad moved down", TintedPolyCoversScreen(5), 0);
    gTintedPolys[0].used = 0;
    ExpectInt("unused slot", TintedPolyCoversScreen(0), 0);
    memset(gTintedPolys, 0, sizeof(gTintedPolys));
}

/* The camera that the game draws the tinted polys with: one unit is one pixel of the 640x480 screen. */
static void MakeTintCamera(void) {
    br_camera* camera;

    gTintedPolyCamera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
    camera = gTintedPolyCamera->type_data;
    camera->type = BR_CAMERA_PARALLEL;
    camera->hither_z = 1.f;
    camera->yon_z = 3.f;
    camera->width = 640.f;
    camera->height = 480.f;
}

/* Draws the tinted polys with the game's RenderTintedPolys and expects pCount scenes, with the tints pFirst (across the
 * window if pFirst_wide) and then pSecond (in the 4:3 area). Every tint shows as before afterwards. */
static void ExpectTints(const char* pWhat, int pCount, int pFirst_wide, unsigned pFirst, unsigned pSecond) {
    br_uint_8 styles[CARPOCALYPSE2_ASIZE(gTintedPolys)];
    int i;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gTintedPolys); i++) {
        styles[i] = gTintedPolys[i].used ? gTintedPolys[i].actor->render_style : 0;
    }
    gScene_count = 0;
    RenderTintedPolys();
    ExpectInt(pWhat, gScene_count, pCount);
    ExpectInt("first scene across the window", gScenes[0].wide, pFirst_wide);
    ExpectInt("tints in the first scene", (int)gScenes[0].tints, (int)pFirst);
    if (pCount > 1) {
        ExpectInt("second scene in the 4:3 area", gScenes[1].wide, 0);
        ExpectInt("tints in the second scene", (int)gScenes[1].tints, (int)pSecond);
    }
    ExpectInt("4:3 area afterwards", gWide, 0);
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gTintedPolys); i++) {
        if (gTintedPolys[i].used) {
            ExpectInt("style afterwards", gTintedPolys[i].actor->render_style, styles[i]);
        }
    }
}

/* The tints of a frame, through the game's own RenderTintedPolys. Invariant: with a wide view, screen-wide tints are
 * drawn across the window and the others after them in the 4:3 area; otherwise there is the original's one scene with
 * all of them. A hidden tint never shows. */
static void test_screen_wide_tints_fill_the_window(void) {
    gBack_screen = BrPixelmapAllocate(BR_PMT_INDEX_8, 640, 480, NULL, 0);
    MakeTintCamera();
    memset(gTintedPolys, 0, sizeof(gTintedPolys));
    SetTintedQuad(0, 0.f, 640.f, 0.f, 480.f, 0.f, 0.f);
    SetTintedQuad(3, 0.f, 16.f, 0.f, 16.f, 300.f, -200.f);
    SetTintedQuad(5, 0.f, 640.f, 0.f, 480.f, 0.f, 0.f);
    gTintedPolys[5].actor->render_style = BR_RSTYLE_NONE;

    gWindow_factor = WIDER;
    Widescreen_ScreenOpened(SetWide);
    ExpectTints("wide tint and cursor", 2, 1, 1u << 0, 1u << 3);
    gTintedPolys[3].actor->render_style = BR_RSTYLE_NONE;
    ExpectTints("wide tint alone", 1, 1, 1u << 0, 0);
    gTintedPolys[3].actor->render_style = BR_RSTYLE_FACES;
    gTintedPolys[0].actor->render_style = BR_RSTYLE_NONE;
    ExpectTints("cursor alone", 1, 0, 1u << 3, 0);
    gTintedPolys[0].actor->render_style = BR_RSTYLE_FACES;
    gWindow_factor = 1.f;
    ExpectTints("4:3 window", 1, 0, 1u << 0 | 1u << 3, 0);
    gWindow_factor = WIDER;
    Widescreen_ScreenOpened(NULL);
    ExpectTints("widescreen off", 1, 0, 1u << 0 | 1u << 3, 0);

    memset(gTintedPolys, 0, sizeof(gTintedPolys));
    BrPixelmapFree(gBack_screen);
    gBack_screen = NULL;
}

/* In network games of type 6 and foxy the game draws the marked cars first, then a tint over them in the middle of the
 * view, then everything else. Invariant: a wide view stays wide after that tint, whether the tint covers the screen
 * or not, and the tint itself is where it always is: across the window only if it covers the screen. */
static void test_view_stays_wide_after_a_tint_in_it(void) {
    static const struct {
        const char* what;
        float tint_right; /* the tint goes from the left edge of the 640-wide screen to here */
        int tint_wide;
    } cases[] = {
        { "screen-wide tint", 640.f, 1 },
        { "smaller tint", 600.f, 0 },
    };
    static tNet_game_details game;
    br_pixelmap* old_palette = gRender_palette;
    br_material* old_horizon = gHorizon_material;
    size_t i;

    StartRace();
    MakeTintCamera();
    game.type = eNet_game_type_foxy;
    gCurrent_net_game = &game;
    gNet_mode = eNet_mode_host;
    gNumber_of_net_players = 1;
    gIt_or_fox = 0;
    gNet_players[0].car = &gCar;
    gCar.car_master_actor = BrActorAdd(gNon_track_actor, BrActorAllocate(BR_ACTOR_NONE, NULL));
    /* Read for the colour of the sky. */
    gRender_palette = BrPixelmapAllocate(BR_PMT_RGBX_888, 1, 256, NULL, 0);
    gHorizon_material = BrMaterialAllocate("horizon");
    for (i = 0; i < CARPOCALYPSE2_ASIZE(cases); i++) {
        br_pixelmap* screen = BrPixelmapAllocate(BR_PMT_INDEX_8, 640, 4, NULL, 0);
        br_pixelmap* depth = BrPixelmapAllocate(BR_PMT_DEPTH_16, 640, 4, NULL, 0);
        br_matrix34 mat;
        int tint_scenes = 0;
        int j;

        SetTintedQuad(3, 0.f, cases[i].tint_right, 0.f, 480.f, 0.f, 0.f);
        gTintedPolys[3].actor->render_style = BR_RSTYLE_NONE; /* the game shows it only for its own scene */
        gHud_tinted4 = 3;
        gCar.car_master_actor->render_style = BR_RSTYLE_DEFAULT;
        BrMatrix34Identity(&mat);
        gScene_count = 0;
        DoARenderPass(&mat, gCamera, screen, depth, 1.f, 1, 1, 1);
        ExpectTrue(cases[i].what, gScene_count > 3 && gScene_count <= (int)CARPOCALYPSE2_ASIZE(gScenes));
        for (j = 0; j < gScene_count && j < (int)CARPOCALYPSE2_ASIZE(gScenes); j++) {
            if (gScenes[j].tints != 0) {
                tint_scenes++;
                ExpectInt("the tint is the second scene", j, 1);
                ExpectInt("the tint", gScenes[j].wide, cases[i].tint_wide);
            } else {
                ExpectInt("the view", gScenes[j].wide, 1);
                ExpectNear("aspect", gScenes[j].aspect, 16.f / 9.f, 1e-5);
            }
        }
        ExpectInt("one tint", tint_scenes, 1);
        ExpectInt("4:3 area afterwards", gWide, 0);
        BrPixelmapFree(depth);
        BrPixelmapFree(screen);
    }
    BrMaterialFree(gHorizon_material);
    gHorizon_material = old_horizon;
    BrPixelmapFree(gRender_palette);
    gRender_palette = old_palette;
    memset(&gNet_players[0], 0, sizeof(gNet_players[0]));
    gNumber_of_net_players = 0;
    gNet_mode = eNet_mode_none;
    gCurrent_net_game = NULL;
    gHud_tinted4 = -1;
    EndRace();
}

static const tC2_test g_tests[] = {
    C2_TEST(view_gets_wider),
    C2_TEST(switches),
    C2_TEST(views_of_the_race),
    C2_TEST(sky_follows_the_aspect),
    C2_TEST(tinted_poly_covers_screen),
    C2_TEST(screen_wide_tints_fill_the_window),
    C2_TEST(view_stays_wide_after_a_tint_in_it),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    UseSceneRecorder();
    return C2_RUN_TESTS("widescreen", g_tests, argc, argv, NULL);
}
