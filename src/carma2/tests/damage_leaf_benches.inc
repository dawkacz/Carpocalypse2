/* C-vs-original-asm benches of the small car.c / crush.c / crush1.c / flap.c / smashing.c routines
 * (asm_damage_leaves.c, regenerate with regen_asm_damage_leaves.sh).
 *
 * Included by damage_tests.c inside its _M_IX86 section, after the helpers (Next/FRand/RunTest/...).
 * Every test builds one random world, runs the C on a copy and the original asm on another copy and
 * compares the two worlds word by word (floats within 1e-4 relative, see SameWorld).
 *
 * STATUS: written without CARMA2_HW.EXE and without an x86 MSVC toolchain. These benches have not been
 * compiled or run on x86; the offsets they rely on are asserted below so a layout mistake breaks the
 * build instead of the comparison. Run `c2_damage_tests` from a Windows x86 build to verify them.
 */

#define LEAF_ASSERT(name, cond) typedef char leaf_assert_##name[(cond) ? 1 : -1]

/* the struct offsets the original asm hard-codes (tCar_spec is 32-bit here) */
LEAF_ASSERT(car_collision_info, offsetof(tCar_spec, collision_info) == 0x8);
LEAF_ASSERT(car_keys, offsetof(tCar_spec, keys) == 0x12d0);
LEAF_ASSERT(car_curvature, offsetof(tCar_spec, curvature) == 0x1254);
LEAF_ASSERT(car_maxcurve, offsetof(tCar_spec, maxcurve) == 0x1258);
LEAF_ASSERT(car_turn_speed, offsetof(tCar_spec, turn_speed) == 0x125c);
LEAF_ASSERT(car_acc_force, offsetof(tCar_spec, acc_force) == 0x12b8);
LEAF_ASSERT(vertex_size, sizeof(br_vertex) == 0x28);
LEAF_ASSERT(item_spec_size, sizeof(tSmashable_item_spec) == 0x2e0);
LEAF_ASSERT(item_spec_field_0x10, offsetof(tSmashable_item_spec, field_0x10) == 0x10);
LEAF_ASSERT(user_crush_data_crush, offsetof(tUser_crush_data, crush_data) == 0x8);
LEAF_ASSERT(crush_entry_softness, offsetof(tCar_crush_buffer_entry, softness_factor) == 0x28);
LEAF_ASSERT(crush_entry_flap, offsetof(tCar_crush_buffer_entry, flap_data) == 0x30);
LEAF_ASSERT(flap_hinge0, offsetof(tCar_crush_flap_data, hinge0) == 0xa);
LEAF_ASSERT(flap_hinge1, offsetof(tCar_crush_flap_data, hinge1) == 0xe);
LEAF_ASSERT(smash_vertex_field_0x34, offsetof(tSmash_vertex, field_0x34) == 0x34);
LEAF_ASSERT(smash_vertex_field_0x10, offsetof(tSmash_vertex, field_0x10) == 0x10);

/* FUN_004f3740 is declared in damage_leaf_portable.inc, which comes first. */

/* ---- the original asm, called with the original register arguments (asm_damage_leaves.c) ---- */
int CALL_ASM_ControlCar1(tCar_spec* pCar, int pUnused, float pDt);
int CALL_ASM_ControlCar2(tCar_spec* pCar, int pUnused, float pDt);
int CALL_ASM_ControlCar3(tCar_spec* pCar, int pUnused, float pDt);
int CALL_ASM_ControlCar4(tCar_spec* pCar, int pUnused, float pDt);
int CALL_ASM_ControlCar5(tCar_spec* pCar, int pUnused, float pDt);
int CALL_ASM_CalcEngineForce(tCar_spec* pCar, int pUnused, float pDt);
int CALL_ASM_SetCarSuspGiveAndHeight(tCar_spec* pCar, int pUnused, float pFront_give_factor, float pRear_give_factor, float pDamping_factor, float pExtra_front_height, float pExtra_rear_height);
int CALL_ASM_CalcGraphicalWheelStuff(tCar_spec* pCar);
float CALL_ASM_GetCarOverallBoundsMinY(tCar_spec* pCar);
int CALL_ASM_FindNearestVertex(br_vector3* pPoint, const br_model* pModel);
int CALL_ASM_FUN_004f3740(const int* pIndices, const float* pTransform, const float* pPoint, float* pResult);
int CALL_ASM_GetAverageCrushLevel(tCar_spec* pCar);
int CALL_ASM_SoftnessOfNearestPointCB(br_actor* pActor, br_vector3* pPoint, void* pData);
int CALL_ASM_RemoveCarFromCrushLists(tCar_spec* pCar);
int CALL_ASM_QuantizeWithinBounds(float* pValue, int pUnused, float pQuant, float pMin, float pMax);
int CALL_ASM_ARApplyFlap(br_actor* pActor, int pAngle);
int CALL_ASM_FUN_00433b90(br_model* pModel, const br_vector3* pOffset);
int CALL_ASM_ComputeSplitEdgeIntersections(br_vector3* pPositive_intersection, br_vector3* pNegative_intersection, const br_vector3* pPositive_point, const br_vector3* pNegative_point, float pPositive_distance, float pNegative_distance);
int CALL_ASM_MungeSmashEdgeTriggers(tU32 pTime);
int CALL_ASM_FUN_004eff30(tSmash_vertex* pFragment, tU32 pTime, float pDelta_time);

extern tSmashable_item_spec* gTrack_smashable_environment_specs;
extern int gCount_track_smashable_environment_specs;
extern tU32 gLast_munge_smash_edge_triggers;
extern float gGravity_multiplier;
extern float gPower_starting_value[100];
extern int gCount_net_crush_detach_list;
extern int gCount_net_crush_semi_detach_bit_list;
extern int gCount_net_crush_full_detach_bit_list;
extern int gCount_net_crush_reattach_bit_list;
extern int gCount_car_damage_crush_list;
extern tCrush_net_detach_list_item gNet_crush_detach_list[8];
extern tCrush_net_semi_detach_bit_list_item gNet_crush_semi_detach_bit_list[8];
extern tCrush_net_full_detach_bit_list_item gNet_crush_full_detach_bit_list[8];
extern tCrush_net_reattach_bit_list_item gNet_crush_reattach_bit_list[8];
extern tCar_damge_crush_list_item gCar_damage_crush_list[8];

/* ========================================================================================== */
/* Steering and engine: ControlCar1..5, CalcEngineForce                                       */
/* ========================================================================================== */

/* One world for all six: the driving state of a car and the physics object it reads. */
typedef struct {
    tCar_spec car;
    tPhysics_object col;
    float dt;
} tCtl_world;
static const tMember gCtl_members[] = {
    MEMBER(tCtl_world, car.acc_force), MEMBER(tCtl_world, car.curvature), MEMBER(tCtl_world, car.turn_speed),
    MEMBER(tCtl_world, car.keys), MEMBER(tCtl_world, car.revs), MEMBER(tCtl_world, car.gear),
    MEMBER(tCtl_world, car.torque), MEMBER(tCtl_world, car.brake_force), MEMBER(tCtl_world, car.joystick),
    MEMBER(tCtl_world, car), MEMBER(tCtl_world, col), { NULL }
};

/* a random value, exactly 0 one time in 4 (the code tests for it) */
static float FRandOrZero(float pLo, float pHi) {
    return Chance(25) ? 0.f : FRand(pLo, pHi);
}

/* Fills the driving inputs. Keys and joystick values cover every combination; the speeds include
 * exact zeros (BrVector3Length of nothing, "turn_speed != 0", "revs == 0"). */
static void BuildCtl(void* p) {
    tCtl_world* w = p;
    tU32 keys;
    int i;

    memset(w, 0, sizeof(*w));
    w->car.collision_info = &w->col;
    keys = (tU32)Next() & 0x1fff0000u;
    memcpy(&w->car.keys, &keys, sizeof(keys));
    w->car.joystick.left = Chance(50) ? -1 : IRand(0, 65535);
    w->car.joystick.right = Chance(50) ? -1 : IRand(0, 65535);
    w->car.joystick.acc = Chance(50) ? -1 : IRand(0, 65535);
    w->car.joystick.dec = Chance(50) ? -1 : IRand(0, 65535);
    w->car.curvature = FRandOrZero(-1.2f, 1.2f);
    w->car.maxcurve = FRand(.05f, 1.f);
    w->car.turn_speed = FRandOrZero(-.3f, .3f);
    w->car.acc_force = FRand(-1.f, 1.f);
    w->car.revs = FRandOrZero(0.f, 7000.f);
    w->car.target_revs = Chance(20) ? w->car.revs : FRand(0.f, 7000.f);
    w->car.gear = IRand(-1, 5);
    w->car.torque = FRand(-1.f, 1.f);
    w->car.brake_force = FRandOrZero(0.f, 5.f);
    w->car.initial_brake = FRand(.5f, 5.f);
    w->car.brake_increase = FRand(.5f, 5.f);
    w->car.force_torque_ratio = FRand(.5f, 5.f);
    w->car.speed_revs_ratio = FRand(.5f, 5.f);
    w->car.traction_control = IRand(0, 1);
    w->car.power_up_levels[1] = IRand(0, 9);
    w->car.field_0x4d4 = IRand(1, 3);
    for (i = 0; i < 12; i++) {
        w->car.damage_units[i].damage_level = IRand(0, 100);
    }
    for (i = 0; i < 10; i++) {
        gPower_starting_value[i] = FRand(.8f, 2.f);
    }
    w->col.M = FRand(.5f, 3.f);
    if (!Chance(15)) {
        RandVec(&w->col.v, -20.f, 20.f);
    }
    w->col.omega.v[1] = FRandOrZero(-.05f, .05f);
    w->col.velocity_car_space.v[2] = FRand(-5.f, 5.f);
    w->dt = FRand(.001f, .1f);
}

static int g_ctl_which; /* 1..5: ControlCar<n>, 6: CalcEngineForce */

static void RunCtl(void* p, int pAsm) {
    tCtl_world* w = p;

    if (pAsm) {
        switch (g_ctl_which) {
        case 1: CALL_ASM_ControlCar1(&w->car, 0, w->dt); break;
        case 2: CALL_ASM_ControlCar2(&w->car, 0, w->dt); break;
        case 3: CALL_ASM_ControlCar3(&w->car, 0, w->dt); break;
        case 4: CALL_ASM_ControlCar4(&w->car, 0, w->dt); break;
        case 5: CALL_ASM_ControlCar5(&w->car, 0, w->dt); break;
        default: CALL_ASM_CalcEngineForce(&w->car, 0, w->dt); break;
        }
    } else {
        switch (g_ctl_which) {
        case 1: ControlCar1(&w->car, 0, w->dt); break;
        case 2: ControlCar2(&w->car, 0, w->dt); break;
        case 3: ControlCar3(&w->car, 0, w->dt); break;
        case 4: ControlCar4(&w->car, 0, w->dt); break;
        case 5: ControlCar5(&w->car, 0, w->dt); break;
        default: CalcEngineForce(&w->car, w->dt); break;
        }
    }
}

static void RunCtlTest(int pWhich) {
    static tCtl_world w, snap, res;
    g_ctl_which = pWhich;
    RunTest(&w, &snap, &res, sizeof(w), gCtl_members, BuildCtl, RunCtl);
}

/* Invariant: each steering model leaves the same curvature, turn speed and acceleration force as the original. */
static void test_control_car1_matches_original(void) { RunCtlTest(1); }
static void test_control_car2_matches_original(void) { RunCtlTest(2); }
static void test_control_car3_matches_original(void) { RunCtlTest(3); }
static void test_control_car4_matches_original(void) { RunCtlTest(4); }
static void test_control_car5_matches_original(void) { RunCtlTest(5); }
/* Invariant: gear flipping, torque, brake force, revs and acceleration force match the original. */
static void test_calc_engine_force_matches_original(void) { RunCtlTest(6); }

/* ========================================================================================== */
/* SetCarSuspGiveAndHeight, GetCarOverallBoundsMinY                                           */
/* ========================================================================================== */

typedef struct {
    tCar_spec car;
    tPhysics_object col;
    float arg[5]; /* front give, rear give, damping, extra front height, extra rear height */
    float min_y;  /* GetCarOverallBoundsMinY's result */
} tSusp_world;
static const tMember gSusp_members[] = {
    MEMBER(tSusp_world, car.sk), MEMBER(tSusp_world, car.sb), MEMBER(tSusp_world, car.susp_height),
    MEMBER(tSusp_world, car), MEMBER(tSusp_world, col), MEMBER(tSusp_world, min_y), { NULL }
};

static void BuildSusp(void* p) {
    tSusp_world* w = p;
    int i;

    memset(w, 0, sizeof(*w));
    w->car.collision_info = &w->col;
    for (i = 0; i < 4; i++) {
        RandVec(&w->car.wpos[i], -3.f, 3.f);
    }
    /* the front and rear wheels sit on either side of the centre of mass along z */
    w->car.centre_of_mass_world_scale.v[2] = FRand(-.5f, .5f);
    w->car.wpos[0].v[2] = w->car.centre_of_mass_world_scale.v[2] + FRand(.3f, 3.f);
    w->car.wpos[2].v[2] = w->car.centre_of_mass_world_scale.v[2] - FRand(.3f, 3.f);
    w->car.susp_give = FRand(.01f, .5f);
    w->car.steerable_suspension_give = FRand(.01f, .5f);
    w->car.damping = FRand(.1f, 2.f);
    w->car.ride_height = FRand(0.f, .5f);
    w->car.susp_height[0] = FRand(0.f, .5f);
    w->car.susp_height[1] = FRand(0.f, .5f);
    w->col.M = FRand(.5f, 3.f);
    RandBox(&w->col.bb1, -3.f, 3.f);
    RandBox(&w->col.bb2, -3.f, 3.f);
    for (i = 0; i < 5; i++) {
        w->arg[i] = i < 3 ? FRand(.2f, 2.f) : FRand(0.f, .3f);
    }
}

static void RunSusp(void* p, int pAsm) {
    tSusp_world* w = p;

    if (pAsm) {
        CALL_ASM_SetCarSuspGiveAndHeight(&w->car, 0, w->arg[0], w->arg[1], w->arg[2], w->arg[3], w->arg[4]);
    } else {
        SetCarSuspGiveAndHeight(&w->car, w->arg[0], w->arg[1], w->arg[2], w->arg[3], w->arg[4]);
    }
}

/* Invariant: spring and damper constants, suspension heights and bb2.min.y match the original. */
static void test_set_car_susp_give_and_height_matches_original(void) {
    static tSusp_world w, snap, res;
    RunTest(&w, &snap, &res, sizeof(w), gSusp_members, BuildSusp, RunSusp);
}

static void RunMinY(void* p, int pAsm) {
    tSusp_world* w = p;

    w->min_y = pAsm ? CALL_ASM_GetCarOverallBoundsMinY(&w->car) : GetCarOverallBoundsMinY(&w->car);
}

/* Invariant: the lowest of the bounds floor and the two axle heights is the original's. */
static void test_get_car_overall_bounds_min_y_matches_original(void) {
    static tSusp_world w, snap, res;
    RunTest(&w, &snap, &res, sizeof(w), gSusp_members, BuildSusp, RunMinY);
}

/* ========================================================================================== */
/* CalcGraphicalWheelStuff (and the piping call it ends with)                                 */
/* ========================================================================================== */

typedef struct {
    tCar_spec car;
    int pipe_calls;     /* times PipeSingleGraphicalWheelStuff was called */
    tU32 piped_car;     /* what it was called with */
} tWheel_world;
static const tMember gWheel_members[] = {
    MEMBER(tWheel_world, car.curvature), MEMBER(tWheel_world, car), MEMBER(tWheel_world, pipe_calls),
    MEMBER(tWheel_world, piped_car), { NULL }
};

static int g_wheel_calls;
static tCar_spec* g_wheel_car;
/* Stands in for PipeSingleGraphicalWheelStuff, which needs a whole piping session. */
static void Rec_PipeSingleGraphicalWheelStuff(tCar_spec* pCar) {
    g_wheel_calls++;
    g_wheel_car = pCar;
}

static void BuildWheel(void* p) {
    tWheel_world* w = p;
    int i;

    memset(w, 0, sizeof(*w));
    for (i = 0; i < 4; i++) {
        RandVec(&w->car.wpos[i], -3.f, 3.f);
        w->car.oldd[i] = FRand(-3.f, 3.f);
    }
    w->car.field_0x1260 = FRand(-1.f, 1.f);
    w->car.curvature = FRand(-1.f, 1.f);
}

static void RunWheel(void* p, int pAsm) {
    tWheel_world* w = p;

    g_wheel_calls = 0;
    g_wheel_car = NULL;
    if (pAsm) {
        CALL_ASM_CalcGraphicalWheelStuff(&w->car);
    } else {
        CalcGraphicalWheelStuff(&w->car);
    }
    w->pipe_calls = g_wheel_calls;
    w->piped_car = (tU32)(uintptr_t)g_wheel_car;
}

/* Invariant: the steering angle and the four suspension positions match, and the car is piped once. */
static void test_calc_graphical_wheel_stuff_matches_original(void) {
    static tWheel_world w, snap, res;
    tRedirect redirect;

    Redirect(&redirect, (void*)PipeSingleGraphicalWheelStuff, (void*)Rec_PipeSingleGraphicalWheelStuff);
    RunTest(&w, &snap, &res, sizeof(w), gWheel_members, BuildWheel, RunWheel);
    Restore(&redirect);
}

/* ========================================================================================== */
/* FindNearestVertex                                                                          */
/* ========================================================================================== */

typedef struct {
    br_model model;
    br_vertex vertices[16];
    br_vector3 point;
    int result;
} tNearest_world;
static const tMember gNearest_members[] = {
    MEMBER(tNearest_world, point), MEMBER(tNearest_world, result), MEMBER(tNearest_world, model), { NULL }
};

static void BuildNearest(void* p) {
    tNearest_world* w = p;
    int i;

    memset(w, 0, sizeof(*w));
    w->model.vertices = w->vertices;
    w->model.nvertices = (br_uint_16)IRand(0, 16);
    for (i = 0; i < 16; i++) {
        RandVec(&w->vertices[i].p, -2.f, 2.f);
    }
    /* equal distances: the first vertex keeps the title */
    if (w->model.nvertices > 2 && Chance(25)) {
        w->vertices[IRand(1, w->model.nvertices - 1)].p = w->vertices[0].p;
    }
    RandVec(&w->point, -2.f, 2.f);
}

static void RunNearest(void* p, int pAsm) {
    tNearest_world* w = p;

    w->result = pAsm ? (int)(tU16)CALL_ASM_FindNearestVertex(&w->point, &w->model) : (int)FindNearestVertex(&w->point, &w->model);
}

/* Invariant: the index of the closest vertex (the first one on ties, 0 for an empty model) matches. */
static void test_find_nearest_vertex_matches_original(void) {
    static tNearest_world w, snap, res;
    RunTest(&w, &snap, &res, sizeof(w), gNearest_members, BuildNearest, RunNearest);
}

/* ========================================================================================== */
/* FUN_004f3740: solving a point's uv coordinates on a smashable triangle's plane             */
/* ========================================================================================== */

typedef struct {
    tSmash_uv_map uv;
    float transform[12];
    float point[2];
    float result[3];
} tUv_world;
static const tMember gUv_members[] = {
    MEMBER(tUv_world, uv), MEMBER(tUv_world, transform), MEMBER(tUv_world, point), MEMBER(tUv_world, result), { NULL }
};

static void BuildUv(void* p) {
    tUv_world* w = p;
    int a, b, i;

    memset(w, 0, sizeof(*w));
    /* the axes are a permutation of 0..2: two projection axes and the dropped one */
    w->uv.axis[0] = IRand(0, 2);
    do {
        w->uv.axis[1] = IRand(0, 2);
    } while (w->uv.axis[1] == w->uv.axis[0]);
    w->uv.axis[2] = 3 - w->uv.axis[0] - w->uv.axis[1];
    for (i = 0; i < 4; i++) {
        w->uv.plane[i] = FRand(-1.f, 1.f);
    }
    if (fabsf(w->uv.plane[w->uv.axis[2]]) < .1f) {
        w->uv.plane[w->uv.axis[2]] = .5f;
    }
    for (i = 0; i < 12; i++) {
        w->transform[i] = FRand(-1.f, 1.f);
    }
    /* the 2x2 system must be solvable */
    for (a = 0; a < 1000; a++) {
        float det = w->transform[10] * w->transform[7] - w->transform[9] * w->transform[8];
        if (fabsf(det) > .1f) {
            break;
        }
        w->transform[7] = FRand(-1.f, 1.f);
        w->transform[8] = FRand(-1.f, 1.f);
        w->transform[9] = FRand(-1.f, 1.f);
        w->transform[10] = FRand(-1.f, 1.f);
    }
    b = 0;
    w->point[b++] = FRand(-1.f, 1.f);
    w->point[b++] = FRand(-1.f, 1.f);
    for (i = 0; i < 3; i++) {
        w->result[i] = FRand(-9.f, 9.f); /* all written */
    }
}

static void RunUv(void* p, int pAsm) {
    tUv_world* w = p;

    if (pAsm) {
        CALL_ASM_FUN_004f3740(w->uv.axis, w->transform, w->point, w->result);
    } else {
        FUN_004f3740(w->uv.axis, w->transform, w->point, w->result);
    }
}

/* Invariant: the three solved coordinates match the original. */
static void test_smash_uv_solve_matches_original(void) {
    static tUv_world w, snap, res;
    RunTest(&w, &snap, &res, sizeof(w), gUv_members, BuildUv, RunUv);
}

/* ========================================================================================== */
/* GetAverageCrushLevel                                                                       */
/* ========================================================================================== */

typedef struct {
    tCar_spec car;
    int result;
} tCrushLevel_world;
static const tMember gCrushLevel_members[] = {
    MEMBER(tCrushLevel_world, result), MEMBER(tCrushLevel_world, car), { NULL }
};

static void BuildCrushLevel(void* p) {
    tCrushLevel_world* w = p;
    int i;
    int spread = Chance(50) ? 100 : IRand(0, 4); /* a small spread makes ties between the parts */
    int base = IRand(0, 100 - spread);

    memset(w, 0, sizeof(*w));
    w->car.knackered = Chance(10);
    for (i = 0; i < 12; i++) {
        w->car.damage_units[i].damage_level = spread == 100 ? IRand(0, 100) : base + IRand(0, spread);
    }
}

static void RunCrushLevel(void* p, int pAsm) {
    tCrushLevel_world* w = p;

    w->result = pAsm ? CALL_ASM_GetAverageCrushLevel(&w->car) : GetAverageCrushLevel(&w->car);
}

/* Invariant: the overall health figure (worst part over 75, else the average, floored at 25) matches. */
static void test_get_average_crush_level_matches_original(void) {
    static tCrushLevel_world w, snap, res;
    RunTest(&w, &snap, &res, sizeof(w), gCrushLevel_members, BuildCrushLevel, RunCrushLevel);
}

/* ========================================================================================== */
/* SoftnessOfNearestPointCB                                                                   */
/* ========================================================================================== */

typedef struct {
    br_actor actor;
    tUser_crush_data user;
    tCar_crush_buffer_entry crush;
    br_model model;
    br_vertex vertices[8];
    br_vector3 context_point;
    br_vector3 point;
    tSoftnessOfNearestPointCB_Context context;
    int result;
} tSoftness_world;
static const tMember gSoftness_members[] = {
    MEMBER(tSoftness_world, context.distance), MEMBER(tSoftness_world, context.softness_factor),
    MEMBER(tSoftness_world, context), MEMBER(tSoftness_world, result), MEMBER(tSoftness_world, actor), { NULL }
};

static void BuildSoftness(void* p) {
    tSoftness_world* w = p;
    int i;

    memset(w, 0, sizeof(*w));
    w->actor.user = Chance(90) ? (void*)&w->user : NULL;
    w->user.crush_data = Chance(90) ? &w->crush : NULL;
    w->user.models[0] = Chance(90) ? &w->model : NULL;
    w->crush.softness_factor = FRand(0.f, 4.f);
    w->model.vertices = w->vertices;
    w->model.nvertices = (br_uint_16)IRand(0, 8);
    for (i = 0; i < 8; i++) {
        RandVec(&w->vertices[i].p, -2.f, 2.f);
    }
    RandBox(&w->model.bounds, -2.f, 2.f);
    RandVec(&w->context_point, -2.f, 2.f);
    RandVec(&w->point, -2.f, 2.f);
    w->context.point = &w->context_point;
    w->context.distance = Chance(50) ? FRand(.01f, 5.f) : FRand(10.f, 100.f);
    w->context.softness_factor = FRand(0.f, 4.f);
}

static void RunSoftness(void* p, int pAsm) {
    tSoftness_world* w = p;

    w->result = pAsm ? CALL_ASM_SoftnessOfNearestPointCB(&w->actor, &w->point, &w->context)
                     : (int)SoftnessOfNearestPointCB(&w->actor, &w->point, &w->context);
}

/* Invariant: the nearest-vertex distance and the softness factor stored for it match the original. */
static void test_softness_of_nearest_point_matches_original(void) {
    static tSoftness_world w, snap, res;
    RunTest(&w, &snap, &res, sizeof(w), gSoftness_members, BuildSoftness, RunSoftness);
}

/* ========================================================================================== */
/* RemoveCarFromCrushLists                                                                    */
/* ========================================================================================== */

typedef struct {
    int count_net_detach;
    tCrush_net_detach_list_item net_detach[8];
    int count_net_semi;
    tCrush_net_semi_detach_bit_list_item net_semi[8];
    int count_net_full;
    tCrush_net_full_detach_bit_list_item net_full[8];
    int count_net_reattach;
    tCrush_net_reattach_bit_list_item net_reattach[8];
    int count_detach;
    tCrush_detach_list_item detach[16];
    int count_doors;
    tToggled_door doors[16];
    int count_damage;
    tCar_damge_crush_list_item damage[8];
    tCar_spec* car;
} tLists_world;
static const tMember gLists_members[] = {
    MEMBER(tLists_world, count_net_detach), MEMBER(tLists_world, net_detach), MEMBER(tLists_world, count_net_semi),
    MEMBER(tLists_world, net_semi), MEMBER(tLists_world, count_net_full), MEMBER(tLists_world, net_full),
    MEMBER(tLists_world, count_net_reattach), MEMBER(tLists_world, net_reattach), MEMBER(tLists_world, count_detach),
    MEMBER(tLists_world, detach), MEMBER(tLists_world, count_doors), MEMBER(tLists_world, doors),
    MEMBER(tLists_world, count_damage), MEMBER(tLists_world, damage), { NULL }
};

#define LIST_TARGET_CAR ((tCar_spec*)(uintptr_t)0x1000)

/* random items; the car field (at pCar_offset) is the removed car 40 times in 100, else another car */
static void FillList(void* pItems, size_t pItem_size, size_t pCar_offset, int pCapacity) {
    tU8* items = pItems;
    int i;
    size_t k;

    for (i = 0; i < pCapacity; i++) {
        for (k = 0; k + 4 <= pItem_size; k += 4) {
            tU32 word = (tU32)Next();
            memcpy(items + i * pItem_size + k, &word, 4);
        }
        *(tCar_spec**)(items + i * pItem_size + pCar_offset) = Chance(40) ? LIST_TARGET_CAR : (tCar_spec*)(uintptr_t)(0x2000 + 0x10 * i);
    }
}

static void BuildLists(void* p) {
    tLists_world* w = p;

    memset(w, 0, sizeof(*w));
    w->car = LIST_TARGET_CAR;
    w->count_net_detach = IRand(0, 8);
    w->count_net_semi = IRand(0, 8);
    w->count_net_full = IRand(0, 8);
    w->count_net_reattach = IRand(0, 8);
    w->count_detach = IRand(0, 16);
    w->count_doors = IRand(0, 16);
    w->count_damage = IRand(0, 8);
    FillList(w->net_detach, sizeof(w->net_detach[0]), offsetof(tCrush_net_detach_list_item, car), 8);
    FillList(w->net_semi, sizeof(w->net_semi[0]), offsetof(tCrush_net_semi_detach_bit_list_item, car), 8);
    FillList(w->net_full, sizeof(w->net_full[0]), offsetof(tCrush_net_full_detach_bit_list_item, car), 8);
    FillList(w->net_reattach, sizeof(w->net_reattach[0]), offsetof(tCrush_net_reattach_bit_list_item, car), 8);
    FillList(w->detach, sizeof(w->detach[0]), offsetof(tCrush_detach_list_item, car), 16);
    FillList(w->doors, sizeof(w->doors[0]), offsetof(tToggled_door, car), 16);
    FillList(w->damage, sizeof(w->damage[0]), offsetof(tCar_damge_crush_list_item, car), 8);
}

static void RunLists(void* p, int pAsm) {
    tLists_world* w = p;

    gCount_net_crush_detach_list = w->count_net_detach;
    memcpy(gNet_crush_detach_list, w->net_detach, sizeof(w->net_detach));
    gCount_net_crush_semi_detach_bit_list = w->count_net_semi;
    memcpy(gNet_crush_semi_detach_bit_list, w->net_semi, sizeof(w->net_semi));
    gCount_net_crush_full_detach_bit_list = w->count_net_full;
    memcpy(gNet_crush_full_detach_bit_list, w->net_full, sizeof(w->net_full));
    gCount_net_crush_reattach_bit_list = w->count_net_reattach;
    memcpy(gNet_crush_reattach_bit_list, w->net_reattach, sizeof(w->net_reattach));
    gCount_crush_detach_list = w->count_detach;
    memcpy(gCrush_detach_list, w->detach, sizeof(w->detach));
    gCount_toggled_doors = w->count_doors;
    memcpy(gToggled_doors, w->doors, sizeof(w->doors));
    gCount_car_damage_crush_list = w->count_damage;
    memcpy(gCar_damage_crush_list, w->damage, sizeof(w->damage));

    if (pAsm) {
        CALL_ASM_RemoveCarFromCrushLists(w->car);
    } else {
        RemoveCarFromCrushLists(w->car);
    }

    w->count_net_detach = gCount_net_crush_detach_list;
    memcpy(w->net_detach, gNet_crush_detach_list, sizeof(w->net_detach));
    w->count_net_semi = gCount_net_crush_semi_detach_bit_list;
    memcpy(w->net_semi, gNet_crush_semi_detach_bit_list, sizeof(w->net_semi));
    w->count_net_full = gCount_net_crush_full_detach_bit_list;
    memcpy(w->net_full, gNet_crush_full_detach_bit_list, sizeof(w->net_full));
    w->count_net_reattach = gCount_net_crush_reattach_bit_list;
    memcpy(w->net_reattach, gNet_crush_reattach_bit_list, sizeof(w->net_reattach));
    w->count_detach = gCount_crush_detach_list;
    memcpy(w->detach, gCrush_detach_list, sizeof(w->detach));
    w->count_doors = gCount_toggled_doors;
    memcpy(w->doors, gToggled_doors, sizeof(w->doors));
    w->count_damage = gCount_car_damage_crush_list;
    memcpy(w->damage, gCar_damage_crush_list, sizeof(w->damage));
}

/* Invariant: the seven lists keep their other cars' entries, in order and with the same counts. */
static void test_remove_car_from_crush_lists_matches_original(void) {
    static tLists_world w, snap, res;
    RunTest(&w, &snap, &res, sizeof(w), gLists_members, BuildLists, RunLists);
}

/* ========================================================================================== */
/* QuantizeWithinBounds                                                                       */
/* ========================================================================================== */

typedef struct {
    float quant;
    float min;
    float max;
    float value;
    int result;
} tQuantize_world;
static const tMember gQuantize_members[] = {
    MEMBER(tQuantize_world, value), MEMBER(tQuantize_world, result), { NULL }
};

static void BuildQuantize(void* p) {
    tQuantize_world* w = p;
    float range;

    w->quant = FRand(.02f, 1.f);
    w->min = FRand(-3.f, 3.f);
    range = FRand(.05f, 4.f);
    w->max = Chance(10) ? w->min - range : w->min + range;
    /* mostly inside the bounds; sometimes a little outside, where the original refuses to snap */
    w->value = w->min + (w->max - w->min) * FRand(Chance(25) ? -.2f : 0.f, Chance(25) ? 1.2f : 1.f);
    w->result = -1;
}

static void RunQuantize(void* p, int pAsm) {
    tQuantize_world* w = p;

    w->result = pAsm ? CALL_ASM_QuantizeWithinBounds(&w->value, 0, w->quant, w->min, w->max)
                     : QuantizeWithinBounds(w->quant, w->min, w->max, &w->value);
}

/* Invariant: the snapped value and the "was inside the bounds" result match the original. */
static void test_quantize_within_bounds_matches_original(void) {
    static tQuantize_world w, snap, res;
    RunTest(&w, &snap, &res, sizeof(w), gQuantize_members, BuildQuantize, RunQuantize);
}

/* ========================================================================================== */
/* ARApplyFlap                                                                                */
/* ========================================================================================== */

typedef struct {
    br_actor actor;
    br_actor parent;
    tUser_crush_data user;
    tUser_crush_data parent_user;
    tCar_crush_buffer_entry crush;
    tCar_crush_flap_data flap;
    br_model model;
    br_model parent_model;
    br_vertex vertices[8];
    br_vertex parent_vertices[8];
    int angle;
} tApplyFlap_world;
static const tMember gApplyFlap_members[] = {
    MEMBER(tApplyFlap_world, actor.t), MEMBER(tApplyFlap_world, flap), MEMBER(tApplyFlap_world, angle), { NULL }
};

static void BuildApplyFlap(void* p) {
    tApplyFlap_world* w = p;
    int i;

    memset(w, 0, sizeof(*w));
    w->actor.user = Chance(92) ? (void*)&w->user : NULL;
    w->actor.parent = &w->parent;
    w->parent.user = &w->parent_user;
    w->user.models[0] = &w->model;
    w->user.crush_data = Chance(92) ? &w->crush : NULL;
    w->crush.flap_data = Chance(92) ? &w->flap : NULL;
    w->parent_user.models[0] = &w->parent_model;
    w->model.vertices = w->vertices;
    w->parent_model.vertices = w->parent_vertices;
    for (i = 0; i < 8; i++) {
        RandVec(&w->vertices[i].p, -1.f, 1.f);
        RandVec(&w->parent_vertices[i].p, -1.f, 1.f);
    }
    /* hinge ends on the same vertex (or close together) take the "no axis" branch */
    w->flap.hinge0 = (tU16)IRand(0, 7);
    w->flap.hinge1 = Chance(15) ? w->flap.hinge0 : (tU16)IRand(0, 7);
    w->flap.field_0xc = (tU16)IRand(0, 7);
    w->flap.field_0x4 = (tU16)IRand(0, 0xffff);
    RandRigid(&w->actor.t.t.mat);
    w->angle = IRand(-3000, 3000);
}

static void RunApplyFlap(void* p, int pAsm) {
    tApplyFlap_world* w = p;

    if (pAsm) {
        CALL_ASM_ARApplyFlap(&w->actor, w->angle);
    } else {
        ARApplyFlap(&w->actor, (tS16)w->angle);
    }
}

/* Invariant: the flap's angle and the actor's hinged matrix match the original. */
static void test_ar_apply_flap_matches_original(void) {
    static tApplyFlap_world w, snap, res;
    RunTest(&w, &snap, &res, sizeof(w), gApplyFlap_members, BuildApplyFlap, RunApplyFlap);
}

/* ========================================================================================== */
/* FUN_00433b90: recentring a model's vertices on a point                                     */
/* ========================================================================================== */

typedef struct {
    br_model model;
    br_vertex vertices[16];
    br_vector3 offset;
    int user_word; /* model->user, when it points anywhere */
} tRecentre_world;
static const tMember gRecentre_members[] = {
    MEMBER(tRecentre_world, vertices), MEMBER(tRecentre_world, user_word), MEMBER(tRecentre_world, model), { NULL }
};

static void BuildRecentre(void* p) {
    tRecentre_world* w = p;
    int i;

    memset(w, 0, sizeof(*w));
    w->model.vertices = w->vertices;
    w->model.nvertices = (br_uint_16)IRand(0, 16);
    for (i = 0; i < 16; i++) {
        RandVec(&w->vertices[i].p, -2.f, 2.f);
    }
    RandBox(&w->model.bounds, -2.f, 2.f);
    RandVec(&w->offset, -1.f, 1.f);
    w->model.flags = (br_uint_16)(Chance(50) ? BR_MODF_CUSTOM : 0) | (br_uint_16)(Chance(50) ? 1 : 0);
    w->model.user = Chance(60) ? (void*)&w->user_word : NULL;
}

static void RunRecentre(void* p, int pAsm) {
    tRecentre_world* w = p;

    if (pAsm) {
        CALL_ASM_FUN_00433b90(&w->model, &w->offset);
    } else {
        FUN_00433b90(&w->model, &w->offset);
    }
}

/* Invariant: the moved vertices, the custom-callback flag and the "model changed" word match the original. */
static void test_recentre_model_matches_original(void) {
    static tRecentre_world w, snap, res;
    RunTest(&w, &snap, &res, sizeof(w), gRecentre_members, BuildRecentre, RunRecentre);
}

/* ========================================================================================== */
/* ComputeSplitEdgeIntersections                                                              */
/* ========================================================================================== */

typedef struct {
    br_vector3 positive_intersection;
    br_vector3 negative_intersection;
    br_vector3 positive_point;
    br_vector3 negative_point;
    float positive_distance;
    float negative_distance;
} tSplitEdge_world;
static const tMember gSplitEdge_members[] = {
    MEMBER(tSplitEdge_world, positive_intersection), MEMBER(tSplitEdge_world, negative_intersection), { NULL }
};

static void BuildSplitEdge(void* p) {
    tSplitEdge_world* w = p;

    RandVec(&w->positive_intersection, -9.f, 9.f); /* all written */
    RandVec(&w->negative_intersection, -9.f, 9.f);
    RandVec(&w->positive_point, -2.f, 2.f);
    RandVec(&w->negative_point, -2.f, 2.f);
    w->positive_distance = FRand(.01f, 2.f);
    w->negative_distance = -FRand(.01f, 2.f);
}

static void RunSplitEdge(void* p, int pAsm) {
    tSplitEdge_world* w = p;

    if (pAsm) {
        CALL_ASM_ComputeSplitEdgeIntersections(&w->positive_intersection, &w->negative_intersection, &w->positive_point, &w->negative_point, w->positive_distance, w->negative_distance);
    } else {
        ComputeSplitEdgeIntersections(&w->positive_intersection, &w->negative_intersection, &w->positive_point, &w->negative_point, w->positive_distance, w->negative_distance);
    }
}

/* Invariant: the two interpolated points on the split edge match the original. */
static void test_compute_split_edge_intersections_matches_original(void) {
    static tSplitEdge_world w, snap, res;
    RunTest(&w, &snap, &res, sizeof(w), gSplitEdge_members, BuildSplitEdge, RunSplitEdge);
}

/* ========================================================================================== */
/* MungeSmashEdgeTriggers                                                                     */
/* ========================================================================================== */

typedef struct {
    tU32 time;
    tU32 last_munge;     /* gLast_munge_smash_edge_triggers */
    tU32 tick;           /* gPHIL_last_physics_tick */
    int count;           /* gCount_track_smashable_environment_specs */
    tSmashable_item_spec items[6];
} tTriggers_world;
static const tMember gTriggers_members[] = {
    MEMBER(tTriggers_world, last_munge), MEMBER(tTriggers_world, items), { NULL }
};

static void BuildTriggers(void* p) {
    tTriggers_world* w = p;
    int i;

    memset(w, 0, sizeof(*w));
    w->time = (tU32)IRand(1000, 2000);
    w->tick = (tU32)IRand(1000, 2000);
    w->last_munge = Chance(30) ? w->tick : (tU32)IRand(1000, 2000);
    w->count = IRand(0, 6);
    for (i = 0; i < 6; i++) {
        w->items[i].field_0x10 = Chance(30) ? 0u : (Chance(40) ? w->time : (tU32)IRand(1000, 2000));
    }
}

static void RunTriggers(void* p, int pAsm) {
    tTriggers_world* w = p;
    tSmashable_item_spec* saved_items = gTrack_smashable_environment_specs;
    int saved_count = gCount_track_smashable_environment_specs;
    tU32 saved_tick = gPHIL_last_physics_tick;
    tU32 saved_last = gLast_munge_smash_edge_triggers;

    gTrack_smashable_environment_specs = w->items;
    gCount_track_smashable_environment_specs = w->count;
    gPHIL_last_physics_tick = w->tick;
    gLast_munge_smash_edge_triggers = w->last_munge;
    if (pAsm) {
        CALL_ASM_MungeSmashEdgeTriggers(w->time);
    } else {
        MungeSmashEdgeTriggers(w->time);
    }
    w->last_munge = gLast_munge_smash_edge_triggers;
    gTrack_smashable_environment_specs = saved_items;
    gCount_track_smashable_environment_specs = saved_count;
    gPHIL_last_physics_tick = saved_tick;
    gLast_munge_smash_edge_triggers = saved_last;
}

/* Invariant: stale edge triggers are cleared once per physics tick, exactly as the original does. */
static void test_munge_smash_edge_triggers_matches_original(void) {
    static tTriggers_world w, snap, res;
    RunTest(&w, &snap, &res, sizeof(w), gTriggers_members, BuildTriggers, RunTriggers);
}

/* ========================================================================================== */
/* FUN_004eff30 (and DoFragMovement, the tail it jumps to): a smashed fragment's flight       */
/* ========================================================================================== */

typedef struct {
    tSmash_vertex fragment;
    br_actor actor;
    tU32 time;
    float dt;
    float gravity; /* gGravity_multiplier */
} tFragment_world;
static const tMember gFragment_members[] = {
    MEMBER(tFragment_world, fragment), MEMBER(tFragment_world, actor), { NULL }
};

static void BuildFragment(void* p) {
    tFragment_world* w = p;

    memset(w, 0, sizeof(*w));
    w->fragment.actor = &w->actor;
    w->fragment.field_0x10 = (tU32)IRand(1000, 2000);
    w->time = Chance(50) ? (tU32)IRand(1000, 2000) : w->fragment.field_0x10 - (tU32)IRand(0, 1);
    RandVec(&w->fragment.v, -10.f, 10.f);
    if (!Chance(5)) {
        RandVec(&w->fragment.omega, -40.f, 40.f);
    }
    w->fragment.field_0x34 = (undefined)(Chance(20) ? 1 : 0);
    RandRigid(&w->actor.t.t.mat);
    w->actor.render_style = (br_uint_8)IRand(0, 4);
    w->dt = Chance(10) ? 0.f : FRand(.001f, .1f);
    w->gravity = FRand(.5f, 2.f);
}

static void RunFragment(void* p, int pAsm) {
    tFragment_world* w = p;
    float saved = gGravity_multiplier;

    gGravity_multiplier = w->gravity;
    if (pAsm) {
        CALL_ASM_FUN_004eff30(&w->fragment, w->time, w->dt);
    } else {
        FUN_004eff30(&w->fragment, w->time, w->dt);
    }
    gGravity_multiplier = saved;
}

/* Invariant: the fragment's position, velocity, spin, matrix and render style match the original. */
static void test_fragment_movement_matches_original(void) {
    static tFragment_world w, snap, res;
    RunTest(&w, &snap, &res, sizeof(w), gFragment_members, BuildFragment, RunFragment);
}

#define LEAF_BENCHES \
    { "control_car1_matches_original", test_control_car1_matches_original }, \
    { "control_car2_matches_original", test_control_car2_matches_original }, \
    { "control_car3_matches_original", test_control_car3_matches_original }, \
    { "control_car4_matches_original", test_control_car4_matches_original }, \
    { "control_car5_matches_original", test_control_car5_matches_original }, \
    { "calc_engine_force_matches_original", test_calc_engine_force_matches_original }, \
    { "set_car_susp_give_and_height_matches_original", test_set_car_susp_give_and_height_matches_original }, \
    { "get_car_overall_bounds_min_y_matches_original", test_get_car_overall_bounds_min_y_matches_original }, \
    { "calc_graphical_wheel_stuff_matches_original", test_calc_graphical_wheel_stuff_matches_original }, \
    { "find_nearest_vertex_matches_original", test_find_nearest_vertex_matches_original }, \
    { "smash_uv_solve_matches_original", test_smash_uv_solve_matches_original }, \
    { "get_average_crush_level_matches_original", test_get_average_crush_level_matches_original }, \
    { "softness_of_nearest_point_matches_original", test_softness_of_nearest_point_matches_original }, \
    { "remove_car_from_crush_lists_matches_original", test_remove_car_from_crush_lists_matches_original }, \
    { "quantize_within_bounds_matches_original", test_quantize_within_bounds_matches_original }, \
    { "ar_apply_flap_matches_original", test_ar_apply_flap_matches_original }, \
    { "recentre_model_matches_original", test_recentre_model_matches_original }, \
    { "compute_split_edge_intersections_matches_original", test_compute_split_edge_intersections_matches_original }, \
    { "munge_smash_edge_triggers_matches_original", test_munge_smash_edge_triggers_matches_original }, \
    { "fragment_movement_matches_original", test_fragment_movement_matches_original },
