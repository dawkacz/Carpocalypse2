/* Car subsystem tests (car.c, apo.c): damage-unit clamping, bounds and suspension, the APO power-slot upgrade,
 * skid noting, the traction-control drive cut, camera key flags and the tCar_spec fields that must hold full pointers on 64-bit targets.
 * Runs without game data, a window or a renderer.
 */
#include "apo.h"
#include "car.h"
#include "drmem.h"
#include "globvars.h"
#include "network.h"
#include "physics.h"
#include "powerups.h"
#include "replay.h"
#include "spark.h"
#include "world.h"
#include "carpocalypse2_macros.h"
#include "test_harness.h"

#include <brender/brender.h>

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern char* gMisc_strings[300];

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

extern void C2_HOOK_FASTCALL FUN_0041deb0(tCar_spec* pCar, br_vector3* pPosition, br_vector3* pImpulse, tCar_spec* pOtherCar, undefined4 pArg5, const br_vector3* pPoints, br_actor* pActor);

/* tCar_spec::field_0x195c remembers the last tPhysics_object a suspension ray hit, so it must hold a full
 * pointer (it was undefined4 and truncated on 64-bit). Invariant: it is pointer-sized, has the exact
 * tPhysics_object* type, and keeps the bits of an address above 4 GiB. */
static void test_car_field_0x195c_is_pointer(void) {
    tCar_spec car;
    tPhysics_object** slot = &car.field_0x195c;
    tPhysics_object* heap_object = calloc(1, sizeof(*heap_object));

    memset(&car, 0, sizeof(car));
    ExpectInt("field_0x195c is pointer sized", (int)sizeof(car.field_0x195c), (int)sizeof(void*));
    *slot = heap_object;
    ExpectTrue("heap pointer round-trips", car.field_0x195c == heap_object);
    if (sizeof(void*) == 8) {
        *slot = (tPhysics_object*)(uintptr_t)0x123456789abcull;
        ExpectTrue("bits above 4 GiB survive", (uintptr_t)car.field_0x195c == (uintptr_t)0x123456789abcull);
    }
#if defined(_M_IX86)
    ExpectInt("x86 offset of field_0x195c", (int)offsetof(tCar_spec, field_0x195c), 0x195c);
#endif
    free(heap_object);
}

/* FUN_0041deb0 is called by the physics process_forces callback with the colliding br_actor* as its last
 * argument (it was an undefined4 slot). Invariant: passing a pointer there is accepted and ignored, and
 * the "who hit whom" links (field_0xc8, pointer sized) are set for cars that are not real drivers. */
static void test_car_hit_accepts_actor_pointer(void) {
    tCar_spec* cars = calloc(2, sizeof(tCar_spec));
    br_vector3 position = { { 0.f, 0.f, 0.f } };
    br_vector3 impulse = { { 1.f, 1.f, 1.f } };
    br_actor* actor = BrActorAllocate(BR_ACTOR_NONE, NULL);

    cars[0].driver = eDriver_non_car_unused_slot;
    cars[1].driver = eDriver_non_car_unused_slot;
    FUN_0041deb0(&cars[0], &position, &impulse, &cars[1], 0, NULL, actor);
    ExpectTrue("other car remembers the car that hit it", cars[1].field_0xc8 == (undefined*)&cars[0]);
    ExpectTrue("car remembers the other car", cars[0].field_0xc8 == (undefined*)&cars[1]);

    FUN_0041deb0(&cars[0], &position, &impulse, NULL, 0, NULL, actor);
    ExpectTrue("hitting the world keeps the existing link", cars[0].field_0xc8 == (undefined*)&cars[1]);
    free(cars);
}

/* tCamera_key_flags packs eight one-bit flags into the original's 4-byte word. Invariant: a flag set to 1
 * reads back as exactly 1 (a signed 1-bit field reads back -1, which broke `== 1` style tests and was a
 * constant-conversion warning at every `= 1` store) and does not disturb its neighbours. */
static void test_camera_key_flags_store_one(void) {
    tCamera_key_flags flags;

    memset(&flags, 0, sizeof(flags));
    flags.field_0x0_bit3 = 1;
    ExpectInt("bit3 reads back 1", (int)flags.field_0x0_bit3, 1);
    ExpectInt("bit4 untouched", (int)flags.field_0x0_bit4, 0);
    ExpectInt("bit2 untouched", (int)flags.field_0x0_bit2, 0);
    ExpectInt("size unchanged", (int)sizeof(tCamera_key_flags), 4);
}

extern br_scalar gFloat_005896d4;
extern const br_scalar gFloat_00589800;

static void test_skid(void) {
    tCar_spec* car;
    tPhysics_object* collision;
    tFace_ref* face;
    br_material material;
    br_pixelmap map;
    tFace_ref* faces[1];
    float scale;
    float want_x;
    float want_z;

    car = calloc(1, sizeof(*car));
    collision = calloc(1, sizeof(*collision));
    face = calloc(1, sizeof(*face));
    car->collision_info = collision;
    BrMatrix34Identity(&collision->transform_matrix);
    car->wpos[0].v[0] = 1.f;
    car->wpos[0].v[1] = 4.f;
    car->wpos[0].v[2] = 2.f;
    car->oldd[0] = 1.f;
    face->normal.v[1] = 1.f;
    faces[0] = NULL;
    ConditionallyNoteSkid(car, faces, 0);
    ExpectInt("null face records nothing", car->new_skidding, 0);

    memset(&material, 0, sizeof(material));
    memset(&map, 0, sizeof(map));
    map.type = 0x12;
    material.colour_map = &map;
    face->material = &material;
    faces[0] = face;
    ConditionallyNoteSkid(car, faces, 0);
    ExpectInt("alpha map is not a skid", car->new_skidding, 0);

    material.colour_map = NULL;
    material.identifier = "XXXXX|XXXXX";
    ConditionallyNoteSkid(car, faces, 0);
    ExpectInt("smashable material is not a skid", car->new_skidding, 0);

    material.identifier = "ROAD";
    ConditionallyNoteSkid(car, faces, 0);
    ExpectInt("grounded wheel sets skid bit 0", car->new_skidding, 1);
    scale = gFloat_005896d4;
    want_x = (1.f - gFloat_00589800) * scale;
    want_z = 2.f * scale;
    ExpectNear("skid x", car->special_start[0].v[0], want_x, 1e-4);
    ExpectNear("skid dropped onto the face", car->special_start[0].v[1], 0.f, 1e-4);
    ExpectNear("skid z", car->special_start[0].v[2], want_z, 1e-4);

    car->wpos[0].v[0] = 50.f;
    ConditionallyNoteSkid(car, faces, 0);
    ExpectNear("second note keeps the first point", car->special_start[0].v[0], want_x, 1e-4);

    free(face);
    free(collision);
    free(car);
}


/* Traction control's drive cut (TractionControlDriveCut, CalcForce retail 0x41a839..0x41a91d).
 * Invariant: the drive left after the cut, pDrive - cut, combines with the lateral force to exactly 99% of
 * the grip, keeps the sign of pDrive, and so stays strictly inside the grip circle (the wheels stop
 * slipping and the gearbox can change up). Regression: the port scaled (drive - limit) by 0.99, which left
 * 1% of the excess on the wheels and kept them slipping in first gear forever. */
static void test_traction_control_drive_cut(void) {
    br_scalar cut;
    br_scalar left;

    /* Straight line, 4.5x more drive than grip (the test car's first-gear launch). */
    cut = TractionControlDriveCut(36.f, 0.f, 8.f);
    left = 36.f - cut;
    ExpectNear("straight: drive left is 99% of the grip", left, 0.99f * 8.f, 1e-4);
    ExpectTrue("straight: inside the grip", left < 8.f);

    /* With a lateral load, the drive left completes the 99% circle. */
    cut = TractionControlDriveCut(20.f, 6.f, 10.f);
    left = 20.f - cut;
    ExpectNear("cornering: combined force is 99% of the grip", sqrt(left * left + 6.f * 6.f), 9.9, 1e-4);

    /* Reverse drive keeps its sign. */
    cut = TractionControlDriveCut(-36.f, 0.f, 8.f);
    ExpectNear("reverse: drive left keeps its sign", -36.f - cut, -0.99f * 8.f, 1e-4);

    /* Lateral force between 99% and 100% of the grip: nothing is left for the drive. */
    cut = TractionControlDriveCut(5.f, 7.95f, 8.f);
    ExpectNear("lateral above 99%: whole drive cut", cut, 5.f, 1e-6);
}

/* Builds a single-sided face on the plane through pPoint with unit normal pNormal (only v[0] and the
 * normal are read by PushCameraOutOfNearbyFaces). */
static void make_camera_face(tFace_ref* pFace, br_material* pMaterial, br_vector3 pPoint, br_vector3 pNormal) {
    memset(pFace, 0, sizeof(*pFace));
    pFace->material = pMaterial;
    pFace->v[0] = pPoint;
    pFace->v[1] = pPoint;
    pFace->v[2] = pPoint;
    pFace->normal = pNormal;
}

/* The face push at the end of CollideCamera2 (PushCameraOutOfNearbyFaces).
 * Invariant: the camera ends up hither in front of the nearest face and stays finite. Regression (#62):
 * three faces of the ground (same plane, same normal) are the second and third nearest, so retail
 * pushes against the third and drops the count to 2. The port kept the count at 3 and ran the corner
 * push, which divided by Dot(n2, Cross(n0, n2)) == 0: the camera went NaN and the software renderer
 * then indexed its order table with INT_MIN. The corner push only runs when float rounding leaves the
 * camera just short of hither above the plane after the first push; the values below (found with
 * float32 arithmetic) do that, as the game's own camera did. */
static void test_camera_push_out_of_coplanar_faces(void) {
    br_material material;
    tFace_ref faces[6];
    br_vector3 up;
    br_vector3 delta;
    br_vector3 cam;
    br_vector3 p;
    br_scalar hither = 0.6f;
    int i;

    memset(&material, 0, sizeof(material));
    BrVector3Set(&up, 0.f, 1.f, 0.f);
    BrVector3Set(&delta, 0.f, 0.3f, 4.f);
    for (i = 0; i < 3; i++) {
        BrVector3Set(&p, -2.f + 2.f * i, 100.7f, -1.f);
        make_camera_face(&faces[i], &material, p, up);
    }
    BrVector3Set(&cam, 3.f, 100.7012939453125f, 2.f);
    PushCameraOutOfNearbyFaces(&cam, &delta, faces, 3, hither);
    ExpectTrue("coplanar faces: camera stays finite",
        isfinite(cam.v[0]) && isfinite(cam.v[1]) && isfinite(cam.v[2]));
    ExpectNear("coplanar faces: x untouched", cam.v[0], 3.0, 1e-6);
    ExpectNear("coplanar faces: z untouched", cam.v[2], 2.0, 1e-6);
    ExpectNear("coplanar faces: hither above the plane", cam.v[1], 100.7 + 0.6, 1e-3);

    /* One face, camera too close: pushed out along the normal to exactly hither. */
    BrVector3Set(&p, 0.f, 0.f, 0.f);
    make_camera_face(&faces[0], &material, p, up);
    BrVector3Set(&cam, 1.f, 0.25f, -1.f);
    PushCameraOutOfNearbyFaces(&cam, &delta, faces, 1, hither);
    ExpectNear("one face: pushed to hither", cam.v[1], 0.6, 1e-6);
    ExpectNear("one face: x untouched", cam.v[0], 1.0, 1e-6);

    /* Camera behind a single-sided face (negative distance): left alone. */
    BrVector3Set(&cam, 1.f, -0.25f, -1.f);
    PushCameraOutOfNearbyFaces(&cam, &delta, faces, 1, hither);
    ExpectNear("behind the face: not moved", cam.v[1], -0.25, 1e-6);

    /* No faces: not moved. */
    BrVector3Set(&cam, 1.f, 0.25f, -1.f);
    PushCameraOutOfNearbyFaces(&cam, &delta, faces, 0, hither);
    ExpectNear("no faces: not moved", cam.v[1], 0.25, 1e-6);
}

static const tC2_test g_tests[] = {
    C2_TEST(damage_unit_clamping),
    C2_TEST(car_bounds_and_suspension),
    C2_TEST(improve_ps_powerup),
    C2_TEST(car_field_0x195c_is_pointer),
    C2_TEST(car_hit_accepts_actor_pointer),
    C2_TEST(camera_key_flags_store_one),
    C2_TEST(skid),
    C2_TEST(traction_control_drive_cut),
    C2_TEST(camera_push_out_of_coplanar_faces),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    CreateStainlessClasses();
    return C2_RUN_TESTS("car", g_tests, argc, argv, NULL);
}
