/* Eye adaptation tests (src/mods/eye_adaptation), and how it attaches to the game (src/overrides.h): how much of the sky
 * over the camera is roofed over, what the switches do, and what the GPU renderer is told. Runs without game data, a
 * window or a renderer: the roof is a small track model. */
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "c2_fn.h"
#include "explosions.h"
#include "globvars.h"
#include "render/sdl3gpurend/gpu_options.h"
#include "spark.h"
#include "eye_adaptation/eye_adaptation.h"
#include "eye_adaptation/eye_math.h"
#include "lights/lights.h"

#include "test_harness.h"

#include <brender/brender.h>

#include <stdlib.h>
#include <string.h>

/* Sets an environment variable; an empty value counts as not set. */
static void SetVariable(const char* pName, const char* pValue) {
#ifdef _WIN32
    _putenv_s(pName, pValue);
#else
    setenv(pName, pValue, 1);
#endif
}

/* Eye adaptation roof test: the cover is the fraction of up-rays that hit within their length (FindFace
 * t <= 1; no hit reports 100). Open sky gives 0, a tunnel 1, a ray ending exactly on a roof counts. */
static void test_eye_cover_fraction(void) {
    br_scalar open[C2_EYE_ROOF_RAYS] = { 100.f, 100.f, 100.f, 100.f, 100.f };
    br_scalar tunnel[C2_EYE_ROOF_RAYS] = { 0.4f, 0.5f, 0.5f, 0.6f, 0.6f };
    br_scalar edge[C2_EYE_ROOF_RAYS] = { 1.f, 1.01f, 100.f, 0.2f, 100.f };

    ExpectNear("open sky", EyeCoverFraction(open, C2_EYE_ROOF_RAYS), 0.0, 1e-6);
    ExpectNear("tunnel", EyeCoverFraction(tunnel, C2_EYE_ROOF_RAYS), 1.0, 1e-6);
    ExpectNear("two of five", EyeCoverFraction(edge, C2_EYE_ROOF_RAYS), 0.4, 1e-6);
    ExpectNear("no rays", EyeCoverFraction(open, 0), 0.0, 1e-6);
}

/* The switch as the GPU renderer's opening reads it. Invariant: on unless C2_EYE_ADAPT says 0, or C2_CLASSIC=1 is set
 * and C2_EYE_ADAPT is not. The renderer is asked for the same. The lights read their switches at the same place. */
static void test_switches(void) {
    static const struct {
        const char *what, *classic, *eye;
        int on;
    } cases[] = {
        { "nothing set", "", "", 1 },
        { "off", "", "0", 0 },
        { "classic", "1", "", 0 },
        { "classic, with eye adaptation", "1", "1", 1 },
        { "not classic", "0", "", 1 },
    };
    size_t i;

    SetVariable("C2_FIRE_LIGHT", "");
    for (i = 0; i < CARPOCALYPSE2_ASIZE(cases); i++) {
        tGpu_options options;

        memset(&options, 0, sizeof(options));
        options.eye_adaptation = -1;
        SetVariable("C2_CLASSIC", cases[i].classic);
        SetVariable("C2_EYE_ADAPT", cases[i].eye);
        gEye_adaptation_on = gFire_lights_on = -1;
        Mods_GpuRendererOpens(&options);
        ExpectInt(cases[i].what, gEye_adaptation_on, cases[i].on);
        ExpectInt("asked of the renderer", options.eye_adaptation, cases[i].on);
        ExpectInt("the lights too", gFire_lights_on, cases[i].classic[0] != '1');
    }
    SetVariable("C2_CLASSIC", "");
    SetVariable("C2_EYE_ADAPT", "");
    gEye_adaptation_on = gFire_lights_on = gCar_lights_on = 0;
}

/* A track that is one flat roof: 20 x 20 world units around the origin, pHeight up, seen from both sides. */
static br_actor* MakeRoof(float pHeight) {
    static br_material material;
    br_model* model = BrModelAllocate("roof", 4, 2);
    br_actor* track = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    int i;

    material.flags = BR_MATF_TWO_SIDED;
    for (i = 0; i < 4; i++) {
        BrVector3Set(&model->vertices[i].p, i & 1 ? 10.f : -10.f, pHeight, i & 2 ? 10.f : -10.f);
    }
    for (i = 0; i < 2; i++) {
        model->faces[i].vertices[0] = (br_uint_16)i;
        model->faces[i].vertices[1] = (br_uint_16)(i + 1);
        model->faces[i].vertices[2] = (br_uint_16)(i + 2);
        model->faces[i].material = &material;
        model->faces[i].smoothing = 1;
    }
    BrModelUpdate(model, BR_MODU_ALL);
    track->model = model;
    return track;
}

/* Puts the camera at (pX, 0, 0) and runs the game's MungeExplosions, as each race frame does. Returns the cover that
 * the renderer gets after the frame. */
static float CoverAt(float pX) {
    tGpu_options options;

    memset(&options, 0, sizeof(options));
    options.eye_adaptation = 7;
    options.eye_cover = -1.f;
    BrMatrix34Translate(&gCamera_to_world, pX, 0.f, 0.f);
    MungeExplosions();
    EyeAdaptation_FrameShown(&options);
    ExpectInt("other options untouched", options.eye_adaptation, 7);
    return options.eye_cover;
}

/* Each race frame finds the roof over the camera, from the game's MungeExplosions to the renderer. Invariant: 1 under a
 * low roof, 0 beside it and under one out of reach, part of it at its edge, and 0 when switched off or without a track. */
static void test_roof_over_the_camera(void) {
    br_actor* old_track = gTrack_actor;

    gNon_track_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    ResetExplosions();
    memset(gSmoke_column, 0, sizeof(gSmoke_column));
    gFire_lights_on = gCar_lights_on = 0;

    gEye_adaptation_on = 1;
    gTrack_actor = MakeRoof(1.f);
    ExpectNear("under the roof", CoverAt(2.f), 1.0, 1e-6);
    /* 0.1 outside: only the ray that leans back under the roof (0.36 at that height) hits it. */
    ExpectNear("just outside", CoverAt(10.1f), 0.2, 1e-6);
    ExpectNear("beside the roof", CoverAt(15.f), 0.0, 1e-6);
    ExpectNear("under it again", CoverAt(2.f), 1.0, 1e-6);

    gEye_adaptation_on = 0;
    ExpectNear("switched off", CoverAt(2.f), 0.0, 1e-6);
    gEye_adaptation_on = 1;
    ExpectNear("switched on", CoverAt(2.f), 1.0, 1e-6);
    gTrack_actor = NULL;
    ExpectNear("no track", CoverAt(2.f), 0.0, 1e-6);

    gTrack_actor = MakeRoof(C2_EYE_ROOF_REACH + 0.1f);
    ExpectNear("roof out of reach", CoverAt(2.f), 0.0, 1e-6);
    gTrack_actor = MakeRoof(-1.f);
    ExpectNear("floor, no roof", CoverAt(2.f), 0.0, 1e-6);

    /* The original function alone does not look for one. */
    gTrack_actor = MakeRoof(1.f);
    MungeExplosions__original();
    ExpectNear("the original does not look", gEye_cover, 0.0, 1e-6);

    gTrack_actor = old_track;
    gEye_adaptation_on = 0;
    gEye_cover = 0.f;
}

/* Eye adaptation: open sky keeps boost 0, a full roof gives the cap, in between is proportional; the eye
 * opens up slowly and closes faster, and never overshoots its target. */
static void test_eye_opens_and_closes(void) {
    float b;
    int i;

    ExpectNear("open sky untouched", C2EyeTargetBoost(0.f), 0.0, 1e-6);
    ExpectNear("half roofed", C2EyeTargetBoost(0.5f), 0.5 * C2_EYE_MAX_BOOST, 1e-6);
    ExpectNear("tunnel capped", C2EyeTargetBoost(1.f), C2_EYE_MAX_BOOST, 1e-6);
    ExpectNear("over 1 capped", C2EyeTargetBoost(3.f), C2_EYE_MAX_BOOST, 1e-6);
    ExpectNear("negative is open", C2EyeTargetBoost(-1.f), 0.0, 1e-6);
    ExpectNear("no time, no change", C2EyeAdaptStep(0.2f, 0.6f, 0.f), 0.2, 1e-6);
    /* After one dark time constant the eye is ~63% open; closing is faster than opening. */
    ExpectNear("opens over its time constant", C2EyeAdaptStep(0.f, 0.6f, C2_EYE_DARK_SECONDS), 0.6 * (1.0 - 0.36788), 1e-4);
    ExpectTrue("closes faster than it opens", 0.6f - C2EyeAdaptStep(0.6f, 0.f, 0.1f) > C2EyeAdaptStep(0.f, 0.6f, 0.1f));
    b = 0.f;
    for (i = 0; i < 600; i++) { /* 10 s: over 8 time constants */
        b = C2EyeAdaptStep(b, 0.5f, 1.f / 60.f);
        ExpectTrue("never overshoots", b <= 0.5f + 1e-6f);
    }
    ExpectNear("settles on the target", b, 0.5, 1e-3);
}

static const tC2_test g_tests[] = {
    C2_TEST(eye_cover_fraction),
    C2_TEST(switches),
    C2_TEST(roof_over_the_camera),
    C2_TEST(eye_opens_and_closes),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("eye_adaptation", g_tests, argc, argv, NULL);
}
