/* BRender core math leaves, Batch 2: quat.c (BrQuatSlerp, BrMatrix34ToQuat), matrix34.c (rotate, apply,
 * LP inverse, rolling ball, bounds), matrix4.c, matrix23.c, the vector.c arithmetic leaves and transfrm.c.
 * Included from math_util_tests.c, which supplies g_test / g_failed and the Expect* helpers.
 *
 * The portable tests check behaviour (identities, round trips, hand-computed values) on every target.
 * test_asm_brender_math (x86 only) runs each C body next to the original asm in asm_brender_math.c
 * (regenerate: sh src/carma2/tests/regen_asm_brender_math.sh). */

/* Several of these names are also macros in br_inline_funcs.h: the parenthesised names reach the
 * functions in src/brender/core/math. Functions brender.h already declares are not repeated. */
extern br_quat* C2_HOOK_CDECL BrQuatSlerp(br_quat* q, const br_quat* l, const br_quat* r, br_scalar a, br_int_16 spins);
extern void C2_HOOK_CDECL BrMatrix34RotateZ(br_matrix34* mat, br_angle rz);
extern br_matrix34* C2_HOOK_CDECL BrBoundsToMatrix34(br_matrix34* mat, const br_bounds* bounds);
extern void C2_HOOK_STDCALL BrMatrix34TApplyFV(br_vector3* A, const br_fvector3* B, const br_matrix34* C);
extern void C2_HOOK_CDECL BrMatrix34Apply(br_vector3* A, const br_vector4* B, const br_matrix34* C);
extern void C2_HOOK_CDECL BrMatrix34TApply(br_vector4* A, const br_vector4* B, const br_matrix34* C);
extern void C2_HOOK_CDECL BrMatrix4Identity(br_matrix4* mat);
extern br_scalar C2_HOOK_STDCALL Determinant3(br_scalar a1, br_scalar a2, br_scalar a3, br_scalar b1, br_scalar b2, br_scalar b3, br_scalar c1, br_scalar c2, br_scalar c3);
extern br_scalar C2_HOOK_CDECL BrMatrix4Determinant(const br_matrix4* mat);
extern void C2_HOOK_CDECL BrMatrix4Adjoint(br_matrix4* A, const br_matrix4* B);
extern void C2_HOOK_CDECL BrMatrix4Apply(br_vector4* A, const br_vector4* B, const br_matrix4* C);
extern void C2_HOOK_CDECL BrMatrix4ApplyV(br_vector4* A, const br_vector3* B, const br_matrix4* C);
extern void C2_HOOK_CDECL BrMatrix4TApplyP(br_vector4* A, const br_vector3* B, const br_matrix4* C);
extern void C2_HOOK_CDECL BrMatrix4TApplyV(br_vector4* A, const br_vector3* B, const br_matrix4* C);
extern void C2_HOOK_CDECL BrMatrix4Copy34(br_matrix4* A, const br_matrix34* B);
extern br_scalar C2_HOOK_CDECL BrMatrix23Inverse(br_matrix23* B, const br_matrix23* A);
extern void C2_HOOK_CDECL BrMatrix23LPInverse(br_matrix23* B, const br_matrix23* A);
extern void C2_HOOK_CDECL BrMatrix23ApplyP(br_vector2* A, const br_vector2* B, const br_matrix23* C);
extern void C2_HOOK_CDECL BrMatrix23ApplyV(br_vector2* A, const br_vector2* B, const br_matrix23* C);
extern void C2_HOOK_CDECL BrMatrix23TApplyP(br_vector2* A, const br_vector2* B, const br_matrix23* C);
extern void C2_HOOK_CDECL(BrVector2Accumulate)(br_vector2* v1, const br_vector2* v2);
extern void C2_HOOK_CDECL(BrVector2Scale)(br_vector2* v1, const br_vector2* v2, br_scalar s);
extern br_scalar C2_HOOK_CDECL(BrVector2Dot)(br_vector2* v1, const br_vector2* v2);
extern void C2_HOOK_CDECL(BrVector2Normalise)(br_vector2* v1, const br_vector2* v2);
extern void C2_HOOK_CDECL(BrVector3Add)(br_vector3* v1, const br_vector3* v2, const br_vector3* v3);
extern void C2_HOOK_CDECL(BrVector3Accumulate)(br_vector3* v1, const br_vector3* v2);
extern void C2_HOOK_CDECL(BrVector3Scale)(br_vector3* v1, const br_vector3* v2, br_scalar s);
extern br_scalar C2_HOOK_CDECL(BrVector3Dot)(br_vector3* v1, const br_vector3* v2);
extern void C2_HOOK_CDECL(BrVector3Cross)(br_vector3* v1, const br_vector3* v2, const br_vector3* v3);
extern void C2_HOOK_CDECL BrVector3NormaliseLP(br_vector3* v1, const br_vector3* v2);
extern br_scalar C2_HOOK_CDECL(BrVector4Dot)(const br_vector4* v1, const br_vector4* v2);
extern br_scalar C2_HOOK_STDCALL BrFVector2Dot(const br_fvector2* v1, const br_vector2* v2);
extern void C2_HOOK_STDCALL BrVector3ScaleF(br_vector3* v1, const br_fvector3* v2, br_scalar s);
extern br_scalar C2_HOOK_STDCALL BrFVector3Dot(const br_fvector3* v1, const br_vector3* v2);
extern void C2_HOOK_CDECL BrFVector3Normalise(br_fvector3* v1, const br_vector3* v2);
extern void C2_HOOK_CDECL BrFVector3NormaliseLP(br_fvector3* v1, const br_vector3* v2);
extern void C2_HOOK_CDECL BrMatrix34ToTransform(br_transform* xform, const br_matrix34* mat);

#define BM_PI 3.14159265358979323846

static unsigned int g_bm_rng = 0x2545f491u;

/* Deterministic pseudo-random float in [pLo, pHi] (own stream, so the portable tests do not depend on
 * the order the x86-only benches draw numbers in). */
static float BmRand(float pLo, float pHi) {
    g_bm_rng = g_bm_rng * 1664525u + 1013904223u;
    return pLo + (pHi - pLo) * (float)((g_bm_rng >> 8) & 0xffff) / 65535.f;
}

/* Unit quaternion for a rotation of pAngle radians about the (not necessarily unit) axis pX, pY, pZ. */
static br_quat BmAxisAngleQuat(double pX, double pY, double pZ, double pAngle) {
    br_quat q;
    double len = sqrt(pX * pX + pY * pY + pZ * pZ);
    double s = sin(pAngle / 2.) / len;

    q.x = (float)(pX * s);
    q.y = (float)(pY * s);
    q.z = (float)(pZ * s);
    q.w = (float)cos(pAngle / 2.);
    return q;
}

/* Random unit quaternion (rejection-free: normalised 4D box sample, never near zero length). */
static br_quat BmRandomQuat(void) {
    br_quat q;
    double len;

    do {
        q.x = BmRand(-1.f, 1.f);
        q.y = BmRand(-1.f, 1.f);
        q.z = BmRand(-1.f, 1.f);
        q.w = BmRand(-1.f, 1.f);
        len = sqrt((double)q.x * q.x + (double)q.y * q.y + (double)q.z * q.z + (double)q.w * q.w);
    } while (len < 0.2);
    q.x = (float)(q.x / len);
    q.y = (float)(q.y / len);
    q.z = (float)(q.z / len);
    q.w = (float)(q.w / len);
    return q;
}

/* Rigid transform: random rotation (via BrQuatToMatrix34) plus a random translation in [-50, 50]. */
static void BmRandomRigid(br_matrix34* pM) {
    br_quat q = BmRandomQuat();

    BrQuatToMatrix34(pM, &q);
    pM->m[3][0] = BmRand(-50.f, 50.f);
    pM->m[3][1] = BmRand(-50.f, 50.f);
    pM->m[3][2] = BmRand(-50.f, 50.f);
}

static void BmExpectMatrix4Near(const char* what, const br_matrix4* got, const br_matrix4* want, double tol) {
    int r;
    int c;

    for (r = 0; r < 4; r++) {
        for (c = 0; c < 4; c++) {
            if (!(fabs((double)got->m[r][c] - (double)want->m[r][c]) <= tol)) {
                printf("FAIL %s: %s[%d][%d]: got %g, want %g\n", g_test, what, r, c, got->m[r][c], want->m[r][c]);
                g_failed = 1;
                return;
            }
        }
    }
}

/* Invariant: BrQuatSlerp hits both endpoints, halves a 90 degree turn at a = 0.5, takes the short way
 * round (r and -r give the same result), falls back to plain lerp weights for (nearly) equal inputs,
 * and keeps a unit result when extra half-turn spins are asked for. */
static void test_br_quat_slerp(void) {
    br_quat ident = { 0.f, 0.f, 0.f, 1.f };
    br_quat rz90 = BmAxisAngleQuat(0., 0., 1., BM_PI / 2.);
    br_quat neg;
    br_quat q;
    br_quat q2;
    double len;

    BrQuatSlerp(&q, &ident, &rz90, 0.f, 0);
    ExpectNear("slerp a=0 z", q.z, 0.0, 1e-4);
    ExpectNear("slerp a=0 w", q.w, 1.0, 1e-4);
    BrQuatSlerp(&q, &ident, &rz90, 1.f, 0);
    ExpectNear("slerp a=1 z", q.z, rz90.z, 1e-4);
    ExpectNear("slerp a=1 w", q.w, rz90.w, 1e-4);
    /* Angles are quantised to br_angle units (2 pi / 65536), so allow ~1e-4. */
    BrQuatSlerp(&q, &ident, &rz90, 0.5f, 0);
    ExpectNear("slerp a=0.5 x", q.x, 0.0, 1e-6);
    ExpectNear("slerp a=0.5 z", q.z, sin(BM_PI / 8.), 1e-4);
    ExpectNear("slerp a=0.5 w", q.w, cos(BM_PI / 8.), 1e-4);

    neg.x = -rz90.x;
    neg.y = -rz90.y;
    neg.z = -rz90.z;
    neg.w = -rz90.w;
    BrQuatSlerp(&q2, &ident, &neg, 0.5f, 0);
    ExpectNear("slerp shortest path z", q2.z, q.z, 1e-6);
    ExpectNear("slerp shortest path w", q2.w, q.w, 1e-6);

    /* Equal inputs: 1 - cos(omega) is below epsilon, so the lerp weights (1 - a, a) are used. */
    BrQuatSlerp(&q, &rz90, &rz90, 0.3f, 0);
    ExpectNear("slerp equal inputs z", q.z, rz90.z, 1e-6);
    ExpectNear("slerp equal inputs w", q.w, rz90.w, 1e-6);

    BrQuatSlerp(&q, &ident, &rz90, 0.5f, 1);
    len = (double)q.x * q.x + (double)q.y * q.y + (double)q.z * q.z + (double)q.w * q.w;
    ExpectNear("slerp with a spin stays unit", len, 1.0, 1e-3);
    ExpectTrue("slerp with a spin differs from no spin", fabs(q.w - cos(BM_PI / 8.)) > 0.1);
}

/* Invariant: BrMatrix34ToQuat inverts BrQuatToMatrix34 for every rotation, including those with a
 * negative trace (rotations past 120 degrees), where each diagonal pivot is taken in turn. Regression
 * for the negative-trace branch, whose w had the wrong sign (it returned the inverse rotation). */
static void test_br_matrix34_to_quat(void) {
    static const double kAxes[][3] = {
        { 1., 0., 0. }, { 0., 1., 0. }, { 0., 0., 1. }, { 1., 1., 0. }, { 1., -2., 0.5 }, { -0.3, 0.2, 1. }
    };
    static const double kAngles[] = { 0.3, 1.9, 2.6, 3.0, BM_PI };
    size_t ai;
    size_t ni;

    for (ai = 0; ai < sizeof(kAxes) / sizeof(kAxes[0]); ai++) {
        for (ni = 0; ni < sizeof(kAngles) / sizeof(kAngles[0]); ni++) {
            br_quat q = BmAxisAngleQuat(kAxes[ai][0], kAxes[ai][1], kAxes[ai][2], kAngles[ni]);
            br_quat back;
            br_matrix34 m;
            br_matrix34 m_back;
            double dot;

            BrQuatToMatrix34(&m, &q);
            m.m[3][0] = 1.f;
            m.m[3][1] = 2.f;
            m.m[3][2] = 3.f;
            BrMatrix34ToQuat(&back, &m);
            dot = (double)q.x * back.x + (double)q.y * back.y + (double)q.z * back.z + (double)q.w * back.w;
            ExpectNear("Matrix34ToQuat gives +/- the same quaternion", fabs(dot), 1.0, 1e-5);
            BrQuatToMatrix34(&m_back, &back);
            m_back.m[3][0] = 1.f;
            m_back.m[3][1] = 2.f;
            m_back.m[3][2] = 3.f;
            ExpectMatrix34Near("QuatToMatrix34(Matrix34ToQuat(m)) == m", &m_back, &m, 1e-5);
        }
    }
}

/* Invariant: BrMatrix34Rotate about a coordinate axis equals BrMatrix34RotateX/Y/Z, keeps any axis fixed
 * and is orthonormal; BrMatrix34LPInverse undoes a rigid transform; BrMatrix34RollingBall is the
 * identity for no motion and otherwise a rotation by atan(dr / radius) about the axis perpendicular to
 * the drag; BrBoundsToMatrix34 maps the [-1, 1] cube onto the bounds (scale 1 on a flat axis). */
static void test_br_matrix34_rotate_and_inverse(void) {
    static const br_angle kAngles[] = { 0x0000, 0x1234, 0x4000, 0x8000, 0xd00d };
    br_matrix34 m;
    br_matrix34 ref;
    br_matrix34 inv;
    br_matrix34 prod;
    br_matrix34 ident;
    br_vector3 axis;
    br_vector3 out;
    br_bounds bounds;
    size_t i;
    int r;

    BrMatrix34Identity(&ident);
    for (i = 0; i < sizeof(kAngles) / sizeof(kAngles[0]); i++) {
        BrVector3Set(&axis, 1.f, 0.f, 0.f);
        BrMatrix34Rotate(&m, kAngles[i], &axis);
        BrMatrix34RotateX(&ref, kAngles[i]);
        ExpectMatrix34Near("Rotate(x axis) == RotateX", &m, &ref, 1e-6);
        BrVector3Set(&axis, 0.f, 1.f, 0.f);
        BrMatrix34Rotate(&m, kAngles[i], &axis);
        BrMatrix34RotateY(&ref, kAngles[i]);
        ExpectMatrix34Near("Rotate(y axis) == RotateY", &m, &ref, 1e-6);
        BrVector3Set(&axis, 0.f, 0.f, 1.f);
        BrMatrix34Rotate(&m, kAngles[i], &axis);
        BrMatrix34RotateZ(&ref, kAngles[i]);
        ExpectMatrix34Near("Rotate(z axis) == RotateZ", &m, &ref, 1e-6);
    }

    BrVector3Set(&axis, 0.48f, -0.6f, 0.64f);
    BrMatrix34Rotate(&m, 0x2a00, &axis);
    BrMatrix34ApplyV(&out, &axis, &m);
    ExpectNear("Rotate keeps its axis x", out.v[0], axis.v[0], 1e-6);
    ExpectNear("Rotate keeps its axis y", out.v[1], axis.v[1], 1e-6);
    ExpectNear("Rotate keeps its axis z", out.v[2], axis.v[2], 1e-6);
    for (r = 0; r < 3; r++) {
        ExpectNear("Rotate rows are unit length",
            (double)m.m[r][0] * m.m[r][0] + (double)m.m[r][1] * m.m[r][1] + (double)m.m[r][2] * m.m[r][2], 1.0, 1e-5);
    }

    for (i = 0; i < 8; i++) {
        BmRandomRigid(&m);
        BrMatrix34LPInverse(&inv, &m);
        BrMatrix34Mul(&prod, &m, &inv);
        ExpectMatrix34Near("M * LPInverse(M) == I", &prod, &ident, 1e-4);
    }

    BrMatrix34RollingBall(&m, 0, 0, 100);
    ExpectMatrix34Near("RollingBall(0, 0) == I", &m, &ident, 0.0);
    /* A drag along +x turns by atan(30 / 40) (cos 0.8, sin 0.6) and carries +x towards -z.
     * Regression: the original's sa terms are the transpose of the Graphics Gems form. */
    BrMatrix34RollingBall(&m, 30, 0, 40);
    SetMatrixRow(&ref, 0, 0.8f, 0.f, -0.6f);
    SetMatrixRow(&ref, 1, 0.f, 1.f, 0.f);
    SetMatrixRow(&ref, 2, 0.6f, 0.f, 0.8f);
    SetMatrixRow(&ref, 3, 0.f, 0.f, 0.f);
    ExpectMatrix34Near("RollingBall(30, 0, 40)", &m, &ref, 1e-6);
    /* A drag along +y carries +y towards -z. */
    BrMatrix34RollingBall(&m, 0, 30, 40);
    SetMatrixRow(&ref, 0, 1.f, 0.f, 0.f);
    SetMatrixRow(&ref, 1, 0.f, 0.8f, -0.6f);
    SetMatrixRow(&ref, 2, 0.f, 0.6f, 0.8f);
    ExpectMatrix34Near("RollingBall(0, 30, 40)", &m, &ref, 1e-6);

    BrVector3Set(&bounds.min, -2.f, 5.f, 4.f);
    BrVector3Set(&bounds.max, 6.f, 5.f, 8.f);
    ExpectTrue("BoundsToMatrix34 returns its matrix", BrBoundsToMatrix34(&m, &bounds) == &m);
    SetMatrixRow(&ref, 0, 4.f, 0.f, 0.f);
    SetMatrixRow(&ref, 1, 0.f, 1.f, 0.f);
    SetMatrixRow(&ref, 2, 0.f, 0.f, 2.f);
    SetMatrixRow(&ref, 3, 2.f, 5.f, 6.f);
    ExpectMatrix34Near("BoundsToMatrix34 (flat y axis scales by 1)", &m, &ref, 0.0);
}

/* Invariant: the matrix34 apply family uses row vectors (v * M): ApplyP adds the translation row,
 * ApplyV ignores it, Apply weights it by v.w, and the T variants multiply by the transpose of the
 * 3x3 part (TApply also folds the translation row into w). */
static void test_br_matrix34_apply_family(void) {
    br_matrix34 m;
    br_vector3 v;
    br_vector3 out;
    br_vector4 v4;
    br_vector4 out4;
    br_fvector3 fv;

    SetMatrixRow(&m, 0, 1.f, 2.f, 3.f);
    SetMatrixRow(&m, 1, 4.f, 5.f, 6.f);
    SetMatrixRow(&m, 2, 7.f, 8.f, 9.f);
    SetMatrixRow(&m, 3, 10.f, 11.f, 12.f);
    BrVector3Set(&v, 1.f, -2.f, 0.5f);

    BrMatrix34ApplyP(&out, &v, &m);
    ExpectNear("ApplyP x", out.v[0], 1. - 8. + 3.5 + 10., 1e-5);
    ExpectNear("ApplyP y", out.v[1], 2. - 10. + 4. + 11., 1e-5);
    ExpectNear("ApplyP z", out.v[2], 3. - 12. + 4.5 + 12., 1e-5);
    BrMatrix34ApplyV(&out, &v, &m);
    ExpectNear("ApplyV x", out.v[0], 1. - 8. + 3.5, 1e-5);
    ExpectNear("ApplyV y", out.v[1], 2. - 10. + 4., 1e-5);
    ExpectNear("ApplyV z", out.v[2], 3. - 12. + 4.5, 1e-5);

    v4.v[0] = 1.f;
    v4.v[1] = -2.f;
    v4.v[2] = 0.5f;
    v4.v[3] = 2.f;
    BrMatrix34Apply(&out, &v4, &m);
    ExpectNear("Apply x (w weights translation)", out.v[0], 1. - 8. + 3.5 + 20., 1e-5);
    ExpectNear("Apply y (w weights translation)", out.v[1], 2. - 10. + 4. + 22., 1e-5);
    ExpectNear("Apply z (w weights translation)", out.v[2], 3. - 12. + 4.5 + 24., 1e-5);

    BrMatrix34TApplyP(&out, &v, &m);
    ExpectNear("TApplyP x", out.v[0], 1. - 4. + 1.5, 1e-5);
    ExpectNear("TApplyP y", out.v[1], 4. - 10. + 3., 1e-5);
    ExpectNear("TApplyP z", out.v[2], 7. - 16. + 4.5, 1e-5);
    BrMatrix34TApplyV(&out, &v, &m);
    ExpectNear("TApplyV x", out.v[0], 1. - 4. + 1.5, 1e-5);
    ExpectNear("TApplyV z", out.v[2], 7. - 16. + 4.5, 1e-5);
    fv.v[0] = 1.f;
    fv.v[1] = -2.f;
    fv.v[2] = 0.5f;
    BrMatrix34TApplyFV(&out, &fv, &m);
    ExpectNear("TApplyFV y", out.v[1], 4. - 10. + 3., 1e-5);

    BrMatrix34TApply(&out4, &v4, &m);
    ExpectNear("TApply x", out4.v[0], 1. - 4. + 1.5, 1e-5);
    ExpectNear("TApply y", out4.v[1], 4. - 10. + 3., 1e-5);
    ExpectNear("TApply z", out4.v[2], 7. - 16. + 4.5, 1e-5);
    ExpectNear("TApply w (translation row . v + w)", out4.v[3], 10. - 22. + 6. + 2., 1e-5);
}

/* Invariant: BrMatrix4Copy34 embeds a 3x4 affine matrix (last column 0, 0, 0, 1); BrMatrix4Mul matches
 * BrMatrix34Mul on such matrices; Determinant3 / BrMatrix4Determinant agree with hand-computed
 * determinants; A * adj(A) = det(A) * I; A * inv(A) = I and a singular matrix gives 0; the apply family
 * uses row vectors (ApplyP adds row 3, the T variants use the transpose, TApplyP adds column 3). */
static void test_br_matrix4_leaves(void) {
    br_matrix34 a34;
    br_matrix34 b34;
    br_matrix34 c34;
    br_matrix4 a;
    br_matrix4 b;
    br_matrix4 c;
    br_matrix4 ident;
    br_matrix4 adj;
    br_matrix4 inv;
    br_vector3 v;
    br_vector4 v4;
    br_vector4 out;
    br_scalar det;
    int r;
    int k;

    BrMatrix4Identity(&ident);
    SetMatrixRow(&a34, 0, 0.f, 2.f, 0.f);
    SetMatrixRow(&a34, 1, -1.f, 0.f, 0.f);
    SetMatrixRow(&a34, 2, 0.f, 0.f, 3.f);
    SetMatrixRow(&a34, 3, 4.f, -2.f, 1.f);
    BrMatrix4Copy34(&a, &a34);
    ExpectNear("Copy34 [0][3]", a.m[0][3], 0.0, 0.0);
    ExpectNear("Copy34 [2][3]", a.m[2][3], 0.0, 0.0);
    ExpectNear("Copy34 [3][3]", a.m[3][3], 1.0, 0.0);
    ExpectNear("Copy34 [3][1]", a.m[3][1], -2.0, 0.0);

    BmRandomRigid(&b34);
    BrMatrix4Copy34(&b, &b34);
    BrMatrix4Mul(&c, &a, &b);
    BrMatrix34Mul(&c34, &a34, &b34);
    for (r = 0; r < 4; r++) {
        for (k = 0; k < 3; k++) {
            ExpectNear("Matrix4Mul == Matrix34Mul on affine matrices", c.m[r][k], c34.m[r][k], 1e-4);
        }
    }
    ExpectNear("Matrix4Mul keeps [3][3] = 1", c.m[3][3], 1.0, 1e-6);

    ExpectNear("Determinant3", Determinant3(2.f, 0.f, 1.f, 1.f, 3.f, 2.f, 1.f, 1.f, 1.f), 2. * (3. - 2.) - 1. * (0. - 1.) + 1. * (0. - 3.), 1e-6);
    /* Upper triangular: det = product of the diagonal. */
    for (r = 0; r < 4; r++) {
        for (k = 0; k < 4; k++) {
            b.m[r][k] = k < r ? 0.f : (float)(r + k + 1);
        }
    }
    ExpectNear("Determinant (triangular)", BrMatrix4Determinant(&b), 1. * 3. * 5. * 7., 1e-4);
    ExpectNear("Determinant (affine, = 3x3 part)", BrMatrix4Determinant(&a), 6.0, 1e-5);

    b.m[3][0] = 2.f;
    b.m[1][0] = -1.f;
    b.m[2][1] = 0.5f;
    det = BrMatrix4Determinant(&b);
    BrMatrix4Adjoint(&adj, &b);
    BrMatrix4Mul(&c, &b, &adj);
    for (r = 0; r < 4; r++) {
        for (k = 0; k < 4; k++) {
            ExpectNear("A * adj(A) == det(A) * I", c.m[r][k], r == k ? det : 0.0, 1e-3);
        }
    }
    ExpectNear("Inverse returns the determinant", BrMatrix4Inverse(&inv, &b), det, 1e-4);
    BrMatrix4Mul(&c, &b, &inv);
    BmExpectMatrix4Near("A * inv(A) == I", &c, &ident, 1e-5);
    BrMatrix4Scale(&c, 2.f, 3.f, 4.f);
    c.m[1][1] = 0.f;
    ExpectNear("singular Inverse returns 0", BrMatrix4Inverse(&inv, &c), 0.0, 0.0);
    BrMatrix4Scale(&c, 2.f, 3.f, 4.f);
    ExpectNear("Scale [0][0]", c.m[0][0], 2.0, 0.0);
    ExpectNear("Scale [2][2]", c.m[2][2], 4.0, 0.0);
    ExpectNear("Scale [3][3]", c.m[3][3], 1.0, 0.0);
    ExpectNear("Scale [1][0]", c.m[1][0], 0.0, 0.0);

    for (r = 0; r < 4; r++) {
        for (k = 0; k < 4; k++) {
            b.m[r][k] = (float)(r * 4 + k + 1);
        }
    }
    BrVector3Set(&v, 1.f, -2.f, 0.5f);
    v4.v[0] = 1.f;
    v4.v[1] = -2.f;
    v4.v[2] = 0.5f;
    v4.v[3] = 2.f;
    BrMatrix4Apply(&out, &v4, &b);
    ExpectNear("Matrix4Apply x", out.v[0], 1. - 10. + 4.5 + 26., 1e-5);
    ExpectNear("Matrix4Apply w", out.v[3], 4. - 16. + 6. + 32., 1e-5);
    BrMatrix4ApplyP(&out, &v, &b);
    ExpectNear("Matrix4ApplyP y", out.v[1], 2. - 12. + 5. + 14., 1e-5);
    ExpectNear("Matrix4ApplyP w", out.v[3], 4. - 16. + 6. + 16., 1e-5);
    BrMatrix4ApplyV(&out, &v, &b);
    ExpectNear("Matrix4ApplyV y", out.v[1], 2. - 12. + 5., 1e-5);
    ExpectNear("Matrix4ApplyV w", out.v[3], 4. - 16. + 6., 1e-5);
    BrMatrix4TApply(&out, &v4, &b);
    ExpectNear("Matrix4TApply x", out.v[0], 1. - 4. + 1.5 + 8., 1e-5);
    ExpectNear("Matrix4TApply w", out.v[3], 13. - 28. + 7.5 + 32., 1e-5);
    BrMatrix4TApplyP(&out, &v, &b);
    ExpectNear("Matrix4TApplyP y", out.v[1], 5. - 12. + 3.5 + 8., 1e-5);
    BrMatrix4TApplyV(&out, &v, &b);
    ExpectNear("Matrix4TApplyV y", out.v[1], 5. - 12. + 3.5, 1e-5);
    ExpectNear("Matrix4TApplyV w", out.v[3], 13. - 28. + 7.5, 1e-5);
}

/* Invariant: BrMatrix23Inverse keeps the original's quirks: it returns 1 / det, scales only the
 * diagonal by 1 / det (the rest by det), so A * B = I only for det == 1, and returns 0 with B
 * untouched for a singular or negative-determinant matrix;
 * BrMatrix23LPInverse undoes a rotation + translation; BrMatrix23LPNormalise normalises row 1, makes
 * row 0 its clockwise perpendicular and keeps the translation, falling back to row 1 = (1, 0) for a
 * zero row; the apply family uses row vectors (ApplyP adds row 2, TApply* use the transposed 2x2). */
static void test_br_matrix23_leaves(void) {
    br_matrix23 a;
    br_matrix23 inv;
    br_matrix23 prod;
    br_matrix23 rot;
    br_vector2 v;
    br_vector2 out;

    a.m[0][0] = 2.f;
    a.m[0][1] = 1.f;
    a.m[1][0] = -1.f;
    a.m[1][1] = 3.f;
    a.m[2][0] = 5.f;
    a.m[2][1] = -4.f;
    /* regression: det 7 gives 1 / 7, diagonal / 7 and off-diagonal / translation * 7 */
    ExpectNear("Matrix23Inverse returns 1 / det", BrMatrix23Inverse(&inv, &a), 1. / 7., 1e-7);
    ExpectNear("Matrix23Inverse [0][0] = A11 / det", inv.m[0][0], 3. / 7., 1e-6);
    ExpectNear("Matrix23Inverse [0][1] = -A01 * det", inv.m[0][1], -7.0, 1e-5);
    ExpectNear("Matrix23Inverse [1][0] = -A10 * det", inv.m[1][0], 7.0, 1e-5);
    ExpectNear("Matrix23Inverse [1][1] = A00 / det", inv.m[1][1], 2. / 7., 1e-6);
    ExpectNear("Matrix23Inverse [2][0]", inv.m[2][0], (-1. * -4. - 5. * 3.) * 7., 1e-4);
    ExpectNear("Matrix23Inverse [2][1]", inv.m[2][1], (4. * 2. + 1. * 5.) * 7., 1e-4);
    /* with det == 1 (rotation + translation) the result is the true inverse */
    BrMatrix23Rotate(&rot, 0x2345);
    rot.m[2][0] = 7.f;
    rot.m[2][1] = -3.f;
    ExpectNear("Matrix23Inverse(rotation) returns 1", BrMatrix23Inverse(&inv, &rot), 1.0, 1e-6);
    BrMatrix23Mul(&prod, &rot, &inv);
    ExpectNear("R * inv(R) [0][0]", prod.m[0][0], 1.0, 1e-6);
    ExpectNear("R * inv(R) [0][1]", prod.m[0][1], 0.0, 1e-6);
    ExpectNear("R * inv(R) [1][1]", prod.m[1][1], 1.0, 1e-6);
    ExpectNear("R * inv(R) [2][0]", prod.m[2][0], 0.0, 1e-5);
    ExpectNear("R * inv(R) [2][1]", prod.m[2][1], 0.0, 1e-5);
    prod = a;
    prod.m[1][0] = 4.f;
    prod.m[1][1] = 2.f;
    ExpectNear("singular Matrix23Inverse returns 0", BrMatrix23Inverse(&inv, &prod), 0.0, 0.0);
    prod = a;
    prod.m[0][0] = -2.f;
    inv = a;
    ExpectNear("negative-det Matrix23Inverse returns 0", BrMatrix23Inverse(&inv, &prod), 0.0, 0.0);
    ExpectTrue("negative-det Matrix23Inverse leaves B untouched", memcmp(&inv, &a, sizeof(inv)) == 0);

    BrMatrix23Rotate(&rot, 0x1555);
    rot.m[2][0] = 7.f;
    rot.m[2][1] = -3.f;
    BrMatrix23LPInverse(&inv, &rot);
    BrMatrix23Mul(&prod, &rot, &inv);
    ExpectNear("rot * LPInverse(rot) [0][0]", prod.m[0][0], 1.0, 1e-6);
    ExpectNear("rot * LPInverse(rot) [1][0]", prod.m[1][0], 0.0, 1e-6);
    ExpectNear("rot * LPInverse(rot) [2][0]", prod.m[2][0], 0.0, 1e-5);
    ExpectNear("rot * LPInverse(rot) [2][1]", prod.m[2][1], 0.0, 1e-5);

    a.m[1][0] = 3.f;
    a.m[1][1] = 4.f;
    BrMatrix23LPNormalise(&prod, &a);
    ExpectNear("LPNormalise row1 x", prod.m[1][0], 0.6, 1e-6);
    ExpectNear("LPNormalise row1 y", prod.m[1][1], 0.8, 1e-6);
    ExpectNear("LPNormalise row0 x", prod.m[0][0], 0.8, 1e-6);
    ExpectNear("LPNormalise row0 y", prod.m[0][1], -0.6, 1e-6);
    ExpectNear("LPNormalise keeps tx", prod.m[2][0], 5.0, 0.0);
    a.m[1][0] = 0.f;
    a.m[1][1] = 0.f;
    BrMatrix23LPNormalise(&prod, &a);
    ExpectNear("LPNormalise zero row1 x", prod.m[1][0], 1.0, 0.0);
    ExpectNear("LPNormalise zero row0 y", prod.m[0][1], -1.0, 0.0);

    a.m[0][0] = 1.f;
    a.m[0][1] = 2.f;
    a.m[1][0] = 3.f;
    a.m[1][1] = 4.f;
    a.m[2][0] = 5.f;
    a.m[2][1] = 6.f;
    v.v[0] = 1.f;
    v.v[1] = -2.f;
    BrMatrix23ApplyP(&out, &v, &a);
    ExpectNear("Matrix23ApplyP x", out.v[0], 1. - 6. + 5., 1e-6);
    ExpectNear("Matrix23ApplyP y", out.v[1], 2. - 8. + 6., 1e-6);
    BrMatrix23ApplyV(&out, &v, &a);
    ExpectNear("Matrix23ApplyV x", out.v[0], 1. - 6., 1e-6);
    BrMatrix23TApplyP(&out, &v, &a);
    ExpectNear("Matrix23TApplyP x", out.v[0], 1. - 4., 1e-6);
    ExpectNear("Matrix23TApplyP y", out.v[1], 3. - 8., 1e-6);
    BrMatrix23TApplyV(&out, &v, &a);
    ExpectNear("Matrix23TApplyV y", out.v[1], 3. - 8., 1e-6);
}

/* Invariant: the vector.c leaves compute plain component arithmetic; Cross is right-handed
 * (x cross y = z); the normalisers give unit vectors, and on a zero vector BrFVector3Normalise and
 * BrVector2Normalise fall back to the x axis. BrFVector3NormaliseLP keeps the original's quirk of
 * scaling v2 by 1 / |v1|. */
static void test_br_vector_leaves(void) {
    br_vector2 a2 = { { 1.f, -2.f } };
    br_vector2 b2 = { { 0.5f, 4.f } };
    br_vector2 out2;
    br_vector3 a3;
    br_vector3 b3;
    br_vector3 out3;
    br_vector4 a4 = { { 1.f, 2.f, 3.f, 4.f } };
    br_vector4 b4 = { { -1.f, 0.5f, 2.f, -0.25f } };
    br_fvector2 f2 = { { 3.f, -1.f } };
    br_fvector3 f3 = { { 2.f, -1.f, 0.5f } };
    br_fvector3 fout;

    out2 = a2;
    (BrVector2Accumulate)(&out2, &b2);
    ExpectNear("Vector2Accumulate x", out2.v[0], 1.5, 0.0);
    ExpectNear("Vector2Accumulate y", out2.v[1], 2.0, 0.0);
    (BrVector2Scale)(&out2, &a2, -3.f);
    ExpectNear("Vector2Scale y", out2.v[1], 6.0, 0.0);
    ExpectNear("Vector2Dot", (BrVector2Dot)(&a2, &b2), 0.5 - 8., 0.0);
    ExpectNear("FVector2Dot", BrFVector2Dot(&f2, &b2), 1.5 - 4., 0.0);
    b2.v[0] = 3.f;
    (BrVector2Normalise)(&out2, &b2);
    ExpectNear("Vector2Normalise x", out2.v[0], 0.6, 1e-6);
    ExpectNear("Vector2Normalise y", out2.v[1], 0.8, 1e-6);
    b2.v[0] = 0.f;
    b2.v[1] = 0.f;
    (BrVector2Normalise)(&out2, &b2);
    ExpectNear("Vector2Normalise zero fallback x", out2.v[0], 1.0, 0.0);
    ExpectNear("Vector2Normalise zero fallback y", out2.v[1], 0.0, 0.0);

    BrVector3Set(&a3, 1.f, 0.f, 0.f);
    BrVector3Set(&b3, 0.f, 1.f, 0.f);
    (BrVector3Cross)(&out3, &a3, &b3);
    ExpectNear("x cross y = z", out3.v[2], 1.0, 0.0);
    ExpectNear("x cross y has no x", out3.v[0], 0.0, 0.0);
    BrVector3Set(&a3, 1.f, -2.f, 3.f);
    BrVector3Set(&b3, 0.5f, 4.f, -1.f);
    (BrVector3Cross)(&out3, &a3, &b3);
    ExpectNear("Cross x", out3.v[0], 2. - 12., 1e-6);
    ExpectNear("Cross y", out3.v[1], 1.5 + 1., 1e-6);
    ExpectNear("Cross z", out3.v[2], 4. + 1., 1e-6);
    (BrVector3Add)(&out3, &a3, &b3);
    ExpectNear("Vector3Add z", out3.v[2], 2.0, 0.0);
    out3 = a3;
    (BrVector3Accumulate)(&out3, &b3);
    ExpectNear("Vector3Accumulate y", out3.v[1], 2.0, 0.0);
    (BrVector3Scale)(&out3, &a3, 0.5f);
    ExpectNear("Vector3Scale z", out3.v[2], 1.5, 0.0);
    BrVector3ScaleF(&out3, &f3, 2.f);
    ExpectNear("Vector3ScaleF x", out3.v[0], 4.0, 0.0);
    ExpectNear("Vector3ScaleF z", out3.v[2], 1.0, 0.0);
    ExpectNear("Vector3Dot", (BrVector3Dot)(&a3, &b3), 0.5 - 8. - 3., 1e-6);
    ExpectNear("FVector3Dot", BrFVector3Dot(&f3, &b3), 1. - 4. - 0.5, 1e-6);
    ExpectNear("Vector4Dot", (BrVector4Dot)(&a4, &b4), -1. + 1. + 6. - 1., 1e-6);

    BrVector3Set(&a3, 0.f, 3.f, -4.f);
    BrVector3NormaliseLP(&out3, &a3);
    ExpectNear("Vector3NormaliseLP y", out3.v[1], 0.6, 1e-6);
    ExpectNear("Vector3NormaliseLP z", out3.v[2], -0.8, 1e-6);
    BrFVector3Normalise(&fout, &a3);
    ExpectNear("FVector3Normalise y", fout.v[1], 0.6, 1e-6);
    /* regression: the original divides v2 by the length of the destination v1 (here 2), not by |v2| */
    fout.v[0] = 0.f;
    fout.v[1] = 0.f;
    fout.v[2] = 2.f;
    BrFVector3NormaliseLP(&fout, &a3);
    ExpectNear("FVector3NormaliseLP divides by |v1| (y)", fout.v[1], 1.5, 1e-6);
    ExpectNear("FVector3NormaliseLP divides by |v1| (z)", fout.v[2], -2.0, 1e-6);
    BrVector3Set(&a3, 0.f, 0.f, 0.f);
    BrFVector3Normalise(&fout, &a3);
    ExpectNear("FVector3Normalise zero fallback x", fout.v[0], 1.0, 0.0);
    ExpectNear("FVector3Normalise zero fallback y", fout.v[1], 0.0, 0.0);
}

/* Builds a transform of pType whose payload is a random rigid motion (or random look/up vectors). */
static void BmRandomTransform(br_transform* pXform, br_uint_16 pType) {
    static const br_uint_8 kOrders[4] = { 0, 9, 18, 30 };
    br_matrix34 m;

    memset(pXform, 0, sizeof(*pXform));
    pXform->type = pType;
    BmRandomRigid(&m);
    switch (pType) {
    case BR_TRANSFORM_MATRIX34:
    case BR_TRANSFORM_MATRIX34_LP:
        pXform->t.mat = m;
        break;
    case BR_TRANSFORM_QUAT:
        pXform->t.quat.q = BmRandomQuat();
        BrVector3Set(&pXform->t.quat.t, m.m[3][0], m.m[3][1], m.m[3][2]);
        break;
    case BR_TRANSFORM_EULER:
        pXform->t.euler.e.a = (br_angle)(BmRand(0.f, 65535.f));
        pXform->t.euler.e.b = (br_angle)(BmRand(0.f, 65535.f));
        pXform->t.euler.e.c = (br_angle)(BmRand(0.f, 65535.f));
        pXform->t.euler.e.order = kOrders[g_bm_rng % 4];
        BrVector3Set(&pXform->t.euler.t, m.m[3][0], m.m[3][1], m.m[3][2]);
        break;
    case BR_TRANSFORM_LOOK_UP:
        BrVector3Set(&pXform->t.look_up.look, BmRand(-3.f, 3.f), BmRand(-3.f, 3.f), BmRand(-3.f, 3.f));
        BrVector3Set(&pXform->t.look_up.up, BmRand(-1.f, 1.f), BmRand(-1.f, 1.f), BmRand(-1.f, 1.f));
        BrVector3Set(&pXform->t.look_up.t, m.m[3][0], m.m[3][1], m.m[3][2]);
        break;
    case BR_TRANSFORM_TRANSLATION:
        BrVector3Set(&pXform->t.translate.t, m.m[3][0], m.m[3][1], m.m[3][2]);
        break;
    default:
        break;
    }
}

/* Invariant: BrTransformToMatrix34 builds the matrix of each transform type (look/up: z = -look,
 * x = up cross z, y = z cross x, all unit); BrMatrix34ToTransform writes each type back (look = -row 2,
 * a zero up becomes +y) and leaves an IDENTITY transform untouched, as the original's jump table does
 * (regression: the port called abort()); BrTransformToTransform copies equal types, LP-normalises only
 * a MATRIX34 source going to MATRIX34_LP, and round-trips through a matrix otherwise. */
static void test_br_transform_leaves(void) {
    br_transform xf;
    br_transform xf2;
    br_transform saved;
    br_matrix34 m;
    br_matrix34 ref;
    br_matrix34 ident;
    br_quat q = BmAxisAngleQuat(1., 2., -1., 2.2);

    BrMatrix34Identity(&ident);

    memset(&xf, 0, sizeof(xf));
    xf.type = BR_TRANSFORM_QUAT;
    xf.t.quat.q = q;
    BrVector3Set(&xf.t.quat.t, 1.f, 2.f, 3.f);
    BrTransformToMatrix34(&m, &xf);
    BrQuatToMatrix34(&ref, &q);
    SetMatrixRow(&ref, 3, 1.f, 2.f, 3.f);
    ExpectMatrix34Near("TransformToMatrix34(QUAT)", &m, &ref, 0.0);

    memset(&xf, 0, sizeof(xf));
    xf.type = BR_TRANSFORM_LOOK_UP;
    BrVector3Set(&xf.t.look_up.look, 0.f, 0.f, -5.f);
    BrVector3Set(&xf.t.look_up.up, 0.f, 2.f, 0.f);
    BrVector3Set(&xf.t.look_up.t, -1.f, 0.f, 4.f);
    BrTransformToMatrix34(&m, &xf);
    ref = ident;
    SetMatrixRow(&ref, 3, -1.f, 0.f, 4.f);
    ExpectMatrix34Near("TransformToMatrix34(LOOK_UP) down -z with +y up", &m, &ref, 1e-6);
    BrVector3Set(&xf.t.look_up.look, 1.f, 0.f, 0.f);
    BrTransformToMatrix34(&m, &xf);
    SetMatrixRow(&ref, 0, 0.f, 0.f, 1.f);
    SetMatrixRow(&ref, 1, 0.f, 1.f, 0.f);
    SetMatrixRow(&ref, 2, -1.f, 0.f, 0.f);
    ExpectMatrix34Near("TransformToMatrix34(LOOK_UP) along +x", &m, &ref, 1e-6);

    xf.type = BR_TRANSFORM_TRANSLATION;
    BrVector3Set(&xf.t.translate.t, 7.f, 8.f, 9.f);
    BrTransformToMatrix34(&m, &xf);
    ref = ident;
    SetMatrixRow(&ref, 3, 7.f, 8.f, 9.f);
    ExpectMatrix34Near("TransformToMatrix34(TRANSLATION)", &m, &ref, 0.0);
    xf.type = BR_TRANSFORM_IDENTITY;
    BrTransformToMatrix34(&m, &xf);
    ExpectMatrix34Near("TransformToMatrix34(IDENTITY)", &m, &ident, 0.0);

    BrQuatToMatrix34(&m, &q);
    SetMatrixRow(&m, 3, 4.f, 5.f, 6.f);
    memset(&xf, 0, sizeof(xf));
    xf.type = BR_TRANSFORM_QUAT;
    BrMatrix34ToTransform(&xf, &m);
    BrTransformToMatrix34(&ref, &xf);
    ExpectMatrix34Near("Matrix34ToTransform(QUAT) round trip", &ref, &m, 1e-5);
    memset(&xf, 0, sizeof(xf));
    xf.type = BR_TRANSFORM_EULER;
    xf.t.euler.e.order = 9;
    BrMatrix34ToTransform(&xf, &m);
    BrTransformToMatrix34(&ref, &xf);
    ExpectMatrix34Near("Matrix34ToTransform(EULER) round trip", &ref, &m, 2e-3);
    memset(&xf, 0, sizeof(xf));
    xf.type = BR_TRANSFORM_LOOK_UP;
    BrMatrix34ToTransform(&xf, &m);
    ExpectNear("Matrix34ToTransform(LOOK_UP) look = -row 2", xf.t.look_up.look.v[1], -m.m[2][1], 0.0);
    ExpectNear("Matrix34ToTransform(LOOK_UP) zero up becomes +y", xf.t.look_up.up.v[1], 1.0, 0.0);
    ExpectNear("Matrix34ToTransform(LOOK_UP) t", xf.t.look_up.t.v[2], 6.0, 0.0);
    xf.type = BR_TRANSFORM_TRANSLATION;
    BrMatrix34ToTransform(&xf, &m);
    ExpectNear("Matrix34ToTransform(TRANSLATION) t", xf.t.translate.t.v[0], 4.0, 0.0);

    BmRandomTransform(&xf, BR_TRANSFORM_QUAT);
    xf.type = BR_TRANSFORM_IDENTITY;
    saved = xf;
    BrMatrix34ToTransform(&xf, &m);
    ExpectTrue("Matrix34ToTransform(IDENTITY) leaves the transform untouched", memcmp(&xf, &saved, sizeof(xf)) == 0);

    BmRandomTransform(&xf, BR_TRANSFORM_EULER);
    BmRandomTransform(&xf2, BR_TRANSFORM_EULER);
    BrTransformToTransform(&xf2, &xf);
    ExpectTrue("TransformToTransform copies equal types", memcmp(&xf, &xf2, sizeof(xf)) == 0);

    BmRandomTransform(&xf, BR_TRANSFORM_QUAT);
    BmRandomTransform(&xf2, BR_TRANSFORM_MATRIX34_LP);
    BrTransformToTransform(&xf2, &xf);
    BrTransformToMatrix34(&ref, &xf);
    ExpectTrue("TransformToTransform(QUAT -> MATRIX34_LP) is not re-normalised",
        memcmp(&xf2.t.mat, &ref, sizeof(ref)) == 0);

    BmRandomTransform(&xf, BR_TRANSFORM_MATRIX34);
    xf.t.mat.m[0][0] *= 2.f;
    BmRandomTransform(&xf2, BR_TRANSFORM_MATRIX34_LP);
    BrTransformToTransform(&xf2, &xf);
    ExpectNear("TransformToTransform(MATRIX34 -> MATRIX34_LP) normalises row 0",
        (double)xf2.t.mat.m[0][0] * xf2.t.mat.m[0][0] + (double)xf2.t.mat.m[0][1] * xf2.t.mat.m[0][1] + (double)xf2.t.mat.m[0][2] * xf2.t.mat.m[0][2], 1.0, 1e-5);

    BmRandomTransform(&xf, BR_TRANSFORM_EULER);
    BmRandomTransform(&xf2, BR_TRANSFORM_QUAT);
    BrTransformToTransform(&xf2, &xf);
    BrTransformToMatrix34(&m, &xf);
    BrTransformToMatrix34(&ref, &xf2);
    ExpectMatrix34Near("TransformToTransform(EULER -> QUAT) keeps the motion", &ref, &m, 1e-5);

    BmRandomTransform(&xf, BR_TRANSFORM_MATRIX34);
    BmRandomTransform(&xf2, BR_TRANSFORM_QUAT);
    xf2.type = BR_TRANSFORM_IDENTITY;
    saved = xf2;
    BrTransformToTransform(&xf2, &xf);
    ExpectTrue("TransformToTransform(-> IDENTITY) leaves the destination untouched", memcmp(&xf2, &saved, sizeof(xf2)) == 0);
}

#if defined(_M_IX86)
/* ---- C bodies vs the original asm (asm_brender_math.c) ----
 * The asm entry points are naked; each is called through a pointer of its original calling
 * convention (cdecl, or stdcall where the asm ends in `ret N`). */
void ASM_BrQuatSlerp(void);
void ASM_BrMatrix34ToQuat(void);
void ASM_BrMatrix34Rotate(void);
void ASM_BrMatrix34LPInverse(void);
void ASM_BrMatrix34RollingBall(void);
void ASM_BrBoundsToMatrix34(void);
void ASM_BrMatrix34TApplyFV(void);
void ASM_BrMatrix34Apply(void);
void ASM_BrMatrix34ApplyP(void);
void ASM_BrMatrix34ApplyV(void);
void ASM_BrMatrix34TApply(void);
void ASM_BrMatrix34TApplyP(void);
void ASM_BrMatrix34TApplyV(void);
void ASM_BrMatrix4Mul(void);
void ASM_BrMatrix4Scale(void);
void ASM_BrMatrix4Inverse(void);
void ASM_Determinant3(void);
void ASM_BrMatrix4Determinant(void);
void ASM_BrMatrix4Adjoint(void);
void ASM_BrMatrix4Apply(void);
void ASM_BrMatrix4ApplyP(void);
void ASM_BrMatrix4ApplyV(void);
void ASM_BrMatrix4TApply(void);
void ASM_BrMatrix4TApplyP(void);
void ASM_BrMatrix4TApplyV(void);
void ASM_BrMatrix4Copy34(void);
void ASM_BrMatrix23Inverse(void);
void ASM_BrMatrix23LPInverse(void);
void ASM_BrMatrix23LPNormalise(void);
void ASM_BrMatrix23ApplyP(void);
void ASM_BrMatrix23ApplyV(void);
void ASM_BrMatrix23TApplyP(void);
void ASM_BrMatrix23TApplyV(void);
void ASM_BrVector2Accumulate(void);
void ASM_BrVector2Scale(void);
void ASM_BrVector2Dot(void);
void ASM_BrVector3Add(void);
void ASM_BrVector3Accumulate(void);
void ASM_BrVector3Scale(void);
void ASM_BrVector3Dot(void);
void ASM_BrVector3Cross(void);
void ASM_BrVector3NormaliseLP(void);
void ASM_BrVector4Dot(void);
void ASM_BrFVector2Dot(void);
void ASM_BrVector3ScaleF(void);
void ASM_BrFVector3Dot(void);
void ASM_BrFVector3Normalise(void);
void ASM_BrFVector3NormaliseLP(void);
void ASM_BrVector2Normalise(void);
void ASM_BrTransformToMatrix34(void);
void ASM_BrMatrix34ToTransform(void);
void ASM_BrTransformToTransform(void);
int ASM_BrMathRelocateJumpTables(void);

/* the naked entry points are declared void(void) and cast to their real convention on purpose */
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wcast-calling-convention"
#endif

typedef br_quat*(__cdecl* tBmSlerp)(br_quat*, const br_quat*, const br_quat*, br_scalar, br_int_16);
typedef void*(__cdecl* tBmOutIn)(void*, const void*);
typedef void(__cdecl* tBmOutInIn)(void*, const void*, const void*);
typedef void(__stdcall* tBmOutInInStd)(void*, const void*, const void*);
typedef br_scalar(__cdecl* tBmDot)(const void*, const void*);
typedef br_scalar(__stdcall* tBmDotStd)(const void*, const void*);
typedef void(__stdcall* tBmOutInStd)(void*, const void*);
typedef void(__cdecl* tBmScale)(void*, const void*, br_scalar);
typedef void(__stdcall* tBmScaleStd)(void*, const void*, br_scalar);
typedef br_scalar(__cdecl* tBmInverse)(void*, const void*);
typedef br_scalar(__cdecl* tBmDet)(const void*);
typedef br_scalar(__stdcall* tBmDet3)(br_scalar, br_scalar, br_scalar, br_scalar, br_scalar, br_scalar, br_scalar, br_scalar, br_scalar);
typedef void(__cdecl* tBmRotate)(br_matrix34*, br_angle, const br_vector3*);
typedef void(__cdecl* tBmRollingBall)(br_matrix34*, int, int, int);
typedef void(__cdecl* tBmScale4)(br_matrix4*, br_scalar, br_scalar, br_scalar);

#define BM_ASM(type, name) ((type)ASM_##name)

/* Compares pCount floats. Equal bits pass (two NaNs count as equal); otherwise the x87-vs-SSE rounding
 * gap must stay within pTol relative to the larger of 1 and |asm|. */
static void BmExpectSame(const char* what, int pCase, const float* pC, const float* pAsm, int pCount, double pTol) {
    int i;

    for (i = 0; i < pCount && !g_failed; i++) {
        if (pC[i] == pAsm[i] || (pC[i] != pC[i] && pAsm[i] != pAsm[i])) {
            continue;
        }
        if (!(fabs((double)pC[i] - (double)pAsm[i]) <= pTol * (fabs((double)pAsm[i]) > 1. ? fabs((double)pAsm[i]) : 1.))) {
            printf("FAIL %s: %s case %d: element %d: C %.9g, asm %.9g\n", g_test, what, pCase, i, pC[i], pAsm[i]);
            g_failed = 1;
        }
    }
}

/* Compares dot products. The asm sums in x87 extended precision and rounds once while the C rounds
 * each float step, so under cancellation the gap scales with sum |a_i * b_i|, not with the result. */
static void BmExpectSameDot(const char* what, int pCase, float pC, float pAsm, const float* pA, const float* pB, int pCount) {
    double mag = 1.;
    int i;

    for (i = 0; i < pCount; i++) {
        mag += fabs((double)pA[i] * (double)pB[i]);
    }
    if (!g_failed && !(fabs((double)pC - (double)pAsm) <= 4. * 1.1920929e-7 * mag)) {
        printf("FAIL %s: %s case %d: C %.9g, asm %.9g\n", g_test, what, pCase, pC, pAsm);
        g_failed = 1;
    }
}

/* Compares a vector-times-matrix result, with the same cancellation allowance as BmExpectSameDot,
 * bounding each sum of products by (1 + sum |in|) * max |M|. */
static void BmExpectSameApply(const char* what, int pCase, const float* pC, const float* pAsm, int pCount,
    const float* pIn, int pInCount, const float* pM, int pMCount) {
    double in_sum = 1.;
    double m_max = 0.;
    double tol;
    int i;

    for (i = 0; i < pInCount; i++) {
        in_sum += fabs((double)pIn[i]);
    }
    for (i = 0; i < pMCount; i++) {
        m_max = fabs((double)pM[i]) > m_max ? fabs((double)pM[i]) : m_max;
    }
    tol = 4. * 1.1920929e-7 * (1. + in_sum * m_max);
    for (i = 0; i < pCount && !g_failed; i++) {
        if (!(fabs((double)pC[i] - (double)pAsm[i]) <= tol)) {
            printf("FAIL %s: %s case %d: element %d: C %.9g, asm %.9g\n", g_test, what, pCase, i, pC[i], pAsm[i]);
            g_failed = 1;
        }
    }
}

/* Compares two transforms: the type and the 12 payload words, euler angles exactly (they come from the
 * same matrix on both sides) and floats with pTol. */
static void BmExpectSameTransform(const char* what, int pCase, const br_transform* pC, const br_transform* pAsm, double pTol) {
    if (pC->type != pAsm->type) {
        printf("FAIL %s: %s case %d: type C %d, asm %d\n", g_test, what, pCase, pC->type, pAsm->type);
        g_failed = 1;
        return;
    }
    if (pC->type == BR_TRANSFORM_EULER) {
        ExpectInt(what, pC->t.euler.e.a, pAsm->t.euler.e.a);
        ExpectInt(what, pC->t.euler.e.b, pAsm->t.euler.e.b);
        ExpectInt(what, pC->t.euler.e.c, pAsm->t.euler.e.c);
        ExpectInt(what, pC->t.euler.e.order, pAsm->t.euler.e.order);
        BmExpectSame(what, pCase, &pC->t.mat.m[0][2], &pAsm->t.mat.m[0][2], 10, pTol);
    } else {
        BmExpectSame(what, pCase, &pC->t.mat.m[0][0], &pAsm->t.mat.m[0][0], 12, pTol);
    }
}

static void BmRandomFloats(float* pOut, int pCount, float pLo, float pHi) {
    int i;

    for (i = 0; i < pCount; i++) {
        pOut[i] = BmRand(pLo, pHi);
    }
}

/* Every naked function of the six files not benched in Batch 1, on 2000 random inputs each. Inputs
 * cover each branch on purpose: Slerp's lerp fallback (equal quaternions), negative dot products and
 * spins; Matrix34ToQuat's positive trace and all three pivots (incl. exact diagonal ties); zero and tiny
 * vectors for the normalisers; singular matrices for the inverses; every transform type pair. */
static void test_asm_brender_math(void) {
    int i;
    int lerp_cases = 0;
    int pivot_cases[4] = { 0, 0, 0, 0 };

    /* the transfrm.c switch tables hold original-exe addresses until they are pointed at the copies */
    ExpectInt("ASM_BrMathRelocateJumpTables: tables in range", ASM_BrMathRelocateJumpTables(), 0);
    if (g_failed) {
        return;
    }
    g_bm_rng = 0x9e3779b9u;
    for (i = 0; i < 2000 && !g_failed; i++) {
        br_quat ql = BmRandomQuat();
        br_quat qr = BmRandomQuat();
        br_quat q_c;
        br_quat q_asm;
        br_matrix34 a;
        br_matrix34 m_c;
        br_matrix34 m_asm;
        br_matrix4 a4;
        br_matrix4 b4;
        br_matrix4 m4_c;
        br_matrix4 m4_asm;
        br_matrix23 a23;
        br_matrix23 m23_c;
        br_matrix23 m23_asm;
        br_vector2 v2;
        br_vector2 w2;
        br_vector2 o2_c;
        br_vector2 o2_asm;
        br_vector3 v3;
        br_vector3 w3;
        br_vector3 o3_c;
        br_vector3 o3_asm;
        br_vector4 v4;
        br_vector4 w4;
        br_vector4 o4_c;
        br_vector4 o4_asm;
        br_fvector2 fv2;
        br_fvector3 fv3;
        br_fvector3 fo3_c;
        br_fvector3 fo3_asm;
        br_bounds bounds;
        br_transform src;
        br_transform x_c;
        br_transform x_asm;
        br_scalar s;
        br_scalar r_c;
        br_scalar r_asm;
        br_int_16 spins = (br_int_16)((i % 7 == 0) ? (i % 3) - 1 : 0);
        float a_t = BmRand(-0.25f, 1.25f);
        float k[9];

        /* quat.c */
        if (i % 9 == 0) {
            qr = ql;
            lerp_cases++;
        }
        BrQuatSlerp(&q_c, &ql, &qr, a_t, spins);
        BM_ASM(tBmSlerp, BrQuatSlerp)(&q_asm, &ql, &qr, a_t, spins);
        BmExpectSame("BrQuatSlerp", i, &q_c.x, &q_asm.x, 4, 2e-6);

        BrQuatToMatrix34(&a, &ql);
        if (i % 50 == 1) {
            /* Exact 180 degree turns: diagonal ties decide the pivot (asm: strictly greater wins). */
            static const float kDiag[4][3] = { { 1.f, -1.f, -1.f }, { -1.f, 1.f, -1.f }, { -1.f, -1.f, 1.f }, { 0.f, 0.f, -1.f } };
            int d = (i / 50) % 4;
            memset(&a, 0, sizeof(a));
            a.m[0][0] = kDiag[d][0];
            a.m[1][1] = kDiag[d][1];
            a.m[2][2] = kDiag[d][2];
            if (d == 3) {
                a.m[0][1] = 1.f;
                a.m[1][0] = 1.f;
            }
        }
        if (a.m[0][0] + a.m[1][1] + a.m[2][2] >= 0.f) {
            pivot_cases[3]++;
        } else {
            pivot_cases[(a.m[2][2] > a.m[0][0] && a.m[2][2] > a.m[1][1]) ? 2 : (a.m[1][1] > a.m[0][0] ? 1 : 0)]++;
        }
        BrMatrix34ToQuat(&q_c, &a);
        BM_ASM(tBmOutIn, BrMatrix34ToQuat)(&q_asm, &a);
        BmExpectSame("BrMatrix34ToQuat", i, &q_c.x, &q_asm.x, 4, 2e-6);

        /* matrix34.c */
        BrVector3Set(&v3, BmRand(-1.f, 1.f), BmRand(-1.f, 1.f), BmRand(-1.f, 1.f));
        BrMatrix34Rotate(&m_c, (br_angle)(i * 977), &v3);
        BM_ASM(tBmRotate, BrMatrix34Rotate)(&m_asm, (br_angle)(i * 977), &v3);
        BmExpectSame("BrMatrix34Rotate", i, &m_c.m[0][0], &m_asm.m[0][0], 12, 2e-6);

        BmRandomFloats(&a.m[0][0], 12, -3.f, 3.f);
        BrMatrix34LPInverse(&m_c, &a);
        BM_ASM(tBmOutIn, BrMatrix34LPInverse)(&m_asm, &a);
        BmExpectSame("BrMatrix34LPInverse", i, &m_c.m[0][0], &m_asm.m[0][0], 12, 2e-6);

        {
            int dx = (i % 11 == 0) ? 0 : (int)BmRand(-300.f, 300.f);
            int dy = (i % 11 == 0) ? 0 : (int)BmRand(-300.f, 300.f);
            int radius = 1 + (int)BmRand(0.f, 400.f);
            memcpy(&m_asm, &a, sizeof(a));
            memcpy(&m_c, &a, sizeof(a));
            BrMatrix34RollingBall(&m_c, dx, dy, radius);
            BM_ASM(tBmRollingBall, BrMatrix34RollingBall)(&m_asm, dx, dy, radius);
            BmExpectSame("BrMatrix34RollingBall", i, &m_c.m[0][0], &m_asm.m[0][0], 12, 2e-6);
        }

        BrVector3Set(&bounds.min, BmRand(-9.f, 0.f), BmRand(-9.f, 0.f), BmRand(-9.f, 0.f));
        BrVector3Set(&bounds.max, BmRand(0.f, 9.f), BmRand(0.f, 9.f), BmRand(0.f, 9.f));
        if (i % 5 == 0) {
            bounds.max.v[i % 3] = bounds.min.v[i % 3];
        }
        BrBoundsToMatrix34(&m_c, &bounds);
        BM_ASM(tBmOutIn, BrBoundsToMatrix34)(&m_asm, &bounds);
        BmExpectSame("BrBoundsToMatrix34", i, &m_c.m[0][0], &m_asm.m[0][0], 12, 2e-6);

        BrVector3Set(&v3, BmRand(-9.f, 9.f), BmRand(-9.f, 9.f), BmRand(-9.f, 9.f));
        BmRandomFloats(v4.v, 4, -9.f, 9.f);
        BmRandomFloats(fv3.v, 3, -9.f, 9.f);
        BrMatrix34TApplyFV(&o3_c, &fv3, &a);
        BM_ASM(tBmOutInInStd, BrMatrix34TApplyFV)(&o3_asm, &fv3, &a);
        BmExpectSameApply("BrMatrix34TApplyFV", i, o3_c.v, o3_asm.v, 3, fv3.v, 3, &a.m[0][0], 12);
        BrMatrix34Apply(&o3_c, &v4, &a);
        BM_ASM(tBmOutInIn, BrMatrix34Apply)(&o3_asm, &v4, &a);
        BmExpectSameApply("BrMatrix34Apply", i, o3_c.v, o3_asm.v, 3, v4.v, 4, &a.m[0][0], 12);
        BrMatrix34ApplyP(&o3_c, &v3, &a);
        BM_ASM(tBmOutInIn, BrMatrix34ApplyP)(&o3_asm, &v3, &a);
        BmExpectSameApply("BrMatrix34ApplyP", i, o3_c.v, o3_asm.v, 3, v3.v, 3, &a.m[0][0], 12);
        BrMatrix34ApplyV(&o3_c, &v3, &a);
        BM_ASM(tBmOutInIn, BrMatrix34ApplyV)(&o3_asm, &v3, &a);
        BmExpectSameApply("BrMatrix34ApplyV", i, o3_c.v, o3_asm.v, 3, v3.v, 3, &a.m[0][0], 12);
        BrMatrix34TApply(&o4_c, &v4, &a);
        BM_ASM(tBmOutInIn, BrMatrix34TApply)(&o4_asm, &v4, &a);
        BmExpectSameApply("BrMatrix34TApply", i, o4_c.v, o4_asm.v, 4, v4.v, 4, &a.m[0][0], 12);
        BrMatrix34TApplyP(&o3_c, &v3, &a);
        BM_ASM(tBmOutInIn, BrMatrix34TApplyP)(&o3_asm, &v3, &a);
        BmExpectSameApply("BrMatrix34TApplyP", i, o3_c.v, o3_asm.v, 3, v3.v, 3, &a.m[0][0], 12);
        BrMatrix34TApplyV(&o3_c, &v3, &a);
        BM_ASM(tBmOutInIn, BrMatrix34TApplyV)(&o3_asm, &v3, &a);
        BmExpectSameApply("BrMatrix34TApplyV", i, o3_c.v, o3_asm.v, 3, v3.v, 3, &a.m[0][0], 12);

        /* matrix4.c */
        BmRandomFloats(&a4.m[0][0], 16, -3.f, 3.f);
        BmRandomFloats(&b4.m[0][0], 16, -3.f, 3.f);
        if (i % 13 == 0) {
            memcpy(a4.m[3], a4.m[1], sizeof(a4.m[1]));
        }
        BrMatrix4Mul(&m4_c, &a4, &b4);
        BM_ASM(tBmOutInIn, BrMatrix4Mul)(&m4_asm, &a4, &b4);
        BmExpectSame("BrMatrix4Mul", i, &m4_c.m[0][0], &m4_asm.m[0][0], 16, 2e-6);
        BmRandomFloats(k, 9, -3.f, 3.f);
        BrMatrix4Scale(&m4_c, k[0], k[1], k[2]);
        BM_ASM(tBmScale4, BrMatrix4Scale)(&m4_asm, k[0], k[1], k[2]);
        BmExpectSame("BrMatrix4Scale", i, &m4_c.m[0][0], &m4_asm.m[0][0], 16, 0.0);
        r_c = Determinant3(k[0], k[1], k[2], k[3], k[4], k[5], k[6], k[7], k[8]);
        r_asm = BM_ASM(tBmDet3, Determinant3)(k[0], k[1], k[2], k[3], k[4], k[5], k[6], k[7], k[8]);
        BmExpectSame("Determinant3", i, &r_c, &r_asm, 1, 1e-5);
        r_c = BrMatrix4Determinant(&a4);
        r_asm = BM_ASM(tBmDet, BrMatrix4Determinant)(&a4);
        BmExpectSame("BrMatrix4Determinant", i, &r_c, &r_asm, 1, 1e-4);
        BrMatrix4Adjoint(&m4_c, &a4);
        BM_ASM(tBmOutIn, BrMatrix4Adjoint)(&m4_asm, &a4);
        BmExpectSame("BrMatrix4Adjoint", i, &m4_c.m[0][0], &m4_asm.m[0][0], 16, 1e-5);
        memcpy(&m4_c, &b4, sizeof(b4));
        memcpy(&m4_asm, &b4, sizeof(b4));
        r_c = BrMatrix4Inverse(&m4_c, &a4);
        r_asm = BM_ASM(tBmInverse, BrMatrix4Inverse)(&m4_asm, &a4);
        BmExpectSame("BrMatrix4Inverse det", i, &r_c, &r_asm, 1, 1e-4);
        /* An (almost) singular A, e.g. the duplicated row above, lands on either side of the 2^-22
         * cut-off depending on which determinant intermediates are rounded to float (the asm spills
         * some 2x2 minors, the C rounds every step), so B is compared only when A is invertible. */
        if (fabs(r_asm) > 1e-3) {
            BmExpectSame("BrMatrix4Inverse", i, &m4_c.m[0][0], &m4_asm.m[0][0], 16, 1e-4);
        }
        BrMatrix4Apply(&o4_c, &v4, &a4);
        BM_ASM(tBmOutInIn, BrMatrix4Apply)(&o4_asm, &v4, &a4);
        BmExpectSameApply("BrMatrix4Apply", i, o4_c.v, o4_asm.v, 4, v4.v, 4, &a4.m[0][0], 16);
        BrMatrix4ApplyP(&o4_c, &v3, &a4);
        BM_ASM(tBmOutInIn, BrMatrix4ApplyP)(&o4_asm, &v3, &a4);
        BmExpectSameApply("BrMatrix4ApplyP", i, o4_c.v, o4_asm.v, 4, v3.v, 3, &a4.m[0][0], 16);
        BrMatrix4ApplyV(&o4_c, &v3, &a4);
        BM_ASM(tBmOutInIn, BrMatrix4ApplyV)(&o4_asm, &v3, &a4);
        BmExpectSameApply("BrMatrix4ApplyV", i, o4_c.v, o4_asm.v, 4, v3.v, 3, &a4.m[0][0], 16);
        BrMatrix4TApply(&o4_c, &v4, &a4);
        BM_ASM(tBmOutInIn, BrMatrix4TApply)(&o4_asm, &v4, &a4);
        BmExpectSameApply("BrMatrix4TApply", i, o4_c.v, o4_asm.v, 4, v4.v, 4, &a4.m[0][0], 16);
        BrMatrix4TApplyP(&o4_c, &v3, &a4);
        BM_ASM(tBmOutInIn, BrMatrix4TApplyP)(&o4_asm, &v3, &a4);
        BmExpectSameApply("BrMatrix4TApplyP", i, o4_c.v, o4_asm.v, 4, v3.v, 3, &a4.m[0][0], 16);
        BrMatrix4TApplyV(&o4_c, &v3, &a4);
        BM_ASM(tBmOutInIn, BrMatrix4TApplyV)(&o4_asm, &v3, &a4);
        BmExpectSameApply("BrMatrix4TApplyV", i, o4_c.v, o4_asm.v, 4, v3.v, 3, &a4.m[0][0], 16);
        BrMatrix4Copy34(&m4_c, &a);
        BM_ASM(tBmOutIn, BrMatrix4Copy34)(&m4_asm, &a);
        BmExpectSame("BrMatrix4Copy34", i, &m4_c.m[0][0], &m4_asm.m[0][0], 16, 0.0);

        /* matrix23.c */
        BmRandomFloats(&a23.m[0][0], 6, -3.f, 3.f);
        if (i % 13 == 0) {
            a23.m[1][0] = a23.m[0][0] * 2.f;
            a23.m[1][1] = a23.m[0][1] * 2.f;
        }
        if (i % 17 == 0) {
            a23.m[1][0] = 0.f;
            a23.m[1][1] = (i % 34 == 0) ? 0.f : 1e-8f;
        }
        memcpy(&m23_c, &a, sizeof(m23_c));
        memcpy(&m23_asm, &a, sizeof(m23_asm));
        r_c = BrMatrix23Inverse(&m23_c, &a23);
        r_asm = BM_ASM(tBmInverse, BrMatrix23Inverse)(&m23_asm, &a23);
        BmExpectSame("BrMatrix23Inverse 1 / det", i, &r_c, &r_asm, 1, 2e-6);
        BmExpectSame("BrMatrix23Inverse", i, &m23_c.m[0][0], &m23_asm.m[0][0], 6, 1e-5);
        BrMatrix23LPInverse(&m23_c, &a23);
        BM_ASM(tBmOutIn, BrMatrix23LPInverse)(&m23_asm, &a23);
        BmExpectSame("BrMatrix23LPInverse", i, &m23_c.m[0][0], &m23_asm.m[0][0], 6, 2e-6);
        BrMatrix23LPNormalise(&m23_c, &a23);
        BM_ASM(tBmOutIn, BrMatrix23LPNormalise)(&m23_asm, &a23);
        BmExpectSame("BrMatrix23LPNormalise", i, &m23_c.m[0][0], &m23_asm.m[0][0], 6, 2e-6);
        BmRandomFloats(v2.v, 2, -9.f, 9.f);
        BrMatrix23ApplyP(&o2_c, &v2, &a23);
        BM_ASM(tBmOutInIn, BrMatrix23ApplyP)(&o2_asm, &v2, &a23);
        BmExpectSameApply("BrMatrix23ApplyP", i, o2_c.v, o2_asm.v, 2, v2.v, 2, &a23.m[0][0], 6);
        BrMatrix23ApplyV(&o2_c, &v2, &a23);
        BM_ASM(tBmOutInIn, BrMatrix23ApplyV)(&o2_asm, &v2, &a23);
        BmExpectSameApply("BrMatrix23ApplyV", i, o2_c.v, o2_asm.v, 2, v2.v, 2, &a23.m[0][0], 6);
        BrMatrix23TApplyP(&o2_c, &v2, &a23);
        BM_ASM(tBmOutInIn, BrMatrix23TApplyP)(&o2_asm, &v2, &a23);
        BmExpectSameApply("BrMatrix23TApplyP", i, o2_c.v, o2_asm.v, 2, v2.v, 2, &a23.m[0][0], 6);
        BrMatrix23TApplyV(&o2_c, &v2, &a23);
        BM_ASM(tBmOutInIn, BrMatrix23TApplyV)(&o2_asm, &v2, &a23);
        BmExpectSameApply("BrMatrix23TApplyV", i, o2_c.v, o2_asm.v, 2, v2.v, 2, &a23.m[0][0], 6);

        /* vector.c */
        BmRandomFloats(w2.v, 2, -9.f, 9.f);
        BmRandomFloats(w3.v, 3, -9.f, 9.f);
        BmRandomFloats(w4.v, 4, -9.f, 9.f);
        BmRandomFloats(fv2.v, 2, -9.f, 9.f);
        s = BmRand(-4.f, 4.f);
        if (i % 20 == 0) {
            BrVector3Set(&v3, 0.f, 0.f, 0.f);
            v2.v[0] = v2.v[1] = 0.f;
        } else if (i % 20 == 10) {
            BrVector3Set(&v3, 1e-8f, -1e-8f, 0.f);
            v2.v[0] = 1e-8f;
            v2.v[1] = 0.f;
        }
        o2_c = w2;
        o2_asm = w2;
        (BrVector2Accumulate)(&o2_c, &v2);
        BM_ASM(tBmOutIn, BrVector2Accumulate)(&o2_asm, &v2);
        BmExpectSame("BrVector2Accumulate", i, o2_c.v, o2_asm.v, 2, 0.0);
        (BrVector2Scale)(&o2_c, &v2, s);
        BM_ASM(tBmScale, BrVector2Scale)(&o2_asm, &v2, s);
        BmExpectSame("BrVector2Scale", i, o2_c.v, o2_asm.v, 2, 0.0);
        r_c = (BrVector2Dot)(&v2, &w2);
        r_asm = BM_ASM(tBmDot, BrVector2Dot)(&v2, &w2);
        BmExpectSameDot("BrVector2Dot", i, r_c, r_asm, v2.v, w2.v, 2);
        (BrVector2Normalise)(&o2_c, &v2);
        BM_ASM(tBmOutIn, BrVector2Normalise)(&o2_asm, &v2);
        BmExpectSame("BrVector2Normalise", i, o2_c.v, o2_asm.v, 2, 2e-6);
        (BrVector3Add)(&o3_c, &v3, &w3);
        BM_ASM(tBmOutInIn, BrVector3Add)(&o3_asm, &v3, &w3);
        BmExpectSame("BrVector3Add", i, o3_c.v, o3_asm.v, 3, 0.0);
        o3_c = w3;
        o3_asm = w3;
        (BrVector3Accumulate)(&o3_c, &v3);
        BM_ASM(tBmOutIn, BrVector3Accumulate)(&o3_asm, &v3);
        BmExpectSame("BrVector3Accumulate", i, o3_c.v, o3_asm.v, 3, 0.0);
        (BrVector3Scale)(&o3_c, &v3, s);
        BM_ASM(tBmScale, BrVector3Scale)(&o3_asm, &v3, s);
        BmExpectSame("BrVector3Scale", i, o3_c.v, o3_asm.v, 3, 0.0);
        r_c = (BrVector3Dot)(&v3, &w3);
        r_asm = BM_ASM(tBmDot, BrVector3Dot)(&v3, &w3);
        BmExpectSameDot("BrVector3Dot", i, r_c, r_asm, v3.v, w3.v, 3);
        (BrVector3Cross)(&o3_c, &v3, &w3);
        BM_ASM(tBmOutInIn, BrVector3Cross)(&o3_asm, &v3, &w3);
        {
            int c;

            for (c = 0; c < 3; c++) {
                const float pa[2] = { v3.v[(c + 1) % 3], v3.v[(c + 2) % 3] };
                const float pb[2] = { w3.v[(c + 2) % 3], w3.v[(c + 1) % 3] };

                BmExpectSameDot("BrVector3Cross", i, o3_c.v[c], o3_asm.v[c], pa, pb, 2);
            }
        }
        o3_c = w3;
        o3_asm = w3;
        BrVector3NormaliseLP(&o3_c, &v3);
        BM_ASM(tBmOutIn, BrVector3NormaliseLP)(&o3_asm, &v3);
        BmExpectSame("BrVector3NormaliseLP", i, o3_c.v, o3_asm.v, 3, 2e-6);
        r_c = (BrVector4Dot)(&v4, &w4);
        r_asm = BM_ASM(tBmDot, BrVector4Dot)(&v4, &w4);
        BmExpectSameDot("BrVector4Dot", i, r_c, r_asm, v4.v, w4.v, 4);
        r_c = BrFVector2Dot(&fv2, &w2);
        r_asm = BM_ASM(tBmDotStd, BrFVector2Dot)(&fv2, &w2);
        BmExpectSameDot("BrFVector2Dot", i, r_c, r_asm, fv2.v, w2.v, 2);
        BrVector3ScaleF(&o3_c, &fv3, s);
        BM_ASM(tBmScaleStd, BrVector3ScaleF)(&o3_asm, &fv3, s);
        BmExpectSame("BrVector3ScaleF", i, o3_c.v, o3_asm.v, 3, 0.0);
        r_c = BrFVector3Dot(&fv3, &w3);
        r_asm = BM_ASM(tBmDotStd, BrFVector3Dot)(&fv3, &w3);
        BmExpectSameDot("BrFVector3Dot", i, r_c, r_asm, fv3.v, w3.v, 3);
        BrFVector3Normalise(&fo3_c, &v3);
        BM_ASM(tBmOutInStd, BrFVector3Normalise)(&fo3_asm, &v3);
        BmExpectSame("BrFVector3Normalise", i, fo3_c.v, fo3_asm.v, 3, 2e-6);
        BrFVector3NormaliseLP(&fo3_c, &v3);
        BM_ASM(tBmOutInStd, BrFVector3NormaliseLP)(&fo3_asm, &v3);
        BmExpectSame("BrFVector3NormaliseLP", i, fo3_c.v, fo3_asm.v, 3, 2e-6);

        /* transfrm.c: types 0..6 plus one out-of-range type, which both sides must ignore. */
        BmRandomTransform(&src, (br_uint_16)(i % 8));
        if (src.type == BR_TRANSFORM_LOOK_UP && i % 3 == 0) {
            BrVector3Set(&src.t.look_up.look, 0.f, 0.f, 0.f);
        }
        memcpy(&m_c, &a, sizeof(a));
        memcpy(&m_asm, &a, sizeof(a));
        BrTransformToMatrix34(&m_c, &src);
        BM_ASM(tBmOutIn, BrTransformToMatrix34)(&m_asm, &src);
        BmExpectSame("BrTransformToMatrix34", i, &m_c.m[0][0], &m_asm.m[0][0], 12, 2e-6);

        BmRandomRigid(&a);
        BmRandomTransform(&x_c, (br_uint_16)((i / 8) % 8));
        if (x_c.type == BR_TRANSFORM_LOOK_UP && i % 2 == 0) {
            BrVector3Set(&x_c.t.look_up.up, 0.f, 0.f, 0.f);
        }
        x_asm = x_c;
        BrMatrix34ToTransform(&x_c, &a);
        BM_ASM(tBmOutIn, BrMatrix34ToTransform)(&x_asm, &a);
        BmExpectSameTransform("BrMatrix34ToTransform", i, &x_c, &x_asm, 2e-6);

        if (src.type <= BR_TRANSFORM_IDENTITY) {
            BmRandomTransform(&x_c, (br_uint_16)((i / 7) % 7));
            x_asm = x_c;
            BrTransformToTransform(&x_c, &src);
            BM_ASM(tBmOutIn, BrTransformToTransform)(&x_asm, &src);
            BmExpectSameTransform("BrTransformToTransform", i, &x_c, &x_asm, 2e-6);
        }
    }
    if (g_failed) {
        return; /* the loop stopped at the first mismatch, so the branch counts are incomplete */
    }
    ExpectTrue("Slerp lerp fallback reached", lerp_cases > 100);
    ExpectTrue("Matrix34ToQuat positive trace reached", pivot_cases[3] > 100);
    ExpectTrue("Matrix34ToQuat pivot x reached", pivot_cases[0] > 100);
    ExpectTrue("Matrix34ToQuat pivot y reached", pivot_cases[1] > 100);
    ExpectTrue("Matrix34ToQuat pivot z reached", pivot_cases[2] > 100);
}
#endif
