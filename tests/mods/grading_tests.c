/* Grading tests (src/mods/grading): the switches, and what the GPU renderer is told. Runs without game data, a window or a
 * renderer. */
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "c2_fn.h"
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

/* The switch as the GPU renderer's opening reads it. Invariant: on unless C2_GRADING says 0, or C2_CLASSIC=1 is set and
 * C2_GRADING is not. */
static void test_switches(void) {
    static const struct {
        const char *what, *classic, *grading;
        int on;
    } cases[] = {
        { "nothing set", "", "", 1 },
        { "off", "", "0", 0 },
        { "classic", "1", "", 0 },
        { "classic, with grading", "1", "1", 1 },
        { "not classic", "0", "", 1 },
    };
    size_t i;

    for (i = 0; i < CARPOCALYPSE2_ASIZE(cases); i++) {
        tGpu_options options;

        memset(&options, 0, sizeof(options));
        SetVariable("C2_CLASSIC", cases[i].classic);
        SetVariable("C2_GRADING", cases[i].grading);
        Mods_GpuRendererOpens(&options);
        ExpectInt(cases[i].what, options.grading, cases[i].on);
    }
    SetVariable("C2_CLASSIC", "");
    SetVariable("C2_GRADING", "");
}

static const tC2_test g_tests[] = {
    C2_TEST(switches),
};

int main(int argc, char** argv) {
    return C2_RUN_TESTS("grading", g_tests, argc, argv, NULL);
}
