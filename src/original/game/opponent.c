#include "opponent.h"

#include "aiworld.h"
#include "car.h"
#include "controls.h"

#include "crush.h"

#include "displays.h"

#include "drone.h"

#include "errors.h"
#include "finteray.h"

#include "graphics.h"

#include "globvars.h"
#include "globvrkm.h"
#include "globvrme.h"
#include "globvrpb.h"
#include "loading.h"
#include "mainloop.h"
#include "oppoproc.h"
#include "physics.h"
#include "piping.h"
#include "platform.h"

#include "skidmark.h"

#include "structur.h"
#include "trig.h"
#include "utility.h"

#include <brender/brender.h>

#include "carpocalypse2_macros.h"

#include "c2_string.h"

#include <math.h>
#include <stdarg.h>
#include "c2_math.h"


extern const br_scalar gFLOAT_0058a61c;

// GLOBAL: CARMA2_HW 0x0058a620
const br_scalar gFLOAT_0058a620 = 6.9f;

// GLOBAL: CARMA2_HW 0x0058a69c
const br_scalar gFLOAT_0058a69c = 0.0625f;

// GLOBAL: CARMA2_HW 0x0058a6a0
const br_scalar gFLOAT_0058a6a0 = -0.001f;

// GLOBAL: CARMA2_HW 0x0058a6a4
const br_scalar gFLOAT_0058a6a4 = 0.14492753148078918f;

#include <float.h>

#define CAR_SPEC_IS_ROZZER(CAR_SPEC) (VEHICLE_TYPE_FROM_ID((tU16)(CAR_SPEC)->car_ID) == eVehicle_rozzer)
#define CAR_SPEC_IS_OPPONENT(CAR_SPEC) (VEHICLE_TYPE_FROM_ID((tU16)(CAR_SPEC)->car_ID) == eVehicle_opponent)

#define GET_CAR_SPEED_FACTOR(CAR) (CAR_SPEC_IS_ROZZER(CAR) ? gCop_speed_factor : gOpponent_speed_factor)
#include "opponent.h"
#include "globvars.h"

#include <c2_hooks.h>

/* Portable replacements for the original x87 helpers (fld / fop / fstp qword under the game's
 * 53-bit PC53 precision control). Each result goes through a volatile double so it is rounded
 * once per operation, like the spill, and never fused into a following add (FMA).
 *
 * OpponentFloatDifference: (double)*pA - (double)*pB. Both floats widen exactly to double, as
 * "fld dword ptr" did, so for normal results this is bit-identical to the original.
 * Departures from the x87 sequence, all outside normal gameplay ranges:
 *  - Rounding: x87 kept the 15-bit extended exponent until the store, so a result that
 *    underflows to a double denormal could round twice there (to 53 bits, then on the store)
 *    but rounds once here. A float difference is never that small, so this cannot occur.
 *  - NaN: with two NaN operands x87 returns the one with the larger significand, SSE and ARM
 *    return the first operand. A generated NaN (inf - inf) is the negative "indefinite" QNaN
 *    0xfff8000000000000 on x86 but the positive 0x7ff8000000000000 on ARM64.
 *  - Denormals are honoured unless the host runs with FTZ/DAZ, which this port never enables.
 * Exported (no header entry) so the portable regression test in ai_tests.c can call it.
 *
 * pA, pB: pointers to the minuend and subtrahend floats. Returns the difference as a double. */
double C2_HOOK_CDECL OpponentFloatDifference(const float* pA, const float* pB) {
    volatile double result = (double)*pA - (double)*pB;
    return result;
}

static double C2_HOOK_CDECL OpponentAdd(double pA, double pB) {
    volatile double result = pA + pB;
    return result;
}

static double C2_HOOK_CDECL OpponentSubtract(double pA, double pB) {
    volatile double result = pA - pB;
    return result;
}

static double C2_HOOK_CDECL OpponentMultiply(double pA, double pB) {
    volatile double result = pA * pB;
    return result;
}

static double C2_HOOK_CDECL OpponentDivide(double pA, double pB) {
    volatile double result = pA / pB;
    return result;
}

/* OpponentSqrt: portable replacement for "fld qword; fsqrt; fstp qword" under PC53.
 * sqrt() is correctly rounded in IEEE 754 exactly as fsqrt is, so every normal input gives a
 * bit-identical result. Departures from the original x87:
 *  - Rounding/denormals: a double-denormal result cannot arise from sqrt of a double (the root
 *    of any representable value is far above the denormal range), so the x87 double-rounding
 *    case does not apply; denormal inputs are honoured unless the host runs FTZ/DAZ (never here).
 *  - NaN: a NaN operand is returned quiet with its payload on both; sqrt of a negative number
 *    generates the negative "indefinite" QNaN 0xfff8000000000000 on x86 but the positive
 *    0x7ff8000000000000 on ARM64. sqrt(-0) is -0 on both.
 * Exported (no header entry) so the regression test in ai_tests.c can call it.
 *
 * pA: the radicand. Returns its square root as a double. */
double C2_HOOK_CDECL OpponentSqrt(double pA) {
    volatile double result = sqrt(pA);
    return result;
}

static float C2_HOOK_CDECL OpponentScalarRound(double pA) {
    volatile union { float scalar; tU32 bits; } stored;
    union { float scalar; tU32 bits; } result;

    stored.scalar = (float)pA;
    result.bits = stored.bits;
    return result.scalar;
}

static double C2_HOOK_CDECL OpponentHybridLengthSquared(double pX, double pY, double pZ) {
    float x = OpponentScalarRound(pX);
    float y = OpponentScalarRound(pY);
    return OpponentAdd(OpponentAdd(OpponentMultiply(pX, x), OpponentMultiply(pY, y)), OpponentMultiply(pZ, pZ));
}

// GLOBAL: CARMA2_HW 0x0069173c
int gActive_car_list_rebuild_required;

// GLOBAL: CARMA2_HW 0x0065a3bc
const char* gFaceless_cop_name = "Faceless Cop";

// GLOBAL: CARMA2_HW 0x0065a3c0
const char* gInnocent_civilian_name = "Innocent Civilian";

// GLOBAL: CARMA2_HW 0x0065a3c4
int gBIG_APC_index = -1;

// GLOBAL: CARMA2_HW 0x00691744
int gNumber_of_cops_before_faffage;

// GLOBAL: CARMA2_HW 0x00691754
tU32 gNext_grudge_reduction;

// GLOBAL: CARMA2_HW 0x00691738
int gFirst_frame;

// GLOBAL: CARMA2_HW 0x00691724
int gGrudge_reduction_per_period;

// GLOBAL: CARMA2_HW 0x00691750
int gAcknowledged_start;

// GLOBAL: CARMA2_HW 0x00691720
int gStart_jumped;

// GLOBAL: CARMA2_HW 0x00691760
br_scalar gMinimum_yness_before_knackerisation;

// GLOBAL: CARMA2_HW 0x00691728
tU32 gAcme_frame_count;

// GLOBAL: CARMA2_HW 0x00691768
br_scalar gHead_on_cos_value;

// GLOBAL: CARMA2_HW 0x00691714
int gBig_bang;

// GLOBAL: CARMA2_HW 0x00691764
br_scalar gIn_view_distance;

// GLOBAL: CARMA2_HW 0x0065a3c8
int gChallenger_index__opponent = -1;

// GLOBAL: CARMA2_HW 0x0069175c
tU8* gBit_per_node;

// GLOBAL: CARMA2_HW 0x0069171c
br_scalar gSFS_shortest_dist;

// GLOBAL: CARMA2_HW 0x0069172c
int gSFS_routes_found;

// GLOBAL: CARMA2_HW 0x0069174c
int gSFS_routes_found_copy;

// GLOBAL: CARMA2_HW 0x00691770
int gSFS_count;

// GLOBAL: CARMA2_HW 0x0069176c
int gSFS_cycles_this_time;

// GLOBAL: CARMA2_HW 0x00691770
int gSFS_search_count;

// GLOBAL: CARMA2_HW 0x00691774
int gSFS_total_cycles;

// GLOBAL: CARMA2_HW 0x00691778
int gSFS_max_cycles;

// GLOBAL: CARMA2_HW 0x0058a47c
float DAT_0058a47c = 100.0f;

// GLOBAL: CARMA2_HW 0x0058a55c
float DAT_0058a55c = -0.0625f;

// GLOBAL: CARMA2_HW 0x0058a4e0
double DAT_0058a4e0 = 0.14492753623188406;

// GLOBAL: CARMA2_HW 0x0058a4a0
const double DAT_0058a4a0 = 1.0;

// GLOBAL: CARMA2_HW 0x0058a4a8
const double DAT_0058a4a8 = 10430.378350470453;

// GLOBAL: CARMA2_HW 0x0058a4b0
const double DAT_0058a4b0 = 6.9;

// GLOBAL: CARMA2_HW 0x0058a4b8
const float DAT_0058a4b8 = -1.0f;

// GLOBAL: CARMA2_HW 0x0058a4bc
const float DAT_0058a4bc = -100.0f;

// GLOBAL: CARMA2_HW 0x0058a4c0
const float DAT_0058a4c0 = -5.0f;

// GLOBAL: CARMA2_HW 0x0058a4c4
const float DAT_0058a4c4 = -0.05f;

// GLOBAL: CARMA2_HW 0x0058a4c8
const float DAT_0058a4c8 = -0.05f;

// GLOBAL: CARMA2_HW 0x0058a4d0
const double DAT_0058a4d0 = -10430.378350470453;

// GLOBAL: CARMA2_HW 0x0058a4d8
const float DAT_0058a4d8 = 0.14492753148078918f;

// GLOBAL: CARMA2_HW 0x0058a4e8
const float DAT_0058a4e8 = 0.0000002384185791015625f;

// GLOBAL: CARMA2_HW 0x0058a4ec
const float DAT_0058a4ec = 10.0f;

// GLOBAL: CARMA2_HW 0x0058a4f0
const float DAT_0058a4f0 = 0.1f;

// GLOBAL: CARMA2_HW 0x0069177c
int gRematerialisation_count;

// GLOBAL: CARMA2_HW 0x00691780
int gRematerialisation_extra_attempts;

// GLOBAL: CARMA2_HW 0x00691784
int gRematerialisation_max_extra_attempts;

// GLOBAL: CARMA2_HW 0x00676858
br_material* gMat_dk_yel = NULL;

// GLOBAL: CARMA2_HW 0x0067685c
br_material* gMat_md_yel = NULL;

// GLOBAL: CARMA2_HW 0x00676860
br_material* gMat_lt_yel = NULL;

// GLOBAL: CARMA2_HW 0x00676864
br_material* gMat_dk_red = NULL;

// GLOBAL: CARMA2_HW 0x00676868
br_material* gMat_md_red = NULL;

// GLOBAL: CARMA2_HW 0x0067686c
br_material* gMat_lt_red = NULL;

// GLOBAL: CARMA2_HW 0x00676870
br_material* gMat_dk_grn = NULL;

// GLOBAL: CARMA2_HW 0x00676874
br_material* gMat_md_grn = NULL;

// GLOBAL: CARMA2_HW 0x00676878
br_material* gMat_lt_grn = NULL;

// GLOBAL: CARMA2_HW 0x0067687c
br_material* gMat_dk_blu = NULL;

// GLOBAL: CARMA2_HW 0x00676880
br_material* gMat_lt_blu = NULL;

// GLOBAL: CARMA2_HW 0x00676884
br_material* gMat_dk_turq = NULL;

// GLOBAL: CARMA2_HW 0x00676888
br_material* gMat_lt_turq = NULL;

// GLOBAL: CARMA2_HW 0x0067688c
br_material* gMat_dk_gry = NULL;

// GLOBAL: CARMA2_HW 0x00676890
br_material* gMat_md_gry = NULL;

// GLOBAL: CARMA2_HW 0x00676894
br_material* gMat_lt_gry = NULL;

// GLOBAL: CARMA2_HW 0x00691718
int gNum_of_opponents_pursuing;

// GLOBAL: CARMA2_HW 0x00691740
int gNum_of_opponents_getting_near;

// GLOBAL: CARMA2_HW 0x00691758
int gNum_of_opponents_completing_race;

// GLOBAL: CARMA2_HW 0x00691730
float gCop_pursuit_speed_value_00691730;

// GLOBAL: CARMA2_HW 0x00691734
float gDefinite_no_cop_pursuit_speed;

// GLOBAL: CARMA2_HW 0x00691748
float gCop_pursuit_speed_percentage_multiplier;

// GLOBAL: CARMA2_HW 0x0058a478
float gOppo_render_zero = 0.0f;

// GLOBAL: CARMA2_HW 0x0058a480
float gOppo_pursuit_one = 1.0f;

// GLOBAL: CARMA2_HW 0x0058a488
float gOppo_pursuit_reverse_brake = 15.0f;

// GLOBAL: CARMA2_HW 0x0058a48c
float gOppo_pursuit_velocity_scale = 0.5f;

// GLOBAL: CARMA2_HW 0x0058a494
float gOppo_pursuit_minimum_velocity_ratio = 2.0f;

// GLOBAL: CARMA2_HW 0x0058a504
float gOppo_pursuit_height_offset = -0.15f;

// GLOBAL: CARMA2_HW 0x0058a50c
float gOppo_pursuit_precinct_distance = 75.0f;

// GLOBAL: CARMA2_HW 0x0058a510
float gOppo_pursuit_near_distance = 3.0f;

// GLOBAL: CARMA2_HW 0x0058a514
float gOppo_pursuit_stationary_speed = 0.043478261679410934f;

// GLOBAL: CARMA2_HW 0x0058a518
float gOppo_pursuit_cheat_distance = 30.0f;

// GLOBAL: CARMA2_HW 0x0058a51c
float gOppo_pursuit_sight_distance = 35.0f;

// GLOBAL: CARMA2_HW 0x0058a520
float gOppo_pursuit_trail_distance = 20.0f;

// GLOBAL: CARMA2_HW 0x0058a524
float gOppo_pursuit_reverse_acceleration = -8.0f;

// GLOBAL: CARMA2_HW 0x0065a3cc
float gOpponent_nastyness_frigger = 1.0f;

// GLOBAL: CARMA2_HW 0x0058a5a8
const double gCop_nastiness_skill_adjustment = -0.5;

// GLOBAL: CARMA2_HW 0x0058a5d8
const double gCop_nastiness_bias = -2.25;

// GLOBAL: CARMA2_HW 0x0058a5b0
const double gCop_nastiness_divisor = 0.33333333333333331;

// GLOBAL: CARMA2_HW 0x0074a684
int gMinTimeOpponentRepair;

// GLOBAL: CARMA2_HW 0x0074a688
int gMaxTimeOpponentRepair;

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern br_material* C2_HOOK_CDECL BrMaterialAdd();
extern br_material* C2_HOOK_CDECL BrMaterialAllocate();
extern void C2_HOOK_FASTCALL CalcDistanceFromHome(tOpponent_spec* pOpponent_spec);
extern br_material* C2_HOOK_FASTCALL CreateSimpleMaterial(int pIndex);
extern void C2_HOOK_FASTCALL FUN_004af490(void);
extern br_scalar C2_HOOK_FASTCALL FastScalarCos(int pAngle_in_degrees);
extern const br_vector3* C2_HOOK_FASTCALL GetOpponentsSectionFinishNodePoint(const tOpponent_spec* pOpponent_spec, tS16 pSection);
extern int C2_HOOK_FASTCALL GetOpponentsSectionMaxSpeed(tOpponent_spec* pOpponent_spec, tS16 pSection, int pTowards_finish);
extern const br_vector3* C2_HOOK_FASTCALL GetOpponentsSectionStartNodePoint(const tOpponent_spec* pOpponent_spec, tS16 pSection);
extern void C2_HOOK_FASTCALL MakeFaceAndTextureIt(br_model* pModel, int pFace_num, br_uint_16 pV0, br_uint_16 pV1, br_uint_16 pV2, br_material* pMaterial);
extern void C2_HOOK_FASTCALL PipeSingleOppoRenderage(tOpponent_spec *pOpponent_spec, int pEnable);
extern void C2_HOOK_FASTCALL RebuildActiveCarList(void);
extern void C2_HOOK_FASTCALL ShowDronePaths(void);
extern br_uint_8 bl;
extern int gCountdown;
extern tU32 gFrame_period_for_this_munging;
extern tOpponent* gOpponents;
extern tProgram_state gProgram_state;
extern br_pixelmap* gRender_palette;
extern tU32 gTime_stamp_for_this_munging;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrFatal();
extern void C2_HOOK_CDECL BrMatrix34ApplyP();
extern void C2_HOOK_CDECL BrMatrix34LPInverse();
extern void* C2_HOOK_CDECL BrMemAllocate();
extern void C2_HOOK_CDECL BrMemFree();
extern int C2_HOOK_FASTCALL CalcCorners(tCorner* pCorners, int pSection, float pWidth, const br_vector2* pStart, tOpponent_spec* pOpponent_spec);
extern int C2_HOOK_FASTCALL CalcSOCs(int pNext_section, int pCount_corners, tCorner *pCorners, tOpponent_spec *pOpponent_spec, tSOC* pSocs, tCar_spec* pCar);
extern void C2_HOOK_FASTCALL ChangeHeadupText(int pHeadup_index, char* pNew_text);
extern void C2_HOOK_FASTCALL ChooseNewObjective(tOpponent_spec* pOpponent_spec, int pMust_choose_one);
extern void C2_HOOK_CDECL DoNotDprintf_opponent();
extern void C2_HOOK_CDECL DoNotDprintf_oppoproc();
extern void C2_HOOK_FASTCALL FindFace(br_vector3* pPosition, br_vector3* pDir, br_vector3* nor, br_scalar* t, br_material** material);
extern tS16 C2_HOOK_FASTCALL FindNearestGeneralSection(tCar_spec* pCar, const br_vector3* pActor_coords, br_vector3* pPath_direction, br_vector3* pIntersect, br_scalar* pDistance);
extern char * C2_HOOK_FASTCALL GetALineAndDontArgue(FILE* pF, char* pS);
extern int C2_HOOK_FASTCALL GetAnInt(FILE* pF);
extern int C2_HOOK_FASTCALL GetCarCount(tVehicle_type pCategory);
extern tCar_spec* C2_HOOK_FASTCALL GetCarSpec(tVehicle_type pCategory, int pIndex);
extern const char* C2_HOOK_FASTCALL GetMiscString(int pIndex);
extern void C2_HOOK_FASTCALL GetNScalars(FILE* pF, int n, br_scalar* pS);
extern int C2_HOOK_FASTCALL GetOpponentsFirstSection(const tOpponent_spec* pOpponent_spec);
extern int C2_HOOK_FASTCALL GetOpponentsNextSection(const tOpponent_spec* pOpponent_spec, tS16 pCurrent_section);
extern int C2_HOOK_FASTCALL GetOpponentsRealSection(tOpponent_spec* pOpponent_spec, int pSection_no);
extern int C2_HOOK_FASTCALL GetOpponentsSectionMinSpeed(tOpponent_spec* pOpponent_spec, tS16 pSection, int pTowards_finish);
extern float C2_HOOK_FASTCALL GetOpponentsSectionWidth(const tOpponent_spec* pOpponent_spec, tS16 pSection);
extern int C2_HOOK_FASTCALL GetStraight(br_vector2* pStart, br_vector2* pFinish, float* pWidth, int pSection, tOpponent_spec* pOpponent_spec);
extern void C2_HOOK_FASTCALL GetThreeFloats(FILE * pF, float* pF1, float* pF2, float* pF3);
extern int C2_HOOK_FASTCALL IRandomBetween(int pA, int pB);
extern void C2_HOOK_FASTCALL NewCalcGetNearPlayerRoute(tOpponent_spec* pOpponent_spec, tCar_spec* pPursuee, int pForce);
extern void C2_HOOK_CDECL NewObjective();
extern int C2_HOOK_FASTCALL NewTextHeadupSlot(int pSlot_index, int pFlash_rate, int pLifetime, int pFont_index, const char* pText);
extern void C2_HOOK_FASTCALL PDEnterDebugger(const char* pStr);
extern void C2_NORETURN C2_HOOK_FASTCALL PDFatalError(const char* pThe_str);
extern int C2_HOOK_FASTCALL PHILAddActiveObject(tPhysics_object* pInfo, undefined4* pArg2, const br_vector3* pArg3, const br_vector3* pArg4);
extern tPhysics_object* C2_HOOK_FASTCALL PHILGetFirstObject(void);
extern tPhysics_object* C2_HOOK_FASTCALL PHILGetNextObject(tPhysics_object* pCollision_info);
extern void C2_HOOK_FASTCALL PossibleService(void);
extern void C2_HOOK_FASTCALL ProcessCurrentObjective(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);
extern int C2_HOOK_FASTCALL RematerialiseOpponentOnNearestSection(tOpponent_spec* pOpponent_spec, br_scalar pSpeed);
extern int C2_HOOK_FASTCALL RematerialiseOpponentOnThisSection(tOpponent_spec* pOpponent_spec, tS16 pSection_no, float pSpeed);
extern int C2_HOOK_FASTCALL ShiftOpponentsProjectedRoute(tOpponent_spec* pOpponent_spec, int pPlaces);
extern void __cdecl _ftol();
extern void __cdecl _CIpow();
extern tCar_spec* gActive_car_list[139];
extern int gAusterity_mode;
extern tCar_spec* gCar_to_view;
extern float gCop_speed_factor;
extern char gDOUBLE_0058a630[];
extern char gDefault_drone_direction[];
extern int gDisable_sound;
extern char gFLOAT_0058a638[];
extern char gFLOAT_0058a644[];
extern char gFLOAT_0058a64c[];
extern char gFLOAT_0058a670[];
extern int gMap_view;
extern tNet_mode gNet_mode;
extern tNet_game_player_info gNet_players[12];
extern int gNum_active_cars;
extern int gNumber_of_net_players;
extern float gOpponent_speed_factor;
extern int gPed_676914;
extern tU32 gRace_finished;
extern int gShow_opponents;
extern int gStop_opponents_moving;
extern int gThis_net_player_index;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL HasCarFallenOffWorld(tCar_spec* pCar);
extern int C2_HOOK_FASTCALL PercentageChance(int pC);
extern int C2_HOOK_FASTCALL SearchForSection(tRoute_section* pTemp_store, tRoute_section* pPerm_store, int* pNum_of_perm_store_sections, tS16 pTarget_section, int pDepth, br_scalar pDistance_so_far, tOpponent_spec* pOpponent_spec);
extern void C2_HOOK_FASTCALL TeleportOpponentToNearestSafeLocation(tOpponent_spec* pOpponent_spec);
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern br_bounds* C2_HOOK_CDECL BrActorToBounds();
extern void C2_HOOK_CDECL BrMatrix34Copy();
extern void C2_HOOK_CDECL BrMatrix34PreRotateX();
extern void C2_HOOK_CDECL BrMatrix34PreRotateZ();
extern void C2_HOOK_CDECL BrMatrix34RotateY();
extern void C2_HOOK_CDECL BrVector3SetFloat();
extern void C2_HOOK_FASTCALL FUN_0041e360(br_vector3* pRay_pos, br_vector3* pRay_dir, br_vector3* pNor, br_scalar* pT);
extern void C2_HOOK_FASTCALL InitCarSkidStuff(tCar_spec* pCar);
extern tFollow_path_result C2_HOOK_FASTCALL ProcessFollowPath(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand, int pPursuit_mode, int pIgnore_end, int pNever_struggle);
extern int C2_HOOK_FASTCALL RematerialiseOpponent(tOpponent_spec* pOpponent_spec, br_scalar pSpeed);
extern void C2_HOOK_FASTCALL ResetCarSpecialVolume(tPhysics_object* pCollision_info);
extern int C2_HOOK_FASTCALL TestForCarInSensiblePlace(tCar_spec *pCar_spec, br_vector3 *pVec3);
extern br_scalar gCamera_yon;
extern tRace_info gCurrent_race;
extern int gFace_num__car;
extern int gNum_viewable_cars;
extern int gNumber_of_races;
extern tCar_spec* gViewable_car_list[50];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_00589310[];
extern char gData_0058a490[];
extern char gData_0065a3f4[];
extern char gData_0065a504[];
extern char gData_0065a730[];
extern char gData_0065a77c[];
extern char gData_0065a780[];
extern char gData_0065a784[];
extern char gData_0065bb74[];
extern char gDouble_00589328[];
extern char gDouble_0058a530[];
extern char gDouble_0058a538[];
extern char gDouble_0058a548[];
extern char gDouble_0058a550[];
extern char gDouble_0058a570[];
extern char gDouble_0058a578[];
extern char gDouble_0058a580[];
extern char gDouble_0058a588[];
extern char gDouble_0058a5a0[];
extern char gDouble_0058a5b8[];
extern char gDouble_0058a5c0[];
extern char gDouble_0058a5e0[];
extern char gDouble_0058a5e8[];
extern char gDouble_0058a5f8[];
extern char gDouble_0058a608[];
extern char gDouble_0058a668[];
extern char gDouble_0058a678[];
extern char gFloat_00589324[];
extern char gFloat_0058a484[];
extern char gFloat_0058a498[];
extern char gFloat_0058a4f4[];
extern char gFloat_0058a4f8[];
extern char gFloat_0058a528[];
extern char gFloat_0058a540[];
extern char gFloat_0058a558[];
extern char gFloat_0058a560[];
extern char gFloat_0058a564[];
extern char gFloat_0058a568[];
extern char gFloat_0058a590[];
extern char gFloat_0058a594[];
extern char gFloat_0058a598[];
extern char gFloat_0058a5f0[];
extern char gFloat_0058a600[];
extern char gFloat_0058a604[];
extern char gFloat_0058a610[];
extern char gFloat_0058a614[];
extern char gFloat_0058a618[];
extern char gFloat_0058a624[];
extern char gFloat_0058a628[];
extern char gFloat_0058a63c[];
extern char gFloat_0058a640[];
extern char gFloat_0058a648[];
extern char gFloat_0058a650[];
extern char gFloat_0058a654[];
extern char gFloat_0058a658[];
extern char gFloat_0058a65c[];
extern char gFloat_0058a660[];
extern char gFloat_0058a684[];
extern char gFloat_0065a43c[];
extern char gFloat_0065a46c[];
extern char gFloat_0065a4d8[];
extern char gFloat_0065a55c[];
extern char gFloat_0065a5c4[];
extern char gFloat_0065a610[];
extern char gFloat_0065a634[];
extern char gFloat_0065a64c[];
extern char gFloat_0065a694[];
extern char gFloat_0065a6d8[];
extern char gFloat_0065a718[];
extern char gFloat_0065a750[];
extern char gFloat_0065a7e8[];
extern char gFloat_0065a814[];
extern char gFloat_0065a840[];
extern char gFloat_0065a86c[];
extern char gFloat_0065a894[];
extern char gFloat_0065a8d0[];
extern char gFloat_0065a8f8[];
extern char gFloat_0065a918[];
extern char gFloat_0065a948[];
extern char gFloat_0065a994[];
extern char gFloat_0065a9f4[];
extern char gFloat_0065aa40[];
extern char gFloat_0065aa80[];
extern char gFloat_0065aac4[];
extern char gFloat_0065aaf0[];
extern char gFloat_0065ab24[];
extern char gFloat_0065ab3c[];
extern char gFloat_0065ab70[];
extern char gFloat_0065abc0[];
extern char gFloat_0065abf4[];
extern char gFloat_0065ac2c[];
extern char gFloat_0065ac44[];
extern char gFloat_0065ac98[];
extern char gFloat_0065acc0[];
extern char gFloat_0065acf0[];
extern char gFloat_0065ad0c[];
extern char gFloat_0065ad54[];
extern char gFloat_0065ad8c[];
extern char gFloat_0065adcc[];
extern char gFloat_0065ae00[];
extern char gFloat_0065ae40[];
extern char gFloat_0065ae8c[];
extern char gFloat_0065aed8[];
extern char gFloat_0065b108[];
extern char gFloat_0065b138[];
extern char gFloat_0065b16c[];
extern char gFloat_0065b1ac[];
extern char gFloat_0065b1f0[];
extern char gFloat_0065b21c[];
extern char gFloat_0065b24c[];
extern char gFloat_0065b28c[];
extern char gFloat_0065b2c8[];
extern char gFloat_0065b2fc[];
extern char gFloat_0065b32c[];
extern char gFloat_0065b35c[];
extern char gFloat_0065b378[];
extern char gFloat_0065b390[];
extern char gFloat_0065b3ac[];
extern char gFloat_0065b3fc[];
extern char gFloat_0065b41c[];
extern char gFloat_0065b458[];
extern char gFloat_0065b480[];
extern char gFloat_0065b4c4[];
extern char gFloat_0065b4e0[];
extern char gFloat_0065b504[];
extern char gFloat_0065b51c[];
extern char gFloat_0065b534[];
extern char gFloat_0065b54c[];
extern char gFloat_0065b564[];
extern char gFloat_0065b5e4[];
extern char gFloat_0065b614[];
extern char gFloat_0065b650[];
extern char gFloat_0065b6a0[];
extern char gFloat_0065b6cc[];
extern char gFloat_0065b734[];
extern char gFloat_0065b760[];
extern char gFloat_0065b7c8[];
extern char gFloat_0065b7fc[];
extern char gFloat_0065b980[];
extern char gFloat_0065ba34[];
extern char gFloat_0065ba74[];
extern char gFloat_0065bab8[];
extern char gFloat_0065baf8[];
extern char gFloat_0065bb34[];
extern char gFloat_0065bba4[];
extern char gFloat_0065bbd4[];
extern char gFloat_0065bbe8[];
extern char gFloat_0065bc2c[];
extern char gFloat_0065bc78[];
extern char gFloat_0065bca0[];
extern char gFloat_0065bce0[];
extern char gFloat_0065bd04[];
extern char gString_00594fa8[];
extern char gString_0065a600[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_00589310[];
extern char gMatchData_0058a490[];
extern char gMatchData_0065a3f4[];
extern char gMatchData_0065a504[];
extern char gMatchData_0065a730[];
extern char gMatchData_0065a77c[];
extern char gMatchData_0065a780[];
extern char gMatchData_0065a784[];
extern char gMatchData_0065bb74[];
extern char gMatchDouble_00589328[];
extern char gMatchDouble_0058a530[];
extern char gMatchDouble_0058a538[];
extern char gMatchDouble_0058a548[];
extern char gMatchDouble_0058a550[];
extern char gMatchDouble_0058a570[];
extern char gMatchDouble_0058a578[];
extern char gMatchDouble_0058a580[];
extern char gMatchDouble_0058a588[];
extern char gMatchDouble_0058a5a0[];
extern char gMatchDouble_0058a5b8[];
extern char gMatchDouble_0058a5c0[];
extern char gMatchDouble_0058a5e0[];
extern char gMatchDouble_0058a5e8[];
extern char gMatchDouble_0058a5f8[];
extern char gMatchDouble_0058a608[];
extern char gMatchDouble_0058a668[];
extern char gMatchDouble_0058a678[];
extern char gMatchFloat_00589324[];
extern char gMatchFloat_0058a484[];
extern char gMatchFloat_0058a498[];
extern char gMatchFloat_0058a4f4[];
extern char gMatchFloat_0058a4f8[];
extern char gMatchFloat_0058a528[];
extern char gMatchFloat_0058a540[];
extern char gMatchFloat_0058a558[];
extern char gMatchFloat_0058a560[];
extern char gMatchFloat_0058a564[];
extern char gMatchFloat_0058a568[];
extern char gMatchFloat_0058a590[];
extern char gMatchFloat_0058a594[];
extern char gMatchFloat_0058a598[];
extern char gMatchFloat_0058a5f0[];
extern char gMatchFloat_0058a600[];
extern char gMatchFloat_0058a604[];
extern char gMatchFloat_0058a610[];
extern char gMatchFloat_0058a614[];
extern char gMatchFloat_0058a618[];
extern char gMatchFloat_0058a624[];
extern char gMatchFloat_0058a628[];
extern char gMatchFloat_0058a63c[];
extern char gMatchFloat_0058a640[];
extern char gMatchFloat_0058a648[];
extern char gMatchFloat_0058a650[];
extern char gMatchFloat_0058a654[];
extern char gMatchFloat_0058a658[];
extern char gMatchFloat_0058a65c[];
extern char gMatchFloat_0058a660[];
extern char gMatchFloat_0058a684[];
extern char gMatchFloat_0065a43c[];
extern char gMatchFloat_0065a46c[];
extern char gMatchFloat_0065a4d8[];
extern char gMatchFloat_0065a55c[];
extern char gMatchFloat_0065a5c4[];
extern char gMatchFloat_0065a610[];
extern char gMatchFloat_0065a634[];
extern char gMatchFloat_0065a64c[];
extern char gMatchFloat_0065a694[];
extern char gMatchFloat_0065a6d8[];
extern char gMatchFloat_0065a718[];
extern char gMatchFloat_0065a750[];
extern char gMatchFloat_0065a7e8[];
extern char gMatchFloat_0065a814[];
extern char gMatchFloat_0065a840[];
extern char gMatchFloat_0065a86c[];
extern char gMatchFloat_0065a894[];
extern char gMatchFloat_0065a8d0[];
extern char gMatchFloat_0065a8f8[];
extern char gMatchFloat_0065a918[];
extern char gMatchFloat_0065a948[];
extern char gMatchFloat_0065a994[];
extern char gMatchFloat_0065a9f4[];
extern char gMatchFloat_0065aa40[];
extern char gMatchFloat_0065aa80[];
extern char gMatchFloat_0065aac4[];
extern char gMatchFloat_0065aaf0[];
extern char gMatchFloat_0065ab24[];
extern char gMatchFloat_0065ab3c[];
extern char gMatchFloat_0065ab70[];
extern char gMatchFloat_0065abc0[];
extern char gMatchFloat_0065abf4[];
extern char gMatchFloat_0065ac2c[];
extern char gMatchFloat_0065ac44[];
extern char gMatchFloat_0065ac98[];
extern char gMatchFloat_0065acc0[];
extern char gMatchFloat_0065acf0[];
extern char gMatchFloat_0065ad0c[];
extern char gMatchFloat_0065ad54[];
extern char gMatchFloat_0065ad8c[];
extern char gMatchFloat_0065adcc[];
extern char gMatchFloat_0065ae00[];
extern char gMatchFloat_0065ae40[];
extern char gMatchFloat_0065ae8c[];
extern char gMatchFloat_0065aed8[];
extern char gMatchFloat_0065b108[];
extern char gMatchFloat_0065b138[];
extern char gMatchFloat_0065b16c[];
extern char gMatchFloat_0065b1ac[];
extern char gMatchFloat_0065b1f0[];
extern char gMatchFloat_0065b21c[];
extern char gMatchFloat_0065b24c[];
extern char gMatchFloat_0065b28c[];
extern char gMatchFloat_0065b2c8[];
extern char gMatchFloat_0065b2fc[];
extern char gMatchFloat_0065b32c[];
extern char gMatchFloat_0065b35c[];
extern char gMatchFloat_0065b378[];
extern char gMatchFloat_0065b390[];
extern char gMatchFloat_0065b3ac[];
extern char gMatchFloat_0065b3fc[];
extern char gMatchFloat_0065b41c[];
extern char gMatchFloat_0065b458[];
extern char gMatchFloat_0065b480[];
extern char gMatchFloat_0065b4c4[];
extern char gMatchFloat_0065b4e0[];
extern char gMatchFloat_0065b504[];
extern char gMatchFloat_0065b51c[];
extern char gMatchFloat_0065b534[];
extern char gMatchFloat_0065b54c[];
extern char gMatchFloat_0065b564[];
extern char gMatchFloat_0065b5e4[];
extern char gMatchFloat_0065b614[];
extern char gMatchFloat_0065b650[];
extern char gMatchFloat_0065b6a0[];
extern char gMatchFloat_0065b6cc[];
extern char gMatchFloat_0065b734[];
extern char gMatchFloat_0065b760[];
extern char gMatchFloat_0065b7c8[];
extern char gMatchFloat_0065b7fc[];
extern char gMatchFloat_0065b980[];
extern char gMatchFloat_0065ba34[];
extern char gMatchFloat_0065ba74[];
extern char gMatchFloat_0065bab8[];
extern char gMatchFloat_0065baf8[];
extern char gMatchFloat_0065bb34[];
extern char gMatchFloat_0065bba4[];
extern char gMatchFloat_0065bbd4[];
extern char gMatchFloat_0065bbe8[];
extern char gMatchFloat_0065bc2c[];
extern char gMatchFloat_0065bc78[];
extern char gMatchFloat_0065bca0[];
extern char gMatchFloat_0065bce0[];
extern char gMatchFloat_0065bd04[];
extern char gMatchString_00594fa8[];
extern char gMatchString_0065a600[];
#endif
// FUNCTION: CARMA2_HW 0x004a7a20
void C2_HOOK_FASTCALL SetOppoRender(tOpponent_spec* pOpponent_spec, int pRender) {
    if (gAction_replay_mode && ARGetReplayRate() < gOppo_render_zero) {
        pRender = (pRender == 0);
    }
    pOpponent_spec->car_spec->car_master_actor->render_style = (pRender == 0) ? BR_RSTYLE_NONE : BR_RSTYLE_DEFAULT;
}

// FUNCTION: CARMA2_HW 0x004013d0
void C2_HOOK_FASTCALL PointActorAlongThisBloodyVector(br_actor* pThe_actor, br_vector3* pThe_vector) {
    br_transform trans;

    trans.type = BR_TRANSFORM_LOOK_UP;
    BrVector3Copy(&trans.t.look_up.t, &pThe_actor->t.t.translate.t);
    BrVector3Copy(&trans.t.look_up.look, pThe_vector);
    BrVector3Set(&trans.t.look_up.up, 0.f, 1.f, 0.f);
    BrTransformToTransform(&pThe_actor->t, &trans);
}

// FUNCTION: CARMA2_HW 0x00401430
void C2_HOOK_FASTCALL PointActorAlongVectorWithUp(br_actor* pThe_actor, br_vector3* pLook, br_vector3* pUp) {
    br_transform trans;

    trans.type = BR_TRANSFORM_LOOK_UP;
    BrVector3Copy(&trans.t.look_up.t, &pThe_actor->t.t.translate.t);
    BrVector3Copy(&trans.t.look_up.look, pLook);
    BrVector3Copy(&trans.t.look_up.up, pUp);
    BrTransformToTransform(&pThe_actor->t, &trans);
}

// GLOBAL: CARMA2_HW 0x00676850
int gPalette_materials_initialized;

#ifdef C2_USE_ASM
#include "asm/game/opponent/004014a0_InitialiseOpponentPaletteMaterials.c"
#else
// FUNCTION: CARMA2_C 0x004014a0
void C2_HOOK_FASTCALL InitialiseOpponentPaletteMaterials(void) {
    br_material* material;
    br_colour* palette_colours;
    br_colour palette_colour;

    if (!gPalette_materials_initialized) {
        material = BrMaterialAllocate(NULL);
        palette_colours = gRender_palette->pixels;
        palette_colour = palette_colours[0x32];
        material->index_base = 0x32;
        material->colour = palette_colour;
        material->index_range = 1;
        material->flags = 0x1000;
        material->index_shade = NULL;
        material->colour_map = NULL;
        material->identifier = NULL;
        BrMaterialAdd(material);
        gMat_dk_yel = material;

        material = BrMaterialAllocate(NULL);
        palette_colours = gRender_palette->pixels;
        palette_colour = palette_colours[0x33];
        material->index_base = 0x33;
        material->colour = palette_colour;
        material->index_range = 1;
        material->flags = 0x1000;
        material->index_shade = NULL;
        material->colour_map = NULL;
        material->identifier = NULL;
        BrMaterialAdd(material);
        gMat_md_yel = material;

        material = BrMaterialAllocate(NULL);
        palette_colours = gRender_palette->pixels;
        palette_colour = palette_colours[0x34];
        material->index_base = 0x34;
        material->colour = palette_colour;
        material->index_range = 1;
        material->flags = 0x1000;
        material->index_shade = NULL;
        material->colour_map = NULL;
        material->identifier = NULL;
        BrMaterialAdd(material);
        gMat_lt_yel = material;

        material = BrMaterialAllocate(NULL);
        palette_colours = gRender_palette->pixels;
        palette_colour = palette_colours[2];
        material->index_base = 2;
        material->colour = palette_colour;
        material->index_range = 1;
        material->flags = 0x1000;
        material->index_shade = NULL;
        material->colour_map = NULL;
        material->identifier = NULL;
        BrMaterialAdd(material);
        gMat_dk_red = material;

        material = BrMaterialAllocate(NULL);
        palette_colours = gRender_palette->pixels;
        palette_colour = palette_colours[3];
        material->index_base = 3;
        material->colour = palette_colour;
        material->index_range = 1;
        material->flags = 0x1000;
        material->index_shade = NULL;
        material->colour_map = NULL;
        material->identifier = NULL;
        BrMaterialAdd(material);
        gMat_md_red = material;

        material = BrMaterialAllocate(NULL);
        palette_colours = gRender_palette->pixels;
        palette_colour = palette_colours[4];
        material->index_base = 4;
        material->colour = palette_colour;
        material->index_range = 1;
        material->flags = 0x1000;
        material->index_shade = NULL;
        material->colour_map = NULL;
        material->identifier = NULL;
        BrMaterialAdd(material);
        gMat_lt_red = material;

        material = BrMaterialAllocate(NULL);
        palette_colours = gRender_palette->pixels;
        palette_colour = palette_colours[0x42];
        material->index_base = 0x42;
        material->colour = palette_colour;
        material->index_range = 1;
        material->flags = 0x1000;
        material->index_shade = NULL;
        material->colour_map = NULL;
        material->identifier = NULL;
        BrMaterialAdd(material);
        gMat_dk_grn = material;

        material = BrMaterialAllocate(NULL);
        palette_colours = gRender_palette->pixels;
        palette_colour = palette_colours[0x43];
        material->index_base = 0x43;
        material->colour = palette_colour;
        material->index_range = 1;
        material->flags = 0x1000;
        material->index_shade = NULL;
        material->colour_map = NULL;
        material->identifier = NULL;
        BrMaterialAdd(material);
        gMat_md_grn = material;

        material = BrMaterialAllocate(NULL);
        palette_colours = gRender_palette->pixels;
        palette_colour = palette_colours[0x44];
        material->index_base = 0x44;
        material->colour = palette_colour;
        material->index_range = 1;
        material->flags = 0x1000;
        material->index_shade = NULL;
        material->colour_map = NULL;
        material->identifier = NULL;
        BrMaterialAdd(material);
        gMat_lt_grn = material;

        gMat_dk_blu = CreateSimpleMaterial(0xa2);
        gMat_lt_blu = CreateSimpleMaterial(0xa4);
        gMat_dk_turq = CreateSimpleMaterial(0x82);
        gMat_lt_turq = CreateSimpleMaterial(0x84);
        gMat_dk_gry = CreateSimpleMaterial(0xfd);
        gMat_md_gry = CreateSimpleMaterial(0xfe);
        material = CreateSimpleMaterial(0xff);
        gPalette_materials_initialized = 1;
        gMat_lt_gry = material;
    }
    FUN_004af490();
    ShowDronePaths();
}
#endif

void C2_HOOK_FASTCALL ReallocExtraPathNodes(int pCount) {
    tPath_node* nodes;

    C2_HOOK_BUG_ON(sizeof(tPath_node) != 0x20);

    if (pCount != 0) {

        nodes = BrMemAllocate((gProgram_state.AI_vehicles.number_of_path_nodes + pCount) * sizeof(tPath_node), kMem_oppo_new_nodes);
        memcpy(nodes, gProgram_state.AI_vehicles.path_nodes, gProgram_state.AI_vehicles.number_of_path_nodes * sizeof(tPath_node));

        if (gProgram_state.AI_vehicles.path_nodes != NULL) {
            BrMemFree(gProgram_state.AI_vehicles.path_nodes);
        }
        gProgram_state.AI_vehicles.path_nodes = nodes;
        gProgram_state.AI_vehicles.number_of_path_nodes += pCount;
    }
    DoNotDprintf_opponent("ReallocExtraPathNodes(): Allocated %d bytes for %d path nodes", (pCount + gProgram_state.AI_vehicles.number_of_path_nodes) * sizeof(tPath_node), pCount);
}

void C2_HOOK_FASTCALL ReallocExtraPathSections(int pCount) {
    tPath_section* sections;

    C2_HOOK_BUG_ON(sizeof(tPath_section) != 0x14);

    if (pCount != 0) {

        sections = BrMemAllocate((gProgram_state.AI_vehicles.number_of_path_sections + pCount) * sizeof(tPath_section), kMem_oppo_new_sections);
        memcpy(sections, gProgram_state.AI_vehicles.path_sections, gProgram_state.AI_vehicles.number_of_path_sections * sizeof(tPath_section));

        if (gProgram_state.AI_vehicles.path_sections != NULL) {
            BrMemFree(gProgram_state.AI_vehicles.path_sections);
        }
        gProgram_state.AI_vehicles.path_sections = sections;
        gProgram_state.AI_vehicles.number_of_path_sections += pCount;
    }
    DoNotDprintf_opponent("ReallocExtraPathSections(): Allocated %d bytes for %d path sections", (pCount + gProgram_state.AI_vehicles.number_of_path_sections) * sizeof(tPath_section), pCount);
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004a9610_LoadInOppoPaths.c"
#else
// FUNCTION: CARMA2_C 0x004a9610
void C2_HOOK_FASTCALL LoadInOppoPaths(FILE* pF) {
    char s[256];
    int count_nodes;
    int count_sections;
    int i;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tProgram_state, current_car, 0xac);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tProgram_state, player_name, 0x1a10);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tProgram_state, special_volumes, 0x1c00);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tProgram_state, AI_vehicles, 0x1c20);
    C2_HOOK_BUG_ON(sizeof(tFollow_path_data) != 0x58);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tFollow_path_data, struggle_time, 0x0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tFollow_path_data, last_struggle_section, 0x30);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tFollow_path_data, corner_width, 0x50);
    C2_HOOK_BUG_ON(sizeof(tOpponent_spec) != 0x1a4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOpponent_spec, index, 0x0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOpponent_spec, current_objective, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOpponent_spec, player_to_oppo_v, 0x40);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOpponent_spec, nnext_sections, 0x7c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOpponent_spec, complete_race_data, 0xb8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOpponent_spec, follow_path_data, 0xbc);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOpponent_spec, pursue_car_data, 0x114);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tIntelligent_vehicles, number_of_path_nodes, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tIntelligent_vehicles, number_of_path_sections, 0xc);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tIntelligent_vehicles, cop_start_points, 0x10);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tIntelligent_vehicles, cop_start_vectors, 0x88);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tIntelligent_vehicles, opponents, 0x100);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tIntelligent_vehicles, cops, 0x3238);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tIntelligent_vehicles, path_nodes, 0x42a0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tIntelligent_vehicles, path_sections, 0x42a4);

    DoNotDprintf_opponent("Start of LoadInOppoPaths()...");
    gProgram_state.AI_vehicles.number_of_path_nodes = 0;
    gProgram_state.AI_vehicles.number_of_path_sections = 0;
    gProgram_state.AI_vehicles.path_nodes = NULL;
    gProgram_state.AI_vehicles.path_sections = NULL;
    gBit_per_node = NULL;
    gBIG_APC_index = -1;

    for (;;) {
        if (!GetALineAndDontArgue(pF, s)) {
            return;
        }
        if (strcmp(s, "START OF OPPONENT PATHS") == 0) {
            break;
        }
    }

    /* Number of path nodes */
    count_nodes = GetAnInt(pF);
    ReallocExtraPathNodes(count_nodes);

    for (i = 0; i < gProgram_state.AI_vehicles.number_of_path_nodes; i++) {
        br_vector3 pos;

        /* Node #i */
        GetThreeFloats(pF, &pos.v[0], &pos.v[1], &pos.v[2]);
        BrVector3Copy(&gProgram_state.AI_vehicles.path_nodes[i].pos, &pos);
        gProgram_state.AI_vehicles.path_nodes[i].number_of_sections = 0;
    }

    /* Number of path sections */
    count_sections = GetAnInt(pF);
    ReallocExtraPathSections(count_sections);

    for (i = 0; i < gProgram_state.AI_vehicles.number_of_path_sections; i++) {
        br_scalar scalars[8];
        br_vector3 dp;
        int j;

        C2_HOOK_BUG_ON(BR_ASIZE(scalars) != 8);

        PossibleService();

        /* Section #i: node[0], node[1], min_speed[0], max_speed[0], min_speed[1], max_speed[1], width, type*/
        GetNScalars(pF, BR_ASIZE(scalars), scalars);
        gProgram_state.AI_vehicles.path_sections[i].node_indices[0] = (tU16)scalars[0];
        gProgram_state.AI_vehicles.path_sections[i].node_indices[1] = (tU16)scalars[1];
        gProgram_state.AI_vehicles.path_sections[i].min_speed[0] = (tU8)scalars[2];
        gProgram_state.AI_vehicles.path_sections[i].max_speed[0] = (tU8)scalars[3];
        gProgram_state.AI_vehicles.path_sections[i].min_speed[1] = (tU8)scalars[4];
        gProgram_state.AI_vehicles.path_sections[i].max_speed[1] = (tU8)scalars[5];
        gProgram_state.AI_vehicles.path_sections[i].width = scalars[6];

        BrVector3Sub(&dp,
            &gProgram_state.AI_vehicles.path_nodes[gProgram_state.AI_vehicles.path_sections[i].node_indices[0]].pos,
            &gProgram_state.AI_vehicles.path_nodes[gProgram_state.AI_vehicles.path_sections[i].node_indices[1]].pos);
        gProgram_state.AI_vehicles.path_sections[i].length = BrVector3Length(&dp);

        if (scalars[7] < 1000.0f) {
            gProgram_state.AI_vehicles.path_sections[i].type = (tU8)scalars[7];
            gProgram_state.AI_vehicles.path_sections[i].one_way = 0;
        } else {
            gProgram_state.AI_vehicles.path_sections[i].type = (tU8)(scalars[7] - 1000.0f);
            gProgram_state.AI_vehicles.path_sections[i].one_way = 1;
        }
        for (j = 0; j < 2; j++) {
            tPath_node* node_ptr;

            node_ptr = &gProgram_state.AI_vehicles.path_nodes[gProgram_state.AI_vehicles.path_sections[i].node_indices[j]];
            if (node_ptr->number_of_sections >= 8) {
                DoNotDprintf_opponent("ERROR: Too many sections (including section #%d) attached to node #%d",
                    i, gProgram_state.AI_vehicles.path_sections[i].node_indices[j]);
            } else {
                node_ptr->sections[node_ptr->number_of_sections] = (tS16)i;
                node_ptr->number_of_sections += 1;
            }
        }
    }

    if (gAusterity_mode || gNet_mode != eNet_mode_none) {

        gProgram_state.AI_vehicles.number_of_cops = GetAnInt(pF);
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
            GetALineAndDontArgue(pF, s);
        }
        gProgram_state.AI_vehicles.number_of_cops = 0;
    } else {

        gProgram_state.AI_vehicles.number_of_cops = GetAnInt(pF);
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
            br_scalar scalars[6];
            br_vector3 cop_to_section;
            br_vector3 intersect;
            br_vector3 section_v;
            br_scalar distance;

            C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(scalars) != 6);

            PossibleService();

            /* x, y, z, type[0], type[1], type[2] */
            GetNScalars(pF, CARPOCALYPSE2_ASIZE(scalars), scalars);
            BrVector3Set(&gProgram_state.AI_vehicles.cop_start_points[i],
                scalars[0], scalars[1], scalars[2]);

            if (scalars[3] == 9.0f && scalars[4] == 9.0f && scalars[5] == 9.0f) {
                gBIG_APC_index = i;
            }

            FindNearestPathSection(&gProgram_state.AI_vehicles.cop_start_points[i], &cop_to_section, &intersect, &distance);
            BrVector3Cross(&gProgram_state.AI_vehicles.cop_start_vectors[i],
                &y_unit_vector, &cop_to_section);
            BrVector3Sub(&section_v, &intersect, &gProgram_state.AI_vehicles.cop_start_points[i]);
            if (BrVector3Dot(&gProgram_state.AI_vehicles.cop_start_vectors[i], &section_v) < 0.0f) {
                BrVector3Negate(&gProgram_state.AI_vehicles.cop_start_vectors[i], &gProgram_state.AI_vehicles.cop_start_vectors[i]);
            }
        }
    }

    for (;;) {
        GetALineAndDontArgue(pF, s);
        if (strcmp(s, "END OF OPPONENT PATHS") == 0) {
            break;
        }
    }

    if (gProgram_state.AI_vehicles.number_of_path_sections != 0) {
        gBit_per_node = BrMemAllocate((gProgram_state.AI_vehicles.number_of_path_nodes + 7) / 8, kMem_oppo_bit_per_node);
    } else {
        gBit_per_node = NULL;
    }
    DoNotDprintf_opponent("End of LoadInOppoPaths(), totals:");
    DoNotDprintf_opponent("Nodes: %d", gProgram_state.AI_vehicles.number_of_path_nodes);
    DoNotDprintf_opponent("Sections: %d", gProgram_state.AI_vehicles.number_of_path_sections);
}
#endif

// FUNCTION: CARMA2_HW 0x004aa400
int C2_HOOK_FASTCALL PointVisibleFromHere(br_vector3* pFrom, br_vector3* pTo) {
    br_vector3 from;
    br_vector3 dir;
    br_vector3 norm;
    br_scalar t;
    br_material* material;

    BrVector3Sub(&dir, pTo, pFrom);
    BrVector3Copy(&from, pFrom);
    from.v[1] -= gOppo_pursuit_height_offset;
    dir.v[1] -= gOppo_pursuit_height_offset;
    FindFace(&from, &dir, &norm, &t, &material);
    if (t > gOppo_pursuit_one) {
        return 1;
    } else {
        return 0;
    }
}

int C2_HOOK_FASTCALL OpponentRepairNecessary(tOpponent_spec* pOpponent_spec) {
    int i;
    tDamage_unit* damage;

    for (i = 0, damage = pOpponent_spec->car_spec->damage_units;
            i < (int)CARPOCALYPSE2_ASIZE(pOpponent_spec->car_spec->damage_units);
            i++, damage++) {
        if (i != eDamage_driver && damage != NULL) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004ad910
void C2_HOOK_FASTCALL PossiblyRepairOpponent(tOpponent_spec* pOpponent_spec) {
    char message[256];
    char headup[256];

    if (((tU16)pOpponent_spec->car_spec->car_ID >> 8) != 3
            && gTime_stamp_for_this_munging > pOpponent_spec->next_repair_check
            && pOpponent_spec->cheating
            && pOpponent_spec->current_objective != eOOT_levitate
            && pOpponent_spec->current_objective != eOOT_knackered_and_freewheeling
            && !pOpponent_spec->car_spec->knackered) {
        pOpponent_spec->next_repair_check = IRandomBetween(0, 2000) + 3000 + gTime_stamp_for_this_munging;
        if (gTime_stamp_for_this_munging > pOpponent_spec->car_spec->field_0x1548 + pOpponent_spec->repair_interval) {
            if (OpponentRepairNecessary(pOpponent_spec)) {
                DoNotDprintf_opponent("*** Opponent %d, REPAIRING, timestamp %d", pOpponent_spec->car_spec->driver_name, gTime_stamp_for_this_munging);
                TotallyRepairACar(pOpponent_spec->car_spec);
                sprintf(message, "%s %s", pOpponent_spec->car_spec->driver_name, GetMiscString(0x111));
                strcpy(headup, message);
                pOpponent_spec->repair_interval = IRandomBetween(gMinTimeOpponentRepair, gMaxTimeOpponentRepair) * 60000;
                pOpponent_spec->last_repair_time = gTime_stamp_for_this_munging;
                DoNotDprintf_opponent("*** Opponent %s, repair_interval is %d", pOpponent_spec->car_spec->driver_name, pOpponent_spec->repair_interval);
            }
        }
    }
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004adae0_CalcPlayerConspicuousness.c"
#else
// FUNCTION: CARMA2_C 0x004adae0
void C2_HOOK_FASTCALL CalcPlayerConspicuousness(tOpponent_spec* pOpponent_spec)  {
    br_vector3 pos_in_cop_space;
    br_matrix34 inverse_transform;

    if (pOpponent_spec->next_player_visibility_check >= gTime_stamp_for_this_munging) {
        return;
    }
    pOpponent_spec->player_in_view_now = 0;
    if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
        pOpponent_spec->next_player_visibility_check = gTime_stamp_for_this_munging + IRandomBetween(0, 900) + 100;
        if (pOpponent_spec->player_to_oppo_d < 20.f) {
            BrMatrix34LPInverse(&inverse_transform, &pOpponent_spec->car_spec->car_master_actor->t.t.mat);
            BrMatrix34ApplyP(&pos_in_cop_space, &gProgram_state.current_car.car_master_actor->t.t.translate.t, &inverse_transform);
            if (pos_in_cop_space.v[2] < 0.f && PointVisibleFromHere(&gProgram_state.current_car.car_master_actor->t.t.translate.t, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t)) {
                pOpponent_spec->player_in_view_now = 1;
                pOpponent_spec->acknowledged_piv = 0;
            }
        }
    } else {
        pOpponent_spec->next_player_visibility_check = gTime_stamp_for_this_munging + IRandomBetween(0, 900) + 4000;
        DoNotDprintf_opponent("%s: Time now: %9.2f; next vis check at %9.2f", pOpponent_spec->car_spec->driver_name, gTime_stamp_for_this_munging / 1000.f, pOpponent_spec->next_player_visibility_check / 1000.0f);
        if (pOpponent_spec->player_to_oppo_d < 50.f && PointVisibleFromHere(&gProgram_state.current_car.car_master_actor->t.t.translate.t, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t)) {
            pOpponent_spec->player_in_view_now = 1;
            pOpponent_spec->acknowledged_piv = 0;
        }
    }
}
#endif

/* How long (ms) the pursuer keeps driving at a pursuee it can no longer see before it switches to its trail. */
#define PURSUE_SIGHT_MEMORY_MS 3000
/* Delay (ms) between two line-of-sight rays towards the pursuee. */
#define PURSUE_VISIBILITY_RECHECK_MS 900
/* Pursuee trails are at least this many nodes long to be followed (the two seed nodes carry no route). */
#define PURSUE_MIN_TRAIL_NODES 2
/* Trail sections are numbered from here (see FindNearestGeneralSection); follow_path_data.section_no counts down. */
#define PURSUE_TRAIL_SECTION_BASE 15000

/**
 * Decides which line-of-sight test (if any) the pursuit has to make this frame.
 *
 * @param pCheating           Whether the opponent is currently cheating (spec->cheating).
 * @param pPlayer_in_view_now Whether the player is on screen / in view (spec->player_in_view_now).
 * @param pDistance           Distance from the opponent to the player (spec->player_to_oppo_d), world units.
 * @param pNow                Current time stamp (ms).
 * @param pNext_check         Earliest time (ms) the next sight ray may be cast (time_of_next_visibility_check).
 * @return What UpdatePursueeVisibility has to do; see tPursuee_visibility_check.
 */
tPursuee_visibility_check C2_HOOK_FASTCALL ClassifyPursueeVisibility(int pCheating, int pPlayer_in_view_now, float pDistance, tU32 pNow, tU32 pNext_check) {
    if (pCheating) {
        /* A cheating opponent only ever pursues what is close enough, and always ray-tests it. */
        return pDistance < gOppo_pursuit_cheat_distance ? ePVC_cheat_ray : ePVC_lost;
    }
    if (pPlayer_in_view_now) {
        return ePVC_seen;
    }
    if (pNow > pNext_check && pDistance < gOppo_pursuit_sight_distance) {
        return ePVC_sight_ray;
    }
    return ePVC_unchanged;
}

/**
 * Applies the outcome of a visibility check to the pursuit state.
 *
 * @param pData        Pursuit state; time_pursuee_last_visible / time_of_next_visibility_check are updated.
 * @param pCheck       Result of ClassifyPursueeVisibility.
 * @param pRay_visible Whether the sight ray towards the pursuee was unobstructed (only read for the *_ray checks).
 * @param pNow         Current time stamp (ms).
 */
void C2_HOOK_FASTCALL ApplyPursueeVisibility(tPursue_car_data* pData, tPursuee_visibility_check pCheck, int pRay_visible, tU32 pNow) {
    switch (pCheck) {
    case ePVC_lost:
        pData->time_pursuee_last_visible = 0;
        break;
    case ePVC_cheat_ray:
        pData->time_pursuee_last_visible = pRay_visible ? pNow : 0;
        break;
    case ePVC_seen:
        pData->time_pursuee_last_visible = pNow;
        pData->time_of_next_visibility_check = pNow + PURSUE_VISIBILITY_RECHECK_MS;
        break;
    case ePVC_sight_ray:
        /* A blocked ray leaves the old sighting (and the recheck time) alone, so a brief occlusion is forgiven. */
        if (pRay_visible) {
            pData->time_pursuee_last_visible = pNow;
            pData->time_of_next_visibility_check = pNow + PURSUE_VISIBILITY_RECHECK_MS;
        }
        break;
    case ePVC_unchanged:
        break;
    }
}

/**
 * Refreshes tPursue_car_data.time_pursuee_last_visible for the pursuit objective, casting the sight ray from
 * the pursuee to the pursuer when ClassifyPursueeVisibility asks for one.
 *
 * @param pOpponent_spec Pursuing opponent; its pursuee and both car actors must be set.
 */
static void UpdatePursueeVisibility(tOpponent_spec* pOpponent_spec) {
    tPursue_car_data* data;
    tPursuee_visibility_check check;
    int ray_visible;

    data = &pOpponent_spec->pursue_car_data;
    check = ClassifyPursueeVisibility(pOpponent_spec->cheating, pOpponent_spec->player_in_view_now, pOpponent_spec->player_to_oppo_d,
        gTime_stamp_for_this_munging, data->time_of_next_visibility_check);
    ray_visible = 0;
    if (check == ePVC_cheat_ray || check == ePVC_sight_ray) {
        ray_visible = PointVisibleFromHere(&data->pursuee->car_master_actor->t.t.translate.t,
            &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t);
    }
    ApplyPursueeVisibility(data, check, ray_visible, gTime_stamp_for_this_munging);
}

/**
 * Chooses how the pursuit should change after the visibility update.
 *
 * @param pNow                Current time stamp (ms).
 * @param pTime_last_visible  time_pursuee_last_visible (ms).
 * @param pState              Current tPursue_car_data.state (an ePCS_*).
 * @param pTrail_nodes        Number of nodes recorded in the pursuee's my_trail.
 * @return ePSA_start_line_of_sight while the pursuee was seen within PURSUE_SIGHT_MEMORY_MS and the state is not
 *         line of sight yet; ePSA_give_up when it is out of sight with too short a trail to follow;
 *         ePSA_start_trail when it is out of sight and the state is not trail-following yet;
 *         ePSA_keep_state otherwise.
 */
tPursue_sight_action C2_HOOK_FASTCALL ChoosePursueSightAction(tU32 pNow, tU32 pTime_last_visible, int pState, int pTrail_nodes) {
    if (pNow < pTime_last_visible + PURSUE_SIGHT_MEMORY_MS) {
        return pState == ePCS_following_line_of_sight ? ePSA_keep_state : ePSA_start_line_of_sight;
    }
    if (pTrail_nodes < PURSUE_MIN_TRAIL_NODES) {
        return ePSA_give_up;
    }
    return pState == ePCS_following_trail ? ePSA_keep_state : ePSA_start_trail;
}

/**
 * Whether a trail section found by FindNearestGeneralSection is close enough to join.
 *
 * @param pSection  Section number found (-1 when none).
 * @param pDistance Distance from the pursuer to the trail section, world units.
 * @return Non-zero when pSection is a section and within gOppo_pursuit_trail_distance.
 */
int C2_HOOK_FASTCALL PursueTrailSectionUsable(int pSection, float pDistance) {
    return pSection != -1 && pDistance <= gOppo_pursuit_trail_distance;
}

/**
 * Decides what a trail-following pursuer does about the pursuee's trail having moved (nodes shifted this frame).
 * The trail drops its oldest node when it grows past its capacity; every drop moves the pursuer's route one
 * section nearer to the head, so the section number counts down until the trail base is reached, after which the
 * pursuer has to look its section up again.
 *
 * @param pNodes_shifted Pursuee my_trail.nodes_shifted_this_frame.
 * @param pSection_no    Pursuer's follow_path_data.section_no.
 * @return ePTS_follow_as_is, ePTS_shift_section or ePTS_refind_section.
 */
tPursue_trail_step C2_HOOK_FASTCALL ChoosePursueTrailStep(int pNodes_shifted, int pSection_no) {
    if (!pNodes_shifted) {
        return ePTS_follow_as_is;
    }
    return pSection_no > PURSUE_TRAIL_SECTION_BASE ? ePTS_shift_section : ePTS_refind_section;
}

/**
 * Switches a pursuit to following the pursuee's trail: finds the nearest trail section to the pursuer and starts
 * driving it. Falls back to a new "get near player" objective when no trail section is close enough.
 *
 * @param pOpponent_spec Pursuing opponent.
 * @return 1 if the trail is being followed, 0 if the objective was replaced (the caller must stop processing).
 */
static int PursueEnterTrail(tOpponent_spec* pOpponent_spec) {
    tPursue_car_data* data;
    tCar_spec* car;
    br_vector3 direction;
    br_vector3 intersect;
    br_scalar distance;
    tS16 section;

    data = &pOpponent_spec->pursue_car_data;
    car = pOpponent_spec->car_spec;
    section = FindNearestGeneralSection(data->pursuee, &car->car_master_actor->t.t.translate.t, &direction, &intersect, &distance);
    data->state = ePCS_following_trail;
    if (!PursueTrailSectionUsable(section, distance)) {
        DoNotDprintf_opponent("%s: Completing pursuit objective because pursuee's trail is too far away (%f)", car->driver_name, (double)distance);
        NewObjective(pOpponent_spec, eOOT_get_near_player);
        return 0;
    }
    DoNotDprintf_opponent("%s: Commencing ePCS_following_trail state", car->driver_name);
    pOpponent_spec->follow_path_data.section_no = section;
    ProcessFollowPath(pOpponent_spec, ePOC_start, 1, 0, 0);
    return 1;
}

/**
 * Drives one frame of ePCS_following_trail: keeps the pursuer's section number in step with the pursuee's trail,
 * re-finding the nearest visible trail section when it has run past the start, then follows the path.
 *
 * @param pOpponent_spec Pursuing opponent.
 * @return 1 normally, 0 if the objective was replaced because the trail was lost or the path ended.
 */
static int PursueFollowTrail(tOpponent_spec* pOpponent_spec) {
    tPursue_car_data* data;
    tCar_spec* car;
    br_vector3 direction;
    br_vector3 intersect;
    br_scalar distance;
    tS16 section;
    tFollow_path_result result;

    data = &pOpponent_spec->pursue_car_data;
    car = pOpponent_spec->car_spec;
    switch (ChoosePursueTrailStep(data->pursuee->my_trail.nodes_shifted_this_frame, pOpponent_spec->follow_path_data.section_no)) {
    case ePTS_shift_section:
        pOpponent_spec->follow_path_data.section_no--;
        break;
    case ePTS_refind_section:
        data->state = ePCS_following_trail;
        section = FindNearestGeneralSection(data->pursuee, &car->car_master_actor->t.t.translate.t, &direction, &intersect, &distance);
        DoNotDprintf_opponent("%s: Looking for the trail again, nearest section %d", car->driver_name, (int)section);
        if (!PursueTrailSectionUsable(section, distance)
                || !PointVisibleFromHere(&intersect, &car->car_master_actor->t.t.translate.t)) {
            DoNotDprintf_opponent("%s: Completing pursuit objective because the trail is lost (%f)", car->driver_name, (double)distance);
            NewObjective(pOpponent_spec, eOOT_get_near_player);
            return 0;
        }
        pOpponent_spec->follow_path_data.section_no = section;
        ProcessFollowPath(pOpponent_spec, ePOC_start, 1, 0, 0);
        break;
    case ePTS_follow_as_is:
        break;
    }
    DoNotDprintf_opponent("%s: Following trail, section %d, node %d", car->driver_name,
        (int)pOpponent_spec->follow_path_data.section_no, (int)data->pursuee->my_trail.number_of_nodes - 1);
    result = ProcessFollowPath(pOpponent_spec, ePOC_run, 1, 0, 0);
    if (result == eFPR_given_up || result == eFPR_end_of_path) {
        NewObjective(pOpponent_spec, eOOT_get_near_player);
        return 0;
    }
    return 1;
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004ab190_ProcessPursueAndTwat.c"
#else
// FUNCTION: CARMA2_C 0x004ab190
void C2_HOOK_FASTCALL ProcessPursueAndTwat(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    tPursue_car_data* data;
    tCar_spec* car;
    br_vector3 gap;
    br_vector3 rel_v;
    br_scalar distance;
    br_scalar closing;
    br_scalar lead;

    data = &pOpponent_spec->pursue_car_data;
    car = pOpponent_spec->car_spec;
    switch (pCommand) {
    case ePOC_start:
        DoNotDprintf_opponent("%s: ProcessPursueAndTwat() - new objective started", car->driver_name);
        data->direct_line_nodes[0].number_of_sections = 1;
        data->direct_line_nodes[0].sections[0] = 10000;
        data->direct_line_nodes[1].number_of_sections = 1;
        data->direct_line_nodes[1].sections[0] = 10000;
        data->direct_line_section.node_indices[0] = 10000;
        data->direct_line_section.node_indices[1] = 10001;
        data->direct_line_section.min_speed[0] = 0;
        data->direct_line_section.min_speed[1] = 0;
        data->direct_line_section.max_speed[0] = 255;
        data->direct_line_section.max_speed[1] = 255;
        data->direct_line_section.width = 0.5f;
        data->direct_line_section.type = ePST_normal;
        data->direct_line_section.one_way = 0;
        data->start_backup_time = 0;
        data->time_of_next_visibility_check = 0;
        data->time_pursuee_last_visible = 0;
        data->time_last_twatted_em = 0;
        data->time_last_away_from_pursuee = gTime_stamp_for_this_munging;
        data->state = ePCS_what_now;
        return;
    case ePOC_run:
        if (CAR_SPEC_IS_ROZZER(car) && pOpponent_spec->distance_from_home > gOppo_pursuit_precinct_distance) {
            DoNotDprintf_opponent("%s: Completing pursuit objective because I'm out of my precinct", car->driver_name);
            NewObjective(pOpponent_spec, eOOT_return_to_start);
            return;
        }
        data->direct_line_section.length = MAX(pOpponent_spec->player_to_oppo_d, gOppo_pursuit_near_distance);
        if (pOpponent_spec->player_to_oppo_d > gOppo_pursuit_near_distance) {
            data->time_last_away_from_pursuee = gTime_stamp_for_this_munging;
        }
        if (pOpponent_spec->field_0xb4 != 3 && gOpponents[pOpponent_spec->index].psyche.grudge_against_player < 15) {
            DoNotDprintf_opponent("%s: Completing pursuit objective because I'm happy now", car->driver_name);
            ObjectiveComplete(pOpponent_spec);
            return;
        }
        if (data->state != ePCS_backing_up) {
            if (data->pursuee != NULL
                && data->time_last_twatted_em + 1000 < gTime_stamp_for_this_munging
                && gTime_stamp_for_this_munging < data->time_last_twatted_em + 3000
                && BrVector3Length(&data->pursuee->collision_info->v) < gOppo_pursuit_stationary_speed) {
                DoNotDprintf_opponent("%s: Backing up because we're 'stationary' after colliding with pursuee", car->driver_name);
                data->start_backup_time = gTime_stamp_for_this_munging;
                data->state = ePCS_backing_up;
            } else if (data->time_last_away_from_pursuee + 7000 < gTime_stamp_for_this_munging
                && data->time_last_twatted_em + 7000 < gTime_stamp_for_this_munging
                && data->start_backup_time + 10000 < gTime_stamp_for_this_munging) {
                DoNotDprintf_opponent("%s: Backing up because we're too close to pursuee without having twatted him", car->driver_name);
                data->start_backup_time = gTime_stamp_for_this_munging;
                data->state = ePCS_backing_up;
            } else if (data->pursuee != NULL && data->pursuee->car_master_actor != NULL && car->car_master_actor != NULL) {
                /* Not backing up: refresh when the pursuee was last seen, then fall back from line of sight to
                 * its breadcrumb trail (my_trail) once it has been out of sight for PURSUE_SIGHT_MEMORY_MS. */
                UpdatePursueeVisibility(pOpponent_spec);
                switch (ChoosePursueSightAction(gTime_stamp_for_this_munging, data->time_pursuee_last_visible, data->state, data->pursuee->my_trail.number_of_nodes)) {
                case ePSA_start_line_of_sight:
                    DoNotDprintf_opponent("%s: Commencing ePCS_following_line_of_sight state", car->driver_name);
                    data->state = ePCS_following_line_of_sight;
                    ProcessFollowPath(pOpponent_spec, ePOC_start, 1, 1, 0);
                    break;
                case ePSA_give_up:
                    DoNotDprintf_opponent("%s: Completing pursuit objective because pursuee's trail is too short", car->driver_name);
                    NewObjective(pOpponent_spec, eOOT_get_near_player);
                    return;
                case ePSA_start_trail:
                    if (!PursueEnterTrail(pOpponent_spec)) {
                        return;
                    }
                    break;
                case ePSA_keep_state:
                    break;
                }
            }
        }
        switch (data->state) {
        case ePCS_backing_up:
            if (data->start_backup_time + 2200 < gTime_stamp_for_this_munging) {
                car->acc_force = 0.f;
                car->brake_force = car->collision_info->M * gOppo_pursuit_reverse_brake;
                if (data->start_backup_time + 3000 < gTime_stamp_for_this_munging) {
                    car->brake_force = 0.f;
                    data->state = ePCS_what_now;
                    DoNotDprintf_opponent("%s: Finished backing up.", car->driver_name);
                }
            } else {
                car->curvature = 0.f;
                car->brake_force = 0.f;
                car->acc_force = car->collision_info->M * gOppo_pursuit_reverse_acceleration;
            }
            break;
        case ePCS_following_line_of_sight:
            if (data->pursuee == NULL || data->pursuee->car_master_actor == NULL || car->car_master_actor == NULL) {
                break;
            }
            BrVector3Copy(&data->direct_line_nodes[0].pos, &car->car_master_actor->t.t.translate.t);
            BrVector3Sub(&gap, &data->pursuee->car_master_actor->t.t.translate.t, &car->car_master_actor->t.t.translate.t);
            distance = BrVector3Length(&gap);
            BrVector3Sub(&rel_v, &data->pursuee->collision_info->v, &car->collision_info->v);
            closing = BrVector3Length(&rel_v);
            if (closing < gOppo_pursuit_one) {
                lead = 0.f;
            } else {
                lead = distance / closing * gOppo_pursuit_velocity_scale;
            }
            BrVector3Scale(&data->direct_line_nodes[1].pos, &data->pursuee->collision_info->v, lead);
            BrVector3Accumulate(&data->direct_line_nodes[1].pos, &data->pursuee->car_master_actor->t.t.translate.t);
            ProcessFollowPath(pOpponent_spec, ePOC_run, 1, 1, distance < gOppo_pursuit_minimum_velocity_ratio);
            break;
        case ePCS_following_trail:
            if (data->pursuee == NULL || data->pursuee->car_master_actor == NULL || car->car_master_actor == NULL) {
                break;
            }
            if (!PursueFollowTrail(pOpponent_spec)) {
                return;
            }
            break;
        case ePCS_what_now:
            break;
        }
        return;
    default:
        return;
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004a9c50
void C2_HOOK_FASTCALL DisposeOpponentPaths(void) {
    if (gProgram_state.AI_vehicles.path_nodes != NULL) {
        BrMemFree(gProgram_state.AI_vehicles.path_nodes);
    }
    if (gProgram_state.AI_vehicles.path_sections != NULL) {
        BrMemFree(gProgram_state.AI_vehicles.path_sections);
    }
    if (gBit_per_node != NULL) {
        BrMemFree(gBit_per_node);
    }

    gProgram_state.AI_vehicles.number_of_path_nodes = 0;
    gProgram_state.AI_vehicles.number_of_path_sections = 0;
    gProgram_state.AI_vehicles.path_nodes = NULL;
    gProgram_state.AI_vehicles.path_sections = NULL;
    gBit_per_node = NULL;
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004a9cb0_UpdateViewedOpponentHeadup.c"
#else
// FUNCTION: CARMA2_C 0x004a9cb0
void C2_HOOK_FASTCALL UpdateViewedOpponentHeadup(void) {
    int i;
    tOpponent_spec* opponent;
    tCar_spec** car_specs;
    int* opponent_data;
    int displayed_section_no;
    const char* cheating_marker;
    int section_no;
    const char* direction;
    const char* extra_section;
    char message[256];
    tCar_spec* viewed_car;

    viewed_car = gCar_to_view;
    if (viewed_car == NULL || viewed_car->driver != eDriver_oppo) {
        message[0] = '\0';
    } else {
        if ((viewed_car->car_ID & 0xff00) == 0x0200) {
            for (i = 0, car_specs = &gProgram_state.AI_vehicles.opponents[0].car_spec;
                i < gProgram_state.AI_vehicles.number_of_opponents;
                i++, car_specs += sizeof(tOpponent_spec) / sizeof(*car_specs)) {
                if (*car_specs == viewed_car) {
                    opponent_data = (int*)&gProgram_state.AI_vehicles.opponents[0]
                        + i * sizeof(tOpponent_spec) / sizeof(int);
                    goto opponent_found;
                }
            }
        } else if ((viewed_car->car_ID & 0xff00) == 0x0300) {
            for (i = 0, car_specs = &gProgram_state.AI_vehicles.cops[0].car_spec;
                i < gNumber_of_cops_before_faffage;
                i++, car_specs += sizeof(tOpponent_spec) / sizeof(*car_specs)) {
                if (*car_specs == viewed_car) {
                    opponent_data = (int*)&gProgram_state.AI_vehicles.cops[0]
                        + i * sizeof(tOpponent_spec) / sizeof(int);
                    goto opponent_found;
                }
            }
        }
        opponent_data = NULL;

opponent_found:
        opponent = (tOpponent_spec*)opponent_data;
        section_no = opponent->follow_path_data.section_no;
        cheating_marker = "*";
        if (!opponent->cheating) {
            cheating_marker = "";
        }

        if (section_no < 20000 || opponent->next_sections[section_no - 20000].direction != 0) {
            direction = "1";
        } else {
            direction = "0";
        }
        if (section_no < 15000 || section_no >= 20000) {
            extra_section = "";
        } else {
            extra_section = "T";
        }
        displayed_section_no = section_no;
        if (section_no >= 20000) {
            displayed_section_no = opponent->next_sections[section_no - 20000].section_no;
        }
        sprintf(message, "%s: obj: %d nsect: %d sect: %d(%d%s)%s%s", viewed_car->name,
            opponent->current_objective, opponent->nnext_sections, section_no, displayed_section_no,
            extra_section, direction, cheating_marker);
    }
    ChangeHeadupText(gProgram_state.frame_rate_headup, message);
}
#endif

// FUNCTION: CARMA2_HW 0x004a7ea0
void C2_HOOK_FASTCALL AddIfNotInList(tPhysics_object* pObject, tPhysics_object** pList, int pCount) {
    int i;

    for (i = 0; i < pCount; i++) {
        if (pList[i] == pObject) {
            pList[i] = NULL;
            return;
        }
    }
    PHILAddActiveObject(pObject, NULL, NULL, NULL);
}

// FUNCTION: CARMA2_HW 0x004a7ef0
void C2_HOOK_FASTCALL RemoveAnythingStillInList(tPhysics_object** pList, int pCount) {
    int i;

    for (i = 0; i < pCount; i++) {
        if (pList[i] != NULL) {
            PHILRemoveObject(pList[i]);
            pList[i]->field183_0x1d8 = 0;
        }
    }
}

void C2_HOOK_FASTCALL NoteCarsCurrentlyUsed(tPhysics_object** pCollision_infos, int* pCount) {
    tPhysics_object* info;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, flags_0x238, 0x238);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, owner, 0x23c);

    for (info = PHILGetFirstObject(); info != NULL; info = PHILGetNextObject(info)) {
        if (info != NULL && info->owner != NULL && info->flags_0x238 == 1 && ((tCar_spec*)info->owner)->driver > 5) {
            pCollision_infos[*pCount] = info;
            *pCount += 1;
        }
    }
}

int C2_HOOK_FASTCALL IsNetCarActive(const br_vector3* pPoint) {
    br_vector3 tv;

    BrVector3Sub(&tv, &gProgram_state.current_car.car_master_actor->t.t.translate.t, pPoint);
    if (BrVector3LengthSquared(&tv) < 100.f) {
        return 1;
    }
    if (gCar_to_view != &gProgram_state.current_car) {
        BrVector3Sub(&tv, &gCar_to_view->car_master_actor->t.t.translate.t, pPoint);
        return BrVector3LengthSquared(&tv) < 100.f;
    }
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004a7a80_RebuildActiveCarList.c"
#else
// FUNCTION: CARMA2_C 0x004a7a80
void C2_HOOK_FASTCALL RebuildActiveCarList(void) {
    int new_count_active_cars = gNum_active_cars;

    if (gActive_car_list_rebuild_required) {
        int count_used_cars;
        tPhysics_object* used_cars[1000];
        int i;

        gActive_car_list_rebuild_required = 0;

        count_used_cars = 0;
        NoteCarsCurrentlyUsed(used_cars, &count_used_cars);

        new_count_active_cars = 0;
        for (i = 0; i < GetCarCount(eVehicle_self); i++) {
            tCar_spec* car;

            if (i > 0) {
                PDFatalError("mGet_car_count( eVehicle_self ) > 1 - I didn't know this could happen!");
            }
            car = GetCarSpec(eVehicle_self, i);
            if (!car->disabled || gAction_replay_mode) {
                car->active = 1;
                gActive_car_list[new_count_active_cars] = car;
                new_count_active_cars += 1;
                AddIfNotInList(car->collision_info, used_cars, count_used_cars);
            }
        }
        if (gNet_mode == eNet_mode_host) {
            for (i = 0; i < GetCarCount(eVehicle_net_player); i++) {
                tCar_spec* car;

                car = GetCarSpec(eVehicle_net_player, i);
                if (!car->disabled) {
                    car->active = 1;
                    gActive_car_list[new_count_active_cars] = car;
                    new_count_active_cars += 1;

                    AddIfNotInList(car->collision_info, used_cars, count_used_cars);
                } else {
                    car->active = 0;
                }
            }
        } else if (gNet_mode == eNet_mode_client) {
            for (i = 0; i < GetCarCount(eVehicle_net_player); i++) {
                tCar_spec* car;

                car = GetCarSpec(eVehicle_net_player, i);
                if (!car->disabled && IsNetCarActive(&car->car_master_actor->t.t.translate.t)) {
                    car->active = 1;
                    gActive_car_list[new_count_active_cars] = car;
                    new_count_active_cars += 1;
                    AddIfNotInList(car->collision_info, used_cars, count_used_cars);
                } else {
                    car->active = 0;
                }
            }
        }

        for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
            tCar_spec* car;

            car = GetCarSpec(eVehicle_opponent, i);
            if (gProgram_state.AI_vehicles.opponents[i].physics_me || gAction_replay_mode) {
                car->active = 1;
                gActive_car_list[new_count_active_cars] = car;
                new_count_active_cars += 1;
                AddIfNotInList(car->collision_info,used_cars, count_used_cars);
            } else {
                car->active = 0;
            }
        }

        for (i = 0; i < gNumber_of_cops_before_faffage; i++) {
            tCar_spec* car;

            car = GetCarSpec(eVehicle_rozzer, i);
            if (gProgram_state.AI_vehicles.cops[i].physics_me || gAction_replay_mode) {
                car->active = 1;
                gActive_car_list[new_count_active_cars] = car;
                new_count_active_cars += 1;
                AddIfNotInList(car->collision_info, used_cars, count_used_cars);
            } else {
                car->active = 0;
            }
        }
        RemoveAnythingStillInList(used_cars, count_used_cars);
    }
    if (gNum_active_cars != new_count_active_cars) {
        gNum_active_cars = new_count_active_cars;
    }
}
#endif

#ifndef CARPOCALYPSE2_MATCHING
/* Resets the AI / car state of cop pIndex for the start of a race (pass 1 of SetInitialCopPositions).
 * pIndex: index into gProgram_state.AI_vehicles.cops / cop_start_points / cop_start_vectors.
 * The x86 original walked raw 32-bit words from &cops[i].stun_time_ends (stride 0x69 words); that
 * truncated cop->car_spec on 64-bit, so every access now goes through named tOpponent_spec / tCar_spec
 * fields and the stride is sizeof-based. Split out of SetInitialCopPositions so it is unit-testable
 * without RematerialiseOpponent's world dependencies. */
void C2_HOOK_FASTCALL ResetCopForRaceStart(int pIndex) {
    tU32 time_stamp;
    tOpponent_spec* cop;
    tCar_spec* cop_car;

    cop = &gProgram_state.AI_vehicles.cops[pIndex];
    cop_car = cop->car_spec;

    PossibleService();
    cop_car->car_ID = pIndex + 0x300;
    cop->index = 0x62;
    time_stamp = gTime_stamp_for_this_munging;
    cop->time_last_processed = time_stamp;
    cop->time_this_objective_started = time_stamp;
    cop->last_moved_ok = time_stamp;
    cop->last_in_view = 0;
    cop->stun_time_ends = 0;
    cop->next_player_visibility_check = IRandomBetween(0, 900) + 5000 + gTime_stamp_for_this_munging;
    cop->next_out_of_world_check = gTime_stamp_for_this_munging + 500;
    /* Only the bits the original masks are touched: last_cheating_value and
     * pursuing_player_before_freeze (bits 6 and 7 of the flag word) are preserved. */
    cop->new_objective_required = 1;
    cop->finished_for_this_race = 0;
    cop->knackeredness_detected = 0;
    cop->physics_me = 1;
    cop->pursue_from_start = 0;
    cop->cheating = 0;
    cop->has_moved_at_some_point = 0;
    cop->player_in_view_now = 0;
    cop->acknowledged_piv = 0;
    cop->murder_reported = 0;
    cop->players_section_when_last_calced_full_path = -1;
    cop->nnext_sections = 0;
    cop->current_objective = (tOpponent_objective_type)0;
    /* The original stores this into opponents[i].nastiness (not cops[i]): the raw offset it
     * used, -0xc62 words from stun_time_ends, lands 30 tOpponent_spec entries back. */
    gProgram_state.AI_vehicles.opponents[pIndex].nastiness = (((gCurrent_race.race_spec->opponent_nastiness_level - (float)gProgram_state.skill_level * gCop_nastiness_skill_adjustment) - gCop_nastiness_bias) * gCop_nastiness_divisor) * gOpponent_nastyness_frigger;
    cop->start_pos = gProgram_state.AI_vehicles.cop_start_points[pIndex];
    cop->start_direction = gProgram_state.AI_vehicles.cop_start_vectors[pIndex];
    cop->pos_last_frame.v[0] = 0.f;
    cop->pos_last_frame.v[1] = 0.f;
    cop->pos_last_frame.v[2] = 0.f;
    gViewable_car_list[gNum_viewable_cars] = cop_car;
    gNum_viewable_cars++;
    cop_car->last_person_to_hit_us = NULL;
    cop_car->last_person_we_hit = NULL;
    cop_car->last_collision_time = 0;
    cop_car->field_0x1548 = 0;
    cop_car->no_of_processes_recording_my_trail = 0;
    cop_car->grudge_raised_recently = 1;
    gOpponents[cop->index].psyche.grudge_against_player = 10;
    cop_car->acc_force = 0.f;
    cop_car->brake_force = 0.f;
    cop_car->curvature = 0.f;
    time_stamp = gTime_stamp_for_this_munging + 0x0fffffff;
    if (cop->stun_time_ends > time_stamp) {
        time_stamp = cop->stun_time_ends;
    }
    cop->stun_time_ends = time_stamp;
}

/* Moves cop pIndex's car actor to its start point, points it along its start vector and clears
 * physics_me so RematerialiseOpponent will switch physics on (pass 2 of SetInitialCopPositions).
 * The original copied the position as raw words; plain float copies are bit-identical. */
void C2_HOOK_FASTCALL PlaceCopAtStartPoint(int pIndex) {
    tOpponent_spec* cop;
    br_actor* actor;

    cop = &gProgram_state.AI_vehicles.cops[pIndex];
    actor = cop->car_spec->car_master_actor;

    PossibleService();
    actor->t.t.translate.t.v[0] = gProgram_state.AI_vehicles.cop_start_points[pIndex].v[0];
    actor->t.t.translate.t.v[1] = gProgram_state.AI_vehicles.cop_start_points[pIndex].v[1];
    actor->t.t.translate.t.v[2] = gProgram_state.AI_vehicles.cop_start_points[pIndex].v[2];
    PointActorAlongThisBloodyVector(actor, &gProgram_state.AI_vehicles.cop_start_vectors[pIndex]);
    cop->physics_me = 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/opponent/004ae380_SetInitialCopPositions.c"
#else
// FUNCTION: CARMA2_C 0x004ae380
void C2_HOOK_FASTCALL SetInitialCopPositions(void) {
    int i;

    gNumber_of_cops_before_faffage = gProgram_state.AI_vehicles.number_of_cops;
    gDefinite_no_cop_pursuit_speed = 17.8788f;
    gCop_pursuit_speed_value_00691730 = 44.697f;
    gCop_pursuit_speed_percentage_multiplier = 3.7288110256195068359375f;

    for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
        ResetCopForRaceStart(i);
    }
    for (i = 0; i < gNumber_of_cops_before_faffage; i++) {
        PlaceCopAtStartPoint(i);
        RematerialiseOpponent(&gProgram_state.AI_vehicles.cops[i], 0.f);
        InitCarSkidStuff(gProgram_state.AI_vehicles.cops[i].car_spec);
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004ae5d0
void C2_HOOK_FASTCALL DisposeOpponents(void) {
    int i;

    C2_HOOK_BUG_ON(offsetof(tIntelligent_vehicles, cops) != 12856);
    if (gProgram_state.AI_vehicles.number_of_cops != 0) {
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
            DisposeCar(gProgram_state.AI_vehicles.cops[i].car_spec, (i == gBIG_APC_index) ? 99 : 98);
            BrMemFree(gProgram_state.AI_vehicles.cops[i].car_spec);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ae880
const char* C2_HOOK_FASTCALL GetDriverName(tVehicle_type pCategory, int pIndex) {
    tCar_spec* c;
    switch (pCategory) {
    case eVehicle_self:
        return gProgram_state.player_name;
    case eVehicle_opponent:
        c = gProgram_state.AI_vehicles.opponents[pIndex].car_spec;
        if (c != NULL) {
            if (c->driver_name != NULL) {
                return c->driver_name;
            }
        }
        return "???";
    case eVehicle_rozzer:
        return gFaceless_cop_name;
    case eVehicle_drone:
        return gInnocent_civilian_name;
    case eVehicle_not_really:
        return NULL;
    default:
        return NULL;
    }
}

void C2_HOOK_FASTCALL StunTheBugger(tOpponent_spec* pOpponent_spec, int pMilliseconds) {

    pOpponent_spec->car_spec->acc_force = 0.f;
    pOpponent_spec->car_spec->brake_force = 0.f;
    pOpponent_spec->car_spec->curvature = 0.f;
    pOpponent_spec->stun_time_ends = MAX(pOpponent_spec->stun_time_ends, gTime_stamp_for_this_munging + pMilliseconds);
}

// FUNCTION: CARMA2_HW 0x004ae970
tCar_spec* C2_HOOK_FASTCALL GetCarSpecFromGlobalOppoIndex(int pIndex) {
    int i;

    for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
        if (gProgram_state.AI_vehicles.opponents[i].index == pIndex) {
            return gProgram_state.AI_vehicles.opponents[i].car_spec;
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x004ae8e0
tOpponent_spec* C2_HOOK_FASTCALL GetOpponentSpecFromCarSpec(tCar_spec* pCar_spec) {
    int i;
    tU16 car_ID;
    int car_category;

    car_ID = pCar_spec->car_ID;
    car_category = car_ID & ~0xff;
    if (car_category == eVehicle_opponent << 8) {
        for (i = 0; i < GetCarCount(eVehicle_opponent); i++) {
            if (gProgram_state.AI_vehicles.opponents[i].car_spec == pCar_spec) {
                return &gProgram_state.AI_vehicles.opponents[i];
            }
        }
    } else if (car_category == eVehicle_rozzer << 8) {
        for (i = 0; i < GetCarCount(eVehicle_rozzer); i++) {
            if (gProgram_state.AI_vehicles.cops[i].car_spec == pCar_spec) {
                return &gProgram_state.AI_vehicles.cops[i];
            }
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x004a8160
void C2_HOOK_CDECL DoNotDprintf_opponent(const char* pMessage, ...) {
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004aeef0_RecordOpponentTwattageOccurrence.c"
#else
// FUNCTION: CARMA2_C 0x004aeef0
void C2_HOOK_FASTCALL RecordOpponentTwattageOccurrence(tCar_spec* pTwatter, tCar_spec* pTwattee) {
    int bangness;
    int twatter_index;
    int twattee_index;
    int grudginess_caused_by_damage;
    int new_grudge_value;
    float damage;
    tOpponent_spec* twattee_opponent_spec;
    tOpponent_spec* twatter_opponent_spec;

    if ((pTwatter != NULL && pTwatter->driver == eDriver_oppo) || (pTwattee != NULL && pTwattee->driver == eDriver_oppo)) {
        damage = pTwattee->damage_magnitude_accumulator;
        bangness = (int)((100.0 < sqrt(damage * 300000.0)) ? 100.0 : sqrt(damage * 300000.0));
        grudginess_caused_by_damage = bangness / 10;
        grudginess_caused_by_damage += 50 * ((pTwattee->car_ID & 0xff00) == 0x300);
        DoNotDprintf_opponent("Frame %0.6d: %s hit %s, damage %f, bangness %d, gBig_bang %d, grudginess %d",
            gAcme_frame_count,
            pTwatter->driver_name,
            pTwattee->driver_name,
            damage,
            bangness,
            gBig_bang,
            grudginess_caused_by_damage);
        if (bangness < 5) {
            return;
        }
        pTwatter->last_person_we_hit = pTwattee;
        pTwatter->last_collision_time = gTime_stamp_for_this_munging;
        pTwattee->last_collision_time = gTime_stamp_for_this_munging;
        pTwattee->last_person_to_hit_us = pTwatter;
        pTwattee->grudge_raised_recently = 1;
        if (bangness >= gBig_bang || (((pTwattee->car_ID & 0xff00) == 0x300) != 0)) {
            pTwattee->big_bang = 1;
        }
        if (bangness >= 80) {
            pTwattee->scary_bang = 1;
        }
        if (pTwatter->driver == eDriver_local_human) {
            twattee_opponent_spec = NULL;
            if ((pTwattee->car_ID & 0xff00) == 0x200) {
                for (twattee_index = 0; twattee_index < gProgram_state.AI_vehicles.number_of_opponents; twattee_index++) {
                    if (gProgram_state.AI_vehicles.opponents[twattee_index].car_spec == pTwattee) {
                        twattee_opponent_spec = &gProgram_state.AI_vehicles.opponents[twattee_index];
                        break;
                    }
                }
            } else if ((pTwattee->car_ID & 0xff00) == 0x300) {
                for (twattee_index = 0; twattee_index < gNumber_of_cops_before_faffage; twattee_index++) {
                    if (gProgram_state.AI_vehicles.cops[twattee_index].car_spec == pTwattee) {
                        twattee_opponent_spec = &gProgram_state.AI_vehicles.cops[twattee_index];
                        break;
                    }
                }
            }
            if (pTwattee->scary_bang) {
                if (gOpponents[twattee_opponent_spec->index].strength_rating < 5) {
                    twattee_opponent_spec->car_spec->acc_force = 0.f;
                    twattee_opponent_spec->car_spec->brake_force = 0.f;
                    twattee_opponent_spec->car_spec->curvature = 0.f;
                    twattee_opponent_spec->stun_time_ends = MAX(twattee_opponent_spec->stun_time_ends, gTime_stamp_for_this_munging + 30 * MIN(bangness, 100) + 1000);
                }
            }
            twattee_index = twattee_opponent_spec->index;
            new_grudge_value = grudginess_caused_by_damage + gOpponents[twattee_index].psyche.grudge_against_player;
            if (new_grudge_value > 100) {
                new_grudge_value = 100;
            }
            gOpponents[twattee_index].psyche.grudge_against_player = new_grudge_value;
        } else if (pTwattee->driver == eDriver_local_human) {
            twatter_opponent_spec = NULL;
            if ((pTwatter->car_ID & 0xff00) == 0x200) {
                for (twatter_index = 0; twatter_index < gProgram_state.AI_vehicles.number_of_opponents; twatter_index++) {
                    if (gProgram_state.AI_vehicles.opponents[twatter_index].car_spec == pTwatter) {
                        twatter_opponent_spec = &gProgram_state.AI_vehicles.opponents[twatter_index];
                        break;
                    }
                }
            } else if ((pTwatter->car_ID & 0xff00) == 0x300) {
                for (twatter_index = 0; twatter_index < gNumber_of_cops_before_faffage; twatter_index++) {
                    if (gProgram_state.AI_vehicles.cops[twatter_index].car_spec == pTwatter) {
                        twatter_opponent_spec = &gProgram_state.AI_vehicles.cops[twatter_index];
                        break;
                    }
                }
            }
            twatter_index = twatter_opponent_spec->index;
            if (twatter_opponent_spec->current_objective == eOOT_pursue_and_twat && twatter_opponent_spec->pursue_car_data.pursuee == pTwattee) {
                twatter_opponent_spec->pursue_car_data.time_last_twatted_em = gTime_stamp_for_this_munging;
            }
            new_grudge_value = gOpponents[twatter_index].psyche.grudge_against_player - (twatter_opponent_spec->current_objective == eOOT_pursue_and_twat ? 0 : 2 * grudginess_caused_by_damage);
            if (new_grudge_value < 0) {
                new_grudge_value = 0;
            }
            gOpponents[twatter_index].psyche.grudge_against_player = new_grudge_value;
        } else {
            twatter_opponent_spec = NULL;
            if ((pTwatter->car_ID & 0xff00) == 0x200) {
                for (twatter_index = 0; twatter_index < gProgram_state.AI_vehicles.number_of_opponents; twatter_index++) {
                    if (gProgram_state.AI_vehicles.opponents[twatter_index].car_spec == pTwatter) {
                        twatter_opponent_spec = &gProgram_state.AI_vehicles.opponents[twatter_index];
                        break;
                    }
                }
            } else if ((pTwatter->car_ID & 0xff00) == 0x300) {
                for (twatter_index = 0; twatter_index < gNumber_of_cops_before_faffage; twatter_index++) {
                    if (gProgram_state.AI_vehicles.cops[twatter_index].car_spec == pTwatter) {
                        twatter_opponent_spec = &gProgram_state.AI_vehicles.cops[twatter_index];
                        break;
                    }
                }
            }
            twattee_opponent_spec = NULL;
            if ((pTwattee->car_ID & 0xff00) == 0x200) {
                for (twattee_index = 0; twattee_index < gProgram_state.AI_vehicles.number_of_opponents; twattee_index++) {
                    if (gProgram_state.AI_vehicles.opponents[twattee_index].car_spec == pTwattee) {
                        twattee_opponent_spec = &gProgram_state.AI_vehicles.opponents[twattee_index];
                        break;
                    }
                }
            } else if ((pTwattee->car_ID & 0xff00) == 0x300) {
                for (twattee_index = 0; twattee_index < gNumber_of_cops_before_faffage; twattee_index++) {
                    if (gProgram_state.AI_vehicles.cops[twattee_index].car_spec == pTwattee) {
                        twattee_opponent_spec = &gProgram_state.AI_vehicles.cops[twattee_index];
                        break;
                    }
                }
            }
            if (pTwattee->scary_bang) {
                if (gOpponents[twattee_opponent_spec->index].strength_rating < 5) {
                    twattee_opponent_spec->car_spec->acc_force = 0.f;
                    twattee_opponent_spec->car_spec->brake_force = 0.f;
                    twattee_opponent_spec->car_spec->curvature = 0.f;
                    twattee_opponent_spec->stun_time_ends = MAX(twattee_opponent_spec->stun_time_ends, gTime_stamp_for_this_munging + 30 * bangness + 1000);
                }
            }
            if (twatter_opponent_spec->current_objective == eOOT_pursue_and_twat && twatter_opponent_spec->pursue_car_data.pursuee == pTwattee) {
                twatter_opponent_spec->pursue_car_data.time_last_twatted_em = gTime_stamp_for_this_munging;
            }
            if (CAR_SPEC_IS_OPPONENT(pTwatter) && (((pTwattee->car_ID & 0xff00) == 0x300) != 0)) {
                twattee_index = twattee_opponent_spec->index;
                new_grudge_value = grudginess_caused_by_damage + gOpponents[twattee_index].psyche.grudge_against_player;
                if (new_grudge_value > 100) {
                    new_grudge_value = 100;
                }
                gOpponents[twattee_index].psyche.grudge_against_player = new_grudge_value;
            }
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/opponent/004add50_InitOpponents.c"
#else
// FUNCTION: CARMA2_C 0x004add50
void C2_HOOK_FASTCALL InitOpponents(tRace_info* pRace_info) {
    int i;
    int opponent_number;
    int rank_dependent_difficulty;
    br_bounds bounds;
    tCar_spec* car_spec;
    tOpponent_spec* opponent_spec;
    int opponents_left;

    gNext_grudge_reduction = gTime_stamp_for_this_munging + 10000;
    gFirst_frame = 1;
    gNum_viewable_cars = 1;
    gGrudge_reduction_per_period = 3 - gProgram_state.skill_level;
    gAcknowledged_start = 0;
    gStart_jumped = 0;
    gViewable_car_list[0] = &gProgram_state.current_car;
    BrActorToBounds(&bounds, gProgram_state.track_spec.the_actor);
    gMinimum_yness_before_knackerisation = bounds.min.v[1] - 2.f;
    gAcme_frame_count = 0;
    gProgram_state.current_car.no_of_processes_recording_my_trail = 0;
    gProgram_state.current_car.field_0x1540 = 0;
    gProgram_state.current_car.field_0x155c = -1;
    gHead_on_cos_value = cosf(.5235668420791626f); /* around 30 degrees */
    rank_dependent_difficulty = (int)((101.f - 99.f * (1.f - (float)gCurrent_race.index / (float)gNumber_of_races)) / -10.f);
    gBig_bang = (int)(70.f - (10 * gProgram_state.skill_level - 3 * rank_dependent_difficulty) * gOpponent_nastyness_frigger);
    gIn_view_distance = gCamera_yon + 10.f;
    if (gIn_view_distance < 45.f) {
        gIn_view_distance = 45.f;
    }
    if (gNet_mode == eNet_mode_none) {
        gProgram_state.AI_vehicles.number_of_opponents = pRace_info->number_of_racers - 1;
    } else {
        gProgram_state.AI_vehicles.number_of_opponents = 0;
    }
    for (i = 0, opponent_number = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++, opponent_number++) {
        PossibleService();
        if (pRace_info->opponent_list[opponent_number].index < 0) {
            opponent_number++;
        }
        gProgram_state.AI_vehicles.opponents[i].car_spec = pRace_info->opponent_list[opponent_number].car_spec;
        gProgram_state.AI_vehicles.opponents[i].car_spec->car_ID = i | 0x200;
        DoNotDprintf_opponent("Car '%s', car_ID %x",
            gProgram_state.AI_vehicles.opponents[i].car_spec->driver_name,
            gProgram_state.AI_vehicles.opponents[i].car_spec->car_ID);
        gProgram_state.AI_vehicles.opponents[i].index = pRace_info->opponent_list[opponent_number].index;
        gProgram_state.AI_vehicles.opponents[i].time_last_processed = gTime_stamp_for_this_munging;
        gProgram_state.AI_vehicles.opponents[i].next_repair_check = 0;
        gProgram_state.AI_vehicles.opponents[i].repair_interval = 60000 * IRandomBetween(gMinTimeOpponentRepair, gMaxTimeOpponentRepair);
        gProgram_state.AI_vehicles.opponents[i].last_repair_time = gTime_stamp_for_this_munging;
        DoNotDprintf_opponent("*** Opponent %s, repair_interval is %d",
            gProgram_state.AI_vehicles.opponents[i].car_spec->driver_name,
            gProgram_state.AI_vehicles.opponents[i].repair_interval);
        gProgram_state.AI_vehicles.opponents[i].time_this_objective_started = gTime_stamp_for_this_munging;
        gProgram_state.AI_vehicles.opponents[i].last_moved_ok = gTime_stamp_for_this_munging;
        gProgram_state.AI_vehicles.opponents[i].last_in_view = 0;
        gProgram_state.AI_vehicles.opponents[i].stun_time_ends = 0;
        gProgram_state.AI_vehicles.opponents[i].next_player_visibility_check = gTime_stamp_for_this_munging + IRandomBetween(0, 900) + 2000;
        gProgram_state.AI_vehicles.opponents[i].next_out_of_world_check = gTime_stamp_for_this_munging + 500;

        /*
         * gProgram_state.AI_vehicles.opponents[i].flags &= ~0x36;
         * gProgram_state.AI_vehicles.opponents[i].flags |= 0x8;
         */
        gProgram_state.AI_vehicles.opponents[i].finished_for_this_race = 0;
        gProgram_state.AI_vehicles.opponents[i].physics_me = 1;
        gProgram_state.AI_vehicles.opponents[i].pursue_from_start = 0;
        gProgram_state.AI_vehicles.opponents[i].cheating = 0;
        gProgram_state.AI_vehicles.opponents[i].knackeredness_detected = 0;

        gProgram_state.AI_vehicles.opponents[i].players_section_when_last_calced_full_path = -1;
        gProgram_state.AI_vehicles.opponents[i].car_spec->last_person_to_hit_us = NULL;
        gProgram_state.AI_vehicles.opponents[i].car_spec->last_person_we_hit = NULL;
        gProgram_state.AI_vehicles.opponents[i].car_spec->last_collision_time = 0;
        gProgram_state.AI_vehicles.opponents[i].car_spec->field_0x1548 = gTime_stamp_for_this_munging;
        gProgram_state.AI_vehicles.opponents[i].car_spec->grudge_raised_recently = 1;
        gProgram_state.AI_vehicles.opponents[i].car_spec->no_of_processes_recording_my_trail = 0;
        gProgram_state.AI_vehicles.opponents[i].nnext_sections = 0;
        gProgram_state.AI_vehicles.opponents[i].new_objective_required = 1;
        gProgram_state.AI_vehicles.opponents[i].current_objective = eOOT_none;

        /* gProgram_state.AI_vehicles.opponents[i].flags &= ~0x700; */
        gProgram_state.AI_vehicles.opponents[i].has_moved_at_some_point = 0;
        gProgram_state.AI_vehicles.opponents[i].player_in_view_now = 0;
        gProgram_state.AI_vehicles.opponents[i].acknowledged_piv = 0;
        gProgram_state.AI_vehicles.opponents[i].field_0xb4 = 0;
        gProgram_state.AI_vehicles.opponents[i].nastiness = (
                  gCurrent_race.race_spec->opponent_nastiness_level
                + gProgram_state.skill_level / 2.f
                + (gOpponents[gProgram_state.AI_vehicles.opponents[i].index].strength_rating - 1) / 4.f
                ) / 3.f * gOpponent_nastyness_frigger;

        BrVector3Set(&gProgram_state.AI_vehicles.opponents[i].pos_last_frame, 0.f, 0.f, 0.f);
        gOpponents[gProgram_state.AI_vehicles.opponents[i].index].psyche.grudge_against_player = 10;
        gViewable_car_list[gNum_viewable_cars] = gProgram_state.AI_vehicles.opponents[i].car_spec;
        gNum_viewable_cars++;
        StunTheBugger(&gProgram_state.AI_vehicles.opponents[i], 0xfffffff);
    }
    if (gChallenger_index__opponent >= 0) {
        car_spec = GetCarSpecFromGlobalOppoIndex(gChallenger_index__opponent);
        opponent_spec = GetOpponentSpecFromCarSpec(car_spec);
        if (opponent_spec == NULL) {
            DoNotDprintf_opponent("ERROR - can't record dare - no opponent_spec for car_spec");
        } else {
            opponent_spec->pursue_from_start = 1;
        }
        gChallenger_index__opponent = -1;
    }
    /* cops are not initialized in carpocalypse2 */

    opponents_left = NumberOfOpponentsStillRunning();
    if (opponents_left != 0) {
        if (gCurrent_race.race_spec->opponent_nastiness_level < 10.f) {
            int count_type_2;
            int count_type_1;

            for (i = 0; i < GetCarCount(eVehicle_opponent); i++) {
                gProgram_state.AI_vehicles.opponents[i].field_0xb4 = 0;
            }

            count_type_2 = (int)(0.6f * opponents_left);
            for (i = 0; i < count_type_2; i++) {
                int rstart;
                int r;

                rstart = IRandomBetween(0, opponents_left - 1 - i);
                for (r = rstart;;) {
                    if (gProgram_state.AI_vehicles.opponents[r].field_0xb4 == 0) {
                        gProgram_state.AI_vehicles.opponents[r].field_0xb4 = 2;
                        break;
                    }
                    r++;
                    if (r >= opponents_left) {
                        r = 0;
                    }
                    if (r == rstart) {
                        break;
                    }
                }
            }
            count_type_1 = (int)(0.2f * opponents_left);
            for (i = 0; i < count_type_1; i++) {
                int rstart;
                int r;

                rstart = IRandomBetween(0, opponents_left - count_type_2 - 1 - i);
                for (r = rstart;;) {
                    if (gProgram_state.AI_vehicles.opponents[r].field_0xb4 == 0) {
                        gProgram_state.AI_vehicles.opponents[r].field_0xb4 = 1;
                        break;
                    }
                    r++;
                    if (r >= opponents_left) {
                        r = 0;
                    }
                    if (r == rstart) {
                        break;
                    }
                }

            }
        } else {
            for (i = 0; i < GetCarCount(eVehicle_opponent); i++) {
                gProgram_state.AI_vehicles.opponents[i].field_0xb4 = 3;
            }
        }
    }

    gActive_car_list_rebuild_required = 1;
    RebuildActiveCarList();
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/opponent/00401fe0_CalcNegativeXVector.c"
#else
// FUNCTION: CARMA2_C 0x00401fe0
void C2_HOOK_FASTCALL CalcNegativeXVector(br_vector3* pNegative_x_vector, br_vector3* pStart, br_vector3* pFinish, br_scalar pLength) {
    br_vector3 positive_y_vector;
    br_vector3 path_vector;

    BrVector3Sub(&path_vector, pFinish, pStart);
    BrVector3Set(&positive_y_vector, 0.f, 1.f, 0.f);
    /* up x path, as the original computes it: (path.z, 0, -path.x). */
    BrVector3Cross(pNegative_x_vector, &positive_y_vector, &path_vector);
    BrVector3Normalise(pNegative_x_vector, pNegative_x_vector);
    BrVector3Scale(pNegative_x_vector, pNegative_x_vector, pLength);
}
#endif

// GLOBAL: CARMA2_HW 0x00589318
const br_scalar gFLOAT_00589318 = -0.15f;

// GLOBAL: CARMA2_HW 0x0058931c
const br_scalar gFLOAT_0058931c = -0.1f;

// GLOBAL: CARMA2_HW 0x00589320
const br_scalar gFLOAT_00589320 = 0.1f;

#ifdef C2_USE_ASM
#include "asm/game/opponent/00401aa0_BuildDronePathNodeMesh.c"
#else
// FUNCTION: CARMA2_C 0x00401aa0
/* Builds the 8-vertex / 12-face edit cube for one drone path node at pPosition (world space).
 * pVert_index / pFace_index: first vertex / face slot in pModel. pMaterial1..3 colour the three
 * face pairs. Rewritten with br_vertex / br_face indexing: the old body used x86 strides (br_face is
 * 0x30 on x64) and stored the materials as tU32, truncating them on x64. */
void C2_HOOK_FASTCALL BuildDronePathNodeMesh(br_model* pModel, int pVert_index, int pFace_index, const br_vector3* pPosition, br_material* pMaterial1, br_material* pMaterial2, br_material* pMaterial3) {
    /* Per-vertex corner: bit 0 -> x, bit 1 -> y, bit 2 -> z use gFLOAT_00589320 instead of gFLOAT_0058931c. */
    static const tU8 corner_bits[8] = { 0, 2, 3, 1, 4, 6, 7, 5 };
    static const tU8 face_vertices[6][3] = { { 3, 2, 1 }, { 0, 3, 1 }, { 1, 5, 4 }, { 1, 4, 0 }, { 0, 4, 3 }, { 3, 4, 7 } };
    br_material* face_materials[6];
    br_vertex* vertex;
    br_face* face;
    float y;
    int i;
    int axis;

    face_materials[0] = face_materials[1] = pMaterial1;
    face_materials[2] = face_materials[3] = pMaterial2;
    face_materials[4] = face_materials[5] = pMaterial3;
    y = pPosition->v[1] - gFLOAT_00589318;
    for (i = 0; i < 8; i++) {
        vertex = &pModel->vertices[pVert_index + i];
        vertex->p.v[0] = pPosition->v[0];
        vertex->p.v[1] = y;
        vertex->p.v[2] = pPosition->v[2];
        for (axis = 0; axis < 3; axis++) {
            vertex->p.v[axis] = vertex->p.v[axis] - ((corner_bits[i] >> axis) & 1 ? gFLOAT_00589320 : gFLOAT_0058931c);
        }
    }
    for (i = 0; i < 6; i++) {
        face = &pModel->faces[pFace_index + i];
        face->vertices[0] = (br_uint_16)(pVert_index + face_vertices[i][0]);
        face->vertices[1] = (br_uint_16)(pVert_index + face_vertices[i][1]);
        face->vertices[2] = (br_uint_16)(pVert_index + face_vertices[i][2]);
        face->smoothing = 0xffff;
        face->material = face_materials[i];
    }
    MakeFaceAndTextureIt(pModel, pFace_index + 6, pVert_index + 4, pVert_index + 5, pVert_index + 7, pMaterial1);
    MakeFaceAndTextureIt(pModel, pFace_index + 7, pVert_index + 5, pVert_index + 6, pVert_index + 7, pMaterial1);
    MakeFaceAndTextureIt(pModel, pFace_index + 8, pVert_index + 2, pVert_index + 7, pVert_index + 6, pMaterial2);
    MakeFaceAndTextureIt(pModel, pFace_index + 9, pVert_index + 2, pVert_index + 3, pVert_index + 7, pMaterial2);
    MakeFaceAndTextureIt(pModel, pFace_index + 10, pVert_index + 1, pVert_index + 2, pVert_index + 6, pMaterial3);
    MakeFaceAndTextureIt(pModel, pFace_index + 11, pVert_index + 1, pVert_index + 6, pVert_index + 5, pMaterial3);
}
#endif

// FUNCTION: CARMA2_HW 0x004a9550
void C2_HOOK_FASTCALL CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck(tOpponent_spec* pOpponent_spec) {
    BrVector3Sub(&pOpponent_spec->player_to_oppo_v, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &gProgram_state.current_car.car_master_actor->t.t.translate.t);
    pOpponent_spec->player_to_oppo_d = BrVector3Length(&pOpponent_spec->player_to_oppo_v);
    if (pOpponent_spec->player_to_oppo_d < gIn_view_distance) {
        pOpponent_spec->last_in_view = gTime_stamp_for_this_munging;
    }
}

// FUNCTION: CARMA2_HW 0x004a7960
void C2_HOOK_FASTCALL TurnOpponentPhysicsOn(tOpponent_spec* pOpponent_spec) {
    pOpponent_spec->car_spec->car_master_actor->render_style = BR_RSTYLE_DEFAULT;
    PipeSingleOppoRenderage(pOpponent_spec, 1);
    if (!pOpponent_spec->physics_me) {
        pOpponent_spec->physics_me = 1;
        gActive_car_list_rebuild_required = 1;
    }
}

// FUNCTION: CARMA2_HW 0x004a79a0
void C2_HOOK_FASTCALL TurnOpponentPhysicsOff(tOpponent_spec* pOpponent_spec) {
    tCar_spec* car = pOpponent_spec->car_spec;

    car->acc_force = 0.f;
    car->brake_force = 0.f;
    car->curvature = 0.f;
    car->gear = 0;
    car->revs = 0.f;
    BrVector3Set(&car->collision_info->omega, 0.f, 0.f, 0.f);
    BrVector3Set(&car->collision_info->v, 0.f, 0.f, 0.f);
    if (pOpponent_spec->physics_me) {
        pOpponent_spec->physics_me = 0;
        pOpponent_spec->car_spec->car_master_actor->render_style = BR_RSTYLE_NONE;
        PipeSingleOppoRenderage(pOpponent_spec, 0);
        gActive_car_list_rebuild_required = 1;
    }
}

// FUNCTION: CARMA2_HW 0x004af8d0
int C2_HOOK_FASTCALL TimeToStopStruggling(tOpponent_spec* pOpponent_spec) {

    if (gTime_stamp_for_this_munging >
        (float)(750 * (pOpponent_spec->follow_path_data.number_of_struggles - 1))
            - pOpponent_spec->car_spec->collision_info->M * -30.f
            + (float)(pOpponent_spec->follow_path_data.struggle_time + 2750)) {
        return 1;
    } else {
        return 0;
    }
}

void C2_HOOK_FASTCALL DisplayOpponentRecoveringHeadup(tOpponent_spec* pOpponent_spec) {

    // empty
}

void C2_HOOK_FASTCALL OiStopCheating(tOpponent_spec* pOpponent_spec) {

    DoNotDprintf_opponent("%s: OiStopCheating() - End of cheating sesh", pOpponent_spec->car_spec->driver_name);
    pOpponent_spec->cheating = 0;
    if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
        DoNotDprintf_opponent ("%s: OiStopCheating() - Turning physics ON", pOpponent_spec->car_spec->driver_name);
        TurnOpponentPhysicsOn(pOpponent_spec);
        RebuildActiveCarList();
    }
}

void C2_HOOK_FASTCALL StartToCheat(tOpponent_spec* pOpponent_spec) {

    if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
        DoNotDprintf_opponent("%s: StartToCheat() - Turning physics OFF", pOpponent_spec->car_spec->driver_name);
        TurnOpponentPhysicsOff(pOpponent_spec);
        RebuildActiveCarList();
    } else {
        DoNotDprintf_opponent("%s: StartToCheat() - Starting to cheat", pOpponent_spec->car_spec->driver_name);
        pOpponent_spec->cheating = 1;
        switch (pOpponent_spec->current_objective) {
        case eOOT_levitate:
        case eOOT_knackered_and_freewheeling:
        case eOOT_none:
            break;
        default:
            if (!pOpponent_spec->car_spec->knackered
                    && ((pOpponent_spec->car_spec->collision_info->last_special_volume != NULL && pOpponent_spec->car_spec->collision_info->last_special_volume->gravity_multiplier < 1.f)
                        || !pOpponent_spec->follow_path_data.has_moved_during_this_task
                        || (pOpponent_spec->follow_path_data.struggle_time != 0 && !TimeToStopStruggling(pOpponent_spec)))) {

                DisplayOpponentRecoveringHeadup(pOpponent_spec);
            }
            break;
        }

        switch (pOpponent_spec->current_objective) {
        case eOOT_complete_race:
        case eOOT_pursue_and_twat:
        case eOOT_run_away:
        case eOOT_get_near_player:
        case eOOT_return_to_start:
            if (pOpponent_spec->follow_path_data.section_no < 15000
                    || pOpponent_spec->follow_path_data.section_no >= 20000) {
                int section = pOpponent_spec->follow_path_data.section_no - 20000;
                if (section >= 0 && section < pOpponent_spec->nnext_sections - 1) {
                    br_vector3 direction_v;
                    br_vector3 intersect;
                    br_scalar distance;

                    tS16 nearest_section = FindNearestPathSection(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
                    tS16 real_section = GetOpponentsRealSection(pOpponent_spec, pOpponent_spec->follow_path_data.section_no);

                    if (nearest_section != real_section) {
                        int i;

                        for (i = section; i < pOpponent_spec->nnext_sections; i++) {
                            if (pOpponent_spec->next_sections[i].section_no == nearest_section) {
                                break;
                            }
                        }
                        if (i < pOpponent_spec->nnext_sections) {
                            ShiftOpponentsProjectedRoute(pOpponent_spec, i);
                            pOpponent_spec->follow_path_data.section_no = 20000;
                        } else {
                            br_vector3 dir;

                            pOpponent_spec->follow_path_data.section_no = 20000;
                            pOpponent_spec->nnext_sections = 1;
                            pOpponent_spec->next_sections[0].section_no = nearest_section;
                            BrVector3Sub(&dir, &intersect, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t);
                            pOpponent_spec->next_sections[0].direction = BrVector3Dot(&dir, (br_vector3*)pOpponent_spec->car_spec->car_master_actor->t.t.mat.m[2]) >= 0;
                        }
                    }
                }
            }
            break;
        default:
            break;
        }
    }
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004aa570_ProcessThisOpponent.c"
#else
// FUNCTION: CARMA2_C 0x004aa570
void C2_HOOK_FASTCALL ProcessThisOpponent(tOpponent_spec* pOpponent_spec) {

    if ((gMap_view == 2 && gShow_opponents) || gTime_stamp_for_this_munging <= pOpponent_spec->last_in_view + 3000) {
        if (pOpponent_spec->cheating) {
            OiStopCheating(pOpponent_spec);
        }
    } else {
        if (!pOpponent_spec->cheating) {
            StartToCheat(pOpponent_spec);
        }
    }
    ChooseNewObjective(pOpponent_spec, pOpponent_spec->new_objective_required);
    pOpponent_spec->new_objective_required = 0;
    if (gCountdown != 0 || gRace_finished) {
        pOpponent_spec->car_spec->brake_force = 10.f * pOpponent_spec->car_spec->collision_info->M;
    }
    if (!pOpponent_spec->finished_for_this_race && !gStop_opponents_moving && !gRace_finished && pOpponent_spec->stun_time_ends < gTime_stamp_for_this_munging) {
        ProcessCurrentObjective(pOpponent_spec, ePOC_run);
    }
    if (pOpponent_spec->cheating) {
        BrVector3Copy(&pOpponent_spec->car_spec->pos, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t);
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004aa490
void C2_HOOK_FASTCALL StartRecordingTrail(tCar_spec* pPursuee) {

    if (pPursuee->no_of_processes_recording_my_trail == 0) {
        DoNotDprintf_opponent("StartRecordingTrail - starting from scratch");
        pPursuee->no_of_processes_recording_my_trail = 1;
        pPursuee->my_trail.nodes_shifted_this_frame = 0;
        pPursuee->my_trail.has_deviated_recently = 0;
        pPursuee->my_trail.number_of_nodes = 2;
        pPursuee->my_trail.time_of_next_recording = gTime_stamp_for_this_munging + 500;
        BrVector3Copy(&pPursuee->my_trail.base_heading, &pPursuee->direction);
        BrVector3Copy(&pPursuee->my_trail.trail_nodes[0], &pPursuee->car_master_actor->t.t.translate.t);
        BrVector3Copy(&pPursuee->my_trail.trail_nodes[1], &pPursuee->car_master_actor->t.t.translate.t);
        pPursuee->my_trail.trail_nodes[0].v[2] += 0.2f;
    } else {
        DoNotDprintf_opponent("StartRecordingTrail - another pursuer attaching");
        pPursuee->no_of_processes_recording_my_trail += 1;
    }
}

void C2_HOOK_FASTCALL RecordNextTrailNode(tCar_spec* pPursuee) {
    tPursuee_trail* trail;
    br_scalar length;
    br_vector3 car_to_last_point_v;
    br_vector3 offset_v;
    br_vector3 start1;
    br_vector3 finish1;
    br_vector3 start2;
    br_vector3 finish2;
    int visible;

    trail = &pPursuee->my_trail;
    trail->nodes_shifted_this_frame = 0;
    if (trail->time_of_next_recording >= gTime_stamp_for_this_munging) {
        return;
    }
    trail->time_of_next_recording = gTime_stamp_for_this_munging + 500;
    if (BrVector3Dot(&pPursuee->direction, &trail->base_heading) < FastScalarCos(30)) {
        trail->has_deviated_recently = 1;
    }
    BrVector3Sub(&car_to_last_point_v, &trail->trail_nodes[trail->number_of_nodes - 2], &pPursuee->car_master_actor->t.t.translate.t);
    length = BrVector3Length(&car_to_last_point_v);
    if (length < .3f) {
        return;
    }
    CalcNegativeXVector(&offset_v, &trail->trail_nodes[trail->number_of_nodes - 2], &pPursuee->car_master_actor->t.t.translate.t, .5f);

    BrVector3Add(&start1, &trail->trail_nodes[trail->number_of_nodes - 2], &offset_v);
    BrVector3Add(&finish1, &pPursuee->car_master_actor->t.t.translate.t, &offset_v);
    BrVector3Sub(&start2, &trail->trail_nodes[trail->number_of_nodes - 2], &offset_v);
    BrVector3Sub(&finish2, &pPursuee->car_master_actor->t.t.translate.t, &offset_v);
    visible = 1;
    if (!pPursuee->my_trail.has_deviated_recently) {
        visible = PointVisibleFromHere(&start1, &finish1);
        if (!visible) {
            visible = PointVisibleFromHere(&start2, &finish2);
        }
        if (!visible) {
            visible = PointVisibleFromHere(&trail->trail_nodes[trail->number_of_nodes - 2], &pPursuee->car_master_actor->t.t.translate.t);
        }
    }

    C2_HOOK_BUG_ON(sizeof(pPursuee->my_trail.trail_nodes) != 0x12c);

    if (pPursuee->my_trail.has_deviated_recently || !visible) {
        if ((visible && length > 2.0f) || (!visible && length > 1.5f)) {
            if (pPursuee->my_trail.number_of_nodes < CARPOCALYPSE2_ASIZE(pPursuee->my_trail.trail_nodes)) {
                pPursuee->my_trail.number_of_nodes += 1;
            } else {
                memmove(&pPursuee->my_trail.trail_nodes[0], &pPursuee->my_trail.trail_nodes[1], sizeof(pPursuee->my_trail.trail_nodes[0]));
                pPursuee->my_trail.nodes_shifted_this_frame = 1;
            }
            pPursuee->my_trail.has_deviated_recently = 0;
            BrVector3Copy(&trail->base_heading, &pPursuee->direction);
        }
    }
    BrVector3Copy(&trail->trail_nodes[trail->number_of_nodes - 1], &pPursuee->car_master_actor->t.t.translate.t);
}

void C2_HOOK_FASTCALL ClearTwattageOccurrenceVariables(tOpponent_spec* pOpponent_spec) {

    pOpponent_spec->car_spec->big_bang = 0;
    pOpponent_spec->car_spec->scary_bang = 0;
    pOpponent_spec->car_spec->grudge_raised_recently = 0;
    pOpponent_spec->car_spec->last_person_to_hit_us = NULL;
    pOpponent_spec->car_spec->last_person_we_hit = NULL;
}

// GLOBAL: CARMA2_HW 0x0058a4fc
static const float gTrail_minimum_distance = .3f;

// GLOBAL: CARMA2_HW 0x0058a500
static const float gTrail_obstructed_distance = 1.5f;

#ifdef C2_USE_ASM
#include "asm/game/opponent/004a9e10_MungeOpponents.c"
#else
// FUNCTION: CARMA2_C 0x004a9e10
void C2_HOOK_FASTCALL MungeOpponents(void) {
    int i;
    int un_stun_flag;

    un_stun_flag = 0;
    if (gProgram_state.AI_vehicles.number_of_opponents == 0 && gNumber_of_cops_before_faffage == 0) {
        return;
    }
    if (gProgram_state.AI_vehicles.number_of_path_nodes == 0) {
        return;
    }
    if (gProgram_state.AI_vehicles.number_of_path_sections == 0) {
        return;
    }
    gAcme_frame_count += 1;
    if (!gAcknowledged_start && gCountdown == 0) {
        gAcknowledged_start = 1;
        if (!gStart_jumped) {
            un_stun_flag = 1;
        }
    }
    if (gProgram_state.current_car.no_of_processes_recording_my_trail == 0) {
        StartRecordingTrail(&gProgram_state.current_car);
    } else {
        RecordNextTrailNode(&gProgram_state.current_car);
    }
    gNum_of_opponents_pursuing = 0;
    gNum_of_opponents_getting_near = 0;
    gNum_of_opponents_completing_race = 0;
    for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
        tOpponent_spec* oppo = &gProgram_state.AI_vehicles.opponents[i];

        if (!oppo->finished_for_this_race) {
            switch (oppo->current_objective) {
            case eOOT_pursue_and_twat:
                gNum_of_opponents_pursuing += 1;
                break;
            case eOOT_get_near_player:
                gNum_of_opponents_getting_near += 1;
                break;
            case eOOT_complete_race:
                gNum_of_opponents_completing_race += 1;
                break;
            default:
                break;
            }
        }
    }
    for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
        tOpponent_spec* oppo = &gProgram_state.AI_vehicles.opponents[i];

        if (!oppo->finished_for_this_race) {
            if (un_stun_flag) {
                UnStunTheBugger(oppo);
            }
            CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck(oppo);
            CalcPlayerConspicuousness(oppo);
            ProcessThisOpponent(oppo);
            ClearTwattageOccurrenceVariables(oppo);
        }
    }
    for (i = 0; i < gNumber_of_cops_before_faffage; i++) {
        tOpponent_spec* oppo = &gProgram_state.AI_vehicles.cops[i];

        if (!oppo->finished_for_this_race) {
            if (un_stun_flag) {
                UnStunTheBugger(oppo);
            }
            CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck(oppo);
            CalcPlayerConspicuousness(oppo);
            ProcessThisOpponent(oppo);
            ClearTwattageOccurrenceVariables(oppo);
            oppo->murder_reported = 0;
        }
    }
    if (gNext_grudge_reduction < gTime_stamp_for_this_munging) {
        gNext_grudge_reduction = gTime_stamp_for_this_munging + 5000;

        for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
            tOpponent_spec* oppo = &gProgram_state.AI_vehicles.opponents[i];

            if (!oppo->finished_for_this_race) {
                if (gOpponents[i].psyche.grudge_against_player > gGrudge_reduction_per_period) {
                    gOpponents[i].psyche.grudge_against_player -= gGrudge_reduction_per_period;
                }
            }
        }
    }
    RebuildActiveCarList();
    gFirst_frame = 0;
}
#endif

void C2_HOOK_FASTCALL UnStunTheBugger(tOpponent_spec* pOpponent_spec) {

    pOpponent_spec->stun_time_ends = 0;
}

// FUNCTION: CARMA2_HW 0x004ae620
void C2_HOOK_FASTCALL WakeUpOpponentsToTheFactThatTheStartHasBeenJumped(int pWhat_the_countdown_was) {
    int i;
    tOpponent_spec* opponent;

    for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
        opponent = &gProgram_state.AI_vehicles.opponents[i];
        UnStunTheBugger(opponent);
        StunTheBugger(opponent, MIN(IRandomBetween(1000, 2500), 1000 * pWhat_the_countdown_was));
    }
    for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
        opponent = &gProgram_state.AI_vehicles.cops[i];
        UnStunTheBugger(opponent);
        StunTheBugger(opponent, MIN(IRandomBetween(1000, 2500), 1000 * pWhat_the_countdown_was));
    }
    gAcknowledged_start = 1;
    gStart_jumped = 1;
}

tS16 C2_HOOK_FASTCALL FindNearestPathSection(br_vector3* pActor_coords, br_vector3* pPath_direction, br_vector3* pIntersect, br_scalar* pDistance) {

    return FindNearestGeneralSection(NULL, pActor_coords, pPath_direction, pIntersect, pDistance);
}

/* Searches the trail of pCar (or, when NULL, the road sections) for the node and the segment nearest to
 * pActor_coords, with y distances scaled by pWeight. *pNearest_node >= 0 when a node is strictly closer
 * than every segment; *pT is the position of the closest point along the winning segment.
 * Inlined in FindNearestGeneralSection in the original. Sections share nodes, so ties are common and are
 * decided by x87 rounding: the doubles and (float) casts below follow what the asm keeps and stores. */
void C2_HOOK_FASTCALL WeightedFindNearestNodeAndSection(tCar_spec* pCar, const br_vector3* pActor_coords, tS16* pNearest_node_section_no, tS16* pNearest_node, br_scalar* pT, float pWeight) {
    int section_no;
    int no_sections;
    tS16 nearest_section;
    br_scalar nearest_segment_distance_squared;
    br_scalar closest_distance_squared;
    br_scalar t;
    double distance_squared;
    double length_squared_a;

#ifdef CARPOCALYPSE2_FIX_BUGS
    nearest_section = -1;
#endif

    *pNearest_node_section_no = -1;
    *pNearest_node = -1;
    nearest_segment_distance_squared = BR_SCALAR_MAX;
    closest_distance_squared = BR_SCALAR_MAX;
    if (pCar != NULL) {
        no_sections = pCar->my_trail.number_of_nodes - 1;
    } else {
        no_sections = gProgram_state.AI_vehicles.number_of_path_sections;
    }
    for (section_no = 0; section_no < no_sections; section_no++) {
        const br_vector3* start;
        const br_vector3* finish;
        br_vector3 a;
        br_vector3 p;
        double px, py, pz;
        double x, y, z;

        if (pCar != NULL) {
            start = &pCar->my_trail.trail_nodes[section_no + 0];
            finish = &pCar->my_trail.trail_nodes[section_no + 1];
        } else {
            start = &gProgram_state.AI_vehicles.path_nodes[gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0]].pos;
            finish = &gProgram_state.AI_vehicles.path_nodes[gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1]].pos;
        }
        px = (double)pActor_coords->v[0] - start->v[0];
        py = ((double)pActor_coords->v[1] - start->v[1]) * pWeight;
        pz = (double)pActor_coords->v[2] - start->v[2];
        BrVector3Set(&p, (float)px, (float)py, (float)pz);
        BrVector3Set(&a,
            (float)((double)finish->v[0] - start->v[0]),
            (float)(((double)finish->v[1] - start->v[1]) * pWeight),
            (float)((double)finish->v[2] - start->v[2]));

        /* the segment's far node */
        x = px - a.v[0];
        y = py - a.v[1];
        z = pz - a.v[2];
        distance_squared = x * (float)x + y * (float)y + z * z;
        if (distance_squared < closest_distance_squared) {
            if (pCar != NULL) {
                *pNearest_node = section_no;
            } else {
                *pNearest_node = gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1];
            }
            nearest_section = section_no;
            closest_distance_squared = (float)distance_squared;
        }
        /* the segment's near node */
        distance_squared = (double)p.v[0] * p.v[0] + (double)p.v[1] * p.v[1] + (double)p.v[2] * p.v[2];
        if (distance_squared < closest_distance_squared) {
            if (pCar != NULL) {
                *pNearest_node = section_no + 1;
            } else {
                *pNearest_node = gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0];
            }
            nearest_section = section_no;
            closest_distance_squared = (float)distance_squared;
        }
        length_squared_a = (double)a.v[0] * a.v[0] + (double)a.v[1] * a.v[1] + (double)a.v[2] * a.v[2];
        if (length_squared_a >= 0.0001f) {
            t = (float)(((double)p.v[0] * a.v[0] + (double)p.v[1] * a.v[1] + (double)p.v[2] * a.v[2]) / length_squared_a);
            if (t >= 0 && t <= 1.f) {
                /* Sections are ranked by the distance from the actor to the segment itself. */
                x = p.v[0] - (double)a.v[0] * t;
                y = p.v[1] - (double)a.v[1] * t;
                z = p.v[2] - (double)a.v[2] * t;
                distance_squared = x * (float)x + y * (float)y + z * z;
                if (distance_squared < nearest_segment_distance_squared) {
                    *pNearest_node_section_no = section_no;
                    *pT = t;
                    nearest_segment_distance_squared = (float)distance_squared;
                }
            }
        }
    }
    if (closest_distance_squared < nearest_segment_distance_squared) {
        *pNearest_node_section_no = nearest_section;
    } else {
        *pNearest_node = -1;
    }
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004a82d0_FindNearestGeneralSection.c"
#else
// FUNCTION: CARMA2_C 0x004a82d0
tS16 C2_HOOK_FASTCALL FindNearestGeneralSection(tCar_spec* pCar, const br_vector3* pActor_coords, br_vector3* pPath_direction, br_vector3* pIntersect, br_scalar* pDistance) {
    tS16 nearest_node_section_no;
    tS16 nearest_node;
    float t;
    br_vector3 delta;

    WeightedFindNearestNodeAndSection(pCar, pActor_coords, &nearest_node_section_no, &nearest_node, &t, 2.f);

    if (pCar != NULL) {
        BrVector3Sub(&delta,
                &pCar->my_trail.trail_nodes[nearest_node_section_no + 1],
                &pCar->my_trail.trail_nodes[nearest_node_section_no + 0]);
    } else {
        BrVector3Sub(&delta,
            &gProgram_state.AI_vehicles.path_nodes[gProgram_state.AI_vehicles.path_sections[nearest_node_section_no].node_indices[1]].pos,
            &gProgram_state.AI_vehicles.path_nodes[gProgram_state.AI_vehicles.path_sections[nearest_node_section_no].node_indices[0]].pos);
    }
    if (nearest_node >= 0) {
        /* The original indexes the node array with the nearest *node* (ebp), not the section number: the two
         * only coincide by accident. */
        BrVector3Copy(pIntersect, pCar != NULL ? &pCar->my_trail.trail_nodes[nearest_node] : &gProgram_state.AI_vehicles.path_nodes[nearest_node].pos);
    } else {
        BrVector3Scale(pIntersect, &delta, t);
        BrVector3Accumulate(pIntersect, &gProgram_state.AI_vehicles.path_nodes[gProgram_state.AI_vehicles.path_sections[nearest_node_section_no].node_indices[0]].pos);
    }
    BrVector3InvScale(pPath_direction, &delta, BrVector3Length(&delta));
    *pDistance = Vector3Distance(pActor_coords, pIntersect);
    if (pCar != NULL) {
        nearest_node_section_no += 15000;
    }
    return nearest_node_section_no;
}
#endif

// FUNCTION: CARMA2_HW 0x004ae9e0
int C2_HOOK_FASTCALL GetOpponentsRealSection(tOpponent_spec* pOpponent_spec, int pSection_no) {
    if (pSection_no >= 20000) {
        return pOpponent_spec->next_sections[pSection_no - 20000].section_no;
    } else if (pSection_no >= 15000) {
        return pSection_no - 15000;
    } else {
        return pSection_no;
    }
}

// FUNCTION: CARMA2_HW 0x004ab100
int C2_HOOK_FASTCALL ShiftOpponentsProjectedRoute(tOpponent_spec* pOpponent_spec, int pPlaces) {
    int i;

    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections) != 12);

    if (pOpponent_spec->nnext_sections > pPlaces) {
        for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections) - pPlaces; i++) {
            pOpponent_spec->next_sections[i].section_no = pOpponent_spec->next_sections[pPlaces + i].section_no;
            pOpponent_spec->next_sections[i].direction = pOpponent_spec->next_sections[pPlaces + i].direction;
        }
        pOpponent_spec->nnext_sections -= pPlaces;
        return 1;
    } else {
        return 0;
    }
}

__inline int C2_HOOK_FASTCALL AlreadyPursuingCar(tOpponent_spec* pOpponent_spec, tCar_spec* pPursuee) {

    return pOpponent_spec->current_objective == eOOT_pursue_and_twat && pOpponent_spec->pursue_car_data.pursuee == pPursuee;
}

__inline int C2_HOOK_FASTCALL LastTwatterAPlayer(tOpponent_spec* pOpponent_spec) {

    return pOpponent_spec->car_spec->last_person_to_hit_us != NULL && pOpponent_spec->car_spec->last_person_to_hit_us->driver == eDriver_local_human;
}

__inline int C2_HOOK_FASTCALL LastTwatteeAPlayer(tOpponent_spec* pOpponent_spec) {

    return pOpponent_spec->car_spec->last_person_we_hit != NULL && pOpponent_spec->car_spec->last_person_we_hit->driver == eDriver_local_human;
}

__inline int C2_HOOK_FASTCALL HeadOnWithPlayerPossible(tOpponent_spec* pOpponent_spec) {
    br_vector3 oppo_to_player_norm;

    BrVector3Sub(&oppo_to_player_norm,
        &gProgram_state.current_car.car_master_actor->t.t.translate.t,
        &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t);
    {
        br_scalar _scale;

        _scale = BR_LENGTH3(oppo_to_player_norm.v[0], oppo_to_player_norm.v[1], oppo_to_player_norm.v[2]);
        if (_scale > DAT_0058a4e8) {
            _scale = (br_scalar)(DAT_0058a4a0 / _scale);
            oppo_to_player_norm.v[0] = oppo_to_player_norm.v[0] * _scale;
            oppo_to_player_norm.v[1] = oppo_to_player_norm.v[1] * _scale;
            oppo_to_player_norm.v[2] = oppo_to_player_norm.v[2] * _scale;
        } else {
            oppo_to_player_norm.v[0] = gOppo_pursuit_one;
            oppo_to_player_norm.v[1] = gOppo_render_zero;
            oppo_to_player_norm.v[2] = gOppo_render_zero;
        }
    }
    if (BrVector3Dot(&pOpponent_spec->car_spec->direction, &oppo_to_player_norm) > gHead_on_cos_value
            && BrVector3Dot(&gProgram_state.current_car.direction, &oppo_to_player_norm) < -gHead_on_cos_value) {
        DoNotDprintf_opponent("HOORAY! Head-on imminent");
        return 1;
    }
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004ace70_ChooseNewObjective.c"
#else
// FUNCTION: CARMA2_C 0x004ace70
void C2_HOOK_FASTCALL ChooseNewObjective(tOpponent_spec* pOpponent_spec, int pMust_choose_one) {
    char str[256];

    if (pOpponent_spec->current_objective == eOOT_knackered_and_freewheeling || pOpponent_spec->knackeredness_detected) {
        return;
    }
    if (gTime_stamp_for_this_munging > pOpponent_spec->next_out_of_world_check) {
        pOpponent_spec->next_out_of_world_check = gTime_stamp_for_this_munging + 500;
        if (HasCarFallenOffWorld(pOpponent_spec->car_spec)) {
            TeleportOpponentToNearestSafeLocation(pOpponent_spec);
            NewObjective(pOpponent_spec, eOOT_get_near_player);
            return;
        }
    }
    if (pOpponent_spec->car_spec->knackered && !pOpponent_spec->knackeredness_detected) {
        pOpponent_spec->knackeredness_detected = 1;
        DoNotDprintf_opponent("%s: Knackered - dealing with appropriately", pOpponent_spec->car_spec->driver_name);
        if (pOpponent_spec->car_spec->has_been_stolen) {
            NewObjective(pOpponent_spec, eOOT_levitate);
        } else {
            NewObjective(pOpponent_spec, eOOT_knackered_and_freewheeling);
        }
        return;
    }

    if (pOpponent_spec->current_objective == eOOT_frozen) {
        if (GET_CAR_SPEED_FACTOR(pOpponent_spec->car_spec) == gOppo_render_zero) {
            return;
        }
        DoNotDprintf_opponent("%s: Time to unfreeze", pOpponent_spec->car_spec->driver_name);
        if (pOpponent_spec->pursuing_player_before_freeze) {
            NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
        } else {
            NewObjective(pOpponent_spec, eOOT_get_near_player);
        }
        return;
    }
    if (GET_CAR_SPEED_FACTOR(pOpponent_spec->car_spec) == gOppo_render_zero) {
        DoNotDprintf_opponent("%s: Decided to freeze", pOpponent_spec->car_spec->driver_name);
        pOpponent_spec->pursuing_player_before_freeze = pOpponent_spec->current_objective == eOOT_pursue_and_twat && pOpponent_spec->pursue_car_data.pursuee == &gProgram_state.current_car;
        NewObjective(pOpponent_spec, eOOT_frozen);
        return;
    }
    if (!gFirst_frame) {
        int general_grudge_increase;

        general_grudge_increase = (int)(pOpponent_spec->nastiness * 40.0f + DAT_0058a4ec);
        if (pOpponent_spec->car_spec->scary_bang && pOpponent_spec->player_to_oppo_d < DAT_0058a4ec) {
            int pursuit_percentage;

            if (pOpponent_spec->current_objective == eOOT_pursue_and_twat) {
                pursuit_percentage = 40;
            } else {
                pursuit_percentage = 0;
            }
            if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
                if (PercentageChance(20)) {
                    DoNotDprintf_opponent("%s: Decided to run away", pOpponent_spec->car_spec->driver_name);
                    NewObjective(pOpponent_spec, eOOT_run_away);
                    return;
                }
            } else if (gOpponents[pOpponent_spec->index].strength_rating < 5) {
                if (PercentageChance((int)((pursuit_percentage + 60) - 50.f * pOpponent_spec->nastiness))) {
                    DoNotDprintf_opponent("%s: Decided to run away", pOpponent_spec->car_spec->driver_name);
                    NewObjective(pOpponent_spec, eOOT_run_away);
                    return;
                }
            }
        }

        if (pOpponent_spec->current_objective != eOOT_run_away || gTime_stamp_for_this_munging >= pOpponent_spec->time_this_objective_started + 20000) {
            if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec) && pOpponent_spec->murder_reported && pOpponent_spec->player_to_oppo_d < gOppo_pursuit_trail_distance && !AlreadyPursuingCar(pOpponent_spec, &gProgram_state.current_car)) {
                gOpponents[pOpponent_spec->index].psyche.grudge_against_player = (tU8)MIN(100, MAX(gOpponents[pOpponent_spec->index].psyche.grudge_against_player, 20) + general_grudge_increase);
                sprintf(str, "%s: Furderous melon!", pOpponent_spec->car_spec->driver_name);
                DoNotDprintf_opponent("%s: Decided to pursue after MURDER", pOpponent_spec->car_spec->driver_name);
                NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
                return;
            }
            if (pOpponent_spec->car_spec->big_bang
                    && LastTwatterAPlayer(pOpponent_spec)
                    && !AlreadyPursuingCar(pOpponent_spec, pOpponent_spec->car_spec->last_person_to_hit_us)) {

                gOpponents[pOpponent_spec->index].psyche.grudge_against_player = (tU8)MIN(100, MAX(gOpponents[pOpponent_spec->index].psyche.grudge_against_player, 20) + general_grudge_increase);
                sprintf(str, "%s: Christ! What was that?", pOpponent_spec->car_spec->driver_name);
                DoNotDprintf_opponent("%s: Decided to pursue after big bang; last person to twat us was %s",
                    pOpponent_spec->car_spec->driver_name,
                    pOpponent_spec->car_spec->last_person_to_hit_us->driver_name);
                NewObjective(pOpponent_spec, eOOT_pursue_and_twat, pOpponent_spec->car_spec->last_person_to_hit_us);
                return;
            }
            if (LastTwatteeAPlayer(pOpponent_spec) && !AlreadyPursuingCar(pOpponent_spec, pOpponent_spec->car_spec->last_person_we_hit)) {

                gOpponents[pOpponent_spec->index].psyche.grudge_against_player = (tU8)MIN(100, MAX(gOpponents[pOpponent_spec->index].psyche.grudge_against_player, 20) + general_grudge_increase);
                sprintf(str, "%s: Ha! Bet you weren't expecting that!", pOpponent_spec->car_spec->driver_name);
                DoNotDprintf_opponent("%s: Decided to pursue %s after accidentally hitting them",
                    pOpponent_spec->car_spec->driver_name,
                    pOpponent_spec->car_spec->last_person_we_hit->driver_name);
                NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
                return;
            }
            if (!AlreadyPursuingCar(pOpponent_spec, &gProgram_state.current_car)) {
                if (pOpponent_spec->car_spec->grudge_raised_recently
                        && (!CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec) || pOpponent_spec->player_to_oppo_d <= gOppo_pursuit_trail_distance)
                        && LastTwatterAPlayer(pOpponent_spec)
                        && gOpponents[pOpponent_spec->index].psyche.grudge_against_player > 20) {
                    gOpponents[pOpponent_spec->index].psyche.grudge_against_player = (tU8)MIN(100, MAX(gOpponents[pOpponent_spec->index].psyche.grudge_against_player, 20) + general_grudge_increase);
                    sprintf(str, "%s: Right! That's enough, %s!", pOpponent_spec->car_spec->driver_name, gProgram_state.current_car.driver_name);
                    DoNotDprintf_opponent("%s: Decided to pursue after grudginess raised; last person to twat us was %s",
                        pOpponent_spec->car_spec->driver_name, pOpponent_spec->car_spec->last_person_to_hit_us->driver_name);
                    NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
                    return;
                }
                if (pOpponent_spec->player_in_view_now && !pOpponent_spec->acknowledged_piv) {
                    int pursuit_percentage;
                    int do_it;

                    pOpponent_spec->acknowledged_piv = 1;
                    if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
                        pursuit_percentage = (int)(gCop_pursuit_speed_percentage_multiplier * (BrVector3Length(&gProgram_state.current_car.collision_info->v) * DAT_0058a4b0 - gDefinite_no_cop_pursuit_speed));
                    } else if (gNum_of_opponents_pursuing < gProgram_state.skill_level + 3) {
                        pursuit_percentage = (int)((float)(gOpponents[pOpponent_spec->index].psyche.grudge_against_player - 20) + 30.f * pOpponent_spec->nastiness);
                    } else {
                        pursuit_percentage = 0;
                    }

                    pursuit_percentage += 50 * HeadOnWithPlayerPossible(pOpponent_spec);
                    do_it = PercentageChance(pursuit_percentage);
                    DoNotDprintf_opponent("%s: Spotted player; chance of pursuing %d%%: %s", pOpponent_spec->car_spec->driver_name, pursuit_percentage, do_it ? "YES, Decided to pursue" : "NO, Decided NOT to pursue");
                    if (do_it) {
                        gOpponents[pOpponent_spec->index].psyche.grudge_against_player = (tU8)MIN(100, MAX(gOpponents[pOpponent_spec->index].psyche.grudge_against_player, 20) + general_grudge_increase);
                        sprintf(str, "%s: I've decided to kill you for the fun of it", pOpponent_spec->car_spec->driver_name);
                        NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
                        return;
                    }
                }
            }
        }
    }
    if (pMust_choose_one) {
        DoNotDprintf_opponent("%s: Choosing new objective because we have to...", pOpponent_spec->car_spec->driver_name, pOpponent_spec->car_spec->last_person_to_hit_us);
        if (pOpponent_spec->has_moved_at_some_point) {
            int pursuit_percentage;

            if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
                NewObjective(pOpponent_spec, eOOT_return_to_start);
                return;
            }
            switch (pOpponent_spec->field_0xb4) {
            case 1:
                NewObjective(pOpponent_spec, eOOT_complete_race);
                break;
            case 2:
                NewObjective(pOpponent_spec, eOOT_get_near_player);
                break;
            case 3:
                NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
                break;
            default:
                pursuit_percentage = (int)pOpponent_spec->player_to_oppo_d - 15;
                if (PercentageChance(pursuit_percentage)) {
                    DoNotDprintf_opponent("%s: Choosing to get_near because chance dictated it (%d%%)", pOpponent_spec->car_spec->driver_name, pursuit_percentage);
                    NewObjective(pOpponent_spec, eOOT_get_near_player);
                } else {
                    DoNotDprintf_opponent("%s: Choosing to complete_race because chance dictated it (%d%%)", pOpponent_spec->car_spec->driver_name, pursuit_percentage);
                    NewObjective(pOpponent_spec, eOOT_complete_race);
                }
                return;
            }
        } else if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
            NewObjective(pOpponent_spec, eOOT_wait_for_some_hapless_sod);
            return;
        } else if (pOpponent_spec->pursue_from_start) {

            gOpponents[pOpponent_spec->index].psyche.grudge_against_player = (tU8)MIN(DAT_0058a47c, MAX(gOpponents[pOpponent_spec->index].psyche.grudge_against_player, 20) + 20 + 40 * pOpponent_spec->nastiness);
            NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
            return;
        } else {
            NewObjective(pOpponent_spec, eOOT_complete_race);
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/opponent/004aae20_CalcRaceRoute.c"
#else
// FUNCTION: CARMA2_C 0x004aae20
void C2_HOOK_FASTCALL CalcRaceRoute(tOpponent_spec *pOpponent_spec) {
    tS16 section_no;
    tS16 node_no;
    tS16 race_section_count;
    tS16 normal_section_ok_direction_count;
    tS16 normal_section_wrong_direction_count;
    tS16 temp_section_array[8];
    br_scalar distance;
    br_vector3 direction_v;
    br_vector3 intersect;
    int i;

    if (pOpponent_spec->nnext_sections >= CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections)) {
        DoNotDprintf_opponent("%s: CalcRaceRoute() - Pissing off 'cos projected route full up", pOpponent_spec->car_spec->driver_name);
        return;
    }
    if (pOpponent_spec->nnext_sections == 0) {
        DoNotDprintf_opponent("%s: CalcRaceRoute() - Projected route empty; starting from nearest section", pOpponent_spec->car_spec->driver_name);
        pOpponent_spec->complete_race_data.finished_calcing_race_route = 0;
        pOpponent_spec->complete_race_data.found_race_section = 0;
        section_no = FindNearestPathSection(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
        if (section_no < 0) {
            return;
        }
        AddToOpponentsProjectedRoute(pOpponent_spec, section_no, 1);
        if (gProgram_state.AI_vehicles.path_sections[section_no].type == ePST_race_path) {
            pOpponent_spec->complete_race_data.found_race_section = 1;
        }
    }
    while (pOpponent_spec->nnext_sections < CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections) && !pOpponent_spec->complete_race_data.finished_calcing_race_route) {
        node_no = gProgram_state.AI_vehicles.path_sections[pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no].node_indices[pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].direction];
        race_section_count = 0;
        normal_section_ok_direction_count = 0;
        normal_section_wrong_direction_count = 0;
        for (i = 0; i < gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections; i++) {
            section_no = gProgram_state.AI_vehicles.path_nodes[node_no].sections[i];
            if (pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no != section_no) {
                if (gProgram_state.AI_vehicles.path_sections[section_no].type == ePST_race_path && gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0] == node_no) {
                    pOpponent_spec->complete_race_data.found_race_section = 1;
                    temp_section_array[race_section_count] = section_no;
                    race_section_count += 1;
                } else if (race_section_count == 0 && gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0] == node_no) {
                    temp_section_array[normal_section_ok_direction_count] = section_no;
                    normal_section_ok_direction_count++;
                } else if (race_section_count == 0 && normal_section_ok_direction_count == 0 && (!gProgram_state.AI_vehicles.path_sections[section_no].one_way || gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1] != node_no)) {
                    temp_section_array[normal_section_wrong_direction_count] = section_no;
                    normal_section_wrong_direction_count++;
                }
            }
        }
        if (race_section_count != 0) {
            AddToOpponentsProjectedRoute(pOpponent_spec, temp_section_array[IRandomBetween(0, race_section_count - 1)], 1);
        } else if (normal_section_ok_direction_count != 0) {
            AddToOpponentsProjectedRoute(pOpponent_spec, temp_section_array[IRandomBetween(0, normal_section_ok_direction_count - 1)], 1);
        } else if (normal_section_wrong_direction_count != 0) {
            AddToOpponentsProjectedRoute(pOpponent_spec, temp_section_array[IRandomBetween(0, normal_section_wrong_direction_count - 1)], 1);
        } else if (!pOpponent_spec->complete_race_data.found_race_section) {
            AddToOpponentsProjectedRoute(pOpponent_spec, pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no, pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].direction == 0);
        } else {
            pOpponent_spec->complete_race_data.finished_calcing_race_route = 1;
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/opponent/004b18b0_SetMaxSpeedFromSOCs.c"
#else
// FUNCTION: CARMA2_C 0x004b18b0
void C2_HOOK_FASTCALL SetMaxSpeedFromSOCs(tSOC* pSocs, int pCount_socs, float* pDesired_speed, float pSpeed, const br_vector2* pPos2d, tCorner* pCorners, tOpponent_spec* pOpponent_spec) {
    br_vector2 previous;
    br_vector2 position;
    const br_vector3* point;
    int i;
    int speed;
    int previous_corner = 0;
    float previous_extent;
    float distance = 0.f;
    float speed_squared;
    float stopping_distance;
    double x, y, length, offset, threshold;

    speed_squared = NavigationScalarRound(NavigationMultiply(pSpeed, pSpeed));
    memcpy(&previous, pPos2d, sizeof(previous));
    threshold = NavigationSubtract(NavigationMultiply(speed_squared, 0.0625f), NavigationMultiply(NavigationMultiply((double)gFrame_period_for_this_munging, pSpeed), -0.001f));
    stopping_distance = NavigationScalarRound(NavigationMultiply(threshold, 0.14492753148078918f));
    for (i = 0; i < pCount_socs; i++) {
        if (!NavigationLessOrUnordered(distance, stopping_distance)) {
            return;
        }
        if (previous_corner) {
            distance = NavigationScalarRound(NavigationSubtract(distance, previous_extent));
        }
        previous_corner = !pSocs[i].field_0x0;
        offset = distance;
        if (previous_corner) {
            point = GetOpponentsSectionStartNodePoint(pOpponent_spec, (tS16)pCorners[pSocs[i].field_0x4].section);
            speed = (int)pCorners[pSocs[i].field_0x4].field_0x18;
            memcpy(&previous_extent, &pCorners[pSocs[i].field_0x4].field_0x0c, 4);
            offset = NavigationSubtract(distance, previous_extent);
        } else {
            point = GetOpponentsSectionFinishNodePoint(pOpponent_spec, (tS16)pSocs[i].field_0x4);
            speed = GetOpponentsSectionMaxSpeed(pOpponent_spec, (tS16)pSocs[i].field_0x4, 1);
        }
        memcpy(&position.v[0], &point->v[2], 4);
        memcpy(&position.v[1], &point->v[0], 4);
        x = NavigationFloatDifference(&previous.v[0], &position.v[0]);
        y = NavigationFloatDifference(&previous.v[1], &position.v[1]);
        length = NavigationSqrt(NavigationAdd(NavigationMultiply(x, NavigationScalarRound(x)), NavigationMultiply(y, y)));
        distance = NavigationScalarRound(NavigationAdd(length, offset));
        if (NavigationLessOrUnordered(distance, 0.f)) {
            distance = 0.f;
        }
        threshold = NavigationMultiply(NavigationSubtract(speed_squared, NavigationMultiply((double)speed, (double)speed)), 0.0625f);
        threshold = NavigationSubtract(threshold, NavigationMultiply(NavigationMultiply((double)gFrame_period_for_this_munging, pSpeed), -0.001f));
        if (NavigationOrderedGreater(threshold, NavigationMultiply(distance, 6.9f)) && NavigationLessOrUnordered((double)speed, *pDesired_speed)) {
            *pDesired_speed = NavigationScalarRound((double)speed);
        }
        memcpy(&previous, &position, sizeof(previous));
    }
}
#endif

int C2_HOOK_FASTCALL TimeToBeBrakingWhenStruggling(tOpponent_spec* pOpponent_spec) {

    return gTime_stamp_for_this_munging >
        pOpponent_spec->follow_path_data.struggle_time + 2000
            + 15.f * pOpponent_spec->car_spec->collision_info->M
            + 750 * (pOpponent_spec->follow_path_data.number_of_struggles - 1);
}

void C2_HOOK_FASTCALL SetCurvature(tCar_spec* pCar_spec, float pCurvature) {

    float error = pCurvature - pCar_spec->curvature;
    float max_error = gFrame_period_for_this_munging * .0005f;
    if (error > max_error) {
        pCar_spec->curvature += max_error;
    } else if (error < -max_error) {
        pCar_spec->curvature -= max_error;
    } else {
        pCar_spec->curvature = pCurvature;
    }
}

br_scalar C2_HOOK_FASTCALL Distance2D(const br_vector3* pV1, const br_vector3* pV2) {
    br_vector2 v;

    BrVector2Set(&v, pV1->v[2] - pV2->v[2], pV1->v[0] - pV2->v[0]);
    return BrVector2Length(&v);
}

br_scalar C2_HOOK_FASTCALL SectionLength2D(const tOpponent_spec* pOpponent_spec, int pSection) {

    return Distance2D(
        GetOpponentsSectionStartNodePoint(pOpponent_spec, pSection),
        GetOpponentsSectionFinishNodePoint(pOpponent_spec, pSection));
}

int C2_HOOK_FASTCALL NearestSectionInStraight(const br_vector2* pPos2d, const br_vector2* pStart2d, const br_vector2* pFinish2d, tS16 pSection_no, tS16 pEnd_section, const tOpponent_spec* pOpponent_spec) {
    br_vector2 dir;
    br_vector2 rel_pos;
    br_scalar cumLength;
    br_scalar unknown;

    BrVector2Sub(&dir, pFinish2d, pStart2d);
    BrVector2Sub(&rel_pos, pPos2d, pStart2d);
    /* The distance along the straight, in the units of cumLength below. */
    unknown = BrVector2Dot(&dir, &rel_pos) / BrVector2Length(&dir);
    cumLength = 0.f;
    for (;;) {
        tS16 prev_section;
        int smaller;

        smaller = 0;
        prev_section = pSection_no;
        pSection_no = GetOpponentsNextSection(pOpponent_spec, prev_section);
#ifndef CARPOCALYPSE2_MATCHING
        if (pSection_no < 0) {
            return prev_section;
        }
#endif
        if (pSection_no != pEnd_section) {
            cumLength += SectionLength2D(pOpponent_spec, prev_section);
            if (cumLength < unknown) {
                smaller = 1;
            }
        }
        if (!smaller) {
            return prev_section;
        }
    }
}

void C2_HOOK_FASTCALL StuffDataFromCorner(tFollow_path_data* pFollow_path, tCorner *pCorner) {

    pFollow_path->left_not_right = pCorner->left_not_right;
    pFollow_path->cornering = 1;
    BrVector2Copy(&pFollow_path->field_0x40, &pCorner->field_0x00);
    pFollow_path->field_0x48 = pCorner->field_0x08;
    pFollow_path->field_0x4c = pCorner->field_0x0c;
    pFollow_path->corner_section = pCorner->section;
}

float C2_HOOK_FASTCALL MaxCurvatureForCarSpeed(const tCar_spec* pCar, float pSpeed) {
    float max_curve;

    max_curve = pCar->maxcurve;
    if (pSpeed >= 12.5) {
        max_curve = pCar->maxcurve * 12.5f / pSpeed;
    }
    return max_curve;
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004af960_ProcessFollowPath.c"
#else
// FUNCTION: CARMA2_C 0x004af960
tFollow_path_result C2_HOOK_FASTCALL ProcessFollowPath(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand, int pPursuit_mode, int pIgnore_end, int pNever_struggle) {
    tFollow_path_data* data;
    tCorner corners[4];
    tSOC socs[10];
    br_vector3 wank;
    br_vector3 section_dir;
    br_vector3 section_v;
    br_vector3 goal_dir;
    br_actor* car_master_actor;
    br_scalar stopped_speed;
    br_scalar t;
    br_scalar acc;
    br_scalar speed;
    br_scalar speed_3d;
    br_scalar dist_along;
    br_scalar acc_factor;
    br_scalar max_acc;
    br_scalar error;
    tCar_spec* car_spec;
    int engine_damage;
    int trans_damage;
    br_vector2 oppo_pos2d;
    br_vector2 start2d;
    br_vector2 finish2d;
    br_vector2 oppo_pos_rel;
    br_vector2 oppo_pos_rel_next;
    br_vector2 v2d;
    br_scalar width;
    br_scalar effective_speed_factor;
    int count_corners;
    int count_socs;
    int straight_section_no;
    br_scalar unk1;
    br_scalar unk2;
    br_scalar unk3;
    br_scalar curv;

    car_spec = pOpponent_spec->car_spec;
    engine_damage = car_spec->damage_units[eDamage_engine].damage_level;
    trans_damage = car_spec->damage_units[eDamage_transmission].damage_level;
    data = &pOpponent_spec->follow_path_data;
    car_master_actor = car_spec->car_master_actor;

    switch (pCommand) {
    case ePOC_start:
        data->first_section_no = GetOpponentsFirstSection(pOpponent_spec);
        data->section_no = data->first_section_no;
        DoNotDprintf_oppoproc("%s: ProcessFollowPath() - new task started, first real section #%d", pOpponent_spec->car_spec->driver_name, GetOpponentsRealSection(pOpponent_spec, data->first_section_no));
        data->has_moved_during_this_task = 0;
        data->struggle_time = 0;
        data->last_finished_struggle_time = gTime_stamp_for_this_munging;
        data->prev_acc = 0.f;
        data->prev_acc_error = 0.f;
        data->borrowed_time_start = gTime_stamp_for_this_munging;
        data->last_struggle_section = -1;
        data->made_it = 1;
        data->cheating = 0;
        data->cornering = 0;
        if (!pOpponent_spec->cheating && !pOpponent_spec->physics_me) {
            DoNotDprintf_oppoproc("%s: Rematerialising from ePOC_start in ProcessFollowPath().+..", pOpponent_spec->car_spec->driver_name);
            /* speed is not initialized in exe */
            RematerialiseOpponentOnNearestSection(pOpponent_spec, BrVector3Length(&car_spec->collision_info->v));
        }
        return eFPR_OK;
    case ePOC_run:
#ifndef CARPOCALYPSE2_MATCHING
        /* port: a projected-route section (>= 20000) past the end of next_sections. NewCalcGetNearPlayerRoute leaves
         * the list empty when no path section is "near" the car (its position is NaN/inf), and the section lookups
         * then fall through to the pursuee trail with a NULL pursuee and crash (GetStraight). Report end of path
         * so the objective recalculates instead. */
        if (data->section_no >= 20000 && pOpponent_spec->nnext_sections <= data->section_no - 20000) {
            return eFPR_end_of_path;
        }
#endif
        if (data->cheating || pOpponent_spec->cheating != data->cheating) {
            return FollowCheatyPath(pOpponent_spec);
        }
        if (!pIgnore_end && !data->made_it && gTime_stamp_for_this_munging > data->borrowed_time_start + 1000 && gTime_stamp_for_this_munging < data->borrowed_time_start + 10000) {
            BrVector3Sub(&section_dir, GetOpponentsSectionFinishNodePoint(pOpponent_spec, data->section_no), GetOpponentsSectionStartNodePoint(pOpponent_spec, data->section_no));
            BrVector3Sub(&goal_dir, &car_master_actor->t.t.translate.t, GetOpponentsSectionStartNodePoint(pOpponent_spec, data->section_no));
            dist_along = BrVector3Dot(&section_dir, &goal_dir) / BrVector3LengthSquared(&section_dir);
            BrVector3Scale(&section_v, &section_dir, dist_along);
            BrVector3Sub(&wank, &goal_dir, &section_v);
            if (GetOpponentsSectionWidth(pOpponent_spec, data->section_no) >= BrVector3Length(&wank)) {
                data->made_it = 1;
            }
        }
        if (gTime_stamp_for_this_munging > data->borrowed_time_start + 10000 && !data->made_it) {
            DoNotDprintf_oppoproc("%s: ProcessFollowPath() giving up due to not making the corner", pOpponent_spec->car_spec->driver_name);
            return eFPR_given_up;
        }
        car_spec->keys.acc = 1;
        speed = WORLD_SCALE * BrVector3Length(&car_spec->collision_info->v);
        speed_3d = speed;
        if (speed > 0.2f) {
            data->has_moved_during_this_task = 1;
            pOpponent_spec->has_moved_at_some_point = 1;
        }
        if (data->struggle_time != 0) {

            if (!TimeToStopStruggling(pOpponent_spec)) {
                if (TimeToBeBrakingWhenStruggling(pOpponent_spec)) {
                    car_spec->acc_force = 0.f;
                    car_spec->brake_force = 15.f * car_spec->collision_info->M;
                    SetCurvature(car_spec, 0.f);
                } else {
                    car_spec->brake_force = 0.f;
                    car_spec->acc_force = -6.f * car_spec->collision_info->M;
                    SetCurvature(car_spec, 0.f);
                }
                return eFPR_OK;
            }
            DoNotDprintf_oppoproc("%s: done struggling. speed = %.2f m/s", pOpponent_spec->car_spec->driver_name, speed);
            data->made_it = 0;
            data->borrowed_time_start = gTime_stamp_for_this_munging;
            data->struggle_time = 0;
            data->last_finished_struggle_time = gTime_stamp_for_this_munging;
            car_spec->brake_force = 0.0f;
            car_spec->acc_force = 0.0f;
        } else {
            stopped_speed = (pIgnore_end ? 2.f : 6.f) / 30.f;
            if (!pNever_struggle && stopped_speed >= speed && gTime_stamp_for_this_munging > data->last_finished_struggle_time + 2000 && (pPursuit_mode || data->has_moved_during_this_task)) {
                DoNotDprintf_oppoproc("%s: 'Stopped,' section #%d, speed = %.2f m/s, about to start a-strugglin'", pOpponent_spec->car_spec->driver_name, data->section_no, speed);
                data->struggle_time = gTime_stamp_for_this_munging;
                if (pIgnore_end || data->section_no != data->last_struggle_section) {
                    data->last_struggle_section = data->section_no;
                    data->number_of_struggles = 0;
                } else {
                    if (data->number_of_struggles >= 3) {
                        car_spec->acc_force = 0.0f;
                        car_spec->brake_force = 0.0f;
                        DoNotDprintf_oppoproc("%s: Giving up trying to follow path 'cos we've struggled too much", pOpponent_spec->car_spec->driver_name);
                        return eFPR_given_up;
                    }
                    data->number_of_struggles += 1;
                }
            }
        }

        straight_section_no = GetStraight(&start2d, &finish2d, &width, pOpponent_spec->follow_path_data.section_no, pOpponent_spec);
        BrVector2Set(&oppo_pos2d,
            car_spec->car_master_actor->t.t.translate.t.v[2],
            car_spec->car_master_actor->t.t.translate.t.v[0]);
        BrVector2Sub(&oppo_pos_rel_next, &oppo_pos2d, &finish2d);
        BrVector2Set(&v2d,
            car_spec->collision_info->v.v[2],
            car_spec->collision_info->v.v[0]);
        BrVector2Scale(&v2d, &v2d, WORLD_SCALE);
        speed = BrVector2Length(&v2d);
        if (!data->cornering) {
            tS16 nearest_straight_section;

            count_corners = CalcCorners(corners, straight_section_no, width, &start2d, pOpponent_spec);
            nearest_straight_section = NearestSectionInStraight(&oppo_pos2d, &start2d, &finish2d, pOpponent_spec->follow_path_data.section_no, straight_section_no, pOpponent_spec);
            count_socs = CalcSOCs(nearest_straight_section, count_corners, corners, pOpponent_spec, socs, pOpponent_spec->car_spec);
            if (count_corners != 0 && gFrame_period_for_this_munging * speed * .0005f > WORLD_SCALE * (BrVector2Length(&oppo_pos_rel_next) - corners[0].field_0x0c)) {

                StuffDataFromCorner(data, &corners[0]);
                pOpponent_spec->follow_path_data.corner_width = GetOpponentsSectionWidth(pOpponent_spec, corners[0].section);
            } else {
                data->desired_speed = 80.f;
                SetMaxSpeedFromSOCs(socs, count_socs, &data->desired_speed, speed, &oppo_pos2d, &corners[0], pOpponent_spec);
            }
        } else {
            if (BrVector2LengthSquared(&oppo_pos_rel_next) <= CARPOCALYPSE2_SQR(data->field_0x4c)) {

                count_corners = CalcCorners(corners, straight_section_no, width, &start2d, pOpponent_spec);
                count_socs = CalcSOCs(corners[0].section, count_corners, corners, pOpponent_spec, socs, pOpponent_spec->car_spec);
                if (corners[0].field_0x18 > 80.f) {
                    data->desired_speed = 80.f;
                } else {
                    data->desired_speed = (float)corners[0].field_0x18;
                }
                SetMaxSpeedFromSOCs(socs, count_socs, &data->desired_speed, speed, &oppo_pos2d, &corners[0], pOpponent_spec);
            } else {
                data->cornering = 0;
                data->section_no = data->corner_section;
                if (data->section_no >= 20000) {
                    GetStraight(&start2d, &finish2d, &width, data->section_no, pOpponent_spec);
                }
            }
        }
        if (data->cornering) {
            br_vector2 delta;

            BrVector2Sub(&delta, &oppo_pos2d, &data->field_0x40);
            unk1 = (BrVector2Length(&delta) - data->field_0x48) / data->corner_width;
            /* The sine of the angle between the car's way and the corner's arc. */
            if (speed > BR_SCALAR_EPSILON) {
                unk2 = BrVector2Dot(&v2d, &delta) / (data->field_0x48 * speed);
            } else {
                unk2 = 0.f;
            }
            unk3 = 1.f / (WORLD_SCALE * data->field_0x48);
            if (data->left_not_right) {
                unk2 = -unk2;
            } else {
                unk1 = -unk1;
                unk3 = -unk3;
            }
        } else {
            br_scalar l;
            br_vector2 delta;
            br_vector2 oppo_pos_rel;

            BrVector2Sub(&delta, &finish2d, &start2d);
            BrVector2Sub(&oppo_pos_rel, &oppo_pos2d, &start2d);
            l = BrVector2Length(&delta);
            if (l <= BR_SCALAR_EPSILON) {
                unk1 = 0.f;
            } else {
                /* Before the straight or past its end: how far. Beside it: how far off its middle, in half widths.
                 * More than 1 of either sends the car back to the straight, below. */
                unk1 = BrVector2Dot(&delta, &oppo_pos_rel) / l;
                if (unk1 > 0.f) {
                    if (unk1 > l) {
                        unk1 -= l;
                    } else {
                        unk1 = Vector2Cross(&oppo_pos_rel, &delta) / (width * l);
                    }
                }
            }
            if (l > BR_SCALAR_EPSILON && speed > BR_SCALAR_EPSILON) {
                unk2 = Vector2Cross(&delta, &v2d) / (speed * l);
                unk3 = 0.f;
            } else {
                unk2 = 0.f;
                unk3 = 0.f;
            }
        }
        if (fabsf(unk1) <= 1.f) {
            data->field_0x08 = 0;
            if (pOpponent_spec->follow_path_data.desired_speed > 6.f) {
                pOpponent_spec->follow_path_data.desired_speed += (6.f - pOpponent_spec->follow_path_data.desired_speed) * fabsf(unk2);
            }
            curv = unk3 + MaxCurvatureForCarSpeed(car_spec, speed) * (unk1 / 10.f - unk2);
            if (curv > car_spec->maxcurve) {
                curv = car_spec->maxcurve;
            } else if (curv < -car_spec->maxcurve) {
                curv = -car_spec->maxcurve;
            }
        } else {
            curv = 0.f;
            pOpponent_spec->follow_path_data.desired_speed = 6.f;
            if (speed < 12.0) {
                br_vector2 delta;
                br_scalar l;
                br_scalar crs;

                BrVector2Sub(&delta, &finish2d, &start2d);
                BrVector2Sub(&oppo_pos_rel, &oppo_pos2d, &start2d);
                t = BrVector2Dot(&delta, &oppo_pos_rel) / BrVector2Dot(&delta, &delta);
                if (t < 0.f) {
                    BrVector2Set(&delta, 0.f, 0.f);
                } else if (t <= 1.f) {
                    BrVector2Scale(&delta, &delta, t);
                }
                BrVector2Sub(&delta, &oppo_pos_rel, &delta);
                l = BrVector2Length(&delta);
                crs = Vector2Cross(&v2d, &delta);
                if (speed != 0.f && l != 0.f) {
                    crs /= speed * l;
                }
                curv = -crs * MaxCurvatureForCarSpeed(car_spec, speed);
                if (BrVector2Dot(&delta, &v2d) > 0.f) {
                    if (data->field_0x08 == 0) {
                        data->field_0x38 = 0;
                        data->field_0x08 = gTime_stamp_for_this_munging;
                    } else if (gTime_stamp_for_this_munging - data->field_0x08 > 5000) {
                        data->field_0x08 = gTime_stamp_for_this_munging;
                        data->field_0x38 ^= 0x1;
                    }
                    if (data->field_0x38) {
                        curv = -1.f * curv;
                    }
                }
            }
        }
        effective_speed_factor = GET_CAR_SPEED_FACTOR(car_spec);
        acc_factor = MAX(effective_speed_factor, 1.f);
        if (engine_damage > 50 && engine_damage < 98) {
            acc_factor -= (engine_damage - 50) / 80.f;
        } else if (engine_damage >= 98) {
            acc_factor -= .6f;
        }
        if (trans_damage > 50 && trans_damage < 98) {
            acc_factor -= (trans_damage - 50) / 160.f;
        } else if (trans_damage >= 98) {
            acc_factor -= .3f;
        }
        if (engine_damage >= 99 || trans_damage >= 99) {
            acc_factor = 0.f;
        }
        max_acc = acc_factor * 12.0f;
        error = data->desired_speed * effective_speed_factor - speed_3d;
        acc = (error - data->prev_acc_error) * 1000.0f / gFrame_period_for_this_munging / 10.f + error + data->prev_acc;
        if (acc > max_acc) {
            acc = max_acc;
        }
        if (acc < -max_acc) {
            acc = -max_acc;
        }
        data->prev_acc = acc;
        data->prev_acc_error = error;
        acc *= car_spec->collision_info->M;
        if (acc > 0.0f) {
            car_spec->acc_force = acc;
            car_spec->brake_force = 0.0f;
        } else {
            car_spec->acc_force = 0.0f;
            car_spec->brake_force = -acc;
        }
        SetCurvature(car_spec, curv);
        return eFPR_OK;
    default:
        BrFatal("C:\\Carma2\\Source\\Common\\Oppoproc.c", 1266, "C:\\Carma2\\Source\\Common\\Oppoproc.c line %d", 1266);
        return eFPR_OK;
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004ace20
void C2_HOOK_FASTCALL ObjectiveComplete(tOpponent_spec* pOpponent_spec) {

    DoNotDprintf_opponent("%s: Objective Completed", pOpponent_spec->car_spec->driver_name);
    pOpponent_spec->new_objective_required = 1;
    switch (pOpponent_spec->current_objective) {
    case eOOT_complete_race:
        gNum_of_opponents_completing_race -= 1;
        break;
    case eOOT_pursue_and_twat:
        gNum_of_opponents_pursuing -= 1;
        break;
    case eOOT_get_near_player:
        gNum_of_opponents_getting_near -= 1;
        break;
    default:
        break;
    }
}

// FUNCTION: CARMA2_HW 0x004ab150
int C2_HOOK_FASTCALL AddToOpponentsProjectedRoute(tOpponent_spec* pOpponent_spec, tS16 pSection_no, int pDirection) {
    if (pOpponent_spec->nnext_sections < (int)CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections)) {
        pOpponent_spec->next_sections[pOpponent_spec->nnext_sections].section_no = pSection_no;
        pOpponent_spec->next_sections[pOpponent_spec->nnext_sections].direction = pDirection;
        pOpponent_spec->nnext_sections++;
        return 1;
    } else {
        return 0;
    }
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004a93c0_TopUpRandomRoute.c"
#else
// FUNCTION: CARMA2_C 0x004a93c0
void C2_HOOK_FASTCALL TopUpRandomRoute(tOpponent_spec* pOpponent_spec, int pSections_to_add) {
    tS16 section_no;
    tS16 node_no;
    tS16 temp_section_array[8];
    int i;
    int target;
    int num_of_temp_sections;
    int direction;

    if (!pSections_to_add) {
        PDEnterDebugger("TopUpRandomRoute() called with no seed (woof, bark, etc.)");
    }
    if (pOpponent_spec->nnext_sections <= 0) {
        return;
    }
    if (pSections_to_add < 0) {
        target = CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections);
    } else {
        target = MIN(pSections_to_add + pOpponent_spec->nnext_sections, (int)CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections));
    }
    while (pOpponent_spec->nnext_sections < target) {
        int section_count;

        node_no = gProgram_state.AI_vehicles.path_sections[pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no].node_indices[pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].direction];
        section_count = gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections;
        /* A count past the 8 stored sections overwrites the loop index and never returns. */
        if (section_count > 8) {
            section_count = 8;
        }
        if (section_count > 1) {
            num_of_temp_sections = 0;
            for (i = 0; i < section_count; i++) {
                section_no = gProgram_state.AI_vehicles.path_nodes[node_no].sections[i];
                if (pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no != section_no
                    && (!gProgram_state.AI_vehicles.path_sections[section_no].one_way || gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1] != node_no)
                    && (pOpponent_spec->cheating || gProgram_state.AI_vehicles.path_sections[section_no].type != ePST_cheat_only)) {
                    temp_section_array[num_of_temp_sections] = section_no;
                    num_of_temp_sections++;
                }
            }

            if (num_of_temp_sections > 1) {
                section_no = temp_section_array[IRandomBetween(0, num_of_temp_sections - 1)];
                direction = gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1] != node_no;
            } else if (num_of_temp_sections == 1) {
                section_no = temp_section_array[0];
                direction = gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1] != node_no;
            } else {
                section_no = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no;
                direction = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].direction == 0;
            }
        } else {
            section_no = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no;
            direction = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].direction == 0;
        }
        if (!AddToOpponentsProjectedRoute(pOpponent_spec, section_no, direction)) {
            break;
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/opponent/004ac890_ProcessGetNearPlayer.c"
#else
// FUNCTION: CARMA2_C 0x004ac890
void C2_HOOK_FASTCALL ProcessGetNearPlayer(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    tFollow_path_result res;

    switch (pCommand) {
    case ePOC_start:
        DoNotDprintf_opponent("%s: ProcessGetNearPlayer() - new objective started", pOpponent_spec->car_spec->driver_name);
        NewCalcGetNearPlayerRoute(pOpponent_spec, &gProgram_state.current_car, 1);
        ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
        break;
    case ePOC_run:
        if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec) && pOpponent_spec->distance_from_home > gOppo_pursuit_precinct_distance) {
            DoNotDprintf_opponent("%s: Completing get_near objective because I'm out of my precinct", pOpponent_spec->car_spec->driver_name);
            NewObjective(pOpponent_spec, eOOT_return_to_start);
            return;
        }
        if (pOpponent_spec->follow_path_data.section_no > 20000) {
            ShiftOpponentsProjectedRoute(pOpponent_spec, pOpponent_spec->follow_path_data.section_no - 20000);
            pOpponent_spec->follow_path_data.section_no = 20000;
        }
        if (pOpponent_spec->nnext_sections <= 10) {
            NewCalcGetNearPlayerRoute(pOpponent_spec, &gProgram_state.current_car, 0);
        }
        res = ProcessFollowPath(pOpponent_spec, ePOC_run, 0, 0, 0);
        if (res == eFPR_given_up) {
            NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
            return;
        }
        if (res == eFPR_end_of_path) {
            DoNotDprintf_opponent("%s: Restarting get_near_player route because ran out of path!", pOpponent_spec->car_spec->driver_name);
            NewCalcGetNearPlayerRoute(pOpponent_spec, &gProgram_state.current_car, 1);
            ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
        }
        break;
    default:
        break;
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/opponent/004ac540_ProcessLevitate.c"
#else
// FUNCTION: CARMA2_C 0x004ac540
void C2_HOOK_FASTCALL ProcessLevitate(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    float t;
    float terminal_time;
    float y;

    switch (pCommand) {
    case ePOC_start:
        DoNotDprintf_opponent("%s: ProcessLevitate() - new objective started", pOpponent_spec->car_spec->driver_name);
        pOpponent_spec->levitate_data.waiting_to_levitate = 1;
        pOpponent_spec->car_spec->brake_force = 15.f * pOpponent_spec->car_spec->collision_info->M;
        pOpponent_spec->car_spec->acc_force = 0.f;
        pOpponent_spec->levitate_data.time_started = gTime_stamp_for_this_munging;
        break;

    case ePOC_run:
        if (pOpponent_spec->levitate_data.waiting_to_levitate) {
            if ((BrVector3Length(&pOpponent_spec->car_spec->collision_info->v) < .01f && BrVector3Length(&pOpponent_spec->car_spec->collision_info->omega) < 1.f) || gTime_stamp_for_this_munging - pOpponent_spec->levitate_data.time_started > 4000) {
                pOpponent_spec->levitate_data.waiting_to_levitate = 0;
                pOpponent_spec->levitate_data.time_started = gTime_stamp_for_this_munging;
                pOpponent_spec->levitate_data.initial_y = pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[1];
                if (pOpponent_spec->car_spec->has_been_stolen) {
                    NewTextHeadupSlot(4, 250, 5000, -4, GetMiscString(170));
                }
            } else {
                pOpponent_spec->car_spec->brake_force = 15.f * pOpponent_spec->car_spec->collision_info->M;
                pOpponent_spec->car_spec->acc_force = 0.f;
                BrVector3InvScale(&pOpponent_spec->car_spec->collision_info->omega, &pOpponent_spec->car_spec->collision_info->omega,
                    pow(2.f, gFrame_period_for_this_munging / 1000.0));
            }
        }
        if (!pOpponent_spec->levitate_data.waiting_to_levitate) {
            TurnOpponentPhysicsOff(pOpponent_spec);
            t = (gTime_stamp_for_this_munging - pOpponent_spec->levitate_data.time_started) / 1000.0;
            terminal_time = 20.f;
            if (t < terminal_time) {
                y = t * t * .5f / 2.f;
            } else {
                y = terminal_time * terminal_time * 0.5 / 2.0 + (t - terminal_time) * 10.0;
            }
            pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[1] = pOpponent_spec->levitate_data.initial_y + y;
            if (y > 200.f) {
                pOpponent_spec->finished_for_this_race = 1;
            }
        }
        break;
    case ePOC_die:
        return;
    default:
        break;
    }
}
#endif

/**
 * Yaw (BRender angle) that RematerialiseOpponent rebuilds the respawn orientation from: the heading of the
 * actor's forward axis (m[2]) in the XZ plane. Pitch and roll are dropped and re-derived from the road normal.
 *
 * @param pMat Actor-to-world matrix whose m[2] row is the forward axis.
 * @return The angle to pass to BrMatrix34RotateY (0x3ffc is the original's quarter-turn constant).
 */
br_angle C2_HOOK_FASTCALL GetOpponentRespawnHeading(const br_matrix34* pMat) {
    return (br_angle)(0x3ffc - (int)(atan2((double)pMat->m[2][2], (double)pMat->m[2][0]) * DAT_0058a4a8));
}

/**
 * Finds the road under (or the roof over) a respawn point, in physics scale (BRender units * 6.9).
 * A ray is cast 100 down from just above pPos; a second ray starts 100 higher. When the second ray already hits
 * within range the point is below a solid, so up to 20 short rays are stepped upwards in 5 unit steps until one
 * hits, and the hit is reported as a negative distance (the spawn point has to be raised by that much).
 *
 * @param pPos    Respawn position, physics scale.
 * @param pNor    Out: normal of the surface chosen (left zeroed when nothing was hit).
 * @param pT      Out: ray parameter of the surface (fraction of the 100 unit ray; negative for a roof search).
 */
void C2_HOOK_FASTCALL FindOpponentRespawnFloor(const br_vector3* pPos, br_vector3* pNor, br_scalar* pT) {
    br_vector3 origin;
    br_vector3 down;
    br_vector3 near_normal;
    br_vector3 far_normal;
    br_scalar near_t;
    br_scalar far_t;
    int steps;

    BrVector3Set(&near_normal, 0.f, 0.f, 0.f);
    BrVector3Set(&far_normal, 0.f, 0.f, 0.f);
    near_t = 0.f;
    far_t = 0.f;
    BrVector3Copy(&origin, pPos);
    origin.v[1] = pPos->v[1] - DAT_0058a4b8;
    BrVector3Set(&down, 0.f, -100.f, 0.f);
    FUN_0041e360(&origin, &down, &near_normal, &near_t);
    origin.v[1] = origin.v[1] - DAT_0058a4bc;
    FUN_0041e360(&origin, &down, &far_normal, &far_t);
    if (far_t <= gOppo_pursuit_one) {
        BrVector3Set(&down, 0.f, -5.01f, 0.f);
        origin.v[1] = origin.v[1] - DAT_0058a47c;
        steps = 0;
        do {
            origin.v[1] = origin.v[1] - DAT_0058a4c0;
            FUN_0041e360(&origin, &down, &far_normal, &far_t);
            if (far_t <= gOppo_pursuit_one) {
                break;
            }
            steps++;
        } while (steps < 20);
        steps++;
        far_t = far_t * DAT_0058a4c4 - (float)steps * DAT_0058a4c8;
    }
    if (far_t < near_t) {
        BrVector3Copy(&near_normal, &far_normal);
        near_t = -far_t;
    }
    BrVector3Copy(pNor, &near_normal);
    *pT = near_t;
}

/**
 * Offset applied to a respawn position that intersected the world, for retry number pAttempt.
 * Attempts 0..20 slide the car horizontally along (even i/4 phase: its facing axis, odd phase: the axis
 * perpendicular to it), farther every 4 attempts, alternating sides every other attempt (the first 4 are
 * zero-length: they simply retest). Attempts 21 and 22 lift the car by 2 * (pAttempt - 20). Anything above 22
 * is a give-up.
 *
 * @param pAttempt Zero-based retry counter.
 * @param pFacing  The actor's forward axis (m[2]); pointing along -pFacing is the car's heading.
 * @param pDelta   Out: BRender-scale offset to add to the actor's translation.
 * @return 1 if pDelta is valid, 0 when the attempts are exhausted.
 */
int C2_HOOK_FASTCALL GetOpponentRespawnNudge(int pAttempt, const br_vector3* pFacing, br_vector3* pDelta) {
    br_vector3 dir;
    double length;
    double scale;
    br_scalar step;

    if (pAttempt > 22) {
        return 0;
    }
    if (pAttempt > 20) {
        BrVector3Set(pDelta, 0.f, 2.f * (float)(pAttempt - 20), 0.f);
        return 1;
    }
    if ((pAttempt & 3) < 2) {
        BrVector3Set(&dir, -pFacing->v[0], -pFacing->v[1], -pFacing->v[2]);
        step = (float)(pAttempt / 4) * gOppo_pursuit_velocity_scale;
    } else {
        BrVector3Set(&dir, -pFacing->v[2], 0.f, pFacing->v[0]);
        step = (float)(pAttempt / 4) * DAT_0058a4f0;
    }
    length = sqrt((double)dir.v[0] * dir.v[0] + (double)dir.v[1] * dir.v[1] + (double)dir.v[2] * dir.v[2]);
    if (length > DAT_0058a4e8) {
        scale = DAT_0058a4a0 / length;
        BrVector3Set(&dir, (br_scalar)(dir.v[0] * scale), (br_scalar)(dir.v[1] * scale), (br_scalar)(dir.v[2] * scale));
    } else {
        BrVector3Set(&dir, gOppo_pursuit_one, gOppo_render_zero, gOppo_render_zero);
    }
    BrVector3Scale(pDelta, &dir, step);
    if (pAttempt & 1) {
        BrVector3Negate(pDelta, pDelta);
    }
    return 1;
}

/**
 * Moves an opponent actor to the pAttempt-th alternative respawn position (see GetOpponentRespawnNudge).
 *
 * @param pActor   The car's master actor; its translation is changed in place.
 * @param pAttempt Zero-based retry counter.
 * @return 1 if the actor was moved, 0 when every alternative has been used.
 */
int C2_HOOK_FASTCALL MassageOpponentPosition(br_actor* pActor, int pAttempt) {
    br_vector3 delta;

    if (!GetOpponentRespawnNudge(pAttempt, (br_vector3*)pActor->t.t.mat.m[2], &delta)) {
        return 0;
    }
    BrVector3Accumulate(&pActor->t.t.translate.t, &delta);
    return 1;
}

#pragma auto_inline(off)
#ifdef C2_USE_ASM
#include "asm/game/opponent/004a87a0_RematerialiseOpponent.c"
#else
// FUNCTION: CARMA2_C 0x004a87a0
int C2_HOOK_FASTCALL RematerialiseOpponent(tOpponent_spec* pOpponent_spec, br_scalar pSpeed) {
    tCar_spec* car;
    br_actor* actor;
    br_matrix34* mat;
    br_matrix34 saved_mat;
    br_vector3 scaled_pos;
    br_vector3 normal;
    br_vector3 delta;
    br_scalar t;
    br_scalar ts;
    br_scalar speed;
    br_angle heading;
    int attempt;
    int iterations;
    int sensible;
    int i;

    /* Puts a materialising opponent back into the physics world. The orientation is reduced to its heading,
     * dropped onto the road (FindOpponentRespawnFloor, which also looks for a roof above the spawn point) and
     * tilted onto the surface normal. If the result still intersects the world (TestForCarInSensiblePlace) the
     * car is nudged by MassageOpponentPosition and retried from the original matrix, up to 23 nudges, before
     * the opponent is turned off again and teleported to the nearest safe location. */
    car = pOpponent_spec->car_spec;
    actor = car->car_master_actor;
    mat = &actor->t.t.mat;
    heading = GetOpponentRespawnHeading(mat);
    if (pOpponent_spec->physics_me) {
        DoNotDprintf_opponent("%s: Actually, we're already materialised", car->driver_name);
        return 1;
    }
    gRematerialisation_count++;
    BrMatrix34Copy(&saved_mat, mat);
    car->collision_info->flags |= 0x100;
    TurnOpponentPhysicsOn(pOpponent_spec);
    gActive_car_list_rebuild_required = 1;
    RebuildActiveCarList();
    attempt = 0;
    iterations = 0;
    sensible = 0;
    for (;;) {
        gRematerialisation_extra_attempts++;
        iterations++;
        /* The floor rays work in physics scale; BrMatrix34RotateY also clears the translation, so keep it. */
        for (i = 0; i < 3; i++) {
            scaled_pos.v[i] = (br_scalar)(mat->m[3][i] * DAT_0058a4b0);
        }
        BrMatrix34RotateY(mat, heading);
        BrVector3Copy((br_vector3*)mat->m[3], &scaled_pos);
        FindOpponentRespawnFloor(&scaled_pos, &normal, &t);
        if (fabsf(t) <= gOppo_pursuit_one) {
            mat->m[3][1] = mat->m[3][1] - (t * DAT_0058a47c - gOppo_pursuit_minimum_velocity_ratio);
            ts = BrVector3Dot((br_vector3*)mat->m[2], &normal);
            /* The original passes asin() unclamped; a dot product that rounds just past 1 would give NaN. */
            if (ts > 1.f) {
                ts = 1.f;
            } else if (ts < -1.f) {
                ts = -1.f;
            }
            BrMatrix34PreRotateX(mat, BR_ASIN(ts));
            ts = BrVector3Dot((br_vector3*)mat->m[0], &normal);
            if (ts > 1.f) {
                ts = 1.f;
            } else if (ts < -1.f) {
                ts = -1.f;
            }
            BrMatrix34PreRotateZ(mat, BR_ASIN(-ts));
        }
        for (i = 0; i < 3; i++) {
            mat->m[3][i] = (br_scalar)(mat->m[3][i] * DAT_0058a4e0);
        }
        BrVector3Negate(&car->collision_info->v, (br_vector3*)mat->m[2]);
        if (BrVector3Length(&car->collision_info->v) > DAT_0058a4e8) {
            BrVector3Normalise(&car->collision_info->v, &car->collision_info->v);
        } else {
            BrVector3Set(&car->collision_info->v, 1.f, 0.f, 0.f);
        }
        speed = pSpeed < DAT_0058a4ec ? pSpeed : DAT_0058a4ec;
        BrVector3Scale(&car->collision_info->v, &car->collision_info->v, speed);
        BrVector3Set(&car->collision_info->omega, 0.f, 0.f, 0.f);
        car->curvature = 0.f;
        BrMatrix34Copy(&car->collision_info->transform_matrix, mat);
        BrMatrix34Copy(&car->old_frame_mat, mat);
        for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(car->oldd); i++) {
            car->oldd[i] = car->ride_height;
        }
        car->gear = 0;
        car->revs = 0.f;
        car->traction_control = 1;
        BrMatrix34ApplyP(&car->pos, &car->centre_of_mass_world_scale, mat);
        BrVector3InvScale(&car->pos, &car->pos, WORLD_SCALE);
        /* The original takes the direction from the translation row of the collision transform (an x86
         * quirk); the car's direction is -m[2] and is rewritten every physics frame, so use the sane value. */
        BrVector3Negate(&car->direction, (br_vector3*)car->collision_info->transform_matrix.m[2]);
        car->collision_info->box_face_ref = (tU16)(gFace_num__car - 2);
        car->collision_info->disable_move_rotate = 0;
        BrVector3Set(&delta, 0.f, 0.f, 0.f);
        sensible = TestForCarInSensiblePlace(car, &delta);
        if (sensible) {
            break;
        }
        BrMatrix34Copy(mat, &saved_mat);
        if (!MassageOpponentPosition(actor, attempt++)) {
            break;
        }
    }
    gRematerialisation_extra_attempts--;
    if (sensible) {
        DoNotDprintf_opponent("%s: Rematerialised at (%f, %f, %f) after %d extra attempt(s)", car->driver_name,
            (double)mat->m[3][0], (double)mat->m[3][1], (double)mat->m[3][2], iterations - 1);
    }
    if (iterations - 1 > gRematerialisation_max_extra_attempts) {
        gRematerialisation_max_extra_attempts = iterations - 1;
    }
    if (gRematerialisation_extra_attempts != 0) {
        DoNotDprintf_opponent("Average extra rematerialisation attempts: %f",
            (double)gRematerialisation_extra_attempts / (double)gRematerialisation_count);
    }
    if (!sensible) {
        TurnOpponentPhysicsOff(pOpponent_spec);
        gActive_car_list_rebuild_required = 1;
        RebuildActiveCarList();
        TeleportOpponentToNearestSafeLocation(pOpponent_spec);
        return 1;
    }
    ResetCarSpecialVolume(car->collision_info);
    return 1;
}
#endif
#pragma auto_inline(on)

#ifdef C2_USE_ASM
#include "asm/game/opponent/004a8170_RematerialiseOpponentOnNearestSection.c"
#else
// FUNCTION: CARMA2_C 0x004a8170
int C2_HOOK_FASTCALL RematerialiseOpponentOnNearestSection(tOpponent_spec* pOpponent_spec, br_scalar pSpeed) {
    br_vector3 intersect;
    br_vector3 direction_v;
    br_vector3 car_to_end;
    br_vector3* finish;
    br_scalar distance;
    br_scalar distance_to_end;
    tS16 section_no;

    if (pOpponent_spec->physics_me) {
        DoNotDprintf_opponent("%s: Actually, we're already materialised", pOpponent_spec->car_spec->driver_name);
        return 1;
    }
    section_no = FindNearestPathSection(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
    finish = &gProgram_state.AI_vehicles.path_nodes[gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1]].pos;
    BrVector3Copy(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &intersect);
    PointActorAlongThisBloodyVector(pOpponent_spec->car_spec->car_master_actor, &direction_v);
    BrVector3Sub(&car_to_end, finish, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t);
    if (RematerialiseOpponent(pOpponent_spec, pSpeed)) {
        pOpponent_spec->car_spec->brake_force = 0.0f;
        pOpponent_spec->car_spec->acc_force = 0.0f;

        distance_to_end = BrVector3Length(&car_to_end);
        if (distance_to_end < 5.0f) {
            pOpponent_spec->car_spec->brake_force = pOpponent_spec->car_spec->collision_info->M * 15.0f;
        } else {
            pOpponent_spec->car_spec->acc_force = pOpponent_spec->car_spec->collision_info->M / 2.0f;
        }
    }
    return 0;
}
#endif

// FUNCTION: CARMA2_HW 0x004abc00
void C2_HOOK_FASTCALL ProcessWaitForSomeHaplessSod(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    switch (pCommand) {
    case ePOC_start:
        pOpponent_spec->car_spec->brake_force = pOpponent_spec->car_spec->collision_info->M * gOppo_pursuit_reverse_brake;
        return;
    case ePOC_run:
        pOpponent_spec->car_spec->brake_force = pOpponent_spec->car_spec->collision_info->M * gOppo_pursuit_reverse_brake;
        return;
    case ePOC_die:
        return;
    }
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004abf60_CalcReturnToStartPointRoute.c"
#else
// FUNCTION: CARMA2_C 0x004abf60
void C2_HOOK_FASTCALL CalcReturnToStartPointRoute(tOpponent_spec* pOpponent_spec) {
    br_vector3 direction;
    br_vector3 intersect;
    br_scalar distance;
    br_scalar scale;
    tRoute_section route[10];
    tRoute_section best[10];
    tS16 section;
    int best_count;
    int count;

    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections) != 12);
    C2_HOOK_BUG_ON(sizeof(tRoute_section) != 4);

    ClearOpponentsProjectedRoute(pOpponent_spec);
    section = FindNearestPathSection(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction, &intersect, &distance);
    scale = BR_LENGTH3(direction.v[0], direction.v[1], direction.v[2]);
    if (scale > DAT_0058a4e8) {
        scale = DAT_0058a4a0 / scale;
        direction.v[0] = direction.v[0] * scale;
        direction.v[1] = direction.v[1] * scale;
        direction.v[2] = direction.v[2] * scale;
    } else {
        direction.v[0] = 1.0f;
        direction.v[1] = 0.0f;
        direction.v[2] = 0.0f;
    }
    if (BrVector3Dot(&pOpponent_spec->car_spec->direction, &direction) > gOppo_render_zero) {
        AddToOpponentsProjectedRoute(pOpponent_spec, section, 1);
    } else {
        AddToOpponentsProjectedRoute(pOpponent_spec, section, 0);
    }
    route[0].section_no = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no;
    route[0].direction = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].direction;
    gSFS_cycles_this_time = 0;
    gSFS_count++;
    SearchForSection(route, best, &best_count, pOpponent_spec->return_to_start_data.section_no, 1, 0.0f, pOpponent_spec);
    gSFS_total_cycles += gSFS_cycles_this_time;
    if (gSFS_cycles_this_time > gSFS_max_cycles) {
        gSFS_max_cycles = gSFS_cycles_this_time;
    }
    DoNotDprintf_opponent(">>>SearchForSection() - max %d, avg %.1f", gSFS_max_cycles, (double)gSFS_total_cycles / (double)gSFS_count);
    if (best_count > 1) {
        count = MIN(best_count - 1, (int)CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections) - pOpponent_spec->nnext_sections);
        memcpy(&pOpponent_spec->next_sections[pOpponent_spec->nnext_sections], &best[1], count * sizeof(tRoute_section));
        pOpponent_spec->nnext_sections += count;
        TopUpRandomRoute(pOpponent_spec, 2);
    } else {
        DoNotDprintf_opponent("%s: CalcReturnToStartPointRoute() - SearchForSection() produced bugger all", pOpponent_spec->car_spec->driver_name);
        if (pOpponent_spec->nnext_sections <= (int)CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections)) {
            TopUpRandomRoute(pOpponent_spec, (int)CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections) + 2 - pOpponent_spec->nnext_sections);
        }
    }
}
#endif

int C2_HOOK_FASTCALL TeleportCopToStart(tOpponent_spec* pOpponent_spec) {
    br_vector3 wank;

    if (!pOpponent_spec->cheating || !CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
        return 0;
    }
    BrVector3Sub(&wank, &gProgram_state.current_car.car_master_actor->t.t.translate.t, &pOpponent_spec->start_pos);
    if (BrVector3Length(&wank) <= gIn_view_distance) {
        return 0;
    }
    BrVector3Copy(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &pOpponent_spec->start_pos);
    PointActorAlongThisBloodyVector(pOpponent_spec->car_spec->car_master_actor, &pOpponent_spec->start_direction);
    pOpponent_spec->physics_me = 0;
    RematerialiseOpponent(pOpponent_spec, 0.0);
    TurnOpponentPhysicsOff(pOpponent_spec);
    RebuildActiveCarList();
    NewObjective(pOpponent_spec, eOOT_wait_for_some_hapless_sod);
    return 1;
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004abc40_ProcessReturnToStart.c"
#else
// FUNCTION: CARMA2_C 0x004abc40
void C2_HOOK_FASTCALL ProcessReturnToStart(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    br_vector3 section_v;
    br_vector3 our_pos_xz;
    br_vector3 cop_to_start;
    br_scalar distance;
    int res;

    switch (pCommand) {
    case ePOC_start:
        DoNotDprintf_opponent("%s: ProcessReturnToStart() - new objective started", pOpponent_spec->car_spec->driver_name);
        pOpponent_spec->return_to_start_data.waiting_near_start = 0;
        pOpponent_spec->return_to_start_data.section_no = FindNearestPathSection(&pOpponent_spec->start_pos, &section_v, &pOpponent_spec->return_to_start_data.nearest_path_point, &distance);
        pOpponent_spec->return_to_start_data.nearest_path_point.v[1] = 0.0;
        CalcReturnToStartPointRoute(pOpponent_spec);
        ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
        break;
    case ePOC_run:
        if (TeleportCopToStart(pOpponent_spec)) {
            break;
        }
        if (pOpponent_spec->return_to_start_data.waiting_near_start) {
            pOpponent_spec->car_spec->brake_force = pOpponent_spec->car_spec->collision_info->M * 15.0f;
        } else {
            BrVector3Copy(&our_pos_xz, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t);
            our_pos_xz.v[1] = 0.0f;
            BrVector3Sub(&cop_to_start, &pOpponent_spec->start_pos, &our_pos_xz);
            if (BrVector3Length(&cop_to_start) >= 10.0) {
                if (pOpponent_spec->follow_path_data.section_no > 20000) {
                    ShiftOpponentsProjectedRoute(pOpponent_spec, pOpponent_spec->follow_path_data.section_no - 20000);
                    pOpponent_spec->follow_path_data.section_no = 20000;
                }
                if (pOpponent_spec->nnext_sections < CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections) - 1) {
                    CalcReturnToStartPointRoute(pOpponent_spec);
                }
                res = ProcessFollowPath(pOpponent_spec, ePOC_run, 0, 0, 0);
                if (res == eFPR_given_up || res == eFPR_end_of_path) {
                    if (res == eFPR_given_up) {
                        DoNotDprintf_opponent("%s: Restarting return_to_start route because ProcessFollowPath() gave up.", pOpponent_spec->car_spec->driver_name);
                    } else {
                        DoNotDprintf_opponent("%s: Restarting return_to_start route because ran out of path!", pOpponent_spec->car_spec->driver_name);
                    }
                    ClearOpponentsProjectedRoute(pOpponent_spec);
                    CalcReturnToStartPointRoute(pOpponent_spec);
                    ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
                }
            } else {
                pOpponent_spec->return_to_start_data.waiting_near_start = 1;
                pOpponent_spec->car_spec->brake_force = pOpponent_spec->car_spec->collision_info->M * 15.0f;
            }
        }
        break;
    default:
        break;
    }
}
#endif

void C2_HOOK_FASTCALL ClearOpponentsProjectedRoute(tOpponent_spec* pOpponent_spec) {

    pOpponent_spec->nnext_sections = 0;
}

void C2_HOOK_FASTCALL ProcessCompleteRace(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {

    switch (pCommand) {
    case ePOC_start:
        DoNotDprintf_opponent("%s: ProcessCompleteRace() - new objective started", pOpponent_spec->car_spec->driver_name);
        ClearOpponentsProjectedRoute(pOpponent_spec);
        CalcRaceRoute(pOpponent_spec);
        ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
        break;
    case ePOC_run:
        if (pOpponent_spec->follow_path_data.section_no > 20000) {
            ShiftOpponentsProjectedRoute(pOpponent_spec, pOpponent_spec->follow_path_data.section_no - 20000);
            pOpponent_spec->follow_path_data.section_no = 20000;
        }
        if (pOpponent_spec->nnext_sections < CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections) - 1 && !pOpponent_spec->complete_race_data.finished_calcing_race_route) {
            CalcRaceRoute(pOpponent_spec);
        }
        if (pOpponent_spec->nnext_sections == 0) {
            DoNotDprintf_opponent("%s: Giving up following race path because ran out of race path", pOpponent_spec->car_spec->driver_name);
            NewObjective(pOpponent_spec, eOOT_get_near_player);
        } else {
            switch (ProcessFollowPath(pOpponent_spec, ePOC_run, 0, 0, 0)) {
            case eFPR_end_of_path:
                DoNotDprintf_opponent("%s: Giving up following race path because ran out of race path", pOpponent_spec->car_spec->driver_name);
                NewObjective(pOpponent_spec, eOOT_get_near_player);
                ObjectiveComplete(pOpponent_spec);
                break;
            case eFPR_given_up:
                ClearOpponentsProjectedRoute(pOpponent_spec);
                CalcRaceRoute(pOpponent_spec);
                ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
                break;
            default:
                /* eFPR_OK: still on the way. */
                break;
            }
        }
        break;
    default:
        break;
    }
}

void C2_HOOK_FASTCALL ProcessRunAway(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    tS16 section_no;
    br_scalar distance;
    br_vector3 intersect;
    br_vector3 direction_v;
    char str[256];

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOpponent_spec, run_away_data, 0x190);

    switch (pCommand) {
    case ePOC_start:
        DoNotDprintf_opponent("%s: ProcessRunAway() - new objective started", pOpponent_spec->car_spec->driver_name);
        pOpponent_spec->run_away_data.time_to_stop = gTime_stamp_for_this_munging + 1000 * IRandomBetween(30, 90);
        ClearOpponentsProjectedRoute(pOpponent_spec);
        section_no = FindNearestPathSection(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
        if (BrVector3Dot(&pOpponent_spec->car_spec->direction, &direction_v) < 0.0f) {
            AddToOpponentsProjectedRoute(pOpponent_spec, section_no, 0);
        } else {
            AddToOpponentsProjectedRoute(pOpponent_spec, section_no, 1);
        }
        TopUpRandomRoute(pOpponent_spec, -1);
        ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
        sprintf(str, "%s: Shit! I'm out of here...", pOpponent_spec->car_spec->driver_name);
        break;
    case ePOC_run:
        if (gTime_stamp_for_this_munging <= pOpponent_spec->run_away_data.time_to_stop) {
            if (pOpponent_spec->follow_path_data.section_no > 20000) {
                ShiftOpponentsProjectedRoute(pOpponent_spec, pOpponent_spec->follow_path_data.section_no - 20000);
                pOpponent_spec->follow_path_data.section_no = 20000;
            }
            if (pOpponent_spec->nnext_sections < CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections)) {
                TopUpRandomRoute(pOpponent_spec, CARPOCALYPSE2_ASIZE(pOpponent_spec->next_sections) - pOpponent_spec->nnext_sections);
            }
            if (ProcessFollowPath(pOpponent_spec, ePOC_run, 0, 0, 0) == eFPR_given_up) {
                ClearOpponentsProjectedRoute(pOpponent_spec);
                section_no = FindNearestPathSection(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
                if (BrVector3Dot(&pOpponent_spec->car_spec->direction, &direction_v) < 0.0f) {
                    AddToOpponentsProjectedRoute(pOpponent_spec, section_no, 0);
                } else {
                    AddToOpponentsProjectedRoute(pOpponent_spec, section_no, 1);
                }
                TopUpRandomRoute(pOpponent_spec, -1);
                ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
            }
        } else {
            ObjectiveComplete(pOpponent_spec);
        }
        break;
    default:
        break;
    }
}

void C2_HOOK_FASTCALL ProcessFrozen(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {

    switch (pCommand) {
    case ePOC_start:
        DoNotDprintf_opponent("%d ProcessFrozen() - new task started", pOpponent_spec->index);
        DoNotDprintf_opponent("%s: Rematerialising from ePOC_start in ProcessFrozen()...", pOpponent_spec->car_spec->driver_name);
        RematerialiseOpponentOnNearestSection(pOpponent_spec, 0.f);
        pOpponent_spec->car_spec->acc_force = 0.f;
        pOpponent_spec->car_spec->brake_force = 15.f * pOpponent_spec->car_spec->collision_info->M;
        break;
    case ePOC_run:
        pOpponent_spec->car_spec->brake_force = 15.f * pOpponent_spec->car_spec->collision_info->M;
        break;
    case ePOC_die:
        pOpponent_spec->car_spec->brake_force = 0.f;
        break;
    }
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004aa900_ProcessCurrentObjective.c"
#else
// FUNCTION: CARMA2_C 0x004aa900
void C2_HOOK_FASTCALL ProcessCurrentObjective(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {

    switch (pOpponent_spec->current_objective) {
    case eOOT_none:
        break;
    case eOOT_complete_race:
        ProcessCompleteRace(pOpponent_spec, pCommand);
        break;
    case eOOT_pursue_and_twat:
        ProcessPursueAndTwat(pOpponent_spec, pCommand);
        break;
    case eOOT_run_away:
        ProcessRunAway(pOpponent_spec, pCommand);
        break;
    case eOOT_get_near_player:
        ProcessGetNearPlayer(pOpponent_spec, pCommand);
        break;
    case eOOT_levitate:
        ProcessLevitate(pOpponent_spec, pCommand);
        break;
    case eOOT_knackered_and_freewheeling:
        // FIXME: is keys correct?
        memset(&pOpponent_spec->car_spec->keys, 0, sizeof(pOpponent_spec->car_spec->keys));
        pOpponent_spec->car_spec->acc_force = 0.f;
        pOpponent_spec->car_spec->brake_force = 0.f;
        pOpponent_spec->car_spec->curvature = 0.f;
        break;
    case eOOT_frozen:
        ProcessFrozen(pOpponent_spec, pCommand);
        break;
    case eOOT_wait_for_some_hapless_sod:
        ProcessWaitForSomeHaplessSod(pOpponent_spec, pCommand);
        break;
    case eOOT_return_to_start:
        ProcessReturnToStart(pOpponent_spec, pCommand);
        break;
    default:
        break;
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/opponent/004a9180_TeleportOpponentToNearestSafeLocation.c"
#else
// FUNCTION: CARMA2_C 0x004a9180
void C2_HOOK_FASTCALL TeleportOpponentToNearestSafeLocation(tOpponent_spec* pOpponent_spec) {
    tS16 section_no;
    tU8 section_direction;
    br_scalar distance;
    br_vector3 direction_v;
    br_vector3 intersect;
    int section_counter;
    int found_safe_place;
    int attempts;

    found_safe_place = 0;
    section_no = FindNearestGeneralSection(NULL, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
    if (section_no < 0) {
        return;
    }
    pOpponent_spec->last_in_view = 0;
    TurnOpponentPhysicsOff(pOpponent_spec);
    section_direction = BrVector3Dot(&pOpponent_spec->car_spec->direction, &direction_v) < 0.0f;
    ClearOpponentsProjectedRoute(pOpponent_spec);
    AddToOpponentsProjectedRoute(pOpponent_spec, section_no, section_direction);
    TopUpRandomRoute(pOpponent_spec, -1);
    section_counter = 1;
    attempts = 0;
    /* A small track can keep every node inside the view distance. Stop after
     * two laps of the route instead of searching forever. */
    while (!found_safe_place && attempts < 24) {
        if (section_counter >= pOpponent_spec->nnext_sections) {
            break;
        }
        BrVector3Copy(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &gProgram_state.AI_vehicles.path_nodes[gProgram_state.AI_vehicles.path_sections[pOpponent_spec->next_sections[section_counter].section_no].node_indices[pOpponent_spec->next_sections[section_counter].direction]].pos);
        CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck(pOpponent_spec);
        if (pOpponent_spec->player_to_oppo_d > gIn_view_distance) {
            found_safe_place = 1;
        }
        section_counter++;
        attempts++;
        if (pOpponent_spec->nnext_sections <= section_counter) {
            ShiftOpponentsProjectedRoute(pOpponent_spec, section_counter - 1);
            section_counter = 0;
            TopUpRandomRoute(pOpponent_spec, -1);
            if (pOpponent_spec->nnext_sections <= 0) {
                break;
            }
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004aad70
void C2_HOOK_CDECL NewObjective(tOpponent_spec* pOpponent_spec, tOpponent_objective_type pObjective_type, ...) {
    va_list ap;

    if (pOpponent_spec->current_objective != eOOT_none) {
        ProcessCurrentObjective(pOpponent_spec, ePOC_die);
    }
    pOpponent_spec->current_objective = pObjective_type;
    pOpponent_spec->time_this_objective_started = gTime_stamp_for_this_munging;
    pOpponent_spec->time_for_this_objective_to_finish = gTime_stamp_for_this_munging + IRandomBetween(20, 60) * 1000;
    if (pObjective_type == eOOT_pursue_and_twat) {
        pOpponent_spec->time_for_this_objective_to_finish += 90000;
    }
    switch (pObjective_type) {
    case eOOT_complete_race:
        gNum_of_opponents_completing_race += 1;
        break;
    case eOOT_pursue_and_twat:
        va_start(ap, pObjective_type);
        pOpponent_spec->pursue_car_data.pursuee = va_arg(ap, tCar_spec*);
        va_end(ap);
        gNum_of_opponents_pursuing += 1;
        break;
    case eOOT_get_near_player:
        gNum_of_opponents_getting_near += 1;
        break;
    default:
        break;
    }
    DoNotDprintf_opponent("%s: NewObjective() - type %d", pOpponent_spec->car_spec->driver_name, pObjective_type);
    ProcessCurrentObjective(pOpponent_spec, ePOC_start);
}

tS16 C2_HOOK_FASTCALL CalcNextTrailSection(const tOpponent_spec* pOpponent_spec, int pSection) {
    int section_no;
    tPursuee_trail* trail;

    trail = &pOpponent_spec->pursue_car_data.pursuee->my_trail;
    section_no = pSection - 15000;

    if (trail->number_of_nodes - 2 > section_no) {
        return pSection + 1;
    }
    return -1;
}

// FUNCTION: CARMA2_HW 0x004aea30
int C2_HOOK_FASTCALL GetOpponentsNextSection(const tOpponent_spec* pOpponent_spec, tS16 pCurrent_section) {
    if (pCurrent_section >= 20000) {
        if (pOpponent_spec->nnext_sections > pCurrent_section - 19999
                && (pOpponent_spec->cheating || gProgram_state.AI_vehicles.path_sections[pCurrent_section - 19999].type != ePST_cheat_only)) {
            return pCurrent_section + 1;
        }
        return -1;
    }
    if (pCurrent_section >= 15000) {
        int trail_section = pCurrent_section - 15000;

        if (trail_section >= pOpponent_spec->pursue_car_data.pursuee->my_trail.number_of_nodes - 2) {
            trail_section = -1;
        } else {
            trail_section += 15001;
        }
        return (tS16)trail_section;
    }
    return -1;
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004aeab0_GetOpponentsSectionStartNode.c"
#else
// FUNCTION: CARMA2_C 0x004aeab0
tU16 C2_HOOK_FASTCALL GetOpponentsSectionStartNode(const tOpponent_spec* pOpponent, tS16 pSection) {
    int section;

    if (pSection >= 20000) {
        section = pSection - 20000;
        if (pOpponent->nnext_sections > section) {
            const tRoute_section* route_section = &pOpponent->next_sections[section];

            return gProgram_state.AI_vehicles.path_sections[route_section->section_no]
                .node_indices[route_section->direction == 0];
        }
    }
    DoNotDprintf_opponent("BIG ERROR - GetOpponentsSectionStartNode() - section not found in next_section array for opponent %s", pOpponent->car_spec->driver_name);
    PDEnterDebugger("BIG ERROR - GetOpponentsSectionStartNode()");
    return 0xffff;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/opponent/004aeb90_GetOpponentsSectionStartNodePoint.c"
#else
// FUNCTION: CARMA2_C 0x004aeb90
const br_vector3* C2_HOOK_FASTCALL GetOpponentsSectionStartNodePoint(const tOpponent_spec* pOpponent_spec, tS16 pSection) {
    tS16 section_no;
    tS16 node_no;
    int node_index_index;

    if (pSection >= 20000 && pOpponent_spec->nnext_sections > pSection - 20000) {
        section_no = pOpponent_spec->next_sections[pSection - 20000].section_no;
        node_index_index = pOpponent_spec->next_sections[pSection - 20000].direction;
        node_no = gProgram_state.AI_vehicles.path_sections[section_no].node_indices[node_index_index == 0];
        return &gProgram_state.AI_vehicles.path_nodes[node_no].pos;
    }

    if (pSection >= 15000) {
        return &pOpponent_spec->pursue_car_data.pursuee->my_trail.trail_nodes[pSection - 15000];
    }
    if (pSection == 10000) {
        return &pOpponent_spec->pursue_car_data.direct_line_nodes[0].pos;
    }
    DoNotDprintf_opponent("BIG ERROR - GetOpponentsSectionStartNodePoint() - section not found in next_section array for opponent %s", pOpponent_spec->car_spec->driver_name);
    PDEnterDebugger("BIG ERROR - GetOpponentsSectionStartNodePoint()");
    return NULL;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/opponent/004aec40_GetOpponentsSectionFinishNodePoint.c"
#else
// FUNCTION: CARMA2_C 0x004aec40
const br_vector3* C2_HOOK_FASTCALL GetOpponentsSectionFinishNodePoint(const tOpponent_spec* pOpponent_spec, tS16 pSection) {
    tS16 section_no;
    tS16 node_no;
    int node_index_index;

    if (pSection >= 20000 && pOpponent_spec->nnext_sections > pSection - 20000) {
        section_no = pOpponent_spec->next_sections[pSection - 20000].section_no;
        node_index_index = pOpponent_spec->next_sections[pSection - 20000].direction;
        node_no = gProgram_state.AI_vehicles.path_sections[section_no].node_indices[node_index_index];
        return &gProgram_state.AI_vehicles.path_nodes[node_no].pos;
    } else if (pSection >= 15000) {
        return &pOpponent_spec->pursue_car_data.pursuee->my_trail.trail_nodes[(pSection + 1) - 15000];
    } else if (pSection == 10000) {
        return &pOpponent_spec->pursue_car_data.direct_line_nodes[1].pos;
    } else {
        dr_dprintf("BIG ERROR - GetOpponentsSectionFinishNodePoint() - section not found in next_section array for opponent %s",
                   pOpponent_spec->car_spec->driver_name);
        PDEnterDebugger("BIG ERROR - GetOpponentsSectionFinishNodePoint()");
        return NULL;
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004aea00
int C2_HOOK_FASTCALL GetOpponentsFirstSection(const tOpponent_spec* pOpponent_spec) {
    if (pOpponent_spec->current_objective == eOOT_pursue_and_twat) {
        if (pOpponent_spec->pursue_car_data.state == ePCS_following_trail) {
            return pOpponent_spec->follow_path_data.section_no;
        } else if (pOpponent_spec->pursue_car_data.state == ePCS_following_line_of_sight) {
            return 10000;
        }
    }
    return 20000;
}

// FUNCTION: CARMA2_HW 0x004aedf0
int C2_HOOK_FASTCALL GetOpponentsSectionMaxSpeed(tOpponent_spec* pOpponent_spec, tS16 pSection, int pTowards_finish) {
    if (pSection >= 20000 && pOpponent_spec->nnext_sections > pSection - 20000) {
        const tRoute_section* route = &pOpponent_spec->next_sections[pSection - 20000];
        return gProgram_state.AI_vehicles.path_sections[route->section_no].max_speed[(route->direction ^ pTowards_finish) == 0];
    } else if (pSection >= 15000) {
        return 255;
    } else if (pSection == 10000) {
        return pOpponent_spec->pursue_car_data.direct_line_section.max_speed[pTowards_finish];
    }
    DoNotDprintf_opponent("WARNING - GetOpponentsSectionMaxSpeed() - section not found in next_section array for opponent %s", pOpponent_spec->car_spec->driver_name);
    PDEnterDebugger("WARNING - GetOpponentsSectionMaxSpeed()");
    return 255;
}

// FUNCTION: CARMA2_HW 0x004aed50
int C2_HOOK_FASTCALL GetOpponentsSectionMinSpeed(tOpponent_spec* pOpponent_spec, tS16 pSection, int pTowards_finish) {
    if (pSection >= 20000 && pOpponent_spec->nnext_sections > pSection - 20000) {
        const tRoute_section* route = &pOpponent_spec->next_sections[pSection - 20000];
        return gProgram_state.AI_vehicles.path_sections[route->section_no].min_speed[(route->direction ^ pTowards_finish) == 0];
    } else if (pSection >= 15000) {
        return 0;
    } else if (pSection == 10000) {
        return pOpponent_spec->pursue_car_data.direct_line_section.min_speed[pTowards_finish];
    }
    DoNotDprintf_opponent("WARNING - GetOpponentsSectionMinSpeed() - section not found in next_section array for opponent %s", pOpponent_spec->car_spec->driver_name);
    PDEnterDebugger("WARNING - GetOpponentsSectionMinSpeed()");
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/game/opponent/004a7f20_RematerialiseOpponentOnThisSection.c"
#else
// FUNCTION: CARMA2_C 0x004a7f20
int C2_HOOK_FASTCALL RematerialiseOpponentOnThisSection(tOpponent_spec* pOpponent_spec, tS16 pSection_no, float pSpeed) {
    const br_vector3* start;
    const br_vector3* finish;
    br_vector3 a;
    br_vector3 p;
    br_vector3 section_v;
    br_scalar t;
    br_scalar length;

    if (pOpponent_spec->physics_me) {
        DoNotDprintf_opponent("%s: Actually, we're already materialised", pOpponent_spec->car_spec->driver_name);
        return 1;
    }

    if (pSection_no >= 20000 && pOpponent_spec->nnext_sections > pSection_no - 20000) {
        tS16 section_no = pOpponent_spec->next_sections[pSection_no - 20000].section_no;
        tU8 direction = pOpponent_spec->next_sections[pSection_no - 20000].direction;
        tS16 node_no = gProgram_state.AI_vehicles.path_sections[section_no].node_indices[direction == 0];
        start = &gProgram_state.AI_vehicles.path_nodes[node_no].pos;
    } else if (pSection_no >= 15000) {
        start = &pOpponent_spec->pursue_car_data.pursuee->my_trail.trail_nodes[pSection_no - 15000];
    } else if (pSection_no == 10000) {
        start = &pOpponent_spec->pursue_car_data.direct_line_nodes[0].pos;
    } else {
        DoNotDprintf_opponent("BIG ERROR - GetOpponentsSectionStartNodePoint() - section not found in next_section array for opponent %s", pOpponent_spec->car_spec->driver_name);
        PDEnterDebugger("BIG ERROR - GetOpponentsSectionStartNodePoint()");
        start = NULL;
    }

    finish = GetOpponentsSectionFinishNodePoint(pOpponent_spec, pSection_no);

    a.v[0] = finish->v[0] - start->v[0];
    a.v[1] = finish->v[1] - start->v[1];
    a.v[2] = finish->v[2] - start->v[2];
    length = sqrtf(a.v[0] * a.v[0] + a.v[1] * a.v[1] + a.v[2] * a.v[2]);
    if (length != gOppo_render_zero) {
        p.v[0] = pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[0] - start->v[0];
        p.v[1] = pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[1] - start->v[1];
        p.v[2] = pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[2] - start->v[2];
        t = (a.v[0] * p.v[0] + a.v[1] * p.v[1] + a.v[2] * p.v[2]) / (a.v[0] * a.v[0] + a.v[1] * a.v[1] + a.v[2] * a.v[2]);
        if (t < gOppo_render_zero) {
            pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[0] = start->v[0];
            pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[1] = start->v[1];
            pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[2] = start->v[2];
        } else if (t > 1.f) {
            pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[0] = finish->v[0];
            pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[1] = finish->v[1];
            pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[2] = finish->v[2];
        } else {
            pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[0] = start->v[0] + a.v[0] * t;
            pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[1] = start->v[1] + a.v[1] * t;
            pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[2] = start->v[2] + a.v[2] * t;
        }
section_v.v[0] = finish->v[0] - start->v[0];
            section_v.v[1] = finish->v[1] - start->v[1];
            section_v.v[2] = finish->v[2] - start->v[2];
            PointActorAlongThisBloodyVector(pOpponent_spec->car_spec->car_master_actor, &section_v);
        }
        return RematerialiseOpponent(pOpponent_spec, pSpeed);

}
#endif

// FUNCTION: CARMA2_HW 0x004aece0
float C2_HOOK_FASTCALL GetOpponentsSectionWidth(const tOpponent_spec* pOpponent_spec, tS16 pSection) {
    if (pSection >= 20000) {
        int sections = pOpponent_spec->nnext_sections;
        int s = pSection - 20000;
        if (sections > s) {
            tS16 idx = pOpponent_spec->next_sections[pSection - 20000].section_no;
            return gProgram_state.AI_vehicles.path_sections[idx].width;
        }
    }
    if (pSection >= 15000) {
        return gOppo_pursuit_velocity_scale;
    }
    if (pSection == 10000) {
        return pOpponent_spec->pursue_car_data.direct_line_section.width;
    }
    return gProgram_state.AI_vehicles.path_sections[(tS32)pSection].width;
}
// DoNotDprintf

// ProcessCurrentObjective

// ReallocExtraPathNodes

// ReallocExtraPathSections

// PointVisibleFromHere

// WeightedFindNearestNodeAndSection

// FindNearestGeneralSection

// FindNearestPathSection

// DeadStopCar

// TurnOpponentPhysicsOn

// TurnOpponentPhysicsOff

// ApplyOppoRenderage2

// NewObjective

// CalcRaceRoute

// TopUpRandomRoute

// FUNCTION: CARMA2_HW 0x004ac180
int C2_HOOK_FASTCALL SearchForSection(tRoute_section* pTemp_store, tRoute_section* pPerm_store, int* pNum_of_perm_store_sections, tS16 pTarget_section, int pDepth, br_scalar pDistance_so_far, tOpponent_spec* pOpponent_spec) {
    char depth_indent[32];
    const tPath_node* path_node;
    tS16 node;
    tS16 next_node;
    tS16 section;
    tS16 i;
    int direction;
    br_scalar length;

    C2_HOOK_BUG_ON(sizeof(tRoute_section) != 4);

    DoNotDprintf_opponent("%sSearchForSection() - START: depth %d", depth_indent, pDepth);
    gSFS_cycles_this_time++;
    if (pDepth == 1) {
        DoNotDprintf_opponent("%sSearchForSection() - First time called", depth_indent);
        memset(gBit_per_node, 0, (gProgram_state.AI_vehicles.number_of_path_nodes + 7) / 8);
        gSFS_shortest_dist = FLT_MAX;
        gSFS_routes_found = 0;
        *pNum_of_perm_store_sections = 0;
    }
    if (pDepth >= 10) {
        DoNotDprintf_opponent("%sSearchForSection() - *** Reached max depth ***", depth_indent);
        return 0;
    }
    node = (tS16)gProgram_state.AI_vehicles.path_sections[pTemp_store[pDepth - 1].section_no].node_indices[pTemp_store[pDepth - 1].direction];
    path_node = &gProgram_state.AI_vehicles.path_nodes[node];
    gBit_per_node[node / 8] |= 1 << (node % 8);
    DoNotDprintf_opponent("%sSearchForSection() - node #%d has %d sections", depth_indent, node, path_node->number_of_sections);
    for (i = 0; i < path_node->number_of_sections; i++) {
        section = (tS16)path_node->sections[i];
        direction = node != (tS16)gProgram_state.AI_vehicles.path_sections[section].node_indices[1];
        DoNotDprintf_opponent("%sSearchForSection() - node's section #%d is #%d", depth_indent, i, section);
        next_node = (tS16)gProgram_state.AI_vehicles.path_sections[section].node_indices[direction];
        if (gBit_per_node[next_node / 8] & (1 << (next_node % 8))) {
            DoNotDprintf_opponent("%sSearchForSection() - *** node #%d already visited ***", depth_indent, next_node);
            continue;
        }
        if (gProgram_state.AI_vehicles.path_sections[section].one_way && node == (tS16)gProgram_state.AI_vehicles.path_sections[section].node_indices[1]) {
            DoNotDprintf_opponent("%sSearchForSection() - *** no entry ***", depth_indent);
            continue;
        }
        if (!pOpponent_spec->cheating && gProgram_state.AI_vehicles.path_sections[section].type == ePST_cheat_only) {
            continue;
        }
        DoNotDprintf_opponent("%sSearchForSection() - adding section #%d to list", depth_indent, section);
        pTemp_store[pDepth].section_no = section;
        pTemp_store[pDepth].direction = direction;
        length = gProgram_state.AI_vehicles.path_sections[section].length + pDistance_so_far;
        if (section == pTarget_section && length < gSFS_shortest_dist) {
            gSFS_shortest_dist = length;
            *pNum_of_perm_store_sections = pDepth + 1;
            memcpy(pPerm_store, pTemp_store, (pDepth + 1) * sizeof(tRoute_section));
            gSFS_routes_found_copy = gSFS_routes_found + 1;
            gSFS_routes_found++;
            if (gSFS_routes_found >= 2) {
                DoNotDprintf_opponent("%sSearchForSection() - Found final target", depth_indent);
                return 1;
            }
            DoNotDprintf_opponent("%sSearchForSection() - Found a target", depth_indent);
            DoNotDprintf_opponent("%sSearchForSection() - Returning to depth %d", depth_indent, pDepth - 1);
            gBit_per_node[node / 8] &= ~(1 << (node % 8));
            return 0;
        }
        if (pDepth < 9 && SearchForSection(pTemp_store, pPerm_store, pNum_of_perm_store_sections, pTarget_section, pDepth + 1, length, pOpponent_spec)) {
            return 1;
        }
    }
    gBit_per_node[node / 8] &= ~(1 << (node % 8));
    DoNotDprintf_opponent("%sSearchForSection() - Returning to depth %d", depth_indent, pDepth - 1);
    return 0;
}

// UpdatePlayersSection

// AllowForDecel

// ShiftOpponentsProjectedRoute

#ifdef C2_USE_ASM
#include "asm/game/opponent/004ac9e0_NewCalcGetNearPlayerRoute.c"
#else
// FUNCTION: CARMA2_C 0x004ac9e0
void C2_HOOK_FASTCALL NewCalcGetNearPlayerRoute(tOpponent_spec* pOpponent_spec, tCar_spec* pPursuee, int pForce) {
    br_vector3 direction;
    br_vector3 intersect;
    br_vector3 player_direction;
    br_vector3 player_intersect;
    br_scalar distance;
    tRoute_section route[10];
    tRoute_section best[10];
    int best_count;
    int i;
    int index;
    int count;
    int failed = 0;
    tS16 section;
    tS16 node;
    tU32 now;
    double x;
    double y;
    double z;
    double stopping;
    double length;
    const br_vector3* point;
    const br_matrix34* transform;
    int add;

    if (pOpponent_spec->nnext_sections >= 12) {
        return;
    }
    now = gTime_stamp_for_this_munging;
    if (pPursuee->field_0x155c < 0 || now > pPursuee->field_0x1540) {
        add = IRandomBetween(-100, 100);
        pPursuee->field_0x1540 = gTime_stamp_for_this_munging + (tU32)add + 1000u;
        pPursuee->field_0x155c = FindNearestGeneralSection(NULL, &pPursuee->car_master_actor->t.t.translate.t, &player_direction, &player_intersect, &distance);
    }
    if (pPursuee->field_0x155c < 0) {
        PDEnterDebugger("No path section near player. THIS CAN'T HAPPEN!");
        return;
    }
    if (pOpponent_spec->nnext_sections == 0) {
        pForce = 1;
    }
    if (pForce || pPursuee->field_0x155c != pOpponent_spec->players_section_when_last_calced_full_path) {
        section = FindNearestGeneralSection(NULL, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction, &intersect, &distance);
        if (section < 0) {
#ifndef CARPOCALYPSE2_MATCHING
            /* port: the nearest-section search only fails when the car position is not finite; log the car's
             * physics state to find what blew it up. */
            {
                const tPhysics_object* ci = pOpponent_spec->car_spec->collision_info;
                const br_vector3* p = &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t;

                dr_dprintf("NO-SECTION %s pos=(%g %g %g) v=(%g %g %g) omega=(%g %g %g) M=%g",
                    pOpponent_spec->car_spec->driver_name, p->v[0], p->v[1], p->v[2],
                    ci->v.v[0], ci->v.v[1], ci->v.v[2], ci->omega.v[0], ci->omega.v[1], ci->omega.v[2], ci->M);
            }
#endif
            PDEnterDebugger("No path section near us. THIS CAN'T HAPPEN!");
            return;
        }
        index = -1;
        for (i = 0; i < pOpponent_spec->nnext_sections; i++) {
            /* The original writes before testing section against zero. */
            pOpponent_spec->next_sections[i].section_no = section;
            if (section != 0) {
                index = i;
                break;
            }
        }
        if (index >= 0) {
            const br_vector3* velocity = &pOpponent_spec->car_spec->collision_info->v;

            length = OpponentAdd(OpponentAdd(OpponentMultiply(velocity->v[0], velocity->v[0]), OpponentMultiply(velocity->v[1], velocity->v[1])), OpponentMultiply(velocity->v[2], velocity->v[2]));
            stopping = OpponentMultiply(OpponentMultiply(OpponentSubtract(100.f, length), -0.0625f), 0.14492753623188406);
            if (stopping > 0.f) {
                /* This first lookup uses the route ordinal, not section_no. */
                node = (tS16)gProgram_state.AI_vehicles.path_sections[index].node_indices[pOpponent_spec->next_sections[index].direction];
                point = &gProgram_state.AI_vehicles.path_nodes[node].pos;
                x = OpponentFloatDifference(&point->v[0], &intersect.v[0]);
                y = OpponentFloatDifference(&point->v[1], &intersect.v[1]);
                z = OpponentFloatDifference(&point->v[2], &intersect.v[2]);
                length = OpponentSqrt(OpponentHybridLengthSquared(x, y, z));
                while (index < pOpponent_spec->nnext_sections - 1 && (length < stopping || length != length || stopping != stopping)) {
                    stopping = OpponentSubtract(stopping, length);
                    index++;
                    length = (double)gProgram_state.AI_vehicles.path_sections[pOpponent_spec->next_sections[index].section_no].length;
                }
            }
            ShiftOpponentsProjectedRoute(pOpponent_spec, index);
        } else {
            pOpponent_spec->nnext_sections = 0;
            transform = &pOpponent_spec->car_spec->car_master_actor->t.t.mat;
            x = OpponentFloatDifference(&intersect.v[0], &transform->m[3][0]);
            y = OpponentFloatDifference(&intersect.v[1], &transform->m[3][1]);
            z = OpponentFloatDifference(&intersect.v[2], &transform->m[3][2]);
            length = OpponentAdd(OpponentAdd(OpponentMultiply(z, transform->m[2][2]), OpponentMultiply(x, transform->m[2][0])), OpponentMultiply(y, transform->m[2][1]));
            AddToOpponentsProjectedRoute(pOpponent_spec, section, length >= 0.f);
        }
    }
    while (pOpponent_spec->nnext_sections < 12 && !failed) {
        route[0].section_no = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no;
        route[0].direction = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].direction;
        gSFS_cycles_this_time = 0;
        gSFS_count = (int)((unsigned int)gSFS_count + 1u);
        SearchForSection(route, best, &best_count, pPursuee->field_0x155c, 1, 0.f, pOpponent_spec);
        gSFS_total_cycles = (int)((unsigned int)gSFS_total_cycles + (unsigned int)gSFS_cycles_this_time);
        if (gSFS_cycles_this_time > gSFS_max_cycles) {
            gSFS_max_cycles = gSFS_cycles_this_time;
        }
        if (best_count > 1) {
            count = best_count - 1;
            if (count >= 12 - pOpponent_spec->nnext_sections) {
                count = 12 - pOpponent_spec->nnext_sections;
            }
            memcpy(&pOpponent_spec->next_sections[pOpponent_spec->nnext_sections], &best[1], (size_t)count * sizeof(tRoute_section));
            pOpponent_spec->nnext_sections += count;
            if (pOpponent_spec->next_sections[pOpponent_spec->nnext_sections].section_no == pPursuee->field_0x155c) {
                add = gOpponents[pOpponent_spec->index].strength_rating >= 5 ? 1 : IRandomBetween(1, 2);
                TopUpRandomRoute(pOpponent_spec, add);
            }
        } else {
            failed = 1;
            if (pOpponent_spec->nnext_sections < 12) {
                TopUpRandomRoute(pOpponent_spec, gOpponents[pOpponent_spec->index].strength_rating >= 5 ? 2 : 4);
            }
        }
    }
    pOpponent_spec->players_section_when_last_calced_full_path = pPursuee->field_0x155c;
}
#endif

// CalcReturnToStartPointRoute

// ClearOpponentsProjectedRoute

// AddToOpponentsProjectedRoute

// StunTheBugger

// UnStunTheBugger

// ProcessCompleteRace

// StartRecordingTrail

// RecordNextTrailNode

// FindNearestTrailSection

// CalcNextTrailSection

// ProcessPursueAndTwat

// ProcessRunAway

// ProcessWaitForSomeHaplessSod

// ProcessReturnToStart

// ProcessLevitate

// ProcessGetNearPlayer

// ProcessFrozen

// HeadOnWithPlayerPossible

// AlreadyPursuingCar

// LastTwatteeAPlayer

// LastTwatterAPlayer

// ObjectiveComplete

// TeleportOpponentToNearestSafeLocation

// ChooseNewObjective

// ProcessThisOpponent

// IsNetCarActive

// NoteCarsCurrentlyUsed

// AddIfNotInList

// RemoveAnythingStillInList

// RebuildActiveCarList

// FUNCTION: CARMA2_HW 0x004a7a60
void C2_HOOK_FASTCALL ForceRebuildActiveCarList(void) {
    gActive_car_list_rebuild_required = 1;
    if (gProgram_state.racing) {
        RebuildActiveCarList();
    }
}

// OpponentRepairNecessary

// PossiblyRepairOpponent

// DisplayOpponentRecoveringHeadup

// StartToCheat

// OiStopCheating

// TeleportCopToStart

// FUNCTION: CARMA2_HW 0x004ada90
void C2_HOOK_FASTCALL CalcDistanceFromHome(tOpponent_spec* pOpponent_spec) {
    br_vector3 wank;

    BrVector3Sub(&wank, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &pOpponent_spec->start_pos);
    pOpponent_spec->distance_from_home = BrVector3Length(&wank);
}

// MassageOpponentPosition

// RematerialiseOpponentOnThisSection

// RematerialiseOpponentOnNearestSection

// RematerialiseOpponent

// CalcPlayerConspicuousness

// CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck

// NumberOfOpponentsStillRunning

// ResetPredominantJobbies

// LoadCopCars

// LoadInOppoPaths

// DisposeOpponentPaths

// MungeOpponents

// InitOpponents

// DisposeOpponents

// WakeUpOpponentsToTheFactThatTheStartHasBeenJumped

// FUNCTION: CARMA2_HW 0x004ae790
int C2_HOOK_FASTCALL GetCarCount(tVehicle_type pCategory) {
    switch (pCategory) {
    case eVehicle_self:
        return 1;
    case eVehicle_opponent:
        return gProgram_state.AI_vehicles.number_of_opponents;
    case eVehicle_net_player:
        if (gNet_mode != eNet_mode_none) {
            return gNumber_of_net_players - 1;
        } else {
            return 0;
        }
    case eVehicle_rozzer:
        return gNumber_of_cops_before_faffage;
    case eVehicle_drone:
        return 0;
    case eVehicle_not_really:
        return gNum_active_non_cars;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004ae7e0
tCar_spec* C2_HOOK_FASTCALL GetCarSpec(tVehicle_type pCategory, int pIndex) {
#ifndef CARPOCALYPSE2_MATCHING
    switch (pCategory) {
    case eVehicle_self:
        return &gProgram_state.current_car;
    case eVehicle_net_player:
        if (pIndex < gThis_net_player_index) {
            return gNet_players[pIndex].car;
        } else {
            return gNet_players[pIndex + 1].car;
        }
    case eVehicle_opponent:
        return gProgram_state.AI_vehicles.opponents[pIndex].car_spec;
    case eVehicle_rozzer:
        return gProgram_state.AI_vehicles.cops[pIndex].car_spec;
    case eVehicle_drone:
        PDEnterDebugger("OPPONENT.C: GetCarSpec() can't return drone car_specs");
        return NULL;
    case eVehicle_not_really:
        return (tCar_spec*)gActive_non_car_list[pIndex];
    default:
        return NULL;
    }
#else
    switch (pCategory) {
    case eVehicle_self:
        return &gProgram_state.current_car;
    case eVehicle_net_player:
        if (pIndex < gThis_net_player_index) {
            return gNet_players[pIndex].car;
        } else {
            return gNet_players[pIndex + 1].car;
        }
    case eVehicle_opponent:
        return gProgram_state.AI_vehicles.opponents[pIndex].car_spec;
    case eVehicle_rozzer:
        return gProgram_state.AI_vehicles.cops[pIndex].car_spec;
    case eVehicle_drone:
        PDEnterDebugger("OPPONENT.C: GetCarSpec() can't return drone car_specs");
        return NULL;
    case eVehicle_not_really:
        return (tCar_spec*)gActive_non_car_list[pIndex];
    default:
        return NULL;
    }
#endif
}

// GetDriverName

// GetOpponentSpecFromCarSpec

// GetCarSpecFromGlobalOppoIndex

// GetOpponentsRealSection

// GetOpponentsFirstSection

// GetOpponentsNextSection

// GetOpponentsSectionStartNodePoint

// GetOpponentsSectionFinishNodePoint

// GetOpponentsSectionWidth

// GetOpponentsSectionMinSpeed

// GetOpponentsSectionMaxSpeed

// FUNCTION: CARMA2_HW 0x004aee90
void C2_HOOK_FASTCALL InitOpponentPsyche(int pOpponent_index) {
    gOpponents[pOpponent_index].psyche.grudge_against_player = 0;
}

// ClearTwattageOccurrenceVariables

// FUNCTION: CARMA2_HW 0x004aeeb0
void C2_HOOK_FASTCALL TwoCarsHitEachOther(tCar_spec* pA_car, tCar_spec* pAnother_car) {
    if (pA_car != NULL && pA_car->driver == eDriver_local_human) {
        pAnother_car->field_0x1548 = gTime_stamp_for_this_munging;
    }
    if (pAnother_car != NULL && pAnother_car->driver == eDriver_local_human) {
        pA_car->field_0x1548 = gTime_stamp_for_this_munging;
    }
}

// FUNCTION: CARMA2_HW 0x004ae750
void C2_HOOK_FASTCALL ReportMurderToPoliceDepartment(tCar_spec* pCar_spec) {
    int i;

    if (pCar_spec == &gProgram_state.current_car) {
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
            gProgram_state.AI_vehicles.cops[i].murder_reported = 1;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004a95f0
void C2_HOOK_FASTCALL SetChallengerIndexIf(int pIndex, int pSet) {
    if (pSet) {
        gChallenger_index__opponent = pIndex;
    }
}

// RecordOpponentTwattageOccurrence

// GetOpponentMood

// FUNCTION: CARMA2_HW 0x004af490
void C2_HOOK_FASTCALL FUN_004af490(void) {
    // empty
}
