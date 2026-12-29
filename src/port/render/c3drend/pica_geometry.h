#ifndef C3DREND_PICA_GEOMETRY_H
#define C3DREND_PICA_GEOMETRY_H

/* Triangles in the form that the graphics chip of the Nintendo 3DS reads, and what the chip cannot do with them itself.
 * Plain C without the console's headers, so that tests/port/pica_pixels_tests.c runs on a computer. */

#include <stdint.h>

/* One vertex, as model.v.pica gets it. */
typedef struct tPica_vertex {
    float p[3];
    float uv[2];
    int8_t n[4];   /* times 127; the shader makes it a unit vector again */
    uint8_t c[4];  /* red, green, blue, alpha */
} tPica_vertex;

/* The most corners that a triangle has after it was cut by some planes: each plane can add one. */
#define C2_PICA_CUT_CORNERS(planes) (3 + (planes))

/* A component of a normal (-1..1) as a byte. */
static inline int8_t C2PicaNormalByte(float n) {
    if (!(n > -1.f)) { /* also for a value that is no number */
        return -127;
    }
    if (n > 1.f) {
        return 127;
    }
    return (int8_t)(n * 127.f + (n < 0.f ? -.5f : .5f));
}

/* Cuts away what lies behind any of the planes. The chip has one clip plane, but the shadow of a car has up to six.
 * triangle: three vertices. planes: x, y, z, w in the space of transform's result; what gives a positive product stays.
 * transform: rows of a matrix that vectors are multiplied with from the left (BRender's order).
 * out: room for C2_PICA_CUT_CORNERS(count) vertices, which are a convex polygon in the order of the triangle.
 * Returns the number of vertices: 0 when nothing is left. */
int C2PicaCutTriangle(const tPica_vertex* const triangle[3], const float transform[4][4], const float (*planes)[4],
    int count, tPica_vertex* out);

/* Nonzero when a transform turns the front of a triangle to the back (a mirror does). */
int C2PicaMirrors(const float transform[4][4]);

/* The matrix for normals that belongs to the upper 3x3 of a transform, up to a positive factor. It is right for transforms
 * that stretch and mirror, too. */
void C2PicaNormalMatrix(const float transform[4][3], float out[3][3]);

#endif
