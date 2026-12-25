/* Cross-module layout and ABI tests: x86 offsets of the named fields that replaced raw byte offsets, 64-bit
 * struct tails and pointer-sized fields, and the signatures of callbacks handed between modules. Checks that
 * belong to one subsystem live in that subsystem's suite instead.
 * Runs without game data, a window or a renderer. */

#include "car.h"
#include "crush.h"
#include "drmem.h"
#include "replay.h"
#include "spark.h"

#include "test_harness.h"

#include <brender/brender.h>

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The 64-bit port replaced raw x86 byte offsets with named fields (KangerooJump, BendCar, TotallySpamTheModel,
 * QueueNonCarCuboidActivation, network physics packing, ...). Invariant: on x86 each named field sits exactly at
 * the offset the old code used, so build32 behaviour is unchanged; on x64 the fields simply move. */
static void test_x86_offsets_of_named_fields(void) {
#if defined(_M_IX86) || defined(__i386__)
    static const struct { const char* name; size_t got; size_t want; } checks[] = {
        { "tPhysics_object.v", offsetof(tPhysics_object, v), 0x68 },
        { "tPhysics_object.omega", offsetof(tPhysics_object, omega), 0x74 },
        { "tPhysics_object.transform_matrix", offsetof(tPhysics_object, transform_matrix), 0x8c },
        { "tPhysics_object.bb1", offsetof(tPhysics_object, bb1), 0x24 },
        { "tPhysics_object.disable_move_rotate", offsetof(tPhysics_object, disable_move_rotate), 0xec },
        { "tPhysics_object.uid", offsetof(tPhysics_object, uid), 0x190 },
        { "tPhysics_object.field_0x274", offsetof(tPhysics_object, field_0x274), 0x274 },
        { "tPhysics_object.field_0x484", offsetof(tPhysics_object, field_0x484), 0x484 },
        { "tCar_spec.car_ID", offsetof(tCar_spec, car_ID), 0x80 },
        { "tCar_spec.driver_name", offsetof(tCar_spec, driver_name), 0xec },
        { "tCar_spec.invulnerable_no_damage", offsetof(tCar_spec, invulnerable_no_damage), 0x1b8 },
        { "tCar_spec.invulnerable_no_wastage", offsetof(tCar_spec, invulnerable_no_wastage), 0x1bc },
        { "tCar_spec.active", offsetof(tCar_spec, active), 0x1d0 },
        { "tCar_spec.use_shell_model", offsetof(tCar_spec, use_shell_model), 0xe24 },
        { "tCar_spec.repair_time", offsetof(tCar_spec, repair_time), 0x18a4 },
        { "tCar_spec.softness_factor", offsetof(tCar_spec, softness_factor), 0x18d0 },
        { "tCar_crush_spec.bendability_factor", offsetof(tCar_crush_spec, bendability_factor), 0x148 },
        { "tCar_crush_spec.bend_z_min", offsetof(tCar_crush_spec, bend_z_min), 0x14c },
        { "tCar_crush_spec.bend_z_max", offsetof(tCar_crush_spec, bend_z_max), 0x150 },
        { "tCar_crush_spec.field_0x154", offsetof(tCar_crush_spec, field_0x154), 0x154 },
        { "tCar_crush_spec.snappability_factor", offsetof(tCar_crush_spec, snappability_factor), 0x4bc },
        { "tCar_crush_spec.actor", offsetof(tCar_crush_spec, actor), 0x4cc },
        { "tTrackSoundGenerator.fx", offsetof(tTrackSoundGenerator, fx), 0x4 },
        { "tTrackSoundGenerator.fx2_noncar", offsetof(tTrackSoundGenerator, fx2_noncar), 0x4c },
        { "br_actor.t.t.mat", offsetof(br_actor, t.t.mat), 0x2c },
        { "br_actor.t.t.translate.t", offsetof(br_actor, t.t.translate.t), 0x50 },
        { "br_actor.type_data", offsetof(br_actor, type_data), 0x5c },
        { "br_actor.user", offsetof(br_actor, user), 0x60 },
        { "tCar_spec.count_detail_levels", offsetof(tCar_spec, count_detail_levels), 0xe14 },
        { "tUser_crush_data.crush_data", offsetof(tUser_crush_data, crush_data), 0x8 },
        { "tCrushNetworkTransformContext.crush_data", offsetof(tCrushNetworkTransformContext, crush_data), 0x60 },
        { "tCrushNetworkTransformContext.car", offsetof(tCrushNetworkTransformContext, car), 0x64 },
        { "tCar_crush_shape_info.count_points", offsetof(tCar_crush_shape_info, count_points), 0xc },
        { "tCar_crush_shape_info.field_0x18", offsetof(tCar_crush_shape_info, field_0x18), 0x18 },
        { "sizeof tCar_crush_reordered_shape_info", sizeof(tCar_crush_reordered_shape_info), 0x38 },
    };
    size_t i;

    for (i = 0; i < sizeof(checks) / sizeof(checks[0]); i++) {
        if (checks[i].got != checks[i].want) {
            C2TestFail("x86 offset %s: 0x%x, expected 0x%x", checks[i].name, (unsigned)checks[i].got, (unsigned)checks[i].want);
        }
    }
#endif
}

/* Invariant: a 32-bit x86 build compiles the checks of sizes and offsets that stand in the original code (c2_hooks.h).
 * They were empty in every build but the exact one, which leaves some out, and nobody saw that two of them were wrong. */
static void test_checks_in_the_original_are_compiled(void) {
    /* Microsoft's preprocessor makes nothing at all of # with nothing behind it, hence the "". */
#define TEXT_OF(...) ("" #__VA_ARGS__)
#define EXPANDED(...) TEXT_OF(__VA_ARGS__)
    int on = 0;

#if defined(CARPOCALYPSE2_MATCHING) || defined(__i386__)
    on = 1;
#endif
    ExpectInt("size", EXPANDED(C2_HOOK_BUG_ON(0))[0] != '\0', on);
    ExpectInt("offset", EXPANDED(C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_actor, t, 0x28))[0] != '\0', on);
    ExpectInt("size of a member", EXPANDED(C2_HOOK_STATIC_ASSERT_STRUCT_MEMBER_SIZE(br_actor, t, 0x34))[0] != '\0', on);
#if !defined(CARPOCALYPSE2_MATCHING)
    ExpectInt("offset in a member", EXPANDED(C2_HOOK_STATIC_ASSERT_NESTED_OFFSET(br_actor, t.type, 0x28))[0] != '\0', on);
#endif
#undef EXPANDED
#undef TEXT_OF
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

/* Regression: a detached bit's tCrush_info is driven as a tNon_car_spec (MoveAndCollideNonCar / MoveNonCar), so the
 * fields both read must share offsets on every target. On x64 dt used to overlap the upper half of car, giving a
 * ~7e-43 s gravity step: torn-off parts flew in straight lines. */
static void test_crush_info_matches_non_car(void) {
    ExpectInt("driver", (int)offsetof(tCrush_info, driver), (int)offsetof(tNon_car_spec, driver));
    ExpectInt("actor", (int)offsetof(tCrush_info, actor), (int)offsetof(tNon_car_spec, actor));
    ExpectInt("car_ID", (int)offsetof(tCrush_info, car_ID), (int)offsetof(tNon_car_spec, car_ID));
    ExpectInt("field_0xc4 is dt", (int)offsetof(tCrush_info, field_0xc4), (int)offsetof(tNon_car_spec, dt));
    ExpectInt("car is field_0xc8", (int)offsetof(tCrush_info, car), (int)offsetof(tNon_car_spec, field_0xc8));
    ExpectInt("field_0xdc is tumble_factor", (int)offsetof(tCrush_info, field_0xdc), (int)offsetof(tNon_car_spec, tumble_factor));
    ExpectInt("field_0xe0 is tumble_threshold", (int)offsetof(tCrush_info, field_0xe0), (int)offsetof(tNon_car_spec, tumble_threshold));
    ExpectTrue("flags lies inside tCrush_info", offsetof(tNon_car_spec, flags) + sizeof(tU32) <= sizeof(tCrush_info));
}

/* Material callbacks handed to ForEveryCarMaterial must have the tMaterialMaybeUpdate_cbfn signature
 * (int return) so the call through the pointer reads the right return register on every ABI. */
static void test_material_callback_signatures(void) {
    tMaterialMaybeUpdate_cbfn* blendify = BlendifyMaterialCB;
    tMaterialMaybeUpdate_cbfn* unblendify = UnBlendifyMaterialCB;

    ExpectTrue("BlendifyMaterialCB is a tMaterialMaybeUpdate_cbfn", blendify != NULL);
    ExpectTrue("UnBlendifyMaterialCB is a tMaterialMaybeUpdate_cbfn", unblendify != NULL);
}

/* The physics callbacks must have the signatures tWorld_callbacks expects, and the joint-force callback
 * must report "nothing to do" (0) rather than falling off the end of an int function. */
static void test_world_callback_signatures(void) {
    int (C2_HOOK_FASTCALL *joint)(void*, float*, int) = ProcessJointForcesCallback;
    void (C2_HOOK_FASTCALL *new_faces)(tPhysics_object*, tFace_ref*) = NewFacesListCallback;
    tPreprocess_AR_callback* pre = PreProcess;
    tPostProcess_AR_callback* post = PostProcess;
    float solution[1] = { 0.f };

    ExpectTrue("callbacks resolve", joint != NULL && new_faces != NULL && pre != NULL && post != NULL);
    ExpectInt("joint callback returns 0", joint(NULL, solution, 0), 0);
}

static const tC2_test g_tests[] = {

    C2_TEST(x86_offsets_of_named_fields),
    C2_TEST(checks_in_the_original_are_compiled),
    C2_TEST(types_64bit_layout),
    C2_TEST(crush_info_matches_non_car),
    C2_TEST(material_callback_signatures),
    C2_TEST(world_callback_signatures),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    CreateStainlessClasses();
    return C2_RUN_TESTS("layout", g_tests, argc, argv, NULL);
}
