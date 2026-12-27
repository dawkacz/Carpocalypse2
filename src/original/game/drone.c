#include "drone.h"

#include "compress.h"

#include "car.h"

#include "displays.h"

#include "errors.h"
#include "finteray.h"
#include "globvars.h"
#include "globvrpb.h"
#include "loading.h"
#include "opponent.h"
#include "pedestrn.h"
#include "physics.h"
#include "piping.h"
#include "platform.h"
#include "utility.h"
#include "world.h"

#include <brender/brender.h>

#include <stdio.h>
#include <math.h>
#include "c2_string.h"

#include "carpocalypse2_macros.h"

#include <stdarg.h>
#include "drone.h"

extern const br_scalar gFLOAT_00589318;
extern const br_scalar gFLOAT_0058931c;
extern const br_scalar gFLOAT_00589320;

// GLOBAL: CARMA2_HW 0x006820d0
int gCount_drones;

// GLOBAL: CARMA2_HW 0x00682178
tDrone_form gDrone_forms[64];

// GLOBAL: CARMA2_HW 0x0068450c
int gCount_drone_forms;

// GLOBAL: CARMA2_HW 0x00594738
tDrone_state_function* gDrone_state_functions[6] = {
    NULL,
    DroneStateFuncReset,
    DroneStateFuncControlledMovement,
    DroneStateFuncPhysicsActive,
    DroneStateFuncStationaryPassive,
    NULL,
};

// GLOBAL: CARMA2_HW 0x006820b8
int gDrones_unmodified;

// GLOBAL: CARMA2_HW 0x00684500
int gCount_rendered_drones;

// GLOBAL: CARMA2_HW 0x006844f8
int gCurrent_selected_drone;

// GLOBAL: CARMA2_HW 0x006820d4
int gINT_006820d4;

// GLOBAL: CARMA2_HW 0x006844fc
int gINT_006844fc;

// GLOBAL: CARMA2_HW 0x00681fb0
int gINT_00681fb0;

// GLOBAL: CARMA2_HW 0x00684504
tDrone_spec* gDrone_specs;

// GLOBAL: CARMA2_HW 0x0068452c
int gShow_drone_paths;

// GLOBAL: CARMA2_HW 0x00681fb4
int gCount_active_drones;

// GLOBAL: CARMA2_HW 0x00684514
int gFrame;

// GLOBAL: CARMA2_HW 0x00684508
tDrone_path_node* gDrone_path_nodes;

// GLOBAL: CARMA2_HW 0x00684510
int gCount_drone_path_nodes;

// GLOBAL: CARMA2_HW 0x006820c0
br_vector3 gRender_bounds_centre;

// GLOBAL: CARMA2_HW 0x00594760
tDrone_form_within_rendering_distance_cbfn* gDrone_form_within_rendering_distance_functions[4] = {
    DroneCarWithinRenderingDistance,
    DronePlaneWithinRenderingDistance,
    DroneTrainWithinRenderingDistance,
    DronePlaneWithinRenderingDistance,
};

// GLOBAL: CARMA2_HW 0x00594750
tDrone_form_within_processing_distance_cbfn* gDrone_form_within_processing_distance_functions[4] = {
    DroneCarWithinProcessingDistance,
    DronePlaneWithinProcessingDistance,
    DroneTrainWithinProcessingDistance,
    DronePlaneWithinProcessingDistance,
};

// GLOBAL: CARMA2_HW 0x005947c0
br_vector3 gDefault_drone_direction = {{ 0.f, 0.f, -1.f }};

// GLOBAL: CARMA2_HW 0x00684520
br_model* gElasticatey_drone_path_model;

// GLOBAL: CARMA2_HW 0x00684528
br_actor* gDrone_path_model_actor;

// GLOBAL: CARMA2_HW 0x00684530
int gDrone_paths_elasticating;

// GLOBAL: CARMA2_HW 0x005947b0
int gSelected_drone_path_node_index = -1;

// GLOBAL: CARMA2_HW 0x005947b4
int gSelected_edit_drone_path = -1;

// GLOBAL: CARMA2_HW 0x006820cc
tU32 gNext_drone_edit_path_munge;

// GLOBAL: CARMA2_HW 0x006820d8
tDrone_crush_data gDrone_crush_data;

// GLOBAL: CARMA2_HW 0x005947b8
int gSelected_drone_path_index = -1;

// GLOBAL: CARMA2_HW 0x005947bc
int gSelected_drone_form_index = -1;

// GLOBAL: CARMA2_HW 0x00589dd4
const float gDrone_select_max_distance_squared = 2.0f;

// GLOBAL: CARMA2_HW 0x00684378
char gDrone_selection_buffer[256];

// GLOBAL: CARMA2_HW 0x00684534
int gDrone_path_output_ready;

// GLOBAL: CARMA2_HW 0x00684538
int gStatic_drone_path_model_vertex_capacity;

// GLOBAL: CARMA2_HW 0x0068453c
int gStatic_drone_path_model_face_capacity;

// GLOBAL: CARMA2_HW 0x00681fb8
tPath_name gDrone_path_output_name;

// GLOBAL: CARMA2_HW 0x00684518
int gTraffic_disabled;

// GLOBAL: CARMA2_HW 0x0068451c
br_model* gStatic_drone_path_model;

// GLOBAL: CARMA2_HW 0x00589dc4
float gDrone_render_zero = 0.0f;

// GLOBAL: CARMA2_HW 0x00684524
br_actor* gStatic_drone_path_model_actor;

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL IRandomBetween(int pA, int pB);
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern tCollision_shape_box* C2_HOOK_FASTCALL AllocateBoxCollisionShape(int pType);
extern br_actor* C2_HOOK_CDECL BrActorAdd();
extern br_actor* C2_HOOK_CDECL BrActorAllocate();
extern br_bounds* C2_HOOK_CDECL BrActorToBounds();
extern void C2_HOOK_CDECL BrMatrix34ApplyV();
extern void C2_HOOK_CDECL BrMatrix34Copy();
extern void C2_HOOK_CDECL BrMatrix34LPInverse();
extern void C2_HOOK_CDECL BrMatrix34PreRotateX();
extern void C2_HOOK_CDECL BrMatrix34PreRotateY();
extern void C2_HOOK_CDECL BrMatrix34PreRotateZ();
extern void C2_HOOK_CDECL BrMatrix34Rotate();
extern void* C2_HOOK_CDECL BrMemAllocate();
extern br_model* C2_HOOK_CDECL BrModelAdd();
extern br_model* C2_HOOK_CDECL BrModelAllocate();
extern void C2_HOOK_CDECL BrModelUpdate();
extern void C2_HOOK_CDECL BrVector3SetFloat();
extern void C2_HOOK_FASTCALL BuildDronePathNodeMesh(br_model* pModel, int pVert_index, int pFace_index, const br_vector3* pPosition, br_material* pMaterial1, br_material* pMaterial2, br_material* pMaterial3);
extern void C2_HOOK_FASTCALL CalcRenderBoundsCentre(void);
extern tU16 C2_HOOK_FASTCALL DRScalarToU16(float pValue, float pMin, float pMax);
extern FILE* C2_HOOK_FASTCALL DRfopen(const char* pFilename, const char* pMode);
extern void C2_HOOK_FASTCALL FUN_00452f40(br_model* pModel, int pFace_count, int pVertex_count);
extern void C2_HOOK_FASTCALL FillInShape(tPhysics_shape* pShape);
extern char * C2_HOOK_FASTCALL GetALineAndDontArgue(FILE* pF, char* pS);
extern void C2_HOOK_FASTCALL GetAString(FILE* pF, char* pString);
extern int C2_HOOK_FASTCALL GetAnInt(FILE* pF);
extern void C2_HOOK_FASTCALL GetNScalars(FILE* pF, int n, br_scalar* pS);
extern void C2_HOOK_FASTCALL GetNewBoundingBox(br_bounds* b2, br_bounds* b1, br_matrix34* m);
extern int C2_HOOK_FASTCALL InitialiseEditModelsEtc(void);
extern void C2_HOOK_FASTCALL LoadDroneActorsModels(tDrone_spec* pDrone);
extern int C2_HOOK_FASTCALL NewTextHeadupSlot(int pSlot_index, int pFlash_rate, int pLifetime, int pFont_index, const char* pText);
extern void C2_HOOK_FASTCALL PDEnterDebugger(const char* pStr);
extern void C2_NORETURN C2_HOOK_FASTCALL PDFatalError(const char* pThe_str);
extern int C2_HOOK_FASTCALL PFfclose(FILE* pFile);
extern int C2_HOOK_FASTCALL PHILAddObject(tPhysics_object* pObject);
extern int C2_HOOK_FASTCALL PHILRemoveObject(tPhysics_object* pObject);
extern int C2_HOOK_CDECL PHILSetObjectProperty();
extern void C2_HOOK_FASTCALL PathCat(char* pDestn_str, const char* pStr_1, const char* pStr_2);
extern void C2_HOOK_FASTCALL PipeDroneMatrix(tDrone_spec* pDrone);
extern void C2_HOOK_FASTCALL PipeSingleDroneRender(tDrone_spec* pDrone_spec, int pRender);
extern void C2_HOOK_FASTCALL PipeSingleDroneStraightPos(tDrone_spec* pDrone, tDrone_path_node_section* pParam1, tU16 pParam2, tU16 pParam3);
extern void C2_HOOK_FASTCALL PointActorAlongThisBloodyVector(br_actor* pThe_actor, br_vector3* pThe_vector);
extern void C2_HOOK_FASTCALL PreprocessDronePaths(void);
extern void C2_HOOK_FASTCALL PutOpponentsInNeutral(void);
extern void C2_HOOK_FASTCALL SelectNearestDrone(void);
extern void C2_HOOK_FASTCALL StartRenderingThisDrone(tDrone_spec* pDrone);
extern void C2_HOOK_FASTCALL StopProcessingThisDrone(tDrone_spec* pDrone, int pForce);
extern void C2_HOOK_FASTCALL StopRenderingThisDrone(tDrone_spec* pDrone_spec);
extern void C2_HOOK_FASTCALL UpdateCollisionObject(tPhysics_object* pCollision_info);
extern void C2_HOOK_FASTCALL Uppercaseificate(char* dest, const char* src);
extern void C2_HOOK_FASTCALL WriteOutDronePaths(void);
extern void __cdecl _CIacos();
extern void __cdecl _ftol();
extern void C2_HOOK_CDECL dr_dprintf();
extern tPath_name gApplication_path;
extern br_matrix34 gCamera_to_world;
extern char gDOUBLE_00589d80[];
extern tBrender_storage gDroneStorage;
extern float gDrone_delta_time;
extern int gFace_num__car;
extern int gFirst_drone_processing;
extern tU32 gFrame_period;
extern tPhysics_object* gList_collision_infos;
extern br_material* gMat_dk_grn;
extern br_material* gMat_dk_turq;
extern br_material* gMat_dk_yel;
extern br_material* gMat_lt_grn;
extern br_material* gMat_lt_turq;
extern br_material* gMat_lt_yel;
extern br_material* gMat_md_grn;
extern br_material* gMat_md_yel;
extern tNet_mode gNet_mode;
extern br_actor* gNon_track_actor;
extern int gPed_676914;
extern char gPed_flags_0058f2e4[];
extern tProgram_state gProgram_state;
extern tU32 gTime_stamp_for_this_munging;
extern float gTrack_drone_min_y;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL PipeSingleDroneCornerPos(tDrone_spec* pDrone, tU16 pField_0x48, tU16 pField_0x74, tU16 pField_0x70, tCompressed_matrix34* pMatrix);
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_00589e84[];
extern char gData_00594f68[];
extern char gData_00595010[];
extern char gData_005950b0[];
extern char gData_005950f4[];
extern char gData_00595114[];
extern char gData_00595354[];
extern char gData_005953fc[];
extern char gData_00595418[];
extern char gData_00595458[];
extern char gData_00595474[];
extern char gData_0059547c[];
extern char gData_005954cc[];
extern char gData_005954d4[];
extern char gData_00595530[];
extern char gData_0059561c[];
extern char gData_005956fc[];
extern char gDouble_00589de8[];
extern char gDouble_00589df0[];
extern char gDouble_00589df8[];
extern char gDouble_00589e00[];
extern char gDouble_00589e08[];
extern char gDouble_00589e10[];
extern char gDouble_00589e30[];
extern char gDouble_00589e38[];
extern char gDouble_00589e40[];
extern char gDouble_00589e50[];
extern char gDouble_00589e68[];
extern char gDouble_00589e78[];
extern char gFloat_00589dc0[];
extern char gFloat_00589dc8[];
extern char gFloat_00589dcc[];
extern char gFloat_00589dd0[];
extern char gFloat_00589de4[];
extern char gFloat_00589e18[];
extern char gFloat_00589e1c[];
extern char gFloat_00589e20[];
extern char gFloat_00589e24[];
extern char gFloat_00589e28[];
extern char gFloat_00589e2c[];
extern char gFloat_00589e48[];
extern char gFloat_00589e4c[];
extern char gFloat_00589e60[];
extern char gFloat_00589e64[];
extern char gFloat_00589e70[];
extern char gFloat_00589e74[];
extern char gFloat_00589e80[];
extern char gFloat_00589e88[];
extern char gFloat_00594840[];
extern char gFloat_005948dc[];
extern char gFloat_00594934[];
extern char gFloat_00594950[];
extern char gFloat_0059496c[];
extern char gFloat_005949a0[];
extern char gFloat_005949c8[];
extern char gFloat_005949f4[];
extern char gFloat_00594a08[];
extern char gFloat_00594a30[];
extern char gFloat_00594a58[];
extern char gFloat_00594a80[];
extern char gFloat_00594aa8[];
extern char gFloat_00594ad0[];
extern char gFloat_00594b14[];
extern char gFloat_00594b3c[];
extern char gFloat_00594b6c[];
extern char gFloat_00594b94[];
extern char gFloat_00594bbc[];
extern char gFloat_00594bec[];
extern char gFloat_00594c14[];
extern char gFloat_00594c40[];
extern char gFloat_00594c58[];
extern char gFloat_00594cac[];
extern char gFloat_00594ce4[];
extern char gFloat_00594dc8[];
extern char gFloat_00594fb4[];
extern char gFloat_00594fd8[];
extern char gFloat_00594fec[];
extern char gFloat_00595030[];
extern char gFloat_0059505c[];
extern char gFloat_00595090[];
extern char gFloat_005950dc[];
extern char gFloat_00595140[];
extern char gFloat_0059517c[];
extern char gFloat_005951c4[];
extern char gFloat_005952ac[];
extern char gFloat_005952c4[];
extern char gFloat_005952d8[];
extern char gFloat_005952f4[];
extern char gFloat_00595324[];
extern char gFloat_00595380[];
extern char gFloat_00595394[];
extern char gFloat_00595430[];
extern char gFloat_00595460[];
extern char gFloat_00595484[];
extern char gFloat_00595498[];
extern char gFloat_005954a4[];
extern char gFloat_005954b8[];
extern char gFloat_005954e8[];
extern char gFloat_00595500[];
extern char gFloat_00595514[];
extern char gFloat_00595544[];
extern char gFloat_00595574[];
extern char gFloat_00595590[];
extern char gFloat_005955a4[];
extern char gFloat_005955c4[];
extern char gFloat_005955e0[];
extern char gFloat_00595604[];
extern char gFloat_0059563c[];
extern char gFloat_00595654[];
extern char gFloat_0059566c[];
extern char gFloat_00595688[];
extern char gFloat_005956a8[];
extern char gFloat_0059571c[];
extern char gFloat_00595740[];
extern char gFloat_00595774[];
extern char gFloat_005957c8[];
extern char gFloat_00595834[];
extern char gFloat_00595874[];
extern char gFloat_005958bc[];
extern char gFloat_00595904[];
extern char gFloat_0059592c[];
extern char gFloat_00595950[];
extern char gFloat_0059599c[];
extern char gFloat_005959e4[];
extern char gFloat_00595a04[];
extern char gFloat_00595a60[];
extern char gFloat_00595af4[];
extern char gFloat_00595b40[];
extern char gFloat_00595b90[];
extern char gFloat_00595bbc[];
extern char gFloat_00595bd4[];
extern char gFloat_00595bec[];
extern char gString_00594998[];
extern char gString_00594dc0[];
extern char gString_00594fa8[];
extern char gString_005953c0[];
extern char gString_005954d8[];
extern char gString_005956bc[];
extern char gString_005956cc[];
extern char gString_005956d8[];
extern char gString_005956e8[];
extern char gString_005956f4[];
extern char gString_00595700[];
extern char gString_0059570c[];
extern char gString_00595730[];
extern char gString_00595bb4[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_00589e84[];
extern char gMatchData_00594f68[];
extern char gMatchData_00595010[];
extern char gMatchData_005950b0[];
extern char gMatchData_005950f4[];
extern char gMatchData_00595114[];
extern char gMatchData_00595354[];
extern char gMatchData_005953fc[];
extern char gMatchData_00595418[];
extern char gMatchData_00595458[];
extern char gMatchData_00595474[];
extern char gMatchData_0059547c[];
extern char gMatchData_005954cc[];
extern char gMatchData_005954d4[];
extern char gMatchData_00595530[];
extern char gMatchData_0059561c[];
extern char gMatchData_005956fc[];
extern char gMatchDouble_00589de8[];
extern char gMatchDouble_00589df0[];
extern char gMatchDouble_00589df8[];
extern char gMatchDouble_00589e00[];
extern char gMatchDouble_00589e08[];
extern char gMatchDouble_00589e10[];
extern char gMatchDouble_00589e30[];
extern char gMatchDouble_00589e38[];
extern char gMatchDouble_00589e40[];
extern char gMatchDouble_00589e50[];
extern char gMatchDouble_00589e68[];
extern char gMatchDouble_00589e78[];
extern char gMatchFloat_00589dc0[];
extern char gMatchFloat_00589dc8[];
extern char gMatchFloat_00589dcc[];
extern char gMatchFloat_00589dd0[];
extern char gMatchFloat_00589de4[];
extern char gMatchFloat_00589e18[];
extern char gMatchFloat_00589e1c[];
extern char gMatchFloat_00589e20[];
extern char gMatchFloat_00589e24[];
extern char gMatchFloat_00589e28[];
extern char gMatchFloat_00589e2c[];
extern char gMatchFloat_00589e48[];
extern char gMatchFloat_00589e4c[];
extern char gMatchFloat_00589e60[];
extern char gMatchFloat_00589e64[];
extern char gMatchFloat_00589e70[];
extern char gMatchFloat_00589e74[];
extern char gMatchFloat_00589e80[];
extern char gMatchFloat_00589e88[];
extern char gMatchFloat_00594840[];
extern char gMatchFloat_005948dc[];
extern char gMatchFloat_00594934[];
extern char gMatchFloat_00594950[];
extern char gMatchFloat_0059496c[];
extern char gMatchFloat_005949a0[];
extern char gMatchFloat_005949c8[];
extern char gMatchFloat_005949f4[];
extern char gMatchFloat_00594a08[];
extern char gMatchFloat_00594a30[];
extern char gMatchFloat_00594a58[];
extern char gMatchFloat_00594a80[];
extern char gMatchFloat_00594aa8[];
extern char gMatchFloat_00594ad0[];
extern char gMatchFloat_00594b14[];
extern char gMatchFloat_00594b3c[];
extern char gMatchFloat_00594b6c[];
extern char gMatchFloat_00594b94[];
extern char gMatchFloat_00594bbc[];
extern char gMatchFloat_00594bec[];
extern char gMatchFloat_00594c14[];
extern char gMatchFloat_00594c40[];
extern char gMatchFloat_00594c58[];
extern char gMatchFloat_00594cac[];
extern char gMatchFloat_00594ce4[];
extern char gMatchFloat_00594dc8[];
extern char gMatchFloat_00594fb4[];
extern char gMatchFloat_00594fd8[];
extern char gMatchFloat_00594fec[];
extern char gMatchFloat_00595030[];
extern char gMatchFloat_0059505c[];
extern char gMatchFloat_00595090[];
extern char gMatchFloat_005950dc[];
extern char gMatchFloat_00595140[];
extern char gMatchFloat_0059517c[];
extern char gMatchFloat_005951c4[];
extern char gMatchFloat_005952ac[];
extern char gMatchFloat_005952c4[];
extern char gMatchFloat_005952d8[];
extern char gMatchFloat_005952f4[];
extern char gMatchFloat_00595324[];
extern char gMatchFloat_00595380[];
extern char gMatchFloat_00595394[];
extern char gMatchFloat_00595430[];
extern char gMatchFloat_00595460[];
extern char gMatchFloat_00595484[];
extern char gMatchFloat_00595498[];
extern char gMatchFloat_005954a4[];
extern char gMatchFloat_005954b8[];
extern char gMatchFloat_005954e8[];
extern char gMatchFloat_00595500[];
extern char gMatchFloat_00595514[];
extern char gMatchFloat_00595544[];
extern char gMatchFloat_00595574[];
extern char gMatchFloat_00595590[];
extern char gMatchFloat_005955a4[];
extern char gMatchFloat_005955c4[];
extern char gMatchFloat_005955e0[];
extern char gMatchFloat_00595604[];
extern char gMatchFloat_0059563c[];
extern char gMatchFloat_00595654[];
extern char gMatchFloat_0059566c[];
extern char gMatchFloat_00595688[];
extern char gMatchFloat_005956a8[];
extern char gMatchFloat_0059571c[];
extern char gMatchFloat_00595740[];
extern char gMatchFloat_00595774[];
extern char gMatchFloat_005957c8[];
extern char gMatchFloat_00595834[];
extern char gMatchFloat_00595874[];
extern char gMatchFloat_005958bc[];
extern char gMatchFloat_00595904[];
extern char gMatchFloat_0059592c[];
extern char gMatchFloat_00595950[];
extern char gMatchFloat_0059599c[];
extern char gMatchFloat_005959e4[];
extern char gMatchFloat_00595a04[];
extern char gMatchFloat_00595a60[];
extern char gMatchFloat_00595af4[];
extern char gMatchFloat_00595b40[];
extern char gMatchFloat_00595b90[];
extern char gMatchFloat_00595bbc[];
extern char gMatchFloat_00595bd4[];
extern char gMatchFloat_00595bec[];
extern char gMatchString_00594998[];
extern char gMatchString_00594dc0[];
extern char gMatchString_00594fa8[];
extern char gMatchString_005953c0[];
extern char gMatchString_005954d8[];
extern char gMatchString_005956bc[];
extern char gMatchString_005956cc[];
extern char gMatchString_005956d8[];
extern char gMatchString_005956e8[];
extern char gMatchString_005956f4[];
extern char gMatchString_00595700[];
extern char gMatchString_0059570c[];
extern char gMatchString_00595730[];
extern char gMatchString_00595bb4[];
#endif
// FUNCTION: CARMA2_HW 0x00452810
void C2_HOOK_FASTCALL SetDroneRender(int pIndex, int pRender) {
    if (gPed_676914 && ARGetReplayRate() < gDrone_render_zero) {
        pRender = (pRender == 0);
        DoNotDprintf("B DRONERENDER");
    } else {
        DoNotDprintf("F DRONERENDER");
    }
    gDrone_specs[pIndex].actor->render_style = (pRender == 0) ? BR_RSTYLE_NONE : BR_RSTYLE_FACES;
}

// FUNCTION: CARMA2_HW 0x0044cfc0
void C2_HOOK_CDECL DoNotDprintf(const char* format, ...) {
// Disabled because too noisy
#if 0
    va_list ap;

    va_start(ap, format);
    vfprintf(stderr, format, ap);
    fputc('\n', stderr);
    va_end(ap);
#endif
}

#ifdef C2_USE_ASM
#include "asm/game/drone/00451210_InitDroneSpec.c"
#else
// FUNCTION: CARMA2_C 0x00451210
void C2_HOOK_FASTCALL InitDroneSpec(tDrone_spec* pDrone_spec, int pNode) {

    C2_HOOK_BUG_ON(sizeof(*pDrone_spec) != 0x5d8);

    DoNotDprintf("InitDroneSpec() - INITIALISING DRONE SPEC");
    memset(pDrone_spec, 0, sizeof(*pDrone_spec));
    pDrone_spec->field_0xa_pathnode_id = pNode;
    pDrone_spec->field_0x8_pathnode_id = pNode;
    pDrone_spec->field_0xe = -1;
    pDrone_spec->field_0xc = -1;
    BrVector3Set(&pDrone_spec->field_0x18, 0.f, 0.f, 0.f);
    BrVector3Copy(&pDrone_spec->pos, &gDrone_path_nodes[pNode].position);
    pDrone_spec->field_0xdc = 0;
    pDrone_spec->field_0xf4 = -1;
    pDrone_spec->current_state = 0;
    pDrone_spec->field_0x5d4 = NULL;
    pDrone_spec->form = &gDrone_forms[gDrone_path_nodes[pNode].type];
    pDrone_spec->field_0xe4 = 1.0f;
    pDrone_spec->field_0x48 = 1.0f;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/drone/00451070_PreprocessDronePaths.c"
#else
// FUNCTION: CARMA2_C 0x00451070
void C2_HOOK_FASTCALL PreprocessDronePaths(void) {
    int i;
    for (i = 0; i < gCount_drone_path_nodes; i++) {
        tDrone_path_node* node;
        int j;

        node = &gDrone_path_nodes[i];
        for (j = 0; j < node->count_sections; j++) {
            tDrone_path_node_section* section;

            section = &node->sections[j];
            BrVector3Sub(&section->field_0x04, &gDrone_path_nodes[section->node1].position, &node->position);
            section->field_0x1c = BrVector3Length(&section->field_0x04);
            BrVector3Normalise(&section->field_0x10, &section->field_0x04);
        }
    }
}
#endif

void C2_HOOK_FASTCALL AllocateAndInitDrones(void) {
    int i;
    int drone_i;

    C2_HOOK_BUG_ON(sizeof(tDrone_spec) != 0x5d8);

    gDrone_specs = BrMemAllocate(gCount_drones * sizeof(tDrone_spec), kMem_drone_specs);
    drone_i = 0;
    for (i = 0; i < gCount_drone_path_nodes; i++) {
        tDrone_path_node* node;

        node = &gDrone_path_nodes[i];
        if (node->type >= 0) {
            InitDroneSpec(&gDrone_specs[drone_i], i);
            gDrone_specs[drone_i].id = drone_i;
            drone_i += 1;
        }
    }
}

#ifdef C2_USE_ASM
#include "asm/game/drone/00450bf0_LoadInDronePaths.c"
#else
// FUNCTION: CARMA2_C 0x00450bf0
void C2_HOOK_FASTCALL LoadInDronePaths(FILE* pF) {
    char s[256];

    DoNotDprintf("Start of LoadInDronePaths()...");
    for (;;) {
        if (!GetALineAndDontArgue(pF, s)) {
            PDFatalError("Corrupt race text file - No drone path info");
            break;
        }
        if (strcmp(s, "START OF DRONE PATHS") == 0) {
            break;
        }
    }
    gCount_drones = 0;
    gCount_drone_path_nodes = 0;
    if (gNet_mode == eNet_mode_none && !gTraffic_disabled) {
        int version;

        /* version */
        version = GetAnInt(pF);

        if (version > 0) {
            int i;

            if (version != 2) {
                PDFatalError("Drones paths are not version 2");
            }

            C2_HOOK_BUG_ON(sizeof(tDrone_path_node) != 0x134);

            /* n_nodes */
            gCount_drone_path_nodes = GetAnInt(pF);
            if (gCount_drone_path_nodes != 0) {
                gDrone_path_nodes = BrMemAllocate(gCount_drone_path_nodes * sizeof(tDrone_path_node), kMem_drone_paths);
            }
            for (i = 0; i < gCount_drone_path_nodes; i++) {
                br_scalar float_buffer[4];
                tDrone_path_node *node = &gDrone_path_nodes[i];
                int j;

                GetNScalars(pF, 3, float_buffer);
                node->position.v[0] = float_buffer[0];
                node->position.v[1] = float_buffer[1];
                node->position.v[2] = float_buffer[2];

                s[0] = '\0';
                GetAString(pF, s);
                Uppercaseificate(s, s);
                node->type = -1;
                if (strlen(s) == 0) {
                    sprintf(s, "Corrupt race text file - drone type corrupt in drone node %d", i);
                    PDFatalError(s);
                }

                if (strcmp(s, "NONE") != 0) {
                    for (j = 0; j < gCount_drone_forms; j++) {
                        if (strcmp(gDrone_forms[j].name, s) == 0) {
                            node->type = j;
                        }
                    }
                    if (node->type < 0) {
                        char s2[256];

                        sprintf(s2, "ERROR - '%s' no such drone type in drone node %d", s, i);
                        PDFatalError(s2);
                    }
                }
                GetNScalars(pF, 1, float_buffer);
                node->field_0x12e = (int)float_buffer[0];

                C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(node->sections) != 8);

                node->count_sections = GetAnInt(pF);
                if (node->count_sections > CARPOCALYPSE2_ASIZE(node->sections)) {

                    sprintf(s, "ERROR - drone node %d has too many sections", i);
                    PDFatalError(s);
                }

                C2_HOOK_BUG_ON(sizeof(tDrone_path_node_section) != 0x24);
                for (j = 0; j < node->count_sections; j++) {
                    tDrone_path_node_section *section = &node->sections[j];

                    GetNScalars(pF, 4, float_buffer);
                    section->node1 = (int)float_buffer[0];
                    section->node2 = (int)float_buffer[1];
                    section->field_0x21 = (int)float_buffer[2];
                    section->type = (int)float_buffer[3];
                    if (section->type > 7) {
                        PDEnterDebugger("Weird type for drone section");
                    }
                }
                if (node->type >= 0) {
                    /* FIXME: use constant for drone limit */
                    if (gCount_drones >= 200) {
                        sprintf(s, "Too many drones in race (limit %d)", 200);
                        PDFatalError(s);
                    }
                    gCount_drones += 1;
                }
            }
        }
    }
    for (;;) {
        const char *str = GetALineAndDontArgue(pF, s);
        if (str == NULL) {
            break;
        }
        if (strcmp(s, "END OF DRONE PATHS") == 0) {
            break;
        }
    }
    PreprocessDronePaths();
    AllocateAndInitDrones();
    DoNotDprintf("End of LoadInDronePaths(), totals:");
    DoNotDprintf("Nodes: %d", gCount_drone_path_nodes);
}
#endif

// FUNCTION: CARMA2_HW 0x004516b0
void C2_HOOK_FASTCALL DoDefaultDroneStateAction(tDrone_spec* pDrone_spec) {
    if (gDrone_state_functions[pDrone_spec->current_state] != NULL) {
        gDrone_state_functions[pDrone_spec->current_state](pDrone_spec, eDrone_state_DEFAULT);
    }
}

void C2_HOOK_FASTCALL NewDroneState(tDrone_spec* pDrone_spec, int pNew_state) {
    DoNotDprintf("NewDroneState() Drone %d, Current state %d, New state %d",
        pDrone_spec->id, pDrone_spec->current_state, pNew_state);
    if (pDrone_spec->current_state != pNew_state) {
        if (gDrone_state_functions[pDrone_spec->current_state] != NULL) {
            gDrone_state_functions[pDrone_spec->current_state](pDrone_spec, eDrone_state_STOP);
        }
        pDrone_spec->time_last_munge = gTime_stamp_for_this_munging;
        pDrone_spec->prev_states[1] = pDrone_spec->prev_states[0];
        pDrone_spec->prev_states[0] = pDrone_spec->current_state;
        pDrone_spec->current_state = pNew_state;
        if (gDrone_state_functions[pNew_state] != NULL) {
            gDrone_state_functions[pNew_state](pDrone_spec, eDrone_state_START);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00428d40
int C2_HOOK_FASTCALL TestObjectOverlap(tPhysics_object* pCollision_1, tPhysics_object* pCollision_2) {
    tPhysics_shape* shape1;
    tPhysics_shape* shape2;

    shape1 = pCollision_1->shape;
    shape2 = pCollision_2->shape;
    if (FlagsAreGo(pCollision_1, pCollision_2)
        && BoundsOverlapTest__finteray(&pCollision_1->field_0xf4, &pCollision_2->field_0xf4)) {
        while (shape1 != NULL) {
            while (shape2 != NULL) {
                if (TestShapeEdgeIntersection(pCollision_1, pCollision_2, shape1, shape2)
                    || TestShapeEdgeIntersection(pCollision_2, pCollision_1, shape2, shape1)) {
                    return 1;
                }
                shape2 = shape2->common.next;
            }
            shape1 = shape1->common.next;
        }
    }
    return 0;
}

int C2_HOOK_FASTCALL DroneHasCollided(tDrone_spec* pDrone_spec) {
    tPhysics_object* collision = gList_collision_infos;
    for (collision = gList_collision_infos; collision != NULL; collision = collision->next) {
        if (&pDrone_spec->collision_info != collision && TestObjectOverlap(&pDrone_spec->collision_info, collision)) {
            return 1;
        }
    }
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/game/drone/0044f980_InitDroneCollisionObject.c"
#else
// FUNCTION: CARMA2_C 0x0044f980
void C2_HOOK_FASTCALL InitDroneCollisionObject(tDrone_spec *pDrone_spec) {
    br_bounds3 bnds;
    br_vector3 size;
    tPhysics_shape* original_shape;

#ifdef CARPOCALYPSE2_FIX_BUGS
    original_shape = NULL;
#endif

    BrActorToBounds(&bnds, pDrone_spec->actor);
    bnds.min.v[1] += .001f;
    if (pDrone_spec->field_0x46) {
        original_shape = pDrone_spec->collision_info.shape;
    }
    memset(&pDrone_spec->collision_info, 0, sizeof(pDrone_spec->collision_info));
    if (pDrone_spec->field_0x46) {
        pDrone_spec->collision_info.shape = original_shape;
    } else {
        pDrone_spec->collision_info.shape = (tPhysics_shape*)AllocateBoxCollisionShape(kMem_drone_collision_stuff);
        pDrone_spec->collision_info.shape->box.common.bb = bnds;
        pDrone_spec->collision_info.shape->box.common.field_0x1c = bnds;
        pDrone_spec->collision_info.shape->box.common.next = NULL;
        pDrone_spec->field_0x46 = 1;
    }
    pDrone_spec->collision_info.flags_0x238 = 16;
    pDrone_spec->collision_info.owner = pDrone_spec;
    pDrone_spec->collision_info.actor = pDrone_spec->actor;
    pDrone_spec->collision_info.M =  pDrone_spec->form->M;
    BrVector3Set(&pDrone_spec->collision_info.cmpos, .0f, .09f, .0f);
    BrVector3Set(&pDrone_spec->collision_info.field_0x54, .0f, -.4f / WORLD_SCALE, .0f);
    BrMatrix34Copy(&pDrone_spec->collision_info.transform_matrix, &pDrone_spec->actor->t.t.mat);
    pDrone_spec->collision_info.box_face_ref = gFace_num__car - 2;
    pDrone_spec->collision_info.field_0x1a0 = 0x100000;
    FillInShape(pDrone_spec->collision_info.shape);
    UpdateCollisionObject(&pDrone_spec->collision_info);
    GetNewBoundingBox(&pDrone_spec->collision_info.field_0xf4,
        &pDrone_spec->collision_info.bb1,
        &pDrone_spec->collision_info.transform_matrix);
    BrVector3Sub(&size, &bnds.max, &bnds.min);
    pDrone_spec->collision_info.I.v[0] = (size.v[2] * size.v[2] + size.v[1] * size.v[1]) * pDrone_spec->collision_info.M / 12.f;
    pDrone_spec->collision_info.I.v[1] = (size.v[2] * size.v[2] + size.v[0] * size.v[0]) * pDrone_spec->collision_info.M / 12.f;
    pDrone_spec->collision_info.I.v[2] = (size.v[1] * size.v[1] + size.v[0] * size.v[0]) * pDrone_spec->collision_info.M / 12.f;
    // FIXME: is this calculation correct?
    pDrone_spec->collision_info.cmpos.v[0] = bnds.min.v[0] + .01f * pDrone_spec->form->center.v[1] * size.v[0];
    pDrone_spec->collision_info.cmpos.v[1] = bnds.min.v[1] + .01f * pDrone_spec->form->center.v[2] * size.v[1];
    pDrone_spec->collision_info.cmpos.v[2] = bnds.min.v[2] + .01f * pDrone_spec->form->center.v[0] * size.v[2];
    if (pDrone_spec->form->type == kDroneType_train) {
        pDrone_spec->collision_info.world_friction = -.75;
    }
    pDrone_spec->collision_info.disable_move_rotate = 1;
    pDrone_spec->collision_info.field_0xed = 1;
    pDrone_spec->collision_info.flags |= 0x40;
    pDrone_spec->collision_info.drivable_on = !!(pDrone_spec->form->flags & 0x8);
    BrVector3SetFloat(&pDrone_spec->collision_info.v, .0f, .0f, .0f);
    BrVector3SetFloat(&pDrone_spec->collision_info.omega, .0f, .0f, .0f);
    BrVector3SetFloat(&pDrone_spec->collision_info.rotate_omega, .0f, .0f, .0f);
    BrVector3SetFloat(&pDrone_spec->collision_info.velocity_car_space, .0f, .0f, .0f);
}
#endif

// FUNCTION: CARMA2_HW 0x00451620
void C2_HOOK_FASTCALL CrappyLittleVector3DPrintf(const char* pMessage, br_vector3* pPosition) {
    DoNotDprintf("%d: %s: %3.3f, %3.3f, %3.3f", gFrame, pMessage, pPosition->v[0], pPosition->v[1], pPosition->v[2]);
}

#ifdef C2_USE_ASM
#include "asm/game/drone/004518e0_CheckDroneInSensiblePlaceBeforeStartingToProcessTheCuntingThing.c"
#else
// FUNCTION: CARMA2_C 0x004518e0
int C2_HOOK_FASTCALL CheckDroneInSensiblePlaceBeforeStartingToProcessTheCuntingThing(tDrone_spec* pDrone) {

    if (gTime_stamp_for_this_munging > pDrone->last_collide_check + 1000) {
        pDrone->last_collide_check = gTime_stamp_for_this_munging;
        InitDroneCollisionObject(pDrone);

        return !DroneHasCollided(pDrone);
    } else {
        return 0;
    }
}
#endif

// FUNCTION: CARMA2_HW 0x00451650
int C2_HOOK_FASTCALL ReallyAddDroneToPHIL(tDrone_spec* pDrone) {
    if (PHILAddObject(&pDrone->collision_info)) {
        return 0;
    }
    PHILSetObjectProperty(&pDrone->collision_info, 0, 1.0);
    PHILSetObjectProperty(&pDrone->collision_info, 3, 1);
    PHILSetObjectProperty(&pDrone->collision_info, 7, 1);
    PHILSetObjectProperty(&pDrone->collision_info, 6, 1);
    return 1;
}

int C2_HOOK_FASTCALL AddDroneToPHIL(tDrone_spec* pDrone) {

    return ReallyAddDroneToPHIL(pDrone);
}

void C2_HOOK_FASTCALL UnPauseDroneState(tDrone_spec* pDrone) {

    if (gDrone_state_functions[pDrone->current_state] != NULL) {
        gDrone_state_functions[pDrone->current_state](pDrone, eDrone_state_DEFAULT);
    }
}

void C2_HOOK_FASTCALL StartProcessingThisDrone(tDrone_spec* pDrone) {
    tDrone_form* form = pDrone->form;

    if (!gShow_drone_paths && pDrone->field_0x44 == 0 && ((form->flags & 0x4) != 0 || gCount_active_drones < 12))  {

        if (CheckDroneInSensiblePlaceBeforeStartingToProcessTheCuntingThing(pDrone) && AddDroneToPHIL(pDrone)) {

            BrMatrix34Copy(&pDrone->collision_info.transform_matrix, &pDrone->actor->t.t.mat);
            pDrone->field_0x44 = 1;
            if ((pDrone->form->flags & 0x4) == 0) {
                gCount_active_drones += 1;
            }
            UnPauseDroneState(pDrone);
            DoNotDprintf("PROCESSING ON: Frame %d, Drone %d, state %d", gFrame, pDrone->id, pDrone->current_state);
            CrappyLittleVector3DPrintf("    Pos", &pDrone->actor->t.t.translate.t);
        }
    }
}

#ifdef C2_USE_ASM
#include "asm/game/drone/0044f700_InitDrones.c"
#else
// FUNCTION: CARMA2_C 0x0044f700
void C2_HOOK_FASTCALL InitDrones(tRace_info* pRace_info) {
    int i;

    (void)pRace_info;
    C2_HOOK_BUG_ON(sizeof(tDrone_spec) != 1496);

    gDrones_unmodified = 1;
    gCount_rendered_drones = 0;
    gCurrent_selected_drone = 0;
    gINT_006820d4 = 0;
    gINT_006844fc = 0;
    gINT_00681fb0 = 0;

    for (i = 0; i < gCount_drones; i++) {
        tDrone_spec* drone = &gDrone_specs[i];
        tDrone_form* form = drone->form;

        NewDroneState(drone, 1);
        if (form->type == kDroneType_plane) {
            StartProcessingThisDrone(drone);
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x0044fc10
void C2_HOOK_FASTCALL DisposeDronesRaceStuff(void) {
    int i;

    if (gCount_drones == 0) {
        return;
    }

    for (i = 0; i < gCount_drones; i++) {

        if (gDrone_specs[i].actor->parent != NULL) {
            BrActorRemove(gDrone_specs[i].actor);
        }
        BrActorFree(gDrone_specs[i].actor);
        RemoveDroneFromPHIL(&gDrone_specs[i]);
        if (gDrone_specs[i].field_0x46) {
            FreeShape(gDrone_specs[i].collision_info.shape);
            gDrone_specs[i].field_0x46 = 0;
        }

        if (gDrone_specs[i].funk_grooves != NULL) {
            BrMemFree(gDrone_specs[i].funk_grooves);
            gDrone_specs[i].funk_grooves = NULL;
        }
    }

    for (i = 0; i < gCount_drone_forms; i++) {

        if (gDrone_forms[i].field_0x80 != NULL) {
            int j;

            BrMemFree(gDrone_forms[i].field_0x80);
            gDrone_forms[i].field_0x80 = NULL;
            for (j = 0; j < gDrone_forms[i].count_models; j++) {
                BrModelRemove(gDrone_forms[i].models[j]);
                gDrone_forms[i].models[j]->nfaces = 0;
                gDrone_forms[i].models[j]->faces = NULL;
                BrModelFree(gDrone_forms[i].models[j]);
            }
            if (gDrone_forms[i].models != NULL) {
                BrMemFree(gDrone_forms[i].models);
                gDrone_forms[i].models = NULL;
            }
        }
    }
    ClearOutStorageSpace(&gDroneStorage);
    BrMemFree(gDrone_specs);
    gDrone_specs = NULL;
    gCount_drones = 0;
    BrMemFree(gDrone_path_nodes);
    gDrone_path_nodes = NULL;
    gCount_drone_path_nodes = 0;
}

#ifdef C2_USE_ASM
#include "asm/game/drone/004020e0_MakeAISimpleEditSectionHere.c"
#else
// FUNCTION: CARMA2_C 0x004020e0
/* Drone-path edit view: writes one path section as a thin vertical quad
 * between pNode->position and pPos into pModel.  Uses 4 vertices starting at
 * pVert_index (node bottom, pos bottom, node top, pos top) and 2 faces
 * starting at pFace_index: face 0 (v+1, v+3, v+2) gets pMaterial1, face 1
 * (v, v+1, v+2) gets pMaterial2.  World units: both ends are lifted 0.15
 * (y - -0.15), then the quad spans y+0.1 (v, v+1) to y-0.1 (v+2, v+3).  The
 * named constants are kept so the rounding order matches the original. */
void C2_HOOK_FASTCALL MakeAISimpleEditSectionHere(br_model* pModel, int pVert_index, int pFace_index, tDrone_path_node* pNode, br_vector3* pPos, br_material* pMaterial1, br_material* pMaterial2) {
    /* The original stores each y to a float before the second subtraction. */
    float node_y = pNode->position.v[1] - gFLOAT_00589318;
    float pos_y = pPos->v[1] - gFLOAT_00589318;
    br_vertex* v = &pModel->vertices[pVert_index];
    br_face* f = &pModel->faces[pFace_index];

    BrVector3Set(&v[0].p, pNode->position.v[0], node_y, pNode->position.v[2]);
    v[0].p.v[1] -= gFLOAT_0058931c;
    BrVector3Set(&v[1].p, pPos->v[0], pos_y, pPos->v[2]);
    v[1].p.v[1] -= gFLOAT_0058931c;
    BrVector3Set(&v[2].p, pNode->position.v[0], node_y, pNode->position.v[2]);
    v[2].p.v[1] -= gFLOAT_00589320;
    BrVector3Set(&v[3].p, pPos->v[0], pos_y, pPos->v[2]);
    v[3].p.v[1] -= gFLOAT_00589320;

    f[0].vertices[0] = pVert_index + 1;
    f[0].vertices[1] = pVert_index + 3;
    f[0].vertices[2] = pVert_index + 2;
    f[0].smoothing = 0xffff;
    f[0].material = pMaterial1;
    f[1].vertices[0] = pVert_index;
    f[1].vertices[1] = pVert_index + 1;
    f[1].vertices[2] = pVert_index + 2;
    f[1].smoothing = 0xffff;
    f[1].material = pMaterial2;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/drone/00451e70_DoDroneFunkyGroovyThings.c"
#else
// FUNCTION: CARMA2_C 0x00451e70
void C2_HOOK_FASTCALL DoDroneFunkyGroovyThings(tDrone_spec *pDrone) {
    float delta_time;
    float flt_unk0;
    float flt_unk1;
    int left_turn;
    int i;

    if (gAction_replay_mode) {
        delta_time = gFrame_period / 1000.f;
    } else {
        delta_time = gDrone_delta_time;
    }
    if (gAction_replay_mode) {
        flt_unk0 = pDrone->field_0xe0;
        flt_unk1 = pDrone->field_0xe4;
        if (flt_unk1 < 0.f) {
            flt_unk1 = -flt_unk1;
            left_turn = 0;
        } else {
            left_turn = 1;
        }
    } else {
        flt_unk0 = pDrone->field_0x74;
        flt_unk1 = pDrone->field_0x48;
        left_turn = pDrone->left_turn;
    }
    if (pDrone->funk_grooves == NULL) {
        return;
    }
    if (!gAction_replay_mode && (pDrone->current_state == 3 || pDrone->current_state == 4)) {
        return;
    }
    for (i = 0; i < pDrone->funk_grooves->count; i++) {
        tFunk_groove* groove = &pDrone->funk_grooves->items[i];

        switch (groove->type) {
        case 0: /* steering */
            {
                float angle;
                if (groove->spinny.speed_control) {
                    angle = delta_time * flt_unk1 / groove->spinny.omega;
                } else {
                    angle = 0.f;
                }
                /* Drones drive towards -z, so a wheel that rolls forward turns the negative way round its x axis */
                if (!groove->spinny.reverse) {
                    angle = -angle;
                }
                switch (groove->spinny.axis) {
                case 0:
                    BrMatrix34PreRotateX(&groove->actor->t.t.mat, (br_angle)(angle * 65536.f));
                    break;
                case 1:
                    BrMatrix34PreRotateY(&groove->actor->t.t.mat, (br_angle)(angle * 65536.f));
                    break;
                case 2:
                    BrMatrix34PreRotateZ(&groove->actor->t.t.mat, (br_angle)(angle * 65536.f));
                    break;
                }
            }
            break;
        case 1: /* spinning */
            {
                float f;
                float factor;
                float angle;
                if (gAction_replay_mode) {
                    f = (10.f - MIN(10.f, MAX(0.f, pDrone->field_0xe8))) / 70.f;
                } else {
                    if (pDrone->field_0xdc == 2) {
                        f = (10.f - MIN(10.f, MAX(0.f, pDrone->h_radius))) / 70.f;
                    } else {
                        f = 0.0;
                    }
                }
                if (flt_unk0 < .5f) {
                    factor = flt_unk0;
                } else {
                    factor = 1.f - flt_unk0;
                }
                angle = 2 * factor * f;
                if (groove->steering.reverse) {
                    angle = -angle;
                }
                if (left_turn) {
                    angle = -angle;
                }
                BrVector3Set((br_vector3*)groove->actor->t.t.mat.m[0], 1.f, 0.f, 0.f);
                BrVector3Set((br_vector3*)groove->actor->t.t.mat.m[1], 0.f, 1.f, 0.f);
                BrVector3Set((br_vector3*)groove->actor->t.t.mat.m[2], 0.f, 0.f, 1.f);
                BrMatrix34PreRotateY(&groove->actor->t.t.mat, (br_angle)(angle * 65536.f));
                if (pDrone->field_0xdc == 2) {
                    DoNotDprintf("STEERING GROOVE: rot %f, h_radius %f, reverse %d, left_turn %d",
                        angle, pDrone->h_radius, groove->steering.reverse, pDrone->left_turn);
                }
            }
            break;
        }
    }
}
#endif

void C2_HOOK_FASTCALL CrappyLittleDrivingStateInfoDprintf(void) {
}

int C2_HOOK_FASTCALL DroneOrientationChanged(tDrone_spec* pDrone, float pDot) {
    br_actor* actor;

    actor = pDrone->actor;

    if (BrVector3Dot((br_vector3*)pDrone->collision_info.transform_matrix.m[0], (br_vector3*)actor->t.t.mat.m[0]) < pDot) {
        return 1;
    }
    if (BrVector3Dot((br_vector3*)pDrone->collision_info.transform_matrix.m[1], (br_vector3*)actor->t.t.mat.m[1]) < pDot) {
        return 1;
    }
    if (BrVector3Dot((br_vector3*)pDrone->collision_info.transform_matrix.m[2], (br_vector3*)actor->t.t.mat.m[2]) < pDot) {
        return 1;
    }
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/game/drone/00451ca0_ProcessThisDrone.c"
#else
// FUNCTION: CARMA2_C 0x00451ca0
void C2_HOOK_FASTCALL ProcessThisDrone(int pIndex) {
    tDrone_spec* drone;

    drone = &gDrone_specs[pIndex];
    BrVector3Copy(&drone->pos, &drone->actor->t.t.translate.t);
    if (gDrone_state_functions[drone->current_state] != NULL) {
        gDrone_state_functions[drone->current_state](drone, eDrone_state_RUN);
    }
    if (drone->field_0x45) {
        DoDroneFunkyGroovyThings(drone);
    }
    BrVector3Sub(&drone->field_0x18, &drone->actor->t.t.translate.t, &drone->pos);
    /* A drone that turned or moved a lot in this frame takes its collision object along at once */
    if ((drone->field_0x44 && DroneOrientationChanged(drone, .92f)) || BrVector3Length(&drone->field_0x18) > 1.f) {
        BrMatrix34Copy(&drone->collision_info.transform_matrix, &drone->actor->t.t.mat);
        DoNotDprintf("REASSERTING OBJECT MATRIX: v length %f, Frame %d, Drone %d, state %d: ",
            BrVector3Length(&drone->field_0x18), gFrame, drone->id, drone->current_state);
        if (drone->current_state == 2) {
            CrappyLittleDrivingStateInfoDprintf();
        }
    }
    BrVector3InvScale(&drone->field_0x18, &drone->field_0x18, gDrone_delta_time);
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/drone/00452ba0_InitialiseEditModelsEtc.c"
#else
// FUNCTION: CARMA2_C 0x00452ba0
int C2_HOOK_FASTCALL InitialiseEditModelsEtc(void) {
    int uVar1;
    tS16* psVar6;
    int iVar4;
    int iVar7;
    int iVar8;
    int local_c;
    int local_4;
    tU8 bVar3;
    br_material* uVar9; /* were tU32: truncated the materials on x64 */
    br_material* uVar10;
    br_material* uVar11;
    br_material* material1;
    br_material* material2;
    tDrone_path_node* node;
    br_vector3* other_position;

    C2_HOOK_BUG_ON(sizeof(tDrone_path_node) != 0x134);
    C2_HOOK_BUG_ON(offsetof(tDrone_path_node, count_sections) != 0x12c);

    if (gStatic_drone_path_model_actor == NULL) {
        gStatic_drone_path_model_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
        BrActorAdd(gNon_track_actor, gStatic_drone_path_model_actor);
    }
    if (gDrone_path_model_actor == NULL) {
        gDrone_path_model_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
        BrActorAdd(gNon_track_actor, gDrone_path_model_actor);
    }
    if (gStatic_drone_path_model == NULL) {
        gStatic_drone_path_model = BrModelAllocate("StaticDronePathModel", 3, 1);
        gStatic_drone_path_model->flags |= BR_MODF_DONT_WELD | BR_MODF_KEEP_ORIGINAL | BR_MODF_GENERATE_TAGS;
        BrModelAdd(gStatic_drone_path_model);
    }
    if (gElasticatey_drone_path_model == NULL) {
        gElasticatey_drone_path_model = BrModelAllocate("ElasticateyDronePathModel", 3, 1);
        gElasticatey_drone_path_model->flags |= BR_MODF_DONT_WELD | BR_MODF_KEEP_ORIGINAL | BR_MODF_GENERATE_TAGS;
        BrModelAdd(gElasticatey_drone_path_model);
    }
    if (gStatic_drone_path_model_actor == NULL || gDrone_path_model_actor == NULL || gStatic_drone_path_model == NULL || gElasticatey_drone_path_model == NULL) {
        return 0;
    }

    gStatic_drone_path_model_actor->model = gStatic_drone_path_model;
    gStatic_drone_path_model_actor->type = BR_ACTOR_MODEL;
    gStatic_drone_path_model_actor->render_style = gCount_drone_path_nodes != 0 ? BR_RSTYLE_FACES : BR_RSTYLE_NONE;
    gDrone_path_model_actor->model = gElasticatey_drone_path_model;
    gDrone_path_model_actor->type = BR_ACTOR_MODEL;
    gDrone_path_model_actor->render_style = gDrone_paths_elasticating != 0 ? BR_RSTYLE_FACES : BR_RSTYLE_NONE;

    FUN_00452f40(gElasticatey_drone_path_model, 2, 4);
    iVar7 = gCount_drone_path_nodes * 8;
    iVar8 = gCount_drone_path_nodes * 12;
    if (0 < gCount_drone_path_nodes) {
        /* Index the node array by tDrone_path_node (0x134 bytes, no pointers so identical on x86/x64)
         * instead of stepping raw 16-bit words from node + 0x12c (count_sections). */
        for (iVar4 = 0; iVar4 < gCount_drone_path_nodes; iVar4++) {
            uVar1 = gDrone_path_nodes[iVar4].count_sections;
            if (uVar1 > 0) {
                iVar7 += uVar1 * 4;
                iVar8 += uVar1 * 2;
            }
        }
    }
    if (iVar7 > gStatic_drone_path_model_vertex_capacity || iVar8 > gStatic_drone_path_model_face_capacity) {
        FUN_00452f40(gStatic_drone_path_model, iVar8, iVar7);
        gStatic_drone_path_model_vertex_capacity = iVar7;
        gStatic_drone_path_model_face_capacity = iVar8;
    } else {
        gStatic_drone_path_model->nvertices = (br_uint_16)iVar7;
        gStatic_drone_path_model->nfaces = (br_uint_16)iVar8;
    }

    iVar4 = 0;
    iVar8 = 0;
    iVar7 = 0;
    if (0 < gCount_drone_path_nodes) {
        node = gDrone_path_nodes;
        do {
            if (iVar7 != gSelected_edit_drone_path) {
                uVar9 = gMat_dk_grn;
                uVar10 = gMat_md_grn;
                uVar11 = gMat_lt_grn;
                if ((node->field_0x12e & 1) != 0) {
                    uVar9 = gMat_dk_yel;
                    uVar10 = gMat_md_yel;
                    uVar11 = gMat_lt_yel;
                }
            } else {
                uVar9 = gMat_dk_turq;
                uVar10 = gMat_lt_turq;
                uVar11 = gMat_lt_turq;
            }
            BuildDronePathNodeMesh(gStatic_drone_path_model, iVar8, iVar4, &node->position, uVar9, uVar10, uVar11);
            iVar4 += 0xc;
            iVar8 += 8;
            iVar7++;
            node++;
        } while (iVar7 < gCount_drone_path_nodes);
    }

    /* Second pass: one edit section quad per used section. sections[local_c].node1 replaces the raw
     * tS16 walk from node + 0xc (stride 0x24). */
    for (local_4 = 0; local_4 < gCount_drone_path_nodes; local_4++) {
        node = &gDrone_path_nodes[local_4];
        for (local_c = 0;; local_c++) {
            bVar3 = node->field_0x12e & 1;
            if (bVar3 != 0) {
                uVar1 = 1;
            } else {
                uVar1 = node->count_sections;
            }
            if (local_c >= uVar1) {
                break;
            }
            psVar6 = &node->sections[local_c].node1;
            if (bVar3 == 0 || *psVar6 >= 0) {
                if (bVar3 != 0) {
                    material1 = gMat_dk_yel;
                    material2 = gMat_lt_yel;
                } else {
                    material1 = gMat_dk_grn;
                    material2 = gMat_lt_grn;
                }
                other_position = &gDrone_path_nodes[*psVar6].position;
                MakeAISimpleEditSectionHere(gStatic_drone_path_model, iVar8, iVar4, node, other_position, material1, material2);
                iVar8 += 4;
                iVar4 += 2;
            }
        }
    }

    if (iVar8 != 0) {
        BrModelUpdate(gStatic_drone_path_model, BR_MODU_ALL);
        WriteOutDronePaths();
        return 1;
    }
    gStatic_drone_path_model_actor->render_style = BR_RSTYLE_NONE;
    WriteOutDronePaths();
    return 1;
}
#endif
void C2_HOOK_FASTCALL UpdateEditModels(void) {

    if (gDrone_path_model_actor != NULL && gElasticatey_drone_path_model != NULL && gDrone_paths_elasticating && gSelected_drone_path_node_index >= 0) {
        MakeAISimpleEditSectionHere(gElasticatey_drone_path_model, 0, 0,
            &gDrone_path_nodes[gSelected_drone_path_node_index],
            &gProgram_state.current_car.car_master_actor->t.t.translate.t,
            gMat_dk_grn, gMat_lt_grn);
        BrModelUpdate(gElasticatey_drone_path_model, BR_MATU_ALL);
    }
    if (gSelected_edit_drone_path >= 0 && gTime_stamp_for_this_munging > gNext_drone_edit_path_munge) {
        gSelected_edit_drone_path = -1;
        InitialiseEditModelsEtc();
    }
    if (gSelected_drone_path_index >= 0) {
        if (gTime_stamp_for_this_munging % 1000 <= 700) {
            gDrone_specs[gSelected_drone_path_index].actor->render_style = BR_RSTYLE_FACES;
        } else {
            gDrone_specs[gSelected_drone_path_index].actor->render_style = BR_RSTYLE_BOUNDING_FACES;
        }
    }
}

void C2_HOOK_FASTCALL DoDroneDistanceChecks(tDrone_spec* pDrone) {

    if (gTrack_drone_min_y - 50 > pDrone->actor->t.t.translate.t.v[1]) {
        NewDroneState(pDrone, 5);
    } else {
        int process_drone;

        CalcRenderBoundsCentre();
        process_drone = gDrone_form_within_rendering_distance_functions[pDrone->form->type](&pDrone->actor->t.t.translate.t);
        pDrone->field_0x45 = process_drone;
        if (!process_drone) {
            if (pDrone->form->flags & 0x4) {
                process_drone = 1; /* this form is processed however far it is */
            } else {
                process_drone = gDrone_form_within_processing_distance_functions[pDrone->form->type](&pDrone->actor->t.t.translate.t);
            }
        }
        if (!process_drone) {
            StopProcessingThisDrone(pDrone, 0);
        } else if (!pDrone->field_0x45 || gFirst_drone_processing) {
            StartProcessingThisDrone(pDrone);
        }
        if (pDrone->field_0x45) {
            StartRenderingThisDrone(pDrone);
        } else {
            StopRenderingThisDrone(pDrone);
        }
    }
}

#ifdef C2_USE_ASM
#include "asm/game/drone/004512f0_DoDronePerGameFrameStuff.c"
#else
// FUNCTION: CARMA2_C 0x004512f0
void C2_HOOK_FASTCALL DoDronePerGameFrameStuff(void) {

    UpdateEditModels();
    gINT_006844fc = 0;
    gINT_006820d4 = 0;
    if (gDrones_unmodified) {
        int i;

        for (i = 0; i < gCount_drones; i++) {
            tDrone_spec *drone = &gDrone_specs[i];

            DoDroneDistanceChecks(drone);
            if (drone->current_state != 5) {
                ProcessThisDrone(i);
            }
            DoNotDprintf("FINISHED processing Drone %d, state %d", drone->id, drone->current_state);
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004516d0
void C2_HOOK_FASTCALL StopRenderingThisDrone(tDrone_spec* pDrone_spec) {
    if (pDrone_spec->actor->render_style == BR_RSTYLE_FACES) {
        DoNotDprintf("STOP RENDERING: %d", pDrone_spec->id);
        gCount_rendered_drones -= 1;
        pDrone_spec->actor->render_style = BR_RSTYLE_NONE;
        PipeSingleDroneRender(pDrone_spec, 0);
    }
}

void C2_HOOK_FASTCALL RemoveDroneFromPHIL(tDrone_spec* pDrone) {
    ReallyRemoveDroneFromPHIL(pDrone);
}

void C2_HOOK_FASTCALL ReallyRemoveDroneFromPHIL(tDrone_spec* pDrone) {
    PHILRemoveObject(&pDrone->collision_info);
}

void C2_HOOK_FASTCALL PauseDroneState(tDrone_spec* pDrone) {
    if (gDrone_state_functions[pDrone->current_state] != NULL) {
        gDrone_state_functions[pDrone->current_state](pDrone, 2);
    }
}

// FUNCTION: CARMA2_HW 0x00451710
void C2_HOOK_FASTCALL StopProcessingThisDrone(tDrone_spec* pDrone, int pForce) {

    if (pDrone->field_0x44) {
        if (pForce || (!(pDrone->form->flags & 0x4) && pDrone->current_state != 3 && gCount_active_drones > 0)) {
            pDrone->field_0x44 = 0;
            gCount_active_drones -= 1;
            StopRenderingThisDrone(pDrone);
            RemoveDroneFromPHIL(pDrone);
            PauseDroneState(pDrone);
            DoNotDprintf("PROCESSING OFF: Frame %d, Drone %d, state %d", gFrame, pDrone->id, pDrone->current_state);
            CrappyLittleVector3DPrintf("     Pos", &pDrone->actor->t.t.translate.t);
        }
    }
}

void C2_HOOK_FASTCALL ResetDroneModel(tDrone_spec* pDrone) {

    C2_HOOK_BUG_ON(sizeof(pDrone->form->field_0x80[0]) != 1);

    if (pDrone->field_0xf4 >= 0) {
        ResetDroneCrushyModel(gDroneStorage.models[pDrone->form->model_index],
            pDrone->form->models[pDrone->field_0xf4]);
        pDrone->form->field_0x80[pDrone->field_0xf4] = 0;
        pDrone->field_0xf4 = -1;
        pDrone->model_actor->model = gDroneStorage.models[pDrone->form->model_index];
    }
}

void C2_HOOK_FASTCALL SemiInitDroneSpec(tDrone_spec* pDrone) {

    DoNotDprintf("SemiInitDroneSpec() - REINITIALISING DRONE SPEC");
    pDrone->field_0xa_pathnode_id = pDrone->field_0x8_pathnode_id;
    pDrone->field_0xe = -1;
    pDrone->field_0xc = -1;
    pDrone->field_0x14 = 0;
    pDrone->field_0x10 = 0;
    BrVector3Set(&pDrone->field_0x18, 0.f, 0.f, 0.f);
    BrVector3Copy(&pDrone->pos, &gDrone_path_nodes[pDrone->field_0xa_pathnode_id].position);
    pDrone->field_0xdc = 0;
    pDrone->field_0xe4 = 1.0;
    pDrone->field_0x48 = 1.0;
    ResetDroneModel(pDrone);
    pDrone->field_0x45 = gDrone_form_within_rendering_distance_functions[pDrone->form->type](&pDrone->actor->t.t.translate.t);
    pDrone->field_0x5d4 = NULL;
    PipeDroneMatrix(pDrone);
}

#ifdef C2_USE_ASM
#include "asm/game/drone/0044cc70_DroneStateFuncReset.c"
#else
// FUNCTION: CARMA2_C 0x0044cc70
void C2_HOOK_FASTCALL DroneStateFuncReset(tDrone_spec* pDrone, tDroneStateFuncState state) {

    switch (state) {
    case eDrone_state_START:
        DoNotDprintf("DroneStateFuncReset() START");
        StopRenderingThisDrone(pDrone);
        StopProcessingThisDrone(pDrone, 1);
        SemiInitDroneSpec(pDrone);
        BrVector3Copy(&pDrone->actor->t.t.translate.t, &gDrone_path_nodes[pDrone->field_0x8_pathnode_id].position);
        break;
    case eDrone_state_RUN:
        DoNotDprintf("DroneStateFuncReset() RUN");
        if (!gShow_drone_paths) {
            NewDroneState(pDrone,2);
        }
        break;
    case eDrone_state_STOP:
        DoNotDprintf("DroneStateFuncReset() STOP");
        break;
    default:
        break;
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/drone/0044e410_AdvanceDroneSection.c"
#else
// FUNCTION: CARMA2_C 0x0044e410
/* Not static so the C-vs-asm bench in tests/ai_tests.c can call it; the declaration lives in drone.h. */
int C2_HOOK_FASTCALL AdvanceDroneSection(tDrone_spec* pDrone) {
    tDrone_path_node* node;
    tDrone_path_node_section* section;
    int pick;

    if (pDrone->field_0xc < 0) {
        node = &gDrone_path_nodes[pDrone->field_0xa_pathnode_id];
        if (node->count_sections != 0) {
            pick = IRandomBetween(0, node->count_sections - 1);
            pDrone->field_0x10 = &node->sections[pick];
        } else {
            pDrone->field_0x14 = 0;
            pDrone->field_0x10 = 0;
            pDrone->field_0xc = -1;
            pDrone->field_0xa_pathnode_id = -1;
        }
    } else {
        pDrone->field_0xa_pathnode_id = pDrone->field_0xc;
        pDrone->field_0x10 = pDrone->field_0x14;
    }

    section = pDrone->field_0x10;
    if (section != NULL) {
        pDrone->field_0xc = section->node1;
    } else {
        pDrone->field_0xc = -1;
    }
    if (pDrone->field_0xc < 0) {
        return 0;
    }

    node = &gDrone_path_nodes[pDrone->field_0xc];
    if (node->count_sections != 0) {
        pick = IRandomBetween(0, node->count_sections - 1);
        pDrone->field_0x14 = &node->sections[pick];
        pDrone->field_0xe = pDrone->field_0x14->node1;
        return 1;
    }
    pDrone->field_0x14 = 0;
    pDrone->field_0xe = -1;
    return 1;
}
#endif

#ifndef C2_USE_ASM
/* The angle, 0 to 2 pi, of the point (pX, pZ) on a circle with radius pRadius round (0, 0). */
static float DroneAngleOnCorner(double pX, float pZ, float pRadius, float pRadius_squared) {
    double cosine;
    double angle;

    cosine = pX * pRadius / pRadius_squared;
    if (cosine < -1.0) {
        cosine = -1.0;
    }
    if (cosine > 1.0) {
        cosine = 1.0;
    }
    angle = acos(cosine);
    if (pZ < 0.f) {
        angle = 6.283185307179586 - angle;
    }
    return (float)angle;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/drone/0044dac0_CalculateDrivingInfo.c"
#else
// FUNCTION: CARMA2_C 0x0044dac0
/* Works out how a drone takes the corner at the node field_0xc, that it comes to on the section field_0x10 and leaves on
 * field_0x14: the arc of a circle that touches both. The circle is as large as possible, but passes the node itself at most
 * max_deviation away (for cars and trains less when the corner goes up or down too), and starts at most a third of a
 * section away from it. All of it is worked out in the plane of the two sections, turned level. */
static void C2_HOOK_FASTCALL CalculateDrivingInfo(tDrone_spec* pDrone) {
    tDrone_form* form;
    float min_deviation;
    float max_deviation;

    form = pDrone->form;
    if (form->type == kDroneType_plane) {
        min_deviation = 0.1f;
        max_deviation = 3.f;
    } else {
        min_deviation = 0.02f;
        max_deviation = 0.5f;
    }
    pDrone->field_0xe0 = 0.f;
    pDrone->field_0x74 = 0.f;
    pDrone->field_0x68 = 1000.f;
    pDrone->corner_offset = 0.f;

    if (pDrone->field_0x14 != NULL && (form->flags & 0x1)) {
        const br_vector3* corner = &gDrone_path_nodes[pDrone->field_0xc].position;
        br_vector3 to_previous;
        br_vector3 to_next;
        br_vector3 from;
        br_vector3 to;
        br_vector3 normal;
        br_vector3 axis;
        br_angle angle;
        float slope;
        float from_squared;
        float to_squared;

        BrVector3Sub(&to_previous, &gDrone_path_nodes[pDrone->field_0xa_pathnode_id].position, corner);
        BrVector3Sub(&to_next, &gDrone_path_nodes[pDrone->field_0xe].position, corner);

        /* The turn that makes the plane of the corner level. */
        BrVector3Cross(&normal, &to_next, &to_previous);
        if (normal.v[1] < 0.f) {
            BrVector3Negate(&normal, &normal);
        }
        BrVector3Normalise(&normal, &normal);
        BrVector3Set(&axis, -normal.v[2], 0.f, normal.v[0]);
        BrVector3Normalise(&axis, &axis);
        angle = BrRadianToAngle(acos(normal.v[1]));
        slope = BrAngleToRadian(angle);

        if (form->type != kDroneType_plane && form->type != kDroneType_chopper) {
            double steepness = slope;

            if (steepness > 3.141592653589793) {
                steepness = 0.0;
            }
            if (steepness > 1.5707963267948966) {
                steepness = 3.141592653589793 - steepness;
            }
            max_deviation = (float)((1.0 - steepness * 0.6366197723675814) * (max_deviation - min_deviation) + min_deviation);
        }

        BrMatrix34Rotate(&pDrone->field_0x78, angle, &axis);
        BrMatrix34LPInverse(&pDrone->corner_matrix, &pDrone->field_0x78);
        BrMatrix34ApplyV(&from, &to_previous, &pDrone->field_0x78);
        BrMatrix34ApplyV(&to, &to_next, &pDrone->field_0x78);

        from_squared = from.v[0] * from.v[0] + from.v[2] * from.v[2];
        to_squared = to.v[0] * to.v[0] + to.v[2] * to.v[2];
        if (from_squared != 0.f && to_squared != 0.f) {
            br_vector2 turn; /* cosine and sine of the angle between the sections */
            int left_turn;

            BrVector2Set(&turn, from.v[0] * to.v[0] + from.v[2] * to.v[2], to.v[0] * from.v[2] - from.v[0] * to.v[2]);
            BrVector2Normalise(&turn, &turn);
            left_turn = turn.v[1] > 0.f;
            if (!left_turn) {
                turn.v[1] = -turn.v[1];
            }
            if (turn.v[1] >= 0.04f) {
                double tangent; /* of half the angle */
                double reach;
                double offset;
                double radius;
                float to_length;
                float radius_squared;
                br_vector2 centre;
                br_vector2 side;
                float side_length;
                float centre_length;

                reach = (max_deviation * turn.v[0] + max_deviation) / turn.v[1];
                tangent = turn.v[1] / (turn.v[0] + 1.0);
                offset = sqrt((tangent * tangent * max_deviation + 2.0 * reach * tangent - max_deviation) * max_deviation)
                    + tangent * max_deviation + reach;
                pDrone->corner_offset = (float)offset;
                if (offset * offset * 9.0 > from_squared) {
                    pDrone->corner_offset = sqrtf(from_squared) * (1.f / 3.f);
                }
                if (pDrone->corner_offset * pDrone->corner_offset * 9.0 > to_squared) {
                    pDrone->corner_offset = sqrtf(to_squared) * (1.f / 3.f);
                }
                radius = tangent * pDrone->corner_offset;
                pDrone->field_0x68 = (float)radius;

                to_length = sqrtf(to_squared);
                if (left_turn) {
                    pDrone->field_0x54 = (to.v[0] * pDrone->corner_offset - to.v[2] * pDrone->field_0x68) / to_length;
                    pDrone->field_0x58 = (to.v[2] * pDrone->corner_offset + to.v[0] * pDrone->field_0x68) / to_length;
                } else {
                    pDrone->field_0x54 = (to.v[0] * pDrone->corner_offset + to.v[2] * pDrone->field_0x68) / to_length;
                    pDrone->field_0x58 = (to.v[2] * pDrone->corner_offset - to.v[0] * pDrone->field_0x68) / to_length;
                }
                pDrone->left_turn = left_turn;
                BrVector2Set(&centre, pDrone->field_0x54, pDrone->field_0x58);
                centre_length = BrVector2Length(&centre);
                /* The radius that the front wheels of cars steer for: larger where the road is steep. */
                pDrone->h_radius = (float)(centre_length * (sin(slope) * 7.0 + 1.0));
                pDrone->field_0xe8 = pDrone->h_radius;

                /* Where the arc starts and ends, as angles round its centre. */
                radius_squared = (float)(radius * radius);
                BrVector2Set(&side, from.v[0], from.v[2]);
                side_length = BrVector2Length(&side);
                if (side_length > 2.f * BR_SCALAR_EPSILON) {
                    BrVector2Set(&side, side.v[0] / side_length, side.v[1] / side_length);
                } else {
                    BrVector2Set(&side, 1.f, 0.f);
                }
                pDrone->field_0x5c = DroneAngleOnCorner(side.v[0] * pDrone->corner_offset - centre.v[0],
                    side.v[1] * pDrone->corner_offset - centre.v[1], pDrone->field_0x68, radius_squared);
                BrVector2Set(&side, to.v[0], to.v[2]);
                side_length = BrVector2Length(&side);
                if (side_length > 2.f * BR_SCALAR_EPSILON) {
                    BrVector2Set(&side, side.v[0] / side_length, side.v[1] / side_length);
                } else {
                    BrVector2Set(&side, 1.f, 0.f);
                }
                pDrone->field_0x64 = DroneAngleOnCorner(side.v[0] * pDrone->corner_offset - centre.v[0],
                    side.v[1] * pDrone->corner_offset - centre.v[1], pDrone->field_0x68, radius_squared);

                /* A left turn counts up, a right turn down. */
                if (left_turn) {
                    while (pDrone->field_0x64 < pDrone->field_0x5c) {
                        pDrone->field_0x64 = (float)(pDrone->field_0x64 + 6.283185307179586);
                    }
                } else {
                    while (pDrone->field_0x64 > pDrone->field_0x5c) {
                        pDrone->field_0x5c = (float)(pDrone->field_0x5c + 6.283185307179586);
                    }
                }
                pDrone->field_0x60 = pDrone->field_0x5c;
                pDrone->field_0xdc = 1;
            }
        }
    }

    if (form->speed >= 0.f) {
        pDrone->field_0x50 = form->speed;
    } else {
        pDrone->field_0x50 = pDrone->field_0x68 * 0.5f;
        if (pDrone->field_0x50 < form->min_speed) {
            pDrone->field_0x50 = form->min_speed;
        }
        if (pDrone->field_0x50 > form->max_speed) {
            pDrone->field_0x50 = form->max_speed;
        }
    }
    DoNotDprintf("CalculateDrivingInfo called - centre node %d, radius %f, section after corner %p",
        pDrone->field_0xc, pDrone->field_0x68, (void*)pDrone->field_0x10);
}
#endif

typedef enum {
    eDDS_straight_start = 0,
    eDDS_straight_driving = 1,
    eDDS_corner = 2,
} tDrone_driving_state;

/* The three pieces that MoveThisDronePlane and MoveThisDroneCar have in common. */

/* Puts the drone field_0x4c away from the start of its section. */
static void C2_HOOK_FASTCALL PutDroneOnSection(tDrone_spec* pDrone) {
    br_vector3* pos = &pDrone->actor->t.t.translate.t;

    BrVector3Scale(pos, &pDrone->field_0x10->field_0x10, pDrone->field_0x4c);
    BrVector3Accumulate(pos, &gDrone_path_nodes[pDrone->field_0xa_pathnode_id].position);
}

/* Drives along the arc of a corner for pTime seconds, or up to its end (the state is eDDS_straight_start then). Returns the
 * time that it took. pDirection gets the direction to point the drone in: from that of the section before the corner to
 * that of the one after it. */
static float C2_HOOK_FASTCALL MoveDroneRoundCorner(tDrone_spec* pDrone, float pTime, br_vector3* pDirection) {
    br_vector3 pos;
    double angle;
    float used;
    float done;
    int finished;

    finished = 0;
    angle = pTime * pDrone->field_0x48 / pDrone->field_0x68;
    if (pDrone->left_turn) {
        angle = pDrone->field_0x60 + angle;
        if (angle >= pDrone->field_0x64) {
            finished = 1;
            used = (pDrone->field_0x64 - pDrone->field_0x60) * pDrone->field_0x68 / pDrone->field_0x48;
        }
    } else {
        angle = pDrone->field_0x60 - angle;
        if (angle <= pDrone->field_0x64) {
            finished = 1;
            used = (pDrone->field_0x60 - pDrone->field_0x64) * pDrone->field_0x68 / pDrone->field_0x48;
        }
    }
    if (finished) {
        pDrone->field_0x60 = pDrone->field_0x64;
    } else {
        pDrone->field_0x60 = (float)angle;
        used = gDrone_delta_time;
    }

    BrVector3Set(&pos,
        (float)(cos(pDrone->field_0x60) * pDrone->field_0x68 + pDrone->field_0x54),
        0.f,
        (float)(sin(pDrone->field_0x60) * pDrone->field_0x68 + pDrone->field_0x58));
    BrMatrix34ApplyV(&pDrone->actor->t.t.translate.t, &pos, &pDrone->corner_matrix);
    BrVector3Accumulate(&pDrone->actor->t.t.translate.t, &gDrone_path_nodes[pDrone->field_0xc].position);

    done = (pDrone->field_0x60 - pDrone->field_0x5c) / (pDrone->field_0x64 - pDrone->field_0x5c);
    pDrone->field_0xe0 = done;
    pDrone->field_0x74 = done;
    pDirection->v[0] = pDrone->field_0x14->field_0x10.v[0] * done + pDrone->field_0x10->field_0x10.v[0] * (1.f - done);
    pDirection->v[1] = pDrone->field_0x14->field_0x10.v[1] * done + pDrone->field_0x10->field_0x10.v[1] * (1.f - done);
    pDirection->v[2] = pDrone->field_0x14->field_0x10.v[2] * done + pDrone->field_0x10->field_0x10.v[2] * (1.f - done);

    if (finished) {
        /* The next section starts where the arc ends. */
        pDrone->field_0x4c = pDrone->corner_offset;
        pDrone->field_0xdc = eDDS_straight_start;
    }
    return used;
}

/* Drives a straight for pTime_used seconds, or puts the drone at its end when the corner begins (eDDS_corner). */
static void C2_HOOK_FASTCALL MoveDroneAlongStraight(tDrone_spec* pDrone, float pTime_used) {

    if (pDrone->field_0xdc == eDDS_corner) {
        pDrone->field_0x4c = pDrone->field_0x10->field_0x1c - pDrone->corner_offset;
    } else {
        pDrone->field_0x4c = pTime_used * pDrone->field_0x48 + pDrone->field_0x4c;
    }
    PutDroneOnSection(pDrone);
}

#ifdef C2_USE_ASM
#include "asm/game/drone/0044d2a0_MoveThisDronePlane.c"
#else
// FUNCTION: CARMA2_C 0x0044d2a0
/* Moves a plane along its path for the time of a frame. The kind of section decides what speed it goes for: 4 and 5 are
 * flown at two thirds of the top speed and 6 at the lowest one, and only on 2 and 3 it does not brake for the corner. */
void C2_HOOK_FASTCALL MoveThisDronePlane(tDrone_spec* pDrone) {
    tDrone_path_node_section* section;
    tDrone_form* form;
    br_vector3 direction;
    float time_left;
    float used;
    float next_pos;
    float end;
    float target;
    float brake_pos;
    float deceleration;
    float brake_time;
    int brakes;

    DoNotDprintf("MoveThisDronePlane()");
    time_left = gDrone_delta_time;
    while (time_left > gDrone_render_zero) {
        switch (pDrone->field_0xdc) {
        case eDDS_straight_start:
            DoNotDprintf("eDDS_straight_start");
            if (!AdvanceDroneSection(pDrone)) {
                NewDroneState(pDrone, 4);
                return;
            }
            CalculateDrivingInfo(pDrone);
            PointActorAlongThisBloodyVector(pDrone->actor, &pDrone->field_0x10->field_0x04);
            pDrone->field_0xdc = eDDS_straight_driving;
            break;
        case eDDS_straight_driving:
            form = pDrone->form;
            section = pDrone->field_0x10;
            next_pos = time_left * pDrone->field_0x48 + pDrone->field_0x4c;
            switch (section->type) {
            case 4:
            case 5:
                target = form->max_speed * 0.66f;
                break;
            case 6:
                target = form->min_speed;
                break;
            default:
                target = form->max_speed;
                break;
            }
            end = section->field_0x1c - pDrone->corner_offset;
            if (pDrone->field_0x4c >= end) {
                used = gDrone_render_zero;
                pDrone->field_0xdc = eDDS_corner;
            } else if (next_pos > end) {
                if (pDrone->field_0x48 > target) {
                    used = (pDrone->field_0x48 - target) / form->max_acceleration;
                    pDrone->field_0x48 = target;
                } else {
                    used = time_left;
                }
            } else {
                /* Where the plane has to brake to come to the corner with the target speed. */
                brake_pos = end - (pDrone->field_0x48 * pDrone->field_0x48 - target * target) * 0.5f;
                brakes = section->type != 2 && section->type != 3 && pDrone->field_0x48 > target;
                if (brakes && pDrone->field_0x4c >= brake_pos) {
                    deceleration = -((pDrone->field_0x48 * pDrone->field_0x48 - target * target)
                        / (2.f * (section->field_0x1c - pDrone->corner_offset - pDrone->field_0x4c)));
                    brake_time = (pDrone->field_0x48 - target) / -deceleration;
                    if (brake_time > time_left) {
                        used = time_left;
                        pDrone->field_0x48 += deceleration * time_left;
                    } else {
                        used = brake_time;
                        pDrone->field_0x48 = target;
                    }
                } else if (brakes && next_pos > brake_pos) {
                    used = time_left;
                } else if (brakes && form->max_acceleration * (time_left * time_left) * 0.5f
                        + pDrone->field_0x48 * time_left + pDrone->field_0x4c > brake_pos) {
                    used = time_left;
                } else {
                    if (pDrone->field_0x48 > target) {
                        pDrone->field_0x48 -= form->max_acceleration * time_left;
                        if (pDrone->field_0x48 < form->min_speed) {
                            pDrone->field_0x48 = form->min_speed;
                        }
                    } else {
                        pDrone->field_0x48 += form->max_acceleration * time_left;
                        if (pDrone->field_0x48 > form->max_speed) {
                            pDrone->field_0x48 = form->max_speed;
                        }
                    }
                    used = gDrone_delta_time;
                }
            }
            MoveDroneAlongStraight(pDrone, used);
            time_left -= used;
            pDrone->field_0xe4 = pDrone->field_0x48;
            break;
        case eDDS_corner:
            if (pDrone->field_0x68 > gDrone_render_zero) {
                used = MoveDroneRoundCorner(pDrone, time_left, &direction);
                PointActorAlongThisBloodyVector(pDrone->actor, &direction);
                time_left -= used;
            } else {
                pDrone->field_0x4c = 0.f;
                pDrone->field_0xdc = eDDS_straight_start;
            }
            pDrone->field_0xe4 = pDrone->field_0x48;
            break;
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/drone/0044e540_MoveThisDroneCar.c"
#else
// FUNCTION: CARMA2_C 0x0044e540
/* Moves a car or a train along its path for the time of a frame: it speeds up on the straights, and brakes to come to the
 * next corner with the speed that CalculateDrivingInfo found for it (field_0x50). A form with a fixed speed keeps that. */
void C2_HOOK_FASTCALL MoveThisDroneCar(tDrone_spec* pDrone) {
    tDrone_path_node_section* section;
    tDrone_form* form;
    br_vector3 direction;
    float time_left;
    float used;
    float next_pos;
    float end;
    float squares;
    float brake_pos;
    float deceleration;
    float brake_time;
    int brakes;

    DoNotDprintf("MoveThisDroneCar()");
    time_left = gDrone_delta_time;
    while (time_left > gDrone_render_zero) {
        switch (pDrone->field_0xdc) {
        case eDDS_straight_start:
            DoNotDprintf("eDDS_straight_start");
            if (!AdvanceDroneSection(pDrone)) {
                NewDroneState(pDrone, 4);
                return;
            }
            CalculateDrivingInfo(pDrone);
            direction = pDrone->field_0x10->field_0x04;
            if (pDrone->form->flags & 0x10) {
                direction.v[1] = 0.f;
            }
            PointActorAlongThisBloodyVector(pDrone->actor, &direction);
            pDrone->field_0xdc = eDDS_straight_driving;
            break;
        case eDDS_straight_driving:
            form = pDrone->form;
            section = pDrone->field_0x10;
            if (form->speed >= gDrone_render_zero) {
                pDrone->field_0x48 = form->speed;
                pDrone->field_0x50 = form->speed;
            }
            end = section->field_0x1c - pDrone->corner_offset;
            next_pos = time_left * pDrone->field_0x48 + pDrone->field_0x4c;
            if (pDrone->field_0x4c >= end) {
                used = gDrone_render_zero;
                pDrone->field_0xdc = eDDS_corner;
                if (pDrone->field_0x48 > pDrone->field_0x50) {
                    pDrone->field_0x48 = pDrone->field_0x50;
                }
            } else if (next_pos > end) {
                if (pDrone->field_0x48 > pDrone->field_0x50) {
                    used = pDrone->field_0x48 - pDrone->field_0x50;
                    pDrone->field_0x48 = pDrone->field_0x50;
                } else {
                    used = time_left;
                }
            } else if (form->speed >= gDrone_render_zero) {
                used = time_left;
            } else {
                squares = pDrone->field_0x48 * pDrone->field_0x48 - pDrone->field_0x50 * pDrone->field_0x50;
                brakes = pDrone->field_0x48 > pDrone->field_0x50;
                /* Where the car has to brake to come to the corner with the speed for it. */
                brake_pos = end - squares * 0.5f;
                if (brakes && pDrone->field_0x4c >= brake_pos) {
                    deceleration = -(squares / (2.f * (end - pDrone->field_0x4c)));
                    brake_time = (pDrone->field_0x48 - pDrone->field_0x50) / -deceleration;
                    if (brake_time > time_left) {
                        used = time_left;
                        pDrone->field_0x48 += deceleration * time_left;
                    } else {
                        used = brake_time;
                        pDrone->field_0x48 = pDrone->field_0x50;
                    }
                } else if (brakes && next_pos > brake_pos) {
                    used = time_left;
                } else if (brakes && form->max_acceleration * (time_left * time_left) * 0.5f
                        + pDrone->field_0x48 * time_left + pDrone->field_0x4c > brake_pos) {
                    used = time_left;
                } else {
                    pDrone->field_0x48 += form->max_acceleration * time_left;
                    if (pDrone->field_0x48 > form->max_speed) {
                        pDrone->field_0x48 = form->max_speed;
                    }
                    used = gDrone_delta_time;
                }
            }
            MoveDroneAlongStraight(pDrone, used);
            time_left -= used;
            pDrone->field_0xe4 = pDrone->field_0x48;
            break;
        case eDDS_corner:
            if (pDrone->field_0x68 > gDrone_render_zero) {
                used = MoveDroneRoundCorner(pDrone, time_left, &direction);
                if (pDrone->form->flags & 0x10) {
                    direction.v[1] = 0.f;
                }
                PointActorAlongThisBloodyVector(pDrone->actor, &direction);
                time_left -= used;
            } else {
                pDrone->field_0x4c = 0.f;
                pDrone->field_0xdc = eDDS_straight_start;
            }
            pDrone->field_0xe4 = pDrone->field_0x48;
            break;
        }
    }
}
#endif

void C2_HOOK_FASTCALL InitDroneDrivingInfo(tDrone_spec* pDrone) {

    pDrone->field_0xdc = 0;
    pDrone->field_0xe4 = 0.f;
    pDrone->field_0x48 = 0.f;
    pDrone->field_0x4c = 0.f;
}

void C2_HOOK_FASTCALL PossiblyPipeDroneMovement(tDrone_spec* pDrone) {

    switch (pDrone->field_0xdc) {
    case 1:
        PipeSingleDroneStraightPos(pDrone,
            pDrone->field_0x10,
            DRScalarToU16(pDrone->field_0x48, -500.f, 500.f),
            DRScalarToU16(pDrone->field_0x4c, 0.f, 255.f));
        break;
    case 2:
        PipeDroneMatrix(pDrone);
        break;
    default:
        PDEnterDebugger("Keith");
        break;
    }
}

#ifdef C2_USE_ASM
#include "asm/game/drone/0044d1d0_DroneStateFuncControlledMovement.c"
#else
// FUNCTION: CARMA2_C 0x0044d1d0
void C2_HOOK_FASTCALL DroneStateFuncControlledMovement(tDrone_spec* pDrone, tDroneStateFuncState state) {

    switch (state) {
    case eDrone_state_START:
        DoNotDprintf("DroneStateFuncControlledMovement() START");
        InitDroneDrivingInfo(pDrone);
        break;
    case eDrone_state_RUN:
        DoNotDprintf("DroneStateFuncControlledMovement() RUN");
        if (pDrone->field_0x44) {
            if (pDrone->form->type == kDroneType_plane) {
                MoveThisDronePlane(pDrone);
            } else {
                MoveThisDroneCar(pDrone);
            }
            PossiblyPipeDroneMovement(pDrone);
            return;
        }
        break;
    default:
        DoNotDprintf("DroneStateFuncControlledMovement() DEFAULT");
        break;
    }
}
#endif

// FUNCTION: CARMA2_HW 0x0044eb70
void C2_HOOK_FASTCALL DroneStateFuncPhysicsActive(tDrone_spec* pDrone, tDroneStateFuncState state) {

    if (state != eDrone_state_RUN) {
        return;
    }
    DoNotDprintf("DroneStateFuncPhysicsActive() RUN");
    if (pDrone->field_0x44) {
        if (!(pDrone->form->flags & 0x4)) {
            return;
        }
        if (pDrone->field_0x45) {
            return;
        }
    }
    if (!(pDrone->form->flags & 0x2)) {
        return;
    }
    PHILRemoveObject(&pDrone->collision_info);
    pDrone->collision_info.field_0x1a0 = 0x100000;
    PHILSetObjectProperty(&pDrone->collision_info, 3, 1);
    pDrone->field_0x5d4 = NULL;
    NewDroneState(pDrone, 1);
}

#ifdef C2_USE_ASM
#include "asm/game/drone/0044ec50_DroneStateFuncStationaryPassive.c"
#else
// FUNCTION: CARMA2_C 0x0044ec50
void C2_HOOK_FASTCALL DroneStateFuncStationaryPassive(tDrone_spec* pDrone, tDroneStateFuncState state) {

    if (state != eDrone_state_RUN) {
        return;
    }
    DoNotDprintf(" DRONE PATHS");
    if (pDrone->field_0x44) {
        if (!(pDrone->form->flags & 0x4)) {
            return;
        }
        if (pDrone->field_0x45) {
            return;
        }
    }
    if (!(pDrone->form->flags & 0x2)) {
        return;
    }
    DoNotDprintf("naryPassive() RUN", pDrone->id, pDrone->current_state, 1);
    if (pDrone->current_state != 1) {
        if (gDrone_state_functions[pDrone->current_state] != NULL) {
            gDrone_state_functions[pDrone->current_state](pDrone, eDrone_state_STOP);
        }
        pDrone->time_last_munge = gTime_stamp_for_this_munging;
        pDrone->prev_states[1] = pDrone->prev_states[0];
        pDrone->prev_states[0] = pDrone->current_state;
        pDrone->current_state = 1;
        if (gDrone_state_functions[1] != NULL) {
            gDrone_state_functions[1](pDrone, eDrone_state_START);
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x0044ca90
int C2_HOOK_FASTCALL DroneCarWithinRenderingDistance(const br_vector3* pPos) {

    return fabsf(gRender_bounds_centre.v[0] - pPos->v[0]) < 15.f
        && fabsf(gRender_bounds_centre.v[1] - pPos->v[1]) < 12.f
        && fabsf(gRender_bounds_centre.v[2] - pPos->v[2]) < 15.f;
}

// FUNCTION: CARMA2_HW 0x0044cae0
int C2_HOOK_FASTCALL DronePlaneWithinRenderingDistance(const br_vector3* pPos) {

    return fabsf(gRender_bounds_centre.v[0] - pPos->v[0]) < 40.f
           && fabsf(gRender_bounds_centre.v[1] - pPos->v[1]) < 30.f
           && fabsf(gRender_bounds_centre.v[2] - pPos->v[2]) < 40.f;
}

// FUNCTION: CARMA2_HW 0x0044cb30
int C2_HOOK_FASTCALL DroneTrainWithinRenderingDistance(const br_vector3* pPos) {

    return fabsf(gRender_bounds_centre.v[0] - pPos->v[0]) < 50.f
           && fabsf(gRender_bounds_centre.v[1] - pPos->v[1]) < 20.f
           && fabsf(gRender_bounds_centre.v[2] - pPos->v[2]) < 50.f;

}

// FUNCTION: CARMA2_HW 0x0044cb80
int C2_HOOK_FASTCALL DroneCarWithinProcessingDistance(const br_vector3* pPos) {

    return fabsf(gRender_bounds_centre.v[0] - pPos->v[0]) < 18.f
           && fabsf(gRender_bounds_centre.v[1] - pPos->v[1]) < 13.f
           && fabsf(gRender_bounds_centre.v[2] - pPos->v[2]) < 18.f;
}

// FUNCTION: CARMA2_HW 0x0044cbd0
int C2_HOOK_FASTCALL DronePlaneWithinProcessingDistance(const br_vector3* pPos) {

    return fabsf(gRender_bounds_centre.v[0] - pPos->v[0]) < 43.f
           && fabsf(gRender_bounds_centre.v[1] - pPos->v[1]) < 31.f
           && fabsf(gRender_bounds_centre.v[2] - pPos->v[2]) < 43.f;
}

// FUNCTION: CARMA2_HW 0x0044cc20
int C2_HOOK_FASTCALL DroneTrainWithinProcessingDistance(const br_vector3* pPos) {

    return fabsf(gRender_bounds_centre.v[0] - pPos->v[0]) < 43.f
           && fabsf(gRender_bounds_centre.v[1] - pPos->v[1]) < 31.f
           && fabsf(gRender_bounds_centre.v[2] - pPos->v[2]) < 43.f;

}

#ifdef C2_USE_ASM
#include "asm/game/drone/00451bd0_CalcRenderBoundsCentre.c"
#else
// FUNCTION: CARMA2_C 0x00451bd0
void C2_HOOK_FASTCALL CalcRenderBoundsCentre(void) {
    br_vector3 tv;

    BrVector3Negate(&tv, (br_vector3 *) gCamera_to_world.m[2]);
    BrVector3Normalise(&tv, &tv);
    BrVector3Scale(&tv, &tv, 5.f);
    BrVector3Add(&gRender_bounds_centre, (br_vector3 *) gCamera_to_world.m[3], &tv);
}
#endif

// FUNCTION: CARMA2_HW 0x0044cfd0
void C2_HOOK_FASTCALL PipeDroneMatrix(tDrone_spec* pDrone) {
    tCompressed_matrix34 compressed_mat;
    br_scalar radius;
    br_scalar speed;

    BrVector3Set(&compressed_mat.m[0],
        DRScalarToU16(pDrone->actor->t.t.mat.m[0][0], -1.f, 1.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[0][1], -1.f, 1.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[0][2], -1.f, 1.f));
    BrVector3Set(&compressed_mat.m[1],
        DRScalarToU16(pDrone->actor->t.t.mat.m[1][0], -1.f, 1.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[1][1], -1.f, 1.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[1][2], -1.f, 1.f));
    BrVector3Set(&compressed_mat.m[2],
        DRScalarToU16(pDrone->actor->t.t.mat.m[2][0], -1.f, 1.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[2][1], -1.f, 1.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[2][2], -1.f, 1.f));
    BrVector3Set(&compressed_mat.m[3],
        DRScalarToU16(pDrone->actor->t.t.mat.m[3][0], -1000.f, 1000.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[3][1], -1000.f, 1000.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[3][2], -1000.f, 1000.f));

    radius = MIN(pDrone->h_radius, 100.f);
    speed = pDrone->left_turn ? pDrone->field_0x48 : -pDrone->field_0x48;
    PipeSingleDroneCornerPos(pDrone, DRScalarToU16(speed, -500.f, 500.f), DRScalarToU16(pDrone->field_0x74, 0.f, 1.f), DRScalarToU16(radius, 0.f, 100.f), &compressed_mat);
}

// FUNCTION: CARMA2_HW 0x00452680
int C2_HOOK_FASTCALL OKToViewDrones(void) {
    return 0;
}

// FUNCTION: CARMA2_HW 0x00452690
br_matrix34* C2_HOOK_FASTCALL GetCurrentViewDroneMat(void) {
    return &gDrone_specs[gCurrent_selected_drone].actor->t.t.mat;
}

// FUNCTION: CARMA2_HW 0x00451810
void C2_HOOK_FASTCALL StartRenderingThisDrone(tDrone_spec* pDrone) {

    if (pDrone->actor->render_style == BR_RSTYLE_FACES) {
        return;
    }
    if (gShow_drone_paths && pDrone->actor->render_style == BR_RSTYLE_BOUNDING_FACES) {
        return;
    }
    if (gShow_drone_paths || (pDrone->field_0x44 && gCount_rendered_drones < 10)) {

        DoNotDprintf("START RENDERING: %d", pDrone->id);
        gCount_rendered_drones += 1;
        pDrone->actor->render_style = BR_RSTYLE_FACES;
        PipeSingleDroneRender(pDrone, 1);
    } else {
        NewDroneState(pDrone,1);
    }
}

// FUNCTION: CARMA2_HW 0x004526c0
br_vector3* C2_HOOK_FASTCALL GetCurrentViewDroneDirection(void) {

    StartRenderingThisDrone(&gDrone_specs[gCurrent_selected_drone]);
    if (BrVector3LengthSquared(&gDrone_specs[gCurrent_selected_drone].field_0x18) > gDrone_render_zero) {
        return &gDrone_specs[gCurrent_selected_drone].field_0x18;
    } else {
        return &gDefault_drone_direction;
    }
}

// FUNCTION: CARMA2_HW 0x00452410
void C2_HOOK_FASTCALL MoveMyDroneBaby(tPhysics_object* pObject, undefined4 pArg2) {
    tDrone_spec* pDrone;

    pDrone = (tDrone_spec*)pObject->owner;
    DoNotDprintf("MoveMyDroneBaby(): Drone %d, State %d", pDrone->id, pDrone->current_state);
}

// DoNotDprintf

// CrappyLittleVector3DPrintf

// CrappyLittleDrivingStateInfoDprintf

// DroneStraightestArcForCorner2D

// OpenDroneFile

// LoadDroneTypeInfo

// ReallyRemoveDroneFromPHIL

// RemoveDroneFromPHIL

// InitDroneCollisionObject

// ReallyAddDroneToPHIL

// AddDroneToPHIL

// PreprocessDronePaths

// LinkyCallback

// LinkDroneActorsToModelsAndSetRenderStyle

// LoadDroneActorsModels

// ReadPastBoundsShapesHeader

// ReadPastThisLine

// MatchFGType

// GetAxisFromString

// GetSpeedControlFromString

// MrFindy

// FindDroneChildActor

// GetReversenessFromString

// LoadFunksAndGrooves

// LoadDrone

// CalculateDrivingInfo

// PauseDroneState

// UnPauseDroneState

// NewDroneState

// ResetDroneCrushyModel

// ResetDroneModel

// DroneCarWithinRenderingDistance

// DronePlaneWithinRenderingDistance

// DroneTrainWithinRenderingDistance

// SemiInitDroneSpec

// InitDroneSpec

// ChooseNextNode

// DroneOrientationChanged

// DroneyObjectInSensiblePlace

// StopRenderingThisDrone

// StopProcessingThisDrone

// StartRenderingThisDrone

// CheckDroneInSensiblePlaceBeforeStartingToProcessTheCuntingThing

// StartProcessingThisDrone

// DroneCarWithinProcessingDistance

// DronePlaneWithinProcessingDistance

// DroneTrainWithinProcessingDistance

// CalcRenderBoundsCentre

// DoDroneDistanceChecks

// DoDroneFunkyGroovyThings

// ProcessThisDrone

// DroneStateFuncReset

// InitDroneDrivingInfo

// MoveThisDronePlane

// MoveThisDroneCar

// PipeDroneMatrix

// PossiblyPipeDroneMovement

// DroneStateFuncControlledMovement

// DoDroneHaltingStuff

// DroneStateFuncPhysicsActive

// DroneStateFuncStationaryPassive

// GetNewCrushyModelForDrone

// FUNCTION: CARMA2_HW 0x0044ed00
int C2_HOOK_FASTCALL GetDronesOn(void) {
    return !gTraffic_disabled;
}

// FUNCTION: CARMA2_HW 0x0044ecf0
void C2_HOOK_FASTCALL SetTrafficOn(int pTraffic_on) {
    gTraffic_disabled = !pTraffic_on;
}

// OtherPerambulatoryInstasificationIsEnablificated

// LoadPanGameDroneInfo

// InitDrones

// DisposeDronesRaceStuff

// LoadPerRaceDroneStuff

// GetDroneCrushData

// AllocateAndInitDrones

// LoadInDronePaths

// FUNCTION: CARMA2_HW 0x004512d0
void C2_HOOK_FASTCALL DronePreCollisionStuff(void) {
    gFrame += 1;
    gINT_00681fb0 = 0;
}

// DoDronePerGameFrameStuff

// FUNCTION: CARMA2_HW 0x00452230
int C2_HOOK_FASTCALL MyDroneHathCollideth(tPhysics_object* pObject, tPhysics_object* pOther) {
    tDrone_spec* pDrone;

    DoNotDprintf("MyDroneHathCollideth(): PHIL called a bloody callback. Rejoice!");
    pDrone = (tDrone_spec*)pObject->owner;
    pObject->disable_move_rotate = 0;
    pObject->field_0xed = 1;
    pObject->field_0x1a0 = 0x200000;
    pObject->v.v[0] = pDrone->field_0x18.v[0];
    pObject->v.v[1] = pDrone->field_0x18.v[1];
    pObject->v.v[2] = pDrone->field_0x18.v[2];
    PHILMakeObjectActive(pObject, NULL, NULL, 1);
    PHILSetObjectProperty(pObject, 3, 0);
    if ((pOther != NULL && pOther->owner != NULL && pOther->flags_0x238 == 1)
            || (pOther->flags_0x238 == 0x20
                && (gMutant_tail_state == 2 || GetTotalTime() - gINT_00705b70 < 0x1d4c))) {
        ((tDrone_spec*)pObject->owner)->field_0x5d4 = (tCar_spec*)pOther->owner;
    } else if (pOther != NULL && pOther->flags_0x238 == 0x40) {
        /* flags 0x40: the owner is a tShit_mine; x86 +0x30 is its laying car (field_0x30), not tDrone_spec::time_last_munge */
        ((tDrone_spec*)pObject->owner)->field_0x5d4 = ((tShit_mine*)pOther->owner)->field_0x30;
    }
    NewDroneState((tDrone_spec*)pObject->owner, 3);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00452360
int C2_HOOK_FASTCALL MyDroneHathHalteth(tPhysics_object* pObject) {
    tDrone_spec* pDrone;

    pDrone = (tDrone_spec*)pObject->owner;
    DoNotDprintf("MyDroneHathHalteth(): PHIL called a bloody callback. Rejoice!");
    pDrone->collision_info.field_0x1a0 = 0x100000;
    PHILSetObjectProperty(&pDrone->collision_info, 3, 1);
    pDrone->field_0x5d4 = NULL;
    NewDroneState((tDrone_spec*)pObject->owner, 4);
    return 1;
}

// MoveMyDroneBaby

// DroneLookWhereYoureGoingYouBlindCunt

// OKToViewDrones

// GetCurrentViewDroneMat

// GetCurrentViewDroneDirection

// ApplyDroneRender2

// ApplyDroneStraightPos2

// ApplyDroneCornerPos2

// ReallocModelFacesAndVertices

// CalcNFacesAndVerticesInEditModel

// InitialiseEditModelsEtc

// UpdateEditModels

// FUNCTION: CARMA2_HW 0x004525d0
void C2_HOOK_FASTCALL SelectNextDrone(void) {
    char text[64];

    gCurrent_selected_drone++;
    if (gCurrent_selected_drone >= gCount_drones) {
        gCurrent_selected_drone = 0;
    }
    sprintf(text, "Drone %d", gCurrent_selected_drone);
    NewTextHeadupSlot(4, 0, 3000, -1, text);
}

// FUNCTION: CARMA2_HW 0x00452620
void C2_HOOK_FASTCALL SelectPreviousDrone(void) {
    char text[64];

    if (gCount_drones != 0) {
        gCurrent_selected_drone--;
        if (gCurrent_selected_drone < 0) {
            gCurrent_selected_drone = gCount_drones - 1;
        }
    }
    sprintf(text, "Drone %d", gCurrent_selected_drone);
    NewTextHeadupSlot(4, 0, 3000, -1, text);
}

#ifdef C2_USE_ASM
#include "asm/game/drone/004532e0_SelectNearestDrone.c"
#else
// FUNCTION: CARMA2_C 0x004532e0
void C2_HOOK_FASTCALL SelectNearestDrone(void) {
    float closest_distance;
    int nearest_index;
    int i;

    closest_distance = 3.4028235e+38f;
    nearest_index = 0;
    if (gCount_drones > 0) {
        br_vector3* car_position = &gProgram_state.current_car.car_master_actor->t.t.translate.t;

        for (i = 0; i < gCount_drones; i++) {
            br_vector3* drone_position = &gDrone_specs[i].actor->t.t.translate.t;
            float delta[3];
            float distance;

            delta[0] = car_position->v[0] - drone_position->v[0];
            delta[1] = car_position->v[1] - drone_position->v[1];
            delta[2] = car_position->v[2] - drone_position->v[2];
            distance = delta[1] * delta[1] + delta[0] * delta[0] + delta[2] * delta[2];
            if (distance < closest_distance) {
                nearest_index = i;
                closest_distance = distance;
            }
        }
    }
    if (closest_distance < gDrone_select_max_distance_squared) {
        if (gSelected_drone_path_index >= 0) {
            gDrone_specs[gSelected_drone_path_index].actor->render_style = BR_RSTYLE_FACES;
        }
        gSelected_drone_path_index = nearest_index;
        sprintf(gDrone_selection_buffer, "Selected drone #%d", nearest_index);
        NewTextHeadupSlot(4, 0, 3000, -1, gDrone_selection_buffer);
        for (i = 0; i < gCount_drone_forms; i++) {
            if (gDrone_specs[gSelected_drone_path_index].form == &gDrone_forms[i]) {
                gSelected_drone_form_index = i;
                return;
            }
        }
    } else {
        NewTextHeadupSlot(4, 0, 3000, -1, "No drones close enough");
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/drone/00453460_ShowDronePaths.c"
#else
// FUNCTION: CARMA2_C 0x00453460
void C2_HOOK_FASTCALL ShowDronePaths(void) {
    tDrone_spec* drone;

    if (gSelected_drone_path_index >= 0) {
        gDrone_specs[gSelected_drone_path_index].actor->render_style = 4;
        gSelected_drone_path_index = -1;
    }
    if (!gShow_drone_paths) {
        if (!InitialiseEditModelsEtc()) {
            NewTextHeadupSlot(4, 0, 5000, -1, "Drone Path Error - Can't allocate actors/models");
            return;
        }
        gShow_drone_paths = 1;
        PutOpponentsInNeutral();
        for (drone = gDrone_specs; drone < gDrone_specs + gCount_drones; drone++) {
            if (drone->field_0x44) {
                drone->field_0x44 = 0;
                gCount_active_drones--;
                if (drone->actor->render_style == 4) {
                    DoNotDprintf("STOP RENDERING: %d", drone->id);
                    gCount_rendered_drones--;
                    drone->actor->render_style = 1;
                    PipeSingleDroneRender(drone, 0);
                }
                PHILRemoveObject(&drone->collision_info);
                if (gDrone_state_functions[drone->current_state] != NULL) {
                    gDrone_state_functions[drone->current_state](drone, 2);
                }
                DoNotDprintf("PROCESSING OFF: Frame %d, Drone %d, state %d", gFrame, drone->id, drone->current_state);
                CrappyLittleVector3DPrintf("     Pos", (br_vector3*)&drone->actor->t.t.mat.m[3]);
            }
            DoNotDprintf("NewDroneState() Drone %d, Current state %d, New state %d", drone->id, drone->current_state, 1);
            if (drone->current_state != 1) {
                if (gDrone_state_functions[drone->current_state] != NULL) {
                    gDrone_state_functions[drone->current_state](drone, eDrone_state_STOP);
                }
                drone->time_last_munge = gTime_stamp_for_this_munging;
                drone->prev_states[1] = drone->prev_states[0];
                drone->prev_states[0] = drone->current_state;
                drone->current_state = 1;
                if (gDrone_state_functions[eDrone_state_RUN] != NULL) {
                    gDrone_state_functions[eDrone_state_RUN](drone, eDrone_state_START);
                }
            }
        }
        NewTextHeadupSlot(4, 0, 3000, -1, "Showing Drone Paths");
        SelectNearestDrone();
    } else {
        NewTextHeadupSlot(4, 0, 3000, -1, "Already Showing Drone Paths");
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/drone/00452430_DronePhysicsWarning.c"
#else
// FUNCTION: CARMA2_C 0x00452430
void C2_HOOK_FASTCALL DronePhysicsWarning(tPhysics_object* pObject) {
    volatile br_actor* actor;
    tDrone_spec* pDrone;
    volatile br_vector3 matrix_to_actor;
    volatile br_vector3 alleged_current_v;

    pDrone = (tDrone_spec*)pObject->owner;
    matrix_to_actor.v[0] = pObject->actor->t.t.mat.m[3][0] - pObject->transform_matrix.m[3][0];
    matrix_to_actor.v[1] = pObject->actor->t.t.mat.m[3][1] - pObject->transform_matrix.m[3][1];
    matrix_to_actor.v[2] = pObject->actor->t.t.mat.m[3][2] - pObject->transform_matrix.m[3][2];

    DoNotDprintf("************");
    DoNotDprintf("%d: DRONE PHYSICS WARNING - Drone index %d", gFrame, pDrone->id);
    DoNotDprintf("guilty length %f", sqrt(matrix_to_actor.v[0] * matrix_to_actor.v[0]
        + matrix_to_actor.v[1] * matrix_to_actor.v[1]
        + matrix_to_actor.v[2] * matrix_to_actor.v[2]));
    DoNotDprintf("State %d, last state %d, last last state %d", pDrone->current_state, pDrone->prev_states[0], pDrone->prev_states[1]);
    if (pObject->actor == pDrone->actor) {
        DoNotDprintf("Object and drone actors are the same thing. OK.");
    } else {
        DoNotDprintf("FUCKING HELL! Object and drone actors differ!");
    }
    actor = pObject->actor;
    alleged_current_v.v[0] = actor->t.t.mat.m[3][0] - ((volatile tDrone_spec*)pDrone)->pos.v[0];
    alleged_current_v.v[1] = actor->t.t.mat.m[3][1] - ((volatile tDrone_spec*)pDrone)->pos.v[1];
    alleged_current_v.v[2] = actor->t.t.mat.m[3][2] - ((volatile tDrone_spec*)pDrone)->pos.v[2];
    DoNotDprintf("%d: %s: %3.3f, %3.3f, %3.3f", gFrame, "Object matrix-to-actor v",
        matrix_to_actor.v[0], matrix_to_actor.v[1], matrix_to_actor.v[2]);
    DoNotDprintf("%d: %s: %3.3f, %3.3f, %3.3f", gFrame, "Alleged current_v",
        alleged_current_v.v[0], alleged_current_v.v[1], alleged_current_v.v[2]);
    DoNotDprintf("%d: %s: %3.3f, %3.3f, %3.3f", gFrame, "Drone spec current_v",
        pDrone->field_0x18.v[0], pDrone->field_0x18.v[1], pDrone->field_0x18.v[2]);
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/drone/00453050_WriteOutDronePaths.c"
#else
// FUNCTION: CARMA2_C 0x00453050
void C2_HOOK_FASTCALL WriteOutDronePaths(void) {
    volatile int node_index;
    int section_index;
    int path_index;
    char filename[16];
    char path[256];
    FILE* file;

    if (!gDrone_path_output_ready) {
        path_index = 0;
        sprintf(filename, "DPATH%0.3d.TXT", path_index);
        PathCat(path, gApplication_path, filename);
        file = DRfopen(path, "r+");
        while (file != NULL) {
            PFfclose(file);
            path_index++;
            sprintf(filename, "DPATH%0.3d.TXT", path_index);
            PathCat(path, gApplication_path, filename);
            file = DRfopen(path, "r+");
        }
        gDrone_path_output_ready = 1;
        strcpy(gDrone_path_output_name, path);
    }

    file = DRfopen(gDrone_path_output_name, "wt");
    if (file != NULL) {
        fprintf(file, "%s\n", "START OF DRONE PATHS");
        fprintf(file, "\n%-3d   // version\n", 2);
        fprintf(file, "%-3d   // n_nodes\n", gCount_drone_path_nodes);
        for (node_index = 0; node_index < gCount_drone_path_nodes; node_index++) {
            tDrone_path_node* node;

            node = &gDrone_path_nodes[node_index];
            fprintf(file, "\t\n// %d:\n", node_index);
            fprintf(file, "\t%.3f, %.3f, %.3f\n",
                (double)node->position.v[0],
                (double)node->position.v[1],
                (double)node->position.v[2]);
            fprintf(file, "\t%s\n", node->type >= 0 ? gDrone_forms[node->type].name : "NONE");
            fprintf(file, "\t%d\n", node->field_0x12e);
            fprintf(file, "\t%d\n", node->count_sections);
            for (section_index = 0; section_index < node->count_sections; section_index++) {
                tDrone_path_node_section* section;

                section = &node->sections[section_index];
                fprintf(file, "\t\t%d, %d, %d, %d\n",
                    section->node1,
                    (tU16)section->node2,
                    section->type,
                    section->field_0x21);
            }
        }
        fprintf(file, "\n%s\n", "END OF DRONE PATHS");
        PFfclose(file);
    } else {
        PDFatalError("Unable to open drone path output file");
    }
}
#endif
// FUNCTION: CARMA2_HW 0x004525c0
void C2_HOOK_FASTCALL DroneNoOp(void) {
}

// FUNCTION: CARMA2_HW 0x00452f40
void C2_HOOK_FASTCALL FUN_00452f40(br_model* pModel, int pFace_count, int pVertex_count) {
    br_vertex* new_vertices;
    br_face* new_faces;
    int vertex_size;
    int face_size;
    int offset;
    int i;

    vertex_size = pVertex_count * sizeof(br_vertex);
    new_vertices = BrResAllocate(pModel, vertex_size, BR_MEMORY_VERTICES);
    BrBlockFill((br_uint_32*)new_vertices, 0, vertex_size / sizeof(br_uint_32));
    if (pModel->nvertices != 0) {
        i = 0;
        offset = 0;
        while (i < (pModel->nvertices < pVertex_count ? pModel->nvertices : pVertex_count)) {
            memcpy(&new_vertices[i], &pModel->vertices[i], sizeof(br_vertex));
            i++;
            offset += sizeof(br_vertex);
        }
        BrResRemove(pModel->vertices);
        BrResFree(pModel->vertices);
    }
    pModel->nvertices = (br_uint_16)pVertex_count;
    pModel->vertices = new_vertices;

    face_size = pFace_count * sizeof(br_face);
    new_faces = BrResAllocate(pModel, face_size, BR_MEMORY_FACES);
    BrBlockFill((br_uint_32*)new_faces, 0, face_size / sizeof(br_uint_32));
    if (pModel->nfaces != 0) {
        i = 0;
        offset = 0;
        while (i < (pModel->nfaces < pFace_count ? pModel->nfaces : pFace_count)) {
            memcpy(&new_faces[i], &pModel->faces[i], sizeof(br_face));
            i++;
            offset += sizeof(br_face);
        }
        BrResRemove(pModel->faces);
        BrResFree(pModel->faces);
    }
    pModel->nfaces = (br_uint_16)pFace_count;
    pModel->faces = new_faces;
}
