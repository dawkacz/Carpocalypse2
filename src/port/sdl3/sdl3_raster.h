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
 * x where the edge from (x0, y0) to (x1, y1), which is not horizontal, crosses the height y. Two triangles that share an
 * edge name its ends in opposite order, so the ends are sorted first: both get the same x, to the last bit.
 */
static __inline double SdlRasterEdgeX(double x0, double y0, double x1, double y1, double y) {
    if (y0 > y1) {
        return x1 + (x0 - x1) * ((y - y1) / (y0 - y1));
    }
    return x0 + (x1 - x0) * ((y - y0) / (y1 - y0));
}

/*
 * Pixels of a row that a triangle covers whose edges are at xa and xb (xa <= xb): those with their centre x + 0.5 in
 * [xa, xb), as *first..*last inclusive (*first > *last when none). Like the rows of SdlRasterRowRange, a pixel whose
 * centre is on the edge between two triangles belongs to one of them. Both drew it before, which showed as bright lines
 * across half transparent pictures.
 */
static __inline void SdlRasterColumnRange(double xa, double xb, int* first, int* last) {
    *first = (int)ceil(xa - 0.5);
    *last = (int)ceil(xb - 0.5) - 1;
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
