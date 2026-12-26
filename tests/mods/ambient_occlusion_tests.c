/* Ambient occlusion tests (src/mods/ambient_occlusion): the switches, what the GPU renderer is told, and the numbers that its
 * shader works with. Runs without game data, a window or a renderer. */
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "c2_fn.h"
#include "ambient_occlusion/ao_math.h"
#include "render/sdl3gpurend/gpu_options.h"

#include "test_harness.h"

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

/* The switch as the GPU renderer's opening reads it. Invariant: on unless C2_SSAO says 0, or C2_CLASSIC=1 is set and C2_SSAO
 * is not. */
static void test_switches(void) {
    static const struct {
        const char *what, *classic, *occlusion;
        int on;
    } cases[] = {
        { "nothing set", "", "", 1 },
        { "off", "", "0", 0 },
        { "any positive number", "", "20", 1 },
        { "junk", "", "no", 0 },
        { "classic", "1", "", 0 },
        { "classic, with ambient occlusion", "1", "1", 1 },
    };
    size_t i;

    for (i = 0; i < CARPOCALYPSE2_ASIZE(cases); i++) {
        tGpu_options options;

        memset(&options, 0, sizeof(options));
        SetVariable("C2_CLASSIC", cases[i].classic);
        SetVariable("C2_SSAO", cases[i].occlusion);
        Mods_GpuRendererOpens(&options);
        ExpectInt(cases[i].what, options.ambient_occlusion, cases[i].on);
    }
    SetVariable("C2_CLASSIC", "");
    SetVariable("C2_SSAO", "");
}

/* The AO depth texture is half the window: a viewport maps to the same window fraction of it,
 * offsets included, and an empty texture is rejected. */
static void test_viewport_in_the_texture(void) {
    float r[4];

    ExpectTrue("full window", C2AoRect(0.f, 0.f, 1280.f, 720.f, 640, 360, r));
    ExpectNear("full u0", r[0], 0.f, 1e-6f);
    ExpectNear("full v0", r[1], 0.f, 1e-6f);
    ExpectNear("full du", r[2], 1.f, 1e-6f);
    ExpectNear("full dv", r[3], 1.f, 1e-6f);
    ExpectTrue("letterboxed view", C2AoRect(160.f, 90.f, 960.f, 540.f, 640, 360, r));
    ExpectNear("offset u0", r[0], 0.125f, 1e-6f);
    ExpectNear("offset v0", r[1], 0.125f, 1e-6f);
    ExpectNear("offset du", r[2], 0.75f, 1e-6f);
    ExpectNear("offset dv", r[3], 0.75f, 1e-6f);
    ExpectInt("empty texture", C2AoRect(0.f, 0.f, 10.f, 10.f, 0, 5, r), 0);
}

/* A sample level with its own surface must never count as buried, or far slopes get striped: the nearest
 * depth texel can be off by up to half a texel's worth of the slope. */
static void test_own_slope_is_not_buried(void) {
    const float proj = 1.73f;
    const float rows = 360.f;
    const float half_texel = 60.f / (proj * rows); /* view units at depth 60 */

    /* A hillside 60 units away, 20 degrees off the line of sight. */
    ExpectTrue("clears its own slope", C2AoMargin(60.f, 0.342f, proj, rows) > half_texel * 2.747f);
    ExpectNear("y flipped", C2AoMargin(60.f, 0.342f, -proj, rows), C2AoMargin(60.f, 0.342f, proj, rows), 1e-6f);
    ExpectNear("facing away", C2AoMargin(60.f, -0.342f, proj, rows), C2AoMargin(60.f, 0.342f, proj, rows), 1e-6f);
    /* Close up and face on, creases still show: the plain margin. */
    ExpectNear("face on", C2AoMargin(60.f, 1.f, proj, rows), 0.02f * C2_AO_RADIUS, 1e-6f);
    ExpectNear("near", C2AoMargin(0.5f, 0.9f, proj, rows), 0.02f * C2_AO_RADIUS, 1e-6f);
}

static const tC2_test g_tests[] = {
    C2_TEST(switches),
    C2_TEST(viewport_in_the_texture),
    C2_TEST(own_slope_is_not_buried),
};

int main(int argc, char** argv) {
    return C2_RUN_TESTS("ambient_occlusion", g_tests, argc, argv, NULL);
}
