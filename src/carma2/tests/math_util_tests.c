/* Math, trigonometry, and utility subsystem unit tests (c2_common).
 * Runs without game data, window, or renderer.
 */
#include "drmem.h"
#include "trig.h"
#include "utility.h"

#include <brender/brender.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Path separator, normally set by the platform layer (globvars.c). */
extern const char* gDir_separator;

static int g_failed;
static const char* g_test;

static void ExpectInt(const char* what, int got, int want) {
    if (got != want) {
        printf("FAIL %s: %s: got %d, want %d\n", g_test, what, got, want);
        g_failed = 1;
    }
}

static void ExpectTrue(const char* what, int cond) {
    if (!cond) {
        printf("FAIL %s: %s: expected true\n", g_test, what);
        g_failed = 1;
    }
}

static void ExpectStr(const char* what, const char* got, const char* want) {
    if (strcmp(got, want) != 0) {
        printf("FAIL %s: %s: got \"%s\", want \"%s\"\n", g_test, what, got, want);
        g_failed = 1;
    }
}

static void ExpectNear(const char* what, double got, double want, double tol) {
    if (!(fabs(got - want) <= tol)) {
        printf("FAIL %s: %s: got %g, want %g\n", g_test, what, got, want);
        g_failed = 1;
    }
}

/* ---- trig.c ---- */

static void test_fast_trig_degrees(void) {
    ExpectNear("sin(0)", FastFloatSin(0), 0.f, 1e-4);
    ExpectNear("sin(30)", FastFloatSin(30), 0.5f, 1e-4);
    ExpectNear("sin(90)", FastFloatSin(90), 1.f, 1e-4);
    ExpectNear("sin(180)", FastFloatSin(180), 0.f, 1e-4);
    ExpectNear("sin(270)", FastFloatSin(270), -1.f, 1e-4);
    ExpectNear("sin(-90)", FastFloatSin(-90), -1.f, 1e-4);
    ExpectNear("sin(450)", FastFloatSin(450), 1.f, 1e-4);

    ExpectNear("cos(0)", FastFloatCos(0), 1.f, 1e-4);
    ExpectNear("cos(60)", FastFloatCos(60), 0.5f, 1e-4);
    ExpectNear("cos(90)", FastFloatCos(90), 0.f, 1e-4);
    ExpectNear("cos(180)", FastFloatCos(180), -1.f, 1e-4);
    ExpectNear("cos(270)", FastFloatCos(270), 0.f, 1e-4);

    ExpectNear("tan(0)", FastFloatTan(0), 0.f, 1e-4);
    ExpectNear("tan(45)", FastFloatTan(45), 1.f, 1e-3);

    ExpectNear("scalar sin(90)", FastScalarSin(90), 1.f, 1e-4);
    ExpectNear("scalar cos(180)", FastScalarCos(180), -1.f, 1e-4);
    ExpectNear("scalar tan(45)", FastScalarTan(45), 1.f, 1e-3);
}

/* The game's fast trig truncates a br_angle to whole degrees before the
 * table lookup (as the original does), and BR_ANGLE_DEG(d) is d*182, slightly
 * under d degrees, so BR_ANGLE_DEG(90) lands on 89.  Use exact angles here.
 * The arc-sin/cos binary search stops at 1-degree resolution, so those
 * expectations allow 1 degree. */
#define EXACT_ANGLE_DEG(d) ((br_angle)((d) * 65536 / 360))

static void test_fast_trig_angles_and_inverse(void) {
    ExpectNear("sin angle 90", FastScalarSinAngle(EXACT_ANGLE_DEG(90)), 1.f, 1e-3);
    ExpectNear("cos angle 180", FastScalarCosAngle(EXACT_ANGLE_DEG(180)), -1.f, 1e-3);
    ExpectNear("tan angle 45", FastScalarTanAngle(EXACT_ANGLE_DEG(45)), 1.f, 1e-2);

    ExpectNear("asin(0)", FastFloatArcSin(0.f), 0.f, 1e-3);
    ExpectNear("asin(1)", FastFloatArcSin(1.f), 90.f, 1.0);
    ExpectNear("acos(1)", FastFloatArcCos(1.f), 0.f, 1.0);
    ExpectNear("acos(0)", FastFloatArcCos(0.f), 90.f, 0.5);

    ExpectNear("atan2(1, 0)", FastFloatArcTan2(1.f, 0.f), 90.f, 0.5);
    ExpectNear("atan2(0, 1)", FastFloatArcTan2(0.f, 1.f), 0.f, 0.5);
    ExpectNear("atan2(0, -1)", FastFloatArcTan2(0.f, -1.f), 180.f, 0.5);
    ExpectNear("atan2(-1, 0)", FastFloatArcTan2(-1.f, 0.f), 270.f, 0.5);

    ExpectTrue("atan2 angle(1, 0) near 90 deg", abs((int)FastFloatArcTan2Angle(1.f, 0.f) - (int)EXACT_ANGLE_DEG(90)) <= 200);
}

static void test_dr_matrix_rotations(void) {
    br_matrix34 m;
    br_matrix23 m2;
    br_vector3 v = { { 1.f, 0.f, 0.f } };
    br_vector3 out;
    br_vector3 axis = { { 0.f, 1.f, 0.f } };

    DRMatrix34RotateY(&m, EXACT_ANGLE_DEG(90));
    BrMatrix34ApplyV(&out, &v, &m);
    ExpectNear("RotateY(90) x", out.v[0], 0.f, 1e-3);
    ExpectNear("RotateY(90) z", out.v[2], -1.f, 1e-3);

    DRMatrix34RotateZ(&m, EXACT_ANGLE_DEG(90));
    BrMatrix34ApplyV(&out, &v, &m);
    ExpectNear("RotateZ(90) x", out.v[0], 0.f, 1e-3);
    ExpectNear("RotateZ(90) y", out.v[1], 1.f, 1e-3);

    DRMatrix34RotateX(&m, EXACT_ANGLE_DEG(90));
    BrMatrix34ApplyV(&out, &(br_vector3){ { 0.f, 1.f, 0.f } }, &m);
    ExpectNear("RotateX(90) y", out.v[1], 0.f, 1e-3);
    ExpectNear("RotateX(90) z", out.v[2], 1.f, 1e-3);

    DRMatrix34Rotate(&m, EXACT_ANGLE_DEG(90), &axis);
    BrMatrix34ApplyV(&out, &v, &m);
    ExpectNear("Rotate(axis Y, 90) x", out.v[0], 0.f, 1e-3);
    ExpectNear("Rotate(axis Y, 90) z", out.v[2], -1.f, 1e-3);

    DRMatrix34RotateCos(&m, &axis, 0.f);
    ExpectNear("RotateCos(0) m[0][0]", m.m[0][0], 0.f, 1e-3);

    DRMatrix23Rotate(&m2, EXACT_ANGLE_DEG(90));
    ExpectNear("Matrix23Rotate(90) m[0][0]", m2.m[0][0], 0.f, 1e-3);
    ExpectNear("Matrix23Rotate(90) m[0][1]", m2.m[0][1], 1.f, 1e-3);
}

/* ---- utility.c ---- */

static void test_strings_and_paths(void) {
    char buf[128];
    char dir[128];
    char stem[128];

    /* Normally set by the platform layer at startup; path helpers read it. */
    gDir_separator = "\\";

    Uppercaseificate(buf, "Carma2_Test!");
    ExpectStr("Uppercaseificate", buf, "CARMA2_TEST!");

    /* Despite its name, DRstrlwr upper-cases (0x005158d0 calls toupper). */
    DRstrlwr(buf);
    ExpectStr("DRstrlwr", buf, "CARMA2_TEST!");

    ExpectInt("DRStricmp equal", DRStricmp("Alpha", "aLpHa"), 0);
    ExpectTrue("DRStricmp less", DRStricmp("abc", "abd") < 0);
    ExpectTrue("DRStricmp greater", DRStricmp("abd", "abc") > 0);

    PathCat(buf, "DATA", "CARS");
    ExpectTrue("PathCat contains DATA and CARS", strstr(buf, "DATA") != NULL && strstr(buf, "CARS") != NULL);

    SepDirAndFilename("DATA\\CARS\\EAGLE.TXT", dir, stem);
    ExpectStr("SepDirAndFilename dir", dir, "DATA\\CARS");
    ExpectStr("SepDirAndFilename stem", stem, "EAGLE");
}

static void test_scalar_and_random_helpers(void) {
    int i;

    ExpectNear("sqr(3)", sqr(3.0), 9.0, 1e-9);
    ExpectNear("sqr(-4)", sqr(-4.0), 16.0, 1e-9);
    ExpectNear("signf(-5)", signf(-5.f), -1.f, 1e-6);
    ExpectNear("signf(5)", signf(5.f), 1.f, 1e-6);
    ExpectNear("frac(3.75)", frac(3.75f), 0.75f, 1e-5);

    srand(12345);
    ExpectInt("IRandomBetween equal", IRandomBetween(7, 7), 7);
    ExpectInt("PercentageChance(0)", PercentageChance(0), 0);
    ExpectInt("PercentageChance(100)", PercentageChance(100), 1);

    for (i = 0; i < 200; i++) {
        int r = IRandomBetween(-3, 5);
        float fr = FRandomBetween(-2.f, 3.f);
        int pn = IRandomPosNeg(4);
        ExpectTrue("IRandomBetween in range", r >= -3 && r <= 5);
        ExpectTrue("FRandomBetween in range", fr >= -2.f && fr < 3.f);
        ExpectTrue("IRandomPosNeg in range", pn >= -4 && pn <= 4);
    }
}

/* Regression: the random helpers assume the original's 15-bit rand() (0..0x7fff). On runtimes with a
 * wider RAND_MAX (glibc: 0x7fffffff) they used to return values far outside [pA, pB]. Invariant: for any
 * RAND_MAX every helper stays within its documented range, covers the whole range, and is roughly
 * uniform (so the mean sits at the midpoint). */
static void test_random_helpers_any_rand_max(void) {
    enum { N = 20000 };
    int i;
    int seen[10] = { 0 };
    int chance_hits = 0;
    int always_hits = 0;
    int never_hits = 0;
    double f_sum = 0.0;
    float f_min = 1e9f;
    float f_max = -1e9f;
    float s_min = 1e9f;
    float s_max = -1e9f;
    float pn_min = 1e9f;
    float pn_max = -1e9f;
    float spn_min = 1e9f;
    float spn_max = -1e9f;

    srand(2024);
    for (i = 0; i < N; i++) {
        int ir = IRandomBetween(0, 9);
        float fr = FRandomBetween(-2.f, 3.f);
        float sr = (float)SRandomBetween(-2.f, 3.f);
        float fpn = FRandomPosNeg(4.f);
        float spn = (float)SRandomPosNeg(4.f);

        ExpectTrue("IRandomBetween(0,9) in range", ir >= 0 && ir <= 9);
        if (ir >= 0 && ir <= 9) {
            seen[ir]++;
        }
        ExpectTrue("FRandomBetween(-2,3) in [pA,pB)", fr >= -2.f && fr < 3.f);
        ExpectTrue("SRandomBetween(-2,3) in [pA,pB)", sr >= -2.f && sr < 3.f);
        ExpectTrue("FRandomPosNeg(4) in [-4,4)", fpn >= -4.f && fpn < 4.f);
        ExpectTrue("SRandomPosNeg(4) in [-4,4)", spn >= -4.f && spn < 4.f);

        f_sum += fr;
        f_min = fr < f_min ? fr : f_min;
        f_max = fr > f_max ? fr : f_max;
        s_min = sr < s_min ? sr : s_min;
        s_max = sr > s_max ? sr : s_max;
        pn_min = fpn < pn_min ? fpn : pn_min;
        pn_max = fpn > pn_max ? fpn : pn_max;
        spn_min = spn < spn_min ? spn : spn_min;
        spn_max = spn > spn_max ? spn : spn_max;

        chance_hits += FUN_00513720(500, 1.f);
        always_hits += FUN_00513720(1000, 1.f);
        never_hits += FUN_00513720(0, 1.f);
    }

    for (i = 0; i < 10; i++) {
        ExpectTrue("IRandomBetween(0,9) hits every value", seen[i] > N / 20);
    }
    ExpectTrue("FRandomBetween reaches near pA", f_min < -1.99f);
    ExpectTrue("FRandomBetween reaches near pB", f_max > 2.99f);
    ExpectNear("FRandomBetween mean is the midpoint", f_sum / N, 0.5, 0.1);
    ExpectTrue("SRandomBetween covers the range", s_min < -1.99f && s_max > 2.99f);
    ExpectTrue("FRandomPosNeg covers the range", pn_min < -3.9f && pn_max > 3.9f);
    ExpectTrue("SRandomPosNeg covers the range", spn_min < -3.9f && spn_max > 3.9f);

    /* FUN_00513720 compares rand/2^15 against chance*scale/1000: a 50% chance must hit about half the time,
     * 100% always, 0% (almost) never. */
    ExpectTrue("FUN_00513720 50% is about half", chance_hits > N * 45 / 100 && chance_hits < N * 55 / 100);
    ExpectInt("FUN_00513720 100% always hits", always_hits, N);
    ExpectTrue("FUN_00513720 0% practically never hits", never_hits <= 3);
}

static void test_plane_timer_colour_and_actors(void) {
    br_vector3 n = { { 0.f, 1.f, 0.f } };
    br_vector3 p_above = { { 0.f, 5.f, 0.f } };
    br_vector3 p_below = { { 0.f, -1.f, 0.f } };
    char tstr[32];
    tRGB_colour c1 = { 10, 20, 30 };
    tRGB_colour c2 = { 13, 24, 30 };
    br_actor* root;
    br_actor* child;
    br_actor* found;
    br_actor* cloned;

    ExpectTrue("NormalSideOfPlane above", NormalSideOfPlane(&p_above, &n, 2.f) > 0);
    ExpectTrue("NormalSideOfPlane below", NormalSideOfPlane(&p_below, &n, 2.f) <= 0);

    TimerString(65000, tstr, 0, 0, 0);
    ExpectStr("TimerString 65s", tstr, "1:05");
    TimerString(5000, tstr, 0, 1, 0);
    ExpectStr("TimerString 5s colon", tstr, "0:05");

    ExpectNear("RGBDifferenceSqr", RGBDifferenceSqr(&c1, &c2), 25.0, 1e-6);

    root = BrActorAllocate(BR_ACTOR_NONE, NULL);
    root->identifier = BrResStrDup(root, "ROOT");
    child = BrActorAllocate(BR_ACTOR_NONE, NULL);
    child->identifier = BrResStrDup(child, "WHEEL_FL");
    BrActorAdd(root, child);

    found = DRActorFindRecurse(root, "WHEEL_FL");
    ExpectTrue("DRActorFindRecurse finds child", found == child);
    ExpectTrue("DRActorFindRecurse missing returns NULL", DRActorFindRecurse(root, "MISSING") == NULL);

    cloned = CloneActor(root);
    ExpectTrue("CloneActor non-null", cloned != NULL);
    ExpectTrue("CloneActor clones child", DRActorFindRecurse(cloned, "WHEEL_FL") != NULL);
}

/* ---- trig.c: C ports vs the original asm (asm_trig.c, x86 only) ----
 * Each naked trig function's C body runs next to its original asm on the same
 * inputs.  Table lookups must match bit for bit; matrices allow x87-vs-SSE
 * rounding (1e-6 relative).  Regenerate the asm: sh src/carma2/tests/regen_asm_trig.sh */
#if defined(_M_IX86)
/* cdecl entries from asm_trig.c: ECX/EDX = first two args, then stack dwords.
 * They are `call ASM_x; ret`, so a float result is still in st(0). */
float CALL_ASM_FastFloatCos(int pDeg, int pUnused);
float CALL_ASM_FastFloatTan(int pDeg, int pUnused);
float CALL_ASM_FastScalarCos(int pDeg, int pUnused);
float CALL_ASM_FastScalarTan(int pDeg, int pUnused);
float CALL_ASM_FastScalarCosAngle(int pAngle, int pUnused);
float CALL_ASM_FastScalarTanAngle(int pAngle, int pUnused);
void CALL_ASM_DRMatrix34RotateX(br_matrix34* pMat, int pAngle);
void CALL_ASM_DRMatrix34RotateY(br_matrix34* pMat, int pAngle);
void CALL_ASM_DRMatrix34RotateZ(br_matrix34* pMat, int pAngle);
void CALL_ASM_DRMatrix34Rotate(br_matrix34* pMat, int pAngle, br_vector3* pAxis);
void CALL_ASM_DRMatrix34PreRotateX(br_matrix34* pMat, int pAngle);
void CALL_ASM_DRMatrix34PostRotateX(br_matrix34* pMat, int pAngle);
void CALL_ASM_DRMatrix34PreRotateY(br_matrix34* pMat, int pAngle);
void CALL_ASM_DRMatrix34PostRotateY(br_matrix34* pMat, int pAngle);
void CALL_ASM_DRMatrix34PreRotateZ(br_matrix34* pMat, int pAngle);
void CALL_ASM_DRMatrix34PostRotateZ(br_matrix34* pMat, int pAngle);
void CALL_ASM_DRMatrix23Rotate(br_matrix23* pMat, int pAngle);
void CALL_ASM_DRMatrix23PreRotate(br_matrix23* pMat, int pAngle);
void CALL_ASM_DRMatrix23PostRotate(br_matrix23* pMat, int pAngle);
void CALL_ASM_DRMatrix34RotateCos(br_matrix34* pDest, const br_vector3* pAxis, float pCos);

static unsigned int g_rng = 12345u;

/* Deterministic pseudo-random float in [pLo, pHi]. */
static float RandFloat(float pLo, float pHi) {
    g_rng = g_rng * 1103515245u + 12345u;
    return pLo + (pHi - pLo) * (float)((g_rng >> 8) & 0xffff) / 65535.f;
}

/* Compares pCount floats with x87-vs-SSE slack; reports the first difference. */
static void ExpectSameFloats(const char* what, int pCase, const float* pC, const float* pAsm, int pCount) {
    int i;

    for (i = 0; i < pCount; i++) {
        if (!(fabs(pC[i] - pAsm[i]) <= 1e-6 + 1e-6 * fabs(pAsm[i]))) {
            printf("FAIL %s: %s case %d: element %d: C %.9g, asm %.9g\n", g_test, what, pCase, i, pC[i], pAsm[i]);
            g_failed = 1;
            return;
        }
    }
}

/* Table lookups must agree bit for bit (two NaNs count as equal). */
static void ExpectSameBits(const char* what, int pInput, float pC, float pAsm) {
    if (memcmp(&pC, &pAsm, sizeof(float)) != 0 && !(pC != pC && pAsm != pAsm)) {
        printf("FAIL %s: %s(%d): C %.9g, asm %.9g\n", g_test, what, pInput, pC, pAsm);
        g_failed = 1;
    }
}

static void RandomMatrix34(br_matrix34* pM) {
    int i;

    for (i = 0; i < 12; i++) {
        ((float*)pM->m)[i] = RandFloat(-3.f, 3.f);
    }
}

/* Every integer degree in +/-4 turns and every br_angle: C vs asm, bit for bit. */
static void test_asm_fast_trig(void) {
    int d;
    int a;

    for (d = -1440; d <= 1440 && !g_failed; d++) {
        ExpectSameBits("FastFloatCos", d, FastFloatCos(d), CALL_ASM_FastFloatCos(d, 0));
        ExpectSameBits("FastScalarCos", d, FastScalarCos(d), CALL_ASM_FastScalarCos(d, 0));
        ExpectSameBits("FastFloatTan", d, FastFloatTan(d), CALL_ASM_FastFloatTan(d, 0));
        ExpectSameBits("FastScalarTan", d, FastScalarTan(d), CALL_ASM_FastScalarTan(d, 0));
    }
    for (a = 0; a < 65536 && !g_failed; a++) {
        ExpectSameBits("FastScalarCosAngle", a, FastScalarCosAngle((br_angle)a), CALL_ASM_FastScalarCosAngle(a, 0));
        ExpectSameBits("FastScalarTanAngle", a, FastScalarTanAngle((br_angle)a), CALL_ASM_FastScalarTanAngle(a, 0));
    }
}

typedef void (*tRot34)(br_matrix34*, br_angle);
typedef void (*tAsmRot34)(br_matrix34*, int);
typedef void (*tRot23)(br_matrix23*, br_angle);
typedef void (*tAsmRot23)(br_matrix23*, int);

/* The DRMatrix rotations (set, pre- and post-multiplied) on random matrices
 * and every 7th br_angle; arbitrary-axis and cosine forms with random unit axes. */
static void test_asm_dr_matrix_rotations(void) {
    static const struct { const char* name; tRot34 c; tAsmRot34 asm_fn; } rot34[] = {
        { "DRMatrix34RotateX", DRMatrix34RotateX, CALL_ASM_DRMatrix34RotateX },
        { "DRMatrix34RotateY", DRMatrix34RotateY, CALL_ASM_DRMatrix34RotateY },
        { "DRMatrix34RotateZ", DRMatrix34RotateZ, CALL_ASM_DRMatrix34RotateZ },
        { "DRMatrix34PreRotateX", DRMatrix34PreRotateX, CALL_ASM_DRMatrix34PreRotateX },
        { "DRMatrix34PostRotateX", DRMatrix34PostRotateX, CALL_ASM_DRMatrix34PostRotateX },
        { "DRMatrix34PreRotateY", DRMatrix34PreRotateY, CALL_ASM_DRMatrix34PreRotateY },
        { "DRMatrix34PostRotateY", DRMatrix34PostRotateY, CALL_ASM_DRMatrix34PostRotateY },
        { "DRMatrix34PreRotateZ", DRMatrix34PreRotateZ, CALL_ASM_DRMatrix34PreRotateZ },
        { "DRMatrix34PostRotateZ", DRMatrix34PostRotateZ, CALL_ASM_DRMatrix34PostRotateZ },
    };
    static const struct { const char* name; tRot23 c; tAsmRot23 asm_fn; } rot23[] = {
        { "DRMatrix23Rotate", DRMatrix23Rotate, CALL_ASM_DRMatrix23Rotate },
        { "DRMatrix23PreRotate", DRMatrix23PreRotate, CALL_ASM_DRMatrix23PreRotate },
        { "DRMatrix23PostRotate", DRMatrix23PostRotate, CALL_ASM_DRMatrix23PostRotate },
    };
    br_matrix34 m34_c;
    br_matrix34 m34_asm;
    br_matrix23 m23_c;
    br_matrix23 m23_asm;
    br_vector3 axis;
    float cosine;
    size_t f;
    int a;
    int i;

    for (f = 0; f < sizeof(rot34) / sizeof(rot34[0]); f++) {
        for (a = 0; a < 65536; a += 7) {
            RandomMatrix34(&m34_c);
            m34_asm = m34_c;
            rot34[f].c(&m34_c, (br_angle)a);
            rot34[f].asm_fn(&m34_asm, a);
            ExpectSameFloats(rot34[f].name, a, (float*)m34_c.m, (float*)m34_asm.m, 12);
        }
    }
    for (f = 0; f < sizeof(rot23) / sizeof(rot23[0]); f++) {
        for (a = 0; a < 65536; a += 7) {
            for (i = 0; i < 6; i++) {
                ((float*)m23_c.m)[i] = RandFloat(-3.f, 3.f);
            }
            m23_asm = m23_c;
            rot23[f].c(&m23_c, (br_angle)a);
            rot23[f].asm_fn(&m23_asm, a);
            ExpectSameFloats(rot23[f].name, a, (float*)m23_c.m, (float*)m23_asm.m, 6);
        }
    }
    for (a = 0; a < 65536; a += 13) {
        BrVector3Set(&axis, RandFloat(-1.f, 1.f), RandFloat(-1.f, 1.f), RandFloat(-1.f, 1.f));
        BrVector3Normalise(&axis, &axis);
        RandomMatrix34(&m34_c);
        m34_asm = m34_c;
        DRMatrix34Rotate(&m34_c, (br_angle)a, &axis);
        CALL_ASM_DRMatrix34Rotate(&m34_asm, a, &axis);
        ExpectSameFloats("DRMatrix34Rotate", a, (float*)m34_c.m, (float*)m34_asm.m, 12);

        cosine = RandFloat(-1.f, 1.f);
        RandomMatrix34(&m34_c);
        m34_asm = m34_c;
        DRMatrix34RotateCos(&m34_c, &axis, cosine);
        CALL_ASM_DRMatrix34RotateCos(&m34_asm, &axis, cosine);
        ExpectSameFloats("DRMatrix34RotateCos", a, (float*)m34_c.m, (float*)m34_asm.m, 12);
    }
}
#endif

typedef struct {
    const char* name;
    void (*fn)(void);
} tTest;

static const tTest g_tests[] = {
    { "fast_trig_degrees", test_fast_trig_degrees },
    { "fast_trig_angles_and_inverse", test_fast_trig_angles_and_inverse },
    { "dr_matrix_rotations", test_dr_matrix_rotations },
    { "strings_and_paths", test_strings_and_paths },
    { "scalar_and_random_helpers", test_scalar_and_random_helpers },
    { "random_helpers_any_rand_max", test_random_helpers_any_rand_max },
    { "plane_timer_colour_and_actors", test_plane_timer_colour_and_actors },
#if defined(_M_IX86)
    { "asm_fast_trig", test_asm_fast_trig },
    { "asm_dr_matrix_rotations", test_asm_dr_matrix_rotations },
#endif
};

int main(int argc, char** argv) {
    size_t i;
    int ran = 0;
    int total_failed = 0;

    BrV1dbBeginWrapper_Float();
    CreateStainlessClasses();
    for (i = 0; i < sizeof(g_tests) / sizeof(g_tests[0]); i++) {
        if (argc > 1 && strstr(g_tests[i].name, argv[1]) == NULL) {
            continue;
        }
        g_test = g_tests[i].name;
        g_failed = 0;
        g_tests[i].fn();
        printf("%s %s\n", g_failed ? "FAIL" : "ok  ", g_test);
        total_failed |= g_failed;
        ran++;
    }
    printf("%d test(s), %s\n", ran, total_failed ? "FAILED" : "all passed");
    return total_failed;
}
