#ifndef CARPOCALYPSE2_SDL3_RASTER_H
#define CARPOCALYPSE2_SDL3_RASTER_H

#include <math.h>

/*
 * Pixel rows a triangle with vertical extent [ymin, ymax) (screen pixels) covers in the SDL3
 * software rasterizer (sdl3_plib.c): rows whose centre y + 0.5 lies in [ymin, ymax), as
 * *first..*last inclusive (*first > *last when none). The half-open range makes triangles that
 * share a horizontal edge cover each row exactly once: using ceil(ymin) as the first row
 * skipped the row whose centre sits between the shared edge and the next integer, which showed
 * as background-coloured lines across flat, grid-like ground.
 */
static __inline void SdlRasterRowRange(double ymin, double ymax, int* first, int* last) {
    *first = (int)ceil(ymin - 0.5);
    *last = (int)ceil(ymax - 0.5) - 1;
}

/*
 * Per-pixel depth step along a span in the SDL3 software rasterizer. pL1_step, pL2_step are the
 * per-pixel (x) changes of the barycentric weights of vertices 1 and 2; pSz0..2 are the vertices'
 * C_SZ values (16-bit depth-buffer units). C_SZ comes from z/w after the perspective divide, so it
 * is linear in screen space and is stepped affinely. Interpolating it "perspective-correctly"
 * (SZ/W over 1/W, as for UVs) divides by w twice: on large triangles close to the camera it
 * pulled the ground's depth towards the camera by thousands of units, drawing the road over the
 * lower half of the player's car.
 */
static __inline double SdlRasterDepthStep(double pL1_step, double pL2_step, double pSz0, double pSz1, double pSz2) {
    return pL1_step * (pSz1 - pSz0) + pL2_step * (pSz2 - pSz0);
}

#endif /* CARPOCALYPSE2_SDL3_RASTER_H */
