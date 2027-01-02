/* The console renderer's CPU work, checked without a 3DS or a graphics driver. */
#include "test_harness.h"
#include "render/c3drend/pica_geometry.h"
#include "render/c3drend/pica_pixels.h"

#include <string.h>

/* The chip interleaves x and y bits inside each 8x8 tile. Tiles themselves run left to right. */
static void test_texture_layout(void) {
    uint8_t rgba[8][16][4] = { 0 };
    uint16_t texture[128];
    int blended;

    ExpectInt("round up", C2PicaTextureSide(65), 128);
    ExpectInt("limit large images", C2PicaTextureSide(1024), 256);
    ExpectInt("stop when the short side reaches 8", C2PicaLevels(128, 32), 3);
    memset(rgba, 255, sizeof(rgba));
    ExpectInt("opaque", C2PicaChooseFormat(&rgba[0][0][0], 128, &blended), ePica_rgb565);
    ExpectInt("no blending", blended, 0);
    rgba[1][10][1] = rgba[1][10][2] = 0;
    C2PicaTile(&rgba[0][0][0], 16, 8, ePica_rgb565, texture);
    ExpectInt("red in tile two at local (2,1)", texture[64 + 6], 0xf800);
    ExpectInt("tile one still white", texture[6], 0xffff);
    rgba[1][10][3] = 0;
    ExpectInt("cutout", C2PicaChooseFormat(&rgba[0][0][0], 128, &blended), ePica_rgba5551);
    ExpectInt("uses alpha", blended, 1);
    rgba[7][15][3] = 64;
    ExpectInt("soft alpha", C2PicaChooseFormat(&rgba[0][0][0], 128, &blended), ePica_rgba4);
}

/* A single red pixel against clear black remains red at a quarter opacity, including in-place. */
static void test_mipmap_edges(void) {
    uint8_t rgba[16] = { 255, 0, 0, 255 };

    C2PicaHalve(rgba, 2, 2, rgba);
    ExpectInt("no dark fringe", rgba[0], 255);
    ExpectInt("one of four", rgba[3], 64);
}

/* A partial update covers the touched tile only. Erasing its last pixel must clear the old texture. */
static void test_overlay(void) {
    uint16_t source[16 * 32];
    uint32_t texture[128] = { 0 };
    tPica_overlay state = { { 0 } };

    C2PicaFill(source, 32, 32, 16, -1, 0, 33, 16, C2_PICA_KEY);
    texture[0] = 123;
    source[16] = 0x07e0;
    ExpectInt("one dirty tile", C2PicaShrinkKeyed(source, 32, 32, 16, 16, 0, 1, 1, texture, 16, &state), 1);
    ExpectInt("green with quarter coverage", texture[64], 0x00ff0040);
    ExpectInt("left tile untouched", texture[0], 123);
    source[16] = C2_PICA_KEY;
    ExpectInt("no dirty tile", C2PicaShrinkKeyed(source, 32, 32, 16, 16, 0, 1, 1, texture, 16, &state), 0);
    ExpectInt("no stale pixel", texture[64], 0);
}

/* Cut the shadow at x=0. The intersections interpolate UVs in model space, including after a translation. */
static void test_shadow_clip(void) {
    float transform[4][4] = { { 1 }, { 0, 1 }, { 0, 0, 1 }, { -1, 0, 0, 1 } };
    const float planes[][4] = { { 1, 0, 0, 0 }, { -1, 0, 0, -2 } };
    const tPica_vertex vertices[3] = {
        { { 0, 0, 0 }, { 0, 0 } }, { { 2, 0, 0 }, { 1, 0 } }, { { 2, 2, 0 }, { 1, 1 } }
    };
    const tPica_vertex* triangle[] = { vertices, vertices + 1, vertices + 2 };
    tPica_vertex out[C2_PICA_CUT_CORNERS(2)];
    int n = C2PicaCutTriangle(triangle, transform, planes, 1, out);

    if (ExpectInt("clipped quad", n, 4)) {
        ExpectNear("first intersection", out[0].p[0], 1, 1e-6);
        ExpectNear("interpolated texture", out[3].uv[1], .5, 1e-6);
    }
    ExpectInt("fully outside", C2PicaCutTriangle(triangle, transform, planes, 2, out), 0);
    ExpectInt("translation preserves winding", C2PicaMirrors(transform), 0);
    transform[0][0] = -1;
    ExpectInt("mirror reverses winding", C2PicaMirrors(transform), 1);
}

static const tC2_test g_tests[] = {
    C2_TEST(texture_layout),
    C2_TEST(mipmap_edges),
    C2_TEST(overlay),
    C2_TEST(shadow_clip),
};

/* Run the selected PICA200 checks on the host. */
int main(int argc, char** argv) {
    return C2_RUN_TESTS("pica_pixels", g_tests, argc, argv, NULL);
}
