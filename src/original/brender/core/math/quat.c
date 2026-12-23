#include "quat.h"

#include "matrix34.h"
#include "matrix4.h"

#include "c2_math.h"

#define M(x, y) mat->m[x][y]
#define M_DIAG(x) (((br_scalar*)mat->m)[4*(x)])
#define Q_EL(e) (((br_scalar*)&(q->x))[(e)])

#ifdef CARPOCALYPSE2_MATCHING
extern char IID_IDirectInputDevice2A[];
extern void __cdecl _CIacos();
extern br_uint_8 _CombineTransforms[7][7];
extern void __cdecl _ftol();
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_0058b920[];
extern char gData_0066cc20[];
extern char gDouble_0058b928[];
extern char gDouble_0058b930[];
extern char gFloat_0058b918[];
extern char gFloat_0058b91c[];
extern char gFloat_0058b924[];
extern char gFloat_0058b93c[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_0058b920[];
extern char gMatchData_0066cc20[];
extern char gMatchDouble_0058b928[];
extern char gMatchDouble_0058b930[];
extern char gMatchFloat_0058b918[];
extern char gMatchFloat_0058b91c[];
extern char gMatchFloat_0058b924[];
extern char gMatchFloat_0058b93c[];
#endif
#ifdef C2_USE_ASM
#include "asm/brender/core/math/quat/005355e0_BrQuatMul.c"
#else
// FUNCTION: CARMA2_C 0x005355e0
br_quat* C2_HOOK_CDECL BrQuatMul(br_quat* q, const br_quat* l, const br_quat* r) {
    br_scalar x1;
    br_scalar x2;
    br_scalar x3;
    br_scalar x4;
    br_scalar s;

    x1 = (l->x + l->z) * (r->y + r->x);
    x2 = (l->w + l->y) * (r->w - r->z);
    x3 = (l->w - l->y) * (r->w + r->z);
    s = x1 + x2 + x3;
    x4 = ((l->z - l->x) * (r->x - r->y) + s) * 0.5f;
    q->x = x4 + (l->w + l->x) * (r->w + r->x) - s;
    q->y = x4 + (l->w - l->x) * (r->z + r->y) - x3;
    q->z = x4 + (l->y + l->z) * (r->w - r->x) - x2;
    q->w = x4 + (l->z - l->y) * (r->y - r->z) - x1;
    return q;
}
#endif

#ifdef C2_USE_ASM
#include "asm/brender/core/math/quat/00535710_BrQuatNormalise.c"
#else
// FUNCTION: CARMA2_C 0x00535710
br_quat* C2_HOOK_CDECL BrQuatNormalise(br_quat* q, const br_quat* qq) {
    br_scalar s;

    s = 1.0f / (float)sqrt(qq->x * qq->x + qq->y * qq->y + qq->z * qq->z + qq->w * qq->w);
    q->x = qq->x * s;
    q->y = qq->y * s;
    q->z = qq->z * s;
    q->w = qq->w * s;
    return q;
}
#endif

#ifdef C2_USE_ASM
#include "asm/brender/core/math/quat/00535790_BrQuatInvert.c"
#else
// FUNCTION: CARMA2_C 0x00535790
br_quat* C2_HOOK_CDECL BrQuatInvert(br_quat* q, const br_quat* qq) {

    q->x = -qq->x;
    q->y = -qq->y;
    q->z = -qq->z;
    q->w = qq->w;
    return q;
}
#endif

/* Spherical interpolation q = slerp(l, r, a) with `spins` extra half turns, taking the shorter arc
 * (r is negated when l . r < 0). a = 0 gives l, a = 1 gives r. Returns q.
 * Like the original, the angles are quantised to 16-bit br_angle units (truncated, wrapped mod 2^16)
 * before each sine, while sin(omega) and scale_r stay in double (x87 extended in the asm) and only
 * scale_l is rounded to float. */
#ifdef C2_USE_ASM
#include "asm/brender/core/math/quat/005357c0_BrQuatSlerp.c"
#else
// FUNCTION: CARMA2_C 0x005357c0
br_quat* C2_HOOK_CDECL BrQuatSlerp(br_quat* q, const br_quat* l, const br_quat* r, br_scalar a, br_int_16 spins) {
    br_angle omega;
    int omega_spin;
    double spin_angle;
    double s_omega;
    br_scalar c_omega;
    br_scalar scale_l;
    double scale_r;
    br_quat t;

    // Animating rotation with quaternion curves, Ken Shoemake,SIGGRAPH Computer Graphics, 19(3):245–254, 1985. doi:10.1145/325165.325242.
    c_omega = l->x * r->x + l->y * r->y + l->z * r->z + l->w * r->w;
    if (c_omega >= 0.f) {
        t.x = r->x;
        t.y = r->y;
        t.z = r->z;
        t.w = r->w;
    } else {
        t.x = -r->x;
        t.y = -r->y;
        t.z = -r->z;
        t.w = -r->w;
        c_omega = -c_omega;
    }

    // Nearly equal rotations lerp instead; written as !(>) because the asm (`test ah, 0x41`) also
    // takes the lerp when the comparison is unordered (NaN input).
    if (!((1.f - c_omega) > BR_SCALAR_EPSILON)) {
        scale_l = 1.f - a;
        scale_r = a;
    } else {
        omega = (br_angle)(long)(acos((double)c_omega) * (32768.0 / PI));
        s_omega = sin(omega * (PI / 32768.0));
        // BR_ANGLE_RAD(PI) is 32766, the same `spins * 32766` the asm builds with shl / sub / lea
        omega_spin = omega + spins * BR_ANGLE_RAD(PI);
        spin_angle = (double)a * omega_spin;
        scale_l = (br_scalar)(sin((br_angle)(long)(omega - spin_angle) * (PI / 32768.0)) / s_omega);
        scale_r = sin((br_angle)(long)spin_angle * (PI / 32768.0)) / s_omega;
    }
    q->x = (br_scalar)(scale_l * l->x + scale_r * t.x);
    q->y = (br_scalar)(scale_l * l->y + scale_r * t.y);
    q->z = (br_scalar)(scale_l * l->z + scale_r * t.z);
    q->w = (br_scalar)(scale_l * l->w + scale_r * t.w);
    return q;
}
#endif

#ifdef C2_USE_ASM
#include "asm/brender/core/math/quat/005359a0_BrQuatToMatrix34.c"
#else
// FUNCTION: CARMA2_C 0x005359a0
br_matrix34* C2_HOOK_CDECL BrQuatToMatrix34(br_matrix34* mat, const br_quat* q) {
    br_scalar xs;
    br_scalar ys;
    br_scalar zs;
    br_scalar wx;
    br_scalar wy;
    br_scalar wz;
    br_scalar xx;
    br_scalar xy;
    br_scalar xz;
    br_scalar yy;
    br_scalar yz;
    br_scalar zz;

    zz = q->z + q->z;
    yy = q->y + q->y;
    zs = q->z * zz;
    xx = q->x + q->x;
    wx = q->w * xx;
    wy = q->w * yy;
    wz = q->w * zz;
    xy = q->x * yy;
    xz = q->x * zz;
    ys = q->y * yy;
    xs = q->x * xx;
    yz = q->y * zz;

    M(0, 0) = 1.f - (ys + zs);
    M(1, 0) = xy - wz;
    M(2, 0) = xz + wy;
    M(0, 1) = xy + wz;
    M(1, 1) = 1.f - (zs + xs);
    M(2, 1) = yz - wx;
    M(0, 2) = xz - wy;
    M(1, 2) = yz + wx;
    M(2, 2) = 1.f - (xs + ys);
    M(3, 0) = 0.f;
    M(3, 1) = 0.f;
    M(3, 2) = 0.f;

    return mat;
}
#endif

#ifdef C2_USE_ASM
#include "asm/brender/core/math/quat/00535ae0_BrMatrix34ToQuat.c"
#else
// FUNCTION: CARMA2_C 0x00535ae0
br_quat* C2_HOOK_CDECL BrMatrix34ToQuat(br_quat* q, const br_matrix34* mat) {
    br_scalar tr;
    br_scalar s;
    int i;
    int j;
    int k;

    tr = M(0, 0) + M(1, 1) + M(2, 2);
    if (tr >= 0.f) {
        tr = (br_scalar)sqrt(tr + 1.0f);
        s = 0.5f / tr;
        q->w = tr * 0.5f;
        q->x = (M(1, 2) - M(2, 1)) * s;
        q->y = (M(2, 0) - M(0, 2)) * s;
        q->z = (M(0, 1) - M(1, 0)) * s;
        return q;
    }
    // Pivot on the largest diagonal element; a later axis wins only when strictly larger
    // (the asm's `fcomp` + `test ah, 0x41` keep the earlier axis on a tie).
    i = M_DIAG(1) > M_DIAG(0) ? 1 : 0;
    i = M_DIAG(2) > M_DIAG(i) ? 2 : i;
    j = (i + 1) % 3;
    k = (j + 1) % 3;
    tr = (br_scalar)sqrt(M_DIAG(i) - (M_DIAG(j) + M_DIAG(k)) + 1.f);
    s = 0.5f / tr;
    Q_EL(i) = 0.5f * tr;
    Q_EL(j) = (M(i, j) + M(j, i)) * s;
    Q_EL(k) = (M(i, k) + M(k, i)) * s;
    // M(j, k) - M(k, j), as in the positive-trace branch (w = (M(1, 2) - M(2, 1)) * s for i = 0);
    // the reverse order returned the inverse rotation for every turn past 120 degrees.
    q->w = (M(j, k) - M(k, j)) * s;
    return q;
}
#endif

// FUNCTION: CARMA2_HW 0x00535c70
br_matrix4* C2_HOOK_CDECL BrQuatToMatrix4(br_matrix4* mat, const br_quat* q) {
    br_matrix34 tmp;

    BrQuatToMatrix34(&tmp, q);
    BrMatrix4Copy34(mat, &tmp);
    return mat;
}

// FUNCTION: CARMA2_HW 0x00535ca0
br_quat* C2_HOOK_CDECL BrMatrix4ToQuat(br_quat* q, const br_matrix4* mat) {
    br_matrix34 tmp;

    BrMatrix34Copy4(&tmp, mat);
    return BrMatrix34ToQuat(q, &tmp);
}
