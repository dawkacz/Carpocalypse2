/* Sun shadow tests (src/mods/sun_shadows): what C2_SHADOWS stands for, the switches and what the GPU renderer is told, the
 * flat car shadows that give way, and the track around the camera that the renderer gets as well. How the renderer
 * places the shadows is checked in brender_v1db_tests.c. Runs without game data, a window or a real renderer. */
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "brucetrk.h"
#include "c2_fn.h"
#include "globvars.h"
#include "globvrpb.h"
#include "graphics.h"
#include "sdl3/gpu_options.h"
#include "sun_shadows/sun_shadows.h"

#include "stand_in_renderer.h"
#include "test_harness.h"

#include <brender/brender.h>

#include <stdlib.h>
#include <string.h>

extern br_scalar gYon_factor;
extern int gFancy_shadow;
extern tShadow_level gShadow_level;

/* Sets an environment variable; an empty value counts as not set. */
static void SetVariable(const char* pName, const char* pValue) {
#ifdef _WIN32
    _putenv_s(pName, pValue);
#else
    setenv(pName, pValue, 1);
#endif
}

/* C2_SHADOWS: on by default (a 2048 map); 0 or junk is off; 1, or any small number, is the default size; larger values
 * round down to a power of two, at most 8192. */
static void test_parse_sun_shadow_map(void) {
    ExpectInt("default size is 2048", C2_SUN_SHADOW_MAP_DEFAULT, 2048);
    ExpectInt("unset is the default size", ParseSunShadowMap(NULL), C2_SUN_SHADOW_MAP_DEFAULT);
    ExpectInt("empty is the default size", ParseSunShadowMap(""), C2_SUN_SHADOW_MAP_DEFAULT);
    ExpectInt("0 is off", ParseSunShadowMap("0"), 0);
    ExpectInt("junk is off", ParseSunShadowMap("on"), 0);
    ExpectInt("a number with junk is off", ParseSunShadowMap("4096x"), 0);
    ExpectInt("1 is the default size", ParseSunShadowMap("1"), C2_SUN_SHADOW_MAP_DEFAULT);
    ExpectInt("511 is the default size", ParseSunShadowMap("511"), C2_SUN_SHADOW_MAP_DEFAULT);
    ExpectInt("512", ParseSunShadowMap("512"), 512);
    ExpectInt("3000 rounds down to 2048", ParseSunShadowMap("3000"), 2048);
    ExpectInt("4096", ParseSunShadowMap("4096"), 4096);
    ExpectInt("at most 8192", ParseSunShadowMap("65536"), 8192);
    ExpectInt("an absurd number is off", ParseSunShadowMap("99999999999999999999"), 0);
}

/* The switches as the GPU renderer's opening reads them. Invariant: on unless C2_SHADOWS says no, or C2_CLASSIC=1 is set
 * and C2_SHADOWS is not. The renderer is told the size and the range, and the game's side is on when that size is not 0. */
static void test_switches(void) {
    static const struct {
        const char *what, *classic, *shadows, *range;
        int map;
        float expected_range;
    } cases[] = {
        { "nothing set", "", "", "", C2_SUN_SHADOW_MAP_DEFAULT, 0.f },
        { "off", "", "0", "", 0, 0.f },
        { "junk", "", "on", "", 0, 0.f },
        { "a larger map", "", "4096", "", 4096, 0.f },
        { "a range", "", "", "12.5", C2_SUN_SHADOW_MAP_DEFAULT, 12.5f },
        { "classic", "1", "", "", 0, 0.f },
        { "classic, but with shadows", "1", "1", "", C2_SUN_SHADOW_MAP_DEFAULT, 0.f },
        { "not classic", "0", "", "", C2_SUN_SHADOW_MAP_DEFAULT, 0.f },
    };
    size_t i;

    for (i = 0; i < CARPOCALYPSE2_ASIZE(cases); i++) {
        tGpu_options options;

        memset(&options, 0, sizeof(options));
        SetVariable("C2_CLASSIC", cases[i].classic);
        SetVariable("C2_SHADOWS", cases[i].shadows);
        SetVariable("C2_SHADOW_RANGE", cases[i].range);
        gSun_shadows_on = -1;
        Mods_GpuRendererOpens(&options);
        ExpectInt(cases[i].what, options.sun_shadow_map, cases[i].map);
        ExpectNear("range", options.sun_shadow_range, cases[i].expected_range, 1e-6);
        ExpectInt("the game's side", gSun_shadows_on, cases[i].map != 0);
    }
    SetVariable("C2_CLASSIC", "");
    SetVariable("C2_SHADOWS", "");
    SetVariable("C2_SHADOW_RANGE", "");
    gSun_shadows_on = 0;
}

/* The flat shadows of cars, through the game's own RenderShadows. With fancy shadows on, the original's last step puts
 * back the shade tables that it darkened, which shows here whether it ran. Invariant: it runs exactly when there are no
 * sun shadows. No car is active, so nothing is drawn. */
static void test_flat_car_shadows_give_way(void) {
    tShadow_level old_level = gShadow_level;
    br_renderer* old_renderer = v1db.renderer;
    br_pixelmap table;
    br_pixelmap copy;
    int on;

    v1db.renderer = NULL; /* so the tables only change in memory */
    gShadow_level = eShadow_us_only;
    gFancy_shadow = 1;
    gSaved_table_count = 1;
    gSaved_shade_tables[0].original = &table;
    gSaved_shade_tables[0].copy = &copy;
    memset(&copy, 0, sizeof(copy));
    copy.height = 7;
    for (on = 0; on < 2; on++) {
        memset(&table, 0, sizeof(table));
        gSun_shadows_on = on;
        RenderShadows(NULL, NULL, NULL, NULL);
        ExpectInt(on ? "sun shadows: no flat ones" : "no sun shadows: the original", table.height, on ? 0 : 7);
    }
    gSun_shadows_on = 0;
    gFancy_shadow = 0;
    gSaved_table_count = 0;
    gShadow_level = old_level;
    v1db.renderer = old_renderer;
}

/* The range of columns is widened around the camera's column, never made smaller, and stays inside the track. */
static void test_widen_column_range(void) {
    tU8 lo = 5, hi = 9;

    WidenColumnRange(&lo, &hi, 5, 3, 20);
    ExpectInt("wider below", lo, 2);
    ExpectInt("as before above", hi, 9);
    WidenColumnRange(&lo, &hi, 1, 4, 20);
    ExpectInt("not below 0", lo, 0);
    WidenColumnRange(&lo, &hi, 18, 5, 20);
    ExpectInt("not above the last column", hi, 19);
    ExpectInt("as before below", lo, 0);
}

#define COLUMNS_X 20
#define COLUMNS_Z 16

/* Which columns of the track the game handed to the renderer. */
static int gDrawn[COLUMNS_Z][COLUMNS_X];

/* Every column of the test's track has its own place in the matrix. */
static br_error C2_HOOK_CDECL RecordColumn(br_renderer* pRenderer, br_matrix34_f* pMatrix) {
    (void)pRenderer;
    gDrawn[(int)pMatrix->m[3][2]][(int)pMatrix->m[3][0]]++;
    return 0;
}

/* Expects columns pMin_x..pMax_x, pMin_z..pMax_z to be drawn once each, and no others. */
static void ExpectDrawn(const char* pWhat, int pMin_x, int pMax_x, int pMin_z, int pMax_z) {
    int wrong = 0;
    int x;
    int z;

    for (z = 0; z < COLUMNS_Z; z++) {
        for (x = 0; x < COLUMNS_X; x++) {
            wrong += gDrawn[z][x] != (x >= pMin_x && x <= pMax_x && z >= pMin_z && z <= pMax_z);
        }
    }
    ExpectInt(pWhat, wrong, 0);
}

/* The track around the camera, through the game's own RenderTrack. The camera is in the middle of column (10, 8) of 10 by
 * 10 units each, looks along -z and sees 24 units far, 24 to each side at that distance. Invariant: without sun shadows
 * the game draws the columns in view and one more around them, so one row behind the camera. With them it draws all
 * columns within 24 units of the camera, and one more around those, to all sides. */
static void test_track_around_the_camera(void) {
    static tTrack_square squares[COLUMNS_Z][COLUMNS_X];
    static tTrack_square* rows[COLUMNS_Z];
    br_scalar old_yon_factor = gYon_factor;
    tTrack_spec track;
    br_actor* world = BrActorAllocate(BR_ACTOR_NONE, NULL);
    br_actor* camera = BrActorAdd(world, BrActorAllocate(BR_ACTOR_CAMERA, NULL));
    br_camera* camera_data = camera->type_data;
    br_pixelmap* screen = BrPixelmapAllocate(BR_PMT_INDEX_8, 64, 48, NULL, 0);
    br_pixelmap* depth = BrPixelmapAllocate(BR_PMT_DEPTH_16, 64, 48, NULL, 0);
    br_matrix34 camera_to_world;
    int on;
    int x;
    int z;

    memset(&track, 0, sizeof(track));
    track.ncolumns_x = COLUMNS_X;
    track.ncolumns_z = COLUMNS_Z;
    track.column_size_x = track.column_size_z = 10.f;
    track.columns = rows;
    for (z = 0; z < COLUMNS_Z; z++) {
        rows[z] = squares[z];
        for (x = 0; x < COLUMNS_X; x++) {
            br_actor* column = BrActorAllocate(BR_ACTOR_NONE, NULL);

            /* A child, because an actor with nothing under it is not drawn. */
            BrActorAdd(column, BrActorAllocate(BR_ACTOR_NONE, NULL));
            column->t.type = BR_TRANSFORM_MATRIX34;
            BrMatrix34Translate(&column->t.t.mat, (float)x, 0.f, (float)z);
            squares[z][x].actor_0x0 = squares[z][x].actor_0x4 = column;
        }
    }
    camera_data->hither_z = 0.5f;
    camera_data->yon_z = 24.f;
    camera_data->aspect = 1.f;
    camera_data->field_of_view = BR_ANGLE_DEG(90);
    gYon_factor = 1.f;
    BrMatrix34Translate(&camera_to_world, 105.f, 0.f, 85.f);
    UseStandInRenderer(NULL, RecordColumn);
    for (on = 0; on < 2; on++) {
        gSun_shadows_on = on;
        BrZbsSceneRenderBegin(world, camera, screen, depth);
        memset(gDrawn, 0, sizeof(gDrawn));
        RenderTrack(world, &track, camera, &camera_to_world);
        BrZbsSceneRenderEnd();
        if (on) {
            ExpectDrawn("within reach to all sides", 10 - 3 - 1, 10 + 3 + 1, 8 - 3 - 1, 8 + 3 + 1);
        } else {
            ExpectDrawn("in view", 10 - 2 - 1, 10 + 2 + 1, 8 - 2 - 1, 8 + 1);
        }
    }
    gSun_shadows_on = 0;
    gYon_factor = old_yon_factor;
    BrPixelmapFree(depth);
    BrPixelmapFree(screen);
}

static const tC2_test g_tests[] = {
    C2_TEST(parse_sun_shadow_map),
    C2_TEST(switches),
    C2_TEST(flat_car_shadows_give_way),
    C2_TEST(widen_column_range),
    C2_TEST(track_around_the_camera),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("sun_shadows", g_tests, argc, argv, NULL);
}
