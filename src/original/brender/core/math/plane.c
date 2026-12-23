#include "plane.h"

#include "core/std/brmath.h"

#include "c2_math.h"

#ifdef CARPOCALYPSE2_MATCHING
extern float C2_HOOK_CDECL BrFloatSqrt();
extern char IID_IDirectInputDevice2A[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_0058b95c[];
extern char gFloat_0058b960[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_0058b95c[];
extern char gMatchFloat_0058b960[];
#endif
#ifdef C2_USE_ASM
#include "asm/brender/core/math/plane/00536fb0_BrPlaneEquation.c"
#else
// FUNCTION: CARMA2_C 0x00536fb0
/* Compute the normalised plane equation `eqn = (nx, ny, nz, d)` passing through
 * `(v0, v1, v2)` where `d = dot(n, v0)`. Returns 0 on a valid triangle and 1 on
 * a degenerate/collinear triangle (falling back to normal (0, 0, 1)), matching
 * CARMA2_HW 0x00536fb0's x87 `fcom 0.0f; test ah, 0x40` check. */
br_int_32 C2_HOOK_CDECL BrPlaneEquation(br_vector4* eqn, const br_vector3* v0, const br_vector3* v1, const br_vector3* v2) {
    float ax;
    float ay;
    float az;
    float bx;
    float by;
    float bz;
    float nx;
    float ny;
    float nz;
    float d;
    float l;
    int degenerate;

    ax = v1->v[0] - v0->v[0];
    ay = v1->v[1] - v0->v[1];
    az = v1->v[2] - v0->v[2];
    bx = v2->v[0] - v0->v[0];
    by = v2->v[1] - v0->v[1];
    bz = v2->v[2] - v0->v[2];
    nx = ay * bz - az * by;
    ny = az * bx - ax * bz;
    nz = ax * by - ay * bx;
    l = nx * nx + ny * ny + nz * nz;
    l = BrFloatSqrt(l);
    /* x87 `fcom 0.0f; test ah, 0x40` triggers on both exact zero and NaN. */
    degenerate = (l == 0.f || isnan(l));
    if (degenerate) {
        nx = 0.f;
        ny = 0.f;
        nz = 1.f;
    } else {
        float inv_l = 1.f / l;
        if (inv_l == 0.f) {
            degenerate = 1;
        }
        nx = nx * inv_l;
        ny = ny * inv_l;
        nz = nz * inv_l;
    }
    d = nx * v0->v[0] + ny * v0->v[1] + nz * v0->v[2];
    eqn->v[0] = nx;
    eqn->v[1] = ny;
    eqn->v[2] = nz;
    eqn->v[3] = d;
    return degenerate;
}
#endif
