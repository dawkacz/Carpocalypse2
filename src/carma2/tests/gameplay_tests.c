/* Gameplay subsystem unit tests (smashing, crush helpers) (c2_common).
 * Runs without game data, window, or renderer.
 */
#include "crush.h"
#include "drmem.h"
#include "smashing.h"

#include <brender/brender.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void C2_HOOK_FASTCALL ScaleCollisionImpulses(br_vector3* pImpulse, br_vector3* pPos, tCar_crush_spec* pCrush_spec, float pFactor);
extern int C2_HOOK_FASTCALL TooFarToCrush(tCar_crush_spec* pCrush_spec, br_vector3* pPos);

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

static void ExpectNear(const char* what, double got, double want, double tol) {
    if (!(fabs(got - want) <= tol)) {
        printf("FAIL %s: %s: got %g, want %g\n", g_test, what, got, want);
        g_failed = 1;
    }
}

static void test_smash_targets(void) {
    br_model m;
    br_actor a;

    memset(&m, 0, sizeof(m));
    memset(&a, 0, sizeof(a));

    InitSmashTargets();
    ExpectInt("init clears target count", gCount_smashable_race_targets, 0);

    AddSmashableRaceTarget(&m, &a, 42);
    ExpectInt("adds target", gCount_smashable_race_targets, 1);
    ExpectTrue("target model stored", gSmashable_race_targets[0].model == &m);
    ExpectTrue("target actor stored", gSmashable_race_targets[0].actor == &a);
    ExpectInt("target field_0x8 stored", gSmashable_race_targets[0].field_0x8, 42);

    InitSmashTargets();
    ExpectInt("re-init resets count", gCount_smashable_race_targets, 0);
}

static void test_smash_material_identifier(void) {
    br_material* mat;
    char* id;

    mat = BrMaterialAllocate("GLASS01.MAT");
    id = BrResStrDup(mat, "GLASS01.MAT");
    mat->identifier = id;
    SplondificatalizeIdentifier(mat, &mat->identifier, 2);
    ExpectTrue("identifier contains pipe marker", strchr(mat->identifier, '|') != NULL);
    ExpectTrue("identifier preserves .MAT suffix", strstr(mat->identifier, ".MAT") != NULL);
    BrMaterialFree(mat);
}

static void test_glass_fragments(void) {
    br_model m;
    tSmash_vertex* frag;

    memset(&m, 0, sizeof(m));
    InitGlassFragments();
    frag = FindShrapnelFragment(&m, 123, 5);
    ExpectTrue("allocates a fragment", frag != NULL);
    frag->field_0x0 = 1;
    KillFragment(frag);
    ExpectInt("KillFragment clears active flag", frag->field_0x0, 0);
}

static void test_crush_helpers(void) {
    tCar_crush_spec spec;
    br_vector3 imp, pos;

    memset(&spec, 0, sizeof(spec));
    spec.crush_limit = 2.f;

    BrVector3Set(&pos, 0.f, 0.f, 0.f);
    ExpectInt("origin not too far", TooFarToCrush(&spec, &pos), 0);

    BrVector3Set(&pos, 10.f, 0.f, 0.f);
    ExpectInt("far point is too far", TooFarToCrush(&spec, &pos), 1);

    BrVector3Set(&imp, 2.f, -4.f, 6.f);
    BrVector3Set(&pos, 1.f, 2.f, 3.f);
    ScaleCollisionImpulses(&imp, &pos, &spec, 0.5f);
    ExpectNear("scaled impulse x", imp.v[0], 1.f, 1e-4);
    ExpectNear("scaled impulse y", imp.v[1], -2.f, 1e-4);
    ExpectNear("scaled impulse z", imp.v[2], 3.f, 1e-4);
}

typedef struct {
    const char* name;
    void (*fn)(void);
} tTest;

static const tTest g_tests[] = {
    { "smash_targets", test_smash_targets },
    { "smash_material_identifier", test_smash_material_identifier },
    { "glass_fragments", test_glass_fragments },
    { "crush_helpers", test_crush_helpers },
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
