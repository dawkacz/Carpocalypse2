/* Car subsystem tests (car.c, apo.c): damage-unit clamping, bounds and suspension, the APO power-slot upgrade,
 * skid noting, the traction-control drive cut, CalcEngineForce's first-gear rev-match shortfall, camera key
 * flags and the tCar_spec fields that must hold full pointers on 64-bit targets.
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
extern float gPower_starting_value[100];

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

/* Steady-state drive prediction used by the handling model: force_torque_ratio * torque / gear with
 * full keyboard throttle (factor 1.2 → torque = 1.0 - 1e-8 revs^2). */
static br_scalar steady_engine_force(br_scalar pForce_torque_ratio, int pGear, br_scalar pRevs) {
    br_scalar torque = pRevs * pRevs * -1e-08f - 0.2f + 1.2f;
    return pForce_torque_ratio * torque / (br_scalar)pGear;
}

/* Fills the fields CalcEngineForce reads for a full-throttle, undamaged, unpowered human car. */
static void setup_engine_force_car(tCar_spec* pCar, tPhysics_object* pCol,
    int pGear, br_scalar pRevs, br_scalar pTarget_revs,
    br_scalar pForce_torque_ratio, br_scalar pSpeed_revs_ratio, br_scalar pMass) {
    memset(pCar, 0, sizeof(*pCar));
    memset(pCol, 0, sizeof(*pCol));
    pCar->collision_info = pCol;
    pCol->M = pMass;
    pCar->gear = pGear;
    pCar->revs = pRevs;
    pCar->target_revs = pTarget_revs;
    pCar->force_torque_ratio = pForce_torque_ratio;
    pCar->speed_revs_ratio = pSpeed_revs_ratio;
    pCar->field_0x4d4 = 1.f;
    pCar->keys.acc = 1;
    pCar->joystick.acc = -1;
    pCar->joystick.dec = -1;
    pCar->traction_control = 1;
    pCar->maxcurve = 1.f;
    gPower_starting_value[0] = 1.f;
    pCar->power_up_levels[1] = 0;
}

/* One MoveAndCollideCar-style rev step after CalcEngineForce: the leftover torque spins the engine. */
static void step_engine_revs(tCar_spec* pCar, br_scalar pDt) {
    br_scalar wheel_spin_force = pCar->torque * pCar->force_torque_ratio
        - (br_scalar)pCar->gear * pCar->acc_force;
    pCar->revs = pCar->revs - wheel_spin_force / pCar->force_torque_ratio * pDt * -5000.f;
    if (pCar->revs < 0.f) {
        pCar->revs = 0.f;
    }
}

/* CalcEngineForce rev-matching (issue #64).
 * Invariant: with revs == target the delivered drive equals the steady-state model; with a few hundred
 * rpm of first-gear launch lag it falls to about 60–80% of that model. A short first-gear chase (target
 * rising with speed) keeps that shortfall; the same chase in second gear, where acceleration and the
 * target's rise are slower, lands near the model — which is why 20–25 m/s measurements matched while
 * 3–10 m/s did not. Regression: the handling model's closed form omitted this term and looked like a
 * first-gear power bug; the C matches the asm, so the shortfall is retail engine inertia, not a port
 * error. */
static void test_calc_engine_force_rev_match_launch(void) {
    tCar_spec car;
    tPhysics_object col;
    br_scalar dt = 0.04f;
    br_scalar ftr = 15.5f;   /* ~TESTCAR: M * accel * gears */
    br_scalar srr = 0.0028f; /* ~150 mph red line / 4 / 6000 */
    br_scalar mass = 1.2f;
    br_scalar steady;
    br_scalar ratio;
    br_scalar v;
    br_scalar sum_ratio;
    int n;
    int i;

    /* Matched revs: no correction (|revs - target| <= 1), drive is the steady-state model. */
    setup_engine_force_car(&car, &col, 1, 3000.f, 3000.f, ftr, srr, mass);
    CalcEngineForce(&car, dt);
    steady = steady_engine_force(ftr, 1, 3000.f);
    ExpectNear("matched revs: drive equals the steady-state model", car.acc_force, steady, 1e-3);

    /* First-gear launch lag (~300 rpm behind the road): the term that explains issue #64. */
    setup_engine_force_car(&car, &col, 1, 2700.f, 3000.f, ftr, srr, mass);
    CalcEngineForce(&car, dt);
    steady = steady_engine_force(ftr, 1, 3000.f);
    ratio = car.acc_force / steady;
    ExpectTrue("first gear with 300 rpm lag: under the steady-state model", ratio < 0.80f);
    ExpectTrue("first gear with 300 rpm lag: still above 60% of the model", ratio > 0.60f);
    ExpectNear("first gear 300 rpm lag: about 69% of steady-state drive", ratio, 0.691, 0.02);

    /* Within 1 rpm of the target the correction is skipped entirely. */
    setup_engine_force_car(&car, &col, 1, 3000.5f, 3000.f, ftr, srr, mass);
    CalcEngineForce(&car, dt);
    ExpectNear("lag of 0.5 rpm: no rev-match correction", car.acc_force,
        steady_engine_force(ftr, 1, 3000.5f), 1e-3);

    /* First-gear window 3→10 m/s: target_revs rises every frame (as in MoveAndCollideCar, after
     * CalcEngineForce), so the revs keep lagging and mean drive stays well under the steady-state
     * model (issue table: ~60–80%; this stripped chase is a little lower without tyre/drag detail). */
    setup_engine_force_car(&car, &col, 1, 800.f, 800.f, ftr, srr, mass);
    v = 3.f;
    car.target_revs = v / srr / 1.f;
    car.revs = car.target_revs * 0.7f;
    sum_ratio = 0.f;
    n = 0;
    for (i = 0; i < 80 && v < 10.f; i++) {
        CalcEngineForce(&car, dt);
        steady = steady_engine_force(ftr, 1, car.target_revs);
        if (steady > 1.f) {
            sum_ratio += car.acc_force / steady;
            n++;
        }
        step_engine_revs(&car, dt);
        /* Rolling resistance 0.05 g, as car_text writes for every wheel. */
        v += (car.acc_force / mass - 0.05f * 10.f) * dt;
        car.target_revs = v / srr / 1.f;
        if (car.target_revs < 0.f) {
            car.target_revs = 0.f;
        }
    }
    ExpectTrue("first-gear 3-10 chase produced samples", n > 10);
    ratio = sum_ratio / (br_scalar)n;
    ExpectTrue("first-gear launch chase: mean drive under 85% of the model", ratio < 0.85f);
    ExpectTrue("first-gear launch chase: mean drive at least half the model", ratio > 0.50f);

    /* Second-gear window 20→25 m/s: weaker drive, slower target rise, mean near the model. */
    setup_engine_force_car(&car, &col, 2, 3500.f, 3500.f, ftr, srr, mass);
    v = 20.f;
    car.target_revs = v / srr / 2.f;
    car.revs = car.target_revs * 0.95f;
    sum_ratio = 0.f;
    n = 0;
    for (i = 0; i < 80 && v < 25.f; i++) {
        CalcEngineForce(&car, dt);
        steady = steady_engine_force(ftr, 2, car.target_revs);
        if (steady > 1.f) {
            sum_ratio += car.acc_force / steady;
            n++;
        }
        step_engine_revs(&car, dt);
        v += (car.acc_force / mass - 0.05f * 10.f) * dt;
        car.target_revs = v / srr / 2.f;
    }
    ExpectTrue("second-gear 20-25 chase produced samples", n > 10);
    ratio = sum_ratio / (br_scalar)n;
    ExpectTrue("second-gear chase: mean drive within 20% of the model", ratio > 0.80f && ratio < 1.20f);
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

/* Leaves the stack full of something that is not zero, for the next function to find. */
static int DirtyStack(void) {
    volatile unsigned char stack[32768];
    size_t i;

    for (i = 0; i < sizeof(stack); i++) {
        stack[i] = 0xff;
    }
    return stack[sizeof(stack) / 2];
}

/* Invariant: a car in the air has no force from its engine on the road. The original makes acc_force from a vector that it
 * only sets for a car with a wheel on the ground, so it was whatever the stack had there. */
static void test_no_road_force_in_the_air(void) {
    extern void C2_HOOK_FASTCALL CalcForce(tCar_spec * pCar, br_scalar pDt);
    static tCar_spec car;
    static tPhysics_object physics;
    int i;

    car.driver = eDriver_net_human;
    car.car_master_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrMatrix34Identity(&car.car_master_actor->t.t.mat);
    car.car_master_actor->t.t.translate.t.v[1] = 100.f;
    car.collision_info = &physics;
    physics.M = 1.f;
    physics.I.v[0] = physics.I.v[1] = physics.I.v[2] = 1.f;
    for (i = 0; i < 4; i++) {
        car.wpos[i].v[0] = i & 1 ? .5f : -.5f;
        car.wpos[i].v[2] = i & 2 ? -1.f : 1.f;
    }
    car.susp_height[0] = car.susp_height[1] = .3f;
    car.maxcurve = 1.f;
    ExpectInt("dirty", DirtyStack(), 0xff);
    CalcForce(&car, .04f);
    ExpectInt("no wheel on the ground", car.number_of_wheels_on_ground, 0);
    ExpectTrue("no force", car.acc_force == 0.f);
    BrActorFree(car.car_master_actor);
}

extern void C2_HOOK_FASTCALL PangToCamera(br_vector3* pPos, br_matrix34* pMat);

/* Invariant: PangToCamera (0x004121b0), the replay's camera for incidents, leaves a plain rotation that looks at
 * the place: it is straight ahead, and as far below the middle of the picture as a fifth of the angle of view,
 * whatever direction it lies in and also when the camera is higher. */
static void test_incident_camera_looks_at_the_place(void) {
    static const br_vector3 places[] = {
        { { 14.f, 2.f, -5.f } }, { { 10.f, 2.f, -15.f } }, { { 3.f, 2.f, -5.f } }, { { 10.f, 2.f, 9.f } }, { { 13.f, -1.f, -9.f } },
    };
    br_actor* saved_camera = gCamera;
    br_camera camera;
    br_actor actor;
    int i;

    memset(&camera, 0, sizeof(camera));
    memset(&actor, 0, sizeof(actor));
    camera.field_of_view = BR_ANGLE_DEG(50);
    actor.type_data = &camera;
    gCamera = &actor;
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(places); i++) {
        br_matrix34 mat;
        br_vector3 place = places[i];
        br_vector3 to_place;
        br_vector3 seen;
        int j;

        memset(&mat, 0, sizeof(mat));
        BrVector3Set((br_vector3*)mat.m[3], 10.f, 2.f, -5.f);
        PangToCamera(&place, &mat);
        for (j = 0; j < 3; j++) {
            ExpectNear("unit length", BrVector3Length((br_vector3*)mat.m[j]), 1.0, 1e-4);
            ExpectNear("right angles", BrVector3Dot((br_vector3*)mat.m[j], (br_vector3*)mat.m[(j + 1) % 3]), 0.0, 1e-4);
        }
        ExpectNear("the camera stays where it is", mat.m[3][0], 10.0, 0.0);
        BrVector3Sub(&to_place, &place, (br_vector3*)mat.m[3]);
        BrMatrix34TApplyV(&seen, &to_place, &mat);
        ExpectNear("in the middle from left to right", seen.v[0], 0.0, 1e-3);
        ExpectTrue("in front of the camera", seen.v[2] < 0.f);
        ExpectNear("below the middle", atan2(-seen.v[1], -seen.v[2]) * 57.29578, 10.0, 0.1);
    }
    gCamera = saved_camera;
}

typedef void C2_HOOK_FAKE_THISCALL tControl_car(tCar_spec* pCar, undefined4 pArg2, br_scalar pDt);
extern tControl_car* ControlCar[6];
extern int gControl__car;

/* Stands in for the driving code: the test is only about the key that rights the car. */
static void C2_HOOK_FAKE_THISCALL ControlNothing(tCar_spec* pCar, undefined4 pArg2, br_scalar pDt) {
    CARPOCALYPSE2_THISCALL_UNUSED(pArg2);
    (void)pCar;
    (void)pDt;
}

/* Turn that the key for the lower gear gives a car that lies still in the air, with its wheels hanging at pHang. */
static float TurnFromKey(float pHang) {
    static tPhysics_object body;
    tCar_spec* car = &gProgram_state.current_car;
    tControl_car* saved_control = ControlCar[gControl__car];
    float result;

    memset(car, 0, sizeof(*car));
    memset(&body, 0, sizeof(body));
    car->collision_info = &body;
    /* on its side: its own upward axis lies along the ground */
    BrMatrix34Identity(&body.transform_matrix);
    BrMatrix34PreRotateZ(&body.transform_matrix, BR_ANGLE_DEG(90));
    car->frame_collision_flag = 1;
    car->susp_height[0] = .3f;
    car->susp_height[1] = .5f;
    car->oldd[0] = car->oldd[1] = pHang;
    ControlCar[gControl__car] = ControlNothing;
    ControlOurCar(10); /* the key is up */
    car->keys.change_down = 1;
    ControlOurCar(10);
    ControlCar[gControl__car] = saved_control;
    result = BrVector3Length(&body.omega);
    memset(car, 0, sizeof(*car));
    return result;
}

/* Invariant: ControlOurCar (0x00414cb0) rights a car whose first two wheels hang as far down as the suspension of
 * the first axle lets them. The height of the second axle does not count. */
static void test_key_rights_the_car(void) {
    ExpectNear("both wheels hang", TurnFromKey(.3f), 1.0, 1e-4);
    ExpectNear("wheels pushed in", TurnFromKey(.2f), 0.0, 0.0);
}

extern int gCamera_sign;
extern int gCar_flying;
extern br_angle gCamera_yaw;
extern br_vector3 gView_direction;
extern void C2_HOOK_FASTCALL SwingCamera(br_matrix34* pM1, br_matrix34* pM2, br_vector3* pVn, br_vector3* pOmega, float pSpeed, float pSpeedo_speed, tU32 pTime_difference, tCar_spec* pCar);

/* Drives along pSpeed * -z for pMilliseconds, and returns the camera's sign: 1 when it looks at the car's front. */
static int DriveAndLook(float pSpeed, int pMilliseconds) {
    static tCar_spec car;
    br_matrix34 mat;
    br_vector3 still = { { 0.f, 0.f, 0.f } };
    int t;

    BrMatrix34Identity(&mat);
    for (t = 0; t < pMilliseconds; t += 50) {
        br_vector3 direction;

        BrVector3Set(&direction, 0.f, 0.f, pSpeed > 0.f ? -1.f : 1.f);
        SwingCamera(&mat, &mat, &direction, &still, pSpeed, pSpeed, 50, &car);
    }
    return gCamera_sign;
}

/* Invariant: in a race the camera stays behind a car that backs up, however long it does. In an action replay it swings
 * round to its front after half a second, and back when the car drives on (SwingCamera, 0x00411980). In the port it swung
 * round in the race as well. */
static void test_camera_stays_behind_a_reversing_car(void) {
    tActionReplayCameraMode mode = gAction_replay_camera_mode;

    gCar_flying = 0;
    gCamera_yaw = 0;
    BrVector3Set(&gView_direction, 0.f, 0.f, -1.f);

    gCamera_sign = 0;
    gAction_replay_camera_mode = kActionReplayCameraMode_Standard;
    ExpectInt("forwards", DriveAndLook(0.01f, 1000), 0);
    ExpectInt("backwards", DriveAndLook(-0.01f, 5000), 0);
    ExpectInt("forwards again", DriveAndLook(0.01f, 1000), 0);

    gAction_replay_camera_mode = kActionReplayCameraMode_Internal;
    ExpectInt("a replay: a moment backwards", DriveAndLook(-0.01f, 200), 0);
    ExpectInt("longer", DriveAndLook(-0.01f, 1000), 1);
    gCamera_sign = 0;
    gAction_replay_camera_mode = mode;
}

/* Invariant: in a corner the camera ends up hither in front of both faces: the second push goes along the second face's
 * normal. In the port it went along the first one's again, so the camera stayed in the wall. */
static void test_camera_push_out_of_a_corner(void) {
    br_material material;
    tFace_ref faces[6];
    br_vector3 floor_normal = { { 0.f, 1.f, 0.f } };
    br_vector3 wall_normal = { { 1.f, 0.f, 0.f } };
    br_vector3 corner = { { 0.f, 0.f, 0.f } };
    br_vector3 delta = { { 0.f, .3f, 4.f } };
    br_vector3 cam = { { .3f, .1f, 2.f } };

    memset(&material, 0, sizeof(material));
    make_camera_face(&faces[0], &material, corner, floor_normal);
    make_camera_face(&faces[1], &material, corner, wall_normal);
    PushCameraOutOfNearbyFaces(&cam, &delta, faces, 2, .6f);
    ExpectNear("in front of the wall", cam.v[0], .6, 1e-5);
    ExpectNear("above the floor", cam.v[1], .6, 1e-5);
    ExpectNear("along both", cam.v[2], 2., 1e-5);
}

extern tPhysics_object* gDrivable_on_list[];
extern tU32 gDrivable_on_count;
extern void C2_HOOK_FASTCALL CalcForce(tCar_spec* pCar, br_scalar pDt);

/* Puts a car of 1 by 2 (world scale) in the air, with its wheels at height 0, and calculates its forces for a frame of
 * 40 ms while pObject is the only thing near it. */
static void ForcesAbove(tCar_spec* pCar, tPhysics_object* pObject, float pFront_suspension, float pRear_suspension) {
    static tPhysics_object physics;
    int i;

    memset(pCar, 0, sizeof(*pCar));
    memset(&physics, 0, sizeof(physics));
    pCar->driver = eDriver_net_human;
    pCar->car_master_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrMatrix34Identity(&pCar->car_master_actor->t.t.mat);
    pCar->collision_info = &physics;
    physics.M = 1.f;
    physics.I.v[0] = physics.I.v[1] = physics.I.v[2] = 1.f;
    BrMatrix34Identity(&physics.transform_matrix);
    for (i = 0; i < 4; i++) {
        pCar->wpos[i].v[0] = i & 1 ? .5f : -.5f;
        pCar->wpos[i].v[2] = i & 2 ? -1.f : 1.f;
        pCar->oldd[i] = i & 2 ? pRear_suspension : pFront_suspension;
    }
    pCar->susp_height[0] = pFront_suspension;
    pCar->susp_height[1] = pRear_suspension;
    pCar->sk[0] = pCar->sk[1] = 10.f;
    pCar->maxcurve = 1.f;
    pCar->curvature = 0.f;
    gDrivable_on_list[0] = pObject;
    gDrivable_on_count = 1;
    CalcForce(pCar, .04f);
    gDrivable_on_count = 0;
    BrActorFree(pCar->car_master_actor);
}

/* A movable object that weighs 2, with one box as its shape. In the world it is as high as pTop, and lies on its side:
 * its own z axis points down. */
static void LayDown(tPhysics_object* pObject, tPhysics_shape* pShape, float pHalf_size, float pTop) {
    memset(pObject, 0, sizeof(*pObject));
    memset(pShape, 0, sizeof(*pShape));
    pObject->M = 2.f;
    pObject->I.v[0] = pObject->I.v[1] = pObject->I.v[2] = 1.f;
    BrMatrix34RotateX(&pObject->transform_matrix, BR_ANGLE_DEG(90));
    BrVector3Set(&pObject->field_0xf4.min, -1.f, -1.f, -1.f);
    BrVector3Set(&pObject->field_0xf4.max, 1.f, pTop, 1.f);
    pObject->shape = pShape;
    pShape->common.type = kCollisionShapeType_Box;
    BrVector3Set(&pShape->box.common.bb.min, -pHalf_size, -pHalf_size, -pTop);
    BrVector3Set(&pShape->box.common.bb.max, pHalf_size, pHalf_size, 1.f);
}

/* Invariant: a car stands on a movable object like on the ground, and presses it down (CalcForce, 0x00418850). The
 * direction of the surface follows from how the object lies, all of its shapes count, and the impulse is the force times
 * the time. In the port the car took the normal as if the object stood upright, looked at its first shape only, and threw
 * it away too hard. */
static void test_car_stands_on_a_movable_object(void) {
    static tCar_spec car;
    static tPhysics_object object;
    static tPhysics_shape shapes[2];
    int i;

    LayDown(&object, &shapes[1], 1.f, -.02f);
    ForcesAbove(&car, &object, .3f, .3f);
    ExpectInt("four wheels on it", car.number_of_wheels_on_ground, 4);
    ExpectTrue("the car knows what it stands on", car.field_0x195c == &object);
    for (i = 0; i < 4; i++) {
        ExpectNear("the surface looks up", car.nor[i].v[1], 1., 1e-5);
        ExpectNear("distance of the wheel", car.oldd[i], .02 * 6.9, 1e-3);
    }
    /* four springs of 10, each pressed (.3 - .138) */
    ExpectNear("pressed down", object.v.v[1], -4 * 10 * (.3 - .138) * .04 / 6.9 / 2, 1e-5);
    ExpectNear("not sideways", object.v.v[0], 0., 1e-6);
    ExpectNear("not turned", object.omega.v[0], 0., 1e-4);

    /* the same with another shape first, that is not under the car */
    LayDown(&object, &shapes[1], 1.f, -.02f);
    shapes[0] = shapes[1];
    shapes[0].box.common.bb.min.v[0] = 5.f;
    shapes[0].box.common.bb.max.v[0] = 6.f;
    shapes[0].common.next = &shapes[1];
    object.shape = &shapes[0];
    ForcesAbove(&car, &object, .3f, .3f);
    ExpectInt("the second shape carries the car", car.number_of_wheels_on_ground, 4);
}

/* Invariant: an object that the car straddles, close to the wheels but under none of them, does not carry it. The
 * original takes the distance that was left on the stack for a hit when a ray misses a box (docs/deviations.md). */
static void test_car_straddles_a_box(void) {
    static tCar_spec car;
    static tPhysics_object object;
    static tPhysics_shape shape;

    LayDown(&object, &shape, .01f, -.02f);
    ForcesAbove(&car, &object, .3f, .3f);
    ExpectInt("no wheel on it", car.number_of_wheels_on_ground, 0);
    ExpectTrue("not on anything", car.field_0x195c == NULL);
    ExpectNear("not pressed", object.v.v[1], 0., 0.);
}

/* Invariant: the wheels feel for the ground as far down as the longer of the two suspensions reaches. In the port it was the
 * shorter one, so the long front suspension of this car did not find the ground that it stands on. */
static void test_long_front_suspension_reaches_the_ground(void) {
    static tCar_spec car;
    static tPhysics_object object;
    static tPhysics_shape shape;

    LayDown(&object, &shape, 1.f, -.9f / 6.9f);
    ForcesAbove(&car, &object, 1.f, .3f);
    ExpectInt("the front wheels stand on it", car.number_of_wheels_on_ground, 2);
    ExpectNear("front", car.oldd[0], .9, 1e-3);
    ExpectNear("rear", car.oldd[2], .3, 1e-4);
}

extern int gCamera_mode;
extern int gCamera_reset;
extern br_vector3 gCamera_pos_before_collide;
extern void C2_HOOK_FASTCALL GeneralisedPositionExternalCamera(tCar_spec* pCar, br_matrix34* pMat, br_vector3* pPos, float pSpeed, float pSpeedo_speed, br_vector3* pDirection, br_vector3* pOmega, tU32 pTime_difference);

/* Invariant: after a crash the camera stays on the line from the car to where it was before a wall pushed it aside, or, when
 * it would come more towards the front of the car, on the one it had (GeneralisedPositionExternalCamera, 0x00410c60). In the
 * port it looked from where the wall had pushed it, and turned to the front of the car. */
static void test_camera_after_a_crash(void) {
    static tCar_spec car;
    static tPhysics_object body;
    static br_actor body_actor;
    static tCollision_shape_sphere shape; /* far below, so that the camera is not in the car */
    static br_actor camera;
    static br_camera lens;
    static br_actor track; /* no walls now */
    static tTrack_square column;
    static tTrack_square* columns[1];
    tTrack_spec saved_spec = gProgram_state.track_spec;
    br_actor* saved_camera = gCamera;
    br_actor* saved_track = gTrack_actor;
    br_vector3 saved_view = gView_direction;
    br_matrix34 mat;
    br_vector3 pos;
    br_vector3 still;
    br_vector3 direction;
    br_vector3 from_car;

    BrMatrix34Identity(&mat); /* the car looks along -z */
    BrMatrix34Identity(&track.t.t.mat);
    BrVector3Set(&pos, 0.f, 0.f, 0.f);
    BrVector3Set(&still, 0.f, 0.f, 0.f);
    BrVector3Set(&direction, 0.f, 0.f, -1.f);
    car.collision_info = &body;
    car.frame_collision_flag = 1;
    BrMatrix34Identity(&body_actor.t.t.mat);
    body.actor = &body_actor;
    shape.common.type = kCollisionShapeType_Sphere;
    BrVector3Set(&shape.sphere.center, 0.f, -1000.f, 0.f);
    shape.sphere.radius = 1.f;
    shape.sphere.radius_squared = 1.f;
    body.shape = (tPhysics_shape*)&shape;
    lens.hither_z = .1f;
    camera.type_data = &lens;
    gCamera = &camera;
    gTrack_actor = &track;
    columns[0] = &column;
    gProgram_state.track_spec.origin_x = gProgram_state.track_spec.origin_z = -500.f;
    gProgram_state.track_spec.column_size_x = gProgram_state.track_spec.column_size_z = 1000.f;
    gProgram_state.track_spec.ncolumns_x = gProgram_state.track_spec.ncolumns_z = 1;
    gProgram_state.track_spec.columns = columns;
    gCar_flying = 0;
    gCamera_reset = 0;

    /* the wall had moved the camera from behind the car to its side */
    gCamera_mode = 1;
    BrMatrix34Identity(&camera.t.t.mat);
    BrVector3Set(&camera.t.t.translate.t, 2.f, 0.f, 0.f);
    BrVector3Set(&gCamera_pos_before_collide, 0.f, 0.f, 2.f);
    BrVector3Set(&gView_direction, 0.f, 0.f, 1.f);
    GeneralisedPositionExternalCamera(&car, &mat, &pos, 0.f, 0.f, &direction, &still, 20);
    from_car = camera.t.t.translate.t;
    ExpectNear("behind the car, not at its side", from_car.v[0], 0.f, 1e-4);
    ExpectInt("behind the car", from_car.v[2] > .5f, 1);

    /* the car has turned: the line to the camera's place is not as far behind as the one before */
    gCamera_mode = 1;
    BrMatrix34Identity(&camera.t.t.mat);
    BrVector3Set(&camera.t.t.translate.t, 2.f, 0.f, 0.f);
    BrVector3Set(&gCamera_pos_before_collide, 2.f, 0.f, 0.f);
    BrVector3Set(&gView_direction, 0.f, 0.f, -1.f);
    GeneralisedPositionExternalCamera(&car, &mat, &pos, 0.f, 0.f, &direction, &still, 20);
    from_car = camera.t.t.translate.t;
    ExpectNear("the line it had", from_car.v[0], 0.f, 1e-4);
    ExpectInt("is kept", from_car.v[2] > .5f, 1);

    gCamera = saved_camera;
    gTrack_actor = saved_track;
    gView_direction = saved_view;
    gProgram_state.track_spec = saved_spec;
    gCamera_mode = 0;
}

/* Invariant: a pushed object on a track (such as a door that slides) that has come back to its place stays there, however
 * little its track brakes it: whether it has arrived depends on its speed alone (MoveNonCar, 0x00418250). */
static void test_sliding_object_stops_at_its_place(void) {
    static tNon_car_spec non_car;
    static tPhysics_object object;
    static tPhysics_joint joint;
    static tJoint_translation_params track;
    br_actor actor;
    char name[] = "&00!0000";

    memset(&non_car, 0, sizeof(non_car));
    memset(&object, 0, sizeof(object));
    memset(&joint, 0, sizeof(joint));
    memset(&track, 0, sizeof(track));
    memset(&actor, 0, sizeof(actor));
    actor.identifier = name;
    BrMatrix34Identity(&actor.t.t.mat);
    BrMatrix34Identity(&object.transform_matrix);
    object.M = 1.f;
    object.actor = &actor;
    non_car.actor = &actor;
    non_car.collision_info = &object;
    non_car.field_0xf0 = &joint;
    non_car.translation_parameters = &track;
    non_car.flags = 0x10000;
    joint.hinge_axis.v[0] = 1.f;
    track.forward_resistance = .9f;
    track.reverse_resistance = .8f;
    object.velocity_car_space.v[0] = .5f; /* it was sent back, and something stopped it */
    object.v.v[0] = -1.f;
    MoveNonCar(&non_car, .04f);
    ExpectInt("it rests", object.disable_move_rotate, 1);
    ExpectNear("and does not move", object.v.v[0], 0.f, 0.f);

    object.disable_move_rotate = 0;
    object.velocity_car_space.v[0] = 0.f;
    object.v.v[0] = -1.f;
    MoveNonCar(&non_car, .04f);
    ExpectInt("on its way", object.disable_move_rotate, 0);
    ExpectTrue("still moving", object.v.v[0] < -.7f);
}

extern int gCamera_has_collided;
extern int C2_HOOK_FASTCALL CollideCamera2(br_vector3* car_pos, br_vector3* cam_pos, br_vector3* old_camera_pos, int manual_move, tPhysics_object* collision_info);

/* Invariant: a slope between the car and the camera moves the camera up, over it, and only a ceiling moves it down
 * (CollideCamera2, 0x00412700: 3 up unless the normal points down by more than .7). The port moved it down at every slope
 * steeper than 45 degrees. */
static void test_camera_goes_over_a_slope(void) {
    static br_actor camera;
    static br_camera lens;
    static br_actor track;
    static tTrack_square column;
    static tTrack_square* columns[1];
    tTrack_spec saved_spec = gProgram_state.track_spec;
    br_actor* saved_camera = gCamera;
    br_actor* saved_track = gTrack_actor;
    br_actor* slope = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    br_model* model = BrModelAllocate(NULL, 4, 2);
    br_vector3 car_pos;
    br_vector3 cam_pos;
    int i;

    /* the plane z = 2 + y * .577 (30 degrees from upright), turned to the car */
    for (i = 0; i < 4; i++) {
        float y = i < 2 ? -20.f : 20.f;

        BrVector3Set(&model->vertices[i].p, i == 0 || i == 3 ? -20.f : 20.f, y, 2.f + y * .57735f);
    }
    for (i = 0; i < 2; i++) {
        model->faces[i].vertices[0] = 0;
        model->faces[i].vertices[1] = (br_uint_16)(2 + i);
        model->faces[i].vertices[2] = (br_uint_16)(1 + i);
        model->faces[i].material = BrMaterialAllocate(NULL);
    }
    BrModelAdd(model);
    slope->model = model;
    BrMatrix34Identity(&track.t.t.mat);
    track.type = BR_ACTOR_NONE;
    BrActorAdd(&track, slope);

    lens.hither_z = .1f;
    camera.type_data = &lens;
    gCamera = &camera;
    gTrack_actor = &track;
    columns[0] = &column;
    gProgram_state.track_spec.origin_x = gProgram_state.track_spec.origin_z = -500.f;
    gProgram_state.track_spec.column_size_x = gProgram_state.track_spec.column_size_z = 1000.f;
    gProgram_state.track_spec.ncolumns_x = gProgram_state.track_spec.ncolumns_z = 1;
    gProgram_state.track_spec.columns = columns;

    BrVector3Set(&car_pos, 0.f, 0.f, 0.f);
    BrVector3Set(&cam_pos, 0.f, 1.f, 4.f); /* behind the slope */
    CollideCamera2(&car_pos, &cam_pos, NULL, 0, NULL);
    ExpectInt("the slope is in the way", gCamera_has_collided, 1);
    ExpectInt("the camera is before it", cam_pos.v[2] < 2.f + cam_pos.v[1] * .57735f, 1);
    ExpectInt("and looks down more than before", cam_pos.v[1] > .25f * cam_pos.v[2] + .1f, 1);

    gCamera = saved_camera;
    gTrack_actor = saved_track;
    gProgram_state.track_spec = saved_spec;
    BrActorRemove(slope);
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
    C2_TEST(calc_engine_force_rev_match_launch),
    C2_TEST(camera_push_out_of_coplanar_faces),
    C2_TEST(no_road_force_in_the_air),
    C2_TEST(incident_camera_looks_at_the_place),
    C2_TEST(key_rights_the_car),
    C2_TEST(camera_stays_behind_a_reversing_car),
    C2_TEST(camera_push_out_of_a_corner),
    C2_TEST(car_stands_on_a_movable_object),
    C2_TEST(car_straddles_a_box),
    C2_TEST(long_front_suspension_reaches_the_ground),
    C2_TEST(camera_after_a_crash),
    C2_TEST(sliding_object_stops_at_its_place),
    C2_TEST(camera_goes_over_a_slope),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    CreateStainlessClasses();
    return C2_RUN_TESTS("car", g_tests, argc, argv, NULL);
}
