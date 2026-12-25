/* Texture filtering tests (src/mods/texture_filtering): what the three switches stand for, and what the two renderers for
 * graphics cards are told. Runs without game data, a window or a renderer. */
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "c2_fn.h"
#include "render/sdl3gpurend/gpu_options.h"
#include "texture_filtering/texture_filtering.h"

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

/* C2_ANISOTROPY: 8 by default; 0, 1 or junk is the original's bilinear filter; at most 16. */
static void test_parse_anisotropy(void) {
    ExpectInt("the default is 8", C2_ANISOTROPY_DEFAULT, 8);
    ExpectInt("unset is the default", ParseAnisotropy(NULL), 8);
    ExpectInt("empty is the default", ParseAnisotropy(""), 8);
    ExpectInt("0 is off", ParseAnisotropy("0"), 0);
    ExpectInt("1 is off", ParseAnisotropy("1"), 0);
    ExpectInt("junk is off", ParseAnisotropy("8x"), 0);
    ExpectInt("2", ParseAnisotropy("2"), 2);
    ExpectInt("16", ParseAnisotropy("16"), 16);
    ExpectInt("at most 16", ParseAnisotropy("64"), 16);
    ExpectInt("an absurd number is off", ParseAnisotropy("99999999999999999999"), 0);
}

/* C2_MSAA: 4 by default; 0, 1 or junk is off; otherwise 2, 4 or 8, whichever is not above the number. */
static void test_parse_multisampling(void) {
    ExpectInt("the default is 4", C2_MSAA_DEFAULT, 4);
    ExpectInt("unset is the default", ParseMultisampling(NULL), 4);
    ExpectInt("empty is the default", ParseMultisampling(""), 4);
    ExpectInt("0 is off", ParseMultisampling("0"), 0);
    ExpectInt("1 is off", ParseMultisampling("1"), 0);
    ExpectInt("junk is off", ParseMultisampling("4x"), 0);
    ExpectInt("2", ParseMultisampling("2"), 2);
    ExpectInt("3 rounds down to 2", ParseMultisampling("3"), 2);
    ExpectInt("6 rounds down to 4", ParseMultisampling("6"), 4);
    ExpectInt("8", ParseMultisampling("8"), 8);
    ExpectInt("at most 8", ParseMultisampling("16"), 8);
}

/* The switches as each renderer's opening reads them. Invariant: each is on unless it says no, or C2_CLASSIC=1 is set and it
 * is not. The OpenGL renderer gets the same anisotropy. */
static void test_switches(void) {
    static const struct {
        const char *what, *classic, *mipmaps, *anisotropy, *msaa;
        int expected_mipmaps, expected_anisotropy, expected_samples;
    } cases[] = {
        { "nothing set", "", "", "", "", 1, 8, 4 },
        { "no mipmaps", "", "0", "", "", 0, 8, 4 },
        { "no anisotropy", "", "", "0", "", 1, 0, 4 },
        { "jagged edges", "", "", "", "0", 1, 8, 0 },
        { "other levels", "", "1", "16", "2", 1, 16, 2 },
        { "classic", "1", "", "", "", 0, 0, 0 },
        { "classic, with smooth edges", "1", "", "", "8", 0, 0, 8 },
        { "classic, with sharp textures", "1", "1", "4", "", 1, 4, 0 },
        { "not classic", "0", "", "", "", 1, 8, 4 },
    };
    size_t i;

    for (i = 0; i < CARPOCALYPSE2_ASIZE(cases); i++) {
        tGpu_options options;
        int gl_anisotropy = -1;

        memset(&options, 0, sizeof(options));
        SetVariable("C2_CLASSIC", cases[i].classic);
        SetVariable("C2_MIPMAPS", cases[i].mipmaps);
        SetVariable("C2_ANISOTROPY", cases[i].anisotropy);
        SetVariable("C2_MSAA", cases[i].msaa);
        Mods_GpuRendererOpens(&options);
        TextureFiltering_GlRendererOpens(&gl_anisotropy);
        ExpectInt(cases[i].what, options.mipmaps, cases[i].expected_mipmaps);
        ExpectInt("anisotropy", options.anisotropy, cases[i].expected_anisotropy);
        ExpectInt("samples", options.samples, cases[i].expected_samples);
        ExpectInt("OpenGL", gl_anisotropy, cases[i].expected_anisotropy);
    }
    SetVariable("C2_CLASSIC", "");
    SetVariable("C2_MIPMAPS", "");
    SetVariable("C2_ANISOTROPY", "");
    SetVariable("C2_MSAA", "");
}

static const tC2_test g_tests[] = {
    C2_TEST(parse_anisotropy),
    C2_TEST(parse_multisampling),
    C2_TEST(switches),
};

int main(int argc, char** argv) {
    return C2_RUN_TESTS("texture_filtering", g_tests, argc, argv, NULL);
}
