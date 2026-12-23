/* Portable (every target, no asm) companions of the leaf benches in damage_leaf_benches.inc.
 *
 * Included by damage_tests.c just before gPortable_tests[], so it can use the P_Alloc arena and the test_harness.h Expect* helpers. Each test
 * builds its inputs in the P_Alloc arena, which on 64-bit targets sits above 4 GiB: a pointer that a C
 * port truncates to 32 bits, or a struct walked with an x86 raw offset instead of its typed field,
 * mis-reads or crashes here. The expected values are worked out by hand from the original behaviour
 * (the asm benches pin the exact numbers on x86); these tests pin the behaviour on every platform.
 *
 * Functions: GetAverageCrushLevel, GetCarOverallBoundsMinY, SetCarSuspGiveAndHeight,
 * CalcGraphicalWheelStuff, ControlCar1-5, CalcEngineForce, FindNearestVertex, FUN_004f3740,
 * SoftnessOfNearestPointCB, RemoveCarFromCrushLists, QuantizeWithinBounds, ARApplyFlap, FUN_00433b90,
 * ComputeSplitEdgeIntersections, MungeSmashEdgeTriggers and FUN_004eff30 (with DoFragMovement's tail).
 */

/* Not declared by the headers. */
extern void C2_HOOK_FASTCALL FUN_004f3740(const int* pIndices, const float* pTransform, const float* pPoint, float* pResult);
extern int gCount_net_crush_detach_list;
extern int gCount_net_crush_semi_detach_bit_list;
extern int gCount_net_crush_full_detach_bit_list;
extern int gCount_crush_detach_list;
extern int gCount_toggled_doors;
extern int gCount_car_damage_crush_list;
extern tSmashable_item_spec* gTrack_smashable_environment_specs;
extern int gCount_track_smashable_environment_specs;
extern tU32 gLast_munge_smash_edge_triggers;
extern float gGravity_multiplier;
extern float gPower_starting_value[100];
extern const br_scalar gFLOAT_00589aa0;
extern const br_scalar gFLOAT_00589aa4;

/* A car plus the physics object it points at (collision_info), both in the high arena. */
static tCar_spec* P_MakeCar(tPhysics_object** pCol) {
    tCar_spec* car = P_NEW(tCar_spec);

    *pCol = P_NEW(tPhysics_object);
    car->collision_info = *pCol;
    return car;
}

/* GetAverageCrushLevel: 0 when knackered; the worst part when it is over 75 (ties favour the engine,
 * then the transmission, then the driver, then the wheel average); else 100 minus the average of
 * engine, transmission, driver and wheels, floored at 25. */
static void P_SetDamage(tCar_spec* pCar, int pEngine, int pTrans, int pDriver, int pWheels) {
    pCar->damage_units[eDamage_engine].damage_level = pEngine;
    pCar->damage_units[eDamage_transmission].damage_level = pTrans;
    pCar->damage_units[eDamage_driver].damage_level = pDriver;
    pCar->damage_units[eDamage_lf_wheel].damage_level = pWheels;
    pCar->damage_units[eDamage_rf_wheel].damage_level = pWheels;
    pCar->damage_units[eDamage_lr_wheel].damage_level = pWheels;
    pCar->damage_units[eDamage_rr_wheel].damage_level = pWheels;
}

static void test_portable_average_crush_level(void) {
    tCar_spec* car;

    P_ArenaReset();
    car = P_NEW(tCar_spec);
    P_SetDamage(car, 0, 0, 0, 0);
    ExpectInt("undamaged car is at 100", GetAverageCrushLevel(car), 100);
    P_SetDamage(car, 40, 0, 0, 0);
    ExpectInt("one part at 40 averages 10", GetAverageCrushLevel(car), 90);
    P_SetDamage(car, 75, 75, 75, 75);
    ExpectInt("everything at the 75 threshold floors at 25", GetAverageCrushLevel(car), 25);
    P_SetDamage(car, 90, 0, 0, 0);
    ExpectInt("engine over 75 decides", GetAverageCrushLevel(car), 10);
    P_SetDamage(car, 0, 80, 0, 0);
    ExpectInt("transmission over 75 decides", GetAverageCrushLevel(car), 20);
    P_SetDamage(car, 0, 0, 95, 0);
    ExpectInt("driver over 75 decides", GetAverageCrushLevel(car), 5);
    P_SetDamage(car, 0, 0, 0, 100);
    ExpectInt("wheels over 75 decide", GetAverageCrushLevel(car), 0);
    P_SetDamage(car, 100, 100, 100, 100);
    ExpectInt("a four-way tie falls through to the wheel average", GetAverageCrushLevel(car), 0);
    car->knackered = 1;
    ExpectInt("a knackered car reports 0", GetAverageCrushLevel(car), 0);
}

/* GetCarOverallBoundsMinY: the lowest of the bounds floor (bb1.min.y) and the rear and front axle
 * heights, (wpos - susp_height) in model units (divided by WORLD_SCALE). Only z-up y is read. */
static void test_portable_car_overall_bounds_min_y(void) {
    tPhysics_object* col;
    tCar_spec* car;

    P_ArenaReset();
    car = P_MakeCar(&col);
    car->wpos[0].v[1] = 6.9f * 1.f + 0.3f; /* rear axle: (7.2 - 0.3) / 6.9 = 1 */
    car->susp_height[0] = 0.3f;
    car->wpos[2].v[1] = 6.9f * 2.f + 0.5f; /* front axle: 2 */
    car->susp_height[1] = 0.5f;
    col->bb1.min.v[1] = 3.f;
    ExpectNear("rear axle is the lowest", GetCarOverallBoundsMinY(car), 1.0, 1e-5);
    car->wpos[2].v[1] = 6.9f * 0.5f + 0.5f;
    ExpectNear("front axle is the lowest", GetCarOverallBoundsMinY(car), 0.5, 1e-5);
    col->bb1.min.v[1] = -4.f;
    ExpectNear("the bounds floor is the lowest", GetCarOverallBoundsMinY(car), -4.0, 1e-5);
}

/* SetCarSuspGiveAndHeight: spring/damper constants split between the axles by the centre-of-mass
 * ratio, suspension heights = ride height + scaled give + extra, and bb2.min.y receives the lowest of
 * bb1.min.y and the two axle heights. With the centre of mass midway between the axles both axles
 * carry the same share, so sk and sb differ only by the give factors. */
static void test_portable_set_car_susp_give_and_height(void) {
    tPhysics_object* col;
    tCar_spec* car;
    float give;

    P_ArenaReset();
    car = P_MakeCar(&col);
    car->centre_of_mass_world_scale.v[2] = 0.f;
    car->wpos[0].v[2] = 2.f; /* rear */
    car->wpos[2].v[2] = -2.f; /* front */
    car->wpos[0].v[1] = 10.f;
    car->wpos[2].v[1] = 10.f;
    car->susp_give = 0.1f;
    car->steerable_suspension_give = 0.1f;
    car->damping = 1.5f;
    car->ride_height = 0.25f;
    col->M = 2.f;
    col->bb1.min.v[1] = 100.f;
    col->bb2.min.v[1] = 100.f;

    SetCarSuspGiveAndHeight(car, 1.f, 1.f, 2.f, 0.f, 0.f);
    give = 0.1f * 6.9f;
    ExpectNear("rear height", car->susp_height[0], 0.25 + give, 1e-5);
    ExpectNear("front height", car->susp_height[1], 0.25 + give, 1e-5);
    ExpectNear("equal shares give equal rear and front spring constants", car->sk[0], car->sk[1], 1e-5);
    ExpectNear("spring constant = M / 2 * 5 / give", car->sk[0], 2.0 / 2.0 * 5.0 / give, 1e-5);
    ExpectNear("damper = M / 2 * sqrt(5 / give) * damping factor", car->sb[0], 2.0 / 2.0 * sqrt(5.0 / give) * 1.5 * 2.0, 1e-5);
    ExpectNear("bb2.min.y is the axle height", col->bb2.min.v[1], (10.0 - (0.25 + give)) / 6.9, 1e-5);

    SetCarSuspGiveAndHeight(car, 1.f, 1.f, 1.f, 0.5f, 0.f);
    ExpectNear("extra front height", car->susp_height[1], 0.25 + give + 0.5, 1e-5);
    ExpectNear("no extra rear height", car->susp_height[0], 0.25 + give, 1e-5);
}

/* CalcGraphicalWheelStuff: the steering angle in degrees is atan((rear z - front z) *
 * (steer offset + curvature)); each suspension position is (wheel y - rest y) / WORLD_SCALE.
 * PipeSingleGraphicalWheelStuff ends the call; with no piping session running it records nothing. */
static void test_portable_calc_graphical_wheel_stuff(void) {
    tCar_spec* car;

    P_ArenaReset();
    car = P_NEW(tCar_spec);
    car->wpos[0].v[2] = 3.f;
    car->wpos[2].v[2] = 1.f;
    car->field_0x1260 = 0.25f;
    car->curvature = 0.25f;
    car->wpos[0].v[1] = 6.9f;
    car->wpos[1].v[1] = 13.8f;
    car->wpos[2].v[1] = 20.7f;
    car->wpos[3].v[1] = 27.6f;
    car->oldd[0] = 0.f;
    car->oldd[1] = 6.9f;
    car->oldd[2] = 6.9f;
    car->oldd[3] = 0.f;
    CalcGraphicalWheelStuff(car);
    ExpectNear("steering angle of atan(1) is 45 degrees", car->steering_angle, 45.0, 1e-5);
    ExpectNear("rear-left suspension", car->lr_sus_position, 1.0, 1e-5);
    ExpectNear("rear-right suspension", car->rr_sus_position, 1.0, 1e-5);
    ExpectNear("front-left suspension", car->lf_sus_position, 2.0, 1e-5);
    ExpectNear("front-right suspension", car->rf_sus_position, 4.0, 1e-5);
}

/* ControlCar1-5: the steering models. Each reads the keys and joystick, nudges curvature (and, in
 * models 2-5, turn_speed) and clamps curvature to +-maxcurve. Models 1, 2 and 5 also set acc_force
 * (+-7 * M for accelerate/brake, brake wins). */
static void test_portable_control_car1_steering(void) {
    tPhysics_object* col;
    tCar_spec* car;

    P_ArenaReset();
    car = P_MakeCar(&col);
    col->M = 2.f;
    car->maxcurve = 0.5f;

    car->keys.acc = 1;
    ControlCar1(car, 0, 0.04f);
    ExpectNear("accelerate", car->acc_force, 14.0, 1e-5);
    car->keys.dec = 1;
    ControlCar1(car, 0, 0.04f);
    ExpectNear("brake wins over accelerate", car->acc_force, -14.0, 1e-5);
    car->keys.acc = 0;
    car->keys.dec = 0;
    ControlCar1(car, 0, 0.04f);
    ExpectNear("no pedal, no force", car->acc_force, 0.0, 1e-5);

    car->keys.left = 1;
    ControlCar1(car, 0, 0.04f);
    ExpectNear("left from straight at rest", car->curvature, 25.0 * 0.04 * (0.05 / 5.0), 1e-5);
    car->keys.left = 0;
    car->curvature = 0.f;
    car->keys.right = 1;
    ControlCar1(car, 0, 0.04f);
    ExpectNear("right from straight at rest", car->curvature, -25.0 * 0.04 * (0.05 / 5.0), 1e-5);
    car->curvature = 3.f;
    car->keys.right = 0;
    ControlCar1(car, 0, 0.04f);
    ExpectNear("curvature clamps at +maxcurve", car->curvature, 0.5, 1e-5);
    car->curvature = -3.f;
    ControlCar1(car, 0, 0.04f);
    ExpectNear("curvature clamps at -maxcurve", car->curvature, -0.5, 1e-5);
}

static void test_portable_control_car2_steering(void) {
    tPhysics_object* col;
    tCar_spec* car;

    P_ArenaReset();
    car = P_MakeCar(&col);
    col->M = 2.f;
    car->maxcurve = 0.5f;
    car->turn_speed = 0.3f;

    ControlCar2(car, 0, 0.04f);
    ExpectNear("no steering key zeroes the turn speed", car->turn_speed, 0.0, 1e-5);
    ExpectNear("and leaves the curvature", car->curvature, 0.0, 1e-5);
    car->keys.acc = 1;
    ControlCar2(car, 0, 0.04f);
    ExpectNear("accelerate", car->acc_force, 14.0, 1e-5);
    car->keys.dec = 1;
    ControlCar2(car, 0, 0.04f);
    ExpectNear("brake wins over accelerate", car->acc_force, -14.0, 1e-5);
    car->keys.left = 1;
    ControlCar2(car, 0, 0.04f);
    ExpectTrue("left from straight turns positive", car->turn_speed > 0.f && car->curvature > 0.f);
    car->curvature = 3.f;
    ControlCar2(car, 0, 0.04f);
    ExpectNear("curvature clamps at +maxcurve", car->curvature, 0.5, 1e-5);
}

static void test_portable_control_car3_steering(void) {
    tPhysics_object* col;
    tCar_spec* car;

    P_ArenaReset();
    car = P_MakeCar(&col);
    car->maxcurve = 0.5f;
    car->turn_speed = 0.2f;

    ControlCar3(car, 0, 0.04f);
    ExpectNear("no steering key zeroes the turn speed", car->turn_speed, 0.0, 1e-5);
    car->keys.right = 1;
    ControlCar3(car, 0, 0.04f);
    ExpectTrue("right turns negative", car->turn_speed < 0.f && car->curvature < 0.f);
    car->curvature = -3.f;
    ControlCar3(car, 0, 0.04f);
    ExpectNear("curvature clamps at -maxcurve", car->curvature, -0.5, 1e-5);
    ExpectNear("steering never touches the acceleration force", car->acc_force, 0.0, 1e-5);
}

static void test_portable_control_car4_steering(void) {
    tPhysics_object* col;
    tCar_spec* car;

    P_ArenaReset();
    car = P_MakeCar(&col);
    car->maxcurve = 0.5f;
    car->joystick.left = -1;
    car->joystick.right = -1;

    car->joystick.left = 32768;
    ControlCar4(car, 0, 0.04f);
    ExpectNear("joystick left sets curvature to (stick / 65536)^2 of maxcurve", car->curvature, 0.25 * 0.5, 1e-5);
    car->joystick.left = -1;
    car->joystick.right = 65535;
    ControlCar4(car, 0, 0.04f);
    ExpectNear("joystick right is the mirror image", car->curvature, -(65535.0 * 65535.0 / 4294967300.0) * 0.5, 1e-5);
    car->joystick.right = -1;
    car->keys.left = 1;
    car->curvature = 0.f;
    ControlCar4(car, 0, 0.04f);
    ExpectTrue("left key from straight turns positive", car->curvature > 0.f);
    car->keys.left = 0;
    ControlCar4(car, 0, 0.04f);
    ExpectNear("no steering key zeroes the turn speed", car->turn_speed, 0.0, 1e-5);
}

static void test_portable_control_car5_steering(void) {
    tPhysics_object* col;
    tCar_spec* car;

    P_ArenaReset();
    car = P_MakeCar(&col);
    col->M = 2.f;
    car->maxcurve = 0.5f;
    car->curvature = -0.2f;

    ControlCar5(car, 0, 0.04f);
    ExpectTrue("with no key a negative curvature relaxes towards zero", car->curvature > -0.2f && car->curvature <= 0.f);
    ExpectInt("the model leaves the left bit set", car->keys.left, 1);
    car->keys.left = 0;
    car->curvature = -0.2f;
    car->keys.holdw = 1;
    ControlCar5(car, 0, 0.04f);
    ExpectNear("holdw keeps the curvature", car->curvature, -0.2, 1e-5);
    car->keys.holdw = 0;
    car->keys.left = 0; /* the previous call set it again */
    car->curvature = 0.001f;
    ControlCar5(car, 0, 0.04f);
    ExpectNear("relaxing never overshoots zero", car->curvature, 0.0, 1e-5);
    car->keys.left = 0;
    car->keys.acc = 1;
    ControlCar5(car, 0, 0.04f);
    ExpectNear("accelerate", car->acc_force, 14.0, 1e-5);
}

/* CalcEngineForce: gear 0 or no revs gives no force; a negative gear without the reverse flag flips
 * the controls (reverse on, accelerate and brake swapped); braking snaps revs to the target and sets
 * the brake force to the initial value; the force is force_torque_ratio * torque / gear. */
static void test_portable_calc_engine_force(void) {
    tPhysics_object* col;
    tCar_spec* car;
    double torque;

    P_ArenaReset();
    car = P_MakeCar(&col);
    car->force_torque_ratio = 2.f;
    car->initial_brake = 3.f;
    car->brake_increase = 1.f;
    car->joystick.acc = -1;
    car->joystick.dec = -1;
    car->revs = 3000.f;
    car->target_revs = 1234.f;
    car->gear = 2;
    car->keys.dec = 1;

    CalcEngineForce(car, 0.04f);
    torque = 3000.0 * 3000.0 * -1e-8 - 0.2;
    ExpectNear("brake force starts at the initial brake", car->brake_force, 3.0, 1e-5);
    ExpectNear("braking snaps the revs to the target", car->revs, 1234.0, 1e-5);
    ExpectNear("engine torque with no throttle", car->torque, torque, 1e-5);
    ExpectNear("acceleration force = ratio * torque / gear", car->acc_force, 2.0 * torque / 2.0, 1e-5);

    car->keys.dec = 0;
    car->revs = 3000.f;
    CalcEngineForce(car, 0.04f);
    ExpectNear("no brake key releases the brake", car->brake_force, 0.0, 1e-5);

    car->gear = -1;
    car->keys.backwards = 0;
    car->keys.acc = 1;
    car->keys.dec = 0;
    car->joystick.acc = -1;
    car->joystick.dec = -1;
    car->revs = 3000.f;
    CalcEngineForce(car, 0.04f);
    ExpectInt("reverse gear sets the reverse flag", car->keys.backwards, 1);
    ExpectInt("accelerate becomes brake", car->keys.acc, 0);
    ExpectInt("brake becomes accelerate", car->keys.dec, 1);

    car->gear = 3;
    car->revs = 0.f;
    CalcEngineForce(car, 0.04f);
    ExpectInt("no revs falls back to neutral", car->gear, 0);
    ExpectNear("and gives no force", car->acc_force, 0.0, 1e-5);
}

/* FindNearestVertex: index of the vertex closest to the point; the first of equally close ones wins
 * (strict "closer than" test); 0 for a model without vertices. */
static void test_portable_find_nearest_vertex(void) {
    br_model* model;
    br_vertex* vertices;
    br_vector3 point;

    P_ArenaReset();
    model = P_NEW(br_model);
    vertices = (br_vertex*)P_Alloc(5 * sizeof(br_vertex));
    model->vertices = vertices;
    point.v[0] = 1.f;
    point.v[1] = 1.f;
    point.v[2] = 1.f;
    ExpectInt("empty model", FindNearestVertex(&point, model), 0);

    model->nvertices = 5;
    vertices[0].p.v[0] = 9.f;
    vertices[1].p.v[0] = 3.f;
    vertices[2].p.v[0] = 3.f;
    vertices[3].p.v[0] = 1.f;
    vertices[3].p.v[1] = 1.f;
    vertices[3].p.v[2] = 1.5f;
    vertices[4].p.v[0] = 1.f;
    vertices[4].p.v[1] = 1.f;
    vertices[4].p.v[2] = 1.5f;
    ExpectInt("nearest vertex, first of a tie", FindNearestVertex(&point, model), 3);
    point.v[0] = 3.f;
    point.v[1] = 0.f;
    point.v[2] = 0.f;
    ExpectInt("first of two equally close vertices", FindNearestVertex(&point, model), 1);
}

/* FUN_004f3740 (smash UV solve): pIndices is the leading axis[3] of a tSmash_uv_map, whose plane[4]
 * follows; the other two inputs are a 12-float matrix and a 2D point. With the matrix
 * [0,0,0, tx,ty,0,0, 1,0,0,1] the 2x2 system is the identity, so result[axis0] = px - tx,
 * result[axis1] = py - ty and result[axis2] follows from the plane equation. */
static void test_portable_smash_uv_solve(void) {
    tSmash_uv_map* uv;
    float* transform;
    float* point;
    float* result;

    P_ArenaReset();
    uv = P_NEW(tSmash_uv_map);
    transform = (float*)P_Alloc(12 * sizeof(float));
    point = (float*)P_Alloc(2 * sizeof(float));
    result = (float*)P_Alloc(3 * sizeof(float));
    uv->axis[0] = 2;
    uv->axis[1] = 0;
    uv->axis[2] = 1;
    uv->plane[0] = 1.f;
    uv->plane[1] = 2.f;
    uv->plane[2] = 3.f;
    uv->plane[3] = 4.f;
    transform[3] = 0.5f;
    transform[4] = -1.f;
    transform[7] = 1.f;
    transform[10] = 1.f;
    point[0] = 2.5f;
    point[1] = 3.f;
    result[0] = result[1] = result[2] = -99.f;

    FUN_004f3740(uv->axis, transform, point, result);
    ExpectNear("axis0 coordinate (written at result[2])", result[2], 2.5 - 0.5, 1e-5);
    ExpectNear("axis1 coordinate (written at result[0])", result[0], 3.0 + 1.0, 1e-5);
    ExpectNear("axis2 coordinate from the plane equation", result[1], (4.0 - 3.0 * 2.0 - 1.0 * 4.0) / 2.0, 1e-5);
}

/* SoftnessOfNearestPointCB: lowers the context's distance (and takes the crush entry's softness) when
 * a model vertex is nearer than the stored distance to the context point, measured in the actor's
 * space; skips models whose bounds are provably farther; does nothing for actors without crush data. */
static void test_portable_softness_of_nearest_point(void) {
    br_actor* actor;
    tUser_crush_data* user;
    tCar_crush_buffer_entry* crush;
    br_model* model;
    br_vertex* vertices;
    br_vector3* context_point;
    br_vector3* point;
    tSoftnessOfNearestPointCB_Context* context;

    P_ArenaReset();
    actor = P_NEW(br_actor);
    user = P_NEW(tUser_crush_data);
    crush = P_NEW(tCar_crush_buffer_entry);
    model = P_NEW(br_model);
    vertices = (br_vertex*)P_Alloc(2 * sizeof(br_vertex));
    context_point = P_NEW(br_vector3);
    point = P_NEW(br_vector3);
    context = P_NEW(tSoftnessOfNearestPointCB_Context);

    ExpectInt("no user data", (int)SoftnessOfNearestPointCB(actor, point, context), 0);
    actor->user = user;
    ExpectInt("no crush data", (int)SoftnessOfNearestPointCB(actor, point, context), 0);
    user->crush_data = crush;
    ExpectInt("no model", (int)SoftnessOfNearestPointCB(actor, point, context), 0);
    user->models[0] = model;

    crush->softness_factor = 0.75f;
    model->vertices = vertices;
    model->nvertices = 2;
    vertices[0].p.v[0] = 1.f;
    vertices[0].p.v[2] = 0.5f;
    vertices[1].p.v[0] = 5.f;
    vertices[1].p.v[1] = 5.f;
    vertices[1].p.v[2] = 5.f;
    model->bounds.min.v[0] = model->bounds.min.v[1] = model->bounds.min.v[2] = -1.f;
    model->bounds.max.v[0] = model->bounds.max.v[1] = model->bounds.max.v[2] = 6.f;
    context_point->v[0] = 1.f; /* the point in actor space: context point - point = (1, 0, 0) */
    context->point = context_point;
    context->distance = 100.f;
    context->softness_factor = 0.f;
    ExpectInt("returns 0", (int)SoftnessOfNearestPointCB(actor, point, context), 0);
    ExpectNear("distance is the squared distance to the nearest vertex", context->distance, 0.25, 1e-5);
    ExpectNear("softness comes from the crush entry", context->softness_factor, 0.75, 1e-5);

    context->distance = 0.1f;
    context->softness_factor = 9.f;
    SoftnessOfNearestPointCB(actor, point, context);
    ExpectNear("a vertex that is not nearer leaves the distance", context->distance, 0.1, 1e-5);
    ExpectNear("and the softness", context->softness_factor, 9.0, 1e-5);

    model->bounds.min.v[0] = model->bounds.min.v[1] = model->bounds.min.v[2] = 0.f;
    model->bounds.max.v[0] = model->bounds.max.v[1] = model->bounds.max.v[2] = 0.f;
    vertices[0].p.v[0] = 1.f;
    vertices[0].p.v[2] = 0.f;
    context->distance = 0.5f;
    SoftnessOfNearestPointCB(actor, point, context);
    ExpectNear("a model whose bounds are too far away is skipped", context->distance, 0.5, 1e-5);
    ExpectNear("and the softness is untouched", context->softness_factor, 9.0, 1e-5);
}

/* RemoveCarFromCrushLists: drops every entry of the car from the seven crush/detach lists, keeping the
 * other entries' contents and order and fixing each list's count. Car pointers are compared as full
 * pointers (the arena is above 4 GiB on 64-bit targets). The first byte of an item outside the car
 * field is the tag that shows an item moved whole. */
static void P_FillList(void* pItems, size_t pItem_size, size_t pCar_offset, int pCount, tCar_spec* const* pCars) {
    tU8* items = pItems;
    int i;

    for (i = 0; i < pCount; i++) {
        memset(items + i * pItem_size, 0x40 + i, pItem_size);
        memcpy(items + i * pItem_size + pCar_offset, &pCars[i], sizeof(tCar_spec*));
    }
}

static int P_ListKept(const void* pItems, size_t pItem_size, size_t pCar_offset, int pCount, tCar_spec* pWant_car, const int* pWant_tags, int pWant_count) {
    const tU8* items = pItems;
    size_t tag_offset = pCar_offset == 0 ? pItem_size - 1 : 0;
    int i;

    if (pCount != pWant_count) {
        return 0;
    }
    for (i = 0; i < pCount; i++) {
        tCar_spec* car;

        memcpy(&car, items + i * pItem_size + pCar_offset, sizeof(car));
        if (car != pWant_car || items[i * pItem_size + tag_offset] != 0x40 + pWant_tags[i]) {
            return 0;
        }
    }
    return 1;
}

static void test_portable_remove_car_from_crush_lists(void) {
    tCar_spec* a;
    tCar_spec* b;
    tCar_spec* cars[4];
    static const int kept_tags[2] = { 1, 3 };

    P_ArenaReset();
    a = P_NEW(tCar_spec);
    b = P_NEW(tCar_spec);
    cars[0] = a;
    cars[1] = b;
    cars[2] = a;
    cars[3] = b;

    P_FillList(gNet_crush_detach_list, sizeof(gNet_crush_detach_list[0]), offsetof(tCrush_net_detach_list_item, car), 4, cars);
    gCount_net_crush_detach_list = 4;
    P_FillList(gNet_crush_semi_detach_bit_list, sizeof(gNet_crush_semi_detach_bit_list[0]), offsetof(tCrush_net_semi_detach_bit_list_item, car), 4, cars);
    gCount_net_crush_semi_detach_bit_list = 4;
    P_FillList(gNet_crush_full_detach_bit_list, sizeof(gNet_crush_full_detach_bit_list[0]), offsetof(tCrush_net_full_detach_bit_list_item, car), 4, cars);
    gCount_net_crush_full_detach_bit_list = 4;
    P_FillList(gNet_crush_reattach_bit_list, sizeof(gNet_crush_reattach_bit_list[0]), offsetof(tCrush_net_reattach_bit_list_item, car), 4, cars);
    gCount_net_crush_reattach_bit_list = 4;
    P_FillList(gCrush_detach_list, sizeof(gCrush_detach_list[0]), offsetof(tCrush_detach_list_item, car), 4, cars);
    gCount_crush_detach_list = 4;
    P_FillList(gToggled_doors, sizeof(gToggled_doors[0]), offsetof(tToggled_door, car), 4, cars);
    gCount_toggled_doors = 4;
    P_FillList(gCar_damage_crush_list, sizeof(gCar_damage_crush_list[0]), offsetof(tCar_damge_crush_list_item, car), 4, cars);
    gCount_car_damage_crush_list = 4;

    RemoveCarFromCrushLists(a);

    ExpectTrue("net detach list", P_ListKept(gNet_crush_detach_list, sizeof(gNet_crush_detach_list[0]), offsetof(tCrush_net_detach_list_item, car), gCount_net_crush_detach_list, b, kept_tags, 2));
    ExpectTrue("net semi detach bit list", P_ListKept(gNet_crush_semi_detach_bit_list, sizeof(gNet_crush_semi_detach_bit_list[0]), offsetof(tCrush_net_semi_detach_bit_list_item, car), gCount_net_crush_semi_detach_bit_list, b, kept_tags, 2));
    ExpectTrue("net full detach bit list", P_ListKept(gNet_crush_full_detach_bit_list, sizeof(gNet_crush_full_detach_bit_list[0]), offsetof(tCrush_net_full_detach_bit_list_item, car), gCount_net_crush_full_detach_bit_list, b, kept_tags, 2));
    ExpectTrue("net reattach bit list", P_ListKept(gNet_crush_reattach_bit_list, sizeof(gNet_crush_reattach_bit_list[0]), offsetof(tCrush_net_reattach_bit_list_item, car), gCount_net_crush_reattach_bit_list, b, kept_tags, 2));
    ExpectTrue("detach list", P_ListKept(gCrush_detach_list, sizeof(gCrush_detach_list[0]), offsetof(tCrush_detach_list_item, car), gCount_crush_detach_list, b, kept_tags, 2));
    ExpectTrue("toggled doors", P_ListKept(gToggled_doors, sizeof(gToggled_doors[0]), offsetof(tToggled_door, car), gCount_toggled_doors, b, kept_tags, 2));
    ExpectTrue("car damage crush list", P_ListKept(gCar_damage_crush_list, sizeof(gCar_damage_crush_list[0]), offsetof(tCar_damge_crush_list_item, car), gCount_car_damage_crush_list, b, kept_tags, 2));

    RemoveCarFromCrushLists(b);
    ExpectInt("removing the last car empties the net detach list", gCount_net_crush_detach_list, 0);
    ExpectInt("and the toggled doors", gCount_toggled_doors, 0);
    ExpectInt("and the car damage crush list", gCount_car_damage_crush_list, 0);
    gCount_net_crush_semi_detach_bit_list = 0;
    gCount_net_crush_full_detach_bit_list = 0;
    gCount_net_crush_reattach_bit_list = 0;
    gCount_crush_detach_list = 0;
}

/* QuantizeWithinBounds: picks a whole number of cells of about pQuant spanning [min, max] and snaps
 * *pValue to the nearest cell edge, returning 1; values whose cell is outside [0, count] are left
 * alone (return 0). "Nearest" rounds half away from zero via +-0.5 then truncation, so a value just
 * below min (within half a cell) still snaps to min. */
static void test_portable_quantize_within_bounds(void) {
    float* value;

    P_ArenaReset();
    value = (float*)P_Alloc(sizeof(float));

    *value = 3.7f;
    ExpectInt("in range", QuantizeWithinBounds(2.5f, 0.f, 10.f, value), 1);
    ExpectNear("snaps to the nearest multiple of 2.5", *value, 2.5, 1e-5);
    *value = 4.f;
    ExpectInt("in range, rounds up", QuantizeWithinBounds(2.5f, 0.f, 10.f, value), 1);
    ExpectNear("snaps up", *value, 5.0, 1e-5);
    *value = 10.f;
    ExpectInt("the max edge is allowed", QuantizeWithinBounds(2.5f, 0.f, 10.f, value), 1);
    ExpectNear("max stays", *value, 10.0, 1e-5);
    *value = -10.f;
    ExpectInt("far below the bounds", QuantizeWithinBounds(2.5f, 0.f, 10.f, value), 0);
    ExpectNear("value untouched", *value, -10.0, 1e-5);
    *value = 20.f;
    ExpectInt("far above the bounds", QuantizeWithinBounds(2.5f, 0.f, 10.f, value), 0);
    ExpectNear("value untouched", *value, 20.0, 1e-5);
    *value = -0.3f;
    ExpectInt("just below min still snaps (truncation toward zero)", QuantizeWithinBounds(2.5f, 0.f, 10.f, value), 1);
    ExpectNear("to min", *value, 0.0, 1e-5);
    *value = 0.8f;
    ExpectInt("a quantum larger than the range gives one cell", QuantizeWithinBounds(5.f, 0.f, 1.f, value), 1);
    ExpectNear("rounds to the far edge", *value, 1.0, 1e-5);
}

/* ARApplyFlap: adds the angle to the flap's accumulated angle, then rebuilds the flap actor's matrix:
 * translate the hinge vertex to the origin, rotate about the hinge axis (a degenerate axis falls back
 * to x), translate to the parent's attach vertex. Nothing happens without crush or flap data. */
typedef struct {
    br_actor* actor;
    br_actor* parent;
    tCar_crush_flap_data* flap;
    tCar_crush_buffer_entry* crush;
    tUser_crush_data* user;
} tP_flap_set;

static void P_MakeFlap(tP_flap_set* pSet) {
    tUser_crush_data* parent_user;
    br_model* model;
    br_model* parent_model;
    br_vertex* vertices;
    br_vertex* parent_vertices;

    pSet->actor = P_NEW(br_actor);
    pSet->parent = P_NEW(br_actor);
    pSet->user = P_NEW(tUser_crush_data);
    parent_user = P_NEW(tUser_crush_data);
    pSet->crush = P_NEW(tCar_crush_buffer_entry);
    pSet->flap = P_NEW(tCar_crush_flap_data);
    model = P_NEW(br_model);
    parent_model = P_NEW(br_model);
    vertices = (br_vertex*)P_Alloc(2 * sizeof(br_vertex));
    parent_vertices = (br_vertex*)P_Alloc(2 * sizeof(br_vertex));

    pSet->actor->user = pSet->user;
    pSet->actor->parent = pSet->parent;
    pSet->parent->user = parent_user;
    pSet->user->models[0] = model;
    pSet->user->crush_data = pSet->crush;
    pSet->crush->flap_data = pSet->flap;
    parent_user->models[0] = parent_model;
    model->vertices = vertices;
    parent_model->vertices = parent_vertices;
    vertices[0].p.v[0] = 0.f;
    vertices[1].p.v[1] = 1.f;
    parent_vertices[0].p.v[0] = 5.f;
    parent_vertices[0].p.v[1] = 6.f;
    parent_vertices[0].p.v[2] = 7.f;
    pSet->flap->hinge0 = 0;
    pSet->flap->hinge1 = 1;
    pSet->flap->field_0xc = 0;
    BrMatrix34Identity(&pSet->actor->t.t.mat);
}

static void test_portable_ar_apply_flap(void) {
    tP_flap_set set;
    br_matrix34 before;

    P_ArenaReset();
    P_MakeFlap(&set);

    ARApplyFlap(set.actor, 0x4000);
    ExpectInt("the angle is accumulated", set.flap->field_0x4, 0x4000);
    ExpectNear("attach point x", set.actor->t.t.mat.m[3][0], 5.0, 1e-5);
    ExpectNear("attach point y", set.actor->t.t.mat.m[3][1], 6.0, 1e-5);
    ExpectNear("attach point z", set.actor->t.t.mat.m[3][2], 7.0, 1e-5);
    ExpectNear("a quarter turn about y: m00", set.actor->t.t.mat.m[0][0], 0.0, 1e-5);
    ExpectNear("a quarter turn about y: m11", set.actor->t.t.mat.m[1][1], 1.0, 1e-5);
    ExpectNear("a quarter turn about y: |m02|", fabs(set.actor->t.t.mat.m[0][2]), 1.0, 1e-5);

    ARApplyFlap(set.actor, 0x4000);
    ExpectInt("the angle keeps accumulating", set.flap->field_0x4, 0x8000);
    ExpectNear("a half turn about y: m00", set.actor->t.t.mat.m[0][0], -1.0, 1e-5);

    set.flap->hinge1 = set.flap->hinge0;
    ARApplyFlap(set.actor, 0);
    ExpectNear("a degenerate hinge falls back to the x axis (m00 stays 1)", set.actor->t.t.mat.m[0][0], 1.0, 1e-5);

    memcpy(&before, &set.actor->t.t.mat, sizeof(before));
    set.crush->flap_data = NULL;
    ARApplyFlap(set.actor, 0x1000);
    ExpectTrue("no flap data leaves the matrix", memcmp(&before, &set.actor->t.t.mat, sizeof(before)) == 0);
    set.user->crush_data = NULL;
    ARApplyFlap(set.actor, 0x1000);
    ExpectTrue("no crush data leaves the matrix", memcmp(&before, &set.actor->t.t.mat, sizeof(before)) == 0);
    set.actor->user = NULL;
    ARApplyFlap(set.actor, 0x1000);
    ExpectTrue("no user data leaves the matrix", memcmp(&before, &set.actor->t.t.mat, sizeof(before)) == 0);
}

/* FUN_00433b90: shifts every vertex so the model's bounds centre lands on pOffset, then marks the model
 * as needing a rebuild: sets BR_MODF_CUSTOM with JitModelUpdate as the callback, or - when the model
 * is already custom and has a user word - sets that word to 1 and leaves the callback alone. */
static void test_portable_recentre_model(void) {
    br_model* model;
    br_vertex* vertices;
    br_vector3 offset;
    int* changed;

    P_ArenaReset();
    model = P_NEW(br_model);
    vertices = (br_vertex*)P_Alloc(2 * sizeof(br_vertex));
    changed = (int*)P_Alloc(sizeof(int));
    model->vertices = vertices;
    model->nvertices = 2;
    vertices[1].p.v[0] = 2.f;
    vertices[1].p.v[1] = 4.f;
    vertices[1].p.v[2] = 6.f;
    model->bounds.max.v[0] = 2.f;
    model->bounds.max.v[1] = 4.f;
    model->bounds.max.v[2] = 6.f;
    offset.v[0] = offset.v[1] = offset.v[2] = 10.f;

    FUN_00433b90(model, &offset);
    ExpectNear("vertex 0 x", vertices[0].p.v[0], 9.0, 1e-5);
    ExpectNear("vertex 0 y", vertices[0].p.v[1], 8.0, 1e-5);
    ExpectNear("vertex 0 z", vertices[0].p.v[2], 7.0, 1e-5);
    ExpectNear("vertex 1 x", vertices[1].p.v[0], 11.0, 1e-5);
    ExpectNear("vertex 1 y", vertices[1].p.v[1], 12.0, 1e-5);
    ExpectNear("vertex 1 z", vertices[1].p.v[2], 13.0, 1e-5);
    ExpectInt("the model becomes custom", (model->flags & BR_MODF_CUSTOM) != 0, 1);
    ExpectPtr("with the jit update as callback", (const void*)model->custom, (const void*)JitModelUpdate);

    model->custom = NULL;
    model->user = changed;
    FUN_00433b90(model, &offset);
    ExpectInt("an already custom model with a user word gets it set", *changed, 1);
    ExpectPtr("and keeps its callback", (const void*)model->custom, NULL);
}

/* ComputeSplitEdgeIntersections: the two points where a split plane's +-epsilon offsets cut the edge
 * between a point on the positive side and one on the negative side: t = (d+ -+ eps) / (d+ - d-)
 * along the edge from the positive point. The positive-side cut lies strictly nearer the positive
 * point than the negative-side cut. */
static void test_portable_compute_split_edge_intersections(void) {
    br_vector3* out;
    br_vector3* in;
    double eps = gFLOAT_00589aa0;
    double t_pos;
    double t_neg;

    P_ArenaReset();
    out = (br_vector3*)P_Alloc(2 * sizeof(br_vector3));
    in = (br_vector3*)P_Alloc(2 * sizeof(br_vector3));
    in[0].v[0] = 0.f; /* positive point */
    in[0].v[1] = 0.f;
    in[0].v[2] = 0.f;
    in[1].v[0] = 4.f; /* negative point */
    in[1].v[1] = 8.f;
    in[1].v[2] = 12.f;

    ComputeSplitEdgeIntersections(&out[0], &out[1], &in[0], &in[1], 1.f, -1.f);
    t_pos = (1.0 - eps) / 2.0;
    t_neg = (1.0 + eps) / 2.0;
    ExpectNear("positive cut x", out[0].v[0], 4.0 * t_pos, 1e-5);
    ExpectNear("positive cut y", out[0].v[1], 8.0 * t_pos, 1e-5);
    ExpectNear("positive cut z", out[0].v[2], 12.0 * t_pos, 1e-5);
    ExpectNear("negative cut x", out[1].v[0], 4.0 * t_neg, 1e-5);
    ExpectNear("negative cut y", out[1].v[1], 8.0 * t_neg, 1e-5);
    ExpectNear("negative cut z", out[1].v[2], 12.0 * t_neg, 1e-5);
    ExpectTrue("the positive cut is nearer the positive point", out[0].v[0] < out[1].v[0]);
    ExpectTrue("the offsets are the +- epsilon of the signed distance", gFLOAT_00589aa4 == -gFLOAT_00589aa0);
}

/* MungeSmashEdgeTriggers: once per physics tick, zeroes every track-smashable's trigger time
 * (field_0x10) that is set and differs from pTime; a second call in the same tick does nothing. The
 * specs array and its 0x2e0-byte stride are walked as typed items. */
static void test_portable_munge_smash_edge_triggers(void) {
    tSmashable_item_spec* items;
    tSmashable_item_spec* saved_items = gTrack_smashable_environment_specs;
    int saved_count = gCount_track_smashable_environment_specs;
    tU32 saved_tick = gPHIL_last_physics_tick;
    tU32 saved_last = gLast_munge_smash_edge_triggers;

    P_ArenaReset();
    items = (tSmashable_item_spec*)P_Alloc(4 * sizeof(tSmashable_item_spec));
    items[0].field_0x10 = 0;
    items[1].field_0x10 = 50;
    items[2].field_0x10 = 77;
    items[3].field_0x10 = 88; /* beyond the count */
    gTrack_smashable_environment_specs = items;
    gCount_track_smashable_environment_specs = 3;
    gPHIL_last_physics_tick = 100;
    gLast_munge_smash_edge_triggers = 99;

    MungeSmashEdgeTriggers(50);
    ExpectInt("an unset trigger stays unset", (long)items[0].field_0x10, 0);
    ExpectInt("a trigger equal to the time is kept", (long)items[1].field_0x10, 50);
    ExpectInt("a stale trigger is cleared", (long)items[2].field_0x10, 0);
    ExpectInt("items past the count are untouched", (long)items[3].field_0x10, 88);
    ExpectInt("the tick is remembered", (long)gLast_munge_smash_edge_triggers, 100);

    items[2].field_0x10 = 66;
    MungeSmashEdgeTriggers(50);
    ExpectInt("a second call in the same tick does nothing", (long)items[2].field_0x10, 66);

    gTrack_smashable_environment_specs = saved_items;
    gCount_track_smashable_environment_specs = saved_count;
    gPHIL_last_physics_tick = saved_tick;
    gLast_munge_smash_edge_triggers = saved_last;
}

/* FUN_004eff30 (fragment flight, ending in DoFragMovement's render-style choice): with a positive
 * delta time and the fragment not frozen (field_0x34 == 0) the actor moves by -v * dt * (-1/WORLD_SCALE)
 * (x and z) with gravity pulling y, v.y loses g * 9.8 * dt, and a spin of at least 1e-4 rad per tick
 * rotates the matrix about omega while keeping the translation. The actor is visible (faces) while
 * time < field_0x10 and hidden otherwise. */
static void test_portable_fragment_flight(void) {
    tSmash_vertex* fragment;
    br_actor* actor;
    float saved_gravity = gGravity_multiplier;
    double dt;

    P_ArenaReset();
    fragment = P_NEW(tSmash_vertex);
    actor = P_NEW(br_actor);
    fragment->actor = actor;
    fragment->field_0x10 = 1000;
    BrMatrix34Identity(&actor->t.t.mat);
    actor->t.t.translate.t.v[0] = 1.f;
    actor->t.t.translate.t.v[1] = 2.f;
    actor->t.t.translate.t.v[2] = 3.f;
    fragment->v.v[0] = 10.f;
    fragment->v.v[1] = 20.f;
    fragment->v.v[2] = -30.f;
    gGravity_multiplier = 2.f;
    dt = 10.0 * 0.001;

    FUN_004eff30(fragment, 500, 10.f);
    ExpectNear("x moves along the velocity", actor->t.t.translate.t.v[0], 1.0 + 10.0 * dt / 6.9, 1e-5);
    ExpectNear("y follows the velocity and gravity", actor->t.t.translate.t.v[1], 2.0 + (20.0 * dt - 2.0 * dt * dt * 4.9) / 6.9, 1e-5);
    ExpectNear("z moves along the velocity", actor->t.t.translate.t.v[2], 3.0 - 30.0 * dt / 6.9, 1e-5);
    ExpectNear("gravity lowers the vertical velocity", fragment->v.v[1], 20.0 - dt * 2.0 * 9.8, 1e-5);
    ExpectInt("a fragment still within its time is drawn", actor->render_style, BR_RSTYLE_FACES);
    ExpectNear("no spin keeps the matrix", actor->t.t.mat.m[0][0], 1.0, 1e-5);

    FUN_004eff30(fragment, 1000, 10.f);
    ExpectInt("an expired fragment is hidden", actor->render_style, BR_RSTYLE_NONE);

    fragment->field_0x34 = 1;
    actor->t.t.translate.t.v[0] = 1.f;
    FUN_004eff30(fragment, 500, 10.f);
    ExpectNear("a frozen fragment does not move", actor->t.t.translate.t.v[0], 1.0, 1e-5);

    fragment->field_0x34 = 0;
    actor->t.t.translate.t.v[0] = 1.f;
    FUN_004eff30(fragment, 500, 0.f);
    ExpectNear("zero delta time does not move it either", actor->t.t.translate.t.v[0], 1.0, 1e-5);

    fragment->v.v[0] = fragment->v.v[1] = fragment->v.v[2] = 0.f;
    fragment->omega.v[1] = (float)(1.5707963267948966 / dt); /* a quarter turn about y this tick */
    actor->t.t.translate.t.v[0] = 1.f;
    actor->t.t.translate.t.v[1] = 2.f;
    actor->t.t.translate.t.v[2] = 3.f;
    gGravity_multiplier = 0.f;
    FUN_004eff30(fragment, 500, 10.f);
    ExpectNear("spin keeps the translation (x)", actor->t.t.translate.t.v[0], 1.0, 1e-5);
    ExpectNear("spin keeps the translation (y)", actor->t.t.translate.t.v[1], 2.0, 1e-5);
    ExpectNear("spin keeps the translation (z)", actor->t.t.translate.t.v[2], 3.0, 1e-5);
    ExpectTrue("a quarter turn about y rotates the matrix", fabs(actor->t.t.mat.m[0][0]) < 1e-2 && fabs(fabs(actor->t.t.mat.m[0][2]) - 1.0) < 1e-2);
    gGravity_multiplier = saved_gravity;
}

#define LEAF_PORTABLE_TESTS \
    { "portable_average_crush_level", test_portable_average_crush_level }, \
    { "portable_car_overall_bounds_min_y", test_portable_car_overall_bounds_min_y }, \
    { "portable_set_car_susp_give_and_height", test_portable_set_car_susp_give_and_height }, \
    { "portable_calc_graphical_wheel_stuff", test_portable_calc_graphical_wheel_stuff }, \
    { "portable_control_car1_steering", test_portable_control_car1_steering }, \
    { "portable_control_car2_steering", test_portable_control_car2_steering }, \
    { "portable_control_car3_steering", test_portable_control_car3_steering }, \
    { "portable_control_car4_steering", test_portable_control_car4_steering }, \
    { "portable_control_car5_steering", test_portable_control_car5_steering }, \
    { "portable_calc_engine_force", test_portable_calc_engine_force }, \
    { "portable_find_nearest_vertex", test_portable_find_nearest_vertex }, \
    { "portable_smash_uv_solve", test_portable_smash_uv_solve }, \
    { "portable_softness_of_nearest_point", test_portable_softness_of_nearest_point }, \
    { "portable_remove_car_from_crush_lists", test_portable_remove_car_from_crush_lists }, \
    { "portable_quantize_within_bounds", test_portable_quantize_within_bounds }, \
    { "portable_ar_apply_flap", test_portable_ar_apply_flap }, \
    { "portable_recentre_model", test_portable_recentre_model }, \
    { "portable_compute_split_edge_intersections", test_portable_compute_split_edge_intersections }, \
    { "portable_munge_smash_edge_triggers", test_portable_munge_smash_edge_triggers }, \
    { "portable_fragment_flight", test_portable_fragment_flight }
