/* Math, trigonometry, and utility subsystem unit tests (c2_common).
 * Runs without game data, window, or renderer.
 */
#include "carpocalypse2_types.h"
#include "drmem.h"
#include "globvars.h"
#include "globvrpb.h"
#include "loading.h"
#include "mainloop.h"
#include "oppoproc.h"
#include "trig.h"
#include "utility.h"
#include "world.h"
#include "world2.h"

#include <brender/brender.h>

#include <float.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int gCurrent_dropped_actor_index;
extern tU32 gLost_time;

/* BRender math leaves tested here whose prototypes are in internal core/math headers. */
extern br_quat* C2_HOOK_CDECL BrEulerToQuat(br_quat* q, const br_euler* euler);
extern br_quat* C2_HOOK_CDECL BrQuatNormalise(br_quat* q, const br_quat* qq);
extern br_matrix34* C2_HOOK_CDECL BrQuatToMatrix34(br_matrix34* mat, const br_quat* q);
extern br_int_32 C2_HOOK_CDECL BrPlaneEquation(br_vector4* eqn, const br_vector3* v0, const br_vector3* v1, const br_vector3* v2);
#undef BrVector3Normalise
extern void C2_HOOK_CDECL BrVector3Normalise(br_vector3* v1, const br_vector3* v2);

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

/* ---- utility.c leaf functions that are C2_NAKED (C body checked against the original asm by reading
 * and, on x86 MSVC with CARMA2_HW.EXE, by asm_utility_leaves.c) ---- */

/* Reference for the original's 16-bit quantisation: clamp, subtract min, scale, +0.5, truncate, all in
 * double like the x87 stack. pScale == 0 selects the (v - min) * 65535 / (max - min) form used by
 * DRScalarToU16; otherwise the precomputed multiplier form used by CompressMatrix34. */
static tU16 ReferenceQuantise(float pValue, float pMin, float pMax, float pScale) {
    double v = pValue;

    if (v < (double)pMin) {
        v = pMin;
    } else if (v > (double)pMax) {
        v = pMax;
    }
    if (pScale == 0.f) {
        return (tU16)(int)((v - (double)pMin) * 65535.0 / ((double)pMax - (double)pMin) + 0.5);
    }
    return (tU16)(int)((v - (double)pMin) * (double)pScale + 0.5);
}

static float FloatFromBits(tU32 pBits) {
    float f;

    memcpy(&f, &pBits, sizeof(f));
    return f;
}

/* Invariant: DRScalarToU16 maps [min, max] onto [0, 65535], clamps outside it, and rounds exactly like
 * the original's double-precision x87 sequence (a float-precision port was one LSB off for ~0.15% of
 * inputs). */
static void test_dr_scalar_to_u16(void) {
    int i;
    int mismatches = 0;

    ExpectInt("min", DRScalarToU16(-1.f, -1.f, 1.f), 0);
    ExpectInt("max", DRScalarToU16(1.f, -1.f, 1.f), 65535);
    ExpectInt("mid", DRScalarToU16(0.f, -1.f, 1.f), 32768);
    ExpectInt("below min clamps", DRScalarToU16(-9.f, -1.f, 1.f), 0);
    ExpectInt("above max clamps", DRScalarToU16(9.f, -1.f, 1.f), 65535);
    ExpectInt("offset range", DRScalarToU16(150.f, 100.f, 200.f), 32768);

    srand(4242);
    for (i = 0; i < 200000; i++) {
        float v = ((float)(rand() % 200001) / 100000.f - 1.f) * 2.5f;

        if (DRScalarToU16(v, -2.5f, 2.5f) != ReferenceQuantise(v, -2.5f, 2.5f, 0.f)) {
            mismatches++;
        }
    }
    ExpectInt("matches x87-precision reference", mismatches, 0);
}

/* Invariant: CompressMatrix34 quantises the two rotation rows over [-1.1, 1.1] and the position over
 * [-300, 300] with the original's precomputed scale factors (0x46e8b946, 0x42da7333), flags positions at or
 * above 500 as inactive (and subtracts 1000 first), and ExpandMatrix34 inverts it to within a quantisation
 * step. */
static void test_compress_expand_matrix34(void) {
    const float rot_scale = FloatFromBits(0x46e8b946u);
    const float pos_scale = FloatFromBits(0x42da7333u);
    br_matrix34 m;
    br_matrix34 back;
    tCompressed_matrix3 c;
    int inactive;
    int i;
    int mismatches = 0;

    memset(&m, 0, sizeof(m));
    m.m[0][0] = 1.f;
    m.m[1][2] = 1.f;
    m.m[2][1] = -1.f;
    m.m[3][0] = 12.5f;
    m.m[3][1] = -250.25f;
    m.m[3][2] = 299.f;

    CompressMatrix34(&c, &inactive, &m);
    ExpectInt("active", inactive, 0);
    ExpectInt("m0.x", c.m0.v[0], ReferenceQuantise(1.f, -1.1f, 1.1f, rot_scale));
    ExpectInt("m1.z", c.m1.v[2], ReferenceQuantise(1.f, -1.1f, 1.1f, rot_scale));
    ExpectInt("p.y", c.p.v[1], ReferenceQuantise(-250.25f, -300.f, 300.f, pos_scale));

    ExpandMatrix34(&back, &c, inactive);
    for (i = 0; i < 12; i++) {
        ExpectNear("round trip", ((float*)back.m)[i], ((float*)m.m)[i], 0.02);
    }

    srand(77);
    for (i = 0; i < 100000; i++) {
        br_matrix34 r;
        tCompressed_matrix3 rc;
        int k;
        int dummy;

        memset(&r, 0, sizeof(r));
        for (k = 0; k < 3; k++) {
            r.m[0][k] = ((float)(rand() % 2001) / 1000.f - 1.f) * 1.1f;
            r.m[1][k] = ((float)(rand() % 2001) / 1000.f - 1.f) * 1.1f;
            r.m[3][k] = ((float)(rand() % 60001) / 100.f - 300.f);
        }
        CompressMatrix34(&rc, &dummy, &r);
        for (k = 0; k < 3; k++) {
            mismatches += rc.m0.v[k] != ReferenceQuantise(r.m[0][k], -1.1f, 1.1f, rot_scale);
            mismatches += rc.m1.v[k] != ReferenceQuantise(r.m[1][k], -1.1f, 1.1f, rot_scale);
            mismatches += rc.p.v[k] != ReferenceQuantise(r.m[3][k], -300.f, 300.f, pos_scale);
        }
    }
    ExpectInt("random matrices match original scale factors", mismatches, 0);

    m.m[3][0] = 1100.f;
    m.m[3][1] = 1000.f;
    m.m[3][2] = 500.f;
    CompressMatrix34(&c, &inactive, &m);
    ExpectInt("inactive flag", inactive, 1);
    ExpectInt("inactive p.x (100 -> offset)", c.p.v[0], ReferenceQuantise(100.f, -300.f, 300.f, pos_scale));
    ExpectInt("inactive p.z (-500 clamps)", c.p.v[2], 0);
    ExpandMatrix34(&back, &c, inactive);
    ExpectNear("inactive expand x", back.m[3][0], 1100.f, 0.02);
    ExpectNear("inactive expand y", back.m[3][1], 1000.f, 0.02);
}

/* Invariant: DRPlaneEquation stores the normal and the (positive, non-negated) dot product of the point and
 * the normal; DistanceFromFace/ND compute n.p - d with the face's own normal/d. */
static void test_plane_and_face_distance(void) {
    br_vector4 plane;
    br_vector3 n = { { 0.f, 0.6f, 0.8f } };
    br_vector3 p = { { 3.f, 2.f, 1.f } };
    tFace_ref face;

    DRPlaneEquation(&plane, &n, &p);
    ExpectNear("plane.x", plane.v[0], 0.0, 1e-6);
    ExpectNear("plane.y", plane.v[1], 0.6, 1e-6);
    ExpectNear("plane.z", plane.v[2], 0.8, 1e-6);
    ExpectNear("plane.d = p.n", plane.v[3], 2.0, 1e-6);

    ExpectNear("DistanceFromFaceND", DistanceFromFaceND(&p, &n, 0.5f), 1.5, 1e-6);

    memset(&face, 0, sizeof(face));
    face.normal = n;
    face.d = 0.5f;
    ExpectNear("DistanceFromFace", DistanceFromFace(&p, &face), 1.5, 1e-6);
}

/* Invariant: GetTotalTime returns the replay clock in replay mode, tick+period in a network game, and
 * tick+period-lost otherwise. */
static void test_get_total_time(void) {
    int saved_replay = gAction_replay_mode;
    tNet_mode saved_net = gNet_mode;
    tU32 saved_replay_time = gLast_replay_frame_time;
    tU32 saved_tick = gLast_tick_count;
    tU32 saved_period = gFrame_period;
    tU32 saved_lost = gLost_time;

    gLast_replay_frame_time = 777;
    gLast_tick_count = 1000;
    gFrame_period = 40;
    gLost_time = 300;

    gAction_replay_mode = 0;
    gNet_mode = eNet_mode_none;
    ExpectInt("single player", (int)GetTotalTime(), 740);
    gNet_mode = eNet_mode_host;
    ExpectInt("network ignores lost time", (int)GetTotalTime(), 1040);
    gAction_replay_mode = 1;
    ExpectInt("replay wins over network", (int)GetTotalTime(), 777);

    gAction_replay_mode = saved_replay;
    gNet_mode = saved_net;
    gLast_replay_frame_time = saved_replay_time;
    gLast_tick_count = saved_tick;
    gFrame_period = saved_period;
    gLost_time = saved_lost;
}

/* Invariant: FindExceptionInList walks the list and matches texture_name case-insensitively, returning
 * the first matching node or NULL. */
static void test_find_exception_in_list(void) {
    tMaterial_exception c = { NULL, "Cobble.PIX", 3 };
    tMaterial_exception b = { &c, "grass.pix", 2 };
    tMaterial_exception a = { &b, "ROAD.pix", 1 };

    ExpectTrue("first, other case", FindExceptionInList("road.PIX", &a) == &a);
    ExpectTrue("middle", FindExceptionInList("GRASS.PIX", &a) == &b);
    ExpectTrue("last", FindExceptionInList("cobble.pix", &a) == &c);
    ExpectTrue("prefix is not a match", FindExceptionInList("cobble", &a) == NULL);
    ExpectTrue("longer is not a match", FindExceptionInList("cobble.pix2", &a) == NULL);
    ExpectTrue("empty list", FindExceptionInList("road.pix", NULL) == NULL);
}

/* Invariant: MungeCommas inserts the locale separator (gMisc_strings[294][0]) every three digits counted
 * from the right of the "%i" text. The original does not treat '-' specially, so the sign counts as a
 * digit (a quirk the port must keep). */
static void test_munge_commas(void) {
    char* saved = gMisc_strings[294];

    gMisc_strings[294] = (char*)",";
    ExpectStr("0", MungeCommas(0), "0");
    ExpectStr("999", MungeCommas(999), "999");
    ExpectStr("1000", MungeCommas(1000), "1,000");
    ExpectStr("1234567", MungeCommas(1234567), "1,234,567");
    ExpectStr("100000", MungeCommas(100000), "100,000");
    ExpectStr("-1234 (sign counts as a digit)", MungeCommas(-1234), "-1,234");
    ExpectStr("-123456 (quirk: comma after the sign)", MungeCommas(-123456), "-,123,456");
    gMisc_strings[294] = (char*)".";
    ExpectStr("other separator", MungeCommas(12345), "12.345");
    gMisc_strings[294] = saved;
}

/* Invariant: MungeMetaCharacters replaces each "@<meta>" with the replacement text, shifting the tail;
 * after a replacement the scan skips one extra character (original quirk). */
static void test_munge_meta_characters(void) {
    char text[64];

    strcpy(text, "Hello @n, bye");
    MungeMetaCharacters(text, 'n', "World");
    ExpectStr("longer replacement", text, "Hello World, bye");

    strcpy(text, "a@xb");
    MungeMetaCharacters(text, 'x', "");
    ExpectStr("empty replacement", text, "ab");

    strcpy(text, "@a and @a");
    MungeMetaCharacters(text, 'a', "Q");
    ExpectStr("two occurrences", text, "Q and Q");

    strcpy(text, "x@b@c");
    MungeMetaCharacters(text, 'q', "ZZ");
    ExpectStr("other meta untouched", text, "x@b@c");

    strcpy(text, "Score @s!");
    MungeMetaCharactersNum(text, 's', -4217);
    ExpectStr("number", text, "Score -4217!");

    strcpy(text, "Key @k.");
    MungeMetaCharactersChar(text, 'k', 'Z');
    ExpectStr("char", text, "Key Z.");
}

/* Invariant: Colour24BitTo16Bit packs 0x00RRGGBB into the back buffer's 565 or 555 layout. */
static void test_colour_24_to_16(void) {
    br_pixelmap fake;
    br_pixelmap* saved = gBack_screen;

    memset(&fake, 0, sizeof(fake));
    gBack_screen = &fake;

    fake.type = BR_PMT_RGB_565;
    ExpectInt("565 white", Colour24BitTo16Bit(0xffffff), 0xffff);
    ExpectInt("565 red", Colour24BitTo16Bit(0xff0000), 0xf800);
    ExpectInt("565 green", Colour24BitTo16Bit(0x00ff00), 0x07e0);
    ExpectInt("565 blue", Colour24BitTo16Bit(0x0000ff), 0x001f);
    ExpectInt("565 mixed", Colour24BitTo16Bit(0x80c040), 0x8608);

    fake.type = BR_PMT_RGB_555;
    ExpectInt("555 white", Colour24BitTo16Bit(0xffffff), 0x7fff);
    ExpectInt("555 red", Colour24BitTo16Bit(0xff0000), 0x7c00);
    ExpectInt("555 green", Colour24BitTo16Bit(0x00ff00), 0x03e0);
    ExpectInt("555 blue", Colour24BitTo16Bit(0x0000ff), 0x001f);
    ExpectInt("555 mixed", Colour24BitTo16Bit(0x80c040), 0x4308);

    gBack_screen = saved;
}

#if defined(_M_IX86) && defined(C2_HAVE_ASM_UTILITY_LEAVES)
/* ---- C-vs-asm bench for the utility.c leaves (asm_utility_leaves.c from regen_asm_utility_leaves.sh) ----
 * NOT RUN in CI: needs an x86 MSVC build and the original CARMA2_HW.EXE to generate asm_utility_leaves.c. The portable
 * companion tests above run everywhere. Not benched: MungeCommas (its asm uses raw exe data addresses for the
 * result buffer and the "%i" format; covered by test_munge_commas only). */
extern int CALL_ASM_DRScalarToU16(int pUnused1, int pUnused2, float pValue, float pMin, float pMax);
extern void CALL_ASM_CompressMatrix34(tCompressed_matrix3* pDest, int* pInactive, const br_matrix34* pMatrix);
extern void CALL_ASM_ExpandMatrix34(br_matrix34* pMatrix, const tCompressed_matrix3* pCompressed, int pInactive);
extern void CALL_ASM_DRPlaneEquation(br_vector4* pDst, const br_vector3* pN, const br_vector3* pP);
extern float CALL_ASM_DistanceFromFace(const br_vector3* pP, const tFace_ref* pFace);
extern float CALL_ASM_DistanceFromFaceND(const br_vector3* pP, const br_vector3* pN, float pF);
extern tU32 CALL_ASM_GetTotalTime(void);
extern tMaterial_exception* CALL_ASM_FindExceptionInList(const char* pIdentifier, tMaterial_exception* pList);
extern void CALL_ASM_MungeMetaCharacters(char* pText, char pMeta, const char* pRepl);
extern tU16 CALL_ASM_Colour24BitTo16Bit(br_colour pColour, int pUnused);

/* Float words equal exactly, or within 1e-5 absolute + 1e-4 relative (the original keeps intermediates on
 * the x87 stack). */
static int FloatClose(float pGot, float pWant) {
    return fabs((double)pGot - (double)pWant) <= 1e-5 + 1e-4 * fabs((double)pWant);
}

/* Invariant: every benched utility.c leaf produces the original's result for random valid inputs: integer
 * results (quantisation, flags, colours, strings, list nodes, time) identically, float results within x87
 * noise. */
static void test_asm_utility_leaves(void) {
    int i;
    int k;
    br_pixelmap fake;
    br_pixelmap* saved_screen = gBack_screen;
    int saved_replay = gAction_replay_mode;
    tNet_mode saved_net = gNet_mode;

    memset(&fake, 0, sizeof(fake));
    srand(2024);

    for (i = 0; i < 200000; i++) {
        float v = ((float)(rand() % 300001) / 100000.f - 1.5f) * 2.5f;
        ExpectInt("DRScalarToU16", DRScalarToU16(v, -2.5f, 2.5f), CALL_ASM_DRScalarToU16(0, 0, v, -2.5f, 2.5f) & 0xffff);
    }

    for (i = 0; i < 20000; i++) {
        br_matrix34 m;
        br_matrix34 back_c;
        br_matrix34 back_asm;
        tCompressed_matrix3 c_c;
        tCompressed_matrix3 c_asm;
        int inactive_c = -1;
        int inactive_asm = -2;

        for (k = 0; k < 12; k++) {
            ((float*)m.m)[k] = ((float)(rand() % 20001) / 10000.f - 1.f) * 1.1f;
        }
        for (k = 0; k < 3; k++) {
            m.m[3][k] = (float)(rand() % 140000) / 100.f - 300.f + ((rand() % 4 == 0) ? 1000.f : 0.f);
        }
        m.m[3][0] = (rand() % 4 == 0) ? 500.f + (float)(rand() % 300) : m.m[3][0];
        CompressMatrix34(&c_c, &inactive_c, &m);
        CALL_ASM_CompressMatrix34(&c_asm, &inactive_asm, &m);
        ExpectInt("CompressMatrix34 inactive", inactive_c, inactive_asm);
        ExpectTrue("CompressMatrix34 words", memcmp(&c_c, &c_asm, sizeof(c_c)) == 0);

        ExpandMatrix34(&back_c, &c_c, inactive_c);
        CALL_ASM_ExpandMatrix34(&back_asm, &c_c, inactive_c);
        for (k = 0; k < 12; k++) {
            ExpectTrue("ExpandMatrix34", FloatClose(((float*)back_c.m)[k], ((float*)back_asm.m)[k]));
        }
    }

    for (i = 0; i < 20000; i++) {
        br_vector3 n;
        br_vector3 p;
        br_vector4 plane_c;
        br_vector4 plane_asm;
        tFace_ref face;
        float d = (float)(rand() % 2001) / 100.f - 10.f;

        for (k = 0; k < 3; k++) {
            n.v[k] = (float)(rand() % 2001) / 1000.f - 1.f;
            p.v[k] = (float)(rand() % 20001) / 100.f - 100.f;
        }
        DRPlaneEquation(&plane_c, &n, &p);
        CALL_ASM_DRPlaneEquation(&plane_asm, &n, &p);
        for (k = 0; k < 4; k++) {
            ExpectTrue("DRPlaneEquation", FloatClose(plane_c.v[k], plane_asm.v[k]));
        }
        memset(&face, 0, sizeof(face));
        face.normal = n;
        face.d = d;
        ExpectTrue("DistanceFromFace", FloatClose(DistanceFromFace(&p, &face), CALL_ASM_DistanceFromFace(&p, &face)));
        ExpectTrue("DistanceFromFaceND", FloatClose(DistanceFromFaceND(&p, &n, d), CALL_ASM_DistanceFromFaceND(&p, &n, d)));
    }

    for (i = 0; i < 8; i++) {
        gAction_replay_mode = i & 1;
        gNet_mode = (i & 2) ? eNet_mode_host : eNet_mode_none;
        gLast_replay_frame_time = 1000 + i;
        gLast_tick_count = 5000 + i * 3;
        gFrame_period = 33 + i;
        gLost_time = 17 * i;
        ExpectInt("GetTotalTime", (int)GetTotalTime(), (int)CALL_ASM_GetTotalTime());
    }
    gAction_replay_mode = saved_replay;
    gNet_mode = saved_net;

    {
        static const char* names[] = { "ROAD.pix", "Grass.PIX", "cobble.pix", "x" };
        static const char* queries[] = { "road.pix", "GRASS.pix", "COBBLE.PIX", "cobble", "x", "xx", "", "road.pixx" };
        tMaterial_exception list[4];

        for (k = 0; k < 4; k++) {
            list[k].next = (k < 3) ? &list[k + 1] : NULL;
            list[k].texture_name = (char*)names[k];
            list[k].flags = k;
        }
        for (k = 0; k < (int)(sizeof(queries) / sizeof(queries[0])); k++) {
            ExpectTrue("FindExceptionInList", FindExceptionInList(queries[k], list) == CALL_ASM_FindExceptionInList(queries[k], list));
        }
        ExpectTrue("FindExceptionInList NULL", FindExceptionInList("x", NULL) == CALL_ASM_FindExceptionInList("x", NULL));
    }

    {
        static const struct { const char* text; char meta; const char* repl; } cases[] = {
            { "Hello @n, bye", 'n', "World" },
            { "a@xb", 'x', "" },
            { "@a and @a", 'a', "Q" },
            { "x@b@c", 'q', "ZZ" },
            { "@@a@a@a", 'a', "123456" },
            { "no meta here", 'a', "long replacement" },
            { "tail@", 'a', "ZZ" },
        };
        char buf_c[96];
        char buf_asm[96];

        for (k = 0; k < (int)(sizeof(cases) / sizeof(cases[0])); k++) {
            memset(buf_c, 0x55, sizeof(buf_c));
            memset(buf_asm, 0x55, sizeof(buf_asm));
            strcpy(buf_c, cases[k].text);
            strcpy(buf_asm, cases[k].text);
            MungeMetaCharacters(buf_c, cases[k].meta, cases[k].repl);
            CALL_ASM_MungeMetaCharacters(buf_asm, cases[k].meta, cases[k].repl);
            ExpectTrue("MungeMetaCharacters", memcmp(buf_c, buf_asm, sizeof(buf_c)) == 0);
        }
    }

    gBack_screen = &fake;
    for (k = 0; k < 2; k++) {
        fake.type = k ? BR_PMT_RGB_555 : BR_PMT_RGB_565;
        for (i = 0; i < 20000; i++) {
            br_colour c = (br_colour)(((unsigned)rand() << 8) ^ (unsigned)rand()) & 0xffffff;

            ExpectInt("Colour24BitTo16Bit", Colour24BitTo16Bit(c), CALL_ASM_Colour24BitTo16Bit(c, 0) & 0xffff);
        }
    }
    gBack_screen = saved_screen;
}
#endif

/* ---- world.c / world2.c / loading.c: enum callbacks and net-message layouts ---- */

/* The world/loading enum callbacks are br_actor_enum_cbfn (intptr_t return, void* user data), so
 * DRActorEnumRecurse never reads garbage upper bits of the return register and the user data can
 * carry a full 64-bit pointer. Assigning them to the typedef also fails to compile cleanly if a
 * callback drifts back to an int return or a typed second parameter. */
static void test_world_enum_callbacks(void) {
    br_actor_enum_cbfn* attach_groove_cb = AttachGroovidelic;
    br_actor_enum_cbfn* attach_crush_cb = ActorModelAttachCrushData;
    br_actor_enum_cbfn* linky_cb = LinkyCallback;
    br_actor_enum_cbfn* move_cb = MoveModelVertices;
    br_actor* actor;
    br_model* model;
    br_model* drone_models[2];
    br_vector3 offset = { { 1.f, -2.f, 0.5f } };
    tUser_crush_data user;
    tLinkyCallback_context ctx;
    tBrender_storage saved_storage;
    br_vector3 before;

    ExpectTrue("AttachGroovidelic is an enum callback", attach_groove_cb != NULL);

    /* MoveModelVertices: the offset reaches the callback through the void* user data. */
    actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    model = BrModelAllocate("move", 2, 1);
    model->vertices[0].p.v[0] = 10.f;
    model->vertices[0].p.v[1] = 10.f;
    model->vertices[0].p.v[2] = 10.f;
    model->vertices[1].p.v[0] = 0.f;
    model->vertices[1].p.v[1] = 0.f;
    model->vertices[1].p.v[2] = 0.f;
    actor->model = model;
    ExpectTrue("MoveModelVertices returns 0 (continue)", move_cb(actor, &offset) == 0);
    ExpectNear("vertex 0 x moved", model->vertices[0].p.v[0], 11.0, 1e-6);
    ExpectNear("vertex 0 y moved", model->vertices[0].p.v[1], 8.0, 1e-6);
    ExpectNear("vertex 1 z moved", model->vertices[1].p.v[2], 0.5, 1e-6);
    actor->model = NULL;
    before = offset;
    ExpectTrue("MoveModelVertices without a model continues", move_cb(actor, &offset) == 0);
    ExpectNear("offset untouched", offset.v[0], before.v[0], 0.0);

    /* ActorModelAttachCrushData: only model actors without crush data/groove get a default entry. */
    memset(&user, 0, sizeof(user));
    actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    actor->identifier = BrResStrDup(actor, "BODY");
    actor->user = &user;
    ExpectTrue("ActorModelAttachCrushData continues", attach_crush_cb(actor, NULL) == 0);
    ExpectTrue("crush data attached", user.crush_data != NULL);
    if (user.crush_data != NULL) {
        ExpectInt("default crush id", user.crush_data->id, 0xe9);
        ExpectStr("crush actor name", user.crush_data->actor_name, "BODY");
        ExpectNear("default softness", user.crush_data->softness_factor, 1.0, 1e-6);
    }
    actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    ExpectTrue("non-model actors are skipped", attach_crush_cb(actor, NULL) == 0);

    /* LinkyCallback: the drone model range travels in the void* context; matching models are swapped in. */
    saved_storage = gDroneStorage;
    drone_models[0] = BrModelAllocate("other", 1, 1);
    drone_models[0]->identifier = BrResStrDup(drone_models[0], "OTHER");
    drone_models[1] = BrModelAllocate("hull", 1, 1);
    drone_models[1]->identifier = BrResStrDup(drone_models[1], "HULL");
    gDroneStorage.models = drone_models;
    ctx.drone = NULL;
    ctx.model_start = 0;
    ctx.model_end = 2;
    actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    actor->model = BrModelAllocate("hull", 1, 1);
    actor->model->identifier = BrResStrDup(actor->model, "hull");
    ExpectTrue("LinkyCallback continues", linky_cb(actor, &ctx) == 0);
    ExpectTrue("LinkyCallback relinks to the drone's model", actor->model == drone_models[1]);
    gDroneStorage = saved_storage;
}

/* The spawned-actor renumbering passes the actor number through the callback's void* argument,
 * so it must survive a pointer-sized round trip and be read back as a plain int. */
static void test_rename_special_actor_number(void) {
    br_actor_enum_cbfn* rename_cb = RenameSpecialActor;
    br_actor* actor;
    int saved_index = gCurrent_dropped_actor_index;

    actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    actor->identifier = BrResStrDup(actor, "AB.ACT");
    gCurrent_dropped_actor_index = -1;
    ExpectTrue("RenameSpecialActor continues", rename_cb(actor, (void*)(intptr_t)42) == 0);
    ExpectStr("number embedded in the identifier", actor->identifier, "AB000042.ACT");

    gCurrent_dropped_actor_index = saved_index;
}

/* FUN_00448480 (a tPMFMCB) must read the face material through br_face (stride 0x28 on x86,
 * wider on 64-bit), not through raw x86 offsets: an upward-facing textured face gets a cloned
 * "<name>.road" material without a colour map; others get none. */
static void test_road_material_callback(void) {
    br_pixelmap fake_texture;
    br_model* model;
    br_material* textured;
    br_material* road;

    memset(&fake_texture, 0, sizeof(fake_texture));
    textured = BrMaterialAllocate("roadsrf");
    textured->identifier = BrResStrDup(textured, "roadsrf");
    textured->colour_map = &fake_texture;
    model = BrModelAllocate("road", 3, 2);
    model->vertices[0].p.v[0] = 0.f;
    model->vertices[0].p.v[1] = 0.f;
    model->vertices[0].p.v[2] = 0.f;
    model->vertices[1].p.v[0] = 1.f;
    model->vertices[1].p.v[1] = 0.f;
    model->vertices[1].p.v[2] = 0.f;
    model->vertices[2].p.v[0] = 0.f;
    model->vertices[2].p.v[1] = 0.f;
    model->vertices[2].p.v[2] = 1.f;
    /* Face 0 winds so its edge cross product points straight up; face 1 is the reverse (points down). */
    model->faces[0].vertices[0] = 0;
    model->faces[0].vertices[1] = 2;
    model->faces[0].vertices[2] = 1;
    model->faces[0].material = textured;
    model->faces[1] = model->faces[0];
    model->faces[1].vertices[1] = 1;
    model->faces[1].vertices[2] = 2;

    ExpectTrue("downward face is not a road", FUN_00448480(model, 1) == NULL);
    road = FUN_00448480(model, 0);
    ExpectTrue("upward textured face gets a road material", road != NULL);
    if (road != NULL) {
        ExpectStr("road material name", road->identifier, "roadsrf.road");
        ExpectTrue("road material is untextured", road->colour_map == NULL);
        ExpectTrue("source material keeps its texture", textured->colour_map == &fake_texture);
        ExpectTrue("second request reuses the registered material", FUN_00448480(model, 0) == road);
    }
    textured->colour_map = NULL;
    ExpectTrue("an untextured face needs no road material", FUN_00448480(model, 0) == NULL);
}

/* Network chunk layouts that structur.c, controls.c and world.c now address through named
 * fields instead of x86 message offsets. None of these structs hold pointers, so the offsets are
 * the same on 32- and 64-bit. */
static void test_net_message_chunk_offsets(void) {
    ExpectInt("tNet_message header size", (int)sizeof(tNet_message_header), 0x18);
    ExpectInt("message contents start (x86 message+0x18)", (int)offsetof(tNet_message, contents), 0x18);
    ExpectInt("guaranteed body start", (int)offsetof(tNet_message, guaranteed), 0x18);
    ExpectInt("powerup.player_id (message+0x1c)",
        (int)(offsetof(tNet_message, contents) + offsetof(tNet_message_chunk_powerup, player_id)), 0x1c);
    ExpectInt("powerup.powerup_index (message+0x20)",
        (int)(offsetof(tNet_message, contents) + offsetof(tNet_message_chunk_powerup, powerup_index)), 0x20);
    ExpectInt("powerup.field_0x10 (message+0x28)",
        (int)(offsetof(tNet_message, contents) + offsetof(tNet_message_chunk_powerup, field_0x10)), 0x28);
    ExpectInt("view_car.player (message+0x1c)",
        (int)(offsetof(tNet_message, contents) + offsetof(tNet_message_chunk_view_car, player)), 0x1c);
    ExpectInt("tStored_smash is a whole smash chunk", (int)sizeof(tStored_smash), 0x38);
    ExpectInt("tStored_smash.field_0x34 (message+0x4c)",
        (int)(offsetof(tNet_message, guaranteed) + offsetof(tStored_smash, field_0x34)), 0x4c);
}

/* ---- oppoproc.c navigation arithmetic and utility.c DRMatrix34TApplyP ----
 * These replaced x87 inline asm (fld / fop / fstp under the game's PC53
 * precision) with portable C. The x87 results for these inputs are known, so
 * the C must reproduce them on every host. */

static void ExpectBits64(const char* what, double got, uint64_t want) {
    uint64_t bits;

    memcpy(&bits, &got, sizeof(bits));
    if (bits != want) {
        printf("FAIL %s: %s: got %.17g (0x%016llx), want 0x%016llx\n", g_test, what, got,
            (unsigned long long)bits, (unsigned long long)want);
        g_failed = 1;
    }
}

/* Invariant: each helper is one correctly rounded IEEE double operation (what
 * PC53 x87 gave), floats widen exactly before subtracting, denormal results
 * are kept, and IEEE special values come out as on x87. */
static void test_navigation_arithmetic(void) {
    volatile double zero = 0.0;
    float one = 1.f;
    float tiny = (float)ldexp(1.0, -30);
    float big = 16777216.f;
    float half = 0.5f;

    ExpectBits64("FloatDifference(1, 2^-30) is not rounded to float", NavigationFloatDifference(&one, &tiny), 0x3fefffffff800000ull);
    ExpectNear("FloatDifference(2^24, 0.5)", NavigationFloatDifference(&big, &half), 16777215.5, 0.0);
    ExpectBits64("Add(0.1, 0.2)", NavigationAdd(0.1, 0.2), 0x3fd3333333333334ull);
    ExpectBits64("Subtract(0.3, 0.1)", NavigationSubtract(0.3, 0.1), 0x3fc9999999999999ull);
    ExpectBits64("Multiply(0.1, 3)", NavigationMultiply(0.1, 3.0), 0x3fd3333333333334ull);
    ExpectBits64("Divide(1, 3)", NavigationDivide(1.0, 3.0), 0x3fd5555555555555ull);
    ExpectBits64("Sqrt(2)", NavigationSqrt(2.0), 0x3ff6a09e667f3bcdull);
    ExpectBits64("Sqrt(-0) keeps the sign", NavigationSqrt(-0.0), 0x8000000000000000ull);
    ExpectTrue("Sqrt(-1) is NaN", NavigationSqrt(-1.0) != NavigationSqrt(-1.0));
    ExpectTrue("Divide(1, 0) is +inf", NavigationDivide(1.0, zero) > DBL_MAX);
    ExpectTrue("Divide(-1, 0) is -inf", NavigationDivide(-1.0, zero) < -DBL_MAX);
    ExpectTrue("Divide(0, 0) is NaN", NavigationDivide(zero, zero) != NavigationDivide(zero, zero));
    ExpectTrue("Multiply keeps a denormal result", NavigationMultiply(DBL_MIN, 0.5) == DBL_MIN / 2 && DBL_MIN / 2 > 0.0);
    ExpectTrue("ScalarRound(0.1) is 0.1f", NavigationScalarRound(0.1) == 0.1f);
#if defined(FLT_EVAL_METHOD) && FLT_EVAL_METHOD == 0
    /* 1 + 2^-53 + 2^-78 rounds up once at 53 bits (PC53). A 64-bit x87
     * (Linux i386 PC64) would round twice and give 1.0; this host evaluates in
     * plain double, so it must match PC53. */
    ExpectBits64("Add rounds once at 53 bits", NavigationAdd(1.0, ldexp(1.0, -53) + ldexp(1.0, -78)), 0x3ff0000000000001ull);
#endif
}

/* Invariant: the comparisons reproduce the fcomp status-word tests (NaN is
 * "unordered": never greater, always less-or-unordered), and NavigationTruncate
 * returns the low dword of a 64-bit truncating fistp, which is 0 for NaN, the
 * infinities and |x| >= 2^63 (the x87 integer indefinite) on every host. */
static void test_navigation_compare_and_truncate(void) {
    volatile double zero = 0.0;
    double nan_value = zero / zero;
    double inf = 1.0 / zero;

    ExpectInt("OrderedGreater(2, 1)", NavigationOrderedGreater(2.0, 1.0), 1);
    ExpectInt("OrderedGreater(1, 1)", NavigationOrderedGreater(1.0, 1.0), 0);
    ExpectInt("OrderedGreater(1, 2)", NavigationOrderedGreater(1.0, 2.0), 0);
    ExpectInt("OrderedGreater(NaN, 1)", NavigationOrderedGreater(nan_value, 1.0), 0);
    ExpectInt("OrderedGreater(1, NaN)", NavigationOrderedGreater(1.0, nan_value), 0);
    ExpectInt("OrderedGreater(0, -0)", NavigationOrderedGreater(0.0, -0.0), 0);

    ExpectInt("LessOrUnordered(1, 2)", NavigationLessOrUnordered(1.0, 2.0), 1);
    ExpectInt("LessOrUnordered(1, 1)", NavigationLessOrUnordered(1.0, 1.0), 0);
    ExpectInt("LessOrUnordered(2, 1)", NavigationLessOrUnordered(2.0, 1.0), 0);
    ExpectInt("LessOrUnordered(NaN, 1)", NavigationLessOrUnordered(nan_value, 1.0), 1);
    ExpectInt("LessOrUnordered(1, NaN)", NavigationLessOrUnordered(1.0, nan_value), 1);
    ExpectInt("LessOrUnordered(-0, 0)", NavigationLessOrUnordered(-0.0, 0.0), 0);

    ExpectInt("Truncate(2.9)", NavigationTruncate(2.9), 2);
    ExpectInt("Truncate(-2.9)", NavigationTruncate(-2.9), -2);
    ExpectInt("Truncate(-0.5)", NavigationTruncate(-0.5), 0);
    ExpectInt("Truncate(2^31) wraps", NavigationTruncate(2147483648.0), INT_MIN);
    ExpectInt("Truncate(2^32 - 1) wraps", NavigationTruncate(4294967295.0), -1);
    ExpectInt("Truncate(2^40 + 5.75) keeps the low dword", NavigationTruncate(1099511627781.75), 5);
    ExpectInt("Truncate(2^63 - 1024) keeps the low dword", NavigationTruncate(9223372036854774784.0), -1024);
    ExpectInt("Truncate(2^63) is indefinite", NavigationTruncate(9223372036854775808.0), 0);
    ExpectInt("Truncate(-2^63)", NavigationTruncate(-9223372036854775808.0), 0);
    ExpectInt("Truncate(1e300) is indefinite", NavigationTruncate(1e300), 0);
    ExpectInt("Truncate(-1e300) is indefinite", NavigationTruncate(-1e300), 0);
    ExpectInt("Truncate(+inf) is indefinite", NavigationTruncate(inf), 0);
    ExpectInt("Truncate(-inf) is indefinite", NavigationTruncate(-inf), 0);
    ExpectInt("Truncate(NaN) is indefinite", NavigationTruncate(nan_value), 0);
}

static void SetMatrixRow(br_matrix34* pM, int pRow, float pX, float pY, float pZ) {
    pM->m[pRow][0] = pX;
    pM->m[pRow][1] = pY;
    pM->m[pRow][2] = pZ;
}

/* Invariant: DRMatrix34TApplyP computes R^T (p - T) with the original asm's
 * summation order (row 0: (y + z) + x, rows 1 and 2: (x + y) + z), and undoes
 * BrMatrix34ApplyP for an orthonormal matrix. */
static void test_dr_matrix34_t_apply_p(void) {
    br_matrix34 m;
    br_vector3 p;
    br_vector3 world;
    br_vector3 local;
    float c;
    float s;
    int a;

    BrMatrix34Identity(&m);
    SetMatrixRow(&m, 3, 1.f, 2.f, 3.f);
    BrVector3Set(&p, 5.f, 7.f, 11.f);
    DRMatrix34TApplyP(&local, &p, &m);
    ExpectTrue("identity rotation subtracts the translation", local.v[0] == 4.f && local.v[1] == 5.f && local.v[2] == 8.f);

    /* 90 degrees about Y, translated by (10, 0, 0). */
    SetMatrixRow(&m, 0, 0.f, 0.f, -1.f);
    SetMatrixRow(&m, 1, 0.f, 1.f, 0.f);
    SetMatrixRow(&m, 2, 1.f, 0.f, 0.f);
    SetMatrixRow(&m, 3, 10.f, 0.f, 0.f);
    BrVector3Set(&p, 10.f, 3.f, 5.f);
    DRMatrix34TApplyP(&local, &p, &m);
    ExpectTrue("rotated point", local.v[0] == -5.f && local.v[1] == 3.f && local.v[2] == 0.f);

    /* x + y cancels to 0 in double when x = 1 and y = 2^60, but y + z does not. */
    SetMatrixRow(&m, 0, 1.f, 1.f, 1.f);
    SetMatrixRow(&m, 1, 1.f, 1.f, 1.f);
    SetMatrixRow(&m, 2, 1.f, 1.f, 1.f);
    SetMatrixRow(&m, 3, 0.f, 0.f, 0.f);
    BrVector3Set(&p, 1.f, (float)ldexp(1.0, 60), -(float)ldexp(1.0, 60));
    DRMatrix34TApplyP(&local, &p, &m);
    ExpectTrue("row 0 sums (y + z) + x", local.v[0] == 1.f);
    ExpectTrue("row 1 sums (x + y) + z", local.v[1] == 0.f);
    ExpectTrue("row 2 sums (x + y) + z", local.v[2] == 0.f);

    for (a = 0; a < 360; a += 15) {
        c = (float)cos(a * 3.14159265358979 / 180.0);
        s = (float)sin(a * 3.14159265358979 / 180.0);
        SetMatrixRow(&m, 0, c, 0.f, -s);
        SetMatrixRow(&m, 1, 0.f, 1.f, 0.f);
        SetMatrixRow(&m, 2, s, 0.f, c);
        SetMatrixRow(&m, 3, -4.f, 2.5f, 7.f);
        BrVector3Set(&p, 1.5f, -2.f, 3.25f);
        BrMatrix34ApplyP(&world, &p, &m);
        DRMatrix34TApplyP(&local, &world, &m);
        ExpectNear("round trip x", local.v[0], p.v[0], 1e-5);
        ExpectNear("round trip y", local.v[1], p.v[1], 1e-5);
        ExpectNear("round trip z", local.v[2], p.v[2], 1e-5);
    }
}

/* ---- WS-P3-F Batch 1: BRender core math leaves ---- */

static void ExpectMatrix34Near(const char* what, const br_matrix34* got, const br_matrix34* want, double tol) {
    int r;
    int c;

    for (r = 0; r < 4; r++) {
        for (c = 0; c < 3; c++) {
            if (!(fabs((double)got->m[r][c] - (double)want->m[r][c]) <= tol)) {
                printf("FAIL %s: %s[%d][%d]: got %g, want %g\n", g_test, what, r, c, got->m[r][c], want->m[r][c]);
                g_failed = 1;
                return;
            }
        }
    }
}

/* Invariant: BrEulerToMatrix34 agrees with BrQuatToMatrix34(BrEulerToQuat) across all
 * 24 static/rotating Euler orders (regression for the static-order a/c swap bug),
 * and BrMatrix34ToEuler round-trips back to the same rotation matrix. */
static void test_br_euler_and_quat_consistency(void) {
    static const br_uint_8 kEulerOrders[24] = {
        0, 8, 4, 12, 1, 9, 5, 13, 2, 10, 6, 14,
        16, 24, 20, 28, 17, 25, 21, 29, 18, 26, 22, 30
    };
    static const br_angle kTestAngles[3][3] = {
        { 0x1234, 0x2345, 0x3456 },
        { 0xc000, 0x4000, 0x8000 }, /* +/-90 and 180 deg (gimbal lock) */
        { 0x0000, 0xe000, 0x5555 }
    };
    size_t oi;
    size_t ai;

    for (oi = 0; oi < sizeof(kEulerOrders) / sizeof(kEulerOrders[0]); oi++) {
        for (ai = 0; ai < sizeof(kTestAngles) / sizeof(kTestAngles[0]); ai++) {
            br_euler e;
            br_euler e_back;
            br_quat q;
            br_matrix34 m_euler;
            br_matrix34 m_quat;
            br_matrix34 m_back;

            e.a = kTestAngles[ai][0];
            e.b = kTestAngles[ai][1];
            e.c = kTestAngles[ai][2];
            e.order = kEulerOrders[oi];

            BrEulerToMatrix34(&m_euler, &e);
            BrEulerToQuat(&q, &e);
            BrQuatToMatrix34(&m_quat, &q);
            ExpectMatrix34Near("EulerToMatrix34 == QuatToMatrix34(EulerToQuat)", &m_euler, &m_quat, 1e-4);

            e_back.order = kEulerOrders[oi];
            BrMatrix34ToEuler(&e_back, &m_euler);
            BrEulerToMatrix34(&m_back, &e_back);
            ExpectMatrix34Near("Matrix34ToEuler round-trip", &m_back, &m_euler, 2e-3);
        }
    }
}

/* Invariant: BrQuatMul is associative and anti-commutative on basis vectors,
 * BrQuatNormalise yields unit length, BrQuatInvert conjugates (x,y,z), and
 * BrQuatToMatrix34 produces an orthonormal basis matching quaternion rotation. */
static void test_br_quat_ops(void) {
    br_quat q;
    br_quat qn;
    br_quat qi;
    br_quat prod;
    br_quat qi_unit = { 1.f, 0.f, 0.f, 0.f };
    br_quat qj_unit = { 0.f, 1.f, 0.f, 0.f };
    br_matrix34 m;
    br_vector3 p;
    br_vector3 out;
    double len_sq;

    /* i * j = k, j * i = -k */
    BrQuatMul(&prod, &qi_unit, &qj_unit);
    ExpectNear("i*j x", prod.x, 0.0, 1e-6);
    ExpectNear("i*j y", prod.y, 0.0, 1e-6);
    ExpectNear("i*j z", prod.z, 1.0, 1e-6);
    ExpectNear("i*j w", prod.w, 0.0, 1e-6);

    BrQuatMul(&prod, &qj_unit, &qi_unit);
    ExpectNear("j*i z", prod.z, -1.0, 1e-6);

    q.x = 2.f;
    q.y = -4.f;
    q.z = 4.f;
    q.w = 6.f;
    BrQuatNormalise(&qn, &q);
    len_sq = (double)qn.x * qn.x + (double)qn.y * qn.y + (double)qn.z * qn.z + (double)qn.w * qn.w;
    ExpectNear("normalised quat unit length", len_sq, 1.0, 1e-5);

    BrQuatInvert(&qi, &qn);
    ExpectNear("invert x", qi.x, -qn.x, 1e-6);
    ExpectNear("invert y", qi.y, -qn.y, 1e-6);
    ExpectNear("invert z", qi.z, -qn.z, 1e-6);
    ExpectNear("invert w", qi.w, qn.w, 1e-6);

    BrQuatMul(&prod, &qn, &qi);
    ExpectNear("q * inv(q) x", prod.x, 0.0, 1e-5);
    ExpectNear("q * inv(q) y", prod.y, 0.0, 1e-5);
    ExpectNear("q * inv(q) z", prod.z, 0.0, 1e-5);
    ExpectNear("q * inv(q) w", prod.w, 1.0, 1e-5);

    /* 90 deg rotation around Z: q = (0, 0, sin(45), cos(45)) */
    q.x = 0.f;
    q.y = 0.f;
    q.z = 0.70710678f;
    q.w = 0.70710678f;
    BrQuatToMatrix34(&m, &q);
    BrVector3Set(&p, 1.f, 0.f, 0.f);
    BrMatrix34ApplyP(&out, &p, &m);
    ExpectNear("quat90z rotated x", out.v[0], 0.0, 1e-5);
    ExpectNear("quat90z rotated y", out.v[1], 1.0, 1e-5);
    ExpectNear("quat90z rotated z", out.v[2], 0.0, 1e-5);
}

/* Invariant: BrPlaneEquation returns 0 and unit normal + signed distance for
 * non-degenerate triangles, and returns 1 with fallback (0, 0, 1, v0.z) for
 * degenerate/collinear triangles without dividing by zero. */
static void test_br_plane_equation(void) {
    br_vector4 eqn;
    br_vector3 v0;
    br_vector3 v1;
    br_vector3 v2;
    br_int_32 rc;

    BrVector3Set(&v0, 2.f, 3.f, 4.f);
    BrVector3Set(&v1, 5.f, 3.f, 4.f);
    BrVector3Set(&v2, 2.f, 7.f, 4.f);
    rc = BrPlaneEquation(&eqn, &v0, &v1, &v2);
    ExpectInt("valid horizontal plane returns 0", rc, 0);
    ExpectNear("valid plane nx", eqn.v[0], 0.0, 1e-6);
    ExpectNear("valid plane ny", eqn.v[1], 0.0, 1e-6);
    ExpectNear("valid plane nz", eqn.v[2], 1.0, 1e-6);
    ExpectNear("valid plane d", eqn.v[3], 4.0, 1e-6);

    BrVector3Set(&v0, 1.f, 0.f, 0.f);
    BrVector3Set(&v1, 0.f, 1.f, 0.f);
    BrVector3Set(&v2, 0.f, 0.f, 1.f);
    rc = BrPlaneEquation(&eqn, &v0, &v1, &v2);
    ExpectInt("tilted plane returns 0", rc, 0);
    ExpectNear("tilted plane nx", eqn.v[0], 1.0 / sqrt(3.0), 1e-5);
    ExpectNear("tilted plane ny", eqn.v[1], 1.0 / sqrt(3.0), 1e-5);
    ExpectNear("tilted plane nz", eqn.v[2], 1.0 / sqrt(3.0), 1e-5);
    ExpectNear("tilted plane d", eqn.v[3], 1.0 / sqrt(3.0), 1e-5);

    /* Collinear vertices -> degenerate: return 1, fallback normal (0, 0, 1). */
    BrVector3Set(&v0, 1.f, 2.f, 5.f);
    BrVector3Set(&v1, 2.f, 4.f, 5.f);
    BrVector3Set(&v2, 3.f, 6.f, 5.f);
    rc = BrPlaneEquation(&eqn, &v0, &v1, &v2);
    ExpectInt("collinear triangle returns 1", rc, 1);
    ExpectNear("degenerate fallback nx", eqn.v[0], 0.0, 1e-6);
    ExpectNear("degenerate fallback ny", eqn.v[1], 0.0, 1e-6);
    ExpectNear("degenerate fallback nz", eqn.v[2], 1.0, 1e-6);
    ExpectNear("degenerate fallback d", eqn.v[3], 5.0, 1e-6);

    /* Coincident vertices -> degenerate: return 1, finite output. */
    rc = BrPlaneEquation(&eqn, &v0, &v0, &v0);
    ExpectInt("coincident triangle returns 1", rc, 1);
    ExpectTrue("coincident plane output is finite", isfinite(eqn.v[0]) && isfinite(eqn.v[1]) && isfinite(eqn.v[2]) && isfinite(eqn.v[3]));
}

/* Invariant: BrMatrix34Mul composes affine transforms, BrMatrix34Inverse yields
 * A * A^-1 = I and returns 0 on singular matrices, BrMatrix34LPNormalise yields a
 * right-handed orthonormal basis preserving translation, and BrVector3Normalise
 * normalises non-zero vectors while falling back to (1,0,0) on zero vectors. */
static void test_br_matrix34_and_vector_leaves(void) {
    br_matrix34 a;
    br_matrix34 b;
    br_matrix34 c;
    br_matrix34 inv;
    br_matrix34 ident;
    br_vector3 v;
    br_vector3 out;
    br_scalar det;

    BrMatrix34Identity(&ident);

    /* Affine transform: scale + rotation + translation. */
    SetMatrixRow(&a, 0, 0.f, 2.f, 0.f);
    SetMatrixRow(&a, 1, -1.f, 0.f, 0.f);
    SetMatrixRow(&a, 2, 0.f, 0.f, 3.f);
    SetMatrixRow(&a, 3, 4.f, -2.f, 1.f);

    SetMatrixRow(&b, 0, 1.f, 0.f, 0.f);
    SetMatrixRow(&b, 1, 0.f, 1.f, 0.f);
    SetMatrixRow(&b, 2, 0.f, 0.f, 1.f);
    SetMatrixRow(&b, 3, 10.f, 20.f, 30.f);

    BrMatrix34Mul(&c, &a, &b);
    ExpectNear("Mul translation x", c.m[3][0], 14.0, 1e-5);
    ExpectNear("Mul translation y", c.m[3][1], 18.0, 1e-5);
    ExpectNear("Mul translation z", c.m[3][2], 31.0, 1e-5);

    det = BrMatrix34Inverse(&inv, &a);
    ExpectNear("Inverse det", det, 6.0, 1e-5);
    BrMatrix34Mul(&c, &a, &inv);
    ExpectMatrix34Near("A * inv(A) == I", &c, &ident, 1e-5);

    /* Singular matrix returns 0. */
    SetMatrixRow(&b, 0, 1.f, 2.f, 3.f);
    SetMatrixRow(&b, 1, 2.f, 4.f, 6.f);
    SetMatrixRow(&b, 2, 0.f, 0.f, 1.f);
    SetMatrixRow(&b, 3, 1.f, 1.f, 1.f);
    det = BrMatrix34Inverse(&inv, &b);
    ExpectNear("singular Inverse det == 0", det, 0.0, 1e-6);

    /* BrMatrix34LPNormalise orthonormalises skewed matrix in-place and keeps row 3. */
    SetMatrixRow(&a, 0, 2.f, 0.4f, 0.f);
    SetMatrixRow(&a, 1, 0.1f, 3.f, 0.2f);
    SetMatrixRow(&a, 2, 0.f, 0.f, 5.f);
    SetMatrixRow(&a, 3, 7.f, -8.f, 9.f);
    BrMatrix34LPNormalise(&a, &a);
    ExpectNear("LPNormalise preserves tx", a.m[3][0], 7.0, 1e-6);
    ExpectNear("LPNormalise preserves ty", a.m[3][1], -8.0, 1e-6);
    ExpectNear("LPNormalise preserves tz", a.m[3][2], 9.0, 1e-6);
    ExpectNear("LPNormalise row 2 unit z", a.m[2][2], 1.0, 1e-5);
    ExpectNear("LPNormalise row0 dot row2 == 0",
        a.m[0][0] * a.m[2][0] + a.m[0][1] * a.m[2][1] + a.m[0][2] * a.m[2][2], 0.0, 1e-5);
    ExpectNear("LPNormalise row0 dot row1 == 0",
        a.m[0][0] * a.m[1][0] + a.m[0][1] * a.m[1][1] + a.m[0][2] * a.m[1][2], 0.0, 1e-5);

    /* BrVector3Normalise normalises non-zero vectors and falls back to (1,0,0) on zero. */
    BrVector3Set(&v, 3.f, 4.f, 0.f);
    BrVector3Normalise(&out, &v);
    ExpectNear("Normalise 3,4,0 x", out.v[0], 0.6, 1e-6);
    ExpectNear("Normalise 3,4,0 y", out.v[1], 0.8, 1e-6);
    ExpectNear("Normalise 3,4,0 z", out.v[2], 0.0, 1e-6);

    BrVector3Set(&v, 0.f, 0.f, 0.f);
    BrVector3Normalise(&out, &v);
    ExpectNear("Normalise zero fallback x", out.v[0], 1.0, 1e-6);
    ExpectNear("Normalise zero fallback y", out.v[1], 0.0, 1e-6);
    ExpectNear("Normalise zero fallback z", out.v[2], 0.0, 1e-6);
}

#include "brender_math_leaves.inc"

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

/* Invariant: two br_angle results agree to within one unit (1/65536 turn), across the 0/65535 wrap.
 * The original converts atan2 results with a truncating _ftol on x87 extended intermediates while the C
 * port rounds sqrt() to float first. Test angles are whole units, so the true value often sits exactly on
 * an integer boundary and a last-bit difference in a float or extended intermediate flips the truncation by
 * one: an intended, bounded difference, not a logic error. */
static void ExpectSameAngleWithin1(const char* what, br_angle pC, br_angle pAsm) {
    int d = (short)(unsigned short)(pC - pAsm);

    if (d < -1 || d > 1) {
        printf("FAIL %s: %s: C %d, asm %d (differ by more than 1 unit)\n", g_test, what, (int)pC, (int)pAsm);
        g_failed = 1;
    }
}

/* Invariant: C and asm agree within 1e-6 * max(1, maxabs^2) per element, where maxabs is the largest
 * magnitude in the asm result. A matrix inverse amplifies float-vs-extended intermediate rounding by about
 * the square of the condition number, and random matrices occasionally come out near-singular (entries of
 * ~100), so a fixed relative tolerance would flag the harness rather than the port. */
static void ExpectSameFloatsConditioned(const char* what, int pCase, const float* pC, const float* pAsm, int pCount) {
    double maxabs = 1.0;
    double tol;
    int i;

    for (i = 0; i < pCount; i++) {
        if (fabs(pAsm[i]) > maxabs) {
            maxabs = fabs(pAsm[i]);
        }
    }
    tol = 1e-6 * maxabs * maxabs;
    for (i = 0; i < pCount; i++) {
        if (!(fabs(pC[i] - pAsm[i]) <= tol)) {
            printf("FAIL %s: %s case %d: element %d: C %.9g, asm %.9g (tolerance %g)\n", g_test, what, pCase, i, pC[i], pAsm[i], tol);
            g_failed = 1;
            return;
        }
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

#if defined(_M_IX86) && defined(C2_HAVE_ASM_WAVE4_F_MATH)
/* Differential bench for WS-P3-F Batch 1 BRender math leaves (asm_wave4_f_math.c).
 * NOT RUN in non-x86 / no-EXE builds; regenerate with sh src/carma2/tests/regen_asm_wave4_f.sh. */
br_matrix34* CALL_ASM_BrEulerToMatrix34(int pUnused1, int pUnused2, br_matrix34* mat, const br_euler* euler);
br_euler* CALL_ASM_BrMatrix34ToEuler(int pUnused1, int pUnused2, br_euler* euler, const br_matrix34* mat);
br_quat* CALL_ASM_BrEulerToQuat(int pUnused1, int pUnused2, br_quat* q, const br_euler* euler);
br_int_32 CALL_ASM_BrPlaneEquation(int pUnused1, int pUnused2, br_vector4* eqn, const br_vector3* v0, const br_vector3* v1, const br_vector3* v2);
br_quat* CALL_ASM_BrQuatMul(int pUnused1, int pUnused2, br_quat* q, const br_quat* l, const br_quat* r);
br_quat* CALL_ASM_BrQuatNormalise(int pUnused1, int pUnused2, br_quat* q, const br_quat* qq);
br_quat* CALL_ASM_BrQuatInvert(int pUnused1, int pUnused2, br_quat* q, const br_quat* qq);
br_matrix34* CALL_ASM_BrQuatToMatrix34(int pUnused1, int pUnused2, br_matrix34* mat, const br_quat* q);
void CALL_ASM_BrMatrix34Mul(int pUnused1, int pUnused2, br_matrix34* A, const br_matrix34* B, const br_matrix34* C);
br_scalar CALL_ASM_BrMatrix34Inverse(int pUnused1, int pUnused2, br_matrix34* B, const br_matrix34* A);
void CALL_ASM_BrMatrix34LPNormalise(int pUnused1, int pUnused2, br_matrix34* A, const br_matrix34* B);
void CALL_ASM_BrVector3Normalise(int pUnused1, int pUnused2, br_vector3* v1, const br_vector3* v2);

static void test_asm_wave4_f_math(void) {
    static const br_uint_8 kOrders[24] = {
        0, 8, 4, 12, 1, 9, 5, 13, 2, 10, 6, 14,
        16, 24, 20, 28, 17, 25, 21, 29, 18, 26, 22, 30
    };
    int i;
    int k;

    for (i = 0; i < 200 && !g_failed; i++) {
        br_euler e_c;
        br_euler e_asm;
        br_matrix34 m_c;
        br_matrix34 m_asm;
        br_matrix34 a;
        br_matrix34 b;
        br_quat q_c;
        br_quat q_asm;
        br_quat ql;
        br_quat qr;
        br_vector3 v0;
        br_vector3 v1;
        br_vector3 v2;
        br_vector4 eq_c;
        br_vector4 eq_asm;
        br_int_32 rc_c;
        br_int_32 rc_asm;
        br_scalar det_c;
        br_scalar det_asm;

        e_c.a = (br_angle)(i * 977);
        e_c.b = (br_angle)(i * 1531);
        e_c.c = (br_angle)(i * 2311);
        e_c.order = kOrders[i % 24];

        BrEulerToMatrix34(&m_c, &e_c);
        CALL_ASM_BrEulerToMatrix34(0, 0, &m_asm, &e_c);
        ExpectSameFloats("BrEulerToMatrix34", i, (float*)m_c.m, (float*)m_asm.m, 12);

        e_asm = e_c;
        BrMatrix34ToEuler(&e_c, &m_c);
        CALL_ASM_BrMatrix34ToEuler(0, 0, &e_asm, &m_c);
        ExpectSameAngleWithin1("BrMatrix34ToEuler a", e_c.a, e_asm.a);
        ExpectSameAngleWithin1("BrMatrix34ToEuler b", e_c.b, e_asm.b);
        ExpectSameAngleWithin1("BrMatrix34ToEuler c", e_c.c, e_asm.c);

        BrEulerToQuat(&q_c, &e_c);
        CALL_ASM_BrEulerToQuat(0, 0, &q_asm, &e_c);
        ExpectSameFloats("BrEulerToQuat", i, &q_c.x, &q_asm.x, 4);

        ql.x = RandFloat(-2.f, 2.f);
        ql.y = RandFloat(-2.f, 2.f);
        ql.z = RandFloat(-2.f, 2.f);
        ql.w = RandFloat(-2.f, 2.f);
        qr.x = RandFloat(-2.f, 2.f);
        qr.y = RandFloat(-2.f, 2.f);
        qr.z = RandFloat(-2.f, 2.f);
        qr.w = RandFloat(-2.f, 2.f);
        BrQuatMul(&q_c, &ql, &qr);
        CALL_ASM_BrQuatMul(0, 0, &q_asm, &ql, &qr);
        ExpectSameFloats("BrQuatMul", i, &q_c.x, &q_asm.x, 4);

        BrQuatNormalise(&q_c, &ql);
        CALL_ASM_BrQuatNormalise(0, 0, &q_asm, &ql);
        ExpectSameFloats("BrQuatNormalise", i, &q_c.x, &q_asm.x, 4);

        BrQuatInvert(&q_c, &ql);
        CALL_ASM_BrQuatInvert(0, 0, &q_asm, &ql);
        ExpectSameFloats("BrQuatInvert", i, &q_c.x, &q_asm.x, 4);

        BrQuatToMatrix34(&m_c, &q_c);
        CALL_ASM_BrQuatToMatrix34(0, 0, &m_asm, &q_c);
        ExpectSameFloats("BrQuatToMatrix34", i, (float*)m_c.m, (float*)m_asm.m, 12);

        BrVector3Set(&v0, RandFloat(-5.f, 5.f), RandFloat(-5.f, 5.f), RandFloat(-5.f, 5.f));
        BrVector3Set(&v1, RandFloat(-5.f, 5.f), RandFloat(-5.f, 5.f), RandFloat(-5.f, 5.f));
        BrVector3Set(&v2, RandFloat(-5.f, 5.f), RandFloat(-5.f, 5.f), RandFloat(-5.f, 5.f));
        if (i % 10 == 0) {
            /* Degenerate triangle. Snap to 1/8 so (v1-v0) x (v2-v0) is exactly zero in any precision:
             * with arbitrary floats the original's x87 extended intermediates leave a nonzero cross
             * product of pure rounding noise (the original then returns 0 and a garbage normal) while the
             * C port, evaluating in float, takes the documented "return 1, normal (0,0,1)" fallback. */
            for (k = 0; k < 3; k++) {
                v0.v[k] = (float)floor(v0.v[k] * 8.f) / 8.f;
                v1.v[k] = (float)floor(v1.v[k] * 8.f) / 8.f;
            }
            v2 = v1;
        }
        rc_c = BrPlaneEquation(&eq_c, &v0, &v1, &v2);
        rc_asm = CALL_ASM_BrPlaneEquation(0, 0, &eq_asm, &v0, &v1, &v2);
        ExpectInt("BrPlaneEquation rc", rc_c, rc_asm);
        ExpectSameFloats("BrPlaneEquation eqn", i, eq_c.v, eq_asm.v, 4);

        RandomMatrix34(&a);
        RandomMatrix34(&b);
        BrMatrix34Mul(&m_c, &a, &b);
        CALL_ASM_BrMatrix34Mul(0, 0, &m_asm, &a, &b);
        ExpectSameFloats("BrMatrix34Mul", i, (float*)m_c.m, (float*)m_asm.m, 12);

        det_c = BrMatrix34Inverse(&m_c, &a);
        det_asm = CALL_ASM_BrMatrix34Inverse(0, 0, &m_asm, &a);
        ExpectSameFloats("BrMatrix34Inverse det", i, &det_c, &det_asm, 1);
        if (det_c != 0.f) {
            ExpectSameFloatsConditioned("BrMatrix34Inverse mat", i, (float*)m_c.m, (float*)m_asm.m, 12);
        }

        m_c = a;
        m_asm = a;
        BrMatrix34LPNormalise(&m_c, &m_c);
        CALL_ASM_BrMatrix34LPNormalise(0, 0, &m_asm, &m_asm);
        ExpectSameFloats("BrMatrix34LPNormalise", i, (float*)m_c.m, (float*)m_asm.m, 12);

        BrVector3Normalise(&v1, &v0);
        CALL_ASM_BrVector3Normalise(0, 0, &v2, &v0);
        ExpectSameFloats("BrVector3Normalise", i, v1.v, v2.v, 3);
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
    { "world_enum_callbacks", test_world_enum_callbacks },
    { "rename_special_actor_number", test_rename_special_actor_number },
    { "road_material_callback", test_road_material_callback },
    { "net_message_chunk_offsets", test_net_message_chunk_offsets },
    { "navigation_arithmetic", test_navigation_arithmetic },
    { "navigation_compare_and_truncate", test_navigation_compare_and_truncate },
    { "dr_matrix34_t_apply_p", test_dr_matrix34_t_apply_p },
    { "dr_scalar_to_u16", test_dr_scalar_to_u16 },
    { "compress_expand_matrix34", test_compress_expand_matrix34 },
    { "plane_and_face_distance", test_plane_and_face_distance },
    { "get_total_time", test_get_total_time },
    { "find_exception_in_list", test_find_exception_in_list },
    { "munge_commas", test_munge_commas },
    { "munge_meta_characters", test_munge_meta_characters },
    { "colour_24_to_16", test_colour_24_to_16 },
    { "br_euler_and_quat_consistency", test_br_euler_and_quat_consistency },
    { "br_quat_ops", test_br_quat_ops },
    { "br_plane_equation", test_br_plane_equation },
    { "br_matrix34_and_vector_leaves", test_br_matrix34_and_vector_leaves },
    { "br_quat_slerp", test_br_quat_slerp },
    { "br_matrix34_to_quat", test_br_matrix34_to_quat },
    { "br_matrix34_rotate_and_inverse", test_br_matrix34_rotate_and_inverse },
    { "br_matrix34_apply_family", test_br_matrix34_apply_family },
    { "br_matrix4_leaves", test_br_matrix4_leaves },
    { "br_matrix23_leaves", test_br_matrix23_leaves },
    { "br_vector_leaves", test_br_vector_leaves },
    { "br_transform_leaves", test_br_transform_leaves },
#if defined(_M_IX86)
    { "asm_brender_math", test_asm_brender_math },
#endif
#if defined(_M_IX86) && defined(C2_HAVE_ASM_UTILITY_LEAVES)
    { "asm_utility_leaves", test_asm_utility_leaves },
#endif
#if defined(_M_IX86) && defined(C2_HAVE_ASM_WAVE4_F_MATH)
    { "asm_wave4_f_math", test_asm_wave4_f_math },
#endif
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
