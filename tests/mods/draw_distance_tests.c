/* Draw distance tests (src/mods/draw_distance): what C2_DRAW_DISTANCE stands for, the switches, and what the GPU renderer
 * is told. That the race view and the mirror use it is checked in widescreen_tests.c, with the other changes to the race
 * view. Runs without game data, a window or a renderer. */
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "c2_fn.h"
#include "render/sdl3gpurend/gpu_options.h"
#include "draw_distance/draw_distance.h"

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

/* C2_DRAW_DISTANCE: unset is twice the game's distance; below 1 or junk is the original; clamped to 4. */
static void test_parse_draw_distance(void) {
    ExpectNear("unset is 2", ParseDrawDistance(NULL), 2.0, 1e-6);
    ExpectNear("empty is 2", ParseDrawDistance(""), 2.0, 1e-6);
    ExpectNear("1 is the original", ParseDrawDistance("1"), 1.0, 1e-6);
    ExpectNear("1.5", ParseDrawDistance("1.5"), 1.5, 1e-6);
    ExpectNear("2.25", ParseDrawDistance("2.25"), 2.25, 1e-6);
    ExpectNear("0 is the original", ParseDrawDistance("0"), 1.0, 1e-6);
    ExpectNear("0.5 is the original", ParseDrawDistance("0.5"), 1.0, 1e-6);
    ExpectNear("junk is the original", ParseDrawDistance("far"), 1.0, 1e-6);
    ExpectNear("a number with junk is the original", ParseDrawDistance("3x"), 1.0, 1e-6);
    ExpectNear("capped at 4", ParseDrawDistance("10"), 4.0, 1e-6);
}

/* The switch as the GPU renderer's opening reads it. Invariant: the default unless C2_DRAW_DISTANCE is set, the original
 * distance with C2_CLASSIC=1, and the variable of its own wins. The renderer is told the same. */
static void test_switches(void) {
    static const struct {
        const char *what, *classic, *distance;
        float expected;
    } cases[] = {
        { "nothing set", "", "", C2_DRAW_DISTANCE_DEFAULT },
        { "original", "", "1", 1.f },
        { "off", "", "0", 1.f },
        { "three times", "", "3", 3.f },
        { "classic", "1", "", 1.f },
        { "classic, but 1.5 times", "1", "1.5", 1.5f },
        { "not classic", "0", "", C2_DRAW_DISTANCE_DEFAULT },
    };
    size_t i;

    for (i = 0; i < CARPOCALYPSE2_ASIZE(cases); i++) {
        tGpu_options options;

        memset(&options, 0, sizeof(options));
        SetVariable("C2_CLASSIC", cases[i].classic);
        SetVariable("C2_DRAW_DISTANCE", cases[i].distance);
        gDraw_distance = -1.f;
        Mods_GpuRendererOpens(&options);
        ExpectNear(cases[i].what, gDraw_distance, cases[i].expected, 1e-6);
        ExpectNear("told the renderer", options.draw_distance, cases[i].expected, 1e-6);
    }
    SetVariable("C2_CLASSIC", "");
    SetVariable("C2_DRAW_DISTANCE", "");
    gDraw_distance = 1.f;
}

static const tC2_test g_tests[] = {
    C2_TEST(parse_draw_distance),
    C2_TEST(switches),
};

int main(int argc, char** argv) {
    return C2_RUN_TESTS("draw_distance", g_tests, argc, argv, NULL);
}
