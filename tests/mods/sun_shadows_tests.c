/* Sun shadow tests (src/mods/sun_shadows): what C2_SHADOWS stands for, the switches and what the GPU renderer is told, the
 * flat car shadows that give way, the track around the camera that the renderer gets as well, and where its shadow map looks.
 * Runs without game data, a window or a real renderer. */
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "brucetrk.h"
#include "c2_fn.h"
#include "globvars.h"
#include "globvrpb.h"
#include "graphics.h"
#include "render/sdl3gpurend/gpu_options.h"
#include "sun_shadows/shadow_math.h"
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

/* Where the shadow map looks (shadow_math.h). Invariants: the box centre sits ahead of
 * the camera (view -z) in the middle of the map; moving toward the sun lowers the depth (casters are
 * nearer the sun than what they shade); the box spans [-1, 1] across the beam; points between the
 * sun-side end and the far end of the box land in [0, 1]; degenerate input is rejected. */
static void test_shadow_matrix(void) {
    const float range = 10.f;
    float to_sun[3] = { 0.3f, 2.f, -0.5f }; /* any length: BRender bakes intensity into it */
    float len = sqrtf(0.09f + 4.f + 0.25f);
    float m[16];
    float centre[3] = { 0.f, 0.f, -C2_SHADOW_AHEAD * range };
    float p[3], out[3], at_centre[3];
    float zero[3] = { 0.f, 0.f, 0.f };
    int i;

    ExpectInt("zero direction rejected", C2ShadowMatrix(zero, range, m), 0);
    ExpectInt("zero range rejected", C2ShadowMatrix(to_sun, 0.f, m), 0);
    ExpectInt("valid input builds", C2ShadowMatrix(to_sun, range, m), 1);
    ExpectNear("w row is (0,0,0,1)", m[3] + m[7] + m[11], 0.f, 1e-6f);
    ExpectNear("w is 1", m[15], 1.f, 1e-6f);

    C2ShadowApply(m, centre, at_centre);
    ExpectNear("centre x", at_centre[0], 0.f, 1e-5f);
    ExpectNear("centre y", at_centre[1], 0.f, 1e-5f);
    ExpectNear("centre depth", at_centre[2], C2_SHADOW_TOWARD_SUN / (C2_SHADOW_TOWARD_SUN + 1.f), 1e-5f);

    /* One range toward the sun: same map texel, smaller depth. */
    for (i = 0; i < 3; i++) {
        p[i] = centre[i] + to_sun[i] / len * range;
    }
    C2ShadowApply(m, p, out);
    ExpectNear("toward the sun keeps x", out[0], 0.f, 1e-4f);
    ExpectNear("toward the sun keeps y", out[1], 0.f, 1e-4f);
    ExpectTrue("toward the sun is nearer", out[2] < at_centre[2]);
    /* The sun-side end of the box is depth 0, the far end depth 1. */
    for (i = 0; i < 3; i++) {
        p[i] = centre[i] + to_sun[i] / len * range * C2_SHADOW_TOWARD_SUN;
    }
    C2ShadowApply(m, p, out);
    ExpectNear("sun-side end is depth 0", out[2], 0.f, 1e-4f);
    for (i = 0; i < 3; i++) {
        p[i] = centre[i] - to_sun[i] / len * range;
    }
    C2ShadowApply(m, p, out);
    ExpectNear("far end is depth 1", out[2], 1.f, 1e-4f);

    /* Across the beam the box is +-range: a point one range sideways lands on the map edge. */
    {
        float side[3] = { m[0] * range, m[4] * range, m[8] * range }; /* the unit basis x axis */
        for (i = 0; i < 3; i++) {
            p[i] = centre[i] + side[i] * range;
        }
        C2ShadowApply(m, p, out);
        ExpectNear("one range across is the edge", fabsf(out[0]) + fabsf(out[1]), 1.f, 1e-4f);
    }

    /* Sun straight overhead in view space still gives a valid basis. */
    to_sun[0] = 0.f;
    to_sun[1] = 1.f;
    to_sun[2] = 0.f;
    ExpectInt("overhead sun builds", C2ShadowMatrix(to_sun, range, m), 1);
    C2ShadowApply(m, centre, out);
    ExpectNear("overhead centre x", out[0], 0.f, 1e-5f);
    ExpectTrue("overhead matrix finite", m[0] == m[0] && m[5] == m[5] && m[10] == m[10]);
}

/* The shadow sun keeps the track light's heading but sits C2_SHADOW_SUN_ELEVATION above the
 * horizon, even when the light points from below it; a light straight up gives an overhead sun. */
static void test_sun_direction(void) {
    const float up[3] = { 0.f, 2.f, 0.f };
    const float below[3] = { 3.f, -1.f, 0.f };
    const float overhead[3] = { 0.f, 5.f, 0.f };
    const float zero[3] = { 0.f, 0.f, 0.f };
    float el = C2_SHADOW_SUN_ELEVATION * 3.14159265f / 180.f;
    float s[3];

    ExpectTrue("sun from a light below the horizon", C2ShadowSunDirection(below, up, s));
    ExpectNear("heading kept (x)", s[0], cosf(el), 0.0001f);
    ExpectNear("raised to the elevation (y)", s[1], sinf(el), 0.0001f);
    ExpectNear("no sideways drift (z)", s[2], 0.f, 0.0001f);
    ExpectTrue("overhead light", C2ShadowSunDirection(overhead, up, s));
    ExpectNear("overhead stays overhead", s[1], 1.f, 0.0001f);
    ExpectInt("zero up is rejected", C2ShadowSunDirection(below, zero, s), 0);
}

/* The far cascade and off-screen caster reach: C2ShadowMatrix is C2ShadowMatrixAhead at C2_SHADOW_AHEAD,
 * and an object counts as a possible caster only near the near box centre (C2_SHADOW_CASTER_REACH ranges). */
static void test_far_part_and_reach(void) {
    float to_sun[3] = { 0.3f, 0.8f, 0.2f };
    float a[16], b[16];
    float range = 10.f;
    float centre_box[3] = { 0.f, 0.f, -C2_SHADOW_AHEAD * 10.f };
    float behind[3] = { 0.f, 0.f, 6.f };     /* 13.5 from the box centre: inside 15 */
    float far_behind[3] = { 0.f, 0.f, 20.f }; /* 27.5 away */
    float p[3] = { 1.f, -2.f, -20.f }, pa[3], pb[3];
    int i, same = 1;

    C2ShadowMatrix(to_sun, range, a);
    C2ShadowMatrixAhead(to_sun, range, C2_SHADOW_AHEAD, b);
    for (i = 0; i < 16; i++)
        same &= a[i] == b[i];
    ExpectInt("default box = ahead variant", same, 1);

    /* A bigger box maps the same far point closer to its centre. */
    C2ShadowMatrixAhead(to_sun, range * 3.f, C2_SHADOW_AHEAD, b);
    C2ShadowApply(a, p, pa);
    C2ShadowApply(b, p, pb);
    ExpectInt("far point outside the near box", fabsf(pa[0]) > 1.f || fabsf(pa[1]) > 1.f, 1);
    ExpectInt("far point inside the far box", fabsf(pb[0]) < 1.f && fabsf(pb[1]) < 1.f, 1);

    ExpectInt("box centre reaches", C2ShadowCasterInReach(centre_box, 0.f, range), 1);
    ExpectInt("just behind the camera reaches", C2ShadowCasterInReach(behind, 0.f, range), 1);
    ExpectInt("far behind does not", C2ShadowCasterInReach(far_behind, 0.f, range), 0);
    ExpectInt("a big object far behind does", C2ShadowCasterInReach(far_behind, 13.f, range), 1);
    ExpectInt("no range, no reach", C2ShadowCasterInReach(centre_box, 1.f, 0.f), 0);

    /* Box test: an overhead sun (shadow x/y = view x/-z), so a point above the box casts into it,
     * one beside it only when its radius (or the slack) reaches in, and one below the box does not. */
    {
        float sun_up[3] = { 0.f, 1.f, 0.f }, mb[16];
        float above[3] = { 0.f, 30.f, -7.5f }, beside[3] = { 12.f, 0.f, -7.5f }, below[3] = { 0.f, -500.f, -7.5f };
        C2ShadowMatrix(sun_up, range, mb);
        ExpectInt("high above the box casts", C2ShadowCasterInBox(mb, above, 0.f, range, 0.f), 1);
        ExpectInt("beside, too small", C2ShadowCasterInBox(mb, beside, 1.f, range, 0.f), 0);
        ExpectInt("beside, big enough", C2ShadowCasterInBox(mb, beside, 3.f, range, 0.f), 1);
        ExpectInt("beside, within slack", C2ShadowCasterInBox(mb, beside, 0.f, range, 0.25f), 1);
        ExpectInt("below the box does not", C2ShadowCasterInBox(mb, below, 1.f, range, 0.f), 0);
    }
}

static const tC2_test g_tests[] = {
    C2_TEST(parse_sun_shadow_map),
    C2_TEST(switches),
    C2_TEST(flat_car_shadows_give_way),
    C2_TEST(widen_column_range),
    C2_TEST(track_around_the_camera),
    C2_TEST(shadow_matrix),
    C2_TEST(sun_direction),
    C2_TEST(far_part_and_reach),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("sun_shadows", g_tests, argc, argv, NULL);
}
