/* Gameplay subsystem unit tests (smashing, crush helpers) (c2_common).
 * Runs without game data, window, or renderer.
 */
#include "carpocalypse2_macros.h"
#include "crush.h"
#include "drmem.h"
#include "oil.h"
#include "physics.h"
#include "smash.h"
#include "smashing.h"
#include "world.h"

#include <brender/brender.h>

#include <math.h>
#include <stddef.h>
#include <stdint.h>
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

static void ExpectPtr(const char* what, const void* got, const void* want) {
    if (got != want) {
        printf("FAIL %s: %s: got %p, want %p\n", g_test, what, got, want);
        g_failed = 1;
    }
}

/* Builds a pointer that needs more than 32 bits on 64-bit targets (so any truncation through int/undefined4 is
 * detectable) and is merely a distinctive non-null value on 32-bit targets. The result is only compared, never
 * dereferenced. */
static void* HighPointer(unsigned int pSalt) {
#if UINTPTR_MAX > 0xffffffffu
    return (void*)(((uintptr_t)0x7f + 1u) << 32 | (uintptr_t)(0x1000u + pSalt * 16u));
#else
    return (void*)(uintptr_t)(0x10000000u + pSalt * 16u);
#endif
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


/* Regression: tCrush_info carries an extra tail on every 64-bit target (not just _WIN64), because MoveNonCar stores
 * a dword past the 32-bit tail. Also checks the pointer-typed fields are pointer-sized. */
static void test_types_64bit_layout(void) {
#if UINTPTR_MAX > 0xffffffffu
    ExpectTrue("tCrush_info has 64-bit non_car_tail", sizeof(tCrush_info) >= offsetof(tCrush_info, non_car_tail) + 0x10);
    ExpectInt("tCrush_info.non_car_tail is the last member", (int)(sizeof(tCrush_info) - offsetof(tCrush_info, non_car_tail)), 0x10);
#else
    ExpectTrue("tCrush_info tail is the 32-bit layout", sizeof(tCrush_info) == 0x104);
#endif
    ExpectInt("tOil_spill_info.field_0x50 is pointer-sized", (int)sizeof(((tOil_spill_info*)0)->field_0x50), (int)sizeof(void*));
    ExpectInt("tRepair_animation.field_0x8 is pointer-sized", (int)sizeof(((tRepair_animation*)0)->field_0x8), (int)sizeof(void*));
    ExpectTrue("tRepair_animation.field_0x8 does not overlap field_0x4",
        offsetof(tRepair_animation, field_0x8) >= offsetof(tRepair_animation, field_0x4) + sizeof(tU32));
}

/* Regression: tRepair_animation.field_0x8 used to be undefined4, truncating the tCar_spec* on x64. AddRepairAnimationToQueue
 * must round-trip a >4 GiB car pointer, reuse the slot of a smashable already queued, and ignore requests once all 25
 * slots are taken. */
static void test_repair_animation_pointers(void) {
    tCar_crush_smashable_part smashable;
    tCar_crush_smashable_part* fake_part[26];
    tCar_spec* car_a = (tCar_spec*)HighPointer(1);
    tCar_spec* car_b = (tCar_spec*)HighPointer(2);
    int i;
    int used;

    memset(gRepair_animations, 0, sizeof(gRepair_animations));
    for (i = 0; i < 26; i++) {
        fake_part[i] = (tCar_crush_smashable_part*)HighPointer(100 + i);
    }

    AddRepairAnimationToQueue(car_a, fake_part[0]);
    ExpectPtr("smashable stored in first free slot", gRepair_animations[0].field_0x0, fake_part[0]);
    ExpectPtr("car pointer round-trips without truncation", gRepair_animations[0].field_0x8, car_a);

    AddRepairAnimationToQueue(car_b, fake_part[0]);
    ExpectPtr("queueing the same smashable reuses its slot (car updated)", gRepair_animations[0].field_0x8, car_b);
    ExpectPtr("no second slot claimed for the same smashable", gRepair_animations[1].field_0x0, NULL);

    for (i = 1; i < 26; i++) {
        AddRepairAnimationToQueue(car_a, fake_part[i]);
    }
    used = 0;
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gRepair_animations); i++) {
        if (gRepair_animations[i].field_0x0 != NULL) {
            used++;
        }
    }
    ExpectInt("queue is capped at 25 animations", used, 25);
    ExpectPtr("26th request dropped, last slot keeps its smashable", gRepair_animations[24].field_0x0, fake_part[24]);

    /* MungeAnimationRepairs must release an animation whose smashable has no repair levels left, without touching
     * the (fake) car pointer. */
    memset(gRepair_animations, 0, sizeof(gRepair_animations));
    memset(&smashable, 0, sizeof(smashable));
    gRepair_animations[3].field_0x0 = &smashable;
    gRepair_animations[3].field_0x4 = (tU32)-1000;
    gRepair_animations[3].field_0x8 = car_a;
    MungeAnimationRepairs();
    ExpectPtr("finished animation is released", gRepair_animations[3].field_0x0, NULL);
    ExpectPtr("car pointer untouched by release", gRepair_animations[3].field_0x8, car_a);

    memset(gRepair_animations, 0, sizeof(gRepair_animations));
}

/* Regression: tOil_spill_info.field_0x50 was undefined4 and QueueOilSpill2 took it as int, so the wheel material was
 * truncated on x64 before GetOilFrictionFactors copied it into tCar_spec.field_0x16fc[]. Uses >4 GiB fake material
 * pointers (never dereferenced) and a real tCar_spec whose wheels sit inside the spill. */
static void test_oil_spill_material_pointer(void) {
    static br_actor spill_actors[32];
    static br_actor car_master;
    static br_model car_model;
    br_material* spill_material = (br_material*)HighPointer(7);
    br_material* wheel_material = (br_material*)HighPointer(9);
    tCar_spec* car;
    br_scalar fl, fr, rl, rr;
    int i;
    int slot;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gOily_spills); i++) {
        memset(&gOily_spills[i], 0, sizeof(gOily_spills[i]));
        memset(&spill_actors[i], 0, sizeof(spill_actors[i]));
        gOily_spills[i].actor = &spill_actors[i];
    }
    memset(&car_master, 0, sizeof(car_master));
    BrMatrix34Identity(&car_master.t.t.mat);

    car = (tCar_spec*)calloc(1, sizeof(*car));
    ExpectTrue("allocated car spec", car != NULL);
    if (car == NULL) {
        return;
    }
    car->driver = eDriver_local_human;
    car->car_master_actor = &car_master;

    QueueOilSpill2(NULL, &car_master, &car_model, 500,
        0.35f, 0.6f, 0.00003f, 0.0001f, 1.0f, 1.5f, 2.5f, 0.01f, 0.15f,
        spill_material, wheel_material);

    slot = -1;
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gOily_spills); i++) {
        if (gOily_spills[i].car_actor == &car_master) {
            slot = i;
            break;
        }
    }
    ExpectTrue("spill queued into a free slot", slot >= 0);
    if (slot >= 0) {
        ExpectPtr("spill actor material set", gOily_spills[slot].actor->material, spill_material);
        ExpectPtr("wheel material stored untruncated", gOily_spills[slot].field_0x50, wheel_material);
        ExpectPtr("car model stored", gOily_spills[slot].car_model, &car_model);

        /* All four wheels at the spill centre, so each must pick up the spill's wheel material. */
        car->shadow_intersection_flags = 1 << slot;
        GetOilFrictionFactors(car, &fl, &fr, &rl, &rr);
        for (i = 0; i < 4; i++) {
            ExpectPtr("wheel material copied to the car without truncation", car->field_0x16fc[i], wheel_material);
        }
    }

    /* Re-queuing the same actor within 5 s is ignored (keeps the first spill's material). */
    QueueOilSpill2(NULL, &car_master, &car_model, 500,
        0.35f, 0.6f, 0.00003f, 0.0001f, 1.0f, 1.5f, 2.5f, 0.01f, 0.15f,
        spill_material, (br_material*)HighPointer(11));
    if (slot >= 0) {
        ExpectPtr("duplicate spill does not overwrite the wheel material", gOily_spills[slot].field_0x50, wheel_material);
    }
    free(car);
}

/* Regression: FUN_004edb20 is passed to DRActorEnumRecurse as a br_actor_enum_cbfn, so it must have that exact
 * signature (intptr_t return, void* context); assigning it below fails to compile otherwise. */
static void test_smash_actor_search_callback(void) {
    br_actor_enum_cbfn* callback = FUN_004edb20;
    br_bounds3 bounds;
    tSmash_actor_search_context search;
    br_actor outside;
    br_actor inside[21];
    char ids[21][4];
    char outside_id[4] = "&10";
    int i;

    BrVector3Set(&bounds.min, -1.f, -1.f, -1.f);
    BrVector3Set(&bounds.max, 1.f, 1.f, 1.f);
    memset(&search, 0, sizeof(search));
    search.bounds = &bounds;
    search.field_0x4 = -1;

    memset(&outside, 0, sizeof(outside));
    outside.identifier = outside_id;
    BrVector3Set(&outside.t.t.translate.t, 5.f, 0.f, 0.f);
    ExpectTrue("actor outside bounds is skipped", callback(&outside, &search) == 0);
    ExpectInt("outside actor not collected", search.count, 0);

    for (i = 0; i < 21; i++) {
        memset(&inside[i], 0, sizeof(inside[i]));
        ids[i][0] = '&';
        ids[i][1] = '1';
        ids[i][2] = '0';
        ids[i][3] = '\0';
        inside[i].identifier = ids[i];
        BrVector3Set(&inside[i].t.t.translate.t, 0.f, 0.f, 0.f);
    }
    ExpectTrue("actor inside bounds is accepted", callback(&inside[0], &search) == 0);
    ExpectInt("inside actor collected", search.count, 1);
    ExpectPtr("collected actor pointer is stored whole", search.actors[0], &inside[0]);

    for (i = 1; i < 20; i++) {
        callback(&inside[i], &search);
    }
    ExpectInt("context holds 20 actors", search.count, 20);
    ExpectTrue("a full context asks the enumeration to stop", callback(&inside[20], &search) == -1);
    ExpectInt("count not exceeded", search.count, 20);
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
    { "types_64bit_layout", test_types_64bit_layout },
    { "repair_animation_pointers", test_repair_animation_pointers },
    { "oil_spill_material_pointer", test_oil_spill_material_pointer },
    { "smash_actor_search_callback", test_smash_actor_search_callback },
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
