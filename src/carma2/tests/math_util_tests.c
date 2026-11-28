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

static void test_fast_trig_angles_and_inverse(void) {
    ExpectNear("sin angle 90", FastScalarSinAngle(BR_ANGLE_DEG(90)), 1.f, 1e-3);
    ExpectNear("cos angle 180", FastScalarCosAngle(BR_ANGLE_DEG(180)), -1.f, 1e-3);
    ExpectNear("tan angle 45", FastScalarTanAngle(BR_ANGLE_DEG(45)), 1.f, 1e-2);

    ExpectNear("asin(0)", FastFloatArcSin(0.f), 0.f, 1e-3);
    ExpectNear("asin(1)", FastFloatArcSin(1.f), 90.f, 0.5);
    ExpectNear("acos(1)", FastFloatArcCos(1.f), 0.f, 1e-3);
    ExpectNear("acos(0)", FastFloatArcCos(0.f), 90.f, 0.5);

    ExpectNear("atan2(1, 0)", FastFloatArcTan2(1.f, 0.f), 90.f, 0.5);
    ExpectNear("atan2(0, 1)", FastFloatArcTan2(0.f, 1.f), 0.f, 0.5);
    ExpectNear("atan2(0, -1)", FastFloatArcTan2(0.f, -1.f), 180.f, 0.5);
    ExpectNear("atan2(-1, 0)", FastFloatArcTan2(-1.f, 0.f), 270.f, 0.5);

    ExpectTrue("atan2 angle(1, 0) near 90 deg", abs((int)FastFloatArcTan2Angle(1.f, 0.f) - (int)BR_ANGLE_DEG(90)) <= 200);
}

static void test_dr_matrix_rotations(void) {
    br_matrix34 m;
    br_matrix23 m2;
    br_vector3 v = { { 1.f, 0.f, 0.f } };
    br_vector3 out;
    br_vector3 axis = { { 0.f, 1.f, 0.f } };

    DRMatrix34RotateY(&m, BR_ANGLE_DEG(90));
    BrMatrix34ApplyV(&out, &v, &m);
    ExpectNear("RotateY(90) x", out.v[0], 0.f, 1e-3);
    ExpectNear("RotateY(90) z", out.v[2], -1.f, 1e-3);

    DRMatrix34RotateZ(&m, BR_ANGLE_DEG(90));
    BrMatrix34ApplyV(&out, &v, &m);
    ExpectNear("RotateZ(90) x", out.v[0], 0.f, 1e-3);
    ExpectNear("RotateZ(90) y", out.v[1], 1.f, 1e-3);

    DRMatrix34RotateX(&m, BR_ANGLE_DEG(90));
    BrMatrix34ApplyV(&out, &(br_vector3){ { 0.f, 1.f, 0.f } }, &m);
    ExpectNear("RotateX(90) y", out.v[1], 0.f, 1e-3);
    ExpectNear("RotateX(90) z", out.v[2], 1.f, 1e-3);

    DRMatrix34Rotate(&m, BR_ANGLE_DEG(90), &axis);
    BrMatrix34ApplyV(&out, &v, &m);
    ExpectNear("Rotate(axis Y, 90) x", out.v[0], 0.f, 1e-3);
    ExpectNear("Rotate(axis Y, 90) z", out.v[2], -1.f, 1e-3);

    DRMatrix34RotateCos(&m, &axis, 0.f);
    ExpectNear("RotateCos(0) m[0][0]", m.m[0][0], 0.f, 1e-3);

    DRMatrix23Rotate(&m2, BR_ANGLE_DEG(90));
    ExpectNear("Matrix23Rotate(90) m[0][0]", m2.m[0][0], 0.f, 1e-3);
    ExpectNear("Matrix23Rotate(90) m[0][1]", m2.m[0][1], 1.f, 1e-3);
}

/* ---- utility.c ---- */

static void test_strings_and_paths(void) {
    char buf[128];
    char dir[128];
    char stem[128];

    Uppercaseificate(buf, "Carma2_Test!");
    ExpectStr("Uppercaseificate", buf, "CARMA2_TEST!");

    DRstrlwr(buf);
    ExpectStr("DRstrlwr", buf, "carma2_test!");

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
        ExpectTrue("FRandomBetween in range", fr >= -2.f && fr <= 3.f);
        ExpectTrue("IRandomPosNeg in range", pn >= -4 && pn <= 4);
    }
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
    { "plane_timer_colour_and_actors", test_plane_timer_colour_and_actors },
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
