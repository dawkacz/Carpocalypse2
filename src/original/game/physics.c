#include "physics.h"

#include "collision_debug.h"
#include "pedestrn.h"

#include "crush.h"
#include "smashing.h"

#include "car.h"
#include "errors.h"
#include "globvars.h"
#include "globvrpb.h"
#include "loading.h"
#include "netgame.h"
#include "opponent.h"
#include "piping.h"
#include "platform.h"
#include "powerups.h"

#include "raycast.h"

#include "sound.h"
#include "spark.h"
#include "utility.h"
#include "world.h"
#include "finteray.h"

#include <brender/brender.h>

extern const br_scalar gFLOAT_005899a8;
extern const double gDouble_005899b0;
extern const double gDOUBLE_0058a770;

extern br_quat* C2_HOOK_CDECL BrQuatNormalise(br_quat* q, const br_quat* qq);
extern br_matrix34* C2_HOOK_CDECL BrQuatToMatrix34(br_matrix34* mat, const br_quat* q);

#include <stdarg.h>

extern const br_scalar gFLOAT_005899a0;
extern const br_scalar gFLOAT_005899a4;

#ifdef CARPOCALYPSE2_MATCHING
#if defined(_MSC_VER)
#define C2_MATCHING_INLINE __inline
#else
#define C2_MATCHING_INLINE inline
#endif
#else
#define C2_MATCHING_INLINE
#endif
#include "c2_stdlib.h"
#include "c2_string.h"

#include "carpocalypse2_macros.h"
#include "c2_math.h"

typedef struct {
    int count;
    tCollision_contact* data;
    undefined field_0x8[0x14 - 0x8];
    br_scalar* field_0x14;
    br_scalar* field_0x18;
} tPhysics_group_data;

/* defined further down (joint rows for MoveJointedObject) */
int C2_HOOK_FASTCALL FUN_004b8350(tPhysics_object* pObject, tCollision_contact* pContacts);


extern const br_scalar gFLOAT_0058a3f8;
extern const br_scalar gFLOAT_0058a40c;
extern const br_scalar gFLOAT_0058a8b8;
extern const double gDOUBLE_0058a8c0;

// GLOBAL: CARMA2_HW 0x00589954
const br_scalar gFLOAT_00589954 = 0.0f;

// GLOBAL: CARMA2_HW 0x0058a414
const br_scalar gFLOAT_0058a414 = 39.2699089050293f; /* exact original value (was 39.2699f) */

// GLOBAL: CARMA2_HW 0x0058a420
const br_scalar gFLOAT_0058a420 = 78.5398178100586f; /* exact original value (was 78.5398f) */

#define PHYSICS_BUFFER_PART_SIZE 40000
#define PHYSICS_BUFFER_OTHER_SIZE 50000
#include "physics.h"

// count

// DrMatrix34ApplyLPInverse

// AddObjectWallForce

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL BoundsOverlapTest__finteray(br_bounds* b1, br_bounds* b2);
extern br_actor* C2_HOOK_CDECL BrActorAllocate();
extern void C2_HOOK_CDECL BrMatrix34ApplyV();
extern void C2_HOOK_CDECL BrMatrix34Copy();
extern void C2_HOOK_CDECL BrMatrix34LPInverse();
extern void C2_HOOK_CDECL BrMatrix34LPNormalise();
extern void C2_HOOK_CDECL BrMatrix34Mul();
extern void C2_HOOK_CDECL BrMatrix34PostTranslate();
extern void C2_HOOK_CDECL BrMatrix34Pre();
extern void C2_HOOK_CDECL BrMatrix34PreTranslate();
extern void C2_HOOK_CDECL BrMatrix34Rotate();
extern void C2_HOOK_CDECL BrMatrix34TApplyV();
extern void* C2_HOOK_CDECL BrMemAllocate();
extern void C2_HOOK_CDECL BrMemFree();
extern void C2_HOOK_CDECL BrVector3SetFloat();
extern void C2_HOOK_FASTCALL CapOmega(tPhysics_object* pObject);
extern void C2_HOOK_FASTCALL CheckForObjectHierachyTouchingObjectList(tPhysics_object* pObject, tPhysics_object* pList, tPhysics_object* pList_original);
extern void C2_HOOK_FASTCALL ClearPhysicsScratchSpace(void);
extern void C2_HOOK_FASTCALL DrMatrix34ApplyLPInverse(br_vector3* pDest, const br_vector3* pOrigin, const br_matrix34* pMatrix);
extern tPhysicsError C2_HOOK_FASTCALL FUN_00422400(tCollision_shape_polyhedron_data* pPolyhedron, int* pVertex_indices, br_model* pModel, int pCount_vertices);
extern int C2_HOOK_FASTCALL FUN_004228b0(tPhysics_object* pObject, void* pCollision_buffer, int pIndex);
extern void C2_HOOK_FASTCALL FUN_004b77b0(float* pDestination, tPhysics_joint_data** pJoint_data, int pCount);
extern void C2_HOOK_FAKE_THISCALL FUN_004b7960(tPhysics_joint_data* pJoint_data, float pDt);
extern int C2_HOOK_FASTCALL FUN_004b8350(tPhysics_object* pObject, tCollision_contact* pContacts);
extern void C2_HOOK_FASTCALL FUN_004b8cf0(tPhysics_object* pObject);
extern void C2_HOOK_FAKE_THISCALL FUN_004b8ee0(tPhysics_object* pObject, undefined4 pArg2, float pDelta_time);
extern void C2_HOOK_FAKE_THISCALL FUN_004b8fe0(tPhysics_object* pObject, float pDelta_time);
extern void C2_HOOK_FAKE_THISCALL FUN_004b9230(tPhysics_object* pObject, tPhysics_object** ppChanged_object, float pDelta_time);
extern int C2_HOOK_FASTCALL FUN_004b9650(tPhysics_object* pObject, tPhysics_object* pParent_context);
extern tPhysics_object* C2_HOOK_FASTCALL FUN_004be550(br_vector3* pAngular_delta, br_vector3* pLinear_delta, br_vector3* pAngular_delta_other, br_vector3* pLinear_delta_other, const br_vector3* pImpulse, tPhysics_object* pObject);
extern tPhysics_object* C2_HOOK_FASTCALL FUN_004becf0(br_vector3* pAngular_delta, br_vector3* pLinear_delta, br_vector3* pAngular_delta_other, br_vector3* pLinear_delta_other, tPhysics_object* pObject);
extern void C2_HOOK_FASTCALL FUN_004bf490(float* pDestination, int pStride, tCollision_contact** pRows, int pCount);
extern undefined4 C2_HOOK_FASTCALL FUN_004c5830(br_scalar* pMatrix, int pSize, undefined4* pQMatrix);
extern void C2_HOOK_FASTCALL GetFacesInBox(tPhysics_object* pCollision, tWorld_callbacks* pWorld_callbacks);
extern void C2_HOOK_FASTCALL GetMatrixFromOrientation(br_matrix34* pMatrix, const tU16* pOrientation);
extern void C2_HOOK_FASTCALL GetNewBoundingBox(br_bounds* b2, br_bounds* b1, br_matrix34* m);
extern void C2_HOOK_FASTCALL GetOrientationFromMatrix(tU16* pOrientation, const br_matrix34* pMatrix);
extern void* C2_HOOK_FASTCALL GetPhysicsScratchPointer(int pSize);
extern void C2_HOOK_FAKE_THISCALL InterpolateSingleObject(tPhysics_object* pObject, float pDt);
extern int C2_HOOK_FASTCALL LineBoxColl(br_vector3* pStart, br_vector3* pEnd, br_bounds* pBounds, br_vector3* pPoint, br_scalar* pT);
extern int C2_HOOK_FASTCALL PHILAddObject(tPhysics_object* pObject);
extern float C2_HOOK_FASTCALL PhysicsObjectsWeightedSquareSum(tPhysics_object* pObject);
extern void C2_HOOK_FASTCALL PipeSinglePHILObject(tPhysics_object* pObject);
extern void C2_HOOK_FAKE_THISCALL RotateObject(tPhysics_object* pObject, undefined4 pArg2, float pDelta_time);
extern void C2_HOOK_FASTCALL SetCollisionInfoDoNothing(tPhysics_object *pCollision_info, tU32 pDisable);
extern void C2_HOOK_FASTCALL SetUpForce(float* pNormal, float* pScaledVector, const float* pVector1, const float* pVector2, tPhysics_object* pObject);
extern void __cdecl _chkstk();
extern void __cdecl _ftol();
extern br_uint_8 bl;
extern const tPolyhedron_edge_indexes gBox_edges_0058f7f0[12];
extern char gDouble_005899e8[];
extern char gDouble_005899f8[];
extern char gFLOAT_0058996c[];
extern char gFLOAT_00589978[];
extern tFace_ref gFace_list__car[300];
extern tNet_mode gNet_mode;
extern int gPHIL_enabled;
extern tPhysicsError_cbfn* gPhysics_error_cb;
extern void* gPhysics_other_buffer;
extern int gPhysics_other_buffer_capacity;
extern void* gPhysics_scratch_ptr;
extern const char* gSoftness_names[6];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMatrix34ApplyP();
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern tCollision_shape_polyhedron* C2_HOOK_FASTCALL AllocateShapePolyhedron(int pCount_points, int pType);
extern tCollision_shape_wireframe* C2_HOOK_FASTCALL AllocateWireFrameCollisionShape(int pcount_points, int pCount_lines, br_uint_8 pType);
extern int C2_HOOK_FASTCALL Collinear(const br_vector3* pV1, const br_vector3* pV2, const br_vector3* pV3);
extern int C2_HOOK_FASTCALL CopyPhysicsJointData(tPhysics_joint_data* pDestination, int pDestination_index, const tPhysics_joint_data* pSource, int pCount);
extern int C2_HOOK_FASTCALL DRStricmp(const char* p1, const char* p2);
extern void C2_HOOK_FASTCALL DRVector3Diminish(br_vector3* pV1, const br_vector3* pV2);
extern void C2_HOOK_FASTCALL DisablePlingMaterials(void);
extern void C2_HOOK_FASTCALL EnablePlingMaterials(void);
extern void C2_HOOK_FASTCALL FUN_004bc190(tCollision_contact** pObject_list, float* pVectors, int pCount, tWorld_callbacks* pUnused);
extern int C2_HOOK_FASTCALL FUN_004c0430(float* pFactors, void* pContact_list, int pCapacity, int pCount);
extern void C2_NORETURN C2_HOOK_CDECL FatalError();
extern void C2_HOOK_FASTCALL FillInShape(tPhysics_shape* pShape);
extern br_scalar C2_HOOK_FASTCALL GetAScalar(FILE* pF);
extern void C2_HOOK_FASTCALL GetAString(FILE* pF, char* pString);
extern int C2_HOOK_FASTCALL GetAnInt(FILE* pF);
extern void C2_HOOK_FASTCALL GetPairOfInts(FILE* pF, int* pF1, int* pF2);
extern void C2_HOOK_FASTCALL GetThreeFloats(FILE * pF, float* pF1, float* pF2, float* pF3);
extern void C2_HOOK_FASTCALL MergeBoundsIntoParent(tPhysics_object* pObject, br_bounds3* pParent);
extern void C2_NORETURN C2_HOOK_FASTCALL PDFatalError(const char* pThe_str);
extern void C2_HOOK_FASTCALL PhysicsWarning(const char* pMessage);
extern void C2_HOOK_FASTCALL ResetOmegaTree(tPhysics_object* pObject);
extern void C2_HOOK_FASTCALL SetFieldF0Tree(tPhysics_object* pObject, int pValue);
extern tSpecial_volume* gDefault_water_spec_vol_real;
extern int gDisable_sound;
extern char gFLOAT_0058b130[];
extern char gFlyCarRadiansToAngleNeg[];
extern char gNet_avail_names[];
extern char gNext_crush_actor_id[];
extern const char gTooManyLoopsText[];
extern char gUNK_0058a6f4[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMatrix34PreRotate();
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern br_quat* C2_HOOK_CDECL BrMatrix34ToQuat();
extern int C2_HOOK_FASTCALL FUN_00422fe0(float* pCollision_list, float* pContact_pos, float pT, float* pNormal, undefined4 pUnk5, int pCollision_count, tPhysics_object* pOwner, int pType, void* pCollision_data, float* pOptional_normal);
extern int C2_HOOK_FASTCALL FUN_004236a0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch, int* pHas_collision);
extern int C2_HOOK_FASTCALL FUN_00423c00(tPhysics_object* pOwner, br_scalar* pSphere, void* pCollision_list, int pCollision_count, int pUnused5, br_vector3* pEdge_start, br_vector3* pEdge_end, void* pUnused8);
extern int C2_HOOK_FASTCALL FUN_00423ed0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch);
extern int C2_HOOK_FASTCALL FUN_00424140(tPhysics_object* pObject, tPhysics_shape* pBounds_shape, void* pCollision_list, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pPolyhedron_data, void* pScratch);
extern void C2_HOOK_FASTCALL FUN_0049cb00(tPhysics_object* pObject, br_matrix34* pMatrix, br_matrix34* pParent_matrix);
extern void C2_HOOK_FASTCALL SphereFaceCollide(tFace_ref* pFace, br_vector3* pStart, br_vector3* pEnd, br_scalar pRadius, void* pUnused_point, br_vector3* pNormal, br_scalar* pT);
extern char gDouble_00589970[];
extern char gFLOAT_0058a3fc[];
extern char gFLOAT_0058a400[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_00692dd8[];
extern char gDouble_00589948[];
extern char gDouble_0058a728[];
extern char gDouble_0058a730[];
extern char gDouble_0058a738[];
extern char gDouble_0058a760[];
extern char gDouble_0058b160[];
extern char gFloat_00589940[];
extern char gFloat_0058a418[];
extern char gFloat_0058a41c[];
extern char gFloat_0058a704[];
extern char gFloat_0058a758[];
extern char gFloat_0058a778[];
extern char gFloat_00657b44[];
extern char gFloat_00657b7c[];
extern char gFloat_0065d01c[];
extern char gString_0058f86c[];
extern char gString_00657b6c[];
extern char gString_00657b74[];
extern char gString_00657bb4[];
extern char gString_0065d054[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_00692dd8[];
extern char gMatchDouble_00589948[];
extern char gMatchDouble_0058a728[];
extern char gMatchDouble_0058a730[];
extern char gMatchDouble_0058a738[];
extern char gMatchDouble_0058a760[];
extern char gMatchDouble_0058b160[];
extern char gMatchFloat_00589940[];
extern char gMatchFloat_0058a418[];
extern char gMatchFloat_0058a41c[];
extern char gMatchFloat_0058a704[];
extern char gMatchFloat_0058a758[];
extern char gMatchFloat_0058a778[];
extern char gMatchFloat_00657b44[];
extern char gMatchFloat_00657b7c[];
extern char gMatchFloat_0065d01c[];
extern char gMatchString_0058f86c[];
extern char gMatchString_00657b6c[];
extern char gMatchString_00657b74[];
extern char gMatchString_00657bb4[];
extern char gMatchString_0065d054[];
#endif
// FUNCTION: CARMA2_HW 0x004268a0
int C2_HOOK_FASTCALL AddObjectObjectForce(tPhysics_joint_force* pForces, const br_vector3* pPoint_a, br_scalar pT, const br_vector3* pPoint_b, const br_vector3* pNormal, int pCount, tPhysics_object* pObject_a, tPhysics_object* pObject_b, int pType, void* pUnused, br_scalar pValue) {
    int i;
    int j;
    tPhysics_joint_force* force;

    (void)pUnused;
    if (pCount < 4) {
        pForces[pCount].field_0x0 = 2.f;
        pCount++;
    }
    for (i = 0, force = pForces; i < pCount; i++, force++) {
        if (pT < force->field_0x0) {
            for (j = MIN(3, pCount); j >= i; j--) {
                pForces[j] = pForces[j - 1];
            }
            force->field_0x10 = pValue;
            force->object_a = pObject_a;
            force->object_b = pObject_b;
            BrVector3Sub(&force->point_a, pPoint_a, &pObject_a->cmpos);
            BrVector3Sub(&force->point_b, pPoint_b, &pObject_b->cmpos);
            BrMatrix34TApplyV(&force->direction_a, pNormal, &pObject_a->transform_matrix);
            BrMatrix34TApplyV(&force->direction_b, pNormal, &pObject_b->transform_matrix);
            force->field_0x0 = pT;
            force->type = pType;
            force->field_0xc = NULL;
            return pCount;
        }
    }
    return pCount;
}

// FUNCTION: CARMA2_HW 0x004225f0
tFace_ref* C2_HOOK_FASTCALL RayCastThruFaceList(br_vector3* pPosition, br_vector3* pDirection, br_vector3* pNormal, br_scalar* pT, br_vector3* pCollision_position, tFace_ref* pFaces, int pCount) {
    br_vector3 normal;
    br_vector3 collision_position;
    br_scalar t;
    tFace_ref* best;
    int i;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tFace_ref, flags, 0x40);

    *pT = 2.f;
    for (i = 0; i < pCount; i++, pFaces++) {
        if ((pFaces->flags & 0x80) == 0) {
            CheckSingleFace(pFaces, pPosition, pDirection, &normal, &t, &collision_position);
            if (t < *pT) {
                *pT = t;
                BrVector3Copy(pNormal, &normal);
                best = pFaces;
                BrVector3Copy(pCollision_position, &collision_position);
            }
        }
    }
    if (*pT < gFLOAT_00589968) {
        return best;
    } else {
        return NULL;
    }
}

// FaceOffCount2

// FaceOffCount

// FaceOnCount

// EliminateFaces

// FUNCTION: CARMA2_HW 0x00428480
void C2_HOOK_FASTCALL GetShapePoint(br_vector3* pPoint, tPhysics_shape* pShape, tU32 pIndex) {
    switch (pShape->common.type) {
    case kCollisionShapeType_Box:
        BrVector3Set(pPoint,
            (pIndex & 0x2) ? pShape->common.bb.min.v[0] : pShape->common.bb.max.v[0],
            (pIndex & 0x1) ? pShape->common.bb.min.v[1] : pShape->common.bb.max.v[1],
            (pIndex & 0x4) ? pShape->common.bb.min.v[2] : pShape->common.bb.max.v[2]);
        break;
    case kCollisionShapeType_Wireframe:
        BrVector3Copy(pPoint, &pShape->wireframe.wireframe.points[pIndex]);
        return;
    case kCollisionShapeType_Polyhedron:
    case kCollisionShapeType_Wireframe_Polyhedron:
        BrVector3Copy(pPoint, &pShape->polyhedron.polyhedron.points[pIndex]);
        return;
    default:
        return;
    }
}

// GetObjectObjectEdgeIntersections

// GetFaceEdgeIntersection

// GetSphereToFacePoints

// CheckSingleEdgeWithSphere

// GetSphereToEdgePoints

// GetCornerToFacePoints

// CylinderCheck

// CheckTwoEdges

// WorldPointCollision

// CheckSingleEdgeWithObjectEdges

// GetEdgeToEdgePoints

// SetUpWorkspace

// GetObjectWallForceInfo

// GetObjectCornerToObjectFacePoints

// BoundsOverlapTest

// GetObjectObjectEdgePoints

// GetSphereNonSphereForceInfo

// GetSphereSphereForceInfo

// GetSphereShapeForceInfo

// GetNonSphereNonSphereForceInfo

// GetNonSphereShapeForceInfo

// GetObjectObjectForceInfo

// AddOldForces

// TestShapeEdgeIntersection

// TestObjectOverlap

// TestObjectOverlapIgnoreCloseRelatives

// TestObjectOverlapRecurse

// TestForObjectInSensiblePlace

// HierarchyCalcEnergy

// CheckCollisionList

// MakeJointVelocitiesVector

// ApplySingleForce

// ApplyJointForces

// SkipForces

// ScaleUpObjectMI

// CheckForTwang

// FUNCTION: CARMA2_HW 0x004b8c20
void C2_HOOK_FASTCALL CreateJointForce(tPhysics_object* pObject, tPhysics_object* pPartner, tPhysics_joint_force* pForce, const br_vector3* pDirection) {
    br_vector3 direction;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, field_0x0, 0x0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, object_a, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, object_b, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, field_0xc, 0xc);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, point_a, 0x14);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, point_b, 0x20);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, direction_a, 0x2c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, direction_b, 0x38);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, type, 0x5c);

    pForce->field_0x0 = 0.f;
    pForce->object_a = pObject;
    pForce->object_b = pPartner;
    pForce->field_0xc = NULL;
    BrVector3Sub(&pForce->point_a, &pObject->physics_joint1->field_0x08, &pObject->cmpos);
    BrVector3Sub(&pForce->point_b, &pObject->physics_joint1->field_0x14, &pPartner->cmpos);
    BrVector3Copy(&pForce->direction_a, pDirection);
    BrMatrix34ApplyV(&direction, pDirection, &pObject->transform_matrix);
    BrMatrix34TApplyV(&pForce->direction_b, &direction, &pPartner->transform_matrix);
    pForce->type = 10;
}

// FUNCTION: CARMA2_HW 0x004b8e10
void C2_HOOK_FASTCALL CreateJointTorque(tPhysics_object* pObject, tPhysics_object* pPartner, tPhysics_joint_force* pForce, const br_vector3* pDirection) {
    br_vector3 direction;

    pForce->field_0x0 = 0.f;
    pForce->object_a = pObject;
    pForce->object_b = pPartner;
    BrVector3Sub(&pForce->point_a, &pObject->physics_joint1->field_0x08, &pObject->cmpos);
    BrVector3Sub(&pForce->point_b, &pObject->physics_joint1->field_0x14, &pPartner->cmpos);
    BrVector3Copy(&pForce->direction_a, pDirection);
    BrMatrix34ApplyV(&direction, &pForce->direction_a, &pObject->transform_matrix);
    BrMatrix34TApplyV(&pForce->direction_b, &direction, &pPartner->transform_matrix);
    pForce->type = 11;
}

// AllocateObjectWorkspace

// RedoQuickHingeVelocities

// GetJointForces

// GetUniversalRotationAngle

// GetObjectsParent

// GetJointLimits

// GetListJointLimits

// GetGroupJointLimits

// LimitOmega

// CapOmega

// ListLimitOmega

// GroupLimitOmega

// PositionWorldJointedObject

// TranslateAndRotatePartialObject

// TranslateAndRotateJointedObject

// CountJointForces

// MoveJointedObject

// TellPhysicsJointsHaveChanged

// CombineBounds

// GetWorldBoundingBoxForObjects

// GetWorldBoundingBoxForObject

// MatricesAreIdentical

// InternalPrepareObject

// PrepareObject

// PrepareForCollisions

// CheckPointVelocities

// FUNCTION: CARMA2_HW 0x004c2a10
void C2_HOOK_FASTCALL WriteNewPositions(tPhysics_object* pObject) {
    tPhysics_object* child;
    tPhysics_object* root;
    br_vector3 parent_point;
    br_vector3 child_point;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x1e8, 0x1e8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x230, 0x230);

    root = pObject;
    child = pObject->child;
    if (pObject->flags & 0x400) {
        root = pObject->field_0x230;
    }
    for (; child != NULL; child = child->next) {
        if (!(pObject->flags & 0x400)) {
            BrMatrix34ApplyP(&parent_point, &child->physics_joint1->field_0x14, &pObject->actor->t.t.mat);
            BrMatrix34ApplyP(&child_point, &child->physics_joint1->field_0x08, &child->actor->t.t.mat);
            BrVector3Sub(&parent_point, &parent_point, &child_point);
            BrVector3Accumulate((br_vector3*)child->actor->t.t.mat.m[3], &parent_point);
        } else {
            BrMatrix34Mul(&pObject->actor->t.t.mat, &pObject->field_0x1e8, &root->actor->t.t.mat);
        }
        WriteNewPositions(child);
    }
}

// SetListDoingNothingFlag

// SetGroupDoingNothingFlag

// SetHierarchyDoingNothingFlag

// CheckDoingNothingFlag

// SetGroup

// GroupTogether

// GetPreCalculatedJointForces

// MakeObjectListDoSomething

// CheckForObjectTouchingAnotherObject

// CheckForObjectListTouchingAnotherObject

// CheckForObjectHierachyTouchingAnotherObject

// CheckForObjectHierachyTouchingObjectList

// MakeObjectDoSomething

// GetReducedList

// ReduceReducedList

// SetObjectTrialPositionType

// FillInTrialWorkspace

// FlagsAreGo

// CollideObjectWithReducedObjectList

// AddObjectToReducedList

// ReducedFindObjectCollisions

// FindObjectCollisions

// DoRigidJoints

// DoInterGroupCollisions

// ReduceEffectOfForces

// DoCollisions

// AddDoubleTorqueToMatrix

// DRMatrix33Inverse

// SetUpQuickHingeData

// InitQuickHinge

// CalcQuickHingeData

// SetUpForce

// SetUpTorqueHingePartners

// SetUpHingePartners

// MakeMatrix

// RestoreListOmega

// RestoreGroupOmegas

// MakeVelocitiesVector2

// MakeVelocitiesVector

// NewAddFrictionObjectObject

// NewAddFriction

// ApplyForces

// DoJointFriction

// ListDoJointFriction

// PostAddFriction

// RotateObjectSecondOrder

// FUNCTION: CARMA2_HW 0x004c1f10
void C2_HOOK_FAKE_THISCALL RotateObjectFirstOrderRigid(tPhysics_object* pObject, undefined4 pUnused, br_scalar pTime) {
    br_matrix34 rotation;
    br_vector3 axis;
    br_vector3 momentum;
    br_vector3 rotated;
    br_scalar length;
    br_scalar angle;

    CARPOCALYPSE2_THISCALL_UNUSED(pUnused);

    length = BrVector3Length(&pObject->omega);
    angle = length * pTime;
    if (angle < 0.0001) {
        return;
    }
    axis.v[0] = pObject->omega.v[0] / length;
    axis.v[1] = pObject->omega.v[1] / length;
    axis.v[2] = pObject->omega.v[2] / length;
    momentum.v[0] = pObject->I.v[0] * pObject->omega.v[0];
    momentum.v[1] = pObject->I.v[1] * pObject->omega.v[1];
    momentum.v[2] = pObject->I.v[2] * pObject->omega.v[2];
    BrMatrix34Rotate(&rotation, (br_angle)(long)(angle * gDOUBLE_0058a770), &axis);
    BrMatrix34TApplyV(&rotated, &momentum, &rotation);
    BrMatrix34PreTranslate(&rotation, -pObject->cmpos.v[0], -pObject->cmpos.v[1], -pObject->cmpos.v[2]);
    BrMatrix34PostTranslate(&rotation, pObject->cmpos.v[0], pObject->cmpos.v[1], pObject->cmpos.v[2]);
    BrMatrix34Pre(&pObject->actor->t.t.mat, &rotation);
    pObject->omega.v[0] = rotated.v[0] / pObject->I.v[0];
    pObject->omega.v[1] = rotated.v[1] / pObject->I.v[1];
    pObject->omega.v[2] = rotated.v[2] / pObject->I.v[2];
}

// RotateObject

// TranslateObject

// GetFacesNearObject

// ResetObjectAndChildren

// ResetObjectList

// RepositionObjectGroup

// SimpleRotate

// InterpolateSingleObject

// InterpolateObjects

// ApplyGravitySingleObject

// ApplyGravity

// SetGravityDeltaV

// WriteNewPositions

// InternalPositionChildren

// PositionChildren

// ApplyTorque

// ApplyDiminishingTorque

// OrderObjectListOnX

// SwapPair

// CheckObjectsPostionInList

// TestForWrongAnswer

// RQIterativeImprovement

// RQExpand

// RQSingleExpand

// MakeIdentity

// SparseRQDcmpV

// MakeMatrixFromIndices

// HasBeenDoneBefore

// RemoveRQSingularities

// AddToMatrix

// RQRemovedOneTooManyForces

// GetInverseM

// RQMatrixSolveNoNegatives

// RQMatrixSolveWithNegatives

// FUNCTION: CARMA2_HW 0x004c5b50
int C2_HOOK_FASTCALL MatrixProcess(br_scalar* pR, br_scalar* pQ, int pDim) {
    return FUN_004c5830(pR, pDim, (undefined4*)pQ);
}

// FUNCTION: CARMA2_HW 0x004c5b60
void C2_HOOK_FASTCALL RqBackSub(const br_scalar* pR, const br_scalar* pQ, const br_scalar* pRhs, br_scalar* pX, int pDim) {
    br_scalar intermediate[100];
    br_scalar sum;
    int i;
    int j;

    /* Solve Ax = b, with A represented by its RQ decomposition, where:
     * - R is a lower-diagonal matrix
     * - Q is an orthonormal matrix
     * with:
     * - all matrices (A, Q, R) are of size N x N (with N = pDim)
     * - vectors x, t are of size N x 1
     * A, Q, R matrices are of size [pDim x pDim]
     */

    C2_HOOK_ASSERT(pDim > 0 && pDim <= (int)CARPOCALYPSE2_ASIZE(intermediate));

    /* Use back substitution to solve Ry = b, with R a lower-diagonal matrix */
    intermediate[0] = pRhs[0] / pR[0 * pDim + 0];             /*  T[0] = B[0] / R[0, 0] */
    for (i = 1; i < pDim; i++) {
        sum = gFLOAT_0058a8b8;
        for (j = 0; j < i; j++) {
            sum += intermediate[j] * pR[i * pDim + j];        /*  sum += T[j] * R[i, j] */
        }
        intermediate[i] = (pRhs[i] - sum) / pR[i * pDim + i]; /*  T[i] = (B[i] - sum) / R[i, i] */
    }
    /* Solve Qx = T, by multiplying both sides with Q transposed */
    for (i = 0; i < pDim; i++) {
        pX[i] = pQ[0 * pDim + i] * intermediate[0];           /*  X[i]  = Q[0, i] * T[0] */
        for (j = 1; j < pDim; j++) {
            pX[i] += intermediate[j] * pQ[j * pDim + i];      /*  X[i] += Q[j, i] * T[j] */
        }
    }
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004c5c70_GetPhysicsScratchPointer.c"
#else
// FUNCTION: CARMA2_C 0x004c5c70
void* C2_HOOK_FASTCALL GetPhysicsScratchPointer(int pSize) {

    if ((tU8*)gPhysics_scratch_ptr + pSize > (tU8*)gPhysics_other_buffer + gPhysics_other_buffer_capacity) {
        PhysicsError(ePhysicsError_OutOfMemory, NULL);
    }
    return gPhysics_scratch_ptr;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004c5cb0_IncreasePhysicsScratchPointer.c"
#else
// FUNCTION: CARMA2_C 0x004c5cb0
void C2_HOOK_FASTCALL IncreasePhysicsScratchPointer(int pSize) {

    if ((tU8*)gPhysics_scratch_ptr + pSize > (tU8*)gPhysics_other_buffer + gPhysics_other_buffer_capacity) {
        PhysicsError(ePhysicsError_OutOfMemory, NULL);
    }
    gPhysics_scratch_ptr = (tU8*)gPhysics_scratch_ptr + pSize;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004c53b0_FUN_004c53b0.c"
#else
// FUNCTION: CARMA2_C 0x004c53b0
void C2_HOOK_FASTCALL FUN_004c53b0(float* pMatrix, float* pData, float* pJoint_data, float* pJoint_dt, int pCount) {
    FUN_004c5830(pMatrix, pCount, (undefined4*)pData);
    if (pJoint_data == NULL || pJoint_dt == NULL) {
        return;
    }
    RqBackSub(pMatrix, pData, pJoint_data, pJoint_dt, pCount);
}
#endif

// ClearPhysicsScratchSpace

// AllocateShapeSphere

// AllocateShapePolyhedron

// AllocateShapeWireFrame

// AllocateShapeBox

// GetJointSize

// AllocatePhysicsJoint

// ClonePhysicsJoint

typedef enum {
    ePlaneSide_positive = 0,
    ePlaneSide_negative = 1,
    ePlaneSide_zero = 2,
} tPlane_side;

typedef int C2_HOOK_FASTCALL tPhysicsObject_cbfn(tPhysics_object* pObject, void* pContext);
// GLOBAL: CARMA2_HW 0x006940bc
void* gPhysics_scratch_ptr;

char gPhysics_empty_message;

// GLOBAL: CARMA2_HW 0x006940c0
tPhysicsError_cbfn* gPhysics_error_cb;

// GLOBAL: CARMA2_HW 0x00744818
void* gPhysics_buffer1_ptr;

// GLOBAL: CARMA2_HW 0x00744814
void* gPhysics_buffer2_ptr;

// GLOBAL: CARMA2_HW 0x0074a5e0
void* gPhysics_buffer3_ptr;

// GLOBAL: CARMA2_HW 0x006940bc
void* gPhysics_other_buffer_cursor;

// GLOBAL: CARMA2_HW 0x006940c8
int gPhysics_other_buffer_capacity;

// GLOBAL: CARMA2_HW 0x006940c4
void* gPhysics_other_buffer;

// GLOBAL: CARMA2_HW 0x006a0adc
int gCollision_info_uid_counter;

extern const float gFLOAT_0058ac00;

// GLOBAL: CARMA2_HW 0x0058ac04
const float gFLOAT_0058ac04 = 0.0833333358168602f;

// GLOBAL: CARMA2_HW 0x0065d010
int gFace_num__car = 1;

// GLOBAL: CARMA2_HW 0x00679438
int gSensible_place_collect_active;

// GLOBAL: CARMA2_HW 0x0079ecbc
tPhysics_object* gSensible_place_blocker;
// GLOBAL: CARMA2_HW 0x00679420
br_vector3 gPhysics_reference_normal_comparison;

// GLOBAL: CARMA2_HW 0x0067942c
tCollision_shape_polyhedron_data* gPolyhedron_to_sort;

// GLOBAL: CARMA2_HW 0x006923f0
tPHIL_queued_objects gPhil_queued_objects = { 0 };

#ifdef CARPOCALYPSE2_MATCHING
#define gPHIL_queued_adds gPhil_queued_objects.objects
#else
/* The original keeps queued adds in a union with the header table, so queuing more than one
 * object per physics tick overwrote headers (header 21 got collision_info = 1). Separate here. */
static tPHIL_queued_object_info gPHIL_queued_adds[25];
#endif

// GLOBAL: CARMA2_HW 0x00692db8
tWorld_callback_active_passive_cbfn* gPHIL_original_activate_passive = NULL;

// GLOBAL: CARMA2_HW 0x006923e0
int gPHIL_count_list_collision_infos;

// GLOBAL: CARMA2_HW 0x00692dc0
int gPHIL_count_queued_objects;

// GLOBAL: CARMA2_HW 0x00692dbc
int gPHIL_count_queued_objects_for_removal;

// GLOBAL: CARMA2_HW 0x0074a5f0
tPhysics_object* gList_collision_infos;

// GLOBAL: CARMA2_HW 0x0074a5e8
int gPHIL_munging_objects;

// GLOBAL: CARMA2_HW 0x0074a5f8
int gCrush_deferred;

// GLOBAL: CARMA2_HW 0x006923e4
int gPHIL_object_added;

// GLOBAL: CARMA2_HW 0x0074a5ec
tU32 gPHIL_last_physics_tick;

// GLOBAL: CARMA2_HW 0x0074a5e4
int gPHIL_mechanics_time_sync;

// GLOBAL: CARMA2_HW 0x00692dcc
int gPrepared_objects;

// GLOBAL: CARMA2_HW 0x006940a0
int gINT_006940a0;

// GLOBAL: CARMA2_HW 0x006940a4
int gINT_006940a4;

// GLOBAL: CARMA2_HW 0x0065d008
br_scalar gFLOAT_0065d008 = 1.f;

// GLOBAL: CARMA2_HW 0x0065d00c
br_scalar gFLOAT_0065d00c = 1.f;

// GLOBAL: CARMA2_HW 0x0058a768
br_scalar gFLOAT_0058a768 = 0.0f;

extern const br_scalar gFLOAT_0058a8b0;

// GLOBAL: CARMA2_HW 0x0058a780
const double gDOUBLE_0058a780 = 1.0;

// GLOBAL: CARMA2_HW 0x0058a7f0
const double gDOUBLE_0058a7f0 = 0.5;

// GLOBAL: CARMA2_HW 0x0058a7f8
const br_scalar gFLOAT_0058a7f8 = 0.04f;

// GLOBAL: CARMA2_HW 0x0058a800
const br_scalar gFLOAT_0058a800 = 1.0f;

// GLOBAL: CARMA2_HW 0x0058a848
const br_scalar gFLOAT_0058a848 = 0.35f;

// GLOBAL: CARMA2_HW 0x0058a84c
const br_scalar gFLOAT_0058a84c = 0.001f;

// GLOBAL: CARMA2_HW 0x0058a850
const br_scalar gFLOAT_0058a850 = 0.0001f;

// GLOBAL: CARMA2_HW 0x0058a854
const br_scalar gFLOAT_0058a854 = -0.005f;

// GLOBAL: CARMA2_HW 0x0058a858
const br_scalar gFLOAT_0058a858 = 0.1f;

// GLOBAL: CARMA2_HW 0x0058a804
const br_scalar gFLOAT_0058a804 = 0.1f;

// GLOBAL: CARMA2_HW 0x0058a7fc
br_scalar gFLOAT_0058a7fc = 2.384185791015625e-7f;

// GLOBAL: CARMA2_HW 0x00692dd0
br_scalar gFLOAT_00692dd0;

// GLOBAL: CARMA2_HW 0x00692dd4
br_scalar gFLOAT_00692dd4;

// GLOBAL: CARMA2_HW 0x0058a788
const double gDOUBLE_0058a788 = 0.0025;

// GLOBAL: CARMA2_HW 0x0058a790
const double gDOUBLE_0058a790 = -0.0025;

// GLOBAL: CARMA2_HW 0x0058a798
const double gDOUBLE_0058a798 = 0.01;

// GLOBAL: CARMA2_HW 0x0058a7c8
const br_scalar gFLOAT_0058a7c8 = 25.0f;

// GLOBAL: CARMA2_HW 0x0058a7d0
const double gDOUBLE_0058a7d0 = -0.5;

// GLOBAL: CARMA2_HW 0x0058a7e8
const br_scalar gFLOAT_0058a7e8 = 100.0f;

// GLOBAL: CARMA2_HW 0x0065d014
int gINT_0065d014 = 1;

// GLOBAL: CARMA2_HW 0x0058a7d8
const double gDOUBLE_0058a7d8 = -1.001;

// GLOBAL: CARMA2_HW 0x0058a7e0
const double gDOUBLE_0058a7e0 = 25.0;

// GLOBAL: CARMA2_HW 0x0058a830
const double gDOUBLE_0058a830 = 0.1;

// GLOBAL: CARMA2_HW 0x0058a838
const double gDOUBLE_0058a838 = -0.1;

// GLOBAL: CARMA2_HW 0x0058a840
const double gDOUBLE_0058a840 = 0.0099;

// GLOBAL: CARMA2_HW 0x0058a824
const br_scalar gFLOAT_0058a824 = 0.0016f;

// GLOBAL: CARMA2_HW 0x0058a828
const br_scalar gFLOAT_0058a828 = 2.4649f;

// GLOBAL: CARMA2_HW 0x0058a82c
const br_scalar gFLOAT_0058a82c = 1.27388525f;

// GLOBAL: CARMA2_HW 0x0058a85c
const br_scalar gFLOAT_0058a85c = 0.636942625f;

// GLOBAL: CARMA2_HW 0x0058a860
const double gDOUBLE_0058a860 = 0.0000001;

// GLOBAL: CARMA2_HW 0x0058a868
const br_scalar gFLOAT_0058a868 = 0.008f;

// GLOBAL: CARMA2_HW 0x0058a86c
const br_scalar gFLOAT_0058a86c = 31.2499981f;

// GLOBAL: CARMA2_HW 0x0058a770
const double gDOUBLE_0058a770 = 10430.378350470453;

// GLOBAL: CARMA2_HW 0x00692ddc
int gINT_00692ddc;

// GLOBAL: CARMA2_HW 0x00692de0
tCollision_contact gCollision_contacts[50];

// GLOBAL: CARMA2_HW 0x006940a8
tPhysics_object** gReduced_object_list;

// GLOBAL: CARMA2_HW 0x006940ac
int gINT_006940ac;

// GLOBAL: CARMA2_HW 0x006940b8
int gDAT_006940b8;

// GLOBAL: CARMA2_HW 0x00692dc8
int gINT_00692dc8;

// GLOBAL: CARMA2_HW 0x006923ec
#ifdef CARPOCALYPSE2_MATCHING
tPhysics_object* gPHIL_queued_objects_for_removal[1];
#else
/* the original has room for one; removals queued during a physics tick need more */
tPhysics_object* gPHIL_queued_objects_for_removal[25];
#endif

// GLOBAL: CARMA2_HW 0x006923e8
tPhysics_callbacks* gPHIL_callbacks;

// FUNCTION: CARMA2_HW 0x004c6410
void C2_HOOK_FASTCALL PHILRemoveFromParentChain(tPhysics_object* pObject) {
    tPhysics_object* parent;
    tPhysics_object* walk;

    parent = pObject->parent;
    walk = parent->child;
    if (walk == pObject) {
        parent->child = pObject->next;
    } else {
        while (walk->next != pObject) {
            walk = walk->next;
        }
        walk->next = pObject->next;
    }
    pObject->parent = NULL;
    pObject->next = NULL;
}

// FUNCTION: CARMA2_HW 0x004b9750
void C2_HOOK_FASTCALL PHILDetachObjectState(tPhysics_object* pObject) {
    pObject->field_0x218 = 0;
    MoveJointedObject(pObject CARPOCALYPSE2_THISCALL_EDX, 0.f); /* the 2-arg cast put 0 into the dummy slot and left dt as stack garbage */
    gINT_00692dc8 = 1;
}

// FUNCTION: CARMA2_HW 0x004b62e0
int C2_HOOK_FASTCALL PHILQueueDetachBit(tPhysics_object* pObject, void* pA, const br_vector3* pB, const br_vector3* pC) {
    tQueued_object_info* object_info;
    int result;

    if (gPHIL_enabled) {
        return 0;
    }
    if (gPHIL_munging_objects) {
        gPHIL_object_added = 1;
    }
    result = PHILAddObject(pObject);
    if (result == 0) {
        if (pA != NULL && !gPHIL_enabled) {
            if (pObject->field_0x239 == 2) {
                tQueued_object_info* info = pObject->field_0x240;
                memcpy(&info->field_0x30, pA, sizeof(br_matrix34));
                info->flags |= 0x4;
            } else if (pObject->field_0x240 != NULL) {
                object_info = pObject->field_0x240;
                if (object_info->field_0x8 != 1) {
                    result = 4;
                    goto done;
                }
                memcpy(&object_info->object->actor->t.t.mat, pA, sizeof(br_matrix34));
            } else {
                result = 3;
                goto done;
            }
        }
        result = PHILMakeObjectActive(pObject, pB, pC, 0);
    }
done:
    gPHIL_object_added = 0;
    return result;
}

// FUNCTION: CARMA2_HW 0x004c80f0
void C2_HOOK_FASTCALL PHILSendDetachBit(int pFlags, void* pBit) {
    /* Non-car chunk: the actor pointer and its matrix (x86 4,0 / 0x30,4 / actor + 0x2c). Laid out by the reader
     * struct so the pointer keeps all 8 bytes and the matrix moves to +8 on x64. */
    ARDoSingleVariedSession(ePipe_chunk_non_car, (uintptr_t)pFlags, 2,
        SIZE_OFFSET_PIPE_CHUNK(tPipe_chunk_non_car_replay, field_0x4), (uintptr_t)pBit,
        SIZE_OFFSET_PIPE_CHUNK(tPipe_chunk_non_car_replay, field_0x8), (uintptr_t)&((br_actor*)pBit)->t.t.mat);
}


// FUNCTION: CARMA2_HW 0x004b5990
void C2_HOOK_FASTCALL DoPhysicsError(tPhysicsError pError, const char* pMessage) {
    char s[256];

    switch(pError) {
    case ePhysicsError_UnknownShapeType:
        strcpy(s, "Unknown shape type");
        break;
    case ePhysicsError_WireFrameHasNoPoints:
        strcpy(s, "Wire frame shape has no points");
        break;
    case ePhysicsError_PolyhedronHasNoPoints:
        strcpy(s, "Polyhedron shape has no points");
        break;
    case ePhysicsError_UnknownHingeType:
        strcpy(s, "Unknown hinge type");
    default:
        sprintf(s, "%d ", pError);
        break;
    }
    FatalError(1000 + pError, s);
}

// FUNCTION: CARMA2_HW 0x004b5aa0
void C2_HOOK_FASTCALL SetUpTestObjects(void) {
}

#pragma auto_inline(off)
// FUNCTION: CARMA2_HW 0x004c61f0
void C2_HOOK_FASTCALL PhysicsSetErrorHandler(tPhysicsError_cbfn *pError_cbfn) {
    gPhysics_error_cb = pError_cbfn;
}
#pragma auto_inline(on)

// FUNCTION: CARMA2_HW 0x004c61c0
void C2_HOOK_FASTCALL PhysicsError(tPhysicsError pError, const char* pMessage) {
    if (gPhysics_error_cb != NULL) {
        gPhysics_error_cb(pError, pMessage);
    }

    exit(pError);
}

#pragma auto_inline(off)
// FUNCTION: CARMA2_HW 0x004c6510
void C2_HOOK_FASTCALL InitPhysicsWorkspace(tU8* pBuffer, int pSize) {

    gPhysics_buffer1_ptr = pBuffer;
    pSize -= 3 * PHYSICS_BUFFER_PART_SIZE;
    gPhysics_buffer2_ptr = pBuffer + PHYSICS_BUFFER_PART_SIZE;
    gPhysics_buffer3_ptr = pBuffer + 2 * PHYSICS_BUFFER_PART_SIZE;
    pBuffer += 3 * PHYSICS_BUFFER_PART_SIZE;
    if (pSize < PHYSICS_BUFFER_OTHER_SIZE) {
        PhysicsError(ePhysicsError_InsufficientSizedBuffer, "Physics workspace too small");
    }
    gPhysics_other_buffer_capacity = pSize;
    gPhysics_other_buffer = pBuffer;
}
#pragma auto_inline(on)

// FUNCTION: CARMA2_HW 0x004b5cc0
int C2_HOOK_FASTCALL PHILInit(void) {
    int i;

    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gPhil_queued_objects.headers) != 100);
    C2_HOOK_BUG_ON(sizeof(gPhil_queued_objects.headers[0]) != 0x18);

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gPhil_queued_objects.headers); i++) {
        gPhil_queued_objects.headers[i].collision_info = NULL;
    }
    gPHIL_count_list_collision_infos = 0;
    gPHIL_count_queued_objects = 0;
    gPHIL_count_queued_objects_for_removal = 0;
    gList_collision_infos = NULL;
    gPHIL_munging_objects = 0;
    gCrush_deferred = 0;
    gPHIL_object_added = 0;
    gPHIL_last_physics_tick = 0;
    gPHIL_mechanics_time_sync = 1;
    gPHIL_enabled = 0;
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004c4850_FUN_004c4850.c"
#else
// FUNCTION: CARMA2_C 0x004c4850
void C2_HOOK_FASTCALL FUN_004c4850(float* param_1, const float* param_2, int param_3, int param_4, float* param_5, const tU8* param_6) {
    typedef unsigned char byte;
    typedef unsigned int uint;
  float local_190 [100];
  const byte *pbVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  byte bVar8;
  int iVar9;
  float *pfVar10;
  float *pfVar11;
  float *pfVar12;
  float *pfVar13;
  float *pfVar14;
  int iVar15;
  int local_1bc;
  int local_1b8_offset;
  float *local_1b8;
  float local_1b4;
  float *local_1b0;
  float *local_1ac;
  int local_1a0;
  float *local_19c;
  int idx_1ac;
  int off_198;

  local_1bc = param_3;
  if (param_3 < param_4) {
    local_1b8_offset = param_3 * 100;
    local_1ac = param_1 + param_3;
    do {
      bVar8 = param_6[local_1bc];
      iVar9 = 0;
      if (0 < param_3) {
        local_1b0 = local_1ac;
        pfVar14 = local_190;
        do {
          pbVar1 = param_6 + iVar9;
          iVar9 = iVar9 + 1;
          fVar2 = param_2[(uint)bVar8 * 100 + (uint)*pbVar1];
          *pfVar14 = fVar2;
          *local_1b0 = fVar2;
          local_1b0 = local_1b0 + 100;
          pfVar14 = pfVar14 + 1;
        } while (iVar9 < param_3);
      }
      iVar9 = 0;
      pfVar14 = param_5;
      if (0 < param_3) {
        do {
          pfVar11 = local_190;
          pfVar13 = pfVar14;
          iVar15 = param_3;
          fVar2 = gFLOAT_0058a8b8;
          do {
            fVar3 = *pfVar11;
            fVar4 = *pfVar13;
            pfVar13 = pfVar13 + 1;
            pfVar11 = pfVar11 + 1;
            iVar15 = iVar15 + -1;
            fVar2 = fVar3 * fVar4 + fVar2;
          } while (iVar15 != 0);
          iVar15 = local_1b8_offset + iVar9;
          iVar9 = iVar9 + 1;
          param_1[iVar15] = fVar2;
          pfVar14 = pfVar14 + 100;
        } while (iVar9 < param_3);
      }
      local_1bc = local_1bc + 1;
      local_1ac = local_1ac + 1;
      local_1b8_offset = local_1b8_offset + 100;
    } while (local_1bc < param_4);
  }
  if (param_3 < param_4) {
    float* diag = param_5 + param_3 * 0x65;
    pfVar14 = diag;
    local_1b8 = param_5 + param_3;
    local_1ac = param_5 + param_3 * 100;
    iVar9 = param_3;
    do {
      bVar8 = param_6[iVar9];
      pfVar11 = pfVar14;
      iVar15 = param_3;
      do {
        pbVar1 = param_6 + iVar15;
        iVar15 = iVar15 + 1;
        param_1[pfVar11 - param_5] = param_2[(uint)bVar8 * 100 + (uint)*pbVar1];
        *pfVar11 = 0.0;
        pfVar11 = pfVar11 + 1;
      } while (iVar15 < param_4);
      pfVar11 = local_1ac;
      pfVar13 = local_1b8;
      iVar15 = param_3;
      if (0 < param_3) {
        do {
          *pfVar11 = 0.0;
          *pfVar13 = 0.0;
          iVar15 = iVar15 + -1;
          pfVar11 = pfVar11 + 1;
          pfVar13 = pfVar13 + 100;
        } while (iVar15 != 0);
      }
      *diag = 1.0;
      iVar9 = iVar9 + 1;
      pfVar14 = pfVar14 + 100;
      local_1ac = local_1ac + 100;
      local_1b8 = local_1b8 + 1;
      diag = diag + 0x65;
    } while (iVar9 < param_4);
  }
  idx_1ac = 0;
  if (0 < param_3) {
    local_19c = param_1 + param_3 + 100;
    off_198 = 100;
    pfVar14 = param_1;
    local_1b0 = param_1;
    do {
      fVar2 = pfVar14[idx_1ac];
      local_1b4 = 0.0;
      if (param_3 < param_4) {
        pfVar11 = pfVar14 + param_3;
        iVar9 = param_4 - param_3;
        do {
          fVar3 = fabsf(*pfVar11);
          if (fabsf(*pfVar11) < local_1b4) {
            fVar3 = local_1b4;
          }
          pfVar11 = pfVar11 + 1;
          iVar9 = iVar9 + -1;
          local_1b4 = fVar3;
        } while (iVar9 != 0);
      }
      if (local_1b4 != (float)gDOUBLE_0058a8c0) {
        fVar3 = fabsf(fVar2);
        if (fVar3 < local_1b4) {
          fVar3 = local_1b4;
        }
        if (param_3 < param_4) {
          iVar9 = param_4 - param_3;
          pfVar11 = pfVar14 + param_3;
          do {
            iVar9 = iVar9 + -1;
            *pfVar11 = *pfVar11 / fVar3;
            pfVar11 = pfVar11 + 1;
          } while (iVar9 != 0);
        }
        fVar2 = fVar2 / fVar3;
        fVar4 = gFLOAT_0058a8b8;
        if (param_3 < param_4) {
          pfVar11 = pfVar14 + param_3;
          iVar9 = param_4 - param_3;
          do {
            fVar5 = *pfVar11;
            pfVar11 = pfVar11 + 1;
            iVar9 = iVar9 + -1;
            fVar4 = fVar5 * fVar5 + fVar4;
          } while (iVar9 != 0);
        }
        fVar4 = fabsf(sqrtf(fVar2 * fVar2 + fVar4));
        if (fVar2 <= (float)gDOUBLE_0058a8c0) {
          fVar4 = -fVar4;
        }
        fVar2 = fVar2 + fVar4;
        iVar9 = 0;
        if (0 < param_4) {
          pfVar11 = param_5 + (pfVar14 - param_1);
          do {
            fVar5 = fVar2 * *pfVar11;
            if (param_3 < param_4) {
              pfVar10 = pfVar14 + param_3;
              pfVar13 = param_5 + iVar9 + param_3 * 100;
              iVar15 = param_4 - param_3;
              do {
                fVar6 = *pfVar13;
                fVar7 = *pfVar10;
                pfVar13 = pfVar13 + 100;
                pfVar10 = pfVar10 + 1;
                iVar15 = iVar15 + -1;
                fVar5 = fVar6 * fVar7 + fVar5;
              } while (iVar15 != 0);
            }
            fVar5 = fVar5 / (fVar2 * fVar4);
            if (param_3 < param_4) {
              pfVar13 = pfVar14 + param_3;
              iVar15 = param_4 - param_3;
              pfVar10 = param_5 + iVar9 + param_3 * 100;
              do {
                fVar6 = *pfVar13;
                pfVar13 = pfVar13 + 1;
                iVar15 = iVar15 + -1;
                *pfVar10 = *pfVar10 - fVar5 * fVar6;
                pfVar10 = pfVar10 + 100;
              } while (iVar15 != 0);
            }
            iVar9 = iVar9 + 1;
            *pfVar11 = *pfVar11 - fVar2 * fVar5;
            pfVar11 = pfVar11 + 1;
          } while (iVar9 < param_4);
        }
        if (idx_1ac + 1 < param_4) {
          local_1a0 = param_4 - (idx_1ac + 1);
          pfVar11 = param_1 + idx_1ac + off_198;
          pfVar13 = local_19c;
          do {
            fVar5 = fVar2 * *pfVar11;
            if (param_3 < param_4) {
              pfVar10 = pfVar14 + param_3;
              iVar9 = param_4 - param_3;
              pfVar12 = pfVar13;
              do {
                fVar6 = *pfVar12;
                fVar7 = *pfVar10;
                pfVar12 = pfVar12 + 1;
                pfVar10 = pfVar10 + 1;
                iVar9 = iVar9 + -1;
                fVar5 = fVar6 * fVar7 + fVar5;
              } while (iVar9 != 0);
            }
            fVar5 = fVar5 / (fVar2 * fVar4);
            if (param_3 < param_4) {
              pfVar10 = pfVar14 + param_3;
              iVar9 = param_4 - param_3;
              pfVar12 = pfVar13;
              do {
                fVar6 = *pfVar10;
                pfVar10 = pfVar10 + 1;
                iVar9 = iVar9 + -1;
                *pfVar12 = *pfVar12 - fVar5 * fVar6;
                pfVar12 = pfVar12 + 1;
              } while (iVar9 != 0);
            }
            pfVar13 = pfVar13 + 100;
            local_1a0 = local_1a0 + -1;
            *pfVar11 = *pfVar11 - fVar2 * fVar5;
            pfVar11 = pfVar11 + 100;
          } while (local_1a0 != 0);
        }
        *local_1b0 = -(fVar4 * fVar3);
        if (param_3 < param_4) {
          pfVar11 = pfVar14 + param_3;
          for (iVar9 = param_4 - param_3; iVar9 != 0; iVar9 = iVar9 + -1) {
            *pfVar11 = 0.0;
            pfVar11 = pfVar11 + 1;
          }
        }
      }
      idx_1ac = idx_1ac + 1;
      pfVar14 = pfVar14 + 100;
      off_198 = off_198 + 100;
      local_19c = local_19c + 100;
      local_1b0 = local_1b0 + 0x65;
    } while (idx_1ac < param_3);
  }
  if (param_3 < param_4) {
    local_1bc = param_3 * 100;
    pfVar14 = param_1 + param_3 * 0x65;
    do {
      local_1b4 = 0.0;
      if (param_3 < param_4) {
        iVar9 = param_4 - param_3;
        pfVar11 = pfVar14;
        do {
          fVar2 = fabsf(*pfVar11);
          if (fabsf(*pfVar11) < local_1b4) {
            fVar2 = local_1b4;
          }
          pfVar11 = pfVar11 + 1;
          iVar9 = iVar9 + -1;
          local_1b4 = fVar2;
        } while (iVar9 != 0);
      }
      if (local_1b4 != gFLOAT_0058a8b8) {
        if (param_3 < param_4) {
          iVar9 = param_4 - param_3;
          pfVar11 = pfVar14;
          do {
            iVar9 = iVar9 + -1;
            *pfVar11 = *pfVar11 / local_1b4;
            pfVar11 = pfVar11 + 1;
          } while (iVar9 != 0);
        }
        fVar2 = gFLOAT_0058a8b8;
        if (param_3 < param_4) {
          iVar9 = param_4 - param_3;
          pfVar11 = pfVar14;
          do {
            fVar3 = *pfVar11;
            pfVar11 = pfVar11 + 1;
            iVar9 = iVar9 + -1;
            fVar2 = fVar3 * fVar3 + fVar2;
          } while (iVar9 != 0);
        }
        fVar2 = fabsf(sqrtf(fVar2));
        if (*pfVar14 <= (float)gDOUBLE_0058a8c0) {
          fVar2 = -fVar2;
        }
        fVar3 = fVar2 * (fVar2 + *pfVar14);
        *pfVar14 = fVar2 + *pfVar14;
        iVar9 = 0;
        if (0 < param_4) {
          do {
            fVar4 = gFLOAT_0058a8b8;
            if (param_3 < param_4) {
              pfVar11 = param_5 + local_1bc + iVar9;
              iVar15 = param_4 - param_3;
              pfVar13 = pfVar14;
              do {
                fVar5 = *pfVar13;
                fVar6 = *pfVar11;
                pfVar13 = pfVar13 + 1;
                pfVar11 = pfVar11 + 100;
                iVar15 = iVar15 + -1;
                fVar4 = fVar5 * fVar6 + fVar4;
              } while (iVar15 != 0);
            }
            if (param_3 < param_4) {
              iVar15 = param_4 - param_3;
              pfVar11 = param_5 + iVar9 + local_1bc;
              pfVar13 = pfVar14;
              do {
                fVar5 = *pfVar13;
                pfVar13 = pfVar13 + 1;
                iVar15 = iVar15 + -1;
                *pfVar11 = *pfVar11 - (fVar4 / fVar3) * fVar5;
                pfVar11 = pfVar11 + 100;
              } while (iVar15 != 0);
            }
            iVar9 = iVar9 + 1;
          } while (iVar9 < param_4);
        }
        if (param_3 + 1 < param_4) {
          pfVar11 = param_1 + local_1bc + param_3 + 100;
          local_1a0 = param_4 - (param_3 + 1);
          do {
            fVar4 = gFLOAT_0058a8b8;
            if (param_3 < param_4) {
              iVar9 = param_4 - param_3;
              pfVar13 = pfVar14;
              pfVar10 = pfVar11;
              do {
                fVar5 = *pfVar10;
                fVar6 = *pfVar13;
                pfVar13 = pfVar13 + 1;
                pfVar10 = pfVar10 + 1;
                iVar9 = iVar9 + -1;
                fVar4 = fVar5 * fVar6 + fVar4;
              } while (iVar9 != 0);
            }
            if (param_3 < param_4) {
              iVar9 = param_4 - param_3;
              pfVar13 = pfVar11;
              pfVar10 = pfVar14;
              do {
                fVar5 = *pfVar10;
                pfVar10 = pfVar10 + 1;
                iVar9 = iVar9 + -1;
                *pfVar13 = *pfVar13 - (fVar4 / fVar3) * fVar5;
                pfVar13 = pfVar13 + 1;
              } while (iVar9 != 0);
            }
            pfVar11 = pfVar11 + 100;
            local_1a0 = local_1a0 + -1;
          } while (local_1a0 != 0);
        }
        iVar9 = param_3 + 1;
        *pfVar14 = -(fVar2 * local_1b4);
        if (iVar9 < param_4) {
          pfVar11 = param_1 + local_1bc + iVar9;
          for (iVar15 = param_4 - iVar9; iVar15 != 0; iVar15 = iVar15 + -1) {
            *pfVar11 = 0.0;
            pfVar11 = pfVar11 + 1;
          }
        }
      }
      param_3 = param_3 + 1;
      pfVar14 = pfVar14 + 0x65;
      local_1bc = local_1bc + 100;
    } while (param_3 < param_4);
  }
  return;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004c4f40_FUN_004c4f40.c"
#else
// FUNCTION: CARMA2_C 0x004c4f40
void C2_HOOK_FASTCALL FUN_004c4f40(float* pA, const float* pSource, int pCount, float* pB, const tU8* pTable) {
    const tU8* pbVar1;
    float fVar2;
    float fVar3;
    float fVar4;
    float fVar7;
    float fVar8;
    float fVar9;
    float fVar10;
    float fVar11;
    tU8 bVar5;
    int bVar6;
    int iVar12;
    float* pfVar13;
    float* pfVar14;
    float* pfVar15;
    ptrdiff_t iVar16;
    float* pfVar17;
    int iVar18;
    int iVar19;
    int local_1b4;
    float* local_1b0;
    float* local_1a4;
    float local_190[101];

    iVar12 = 0;
    if (-1 < pCount) {
        bVar5 = pTable[pCount];
        pfVar13 = local_190;
        do {
            pbVar1 = pTable + iVar12;
            iVar12++;
            *pfVar13 = pSource[(tU32)*pbVar1 + (tU32)bVar5 * 100];
            pfVar13++;
        } while (iVar12 <= pCount);
    }
    iVar12 = 0;
    pfVar13 = (float*)pB;
    if (0 < pCount) {
        do {
            pfVar17 = local_190;
            pfVar14 = pfVar13;
            iVar16 = pCount;
            fVar8 = gFLOAT_0058a8b8;
            do {
                fVar2 = *pfVar14;
                fVar3 = *pfVar17;
                pfVar14++;
                pfVar17++;
                iVar16--;
                fVar8 = fVar2 * fVar3 + fVar8;
            } while (iVar16 != 0);
            iVar16 = iVar12 + pCount * 100;
            iVar12++;
            ((float*)pA)[iVar16] = fVar8;
            pfVar13 += 100;
        } while (iVar12 < pCount);
    }
    ((float*)pB)[pCount * 0x65] = 1.0f;
    if (0 < pCount) {
        pfVar13 = (float*)pB + pCount;
        pfVar17 = (float*)pB + pCount * 100;
        iVar12 = pCount;
        do {
            *pfVar13 = 0.0f;
            *pfVar17 = 0.0f;
            pfVar13 += 100;
            pfVar17++;
            iVar12--;
        } while (iVar12 != 0);
        if (0 < pCount) {
            local_1a4 = pB;
            iVar16 = (ptrdiff_t)pCount * 100;
            local_1b0 = pA + pCount;
            pfVar13 = local_190;
            local_1b4 = 100;
            iVar12 = 1;
            pfVar17 = pA;
            do {
                fVar8 = fabsf(*pfVar13);
                *local_1b0 = 0.0f;
                if ((double)fVar8 != gDOUBLE_0058a8c0) {
                    fVar2 = fabsf(*pfVar17);
                    if (fVar2 < fVar8) {
                        fVar2 = fVar8;
                    }
                    fVar8 = *pfVar13 / fVar2;
                    fVar3 = *pfVar17 / fVar2;
                    *pfVar13 = fVar8;
                    fVar9 = fabsf(sqrtf(fVar3 * fVar3 + fVar8 * fVar8));
                    if ((double)fVar3 <= gDOUBLE_0058a8c0) {
                        fVar9 = -fVar9;
                    }
                    iVar19 = pCount + 1;
                    fVar3 = fVar3 + fVar9;
                    fVar10 = fVar8 / (fVar3 * fVar9);
                    fVar11 = fVar3 / (fVar3 * fVar9);
                    pfVar14 = local_1a4;
                    iVar18 = iVar19;
                    if (0 < iVar19) {
                        do {
                            fVar4 = fVar8 * pfVar14[iVar16] + fVar3 * *pfVar14;
                            iVar18--;
                            pfVar14[iVar16] = pfVar14[iVar16] - fVar10 * fVar4;
                            *pfVar14 = *pfVar14 - fVar11 * fVar4;
                            pfVar14++;
                        } while (iVar18 != 0);
                    }
                    if (iVar12 < iVar19) {
                        iVar19 -= iVar12;
                        pfVar15 = pA + local_1b4 + (pfVar13 - local_190);
                        pfVar14 = pfVar13;
                        do {
                            pfVar14++;
                            fVar7 = fVar3 * *pfVar15 + fVar8 * *pfVar14;
                            iVar19--;
                            fVar4 = *pfVar15;
                            *pfVar14 = *pfVar14 - fVar10 * fVar7;
                            *pfVar15 = fVar4 - fVar11 * fVar7;
                            pfVar15 += 100;
                        } while (iVar19 != 0);
                    }
                    *pfVar17 = -(fVar9 * fVar2);
                }
                local_1b0 += 100;
                iVar16 -= 100;
                local_1b4 += 100;
                pfVar13++;
                local_1a4 += 100;
                pfVar17 += 0x65;
                bVar6 = iVar12 < pCount;
                iVar12++;
            } while (bVar6);
        }
    }
    ((float*)pA)[pCount * 0x65] = local_190[pCount];
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004c5220_FUN_004c5220.c"
#else
// FUNCTION: CARMA2_C 0x004c5220
void C2_HOOK_FASTCALL FUN_004c5220(float* pParam1, float* pParam2, const float* pArg1, float* pArg2, const float* pArg3, const tU8* pArg4, int pArg5, tPhysics_group_data** pArg6, int pCount) {
    int iVar2;
    int iVar5;
    int iVar6;
    int iVar7;
    int local_14;
    int local_18;
    int local_c;
    tPhysics_group_data* group;
    float* param_8;
    tPhysics_group_data** param_9;
    float* puVar4;
    float* puVar8;
    float* puVar9;
    float* puVar10;

    iVar5 = 0;
    if (0 < pCount) {
        local_c = pCount;
        param_9 = pArg6;
        do {
            group = *param_9;
            iVar2 = group->count;
            if (0 < iVar2) {
                param_8 = pParam2 + iVar5;
                local_18 = 0;
                puVar4 = pParam2 + iVar5 * 100;
                puVar9 = pParam2 + iVar5 * 0x65;
                local_14 = iVar2;
                do {
                    iVar6 = iVar2;
                    iVar7 = local_18;
                    puVar8 = puVar9;
                    do {
                        iVar6--;
                        pParam1[puVar8 - pParam2] = group->field_0x18[iVar7];
                        *puVar8 = group->field_0x14[iVar7];
                        iVar7++;
                        puVar8++;
                    } while (iVar6 != 0);
                    iVar6 = iVar5;
                    puVar8 = puVar4;
                    puVar10 = param_8;
                    if (0 < iVar5) {
                        do {
                            pParam1[puVar10 - pParam2] = 0.0f;
                            pParam1[puVar8 - pParam2] = 0.0f;
                            *puVar10 = 0.0f;
                            *puVar8 = 0.0f;
                            iVar6--;
                            puVar8++;
                            puVar10 += 100;
                        } while (iVar6 != 0);
                    }
                    param_8 = param_8 + 1;
                    local_18 = local_18 + iVar2;
                    puVar9 += 100;
                    puVar4 += 100;
                    local_14--;
                } while (local_14 != 0);
            }
            iVar5 += iVar2;
            param_9 = param_9 + 1;
            local_c--;
        } while (local_c != 0);
    }
    if (pArg5 - iVar5 == 1) {
        FUN_004c4f40(pParam1, pArg1, iVar5, pParam2, pArg4);
    } else if (iVar5 < pArg5) {
        FUN_004c4850(pParam1, pArg1, iVar5, pArg5, pParam2, pArg4);
    }
    iVar5 = 0;
    if (0 < pArg5) {
        do {
            *pArg2 = pArg3[pArg4[iVar5]];
            iVar5++;
            pArg2++;
        } while (iVar5 < pArg5);
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004c5e00
tCollision_shape_box* C2_HOOK_FASTCALL AllocateBoxCollisionShape(int pType) {
    tCollision_shape_box* result;

    C2_HOOK_BUG_ON(sizeof(tCollision_shape_box) != 56);
    result = BrMemAllocate(sizeof(tCollision_shape_box), pType);
    result->common.type = kCollisionShapeType_Box;
    return result;
}

#pragma auto_inline(off)
// FUNCTION: CARMA2_HW 0x004c5d10
tCollision_shape_sphere* C2_HOOK_FASTCALL AllocateShapeSphere(int pType) {
    tCollision_shape_sphere* result;

    C2_HOOK_BUG_ON(sizeof(tCollision_shape_sphere) != 76);
    result = BrMemAllocate(sizeof(tCollision_shape_sphere), pType);
    result->common.type = kCollisionShapeType_Sphere;
    return result;
}
#pragma auto_inline(on)

#ifdef C2_USE_ASM
#include "asm/game/physics/004c5d70_AllocateShapePolyhedron.c"
#else
// FUNCTION: CARMA2_C 0x004c5d70
tCollision_shape_polyhedron* C2_HOOK_FASTCALL AllocateShapePolyhedron(int pCount_points, int pType) {
    tCollision_shape_polyhedron* result;
    tU8* raw_memory;
    int count_edges;

    C2_HOOK_BUG_ON(sizeof(tCollision_shape_polyhedron) != 80);
    C2_HOOK_BUG_ON(sizeof(tPolyhedron_edge_indexes) != 2);
    count_edges = (pCount_points - 2) * 3;
    result = BrMemAllocate(sizeof(tCollision_shape_polyhedron) + pCount_points * sizeof(br_vector3)
        + count_edges * sizeof(tPolyhedron_edge_indexes) + (pCount_points - 2) * 2 * sizeof(br_vector4), (br_uint_8)pType);
    raw_memory = (tU8*)result + sizeof(tCollision_shape_polyhedron);

    result->polyhedron.points = (br_vector3*)raw_memory;
    raw_memory += pCount_points * sizeof(br_vector3);

    result->polyhedron.edges = (tPolyhedron_edge_indexes*)raw_memory;
    raw_memory += count_edges * sizeof(tPolyhedron_edge_indexes);

    result->polyhedron.planes = (br_vector4*)raw_memory;

    result->polyhedron.count_points = 0;
    result->polyhedron.count_edges = 0;
    result->polyhedron.count_planes = 0;
    result->common.type = kCollisionShapeType_Polyhedron;
    return result;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004c5dc0_AllocateWireFrameCollisionShape.c"
#else
// FUNCTION: CARMA2_C 0x004c5dc0
tCollision_shape_wireframe* C2_HOOK_FASTCALL AllocateWireFrameCollisionShape(int pCount_points, int pCount_lines, br_uint_8 pType) {
    tCollision_shape_wireframe* result;
    tU8* raw_memory;

    C2_HOOK_BUG_ON(sizeof(tCollision_shape_wireframe) != 72);
    C2_HOOK_BUG_ON(sizeof(tPolyhedron_edge_indexes) != 2);
    result = BrMemAllocate(sizeof(tCollision_shape_wireframe) + pCount_points * sizeof(br_vector3) + pCount_lines * sizeof(tPolyhedron_edge_indexes), pType);
    raw_memory = (tU8*)result;

    raw_memory += sizeof(tCollision_shape_wireframe);

    result->wireframe.points = (br_vector3*)raw_memory;
    raw_memory += pCount_points * sizeof(br_vector3);

    result->wireframe.lines = (tPolyhedron_edge_indexes*)raw_memory;
    result->wireframe.count_lines = pCount_lines;
    result->wireframe.count_points = pCount_points;
    result->common.type = kCollisionShapeType_Wireframe;
    return result;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/00488b00_ReadMechanicsShapes.c"
#else
// FUNCTION: CARMA2_C 0x00488b00
void C2_HOOK_FASTCALL ReadMechanicsShapes(tPhysics_shape** pShape, FILE* pF) {
    int i;
    int count;

    /* Number of 'Bounding shapes' entries. */
    count = GetAnInt(pF);

    for (i = 0; i < count; i++) {
        char s[256];
        tPhysics_shape* shape;

        GetAString(pF, s);
        if (DRStricmp(s, "box") == 0) {

            shape = (tPhysics_shape*)AllocateBoxCollisionShape(kMem_collision_shape);
            GetThreeFloats(pF,
                &shape->box.common.bb.min.v[0],
                &shape->box.common.bb.min.v[1],
                &shape->box.common.bb.min.v[2]);
            GetThreeFloats(pF,
                &shape->box.common.bb.max.v[0],
                &shape->box.common.bb.max.v[1],
                &shape->box.common.bb.max.v[2]);
        } else if (DRStricmp(s, "polyhedron") == 0) {
            int count_points;
            int j;

            /* number of points */
            count_points = GetAnInt(pF);
            if (count_points > 32) {
 /* FIXME: magic number */
                sprintf(s, "Ow! Physics shape is mad (having %d points is silly)", count_points);
                PDFatalError(s);
            }
            shape = (tPhysics_shape*)AllocateShapePolyhedron(count_points, kMem_collision_shape);

            shape->polyhedron.polyhedron.count_points = count_points;
            for (j = 0; j < count_points; j++) {
                GetThreeFloats(pF,
                    &shape->polyhedron.polyhedron.points[j].v[0],
                    &shape->polyhedron.polyhedron.points[j].v[1],
                    &shape->polyhedron.polyhedron.points[j].v[2]);
            }
        } else if (DRStricmp(s, "sphere") == 0) {

            shape = (tPhysics_shape*)AllocateShapeSphere(kMem_collision_shape);

            shape->sphere.sphere.radius = GetAScalar(pF);
            GetThreeFloats(pF,
                &shape->sphere.sphere.center.v[0],
                &shape->sphere.sphere.center.v[1],
                &shape->sphere.sphere.center.v[2]);
        } else if (DRStricmp(s, "wire") == 0) {
            br_vector3 points[64];
            int count_points;
            int count_lines;
            int j;

            count_points = GetAnInt(pF);
            if (count_points > CARPOCALYPSE2_ASIZE(points)) {
                FatalError(kFatalError_TooManyExtraPointsForCarIndex_S, " Too many points in wire frame shape ");
            }
            for (j = 0; j < count_points; j++) {
                GetThreeFloats(pF, &points[j].v[0], &points[j].v[1], &points[j].v[2]);
            }
            count_lines = GetAnInt(pF);
            shape = (tPhysics_shape*)AllocateWireFrameCollisionShape(count_points, count_lines, kMem_collision_shape);

            for (j = 0; j < count_points; j++) {
                BrVector3Copy(&shape->wireframe.wireframe.points[j], &points[j]);
            }
            for (j = 0; j < count_lines; j++) {
                int index1, index2;

                GetPairOfInts(pF, &index1, &index2);
                shape->wireframe.wireframe.lines[j].index1 = index1;
                shape->wireframe.wireframe.lines[j].index2 = index2;
            }
        } else {
            FatalError(kFatalError_ShapeDataIsWrong);
        }
        FillInShape(shape);
        *pShape = shape;
        pShape = &shape->common.next;
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004c60a0_UpdateCollisionObject.c"
#else
// FUNCTION: CARMA2_C 0x004c60a0
void C2_HOOK_FASTCALL UpdateCollisionObject(tPhysics_object* pCollision_info) {
    tPhysics_shape* shape;
    tPhysics_shape* current;

    shape = pCollision_info->shape;
    if (shape == NULL) {
        return;
    }
    pCollision_info->bb1 = shape->common.bb;

    for (current = shape->common.next; current != NULL; current = current->common.next) {
        int i;

        for (i = 0; i < 3; i++) {
            pCollision_info->bb1.min.v[i] = pCollision_info->bb1.min.v[i] < current->common.bb.min.v[i]
                ? pCollision_info->bb1.min.v[i] : current->common.bb.min.v[i];
            pCollision_info->bb1.max.v[i] = pCollision_info->bb1.max.v[i] > current->common.bb.max.v[i]
                ? pCollision_info->bb1.max.v[i] : current->common.bb.max.v[i];
        }
    }
    pCollision_info->bb2 = pCollision_info->bb1;

    pCollision_info->radius_squared = MAX(CARPOCALYPSE2_SQR(pCollision_info->bb2.min.v[0]), CARPOCALYPSE2_SQR(pCollision_info->bb2.max.v[0]))
            + MAX(CARPOCALYPSE2_SQR(pCollision_info->bb2.min.v[1]), CARPOCALYPSE2_SQR(pCollision_info->bb2.max.v[1]))
            + MAX(CARPOCALYPSE2_SQR(pCollision_info->bb2.min.v[2]), CARPOCALYPSE2_SQR(pCollision_info->bb2.max.v[2]));
    pCollision_info->radius = sqrtf(pCollision_info->radius_squared);
}
#endif

// Collinear

static br_scalar C2_HOOK_FASTCALL PlaneValue(const br_vector4* pPlane, const br_vector3* pP) {

    return BrVector3Dot(pPlane, pP) + pPlane->v[3];
}

/* Unit normal of the plane spanned by pA x pB, computed with the original's
 * precision: VC5 kept each cross-product component on the x87 stack (80-bit)
 * until it was stored as a float, then took the length of the stored floats
 * the same way.  Float products cancel for nearly parallel edges and drop to
 * the (1, 0, 0) fallback where the original still found a plane, which made
 * the convex-hull builders keep different points.  pOut may alias neither input. */
static void HullCrossNormalise(br_vector3* pOut, const br_vector3* pA, const br_vector3* pB) {
    double length;

    pOut->v[0] = (float)((double)pA->v[1] * pB->v[2] - (double)pA->v[2] * pB->v[1]);
    pOut->v[1] = (float)((double)pA->v[2] * pB->v[0] - (double)pA->v[0] * pB->v[2]);
    pOut->v[2] = (float)((double)pA->v[0] * pB->v[1] - (double)pA->v[1] * pB->v[0]);
    length = sqrt((double)pOut->v[0] * pOut->v[0] + (double)pOut->v[1] * pOut->v[1] + (double)pOut->v[2] * pOut->v[2]);
    if (length > BR_SCALAR_EPSILON * 2) {
        length = 1.0 / length;
        pOut->v[0] = (float)(pOut->v[0] * length);
        pOut->v[1] = (float)(pOut->v[1] * length);
        pOut->v[2] = (float)(pOut->v[2] * length);
    } else {
        BrVector3Set(pOut, 1.f, 0.f, 0.f);
    }
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004211f0_ProcessTetrahedronPolyhedronCollisionShape.c"
#else
// FUNCTION: CARMA2_C 0x004211f0
tPhysicsError C2_HOOK_FASTCALL ProcessTetrahedronPolyhedronCollisionShape(tCollision_shape_polyhedron_data* pPolyhedron, tPolyhedron_edge_indexes* pEdges) {
    int first_non_colinear;
    int i;
    br_vector3 tv2;
    br_vector3 tv1;

    first_non_colinear = 0;
    while (Collinear(&pPolyhedron->points[first_non_colinear + 0], &pPolyhedron->points[first_non_colinear + 1], &pPolyhedron->points[first_non_colinear + 2])) {
        first_non_colinear++;
        if (first_non_colinear == pPolyhedron->count_points - 3) {
            return ePhysicsError_UnknownShapeType;
        }
    }

    if (first_non_colinear != 0) {
        BrVector3Copy(&pPolyhedron->points[0], &pPolyhedron->points[first_non_colinear + 0]);
        BrVector3Copy(&pPolyhedron->points[1], &pPolyhedron->points[first_non_colinear + 1]);
        BrVector3Copy(&pPolyhedron->points[2], &pPolyhedron->points[first_non_colinear + 2]);
    }
    pPolyhedron->edges[0].index1 = 0;
    pPolyhedron->edges[0].index2 = 1;
    pPolyhedron->edges[1].index1 = 1;
    pPolyhedron->edges[1].index2 = 2;
    pPolyhedron->edges[2].index1 = 0;
    pPolyhedron->edges[2].index2 = 2;

    /* PlaneEquation */
    BrVector3Sub(&tv1, &pPolyhedron->points[2], &pPolyhedron->points[1]);
    BrVector3Sub(&tv2, &pPolyhedron->points[1], &pPolyhedron->points[0]);
    HullCrossNormalise((br_vector3*)&pPolyhedron->planes[0], &tv2, &tv1);
    pPolyhedron->planes[0].v[3] = -BrVector3Dot(&pPolyhedron->planes[0], &pPolyhedron->points[0]);

    pEdges[2].index1 = 0;
    pEdges[1].index1 = 0;
    pEdges[0].index1 = 0;

    for (i = 0; i < pPolyhedron->count_points; i++) {

        if (fabsf(PlaneValue(&pPolyhedron->planes[0], &pPolyhedron->points[i])) > 1e-6f) {
            break;
        }
    }
    if (i == pPolyhedron->count_points) {
        return 7;
    }
    BrVector3Copy(&pPolyhedron->points[3], &pPolyhedron->points[i]);
    /* Points inside the polyhedron must have positive plane value */
    if (PlaneValue(&pPolyhedron->planes[0], &pPolyhedron->points[i]) < 1e-6f) {
        BrVector4Negate(&pPolyhedron->planes[0], &pPolyhedron->planes[0]);
    }
    for (i = 0; i < 3; i++) {
        int o;
        int o_i;

        o = i + 1;
        o_i = o % 3;

        pPolyhedron->edges[3 + i].index1 = i;
        pPolyhedron->edges[3 + i].index2 = 3;

        /* PlaneEquation */
        BrVector3Sub(&tv1, &pPolyhedron->points[3], &pPolyhedron->points[i]);
        BrVector3Sub(&tv2, &pPolyhedron->points[o_i], &pPolyhedron->points[i]);
        HullCrossNormalise((br_vector3*)&pPolyhedron->planes[o], &tv1, &tv2);
        pPolyhedron->planes[o].v[3] = -BrVector3Dot(&pPolyhedron->planes[o], &pPolyhedron->points[3]);

        pEdges[i].index2 = o;
        pEdges[3 + i].index1 = o;
        pEdges[3 + i].index2 = 1 + (o + 1) % 3;
    }

    for (i = 0; i < 3; i++) {

        if (PlaneValue(&pPolyhedron->planes[1 + i], &pPolyhedron->points[(2 + i) % 3]) < 1e-6f) {
            BrVector4Negate(&pPolyhedron->planes[1 + i], &pPolyhedron->planes[1 + i]);
        }
    }

    pPolyhedron->count_points = 4;
    pPolyhedron->count_planes = 4;
    pPolyhedron->count_edges = 6;
    return ePhysicsError_Ok;
}
#endif

static tPlane_side calculate_plane_side(br_vector4* pPlane, br_vector3* pPoint) {
    br_scalar s;

    s = PlaneValue(pPlane, pPoint);
    if (s < -1e-6f) {
        return ePlaneSide_negative;
    } else if (s >= 1e-6f) {
        return ePlaneSide_positive;
    } else {
        return ePlaneSide_zero;
    }
}

#ifdef C2_USE_ASM
#include "asm/game/physics/00421790_PolyhedronCollisionShape_AddPoint.c"
#else
// FUNCTION: CARMA2_C 0x00421790
int C2_HOOK_FASTCALL PolyhedronCollisionShape_AddPoint(tCollision_shape_polyhedron_data* pPolyhedron, br_vector3* pVertex, tU8 pVertex_index, tPolyhedron_edge_indexes* pEdge_to_plane_indices) {
    tPlane_side plane_side_buffer[596];
    tPolyhedron_edge_indexes new_edge_to_plane_indices[894];
    tPolyhedron_edge_indexes new_edges[894];
    br_vector4 new_planes[596];
    int positive_side_edges[596];
    int all_positive;
    int i;
    int j;
    int count_new_planes;
    int count_new_edges;
    int final_count_edges;
    int final_count_planes;

    all_positive = 1;
    for (i = 0; i < pPolyhedron->count_planes; i++) {
        plane_side_buffer[i] = calculate_plane_side(&pPolyhedron->planes[i], pVertex);
        all_positive &= plane_side_buffer[i] != ePlaneSide_negative;
    }
    /* If all positive ==> point is inside polyhedron */
    if (all_positive) {
        return 0;
    }

    count_new_planes = 0;
    count_new_edges = 0;

    for (i = 0; i < pPolyhedron->count_edges; i++) {
        tU8 plane1;
        tPlane_side side1;
        tU8 plane2;
        tPlane_side side2;

        plane1 = pEdge_to_plane_indices[i].index1;
        side1 = plane_side_buffer[plane1];
        plane2 = pEdge_to_plane_indices[i].index2;
        side2 = plane_side_buffer[plane2];
        positive_side_edges[i] = side1 == ePlaneSide_positive || side2 == ePlaneSide_positive;
        if ((side1 ^ side2) & ePlaneSide_negative) {
            /* Exactly one plane of edge has vertex on negative side */
            if (!(side1 & ePlaneSide_zero) && !(side2 & ePlaneSide_zero)) {
                br_vector3* v1,* v2;
                br_vector3 tv1, tv2;
                br_vector4 *new_plane;
                /* vertex does not lie on edge */
                v1 = &pPolyhedron->points[pPolyhedron->edges[i].index1];
                v2 = &pPolyhedron->points[pPolyhedron->edges[i].index2];
                BrVector3Sub(&tv1, pVertex, v1);
                BrVector3Sub(&tv2, v2, v1);
                new_plane = &new_planes[count_new_planes];
                HullCrossNormalise((br_vector3*)new_plane, &tv1, &tv2);
                if (BrVector3Dot(&pPolyhedron->planes[plane1], &pPolyhedron->planes[plane1]) * BrVector3Dot(new_plane, &pPolyhedron->planes[plane2])
                        - BrVector3Dot(&pPolyhedron->planes[plane1], &pPolyhedron->planes[plane2]) * BrVector3Dot(new_plane, &pPolyhedron->planes[plane1]) < 0.f) {
                    BrVector4Negate(new_plane, new_plane);
                }
                new_plane->v[3] = -BrVector3Dot(new_plane, pVertex);
                if (side1 == ePlaneSide_positive) {
                    pEdge_to_plane_indices[i].index2 = count_new_planes + pPolyhedron->count_planes;
                } else {
                    pEdge_to_plane_indices[i].index1 = count_new_planes + pPolyhedron->count_planes;
                }

                for (j = 0; j < count_new_edges; j++) {
                    if (new_edges[j].index1 == pPolyhedron->edges[i].index1 && new_edges[j].index2 == pVertex_index) {
                        new_edge_to_plane_indices[j].index2 = count_new_planes + pPolyhedron->count_planes;
                        break;
                    }
                }
                if (j >= count_new_edges) {
                    new_edges[count_new_edges].index1 = pPolyhedron->edges[i].index1;
                    new_edges[count_new_edges].index2 = pVertex_index;
                    new_edge_to_plane_indices[count_new_edges].index1 = count_new_planes + pPolyhedron->count_planes;
                    count_new_edges += 1;
                }

                for (j = 0; j < count_new_edges; j++) {
                    if (new_edges[j].index1 == pPolyhedron->edges[i].index2 && new_edges[j].index2 == pVertex_index) {
                        new_edge_to_plane_indices[j].index2 = count_new_planes + pPolyhedron->count_planes;
                        count_new_planes += 1;
                        break;
                    }
                }
                if (j >= count_new_edges) {
                    new_edges[count_new_edges].index1 = pPolyhedron->edges[i].index2;
                    new_edges[count_new_edges].index2 = pVertex_index;
                    new_edge_to_plane_indices[count_new_edges].index1 = count_new_planes + pPolyhedron->count_planes;
                    count_new_edges += 1;
                    count_new_planes += 1;
                }
            } else {
                if (!(side1 & ePlaneSide_zero)) {
                    plane1 = plane2;
                }

                for (j = 0; j < count_new_edges; j++) {
                    if (new_edges[j].index1 == pPolyhedron->edges[i].index1 && new_edges[j].index2 == pVertex_index) {
                        new_edge_to_plane_indices[j].index2 = plane1;
                        break;
                    }
                }
                if (j >= count_new_edges) {
                    new_edges[count_new_edges].index1 = pPolyhedron->edges[i].index1;
                    new_edges[count_new_edges].index2 = pVertex_index;
                    new_edge_to_plane_indices[count_new_edges].index1 = plane1;
                    count_new_edges += 1;
                }

                for (j = 0; j < count_new_edges; j++) {
                    if (new_edges[j].index1 == pPolyhedron->edges[i].index2 && new_edges[j].index2 == pVertex_index) {
                        new_edge_to_plane_indices[j].index2 = plane1;
                        break;
                    }
                }
                if (j >= count_new_edges) {
                    new_edges[count_new_edges].index1 = pPolyhedron->edges[i].index2;
                    new_edges[count_new_edges].index2 = pVertex_index;
                    new_edge_to_plane_indices[count_new_edges].index1 = plane1;
                    count_new_edges += 1;
                }

            }
        }
    }

    final_count_edges = 0;
    for (i = 0; i < pPolyhedron->count_edges; i++) {
        if (positive_side_edges[i]) {
            if (i != final_count_edges) {
                pPolyhedron->edges[final_count_edges] = pPolyhedron->edges[i];
                pEdge_to_plane_indices[final_count_edges] = pEdge_to_plane_indices[i];
            }
            final_count_edges += 1;
        }
    }
    for (i = 0; i < count_new_edges; i++) {
        pPolyhedron->edges[final_count_edges] = new_edges[i];
        pEdge_to_plane_indices[final_count_edges] = new_edge_to_plane_indices[i];
        final_count_edges += 1;
    }
    pPolyhedron->count_edges = final_count_edges;

    final_count_planes = 0;
    for (i = 0; i < pPolyhedron->count_planes; i++) {
        if (!(plane_side_buffer[i] & ePlaneSide_negative)) {
            if (i != final_count_planes) {
                BrVector4Copy(&pPolyhedron->planes[final_count_planes], &pPolyhedron->planes[i]);
                for (j = 0; j < pPolyhedron->count_edges; j++) {
                    if (pEdge_to_plane_indices[j].index1 == i) {
                        pEdge_to_plane_indices[j].index1 = final_count_planes;
                    } else if (pEdge_to_plane_indices[j].index2 == i) {
                        pEdge_to_plane_indices[j].index2 = final_count_planes;
                    }
                }
            }
            final_count_planes += 1;
        }
    }
    for (i = 0; i < count_new_planes; i++) {
        BrVector4Copy(&pPolyhedron->planes[final_count_planes], &new_planes[i]);
        for (j = 0; j < pPolyhedron->count_edges; j++) {
            if (pEdge_to_plane_indices[j].index1 == pPolyhedron->count_planes + i) {
                pEdge_to_plane_indices[j].index1 = final_count_planes;
            } else if (pEdge_to_plane_indices[j].index2 == pPolyhedron->count_planes + i) {
                pEdge_to_plane_indices[j].index2 = final_count_planes;
            }
        }
        final_count_planes += 1;
    }
    pPolyhedron->count_planes = final_count_planes;
    return 1;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/00420d60_SignedTwiceAreaOf3DTriangle.c"
#else
// FUNCTION: CARMA2_C 0x00420d60
br_scalar C2_HOOK_FASTCALL SignedTwiceAreaOf3DTriangle(const br_vector3* pV1, const br_vector3* pV2) {
    br_scalar x;
    br_scalar y;
    br_scalar z;

    y = pV1->v[2] * pV2->v[0] - pV1->v[0] * pV2->v[2];
    x = pV1->v[1] * pV2->v[2] - pV1->v[2] * pV2->v[1];
    z = pV1->v[0] * pV2->v[1] - pV1->v[1] * pV2->v[0];
    return x * gPhysics_reference_normal_comparison.v[0] + y * gPhysics_reference_normal_comparison.v[1] + z * gPhysics_reference_normal_comparison.v[2];
}
#endif

#pragma inline_depth(0)
// FUNCTION: CARMA2_HW 0x00420dc0
int C2_HOOK_CDECL CompareAngle(const void* pLhs, const void* pRhs) {
    tCollision_shape_polyhedron_data* polyhedron;
    br_scalar s1, s2;
    br_vector3 tv1, tv2;
    const int* const pIndex1 = pLhs;
    const int* const pIndex2 = pRhs;

    polyhedron = gPolyhedron_to_sort;
    BrVector3Sub(&tv1, &polyhedron->points[*pIndex1], &polyhedron->points[0]);
    BrVector3Sub(&tv2, &polyhedron->points[*pIndex2], &polyhedron->points[0]);
    s1 = SignedTwiceAreaOf3DTriangle(&tv1, &tv2);
    if (s1 > 1e-6f) {
        return -1;
    }
    if (s1 < -1e-6f) {
        return 1;
    }
    s1 = BrVector3Length(&tv1);
    s2 = BrVector3Length(&tv2);
    if (s1 < s2) {
        return -1;
    }
    if (s1 > s2) {
        return 1;
    }
    return 0;
}
#pragma inline_depth()

#ifdef C2_USE_ASM
#include "asm/game/physics/00420910_AddPolyhedronCollisionShapePlanes.c"
#else
// FUNCTION: CARMA2_C 0x00420910
tPhysicsError C2_HOOK_FASTCALL AddPolyhedronCollisionShapePlanes(tCollision_shape_polyhedron_data* pPolyhedron) {
    int first_vertex;
    br_vector3 tv1;
    br_vector3 tv2;
    int i;
    int indices_buffer[301];
    br_vector3 point_buffer[300];
    int index_min;
    int new_count_points;
    int read_idx;
    int write_idx;

    for (first_vertex = 0; Collinear(&pPolyhedron->points[first_vertex + 0], &pPolyhedron->points[first_vertex + 1], &pPolyhedron->points[first_vertex + 2]); first_vertex++) {
        if (first_vertex == pPolyhedron->count_points - 3) {
            return ePhysicsError_UnknownShapeType;
        }
    }
    BrVector3Sub(&tv1, &pPolyhedron->points[first_vertex + 1], &pPolyhedron->points[first_vertex + 0]);
    BrVector3Sub(&tv2, &pPolyhedron->points[first_vertex + 2], &pPolyhedron->points[first_vertex + 0]);
    HullCrossNormalise(&gPhysics_reference_normal_comparison, &tv1, &tv2);

    index_min = 0;
    for (i = 1; i < pPolyhedron->count_points; i++) {

        if (pPolyhedron->points[i].v[0] < pPolyhedron->points[index_min].v[0]
                || (pPolyhedron->points[i].v[0] == pPolyhedron->points[index_min].v[0]
                        && (pPolyhedron->points[i].v[1] < pPolyhedron->points[index_min].v[1]
                            || (pPolyhedron->points[i].v[1] == pPolyhedron->points[index_min].v[1]
                               && pPolyhedron->points[i].v[2] < pPolyhedron->points[index_min].v[2])))) {
            index_min = i;
        }
    }

    BrVector3Copy(&tv1, &pPolyhedron->points[0]);
    BrVector3Copy(&pPolyhedron->points[0], &pPolyhedron->points[index_min]);
    BrVector3Copy(&pPolyhedron->points[index_min], &tv1);
    for (i = 0; i < pPolyhedron->count_points; i++) {
        indices_buffer[i + 1] = i;
    }
    gPolyhedron_to_sort = pPolyhedron;
    qsort(&indices_buffer[2], pPolyhedron->count_points - 1, sizeof(indices_buffer[1]), (int(C2_HOOK_CDECL*)(const void*, const void*))CompareAngle);
    indices_buffer[0] = indices_buffer[pPolyhedron->count_points];
    indices_buffer[1] = 0;

    new_count_points = 1;
    read_idx = 2;
    write_idx = 1;
    for (i = 1; i < pPolyhedron->count_points; ) {
        BrVector3Sub(&tv1, &pPolyhedron->points[indices_buffer[write_idx]], &pPolyhedron->points[indices_buffer[write_idx - 1]]);
        BrVector3Sub(&tv2, &pPolyhedron->points[indices_buffer[read_idx]], &pPolyhedron->points[indices_buffer[write_idx]]);

        if (SignedTwiceAreaOf3DTriangle(&tv1, &tv2) <= 1e-6f) {
            new_count_points -= 1;
            write_idx -= 1;
        } else {
            write_idx += 1;
            new_count_points += 1;
            indices_buffer[write_idx] = indices_buffer[read_idx];
            read_idx += 1;
            i++;
        }
    }
    pPolyhedron->count_points = new_count_points;
    pPolyhedron->count_edges = new_count_points;
    pPolyhedron->count_planes = 1;
    for (i = 0; i < new_count_points; i++) {
        BrVector3Copy(&point_buffer[i], &pPolyhedron->points[indices_buffer[i]]);
    }
    for (i = 0; i < new_count_points; i++) {
        BrVector3Copy(&pPolyhedron->points[i], &point_buffer[i]);
        pPolyhedron->edges[i].index1 = i + 0;
        pPolyhedron->edges[i].index2 = i + 1;
    }
    pPolyhedron->edges[0].index2 = 0;
    BrVector3Copy(&pPolyhedron->planes[0], &gPhysics_reference_normal_comparison);
    pPolyhedron->planes[0].v[3] = BrVector3Dot(&pPolyhedron->planes[0], &pPolyhedron->points[0]);
    return ePhysicsError_Ok;
}
#endif

// FUNCTION: CARMA2_HW 0x004c5eb0
void C2_HOOK_FASTCALL GetBoundsFromPointList(const br_vector3* pVertices, int pCount_vertices, br_bounds3* pBounds) {
    int i;

    BrVector3Copy(&pBounds->min, &pVertices[0]);
    BrVector3Copy(&pBounds->max, &pVertices[0]);
    for (i = 1; i < pCount_vertices; i++) {
        int j;

        for (j = 0; j < 3; j++) {
            if (pVertices[i].v[j] < pBounds->min.v[j]) {
                pBounds->min.v[j] = pVertices[i].v[j];
            } else if (pVertices[i].v[j] > pBounds->max.v[j]) {
                pBounds->max.v[j] = pVertices[i].v[j];
            }
        }
    }
}

#ifdef C2_USE_ASM
#include "asm/game/physics/00420fb0_ConvexHull3D.c"
#else
// FUNCTION: CARMA2_C 0x00420fb0
tPhysicsError C2_HOOK_FASTCALL ConvexHull3D(tCollision_shape_polyhedron_data* pPolyhedron) {
    int original_count_points;
    br_vector3 original_points[300];
    tPolyhedron_edge_indexes indices[894];

    if (pPolyhedron->count_points > CARPOCALYPSE2_ASIZE(original_points)) {
        pPolyhedron->count_points = CARPOCALYPSE2_ASIZE(original_points);
    }

    original_count_points = pPolyhedron->count_points;
    /* Only count_points entries are live in the heap block allocated by
     * AllocateShapePolyhedron; copying the full 300-entry scratch array would
     * over-read past the allocation (and the restore below would over-write
     * it).  The retail 32-bit build gets away with the full copy because its
     * allocator has enough slack. */
    memcpy(original_points, pPolyhedron->points, original_count_points * sizeof(br_vector3));
    switch (ProcessTetrahedronPolyhedronCollisionShape(pPolyhedron, indices)) {
    case ePhysicsError_Ok: {
        int new_count_points;
        int i;
        int j;

        new_count_points = 4;
        for (i = 0; i < original_count_points; i++) {

            if (PolyhedronCollisionShape_AddPoint(pPolyhedron, &original_points[i], new_count_points, indices)) {
                if (i != new_count_points) {
                    BrVector3Copy(&pPolyhedron->points[new_count_points], &original_points[i]);
                }
                new_count_points++;
            }
        }
        pPolyhedron->count_points = new_count_points;

        new_count_points = 0;
        for (i = 0; i < pPolyhedron->count_points; i++) {

            for (j = 0; j < pPolyhedron->count_edges; j++) {
                if (i == pPolyhedron->edges[j].index1 || i == pPolyhedron->edges[j].index2) {
                    break;
                }
            }
            if (j >= pPolyhedron->count_edges) {
                continue;
            }
            if (i != new_count_points) {
                BrVector3Copy(&pPolyhedron->points[new_count_points], &pPolyhedron->points[i]);
                for (j = 0; j < pPolyhedron->count_edges; j++) {
                    if (pPolyhedron->edges[j].index1 == i) {
                        pPolyhedron->edges[j].index1 = new_count_points;
                    } else if (pPolyhedron->edges[j].index2 == i) {
                        pPolyhedron->edges[j].index2 = new_count_points;
                    }
                }
            }
            new_count_points++;
        }
        pPolyhedron->count_points = new_count_points;
        return ePhysicsError_Ok;
    }
    default: {
        tPhysicsError err;

        pPolyhedron->count_points = original_count_points;
        memcpy(pPolyhedron->points, original_points, original_count_points * sizeof(br_vector3));
        err = AddPolyhedronCollisionShapePlanes(pPolyhedron);
        if (err == ePhysicsError_Ok) {
            return ePhysicsError_WireFrameHasNoPoints;
        }
        return err;
    }
    case ePhysicsError_UnknownShapeType:
        return ePhysicsError_UnknownShapeType;
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/00422030_FUN_00422030.c"
#else
// FUNCTION: CARMA2_C 0x00422030
int C2_HOOK_FASTCALL FUN_00422030(br_model* pModel, int pCount_vertices, int* pVertex_indices) {
    float* distances;
    int removed[512];
    int count_vertices;
    int distance_offset;
    int remove_count;
    int i;

    count_vertices = pModel->nvertices;
    if (count_vertices > 512) {
        count_vertices = 512;
    }
    if (count_vertices <= pCount_vertices) {
        return 3;
    }
    distances = BrMemAllocate(count_vertices * count_vertices / 2 * sizeof(float), 0x80);
    if (distances == NULL) {
        return 4;
    }

    distance_offset = 0;
    i = 0;
    if (count_vertices != 0) {
        int vertex_offset;

        vertex_offset = 0;
        do {
            if (vertex_offset > 0) {
                float* row;
                int j;
                int inner_offset;

                row = distances + distance_offset;
                distance_offset += i;
                j = i;
                inner_offset = 0;
                do {
                    row[0] =
                        (*(float*)((char*)pModel->vertices + vertex_offset + 8) - *(float*)((char*)pModel->vertices + inner_offset + 8)) * (*(float*)((char*)pModel->vertices + vertex_offset + 8) - *(float*)((char*)pModel->vertices + inner_offset + 8))
                        + (*(float*)((char*)pModel->vertices + vertex_offset + 4) - *(float*)((char*)pModel->vertices + inner_offset + 4)) * (*(float*)((char*)pModel->vertices + vertex_offset + 4) - *(float*)((char*)pModel->vertices + inner_offset + 4))
                        + (*(float*)((char*)pModel->vertices + vertex_offset) - *(float*)((char*)pModel->vertices + inner_offset)) * (*(float*)((char*)pModel->vertices + vertex_offset) - *(float*)((char*)pModel->vertices + inner_offset));
                    row++;
                    inner_offset += 0x28;
                    j--;
                } while (j != 0);
            }
            i++;
            vertex_offset += 0x28;
        } while (i < count_vertices);
    }

    memset(removed, 0, count_vertices * sizeof(removed[0]));
    remove_count = count_vertices - pCount_vertices;
    do {
        int index1;
        int index2;
        float min_distance;
        /* The asm adds the square roots on the x87 stack and never stores the sums:
         * on symmetric clouds (e.g. collinear points) the two sums tie and float
         * rounding picked the other vertex. */
        double sum1;
        double sum2;

        min_distance = 3.4028235e+38f;
        for (i = 0; i < count_vertices; i++) {
            if (removed[i] == 0) {
                int j;

                for (j = 0; j < i; j++) {
                    if (removed[j] == 0) {
                        int distance_index;
                        float distance;

                        if (j < i) {
                            distance_index = ((i - 1) * i >> 1) + j;
                        } else {
                            distance_index = ((j - 1) * j >> 1) + i;
                        }
                        distance = distances[distance_index];
                        if (distance < min_distance) {
                            index1 = i;
                            index2 = j;
                            min_distance = distance;
                        }
                    }
                }
            }
        }

        sum1 = gFLOAT_00589954;
        sum2 = gFLOAT_00589954;
        for (i = 0; i < count_vertices; i++) {
            if (removed[i] == 0 && i != index1 && i != index2) {
                int distance_index;

                if (i < index1) {
                    distance_index = ((index1 - 1) * index1 >> 1) + i;
                } else {
                    distance_index = ((i - 1) * i >> 1) + index1;
                }
                sum1 = sqrt(distances[distance_index]) + sum1;

                if (i < index2) {
                    distance_index = ((index2 - 1) * index2 >> 1) + i;
                } else {
                    distance_index = ((i - 1) * i >> 1) + index2;
                }
                sum2 = sqrt(distances[distance_index]) + sum2;
            }
        }
        if (sum1 >= sum2) {
            removed[index2] = 1;
        } else {
            removed[index1] = 1;
        }
        remove_count--;
    } while (remove_count != 0);

    for (i = 0; i < count_vertices; i++) {
        if (removed[i] == 0) {
            *pVertex_indices = i;
            pVertex_indices++;
        }
    }
    BrMemFree(distances);
    return 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004222c0_FUN_004222c0.c"
#else
// FUNCTION: CARMA2_C 0x004222c0
int C2_HOOK_FASTCALL FUN_004222c0(int* pOut_point_count, int* pVertex_indices, br_model* pModel, int pMin_point_count, int pMax_point_count) {
    tCollision_shape_polyhedron_data* allocation_result;
    int result;
    int point_count;
    int count_points;
    int edge_capacity;
    tCollision_shape_polyhedron_data* polyhedron;
    int count_minus_two;
    int count_plus_two;
    int plane_capacity;

    polyhedron = NULL;
    if (pModel == NULL) {
        return 5;
    }
    if (pMax_point_count < 3) {
        return 6;
    }
    if (pMax_point_count > (int)pModel->nvertices) {
        pMax_point_count = pModel->nvertices;
    }
    if (pMin_point_count < 3) {
        pMin_point_count = 3;
    } else if (pMin_point_count > pMax_point_count) {
        pMin_point_count = pMax_point_count;
    }

#ifdef __vita__
    /* The retail compiler inlined the same packed allocation here. */
    allocation_result = FUN_00421fd0(pMax_point_count);
    polyhedron = allocation_result;
#else
    count_minus_two = pMax_point_count - 2;
    count_plus_two = pMax_point_count + 2;
    edge_capacity = count_minus_two * 3;
    plane_capacity = count_plus_two * 3;
    allocation_result = BrMemAllocate(
            2 * (count_minus_two * 16 + edge_capacity + plane_capacity * 2),
            0x80);
    if (allocation_result != NULL) {
        polyhedron = allocation_result;
        polyhedron->points = (br_vector3*)(polyhedron + 1);
        polyhedron->count_points = 0;
        polyhedron->edges = (tPolyhedron_edge_indexes*)(polyhedron->points + pMax_point_count);
        polyhedron->count_edges = 0;
        polyhedron->count_planes = 0;
        polyhedron->planes = (br_vector4*)(polyhedron->edges + edge_capacity);
    }
#endif
    if (polyhedron != NULL) {
        *pOut_point_count = pMax_point_count;
        point_count = pMax_point_count;
        result = FUN_00422400(polyhedron, pVertex_indices, pModel, point_count);
        count_points = polyhedron->count_points;
        if (count_points != 0) {
            while (1) {
                if (result != 0 && result != 2) {
                    return result;
                }
                point_count = point_count * pMin_point_count / count_points;
                if (count_points == pMin_point_count || point_count >= pMax_point_count) {
                    break;
                }
                *pOut_point_count = point_count;
                result = FUN_00422400(polyhedron, pVertex_indices, pModel, point_count);
                count_points = polyhedron->count_points;
                if (count_points == 0) {
                    return result;
                }
            }
            BrMemFree(polyhedron);
        }
        return result;
    }
    return 4;
}
#endif

// FUNCTION: CARMA2_HW 0x004c5f20
void C2_HOOK_FASTCALL FillInShape(tPhysics_shape* pShape) {
    int i;
    tPhysicsError error;

    switch (pShape->common.type) {
    case kCollisionShapeType_Wireframe:
        if (pShape->wireframe.wireframe.count_points == 0) {
            PhysicsError(ePhysicsError_WireFrameHasNoPoints, NULL);
            return;
        }
        GetBoundsFromPointList(pShape->wireframe.wireframe.points, pShape->wireframe.wireframe.count_points, &pShape->common.bb);
        return;
    case kCollisionShapeType_Polyhedron:
        if (pShape->polyhedron.polyhedron.count_points < 4) {
            PhysicsError(ePhysicsError_PolyhedronHasNoPoints, NULL);
            return;
        }
        error = ConvexHull3D(&pShape->polyhedron.polyhedron);
        if (error != ePhysicsError_Ok) {
            if (error == ePhysicsError_WireFrameHasNoPoints) {
                pShape->common.type = kCollisionShapeType_Wireframe_Polyhedron;
            } else {
                PDFatalError("This polyhedron is too wierd for me");
            }
        }
        GetBoundsFromPointList(pShape->polyhedron.polyhedron.points, pShape->polyhedron.polyhedron.count_points, &pShape->common.bb);
        return;
    case kCollisionShapeType_Wireframe_Polyhedron:
        if (pShape->polyhedron.polyhedron.count_points < 3) {
            PhysicsError(4, NULL);
            return;
        }
        AddPolyhedronCollisionShapePlanes(&pShape->polyhedron.polyhedron);
        GetBoundsFromPointList(pShape->polyhedron.polyhedron.points, pShape->polyhedron.polyhedron.count_points, &pShape->common.bb);
        return;
    case kCollisionShapeType_Sphere:
        BrVector3Copy(&pShape->common.bb.min, &pShape->sphere.sphere.center);
        BrVector3Copy(&pShape->common.bb.max, &pShape->sphere.sphere.center);
        for (i = 0; i < 3; i++) {
            pShape->common.bb.min.v[i] -= pShape->sphere.sphere.radius;
            pShape->common.bb.max.v[i] += pShape->sphere.sphere.radius;
        }
        pShape->sphere.sphere.radius_squared = CARPOCALYPSE2_SQR(pShape->sphere.sphere.radius);
        return;
    case kCollisionShapeType_Box:
        return;
    default:
        PhysicsError(ePhysicsError_UnknownShapeType, NULL);
        return;
    }
}

// FUNCTION: CARMA2_HW 0x004da400
tPhysics_object* C2_HOOK_FAKE_THISCALL MungeSphereObject(br_model* pModel, float pWeight) {
    tPhysics_object* collision_info;

    C2_HOOK_BUG_ON(sizeof(tPhysics_object) != 1240);

    collision_info = BrMemAllocate(sizeof(tPhysics_object), kMem_collision_object);
    collision_info->shape = (tPhysics_shape*)AllocateShapeSphere(kMem_collision_shape);
    BrVector3Set(&collision_info->shape->sphere.sphere.center, 0.f, 0.f, 0.f);
    collision_info->shape->sphere.sphere.radius = (pModel->bounds.max.v[0] - pModel->bounds.min.v[0] + pModel->bounds.max.v[1] - pModel->bounds.min.v[1] + pModel->bounds.max.v[2] - pModel->bounds.min.v[2]) / 6.f;
    FillInShape(collision_info->shape);
    collision_info->uid = gCollision_info_uid_counter;
    gCollision_info_uid_counter++;
    UpdateCollisionObject(collision_info);
    collision_info->M = pWeight;
    BrVector3Set(&collision_info->I,
        CARPOCALYPSE2_SQR(collision_info->shape->sphere.sphere.radius) * pWeight / 6.f,
        CARPOCALYPSE2_SQR(collision_info->shape->sphere.sphere.radius) * pWeight / 6.f,
        CARPOCALYPSE2_SQR(collision_info->shape->sphere.sphere.radius) * pWeight / 6.f);
    BrVector3SetFloat(&collision_info->field_0x54, 0.f, 1/-17.25f, 0.f);
    collision_info->actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    BrMatrix34Copy(&collision_info->actor->t.t.mat, &collision_info->transform_matrix);
    collision_info->actor->model = pModel;
    collision_info->box_face_ref = gFace_num__car - 2;
    return collision_info;
}

#pragma auto_inline(off)
// FUNCTION: CARMA2_HW 0x004c2b10
void C2_HOOK_FASTCALL PositionChildren(tPhysics_object *pCollision_info) {
    InternalPositionChildren(pCollision_info, pCollision_info);
}
#pragma auto_inline(on)

// FUNCTION: CARMA2_HW 0x004c2b20
void C2_HOOK_FASTCALL InternalPositionChildren(tPhysics_object *pParent, tPhysics_object *pRoot) {
    int flags = pParent->flags;
    tPhysics_object *child = pParent->child;

    if (!(flags & 0x400)) {
        pRoot = pParent;
    }
    for (; child != NULL; child = child->next) {
        if (!(pParent->flags & 0x400)) {
            br_vector3 tv1;
            br_vector3 tv2;
            BrMatrix34ApplyP(&tv1, &child->physics_joint1->field_0x14, &pParent->transform_matrix);
            BrMatrix34ApplyP(&tv2, &child->physics_joint1->field_0x08, &child->transform_matrix);
            BrVector3Sub(&tv1, &tv1, &tv2);
            BrVector3Accumulate((br_vector3*)&child->transform_matrix.m[3], &tv1);
        } else {
            BrMatrix34Mul(&pParent->transform_matrix, &pParent->field_0x1e8, &pRoot->transform_matrix);
        }
        InternalPositionChildren(child, pRoot);
    }
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004b63b0_PHILSetObjectProperty.c"
#else
// FUNCTION: CARMA2_C 0x004b63b0
int C2_HOOK_CDECL PHILSetObjectProperty(tPhysics_object *pCollision_info, int pParam, ...) {
    va_list va;
    tCollision_info_owner* owner;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCollision_info_owner, field_0x04, 0x04);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCollision_info_owner, field_0x08, 0x08);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCollision_info_owner, field_0x0c, 0x0c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCollision_info_owner, field_0x10, 0x10);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCollision_info_owner, field_0x14, 0x14);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x240, 0x240);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, box_face_ref, 0x178);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, flags, 0x19c);

    if (gPHIL_enabled) {
        return 0;
    }
    if (pCollision_info->field_0x239 != 2) {
    }
    owner = (tCollision_info_owner*)pCollision_info->field_0x240;
    if (owner == NULL) {
        return 3;
    }

    va_start(va, pParam);
    switch (pParam) {
        case 0:
            owner->field_0x10 = (float)va_arg(va, double);
            break;
        case 1: {
            int v = !!va_arg(va, int);
            if (v) {
                owner->field_0x04 |= 0x1;
                PositionChildren(pCollision_info);
            } else {
                owner->field_0x04 &= 0x1;
            }
            break;
        }
        case 2:
            owner->field_0x0c = (float)va_arg(va, double);
            break;
        case 3: {
            int v = va_arg(va, int) != 0;
            pCollision_info->flags = (pCollision_info->flags & ~(1 << 6)) | (v << 6);
            if (!v) {
                pCollision_info->box_face_ref = gFace_num__car - 2;
            }
            break;
        }
        case 4: {
            int v = va_arg(va, int) != 0;
            pCollision_info->flags = (pCollision_info->flags & ~(1 << 3)) | (v << 3);
            break;
        }
        case 5: {
            int v = va_arg(va, int) != 0;
            pCollision_info->flags = (pCollision_info->flags & ~(1 << 4)) | (v << 4);
            break;
        }
        case 6: {
            int v = va_arg(va, int) != 0;
            if (v) {
                owner->field_0x04 |= 0x4;
            } else {
                owner->field_0x04 &= 0x4;
            }
            break;
        }
        case 7: {
            int v = va_arg(va, int) != 0;
            if (v) {
                owner->field_0x04 |= 0x8;
                pCollision_info->water_d = 10000.f;
            } else {
                owner->field_0x04 &= 0x8;
            }
            break;
        }
        case 8:
            owner->field_0x14 = (float)va_arg(va, double);
            break;
        default:
            va_end(va);
            return 5;
    }
    va_end(va);
    return 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004b6530_PHILGetObjectProperty.c"
#else
// FUNCTION: CARMA2_C 0x004b6530
float C2_HOOK_FASTCALL PHILGetObjectProperty(tPhysics_object *pCollision_info, int pParam) {
    tCollision_info_owner* owner;

    owner = (tCollision_info_owner*)pCollision_info->field_0x240;
    if (gPHIL_enabled || owner == NULL) {
        return 0.f;
    }
    switch (pParam) {
    case 0:
        return owner->field_0x10;
    case 1:
        return (float)!!(owner->field_0x04 & 0x1);
    case 2:
        return owner->field_0x0c;
    case 3:
        return (float)!!(pCollision_info->flags & 0x40);
    case 4:
        return (float)!!(pCollision_info->flags & 0x8);
    case 5:
        return (float)!!(pCollision_info->flags & 0x10);
    case 6:
        return (float)!!(owner->field_0x04 & 0x4);
    case 7:
        return (float)!!(owner->field_0x04 & 0x8);
    case 8:
        return owner->field_0x14;
    default:
        return 5.f;
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004b9ef0
void C2_HOOK_FASTCALL SetCollisionInfoChildsDoNothing(tPhysics_object *pCollision_info, tU32 pDisable) {
    tPhysics_object *sibling;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x1df, 0x1df);

    pCollision_info->disable_move_rotate = pDisable;
    pCollision_info->field_0x1df = 0;
    if (pCollision_info->child != NULL) {
        sibling = pCollision_info->child;
        while (sibling != NULL) {
            sibling->disable_move_rotate = pDisable;
            sibling->field_0x1df = 0;
            if (sibling->child != NULL) {
                SetCollisionInfoDoNothing(sibling->child, pDisable);
            }
            sibling = sibling->next;
        }
    }
}

// SetCollisionInfoDoNothing

// FUNCTION: CARMA2_HW 0x004c63d0
void C2_HOOK_FASTCALL AddCollisionInfoChild(tPhysics_object* pParent, tPhysics_object* pChild) {
    tPhysics_object* current;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, parent, 0x228);

    pChild->parent = pParent;
    current = pChild;
    while (current->next != NULL) {
        current = current->next;
        current->parent = pParent;
    }
    current->next = pParent->child;
    pParent->child = pChild;
}

// FUNCTION: CARMA2_HW 0x004c6470
int C2_HOOK_FASTCALL PhysicsObjectRecurse(tPhysics_object* pCollision_info, tEnumCollision_cbfn* pCallback, void* pUser_data) {
    int r;
    tPhysics_object* child;

    r = pCallback(pCollision_info, pUser_data);
    if (r != 0) {
        return r;
    }
    for (child = pCollision_info->child; child != NULL; child = child->next) {
        r = PhysicsObjectRecurse(child,pCallback, pUser_data);
        if (r != 0) {
            return r;
        }
    }
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004ba4f0_FlagsAreGo.c"
#else
// FUNCTION: CARMA2_C 0x004ba4f0
int C2_HOOK_FASTCALL FlagsAreGo(tPhysics_object* pCollision_1, tPhysics_object* pCollision_2) {
    int blocked;

    /* Volatile keeps retail's load order (0x1a4 before 0x1a0); VC5 otherwise
       canonicalises the commutative ANDs and the byte diff never closes. */
    blocked = (*(volatile int*)&pCollision_2->field_0x1a4 & *(volatile int*)&pCollision_1->field_0x1a0)
        || (*(volatile int*)&pCollision_1->field_0x1a4 & *(volatile int*)&pCollision_2->field_0x1a0)
        || (pCollision_1->flags & 4)
        || (pCollision_2->flags & 4);
    return !blocked;
}
#endif

// FUNCTION: CARMA2_HW 0x004ba550
int C2_HOOK_FASTCALL ScaleCollisionImpulses(tCollision_contact* pContacts, float* pImpulses, int pCount, int* pIndices, int pNum_impacts, float pThreshold) {
    int i;
    float total;
    float scale;
    float f;

    total = gFLOAT_0058a768;
    for (i = 0; i < pNum_impacts; i++) {
        total += pImpulses[pIndices[i]];
    }
    if (total <= pThreshold) {
        return 0;
    }
    scale = pThreshold / total;
    gINT_00692dc8 = 1;
    for (i = 0; i < pCount; i++) {
        pImpulses[i] = -pImpulses[i];
    }
    for (i = 0; i < pNum_impacts; i++) {
        f = pImpulses[pIndices[i]];
        pImpulses[pIndices[i]] = f * (0.f - scale);
        if (pContacts[pIndices[i]].type & 0x100) {
            f = pContacts[pIndices[i]].impulse1.v[0];
            pContacts[pIndices[i]].impulse1.v[0] = f * scale;
            f = pContacts[pIndices[i]].impulse1.v[1];
            pContacts[pIndices[i]].impulse1.v[1] = f * scale;
            f = pContacts[pIndices[i]].impulse1.v[2];
            pContacts[pIndices[i]].impulse1.v[2] = f * scale;
            if (pContacts[pIndices[i]].object2 != NULL) {
                f = pContacts[pIndices[i]].impulse1.v[0];
                pContacts[pIndices[i]].impulse1.v[0] = f * scale;
                f = pContacts[pIndices[i]].impulse1.v[1];
                pContacts[pIndices[i]].impulse1.v[1] = f * scale;
                f = pContacts[pIndices[i]].impulse1.v[2];
                pContacts[pIndices[i]].impulse1.v[2] = f * scale;
            }
        }
    }
    for (i = 0; i < pCount; i++) {
        if (pImpulses[i] < gFLOAT_0058a768) {
            pImpulses[i] = 0.f;
        }
        pContacts[i].type = 9;
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x00428dc0
int C2_HOOK_FASTCALL TestShapeEdgeIntersection(tPhysics_object* pCollision_info_1, tPhysics_object* pCollision_info_2, tPhysics_shape* pCollision_shape_1, tPhysics_shape* pCollision_shape_2) {
    br_vector3 points[64];
    br_vector3 transformed;
    br_vector3 point;
    br_bounds bounds;
    br_scalar t;
    const tPolyhedron_edge_indexes* edges;
    const tPolyhedron_edge_indexes* edge;
    int count_edges;
    int i;

    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gBox_edges_0058f7f0) != 12);

    switch (pCollision_shape_1->common.type) {
    case kCollisionShapeType_Polyhedron:
    case kCollisionShapeType_Wireframe_Polyhedron:
        for (i = 0; i < pCollision_shape_1->polyhedron.polyhedron.count_points; i++) {
            BrMatrix34ApplyP(&transformed, &pCollision_shape_1->polyhedron.polyhedron.points[i], &pCollision_info_1->transform_matrix);
            DrMatrix34ApplyLPInverse(&points[i], &transformed, &pCollision_info_2->transform_matrix);
        }
        edges = pCollision_shape_1->polyhedron.polyhedron.edges;
        count_edges = pCollision_shape_1->polyhedron.polyhedron.count_edges;
        break;
    case kCollisionShapeType_Box:
    case kCollisionShapeType_Wireframe:
    case kCollisionShapeType_Sphere:
        for (i = 0; i < 8; i++) {
            BrVector3Set(&points[i],
                (i & 0x2) ? pCollision_shape_1->common.bb.min.v[0] : pCollision_shape_1->common.bb.max.v[0],
                (i & 0x1) ? pCollision_shape_1->common.bb.min.v[1] : pCollision_shape_1->common.bb.max.v[1],
                (i & 0x4) ? pCollision_shape_1->common.bb.min.v[2] : pCollision_shape_1->common.bb.max.v[2]);
            BrMatrix34ApplyP(&transformed, &points[i], &pCollision_info_1->transform_matrix);
            DrMatrix34ApplyLPInverse(&points[i], &transformed, &pCollision_info_2->transform_matrix);
        }
        edges = gBox_edges_0058f7f0;
        count_edges = CARPOCALYPSE2_ASIZE(gBox_edges_0058f7f0);
        break;
    }
    switch (pCollision_shape_2->common.type) {
    case kCollisionShapeType_Polyhedron:
    case kCollisionShapeType_Wireframe_Polyhedron:
        for (i = 0, edge = edges; i < count_edges; i++, edge++) {
            if (LinePolyColl(&points[edge->index1], &points[edge->index2], &pCollision_shape_2->polyhedron.polyhedron, &point, 0.005f, &t)) {
                return 1;
            }
        }
        break;
    case kCollisionShapeType_Box:
    case kCollisionShapeType_Wireframe:
    case kCollisionShapeType_Sphere:
        BrVector3Set(&bounds.min,
            pCollision_shape_2->common.bb.min.v[0] - gFLOAT_005899a0,
            pCollision_shape_2->common.bb.min.v[1] - gFLOAT_005899a0,
            pCollision_shape_2->common.bb.min.v[2] - gFLOAT_005899a0);
        BrVector3Set(&bounds.max,
            pCollision_shape_2->common.bb.max.v[0] - gFLOAT_005899a4,
            pCollision_shape_2->common.bb.max.v[1] - gFLOAT_005899a4,
            pCollision_shape_2->common.bb.max.v[2] - gFLOAT_005899a4);
        for (i = 0, edge = edges; i < count_edges; i++, edge++) {
            if (LineBoxColl(&points[edge->index1], &points[edge->index2], &bounds, &point, &t)) {
                return 1;
            }
        }
        break;
    }
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/game/physics/00423320_CullPlacementFaces.c"
#else
// UNLABELED: CARMA2_C 0x00423320
// Refreshes the shape bounds, then culls the object's track faces in its
// box-face range by plane distance. Faces whose material name starts with
// '!' or '>' are sticky-marked 0x80 (later raycasts skip marked faces);
// kept faces are counted. Returns the kept count.
// The assembly is a second copy of raycast.c's FUN_00423320 (the original
// has one function at 0x00423320), so the C path forwards to that port, as
// CollectPlacementFaces does to FUN_004228b0. The C body this replaced was an
// approximation (a padded per-axis plane-slab test against world-shifted
// bounds, which rejects every plane with a zero normal component, e.g. flat
// ground) that kept and flagged different faces from the original and left
// different refreshed bounds.
int C2_HOOK_FASTCALL CullPlacementFaces(tPhysics_object* pObject, tPhysics_shape* pShape, br_matrix34* pMat) {
    return FUN_00423320(pObject, pShape, pMat);
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004228b0_CollectPlacementFaces.c"
#else
// UNLABELED: CARMA2_C 0x004228b0
// Object-vs-track-face contact generator for every shape of pObject (box,
// polyhedron, wireframe, wireframe polyhedron and sphere) against the track
// faces gathered in gFace_list__car[box_face_start, box_face_end). The
// assembly is a second copy of raycast.c's FUN_004228b0 (identical text; the
// original has one function at 0x004228b0), so the C path forwards to that
// port instead of keeping a second C body.
//  pContacts: the caller's contact array; records are appended from
//             pContacts[pCount], at most 0x28 - pCount of them.
//  pCount:    records already in pContacts; > 0x24 returns 0 at once.
// Returns 0 when nothing touched (no faces, or no contact), else the index of
// the first appended contact whose normal turns away from the first one's
// (or the appended count when all agree). With gSensible_place_collect_active
// set (TestForObjectInSensiblePlace) every shape point is swept from the world
// centre of mass instead of from its previous position. Side effects:
// field_0xed gets the edge-contact flag of the shapes, and omega is reloaded
// from rotate_omega when contacts were made.
int C2_HOOK_FASTCALL CollectPlacementFaces(tPhysics_object* pObject, tCollision_contact* pContacts, int pCount) {
    return FUN_004228b0(pObject, pContacts, pCount);
}
#endif

#pragma auto_inline(off)
#pragma inline_depth(0)
// Pair overlap test used by the sensible-place machinery: rejects trivially
// disjoint pairs (self, parent links, flags, bounds), runs the shape worker
// both directions, then recurses over p2's children. Returns 1 on overlap.
#ifdef C2_USE_ASM
#include "asm/game/physics/004293c0_TestPairOverlap.c"
#else
// FUNCTION: CARMA2_C 0x004293c0
int C2_HOOK_FASTCALL TestPairOverlap(tPhysics_object* pObj1, tPhysics_object* pObj2) {
    tPhysics_shape* shape1;
    tPhysics_shape* shape2;
    tPhysics_object* child;

    if (pObj2 == pObj1) {
        return 0;
    }
    if (pObj1->parent == pObj2) {
        return 0;
    }
    if (pObj2->parent == pObj1) {
        return 0;
    }
    shape1 = pObj1->shape;
    shape2 = pObj2->shape;
    if (!FlagsAreGo(pObj1, pObj2)) {
        return 0;
    }
    if (!BoundsOverlapTest__finteray(&pObj1->field_0xf4, &pObj2->field_0xf4)) {
        return 0;
    }
    if (shape1 == NULL) {
        return 0;
    }
    /* NOTE: same degenerate chain walk as TestObjectOverlap (see above). */
    for (; shape1 != NULL; shape1 = shape1->common.next) {
        for (; shape2 != NULL; shape2 = shape2->common.next) {
            if (TestShapeEdgeIntersection(pObj1, pObj2, shape1, shape2)) {
                return 1;
            }
            if (TestShapeEdgeIntersection(pObj2, pObj1, shape2, shape1)) {
                return 1;
            }
        }
    }
    for (child = pObj2->child; child != NULL; child = child->next) {
        if (TestPairOverlap(pObj1, child)) {
            return 1;
        }
    }
    return 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/00429490_FUN_00429490.c"
#else
// FUNCTION: CARMA2_C 0x00429490
void C2_HOOK_FASTCALL FUN_00429490(tPhysics_object* pObject) {
    tPhysics_object* object2;
    br_matrix34 relative_mat;
    br_matrix34 inverse_mat;
    br_vector3 corners1[8];
    br_vector3 corners2[8];
    br_vector3 point;
    br_vector3 delta;
    float factor;
    int count;
    int i;
    int bit_x;
    int bit_y;
    int bit_z;
    tCollision_shape_common* shape;
    int j;

    count = 0;
    for (; pObject != NULL; pObject = pObject->next) {
        for (object2 = pObject->next; object2 != NULL; object2 = object2->next) {
            BrMatrix34LPInverse(&inverse_mat, &object2->transform_matrix);
            BrMatrix34Mul(&relative_mat, &pObject->transform_matrix, &inverse_mat);
            if (pObject->shape->common.type != kCollisionShapeType_Box || object2->shape->common.type != kCollisionShapeType_Box) {
                continue;
            }
            for (i = 0; i < 8; i++) {
                shape = &pObject->shape->common;
                bit_x = i & 2;
                if (bit_x) {
                    point.v[0] = shape->bb.min.v[0];
                } else {
                    point.v[0] = shape->bb.max.v[0];
                }
                bit_y = i & 1;
                if (bit_y) {
                    point.v[1] = shape->bb.min.v[1];
                } else {
                    point.v[1] = shape->bb.max.v[1];
                }
                bit_z = i & 4;
                if (bit_z) {
                    point.v[2] = shape->bb.min.v[2];
                } else {
                    point.v[2] = shape->bb.max.v[2];
                }
                BrMatrix34ApplyP(&corners1[i], &point, &relative_mat);
                shape = &object2->shape->common;
                if (bit_x) {
                    point.v[0] = shape->bb.min.v[0];
                } else {
                    point.v[0] = shape->bb.max.v[0];
                }
                if (bit_y) {
                    point.v[1] = shape->bb.min.v[1];
                } else {
                    point.v[1] = shape->bb.max.v[1];
                }
                if (bit_z) {
                    point.v[2] = shape->bb.min.v[2];
                } else {
                    point.v[2] = shape->bb.max.v[2];
                }
                delta.v[0] = point.v[0] - relative_mat.m[3][0];
                delta.v[1] = point.v[1] - relative_mat.m[3][1];
                delta.v[2] = point.v[2] - relative_mat.m[3][2];
                BrMatrix34TApplyV(&corners2[i], &delta, &relative_mat);
            }
            for (j = 0; j < 12; j++) {
                if (LineBoxColl(&corners1[gBox_edges_0058f7f0[j].index1], &corners1[gBox_edges_0058f7f0[j].index2], &object2->shape->common.bb, &point, &factor)
                        || LineBoxColl(&corners2[gBox_edges_0058f7f0[j].index1], &corners2[gBox_edges_0058f7f0[j].index2], &pObject->shape->common.bb, &point, &factor)) {
                    count++;
                    break;
                }
            }
        }
    }
}
#endif

#pragma inline_depth()

#pragma auto_inline(off)
#pragma inline_depth(0)
#ifdef C2_USE_ASM
#include "asm/game/physics/00429070_TestForObjectInSensiblePlace.c"
#else
// FUNCTION: CARMA2_C 0x00429070
int C2_HOOK_FASTCALL TestForObjectInSensiblePlace(tPhysics_object* pCollision_info_1, tPhysics_object* pCollision_info_2, br_vector3* pVec3, tWorld_callbacks* pCar_callbacks) {
    tCollision_contact contacts[0x28];
    tPhysics_object* p1;
    tPhysics_object* p2;
    tPhysics_object* child;
    tPhysics_shape* shape1;
    tPhysics_shape* shape2;
    tPhysics_shape* s1;
    tPhysics_shape* s2;
    br_vector3 dir;
    float len;
    int count;
    int i;
    int found;

    gSensible_place_blocker = NULL;
    p1 = pCollision_info_1;
    p2 = pCollision_info_2;
    GetNewBoundingBox(&pCollision_info_1->field_0xf4, &pCollision_info_1->bb1, &pCollision_info_1->transform_matrix);
    GetFacesInBox(pCollision_info_1, pCar_callbacks);
    gSensible_place_collect_active = 1;
    count = FUN_004228b0(pCollision_info_1, contacts, 0);
    gSensible_place_collect_active = 0;
    if (count != 0) {
        float x = contacts[0].normal.v[0];
        float y = contacts[0].normal.v[1];
        float z = contacts[0].normal.v[2];
        if (count > 1) {
            i = 1;
            do {
                x += contacts[i].normal.v[0];
                y += contacts[i].normal.v[1];
                z += contacts[i].normal.v[2];
                i++;
            } while (i < count);
            len = sqrtf(x * x + y * y + z * z);
            if (len != 0.f) {
                len = 1.0 / len;
                x = x * len * pVec3->v[0];
                y = y * len * pVec3->v[1];
                z = z * len * pVec3->v[2];
            } else {
                x = 1.f;
                y = 0.f;
                z = 0.f;
            }
        }
        dir.v[0] = x;
        dir.v[1] = y;
        dir.v[2] = z;
        BrMatrix34ApplyV(pVec3, &dir, &pCollision_info_1->transform_matrix);
        return 0;
    }
    if (p2 == NULL) {
        return -1;
    } {
        do {
            if (p2 == p1) {
                continue;
            }
            if (p1->parent == p2) {
                continue;
            }
            if (p2->parent == p1) {
                continue;
            }
            if (!FlagsAreGo(p1, p2)) {
                continue;
            }
            if (!BoundsOverlapTest__finteray(&p1->field_0xf4, &p2->field_0xf4)) {
                continue;
            }
            shape1 = p1->shape;
            shape2 = p2->shape;
            found = 0;
            for (s2 = shape2; s2 != NULL; s2 = s2->common.next) {
                for (s1 = shape1; s1 != NULL; s1 = s1->common.next) {
                    if (TestShapeEdgeIntersection(p1, p2, s1, s2)
                        || TestShapeEdgeIntersection(p2, p1, s2, s1)) {
                        found = 1;
                        break;
                    }
                }
                if (found) {
                    break;
                }
            }
            if (!found) {
                for (child = p2->child; child != NULL; child = child->next) {
                    if (TestPairOverlap(p1, child)) {
                        found = 1;
                        break;
                    }
                }
            }
            if (!found) {
                continue;
            }
            pVec3->v[0] = p1->field_0x10c.min.v[0] + p1->field_0x10c.max.v[0];
            pVec3->v[1] = p1->field_0x10c.max.v[1] + p1->field_0x10c.min.v[1];
            pVec3->v[2] = p1->field_0x10c.max.v[2] + p1->field_0x10c.min.v[2];
            pVec3->v[0] -= p2->field_0x10c.min.v[0];
            pVec3->v[1] -= p2->field_0x10c.min.v[1];
            pVec3->v[2] -= p2->field_0x10c.min.v[2];
            pVec3->v[0] -= p2->field_0x10c.max.v[0];
            pVec3->v[1] -= p2->field_0x10c.max.v[1];
            pVec3->v[2] -= p2->field_0x10c.max.v[2];
            len = sqrtf(BrVector3Dot(pVec3, pVec3));
            if (len != 0.f) {
                float inv = 1.0 / len;
                pVec3->v[0] *= inv;
                pVec3->v[1] *= inv;
                pVec3->v[2] *= inv;
            } else {
                BrVector3Set(pVec3, 1.f, 0.f, 0.f);
            }
            gSensible_place_blocker = p2;
            return 0;
        } while ((p2 = p2->next) != NULL);
    }
    return -1;
}
#endif
#pragma inline_depth()
#pragma auto_inline(on)

#pragma inline_depth(0)
#ifdef C2_USE_ASM
#include "asm/game/physics/004da290_MungeBoxObject.c"
#else
// FUNCTION: CARMA2_C 0x004da290
tPhysics_object* C2_HOOK_FAKE_THISCALL MungeBoxObject(br_model* pModel, undefined4 pArg2, float pMass) {
    tPhysics_object* box;

    C2_HOOK_BUG_ON(sizeof(tPhysics_object) != 0x4d8);

    box = BrMemAllocate(sizeof(tPhysics_object), kMem_collision_object);
    box->shape = (tPhysics_shape*)AllocateBoxCollisionShape(kMem_collision_shape);
    box->shape->box.common.bb = pModel->bounds;
    FillInShape(box->shape);
    box->uid = gCollision_info_uid_counter;
    gCollision_info_uid_counter += 1;
    UpdateCollisionObject(box);
    box->M = pMass;
    BrVector3Set(&box->I,
        (CARPOCALYPSE2_SQR((pModel->bounds.max.v[1] - pModel->bounds.min.v[1]) * .5f) + CARPOCALYPSE2_SQR((pModel->bounds.max.v[2] - pModel->bounds.min.v[2]) * .5f)) * pMass * (1.f / 12.f),
        (CARPOCALYPSE2_SQR((pModel->bounds.max.v[0] - pModel->bounds.min.v[0]) * .5f) + CARPOCALYPSE2_SQR((pModel->bounds.max.v[2] - pModel->bounds.min.v[2]) * .5f)) * pMass * (1.f / 12.f),
        (CARPOCALYPSE2_SQR((pModel->bounds.max.v[0] - pModel->bounds.min.v[0]) * .5f) + CARPOCALYPSE2_SQR((pModel->bounds.max.v[1] - pModel->bounds.min.v[1]) * .5f)) * pMass * (1.f / 12.f));
    BrVector3SetFloat(&box->field_0x54, 0.f, 1/-17.25f, 0.f);
    box->actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    BrMatrix34Copy(&box->actor->t.t.mat, &box->transform_matrix);
    box->actor->model = pModel;
    box->box_face_ref = gFace_num__car - 2;
    return box;
}
#endif
#pragma inline_depth()

// FUNCTION: CARMA2_HW 0x004c5e20
tPhysics_joint* C2_HOOK_FASTCALL AllocatePhysicsJoint(int pCount_limits, int pType) {
    C2_HOOK_BUG_ON(offsetof(tPhysics_joint, limits) != 0x54);
    C2_HOOK_BUG_ON(sizeof(tPhysics_joint_limit) != 0x20);

    return BrMemAllocate(offsetof(tPhysics_joint, limits) + pCount_limits * sizeof(tPhysics_joint_limit), pType);
}

// FUNCTION: CARMA2_HW 0x004c5e40
tPhysics_joint* C2_HOOK_FASTCALL ClonePhysicsJoint(const tPhysics_joint* pJoint, int pType) {
    size_t size;
    tPhysics_joint* clone;

    size = offsetof(tPhysics_joint, limits) + pJoint->count_limits * sizeof(tPhysics_joint_limit);
    clone = BrMemAllocate(size, pType);
    memcpy(clone, pJoint, size);
    return clone;
}

// FUNCTION: CARMA2_HW 0x004c63b0
void C2_HOOK_FASTCALL PhysicsAddObject(tPhysics_object* pParent, tPhysics_object* pChild) {
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, next, 0x220);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, child, 0x224);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, parent, 0x228);

    pChild->next = pParent->child;
    pParent->child = pChild;
    pChild->parent = pParent;
}



// FUNCTION: CARMA2_HW 0x004b5fd0
tPhysics_object* C2_HOOK_FASTCALL PHILGetFirstObject(void) {
    if (gPHIL_enabled) {
        return NULL;
    }
    return gList_collision_infos;
}

// FUNCTION: CARMA2_HW 0x004b5ff0
tPhysics_object* C2_HOOK_FASTCALL PHILGetNextObject(tPhysics_object* pCollision_info) {
    if (gPHIL_enabled) {
        return NULL;
    }
    return pCollision_info->next;
}

#pragma auto_inline(off)
#ifdef C2_USE_ASM
#include "asm/game/physics/004b7510_MoveJointedObject.c"
#else
// FUNCTION: CARMA2_C 0x004b7510
/* MoveJointedObject: advance one body (and the bodies jointed to it) by pDelta_time.
 *
 *   - No active joints (FUN_004b9650 returns 0): plain rigid-body step. A body without children
 *     moves by v * dt and RotateObject turns it by omega * dt (and refreshes rotate_omega, which the
 *     contact code reloads omega from). A body with children goes through FUN_004b8ee0.
 *   - Active joints (e.g. a bonnet or door hanging off a car on a hinge): first solve the joint
 *     constraints so the parts stay attached, then integrate the whole tree:
 *       1. allocate a joint group from physics scratch: count, one tCollision_contact-shaped row
 *          per joint, and the two n x n matrices the solver works in;
 *       2. FUN_004b8350 fills one row per joint. It also turns the -1 placeholders FUN_004b9650
 *          left in field_0x1e4 into real quick-hinge data;
 *       3. FUN_004bf490 builds the system matrix, FUN_004b77b0 the right-hand side, FUN_004c53b0
 *          solves it for one impulse per joint;
 *       4. FUN_004b7960 applies those impulses, FUN_004b8ee0 integrates the tree.
 *     pDelta_time == 0 only (re)builds the group (SetUpQuickHingeData does this when a jointed body
 *     wakes up); the group is remembered in field_0x218.
 * The port used to skip step 1-4; the -1 placeholders then crashed FUN_004becf0 once colliding cars
 * were grouped (see QuickHingeGen). */
void C2_HOOK_FAKE_THISCALL MoveJointedObject(tPhysics_object* pObject, undefined4 pArg2, float pDelta_time) {
    tPhysics_group_data* group;
    tCollision_contact* rows[100];
    float joint_b[100];
    float joint_a[100];
    int joints;
    int count;
    int size;
    int i;

    (void)pArg2;
    joints = FUN_004b9650(pObject, NULL);
    if (joints == 0) {
        /* no active joints: exactly the retail paths (0x4b771d / 0x4b7743). RotateObject also
         * refreshes rotate_omega, which contacts reload omega from; the old hand-rolled rotation
         * left it stale, so spins came back after every contact and survived a respawn. */
        if (pObject->child != NULL) {
            FUN_004b8ee0(pObject CARPOCALYPSE2_THISCALL_EDX, pDelta_time);
        } else {
            pObject->actor->t.t.mat.m[3][0] += pObject->v.v[0] * pDelta_time;
            pObject->actor->t.t.mat.m[3][1] += pObject->v.v[1] * pDelta_time;
            pObject->actor->t.t.mat.m[3][2] += pObject->v.v[2] * pDelta_time;
            RotateObject(pObject CARPOCALYPSE2_THISCALL_EDX, pDelta_time);
        }
        return;
    }
    /* joint-constraint solve (0x4b7546..0x4b7717). FUN_004b8350 builds one row per joint and
     * replaces the -1 placeholders FUN_004b9650 left in field_0x1e4 with real quick-hinge data;
     * skipping it left those placeholders for other code to dereference. */
    size = (int)(sizeof(tPhysics_group_data) + joints * sizeof(tCollision_contact) + joints * joints * 2 * sizeof(br_scalar));
    group = (tPhysics_group_data*)GetPhysicsScratchPointer(size);
    IncreasePhysicsScratchPointer(size);
    group->count = joints;
    group->data = (tCollision_contact*)(group + 1);
    group->field_0x14 = (br_scalar*)(group->data + joints);
    group->field_0x18 = group->field_0x14 + joints * joints;
    count = FUN_004b8350(pObject, group->data);
    pObject->field_0x218 = group;
    if (count > (int)CARPOCALYPSE2_ASIZE(rows)) {
        count = CARPOCALYPSE2_ASIZE(rows);
    }
    for (i = 0; i < count; i++) {
        rows[i] = &group->data[i];
    }
    FUN_004bf490(group->field_0x18, count, rows, count);
    FUN_004b77b0(joint_b, (tPhysics_joint_data**)rows, count);
    FUN_004c53b0(group->field_0x18, group->field_0x14, joint_b, joint_a, count);
    if (pDelta_time == gFLOAT_0058a768) {
        return;
    }
    /* (the original also sums the tree's kinetic energy before and after; nothing uses it) */
    for (i = 0; i < count; i++) {
        FUN_004b7960((tPhysics_joint_data*)rows[i], joint_a[i]);
    }
    if (pDelta_time > gFLOAT_0058a768) {
        FUN_004b8ee0(pObject CARPOCALYPSE2_THISCALL_EDX, pDelta_time);
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004b8ee0_FUN_004b8ee0.c"
#else
// FUNCTION: CARMA2_C 0x004b8ee0
void C2_HOOK_FAKE_THISCALL FUN_004b8ee0(tPhysics_object* pObject, undefined4 pArg2, float pDelta_time) {
    tPhysics_object* changed_object;
    tPhysics_object* child;
    tPhysics_object* matrix_parent;
    br_vector3 child_joint_pos;
    br_vector3 parent_joint_pos;

    (void)pArg2;
    changed_object = NULL;
    FUN_004b9230(pObject, &changed_object, pDelta_time);
    if (changed_object == NULL || changed_object->field_0x230 == NULL) {
        return;
    }
    child = changed_object;
    ((void (C2_HOOK_FAKE_THISCALL *)(tPhysics_object*, float))FUN_004b8fe0)(child, pDelta_time);
    matrix_parent = child->field_0x230;
    do {
        BrMatrix34ApplyP(&child_joint_pos, &child->physics_joint1->field_0x08, &child->actor->t.t.mat);
        BrMatrix34ApplyP(&parent_joint_pos, &child->physics_joint1->field_0x14, &matrix_parent->actor->t.t.mat);
        child_joint_pos.v[0] -= parent_joint_pos.v[0];
        child_joint_pos.v[1] -= parent_joint_pos.v[1];
        child_joint_pos.v[2] -= parent_joint_pos.v[2];
        child->parent->actor->t.t.mat.m[3][0] += child_joint_pos.v[0];
        child->parent->actor->t.t.mat.m[3][1] += child_joint_pos.v[1];
        child->parent->actor->t.t.mat.m[3][2] += child_joint_pos.v[2];
        child = child->field_0x230;
        matrix_parent = child->field_0x230;
    } while (matrix_parent != NULL);
    WriteNewPositions(pObject);
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004b8fe0_FUN_004b8fe0.c"
#else
// FUNCTION: CARMA2_C 0x004b8fe0
void C2_HOOK_FAKE_THISCALL FUN_004b8fe0(tPhysics_object* pObject, float pDelta_time) {
    br_vector3 axis;
    br_vector3 tv;
    br_scalar ts;

    if (pObject->physics_joint2->type == eJoint_translation) {
        BrMatrix34ApplyV(&axis, &pObject->physics_joint2->hinge_axis, &pObject->transform_matrix);
        ts = BrVector3Dot(&pObject->actor->t.t.translate.t, &axis);
        BrMatrix34ApplyP(&tv, &pObject->physics_joint2->field_0x08, &pObject->actor->t.t.mat);
        BrVector3Sub(&tv, &pObject->field_0x17c, &tv);
        BrVector3Accumulate(&pObject->actor->t.t.translate.t, &tv);
        ts -= BrVector3Dot(&pObject->actor->t.t.translate.t, &axis);
        BrVector3Scale(&tv, &axis, ts);
        BrVector3Accumulate(&pObject->actor->t.t.translate.t, &tv);
        ts = BrVector3Dot(&pObject->v, &axis);
        BrVector3Scale(&pObject->v, &axis, ts);
        {
            br_vector3 delta;

            BrVector3Scale(&delta, &pObject->v, pDelta_time);
            BrVector3Accumulate(&pObject->actor->t.t.translate.t, &delta);
        }
    } else {
        BrMatrix34ApplyP(&tv, &pObject->physics_joint2->field_0x08, &pObject->actor->t.t.mat);
        BrVector3Sub(&tv, &pObject->field_0x17c, &tv);
        BrVector3Accumulate(&pObject->actor->t.t.translate.t, &tv);
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004b9230_FUN_004b9230.c"
#else
// FUNCTION: CARMA2_C 0x004b9230
void C2_HOOK_FAKE_THISCALL FUN_004b9230(tPhysics_object* pObject, tPhysics_object** ppChanged_object, float pDelta_time) {
    tPhysics_object* parent;
    tPhysics_object* child;
    br_matrix34 inverse_parent_matrix;
    br_matrix34 relative_matrix;
    br_scalar angle;
    union {
        struct {
            br_vector3 inverse_position;
            br_vector3 relative_position;
            br_vector3 angular_velocity;
        } parent_motion;
        struct {
            br_vector3 parent_omega_world;
            br_vector3 parent_omega_local;
            br_vector3 scratch;
        } hinge_motion;
        struct {
            br_vector3 child_joint_position;
            br_vector3 parent_joint_position;
            br_vector3 scratch;
        } joint_positions;
    } vectors;

    if (pObject->physics_joint1 == NULL || pObject->physics_joint1->type == eJoint_none) {
        if (pObject->physics_joint2 != NULL && pObject->physics_joint2->type != eJoint_none) {
            RotateObject(pObject, (undefined4)(uintptr_t)ppChanged_object, pDelta_time);
            FUN_004b8fe0(pObject, pDelta_time);
        } else {
            pObject->actor->t.t.mat.m[3][0] += pObject->v.v[0] * pDelta_time;
            pObject->actor->t.t.mat.m[3][1] += pObject->v.v[1] * pDelta_time;
            pObject->actor->t.t.mat.m[3][2] += pObject->v.v[2] * pDelta_time;
            RotateObject(pObject, (undefined4)(uintptr_t)ppChanged_object, pDelta_time);
        }
    } else {
        parent = pObject->field_0x230;
        if (parent == NULL) {
            PhysicsError(11, "");
        }
        if (pObject->flags & 0x400) {
            BrMatrix34Mul(&pObject->actor->t.t.mat, &pObject->field_0x1e8, &parent->actor->t.t.mat);
            BrMatrix34TApplyV(&pObject->omega, &parent->rotate_omega, &pObject->field_0x1e8);
            pObject->rotate_omega = pObject->omega;
            DrMatrix34ApplyLPInverse(&vectors.parent_motion.inverse_position, &parent->cmpos, &pObject->field_0x1e8);
            BrVector3Sub(&vectors.parent_motion.relative_position, &pObject->cmpos, &vectors.parent_motion.inverse_position);
            BrVector3Cross(&vectors.parent_motion.angular_velocity, &pObject->omega, &vectors.parent_motion.relative_position);
            BrMatrix34ApplyV(&pObject->v, &vectors.parent_motion.angular_velocity, &pObject->transform_matrix);
            pObject->v.v[0] += parent->v.v[0];
            pObject->v.v[1] += parent->v.v[1];
            pObject->v.v[2] += parent->v.v[2];
            BrMatrix34TApplyV(&pObject->velocity_car_space, &pObject->v, &pObject->transform_matrix);
        } else {
            switch (pObject->physics_joint1->type) {
            case eJoint_hinge:
            case eJoint_quick_hinge:
                BrMatrix34ApplyV(&vectors.hinge_motion.parent_omega_world, &parent->rotate_omega, &parent->transform_matrix);
                BrMatrix34TApplyV(&vectors.hinge_motion.parent_omega_local, &vectors.hinge_motion.parent_omega_world, &pObject->transform_matrix);
                angle = ((pObject->omega.v[0] - vectors.hinge_motion.parent_omega_local.v[0]) * pObject->physics_joint1->hinge_axis.v[0]
                       + (pObject->omega.v[1] - vectors.hinge_motion.parent_omega_local.v[1]) * pObject->physics_joint1->hinge_axis.v[1]
                       + (pObject->omega.v[2] - vectors.hinge_motion.parent_omega_local.v[2]) * pObject->physics_joint1->hinge_axis.v[2]) * pDelta_time;
                BrMatrix34LPInverse(&inverse_parent_matrix, &parent->transform_matrix);
                BrMatrix34Mul(&relative_matrix, &pObject->transform_matrix, &inverse_parent_matrix);
                BrMatrix34Mul(&pObject->actor->t.t.mat, &relative_matrix, &parent->actor->t.t.mat);
                BrMatrix34PreRotate(&pObject->actor->t.t.mat, (br_angle)(angle * gDOUBLE_0058a770), &pObject->physics_joint1->hinge_axis);
                pObject->rotate_omega = pObject->omega;
                BrMatrix34ApplyV(&vectors.hinge_motion.scratch, &pObject->omega, &pObject->transform_matrix);
                BrMatrix34TApplyV(&pObject->omega, &vectors.hinge_motion.scratch, &pObject->actor->t.t.mat);
                break;
            case eJoint_universal:
                RotateObject(pObject, (undefined4)(uintptr_t)ppChanged_object, pDelta_time);
                break;
            case eJoint_ball_n_socket:
                RotateObject(pObject, *(undefined4*)&pDelta_time, pDelta_time);
                break;
            default:
                PhysicsError(5, NULL);
            }
            BrMatrix34ApplyP(&vectors.joint_positions.child_joint_position, &pObject->physics_joint1->field_0x08, &pObject->actor->t.t.mat);
            BrMatrix34ApplyP(&vectors.joint_positions.parent_joint_position, &pObject->physics_joint1->field_0x14, &parent->actor->t.t.mat);
            pObject->actor->t.t.mat.m[3][0] += vectors.joint_positions.parent_joint_position.v[0] - vectors.joint_positions.child_joint_position.v[0];
            pObject->actor->t.t.mat.m[3][1] += vectors.joint_positions.parent_joint_position.v[1] - vectors.joint_positions.child_joint_position.v[1];
            pObject->actor->t.t.mat.m[3][2] += vectors.joint_positions.parent_joint_position.v[2] - vectors.joint_positions.child_joint_position.v[2];
        }
    }
    for (child = pObject->child; child != NULL; child = child->next) {
        FUN_004b9230(child, ppChanged_object, pDelta_time);
    }
    if (pObject->physics_joint2 != NULL) {
        *ppChanged_object = pObject;
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004b99e0_InternalPrepareObject.c"
#else
// FUNCTION: CARMA2_C 0x004b99e0
void C2_HOOK_FASTCALL InternalPrepareObject(tPhysics_object* pObject) {
    tPhysics_object* child;
    tPhysics_object* parent;
    int i;
    int j;

    if (pObject->M == 0.f) {
        pObject->M = 0.01f;
        BrVector3SetFloat(&pObject->I, 0.01f, 0.01f, 0.01f);
    }
    {
        int f = pObject->flags;
        f &= ~0x1200;
        pObject->flags = f;
    }
    pObject->field_0x1e0[0] = pObject->disable_move_rotate;
    pObject->field_0x1de = 0;
    pObject->collision_flag = 0;
    pObject->field_0x1dc = 0;
    pObject->field_0x1e4 = 0;
    pObject->field_0x21c = 1.f;
    pObject->field183_0x1d8 = pObject;
    pObject->field_0x218 = 0;

    BrMatrix34TApplyV(&pObject->velocity_car_space, &pObject->v, &pObject->transform_matrix);
    parent = pObject->parent;
    pObject->field_0x1b4.v[0] = pObject->v.v[0];
    pObject->field_0x1b4.v[1] = pObject->v.v[1];
    pObject->field_0x1b4.v[2] = pObject->v.v[2];
    pObject->field_0x1cc.v[0] = pObject->omega.v[0];
    pObject->field_0x1cc.v[1] = pObject->omega.v[1];
    pObject->field_0x1cc.v[2] = pObject->omega.v[2];

    if (parent != NULL) {
        pObject->disable_move_rotate = parent->disable_move_rotate;
    }
    if (pObject->disable_move_rotate == 0) {
        if (pObject->field_0x1df != 0) {
            pObject->I.v[0] *= 50.f;
            pObject->I.v[1] *= 50.f;
            pObject->I.v[2] *= 50.f;
            pObject->field_0x21c *= 50.f;
        }
    }

    if (pObject->disable_move_rotate & (tU8)(pObject->field_0xf0 != 2)) {
        BrMatrix34Copy(&pObject->actor->t.t.mat, &pObject->transform_matrix);
        for (child = pObject->child; child != NULL; child = child->next) {
            InternalPrepareObject(child);
        }
        if (pObject->parent == NULL) {
            MergeBoundsIntoParent(pObject, NULL);
        }
        return;
    }

    if (pObject->field_0xf0 == 2) {
        float dx;
        float dy;
        float dz;
        float d2;

        pObject->field_0x230 = pObject->parent;
        dx = pObject->actor->t.t.mat.m[3][0] - pObject->transform_matrix.m[3][0];
        dy = pObject->actor->t.t.mat.m[3][1] - pObject->transform_matrix.m[3][1];
        dz = pObject->actor->t.t.mat.m[3][2] - pObject->transform_matrix.m[3][2];
        d2 = dx * dx + dy * dy + dz * dz;
        if (d2 > 1.0) {
            PhysicsWarning("Stupid trial position");
            BrMatrix34Copy(&pObject->transform_matrix, &pObject->actor->t.t.mat);
        }
        for (j = 3; j >= 0; j--) {
            for (i = 0; i < 3; i++) {
                if (pObject->transform_matrix.m[j][i] != pObject->actor->t.t.mat.m[j][i]) {
                    goto differ_found;
                }
            }
        }
        goto differ_done;
differ_found:
        pObject->disable_move_rotate = 0;
differ_done:
        for (child = pObject->child; child != NULL; child = child->next) {
            InternalPrepareObject(child);
        }
        MergeBoundsIntoParent(pObject, NULL);
        return;
    }

    if (pObject->field_0xf0 == 1) {
        BrMatrix34Copy((br_matrix34*)pObject->field_0xbc, &pObject->actor->t.t.mat);
    } else {
        BrMatrix34LPNormalise(&pObject->actor->t.t.mat, &pObject->transform_matrix);
    }
    for (child = pObject->child; child != NULL; child = child->next) {
        InternalPrepareObject(child);
    }
    if (pObject->parent != NULL) {
        return;
    }
    MoveJointedObject(pObject, 0, 0.04f);
    MergeBoundsIntoParent(pObject, NULL);
}
#endif

/* Transform bb1 by both object transforms, then merge the object and its
 * children into the parent bounds. */

/* 0x4b9ce0: transform bb1 by the object's transform matrix into field_0xf4,
 * then merge (grow) the actor-matrix box into it (padding by 0.0025); copy the
 * result to field_0x10c, recurse into children with the 0x10c box, and either
 * merge into the parent box or track the global x extents. */
#ifdef C2_USE_ASM
#include "asm/game/physics/004b9ce0_MergeBoundsIntoParent.c"
#else
// FUNCTION: CARMA2_C 0x004b9ce0
void C2_HOOK_FASTCALL MergeBoundsIntoParent(tPhysics_object* pObject, br_bounds3* pBox) {
    tPhysics_object* child;
    br_bounds3 local_box;
    int i;

    GetNewBoundingBox(&pObject->field_0xf4, &pObject->bb1, &pObject->transform_matrix);

    GetNewBoundingBox(&local_box, &pObject->bb1, &pObject->actor->t.t.mat);
    for (i = 0; i < 3; i++) {
        if (pObject->field_0xf4.min.v[i] > local_box.min.v[i]) {
            pObject->field_0xf4.min.v[i] = local_box.min.v[i];
        }
        if (pObject->field_0xf4.max.v[i] < local_box.max.v[i]) {
            pObject->field_0xf4.max.v[i] = local_box.max.v[i];
        }
        pObject->field_0xf4.min.v[i] -= 0.0025;
        pObject->field_0xf4.max.v[i] += 0.0025;
    }

    pObject->field_0x10c = pObject->field_0xf4;

    for (child = pObject->child; child != NULL; child = child->next) {
        MergeBoundsIntoParent(child, &pObject->field_0x10c);
    }

    if (pBox != NULL) {
        for (i = 0; i < 3; i++) {
            if (pObject->field_0x10c.min.v[i] < pBox->min.v[i]) {
                pBox->min.v[i] = pObject->field_0x10c.min.v[i];
            }
            if (pObject->field_0x10c.max.v[i] > pBox->max.v[i]) {
                pBox->max.v[i] = pObject->field_0x10c.max.v[i];
            }
        }
    } else {
        if (gFLOAT_00692dd0 <= pObject->field_0x10c.max.v[0] - pObject->transform_matrix.m[3][0]) {
            gFLOAT_00692dd0 = pObject->field_0x10c.max.v[0] - pObject->transform_matrix.m[3][0];
        }
        if (gFLOAT_00692dd4 >= pObject->field_0x10c.min.v[0] - pObject->transform_matrix.m[3][0]) {
            gFLOAT_00692dd4 = pObject->field_0x10c.min.v[0] - pObject->transform_matrix.m[3][0];
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004b9f40_MakeObjectListDoSomething.c"
#else
// FUNCTION: CARMA2_C 0x004b9f40
void C2_HOOK_FASTCALL MakeObjectListDoSomething(tPhysics_object* pObject) {

    while (pObject != NULL) {
        if (pObject->disable_move_rotate) {
            pObject->disable_move_rotate = 0;
            pObject->box_face_ref = gFace_num__car - 2;
        }
        if (pObject->child != NULL) {
            MakeObjectListDoSomething(pObject->child);
        }
        pObject = pObject->next;
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004b9f90_CheckForObjectHierachyTouchingAnotherObject.c"
#else
// FUNCTION: CARMA2_C 0x004b9f90
int C2_HOOK_FASTCALL CheckForObjectHierachyTouchingAnotherObject(tPhysics_object* pObject, tPhysics_object* pList, tPhysics_object* pList_original) {
    tPhysics_object* obj;
    tPhysics_object* item;
    tPhysics_object* child;
    int face;

    if (pObject->field_0xf4.min.v[0] - pList->field_0xf4.max.v[0] > 0.01
        || pObject->field_0xf4.min.v[1] - pList->field_0xf4.max.v[1] > 0.01
        || pObject->field_0xf4.min.v[2] - pList->field_0xf4.max.v[2] > 0.01
        || pList->field_0xf4.min.v[0] - pObject->field_0xf4.max.v[0] > 0.01
        || pList->field_0xf4.min.v[1] - pObject->field_0xf4.max.v[1] > 0.01
        || pList->field_0xf4.min.v[2] - pObject->field_0xf4.max.v[2] > 0.01) {
        return 0;
    }
    obj = pList;
    if (obj->disable_move_rotate) {
        while (obj->parent != NULL) {
            if (obj->physics_joint1 == NULL) {
                break;
            }
            if (obj->physics_joint1->type == eJoint_none) {
                break;
            }
            obj = obj->parent;
        }
        face = gFace_num__car - 2;
        obj->disable_move_rotate = 0;
        obj->box_face_ref = face;
        if (obj->child != NULL || obj->physics_joint1 != NULL || obj->physics_joint2 != NULL) {
            if (obj->field_0x218 == 0) {
                MoveJointedObject(obj, 0, 0.f);
            }
            child = obj->child;
            if (child != NULL) {
                do {
                    if (child->disable_move_rotate) {
                        child->disable_move_rotate = 0;
                        child->box_face_ref = gFace_num__car - 2;
                    }
                    if (child->child != NULL) {
                        MakeObjectListDoSomething(child->child);
                    }
                    child = child->next;
                } while (child != NULL);
            }
        }
        if (pList_original == NULL) {
            return 1;
        }
        for (item = pList_original; item != NULL; item = item->next) {
            if (item->disable_move_rotate == 0) {
                continue;
            }
            CheckForObjectHierachyTouchingAnotherObject(obj, item, pList_original);
            for (child = obj->child; child != NULL; child = child->next) {
                if (item->disable_move_rotate == 0) {
                    break;
                }
                if (CheckForObjectHierachyTouchingAnotherObject(child, item, pList_original) != 0) {
                    break;
                }
            }
            if (item->child != NULL) {
                CheckForObjectHierachyTouchingObjectList(obj, item->child, pList_original);
            }
        }
    }
    return 1;
}
#endif

// FUNCTION: CARMA2_HW 0x004b6090
int C2_HOOK_FASTCALL PHILMakeObjectActive(tPhysics_object* pObject, const br_vector3* pVel, const br_vector3* pOmega, int pArg4) {
    tPHIL_queued_object_info* info;

    if (gPHIL_enabled) {
        return 0;
    }
    if (pObject->field_0x239 == 2) {
        info = pObject->field_0x240;
        info->field_0x8 = 2;
        if (pVel != NULL) {
            info->field_0x18 = *pVel;
            info->flags |= 0x1;
        }
        if (pOmega != NULL) {
            info->field_0x24 = *pOmega;
            info->flags |= 0x2;
        }
        if (pArg4) {
            info->field_0x4 |= 0x2;
        } else {
            info->field_0x4 &= ~0x2;
        }
        return 0;
    }
    info = pObject->field_0x240;
    if (info != NULL) {
        info->field_0x8 = 2;
        pObject->flags &= ~0x20;
        if (pArg4) {
            info->field_0x4 |= 0x2;
        } else {
            info->field_0x4 &= ~0x2;
        }
        if (pVel != NULL) {
            pObject->v = *pVel;
        }
        if (pOmega != NULL) {
            pObject->omega = *pOmega;
        }
        ResetCarSpecialVolume(pObject);
        return 0;
    } else {
        return 3;
    }
}


#ifdef C2_USE_ASM
#include "asm/game/physics/004ba190_CheckForObjectHierachyTouchingObjectList.c"
#else
// FUNCTION: CARMA2_C 0x004ba190
void C2_HOOK_FASTCALL CheckForObjectHierachyTouchingObjectList(tPhysics_object* pObject, tPhysics_object* pList, tPhysics_object* pList_original) {
    tPhysics_object* list_cur;
    tPhysics_object* obj;
    tPhysics_object* child;
    tPhysics_object* sib;
    int face;

    if (pList == NULL) {
        return;
    }
    for (list_cur = pList; list_cur != NULL; list_cur = list_cur->next) {
        if (list_cur->disable_move_rotate == 0) {
            continue;
        }
        if (!(pObject->field_0xf4.min.v[0] - list_cur->field_0xf4.max.v[0] > 0.01
            || pObject->field_0xf4.min.v[1] - list_cur->field_0xf4.max.v[1] > 0.01
            || pObject->field_0xf4.min.v[2] - list_cur->field_0xf4.max.v[2] > 0.01
            || list_cur->field_0xf4.min.v[0] - pObject->field_0xf4.max.v[0] > 0.01
            || list_cur->field_0xf4.min.v[1] - pObject->field_0xf4.max.v[1] > 0.01
            || list_cur->field_0xf4.min.v[2] - pObject->field_0xf4.max.v[2] > 0.01)) {
            obj = list_cur;
            while (obj->parent != NULL) {
                if (obj->physics_joint1 == NULL) {
                    break;
                }
                if (obj->physics_joint1->type == eJoint_none) {
                    break;
                }
                obj = obj->parent;
            }
            face = gFace_num__car - 2;
            obj->disable_move_rotate = 0;
            obj->box_face_ref = face;
            if (obj->child != NULL || obj->physics_joint1 != NULL || obj->physics_joint2 != NULL) {
                if (obj->field_0x218 == 0) {
                    MoveJointedObject(obj, 0, 0.f);
                }
                child = obj->child;
                if (child != NULL) {
                    do {
                        if (child->disable_move_rotate) {
                            child->disable_move_rotate = 0;
                            child->box_face_ref = gFace_num__car - 2;
                        }
                        if (child->child != NULL) {
                            MakeObjectListDoSomething(child->child);
                        }
                        child = child->next;
                    } while (child != NULL);
                }
            }
            CheckForObjectHierachyTouchingObjectList(obj, pList_original, pList_original);
        }
        sib = pObject->child;
        if (sib != NULL && list_cur->disable_move_rotate != 0) {
            do {
                if (sib->field_0xf4.min.v[0] - list_cur->field_0xf4.max.v[0] > 0.01
                    || sib->field_0xf4.min.v[1] - list_cur->field_0xf4.max.v[1] > 0.01
                    || sib->field_0xf4.min.v[2] - list_cur->field_0xf4.max.v[2] > 0.01
                    || list_cur->field_0xf4.min.v[0] - sib->field_0xf4.max.v[0] > 0.01
                    || list_cur->field_0xf4.min.v[1] - sib->field_0xf4.max.v[1] > 0.01
                    || list_cur->field_0xf4.min.v[2] - sib->field_0xf4.max.v[2] > 0.01) {
                    sib = sib->next;
                    continue;
                }
                obj = list_cur;
                while (obj->parent != NULL) {
                    if (obj->physics_joint1 == NULL) {
                        break;
                    }
                    if (obj->physics_joint1->type == eJoint_none) {
                        break;
                    }
                    obj = obj->parent;
                }
                face = gFace_num__car - 2;
                child = obj->child;
                obj->disable_move_rotate = 0;
                obj->box_face_ref = face;
                if (child != NULL || obj->physics_joint1 != NULL || obj->physics_joint2 != NULL) {
                    if (obj->field_0x218 == 0) {
                        MoveJointedObject(obj, 0, 0.f);
                    }
                    child = obj->child;
                    if (child != NULL) {
                        do {
                            if (child->disable_move_rotate) {
                                child->disable_move_rotate = 0;
                                child->box_face_ref = gFace_num__car - 2;
                            }
                            if (child->child != NULL) {
                                MakeObjectListDoSomething(child->child);
                            }
                            child = child->next;
                        } while (child != NULL);
                    }
                }
                CheckForObjectHierachyTouchingObjectList(obj, pList_original, pList_original);
                break;
            } while (sib != NULL);
        }
        if (list_cur->child != NULL) {
            CheckForObjectHierachyTouchingObjectList(pObject, list_cur->child, pList_original);
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004b6210_PHILAddActiveObject.c"
#else
// FUNCTION: CARMA2_C 0x004b6210
int C2_HOOK_FASTCALL PHILAddActiveObject(tPhysics_object* pInfo, undefined4* pArg2, const br_vector3* pArg3, const br_vector3* pArg4) {
    int result;

    if (gPHIL_enabled) {
        return 0;
    }
    result = PHILAddObject(pInfo);
    if (result != 0) {
        return result;
    }
    if (pArg2 != NULL && !gPHIL_enabled) {
        if (pInfo->field_0x239 == 2) {
            tQueued_object_info* object_info = pInfo->field_0x240;
            object_info->field_0x30 = *(br_matrix34*)pArg2;
            object_info->flags |= 0x4;
        } else {
            tQueued_object_info* object_info = pInfo->field_0x240;
            if (object_info != NULL) {
                if (object_info->field_0x8 != 1) {
                    return 4;
                }
                object_info->object->actor->t.t.mat = *(br_matrix34*)pArg2;
            } else {
                return 3;
            }
        }
    }
    return PHILMakeObjectActive(pInfo, pArg3, pArg4, 0);
}
#endif

#pragma auto_inline(off)
// FUNCTION: CARMA2_HW 0x004b62b0
int C2_HOOK_FASTCALL PHILAddObjectWithFlag(tPhysics_object* pObject) {
    int result;

    if (gPHIL_enabled) {
        return 0;
    }
    if (gPHIL_munging_objects) {
        gPHIL_object_added = 1;
    }
    result = PHILAddObject(pObject);
    gPHIL_object_added = 0;
    return result;
}
#pragma auto_inline(on)

void C2_HOOK_FASTCALL SwapPair(tPhysics_object* pObj1, tPhysics_object* pObj2) {
    tPhysics_object* obj1_prev;
    tPhysics_object* obj2_next;

    obj1_prev = pObj1->prev;
    obj2_next = pObj2->next;
    if (obj1_prev != NULL) {
        obj1_prev->next = pObj2;
    }
    if (obj2_next != NULL) {
        obj2_next->prev = pObj1;
    }
    pObj1->prev = pObj2;
    pObj2->prev = obj1_prev;
    pObj1->next = obj2_next;
    pObj2->next = pObj1;
}

void C2_HOOK_FASTCALL CheckObjectsPostionInList(tPhysics_object* pObject, tPhysics_object** pList) {

    if (pObject->prev != NULL && pObject->transform_matrix.m[3][0] < pObject->prev->transform_matrix.m[3][0]) {
        do {
            SwapPair(pObject->prev, pObject);
        } while (pObject->prev != NULL && pObject->transform_matrix.m[3][0] < pObject->prev->transform_matrix.m[3][0]);
        if (pObject->prev == NULL) {
            *pList = pObject;
        }
    } else if (pObject->next != NULL && pObject->transform_matrix.m[3][0] > pObject->next->transform_matrix.m[3][0]) {
        do {
            SwapPair(pObject, pObject->next);
        } while (pObject->next != NULL && pObject->transform_matrix.m[3][0] > pObject->next->transform_matrix.m[3][0]);
        /* if the head moved back, its old neighbour is the head now; leaving the list
         * pointing at the moved object orphaned that neighbour and later looped the list */
        if (*pList == pObject) {
            while ((*pList)->prev != NULL) {
                *pList = (*pList)->prev;
            }
        }
    }
}

void C2_HOOK_FASTCALL MakeObjectDoSomething(tPhysics_object* pObject, tPhysics_object* pList) {
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, parent, 0x228);

    if (pObject->disable_move_rotate) {
        while (pObject->parent != NULL && pObject->parent->physics_joint1 != NULL && pObject->parent->physics_joint1->type != eJoint_none) {
            pObject = pObject->parent;
        }
        pObject->box_face_ref = gFace_num__car - 2;
        pObject->disable_move_rotate = 0;
        if (pObject->child != NULL || pObject->physics_joint1 != NULL || pObject->physics_joint2 != NULL) {
            if (pObject->field_0x218 == 0) {
                MoveJointedObject(pObject CARPOCALYPSE2_THISCALL_EDX, 0.f);
            }
            MakeObjectListDoSomething(pObject->child);
        }
        CheckForObjectHierachyTouchingObjectList(pObject, pList, pList);
    }
}

void C2_HOOK_FASTCALL AddObjectToReducedList(tPhysics_object* pObject, tPhysics_object** pReduced_list) {

    pObject->field_0x234 = *pReduced_list;
    pReduced_list[0] = pObject;
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004b9770_PrepareObject.c"
#else
// FUNCTION: CARMA2_C 0x004b9770
void C2_HOOK_FASTCALL PrepareObject(tPhysics_object* pObject, tPhysics_object** pList) {

    InternalPrepareObject(pObject);
    gPrepared_objects = 1;
    CheckObjectsPostionInList(pObject, pList);
    if (gINT_006940ac) {
        MakeObjectDoSomething(pObject, *pList);
    }
    if (gReduced_object_list != NULL) {
        AddObjectToReducedList(pObject, gReduced_object_list);
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004be0e0_FUN_004be0e0.c"
#else
// FUNCTION: CARMA2_C 0x004be0e0
void C2_HOOK_FASTCALL FUN_004be0e0(tPhysics_object* pObject, tPhysics_object* pList) {
    tPhysics_object* item;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, disable_move_rotate, 0xec);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, parent, 0x228);

    if (!pObject->disable_move_rotate) {
        return;
    }
    while (pObject->parent != NULL && pObject->physics_joint1 != NULL && pObject->physics_joint1->type != eJoint_none) {
        pObject = pObject->parent;
    }
    pObject->box_face_ref = gFace_num__car - 2;
    pObject->disable_move_rotate = 0;
    if (pObject->child != NULL || pObject->physics_joint1 != NULL || pObject->physics_joint2 != NULL) {
        if (pObject->field_0x218 == 0) {
            MoveJointedObject(pObject, 0, 0.f);
        }
        {
            tPhysics_object* child;
            for (child = pObject->child; child != NULL; child = child->next) {
                if (child->disable_move_rotate) {
                    child->box_face_ref = gFace_num__car - 2;
                    child->disable_move_rotate = 0;
                }
                if (child->child != NULL) {
                    MakeObjectListDoSomething(child->child);
                }
            }
        }
    }

    for (item = pList; item != NULL; item = item->next) {
        if (!item->disable_move_rotate) {
            continue;
        }
        if (pObject->field_0xf4.min.v[0] - item->field_0xf4.max.v[0] <= gDOUBLE_0058a798
                && pObject->field_0xf4.min.v[1] - item->field_0xf4.max.v[1] <= gDOUBLE_0058a798
                && pObject->field_0xf4.min.v[2] - item->field_0xf4.max.v[2] <= gDOUBLE_0058a798
                && item->field_0xf4.min.v[0] - pObject->field_0xf4.max.v[0] <= gDOUBLE_0058a798
                && item->field_0xf4.min.v[1] - pObject->field_0xf4.max.v[1] <= gDOUBLE_0058a798
                && item->field_0xf4.min.v[2] - pObject->field_0xf4.max.v[2] <= gDOUBLE_0058a798) {
            FUN_004be0e0(item, pList);
        }
        {
            tPhysics_object* child;
            child = pObject->child;
            if (child != NULL && item->disable_move_rotate) {
                for (; child != NULL; child = child->next) {
                    if (child->field_0xf4.min.v[0] - item->field_0xf4.max.v[0] <= gDOUBLE_0058a798
                            && child->field_0xf4.min.v[1] - item->field_0xf4.max.v[1] <= gDOUBLE_0058a798
                            && child->field_0xf4.min.v[2] - item->field_0xf4.max.v[2] <= gDOUBLE_0058a798
                            && item->field_0xf4.min.v[0] - child->field_0xf4.max.v[0] <= gDOUBLE_0058a798
                            && item->field_0xf4.min.v[1] - child->field_0xf4.max.v[1] <= gDOUBLE_0058a798
                            && item->field_0xf4.min.v[2] - child->field_0xf4.max.v[2] <= gDOUBLE_0058a798) {
                        FUN_004be0e0(item, pList);
                        break;
                    }
                }
            }
        }
        if (item->child != NULL) {
            CheckForObjectHierachyTouchingObjectList(pObject, item->child, pList);
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004b5d40_PHILAddObject.c"
#else
// FUNCTION: CARMA2_C 0x004b5d40
int C2_HOOK_FASTCALL PHILAddObject(tPhysics_object* pObject) {
    int i;
    tPHIL_queued_header* object_info;

    if (gPHIL_enabled) {
        return 0;
    }
    if (gPHIL_munging_objects && !gPHIL_object_added) {
        if (gPHIL_count_queued_objects >= (int)CARPOCALYPSE2_ASIZE(gPHIL_queued_adds)) {
            return 1;
        }
        C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tQueued_object_info, object, 0x0);
        C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tQueued_object_info, field_0x8, 0x8);
        C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tQueued_object_info, flags, 0x60);

        gPHIL_queued_adds[gPHIL_count_queued_objects].collision_info = pObject;
        gPHIL_queued_adds[gPHIL_count_queued_objects].field_0x8 = 1;
        gPHIL_queued_adds[gPHIL_count_queued_objects].flags = 0;
        pObject->field_0x240 = &gPHIL_queued_adds[gPHIL_count_queued_objects];
        pObject->field_0x239 = 2;
        gPHIL_count_queued_objects += 1;
        return 0;
    }
    object_info = NULL;
    for (i = 0; i < CARPOCALYPSE2_ASIZE(gPhil_queued_objects.headers); i++) {
        tPHIL_queued_header* current_object_info = &gPhil_queued_objects.headers[i];

        if (current_object_info->collision_info == NULL) {
            if (object_info == NULL) {
                object_info = current_object_info;
            }
        } else if (current_object_info->collision_info == pObject) {
            return 2;
        }
    }
    if (object_info == NULL) {
        return 1;
    }
    memset(object_info, 0, sizeof(*object_info));
    object_info->collision_info = pObject;
    object_info->field_0x8 = 1;
    pObject->field_0x240 = object_info;
    pObject->flags |= 0x20;
    pObject->field_0x239 = 1;
    gPHIL_count_list_collision_infos += 1;
    if (gList_collision_infos != NULL) {
        pObject->next = gList_collision_infos->next;
        gList_collision_infos->next = pObject;
        pObject->prev = gList_collision_infos;
        if (pObject->next != NULL) {
            pObject->next->prev = pObject;
        }
    } else {
        gList_collision_infos = pObject;
        pObject->next = NULL;
        pObject->prev = NULL;
    }
    if (gCrush_deferred) {
        PrepareObject(pObject, &gList_collision_infos);
    }
    return 0;
}
#endif

C2_MATCHING_INLINE void C2_HOOK_FASTCALL PHILMungeObjects(tPhysics_object* pObjects) {
    tPhysics_object* object;

    for (object = pObjects; object != NULL; object = object->next) {
        tPHIL_queued_header* object_info;
        tSpecial_volume* original_last_special_volume;
        float original_water_depth_factor;

#ifdef CARPOCALYPSE2_FIX_BUGS
        original_last_special_volume = NULL;
#endif

        object_info = object->field_0x240;
        if (!object->disable_move_rotate && object_info != NULL && object_info->field_0x8 == 2) {
            if (object_info->field_0x4 & 0x8) {
                original_water_depth_factor = object->water_depth_factor;
                original_last_special_volume = object->last_special_volume;
                if (object->water_d != 10000.f) {
                    TestAutoSpecialVolume(object);
                }
                MungeSpecialVolume(object);
            }
            if (object_info->field_0x10 != 0.f || (object->last_special_volume != NULL && (object_info->field_0x4 & 0x8))) {
                ProcessGravity(object_info, object, object_info->field_0x10 != 0.f ? object_info->field_0x10 : 1.0);
            }
            if (object_info->field_0xc != 0.f || (object->last_special_volume != NULL && (object_info->field_0x4 & 0x8))) {
                ProcessDrag(object_info, object, object_info->field_0xc != 0.f ? object_info->field_0xc : 1.0);
            }
            if (object_info->field_0x4 & 0x8) {
                if (!(object->last_special_volume != NULL && object->last_special_volume->viscosity_multiplier > 2.0 && object->water_depth_factor == 1.0)
                        || (original_last_special_volume != NULL && original_last_special_volume->viscosity_multiplier > 2.0 && original_water_depth_factor >= 1.0)) {

                    if (!(object->last_special_volume != NULL && object->last_special_volume->viscosity_multiplier > 2.0)
                            && (original_last_special_volume != NULL && original_last_special_volume->viscosity_multiplier > 2.0)) {
                        ProcessDrag2(object_info, object, gFLOAT_0065d00c, object_info->field_0x4, object->last_special_volume);
                    }
                }
                else {
                    ProcessDrag2(object_info, object, gFLOAT_0065d008, object_info->field_0x4, object->last_special_volume);
                }
                if (object_info->field_0x14 != 0.f
                        && object->last_special_volume != NULL
                        && object->last_special_volume->viscosity_multiplier > 2.0
                        && object->water_depth_factor < 1.0) {
                    LevelOutOnSurface(object);
                }
            }
            if (object_info->field_0x4 & 0x1) {
                PositionChildren(object);
            }
        } else if (object_info != NULL && object_info->field_0x8 == 1) {
            MarkObjectAndChildrenAsPassive(object);
        }
    }
}

C2_MATCHING_INLINE void C2_HOOK_FASTCALL FlushQueuedAddsAndRemoves(void) {
    int i;

    for (i = 0; i < gPHIL_count_queued_objects; i++) {
        tPHIL_queued_object_info* queued_object_info;
        tPHIL_queued_header* object_info;

        queued_object_info = &gPHIL_queued_adds[i];
        if (queued_object_info->collision_info == NULL) {
            continue;
        }
        PHILAddObject(queued_object_info->collision_info);
        if (queued_object_info->flags & 0x4) {
            PHILSetPassiveObjectsMatrix(queued_object_info->collision_info, &queued_object_info->field_0x30);
        }
        if (queued_object_info->field_0x8 == 2) {
            br_vector3* omega;
            br_vector3* v;

            omega = (queued_object_info->flags & 0x2) ? &queued_object_info->field_0x24 : NULL;
            v = (queued_object_info->flags & 0x1) ? &queued_object_info->field_0x18 : NULL;
            PHILMakeObjectActive(queued_object_info->collision_info, v, omega, 0);
        }
        object_info = queued_object_info->collision_info->field_0x240;
        if (object_info != NULL) {
            object_info->field_0x4 &= ~0x2;
            object_info->field_0x4 |= queued_object_info->field_0x4 & ~0x2;
            object_info->field_0xc = queued_object_info->field_0xc;
            object_info->field_0x10 = queued_object_info->field_0x10;
            object_info->field_0x14 = queued_object_info->field_0x14;
        }
    }
    {
        tPhysics_object** object_ptr;

        object_ptr = gPHIL_queued_objects_for_removal;
        for (i = 0; i < gPHIL_count_queued_objects_for_removal; i++) {
            tPhysics_object* object;

            object = *object_ptr++;
            if (object != NULL) {
                PHILRemoveObject(object);
            }
        }
    }
    /* the queues are consumed: without this every tick re-added old entries and the
     * counts ran past the arrays, corrupting the object list */
    gPHIL_count_queued_objects = 0;
    gPHIL_count_queued_objects_for_removal = 0;
}

C2_MATCHING_INLINE void C2_HOOK_FASTCALL PHILInterpolateObjects(tPhysics_object* pObjects, tU32 pTime) {
    tPhysics_object *object;
    float dt;

    dt = (int)(gPHIL_last_physics_tick - pTime) * 0.001;
    if (!(dt <= .04 && dt >= .0f)) {
        dt = .0f;
    }
    gOver_shoot = dt > .0f;
    for (object = pObjects; object != NULL; object = object->next) {
        tPHIL_queued_object_info* object_info;

        object_info = object->field_0x240;
        if (object_info != NULL && object_info->field_0x8 == 2) {
            RepositionObjectGroup(object, -dt);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004b6630
int C2_HOOK_FASTCALL PHILDoPhysics(tPhysics_callbacks* pCallbacks, tU32 pLast_tick_time, tU32 pFrame_period) {
    tU32 now;
    int iteration;

    iteration = 0;
    if (gPHIL_enabled) {
        return 0;
    }
    gPHIL_callbacks = pCallbacks;
    now = pLast_tick_time + pFrame_period;
    gPHIL_original_activate_passive = pCallbacks->world_callbacks->activate_passive;
    pCallbacks->world_callbacks->activate_passive = PHILActivatePassive;
    if (gPHIL_last_physics_tick < pLast_tick_time) {
        gPHIL_last_physics_tick = 40 * (pLast_tick_time / 40);
    }
    if (now <= gPHIL_last_physics_tick) {
        ResetObjectList(gList_collision_infos);
        PHILInterpolateObjects(gList_collision_infos, now);
        pCallbacks->world_callbacks->activate_passive = gPHIL_original_activate_passive;
        return 0;
    } else {
        gCrush_deferred = 1;
        gPHIL_mechanics_time_sync = now - gPHIL_last_physics_tick;
        while (gPHIL_last_physics_tick < now && iteration < 5) {

            iteration += 1;
            if (pCallbacks->pre_collision != NULL) {
                pCallbacks->pre_collision();
            }
            PHILMungeObjects(gList_collision_infos);
            gPHIL_munging_objects = 1;
            if (gList_collision_infos != NULL) {
                DoCollisions(&gList_collision_infos, pCallbacks->world_callbacks);
            }
            gPHIL_munging_objects = 0;
            if (pCallbacks->post_collision != NULL) {
                pCallbacks->post_collision();
            }
            FlushQueuedAddsAndRemoves();
            gPHIL_last_physics_tick += 40;
            gPHIL_mechanics_time_sync -= 40;
            pLast_tick_time = gPHIL_mechanics_time_sync;
        }
        {
            tPhysics_object* object;
            float dt;

            object = gList_collision_infos;
            dt = (int)(gPHIL_last_physics_tick - now) * 0.001;
            if (!(dt <= .04 && dt >= .0f)) {
                dt = .0f;
            }
            gOver_shoot = dt > .0f;
            for (; object != NULL; object = object->next) {
                tPHIL_queued_object_info* object_info;

                object_info = object->field_0x240;
                if (object_info != NULL && object_info->field_0x8 == 2) {
                    RepositionObjectGroup(object, -dt);
                }
            }
        }
        ChangedObjectsCallbacks(gList_collision_infos, pCallbacks, pFrame_period);
        gPHIL_mechanics_time_sync = 1;
        gCrush_deferred = 0;
    }
    pCallbacks->world_callbacks->activate_passive = gPHIL_original_activate_passive;
    return 0;
}

// FUNCTION: CARMA2_HW 0x004978d0
int C2_HOOK_FASTCALL TimeToSendData(void) {
    // GLOBAL: CARMA2_HW 0x00659c30
    static tU32 last_physics_send_time = -1;

    if (gPHIL_last_physics_tick > last_physics_send_time && gPHIL_last_physics_tick < last_physics_send_time + 80) {
        return 0;
    }
    last_physics_send_time = gPHIL_last_physics_tick;
    return 1;
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004b71b0_PHILActivatePassive.c"
#else
// FUNCTION: CARMA2_C 0x004b71b0
void C2_HOOK_FASTCALL PHILActivatePassive(tPhysics_object* pObject, tPhysics_object* pActivator) {
    tCollision_info_owner* owner;

    owner = pObject->field_0x240;
    if (owner == NULL) {
        pObject->flags |= 0x1000;
        return;
    }
    if (owner->field_0x08 != 1) {
        pObject->flags |= 0x1000;
        return;
    }

    if (gPHIL_original_activate_passive != NULL) {
        gPHIL_original_activate_passive(pObject, pActivator);
    }

    if (gPHIL_callbacks->passive_activated != NULL) {
        if (gPHIL_callbacks->passive_activated(pObject, pActivator)) {
            PHILMakeObjectActive(pObject, NULL, NULL, 1);
        }
    } else {
        PHILMakeObjectActive(pObject, NULL, NULL, 1);
    }
}
#endif

// GLOBAL: CARMA2_HW 0x006793d0
int gUNK_006793d0;

/* Local declarations: physics.c does not include finteray.h so that header can
 * stay untouched. Note CheckSingleFace takes normal before rt (differs from
 * finteray.h). */
void C2_HOOK_FASTCALL CheckSingleFace(tFace_ref* pFace, br_vector3* ray_pos, br_vector3* ray_dir, br_vector3* normal, br_scalar* rt, br_vector3* coll_pos);
void C2_HOOK_FASTCALL EnablePlingMaterials(void);
void C2_HOOK_FASTCALL DisablePlingMaterials(void);

// GLOBAL: CARMA2_HW 0x005896d4 (defined in finteray.c)
extern br_scalar gFloat_005896d4;

#pragma auto_inline(off)

// FUNCTION: CARMA2_HW 0x0041e480
int C2_HOOK_FASTCALL RayCastInBox(br_vector3* pRay_pos, br_vector3* pRay_dir, br_vector3* pHit_pos, br_scalar* pT, tPhysics_object* pObject) {
    br_vector3 nor2;
    br_vector3 collision_position;
    int i;
    int j;
    br_scalar dist;
    tFace_ref* face_ref;

    *pT = 2.f;
    i = pObject->box_face_start;
    face_ref = &gFace_list__car[i];
    for (; i < pObject->box_face_end; i++, face_ref++) {
        if (gUNK_006793d0 != 0 && (face_ref->flags & 0x80) != 0) {
            continue;
        }
        CheckSingleFace(face_ref, pRay_pos, pRay_dir, &nor2, &dist, &collision_position);
        if (dist < *pT) {
            *pT = dist;
            j = i;
            BrVector3Copy(pHit_pos, &nor2);
        }
    }
    if (*pT < 2.f) {
        i = gFace_list__car[j].material->identifier[0] - ('0' - 1);
        if (i >= 0 && i < 11) {
            return i;
        }
    }
    return 0;
}

#pragma auto_inline(on)

#ifdef C2_USE_ASM
#include "asm/game/physics/004ff5d0_TestAutoSpecialVolume.c"
#else
// FUNCTION: CARMA2_C 0x004ff5d0
void C2_HOOK_FASTCALL TestAutoSpecialVolume(tPhysics_object* pObject) {
    br_scalar d;
    br_scalar d_neg;
    br_scalar d_pos;
    br_scalar t1;
    br_scalar t2;
    tSpecial_volume* def_vol;
    br_vector3 hit;
    br_vector3 world_min;
    br_vector3 q;
    br_vector3 dir;
    int k;

    d = 0.f;
    for (k = 0; k < 3; k++) {
        d += BR_MAC3(pObject->transform_matrix.m[k][0], pObject->water_normal.v[0],
                     pObject->transform_matrix.m[k][1], pObject->water_normal.v[1],
                     pObject->transform_matrix.m[k][2], pObject->water_normal.v[2])
             * pObject->bb2.min.v[k];
    }
    d += BR_MAC3(pObject->transform_matrix.m[3][0], pObject->water_normal.v[0],
                 pObject->transform_matrix.m[3][1], pObject->water_normal.v[1],
                 pObject->transform_matrix.m[3][2], pObject->water_normal.v[2]);
    d_pos = d;
    d_neg = d;
    for (k = 0; k < 3; k++) {
        t1 = BR_MAC3(pObject->transform_matrix.m[k][0], pObject->water_normal.v[0],
                     pObject->transform_matrix.m[k][1], pObject->water_normal.v[1],
                     pObject->transform_matrix.m[k][2], pObject->water_normal.v[2])
             * (pObject->bb2.max.v[k] - pObject->bb2.min.v[k]);
        if (t1 < 0.f) {
            d_neg += t1;
        } else {
            d_pos += t1;
        }
    }
    if (d_neg >= pObject->water_d) {
        pObject->auto_special_volume = NULL;
        pObject->water_depth_factor = 1.f;
        return;
    }
    if (pObject->water_d >= d_pos - 0.001) {
        pObject->water_depth_factor = 1.f;
    } else {
        pObject->water_depth_factor = (pObject->water_d - d_neg) / (d_pos - d_neg);
    }
    if (pObject->auto_special_volume != NULL) {
        return;
    }
    def_vol = gDefault_water_spec_vol_real;
    if (def_vol != NULL) {
        BrMatrix34ApplyP(&world_min, &pObject->bb2.min, &pObject->transform_matrix);
        BrVector3Copy(&q, &world_min);
        for (k = 0; k < 3; k++) {
            hit.v[0] = (pObject->bb2.max.v[k] - pObject->bb2.min.v[k]) * pObject->transform_matrix.m[k][0];
            hit.v[1] = (pObject->bb2.max.v[k] - pObject->bb2.min.v[k]) * pObject->transform_matrix.m[k][1];
            hit.v[2] = (pObject->bb2.max.v[k] - pObject->bb2.min.v[k]) * pObject->transform_matrix.m[k][2];
            if (BrVector3Dot(&pObject->water_normal, &hit) > 0.f) {
                BrVector3Add(&q, &q, &hit);
            } else {
                BrVector3Add(&world_min, &world_min, &hit);
            }
        }
        BrVector3Sub(&dir, &world_min, &q);
        DisablePlingMaterials();
        RayCastInBox(&q, &dir, &hit, &t1, pObject);
        EnablePlingMaterials();
        RayCastInBox(&q, &dir, &hit, &t2, pObject);
        if (t1 < t2) {
            pObject->auto_special_volume = def_vol;
            return;
        }
    }
    pObject->water_depth_factor = 1.f;
    pObject->auto_special_volume = NULL;
}
#endif

// FUNCTION: CARMA2_HW 0x004ff410
void C2_HOOK_FASTCALL MungeSpecialVolume(tPhysics_object* pObject) {
    tSpecial_volume* new_vol;
    tCar_spec* sv;

    new_vol = FindSpecialVolume(&pObject->pos, pObject->last_special_volume, 0);

    sv = NULL;
    if (pObject != NULL && pObject->owner != NULL && pObject->flags_0x238 == 1) {
        sv = (tCar_spec*)pObject->owner;
    } else {
        sv = NULL;
    }

    if (pObject->auto_special_volume != NULL) {
        if (new_vol == NULL || new_vol->gravity_multiplier == 1.0f) {
            if (pObject->water_d == 10000.0f && pObject->water_depth_factor != 1.0f) {
                pObject->auto_special_volume = NULL;
            } else {
                new_vol = pObject->auto_special_volume;
            }
        }
    }

    if (new_vol != pObject->last_special_volume && sv != NULL && sv->driver == eDriver_local_human) {
        if (pObject->last_special_volume != NULL && pObject->last_special_volume->exit_noise >= 0
                && (new_vol == NULL || new_vol->exit_noise != pObject->last_special_volume->exit_noise)) {
            DRS3StartSound(gXXX_outlet, pObject->last_special_volume->exit_noise);
        }
        if (new_vol != NULL && new_vol->entry_noise >= 0
                && (pObject->last_special_volume == NULL || pObject->last_special_volume->entry_noise != new_vol->entry_noise)) {
            DRS3StartSound(gXXX_outlet, new_vol->entry_noise);
        }
    }

    pObject->last_special_volume = new_vol;

    if (sv != NULL && new_vol != NULL) {
        br_scalar gravity_multiplier = new_vol->gravity_multiplier;
        if (gravity_multiplier < 1.0f) {
            if (IsCarSmoking(sv) != 0) {
                StopCarSmoking(sv);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004b6ec0
void C2_HOOK_FASTCALL ProcessGravity(tPHIL_queued_header* pObject_info, tPhysics_object* pObject, float pGravity) {
    br_vector3 gravity;
    tSpecial_volume* pSpecial_volume;

    pSpecial_volume = NULL;
    if (pObject_info->field_0x4 & 0x8) {
        pSpecial_volume = pObject->last_special_volume;
    }
    if (pSpecial_volume != NULL) {
        if (pObject_info->field_0x14 == 0.0f || pSpecial_volume->viscosity_multiplier <= 2.0) {
            gravity.v[1] = pSpecial_volume->gravity_multiplier * pObject->water_depth_factor * pGravity * gGravity_multiplier * -0.05681159420289855;
            gravity.v[0] = 0.0f;
            gravity.v[2] = 0.0f;
        } else {
            gravity.v[0] = 0.0f;
            gravity.v[1] = ((1.0f - pSpecial_volume->gravity_multiplier) * pObject->water_depth_factor * pObject_info->field_0x14 - gGravity_multiplier * 1.4202898550724639 * pGravity) * 0.04;
            gravity.v[2] = 0.0f;
        }
    } else {
        gravity.v[0] = 0.0f;
        gravity.v[2] = 0.0f;
        gravity.v[1] = pGravity * gGravity_multiplier * -0.05681159420289855;
    }
    PhysicsObjectSetImpulse(pObject, &gravity);
    PhysicsObjectMoveVelocity(pObject);
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004c2c30_PhysicsObjectApplyTorque.c"
#else
// FUNCTION: CARMA2_C 0x004c2c30
void C2_HOOK_FASTCALL PhysicsObjectApplyTorque(tPhysics_object* pObject, const br_vector3* pTorque) {
    br_vector3 torque;
    br_vector3 inertia;

    BrVector3Scale(&torque, pTorque, gFLOAT_0058a8b0);
    BrVector3Copy(&inertia, &pObject->I);
    pObject->omega.v[0] += torque.v[0] / inertia.v[0];
    pObject->omega.v[1] += torque.v[1] / inertia.v[1];
    pObject->omega.v[2] += torque.v[2] / inertia.v[2];
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004c2c90_ApplyWaterOmegaBrake.c"
#else
// FUNCTION: CARMA2_C 0x004c2c90
void C2_HOOK_FASTCALL ApplyWaterOmegaBrake(tPhysics_object* pObject, const br_vector3* pV) {
    br_vector3 original_omega;
    br_vector3 tv;
    br_vector3 inertia;

    original_omega = pObject->omega;
    BrVector3Scale(&tv, pV, gFLOAT_0058a8b0);
    BrVector3Copy(&inertia, &pObject->I);
    pObject->omega.v[0] -= tv.v[0] / inertia.v[0];
    pObject->omega.v[1] -= tv.v[1] / inertia.v[1];
    pObject->omega.v[2] -= tv.v[2] / inertia.v[2];
    if (original_omega.v[0] * pObject->omega.v[0] <= 0.0f) {
        pObject->omega.v[0] = 0.0f;
    }
    if (original_omega.v[1] * pObject->omega.v[1] <= 0.0f) {
        pObject->omega.v[1] = 0.0f;
    }
    if (original_omega.v[2] * pObject->omega.v[2] <= 0.0f) {
        pObject->omega.v[2] = 0.0f;
    }
}
#endif







#ifdef C2_USE_ASM
#include "asm/game/physics/004b6ce0_ProcessDrag2.c"
#else
// FUNCTION: CARMA2_C 0x004b6ce0
void C2_HOOK_FASTCALL ProcessDrag2(tPHIL_queued_header* pObject_info, tPhysics_object* pObject, float pDrag, int pObject_info_flags, tSpecial_volume* pSpecial_volume) {
    br_scalar drag;
    br_scalar s;
    double kd;
    tSpecial_volume* sp;
    br_vector3 v;

    drag = pDrag * 2e-05;
    sp = NULL;
    if (pObject_info_flags & 8) {
        sp = pSpecial_volume;
    }
    if (sp != NULL) {
        if (pObject_info->field_0x14 == 0.0f || sp->viscosity_multiplier <= 2.0) {
            drag = drag * (sp->viscosity_multiplier * pObject->water_depth_factor);
        } else {
            drag = drag * (pObject->water_depth_factor * sp->viscosity_multiplier) * 0.5;
        }
    }

    s = BrVector3Length(&pObject->v);
    kd = s * drag * 6.9 / pObject->M;
    v.v[0] = pObject->v.v[0] * kd;
    v.v[1] = pObject->v.v[1] * kd;
    v.v[2] = pObject->v.v[2] * kd;
    DRVector3Diminish(&pObject->v, &v);

    s = BrVector3Length(&pObject->omega);
    v.v[0] = pObject->omega.v[0] * (s * drag);
    v.v[1] = pObject->omega.v[1] * (s * drag);
    v.v[2] = pObject->omega.v[2] * (s * drag);
    ApplyWaterOmegaBrake(pObject, &v);

    for (pObject = pObject->child; pObject != NULL; pObject = pObject->next) {
        ProcessDrag2(pObject_info, pObject, pDrag, pObject_info_flags, pSpecial_volume);
    }
}
#endif

void C2_HOOK_FASTCALL ProcessDrag(tPHIL_queued_header* pObject_info, tPhysics_object* pObject, float pDrag) {

    ProcessDrag2(pObject_info, pObject, pDrag, pObject_info->field_0x4, pObject->last_special_volume);
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004b6fb0_LevelOutOnSurface.c"
#else
// FUNCTION: CARMA2_C 0x004b6fb0
void C2_HOOK_FASTCALL LevelOutOnSurface(tPhysics_object *pObject) {
    br_scalar v0;
    br_scalar v1;
    br_scalar v2;
    br_scalar dot;
    br_scalar p1;
    br_scalar tv;
    br_scalar px;
    br_scalar py;
    br_scalar pz;
    br_vector3 n;
    br_vector3 u;

    if (pObject->I.v[0] > pObject->I.v[1] && pObject->I.v[0] > pObject->I.v[2]) {
        v0 = pObject->actor->t.t.mat.m[0][0];
        v1 = pObject->actor->t.t.mat.m[0][1];
        v2 = pObject->actor->t.t.mat.m[0][2];
    } else if (pObject->I.v[1] > pObject->I.v[2] && pObject->I.v[1] > pObject->I.v[0]) {
        v0 = pObject->actor->t.t.mat.m[1][0];
        v1 = pObject->actor->t.t.mat.m[1][1];
        v2 = pObject->actor->t.t.mat.m[1][2];
    } else {
        v0 = pObject->actor->t.t.mat.m[2][0];
        v1 = pObject->actor->t.t.mat.m[2][1];
        v2 = pObject->actor->t.t.mat.m[2][2];
    }

    n.v[0] = -1.0f * v0;
    n.v[1] = -1.0f * v1;
    n.v[2] = -1.0f * v2;

    dot = pObject->water_normal.v[2] * n.v[2] + pObject->water_normal.v[0] * n.v[0] + pObject->water_normal.v[1] * n.v[1];

    if (dot > -0.99) {
        px = pObject->water_normal.v[1] * n.v[2] - pObject->water_normal.v[2] * n.v[1];
        py = pObject->water_normal.v[2] * n.v[0] - pObject->water_normal.v[0] * n.v[2];
        pz = pObject->water_normal.v[0] * n.v[1] - pObject->water_normal.v[1] * n.v[0];
        p1 = dot + 1.0f;
        tv = sqrtf(px * px + py * py + pz * pz);
        u.v[0] = px * (p1 / tv);
        tv = sqrtf(pz * pz + py * py + u.v[0] * u.v[0]);
        u.v[1] = py * (p1 / tv);
        tv = sqrtf(u.v[1] * u.v[1] + pz * pz + u.v[0] * u.v[0]);
        u.v[2] = pz * (p1 / tv);
        BrMatrix34TApplyV(&n, &u, &pObject->actor->t.t.mat);
        pObject->omega.v[0] += n.v[0];
        pObject->omega.v[1] += n.v[1];
        pObject->omega.v[2] += n.v[2];
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004b6e90
void C2_HOOK_FASTCALL MarkObjectAndChildrenAsPassive(tPhysics_object* pObject) {
    tPhysics_object *child;

    pObject->field_0xf0 = 2;
    for (child = pObject->child; child != NULL; child = child->next) {
        MarkObjectAndChildrenAsPassive(child);
    }
}

// GLOBAL: CARMA2_HW 0x0058a8b0
const br_scalar gFLOAT_0058a8b0 = 0.021003990758244065f;

// GLOBAL: CARMA2_HW 0x0058a8b8
const br_scalar gFLOAT_0058a8b8 = 0.0f;

// GLOBAL: CARMA2_HW 0x0058a8c0
const double gDOUBLE_0058a8c0 = 0.0;

// GLOBAL: CARMA2_HW 0x0058a8e0
const double gDOUBLE_0058a8e0 = 0.0001;

// GLOBAL: CARMA2_HW 0x0058a8e8
const float gFLOAT_0058a8e8 = 100000.0f;

// GLOBAL: CARMA2_HW 0x0058a8ec
const float gFLOAT_0058a8ec = -0.0001f;

// GLOBAL: CARMA2_HW 0x0058a8f0
const double gDOUBLE_0058a8f0 = -0.001;

// GLOBAL: CARMA2_HW 0x0058a8f8
const double gDOUBLE_0058a8f8 = 0.01;

// GLOBAL: CARMA2_HW 0x0058a900
const double gDOUBLE_0058a900 = -0.01;

#ifdef C2_USE_ASM
#include "asm/game/physics/004c3b60_FUN_004c3b60.c"
#else
// FUNCTION: CARMA2_C 0x004c3b60
undefined4 C2_HOOK_FASTCALL FUN_004c3b60(float* param_1, float* param_2, float* param_3, int param_4, undefined4 param_5, tU8* param_6, int* param_7, int param_8, undefined4 param_9, tPhysics_group_data** param_10, int param_11) {
  tU8 *pbVar1;
  tU32 *puVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  tU8 bVar7;
  tU8 uVar8;
  int bVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  float *pfVar13;
  float *pfVar14;
  float *pfVar15;
  float *pfVar16;
  int iVar17;
  tU32 uVar18;
  tU32 *puVar19;
  tU32 *puVar20;
  int iVar21;
  int iVar22;
  float *pfVar23;
  tU32 *puVar24;
  tU8 *puVar25;
  int local_8e4;
  int local_8e0;
  int local_8d8;
  int local_8d4;
  int local_8c8;
  float local_8c4;
  int local_8c0;
  tU32 local_8b8 [2];
  float local_8b0;
  int local_8ac;
  float local_8a8;
  tU32 local_8a4 [8];
  tU8 local_884 [100];
  float local_820 [99];
  float afStack_694 [101];
  float local_500 [99];
  float afStack_374 [101];
  tU32 local_1e0 [115];

  (void)param_5;
  (void)param_9;
  local_8c0 = -1;
  *param_7 = 0;
  if (param_4 == 1) {
    if (gDOUBLE_0058a8e0 < *param_1) {
      *param_3 = *param_2 / *param_1;
      return 0;
    }
    *param_3 = 0.0;
    return 0;
  }
  iVar10 = 0;
  if (0 < param_4) {
    do {
      local_884[iVar10] = (tU8)iVar10;
      iVar10 = iVar10 + 1;
    } while (iVar10 < param_4);
  }
  iVar10 = 0;
  iVar17 = (param_4 - param_8) + -1;
  local_8e4 = param_8 + 1;
  *param_7 = iVar17;
  if (0 < iVar17) {
    do {
      param_6[iVar10] = (tU8)(iVar10 + param_8 + 1);
      iVar10 = iVar10 + 1;
    } while (iVar10 < *param_7);
  }
  FUN_004c5220((float*)gPhysics_buffer1_ptr, (float*)gPhysics_buffer2_ptr, param_1, afStack_694 + 1, param_2, local_884, local_8e4, param_10, param_11);
  local_8b8[1] = 0;
  local_8b8[0] = 1;
  local_8d8 = 0;
  local_8d4 = local_8e4;
  do {
    fVar6 = gFLOAT_0058a8ec;
    if ((0x31 < local_8d8) && (local_8c8 == -1)) {
      PhysicsWarning("Solver exceeded iteration limit");
      return 0xffffffff;
    }
    puVar2 = local_1e0 + local_8d8 * 2;
    iVar10 = 1;
    *puVar2 = local_8b8[0];
    local_1e0[local_8d8 * 2 + 1] = local_8b8[1];
    local_820[0] = afStack_694[1] / *((float*)gPhysics_buffer1_ptr);
    if (1 < local_8e4) {
      pfVar16 = ((float*)gPhysics_buffer1_ptr);
      pfVar13 = ((float*)gPhysics_buffer1_ptr);
      do {
        pfVar13 = pfVar13 + 100;
        pfVar16 = pfVar16 + 0x65;
        fVar5 = gFLOAT_0058a8b8;
        if (0 < iVar10) {
          pfVar14 = local_820;
          pfVar15 = pfVar13;
          iVar22 = iVar10;
          do {
            fVar3 = *pfVar14;
            fVar4 = *pfVar15;
            pfVar15 = pfVar15 + 1;
            pfVar14 = pfVar14 + 1;
            iVar22 = iVar22 + -1;
            fVar5 = fVar3 * fVar4 + fVar5;
          } while (iVar22 != 0);
        }
        local_820[iVar10] = (afStack_694[iVar10 + 1] - fVar5) / *pfVar16;
        iVar10 = iVar10 + 1;
      } while (iVar10 < local_8e4);
    }
    iVar10 = local_8e4 + -1;
    iVar17 = 0;
    if (0 < iVar10) {
      pfVar16 = ((float*)gPhysics_buffer1_ptr) + iVar10 * 100;
      do {
        if (fabsf(((float*)gPhysics_buffer1_ptr)[iVar10 * 0x65] * gFLOAT_0058a8e8) < fabsf(*pfVar16)) break;
        iVar17 = iVar17 + 1;
        pfVar16 = pfVar16 + 1;
      } while (iVar17 < iVar10);
    }
    if (iVar17 == iVar10) {
      if (0 < local_8e4) {
        pfVar16 = afStack_374;
        iVar17 = local_8e4;
        do {
          pfVar16++;
          *pfVar16 = 0.0;
          pfVar14 = local_820;
          fVar5 = *pfVar16;
          pfVar13 = (float*)gPhysics_buffer2_ptr + (pfVar16 - (afStack_374 + 1));
          iVar22 = local_8e4;
          do {
            fVar3 = *pfVar13;
            fVar4 = *pfVar14;
            pfVar13 = pfVar13 + 100;
            pfVar14 = pfVar14 + 1;
            iVar22 = iVar22 + -1;
            fVar5 = fVar3 * fVar4 + fVar5;
          } while (iVar22 != 0);
          *pfVar16 = fVar5;
          iVar17 = iVar17 + -1;
        } while (iVar17 != 0);
      }
      local_8c8 = -1;
      if (-1 < local_8c0) {
        local_8c0 = -1;
        bVar7 = param_6[*param_7 - 1];
        if (param_2[bVar7] == gFLOAT_0058a8b8) {
          param_2[bVar7] = -10000.0;
        }
      }
      if (param_8 < local_8e4) {
        pfVar16 = afStack_374 + param_8 + 1;
        iVar17 = param_8;
        do {
          if (*pfVar16 < fVar6) {
            fVar6 = *pfVar16;
            local_8c8 = iVar17;
          }
          iVar17 = iVar17 + 1;
          pfVar16 = pfVar16 + 1;
        } while (iVar17 < local_8e4);
      }
      if (-1 < local_8c8) {
        if (gFLOAT_0058a8b8 <= afStack_374[local_8e4]) {
          iVar17 = iVar10;
          if (local_8d4 <= iVar10) {
            pfVar16 = afStack_374 + local_8e4;
            do {
              if (gFLOAT_0058a8b8 < *pfVar16) {
                iVar17 = iVar17 + -1;
                break;
              }
              iVar17 = iVar17 + -1;
              pfVar16 = pfVar16 + -1;
            } while (local_8d4 <= iVar17);
          }
          iVar17 = iVar17 + 1;
        }
        else {
          iVar17 = 0;
        }
        if (local_8c8 < iVar17) {
          param_6[*param_7] = local_884[local_8c8];
          iVar17 = (tU32)local_884[local_8c8] - param_8;
          local_884[local_8c8] = 0xff;
          iVar10 = iVar17 >> 5;
          local_8b8[iVar10] = local_8b8[iVar10] & ~(1 << ((tU8)iVar17 & 0x1f));
          *param_7 = *param_7 + 1;
        }
        else {
          local_8b0 = 0.0;
          for (iVar17 = param_8; iVar22 = param_8, local_8c8 = param_8, iVar17 < local_8e4;
              iVar17 = iVar17 + 1) {
            if (iVar17 <= iVar10) {
              pfVar16 = ((float*)gPhysics_buffer2_ptr) + iVar17 + iVar10 * 100;
              iVar22 = iVar10;
              pfVar13 = local_500 + iVar10;
              pfVar14 = ((float*)gPhysics_buffer1_ptr) + iVar10 * 0x65;
              do {
                fVar6 = gFLOAT_0058a8b8;
                if (iVar22 < iVar10) {
                  pfVar23 = local_500 + iVar10;
                  pfVar15 = ((float*)gPhysics_buffer1_ptr) + iVar22 + iVar10 * 100;
                  iVar11 = iVar10 - iVar22;
                  do {
                    fVar5 = *pfVar23;
                    fVar3 = *pfVar15;
                    pfVar15 = pfVar15 + -100;
                    pfVar23 = pfVar23 + -1;
                    iVar11 = iVar11 + -1;
                    fVar6 = fVar5 * fVar3 + fVar6;
                  } while (iVar11 != 0);
                }
                fVar5 = *pfVar16;
                iVar22 = iVar22 + -1;
                pfVar16 = pfVar16 + -100;
                *pfVar13 = (fVar5 - fVar6) / *pfVar14;
                pfVar13 = pfVar13 + -1;
                pfVar14 = pfVar14 + -0x65;
              } while (iVar17 <= iVar22);
            }
            local_820[iVar17] = local_500[iVar17];
          }
          for (; iVar22 < local_8e4; iVar22 = iVar22 + 1) {
            if ((afStack_374[iVar22 + 1] / local_820[iVar22] < gFLOAT_0058a8b8) &&
               (local_8b0 < fabsf(local_820[iVar22]))) {
              local_8b0 = fabsf(local_820[iVar22]);
              local_8c8 = iVar22;
            }
          }
          param_6[*param_7] = local_884[local_8c8];
          iVar17 = (tU32)local_884[local_8c8] - param_8;
          local_884[local_8c8] = 0xff;
          iVar10 = iVar17 >> 5;
          local_8b8[iVar10] = local_8b8[iVar10] & ~(1 << ((tU8)iVar17 & 0x1f));
          *param_7 = *param_7 + 1;
        }
        iVar10 = 0;
        local_8d4 = 0;
        if (0 < local_8e4) {
          pfVar16 = afStack_694 + 1;
          pfVar13 = afStack_694;
          do {
            pfVar13++;
            if (local_884[iVar10] != 0xff) {
              local_884[local_8d4] = local_884[iVar10];
              *pfVar16 = *pfVar13;
              local_8d4 = local_8d4 + 1;
              pfVar16 = pfVar16 + 1;
            }
            iVar10 = iVar10 + 1;
          } while (iVar10 < local_8e4);
        }
        goto LAB_004c4320;
      }
      iVar10 = param_4;
      pfVar16 = param_3;
      if (0 < param_4) {
        for (; iVar10 != 0; iVar10 = iVar10 + -1) {
          *pfVar16 = 0.0;
          pfVar16 = pfVar16 + 1;
        }
      }
      iVar10 = 0;
      if (0 < local_8e4) {
        pfVar16 = afStack_374;
        do {
          pfVar16++;
          pbVar1 = local_884 + iVar10;
          iVar10 = iVar10 + 1;
          param_3[*pbVar1] = *pfVar16;
        } while (iVar10 < local_8e4);
      }
      iVar10 = 0;
      local_8a4[6] = *puVar2;
      local_8a4[7] = local_1e0[local_8d8 * 2 + 1];
      if (0 < local_8d8) {
        puVar24 = local_1e0;
        do {
          iVar17 = 0;
          puVar20 = local_8a4 + 6;
          puVar19 = puVar24;
          do {
            if (*puVar20 != *puVar19) break;
            iVar17 = iVar17 + 1;
            puVar19 = puVar19 + 1;
            puVar20 = puVar20 + 1;
          } while (iVar17 < 2);
          if (1 < iVar17) {
            local_8ac = 1;
            goto LAB_004c43d6;
          }
          iVar10 = iVar10 + 1;
          puVar24 = puVar24 + 2;
        } while (iVar10 < local_8d8);
      }
      local_8ac = 0;
LAB_004c43d6:
      iVar10 = -1;
      iVar22 = 0;
      local_8c4 = 0.0;
      iVar17 = *param_7;
      local_8e0 = -1;
      if (0 < iVar17) {
        do {
          fVar6 = gFLOAT_0058a8b8;
          if (0 < param_4) {
            pfVar13 = param_1 + (tU32)param_6[iVar22] * 100;
            pfVar16 = param_3;
            iVar17 = param_4;
            do {
              fVar5 = *pfVar13;
              fVar3 = *pfVar16;
              pfVar13 = pfVar13 + 1;
              pfVar16 = pfVar16 + 1;
              iVar17 = iVar17 + -1;
              fVar6 = fVar5 * fVar3 + fVar6;
            } while (iVar17 != 0);
          }
          uVar18 = (tU32)param_6[iVar22];
          fVar5 = (fVar6 - param_2[uVar18]) / param_1[uVar18 * 0x65];
          iVar17 = local_8e0;
          fVar3 = local_8c4;
          if (((fVar6 - param_2[uVar18] < gDOUBLE_0058a8f0) && (fVar5 < local_8c4)) &&
             (iVar10 = iVar22, iVar17 = iVar22, fVar3 = fVar5, local_8ac != 0)) {
            iVar11 = uVar18 - param_8;
            local_8a4[4] = *puVar2;
            local_8a4[5] = local_1e0[local_8d8 * 2 + 1];
            if (-1 < iVar11) {
              local_8a4[(iVar11 >> 5) + 4] =
                   local_8a4[(iVar11 >> 5) + 4] ^ 1 << ((tU8)iVar11 & 0x1f);
            }
            iVar11 = 0;
            if (0 < local_8d8) {
              puVar24 = local_1e0;
              do {
                iVar21 = 0;
                puVar20 = local_8a4 + 4;
                puVar19 = puVar24;
                do {
                  if (*puVar20 != *puVar19) break;
                  iVar21 = iVar21 + 1;
                  puVar19 = puVar19 + 1;
                  puVar20 = puVar20 + 1;
                } while (iVar21 < 2);
                if (1 < iVar21) {
                  iVar10 = local_8e0;
                  iVar17 = local_8e0;
                  fVar3 = local_8c4;
                  if (local_8e0 == -1) {
                    iVar10 = iVar22;
                    iVar17 = iVar22;
                  }
                  break;
                }
                iVar11 = iVar11 + 1;
                puVar24 = puVar24 + 2;
              } while (iVar11 < local_8d8);
            }
          }
          local_8c4 = fVar3;
          local_8e0 = iVar17;
          iVar22 = iVar22 + 1;
          iVar17 = *param_7;
        } while (iVar22 < iVar17);
      }
      if (iVar10 < 0) {
        bVar9 = 0;
        if (0 < param_4) {
          pfVar16 = local_500;
          iVar10 = param_4;
          pfVar13 = param_1;
          do {
            ptrdiff_t idx = pfVar16 - local_500;
            *pfVar16 = 0.0;
            fVar6 = *pfVar16;
            pfVar14 = pfVar13;
            pfVar15 = param_3;
            iVar17 = param_4;
            do {
              fVar5 = *pfVar14;
              fVar3 = *pfVar15;
              pfVar14 = pfVar14 + 1;
              pfVar15 = pfVar15 + 1;
              iVar17 = iVar17 + -1;
              fVar6 = fVar5 * fVar3 + fVar6;
            } while (iVar17 != 0);
            *pfVar16 = fVar6;
            if (((param_3[idx] != gFLOAT_0058a8b8) &&
                (gDOUBLE_0058a8f8 < fabsf(*pfVar16 - param_2[idx]))) ||
               (*pfVar16 - param_2[idx] < gDOUBLE_0058a900)) {
              bVar9 = 1;
            }
            pfVar13 = pfVar13 + 100;
            pfVar16 = pfVar16 + 1;
            iVar10 = iVar10 + -1;
          } while (iVar10 != 0);
        }
        if (bVar9) {
          iVar10 = 0;
          if (0 < local_8e4) {
            do {
              iVar17 = 0;
              pfVar16 = afStack_374;
              fVar6 = -afStack_694[iVar10 + 1];
              do {
                pfVar16++;
                pbVar1 = local_884 + iVar17;
                iVar17 = iVar17 + 1;
                fVar6 = param_1[(tU32)*pbVar1 + (tU32)local_884[iVar10] * 100] * *pfVar16 + fVar6;
              } while (iVar17 < local_8e4);
              local_500[iVar10] = fVar6;
              iVar10 = iVar10 + 1;
            } while (iVar10 < local_8e4);
          }
          iVar10 = 1;
          local_820[0] = local_500[0] / *((float*)gPhysics_buffer1_ptr);
          if (1 < local_8e4) {
            pfVar16 = ((float*)gPhysics_buffer1_ptr);
            pfVar13 = ((float*)gPhysics_buffer1_ptr);
            do {
              pfVar13 = pfVar13 + 0x65;
              pfVar16 = pfVar16 + 100;
              fVar6 = gFLOAT_0058a8b8;
              if (0 < iVar10) {
                pfVar14 = local_820;
                pfVar15 = pfVar16;
                iVar22 = iVar10;
                do {
                  fVar5 = *pfVar14;
                  fVar3 = *pfVar15;
                  pfVar15 = pfVar15 + 1;
                  pfVar14 = pfVar14 + 1;
                  iVar22 = iVar22 + -1;
                  fVar6 = fVar5 * fVar3 + fVar6;
                } while (iVar22 != 0);
              }
              local_820[iVar10] = (local_500[iVar10] - fVar6) / *pfVar13;
              iVar10 = iVar10 + 1;
            } while (iVar10 < local_8e4);
          }
          if (0 < local_8e4) {
            pfVar16 = ((float*)gPhysics_buffer2_ptr);
            iVar10 = local_8e4;
            do {
              ptrdiff_t idx = pfVar16 - (float*)gPhysics_buffer2_ptr;
              pfVar13 = local_820;
              pfVar14 = pfVar16;
              iVar22 = local_8e4;
              do {
                fVar6 = *pfVar14;
                fVar5 = *pfVar13;
                pfVar14 = pfVar14 + 100;
                pfVar13 = pfVar13 + 1;
                iVar22 = iVar22 + -1;
                (afStack_374 + 1)[idx] = fVar6 * fVar5 + (afStack_374 + 1)[idx];
              } while (iVar22 != 0);
              pfVar16 = pfVar16 + 1;
              iVar10 = iVar10 + -1;
            } while (iVar10 != 0);
          }
        }
        return 0;
      }
      uVar8 = param_6[iVar10];
      iVar10 = iVar10 + 1;
      if (iVar10 < iVar17) {
        puVar25 = param_6 + iVar10;
        do {
          iVar10 = iVar10 + 1;
          puVar25[-1] = *puVar25;
          puVar25 = puVar25 + 1;
        } while (iVar10 < *param_7);
      }
      iVar10 = *param_7;
      *param_7 = iVar10 + -1;
      param_6[iVar10 - 1] = uVar8;
      bVar7 = param_6[*param_7];
      local_884[local_8e4] = bVar7;
      iVar10 = (tU32)bVar7 - param_8;
      iVar17 = iVar10 >> 5;
      iVar22 = local_8e4 + 1;
      local_8b8[iVar17] = local_8b8[iVar17] | 1 << ((tU8)iVar10 & 0x1f);
      if (gDAT_006940b8 == 0) {
        FUN_004c4f40((float*)gPhysics_buffer1_ptr, param_1, local_8e4, (float*)gPhysics_buffer2_ptr, local_884);
      }
      else {
            FUN_004c4850((float*)gPhysics_buffer1_ptr, param_1, local_8e4, iVar22, (float*)gPhysics_buffer2_ptr, local_884);
      }
      afStack_694[iVar22] = param_2[local_884[local_8e4]];
      local_8e4 = iVar22;
    }
    else {
      local_8a8 = 0.0;
      iVar17 = iVar10;
      if (param_8 < iVar10) {
        pfVar16 = ((float*)gPhysics_buffer2_ptr) + param_8 + iVar10 * 100;
        iVar22 = param_8;
        do {
          if (local_8a8 < fabsf(*pfVar16)) {
            local_8a8 = fabsf(*pfVar16);
            iVar17 = iVar22;
          }
          iVar22 = iVar22 + 1;
          pfVar16 = pfVar16 + 1;
        } while (iVar22 < iVar10);
      }
      local_8c0 = param_8;
      if (iVar17 != iVar10) {
        iVar22 = (tU32)local_884[iVar17] - param_8;
        local_8a4[0] = *puVar2;
        local_8a4[1] = local_1e0[local_8d8 * 2 + 1];
        if (-1 < iVar22) {
          local_8a4[iVar22 >> 5] = local_8a4[iVar22 >> 5] ^ 1 << ((tU8)iVar22 & 0x1f);
        }
        iVar22 = 0;
        if (0 < local_8d8) {
          puVar24 = local_1e0;
LAB_004c3e12:
          iVar11 = 0;
          puVar20 = local_8a4;
          puVar19 = puVar24;
          do {
            if (*puVar20 != *puVar19) break;
            iVar11 = iVar11 + 1;
            puVar19 = puVar19 + 1;
            puVar20 = puVar20 + 1;
          } while (iVar11 < 2);
          if (iVar11 < 2) break;
          if (param_8 < iVar10) {
            pfVar16 = ((float*)gPhysics_buffer2_ptr) + param_8 + iVar10 * 100;
            iVar22 = param_8;
            local_8e4 = iVar17;
            fVar6 = gFLOAT_0058a8b8;
            do {
              fVar5 = *pfVar16;
              iVar11 = local_8e4;
              fVar3 = fVar6;
              if (fVar6 < fabsf(fVar5)) {
                iVar17 = (tU32)local_884[iVar22] - param_8;
                local_8a4[2] = *puVar2;
                local_8a4[3] = local_1e0[local_8d8 * 2 + 1];
                if (-1 < iVar17) {
                  local_8a4[(iVar17 >> 5) + 2] =
                       local_8a4[(iVar17 >> 5) + 2] ^ 1 << ((tU8)iVar17 & 0x1f);
                }
                iVar21 = 0;
                puVar24 = local_1e0;
                do {
                  iVar12 = 0;
                  puVar20 = local_8a4 + 2;
                  puVar19 = puVar24;
                  do {
                    if (*puVar20 != *puVar19) break;
                    iVar12 = iVar12 + 1;
                    puVar19 = puVar19 + 1;
                    puVar20 = puVar20 + 1;
                  } while (iVar12 < 2);
                  iVar17 = local_8e4;
                  iVar11 = local_8e4;
                  fVar3 = fVar6;
                  if (1 < iVar12) break;
                  iVar21 = iVar21 + 1;
                  puVar24 = puVar24 + 2;
                  iVar17 = iVar22;
                  iVar11 = iVar22;
                  fVar3 = fabsf(fVar5);
                } while (iVar21 < local_8d8);
              }
              fVar6 = fVar3;
              local_8e4 = iVar11;
              iVar22 = iVar22 + 1;
              pfVar16 = pfVar16 + 1;
            } while (iVar22 < iVar10);
          }
          if (iVar17 != iVar10) goto LAB_004c3f3b;
          goto LAB_004c3f48;
        }
LAB_004c3f3b:
        local_8c0 = iVar17;
      }
LAB_004c3f48:
      param_6[*param_7] = local_884[local_8c0];
      iVar22 = (int)((tU32)local_884[local_8c0] - param_8) >> 5;
      iVar17 = *param_7;
      local_8b8[iVar22] =
           local_8b8[iVar22] & ~(1 << ((tU8)((tU32)local_884[local_8c0] - param_8) & 0x1f));
      *param_7 = iVar17 + 1;
      for (iVar17 = local_8c0; local_8d4 = iVar10, iVar17 < iVar10; iVar17 = iVar17 + 1) {
        local_884[iVar17] = local_884[iVar17 + 1];
      }
LAB_004c4320:
      FUN_004c5220((float*)gPhysics_buffer1_ptr, (float*)gPhysics_buffer2_ptr, param_1, afStack_694 + 1, param_2, local_884, local_8d4, param_10, param_11);
      local_8e4 = local_8d4;
    }
    local_8d8 = local_8d8 + 1;
  } while (1);
  iVar22 = iVar22 + 1;
  puVar24 = puVar24 + 2;
  if (local_8d8 <= iVar22) goto LAB_004c3f3b;
  goto LAB_004c3e12;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004c5830_FUN_004c5830.c"
#else
// FUNCTION: CARMA2_C 0x004c5830
undefined4 C2_HOOK_FASTCALL FUN_004c5830(br_scalar* param_1, int param_2, undefined4* param_3) {
    int i;
    int j;
    int k;
    int singular;
    br_scalar scale;
    br_scalar sum;
    br_scalar norm;
    br_scalar divisor;
    br_scalar matrix_sum;
    br_scalar orthogonal_sum;
    br_scalar tau;
    br_scalar tau2;
    br_scalar* row;
    br_scalar* pMatrix = param_1;
    br_scalar* pQ = (br_scalar*)param_3;
    int pDim = param_2;

    /* Using householder transformations, apply RQ decomposition on pMatrix:
     * - pMatrix is in-place converted into a lower-triangular matrix
     * - pQ is a orthonormal matrix */

    singular = 0;

    /* pQ starts as a identity matrix */
    for (i = 0; i < pDim; i++) {
        for (j = 0; j < pDim; j++) {
            pQ[i * pDim + j] = 0.0f;
        }
        pQ[i * pDim + i] = 1.0f;
    }

    for (i = 0; i < pDim; i++) {
        // Rotate i-th upper-diagonal row onto base vector

        row = &pMatrix[i * pDim];
        scale = 0.0f;
        for (j = i; j < pDim; j++) {
            scale = (br_scalar)MAX(scale, fabs(row[j]));
        }
        if (scale == gDOUBLE_0058a8c0) {
            singular = 1;
            continue;
        }
        // Only normalize the upper-vector that must be rotated onto the base vector
        // This is done for numerical stability reasons.
        for (j = i; j < pDim; j++) {
            row[j] /= scale;
        }
        // Calculate norm of the upper-diagonal row
        sum = gFLOAT_0058a8b8;
        for (j = i; j < pDim; j++) {
            sum += row[j] * row[j];
        }
        // Apply Householder reflection on pQ and the row+matrix
        norm = (br_scalar)(row[i] > gDOUBLE_0058a8c0 ? fabs(sqrt(sum)) : -fabs(sqrt(sum)));
        divisor = norm * (norm + row[i]);
        row[i] += norm;
        for (j = 0; j <= i; j++) {
            sum = gFLOAT_0058a8b8;
            for (k = i; k < pDim; k++) {
                sum += row[k] * pQ[k * pDim + j];
            }
            tau = sum / divisor;
            for (k = i; k < pDim; k++) {
                pQ[k * pDim + j] -= tau * row[k];
            }
        }
        for (j = i + 1; j < pDim; j++) {
            matrix_sum = gFLOAT_0058a8b8;
            for (k = i; k < pDim; k++) {
                matrix_sum += pMatrix[j * pDim + k] * row[k];
            }
            tau2 = matrix_sum / divisor;
            orthogonal_sum = gFLOAT_0058a8b8;
            for (k = i; k < pDim; k++) {
                orthogonal_sum += pQ[k * pDim + j] * pMatrix[i * pDim + k];
            }
            tau = orthogonal_sum / divisor;
            for (k = i; k < pDim; k++) {
                pMatrix[j * pDim + k] -= tau2 * row[k];
                pQ[k * pDim + j] -= tau * row[k];
            }
        }
        row[i] = -(norm * scale);
        // Zero upper-dialog values so what remains is lower-diagonal
        for (j = i + 1; j < pDim; j++) {
            row[j] = 0.0f;
        }
    }
    return singular;
}
#endif

#pragma inline_depth(0)
// FUNCTION: CARMA2_HW 0x004c5d00
void C2_HOOK_FASTCALL ClearPhysicsScratchSpace(void) {
    gPhysics_scratch_ptr = gPhysics_other_buffer;
}
#pragma inline_depth()

// FUNCTION: CARMA2_HW 0x004c61e0
void C2_HOOK_FASTCALL PhysicsWarning(const char* pMessage) {
    (void)pMessage;
}

// GLOBAL: CARMA2_HW 0x0058a7a0
const double gDOUBLE_0058a7a0 = 0.001;

// GLOBAL: CARMA2_HW 0x0058a808
const double gDOUBLE_0058a808 = -0.001;

// GLOBAL: CARMA2_HW 0x0058a810
const double gDOUBLE_0058a810 = 0.000001;

// GLOBAL: CARMA2_HW 0x0058a818
const double gDOUBLE_0058a818 = 0.002;

// GLOBAL: CARMA2_HW 0x0058a7a8
const double gDOUBLE_0058a7a8 = 0.00009;

// GLOBAL: CARMA2_HW 0x0058a7b0
const br_scalar gFLOAT_0058a7b0 = 0.012f;

// GLOBAL: CARMA2_HW 0x0058a7b4
const br_scalar gFLOAT_0058a7b4 = 0.9f;

// GLOBAL: CARMA2_HW 0x0058a7b8
const br_scalar gFLOAT_0058a7b8 = 0.0004f;

// GLOBAL: CARMA2_HW 0x0058a7c0
const double gDOUBLE_0058a7c0 = 0.999;

#ifdef C2_USE_ASM
#include "asm/game/physics/004baa00_AddDoubleTorqueToMatrix.c"
#else
// FUNCTION: CARMA2_C 0x004baa00
int C2_HOOK_FASTCALL AddDoubleTorqueToMatrix(tPhysics_object* pObject) {
    tPhysics_object* obj;
    int acc;
    int child_acc;
    float X;
    float Y;
    float Z;
    float eAng;
    float eLin;
    float len;
    float nx;
    float ny;
    float nz;
    float d1;
    float d2;
    float bx;
    float by;
    float bz;
    float cx;
    float cy;
    float cz;
    float vx;
    float vy;
    float vz;
    int i;
    int new1df;

    obj = pObject;
    acc = 1;
    if (obj != NULL) {
    for (; obj != NULL; obj = obj->next) {
        if (obj->field_0x21c != 1.0f) {
            obj->I.v[0] /= obj->field_0x21c;
            obj->I.v[1] /= obj->field_0x21c;
            obj->I.v[2] /= obj->field_0x21c;
        }
        if (obj->field_0xf0 != 0) {
            obj->field_0xf0 = 0;
            obj->disable_move_rotate = (tU8)(((tU32)obj->flags >> 5) & 1);
        }
        {
            int f = obj->flags;
            f = (f & ~0x100) | ((f >> 1) & 0x100);
            obj->flags = f;
        }
        new1df = 0;
        if (obj->disable_move_rotate == 0) {
            if (obj->field_0x1df != 0 && obj->field183_0x1d8 == obj) {
                obj->field_0x1df = 0;
            }
            X = obj->field_0x1cc.v[0] + obj->omega.v[0];
            Y = obj->field_0x1cc.v[1] + obj->omega.v[1];
            Z = obj->field_0x1cc.v[2] + obj->omega.v[2];
            eAng = (obj->I.v[0] * X * X + obj->I.v[1] * Y * Y + obj->I.v[2] * Z * Z) / obj->M;
            if (obj->collision_flag != 0 || obj->field_0x1df == 0) {
                eLin = obj->v.v[0] * obj->v.v[0] + obj->v.v[1] * obj->v.v[1] + obj->v.v[2] * obj->v.v[2];
            } else {
                eLin = 0.0f;
            }
            if (eLin < 0.001 && eAng < 0.00009) {
                len = sqrtf(obj->field_0x54.v[0] * obj->field_0x54.v[0] + obj->field_0x54.v[1] * obj->field_0x54.v[1] + obj->field_0x54.v[2] * obj->field_0x54.v[2]);
                nx = obj->field_0x54.v[0] / len;
                ny = obj->field_0x54.v[1] / len;
                nz = obj->field_0x54.v[2] / len;
                d1 = -(obj->v.v[0] * nx + obj->v.v[1] * ny + obj->v.v[2] * nz);
                d2 = -(obj->field_0x1b4.v[0] * nx + obj->field_0x1b4.v[1] * ny + obj->field_0x1b4.v[2] * nz);
                if (obj->field_0x1df == 0) {
                    if (d1 < 0.012f && (d1 - d2) > 0.9f * len) {
                        bx = obj->omega.v[1] * obj->cmpos.v[2] - obj->omega.v[2] * obj->cmpos.v[1] + obj->velocity_car_space.v[0];
                        by = obj->omega.v[2] * obj->cmpos.v[0] - obj->omega.v[0] * obj->cmpos.v[2] + obj->velocity_car_space.v[1];
                        bz = obj->omega.v[0] * obj->cmpos.v[1] - obj->omega.v[1] * obj->cmpos.v[0] + obj->velocity_car_space.v[2];
                        for (i = 0; i < 8; i++) {
                            cx = (i & 2) ? obj->bb1.min.v[0] : obj->bb1.max.v[0];
                            cy = (i & 1) ? obj->bb1.min.v[1] : obj->bb1.max.v[1];
                            cz = (i & 4) ? obj->bb1.min.v[2] : obj->bb1.max.v[2];
                            vx = obj->omega.v[1] * cz - obj->omega.v[2] * cy + bx;
                            vy = obj->omega.v[2] * cx - obj->omega.v[0] * cz + by;
                            vz = obj->omega.v[0] * cy - obj->omega.v[1] * cx + bz;
                            if (vx * vx + vy * vy + vz * vz > 0.0004f) {
                                goto copy;
                            }
                        }
                    } else {
                        goto copy;
                    }
                }
                if (obj->physics_joint2 == NULL || obj->collision_flag != 0 || obj->transform_matrix.m[1][1] > 0.999) {
                    new1df = 1;
                    BrVector3SetFloat(&obj->v, 0.0f, 0.0f, 0.0f);
                    BrVector3SetFloat(&obj->omega, 0.0f, 0.0f, 0.0f);
                    BrVector3SetFloat(&obj->rotate_omega, 0.0f, 0.0f, 0.0f);
                }
            }
        }
copy:
        obj->field_0x1df = (tU8)new1df;
        BrMatrix34Copy(&obj->transform_matrix, &obj->actor->t.t.mat);
        BrMatrix34ApplyP(&obj->pos, &obj->cmpos, &obj->transform_matrix);
        if (obj->child != NULL) {
            child_acc = AddDoubleTorqueToMatrix(obj->child);
            if (obj->field_0x1df != 0) {
                obj->field_0x1df = (tU8)((child_acc << 1) + obj->field_0x1df);
            }
        } else {
            obj->field_0x1df = (tU8)(obj->field_0x1df * 3);
        }
        acc &= ((tU32)obj->field_0x1df >> 1) & 1;
    }
    }
    return acc;
}
#endif

// FUNCTION: CARMA2_HW 0x004bae80
void C2_HOOK_FASTCALL DRMatrix33Inverse(tPhysics_object* pObject, int pFlag) {
    tPhysics_object* sibling;

    pObject->field_0x1dc = (tU8)pFlag;
    for (sibling = pObject->child; sibling != NULL; sibling = sibling->next) {
        if (sibling->physics_joint1 != NULL && sibling->physics_joint1->type != 0) {
            DRMatrix33Inverse(sibling, pFlag);
        }
    }
}

static void ResetObjectAndChildren(tPhysics_object* pObject);
int C2_HOOK_FASTCALL ClampObjectSpinTree(tPhysics_object* pObject);

// UNLABELED DATA: CARMA2_HW 0x00692dd8
int gINT_00692dd8 = 0;

// Universal-joint axis builder. FASTCALL: ecx = mA, edx = mB, stack args
// (c0, p0, c1, p1, outA, outB), ret 0x18. Computes
// outB = BrVector3Normalise(mB^T*(mA*c0) + p0), falling back to (1,0,0)
// when |v| <= 2.3841858e-07f, then outA = mB^T*(mA*c1) reflected against
// outB and against p0.
#ifdef C2_USE_ASM
#include "asm/game/physics/004bd4f0_BuildUniversalJointAxes.c"
#else
// FUNCTION: CARMA2_C 0x004bd4f0
extern void C2_HOOK_FASTCALL BuildUniversalJointAxes(br_matrix34* pMatA, br_matrix34* pMatB, br_vector3* pChild0, br_vector3* pParent0, br_vector3* pChild1, br_vector3* pParent1, br_vector3* pAxis, br_vector3* pNormal) {
    br_vector3 v;
    br_vector3 t;
    float d;

    BrMatrix34ApplyV(&v, pChild0, pMatA);
    BrMatrix34TApplyV(&t, &v, pMatB);
    pNormal->v[0] = t.v[0] + pParent0->v[0];
    pNormal->v[1] = t.v[1] + pParent0->v[1];
    pNormal->v[2] = t.v[2] + pParent0->v[2];
    d = sqrtf(pNormal->v[0] * pNormal->v[0] + pNormal->v[2] * pNormal->v[2] + pNormal->v[1] * pNormal->v[1]);
    if (d <= 2.3841858e-07f) {
        pNormal->v[0] = 1.0f;
        pNormal->v[1] = 0.0f;
        pNormal->v[2] = 0.0f;
    } else {
        d = 1.0f / d;
        pNormal->v[0] = pNormal->v[0] * d;
        pNormal->v[1] = pNormal->v[1] * d;
        pNormal->v[2] = pNormal->v[2] * d;
    }
    BrMatrix34ApplyV(&v, pChild1, pMatA);
    BrMatrix34TApplyV(pAxis, &v, pMatB);
    d = pAxis->v[1] * pNormal->v[1] + pNormal->v[2] * pAxis->v[2] + pNormal->v[0] * pAxis->v[0];
    d = d + d;
    t.v[1] = pAxis->v[1] - pNormal->v[1] * d;
    t.v[2] = pAxis->v[2] - pNormal->v[2] * d;
    pAxis->v[0] = pAxis->v[0] - d * pNormal->v[0];
    pAxis->v[1] = t.v[1];
    pAxis->v[2] = t.v[2];
    d = pParent0->v[2] * pAxis->v[2] + pParent0->v[1] * pAxis->v[1] + pAxis->v[0] * pParent0->v[0];
    d = d + d;
    pAxis->v[0] = pAxis->v[0] - d * pParent0->v[0];
    pAxis->v[1] = pAxis->v[1] - pParent0->v[1] * d;
    pAxis->v[2] = pAxis->v[2] - pParent0->v[2] * d;
}
#endif

// Joint-limit record emitter of the QuickHinge cluster. Signature:
// FASTCALL(pObject, pRecords) + stack (count, maxRecords), ret 8; the
// "0x28" passed by SetUpQuickHingeData is maxRecords (40), the record
// stride is 0x60. Walks both joints of pObject, emitting constraint
// records consumed by SetUpQuickHingeData's second phase (0x4bb22b):
//   pObject->physics_joint1 (0x188), limit types 0 (plane) and 1
//     (universal): emit record type 0xb with depth = dot1 - dot2 vs
//     limit value/thresholds; objB = pObject->field_0x230. Universal
//     limits consume two limit records and use 0x4bd4f0.
//   pObject->physics_joint2 (0x18c), limit types 0, 10 and 11:
//     type 0 (plane): objB = NULL, does not increment count (quirk);
//       type 10 (weld): only when pObject->field_0x1e0[0] != 0, sets
//       gINT_00692dd8 = 1 and rewrites/erases matching pending records
//       (type 0xe marking); type 11: record type 2 with normal
//       ±joint2->hinge_axis and interpolated ratio.
// Record layout (0x60 bytes): +0 depth/ratio, +4 objA, +8 objB,
//   +0x14/+0x20 joint->field_0x08 and joint->field_0x14 copies,
//   +0x2c vector, +0x38 normal, +0x5c type (0xb/2/0xe).
// Constants: 0.0f @0x58a768, 0.001 @0x58a7a0, 1e-6 @0x58a810,
//   0.002 @0x58a818, 1.0 @0x58a808, 2.3841858e-7f @0x58a7fc.
#ifdef C2_USE_ASM
#include "asm/game/physics/004bca10_CollectJointLimitsIntoBuffer.c"
#else
// FUNCTION: CARMA2_C 0x004bca10
extern int C2_HOOK_FASTCALL CollectJointLimitsIntoBuffer(tPhysics_object* pObject, tQuickHinge_record* pRecords, int pCount, int pMaxRecords) {
    tPhysics_joint* joint;
    tPhysics_object* base;
    tQuickHinge_record* rec;
    br_vector3 vec;
    br_vector3 vec2;
    br_vector3 cross;
    br_vector3 outA1;
    br_vector3 outA2;
    br_vector3 outB1;
    float dot;
    float dot2;
    float len;
    int i;

    joint = pObject->physics_joint1;
    if (joint != NULL) {
        base = pObject->field_0x230;
        if (base == NULL) {
            PhysicsError((tPhysicsError)0xb, "");
        }
        if (joint->count_limits > 0) {
            i = 0;
            do {
                if (pMaxRecords <= pCount) {
                    break;
                }
                rec = &pRecords[pCount];
                switch (joint->limits[i].type) {
                case eJoint_limit_plane: {
                    BrMatrix34ApplyV(&vec, &joint->limits[i].child, &pObject->actor->t.t.mat);
                    BrMatrix34TApplyV(&vec2, &vec, &base->actor->t.t.mat);
                    dot = vec2.v[0] * joint->limits[i].parent.v[0] + vec2.v[1] * joint->limits[i].parent.v[1] + vec2.v[2] * joint->limits[i].parent.v[2];
                    if (dot < 0.001) {
                        BrMatrix34ApplyV(&vec, &joint->limits[i].child, &pObject->transform_matrix);
                        BrMatrix34TApplyV(&vec2, &vec, &base->transform_matrix);
                        dot2 = vec2.v[0] * joint->limits[i].parent.v[0] + vec2.v[1] * joint->limits[i].parent.v[1] + vec2.v[2] * joint->limits[i].parent.v[2];
                        if (0.0f <= dot2 && (0.001 <= dot2 || pObject->field_0xf0 != 0)) {
                            rec->depth = dot - dot2;
                            rec->type = 0xb;
                            rec->object1 = pObject;
                            rec->object2 = base;
                            cross.v[0] = vec2.v[1] * joint->limits[i].parent.v[2] - vec2.v[2] * joint->limits[i].parent.v[1];
                            cross.v[1] = vec2.v[2] * joint->limits[i].parent.v[0] - vec2.v[0] * joint->limits[i].parent.v[2];
                            cross.v[2] = vec2.v[0] * joint->limits[i].parent.v[1] - vec2.v[1] * joint->limits[i].parent.v[0];
                            len = sqrtf(cross.v[0] * cross.v[0] + cross.v[1] * cross.v[1] + cross.v[2] * cross.v[2]);
                            if (len <= 1e-6) {
                                BrMatrix34ApplyV(&vec, &pObject->omega, &pObject->transform_matrix);
                                BrMatrix34TApplyV(&rec->field_0x38, &vec, &base->transform_matrix);
                                rec->field_0x38.v[0] = rec->field_0x38.v[0] - base->omega.v[0];
                                rec->field_0x38.v[1] = rec->field_0x38.v[1] - base->omega.v[1];
                                rec->field_0x38.v[2] = rec->field_0x38.v[2] - base->omega.v[2];
                                len = sqrtf(rec->field_0x38.v[0] * rec->field_0x38.v[0] + rec->field_0x38.v[1] * rec->field_0x38.v[1] + rec->field_0x38.v[2] * rec->field_0x38.v[2]);
                                if (len <= 2.3841858e-07f) {
                                    rec->field_0x38.v[0] = 1.0f;
                                    rec->field_0x38.v[1] = 0.0f;
                                    rec->field_0x38.v[2] = 0.0f;
                                } else {
                                    len = 1.0 / len;
                                    rec->field_0x38.v[0] = rec->field_0x38.v[0] * len;
                                    rec->field_0x38.v[1] = rec->field_0x38.v[1] * len;
                                    rec->field_0x38.v[2] = rec->field_0x38.v[2] * len;
                                }
                            } else {
                                rec->field_0x38.v[0] = cross.v[0] / len;
                                rec->field_0x38.v[1] = cross.v[1] / len;
                                rec->field_0x38.v[2] = cross.v[2] / len;
                            }
                            BrMatrix34ApplyV(&vec, &rec->field_0x38, &base->transform_matrix);
                            BrMatrix34TApplyV(&rec->field_0x2c, &vec, &pObject->transform_matrix);
                            rec->field_0x14 = joint->field_0x08;
                            rec->field_0x20 = joint->field_0x14;
                            pCount++;
                        }
                    }
                    break;
                }
                case eJoint_limit_universal: {
                    BuildUniversalJointAxes(&pObject->actor->t.t.mat, &base->actor->t.t.mat,
                                            &joint->limits[i].child, &joint->limits[i].parent,
                                            &joint->limits[i + 1].child, &joint->limits[i + 1].parent,
                                            &outA1, &outB1);
                    dot = outA1.v[0] * joint->limits[i + 1].parent.v[0] + outA1.v[1] * joint->limits[i + 1].parent.v[1] + outA1.v[2] * joint->limits[i + 1].parent.v[2];
                    if (dot < joint->limits[i].value - 1.0) {
                        BuildUniversalJointAxes(&pObject->transform_matrix, &base->transform_matrix,
                                                &joint->limits[i].child, &joint->limits[i].parent,
                                                &joint->limits[i + 1].child, &joint->limits[i + 1].parent,
                                                &outA2, &rec->field_0x38);
                        dot2 = outA2.v[0] * joint->limits[i + 1].parent.v[0] + outA2.v[1] * joint->limits[i + 1].parent.v[1] + outA2.v[2] * joint->limits[i + 1].parent.v[2];
                        if (joint->limits[i].value < dot2) {
                            cross.v[0] = outA1.v[1] * outA2.v[2] - outA1.v[2] * outA2.v[1];
                            cross.v[1] = outA1.v[2] * outA2.v[0] - outA1.v[0] * outA2.v[2];
                            cross.v[2] = outA1.v[0] * outA2.v[1] - outA1.v[1] * outA2.v[0];
                            if (rec->field_0x38.v[0] * cross.v[0] + rec->field_0x38.v[1] * cross.v[1] + rec->field_0x38.v[2] * cross.v[2] < 0.0f) {
                                rec->field_0x38.v[0] = -rec->field_0x38.v[0];
                                rec->field_0x38.v[1] = -rec->field_0x38.v[1];
                                rec->field_0x38.v[2] = -rec->field_0x38.v[2];
                            }
                            BrMatrix34ApplyV(&vec, &rec->field_0x38, &base->transform_matrix);
                            BrMatrix34TApplyV(&rec->field_0x2c, &vec, &pObject->transform_matrix);
                            rec->depth = dot - dot2;
                            rec->type = 0xb;
                            rec->object1 = pObject;
                            rec->object2 = base;
                            pCount++;
                        }
                    }
                    i++;
                    break;
                }
                default:
                    PhysicsError((tPhysicsError)8, "");
                    break;
                }
                i++;
            } while (i < joint->count_limits);
        }
    }
    joint = pObject->physics_joint2;
    if (joint == NULL || joint->count_limits < 1) {
        return pCount;
    }
    for (i = 0; i < joint->count_limits; i++) {
        switch (joint->limits[i].type) {
        case eJoint_limit_plane: {
            BrMatrix34ApplyV(&vec, &joint->limits[i].child, &pObject->actor->t.t.mat);
            dot = joint->limits[i].parent.v[0] * vec.v[0] + joint->limits[i].parent.v[1] * vec.v[1] + joint->limits[i].parent.v[2] * vec.v[2];
            if (dot < 0.001) {
                if (pCount == pMaxRecords) {
                    return pCount;
                }
                pRecords[pCount].depth = dot;
                pRecords[pCount].type = 0xb;
                pRecords[pCount].object1 = pObject;
                pRecords[pCount].object2 = NULL;
                cross.v[0] = joint->limits[i].parent.v[2] * vec.v[1] - joint->limits[i].parent.v[1] * vec.v[2];
                cross.v[1] = joint->limits[i].parent.v[0] * vec.v[2] - joint->limits[i].parent.v[2] * vec.v[0];
                cross.v[2] = joint->limits[i].parent.v[1] * vec.v[0] - joint->limits[i].parent.v[0] * vec.v[1];
                len = sqrtf(cross.v[0] * cross.v[0] + cross.v[1] * cross.v[1] + cross.v[2] * cross.v[2]);
                if (len > 1e-6) {
                    pRecords[pCount].field_0x38.v[0] = cross.v[0] / len;
                    pRecords[pCount].field_0x38.v[1] = cross.v[1] / len;
                    pRecords[pCount].field_0x38.v[2] = cross.v[2] / len;
                }
            }
            break;
        }
        case eJoint_limit_10: {
            if (pObject->field_0x1e0[0] != 0) {
                int scan;
                int count;
                int n;
                tQuickHinge_record* r;
                tQuickHinge_record* d;
                gINT_00692dd8 = 1;
                scan = 0;
                count = pCount;
                r = pRecords;
                if (pCount > 0) {
                    do {
                        if (r->object1 == pObject) {
                            if (r->object2 == NULL) {
                                if (scan < count) {
                                    n = count - scan;
                                    d = r;
                                    do {
                                        *d = *(d + 1);
                                        d++;
                                        n--;
                                    } while (n != 0);
                                }
                                count--;
                                scan--;
                                r--;
                            } else {
                                float x;
                                float y;
                                float z;
                                x = r->field_0x2c.v[0];
                                y = r->field_0x2c.v[1];
                                z = r->field_0x2c.v[2];
                                r->field_0x2c.v[0] = -r->field_0x38.v[0];
                                r->field_0x2c.v[1] = -r->field_0x38.v[1];
                                r->field_0x2c.v[2] = -r->field_0x38.v[2];
                                r->field_0x38.v[0] = -x;
                                r->field_0x38.v[1] = -y;
                                r->field_0x38.v[2] = -z;
                                vec = r->field_0x14;
                                r->field_0x14 = r->field_0x20;
                                r->field_0x20 = vec;
                                r->object1 = r->object2;
                                r->object2 = pObject;
                                r->type = 0xe;
                            }
                        } else if (r->object2 == pObject) {
                            r->type = 0xe;
                        }
                        scan++;
                        r++;
                    } while (scan < count);
                }
                pCount = count;
            }
            break;
        }
        case eJoint_limit_11: {
            float proj_cm;
            float limit_plane;
            float actor_pos;
            float obj_pos;
            BrMatrix34ApplyV(&vec, &joint->hinge_axis, &pObject->transform_matrix);
            proj_cm = pObject->field_0x17c.v[0] * vec.v[0] + pObject->field_0x17c.v[1] * vec.v[1] + pObject->field_0x17c.v[2] * vec.v[2];
            limit_plane = joint->limits[i].value + proj_cm;
            actor_pos = pObject->actor->t.t.mat.m[3][0] * vec.v[0] + pObject->actor->t.t.mat.m[3][1] * vec.v[1] + pObject->actor->t.t.mat.m[3][2] * vec.v[2];
            obj_pos = pObject->transform_matrix.m[3][0] * vec.v[0] + pObject->transform_matrix.m[3][1] * vec.v[1] + pObject->transform_matrix.m[3][2] * vec.v[2];
            if (actor_pos <= limit_plane || limit_plane - 1.0 <= obj_pos) {
                if (actor_pos < proj_cm - 0.001 && proj_cm - 0.002 < obj_pos) {
                    if (pCount == pMaxRecords) {
                        return pCount;
                    }
                    rec = &pRecords[pCount];
                    rec->depth = (proj_cm - obj_pos) / (actor_pos - obj_pos);
                    rec->field_0x0c = NULL;
                    rec->type = 2;
                    rec->object1 = pObject;
                    rec->object2 = NULL;
                    rec->field_0x2c = joint->hinge_axis;
                    BrVector3SetFloat(&rec->field_0x14, 0, 0, 0);
                    pCount++;
                }
            } else {
                if (pCount == pMaxRecords) {
                    return pCount;
                }
                rec = &pRecords[pCount];
                rec->depth = (limit_plane - obj_pos) / (actor_pos - obj_pos);
                rec->field_0x0c = NULL;
                rec->type = 2;
                rec->object1 = pObject;
                rec->object2 = NULL;
                rec->field_0x2c.v[0] = -joint->hinge_axis.v[0];
                rec->field_0x2c.v[1] = -joint->hinge_axis.v[1];
                rec->field_0x2c.v[2] = -joint->hinge_axis.v[2];
                BrVector3SetFloat(&rec->field_0x14, 0, 0, 0);
                pCount++;
            }
            break;
        }
        default:
            PhysicsError((tPhysicsError)8, "");
            break;
        }
    }
    return pCount;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004bc8e0_FUN_004bc8e0.c"
#else
// FUNCTION: CARMA2_C 0x004bc8e0
void C2_HOOK_FAKE_THISCALL FUN_004bc8e0(tPhysics_object* pObject, br_scalar pScale) {
    tPhysics_object* pCurrent;
    int* piVar1;
    int local_a0[40];
    int iVar2;
    int iVar4;
    int* piVar3;

    pObject->I.v[0] = pScale * pObject->I.v[0];
    pObject->I.v[1] = pScale * pObject->I.v[1];
    pObject->I.v[2] = pScale * pObject->I.v[2];
    pObject->field_0x21c = pScale * pObject->field_0x21c;
    if (pObject->field_0x1e4 != NULL) {
        tPhysics_object* partner = pObject->field_0x1e4->partner;
        partner->I.v[0] = pScale * partner->I.v[0];
        partner->I.v[1] = pScale * partner->I.v[1];
        partner->I.v[2] = pScale * partner->I.v[2];
        partner->field_0x21c = pScale * partner->field_0x21c;
        FUN_004b8cf0(pObject);
    }
    pCurrent = pObject;
    while (pCurrent->field_0x218 == NULL && pCurrent->parent != NULL) {
        pCurrent = pCurrent->parent;
    }
    if (pCurrent->field_0x218 != NULL) {
        tPhysics_group_data* group = (tPhysics_group_data*)pCurrent->field_0x218;
        tCollision_contact* rows[0x28];
        for (iVar4 = 0; iVar4 < group->count; iVar4++) {
            rows[iVar4] = &group->data[iVar4];
        }
        FUN_004bf490(group->field_0x18, group->count, rows, group->count);
        MatrixProcess(group->field_0x18, group->field_0x14, group->count);
    }
}
#endif

// UNLABELED: CARMA2_HW 0x004bc8e0
// Spin-damping application: ClampObjectSpin's asm calls 0x004bc8e0, which is
// FUN_004bc8e0 above (C and asm bodies of the same original function, same
// fastcall ABI: pObject in ECX, the float on the stack, ret 4). This is the
// name ClampObjectSpin's C path calls, so it forwards there unchanged:
//  - scales pObject->I and pObject->field_0x21c by pFactor;
//  - when pObject has quick-hinge data (field_0x1e4), scales the partner's
//    I / field_0x21c too and refreshes the hinge (FUN_004b8cf0);
//  - finds the nearest object up the parent chain (pObject included) that
//    owns a joint group (field_0x218) and rebuilds that group's solver
//    matrix from its constraint rows (FUN_004bf490, then MatrixProcess),
//    so the joint solve sees the new inertia.
// pFactor is dimensionless; ClampObjectSpin passes a*a (> 1) after dividing
// the spin by 2a. Only reached at extreme spin.
extern void C2_HOOK_FASTCALL ApplySpinDampingFactor(tPhysics_object* pObject, float pFactor) {
    FUN_004bc8e0(pObject, pFactor);
}

// Runs CollectJointLimitsIntoBuffer over pObject and its following siblings,
// recursing into the child chains first, and returns the accumulated record
// count.
// FUNCTION: CARMA2_HW 0x004bd6d0
extern int C2_HOOK_FASTCALL CollectJointLimitsOfTree(tPhysics_object* pObject, void* pBuf, int pCount, int pStride) {
    if (pObject != NULL) {
        do {
            pCount = CollectJointLimitsIntoBuffer(pObject, pBuf, pCount, pStride);
            if (pObject->child != NULL) {
                pCount = CollectJointLimitsOfTree(pObject->child, pBuf, pCount, pStride);
            }
            pObject = pObject->next;
        } while (pObject != NULL);
    }
    return pCount;
}

// Clamps runaway angular velocity: once omega^2 * 0.0016 exceeds 2.4649 the
// spin (also of the object linked through field_0x1e4) is scaled by 1/(2*a),
// a = 1.27388525*sqrt(omega^2*0.0016), and the damping is reported through
// ApplySpinDampingFactor plus the field_0x198 callback. Returns 1 when
// clamped, 0 when the spin was already small.
#ifdef C2_USE_ASM
#include "asm/game/physics/004bd720_ClampObjectSpin.c"
#else
// FUNCTION: CARMA2_C 0x004bd720
extern int C2_HOOK_FASTCALL ClampObjectSpin(tPhysics_object* pObject) {
    void* holder;
    tPhysics_object* partner;
    float spin2;
    float a;

    spin2 = pObject->omega.v[0] * pObject->omega.v[0]
        + pObject->omega.v[1] * pObject->omega.v[1]
        + pObject->omega.v[2] * pObject->omega.v[2];
    if (!(spin2 * 0.0016f > 2.4649f)) {
        return 0;
    }
    a = 1.27388525f * sqrtf(spin2 * 0.0016f);
    pObject->omega.v[0] /= 2.0f * a;
    pObject->omega.v[1] /= 2.0f * a;
    pObject->omega.v[2] /= 2.0f * a;
    if (pObject->field_0x1e4 != NULL) {
        partner = pObject->field_0x1e4->partner;
        partner->omega.v[0] /= 2.0f * a;
        partner->omega.v[1] /= 2.0f * a;
        partner->omega.v[2] /= 2.0f * a;
    }
    ApplySpinDampingFactor(pObject, a * a);
    /* the object's spin callback (offset 0x198, e.g. a hinged lamp post's FUN_00420310): read as the
     * pointer field it is; the port read it through an int, which cut the address on x64 */
    if (pObject->field_0x198 != NULL) {
        ((void (C2_HOOK_FASTCALL *)(tPhysics_object*))pObject->field_0x198)(pObject);
    }
    return 1;
}
#endif

// Runs ClampObjectSpin over pObject, its following siblings and the whole
// child chains, returning the number of objects clamped.
// FUNCTION: CARMA2_HW 0x004bd7f0
extern int C2_HOOK_FASTCALL ClampObjectSpinTree(tPhysics_object* pObject) {
    int count;

    count = 0;
    for (; pObject != NULL; pObject = pObject->next) {
        count += ClampObjectSpin(pObject);
        if (pObject->child != NULL) {
            count += ClampObjectSpinTree(pObject->child);
        }
    }
    return count;
}

// FUNCTION: CARMA2_HW 0x004bd830
tPhysics_object** C2_HOOK_FASTCALL AppendOverlappingObjects(tPhysics_object* pObject, tPhysics_object* pList, tPhysics_object** pObjects) {
    tPhysics_object** pLink;
    tPhysics_object** pChild_link;
    tPhysics_object* pCurrent;
    tPhysics_object* child_head;
    float x;

    pLink = pObjects;
    if (pList->parent != NULL) {
        for (pCurrent = pList; pCurrent != NULL; pCurrent = pCurrent->next) {
            if ((pCurrent == pObject && (pObject->flags & 8) == 0)
                    || BoundsOverlapTest__finteray(&pObject->field_0x10c, &pCurrent->field_0x10c)) {
                *pLink = pCurrent;
                pLink = (tPhysics_object**)&pCurrent->field_0x234;
            }
        }
    } else {
        x = pObject->field_0x10c.min.v[0] - gFLOAT_00692dd0;
        for (pCurrent = pObject->prev; pCurrent != NULL && pCurrent->transform_matrix.m[3][0] >= x; pCurrent = pCurrent->prev) {
            if (BoundsOverlapTest__finteray(&pObject->field_0x10c, &pCurrent->field_0x10c)) {
                *pLink = pCurrent;
                pLink = (tPhysics_object**)&pCurrent->field_0x234;
            }
        }
        x = pObject->field_0x10c.max.v[0] - gFLOAT_00692dd4;
        for (pCurrent = pObject->next; pCurrent != NULL && pCurrent->transform_matrix.m[3][0] <= x; pCurrent = pCurrent->next) {
            if (BoundsOverlapTest__finteray(&pObject->field_0x10c, &pCurrent->field_0x10c)) {
                *pLink = pCurrent;
                pLink = (tPhysics_object**)&pCurrent->field_0x234;
            }
        }
        if ((pObject->flags & 8) == 0) {
            *pLink = pObject;
            pLink = (tPhysics_object**)&pObject->field_0x234;
        }
    }
    *pLink = NULL;

    child_head = NULL;
    pCurrent = *pObjects;
    pChild_link = &child_head;
    while (pCurrent != NULL) {
        if (pCurrent->child != NULL) {
            pChild_link = AppendOverlappingObjects(pObject, pCurrent->child, pChild_link);
        }
        pCurrent = (tPhysics_object*)pCurrent->field_0x234;
    }
    if (child_head != NULL) {
        *pChild_link = NULL;
        *pLink = child_head;
        return pChild_link;
    }
    return pLink;
}

/* Wake the jointed root of a passive pObject that just got a contact, and tell the world callbacks who woke it.
 * pActivator is the other body in the contact (NULL for world faces). The original (0x004bd9e0) passes the
 * partner here; passing pObject itself made peds hit by a car measure the impact against their own momentum,
 * so a car hit never killed them. */
static void WakeObjectOwner(tPhysics_object* pObject, tPhysics_object* pActivator, tWorld_callbacks* pCallbacks) {
    tPhysics_object* owner;
    tPhysics_object* child;

    owner = pObject;
    while (owner->parent != NULL && owner->physics_joint1 != NULL && owner->physics_joint1->type != eJoint_none) {
        owner = owner->parent;
    }
    owner->field_0xf0 = 0;
    for (child = owner->child; child != NULL; child = child->next) {
        SetFieldF0Tree(child, 0);
    }
    if (pCallbacks != NULL && pCallbacks->activate_passive != NULL) {
        pCallbacks->activate_passive(owner, pActivator);
    }
    if ((owner->child != NULL || owner->physics_joint2 != NULL) && owner->field_0x218 == 0) {
        MoveJointedObject(owner, 0, 0.f);
    }
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004bddd0_FUN_004bddd0.c"
#else
// FUNCTION: CARMA2_C 0x004bddd0
/* Put two touching bodies into the same collision GROUP.
 *
 * DoCollisions solves contacts group by group (SetUpQuickHingeData). A group is a ring of bodies
 * linked through field183_0x1d8 (each body points to the next, the last back to the first), and
 * field_0x1dc holds the group's number (0 = not in a group yet; gINT_006940a0 hands out numbers).
 * Every body in the ring is solved together and integrated together after each solve.
 * Jointed bodies are represented by their top parent (the loops at the start walk up the
 * physics_joint1 chain). Cases:
 *   - pObject2 == NULL: pObject1 alone gets a fresh number and a ring of one;
 *   - neither in a group: both get a fresh number, ring of two;
 *   - one in a group: the other joins it (spliced into its ring);
 *   - both in different groups: pObject2's whole ring is renumbered and spliced into pObject1's.
 * DRMatrix33Inverse(child, mark) here only propagates the group number to jointed children.
 * Called from QuickHingeGen for every pair that produced contacts. That call was missing in the
 * port: the partner of a car-vs-car contact got impulses but was never integrated with the group,
 * its rotate_omega went stale, and each re-solve pumped more speed into it (cars launched). */
void C2_HOOK_FASTCALL FUN_004bddd0(tPhysics_object* pArg1, tPhysics_object* pArg2) {
    tPhysics_object* volatile pObject1 = pArg1;
    tPhysics_object* volatile pObject2 = pArg2;
    tPhysics_object* parent;
    register tPhysics_object* child;
    register tPhysics_object* group;
    char object1_mark;
    char mark;
    register int next_mark;

    parent = pObject1->parent;
    while (parent != NULL && pObject1->physics_joint1 != NULL && pObject1->physics_joint1->type != 0) {
        pObject1 = parent;
        parent = parent->parent;
    }
    parent = pObject2->parent;
    while (parent != NULL && pObject2->physics_joint1 != NULL && pObject2->physics_joint1->type != 0) {
        pObject2 = parent;
        parent = parent->parent;
    }

    if (pObject1 == pObject2) {
        return;
    }

    object1_mark = (char)pObject1->field_0x1dc;
    if (pObject2 == NULL) {
        if (object1_mark == 0) {
            next_mark = gINT_006940a0;
            pObject1->field_0x1dc = (tU8)next_mark;
            for (child = pObject1->child; child != NULL; child = child->next) {
                if (child->physics_joint1 != NULL && child->physics_joint1->type != 0) {
                    DRMatrix33Inverse(child, next_mark);
                }
            }
            pObject1->field183_0x1d8 = pObject1;
            gINT_006940a0++;
        }
        return;
    }

    if (object1_mark == 0) {
        if (pObject2->field_0x1dc == 0) {
            next_mark = gINT_006940a0;
            pObject1->field_0x1dc = (tU8)next_mark;
            for (child = pObject1->child; child != NULL; child = child->next) {
                if (child->physics_joint1 != NULL && child->physics_joint1->type != 0) {
                    DRMatrix33Inverse(child, next_mark);
                }
            }
            pObject2->field_0x1dc = (tU8)gINT_006940a0;
            for (child = pObject2->child; child != NULL; child = child->next) {
                if (child->physics_joint1 != NULL && child->physics_joint1->type != 0) {
                    DRMatrix33Inverse(child, gINT_006940a0);
                }
            }
            pObject1->field183_0x1d8 = pObject2;
            pObject2->field183_0x1d8 = pObject1;
            gINT_006940a0++;
            return;
        }

        mark = (char)pObject2->field_0x1dc;
        pObject1->field_0x1dc = (tU8)mark;
        for (child = pObject1->child; child != NULL; child = child->next) {
            if (child->physics_joint1 != NULL && child->physics_joint1->type != 0) {
                DRMatrix33Inverse(child, (int)mark);
            }
        }
        pObject1->field183_0x1d8 = pObject2->field183_0x1d8;
        pObject2->field183_0x1d8 = pObject1;
        return;
    }

    if (pObject2->field_0x1dc == 0) {
        pObject2->field_0x1dc = (tU8)object1_mark;
        for (child = pObject2->child; child != NULL; child = child->next) {
            if (child->physics_joint1 != NULL && child->physics_joint1->type != 0) {
                DRMatrix33Inverse(child, (int)object1_mark);
            }
        }
        pObject2->field183_0x1d8 = pObject1->field183_0x1d8;
        pObject1->field183_0x1d8 = pObject2;
        return;
    }

    if (object1_mark != (char)pObject2->field_0x1dc) {
        group = pObject2;
        while (group->field183_0x1d8 != pObject2) {
            group->field_0x1dc = (tU8)object1_mark;
            for (child = group->child; child != NULL; child = child->next) {
                if (child->physics_joint1 != NULL && child->physics_joint1->type != 0) {
                    DRMatrix33Inverse(child, (int)object1_mark);
                }
            }
            group = group->field183_0x1d8;
        }
        group->field_0x1dc = (tU8)object1_mark;
        for (child = group->child; child != NULL; child = child->next) {
            if (child->physics_joint1 != NULL && child->physics_joint1->type != 0) {
                DRMatrix33Inverse(child, (int)object1_mark);
            }
        }
        group->field183_0x1d8 = pObject1->field183_0x1d8;
        pObject1->field183_0x1d8 = pObject2;
    }
}
#endif

// Contact-generation glue for one object: refreshes the faces in its box,
// appends track-face contacts (0x4228b0), then walks the overlap list built by
// QuickHingeCollect, appending object-object contacts (0x425ca0) and waking the
// jointed owner of either object on new contacts. Children with an active joint
// (0x188) recurse over the subset of the list overlapping their 0x10c box.
// gReduced_object_list/gINT_006940ac (0x6940a8/0x6940ac) are only live around
// GetFacesInBox. Returns the running contact count.
#ifdef C2_USE_ASM
#include "asm/game/physics/004bd9e0_QuickHingeGen.c"
#else
// FUNCTION: CARMA2_C 0x004bd9e0
static int C2_HOOK_FASTCALL QuickHingeGen(tPhysics_object* pObject, tPhysics_object** ppPartner_list, tCollision_contact* pContacts, int pCount, tWorld_callbacks* pCallbacks, tPhysics_object* pHead) {
    tPhysics_object* partner;
    tPhysics_object* child;
    tPhysics_object* node;
    tPhysics_object** slot;
    tPhysics_object* moved;
    tPhysics_object** moved_tail;
    int added;

    gReduced_object_list = ppPartner_list;
    gINT_006940ac = (pObject->field_0x1b4.v[0] * pObject->field_0x1b4.v[0]
        + pObject->field_0x1b4.v[1] * pObject->field_0x1b4.v[1]
        + pObject->field_0x1b4.v[2] * pObject->field_0x1b4.v[2]) != 0.f;
    GetFacesInBox(pObject, pCallbacks);
    gReduced_object_list = NULL;
    gINT_006940ac = 0;
    added = FUN_004228b0(pObject, pContacts, pCount);
    if (added != 0) {
        if (pObject->field_0xf0 == 2) {
            WakeObjectOwner(pObject, NULL, pCallbacks); /* world faces: no activator (xor edx, edx) */
        }
        pCount += added;
    }
    for (partner = *ppPartner_list; partner != NULL; partner = (tPhysics_object*)partner->field_0x234) {
        if (partner == pObject) {
            continue;
        }
        if (pObject->field_0x1dc != 0 && partner->field_0x1dc == pObject->field_0x1dc && (uintptr_t)partner <= (uintptr_t)pObject) {
            continue;
        }
        if (pObject->parent == partner || partner->parent == pObject) {
            continue;
        }
        if ((partner->field_0x1a4 & pObject->field_0x1a0) != 0
            || (partner->field_0x1a0 & pObject->field_0x1a4) != 0
            || (pObject->flags & 4) != 0
            || (partner->flags & 4) != 0) {
            continue;
        }
        added = FUN_00425ca0(pObject, partner, pContacts, pCount);
        if (added != 0) {
            if (pObject->field_0xf0 == 2) {
                WakeObjectOwner(pObject, partner, pCallbacks);
            }
            if (partner->field_0xf0 == 2) {
                WakeObjectOwner(partner, pObject, pCallbacks);
            }
            if (partner->disable_move_rotate != 0) { /* byte at 0xec: a resting partner is woken first */
                FUN_004be0e0(partner, pHead);
            }
            /* put both bodies in one group, so the group they are solved in also integrates both;
             * without it the partner got impulses but kept a stale rotate_omega, and every re-solve
             * pumped more speed into it (cars launched on contact) */
            FUN_004bddd0(pObject, partner);
            pCount += added;
        }
    }
    for (child = pObject->child; child != NULL; child = child->next) {
        if (child->physics_joint1 == NULL || child->physics_joint1->type == eJoint_none) {
            continue;
        }
        moved = NULL;
        moved_tail = &moved;
        slot = ppPartner_list;
        for (node = *slot; node != NULL; node = *slot) {
            if (node == child || BoundsOverlapTest__finteray(&child->field_0x10c, &node->field_0x10c)) {
                *slot = (tPhysics_object*)node->field_0x234;
                *moved_tail = node;
                moved_tail = (tPhysics_object**)&node->field_0x234;
            } else {
                slot = (tPhysics_object**)&node->field_0x234;
            }
        }
        *moved_tail = NULL;
        *slot = moved;
        pCount = QuickHingeGen(child, slot, pContacts, pCount, pCallbacks, pHead);
    }
    return pCount;
}
#endif

static void ResetObjectAndChildren(tPhysics_object* pObject);

#ifdef C2_USE_ASM
#include "asm/game/physics/004baec0_SetUpQuickHingeData.c"
#else
// FUNCTION: CARMA2_C 0x004baec0
int C2_HOOK_FASTCALL SetUpQuickHingeData(tPhysics_object** pObject_list, tPhysics_object* pObject, void* pBuffer1, void* pBuffer2, int pArg, tWorld_callbacks* pWorld_callbacks) {
    tCollision_contact* contacts;
    tPhysics_object* overlap_head;
    tPhysics_object* list_head;
    tPhysics_object* obj;
    tPhysics_object* next_obj;
    tPhysics_object* child;
    tPhysics_object* top;
    tPhysics_object* orig;
    tCollision_contact* rows[100];
    tCollision_contact** rows_c;
    tPhysics_group_data* groups[100];
    float solve_a[100];
    float solve_b[100];
    float* a_c;
    float* b_c;
    tU8 solve_flags[100];
    tU8 solve_other[4];
    tPhysics_group_data* group;
    tCollision_contact* group_rows[40];
    float group_b[100];
    float group_a[100];
    tPhysics_joint* joint;
    tCollision_contact* rec;
    tCollision_contact* p;
    tPhysics_object* o1;
    tPhysics_object* o2;
    br_vector3 tmp;
    br_vector3 tmp2;
    br_vector3 torque;
    br_vector3 cross;
    float thr;
    float lam;
    float value;
    float max_value;
    float step;
    int count;
    int old_count;
    int ring_length;
    int total;
    int contact_count;
    int joint_rows;
    int group_count;
    int nrows;
    int i;
    int k;
    int idx;
    int n;
    int any;
    int solve_result;
    int changed;
    int sum_children;
    int sum_all;
    int flags_acc;
    float dx;
    float dy;
    float dz;

    contacts = (tCollision_contact*)pBuffer1;
    count = 0;
    obj = pObject;
    do {
        next_obj = obj->field183_0x1d8;
        old_count = count;
        list_head = *pObject_list;
        AppendOverlappingObjects(obj, list_head, &overlap_head);
        count = QuickHingeGen(obj, &overlap_head, pBuffer1, count, pWorld_callbacks, list_head);
        if (gNet_mode == 2 && obj->field_0xf0 == 1 && count > old_count) {
            dx = obj->transform_matrix.m[3][0] - ((float*)&obj->field_0xbc[0x24])[0];
            dy = obj->transform_matrix.m[3][1] - ((float*)&obj->field_0xbc[0x24])[1];
            dz = obj->transform_matrix.m[3][2] - ((float*)&obj->field_0xbc[0x24])[2];
            if (sqrtf(obj->v.v[2] * obj->v.v[2] + obj->v.v[1] * obj->v.v[1] + obj->v.v[0] * obj->v.v[0]) - gDOUBLE_0058a7d0
                    < sqrtf(dz * dz + dy * dy + dx * dx) * gFLOAT_0058a7c8) {
                obj->flags |= 0x1000;
                obj->field_0xf0 = 0;
                obj = pObject;
                do {
                    if (obj->disable_move_rotate == 0) {
                        if (obj->field_0xf0 == 1) {
                            BrMatrix34Copy(&obj->actor->t.t.mat, (const br_matrix34*)&obj->field_0xbc);
                        } else {
                            BrMatrix34LPNormalise(&obj->actor->t.t.mat, &obj->transform_matrix);
                        }
                        for (child = obj->child; child != NULL; child = child->next) {
                            ResetObjectAndChildren(child);
                        }
                        FUN_004b8ee0(obj CARPOCALYPSE2_THISCALL_EDX, 0.04f);
                        MergeBoundsIntoParent(obj, NULL);
                        if (obj->field_0x194 != 0) {
                            ((int (C2_HOOK_FASTCALL *)(tPhysics_object*))(uintptr_t)obj->field_0x194)(obj);
                        }
                    }
                    obj = obj->field183_0x1d8;
                } while (obj != pObject);
                return -1;
            }
        }
        obj = next_obj;
    } while (next_obj != pObject);

    gINT_00692dd8 = 0;
    ring_length = 0;
    obj = pObject;
    do {
        ring_length++;
        if (ring_length > 100) {
            PhysicsError((tPhysicsError)10, "Corrupt group");
        }
        obj = obj->field183_0x1d8;
    } while (obj != pObject);

    obj = pObject;
    do {
        if ((obj->flags & 0x10) == 0) {
            old_count = count;
            count = CollectJointLimitsIntoBuffer(obj, pBuffer1, count, 0x28);
            child = obj->child;
            if (child != NULL) {
                for (; child != NULL; child = child->next) {
                    count = CollectJointLimitsIntoBuffer(child, pBuffer1, count, 0x28);
                    if (child->child != NULL) {
                        count = CollectJointLimitsOfTree(child->child, pBuffer1, count, 0x28);
                    }
                }
            }
            if (old_count != count && obj->field_0xf0 == 2) {
                top = obj;
                while (top->parent != NULL && top->physics_joint1 != NULL && top->physics_joint1->type != 0) {
                    top = top->parent;
                }
                top->field_0xf0 = 0;
                for (child = top->child; child != NULL; child = child->next) {
                    SetFieldF0Tree(child, 0);
                }
                if (pWorld_callbacks != NULL && pWorld_callbacks->activate_passive != NULL) {
                    pWorld_callbacks->activate_passive(top, NULL);
                }
                if ((top->child != NULL || top->physics_joint2 != NULL) && top->field_0x218 == 0) {
                    MoveJointedObject(top CARPOCALYPSE2_THISCALL_EDX, 0.0f);

                }
            }
        }
        obj = obj->field183_0x1d8;
    } while (obj != pObject);

    if (count == 0) {
        return 0;
    }
    if (count > 0) {
        for (i = 0; i < count; i++) {
            rec = &contacts[i];
            orig = rec->object1;
            while ((rec->object1->flags & 0x400) != 0) {
                rec->object1 = rec->object1->parent;
            }
            if (orig != rec->object1) {
                rec->r1.v[0] = orig->cmpos.v[0] + rec->r1.v[0];
                rec->r1.v[1] = orig->cmpos.v[1] + rec->r1.v[1];
                rec->r1.v[2] = orig->cmpos.v[2] + rec->r1.v[2];
                BrMatrix34ApplyP(&tmp, &rec->r1, &orig->transform_matrix);
                DrMatrix34ApplyLPInverse(&rec->r1, &tmp, &rec->object1->transform_matrix);
                rec->r1.v[0] = rec->r1.v[0] - rec->object1->cmpos.v[0];
                rec->r1.v[1] = rec->r1.v[1] - rec->object1->cmpos.v[1];
                rec->r1.v[2] = rec->r1.v[2] - rec->object1->cmpos.v[2];
                BrMatrix34ApplyV(&tmp, &rec->normal, &orig->transform_matrix);
                BrMatrix34TApplyV(&rec->normal, &tmp, &rec->object1->transform_matrix);
            }
            orig = rec->object2;
            if (orig != NULL) {
                while ((rec->object2->flags & 0x400) != 0) {
                    rec->object2 = rec->object2->parent;
                }
                if (orig != rec->object1) {
                    rec->r2.v[0] = orig->cmpos.v[0] + rec->r2.v[0];
                    rec->r2.v[1] = orig->cmpos.v[1] + rec->r2.v[1];
                    rec->r2.v[2] = orig->cmpos.v[2] + rec->r2.v[2];
                    BrMatrix34ApplyP(&tmp, &rec->r2, &orig->transform_matrix);
                    DrMatrix34ApplyLPInverse(&rec->r2, &tmp, &rec->object2->transform_matrix);
                    rec->r2.v[0] = rec->r2.v[0] - rec->object2->cmpos.v[0];
                    rec->r2.v[1] = rec->r2.v[1] - rec->object2->cmpos.v[1];
                    rec->r2.v[2] = rec->r2.v[2] - rec->object2->cmpos.v[2];
                    BrMatrix34ApplyV(&tmp, &rec->field_0x38, &orig->transform_matrix);
                    BrMatrix34TApplyV(&rec->field_0x38, &tmp, &rec->object2->transform_matrix);
                }
            }
        }
    }

    contact_count = count;
    total = CopyPhysicsJointData((tPhysics_joint_data*)pBuffer1, count, (const tPhysics_joint_data*)pBuffer2, pArg);
    joint_rows = 0;
    group_count = 0;
    obj = pObject;
    do {
        group = (tPhysics_group_data*)(uintptr_t)obj->field_0x218;
        if (group != NULL) {
            groups[group_count] = group;
            group_count++;
            p = group->data;
            for (k = 0; k < group->count; k++) {
                rows[joint_rows] = p;
                joint_rows++;
                p++;
            }
        }
        obj = obj->field183_0x1d8;
    } while (obj != pObject);
    if (total > 0) {
        for (i = 0; i < total; i++) {
            rows[joint_rows + i] = &contacts[i];
        }
    }
    if (joint_rows + total > 100) {
        total = 100 - joint_rows;
    }
    if (contact_count > total) {
        contact_count = total;
    }
    nrows = joint_rows + total;
    a_c = solve_a + joint_rows;
    b_c = solve_b + joint_rows;
    rows_c = rows + joint_rows;
    FUN_004bf490((float*)gPhysics_buffer3_ptr, 100, rows, nrows);

    obj = pObject;
    do {
        obj->omega.v[0] = obj->rotate_omega.v[0];
        obj->omega.v[1] = obj->rotate_omega.v[1];
        obj->omega.v[2] = obj->rotate_omega.v[2];
        for (child = obj->child; child != NULL; child = child->next) {
            child->omega.v[0] = child->rotate_omega.v[0];
            child->omega.v[1] = child->rotate_omega.v[1];
            child->omega.v[2] = child->rotate_omega.v[2];
            if (child->child != NULL) {
                ResetOmegaTree(child->child);
            }
        }
        obj = obj->field183_0x1d8;
    } while (obj != pObject);

    any = 0;
    solve_result = 0;
    if (gINT_0065d014 != 0) {
        solve_result = FUN_004c0430(b_c, rows_c, total, contact_count);
    } else {
        if (contact_count < total) {
            for (i = contact_count; i < total; i++) {
                b_c[i] = 0.0f;
            }
        }
        if (contact_count > 0) {
            for (i = 0; i < contact_count; i++) {
                rec = rows_c[i];
                o1 = rec->object1;
                if (rec->type == 0xb) {
                    value = -(o1->omega.v[2] * rec->normal.v[2] + rec->normal.v[1] * o1->omega.v[1] + rec->normal.v[0] * o1->omega.v[0]);
                    b_c[i] = value;
                    o2 = rec->object2;
                    if (o2 != NULL) {
                        b_c[i] = o2->omega.v[0] * rec->field_0x38.v[0] + rec->field_0x38.v[1] * o2->omega.v[1] + rec->field_0x38.v[2] * o2->omega.v[2] + b_c[i];
                    }
                    if (b_c[i] < gDOUBLE_0058a7a0) {
                        b_c[i] = 0.001f;
                    } else {
                        any = 1;
                    }
                } else {
                    cross.v[0] = o1->omega.v[1] * rec->r1.v[2] - rec->r1.v[1] * o1->omega.v[2];
                    cross.v[1] = o1->omega.v[2] * rec->r1.v[0] - rec->r1.v[2] * o1->omega.v[0];
                    cross.v[2] = o1->omega.v[0] * rec->r1.v[1] - rec->r1.v[0] * o1->omega.v[1];
                    cross.v[0] = o1->velocity_car_space.v[0] + cross.v[0];
                    cross.v[1] = o1->velocity_car_space.v[1] + cross.v[1];
                    cross.v[2] = o1->velocity_car_space.v[2] + cross.v[2];
                    b_c[i] = -(rec->normal.v[0] * cross.v[0] + rec->normal.v[2] * cross.v[2] + rec->normal.v[1] * cross.v[1]);
                    o2 = rec->object2;
                    if (o2 != NULL) {
                        cross.v[0] = o2->omega.v[1] * rec->r2.v[2] - rec->r2.v[1] * o2->omega.v[2];
                        cross.v[1] = o2->omega.v[2] * rec->r2.v[0] - rec->r2.v[2] * o2->omega.v[0];
                        cross.v[2] = o2->omega.v[0] * rec->r2.v[1] - rec->r2.v[0] * o2->omega.v[1];
                        cross.v[0] = o2->velocity_car_space.v[0] + cross.v[0];
                        cross.v[1] = o2->velocity_car_space.v[1] + cross.v[1];
                        cross.v[2] = o2->velocity_car_space.v[2] + cross.v[2];
                        b_c[i] = rec->field_0x38.v[2] * cross.v[2] + rec->field_0x38.v[1] * cross.v[1] + rec->field_0x38.v[0] * cross.v[0] + b_c[i];
                    }
                    if (b_c[i] < gFLOAT_0058a768) {
                        b_c[i] = 0.0f;
                    } else if (b_c[i] > gDOUBLE_0058a798) {
                        any = 1;
                    }
                    b_c[i] = gDOUBLE_0058a798 - b_c[i] * gDOUBLE_0058a7d8;
                }
            }
        }
        if (any) {
            solve_result = 0;
        } else {
            if (contact_count > 0) {
                for (i = 0; i < contact_count; i++) {
                    rec = rows_c[i];
                    if (rec->type == 0xb) {
                        b_c[i] = (gDOUBLE_0058a7a0 - rec->impulse) * gDOUBLE_0058a7e0;
                    } else {
                        o1 = rec->object1;
                        o2 = rec->object2;
                        if (o2 != NULL) {
                            tmp.v[0] = o1->cmpos.v[0] + rec->r1.v[0];
                            tmp.v[1] = o1->cmpos.v[1] + rec->r1.v[1];
                            tmp.v[2] = o1->cmpos.v[2] + rec->r1.v[2];
                            BrMatrix34ApplyP(&cross, &tmp, &o1->transform_matrix);
                            DrMatrix34ApplyLPInverse(&tmp2, &cross, &o2->transform_matrix);
                            BrMatrix34ApplyP(&cross, &tmp, &o1->actor->t.t.mat);
                            DrMatrix34ApplyLPInverse(&torque, &cross, &o2->actor->t.t.mat);
                            tmp2.v[0] = torque.v[0] - tmp2.v[0];
                            tmp2.v[1] = torque.v[1] - tmp2.v[1];
                            tmp2.v[2] = torque.v[2] - tmp2.v[2];
                            if (rec->type == 5) {
                                BrMatrix34ApplyV(&cross, &rec->field_0x38, &o2->transform_matrix);
                                BrMatrix34TApplyV(&torque, &cross, &o2->actor->t.t.mat);
                                b_c[i] = -((torque.v[0] * tmp2.v[0] + torque.v[1] * tmp2.v[1] + torque.v[2] * tmp2.v[2]) * gFLOAT_0058a7c8);
                            } else {
                                b_c[i] = -((rec->field_0x38.v[0] * tmp2.v[0] + rec->field_0x38.v[1] * tmp2.v[1] + rec->field_0x38.v[2] * tmp2.v[2]) * gFLOAT_0058a7c8);
                            }
                        } else {
                            tmp.v[0] = o1->cmpos.v[0] + rec->r1.v[0];
                            tmp.v[1] = o1->cmpos.v[1] + rec->r1.v[1];
                            tmp.v[2] = o1->cmpos.v[2] + rec->r1.v[2];
                            BrMatrix34ApplyP(&cross, &tmp, &o1->actor->t.t.mat);
                            DrMatrix34ApplyLPInverse(&tmp2, &cross, &o1->transform_matrix);
                            tmp2.v[0] = tmp2.v[0] - tmp.v[0];
                            tmp2.v[1] = tmp2.v[1] - tmp.v[1];
                            tmp2.v[2] = tmp2.v[2] - tmp.v[2];
                            b_c[i] = gDOUBLE_0058a798 - (rec->normal.v[0] * tmp2.v[0] + rec->normal.v[2] * tmp2.v[2] + rec->normal.v[1] * tmp2.v[1]) * gFLOAT_0058a7c8;
                        }
                    }
                    if (b_c[i] < gDOUBLE_0058a798) {
                        b_c[i] = 0.01f;
                    } else {
                        any = 1;
                    }
                }
            }
            if (!any && contact_count > 0) {
                for (i = 0; i < contact_count; i++) {
                    if (rows_c[i]->type != 0xb) {
                        b_c[i] = 0.05f;
                    }
                }
            }
            solve_result = 1;
        }
    }

    FUN_004b77b0(solve_b, (tPhysics_joint_data**)rows, joint_rows);
    if (FUN_004c3b60((float*)gPhysics_buffer3_ptr, solve_b, solve_a, nrows, 100, solve_flags, (int*)solve_other, joint_rows, contact_count, groups, group_count) != 0) {
        gINT_006940a4++;
    }

    if (gINT_00692dd8 != 0) {
        changed = 0;
        obj = pObject;
        do {
            joint = obj->physics_joint2;
            if (joint != NULL && obj->field_0x1e0[0] != 0) {
                n = joint->count_limits;
                idx = 0;
                if (n > 0) {
                    do {
                        if (joint->limits[idx].type == 10) {
                            break;
                        }
                        idx++;
                    } while (idx < n);
                }
                if (idx != n) {
                    thr = joint->limits[idx].value;
                    BrVector3SetFloat(&torque, 0.0f, 0.0f, 0.0f);
                    if (total > 0) {
                        for (i = 0; i < total; i++) {
                            rec = &contacts[i];
                            lam = a_c[i];
                            if (rec->object1 == obj) {
                                dx = rec->r1.v[0] - joint->field_0x08.v[0];
                                dy = rec->r1.v[1] - joint->field_0x08.v[1];
                                dz = rec->r1.v[2] - joint->field_0x08.v[2];
                                cross.v[0] = lam * (rec->normal.v[2] * dy - rec->normal.v[1] * dz);
                                cross.v[1] = lam * (rec->normal.v[0] * dz - rec->normal.v[2] * dx);
                                cross.v[2] = lam * (rec->normal.v[1] * dx - rec->normal.v[0] * dy);
                                torque.v[1] = cross.v[1] + torque.v[1];
                                torque.v[0] = cross.v[0] + torque.v[0];
                                torque.v[2] = cross.v[2] + torque.v[2];
                            } else if (rec->object2 == obj) {
                                dx = rec->r2.v[0] - joint->field_0x08.v[0];
                                dy = rec->r2.v[1] - joint->field_0x08.v[1];
                                dz = rec->r2.v[2] - joint->field_0x08.v[2];
                                step = -lam;
                                cross.v[0] = (rec->field_0x38.v[2] * dy - rec->field_0x38.v[1] * dz) * step;
                                cross.v[1] = (rec->field_0x38.v[0] * dz - rec->field_0x38.v[2] * dx) * step;
                                cross.v[2] = (rec->field_0x38.v[1] * dx - rec->field_0x38.v[0] * dy) * step;
                                torque.v[1] = cross.v[1] + torque.v[1];
                                torque.v[0] = cross.v[0] + torque.v[0];
                                torque.v[2] = cross.v[2] + torque.v[2];
                            }
                        }
                    }
                    if (torque.v[2] * torque.v[2] + torque.v[1] * torque.v[1] + torque.v[0] * torque.v[0] <= thr) {
                        obj->disable_move_rotate = 1;
                    } else {
                        changed = 1;
                        obj->field_0x1e0[0] = 0;
                        if (total > 0) {
                            for (i = 0; i < total; i++) {
                                if (contacts[i].object1 == obj || contacts[i].object2 == obj) {
                                    contacts[i].type = 5;
                                }
                            }
                        }
                    }
                }
            }
            obj = obj->field183_0x1d8;
        } while (obj != pObject);
        if (changed) {
            FUN_004bf490((float*)gPhysics_buffer3_ptr, 100, rows, nrows);
            FUN_004c3b60((float*)gPhysics_buffer3_ptr, solve_b, solve_a, nrows, 100, solve_flags, (int*)solve_other, joint_rows, contact_count, groups, group_count);
        }
    }

    max_value = gFLOAT_0058a768;
    for (i = 0; i < contact_count; i++) {
        if (max_value < a_c[i]) {
            max_value = a_c[i];
        }
    }
    for (i = 0; i < joint_rows; i++) {
        if (gFLOAT_0058a7e8 < solve_a[i]) {
            i++;
        }
    }
    for (i = 0; i < total; i++) {
        if (a_c[i] == gFLOAT_0058a768) {
            contacts[i].type = 9;
        }
    }
    gINT_00692dc8 = 0;
    if (pWorld_callbacks->process_forces != NULL) {
        pWorld_callbacks->process_forces(pBuffer1, a_c, total);
    }
    if (gINT_00692dc8 == 0) {
        if (pWorld_callbacks->process_joint_forces != NULL) {
            pWorld_callbacks->process_joint_forces(rows, solve_a, joint_rows);
        }
        if (gINT_00692dc8 == 0) {
            for (i = 0; i < joint_rows; i++) {
                FUN_004b7960((tPhysics_joint_data*)rows[i], solve_a[i]);
            }
        }
    }
    for (i = 0; i < total; i++) {
        rec = &contacts[i];
        value = a_c[i];
        if (value != gFLOAT_0058a768 && rec->type != 9) {
            o2 = rec->object2;
            o1 = rec->object1;
            FUN_004b7960((tPhysics_joint_data*)rec, value);
            if (rec->type != 0xb) {
                if (o2 != NULL) {
                    if ((o1->collision_flag & 2) != 0 && (o2->collision_flag & 2) != 0) {
                        continue;
                    }
                } else if ((o1->collision_flag & 1) != 0) {
                    continue;
                }
                if (gINT_00692ddc < 0x32) {
                    gCollision_contacts[gINT_00692ddc] = *rec;
                    gCollision_contacts[gINT_00692ddc].impulse = a_c[i];
                    gINT_00692ddc++;
                }
            }
        }
    }
    if (solve_result != 0 && gINT_00692dc8 == 0) {
        FUN_004bc190(rows, solve_a, joint_rows, pWorld_callbacks);
    }

    ring_length = 0;
    obj = pObject;

    do {
        ring_length++;
        if (ring_length > 100) {
            PhysicsError((tPhysicsError)10, "Corrupt group");
        }
        obj = obj->field183_0x1d8;
    } while (obj != pObject);

    sum_all = 0;
    obj = pObject;
    do {
        sum_all += ClampObjectSpin(obj);
        child = obj->child;
        if (child != NULL) {
            sum_children = 0;
            for (; child != NULL; child = child->next) {
                sum_children += ClampObjectSpin(child);
                if (child->child != NULL) {
                    sum_children += ClampObjectSpinTree(child->child);
                }
            }
            sum_all += sum_children;
        }
        obj = obj->field183_0x1d8;
    } while (obj != pObject);

    if (sum_all != 0) {
        obj = pObject;
        do {
            group = (tPhysics_group_data*)(uintptr_t)obj->field_0x218;
            if (group != NULL) {
                p = group->data;
                for (k = 0; k < group->count; k++) {
                    group_rows[k] = p;
                    p++;
                }
                FUN_004b77b0(group_b, (tPhysics_joint_data**)group_rows, group->count);
                RqBackSub(group->field_0x18, group->field_0x14, group_b, group_a, group->count);
                for (k = 0; k < group->count; k++) {
                    FUN_004b7960((tPhysics_joint_data*)group_rows[k], group_a[k]);
                }
            }
            obj = obj->field183_0x1d8;
        } while (obj != pObject);
    }

    flags_acc = 0;
    obj = pObject;
    do {
        if (obj->disable_move_rotate == 0) {
            if (obj->field_0xf0 == 1) {
                BrMatrix34Copy(&obj->actor->t.t.mat, (const br_matrix34*)&obj->field_0xbc);
            } else {
                BrMatrix34LPNormalise(&obj->actor->t.t.mat, &obj->transform_matrix);
            }
            for (child = obj->child; child != NULL; child = child->next) {
                ResetObjectAndChildren(child);
            }
            FUN_004b8ee0(obj CARPOCALYPSE2_THISCALL_EDX, 0.04f);
            MergeBoundsIntoParent(obj, NULL);
            if (obj->field_0x194 != 0) {
                flags_acc |= ((int (C2_HOOK_FASTCALL *)(tPhysics_object*))(uintptr_t)obj->field_0x194)(obj);
            }
        }
        obj = obj->field183_0x1d8;
    } while (obj != pObject);
    if ((flags_acc | sum_all) != 0) {
        return -total;
    }
    return total;
}
#endif

// FUNCTION: CARMA2_HW 0x004bd9b0
void C2_HOOK_FASTCALL SetFieldF0Tree(tPhysics_object* pObject, int pValue) {
    tPhysics_object* child;

    pObject->field_0xf0 = pValue;
    for (child = pObject->child; child != NULL; child = child->next) {
        SetFieldF0Tree(child, pValue);
    }
}

// FUNCTION: CARMA2_HW 0x004c03f0
void C2_HOOK_FASTCALL ResetOmegaTree(tPhysics_object* pObject) {
    tPhysics_object* obj;

    obj = pObject;
    while (pObject != NULL) {
        pObject->omega.v[0] = pObject->rotate_omega.v[0];
        pObject->omega.v[1] = pObject->rotate_omega.v[1];
        pObject->omega.v[2] = pObject->rotate_omega.v[2];
        if (obj->child != NULL) {
            ResetOmegaTree(obj->child);
        }
        pObject = pObject->next;
        obj = pObject;
    }
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004c0430_FUN_004c0430.c"
#else
// FUNCTION: CARMA2_C 0x004c0430
int C2_HOOK_FASTCALL FUN_004c0430(float* pFactors, void* pContact_list, int pCapacity, int pCount) {
    tCollision_contact** contacts;
    tCollision_contact* contact;
    tPhysics_object* object1;
    tPhysics_object* object2;
    br_vector3 velocity;
    br_vector3 point;
    br_vector3 world_point;
    br_vector3 local_point1;
    br_vector3 local_point2;
    br_vector3 separation;
    br_vector3 transformed_normal;
    br_vector3 normal_world;
    float value;
    float scale;
    float alternate_value;
    int has_bad_contact;
    int has_other_contact;
    int i;

    contacts = (tCollision_contact**)pContact_list;
    has_bad_contact = 0;
    if (pCount < pCapacity) {
        for (i = pCount; i < pCapacity; i++) {
            pFactors[i] = 0.0f;
        }
    }
    for (i = 0; i < pCount; i++) {
        contact = contacts[i];
        object1 = contact->object1;
        object2 = contact->object2;
        if (contact->type == 0xb) {
            value = -(object1->omega.v[2] * contact->normal.v[2]
                + contact->normal.v[1] * object1->omega.v[1]
                + contact->normal.v[0] * object1->omega.v[0]);
            if (object2 != NULL) {
                value += object2->omega.v[1] * contact->field_0x38.v[1]
                    + contact->field_0x38.v[0] * object2->omega.v[0]
                    + contact->field_0x38.v[2] * object2->omega.v[2];
            }
            pFactors[i] = value;
            if (gDOUBLE_0058a7a0 <= value) {
                has_bad_contact = 1;
            } else {
                pFactors[i] = 0.001f;
            }
        } else {
            velocity.v[2] = object1->velocity_car_space.v[2]
                + object1->omega.v[0] * contact->r1.v[1] - contact->r1.v[0] * object1->omega.v[1];
            velocity.v[1] = object1->velocity_car_space.v[1]
                + object1->omega.v[2] * contact->r1.v[0] - contact->r1.v[2] * object1->omega.v[0];
            velocity.v[0] = object1->velocity_car_space.v[0]
                + object1->omega.v[1] * contact->r1.v[2] - contact->r1.v[1] * object1->omega.v[2];
            value = -(contact->normal.v[2] * velocity.v[2] + contact->normal.v[1] * velocity.v[1]
                + contact->normal.v[0] * velocity.v[0]);
            if (object2 != NULL) {
                velocity.v[1] = object2->velocity_car_space.v[1]
                    + object2->omega.v[2] * contact->r2.v[0] - contact->r2.v[2] * object2->omega.v[0];
                velocity.v[0] = object2->velocity_car_space.v[0]
                    + object2->omega.v[1] * contact->r2.v[2] - contact->r2.v[1] * object2->omega.v[2];
                velocity.v[2] = object2->velocity_car_space.v[2]
                    + object2->omega.v[0] * contact->r2.v[1] - contact->r2.v[0] * object2->omega.v[1];
                value += contact->field_0x38.v[1] * velocity.v[1]
                    + contact->field_0x38.v[0] * velocity.v[0]
                    + contact->field_0x38.v[2] * velocity.v[2];
            }
            if (gDOUBLE_0058a798 < value) {
                has_bad_contact = 1;
            }
            if (gDOUBLE_0058a830 < value) {
                scale = (float)gDOUBLE_0058a830 - (contact->impulse - gFLOAT_0058a800);
                if (gFLOAT_0058a800 < scale) {
                    scale = gFLOAT_0058a800;
                }
                if (scale < (float)gDOUBLE_0058a830) {
                    scale = gFLOAT_0058a804;
                }
                value = scale * (value - (float)gDOUBLE_0058a830) - (float)gDOUBLE_0058a838;
            }
            if (value < gFLOAT_0058a768) {
                value = gFLOAT_0058a768;
            }
            value = (float)gDOUBLE_0058a798 - value * (float)gDOUBLE_0058a7d8;
            if ((object2 == NULL || object2->field_0x1df != 0) && object1->field_0x1df != 0) {
                value -= (float)gDOUBLE_0058a840;
            }
            pFactors[i] = value;
        }
    }
    if (!has_bad_contact) {
        has_other_contact = 0;
        for (i = 0; i < pCount; i++) {
            contact = contacts[i];
            object1 = contact->object1;
            object2 = contact->object2;
            if (contact->type == 0xb) {
                value = ((float)gDOUBLE_0058a7a0 - contact->impulse) * (float)gDOUBLE_0058a7e0;
                pFactors[i] = value;
                if ((float)gDOUBLE_0058a7a0 <= value) {
                    has_bad_contact = 1;
                } else {
                    pFactors[i] = 0.001f;
                }
            } else {
                if (object2 == NULL) {
                    point.v[0] = contact->r1.v[0] + object1->cmpos.v[0];
                    point.v[1] = contact->r1.v[1] + object1->cmpos.v[1];
                    point.v[2] = contact->r1.v[2] + object1->cmpos.v[2];
                    BrMatrix34ApplyP(&world_point, &point, &object1->actor->t.t.mat);
                    DrMatrix34ApplyLPInverse(&local_point1, &world_point, &object1->transform_matrix);
                    separation.v[0] = local_point1.v[0] - point.v[0];
                    separation.v[1] = local_point1.v[1] - point.v[1];
                    separation.v[2] = local_point1.v[2] - point.v[2];
                    pFactors[i] = (float)gDOUBLE_0058a798
                        - (contact->normal.v[0] * separation.v[0] + contact->normal.v[2] * separation.v[2]
                            + contact->normal.v[1] * separation.v[1]) * gFLOAT_0058a7c8;
                } else {
                    point.v[0] = contact->r1.v[0] + object1->cmpos.v[0];
                    point.v[1] = contact->r1.v[1] + object1->cmpos.v[1];
                    point.v[2] = contact->r1.v[2] + object1->cmpos.v[2];
                    BrMatrix34ApplyP(&world_point, &point, &object1->transform_matrix);
                    DrMatrix34ApplyLPInverse(&local_point1, &world_point, &object2->transform_matrix);
                    BrMatrix34ApplyP(&world_point, &point, &object1->actor->t.t.mat);
                    DrMatrix34ApplyLPInverse(&local_point2, &world_point, &object2->actor->t.t.mat);
                    separation.v[0] = local_point2.v[0] - local_point1.v[0];
                    separation.v[1] = local_point2.v[1] - local_point1.v[1];
                    separation.v[2] = local_point2.v[2] - local_point1.v[2];
                    pFactors[i] = -(contact->field_0x38.v[2] * separation.v[2]
                        + contact->field_0x38.v[1] * separation.v[1]
                        + contact->field_0x38.v[0] * separation.v[0]) * gFLOAT_0058a7c8;
                    if (contact->type == 5) {
                        BrMatrix34ApplyV(&transformed_normal, &contact->field_0x38, &object2->transform_matrix);
                        BrMatrix34TApplyV(&normal_world, &transformed_normal, &object2->actor->t.t.mat);
                        alternate_value = -(normal_world.v[0] * separation.v[0]
                            + normal_world.v[1] * separation.v[1] + normal_world.v[2] * separation.v[2]) * gFLOAT_0058a7c8;
                        if (pFactors[i] < alternate_value) {
                            pFactors[i] = alternate_value;
                        }
                    }
                    if (contact->field_0x10 > gFLOAT_0058a768) {
                        alternate_value = contact->field_0x10 * gFLOAT_0058a7c8;
                        if (pFactors[i] < alternate_value) {
                            pFactors[i] = alternate_value;
                        }
                    }
                }
                if (pFactors[i] <= (float)gDOUBLE_0058a830) {
                    if (pFactors[i] < gFLOAT_0058a768) {
                        pFactors[i] = gFLOAT_0058a768;
                    }
                } else {
                    scale = (float)gDOUBLE_0058a830 - (contact->impulse - gFLOAT_0058a800);
                    if (gFLOAT_0058a800 < scale) {
                        scale = gFLOAT_0058a800;
                    }
                    if (scale < (float)gDOUBLE_0058a830) {
                        scale = gFLOAT_0058a804;
                    }
                    pFactors[i] = scale * (pFactors[i] - (float)gDOUBLE_0058a830)
                        - (float)gDOUBLE_0058a838;
                }
                if ((float)gDOUBLE_0058a7a0 < pFactors[i]) {
                    has_other_contact = 1;
                }
                pFactors[i] = (float)gDOUBLE_0058a798 - pFactors[i] * (float)gDOUBLE_0058a7d8;
            }
        }
        if (!has_other_contact) {
            for (i = 0; i < pCount; i++) {
                if (contacts[i]->type != 0xb) {
                    pFactors[i] = 0.05f;
                }
            }
        }
    }
    return !has_bad_contact;
}
#endif

#pragma auto_inline(off)
#pragma inline_depth(0)
#ifdef C2_USE_ASM
#include "asm/game/physics/004c0ac0_RotateObjectFirstOrder.c"
#else
// FUNCTION: CARMA2_C 0x004c0ac0
/* Contact FRICTION for one solved contact (despite the name, which comes from the symbol list).
 *
 * When it runs: DoCollisions solves all contacts of a tick (SetUpQuickHingeData), keeps every
 * contact that got a normal impulse in gCollision_contacts (with that impulse in ->impulse), and
 * then calls this once per kept contact. So friction is applied after the normal (push-apart)
 * impulses, once per contact per tick.
 *
 * The model (Coulomb friction, one impulse along the sliding direction):
 *   1. Velocity of the contact point relative to the other side, in body 1's car space:
 *        u = (omega x r) + velocity_car_space   (minus the same for body 2, if any)
 *   2. Keep only the sliding part: tan = u - n (n . u), where n is the contact normal in car space.
 *      speed = |tan|. Nothing to do when speed < 0.001.
 *   3. Friction direction d = -tan / speed (against the slide).
 *   4. Impulse needed to stop the slide: J = speed / K, where K is the effective inverse mass along
 *      d at the contact point:  K = 1/M1 + d . ((I1^-1 (r1 x d)) x r1)  (+ the same for body 2).
 *   5. Coulomb limit: J <= max = 0.35 * normal impulse * (1 + friction of each body)
 *      (for a track face, the face's material friction scales the normal impulse first).
 *   6. Apply: velocity change dv = d * J / M (in car space: added to velocity_car_space as is, and
 *      to the world velocity v after rotating by the actor matrix); spin change = J * I^-1 (r x d).
 *      Body 2 gets the opposite impulse (-J), expressed in its own car space.
 *   7. CapOmega limits the resulting spin.
 *
 * Fixed 2026-11: the port had body 2 pushed in the SAME direction as body 1 (friction created
 * energy: cars were launched off each other), used the impulse J as a velocity change (mass
 * ignored), left the inertia out of K, mixed up the two bodies' frames, and had no "rolling" case.
 * Verified against the original asm by tests/physics_tests.c friction_matches_original. */
void C2_HOOK_FASTCALL RotateObjectFirstOrder(void* pContact, tWorld_callbacks* pWorld_callbacks) {
    tCollision_contact* contact;
    tPhysics_object* obj1;
    tPhysics_object* obj2;
    br_vector3 tmp;
    br_vector3 rel;
    br_vector3 nw;
    br_vector3 tan;
    br_vector3 t1;
    br_vector3 t2;
    br_vector3 dir;
    br_scalar dot;
    br_scalar coefficient;
    br_scalar speed;
    br_scalar max;
    br_scalar inv;
    br_scalar J;
    br_scalar denom;
    br_scalar m1inv;
    br_scalar m2inv;
    br_scalar ix;
    br_scalar iy;
    br_scalar iz;
    br_scalar jx;
    br_scalar jy;
    br_scalar jz;

    contact = (tCollision_contact*)pContact;
    obj1 = contact->object1;
    obj2 = contact->object2;
    if (obj2 != NULL && contact->type != 0xe) {
        /* body vs body (0x4c0ab0..0x4c11e8). Kept apart: dir1 in body 1's car space, dir2 the same
         * direction in body 2's car space. The impulse J is opposite on the two bodies, and v gets
         * J / M (a velocity change), velocity_car_space the car-space change. */
        br_vector3 dir2;
        br_vector3 c1;
        br_vector3 c2;
        br_vector3 dv1;
        br_vector3 dv2;

        coefficient = contact->impulse;
        obj1->collision_flag |= 2;
        obj2->collision_flag |= 2;
        /* 1. contact point velocities, each in its own car space; body 2's is then rotated into
         *    body 1's car space so they can be subtracted */
        BrVector3Cross(&t1, &obj1->omega, &contact->r1);
        BrVector3Cross(&t2, &obj2->omega, &contact->r2);
        BrVector3Accumulate(&t1, &obj1->velocity_car_space);
        BrVector3Accumulate(&t2, &obj2->velocity_car_space);
        BrMatrix34ApplyV(&tmp, &t2, &obj2->actor->t.t.mat);
        BrMatrix34TApplyV(&t2, &tmp, &obj1->actor->t.t.mat);
        BrVector3Sub(&rel, &t1, &t2);
        /* 2. sliding part of the relative velocity (normal brought into the same frame) */
        BrMatrix34ApplyV(&tmp, &contact->normal, &obj1->transform_matrix);
        BrMatrix34TApplyV(&nw, &tmp, &obj1->actor->t.t.mat);
        dot = BrVector3Dot(&nw, &rel);
        tan.v[0] = rel.v[0] - nw.v[0] * dot;
        tan.v[1] = rel.v[1] - nw.v[1] * dot;
        tan.v[2] = rel.v[2] - nw.v[2] * dot;
        speed = sqrtf(BrVector3Dot(&tan, &tan));
        /* 5. Coulomb limit: 0.35 * normal impulse, raised by each body's friction */
        max = coefficient * gFLOAT_0058a848;
        max = obj1->object_friction * max + max;
        max = obj2->object_friction * max + max;
        if (speed < gFLOAT_0058a84c) {
            CapOmega(obj1);
            CapOmega(obj2);
            return;
        }
        /* 3. friction direction: against the slide. dir in body 1's car space, dir2 the same
         *    world direction in body 2's car space */
        inv = gFLOAT_0058a800 / -speed;
        BrVector3Scale(&dir, &tan, inv);
        BrMatrix34ApplyV(&tmp, &dir, &obj1->actor->t.t.mat);
        BrMatrix34TApplyV(&dir2, &tmp, &obj2->actor->t.t.mat);
        /* angular response per unit impulse: I^-1 (r x dir). Flag 0x800 = rotation locked. */
        if ((obj1->flags & 0x800) == 0) {
            ix = (contact->r1.v[1] * dir.v[2] - contact->r1.v[2] * dir.v[1]) / obj1->I.v[0];
            iy = (contact->r1.v[2] * dir.v[0] - contact->r1.v[0] * dir.v[2]) / obj1->I.v[1];
            iz = (contact->r1.v[0] * dir.v[1] - contact->r1.v[1] * dir.v[0]) / obj1->I.v[2];
        } else {
            ix = iy = iz = 0.0f;
        }
        if ((obj2->flags & 0x800) == 0) {
            jx = (contact->r2.v[1] * dir2.v[2] - contact->r2.v[2] * dir2.v[1]) / obj2->I.v[0];
            jy = (contact->r2.v[2] * dir2.v[0] - contact->r2.v[0] * dir2.v[2]) / obj2->I.v[1];
            jz = (contact->r2.v[0] * dir2.v[1] - contact->r2.v[1] * dir2.v[0]) / obj2->I.v[2];
        } else {
            jx = jy = jz = 0.0f;
        }
        m1inv = gFLOAT_0058a800 / obj1->M;
        m2inv = gFLOAT_0058a800 / obj2->M;
        /* effective mass along dir: 1/M1 + 1/M2 + dir1 . ((I1^-1 (r1 x dir1)) x r1) + same for body 2 */
        c1.v[0] = iy * contact->r1.v[2] - iz * contact->r1.v[1];
        c1.v[1] = iz * contact->r1.v[0] - ix * contact->r1.v[2];
        c1.v[2] = ix * contact->r1.v[1] - iy * contact->r1.v[0];
        c2.v[0] = jy * contact->r2.v[2] - jz * contact->r2.v[1];
        c2.v[1] = jz * contact->r2.v[0] - jx * contact->r2.v[2];
        c2.v[2] = jx * contact->r2.v[1] - jy * contact->r2.v[0];
        denom = BrVector3Dot(&dir, &c1) + BrVector3Dot(&dir2, &c2) + m1inv + m2inv;
        if (fabsf(denom) <= gFLOAT_0058a850) {
            CapOmega(obj1);
            CapOmega(obj2);
            return;
        }
        /* 4./5. impulse that would stop the slide, clamped by Coulomb */
        J = speed / denom;
        if (J > max) {
            J = max;
        }
        /* 6. apply +J to body 1 and -J to body 2 (velocity change = impulse / mass) */
        BrVector3Scale(&dv1, &dir, J / obj1->M);
        BrVector3Scale(&dv2, &dir2, -(J / obj2->M));
        BrVector3Scale(&contact->impulse1, &dv1, obj1->M);
        BrVector3Scale(&contact->impulse2, &dv2, obj2->M);
        contact->type |= 0x100;
        obj1->omega.v[0] += J * ix;
        obj1->omega.v[1] += J * iy;
        obj1->omega.v[2] += J * iz;
        obj2->omega.v[0] += -J * jx;
        obj2->omega.v[1] += -J * jy;
        obj2->omega.v[2] += -J * jz;
        BrMatrix34ApplyV(&tmp, &dv1, &obj1->actor->t.t.mat);
        BrVector3Accumulate(&obj1->v, &tmp);
        BrVector3Accumulate(&obj1->velocity_car_space, &dv1);
        BrMatrix34ApplyV(&tmp, &dv2, &obj2->actor->t.t.mat);
        BrVector3Accumulate(&obj2->v, &tmp);
        BrVector3Accumulate(&obj2->velocity_car_space, &dv2);
        CapOmega(obj1);
        CapOmega(obj2);
        return;
    }
    {
        /* body vs track face (0x4c11e9..0x4c182d) */
        br_vector3 r1d;
        br_vector3 slide;
        br_vector3 nrm;
        br_vector3 sdir;
        br_vector3 si;
        br_vector3 sc;
        br_vector3 dv;
        br_scalar wn;
        br_scalar sdot;
        br_scalar sspeed;
        br_scalar smax;
        br_scalar sJ;
        br_scalar sdenom;

        obj1->collision_flag |= 1;
        if (contact->type == 1) {
            /* a point contact is taken slightly inside the body */
            r1d.v[0] = contact->r1.v[0] * gFLOAT_0058a854 + contact->r1.v[0];
            r1d.v[1] = contact->r1.v[1] * gFLOAT_0058a854 + contact->r1.v[1];
            r1d.v[2] = contact->r1.v[2] * gFLOAT_0058a854 + contact->r1.v[2];
        } else {
            r1d = contact->r1;
        }
        /* sliding velocity of the contact point, in car space (not transformed) */
        BrVector3Cross(&slide, &obj1->omega, &r1d);
        BrVector3Accumulate(&slide, &obj1->velocity_car_space);
        BrMatrix34ApplyV(&tmp, &contact->normal, &obj1->transform_matrix);
        BrMatrix34TApplyV(&nrm, &tmp, &obj1->actor->t.t.mat);
        /* keep only the tangential (sliding) part of the velocity */
        sdot = BrVector3Dot(&nrm, &slide);
        slide.v[0] -= nrm.v[0] * sdot;
        slide.v[1] -= nrm.v[1] * sdot;
        slide.v[2] -= nrm.v[2] * sdot;
        if (pWorld_callbacks != NULL && pWorld_callbacks->get_friction_from_face != NULL && contact->field_0xc != NULL) {
            smax = pWorld_callbacks->get_friction_from_face(contact->field_0xc) * contact->impulse;
        } else {
            smax = contact->impulse;
        }
        sspeed = sqrtf(BrVector3Dot(&slide, &slide));
        smax = smax * gFLOAT_0058a848;
        smax = obj1->world_friction * smax + smax;
        if (sspeed < gFLOAT_0058a84c) {
            return;
        }
        BrVector3Scale(&sdir, &slide, gFLOAT_0058a800 / -sspeed);
        if ((obj1->flags & 0x800) == 0) {
            BrVector3Cross(&si, &contact->r1, &sdir);
            si.v[0] /= obj1->I.v[0];
            si.v[1] /= obj1->I.v[1];
            si.v[2] /= obj1->I.v[2];
        } else {
            BrVector3Set(&si, 0.f, 0.f, 0.f);
        }
        /* rolling: little spin about the normal, friction would add to the spin, and the body
         * barely moves. Drop the spin about the normal and brake the car-space velocity directly. */
        wn = BrVector3Dot(&obj1->omega, &contact->normal);
        if (fabsf(wn) < gFLOAT_0058a858 && BrVector3Dot(&obj1->omega, &si) < gFLOAT_0058a768
                && BrVector3Dot(&obj1->v, &obj1->v) < gDOUBLE_0058a7a0) {
            obj1->omega.v[0] -= contact->normal.v[0] * wn;
            obj1->omega.v[1] -= contact->normal.v[1] * wn;
            obj1->omega.v[2] -= contact->normal.v[2] * wn;
            BrVector3SetFloat(&si, 0.f, 0.f, 0.f);
            sspeed = sqrtf(BrVector3Dot(&obj1->velocity_car_space, &obj1->velocity_car_space));
            if (sspeed < gFLOAT_0058a84c) {
                return;
            }
            sdir.v[0] = obj1->velocity_car_space.v[0] / -sspeed;
            sdir.v[1] = obj1->velocity_car_space.v[1] / -sspeed;
            sdir.v[2] = obj1->velocity_car_space.v[2] / -sspeed;
        }
        BrVector3Cross(&sc, &si, &contact->r1);
        sdenom = BrVector3Dot(&sdir, &sc) + gFLOAT_0058a800 / obj1->M;
        if (fabsf(sdenom) <= gFLOAT_0058a850) {
            return;
        }
        sJ = sspeed / sdenom;
        if (sJ > smax) {
            sJ = smax;
        }
        BrVector3Scale(&dv, &sdir, sJ / obj1->M);
        BrVector3Scale(&contact->impulse1, &dv, obj1->M);
        contact->type |= 0x100;
        obj1->omega.v[0] += sJ * si.v[0];
        obj1->omega.v[1] += sJ * si.v[1];
        obj1->omega.v[2] += sJ * si.v[2];
        BrMatrix34ApplyV(&tmp, &dv, &obj1->actor->t.t.mat);
        BrVector3Accumulate(&obj1->v, &tmp);
        BrVector3Accumulate(&obj1->velocity_car_space, &dv);
        CapOmega(obj1);
    }

}
#endif
#pragma inline_depth()
#pragma auto_inline(on)

#ifdef C2_USE_ASM
#include "asm/game/physics/004c1840_CapOmega.c"
#else
// FUNCTION: CARMA2_C 0x004c1840
void C2_HOOK_FASTCALL CapOmega(tPhysics_object* pObject) {
    br_scalar ts = BrVector3LengthSquared(&pObject->omega) * gFLOAT_0058a824;
    if (ts > gFLOAT_0058a828) {
        ts = (br_scalar)sqrt(ts) * gFLOAT_0058a85c;
        pObject->omega.v[0] = pObject->omega.v[0] / (2.f * ts);
        pObject->omega.v[1] = pObject->omega.v[1] / (2.f * ts);
        pObject->omega.v[2] = pObject->omega.v[2] / (2.f * ts);
    }
}
#endif

#pragma auto_inline(off)
#ifdef C2_USE_ASM
#include "asm/game/physics/004c18d0_TranslateObject.c"
#else
// FUNCTION: CARMA2_C 0x004c18d0
void C2_HOOK_FASTCALL TranslateObject(tPhysics_object* pObject) {
    tPhysics_joint* joint;
    tPhysics_object* child;
    br_vector3 axis;
    br_vector3 tmp[3];
    br_scalar imp[3];
    br_scalar friction;
    br_scalar friction_sq;
    br_scalar sum_sq;
    br_scalar num;
    br_scalar denom;
    br_scalar scale;
    int i;
    int j;

    joint = pObject->physics_joint1;
    if (joint != NULL && joint->friction != 0.0f) {
        if (pObject->field_0x230 != NULL) {
            br_vector3* src = (br_vector3*)&pObject->transform_matrix.m[0][0];
            float* impPtr = imp;
            br_vector3* tmpPtr = tmp;
            float* iPtr = &pObject->I.v[0];
            float* oPtr = &pObject->omega.v[0];
            int k = 3;
            friction = joint->friction * 0.04f;
            sum_sq = 0.0f;
            friction_sq = friction * friction;
            do {
                float t;
                float* tp = &tmpPtr->v[0];
                float* ap = &axis.v[0];
                float* ip = &pObject->field_0x230->I.v[0];
                int n = 3;
                BrMatrix34TApplyV(&axis, src, &pObject->field_0x230->transform_matrix);
                num = pObject->field_0x230->omega.v[0] * axis.v[0] + pObject->field_0x230->omega.v[2] * axis.v[2] + pObject->field_0x230->omega.v[1] * axis.v[1] - *oPtr;
                do {
                    *tp = *ap / *ip;
                    tp++;
                    ap++;
                    ip++;
                    n--;
                } while (n != 0);
                denom = 1.0 / *iPtr + (tmpPtr->v[0] * axis.v[0] + tmpPtr->v[2] * axis.v[2] + tmpPtr->v[1] * axis.v[1]);
                t = num / denom;
                sum_sq += t * t;
                *impPtr = t;
                src++;
                impPtr++;
                tmpPtr++;
                iPtr++;
                oPtr++;
                k--;
            } while (k != 0);
            if (friction_sq < sum_sq) {
                scale = sqrtf(friction_sq / sum_sq);
                imp[0] *= scale;
                imp[1] *= scale;
                imp[2] *= scale;
            }
            for (i = 0; i < 3; i++) {
                pObject->omega.v[i] += imp[i] / pObject->I.v[i];
                pObject->field_0x230->omega.v[0] -= imp[i] * tmp[i].v[0];
                pObject->field_0x230->omega.v[1] -= imp[i] * tmp[i].v[1];
                pObject->field_0x230->omega.v[2] -= imp[i] * tmp[i].v[2];
            }
        }
    }

    joint = pObject->physics_joint2;
    if (joint != NULL && joint->friction != 0.0f) {
        float* b = &pObject->I.v[0];
        friction = joint->friction * 0.04f;
        friction_sq = friction * friction;
        sum_sq = 0.0f;
        for (i = 0; i < 3; i++) {
            float u = b[0] * b[27];
            sum_sq += u * u;
            imp[i] = u;
            b++;
        }
        if (sum_sq > friction_sq) {
            scale = sqrtf(friction_sq / sum_sq);
            imp[0] *= scale;
            imp[1] *= scale;
            imp[2] *= scale;
        }
        for (i = 0; i < 3; i++) {
            pObject->omega.v[i] -= imp[i] / pObject->I.v[i];
        }
    }

    for (child = pObject->child; child != NULL; child = child->next) {
        if (child->disable_move_rotate == 0) {
            TranslateObject(child);
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004c1be0_RotateObject.c"
#else
// FUNCTION: CARMA2_C 0x004c1be0
void C2_HOOK_FAKE_THISCALL RotateObject(tPhysics_object* pObject, undefined4 pArg2, float pDelta_time) {
    union {
        br_vector3 axis;
        br_vector3 omega;
    } axis_omega;
    br_vector3 angular_momentum;
    br_vector3 rotated_angular_momentum;
    br_matrix34 rotation;
    br_vector3 translation;
    tU16 packed_rotation[4];
    br_scalar rad_rate;
    br_scalar rad;
    br_scalar rad_squared;
    int steps;
    int i;

    pObject->rotate_omega.v[0] = pObject->omega.v[0];
    rad_squared = pDelta_time * pDelta_time * BrVector3LengthSquared(&pObject->omega);
    pObject->rotate_omega.v[1] = pObject->omega.v[1];
    pObject->rotate_omega.v[2] = pObject->omega.v[2];
    if (rad_squared >= gDOUBLE_0058a860) {
        if (rad_squared > gFLOAT_0058a868) {
            steps = (int)sqrtf(rad_squared * gFLOAT_0058a86c) + 1;
            pDelta_time /= steps;
            for (i = 0; i < steps && i < 400; i++) {
                rad_rate = BrVector3Length(&pObject->omega);
                axis_omega.axis.v[0] = pObject->omega.v[0] / rad_rate;
                axis_omega.axis.v[1] = pObject->omega.v[1] / rad_rate;
                axis_omega.axis.v[2] = pObject->omega.v[2] / rad_rate;
                angular_momentum.v[0] = pObject->I.v[0] * pObject->omega.v[0];
                angular_momentum.v[1] = pObject->I.v[1] * pObject->omega.v[1];
                angular_momentum.v[2] = pObject->I.v[2] * pObject->omega.v[2];
                rad = rad_rate * pDelta_time;
                BrMatrix34Rotate(&rotation, (br_angle)(((br_angle)(rad * gDOUBLE_0058a770)) / 2), &axis_omega.axis);
                BrMatrix34TApplyV(&rotated_angular_momentum, &angular_momentum, &rotation);
                axis_omega.omega.v[0] = rotated_angular_momentum.v[0] / pObject->I.v[0];
                axis_omega.omega.v[1] = rotated_angular_momentum.v[1] / pObject->I.v[1];
                axis_omega.omega.v[2] = rotated_angular_momentum.v[2] / pObject->I.v[2];

                rad_rate = BrVector3Length(&axis_omega.omega);
                axis_omega.axis.v[0] = axis_omega.omega.v[0] / rad_rate;
                axis_omega.axis.v[1] = axis_omega.omega.v[1] / rad_rate;
                axis_omega.axis.v[2] = axis_omega.omega.v[2] / rad_rate;
                rad = rad_rate * pDelta_time;
                BrMatrix34Rotate(&rotation, (br_angle)(rad * gDOUBLE_0058a770), &axis_omega.axis);
                BrMatrix34PreTranslate(&rotation, -pObject->cmpos.v[0], -pObject->cmpos.v[1], -pObject->cmpos.v[2]);
                BrMatrix34PostTranslate(&rotation, pObject->cmpos.v[0], pObject->cmpos.v[1], pObject->cmpos.v[2]);
                BrMatrix34Pre(&pObject->actor->t.t.mat, &rotation);
                BrMatrix34TApplyV(&rotated_angular_momentum, &angular_momentum, &rotation);
                pObject->omega.v[0] = rotated_angular_momentum.v[0] / pObject->I.v[0];
                pObject->omega.v[1] = rotated_angular_momentum.v[1] / pObject->I.v[1];
                pObject->omega.v[2] = rotated_angular_momentum.v[2] / pObject->I.v[2];
            }
        } else {
            RotateObjectFirstOrderRigid(pObject, *(undefined4*)&pDelta_time, pDelta_time);
        }
        if (gNet_mode != 0) {
            GetOrientationFromMatrix(packed_rotation, &pObject->actor->t.t.mat);
            translation.v[0] = pObject->actor->t.t.mat.m[3][0];
            translation.v[1] = pObject->actor->t.t.mat.m[3][1];
            translation.v[2] = pObject->actor->t.t.mat.m[3][2];
            GetMatrixFromOrientation(&pObject->actor->t.t.mat, packed_rotation);
            pObject->actor->t.t.mat.m[3][0] = translation.v[0];
            pObject->actor->t.t.mat.m[3][1] = translation.v[1];
            pObject->actor->t.t.mat.m[3][2] = translation.v[2];
        }
    }
}
#endif

#pragma inline_depth(0)

#ifdef CARPOCALYPSE2_MATCHING
void __cdecl _chkstk(void);
const char gTooManyLoopsText[] = "Too many loops in DoCollisions";
#endif

tCollision_contact* C2_HOOK_FASTCALL InitContactScratch(tContact_scratch* pScratch) {
    memset(&pScratch->records[0], 0, C2_CONTACT_SCRATCH_GUARD * sizeof(tCollision_contact));
    memset(&pScratch->records[C2_CONTACT_SCRATCH_GUARD + C2_CONTACT_SCRATCH_CAPACITY], 0,
        C2_CONTACT_SCRATCH_TAIL * sizeof(tCollision_contact));
    return &pScratch->records[C2_CONTACT_SCRATCH_GUARD];
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004ba6b0_DoCollisions.c"
#else
// FUNCTION: CARMA2_C 0x004ba6b0
void C2_HOOK_FASTCALL DoCollisions(tPhysics_object** pObject_list, tWorld_callbacks* pWorld_callbacks) {
    char* pBuf1;
    char* pBuf2;
    char* tmp;
    tPhysics_object* obj;
    tPhysics_object* head;
    tPhysics_object* tail;
    tPhysics_object* cur;
    tPhysics_object* next;
    tPhysics_object* pos;
    tPhysics_object* sibling;
    tPhysics_object* node;
    tCollision_contact* contact;
    tU32 marker;
    int mask;
    int loops;
    int i;
    int r;
    tContact_scratch bufB;
    tContact_scratch bufA;

    /* Both buffers carry guard/tail records around the 0x28 contacts, see tContact_scratch. */
    pBuf1 = (char*)InitContactScratch(&bufA);
    pBuf2 = (char*)InitContactScratch(&bufB);

    ClearPhysicsScratchSpace();

    gINT_006940a0 = 1;
    gINT_00692ddc = 0;
    gFLOAT_00692dd0 = 0.f;
    gFLOAT_00692dd4 = 0.f;

    for (obj = *pObject_list; obj != NULL; obj = obj->next) {
        InternalPrepareObject(obj);
    }

    head = *pObject_list;
    head->prev = NULL;
    tail = head;
    cur = head->next;
    while (cur != NULL) {
        pos = tail;
        while (pos != NULL && cur->transform_matrix.m[3][0] < pos->transform_matrix.m[3][0]) {
            pos = pos->prev;
        }
        if (pos == tail) {
            tail->next = cur;
            cur->prev = tail;
            tail = cur;
            cur = cur->next;
        } else if (pos != NULL) {
            next = cur->next;
            cur->next = pos->next;
            pos->next->prev = cur;
            pos->next = cur;
            cur->prev = pos;
            cur = next;
        } else {
            head->prev = cur;
            next = cur->next;
            cur->next = head;
            head = cur;
            cur->prev = NULL;
            cur = next;
        }
    }
    tail->next = NULL;
    *pObject_list = head;

    CollisionDebug_Begin();
    do {
        gPrepared_objects = 0;
        for (obj = *pObject_list; obj != NULL; obj = obj->next) {
            if (obj->field_0x1dc != 0) {
                continue;
            }
            if (obj->disable_move_rotate != 0) {
                continue;


            }
            if (obj->child != NULL && obj->child->physics_joint1 != NULL && obj->child->physics_joint1->type != 0) {
                marker = gINT_006940a0;
                obj->field_0x1dc = (tU8)marker;
                for (sibling = obj->child; sibling != NULL; sibling = sibling->next) {
                    if (sibling->physics_joint1 != NULL && sibling->physics_joint1->type != 0) {
                        DRMatrix33Inverse(sibling, marker);
                    }
                }
                gINT_006940a0++;
            }
            loops = 0;
            gINT_006940a4 = 0;
            r = SetUpQuickHingeData(pObject_list, obj, pBuf1, pBuf2, 0, pWorld_callbacks);
            while (r != 0) {
                loops++;
                tmp = pBuf1;
                pBuf1 = pBuf2;
                pBuf2 = tmp;
                if (loops >= 0x1e) {
                    break;
                }
                if (gINT_006940a4 >= 3) {
                    break;
                }
                r = SetUpQuickHingeData(pObject_list, obj, pBuf1, pBuf2, r, pWorld_callbacks);
            }
            if (loops >= 0x1e) {
                PhysicsWarning("Too many loops in DoCollisions");
            }
        }
    } while (gPrepared_objects != 0);


    for (i = 0, contact = gCollision_contacts; i < gINT_00692ddc; i++, contact++) {
        RotateObjectFirstOrder(contact, pWorld_callbacks);
    }

    AddDoubleTorqueToMatrix(*pObject_list);

    for (obj = *pObject_list; obj != NULL; obj = obj->next) {
        if (obj->disable_move_rotate != 0) {
            continue;
        }
        if (!(obj->field_0x1df & 0x2)) {
            continue;
        }
        mask = 0x2;
        for (node = obj->field183_0x1d8; node != obj; node = node->field183_0x1d8) {
            mask &= node->field_0x1df;
        }
        if (!(mask & 0x2)) {
            continue;
        }
        obj->disable_move_rotate = 1;
        for (cur = obj;; cur = cur->field183_0x1d8) {
            sibling = cur->child;
            cur->disable_move_rotate = 1;
            cur->field_0x1df = 0;
            if (sibling != NULL) {
                for (sibling = cur->child; sibling != NULL; sibling = sibling->next) {
                    sibling->disable_move_rotate = 1;
                    sibling->field_0x1df = 0;
                    if (sibling->child != NULL) {
                        SetCollisionInfoDoNothing(sibling->child, 1);
                    }
                }
            }
            if (cur->field183_0x1d8 == NULL || cur->field183_0x1d8 == obj) {
                break;
            }
        }
    }

    for (obj = *pObject_list; obj != NULL; obj = obj->next) {
        if (obj->disable_move_rotate == 0) {
            TranslateObject(obj);
        }
    }
}
#endif
#pragma inline_depth()

// FUNCTION: CARMA2_HW 0x004b61a0
int C2_HOOK_FASTCALL PHILSetPassiveObjectsMatrix(tPhysics_object* pObject, br_matrix34* pMatrix) {
    tPHIL_queued_object_info* queued;
    tPHIL_queued_header* info;

    if (gPHIL_enabled) {
        return 0;
    }
    if (pObject->field_0x239 == 2) {
        queued = pObject->field_0x240;
        queued->field_0x30 = *pMatrix;
        queued->flags |= 0x4;
        return 0;
    }
    info = pObject->field_0x240;
    if (info != NULL) {
        if (info->field_0x8 != 1) {
            return 4;
        }
        info->collision_info->actor->t.t.mat = *pMatrix;
        return 0;
    } else {
        return 3;
    }
}

#pragma auto_inline(off)
#ifdef C2_USE_ASM
#include "asm/game/physics/004c2830_RepositionObjectGroup.c"
#else
// FUNCTION: CARMA2_C 0x004c2830
void C2_HOOK_FAKE_THISCALL RepositionObjectGroup(tPhysics_object* pObject, float pDt) {
    tPhysics_object* pChild;
    float t0;
    float t1;
    float t2;

    t0 = pObject->v.v[0] * pDt;
    t1 = pObject->v.v[1] * pDt;
    t2 = pObject->v.v[2] * pDt;
    pObject->actor->t.t.mat.m[3][0] += t0;
    pObject->actor->t.t.mat.m[3][1] += t1;
    pObject->actor->t.t.mat.m[3][2] += t2;
    InterpolateSingleObject(pObject, pDt);
    for (pChild = pObject->child; pChild != NULL; pChild = pChild->next) {
        RepositionObjectGroup(pChild, pDt);
    }
}
#endif
#pragma auto_inline(on)

#ifdef C2_USE_ASM
#include "asm/game/physics/004c2670_InterpolateSingleObject.c"
#else
// FUNCTION: CARMA2_C 0x004c2670
void C2_HOOK_FAKE_THISCALL InterpolateSingleObject(tPhysics_object* pObject, float pDt) {
    br_vector3 temp;
    br_vector3 axis;
    float len;
    float angle;

    if (pObject->disable_move_rotate) {
        return;
    }

    /* The asm sums the squares on the x87 stack (80-bit) and rounds once after the sqrt; a
     * float sum can land the angle on the other side of a br_angle truncation step. */
    len = (float)sqrt((double)pObject->rotate_omega.v[0] * pObject->rotate_omega.v[0]
        + (double)pObject->rotate_omega.v[1] * pObject->rotate_omega.v[1]
        + (double)pObject->rotate_omega.v[2] * pObject->rotate_omega.v[2]);
    axis.v[0] = pObject->rotate_omega.v[0] / len;
    axis.v[1] = pObject->rotate_omega.v[1] / len;
    axis.v[2] = pObject->rotate_omega.v[2] / len;
    angle = len * pDt;
    if (fabs(angle) < 0.0001) {
        return;
    }

    BrMatrix34ApplyV(&temp, &pObject->cmpos, &pObject->actor->t.t.mat);
    pObject->actor->t.t.mat.m[3][0] += temp.v[0];
    pObject->actor->t.t.mat.m[3][1] += temp.v[1];
    pObject->actor->t.t.mat.m[3][2] += temp.v[2];
    BrMatrix34PreRotate(&pObject->actor->t.t.mat, BrRadianToAngle(angle), &axis);
    BrMatrix34ApplyV(&temp, &pObject->cmpos, &pObject->actor->t.t.mat);
    pObject->actor->t.t.mat.m[3][0] -= temp.v[0];
    pObject->actor->t.t.mat.m[3][1] -= temp.v[1];
    pObject->actor->t.t.mat.m[3][2] -= temp.v[2];
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004b6be0_ChangedObjectsCallbacks.c"
#else
// FUNCTION: CARMA2_C 0x004b6be0
void C2_HOOK_FASTCALL ChangedObjectsCallbacks(tPhysics_object* pObjects, tPhysics_callbacks* pCallbacks, tU32 pPeriod) {
    tPhysics_object* pObject;

    if (pObjects == NULL) {
        return;
    }

    for (pObject = pObjects; pObject != NULL; pObject = pObject->next) {
        tU32 val;
        tCollision_info_owner* owner;
        tPhysics_object* child;

        if (gPHIL_enabled) {
            val = 0;
        } else if (pObject->field_0x239 == 2) {
            val = ((tCollision_info_owner*)pObject->field_0x240)->field_0x08;
        } else {
            owner = pObject->field_0x240;
            val = owner != NULL ? owner->field_0x08 : 0;
        }

        if (val != 2) {
            continue;
        }

        if (pObject->disable_move_rotate) {
            owner = pObject->field_0x240;
            if (owner == NULL) {
                continue;
            }
            if (!(owner->field_0x04 & 0x2)) {
                continue;
            }
            if (pCallbacks->active_halted != NULL && !pCallbacks->active_halted(pObject)) {
                continue;
            }
            if (gPHIL_enabled) {
                continue;
            }
            if (pObject->field_0x239 == 2) {
                ((tCollision_info_owner*)pObject->field_0x240)->field_0x08 = 1;
            } else {
                if (owner == NULL) {
                    continue;
                }
                owner->field_0x08 = 1;
                pObject->flags |= 0x20;
            }
        } else {
            if (pCallbacks->changed_objects != NULL) {
                pCallbacks->changed_objects(pObject, pPeriod);
            }
            owner = pObject->field_0x240;
            if (owner == NULL) {
                continue;
            }
            if (!(owner->field_0x04 & 0x4)) {
                continue;
            }
            for (child = pObject->child; child != NULL; child = child->next) {
                PipeSinglePHILObject(child);
            }
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004c25a0
static void ResetObjectAndChildren(tPhysics_object* pObject) {
    tPhysics_object* child;

    if (pObject->field_0xf0 == 1) {
        BrMatrix34Copy(&pObject->actor->t.t.mat, (const br_matrix34*)&pObject->field_0xbc);
    } else {
        BrMatrix34LPNormalise(&pObject->actor->t.t.mat, &pObject->transform_matrix);
    }
    for (child = pObject->child; child != NULL; child = child->next) {
        ResetObjectAndChildren(child);
    }
}

#pragma auto_inline(off)
// FUNCTION: CARMA2_HW 0x004c2600
void C2_HOOK_FASTCALL ResetObjectList(tPhysics_object* pObjects) {
    while (pObjects != NULL) {
        ResetObjectAndChildren(pObjects);
        pObjects = pObjects->next;
    }
}
#pragma auto_inline(on)

// FUNCTION: CARMA2_HW 0x004c64b0
int C2_HOOK_FASTCALL PhysicsObjectRecurseChildren(tPhysics_object* pObject, tEnumCollision_cbfn* pCallback, void* pContext) {
    tPhysics_object* child;

    for (child = pObject->child; child != NULL; child = child->next) {
        int r;

        r = PhysicsObjectRecurse(child, pCallback, pContext);
        if (r != 0) {
            return r;
        }
    }
    return 0;
}

extern const br_scalar gFLOAT_0058a404;
extern const br_scalar gFLOAT_0058a408;

// FUNCTION: CARMA2_HW 0x0049c5e0
int C2_HOOK_STDCALL QuantizeFloatToInt(float pVal, float pMin, float pMax) {
    if (pVal > pMax) {
        pVal = pMax;
    }
    if (pVal < pMin) {
        pVal = pMin;
    }
    pVal = ((pVal - pMin) / (pMax - pMin)) * gFLOAT_0058a404;
    return (int)(pVal - gFLOAT_0058a408);
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004b8350_FUN_004b8350.c"
#else
// FUNCTION: CARMA2_C 0x004b8350
int C2_HOOK_FASTCALL FUN_004b8350(tPhysics_object* pObject, tCollision_contact* pContacts) {
    int count;
    int local_58;
    float local_54[9];
    float inverse[12];
    float fVar1;
    float fVar4;
    float fVar5;
    float* axis_component;
    tPhysics_object* other;
    tCollision_contact* contact;
    br_matrix34* object_matrix;
    int i;

    count = 0;
    if (pObject->physics_joint1 != NULL && pObject->physics_joint1->type != eJoint_none && (pObject->flags & 0x400) == 0) {
        other = pObject->field_0x230;
        /* tPhysics_joint_force is the solver's view of the same contact record
         * (layout pinned by test_constraint_record_views_share_layout). */
        if (pObject->physics_joint1->type == eJoint_quick_hinge) {
            CreateJointForce(pObject, other, (tPhysics_joint_force*)pContacts, &pObject->physics_joint1->hinge_axis2);
            pContacts++;
            CreateJointForce(pObject, other, (tPhysics_joint_force*)pContacts, &pObject->physics_joint1->hinge_axis3);
            pContacts++;
            count = 2;
        } else {
            axis_component = &local_54[0];
            local_58 = 3;
            count = 3;
            do {
                local_54[0] = 0.f;
                local_54[1] = 0.f;
                local_54[2] = 0.f;
                *axis_component = 1.f;
                CreateJointForce(pObject, other, (tPhysics_joint_force*)pContacts, (br_vector3*)local_54);
                pContacts++;
                axis_component++;
                local_58--;
            } while (local_58 != 0);
        }

        switch (pObject->physics_joint1->type) {
        case eJoint_hinge:
            object_matrix = &pObject->transform_matrix;
            contact = pContacts;
            contact->impulse = 0.f;
            contact->object1 = pObject;
            contact->object2 = other;
            contact->r1.v[0] = pObject->physics_joint1->field_0x08.v[0] - pObject->cmpos.v[0];
            contact->r1.v[1] = pObject->physics_joint1->field_0x08.v[1] - pObject->cmpos.v[1];
            contact->r1.v[2] = pObject->physics_joint1->field_0x08.v[2] - pObject->cmpos.v[2];
            contact->r2.v[0] = pObject->physics_joint1->field_0x14.v[0] - other->cmpos.v[0];
            contact->r2.v[1] = pObject->physics_joint1->field_0x14.v[1] - other->cmpos.v[1];
            contact->r2.v[2] = pObject->physics_joint1->field_0x14.v[2] - other->cmpos.v[2];
            contact->normal.v[0] = pObject->physics_joint1->hinge_axis2.v[0];
            contact->normal.v[1] = pObject->physics_joint1->hinge_axis2.v[1];
            contact->normal.v[2] = pObject->physics_joint1->hinge_axis2.v[2];
            BrMatrix34ApplyV((br_vector3*)local_54, &contact->normal, object_matrix);
            BrMatrix34TApplyV(&contact->field_0x38, (br_vector3*)local_54, &other->transform_matrix);
            contact->type = 0xb;
            pContacts++;

            contact = pContacts;
            contact->impulse = 0.f;
            contact->object1 = pObject;
            contact->object2 = other;
            contact->r1.v[0] = pObject->physics_joint1->field_0x08.v[0] - pObject->cmpos.v[0];
            contact->r1.v[1] = pObject->physics_joint1->field_0x08.v[1] - pObject->cmpos.v[1];
            contact->r1.v[2] = pObject->physics_joint1->field_0x08.v[2] - pObject->cmpos.v[2];
            contact->r2.v[0] = pObject->physics_joint1->field_0x14.v[0] - other->cmpos.v[0];
            contact->r2.v[1] = pObject->physics_joint1->field_0x14.v[1] - other->cmpos.v[1];
            contact->r2.v[2] = pObject->physics_joint1->field_0x14.v[2] - other->cmpos.v[2];
            contact->normal.v[0] = pObject->physics_joint1->hinge_axis3.v[0];
            contact->normal.v[1] = pObject->physics_joint1->hinge_axis3.v[1];
            contact->normal.v[2] = pObject->physics_joint1->hinge_axis3.v[2];
            BrMatrix34ApplyV((br_vector3*)local_54, &contact->normal, object_matrix);
            BrMatrix34TApplyV(&contact->field_0x38, (br_vector3*)local_54, &other->transform_matrix);
            contact->type = 0xb;
            pContacts++;
            count += 2;
            break;

        case eJoint_universal:
            object_matrix = &pObject->transform_matrix;
            contact = pContacts;
            contact->impulse = 0.f;
            contact->object1 = pObject;
            contact->object2 = other;
            contact->r1.v[0] = pObject->physics_joint1->field_0x08.v[0] - pObject->cmpos.v[0];
            contact->r1.v[1] = pObject->physics_joint1->field_0x08.v[1] - pObject->cmpos.v[1];
            contact->r1.v[2] = pObject->physics_joint1->field_0x08.v[2] - pObject->cmpos.v[2];
            contact->r2.v[0] = pObject->physics_joint1->field_0x14.v[0] - other->cmpos.v[0];
            contact->r2.v[1] = pObject->physics_joint1->field_0x14.v[1] - other->cmpos.v[1];
            contact->r2.v[2] = pObject->physics_joint1->field_0x14.v[2] - other->cmpos.v[2];
            contact->normal.v[0] = pObject->physics_joint1->hinge_axis2.v[0];
            contact->normal.v[1] = pObject->physics_joint1->hinge_axis2.v[1];
            contact->normal.v[2] = pObject->physics_joint1->hinge_axis2.v[2];
            BrMatrix34ApplyV((br_vector3*)local_54, &contact->normal, object_matrix);
            BrMatrix34TApplyV(&contact->field_0x38, (br_vector3*)local_54, &other->transform_matrix);
            contact->type = 0xb;
            pContacts++;
            count++;
            break;

        case eJoint_ball_n_socket:
            break;

        case eJoint_quick_hinge: {
            tPhysics_quick_hinge_data* joint_data;

            joint_data = (tPhysics_quick_hinge_data*)GetPhysicsScratchPointer(2 * sizeof(tPhysics_quick_hinge_data));
            IncreasePhysicsScratchPointer(2 * sizeof(tPhysics_quick_hinge_data));
            pObject->field_0x1e4 = &joint_data[0];
            other->field_0x1e4 = &joint_data[1];
            pObject->field_0x1e4->active = 0;
            pObject->field_0x1e4->partner = other;
            other->field_0x1e4->active = 0;
            other->field_0x1e4->partner = pObject;

            BrMatrix34LPInverse((br_matrix34*)inverse, &pObject->transform_matrix);
            BrMatrix34Mul(&pObject->field_0x1e4->mat2, &other->transform_matrix, (br_matrix34*)inverse);
            BrMatrix34LPInverse(&other->field_0x1e4->mat2, &pObject->field_0x1e4->mat2);
            pObject->field_0x1e4->active = 1;
            other->field_0x1e4->active = 1;
            FUN_004b8cf0(pObject);

            fVar1 = pObject->physics_joint1->parent_bone_axis.v[1] * other->omega.v[1]
                    + other->omega.v[0] * pObject->physics_joint1->parent_bone_axis.v[0]
                    + pObject->physics_joint1->parent_bone_axis.v[2] * other->omega.v[2];
            local_54[0] = other->omega.v[0] - pObject->physics_joint1->parent_bone_axis.v[0] * fVar1;
            local_54[1] = other->omega.v[1] - pObject->physics_joint1->parent_bone_axis.v[1] * fVar1;
            local_54[2] = other->omega.v[2] - pObject->physics_joint1->parent_bone_axis.v[2] * fVar1;
            BrMatrix34ApplyV((br_vector3*)&local_54[3], (br_vector3*)local_54, &other->transform_matrix);
            BrMatrix34TApplyV((br_vector3*)local_54, (br_vector3*)&local_54[3], &pObject->transform_matrix);

            fVar4 = pObject->physics_joint1->hinge_axis.v[1] * pObject->omega.v[1]
                    + pObject->physics_joint1->hinge_axis.v[2] * pObject->omega.v[2]
                    + pObject->physics_joint1->hinge_axis.v[0] * pObject->omega.v[0];
            local_54[0] += pObject->physics_joint1->hinge_axis.v[0] * fVar4;
            local_54[1] += pObject->physics_joint1->hinge_axis.v[1] * fVar4;
            local_54[2] += pObject->physics_joint1->hinge_axis.v[2] * fVar4;
            pObject->omega.v[0] = local_54[0];
            pObject->omega.v[1] = local_54[1];
            pObject->omega.v[2] = local_54[2];

            fVar1 = pObject->physics_joint1->field_0x14.v[0] - other->cmpos.v[0];
            fVar4 = pObject->physics_joint1->field_0x14.v[1] - other->cmpos.v[1];
            fVar5 = pObject->physics_joint1->field_0x14.v[2] - other->cmpos.v[2];
            local_54[3] = other->omega.v[1] * fVar5 - other->omega.v[2] * fVar4;
            local_54[4] = other->omega.v[2] * fVar1 - other->omega.v[0] * fVar5;
            local_54[5] = other->omega.v[0] * fVar4 - other->omega.v[1] * fVar1;
            BrMatrix34ApplyV((br_vector3*)local_54, (br_vector3*)&local_54[3], &other->transform_matrix);
            local_54[0] += other->v.v[0];
            local_54[1] += other->v.v[1];
            local_54[2] += other->v.v[2];
            BrMatrix34TApplyV((br_vector3*)&local_54[6], (br_vector3*)local_54, &pObject->transform_matrix);

            fVar1 = pObject->physics_joint1->field_0x08.v[0] - pObject->cmpos.v[0];
            fVar4 = pObject->physics_joint1->field_0x08.v[1] - pObject->cmpos.v[1];
            fVar5 = pObject->physics_joint1->field_0x08.v[2] - pObject->cmpos.v[2];
            local_54[3] = pObject->omega.v[1] * fVar5 - pObject->omega.v[2] * fVar4;
            local_54[4] = pObject->omega.v[2] * fVar1 - pObject->omega.v[0] * fVar5;
            local_54[5] = pObject->omega.v[0] * fVar4 - pObject->omega.v[1] * fVar1;
            local_54[6] -= local_54[3];
            local_54[7] -= local_54[4];
            local_54[8] -= local_54[5];
            local_54[2] = (pObject->physics_joint1->hinge_axis.v[1] * local_54[7]
                    + pObject->physics_joint1->hinge_axis.v[0] * local_54[6]
                    + pObject->physics_joint1->hinge_axis.v[2] * local_54[8])
                    - (pObject->physics_joint1->hinge_axis.v[1] * pObject->velocity_car_space.v[1]
                    + pObject->physics_joint1->hinge_axis.v[0] * pObject->velocity_car_space.v[0]
                    + pObject->physics_joint1->hinge_axis.v[2] * pObject->velocity_car_space.v[2]);
            local_54[0] = pObject->physics_joint1->hinge_axis.v[0] * local_54[2];
            local_54[1] = pObject->physics_joint1->hinge_axis.v[1] * local_54[2];
            local_54[2] = pObject->physics_joint1->hinge_axis.v[2] * local_54[2];
            pObject->velocity_car_space.v[0] += local_54[0];
            pObject->velocity_car_space.v[1] += local_54[1];
            pObject->velocity_car_space.v[2] += local_54[2];
            BrMatrix34ApplyV(&pObject->v, &pObject->velocity_car_space, &pObject->transform_matrix);
            break;
        }

        default:
            PhysicsError((tPhysicsError)5, NULL);
        }
    }

    if (pObject->physics_joint2 != NULL) {
        if (pObject->physics_joint2->type == eJoint_translation) {
            contact = pContacts;
            contact->impulse = 0.f;
            contact->object1 = pObject;
            contact->object2 = NULL;
            contact->field_0xc = NULL;
            contact->normal.v[0] = pObject->physics_joint2->hinge_axis2.v[0];
            contact->normal.v[1] = pObject->physics_joint2->hinge_axis2.v[1];
            contact->normal.v[2] = pObject->physics_joint2->hinge_axis2.v[2];
            contact->type = 10;
            pContacts++;
            count++;

            contact = pContacts;
            contact->impulse = 0.f;
            contact->object1 = pObject;
            contact->object2 = NULL;
            contact->field_0xc = NULL;
            contact->normal.v[0] = pObject->physics_joint2->hinge_axis3.v[0];
            contact->normal.v[1] = pObject->physics_joint2->hinge_axis3.v[1];
            contact->normal.v[2] = pObject->physics_joint2->hinge_axis3.v[2];
            contact->type = 10;
            pContacts++;
            count++;
        } else {
            count += 3;
            i = 0;
            do {
                contact = pContacts++;
                contact->impulse = 0.f;
                contact->object1 = pObject;
                contact->object2 = NULL;
                contact->field_0xc = NULL;
                contact->r1.v[0] = pObject->physics_joint2->field_0x08.v[0] - pObject->cmpos.v[0];
                contact->r1.v[1] = pObject->physics_joint2->field_0x08.v[1] - pObject->cmpos.v[1];
                contact->r1.v[2] = pObject->physics_joint2->field_0x08.v[2] - pObject->cmpos.v[2];
                contact->normal.v[0] = 0.f;
                contact->normal.v[1] = 0.f;
                contact->normal.v[2] = 0.f;
                contact->normal.v[i] = 1.f;
                contact->type = 10;
                i++;
            } while (i < 3);

            switch (pObject->physics_joint2->type) {
            case eJoint_hinge:
            case eJoint_ball_n_socket:
                break;

            case eJoint_universal:
                contact = pContacts;
                contact->impulse = 0.f;
                contact->object1 = pObject;
                contact->object2 = NULL;
                contact->field_0xc = NULL;
                contact->r1.v[0] = pObject->physics_joint2->field_0x08.v[0] - pObject->cmpos.v[0];
                contact->r1.v[1] = pObject->physics_joint2->field_0x08.v[1] - pObject->cmpos.v[1];
                contact->r1.v[2] = pObject->physics_joint2->field_0x08.v[2] - pObject->cmpos.v[2];
                contact->normal.v[0] = pObject->physics_joint2->hinge_axis2.v[0];
                contact->normal.v[1] = pObject->physics_joint2->hinge_axis2.v[1];
                contact->normal.v[2] = pObject->physics_joint2->hinge_axis2.v[2];
                contact->type = 0xb;
                pContacts++;
                count++;
                break;

            default:
                PhysicsError((tPhysicsError)5, NULL);
            }
        }
    }

    for (other = pObject->child; other != NULL; other = other->next) {
        int child_count;

        child_count = FUN_004b8350(other, pContacts);
        count += child_count;
        pContacts += child_count;
    }
    return count;
}
#endif

#pragma inline_depth(0)
#ifdef C2_USE_ASM
#include "asm/game/physics/0049c0d0_GetObjectNetworkStuff.c"
#else
// FUNCTION: CARMA2_C 0x0049c0d0
int C2_HOOK_FASTCALL GetObjectNetworkStuff(tPhysics_object* pObject, tU8* pBuffer, int pSize) {
    tPhysics_joint* joint;
    br_quat quat;

    joint = pObject->physics_joint1;
    if (joint == NULL) {
        goto check_big;
    }
    switch (joint->type) {
    case 1:
    case 4:
        if ((tU32)pSize < 0xc) {
            return -1;
        }
        pBuffer[0] = (tU8)joint->type;
        pBuffer[1] = pObject->uid;
        *(float*)&pSize = pObject->omega.v[0] * joint->hinge_axis.v[0]
            + pObject->omega.v[1] * joint->hinge_axis.v[1]
            + pObject->omega.v[2] * joint->hinge_axis.v[2];
        if (*(float*)&pSize > 39.2699f) {
            *(float*)&pSize = 39.2699f;
        }
        if (*(float*)&pSize < -39.2699f) {
            *(float*)&pSize = -39.2699f;
        }
        ((tU16*)pBuffer)[1] = (tU16)((*(float*)&pSize + 39.2699f) * 0.0127324f * 65534.f - 0.5f);
        /* x86 +0x8c is transform_matrix; raw offsets shift on x64 */
        BrMatrix34ToQuat(&quat, &pObject->transform_matrix);
        {
            float q = quat.z;
            if (q > 1.0f) {
                q = 1.0f;
            }
            if (q < -1.0f) {
                q = -1.0f;
            }
            ((tU16*)pBuffer)[2] = (tU16)((q + 1.0f) * 0.5f * 65534.f - 0.5f);
        }
        {
            float q = quat.y;
            if (q > 1.0f) {
                q = 1.0f;
            }
            if (q < -1.0f) {
                q = -1.0f;
            }
            ((tU16*)pBuffer)[3] = (tU16)((q + 1.0f) * 0.5f * 65534.f - 0.5f);
        }
        ((tU16*)pBuffer)[4] = QuantizeFloatToInt(quat.z, -1.0f, 1.0f);
        ((tU16*)pBuffer)[5] = QuantizeFloatToInt(quat.w, -1.0f, 1.0f);
        return 0xc;
    case 2:
    case 3:
        if ((tU32)pSize < 0x10) {
            return -1;
        }
        pBuffer[0] = (tU8)joint->type;
        pBuffer[1] = pObject->uid;
        {
            int k;
            br_vector3* v = &pObject->omega; /* x86 +0x74 */
            tU16* out = (tU16*)&pBuffer[2];
            for (k = 0; k < 3; k++) {
                float c = v->v[0];
                if (c > 39.2699f) {
                    c = 39.2699f;
                }
                if (c < -39.2699f) {
                    c = -39.2699f;
                }
                *out++ = (tU16)((c + 39.2699f) * 0.0127324f * 65534.f - 0.5f);
                v = (br_vector3*)((tU8*)v + 4);
            }
        }
        /* x86 +0x8c is transform_matrix; raw offsets shift on x64 */
        BrMatrix34ToQuat(&quat, &pObject->transform_matrix);
        {
            float q = quat.z;
            if (q > 1.0f) {
                q = 1.0f;
            }
            if (q < -1.0f) {
                q = -1.0f;
            }
            ((tU16*)pBuffer)[4] = (tU16)((q + 1.0f) * 0.5f * 65534.f - 0.5f);
        }
        {
            float q = quat.y;
            if (q > 1.0f) {
                q = 1.0f;
            }
            if (q < -1.0f) {
                q = -1.0f;
            }
            ((tU16*)pBuffer)[5] = (tU16)((q + 1.0f) * 0.5f * 65534.f - 0.5f);
        }
        ((tU16*)pBuffer)[6] = QuantizeFloatToInt(quat.z, -1.0f, 1.0f);
        ((tU16*)pBuffer)[7] = QuantizeFloatToInt(quat.w, -1.0f, 1.0f);
        return 0x10;
    default:
        PhysicsError((tPhysicsError)9, "netphys got messed up");
        /* fall through */
    case 0:
check_big:
        if ((tU32)pSize < 0x28) {
            return -1;
        }
        pBuffer[0] = 0;
        pBuffer[1] = pObject->uid;
        {
            int k;
            br_vector3* v = &pObject->omega; /* x86 +0x74 */
            tU16* out = (tU16*)&pBuffer[2];
            for (k = 0; k < 3; k++) {
                float c = v->v[0];
                if (c > 39.2699f) {
                    c = 39.2699f;
                }
                if (c < -39.2699f) {
                    c = -39.2699f;
                }
                *out++ = (tU16)((c + 39.2699f) * 0.0127324f * 65534.f - 0.5f);
                v = (br_vector3*)((tU8*)v + 4);
            }
        }
        {
            /* x86 +0x68/+0x6c/+0x70: the raw bits of the linear velocity */
            ((tU32*)pBuffer)[2] = *(tU32*)&pObject->v.v[0];
            ((tU32*)pBuffer)[3] = *(tU32*)&pObject->v.v[1];
            ((tU32*)pBuffer)[4] = *(tU32*)&pObject->v.v[2];
        }
        BrMatrix34ToQuat(&quat, &pObject->transform_matrix);
        {
            float q = quat.z;
            if (q > 1.0f) {
                q = 1.0f;
            }
            if (q < -1.0f) {
                q = -1.0f;
            }
            ((tU16*)pBuffer)[10] = (tU16)((q + 1.0f) * 0.5f * 65534.f - 0.5f);
        }
        {
            float q = quat.y;
            if (q > 1.0f) {
                q = 1.0f;
            }
            if (q < -1.0f) {
                q = -1.0f;
            }
            ((tU16*)pBuffer)[11] = (tU16)((q + 1.0f) * 0.5f * 65534.f - 0.5f);
        }
        ((tU16*)pBuffer)[12] = QuantizeFloatToInt(quat.z, -1.0f, 1.0f);
        ((tU16*)pBuffer)[13] = QuantizeFloatToInt(quat.w, -1.0f, 1.0f);
        /* transform_matrix + 0x24: the translation row */
        ((tU32*)pBuffer)[7] = *(tU32*)&pObject->transform_matrix.m[3][0];
        ((tU32*)pBuffer)[8] = *(tU32*)&pObject->transform_matrix.m[3][1];
        ((tU32*)pBuffer)[9] = *(tU32*)&pObject->transform_matrix.m[3][2];
        return 0x28;
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/0049c630_SetObjectNetworkStuff.c"
#else
// FUNCTION: CARMA2_C 0x0049c630
int C2_HOOK_FASTCALL SetObjectNetworkStuff(const tU8* pBuffer, tPhysics_object* pObject, int pMode) {
    br_scalar component;
    br_scalar relative_rate;
    br_scalar projection;
    br_quat quat;
    br_vector3 tv;
    register tPhysics_joint* joint;
    register tPhysics_object* parent;
    register br_matrix34* parent_matrix;
    register br_matrix34* matrix;
    int result;

    C2_HOOK_BUG_ON(offsetof(tPhysics_object, v) != 0x68);
    C2_HOOK_BUG_ON(offsetof(tPhysics_object, omega) != 0x74);
    C2_HOOK_BUG_ON(offsetof(tPhysics_object, transform_matrix) != 0x8C);
    C2_HOOK_BUG_ON(offsetof(tPhysics_object, physics_joint1) != 0x188);
    C2_HOOK_BUG_ON(offsetof(tPhysics_object, parent) != 0x228);
    C2_HOOK_BUG_ON(offsetof(tPhysics_joint, hinge_axis) != 0x38);

    if (pObject == NULL) {
        switch (pBuffer[0] & 0xF) {
        case 0:
            return 0x28;
        case 1:
        case 4:
            return 0xC;
        case 2:
        case 3:
            return 0x10;
        default:
            PhysicsError(9, "netphys got messed up");
            return 0;
        }
    }

    parent = pObject->parent;
    if (pMode == 1) {
        matrix = &pObject->actor->t.t.mat;
        parent_matrix = parent != NULL ? &parent->actor->t.t.mat : NULL;
    } else {
        matrix = &pObject->transform_matrix;
        parent_matrix = parent != NULL ? &parent->transform_matrix : NULL;
    }

    switch (pBuffer[0] & 0xF) {
    case 0:
        pObject->omega.v[0] = (br_scalar)((const tU16*)pBuffer)[1] * gFLOAT_0058a40c * gFLOAT_0058a420 - gFLOAT_0058a414;
        pObject->omega.v[1] = (br_scalar)((const tU16*)pBuffer)[2] * gFLOAT_0058a40c * gFLOAT_0058a420 - gFLOAT_0058a414;
        pObject->omega.v[2] = (br_scalar)((const tU16*)pBuffer)[3] * gFLOAT_0058a40c * gFLOAT_0058a420 - gFLOAT_0058a414;
        memcpy(&pObject->v, pBuffer + 8, sizeof(pObject->v));
        quat.x = (br_scalar)((const tU16*)pBuffer)[10] * gFLOAT_0058a40c;
        quat.x = quat.x + quat.x - gFLOAT_0058a3f8;
        quat.y = (br_scalar)((const tU16*)pBuffer)[11] * gFLOAT_0058a40c;
        quat.y = quat.y + quat.y - gFLOAT_0058a3f8;
        quat.z = (br_scalar)((const tU16*)pBuffer)[12] * gFLOAT_0058a40c;
        quat.z = quat.z + quat.z - gFLOAT_0058a3f8;
        quat.w = (br_scalar)((const tU16*)pBuffer)[13] * gFLOAT_0058a40c;
        quat.w = quat.w + quat.w - gFLOAT_0058a3f8;
        BrQuatNormalise(&quat, &quat);
        BrQuatToMatrix34(matrix, &quat);
        memcpy(matrix->m[3], pBuffer + 0x1C, sizeof(matrix->m[3]));
        result = 0x28;
        break;
    case 1:
    case 4:
        quat.x = (br_scalar)((const tU16*)pBuffer)[2] * gFLOAT_0058a40c;
        quat.x = quat.x + quat.x - gFLOAT_0058a3f8;
        quat.y = (br_scalar)((const tU16*)pBuffer)[3] * gFLOAT_0058a40c;
        quat.y = quat.y + quat.y - gFLOAT_0058a3f8;
        quat.z = (br_scalar)((const tU16*)pBuffer)[4] * gFLOAT_0058a40c;
        quat.z = quat.z + quat.z - gFLOAT_0058a3f8;
        quat.w = (br_scalar)((const tU16*)pBuffer)[5] * gFLOAT_0058a40c;
        quat.w = quat.w + quat.w - gFLOAT_0058a3f8;
        BrQuatNormalise(&quat, &quat);
        BrQuatToMatrix34(matrix, &quat);
        BrMatrix34ApplyV(&tv, &parent->omega, parent_matrix);
        BrMatrix34TApplyV(&pObject->omega, &tv, matrix);
        joint = pObject->physics_joint1;
        component = (br_scalar)((const tU16*)pBuffer)[1] * gFLOAT_0058a40c * gFLOAT_0058a420 - gFLOAT_0058a414;
        projection = pObject->omega.v[0] * joint->hinge_axis.v[0]
            + pObject->omega.v[1] * joint->hinge_axis.v[1]
            + pObject->omega.v[2] * joint->hinge_axis.v[2];
        relative_rate = component - projection;
        pObject->omega.v[0] += joint->hinge_axis.v[0] * relative_rate;
        pObject->omega.v[1] += joint->hinge_axis.v[1] * relative_rate;
        pObject->omega.v[2] += joint->hinge_axis.v[2] * relative_rate;
        FUN_0049cb00(pObject, matrix, parent_matrix);
        result = 0xC;
        break;
    case 2:
    case 3:
        pObject->omega.v[0] = (br_scalar)((const tU16*)pBuffer)[1] * gFLOAT_0058a40c * gFLOAT_0058a420 - gFLOAT_0058a414;
        pObject->omega.v[1] = (br_scalar)((const tU16*)pBuffer)[2] * gFLOAT_0058a40c * gFLOAT_0058a420 - gFLOAT_0058a414;
        pObject->omega.v[2] = (br_scalar)((const tU16*)pBuffer)[3] * gFLOAT_0058a40c * gFLOAT_0058a420 - gFLOAT_0058a414;
        quat.x = (br_scalar)((const tU16*)pBuffer)[4] * gFLOAT_0058a40c;
        quat.x = quat.x + quat.x - gFLOAT_0058a3f8;
        quat.y = (br_scalar)((const tU16*)pBuffer)[5] * gFLOAT_0058a40c;
        quat.y = quat.y + quat.y - gFLOAT_0058a3f8;
        quat.z = (br_scalar)((const tU16*)pBuffer)[6] * gFLOAT_0058a40c;
        quat.z = quat.z + quat.z - gFLOAT_0058a3f8;
        quat.w = (br_scalar)((const tU16*)pBuffer)[7] * gFLOAT_0058a40c;
        quat.w = quat.w + quat.w - gFLOAT_0058a3f8;
        BrQuatNormalise(&quat, &quat);
        BrQuatToMatrix34(matrix, &quat);
        FUN_0049cb00(pObject, matrix, parent_matrix);
        result = 0x10;
        break;
    default:
        PhysicsError(9, "netphys got messed up");
        result = pMode;
        break;
    }

    if (pMode == 2) {
        BrMatrix34Copy(&pObject->actor->t.t.mat, matrix);
    }
    return result;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/0049cb00_FUN_0049cb00.c"
#else
// FUNCTION: CARMA2_C 0x0049cb00
void C2_HOOK_FASTCALL FUN_0049cb00(tPhysics_object* pObject, br_matrix34* pMatrix, br_matrix34* pParent_matrix) {
    float fVar1;
    float fVar2;
    float fVar3;
    float fVar4;
    float fVar5;
    float fVar6;
    float fVar9;
    float fVar10;
    float fVar11;
    float fVar12;
    float fVar13;
    float fVar14;
    register tPhysics_joint* joint;
    register tPhysics_object* parent;
    register br_matrix34* matrix;
    register br_matrix34* parent_matrix;
    br_vector3 temp1;
    br_vector3 temp2;

    matrix = pMatrix;
    joint = pObject->physics_joint1;
    fVar9 = joint->field_0x08.v[0] - pObject->cmpos.v[0];
    fVar10 = joint->field_0x08.v[1] - pObject->cmpos.v[1];
    fVar11 = joint->field_0x08.v[2] - pObject->cmpos.v[2];
    fVar1 = pObject->omega.v[2];
    fVar2 = pObject->omega.v[1];
    fVar3 = pObject->omega.v[2];
    fVar4 = pObject->omega.v[1];
    fVar5 = pObject->omega.v[0];
    fVar6 = pObject->omega.v[0];
    temp1.v[0] = fVar1 * fVar10 - fVar2 * fVar11;
    temp1.v[1] = fVar5 * fVar11 - fVar3 * fVar9;
    temp1.v[2] = fVar4 * fVar9 - fVar6 * fVar10;
    BrMatrix34ApplyV(&pObject->v, &temp1, matrix);

    if (pParent_matrix != NULL) {
        parent = pObject->parent;
        parent_matrix = pParent_matrix;

        fVar10 = joint->field_0x14.v[1] - parent->cmpos.v[1];
        fVar9 = joint->field_0x14.v[2] - parent->cmpos.v[2];
        fVar1 = parent->omega.v[2];
        fVar2 = parent->omega.v[1];
        fVar11 = joint->field_0x14.v[0] - parent->cmpos.v[0];
        fVar3 = parent->omega.v[0];
        fVar4 = parent->omega.v[2];
        fVar5 = parent->omega.v[1];
        fVar6 = parent->omega.v[0];
        temp1.v[0] = fVar2 * fVar9 - fVar1 * fVar10;
        temp1.v[1] = fVar4 * fVar11 - fVar3 * fVar9;
        temp1.v[2] = fVar6 * fVar10 - fVar5 * fVar11;
        BrMatrix34ApplyV(&temp2, &temp1, matrix);

        fVar12 = parent->v.v[0] + temp2.v[0];
        fVar13 = parent->v.v[1] + temp2.v[1];
        fVar14 = parent->v.v[2] + temp2.v[2];
        pObject->v.v[0] = fVar12 + pObject->v.v[0];
        pObject->v.v[1] = fVar13 + pObject->v.v[1];
        pObject->v.v[2] = fVar14 + pObject->v.v[2];

        BrMatrix34ApplyV(&temp1, &joint->field_0x08, matrix);
        BrMatrix34ApplyP(&temp2, &joint->field_0x14, parent_matrix);
        matrix->m[3][0] = temp2.v[0] - temp1.v[0];
        matrix->m[3][1] = temp2.v[1] - temp1.v[1];
        matrix->m[3][2] = temp2.v[2] - temp1.v[2];
    } else {
        BrMatrix34ApplyV(&temp1, &joint->field_0x08, matrix);
        matrix->m[3][0] = pObject->field_0x17c.v[0] - temp1.v[0];
        matrix->m[3][1] = pObject->field_0x17c.v[1] - temp1.v[1];
        matrix->m[3][2] = pObject->field_0x17c.v[2] - temp1.v[2];
    }
}
#endif

#pragma inline_depth()

// FUNCTION: CARMA2_HW 0x0049cd00
int C2_HOOK_FASTCALL GetHierarchyNetworkStuff(tPhysics_object* pObject, tU8* pBuffer, int pSize) {
    int size;
    int child_size;
    tPhysics_object* child;
    tU8* child_buffer;

    size = GetObjectNetworkStuff(pObject, pBuffer, pSize);
    if (size < 0) {
        return -1;
    }
    child = pObject->child;

#undef local_48
#undef local_38
#undef local_34
#undef local_30
#undef local_2c
#undef local_28
#undef local_24
#undef local_14
#undef local_10
#undef local_4

    pSize -= size;
    if (child != NULL) {
        *pBuffer |= 0x80;
        for (; child != NULL; child = child->next) {
            child_buffer = pBuffer + size;
            child_size = GetHierarchyNetworkStuff(child, child_buffer, pSize);
            if (child_size < 0) {
                return -1;
            }
            pSize -= child_size;
            size += child_size;
            *child_buffer |= 0x40;
        }
        *child_buffer &= ~0x40;
    }
    return size;
}

#pragma inline_depth(0)
int C2_HOOK_FASTCALL SizeOfObjectNetworkStuff(tPhysics_joint_type pType) {
    switch (pType & 0xf) {
    case eJoint_none:
        return 0x28; // FIXME!
    case eJoint_hinge:
    case eJoint_quick_hinge:
        return 0xc; // FIXME!
    case eJoint_universal:
    case eJoint_ball_n_socket:
        return 0x10; // FIXME!
    default:
        PhysicsError(9, "netphys got messed up");
        return 0;
    }
}
#pragma inline_depth()

// FUNCTION: CARMA2_HW 0x0049ce60
int C2_HOOK_FASTCALL GetHierarchyNetworkSize(tPhysics_object* pObject) {
    int size;
    tPhysics_object* child;

    size = SizeOfObjectNetworkStuff(pObject->physics_joint1 != NULL ? pObject->physics_joint1->type : eJoint_none);
    for (child = pObject->child; child != NULL; child = child->next) {
        size += GetHierarchyNetworkSize(child);
    }
    return size;
}
// FUNCTION: CARMA2_HW 0x004225b0
void C2_HOOK_FASTCALL DrMatrix34ApplyLPInverse(br_vector3* dest, const br_vector3* source, const br_matrix34* matrix) {
    br_vector3 relative;

    BrVector3Sub(&relative, source, (br_vector3*)matrix->m[3]);
    BrMatrix34TApplyV(dest, &relative, matrix);
}

// FUNCTION: CARMA2_HW 0x004c5e70
void C2_HOOK_FASTCALL FreeShape(void* pData) {
    BrMemFree(pData);
}

// FUNCTION: CARMA2_HW 0x004c5e80
void C2_HOOK_FASTCALL FreeShapeList(tPhysics_shape *pShape) {
    if (pShape->common.next != NULL) {
        FreeShapeList(pShape->common.next);
    }
    BrMemFree(pShape);
}

// FUNCTION: CARMA2_HW 0x004c5ea0
void C2_HOOK_FASTCALL FreePhysicsJoint(tPhysics_joint* pJoint) {
    BrMemFree(pJoint);
}

// GetBoundsFromPointList

// FillInShape

// UpdateCollisionObject

// PhysicsError

// PhysicsWarning

// PhysicsSetErrorHandler

// FUNCTION: CARMA2_HW 0x004b8cf0
void C2_HOOK_FASTCALL FUN_004b8cf0(tPhysics_object* pObject) {
    tPhysics_quick_hinge_data* qh1;
    tPhysics_quick_hinge_data* qh2;
    int i;
    tCollision_contact* row_ptrs[3];
    float rhs[3];
    float sol[3];
    float mat_3x3[9];
    union {
        tCollision_contact contact;
        tPhysics_joint_data joint;
    } rows[3];
    tPhysics_object* pObject2;
    tPhysics_object* pOther;

    pObject2 = pObject->field_0x230;
    pOther = pObject->field_0x1e4->partner;
    if (pOther != pObject2) {
        pObject2 = pObject;
        pObject = pOther;
    }
    CreateJointForce(pObject, pObject2, (tPhysics_joint_force*)&rows[0].contact, &pObject->physics_joint1->hinge_axis);
    CreateJointTorque(pObject, pObject2, (tPhysics_joint_force*)&rows[1].joint, &pObject->physics_joint1->hinge_axis2);
    CreateJointTorque(pObject, pObject2, (tPhysics_joint_force*)&rows[2].joint, &pObject->physics_joint1->hinge_axis3);
    for (i = 0; i < 3; i++) {
        row_ptrs[i] = &rows[i].contact;
    }
    qh1 = pObject->field_0x1e4;
    qh2 = pObject2->field_0x1e4;
    pObject->field_0x1e4 = NULL;
    pObject2->field_0x1e4 = NULL;
    FUN_004bf490(mat_3x3, 3, row_ptrs, 3);
    FUN_004be350((float*)&qh1->mat1, mat_3x3);
    FUN_004b77b0(rhs, (tPhysics_joint_data**)row_ptrs, 3);
    BrMatrix34ApplyV((br_vector3*)sol, (br_vector3*)rhs, &qh1->mat1);
    for (i = 0; i < 3; i++) {
        FUN_004b7960(&rows[i].joint, sol[i]);
    }
    pObject->field_0x1e4 = qh1;
    pObject2->field_0x1e4 = qh2;
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004bf490_FUN_004bf490.c"
#else
// FUNCTION: CARMA2_C 0x004bf490
void C2_HOOK_FASTCALL FUN_004bf490(float* pDestination, int pStride, tCollision_contact** pRows, int pCount) {
  /* Keep each four-byte stack slot addressable for contiguous vector outputs. */
  union { int i[62]; float f[62]; } local_storage;
#define local_dc local_storage.f[7]
#define local_d8 local_storage.f[8]
#define local_d4 local_storage.f[9]
#define local_d0 local_storage.f[10]
#define local_cc local_storage.f[11]
#define local_c8 local_storage.f[12]
#define local_c4 local_storage.f[13]
#define local_c0 local_storage.f[14]
#define local_bc local_storage.f[15]
#define local_b8 local_storage.f[16]
#define local_b4 local_storage.f[17]
#define local_b0 local_storage.f[18]
#define local_ac local_storage.f[19]
#define local_a8 local_storage.f[20]
#define local_a4 local_storage.f[21]
#define local_a0 local_storage.f[22]
#define local_9c local_storage.f[23]
#define local_98 local_storage.f[24]
#define local_94 local_storage.f[25]
#define local_90 local_storage.f[26]
#define local_8c local_storage.f[27]
#define local_88 local_storage.f[28]
#define local_84 local_storage.f[29]
#define local_80 local_storage.f[30]
#define local_78 local_storage.i[32]
#define local_74 local_storage.i[33]
#define local_70 local_storage.i[34]
#define local_60 local_storage.f[38]
#define local_5c local_storage.f[39]
#define local_58 local_storage.f[40]
#define local_54 local_storage.f[41]
#define local_50 local_storage.f[42]
#define local_4c local_storage.f[43]
#define local_48 local_storage.f[44]
#define local_44 local_storage.f[45]
#define local_40 local_storage.f[46]
#define local_3c local_storage.f[47]
#define local_38 local_storage.f[48]
#define local_34 local_storage.f[49]
#define local_30 local_storage.f[50]
#define local_2c local_storage.f[51]
#define local_28 local_storage.f[52]
#define local_24 local_storage.f[53]
#define local_20 local_storage.f[54]
#define local_1c local_storage.f[55]
#define local_18 local_storage.f[56]
#define local_14 local_storage.f[57]
#define local_10 local_storage.f[58]
#define local_c local_storage.f[59]
#define local_8 local_storage.f[60]
#define local_4 local_storage.f[61]
  tCollision_contact* row;
  tCollision_contact* r;
  tCollision_contact** ppRow;
  float fVar2;
  tPhysics_object* partner1;
  tPhysics_object* partner2;
  tPhysics_object* o1;
  tPhysics_object* o2;
  float *pfVar4;
  float *pfVar6;
  int iVar7;
  int inner_cnt;

  local_74 = 0;
  local_78 = pStride;
  if (0 < pCount) {
    do {
      iVar7 = local_74;
      row = pRows[local_74];
      o2 = row->object2;
      o1 = row->object1;
      if ((o2 != NULL) && (row->type == 0xe)) {
        o2 = NULL;
      }
      if (row->type == 0xb) {
        o2 = row->object2;
        partner1 = FUN_004be550((br_vector3*)&local_c4, (br_vector3*)&local_48, (br_vector3*)&local_94, (br_vector3*)&local_30, &row->normal, o1);
        partner2 = NULL;
        if (o2 != NULL) {
          partner2 = FUN_004be550((br_vector3*)&local_a0, (br_vector3*)&local_18, (br_vector3*)&local_b8, (br_vector3*)&local_3c, &row->field_0x38, o2);
        }
        if (-1 < iVar7) {
          pfVar6 = pDestination + iVar7 * local_78;
          pfVar4 = pDestination + iVar7;
          inner_cnt = iVar7 + 1;
          ppRow = pRows;
          do {
            r = *ppRow;
            if (r->type == 0xb) {
              if (r->object1 == o1) {
                *pfVar4 = r->normal.v[0] * local_c4 +
                          r->normal.v[1] * local_c0 + r->normal.v[2] * local_bc;
              }
              else if (r->object2 == o1) {
                *pfVar4 = -(r->field_0x38.v[2] * local_bc +
                           r->field_0x38.v[0] * local_c4 + r->field_0x38.v[1] * local_c0);
              }
              else {
                *pfVar4 = 0.0;
              }
              if (partner1 != NULL) {
                if (r->object1 == partner1) {
                  fVar2 = r->normal.v[0] * local_94 +
                          r->normal.v[1] * local_90 + r->normal.v[2] * local_8c
                          + *pfVar4;
                }
                else {
                  if (r->object2 != partner1) goto LAB_004bf646;
                  fVar2 = *pfVar4 - (r->field_0x38.v[2] * local_8c +
                                    r->field_0x38.v[0] * local_94 +
                                    r->field_0x38.v[1] * local_90);
                }
                *pfVar4 = fVar2;
              }
LAB_004bf646:
              if (o2 != NULL) {
                if (r->object1 == o2) {
                  fVar2 = *pfVar4 - (r->normal.v[0] * local_a0 +
                                    r->normal.v[1] * local_9c +
                                    r->normal.v[2] * local_98);
LAB_004bf6a6:
                  *pfVar4 = fVar2;
                }
                else if (r->object2 == o2) {
                  fVar2 = r->field_0x38.v[2] * local_98 +
                          r->field_0x38.v[0] * local_a0 + r->field_0x38.v[1] * local_9c
                          + *pfVar4;
                  goto LAB_004bf6a6;
                }
                if (partner2 != NULL) {
                  if (r->object1 == partner2) {
                    *pfVar4 = *pfVar4 - (r->normal.v[0] * local_b8 +
                                        r->normal.v[1] * local_b4 +
                                        r->normal.v[2] * local_b0);
                  }
                  else if (r->object2 == partner2) {
                    *pfVar4 = r->field_0x38.v[2] * local_b0 +
                              r->field_0x38.v[0] * local_b8 +
                              r->field_0x38.v[1] * local_b4 + *pfVar4;
                  }
                }
              }
            }
            else {
              if (r->object1 == o1) {
                *pfVar4 = r->normal.v[0] *
                          ((r->r1.v[2] * local_c0 -
                           r->r1.v[1] * local_bc) + local_48) +
                          r->normal.v[2] *
                          ((r->r1.v[1] * local_c4 -
                           r->r1.v[0] * local_c0) + local_40) +
                          r->normal.v[1] *
                          ((r->r1.v[0] * local_bc -
                           r->r1.v[2] * local_c4) + local_44);
              }
              else if (r->object2 == o1) {
                *pfVar4 = -(r->field_0x38.v[2] *
                            ((r->r2.v[1] * local_c4 -
                             r->r2.v[0] * local_c0) + local_40) +
                           r->field_0x38.v[1] *
                           ((r->r2.v[0] * local_bc -
                            r->r2.v[2] * local_c4) + local_44) +
                           r->field_0x38.v[0] *
                           ((r->r2.v[2] * local_c0 -
                            r->r2.v[1] * local_bc) + local_48));
              }
              else {
                *pfVar4 = 0.0;
              }
              if (partner1 != NULL) {
                if (r->object1 == partner1) {
                  fVar2 = r->normal.v[0] *
                          ((r->r1.v[2] * local_90 -
                           r->r1.v[1] * local_8c) + local_30) +
                          r->normal.v[2] *
                          ((r->r1.v[1] * local_94 -
                           r->r1.v[0] * local_90) + local_28) +
                          r->normal.v[1] *
                          ((r->r1.v[0] * local_8c -
                           r->r1.v[2] * local_94) + local_2c) + *pfVar4;
                }
                else {
                  if (r->object2 != partner1) goto LAB_004bf981;
                  fVar2 = *pfVar4 - (r->field_0x38.v[2] *
                                     ((r->r2.v[1] * local_94 -
                                      r->r2.v[0] * local_90) + local_28) +
                                    r->field_0x38.v[1] *
                                    ((r->r2.v[0] * local_8c -
                                     r->r2.v[2] * local_94) + local_2c) +
                                    r->field_0x38.v[0] *
                                    ((r->r2.v[2] * local_90 -
                                     r->r2.v[1] * local_8c) + local_30));
                }
                *pfVar4 = fVar2;
              }
LAB_004bf981:
              if (o2 == NULL) goto LAB_004bfbea;
              if (r->object1 == o2) {
                fVar2 = *pfVar4 - (r->normal.v[0] *
                                   ((r->r1.v[2] * local_9c -
                                    r->r1.v[1] * local_98) + local_18) +
                                  r->normal.v[2] *
                                  ((r->r1.v[1] * local_a0 -
                                   r->r1.v[0] * local_9c) + local_10) +
                                  r->normal.v[1] *
                                  ((r->r1.v[0] * local_98 -
                                   r->r1.v[2] * local_a0) + local_14));
LAB_004bfaae:
                *pfVar4 = fVar2;
              }
              else if (r->object2 == o2) {
                fVar2 = r->field_0x38.v[2] *
                        ((r->r2.v[1] * local_a0 - r->r2.v[0] * local_9c)
                        + local_10) +
                        r->field_0x38.v[1] *
                        ((r->r2.v[0] * local_98 - r->r2.v[2] * local_a0)
                        + local_14) +
                        r->field_0x38.v[0] *
                        ((r->r2.v[2] * local_9c - r->r2.v[1] * local_98)
                        + local_18) + *pfVar4;
                goto LAB_004bfaae;
              }
              if (partner2 != NULL) {
                if (r->object1 == partner2) {
                  fVar2 = *pfVar4 - (r->normal.v[0] *
                                     ((r->r1.v[2] * local_b4 -
                                      r->r1.v[1] * local_b0) + local_3c) +
                                    r->normal.v[2] *
                                    ((r->r1.v[1] * local_b8 -
                                     r->r1.v[0] * local_b4) + local_34) +
                                    r->normal.v[1] *
                                    ((r->r1.v[0] * local_b0 -
                                     r->r1.v[2] * local_b8) + local_38));
                }
                else {
                  if (r->object2 != partner2) goto LAB_004bfbea;
                  fVar2 = r->field_0x38.v[2] *
                          ((r->r2.v[1] * local_b8 -
                           r->r2.v[0] * local_b4) + local_34) +
                          r->field_0x38.v[1] *
                          ((r->r2.v[0] * local_b0 -
                           r->r2.v[2] * local_b8) + local_38) +
                          r->field_0x38.v[0] *
                          ((r->r2.v[2] * local_b4 -
                           r->r2.v[1] * local_b0) + local_3c) + *pfVar4;
                }
                *pfVar4 = fVar2;
              }
            }
LAB_004bfbea:
            ppRow++;
            *pfVar6 = *pfVar4;
            pfVar4 = pfVar4 + local_78;
            pfVar6 = pfVar6 + 1;
            inner_cnt--;
            iVar7 = local_74;
          } while (inner_cnt != 0);
        }
      }
      else {
        SetUpForce(&local_d0, &local_60, row->r1.v, row->normal.v, o1);
        if (o1->field_0x1e4 == NULL) {
          partner1 = NULL;
        }
        else {
          partner1 = FUN_004becf0((br_vector3*)&local_d0, (br_vector3*)&local_60, (br_vector3*)&local_ac, (br_vector3*)&local_24, o1);
        }
        partner2 = NULL;
        if (o2 != NULL) {
          SetUpForce(&local_dc, &local_54, row->r2.v, row->field_0x38.v, o2);
          if (o2->field_0x1e4 != NULL) {
            partner2 = FUN_004becf0((br_vector3*)&local_dc, (br_vector3*)&local_54, (br_vector3*)&local_88, (br_vector3*)&local_c, o2);
          }
        }
        if (-1 < iVar7) {
          pfVar6 = pDestination + local_74 * local_78;
          pfVar4 = pDestination + local_74;
          local_70 = local_74 + 1;
          ppRow = pRows;
          do {
            *pfVar4 = 0.0;
            r = *ppRow;
            if (r->type == 0xb) {
              if (r->object1 == o1) {
                fVar2 = r->normal.v[2] * local_c8 +
                        r->normal.v[1] * local_cc + r->normal.v[0] * local_d0;
LAB_004bfd67:
                *pfVar4 = fVar2;
              }
              else if (r->object2 == o1) {
                fVar2 = -(r->field_0x38.v[1] * local_cc +
                         r->field_0x38.v[0] * local_d0 + r->field_0x38.v[2] * local_c8);
                goto LAB_004bfd67;
              }
              if (o2 != NULL) {
                if (r->object1 == o2) {
                  fVar2 = *pfVar4 - (r->normal.v[2] * local_d4 +
                                    r->normal.v[1] * local_d8 +
                                    r->normal.v[0] * local_dc);
                }
                else {
                  if (r->object2 != o2) goto LAB_004bfdc5;
                  fVar2 = r->field_0x38.v[1] * local_d8 +
                          r->field_0x38.v[0] * local_dc + r->field_0x38.v[2] * local_d4
                          + *pfVar4;
                }
                *pfVar4 = fVar2;
              }
LAB_004bfdc5:
              if (partner1 != NULL) {
                if (r->object1 == partner1) {
                  fVar2 = r->normal.v[2] * local_a4 +
                          r->normal.v[1] * local_a8 + r->normal.v[0] * local_ac
                          + *pfVar4;
                }
                else {
                  if (r->object2 != partner1) goto LAB_004bfe25;
                  fVar2 = *pfVar4 - (r->field_0x38.v[1] * local_a8 +
                                    r->field_0x38.v[0] * local_ac +
                                    r->field_0x38.v[2] * local_a4);
                }
                *pfVar4 = fVar2;
              }
LAB_004bfe25:
              if (partner2 != NULL) {
                if (r->object1 == partner2) {
                  *pfVar4 = *pfVar4 - (r->normal.v[2] * local_80 +
                                      r->normal.v[1] * local_84 +
                                      r->normal.v[0] * local_88);
                }
                else if (r->object2 == partner2) {
                  *pfVar4 = r->field_0x38.v[1] * local_84 +
                            r->field_0x38.v[0] * local_88 +
                            r->field_0x38.v[2] * local_80 + *pfVar4;
                }
              }
            }
            else {
              if (r->object1 == o1) {
                fVar2 = r->normal.v[1] *
                        ((r->r1.v[0] * local_c8 - r->r1.v[2] * local_d0)
                        + local_5c) +
                        r->normal.v[2] *
                        ((r->r1.v[1] * local_d0 - r->r1.v[0] * local_cc)
                        + local_58) +
                        r->normal.v[0] *
                        ((r->r1.v[2] * local_cc - r->r1.v[1] * local_c8)
                        + local_60);
LAB_004bffd0:
                *pfVar4 = fVar2;
              }
              else if ((r->object2 == o1) && (r->type != 0xe)) {
                fVar2 = -(r->field_0x38.v[0] *
                          ((r->r2.v[2] * local_cc -
                           r->r2.v[1] * local_c8) + local_60) +
                         r->field_0x38.v[1] *
                         ((r->r2.v[0] * local_c8 - r->r2.v[2] * local_d0)
                          + local_5c) +
                         r->field_0x38.v[2] *
                         ((r->r2.v[1] * local_d0 - r->r2.v[0] * local_cc)
                          + local_58));
                goto LAB_004bffd0;
              }
              if (o2 != NULL) {
                if (r->object1 == o2) {
                  fVar2 = *pfVar4 - (r->normal.v[1] *
                                     ((r->r1.v[0] * local_d4 -
                                      r->r1.v[2] * local_dc) + local_50) +
                                    r->normal.v[2] *
                                    ((r->r1.v[1] * local_dc -
                                     r->r1.v[0] * local_d8) + local_4c) +
                                    r->normal.v[0] *
                                    ((r->r1.v[2] * local_d8 -
                                     r->r1.v[1] * local_d4) + local_54));
                }
                else {
                  if ((r->object2 != o2) || (r->type == 0xe))
                  goto LAB_004c0107;
                  fVar2 = r->field_0x38.v[0] *
                          ((r->r2.v[2] * local_d8 -
                           r->r2.v[1] * local_d4) + local_54) +
                          r->field_0x38.v[1] *
                          ((r->r2.v[0] * local_d4 -
                           r->r2.v[2] * local_dc) + local_50) +
                          r->field_0x38.v[2] *
                          ((r->r2.v[1] * local_dc -
                           r->r2.v[0] * local_d8) + local_4c) + *pfVar4;
                }
                *pfVar4 = fVar2;
              }
LAB_004c0107:
              if (partner1 != NULL) {
                if (r->object1 == partner1) {
                  fVar2 = r->normal.v[1] *
                          ((r->r1.v[0] * local_a4 -
                           r->r1.v[2] * local_ac) + local_20) +
                          r->normal.v[2] *
                          ((r->r1.v[1] * local_ac -
                           r->r1.v[0] * local_a8) + local_1c) +
                          r->normal.v[0] *
                          ((r->r1.v[2] * local_a8 -
                           r->r1.v[1] * local_a4) + local_24) + *pfVar4;
                }
                else {
                  if (r->object2 != partner1) goto LAB_004c0234;
                  fVar2 = *pfVar4 - (r->field_0x38.v[0] *
                                     ((r->r2.v[2] * local_a8 -
                                      r->r2.v[1] * local_a4) + local_24) +
                                    r->field_0x38.v[1] *
                                    ((r->r2.v[0] * local_a4 -
                                     r->r2.v[2] * local_ac) + local_20) +
                                    r->field_0x38.v[2] *
                                    ((r->r2.v[1] * local_ac -
                                     r->r2.v[0] * local_a8) + local_1c));
                }
                *pfVar4 = fVar2;
              }
LAB_004c0234:
              if (partner2 != NULL) {
                if (r->object1 == partner2) {
                  fVar2 = *pfVar4 - (r->normal.v[1] *
                                     ((r->r1.v[0] * local_80 -
                                      r->r1.v[2] * local_88) + local_8) +
                                    r->normal.v[2] *
                                    ((r->r1.v[1] * local_88 -
                                     r->r1.v[0] * local_84) + local_4) +
                                    r->normal.v[0] *
                                    ((r->r1.v[2] * local_84 -
                                     r->r1.v[1] * local_80) + local_c));
                }
                else {
                  if (r->object2 != partner2) goto LAB_004c0388;
                  fVar2 = r->field_0x38.v[0] *
                          ((r->r2.v[2] * local_84 -
                           r->r2.v[1] * local_80) + local_c) +
                          r->field_0x38.v[1] *
                          ((r->r2.v[0] * local_80 -
                           r->r2.v[2] * local_88) + local_8) +
                          r->field_0x38.v[2] *
                          ((r->r2.v[1] * local_88 -
                           r->r2.v[0] * local_84) + local_4) + *pfVar4;
                }
                *pfVar4 = fVar2;
              }
            }
LAB_004c0388:
            *pfVar6 = *pfVar4;
            ppRow++;
            pfVar6 = pfVar6 + 1;
            pfVar4 = pfVar4 + local_78;
            local_70 = local_70 + -1;
            iVar7 = local_74;
          } while (local_70 != 0);
        }
      }
      local_74 = iVar7 + 1;
    } while (local_74 < pCount);
  }
  return;
}
#endif

#undef local_e0
#undef local_dc
#undef local_d8
#undef local_d4
#undef local_d0
#undef local_cc
#undef local_c8
#undef local_c4
#undef local_c0
#undef local_bc
#undef local_b8
#undef local_b4
#undef local_b0
#undef local_ac
#undef local_a8
#undef local_a4
#undef local_a0
#undef local_9c
#undef local_98
#undef local_94
#undef local_90
#undef local_8c
#undef local_88
#undef local_84
#undef local_80
#undef local_7c
#undef local_78
#undef local_74
#undef local_70
#undef local_6c
#undef local_68
#undef local_64
#undef local_60
#undef local_5c
#undef local_58
#undef local_54
#undef local_50
#undef local_4c
#undef local_48
#undef local_44
#undef local_40
#undef local_3c
#undef local_38
#undef local_34
#undef local_30
#undef local_2c
#undef local_28
#undef local_24
#undef local_20
#undef local_1c
#undef local_18
#undef local_14
#undef local_10
#undef local_c
#undef local_8
#undef local_4
#pragma auto_inline(on)

// RepositionAndOrientateChildren

// PhysicsAddObject

// PhysicsAddObjectList

// PhysicsRemoveObject

// PhysicsObjectRecurse

// PhysicsObjectRecurseChildren

// InitPhysicsWorkspace

// FindFacesInBox

// GetFrictionFromFace

// DoPhysicsError

// ResetMan2

// SetUpTestObjects

// ResetObjectList

// ResetMan

void C2_HOOK_FASTCALL ResetMan2(tPhysics_object* pObject);

// FUNCTION: CARMA2_HW 0x004b5ab0
void C2_HOOK_FASTCALL ResetMan(void) {
    if (gUnknown_006923d8 == NULL) {
        return;
    }
    BrMatrix34Translate(&gUnknown_006923d8->transform_matrix, -54.0f, 7.1325f, -155.0f);
    gUnknown_006923d8->disable_move_rotate = 1;
    BrVector3SetFloat(&gUnknown_006923d8->v, 0.f, 0.f, 0.f);
    BrVector3SetFloat(&gUnknown_006923d8->omega, 0.f, 0.f, 0.f);
    BrVector3SetFloat(&gUnknown_006923d8->rotate_omega, 0.f, 0.f, 0.f);
    BrVector3SetFloat(&gUnknown_006923d8->velocity_car_space, 0.f, 0.f, 0.f);
    ResetMan2(gUnknown_006923d8->child);
    PositionChildren(gUnknown_006923d8);
}

// FUNCTION: CARMA2_HW 0x004b5c00
void C2_HOOK_FASTCALL ResetMan2(tPhysics_object* pObject) {

    while (pObject != NULL) {
        BrMatrix34Translate(&pObject->transform_matrix, 0.f, 0.f, 0.f);
        BrVector3SetFloat(&pObject->v, 0.f, 0.f, 0.f);
        BrVector3SetFloat(&pObject->omega, 0.f, 0.f, 0.f);
        BrVector3SetFloat(&pObject->rotate_omega, 0.f, 0.f, 0.f);
        BrVector3SetFloat(&pObject->velocity_car_space, 0.f, 0.f, 0.f);
        pObject->disable_move_rotate = 1;
        if (pObject->child != NULL) {
            ResetMan2(pObject->child);
        }
        pObject = pObject->next;
    }
}

// FUNCTION: CARMA2_HW 0x004b5ca0
void C2_HOOK_FASTCALL InitPhysics(void) {
    PhysicsSetErrorHandler(DoPhysicsError);
    InitPhysicsWorkspace(gTemporary_physics_render_buffer, (int)sizeof(gTemporary_physics_render_buffer));
}

// PointOutOfSightNotAR

// CalcCollObjIDFromCarSpec

// CalcCollObjID

// GetCarSpecFromCollObjID

// GetCollObjFromID

// FUNCTION: CARMA2_HW 0x004b7220
void C2_HOOK_FASTCALL PHILSetObjectMatrix(tPhysics_object* pObject, br_matrix34* pMat) {
    BrMatrix34Copy(&pObject->transform_matrix, pMat);
    BrMatrix34Copy(&pObject->actor->t.t.mat, pMat);
}

/* Physics helpers ported from the reference decompilation. */
#pragma auto_inline(off)
void C2_HOOK_FASTCALL FUN_004b73a0(tPhysics_object* pObject, const br_matrix34* pParent_matrix, const br_matrix34* pRoot_matrix);

// FUNCTION: CARMA2_HW 0x0041e570
void C2_HOOK_FASTCALL FUN_0041e570(void) {
}

// FUNCTION: CARMA2_HW 0x00421fd0
tCollision_shape_polyhedron_data* C2_HOOK_FASTCALL FUN_00421fd0(int pCount_points) {
    tCollision_shape_polyhedron_data* result;
    int count_minus_two;
    int count_plus_two;
    int count_edges;

    count_minus_two = pCount_points - 2;
    count_plus_two = pCount_points + 2;
    count_edges = count_minus_two * 3;
#ifdef __vita__
    result = BrMemAllocate(sizeof(*result) + pCount_points * sizeof(br_vector3)
        + count_edges * sizeof(tPolyhedron_edge_indexes) + 2 * count_minus_two * sizeof(br_vector4) + 3, 0x80);
#else
    result = BrMemAllocate(2 * (count_edges + count_minus_two * 16 + count_plus_two * 6), 0x80);
#endif
    if (result == NULL) {
        return NULL;
    }
    result->points = (br_vector3*)((tU8*)result + sizeof(*result));
    result->count_points = 0;
    result->count_edges = 0;
    result->edges = (tPolyhedron_edge_indexes*)(result->points + pCount_points);
    result->count_planes = 0;
    result->planes = (br_vector4*)(result->edges + count_edges);
#ifdef __vita__
    result->planes = (br_vector4*)(((uintptr_t)result->planes + 3) & ~(uintptr_t)3);
#endif
    return result;
}

#ifdef C2_USE_ASM
#include "asm/game/physics/00422400_FUN_00422400.c"
#else
// FUNCTION: CARMA2_C 0x00422400
tPhysicsError C2_HOOK_FASTCALL FUN_00422400(tCollision_shape_polyhedron_data* pPolyhedron, int* pVertex_indices, br_model* pModel, int pCount_vertices) {
    int i;
    int result;

    if (pCount_vertices < pModel->nvertices) {
        result = FUN_00422030(pModel, pCount_vertices, pVertex_indices);
        if (result != ePhysicsError_Ok) {
            return result;
        }
        pPolyhedron->count_points = pCount_vertices;
        if (pCount_vertices > 0) {
            for (i = 0; i < pCount_vertices; i++) {
                pPolyhedron->points[i].v[0] = pModel->vertices[pVertex_indices[i]].p.v[0];
                pPolyhedron->points[i].v[1] = pModel->vertices[pVertex_indices[i]].p.v[1];
                pPolyhedron->points[i].v[2] = pModel->vertices[pVertex_indices[i]].p.v[2];
            }
            return ConvexHull3D(pPolyhedron);
        }
    } else {
        pPolyhedron->count_points = pModel->nvertices;
        for (i = 0; i < pModel->nvertices; i++) {
            pVertex_indices[i] = i;
            pPolyhedron->points[i].v[0] = pModel->vertices[i].p.v[0];
            pPolyhedron->points[i].v[1] = pModel->vertices[i].p.v[1];
            pPolyhedron->points[i].v[2] = pModel->vertices[i].p.v[2];
        }
    }
    return ConvexHull3D(pPolyhedron);
}
#endif

// FUNCTION: CARMA2_HW 0x00422500
int C2_HOOK_FASTCALL FUN_00422500(tCollision_shape_polyhedron_data* pPolyhedron, br_model* pModel, int pMin_point_count, int pMax_point_count, int* pVertex_indices) {
    int result;
    int count_points;
    int point_count;

    if (pModel == NULL) {
        return 5;
    }
    if (pMax_point_count < 3) {
        return 6;
    }
    if (pMax_point_count > (int)pModel->nvertices) {
        pMax_point_count = pModel->nvertices;
    }
    if (pMin_point_count < 3) {
        pMin_point_count = 3;
    } else if (pMin_point_count > pMax_point_count) {
        pMin_point_count = pMax_point_count;
    }
    point_count = pMax_point_count;
    result = FUN_00422400(pPolyhedron, pVertex_indices, pModel, point_count);
    count_points = pPolyhedron->count_points;
    while (count_points != 0
            && ((result == 0 || result == 2)
                && (point_count = point_count * pMin_point_count / count_points, count_points != pMin_point_count))
            && point_count < pMax_point_count) {
        result = FUN_00422400(pPolyhedron, pVertex_indices, pModel, point_count);
        count_points = pPolyhedron->count_points;
    }
    return result;
}

// FUNCTION: CARMA2_HW 0x00428cf0
int C2_HOOK_FASTCALL CopyPhysicsJointData(tPhysics_joint_data* pDestination, int pDestination_index, const tPhysics_joint_data* pSource, int pCount) {
    int i;

    for (i = 0; i < pCount && pDestination_index < 40; i++) {
        if (pSource[i].field_0x5c != 9) {
            memcpy(&pDestination[pDestination_index], &pSource[i], sizeof(*pSource));
            pDestination_index++;
        }
    }
    return pDestination_index;
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004bc190_FUN_004bc190.c"
#else
// FUNCTION: CARMA2_C 0x004bc190
void C2_HOOK_FASTCALL FUN_004bc190(tCollision_contact** pObject_list, float* pVectors, int pCount, tWorld_callbacks* pUnused) {
  tCollision_contact **piVar1;
  float *pfVar2;
  float *pfVar3;
  double fVar4;
  float fVar5;
  tPhysics_object* o1;
  tPhysics_object* o2;
  tPhysics_joint* j1;
  tPhysics_joint* j2;
  tPhysics_joint* j;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  tCollision_contact* row;
  int step;
  float *pfVar15;
  float *pfVar16;
  tCollision_contact **piVar17;
  float *pfVar18;
  tCollision_contact **piVar19;
  tCollision_contact **local_a0;
  float *local_9c;
  int local_98;
  int local_90;
  br_vector3 local_60;
  float local_48;
  br_vector3 local_3c;
  br_vector3 local_24;
  float local_20;
  br_matrix34 local_matrix;

  (void)pUnused;
  local_98 = 0;
  local_90 = 0;
  if (0 < pCount) {
    do {
      piVar1 = pObject_list + local_98;
      o1 = pObject_list[local_98]->object1;
      if ((o1->child != NULL) && (local_98 < pCount)) {
        pfVar2 = pVectors + local_98;
        pfVar3 = pVectors + 2 + local_98;
        piVar17 = pObject_list + 2 + local_98;
        pfVar15 = pVectors + local_98 + 1;
        piVar19 = pObject_list + local_98 + 1;
        pfVar16 = pfVar15;
        pfVar18 = pfVar2;
        local_a0 = piVar1;
        local_9c = pfVar3;
        do {
          row = *local_a0;
          if ((row->object2 == o1) &&
             (o1->rotate_omega.v[2] * o1->rotate_omega.v[2] +
              o1->rotate_omega.v[1] * o1->rotate_omega.v[1] +
              o1->rotate_omega.v[0] * o1->rotate_omega.v[0] <
              o1->omega.v[2] * o1->omega.v[2] +
              o1->omega.v[1] * o1->omega.v[1] +
              o1->omega.v[0] * o1->omega.v[0])) {
            o2 = row->object1;
            j1 = o1->physics_joint1;
            j2 = o2->physics_joint1;
            fVar10 = j1->field_0x08.v[0] - j2->field_0x14.v[0];
            fVar11 = j1->field_0x08.v[1] - j2->field_0x14.v[1];
            fVar12 = j1->field_0x08.v[2] - j2->field_0x14.v[2];
            fVar4 = sqrt(fVar12 * fVar12 + fVar11 * fVar11 + fVar10 * fVar10);
            fVar10 = fVar10 / fVar4;
            fVar11 = fVar11 / fVar4;
            fVar12 = fVar12 / fVar4;
            fVar4 = o1->M * gDOUBLE_0058a7f0;
            if (fVar4 <= *pfVar3 * fVar12 + *pfVar2 * fVar10 + *pfVar15 * fVar11) {
              tCollision_contact* r1 = *piVar19;
              tCollision_contact* r2 = *piVar17;
              if (fVar4 <= (r2->normal.v[2] * fVar12 +
                           r2->normal.v[0] * fVar10 + r2->normal.v[1] * fVar11) *
                           *local_9c +
                           *pfVar16 *
                           (r1->normal.v[2] * fVar12 +
                           r1->normal.v[0] * fVar10 + r1->normal.v[1] * fVar11) +
                           *pfVar18 *
                           (row->normal.v[1] * fVar11 +
                           row->normal.v[0] * fVar10 + row->normal.v[2] * fVar12))
              {
                local_20 = sqrt(o1->omega.v[2] * o1->omega.v[2] +
                                 o1->omega.v[1] * o1->omega.v[1] +
                                 o1->omega.v[0] * o1->omega.v[0]);
                local_3c.v[0] = o1->omega.v[0] / local_20;
                local_3c.v[1] = o1->omega.v[1] / local_20;
                local_3c.v[2] = o1->omega.v[2] / local_20;
                BrMatrix34Rotate(&local_matrix, (br_angle)(local_20 * gFLOAT_0058a7f8 * gDOUBLE_0058a770), &local_3c);
                local_24.v[0] = fVar10;
                local_24.v[1] = fVar11;
                local_24.v[2] = fVar12;
                BrMatrix34ApplyV(&local_60, &local_24, &local_matrix);
                fVar4 = *pfVar2;
                fVar5 = *pfVar15;
                local_48 = *pfVar3;
                fVar13 = sqrt(local_48 * local_48 + fVar5 * fVar5 + fVar4 * fVar4);
                if (fVar13 <= gFLOAT_0058a7fc) {
                  local_48 = 0.0;
                  fVar4 = gFLOAT_0058a800;
                  fVar5 = gFLOAT_0058a768;
                }
                else {
                  fVar13 = (float)gDOUBLE_0058a780 / fVar13;
                  local_48 = fVar13 * local_48;
                  fVar4 = fVar13 * fVar4;
                  fVar5 = fVar13 * fVar5;
                }
                if ((fVar10 * fVar5 - fVar11 * fVar4) * (fVar5 * local_60.v[0] - fVar4 * local_60.v[1]) +
                    (fVar12 * fVar4 - fVar10 * local_48) * (fVar4 * local_60.v[2] - local_48 * local_60.v[0])
                    + (fVar11 * local_48 - fVar12 * fVar5) *
                      (local_48 * local_60.v[1] - fVar5 * local_60.v[2]) < gFLOAT_0058a768) {
                  fVar10 = o1->omega.v[1] * gFLOAT_0058a804;
                  fVar4 = o1->omega.v[2] * gFLOAT_0058a804;
                  o1->omega.v[0] = o1->omega.v[0] * gFLOAT_0058a804;
                  o1->omega.v[1] = fVar10;
                  o1->omega.v[2] = fVar4;
                  FUN_004bc8e0(o1, 25.0f);
                }
              }
            }
          }
          row = *local_a0;
          j = row->object1->physics_joint1;
          if (j != NULL) {
            switch(j->type) {
            case 1:
              pfVar18 = pfVar18 + 5;
              local_98 = local_98 + 5;
              piVar19 = piVar19 + 5;
              local_9c = local_9c + 5;
              pfVar16 = pfVar16 + 5;
              piVar17 = piVar17 + 5;
              local_a0 = local_a0 + 5;
              break;
            case 2:
              pfVar18 = pfVar18 + 4;
              local_98 = local_98 + 4;
              piVar19 = piVar19 + 4;
              local_9c = local_9c + 4;
              pfVar16 = pfVar16 + 4;
              piVar17 = piVar17 + 4;
              local_a0 = local_a0 + 4;
              break;
            case 3:
              pfVar18 = pfVar18 + 3;
              local_98 = local_98 + 3;
              piVar19 = piVar19 + 3;
              local_9c = local_9c + 3;
              pfVar16 = pfVar16 + 3;
              piVar17 = piVar17 + 3;
              local_a0 = local_a0 + 3;
              break;
            case 4:
              pfVar18 = pfVar18 + 2;
              local_98 = local_98 + 2;
              piVar19 = piVar19 + 2;
              local_9c = local_9c + 2;
              pfVar16 = pfVar16 + 2;
              piVar17 = piVar17 + 2;
              local_a0 = local_a0 + 2;
              break;
            default:
              ((void (C2_HOOK_FASTCALL *)(tPhysicsError, const char*))PhysicsError)(ePhysicsError_UnknownHingeType, "");
            }
          }
          j = row->object1->physics_joint2;
          if (j != NULL) {
            switch(j->type) {
            case 1:
              local_98 = local_98 + 5;
              step = 5;
              break;
            case 2:
              local_98 = local_98 + 4;
              step = 4;
              break;
            case 3:
              local_98 = local_98 + 3;
              step = 3;
              break;
            default:
              ((void (C2_HOOK_FASTCALL *)(tPhysicsError, const char*))PhysicsError)(ePhysicsError_UnknownHingeType, "");
              goto LAB_004bc7a6;
            case 5:
              local_98 = local_98 + 2;
              step = 2;
            }
            pfVar18 += step;
            local_9c += step;
            piVar19 += step;
            pfVar16 += step;
            piVar17 += step;
            local_a0 += step;
          }
LAB_004bc7a6:
          ;
        } while (local_98 < pCount);
      }
      row = *piVar1;
      j = row->object1->physics_joint1;
      step = local_90;
      if (j != NULL) {
        switch(j->type) {
        case 1:
          step = step + 5;
          local_90 = step;
          break;
        case 2:
          step = step + 4;
          local_90 = step;
          break;
        case 3:
          step = step + 3;
          local_90 = step;
          break;
        case 4:
          step = step + 2;
          local_90 = step;
          break;
        default:
          ((void (C2_HOOK_FASTCALL *)(tPhysicsError, const char*))PhysicsError)(ePhysicsError_UnknownHingeType, "");
          step = local_90;
        }
      }
      j = row->object1->physics_joint2;
      local_98 = step;
      if (j != NULL) {
        switch(j->type) {
        case 1:
          local_98 = step + 5;
          local_90 = local_98;
          break;
        case 2:
          local_98 = step + 4;
          local_90 = local_98;
          break;
        case 3:
          local_98 = step + 3;
          local_90 = local_98;
          break;
        default:
          ((void (C2_HOOK_FASTCALL *)(tPhysicsError, const char*))PhysicsError)(ePhysicsError_UnknownHingeType, "");
          local_98 = local_90;
          break;
        case 5:
          local_98 = step + 2;
          local_90 = local_98;
        }
      }
    } while (local_98 < pCount);
  }
  return;
}
#endif

#pragma auto_inline(on)
// FUNCTION: CARMA2_HW 0x004b7250
float C2_HOOK_FASTCALL PhysicsObjectWeightedSquareSum(tPhysics_object* pObject) {
    float sum;
    int i;

    sum = gFLOAT_0058a768;
    for (i = 0; i < 3; i++) {
        sum += BR_MUL(pObject->M, BR_SQR(pObject->v.v[i])) + BR_MUL(pObject->I.v[i], BR_SQR(pObject->omega.v[i]));
    }
    return sum;
}

// FUNCTION: CARMA2_HW 0x004b7290
float C2_HOOK_FASTCALL PhysicsObjectsWeightedSquareSum(tPhysics_object* pObject) {
    float sum;
    float object_sum;

    sum = 0.0f;
    while (pObject != NULL) {
        object_sum = PhysicsObjectWeightedSquareSum(pObject);
        sum += object_sum;
        sum += PhysicsObjectsWeightedSquareSum(pObject->child);
        pObject = pObject->next;
    }
    return sum;
}

#pragma auto_inline(off)
// FUNCTION: CARMA2_HW 0x004b7310
void C2_HOOK_FASTCALL FUN_004b7310(tPhysics_object* pObject) {
    tPhysics_object* parent;
    br_matrix34 inverse;
    br_matrix34 normalised;

    parent = pObject->parent;
    pObject->flags |= 0x400;
    while (parent != NULL && (parent->flags & 0x400) != 0) {
        parent = parent->parent;
    }
    BrMatrix34LPInverse(&inverse, &parent->transform_matrix);
    BrMatrix34LPNormalise(&normalised, &inverse);
    BrMatrix34Mul(&pObject->field_0x1e8, &pObject->transform_matrix, &normalised);
    FUN_004b73a0(pObject->child, &pObject->transform_matrix, &parent->transform_matrix);
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004b73a0_FUN_004b73a0.c"
#else
// FUNCTION: CARMA2_C 0x004b73a0
void C2_HOOK_FASTCALL FUN_004b73a0(tPhysics_object* pObject, const br_matrix34* pParent_matrix, const br_matrix34* pRoot_matrix) {
    br_matrix34 inverse;
    br_matrix34 normalised;
    br_vector3 transformed;
    tPhysics_joint* joint;
    int i;

    for (; pObject != NULL; pObject = pObject->next) {
        if ((pObject->flags & 0x400) != 0) {
            BrMatrix34LPInverse(&inverse, &pObject->parent->transform_matrix);
            BrMatrix34LPNormalise(&normalised, &inverse);
            BrMatrix34Mul(&inverse, &pObject->transform_matrix, &normalised);
            BrMatrix34Mul(&pObject->field_0x1e8, &inverse, &pObject->parent->field_0x1e8);
        }
        joint = pObject->physics_joint1;
        if (joint != NULL) {
            if ((pObject->flags & 0x400) != 0) {
                FUN_004b73a0(pObject->child, pParent_matrix, pRoot_matrix);
            } else {
                BrMatrix34ApplyP(&transformed, &joint->field_0x14, pParent_matrix);
                DrMatrix34ApplyLPInverse(&joint->field_0x14, &transformed, pRoot_matrix);
                if (joint->type == 1 || joint->type == 4) {
                    BrMatrix34ApplyV(&transformed, &joint->parent_bone_axis, pParent_matrix);
                    BrMatrix34TApplyV(&joint->parent_bone_axis, &transformed, pRoot_matrix);
                }
            }
            for (i = 0; i < joint->count_limits; i++) {
                BrMatrix34ApplyV(&transformed, &joint->limits[i].parent, pParent_matrix);
                BrMatrix34TApplyV(&joint->limits[i].parent, &transformed, pRoot_matrix);
            }
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004c27c0
void C2_HOOK_FAKE_THISCALL InterpolateObjects(tPhysics_object* pObject, float pDt) {
    br_vector3 omega_world;

    pObject->rotate_omega.v[0] = pObject->omega.v[0];
    pObject->rotate_omega.v[1] = pObject->omega.v[1];
    pObject->rotate_omega.v[2] = pObject->omega.v[2];
    BrMatrix34ApplyV(&omega_world, &pObject->omega, &pObject->actor->t.t.mat);
    InterpolateSingleObject(pObject, pDt);
    BrMatrix34TApplyV(&pObject->omega, &omega_world, &pObject->actor->t.t.mat);
}

// FUNCTION: CARMA2_HW 0x004c2d60
int C2_HOOK_FASTCALL FUN_004c2d60(tPhysics_object* pObject, tWorld_callbacks* pCar_callbacks) {
    br_vector3 normal;
    tPhysics_object** next_link;
    tPhysics_object* next_obj;
    int count;

    count = 0;
    next_link = &pObject->next;
    next_obj = *next_link;
    while (next_obj != NULL) {
        if (TestForObjectInSensiblePlace(pObject, next_obj, &normal, pCar_callbacks) == 0) {
            count += 1;
        }
        pObject = *next_link;
        next_link = &pObject->next;
        next_obj = *next_link;
    }
    return count;
}

// FUNCTION: CARMA2_HW 0x004c62e0
void C2_HOOK_FASTCALL UpdateChildTransforms(tPhysics_object* pObject, br_matrix34* pParent_matrix) {
    br_matrix34 inverse;
    br_matrix34 tmp_matrix;
    br_matrix34 tmp_matrix2;
    tPhysics_object* child;

    child = pObject->child;
    if (pParent_matrix != NULL) {
        BrMatrix34Mul(&pObject->actor->t.t.mat, &pObject->transform_matrix, pParent_matrix);
    } else {
        BrMatrix34LPInverse(&inverse, &pObject->transform_matrix);
        BrMatrix34Mul(&tmp_matrix2, &inverse, &pObject->actor->t.t.mat);
        BrMatrix34LPNormalise(&tmp_matrix, &tmp_matrix2);
        pParent_matrix = &tmp_matrix;
    }
    if (child != NULL) {
        BrMatrix34LPInverse(&inverse, &pObject->transform_matrix);
        BrMatrix34Mul(&tmp_matrix, &inverse, &pObject->actor->t.t.mat);
        do {
            UpdateChildTransforms(child, pParent_matrix);
            child = child->next;
        } while (child != NULL);
    }
    BrMatrix34Copy(&pObject->transform_matrix, &pObject->actor->t.t.mat);
}

#ifdef C2_USE_ASM
#include "asm/game/physics/004c28a0_FUN_004c28a0.c"
#else
// FUNCTION: CARMA2_C 0x004c28a0
void C2_HOOK_FAKE_THISCALL FUN_004c28a0(tPhysics_object* pObject, float pDt) {
    float t0;
    float t1;
    float t2;

    for (; pObject != NULL; pObject = pObject->next) {
        t0 = pDt * pObject->v.v[0];
        t1 = pDt * pObject->v.v[1];
        t2 = pDt * pObject->v.v[2];
        pObject->actor->t.t.mat.m[3][0] += t0;
        pObject->actor->t.t.mat.m[3][1] += t1;
        pObject->actor->t.t.mat.m[3][2] += t2;
        InterpolateSingleObject(pObject, pDt);
        if (pObject->child != NULL) {
            FUN_004c28a0(pObject->child, pDt);
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004be4b0_SetUpForce.c"
#else
// FUNCTION: CARMA2_C 0x004be4b0
void C2_HOOK_FASTCALL SetUpForce(float* pNormal, float* pScaledVector, const float* pVector1, const float* pVector2, tPhysics_object* pObject) {
    double inverse_mass;
    int i;

    if (!(pObject->flags & 0x800)) {
        pNormal[0] = pVector1[1] * pVector2[2] - pVector2[1] * pVector1[2];
        pNormal[1] = pVector1[2] * pVector2[0] - pVector2[2] * pVector1[0];
        pNormal[2] = pVector1[0] * pVector2[1] - pVector2[0] * pVector1[1];
        for (i = 0; i < 3; i++) {
            pNormal[i] /= pObject->I.v[i];
        }
    } else {
        BrVector3Set((br_vector3*)pNormal, 0.0f, 0.0f, 0.f);
    }
    inverse_mass = gDOUBLE_0058a780 / pObject->M;
    BrVector3Scale((br_vector3*)pScaledVector, (const br_vector3*)pVector2, inverse_mass);
}
#endif



#ifdef C2_USE_ASM
#include "asm/game/physics/004be550_FUN_004be550.c"
#else
// FUNCTION: CARMA2_C 0x004be550
tPhysics_object* C2_HOOK_FASTCALL FUN_004be550(br_vector3* pAngular_delta, br_vector3* pLinear_delta, br_vector3* pAngular_delta_other, br_vector3* pLinear_delta_other, const br_vector3* pImpulse, tPhysics_object* pObject) {
  /* Each 3-float run the original keeps on its stack and hands to BrMatrix34ApplyV is a real
   * br_vector3 here. The first port kept them as separate scalars (later packed into a struct to
   * pin their order) and passed (br_vector3*)&local_30 and (br_vector3*)&local_24[3], reading
   * past local_30 and past the end of local_24[4]. The Ghidra stack names they replace are noted. */
  float fVar1;
  tPhysics_object* partner;
  tPhysics_joint* joint;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float local_4;
  int iVar8;
  br_vector3 angular_sum;   /* local_48[0..2]: angular impulse / transformed delta */
  br_vector3 arm;           /* local_48[3], local_38, local_34: joint anchor relative to the centre of mass */
  br_vector3 hinge_out;     /* local_30, local_2c, local_28: hinge rows mapped through quick-hinge mat1 */
  br_vector3 angular_tmp;   /* local_24[0..2]: hinge-axes combination / transformed delta */
  br_vector3 hinge_in;      /* local_24[3], local_14, local_10: relative velocity along hinge_axis, axis2, axis3 */

  if ((pObject->flags & 0x800) == 0) {
    pAngular_delta->v[0] = pImpulse->v[0] / pObject->I.v[0];
    pAngular_delta->v[1] = pImpulse->v[1] / pObject->I.v[1];
    pAngular_delta->v[2] = pImpulse->v[2] / pObject->I.v[2];
  }
  else {
    pAngular_delta->v[0] = 0.0;
    pAngular_delta->v[1] = 0.0;
    pAngular_delta->v[2] = 0.0;
  }
  if (pObject->field_0x1e4 == NULL) {
    BrVector3SetFloat(pLinear_delta, 0.f, 0.f, 0.f);
    return NULL;
  }
  partner = pObject->field_0x1e4->partner;
  if (partner == pObject->field_0x230) {
    joint = pObject->physics_joint1;
    arm.v[0] = joint->field_0x08.v[0] - pObject->cmpos.v[0];
    arm.v[1] = joint->field_0x08.v[1] - pObject->cmpos.v[1];
    arm.v[2] = joint->field_0x08.v[2] - pObject->cmpos.v[2];
    hinge_in.v[0] = -((pAngular_delta->v[1] * arm.v[2] - pAngular_delta->v[2] * arm.v[1]) * joint->hinge_axis.v[0] +
                     joint->hinge_axis.v[1] * (pAngular_delta->v[2] * arm.v[0] - pAngular_delta->v[0] * arm.v[2]) +
                     joint->hinge_axis.v[2] * (pAngular_delta->v[0] * arm.v[1] - pAngular_delta->v[1] * arm.v[0]));
    hinge_in.v[1] = -(pAngular_delta->v[0] * joint->hinge_axis2.v[0] +
                      pAngular_delta->v[1] * joint->hinge_axis2.v[1] + pAngular_delta->v[2] * joint->hinge_axis2.v[2]);
    hinge_in.v[2] = -(pAngular_delta->v[0] * joint->hinge_axis3.v[0] +
                      pAngular_delta->v[1] * joint->hinge_axis3.v[1] + pAngular_delta->v[2] * joint->hinge_axis3.v[2]);
    BrMatrix34ApplyV(&hinge_out, &hinge_in, &pObject->field_0x1e4->mat1);
    fVar1 = hinge_out.v[0] / pObject->M;
    pLinear_delta->v[0] = joint->hinge_axis.v[0] * fVar1;
    pLinear_delta->v[1] = joint->hinge_axis.v[1] * fVar1;
    pLinear_delta->v[2] = joint->hinge_axis.v[2] * fVar1;
    fVar1 = -(hinge_out.v[0] / partner->M);
    pLinear_delta_other->v[0] = joint->parent_bone_axis.v[0] * fVar1;
    pLinear_delta_other->v[1] = joint->parent_bone_axis.v[1] * fVar1;
    pLinear_delta_other->v[2] = joint->parent_bone_axis.v[2] * fVar1;
    angular_tmp.v[0] = joint->hinge_axis2.v[0] * hinge_out.v[1] + joint->hinge_axis3.v[0] * hinge_out.v[2];
    angular_tmp.v[1] = joint->hinge_axis2.v[1] * hinge_out.v[1] + joint->hinge_axis3.v[1] * hinge_out.v[2];
    angular_tmp.v[2] = joint->hinge_axis2.v[2] * hinge_out.v[1] + joint->hinge_axis3.v[2] * hinge_out.v[2];
    fVar1 = joint->hinge_axis.v[0] * hinge_out.v[0];
    fVar3 = joint->hinge_axis.v[1] * hinge_out.v[0];
    fVar4 = joint->hinge_axis.v[2] * hinge_out.v[0];
    local_4 = arm.v[0] * fVar3 - arm.v[1] * fVar1;
    angular_sum.v[1] = (arm.v[2] * fVar1 - arm.v[0] * fVar4) + angular_tmp.v[1];
    angular_sum.v[2] = local_4 + angular_tmp.v[2];
    angular_sum.v[0] = (arm.v[1] * fVar4 - arm.v[2] * fVar3) + angular_tmp.v[0];
    for (iVar8 = 0; iVar8 < 3; iVar8++) {
      pAngular_delta->v[iVar8] = angular_sum.v[iVar8] / pObject->I.v[iVar8] + pAngular_delta->v[iVar8];
    }
    BrMatrix34ApplyV(&angular_sum, &angular_tmp, &pObject->transform_matrix);
    BrMatrix34TApplyV(pAngular_delta_other, &angular_sum, &partner->transform_matrix);
    fVar1 = joint->parent_bone_axis.v[0] * hinge_out.v[0];
    fVar3 = joint->field_0x14.v[0] - partner->cmpos.v[0];
    fVar4 = joint->field_0x14.v[1] - partner->cmpos.v[1];
    fVar5 = joint->field_0x14.v[2] - partner->cmpos.v[2];
    fVar6 = joint->parent_bone_axis.v[1] * hinge_out.v[0];
    hinge_out.v[0] = joint->parent_bone_axis.v[2] * hinge_out.v[0];
    pAngular_delta_other->v[0] = (fVar4 * hinge_out.v[0] - fVar5 * fVar6) + pAngular_delta_other->v[0];
    pAngular_delta_other->v[1] = (fVar5 * fVar1 - fVar3 * hinge_out.v[0]) + pAngular_delta_other->v[1];
    pAngular_delta_other->v[2] = (fVar3 * fVar6 - fVar4 * fVar1) + pAngular_delta_other->v[2];
    for (iVar8 = 0; iVar8 < 3; iVar8++) {
      pAngular_delta_other->v[iVar8] = -(pAngular_delta_other->v[iVar8] / partner->I.v[iVar8]);
    }
    return partner;
  }
  joint = partner->physics_joint1;
  arm.v[0] = joint->field_0x14.v[0] - pObject->cmpos.v[0];
  arm.v[1] = joint->field_0x14.v[1] - pObject->cmpos.v[1];
  arm.v[2] = joint->field_0x14.v[2] - pObject->cmpos.v[2];
  hinge_in.v[0] = (pAngular_delta->v[1] * arm.v[2] - pAngular_delta->v[2] * arm.v[1]) * joint->parent_bone_axis.v[0] +
                  joint->parent_bone_axis.v[1] * (pAngular_delta->v[2] * arm.v[0] - pAngular_delta->v[0] * arm.v[2]) +
                  joint->parent_bone_axis.v[2] * (pAngular_delta->v[0] * arm.v[1] - pAngular_delta->v[1] * arm.v[0]);
  BrMatrix34ApplyV(&angular_tmp, pAngular_delta, &pObject->transform_matrix);
  BrMatrix34TApplyV(&angular_sum, &angular_tmp, &partner->transform_matrix);
  hinge_in.v[1] = angular_sum.v[0] * joint->hinge_axis2.v[0] +
                  angular_sum.v[1] * joint->hinge_axis2.v[1] + angular_sum.v[2] * joint->hinge_axis2.v[2];
  hinge_in.v[2] = angular_sum.v[0] * joint->hinge_axis3.v[0] +
                  angular_sum.v[1] * joint->hinge_axis3.v[1] + angular_sum.v[2] * joint->hinge_axis3.v[2];
  BrMatrix34ApplyV(&hinge_out, &hinge_in, &partner->field_0x1e4->mat1);
  fVar1 = hinge_out.v[0] / partner->M;
  pLinear_delta_other->v[0] = joint->hinge_axis.v[0] * fVar1;
  pLinear_delta_other->v[1] = joint->hinge_axis.v[1] * fVar1;
  pLinear_delta_other->v[2] = joint->hinge_axis.v[2] * fVar1;
  fVar1 = -(hinge_out.v[0] / pObject->M);
  pLinear_delta->v[0] = joint->parent_bone_axis.v[0] * fVar1;
  pLinear_delta->v[1] = joint->parent_bone_axis.v[1] * fVar1;
  pLinear_delta->v[2] = joint->parent_bone_axis.v[2] * fVar1;
  pAngular_delta_other->v[0] = joint->hinge_axis2.v[0] * hinge_out.v[1];
  pAngular_delta_other->v[1] = joint->hinge_axis2.v[1] * hinge_out.v[1];
  pAngular_delta_other->v[2] = joint->hinge_axis2.v[2] * hinge_out.v[1];
  pAngular_delta_other->v[0] = joint->hinge_axis3.v[0] * hinge_out.v[2] + pAngular_delta_other->v[0];
  pAngular_delta_other->v[1] = joint->hinge_axis3.v[1] * hinge_out.v[2] + pAngular_delta_other->v[1];
  pAngular_delta_other->v[2] = joint->hinge_axis3.v[2] * hinge_out.v[2] + pAngular_delta_other->v[2];
  BrMatrix34ApplyV(&angular_sum, pAngular_delta_other, &partner->transform_matrix);
  BrMatrix34TApplyV(&angular_tmp, &angular_sum, &pObject->transform_matrix);
  fVar1 = joint->parent_bone_axis.v[0] * hinge_out.v[0];
  fVar3 = joint->parent_bone_axis.v[1] * hinge_out.v[0];
  fVar4 = joint->parent_bone_axis.v[2] * hinge_out.v[0];
  angular_tmp.v[0] = (arm.v[1] * fVar4 - arm.v[2] * fVar3) + angular_tmp.v[0];
  angular_tmp.v[1] = (arm.v[2] * fVar1 - arm.v[0] * fVar4) + angular_tmp.v[1];
  angular_tmp.v[2] = (arm.v[0] * fVar3 - arm.v[1] * fVar1) + angular_tmp.v[2];
  angular_sum.v[0] = joint->hinge_axis.v[0] * hinge_out.v[0];
  fVar1 = joint->field_0x08.v[0] - partner->cmpos.v[0];
  arm.v[1] = joint->field_0x08.v[1] - partner->cmpos.v[1];
  arm.v[2] = joint->field_0x08.v[2] - partner->cmpos.v[2];
  angular_sum.v[1] = joint->hinge_axis.v[1] * hinge_out.v[0];
  angular_sum.v[2] = joint->hinge_axis.v[2] * hinge_out.v[0];
  pAngular_delta_other->v[0] = (arm.v[1] * angular_sum.v[2] - arm.v[2] * angular_sum.v[1]) + pAngular_delta_other->v[0];
  pAngular_delta_other->v[1] = (arm.v[2] * angular_sum.v[0] - fVar1 * angular_sum.v[2]) + pAngular_delta_other->v[1];
  pAngular_delta_other->v[2] = (fVar1 * angular_sum.v[1] - arm.v[1] * angular_sum.v[0]) + pAngular_delta_other->v[2];
  for (iVar8 = 0; iVar8 < 3; iVar8++) {
    pAngular_delta->v[iVar8] = pAngular_delta->v[iVar8] - angular_tmp.v[iVar8] / pObject->I.v[iVar8];
  }
  for (iVar8 = 0; iVar8 < 3; iVar8++) {
    pAngular_delta_other->v[iVar8] = pAngular_delta_other->v[iVar8] / partner->I.v[iVar8];
  }
  return partner;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004becf0_FUN_004becf0.c"
#else
// FUNCTION: CARMA2_C 0x004becf0
tPhysics_object* C2_HOOK_FASTCALL FUN_004becf0(br_vector3* pAngular_delta, br_vector3* pLinear_delta, br_vector3* pAngular_delta_other, br_vector3* pLinear_delta_other, tPhysics_object* pObject) {
    tPhysics_object* pPartner;
    tPhysics_joint* joint;
    tPhysics_joint* partner_joint;
    int i;
    float fVar1;
    float fVar3;
    float fVar4;
    float fVar5;
    float fVar6;
    float local_48[4];
    float local_38;
    float local_34;
    float local_30[4];
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_4;
    br_vector3 matrix_input;
    br_vector3 matrix_output;
    pPartner = pObject->field_0x1e4->partner;
    joint = pObject->physics_joint1;
    partner_joint = pPartner->physics_joint1;
    if (pPartner == pObject->field_0x230) {
        local_38 = joint->field_0x08.v[1] - pObject->cmpos.v[1];
        local_34 = joint->field_0x08.v[2] - pObject->cmpos.v[2];
        local_48[3] = joint->field_0x08.v[0] - pObject->cmpos.v[0];
        local_30[3] = (pAngular_delta->v[1] * local_34 - pAngular_delta->v[2] * local_38) + pLinear_delta->v[0];
        local_20 = (pAngular_delta->v[2] * local_48[3] - local_34 * pAngular_delta->v[0]) + pLinear_delta->v[1];
        local_1c = (local_38 * pAngular_delta->v[0] - pAngular_delta->v[1] * local_48[3]) + pLinear_delta->v[2];
        local_18 = -(joint->hinge_axis.v[0] * local_30[3]
            + joint->hinge_axis.v[1] * local_20
            + joint->hinge_axis.v[2] * local_1c);
        local_14 = -(joint->hinge_axis2.v[0] * pAngular_delta->v[0]
            + joint->hinge_axis2.v[1] * pAngular_delta->v[1]
            + joint->hinge_axis2.v[2] * pAngular_delta->v[2]);
        local_10 = -(joint->hinge_axis3.v[0] * pAngular_delta->v[0]
            + joint->hinge_axis3.v[1] * pAngular_delta->v[1]
            + joint->hinge_axis3.v[2] * pAngular_delta->v[2]);
        matrix_input.v[0] = local_18;
        matrix_input.v[1] = local_14;
        matrix_input.v[2] = local_10;
        BrMatrix34ApplyV(&matrix_output, &matrix_input,
            &pObject->field_0x1e4->mat1);
        local_30[3] = matrix_output.v[0];
        local_20 = matrix_output.v[1];
        local_1c = matrix_output.v[2];
        fVar1 = local_30[3] / pObject->M;
        pLinear_delta->v[0] = joint->hinge_axis.v[0] * fVar1 + pLinear_delta->v[0];
        pLinear_delta->v[1] = joint->hinge_axis.v[1] * fVar1 + pLinear_delta->v[1];
        pLinear_delta->v[2] = joint->hinge_axis.v[2] * fVar1 + pLinear_delta->v[2];
        fVar1 = -(local_30[3] / pPartner->M);
        pLinear_delta_other->v[0] = joint->parent_bone_axis.v[0] * fVar1;
        pLinear_delta_other->v[1] = joint->parent_bone_axis.v[1] * fVar1;
        pLinear_delta_other->v[2] = joint->parent_bone_axis.v[2] * fVar1;

        local_30[0] = joint->hinge_axis2.v[0] * local_20 + joint->hinge_axis3.v[0] * local_1c;
        local_30[1] = joint->hinge_axis2.v[1] * local_20 + joint->hinge_axis3.v[1] * local_1c;
        local_30[2] = joint->hinge_axis2.v[2] * local_20 + joint->hinge_axis3.v[2] * local_1c;
        fVar1 = joint->hinge_axis.v[0] * local_30[3];
        fVar3 = joint->hinge_axis.v[1] * local_30[3];
        fVar4 = joint->hinge_axis.v[2] * local_30[3];
        local_4 = local_48[3] * fVar3 - local_38 * fVar1;
        local_48[1] = (local_34 * fVar1 - local_48[3] * fVar4) + local_30[1];
        local_48[2] = local_4 + local_30[2];
        local_48[0] = (local_38 * fVar4 - local_34 * fVar3) + local_30[0];
        for (i = 0; i < 3; i++) {
            pAngular_delta->v[i] = local_48[i] / pObject->I.v[i] + pAngular_delta->v[i];
        }
        BrMatrix34ApplyV((br_vector3*)&local_48[0], (br_vector3*)&local_30[0], &pObject->transform_matrix);
        BrMatrix34TApplyV(pAngular_delta_other, (br_vector3*)&local_48[0], &pPartner->transform_matrix);

        fVar1 = joint->parent_bone_axis.v[0] * local_30[3];
        fVar3 = joint->field_0x14.v[0] - pPartner->cmpos.v[0];
        fVar4 = joint->field_0x14.v[1] - pPartner->cmpos.v[1];
        fVar5 = joint->field_0x14.v[2] - pPartner->cmpos.v[2];
        fVar6 = joint->parent_bone_axis.v[1] * local_30[3];
        local_30[3] = joint->parent_bone_axis.v[2] * local_30[3];
        pAngular_delta_other->v[0] = (fVar4 * local_30[3] - fVar5 * fVar6) + pAngular_delta_other->v[0];
        pAngular_delta_other->v[1] = (fVar5 * fVar1 - fVar3 * local_30[3]) + pAngular_delta_other->v[1];
        pAngular_delta_other->v[2] = (fVar3 * fVar6 - fVar4 * fVar1) + pAngular_delta_other->v[2];
        for (i = 0; i < 3; i++) {
            pAngular_delta_other->v[i] = -pAngular_delta_other->v[i] / pPartner->I.v[i];
        }
        return pPartner;
    }

    local_38 = partner_joint->field_0x14.v[1] - pObject->cmpos.v[1];
    local_48[3] = partner_joint->field_0x14.v[0] - pObject->cmpos.v[0];
    local_34 = partner_joint->field_0x14.v[2] - pObject->cmpos.v[2];
    local_20 = (pAngular_delta->v[2] * local_48[3] - local_34 * pAngular_delta->v[0]) + pLinear_delta->v[1];
    local_1c = (local_38 * pAngular_delta->v[0] - pAngular_delta->v[1] * local_48[3]) + pLinear_delta->v[2];
    local_18 = partner_joint->parent_bone_axis.v[1] * local_20
        + partner_joint->parent_bone_axis.v[2] * local_1c
        + partner_joint->parent_bone_axis.v[0]
        * ((pAngular_delta->v[1] * local_34 - pAngular_delta->v[2] * local_38) + pLinear_delta->v[0]);
    BrMatrix34ApplyV((br_vector3*)&local_30[0], pAngular_delta, &pObject->transform_matrix);
    BrMatrix34TApplyV((br_vector3*)&local_48[0], (br_vector3*)&local_30[0], &pPartner->transform_matrix);
    local_14 = partner_joint->hinge_axis2.v[0] * local_48[0]
        + partner_joint->hinge_axis2.v[1] * local_48[1]
        + partner_joint->hinge_axis2.v[2] * local_48[2];
    local_10 = partner_joint->hinge_axis3.v[0] * local_48[0]
        + partner_joint->hinge_axis3.v[1] * local_48[1]
        + partner_joint->hinge_axis3.v[2] * local_48[2];
    matrix_input.v[0] = local_18;
    matrix_input.v[1] = local_14;
    matrix_input.v[2] = local_10;
    BrMatrix34ApplyV(&matrix_output, &matrix_input,
        &pPartner->field_0x1e4->mat1);
    local_30[3] = matrix_output.v[0];
    local_20 = matrix_output.v[1];
    local_1c = matrix_output.v[2];
    fVar1 = local_30[3] / pPartner->M;
    pLinear_delta_other->v[0] = partner_joint->hinge_axis.v[0] * fVar1;
    pLinear_delta_other->v[1] = partner_joint->hinge_axis.v[1] * fVar1;
    pLinear_delta_other->v[2] = partner_joint->hinge_axis.v[2] * fVar1;
    fVar1 = -(local_30[3] / pObject->M);
    pLinear_delta->v[0] = partner_joint->parent_bone_axis.v[0] * fVar1 + pLinear_delta->v[0];
    pLinear_delta->v[1] = partner_joint->parent_bone_axis.v[1] * fVar1 + pLinear_delta->v[1];
    pLinear_delta->v[2] = partner_joint->parent_bone_axis.v[2] * fVar1 + pLinear_delta->v[2];

    pAngular_delta_other->v[0] = partner_joint->hinge_axis2.v[0] * local_20;
    pAngular_delta_other->v[1] = partner_joint->hinge_axis2.v[1] * local_20;
    pAngular_delta_other->v[2] = partner_joint->hinge_axis2.v[2] * local_20;
    pAngular_delta_other->v[0] = partner_joint->hinge_axis3.v[0] * local_1c + pAngular_delta_other->v[0];
    pAngular_delta_other->v[1] = partner_joint->hinge_axis3.v[1] * local_1c + pAngular_delta_other->v[1];
    pAngular_delta_other->v[2] = partner_joint->hinge_axis3.v[2] * local_1c + pAngular_delta_other->v[2];
    BrMatrix34ApplyV((br_vector3*)&local_48[0], pAngular_delta_other, &pPartner->transform_matrix);
    BrMatrix34TApplyV((br_vector3*)&local_30[0], (br_vector3*)&local_48[0], &pObject->transform_matrix);

    local_48[0] = partner_joint->parent_bone_axis.v[0] * local_30[3];
    local_48[1] = partner_joint->parent_bone_axis.v[1] * local_30[3];
    local_48[2] = partner_joint->parent_bone_axis.v[2] * local_30[3];
    local_30[0] = (local_38 * local_48[2] - local_34 * local_48[1]) + local_30[0];
    local_30[1] = (local_34 * local_48[0] - local_48[3] * local_48[2]) + local_30[1];
    local_30[2] = (local_48[3] * local_48[1] - local_38 * local_48[0]) + local_30[2];
    for (i = 0; i < 3; i++) {
        pAngular_delta->v[i] = pAngular_delta->v[i] - local_30[i] / pObject->I.v[i];
    }
    fVar1 = pPartner->physics_joint1->hinge_axis.v[0] * local_30[3];
    fVar3 = pPartner->physics_joint1->field_0x08.v[0] - pPartner->cmpos.v[0];
    fVar4 = pPartner->physics_joint1->field_0x08.v[1] - pPartner->cmpos.v[1];
    fVar5 = pPartner->physics_joint1->field_0x08.v[2] - pPartner->cmpos.v[2];
    fVar6 = pPartner->physics_joint1->hinge_axis.v[1] * local_30[3];
    local_30[3] = pPartner->physics_joint1->hinge_axis.v[2] * local_30[3];
    pAngular_delta_other->v[0] = (fVar4 * local_30[3] - fVar5 * fVar6) + pAngular_delta_other->v[0];
    pAngular_delta_other->v[1] = (fVar5 * fVar1 - fVar3 * local_30[3]) + pAngular_delta_other->v[1];
    pAngular_delta_other->v[2] = (fVar3 * fVar6 - fVar4 * fVar1) + pAngular_delta_other->v[2];
    for (i = 0; i < 3; i++) {
        pAngular_delta_other->v[i] = pAngular_delta_other->v[i] / pPartner->I.v[i];
    }
    return pPartner;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004b7960_FUN_004b7960.c"
#else
// FUNCTION: CARMA2_C 0x004b7960
void C2_HOOK_FAKE_THISCALL FUN_004b7960(tPhysics_joint_data* pJoint_data, float pDt) {
    tPhysics_object* pObject1;
    tPhysics_object* pObject2;
    tPhysics_object* pPartner;
    br_vector3 angular_delta;
    br_vector3 linear_delta;
    br_vector3 angular_delta_other;
    br_vector3 linear_delta_other;
    br_vector3 world_delta;
    br_vector3 impulse;
    br_vector3 linear_accel;
    float inverse_dt;

    if (pJoint_data->field_0x5c == 9 || pDt == gFLOAT_0058a768) {
        return;
    }

    pObject1 = pJoint_data->object1;
    pObject2 = pJoint_data->object2;
    if (pJoint_data->field_0x5c == 0xb) {
        pPartner = FUN_004be550(&angular_delta, &linear_delta, &angular_delta_other, &linear_delta_other, &pJoint_data->axis1, pObject1);
        pObject1->omega.v[0] += angular_delta.v[0] * pDt;
        pObject1->omega.v[1] += angular_delta.v[1] * pDt;
        pObject1->omega.v[2] += angular_delta.v[2] * pDt;
        if (pPartner != NULL) {
            linear_delta.v[0] *= pDt;
            linear_delta.v[1] *= pDt;
            linear_delta.v[2] *= pDt;
            pObject1->velocity_car_space.v[0] += linear_delta.v[0];
            pObject1->velocity_car_space.v[1] += linear_delta.v[1];
            pObject1->velocity_car_space.v[2] += linear_delta.v[2];
            BrMatrix34ApplyV(&pObject1->v, &pObject1->velocity_car_space, &pObject1->transform_matrix);
            linear_delta_other.v[0] *= pDt;
            linear_delta_other.v[1] *= pDt;
            linear_delta_other.v[2] *= pDt;
            pPartner->velocity_car_space.v[0] += linear_delta_other.v[0];
            pPartner->velocity_car_space.v[1] += linear_delta_other.v[1];
            pPartner->velocity_car_space.v[2] += linear_delta_other.v[2];
            BrMatrix34ApplyV(&pPartner->v, &pPartner->velocity_car_space, &pPartner->transform_matrix);
            pPartner->omega.v[0] += angular_delta_other.v[0] * pDt;
            pPartner->omega.v[1] += angular_delta_other.v[1] * pDt;
            pPartner->omega.v[2] += angular_delta_other.v[2] * pDt;
        }
        if (pObject2 != NULL) {
            pPartner = FUN_004be550(&angular_delta, &linear_delta, &angular_delta_other, &linear_delta_other, &pJoint_data->axis2, pObject2);
            inverse_dt = -pDt;
            pObject2->omega.v[0] += angular_delta.v[0] * inverse_dt;
            pObject2->omega.v[1] += angular_delta.v[1] * inverse_dt;
            pObject2->omega.v[2] += angular_delta.v[2] * inverse_dt;
            if (pPartner != NULL) {
                linear_delta.v[0] *= inverse_dt;
                linear_delta.v[1] *= inverse_dt;
                linear_delta.v[2] *= inverse_dt;
                pObject2->velocity_car_space.v[0] += linear_delta.v[0];
                pObject2->velocity_car_space.v[1] += linear_delta.v[1];
                pObject2->velocity_car_space.v[2] += linear_delta.v[2];
                BrMatrix34ApplyV(&pObject2->v, &pObject2->velocity_car_space, &pObject2->transform_matrix);
                linear_delta_other.v[0] *= inverse_dt;
                linear_delta_other.v[1] *= inverse_dt;
                linear_delta_other.v[2] *= inverse_dt;
                pPartner->velocity_car_space.v[0] += linear_delta_other.v[0];
                pPartner->velocity_car_space.v[1] += linear_delta_other.v[1];
                pPartner->velocity_car_space.v[2] += linear_delta_other.v[2];
                BrMatrix34ApplyV(&pPartner->v, &pPartner->velocity_car_space, &pPartner->transform_matrix);
                pPartner->omega.v[0] += angular_delta_other.v[0] * inverse_dt;
                pPartner->omega.v[1] += angular_delta_other.v[1] * inverse_dt;
                pPartner->omega.v[2] += angular_delta_other.v[2] * inverse_dt;
            }
        }
        return;
    }

    if (pObject1->field_0x1e4 == 0) {
        impulse.v[0] = pJoint_data->axis1.v[0] * pDt;
        linear_accel.v[0] = impulse.v[0] / pObject1->M;
        impulse.v[1] = pJoint_data->axis1.v[1] * pDt;
        linear_accel.v[1] = impulse.v[1] / pObject1->M;
        impulse.v[2] = pJoint_data->axis1.v[2] * pDt;
        linear_accel.v[2] = impulse.v[2] / pObject1->M;
        pObject1->velocity_car_space.v[0] += linear_accel.v[0];
        pObject1->velocity_car_space.v[1] += linear_accel.v[1];
        pObject1->velocity_car_space.v[2] += linear_accel.v[2];
        BrMatrix34ApplyV(&world_delta, &linear_accel, &pObject1->transform_matrix);
        pObject1->v.v[0] += world_delta.v[0];
        pObject1->v.v[1] += world_delta.v[1];
        pObject1->v.v[2] += world_delta.v[2];
        if ((pObject1->flags & 0x800) == 0) {
            angular_delta.v[0] = pJoint_data->anchor1.v[1] * impulse.v[2] - pJoint_data->anchor1.v[2] * impulse.v[1];
            angular_delta.v[1] = pJoint_data->anchor1.v[2] * impulse.v[0] - pJoint_data->anchor1.v[0] * impulse.v[2];
            angular_delta.v[2] = pJoint_data->anchor1.v[0] * impulse.v[1] - pJoint_data->anchor1.v[1] * impulse.v[0];
            pObject1->omega.v[0] += angular_delta.v[0] / pObject1->I.v[0];
            pObject1->omega.v[1] += angular_delta.v[1] / pObject1->I.v[1];
            pObject1->omega.v[2] += angular_delta.v[2] / pObject1->I.v[2];
        }
    } else {
        SetUpForce(angular_delta.v, linear_delta.v, pJoint_data->anchor1.v, pJoint_data->axis1.v, pObject1);
        pPartner = FUN_004becf0(&angular_delta, &linear_delta, &angular_delta_other, &linear_delta_other, pObject1);
        angular_delta.v[0] *= pDt;
        angular_delta.v[1] *= pDt;
        angular_delta.v[2] *= pDt;
        pObject1->omega.v[0] += angular_delta.v[0];
        pObject1->omega.v[1] += angular_delta.v[1];
        pObject1->omega.v[2] += angular_delta.v[2];
        angular_delta_other.v[0] *= pDt;
        angular_delta_other.v[1] *= pDt;
        angular_delta_other.v[2] *= pDt;
        pPartner->omega.v[0] += angular_delta_other.v[0];
        pPartner->omega.v[1] += angular_delta_other.v[1];
        pPartner->omega.v[2] += angular_delta_other.v[2];
        linear_delta.v[0] *= pDt;
        linear_delta.v[1] *= pDt;
        linear_delta.v[2] *= pDt;
        pObject1->velocity_car_space.v[0] += linear_delta.v[0];
        pObject1->velocity_car_space.v[1] += linear_delta.v[1];
        pObject1->velocity_car_space.v[2] += linear_delta.v[2];
        BrMatrix34ApplyV(&world_delta, &linear_delta, &pObject1->transform_matrix);
        pObject1->v.v[0] += world_delta.v[0];
        pObject1->v.v[1] += world_delta.v[1];
        pObject1->v.v[2] += world_delta.v[2];
        linear_delta_other.v[0] *= pDt;
        linear_delta_other.v[1] *= pDt;
        linear_delta_other.v[2] *= pDt;
        pPartner->velocity_car_space.v[0] += linear_delta_other.v[0];
        pPartner->velocity_car_space.v[1] += linear_delta_other.v[1];
        pPartner->velocity_car_space.v[2] += linear_delta_other.v[2];
        BrMatrix34ApplyV(&world_delta, &linear_delta_other, &pPartner->transform_matrix);
        pPartner->v.v[0] += world_delta.v[0];
        pPartner->v.v[1] += world_delta.v[1];
        pPartner->v.v[2] += world_delta.v[2];
    }

    if (pObject2 != NULL && pJoint_data->field_0x5c != 0xe) {
        if (pObject2->field_0x1e4 != 0) {
            SetUpForce(angular_delta.v, linear_delta.v, pJoint_data->anchor2.v, pJoint_data->axis2.v, pObject2);
            pPartner = FUN_004becf0(&angular_delta, &linear_delta, &angular_delta_other, &linear_delta_other, pObject2);
            pDt = -pDt;
            angular_delta.v[0] *= pDt;
            angular_delta.v[1] *= pDt;
            angular_delta.v[2] *= pDt;
            pObject2->omega.v[0] += angular_delta.v[0];
            pObject2->omega.v[1] += angular_delta.v[1];
            pObject2->omega.v[2] += angular_delta.v[2];
            angular_delta_other.v[0] *= pDt;
            angular_delta_other.v[1] *= pDt;
            angular_delta_other.v[2] *= pDt;
            pPartner->omega.v[0] += angular_delta_other.v[0];
            pPartner->omega.v[1] += angular_delta_other.v[1];
            pPartner->omega.v[2] += angular_delta_other.v[2];
            linear_delta.v[0] *= pDt;
            linear_delta.v[1] *= pDt;
            linear_delta.v[2] *= pDt;
            pObject2->velocity_car_space.v[0] += linear_delta.v[0];
            pObject2->velocity_car_space.v[1] += linear_delta.v[1];
            pObject2->velocity_car_space.v[2] += linear_delta.v[2];
            BrMatrix34ApplyV(&world_delta, &linear_delta, &pObject2->transform_matrix);
            pObject2->v.v[0] += world_delta.v[0];
            pObject2->v.v[1] += world_delta.v[1];
            pObject2->v.v[2] += world_delta.v[2];
            linear_delta_other.v[0] *= pDt;
            linear_delta_other.v[1] *= pDt;
            linear_delta_other.v[2] *= pDt;
            pPartner->velocity_car_space.v[0] += linear_delta_other.v[0];
            pPartner->velocity_car_space.v[1] += linear_delta_other.v[1];
            pPartner->velocity_car_space.v[2] += linear_delta_other.v[2];
            BrMatrix34ApplyV(&world_delta, &linear_delta_other, &pPartner->transform_matrix);
            pPartner->v.v[0] += world_delta.v[0];
            pPartner->v.v[1] += world_delta.v[1];
            pPartner->v.v[2] += world_delta.v[2];
        } else {
            inverse_dt = -pDt;
            impulse.v[0] = pJoint_data->axis2.v[0] * inverse_dt;
            linear_accel.v[0] = impulse.v[0] / pObject2->M;
            impulse.v[1] = pJoint_data->axis2.v[1] * inverse_dt;
            linear_accel.v[1] = impulse.v[1] / pObject2->M;
            impulse.v[2] = pJoint_data->axis2.v[2] * inverse_dt;
            linear_accel.v[2] = impulse.v[2] / pObject2->M;
            pObject2->velocity_car_space.v[0] += linear_accel.v[0];
            pObject2->velocity_car_space.v[1] += linear_accel.v[1];
            pObject2->velocity_car_space.v[2] += linear_accel.v[2];
            BrMatrix34ApplyV(&world_delta, &linear_accel, &pObject2->transform_matrix);
            pObject2->v.v[0] += world_delta.v[0];
            pObject2->v.v[1] += world_delta.v[1];
            pObject2->v.v[2] += world_delta.v[2];
            if ((pObject2->flags & 0x800) == 0) {
                angular_delta.v[0] = pJoint_data->anchor2.v[1] * impulse.v[2] - pJoint_data->anchor2.v[2] * impulse.v[1];
                angular_delta.v[1] = pJoint_data->anchor2.v[2] * impulse.v[0] - pJoint_data->anchor2.v[0] * impulse.v[2];
                angular_delta.v[2] = pJoint_data->anchor2.v[0] * impulse.v[1] - pJoint_data->anchor2.v[1] * impulse.v[0];
                pObject2->omega.v[0] += angular_delta.v[0] / pObject2->I.v[0];
                pObject2->omega.v[1] += angular_delta.v[1] / pObject2->I.v[1];
                pObject2->omega.v[2] += angular_delta.v[2] / pObject2->I.v[2];
            }
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004c6200_FUN_004c6200.c"
#else
// FUNCTION: CARMA2_C 0x004c6200
int C2_HOOK_FASTCALL FUN_004c6200(tPhysics_object* pObject, tPhysics_object* pBuffer, int pRemaining) {
    tPhysics_object* pOutput;

    pOutput = pBuffer;
    if (pObject != NULL) {
        do {
            if (pRemaining != 0) {
                int remaining_before_children;

                memcpy(pOutput++, pObject, sizeof(tPhysics_object));
                pRemaining -= 1;
                remaining_before_children = pRemaining;
                if (pObject->child != NULL) {
                    pRemaining = FUN_004c6200(pObject->child, pOutput, pRemaining);
                    pOutput += remaining_before_children - pRemaining;
                }
            }
            pObject = pObject->next;
        } while (pObject != NULL);
    }
    return pRemaining;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004c5d30_AllocateShapeWireframePolyhedron.c"
#else
// FUNCTION: CARMA2_C 0x004c5d30
tCollision_shape_polyhedron* C2_HOOK_FASTCALL AllocateShapeWireframePolyhedron(int pCount_points, int pType) {
    tCollision_shape_polyhedron* result;

    result = BrMemAllocate(pCount_points * 30 + 0x70, pType);
    result->polyhedron.points = (br_vector3*)((tU8*)result + sizeof(tCollision_shape_polyhedron));
    result->polyhedron.count_points = pCount_points;
    result->polyhedron.edges = (tPolyhedron_edge_indexes*)(result->polyhedron.points + pCount_points);
    result->polyhedron.planes = (br_vector4*)((tU8*)result->polyhedron.edges + pCount_points * sizeof(tPolyhedron_edge_indexes));
    result->polyhedron.count_edges = 0;
    result->polyhedron.count_planes = 0;
    result->common.type = kCollisionShapeType_Wireframe_Polyhedron;
    return result;
}
#endif
#pragma auto_inline(on)

#ifdef C2_USE_ASM
#include "asm/game/physics/004be350_FUN_004be350.c"
#else
// FUNCTION: CARMA2_C 0x004be350
void C2_HOOK_FASTCALL FUN_004be350(float* pDestination, const float* pSource) {
    float fVar1;
    float fVar2;
    float fVar3;
    float fVar4;
    float fVar5;

    pDestination[0] = -pSource[5] * pSource[7] + pSource[8] * pSource[4];
    pDestination[1] = -(-pSource[2] * pSource[7] + pSource[1] * pSource[8]);
    fVar1 = -pSource[2] * pSource[4] + pSource[1] * pSource[5];
    pDestination[2] = fVar1;
    fVar5 = (float)gDOUBLE_0058a780 /
        (pSource[1] * pDestination[1] + pSource[2] * fVar1 + pSource[0] * pDestination[0]);
    pDestination[0] = pDestination[0] * fVar5;
    pDestination[3] = -((-pSource[5] * pSource[6] + pSource[8] * pSource[3]) * fVar5);
    fVar1 = pSource[4];
    fVar2 = pSource[3];
    fVar3 = pSource[7];
    fVar4 = pSource[6];
    pDestination[1] = pDestination[1] * fVar5;
    pDestination[6] = (-fVar1 * fVar4 + fVar3 * fVar2) * fVar5;
    pDestination[4] = (-pSource[2] * pSource[6] + pSource[8] * pSource[0]) * fVar5;
    fVar1 = pSource[1];
    fVar2 = pSource[7];
    fVar3 = pSource[6];
    fVar4 = pSource[0];
    pDestination[2] = pDestination[2] * fVar5;
    pDestination[7] = -((-fVar1 * fVar3 + fVar2 * fVar4) * fVar5);
    pDestination[5] = -((-pSource[2] * pSource[3] + pSource[5] * pSource[0]) * fVar5);
    pDestination[8] = (-pSource[1] * pSource[3] + pSource[4] * pSource[0]) * fVar5;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004b77b0_FUN_004b77b0.c"
#else
// FUNCTION: CARMA2_C 0x004b77b0
void C2_HOOK_FASTCALL FUN_004b77b0(float* pDestination, tPhysics_joint_data** pJoint_data, int pCount) {
    tPhysics_joint_data* joint_data;
    tPhysics_object* object1;
    tPhysics_object* object2;
    br_scalar* destination;
    volatile float angular_delta[3];

    if (pCount <= 0) {
        return;
    }
    destination = pDestination;
    do {
        joint_data = *pJoint_data;
        object1 = joint_data->object1;
        if (joint_data->field_0x5c == eJoint_limit_11) {
            *destination = -(object1->omega.v[0] * joint_data->axis1.v[0]
                + joint_data->axis1.v[2] * object1->omega.v[2]
                + joint_data->axis1.v[1] * object1->omega.v[1]);
            object2 = joint_data->object2;
            if (object2 != NULL) {
                *destination = joint_data->axis2.v[2] * object2->omega.v[2]
                    + joint_data->axis2.v[0] * object2->omega.v[0]
                    + joint_data->axis2.v[1] * object2->omega.v[1]
                    + *destination;
            }
        } else {
            angular_delta[0] = (joint_data->anchor1.v[2] * object1->omega.v[1]
                    - joint_data->anchor1.v[1] * object1->omega.v[2])
                + object1->velocity_car_space.v[0];
            angular_delta[1] = (object1->omega.v[2] * joint_data->anchor1.v[0]
                    - object1->omega.v[0] * joint_data->anchor1.v[2])
                + object1->velocity_car_space.v[1];
            angular_delta[2] = (object1->omega.v[0] * joint_data->anchor1.v[1]
                    - object1->omega.v[1] * joint_data->anchor1.v[0])
                + object1->velocity_car_space.v[2];
            *destination = -(joint_data->axis1.v[0] * angular_delta[0]
                + joint_data->axis1.v[2] * angular_delta[2]
                + joint_data->axis1.v[1] * angular_delta[1]);
            object2 = joint_data->object2;
            if (object2 != NULL) {
                angular_delta[0] = (object2->omega.v[0] * joint_data->anchor2.v[1]
                        - joint_data->anchor2.v[0] * object2->omega.v[1])
                    + object2->velocity_car_space.v[2];
                angular_delta[1] = (object2->omega.v[2] * joint_data->anchor2.v[0]
                        - object2->omega.v[0] * joint_data->anchor2.v[2])
                    + object2->velocity_car_space.v[1];
                angular_delta[2] = (object2->omega.v[1] * joint_data->anchor2.v[2]
                        - joint_data->anchor2.v[1] * object2->omega.v[2])
                    + object2->velocity_car_space.v[0];
                *destination = joint_data->axis2.v[2] * angular_delta[0]
                    + joint_data->axis2.v[1] * angular_delta[1]
                    + joint_data->axis2.v[0] * angular_delta[2]
                    + *destination;
            }
        }
        destination++;
        pJoint_data++;
        pCount--;
    } while (pCount != 0);
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/physics/004b9650_FUN_004b9650.c"
#else
// FUNCTION: CARMA2_C 0x004b9650
int C2_HOOK_FASTCALL FUN_004b9650(tPhysics_object* pObject, tPhysics_object* pParent_context) {
    int result;
    tPhysics_joint* joint;
    tPhysics_object* child;
    tPhysics_object* child_parent_context;

    result = 0;
    joint = pObject->physics_joint1;
    pObject->field_0x230 = pParent_context;
    pObject->field_0x1e4 = 0;
    if (joint != NULL && (pObject->flags & 0x400) == 0) {
        switch (joint->type) {
        case eJoint_none:
            break;
        case eJoint_hinge:
            result = 5;
            break;
        case eJoint_universal:
            result = 4;
            break;
        case eJoint_ball_n_socket:
            result = 3;
            break;
        case eJoint_quick_hinge:
            if (pParent_context->field_0x1e4 == NULL) {
                result = 2;
                pObject->field_0x1e4 = (tPhysics_quick_hinge_data*)(intptr_t)-1;
                pParent_context->field_0x1e4 = (tPhysics_quick_hinge_data*)(intptr_t)-1;
                break;
            }
            joint->type = eJoint_hinge;
            result = 5;
            break;
        default:
            /* The original reloads the count from a stale stack slot after this call; PhysicsError
             * exits, so that value is never seen. The port used to stash pObject as an int there,
             * which truncates the pointer on 64-bit. */
            PhysicsError((tPhysicsError)8, "");
            break;
        }
    }
    if (pObject->physics_joint2 != NULL) {
        switch (pObject->physics_joint2->type) {
        case eJoint_universal:
            result += 4;
            break;
        case eJoint_ball_n_socket:
            result += 3;
            break;
        case eJoint_translation:
            result += 2;
            break;
        }
    }
    child_parent_context = (pObject->flags & 0x400) != 0 ? pParent_context : pObject;
    for (child = pObject->child; child != NULL; child = child->next) {
        result += FUN_004b9650(child, child_parent_context);
    }
    return result;
}
#endif
