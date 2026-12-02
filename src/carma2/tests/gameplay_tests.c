/* Gameplay subsystem unit tests (smashing, crush helpers) (c2_common).
 * Runs without game data, window, or renderer.
 */
#include "crush.h"
#include "drmem.h"
#include "physics.h"
#include "smashing.h"

#include <brender/brender.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int C2_HOOK_FASTCALL ScaleCollisionImpulses(tCollision_contact* pContacts, float* pImpulses, int pCount, int* pIndices, int pNum_impacts, float pThreshold);
extern int C2_HOOK_FASTCALL TooFarToCrush(const br_model* pModel, int pCount, const br_vector3* pVertices, float pMax_dist_sq);

extern br_actor* gNon_track_actor;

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
    /* FindShrapnelFragment parents the fragment actor to the non-track root,
     * which the race loader normally creates. */
    gNon_track_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    InitGlassFragments();
    frag = FindShrapnelFragment(&m, 123, 5);
    ExpectTrue("allocates a fragment", frag != NULL);
    /* A fragment is live while end_time != 0; KillFragment must end it. */
    frag->end_time = 1;
    KillFragment(frag);
    ExpectInt("KillFragment clears end_time", (int)frag->end_time, 0);
}

static void test_crush_helpers(void) {
    br_model model;
    br_vector3 vertex;
    tCollision_contact contacts[2];
    float impulses[2];
    int indices[2] = { 0, 1 };

    /* TooFarToCrush: a crush point is in range when both model bounds
     * corners lie within (bounds diagonal^2 + max_dist_sq) of it. */
    memset(&model, 0, sizeof(model));
    BrVector3Set(&model.bounds.min, -1.f, -1.f, -1.f);
    BrVector3Set(&model.bounds.max, 1.f, 1.f, 1.f);
    BrVector3Set(&vertex, 0.f, 0.f, 0.f);
    ExpectInt("centre point not too far", TooFarToCrush(&model, 1, &vertex, 0.f), 0);
    BrVector3Set(&vertex, 10.f, 0.f, 0.f);
    ExpectInt("far point is too far", TooFarToCrush(&model, 1, &vertex, 0.f), 1);

    /* ScaleCollisionImpulses: impacts summing above the threshold are scaled
     * down proportionally so their total equals it, and contacts retyped. */
    memset(contacts, 0, sizeof(contacts));
    impulses[0] = 4.f;
    impulses[1] = 6.f;
    ExpectInt("total under threshold is left alone", ScaleCollisionImpulses(contacts, impulses, 2, indices, 2, 20.f), 0);
    ExpectNear("unscaled impulse 0", impulses[0], 4.f, 1e-6);
    ExpectInt("total over threshold is scaled", ScaleCollisionImpulses(contacts, impulses, 2, indices, 2, 5.f), 1);
    ExpectNear("scaled impulse 0", impulses[0], 2.f, 1e-5);
    ExpectNear("scaled impulse 1", impulses[1], 3.f, 1e-5);
    ExpectInt("contact retyped", contacts[0].type, 9);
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
