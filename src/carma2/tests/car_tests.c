/* Car, suspension, damage-unit, and APO subsystem unit tests (c2_common).
 * Runs without game data, window, or renderer.
 */
#include "apo.h"
#include "car.h"
#include "drmem.h"
#include "physics.h"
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

typedef struct {
    const char* name;
    void (*fn)(void);
} tTest;

static const tTest g_tests[] = {
    { "damage_unit_clamping", test_damage_unit_clamping },
    { "car_bounds_and_suspension", test_car_bounds_and_suspension },
    { "improve_ps_powerup", test_improve_ps_powerup },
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
