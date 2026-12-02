/* Car, suspension, damage-unit, and APO subsystem unit tests (c2_common).
 * Runs without game data, window, or renderer.
 */
#include "apo.h"
#include "car.h"
#include "drmem.h"
#include "physics.h"
#include "spark.h"
#include "world.h"
#include "carpocalypse2_macros.h"

#include <brender/brender.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern char* gMisc_strings[300];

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

static void test_damage_unit_clamping(void) {
    tCar_spec car;

    memset(&car, 0, sizeof(car));
    DamageUnit(&car, eDamage_engine, 0);
    ExpectInt("zero damage ignored", car.damage_units[eDamage_engine].damage_level, 0);

    DamageUnit(&car, eDamage_engine, -10);
    ExpectInt("negative damage ignored", car.damage_units[eDamage_engine].damage_level, 0);

    DamageUnit(&car, eDamage_engine, 35);
    ExpectInt("adds 35 damage", car.damage_units[eDamage_engine].damage_level, 35);

    DamageUnit(&car, eDamage_engine, 80);
    ExpectInt("clamps at 99", car.damage_units[eDamage_engine].damage_level, 99);

    DamageUnit(&car, eDamage_lf_wheel, 50);
    ExpectInt("lf_wheel independent", car.damage_units[eDamage_lf_wheel].damage_level, 50);
}

static void test_car_bounds_and_suspension(void) {
    tCar_spec car;
    tPhysics_object col;

    memset(&car, 0, sizeof(car));
    memset(&col, 0, sizeof(col));
    car.collision_info = &col;
    col.M = 1000.f;
    col.bb1.min.v[1] = -0.1f;

    /* Wheels at z = -1.5 (rear) and z = 1.5 (front), y = 0, CoM z = 0 */
    car.wpos[0].v[1] = 0.f;
    car.wpos[0].v[2] = -1.5f;
    car.wpos[2].v[1] = 0.f;
    car.wpos[2].v[2] = 1.5f;
    car.centre_of_mass_world_scale.v[2] = 0.f;

    car.susp_give = 0.1f;
    car.steerable_suspension_give = 0.1f;
    car.damping = 1.f;
    car.ride_height = 0.2f;

    SetCarSuspGiveAndHeight(&car, 1.f, 1.f, 1.f, 0.f, 0.f);
    ExpectTrue("rear stiffness positive", car.sk[0] > 0.f);
    ExpectTrue("front stiffness positive", car.sk[1] > 0.f);
    ExpectTrue("rear damping positive", car.sb[0] > 0.f);
    ExpectTrue("front damping positive", car.sb[1] > 0.f);
    ExpectNear("rear susp_height", car.susp_height[0], 0.2f + 0.1f * WORLD_SCALE, 1e-4);
    ExpectNear("front susp_height", car.susp_height[1], 0.2f + 0.1f * WORLD_SCALE, 1e-4);
    ExpectTrue("GetCarOverallBoundsMinY <= bb1.min.y", GetCarOverallBoundsMinY(&car) <= col.bb1.min.v[1] + 1e-5f);
    ExpectNear("bb2.min.y matches GetCarOverallBoundsMinY", col.bb2.min.v[1], GetCarOverallBoundsMinY(&car), 1e-5);
}

static void test_improve_ps_powerup(void) {
    tCar_spec car;

    memset(&car, 0, sizeof(car));
    gMisc_strings[eMiscString_increase_apo_start + 0] = "Armour Upgraded";
    gMisc_strings[eMiscString_increase_apo_start + 1] = "Power Upgraded";
    gMisc_strings[eMiscString_increase_apo_start + 2] = "Offense Upgraded";

    ImprovePSPowerup(&car, 0);
    ImprovePSPowerup(&car, 0);
    ImprovePSPowerup(&car, 1);
    ExpectInt("armour level 2", car.power_up_levels[0], 2);
    ExpectInt("power level 1", car.power_up_levels[1], 1);
    ExpectInt("offense level 0", car.power_up_levels[2], 0);
}

/* Allocates a model actor whose user data points at one crush-buffer entry holding a single smashable
 * with the given funkotronic index (-1 means "no funk", which the master funk walkers must skip). */
static br_actor* MakeFunkActor(int pFunk_index) {
    br_actor* actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    tUser_crush_data* user = calloc(1, sizeof(*user));
    tCar_crush_buffer_entry* crush = calloc(1, sizeof(*crush));

    crush->count_smashables = 1;
    crush->smashables = calloc(1, sizeof(*crush->smashables));
    crush->smashables[0].funk = pFunk_index;
    user->crush_data = crush;
    actor->user = user;
    return actor;
}

/* MasterDisableCarFunks / MasterEnableCarFunks must really toggle the master-disable bit (0x2) on every
 * funkotronic referenced by the car's model actor tree and by both crush-bit lists. They were once
 * compiled to a no-op, leaving funks enabled while a powerup expected them off. The actors come from the
 * heap so their pointers exceed 4 GiB on x64, and tCar_bit_spec is walked by element rather than by the
 * x86 0x14-byte stride. */
static void test_master_car_funks(void) {
    enum { FUNK_COUNT = 6 };
    tFunkotronic_spec* saved_array = gFunkotronics_array;
    int saved_size = gFunkotronics_array_size;
    tCar_spec* car = calloc(1, sizeof(*car));
    tCar_crush_spec* spec = calloc(1, sizeof(*spec));
    br_actor* root = MakeFunkActor(0);
    br_actor* child = MakeFunkActor(1);
    br_actor* crush_actor = MakeFunkActor(2);
    br_actor* crush_actor_unfunked = MakeFunkActor(-1);
    br_actor* bit_actor = MakeFunkActor(3);
    br_actor* untouched = MakeFunkActor(5);
    int i;

    gFunkotronics_array = calloc(FUNK_COUNT, sizeof(tFunkotronic_spec));
    gFunkotronics_array_size = FUNK_COUNT;
    BrActorAdd(root, child);
    car->car_model_actor = root;
    car->car_crush_spec = spec;
    spec->field_0x270 = 2;
    spec->field_0x274[0].field_0x0 = crush_actor;
    spec->field_0x274[1].field_0x0 = crush_actor_unfunked;
    spec->field_0x2b0 = 1;
    spec->field_0x2b4[0].field_0x0 = bit_actor;

    MasterDisableCarFunks(car);
    for (i = 0; i <= 3; i++) {
        ExpectInt("referenced funk disabled", (gFunkotronics_array[i].flags & 0x2) != 0, 1);
    }
    ExpectInt("funk index 4 (unreferenced) untouched", gFunkotronics_array[4].flags, 0);
    ExpectInt("funk index 5 (unlinked actor) untouched", gFunkotronics_array[5].flags, 0);

    gFunkotronics_array[1].flags |= 0x1;
    MasterEnableCarFunks(car);
    for (i = 0; i <= 3; i++) {
        ExpectInt("referenced funk re-enabled", (gFunkotronics_array[i].flags & 0x2) != 0, 0);
    }
    ExpectInt("enable keeps unrelated flag bits", gFunkotronics_array[1].flags, 0x1);

    free(gFunkotronics_array);
    gFunkotronics_array = saved_array;
    gFunkotronics_array_size = saved_size;
    (void)untouched;
    free(spec);
    free(car);
}

/* A pointer whose low 32 bits equal pLow but whose high bits differ per pHigh. On 32-bit targets the high
 * half is discarded, so the two keys collapse (the 32-bit test below tolerates that). */
static void* MakeHighPointer(unsigned pHigh, unsigned pLow) {
    return (void*)(uintptr_t)((((unsigned long long)pHigh) << 32) | pLow);
}

/* RecordReplaySplash keys slots by the full object pointer, writes the packed tReplay_splash fields
 * without touching neighbours, refreshes an existing slot instead of allocating a new one, and recycles a
 * slot (never indexing past the table) when all ten are in use. */
static void test_record_replay_splash(void) {
    const float density = 2.5f;
    const float normal[3] = { 0.f, 1.f, 0.f };
    const float bounds[6] = { -1.f, -2.f, -3.f, 4.f, 5.f, 6.f };
    const float density2 = 7.f;
    tU32 density_bits;
    tU32 density2_bits;
    void* first = MakeHighPointer(1, 0x1000u);
    void* alias_of_first = MakeHighPointer(2, 0x1000u);
    int i;

    memcpy(&density_bits, &density, sizeof(density_bits));
    memcpy(&density2_bits, &density2, sizeof(density2_bits));
    memset(gReplay_splashes, 0, sizeof(gReplay_splashes));
    gReplay_splash_flags = 0;

    RecordReplaySplash(first, 1, density_bits, (const tU32*)normal, (const tU32*)bounds);
    ExpectInt("first record claims slot 0", gReplay_splash_flags, 0x1);
    ExpectTrue("slot 0 keeps the full pointer", gReplay_splashes[0].object.actor == (br_actor*)first);
    ExpectInt("slot 0 type", gReplay_splashes[0].type, 1);
    ExpectNear("slot 0 density bits copied as float", gReplay_splashes[0].water_density, 2.5, 0.0);
    ExpectNear("slot 0 normal.y", gReplay_splashes[0].normal.v[1], 1.0, 0.0);
    ExpectNear("slot 0 bb.min.z", gReplay_splashes[0].bb.min.v[2], -3.0, 0.0);
    ExpectNear("slot 0 bb.max.z", gReplay_splashes[0].bb.max.v[2], 6.0, 0.0);
    ExpectInt("slot 1 untouched", gReplay_splashes[1].type, 0);
    ExpectNear("slot 1 density untouched", gReplay_splashes[1].water_density, 0.0, 0.0);

    RecordReplaySplash(first, 1, density2_bits, (const tU32*)normal, (const tU32*)bounds);
    ExpectInt("re-record reuses the slot", gReplay_splash_flags, 0x1);
    ExpectNear("re-record refreshes density", gReplay_splashes[0].water_density, 7.0, 0.0);

    if (sizeof(void*) > 4) {
        RecordReplaySplash(alias_of_first, 2, density_bits, (const tU32*)normal, (const tU32*)bounds);
        ExpectInt("same low 32 bits but different pointer takes slot 1", gReplay_splash_flags, 0x3);
        ExpectTrue("slot 1 keeps its own pointer", gReplay_splashes[1].object.actor == (br_actor*)alias_of_first);
        ExpectTrue("slot 0 pointer unchanged", gReplay_splashes[0].object.actor == (br_actor*)first);
    }

    memset(gReplay_splashes, 0, sizeof(gReplay_splashes));
    gReplay_splash_flags = 0;
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gReplay_splashes); i++) {
        RecordReplaySplash(MakeHighPointer(3, 0x2000u + (unsigned)i * 16u), 255, density_bits, (const tU32*)normal, (const tU32*)bounds);
    }
    ExpectInt("all ten slots claimed", gReplay_splash_flags, 0x3ff);
#ifdef CARPOCALYPSE2_FIX_BUGS
    for (i = 0; i < 64; i++) {
        RecordReplaySplash(MakeHighPointer(4, 0x3000u + (unsigned)i * 16u), 255, density_bits, (const tU32*)normal, (const tU32*)bounds);
    }
    ExpectInt("full table recycles within bounds", gReplay_splash_flags, 0x3ff);
#endif
    memset(gReplay_splashes, 0, sizeof(gReplay_splashes));
    gReplay_splash_flags = 0;
}

/* DisposeFlame removes the flame actor of every flagged smoke column and clears the flags. The original
 * advanced a br_actor** by a hard-coded 31 words, which skipped columns once pointers are 8 bytes. */
static void test_dispose_flame(void) {
    br_actor* root = BrActorAllocate(BR_ACTOR_NONE, NULL);
    int i;
    int saved_smoke_flags = gSmoke_flags;
    int saved_column_flags = gColumn_flags;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gSmoke_column); i++) {
        gSmoke_column[i].flame_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
        BrActorAdd(root, gSmoke_column[i].flame_actor);
    }
    gSmoke_flags = 0xff;
    gColumn_flags = (1 << 0) | (1 << 1) | (1 << 2) | (1 << 9);

    DisposeFlame();
    ExpectInt("smoke flags cleared", gSmoke_flags, 0);
    ExpectInt("column flags cleared", gColumn_flags, 0);
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gSmoke_column); i++) {
        int flagged = (i == 0 || i == 1 || i == 2 || i == 9);
        ExpectInt("flagged flame actors detached, others kept", gSmoke_column[i].flame_actor->parent == NULL, flagged);
    }
    gSmoke_flags = saved_smoke_flags;
    gColumn_flags = saved_column_flags;
}

/* Material callbacks handed to ForEveryCarMaterial must have the tMaterialMaybeUpdate_cbfn signature
 * (int return) so the call through the pointer reads the right return register on every ABI. */
static void test_material_callback_signatures(void) {
    tMaterialMaybeUpdate_cbfn* blendify = BlendifyMaterialCB;
    tMaterialMaybeUpdate_cbfn* unblendify = UnBlendifyMaterialCB;

    ExpectTrue("BlendifyMaterialCB is a tMaterialMaybeUpdate_cbfn", blendify != NULL);
    ExpectTrue("UnBlendifyMaterialCB is a tMaterialMaybeUpdate_cbfn", unblendify != NULL);
}

typedef struct {
    const char* name;
    void (*fn)(void);
} tTest;

static const tTest g_tests[] = {
    { "damage_unit_clamping", test_damage_unit_clamping },
    { "car_bounds_and_suspension", test_car_bounds_and_suspension },
    { "improve_ps_powerup", test_improve_ps_powerup },
    { "master_car_funks", test_master_car_funks },
    { "record_replay_splash", test_record_replay_splash },
    { "dispose_flame", test_dispose_flame },
    { "material_callback_signatures", test_material_callback_signatures },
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
