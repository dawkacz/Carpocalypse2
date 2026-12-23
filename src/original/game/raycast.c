#include "raycast.h"


extern const br_scalar gFLOAT_00589978;
extern const double gDouble_00589fe0;

#include "brucetrk.h"
#include "car.h"
#include "crush.h"
#include "finteray.h"
#include "globvars.h"
#include "physics.h"
#include "spark.h"

#include <math.h>
#include <brender/brender.h>

#include "carpocalypse2_macros.h"
#include "raycast.h"

// DRActorToRoot

// GLOBAL: CARMA2_HW 0x00589968
const br_scalar gFLOAT_00589968 = 2.0f;

// GLOBAL: CARMA2_HW 0x005899a0
const br_scalar gFLOAT_005899a0 = 0.005f;

// GLOBAL: CARMA2_HW 0x005899a4
const br_scalar gFLOAT_005899a4 = -0.005f;

// GLOBAL: CARMA2_HW 0x0058996c
const br_scalar gFLOAT_0058996c = 1.0f;

// GLOBAL: CARMA2_HW 0x00589978
const br_scalar gFLOAT_00589978 = 0.0f;

// GLOBAL: CARMA2_HW 0x00589970
const double gDouble_00589970 = 0.95;

// GLOBAL: CARMA2_HW 0x0058a008
const double gDouble_0058a008 = 1.001;

// GLOBAL: CARMA2_HW 0x0058a010
const double gDouble_0058a010 = -0.0001;

// GLOBAL: CARMA2_HW 0x0058a018
const double gDouble_0058a018 = 1.0001;

// GLOBAL: CARMA2_HW 0x00589980
const double gDouble_00589980 = -0.01;

// GLOBAL: CARMA2_HW 0x00589988
const double gDouble_00589988 = 0.0045;

// GLOBAL: CARMA2_HW 0x00589990
const double gDouble_00589990 = 0.0005;

// GLOBAL: CARMA2_HW 0x00589998
const double gDouble_00589998 = -0.95;

// GLOBAL: CARMA2_HW 0x005899a8
const br_scalar gFLOAT_005899a8 = 2.384185791015625e-07f; /* exact original value (was 2.384186e-07f) */

// GLOBAL: CARMA2_HW 0x005899b0
const double gDouble_005899b0 = 1.0;

// GLOBAL: CARMA2_HW 0x005899b8
const br_scalar gFLOAT_005899b8 = 0.01f;

// GLOBAL: CARMA2_HW 0x005899bc
const br_scalar gFLOAT_005899bc = 0.05f;

// GLOBAL: CARMA2_HW 0x005899c0
const br_scalar gFLOAT_005899c0 = 0.0010434783f;

// GLOBAL: CARMA2_HW 0x005899e8
const double gDouble_005899e8 = 0.0000001;

// GLOBAL: CARMA2_HW 0x005899dc
const br_scalar gFLOAT_005899dc = 4.0f;

// GLOBAL: CARMA2_HW 0x005899e0
const br_scalar gFLOAT_005899e0 = 1000.0f;

// GLOBAL: CARMA2_HW 0x005899f0
const br_scalar gFLOAT_005899f0 = -1.3333334f;

// GLOBAL: CARMA2_HW 0x005899f8
const double gDouble_005899f8 = 0.002;

// GLOBAL: CARMA2_HW 0x00589a00
const double gDouble_00589a00 = 0.001;

// GLOBAL: CARMA2_HW 0x005899c8
const double gDouble_005899c8 = 0.005;

// GLOBAL: CARMA2_HW 0x005899d0
const double gDouble_005899d0 = -0.005;

// GLOBAL: CARMA2_HW 0x00679430
int gCollision_face_mask__raycast;

// GLOBAL: CARMA2_HW 0x00679434
int gINT_00679434;

// GLOBAL: CARMA2_HW 0x0058f7f0
const tPolyhedron_edge_indexes gBox_edges__raycast[12] = {
    { 0, 1 }, { 2, 3 }, { 4, 5 }, { 6, 7 },
    { 0, 2 }, { 1, 3 }, { 4, 6 }, { 5, 7 },
    { 0, 4 }, { 1, 5 }, { 2, 6 }, { 3, 7 },
};

// GLOBAL: CARMA2_HW 0x006a20d0
br_actor* gY_picking_camera;

// GLOBAL: CARMA2_HW 0x006a20f0
br_matrix34 gPick_model_to_view__raycast;

// GLOBAL: CARMA2_HW 0x006a2120
br_scalar gHighest_y_below;

// GLOBAL: CARMA2_HW 0x0070518c
br_material* gMaterial_below;

// GLOBAL: CARMA2_HW 0x006a20dc
br_scalar gLowest_y_above;

// GLOBAL: CARMA2_HW 0x006a20e0
br_scalar gCurrent_y;

// GLOBAL: CARMA2_HW 0x006a20e4
br_model* gAbove_model;

// GLOBAL: CARMA2_HW 0x006a20d4
br_model* gBelow_model;

// GLOBAL: CARMA2_HW 0x006a20e8
int gAbove_face_index;

// GLOBAL: CARMA2_HW 0x006a20d8
int gBelow_face_index;


#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMatrix34ApplyV();
extern void C2_HOOK_CDECL BrMatrix34TApplyV();
extern void C2_HOOK_FASTCALL CheckSingleFace(tFace_ref* pFace, br_vector3* ray_pos, br_vector3* ray_dir, br_vector3* normal, br_scalar* rt, br_vector3* coll_pos);
extern int C2_HOOK_FASTCALL FUN_00424990(float* p1, float* p2, float* p3, float* p4, float* p5, float* p6, tCollision_contact* p7, undefined4 p8, tPhysics_object* p9, tPhysics_object* p10);
extern int C2_HOOK_FASTCALL FUN_00425630(const br_vector3* param_1, const br_vector3* param_2, const br_vector3* param_3, const br_vector3* param_4, const br_vector3* param_5, const br_vector3* param_6, const br_vector3* param_7, const br_vector3* param_8, tCollision_contact* param_9, undefined4 param_10, const tPhysics_object* param_11, const tPhysics_object* param_12);
extern void C2_HOOK_FASTCALL FUN_0045d920(br_scalar* pStart, br_scalar* pEnd, br_scalar* pEdge_start, br_scalar* pEdge_end, br_scalar* pSphere, br_scalar* pCollision_pos, br_scalar* pNormal, br_scalar* pT, tU32 pStart_flags, tU32 pEnd_flags);
extern void C2_HOOK_FASTCALL GetNewBoundingBox(br_bounds* b2, br_bounds* b1, br_matrix34* m);
extern tFace_ref* C2_HOOK_FASTCALL RayCastThruFaceList(br_vector3* pPosition, br_vector3* pDirection, br_vector3* pNormal, br_scalar* pT, br_vector3* pCollision_position, tFace_ref* pFaces, int pCount);
extern int C2_HOOK_FASTCALL ShapeRayCast(const br_vector3* p1, const br_vector3* p2, const tPhysics_shape* pShape, br_vector3* pPos, float* pFactor, br_vector3* pNormal);
extern int C2_HOOK_FASTCALL ShapeRayCastWithSphere(br_vector3* pStart, br_vector3* pEnd, tPhysics_shape* pShape, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);
extern tFace_ref gFace_list__car[300];
extern int gSensible_place_collect_active;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMatrix34ApplyP();
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMatrix34Identity();
extern br_scalar C2_HOOK_CDECL BrMatrix34Inverse();
extern void C2_HOOK_CDECL BrMatrix34PostScale();
extern void C2_HOOK_CDECL BrMatrix34PostShearZ();
extern void C2_HOOK_CDECL BrMatrix34PostTransform();
extern void C2_HOOK_CDECL BrTransformToMatrix34();
extern void C2_HOOK_FASTCALL XZToColumnXZ(tU8* pColumn_x, tU8* pColumn_z, br_scalar pX, br_scalar pZ, tTrack_spec* pTrack_spec);
extern br_material* gBlack_material;
extern char gConst_kangeroo_force_factor[];
extern tProgram_state gProgram_state;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMatrix34LPInverse();
extern void C2_HOOK_CDECL BrMatrix34Mul();
extern int C2_HOOK_FASTCALL CullPlacementFaces(tPhysics_object* pObject, tPhysics_shape* pShape, br_matrix34* pMat);
extern int C2_HOOK_FASTCALL FUN_00422fe0(tCollision_contact* pCollision_list, float* pContact_pos, float pT, float* pNormal, undefined4 pUnk5, int pCollision_count, tPhysics_object* pOwner, int pType, void* pCollision_data, float* pOptional_normal);
extern int C2_HOOK_FASTCALL FUN_004236a0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch, int* pHas_collision);
extern int C2_HOOK_FASTCALL FUN_00423c00(tPhysics_object* pOwner, br_scalar* pSphere, void* pCollision_list, int pCollision_count, int pUnused5, br_vector3* pEdge_start, br_vector3* pEdge_end, void* pUnused8);
extern int C2_HOOK_FASTCALL FUN_00423ed0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch);
extern int C2_HOOK_FASTCALL FUN_00424140(tPhysics_object* pObject, tPhysics_shape* pBounds_shape, tCollision_contact* pCollision_list, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pPolyhedron_data, void* pScratch);
extern void C2_HOOK_FASTCALL PhysicsError(tPhysicsError pError, const char* pMessage);
extern void C2_HOOK_FASTCALL SphereFaceCollide(tFace_ref* pFace, br_vector3* pStart, br_vector3* pEnd, br_scalar pRadius, void* pUnused_point, br_vector3* pNormal, br_scalar* pT);
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_0058ad10[];
extern char gData_0058ad14[];
extern char gData_0058ad30[];
extern char gData_0058ad40[];
extern char gDouble_0058ad00[];
extern char gDouble_0058ad38[];
extern char gDouble_0058ad48[];
extern char gFloat_0058ad08[];
extern char gFloat_0058ad0c[];
extern char gFloat_0058ad18[];
extern char gFloat_0058ad24[];
extern char gFloat_0058ad28[];
extern char gFloat_0058ad2c[];
extern char gFloat_0058ad54[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_0058ad10[];
extern char gMatchData_0058ad14[];
extern char gMatchData_0058ad30[];
extern char gMatchData_0058ad40[];
extern char gMatchDouble_0058ad00[];
extern char gMatchDouble_0058ad38[];
extern char gMatchDouble_0058ad48[];
extern char gMatchFloat_0058ad08[];
extern char gMatchFloat_0058ad0c[];
extern char gMatchFloat_0058ad18[];
extern char gMatchFloat_0058ad24[];
extern char gMatchFloat_0058ad28[];
extern char gMatchFloat_0058ad2c[];
extern char gMatchFloat_0058ad54[];
#endif
#ifdef C2_USE_ASM
#include "asm/game/raycast/004e3a30_PickBoundsTestRay__raycast.c"
#else
// FUNCTION: CARMA2_C 0x004e3a30
int C2_HOOK_FASTCALL PickBoundsTestRay__raycast(br_bounds* b, br_vector3* rp, br_vector3* rd, br_scalar t_near, br_scalar t_far, br_scalar* new_t_near, br_scalar* new_t_far) {
    int i;
    float s;
    float t;

    for (i = 0; i < 3; i++) {
        if (rd->v[i] > 2.384186e-07f) {
            s = (rp->v[i] - b->max.v[i]) * (1.0f / (rd->v[i] * 1.0f));
            if (s > BR_SCALAR_MAX) {
                t_near = BR_SCALAR_MAX;
            } else if (s > t_near) {
                t_near = s;
            }
            t = (rp->v[i] - b->min.v[i]) * (1.0f / (rd->v[i] * 1.0f));
            if (t < BR_SCALAR_MIN) {
                t_far = BR_SCALAR_MIN;
            } else if (t < t_far) {
                t_far = t;
            }
        } else if (rd->v[i] < -2.384186e-07f) {
            s = (rp->v[i] - b->max.v[i]) * (1.0f / (rd->v[i] * 1.0f));
            if (s < BR_SCALAR_MIN) {
                t_far = BR_SCALAR_MIN;
            } else if (s < t_far) {
                t_far = s;
            }
            t = (rp->v[i] - b->min.v[i]) * (1.0f / (rd->v[i] * 1.0f));
            if (t > BR_SCALAR_MAX) {
                t_near = BR_SCALAR_MAX;
            } else if (t > t_near) {
                t_near = t;
            }
        } else if (rp->v[i] > b->max.v[i] || rp->v[i] < b->min.v[i]) {
            return 0;
        }
    }
    if (t_near <= t_far) {
        *new_t_near = t_near;
        *new_t_far = t_far;
        return 1;
    }
    return 0;
}
#endif

// FUNCTION: CARMA2_HW 0x004e3840
int C2_HOOK_FASTCALL ActorPick2D(br_actor* ap, br_model* model, br_material* material, dr_pick2d_cbfn* callback, void* arg) {
    br_actor* a;
    br_model* this_model;
    br_material* this_material;
    br_matrix34 m_to_v;
    br_matrix34 v_to_m;
    br_scalar t_near;
    br_scalar t_far;
    int r;
    br_vector3 dir;

    r = 0;
    if (ap->model != NULL) {
        this_model = ap->model;
    } else {
        this_model = model;
    }
    if (ap->material != NULL) {
        this_material = ap->material;
    } else {
        this_material = material;
    }
    if (ap->render_style == BR_RSTYLE_NONE) {
        return 0;
    }
    m_to_v = gPick_model_to_view__raycast;

    BrMatrix34PreTransform(&gPick_model_to_view__raycast, &ap->t);
    switch (ap->type) {
    case BR_ACTOR_MODEL:
        if (this_model != NULL) {
            BrMatrix34Inverse(&v_to_m, &gPick_model_to_view__raycast);
            if (PickBoundsTestRay__raycast(&this_model->bounds,
                    (br_vector3 *) v_to_m.m[3], (br_vector3 *) v_to_m.m[2],
                    0.f, BR_SCALAR_MAX, &t_near, &t_far) != 0) {
                BrVector3Negate(&dir, (br_vector3 *) v_to_m.m[2]);
                r = callback(
                        ap, this_model, this_material, (br_vector3 *) v_to_m.m[3],
                        &dir, t_near, t_far, arg);
                if (r != 0) {
                    goto done;
                }
            }
            if (r != 0) {
                goto done;
            }
        }
        break;
    case BR_ACTOR_BOUNDS:
    case BR_ACTOR_BOUNDS_CORRECT:
        BrMatrix34Inverse(&v_to_m, &gPick_model_to_view__raycast);
        if (PickBoundsTestRay__raycast((br_bounds*)ap->type_data,
                (br_vector3*)v_to_m.m[3], (br_vector3*)v_to_m.m[2],
                0.0f, BR_SCALAR_MAX, &t_near, &t_far) != 0) {
            for (a = ap->children; a != NULL; a = a->next) {
                r = ActorPick2D(a, this_model, this_material, callback, arg);
                if (r != 0) {
                    break;
                }
            }
        }
        goto done;
    }
    for (a = ap->children; a != NULL; a = a->next) {
        r = ActorPick2D(a, this_model, this_material, callback, arg);
        if (r != 0) {
            break;
        }
    }
done:
    gPick_model_to_view__raycast = m_to_v;
    return r;
}

int C2_HOOK_FASTCALL DRActorToRoot(br_actor* a, br_actor* world, br_matrix34* m) {

    if (a == world) {
        BrMatrix34Identity(m);
        return 1;
    } else {
        BrTransformToMatrix34(m, &a->t);
        for (a = a->parent; a != NULL && a != world; a = a->parent) {
            if (a->t.type != BR_TRANSFORM_IDENTITY) {
                BrMatrix34PostTransform(m, &a->t);
            }
        }
        return a == world;
    }
}

#ifdef C2_USE_ASM
#include "asm/game/raycast/004e36f0_DRScenePick2DXY.c"
#else
// FUNCTION: CARMA2_C 0x004e36f0
int C2_HOOK_FASTCALL DRScenePick2DXY(br_actor* world, br_actor* camera, br_pixelmap* viewport, int pick_x, int pick_y, dr_pick2d_cbfn* callback, void* arg) {
    br_matrix34 camera_tfm;
    br_scalar scale;
    br_scalar cos_angle;
    br_scalar sin_angle;
    br_angle view_over_2;
    br_camera* camera_data;

    camera_data = (br_camera*)camera->type_data;
    DRActorToRoot(camera, world, &camera_tfm);
    BrMatrix34Inverse(&gPick_model_to_view__raycast, &camera_tfm);
    view_over_2 = camera_data->field_of_view / 2;
    cos_angle = BR_COS(view_over_2);
    sin_angle = BR_SIN(view_over_2);
    scale = cos_angle / sin_angle;
    BrMatrix34PostScale(&gPick_model_to_view__raycast, scale / camera_data->aspect, scale, 1.f);
    BrMatrix34PostShearZ(&gPick_model_to_view__raycast,
                         (float)(2 * pick_x) / (float)viewport->width,
                         (float)(-2 * pick_y) / (float)viewport->height);
    return ActorPick2D(world, NULL, gBlack_material, callback, arg);
}
#endif

// FUNCTION: CARMA2_HW 0x004e45b0
int C2_HOOK_CDECL FindYVerticallyBelowPolyCallBack(br_model* pModel, br_material* pMaterial, br_vector3* pRay_pos, br_vector3* pRay_dir, float pT, int pF, int pE, int pV, br_vector3* pPoint, br_vector2* pMap, void* pContext) {
    br_scalar the_y;

    if (pMaterial == NULL || pMaterial->identifier == NULL
            || (pMaterial->identifier[0] != '!'
            && pMaterial->identifier[0] != '>')) {
        the_y = pPoint->v[1];
        if (the_y > gHighest_y_below) {
            gHighest_y_below = the_y;
            gMaterial_below = pMaterial;
        }
    }
    return 0;
}

int C2_HOOK_FASTCALL BadDiv_raycast(br_scalar a, br_scalar b) {

    return fabsf(b) < 1.0f && fabs(a) > fabs(b) * BR_SCALAR_MAX;
}

void C2_HOOK_FASTCALL DRVector2AccumulateScale_raycast(br_vector2* a, br_vector2* b, br_scalar s) {

    a->v[0] = b->v[0] * s + a->v[0];
    a->v[1] = b->v[1] * s + a->v[1];
}

#ifdef CARPOCALYPSE2_FIX_BUGS
/* Same rule as finteray.c. */
static br_material* DrGroupMaterial(br_model* model, v11group* group, br_material* fallback) {
    br_material* face_material;
    char* id;

    if (model == NULL || model->faces == NULL || group->face_user == NULL
            || group->face_user[0] >= model->nfaces) {
        return fallback;
    }
    face_material = model->faces[group->face_user[0]].material;
    if (face_material == NULL) {
        return fallback;
    }
    id = face_material->identifier;
    if (id != NULL && (id[0] == '!' || id[0] == '>')) {
        return face_material;
    }
    if (group->face_colours.materials != NULL && *group->face_colours.materials == face_material) {
        return face_material;
    }
    return fallback;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/raycast/004e3d90_DRModelPick2D_raycast.c"
#else
// FUNCTION: CARMA2_C 0x004e3d90
int C2_HOOK_FASTCALL DRModelPick2D_raycast(br_model* model, br_material* material, br_vector3* ray_pos, br_vector3* ray_dir, br_scalar t_near, br_scalar t_far, dr_modelpick2d_raycast_cbfn* callback, void* arg) {
    int f;
    int axis_m;
    int axis_0;
    int axis_1;
    int group;
    br_scalar t;
    br_scalar d;
    br_vector3 p;
    float u0;
    float u1;
    float u2;
    float v0;
    float v1;
    float v2;
    br_scalar v0i1;
    br_scalar v0i2;
    float alpha;
    float beta;
    float f_d;
    float f_n;
    br_scalar s_alpha;
    br_scalar s_beta;
    br_vector2 map;
    int v;
    int e;
    int r;
    br_material* this_material;
    br_scalar numerator;
    v11face* v11f;
    v11group* v11g;
    br_vector4* eqn;

    t_near -= 0.001f;
    t_far += 0.001f;
    for (group = 0; group < V11MODEL(model)->ngroups; group++) {
        v11g = &V11MODEL(model)->groups[group];
        for (f = 0; f < v11g->nfaces; f++) {
            v11f = &v11g->faces[f];
            eqn = &v11f->eqn;
#ifdef CARPOCALYPSE2_FIX_BUGS
            this_material = DrGroupMaterial(model, v11g, material);
#else
            if (v11g->face_colours.materials[0] != NULL) {
                this_material = v11g->face_colours.materials[0];
            } else {
                this_material = material;
            }
#endif
            d = BrVector3Dot(eqn, ray_dir);
            if ((fabsf(d) >= 2.3841858e-7f && this_material != NULL && (this_material->flags & (BR_MATF_TWO_SIDED | BR_MATF_ALWAYS_VISIBLE)) != 0) || d <= 0.0) {
                numerator = BrVector3Dot(eqn, ray_pos) - eqn->v[3];
                if (!BadDiv_raycast(numerator, d)) {
                    t = -(numerator / d);
                    if (t >= t_near && t <= t_far) {
                        BrVector3Scale(&p, ray_dir, t);
                        BrVector3Accumulate(&p, ray_pos);
                        axis_m = (fabsf(eqn->v[1]) > fabsf(eqn->v[0])) ? 1 : 0;
                        if (fabsf(eqn->v[2]) > fabsf(eqn->v[axis_m])) {
                            axis_m = 2;
                        }
                        if (axis_m == 0) {
                            axis_0 = 1;
                            axis_1 = 2;
                        } else if (axis_m == 1) {
                            axis_0 = 0;
                            axis_1 = 2;
                        } else if (axis_m == 2) {
                            axis_0 = 0;
                            axis_1 = 1;
                        }

                        v0 = v11g->vertices[v11f->vertices[0]].p.v[axis_0];
                        u0 = v11g->vertices[v11f->vertices[0]].p.v[axis_1];

                        v1 = v11g->vertices[v11f->vertices[1]].p.v[axis_0] - v0;
                        u1 = v11g->vertices[v11f->vertices[1]].p.v[axis_1] - u0;
                        v2 = v11g->vertices[v11f->vertices[2]].p.v[axis_0] - v0;
                        u2 = v11g->vertices[v11f->vertices[2]].p.v[axis_1] - u0;

                        v0i1 = p.v[axis_0] - v0;
                        v0i2 = p.v[axis_1] - u0;
                        if (fabs(v1) > 2.3841858e-7f) {
                            f_d = v0i2 * v1 - u1 * v0i1;
                            f_n = u2 * v1 - u1 * v2;
                            if (f_n == 0.) {
                                continue;
                            }
                            beta = f_d / f_n;
                            alpha = (v0i1 - beta * v2) / v1;
                        } else {
                            beta = v0i1 / v2;
                            alpha = (v0i2 - beta * u2) / u1;
                        }

                        if (alpha >= 0.0 && beta >= 0.0 && beta + alpha <= 1.0) {
                            s_alpha = alpha;
                            s_beta = beta;
                            BrVector2Scale(&map, &v11g->vertices[v11f->vertices[1]].map, s_alpha);
                            DRVector2AccumulateScale_raycast(
                                &map,
                                &v11g->vertices[v11f->vertices[2]].map,
                                s_beta);
                            DRVector2AccumulateScale_raycast(
                                &map,
                                &v11g->vertices[v11f->vertices[0]].map,
                                1.0f - (s_alpha + s_beta));
                            v = 0;
                            e = 1;
                            if (s_alpha <= s_beta) {
                                if (0.5f - s_beta / 2.0f > s_alpha) {
                                    e = 0;
                                }
                                if (1.0f - s_beta * 2.0f < s_alpha) {
                                    v = 1;
                                }
                            } else {
                                if (1.0f - s_beta * 2.0f > s_alpha) {
                                    e = 2;
                                }
                                if (0.5f - s_beta / 2.0f < s_alpha) {
                                    v = 2;
                                }
                            }
                            r = callback(model, this_material, ray_pos, ray_dir, t, f, e, v, &p, &map, arg);
                            if (r != 0) {
                                return r;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
#endif

// FUNCTION: CARMA2_HW 0x004e4570
int C2_HOOK_CDECL FindYVerticallyBelowCallBack(br_actor* pActor, br_model* pModel, br_material* pMaterial, br_vector3* pRay_pos, br_vector3* pRay_dir, float pT_near, float pT_far, void* pArg) {
    if (gProgram_state.current_car.car_actor != pActor) {
        DRModelPick2D_raycast(pModel, pMaterial, pRay_pos, pRay_dir, pT_near, pT_far, FindYVerticallyBelowPolyCallBack, pArg);
    }
    return 0;
}

int C2_HOOK_FASTCALL DRScenePick2D(br_actor* world, br_actor* camera, dr_pick2d_cbfn* callback, void* arg) {
    br_matrix34 camera_tfm;
    br_scalar scale;
    br_scalar angle;
    br_scalar aspect;
    br_scalar cos_angle;
    br_scalar sin_angle;
    br_angle view_over_2;
    br_camera* camera_data;

    camera_data = (br_camera*)camera->type_data;
    DRActorToRoot(camera, world, &camera_tfm);
    BrMatrix34Inverse(&gPick_model_to_view__raycast, &camera_tfm);
    view_over_2 = camera_data->field_of_view / 2;
    aspect = camera_data->aspect;
    angle = BrAngleToRadian(view_over_2);
    cos_angle = cosf(angle);
    sin_angle = sinf(angle);
    scale = cos_angle / sin_angle;

    BrMatrix34PostScale(&gPick_model_to_view__raycast, scale / aspect, scale, 1.0f);
    return ActorPick2D(world, NULL, gBlack_material, callback, arg);
}

#ifdef C2_USE_ASM
#include "asm/game/raycast/004e4370_FindYVerticallyBelow.c"
#else
// FUNCTION: CARMA2_C 0x004e4370
br_scalar C2_HOOK_FASTCALL FindYVerticallyBelow(br_vector3* pPosition) {
    tU8 cx;
    tU8 cz;
    tU8 x;
    tU8 z;
    tTrack_spec* track_spec;

    track_spec = &gProgram_state.track_spec;
    XZToColumnXZ(&cx, &cz, pPosition->v[0], pPosition->v[2], track_spec);
    gHighest_y_below = BR_SCALAR_MIN;
    gY_picking_camera->t.t.translate.t = *pPosition;
    for (x = MAX(0, cx - 1); x < MIN(track_spec->ncolumns_x, cx + 2); x++) {
        for (z = MAX(0, cz - 1); z < MIN(track_spec->ncolumns_z, cz + 2); z++) {
            if (track_spec->columns[z][x].actor_0x0 != NULL) {
                DRScenePick2D(track_spec->columns[z][x].actor_0x0, gY_picking_camera, FindYVerticallyBelowCallBack, NULL);
            }
        }
    }
    return gHighest_y_below;
}
#endif

// FUNCTION: CARMA2_HW 0x004e4600
br_scalar C2_HOOK_FASTCALL FindYVerticallyBelow2(br_vector3* pCast_point) {
    br_scalar result;
    int number_of_attempts;
    br_vector3 cast_point;

    number_of_attempts = 0;
    BrVector3Copy(&cast_point, pCast_point);
    do {
        result = FindYVerticallyBelow(&cast_point);
        cast_point.v[1] += .2f;
    } while (result < -100.f && number_of_attempts++ < 10);
    return result;
}

// FUNCTION: CARMA2_HW 0x004e4300
int C2_HOOK_CDECL FindHighestPolyCallBack__raycast(br_model* pModel, br_material* pMaterial, br_vector3* pRay_pos, br_vector3* pRay_dir, br_scalar pT, int pF, int pE, int pV, br_vector3* pPoint, br_vector2* pMap, void* pArg) {
    br_scalar the_y;

    the_y = pPoint->v[1];
    if (the_y <= gCurrent_y) {
        if (the_y > gHighest_y_below) {
            gHighest_y_below = the_y;
            gBelow_face_index = pF;
            gBelow_model = pModel;
        }
    } else {
        if (the_y < gLowest_y_above) {
            gLowest_y_above = the_y;
            gAbove_face_index = pF;
            gAbove_model = pModel;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004e3d50
int C2_HOOK_CDECL FindHighestCallBack__raycast(br_actor* pActor, br_model* pModel, br_material* pMaterial, br_vector3* pRay_pos, br_vector3* pRay_dir, br_scalar pT_near, br_scalar pT_far, void* pArg) {
    if (gProgram_state.current_car.car_actor != pActor) {
        DRModelPick2D_raycast(pModel, pMaterial, pRay_pos, pRay_dir, pT_near, pT_far, FindHighestPolyCallBack__raycast, pArg);
    }
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/game/raycast/004e3bc0_FindBestY.c"
#else
// FUNCTION: CARMA2_C 0x004e3bc0
void C2_HOOK_FASTCALL FindBestY(br_vector3* pPosition, br_actor* pWorld, br_scalar pStarting_height, br_scalar* pNearest_y_above, br_scalar* pNearest_y_below, br_model** pNearest_above_model, br_model** pNearest_below_model, int* pNearest_above_face_index, int* pNearest_below_face_index) {

    gLowest_y_above = 30000.0;
    gHighest_y_below = -30000.0;
    gCurrent_y = pPosition->v[1] + 1.192093e-5f;
    gY_picking_camera->t.t.translate.t = *pPosition;
    gY_picking_camera->t.t.mat.m[3][1] += pStarting_height;
    DRScenePick2D(pWorld, gY_picking_camera, FindHighestCallBack__raycast, NULL);
    *pNearest_y_above = gLowest_y_above;
    *pNearest_y_below = gHighest_y_below;
    *pNearest_above_model = gAbove_model;
    *pNearest_below_model = gBelow_model;
    *pNearest_above_face_index = gAbove_face_index;
    *pNearest_below_face_index = gBelow_face_index;
}
#endif

// FUNCTION: CARMA2_HW 0x004e3660
void C2_HOOK_FASTCALL InitRayCasting(void) {
#ifndef CARPOCALYPSE2_MATCHING
    br_camera* cam;

    gY_picking_camera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
    cam = gY_picking_camera->type_data;
    cam->type = BR_CAMERA_PERSPECTIVE_FOV;
    cam->field_of_view = BrDegreeToAngle(70);
    cam->hither_z = 0.001f;
    cam->yon_z = 1000.0f;
    cam->aspect = 1.0f;

    gY_picking_camera->t.t.mat.m[0][0] = 1.0f;
    gY_picking_camera->t.t.mat.m[0][1] = 0.0f;
    gY_picking_camera->t.t.mat.m[0][2] = 0.0f;
    gY_picking_camera->t.t.mat.m[1][0] = 0.0f;
    gY_picking_camera->t.t.mat.m[1][1] = 0.0f;
    gY_picking_camera->t.t.mat.m[1][2] = -1.0f;
    gY_picking_camera->t.t.mat.m[2][0] = 0.0f;
    gY_picking_camera->t.t.mat.m[2][1] = 1.0f;
    gY_picking_camera->t.t.mat.m[2][2] = 0.0f;
#else
    br_camera* cam;

    gY_picking_camera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
    cam = gY_picking_camera->type_data;
    cam->type = BR_CAMERA_PERSPECTIVE_FOV;
    cam->field_of_view = BrDegreeToAngle(70);
    cam->hither_z = 0.001f;
    cam->yon_z = 1000.0f;
    cam->aspect = 1.0f;

    gY_picking_camera->t.t.mat.m[0][0] = 1.0f;
    gY_picking_camera->t.t.mat.m[0][1] = 0.0f;
    gY_picking_camera->t.t.mat.m[0][2] = 0.0f;
    gY_picking_camera->t.t.mat.m[1][0] = 0.0f;
    gY_picking_camera->t.t.mat.m[1][1] = 0.0f;
    gY_picking_camera->t.t.mat.m[1][2] = -1.0f;
    gY_picking_camera->t.t.mat.m[2][0] = 0.0f;
    gY_picking_camera->t.t.mat.m[2][1] = 1.0f;
    gY_picking_camera->t.t.mat.m[2][2] = 0.0f;
#endif
}

// BadDiv

// DRVector2AccumulateScale

// PickBoundsTestRay

// ActorPick2D

// DRScenePick2DXY

// DRScenePick2D

// DRModelPick2D

// FindHighestPolyCallBack

// FindHighestCallBack

#ifdef C2_USE_ASM
#include "asm/game/raycast/004226d0_FUN_004226d0.c"
#else
// FUNCTION: CARMA2_C 0x004226d0
tFace_ref* C2_HOOK_FASTCALL FUN_004226d0(const br_vector3* pRay_pos, const br_vector3* pRay_dir, br_vector3* pHit_normal, br_scalar* pDistance, br_vector3* pHit_position, tFace_ref* pFaces, int pFace_count) {
    br_scalar t;
    br_vector3 coll_pos;
    br_vector3 normal;
    br_vector3* pNormal_output;
    tFace_ref* current_face;
    int remaining_faces;

    *pDistance = 2.0f;
    if (pFace_count > 0) {
        current_face = pFaces;
        remaining_faces = pFace_count;
        pNormal_output = pHit_position;
        do {
            CheckSingleFace(current_face, (br_vector3*)pRay_pos, (br_vector3*)pRay_dir, &normal, &t, &coll_pos);
            if (t < *pDistance) {
                *pDistance = t;
                pHit_normal->v[0] = normal.v[0];
                pHit_normal->v[1] = normal.v[1];
                pHit_normal->v[2] = normal.v[2];
                pNormal_output->v[0] = coll_pos.v[0];
                pNormal_output->v[1] = coll_pos.v[1];
                pNormal_output->v[2] = coll_pos.v[2];
                pHit_position = (br_vector3*)current_face;
            }
            current_face++;
            remaining_faces--;
        } while (remaining_faces != 0);
    }
    if (*pDistance < gFLOAT_00589968) {
        return (tFace_ref*)pHit_position;
    }
    return NULL;
}
#endif

// FindBestY

// FindYVerticallyBelowPolyCallBack

// FindYVerticallyBelowCallBack

// FindYVerticallyBelow

// FindYVerticallyBelow2

// Contacts of every shape of pObject (box, polyhedron, wireframe, wireframe
// polyhedron, sphere) with the track faces gathered in
// gFace_list__car[box_face_start, box_face_end). Each shape's points are swept
// from where transform_matrix puts them (points[i], start of the step) to
// where the shape transform puts them (points[64 + i]: the actor matrix, or
// transform_matrix during a sensible-place test, when the start points are
// the world centre of mass instead). Records are appended from
// pCollision_buffer[pIndex] (tCollision_contact), at most 0x28 - pIndex.
// Returns 0 when nothing touched (no faces, pIndex > 0x24, or no contact),
// else the index of the first appended contact whose normal turns away from
// the first one's (dot <= 0.95), or the appended count. Writes the shapes'
// edge-contact flag to field_0xed and, on contact, reloads omega from
// rotate_omega. CollectPlacementFaces (physics.c) is the same function.
#ifdef C2_USE_ASM
#include "asm/game/raycast/004228b0_FUN_004228b0.c"
#else
// FUNCTION: CARMA2_C 0x004228b0
int C2_HOOK_FASTCALL FUN_004228b0(tPhysics_object* pObject, void* pCollision_buffer, int pIndex) {
    int collision_count;
    int sphere_count;
    int has_collision;
    int has_any_collision;
    int point_index;
    int result_index;
    tPhysics_shape* pShape;
    tFace_ref* closest_face;
    tCollision_shape_test_data shape_data;
    br_vector3 local_point;
    br_vector3 scratch[8];
    br_vector3 unused_point;
    br_vector3 face_normal;
    br_vector3 closest_face_normal;
    br_vector3 normal_in_object;
    br_vector3 normal_in_actor;
    br_vector3 contact_point;
    br_scalar distance;
    br_scalar closest_distance;
    br_matrix34 inverse_actor_matrix;
    br_matrix34 object_to_actor_matrix;
    br_matrix34* pShape_transform;

    /* The final normal scan always starts at 1: the asm keeps this in ebx, which every shape
     * iteration reuses (shape matrix, sphere data, remaining slots) and the loop exit reloads
     * from [esp + 0x64]. */
    result_index = 1;
    collision_count = 0;
    has_any_collision = 0;
    pShape = pObject->shape;
    if (pObject->box_face_start == pObject->box_face_end) {
        return 0;
    }
    if (pIndex > 0x24) {
        return 0;
    }
    BrMatrix34LPInverse(&inverse_actor_matrix, &pObject->actor->t.t.mat);
    BrMatrix34Mul(&object_to_actor_matrix, &pObject->transform_matrix, &inverse_actor_matrix);

    for (; pShape != NULL; pShape = pShape->common.next) {
        if (!FUN_00423320(pObject, pShape, &object_to_actor_matrix)) {
            continue;
        }
        if (gSensible_place_collect_active != 0) {
            pShape_transform = &pObject->transform_matrix;
        } else {
            pShape_transform = &pObject->actor->t.t.mat;
        }
        shape_data.point_count = 0;
        shape_data.edge_count = 0;
        shape_data.edges = NULL;
        switch (pShape->common.type) {
        case kCollisionShapeType_Box:
            shape_data.point_count = 8;
            shape_data.edge_count = 12;
            shape_data.edges = (tPolyhedron_edge_indexes*)gBox_edges__raycast;
            for (point_index = 0; point_index < shape_data.point_count; point_index++) {
                local_point.v[0] = (point_index & 2) != 0 ? pShape->box.common.bb.min.v[0] : pShape->box.common.bb.max.v[0];
                local_point.v[1] = (point_index & 1) != 0 ? pShape->box.common.bb.min.v[1] : pShape->box.common.bb.max.v[1];
                local_point.v[2] = (point_index & 4) != 0 ? pShape->box.common.bb.min.v[2] : pShape->box.common.bb.max.v[2];
                /* both from the local point: [i] at the physics transform, [64 + i] at the shape transform */
                BrMatrix34ApplyP(&shape_data.points[point_index], &local_point, &pObject->transform_matrix);
                BrMatrix34ApplyP(&shape_data.points[point_index + 64], &local_point, pShape_transform);
                shape_data.point_flags[point_index] = 0;
            }
            break;
        case kCollisionShapeType_Polyhedron:
        case kCollisionShapeType_Wireframe_Polyhedron:
            shape_data.point_count = (tU16)pShape->polyhedron.polyhedron.count_points;
            shape_data.edge_count = (tU16)pShape->polyhedron.polyhedron.count_edges;
            shape_data.edges = pShape->polyhedron.polyhedron.edges;
            for (point_index = 0; point_index < shape_data.point_count; point_index++) {
                BrMatrix34ApplyP(&shape_data.points[point_index], &pShape->polyhedron.polyhedron.points[point_index], &pObject->transform_matrix);
                BrMatrix34ApplyP(&shape_data.points[point_index + 64], &pShape->polyhedron.polyhedron.points[point_index], pShape_transform);
                shape_data.point_flags[point_index] = 0;
            }
            break;
        case kCollisionShapeType_Wireframe:
            shape_data.point_count = (tU16)pShape->wireframe.wireframe.count_points;
            shape_data.edge_count = (tU16)pShape->wireframe.wireframe.count_lines;
            shape_data.edges = pShape->wireframe.wireframe.lines;
            for (point_index = 0; point_index < shape_data.point_count; point_index++) {
                BrMatrix34ApplyP(&shape_data.points[point_index], &pShape->wireframe.wireframe.points[point_index], &pObject->transform_matrix);
                BrMatrix34ApplyP(&shape_data.points[point_index + 64], &pShape->wireframe.wireframe.points[point_index], pShape_transform);
                shape_data.point_flags[point_index] = 0;
            }
            break;
        case kCollisionShapeType_Sphere:
            shape_data.point_count = 1;
            BrMatrix34ApplyP(&shape_data.points[0], &pShape->sphere.sphere.center, &pObject->transform_matrix);
            BrMatrix34ApplyP(&shape_data.points[64], &pShape->sphere.sphere.center, pShape_transform);
            break;
        default:
            ((void (C2_HOOK_FASTCALL *)(tPhysicsError, const char*))PhysicsError)(ePhysicsError_UnknownShapeType, "");
            break;
        }

        if (gSensible_place_collect_active != 0) {
            /* Placement test (L00422c11): every point starts at the world centre of mass, so the
             * sweep centre -> point catches any point already inside a face. The asm overwrites the
             * start points [0, n), not the end points. */
            BrMatrix34ApplyP(&shape_data.points[0], &pObject->cmpos, &pObject->transform_matrix);
            for (point_index = 1; point_index < shape_data.point_count; point_index++) {
                shape_data.points[point_index] = shape_data.points[0];
            }
        }

        if (pShape->common.type == kCollisionShapeType_Sphere) {
            closest_distance = 2.0f;
            closest_face = NULL;
            for (point_index = pObject->box_face_start; point_index < pObject->box_face_end; point_index++) {
                SphereFaceCollide(&gFace_list__car[point_index], &shape_data.points[0], &shape_data.points[64],
                        pShape->sphere.sphere.radius, &unused_point, &face_normal, &distance);
                if (distance < closest_distance) {
                    closest_distance = distance;
                    closest_face = &gFace_list__car[point_index];
                    closest_face_normal = face_normal;
                }
            }
            sphere_count = collision_count;
            if (closest_distance <= gFLOAT_0058996c) {
                /* As FUN_00423ce0 does for edges: the contact normal is the world face normal in
                 * the transform_matrix frame, the contact point is the sphere centre pushed back by
                 * the radius along the same normal in the actor frame (L00422e20..L00422edc). */
                BrMatrix34TApplyV(&normal_in_object, &closest_face_normal, &pObject->transform_matrix);
                BrMatrix34TApplyV(&normal_in_actor, &closest_face_normal, &pObject->actor->t.t.mat);
                contact_point.v[0] = pShape->sphere.sphere.center.v[0] - pShape->sphere.sphere.radius * normal_in_actor.v[0];
                contact_point.v[1] = pShape->sphere.sphere.center.v[1] - pShape->sphere.sphere.radius * normal_in_actor.v[1];
                contact_point.v[2] = pShape->sphere.sphere.center.v[2] - pShape->sphere.sphere.radius * normal_in_actor.v[2];
                sphere_count = FUN_00422fe0((tCollision_contact*)pCollision_buffer + pIndex, (float*)&contact_point,
                        closest_distance, (float*)&normal_in_object, 0, collision_count, pObject, 3,
                        closest_face, NULL);
            }
            sphere_count = FUN_00423c00(pObject, &pShape->sphere.sphere.radius,
                    (tCollision_contact*)pCollision_buffer + pIndex, sphere_count, 0x28 - pIndex,
                    &shape_data.points[0], &shape_data.points[64], scratch);
            /* Original quirk (just before L00422f29): the running count only grows by one per sphere
             * shape, however many records the face and edge scans wrote past it. */
            collision_count += sphere_count > collision_count;
        } else {
            has_collision = 0;
            if (pObject->field_0xed != 0) {
                collision_count = FUN_004236a0(pObject, pShape, (tCollision_contact*)pCollision_buffer + pIndex, collision_count,
                        0x28 - pIndex, &shape_data, scratch, &has_collision);
            }
            has_any_collision |= has_collision;
            collision_count = FUN_00423ed0(pObject, pShape, (tCollision_contact*)pCollision_buffer + pIndex, collision_count,
                    0x28 - pIndex, &shape_data, scratch);
            if (has_collision == 0) {
                collision_count = FUN_00424140(pObject, pShape, (tCollision_contact*)pCollision_buffer + pIndex,
                        collision_count, 0x28 - pIndex, &shape_data, scratch);
            }
        }
    }

    pObject->field_0xed = (tU8)has_any_collision;
    if (collision_count == 0) {
        return 0;
    }
    if (collision_count > 1) {
        tCollision_contact* slot = (tCollision_contact*)pCollision_buffer + pIndex;

        for (; result_index < collision_count; result_index++) {
            if (slot[result_index].normal.v[2] * slot[0].normal.v[2] +
                    slot[0].normal.v[1] * slot[result_index].normal.v[1] +
                    slot[0].normal.v[0] * slot[result_index].normal.v[0] <= gDouble_00589970) {
                break;
            }
        }
    }
    pObject->omega.v[0] = pObject->rotate_omega.v[0];
    pObject->omega.v[1] = pObject->rotate_omega.v[1];
    pObject->omega.v[2] = pObject->rotate_omega.v[2];
    return result_index;
}
#endif

#pragma auto_inline(off)
#ifdef C2_USE_ASM
#include "asm/game/raycast/00422fe0_FUN_00422fe0.c"
#else
// FUNCTION: CARMA2_C 0x00422fe0
int C2_HOOK_FASTCALL FUN_00422fe0(tCollision_contact* pCollision_list, float* pContact_pos, float pT, float* pNormal, undefined4 pUnk5, int pCollision_count, tPhysics_object* pOwner, int pType, void* pCollision_data, float* pOptional_normal) {
    float fVar2;
    float fVar3;
    float fVar4;
    float fVar5;
    int iVar6;
    register int iVar8;
    register int iVar9;

    (void)pUnk5;
    (void)pUnk5;
    if (pOwner->parent == NULL) {
        tPhysics_joint* joint;
        float local_18[6];

        joint = pOwner->physics_joint2;
        if (joint != NULL && joint->type != 0) {
            iVar8 = 0;
            local_18[3] = pOwner->bb1.max.v[0] - joint->field_0x08.v[0];
            local_18[4] = pOwner->bb1.max.v[1] - joint->field_0x08.v[1];
            local_18[5] = pOwner->bb1.max.v[2] - joint->field_0x08.v[2];
            local_18[0] = pOwner->bb1.min.v[0] - joint->field_0x08.v[0];
            local_18[1] = pOwner->bb1.min.v[1] - joint->field_0x08.v[1];
            local_18[2] = pOwner->bb1.min.v[2] - joint->field_0x08.v[2];
            fVar5 = gFLOAT_00589978;
            do {
                fVar2 = (float)fabs(*(float*)((tU8*)local_18 + iVar8 + 0xc));
                if ((float)fabs(*(float*)((tU8*)local_18 + iVar8)) <= fVar2) {
                    fVar2 = (float)fabs(*(float*)((tU8*)local_18 + iVar8));
                }
                if (fVar5 < fVar2) {
                    fVar5 = fVar2;
                }
                iVar8 = iVar8 + 4;
            } while (iVar8 < 0xc);
            fVar5 = (float)((double)fVar5 - gDouble_00589980);
            fVar2 = (float)fabs(pContact_pos[1] - joint->field_0x08.v[1]);
            if ((float)fabs(pContact_pos[0] - joint->field_0x08.v[0]) < fVar5 && fVar2 < fVar5 &&
                    fVar2 + fVar2 < pOwner->bb1.max.v[1] - pOwner->bb1.min.v[1] &&
                    (float)fabs(pContact_pos[2] - joint->field_0x08.v[2]) < fVar5) {
                return pCollision_count;
            }
        }
    }
    iVar8 = 0;
    if (0 < pCollision_count) {
        do {
            fVar4 = pCollision_list[iVar8].r1.v[0] - (pContact_pos[0] - pOwner->cmpos.v[0]);
            fVar2 = pCollision_list[iVar8].r1.v[1] - (pContact_pos[1] - pOwner->cmpos.v[1]);
            fVar3 = pCollision_list[iVar8].r1.v[2] - (pContact_pos[2] - pOwner->cmpos.v[2]);
            fVar2 = fVar3 * fVar3 + fVar2 * fVar2 + fVar4 * fVar4;
            if (fVar2 < gDouble_00589988) {
                fVar3 = pCollision_list[iVar8].normal.v[0] * *pNormal + pNormal[1] * pCollision_list[iVar8].normal.v[1] + pCollision_list[iVar8].normal.v[2] * pNormal[2];
                if (gDouble_00589970 < fVar3 && fVar2 < gDouble_00589990) {
                    return pCollision_count;
                }
                if (fVar3 < gDouble_00589998) {
                    return pCollision_count;
                }
            }
            iVar8 = iVar8 + 1;
        } while (iVar8 < pCollision_count);
    }
    iVar8 = pCollision_count;
    if (pCollision_count < 4) {
        iVar8 = pCollision_count + 1;
        pCollision_list[pCollision_count].impulse = 2.0f;
    }
    iVar9 = 0;
    if (0 < iVar8) {
        while (pCollision_list[iVar9].impulse <= pT) {
            iVar9 = iVar9 + 1;
            if (iVar8 <= iVar9) {
                return iVar8;
            }
        }
        iVar6 = 3;
        if (iVar8 < 4) {
            iVar6 = iVar8;
        }
        for (int j = iVar6; j > iVar9; j--) {
            pCollision_list[j] = pCollision_list[j - 1];
        }
        pCollision_list[iVar9].impulse = pT;
        pCollision_list[iVar9].object1 = pOwner;
        pCollision_list[iVar9].object2 = NULL;
        pCollision_list[iVar9].field_0xc = pCollision_data;
        pCollision_list[iVar9].normal.v[0] = *pNormal;
        pCollision_list[iVar9].normal.v[1] = pNormal[1];
        pCollision_list[iVar9].normal.v[2] = pNormal[2];
        pCollision_list[iVar9].r1.v[0] = *pContact_pos - pOwner->cmpos.v[0];
        pCollision_list[iVar9].r1.v[1] = pContact_pos[1] - pOwner->cmpos.v[1];
        pCollision_list[iVar9].r1.v[2] = pContact_pos[2] - pOwner->cmpos.v[2];
        if (pOptional_normal != NULL) {
            pCollision_list[iVar9].r2.v[0] = *pOptional_normal;
            pCollision_list[iVar9].r2.v[1] = pOptional_normal[1];
            pCollision_list[iVar9].r2.v[2] = pOptional_normal[2];
        }
        pCollision_list[iVar9].type = pType;
    }
    return iVar8;
}
#endif
#pragma auto_inline(on)

#pragma auto_inline(off)
#ifdef C2_USE_ASM
#include "asm/game/raycast/00423320_FUN_00423320.c"
#else
// FUNCTION: CARMA2_C 0x00423320
int C2_HOOK_FASTCALL FUN_00423320(tPhysics_object* pCar, tPhysics_shape* pPart, br_matrix34* pPart_matrix) {
    int face_count;
    br_vector3 center_offset;
    float axis_extent[9];
    float plane_min;
    float plane_max;
    float plane_offset;
    float axis_projection;
    float vertex_projection;
    float* transformed_bounds_values;
    float* original_bounds_values;
    float* orientation;
    br_bounds* pTransformed_bounds;
    br_bounds* pOriginal_bounds;
    br_matrix34* actor_matrix;
    br_material* material;
    char* material_identifier;
    tFace_ref* face;
    int face_start;
    int face_end;
    int face_index;
    int axis;

    /* Field offsets, not the 32-bit constants (box faces at 0x174, actor
     * matrix at 0x2c, material name at +4). Those shift once pointers are
     * 8 bytes and the 64-bit build walks off gFace_list__car. */
    pOriginal_bounds = &pPart->common.bb;
    pTransformed_bounds = &pPart->common.field_0x1c;
    transformed_bounds_values = (float*)pTransformed_bounds;
    original_bounds_values = (float*)pOriginal_bounds;
    face_count = 0;
    GetNewBoundingBox(pTransformed_bounds, pOriginal_bounds, pPart_matrix);
    for (axis = 0; axis < 3; axis++) {
        if (original_bounds_values[axis] < transformed_bounds_values[axis]) {
            transformed_bounds_values[axis] = original_bounds_values[axis];
        }
        if (transformed_bounds_values[axis + 3] < original_bounds_values[axis + 3]) {
            transformed_bounds_values[axis + 3] = original_bounds_values[axis + 3];
        }
    }
    actor_matrix = &pCar->actor->t.t.mat;
    BrMatrix34ApplyV(&center_offset, &pTransformed_bounds->min, actor_matrix);
    orientation = (float*)actor_matrix;
    for (axis = 0; axis < 3; axis++) {
        plane_offset = pTransformed_bounds->max.v[axis] - pTransformed_bounds->min.v[axis];
        axis_extent[axis * 3] = orientation[axis * 3] * plane_offset;
        axis_extent[axis * 3 + 1] = orientation[axis * 3 + 1] * plane_offset;
        axis_extent[axis * 3 + 2] = orientation[axis * 3 + 2] * plane_offset;
    }
    face_start = pCar->box_face_start;
    face_end = pCar->box_face_end;
    if (face_end > face_start) {
        face = &gFace_list__car[face_start];
        for (face_index = 0; face_index < face_end - face_start; face_index++, face++) {
            plane_min = ((center_offset.v[1] + actor_matrix->m[3][1]) - face->v[0].v[1]) * face->normal.v[1]
                + face->normal.v[2] * ((center_offset.v[2] + actor_matrix->m[3][2]) - face->v[0].v[2])
                + face->normal.v[0] * ((center_offset.v[0] + actor_matrix->m[3][0]) - face->v[0].v[0]);
            plane_max = plane_min;
            for (axis = 0; axis < 3; axis++) {
                plane_offset = axis_extent[axis * 3 + 2] * face->normal.v[2]
                    + face->normal.v[1] * axis_extent[axis * 3 + 1]
                    + face->normal.v[0] * axis_extent[axis * 3];
                if (gFLOAT_00589978 <= plane_offset) {
                    plane_max += plane_offset;
                } else {
                    plane_min += plane_offset;
                }
            }
            material = face->material;
            material_identifier = material->identifier;
            if ((gFLOAT_005899a0 < plane_max && gFLOAT_005899a0 < plane_min)
                || (plane_max < gFLOAT_005899a4 && plane_min < gFLOAT_005899a4)
                || *material_identifier == '!') {
                face->flags |= 0x80;
                continue;
            }
            if (*material_identifier == '>') {
                face->flags |= 0x80;
                continue;
            }
            for (axis = 0; axis < 3; axis++) {
                float* axis_orientation;
                axis_orientation = orientation + axis * 3;
                axis_projection = actor_matrix->m[3][2] * axis_orientation[2]
                    + actor_matrix->m[3][0] * axis_orientation[0]
                    + actor_matrix->m[3][1] * axis_orientation[1];
                vertex_projection = face->v[0].v[2] * axis_orientation[2]
                    + face->v[0].v[0] * axis_orientation[0]
                    + face->v[0].v[1] * axis_orientation[1];
                plane_min = (pTransformed_bounds->min.v[axis] - gFLOAT_005899a0) + axis_projection;
                if (plane_min <= vertex_projection) {
                    plane_max = (pTransformed_bounds->max.v[axis] + axis_projection) - gFLOAT_005899a4;
                    if (plane_max < vertex_projection
                        && plane_max < face->v[1].v[2] * axis_orientation[2]
                            + face->v[1].v[0] * axis_orientation[0]
                            + face->v[1].v[1] * axis_orientation[1]
                        && plane_max < face->v[2].v[2] * axis_orientation[2]
                            + face->v[2].v[0] * axis_orientation[0]
                            + face->v[2].v[1] * axis_orientation[1]) {
                        face->flags |= 0x80;
                    }
                } else if (face->v[1].v[2] * axis_orientation[2]
                        + face->v[1].v[0] * axis_orientation[0]
                        + face->v[1].v[1] * axis_orientation[1] < plane_min
                    && face->v[2].v[2] * axis_orientation[2]
                        + face->v[2].v[0] * axis_orientation[0]
                        + face->v[2].v[1] * axis_orientation[1] < plane_min) {
                    face->flags |= 0x80;
                }
            }
            face->flags &= ~0x80;
            face_count++;
        }
    }
    return face_count;
}
#endif
#pragma auto_inline(on)

#pragma auto_inline(off)
#ifdef C2_USE_ASM
#include "asm/game/raycast/004236a0_FUN_004236a0.c"
#else
// FUNCTION: CARMA2_C 0x004236a0
int C2_HOOK_FASTCALL FUN_004236a0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch, int* pHas_collision) {
    br_vector3 object_center;
    tFace_ref* faces;
    int face_count;
    int edge_index;

    (void)pMax_collisions;
    (void)pScratch;
    if (pShape->common.type == kCollisionShapeType_Sphere) {
        return pCollision_count;
    }

    faces = &gFace_list__car[pObject->box_face_start];
    face_count = pObject->box_face_end - pObject->box_face_start;
    BrMatrix34ApplyP(&object_center, &pObject->cmpos, &pObject->transform_matrix);
    for (edge_index = 0; edge_index < pShape_data->edge_count; edge_index++) {
        tPolyhedron_edge_indexes* edge;
        br_vector3* edge_start;
        br_vector3* edge_end;
        br_vector3 forward;
        br_vector3 reverse;
        br_vector3 forward_normal;
        br_vector3 reverse_normal;
        br_vector3 forward_hit;
        br_vector3 reverse_hit;
        br_vector3* hit;
        br_vector3* normal;
        br_vector3 relative_hit;
        br_vector3 object_local_hit;
        br_vector3 world_hit;
        br_vector3 world_normal;
        br_scalar forward_t;
        br_scalar reverse_t;
        br_scalar center_distance;
        br_scalar forward_dot;
        br_scalar reverse_dot;
        br_scalar dx;
        br_scalar dy;
        br_scalar dz;
        br_scalar length;
        tFace_ref* forward_face;
        tFace_ref* reverse_face;
        tFace_ref* hit_face;

        edge = &pShape_data->edges[edge_index];
        edge_start = &pShape_data->points[edge->index1];
        edge_end = &pShape_data->points[edge->index2];
        forward.v[0] = edge_end->v[0] - edge_start->v[0];
        forward.v[1] = edge_end->v[1] - edge_start->v[1];
        forward.v[2] = edge_end->v[2] - edge_start->v[2];
        forward_face = RayCastThruFaceList(edge_start, &forward, &forward_normal, &forward_t, &forward_hit, faces, face_count);
        reverse.v[0] = edge_start->v[0] - edge_end->v[0];
        reverse.v[1] = edge_start->v[1] - edge_end->v[1];
        reverse.v[2] = edge_start->v[2] - edge_end->v[2];
        if (forward_face == NULL) {
            reverse_face = RayCastThruFaceList(edge_end, &reverse, &forward_normal, &forward_t, &forward_hit, faces, face_count);
            if (reverse_face == NULL) {
                continue;
            }
            hit = &forward_hit;
            normal = &forward_normal;
            hit_face = reverse_face;
            dx = object_center.v[0] - hit->v[0];
            dy = object_center.v[1] - hit->v[1];
            dz = object_center.v[2] - hit->v[2];
            length = (br_scalar)sqrt(dx * dx + dy * dy + dz * dz);
            if (gFLOAT_005899a8 < length) {
                length = (br_scalar)(gDouble_005899b0 / length);
                dx *= length;
                dy *= length;
                dz *= length;
            } else {
                dx = gFLOAT_0058996c;
                dy = gFLOAT_00589978;
                dz = gFLOAT_00589978;
            }
            if (gFLOAT_005899b8 <= dz * normal->v[2] + dy * normal->v[1] + dx * normal->v[0]) {
                pShape_data->point_flags[edge->index1] = 1;
            } else {
                continue;
            }
        } else {
            dx = object_center.v[0] - forward_hit.v[0];
            dy = object_center.v[1] - forward_hit.v[1];
            dz = object_center.v[2] - forward_hit.v[2];
            length = (br_scalar)sqrt(dx * dx + dy * dy + dz * dz);
            if (gFLOAT_005899a8 < length) {
                length = (br_scalar)(gDouble_005899b0 / length);
                dx *= length;
                dy *= length;
                dz *= length;
            } else {
                dx = gFLOAT_0058996c;
                dy = gFLOAT_00589978;
                dz = gFLOAT_00589978;
            }
            forward_dot = dz * forward_normal.v[2] + dy * forward_normal.v[1] + dx * forward_normal.v[0];
            reverse_face = RayCastThruFaceList(edge_end, &reverse, &reverse_normal, &reverse_t, &reverse_hit, faces, face_count);
            if (reverse_face == NULL) {
                if (gFLOAT_005899b8 < forward_dot) {
                    pShape_data->point_flags[edge->index2] = 1;
                    hit = &forward_hit;
                    normal = &forward_normal;
                    hit_face = forward_face;
                } else {
                    continue;
                }
            } else {
                dx = object_center.v[0] - reverse_hit.v[0];
                dy = object_center.v[1] - reverse_hit.v[1];
                dz = object_center.v[2] - reverse_hit.v[2];
                length = (br_scalar)sqrt(dx * dx + dy * dy + dz * dz);
                if (gFLOAT_005899a8 < length) {
                    length = (br_scalar)(gDouble_005899b0 / length);
                    dx *= length;
                    dy *= length;
                    dz *= length;
                } else {
                    dx = gFLOAT_0058996c;
                    dy = gFLOAT_00589978;
                    dz = gFLOAT_00589978;
                }
                reverse_dot = dz * reverse_normal.v[2] + dy * reverse_normal.v[1] + dx * reverse_normal.v[0];
                if (gFLOAT_005899bc <= forward_dot || gFLOAT_005899bc <= reverse_dot) {
                    if (reverse_dot <= forward_dot) {
                        pShape_data->point_flags[edge->index2] = 1;
                        hit = &forward_hit;
                        normal = &forward_normal;
                        hit_face = forward_face;
                    } else {
                        pShape_data->point_flags[edge->index1] = 1;
                        hit = &reverse_hit;
                        normal = &reverse_normal;
                        /* The original keeps the forward cast's face here: only the first cast's
                         * result is stored to its face slot ([esp+0x3c]); the reverse one is not. */
                        hit_face = forward_face;
                    }
                } else {
                    continue;
                }
            }
        }

        relative_hit.v[0] = hit->v[0] - pObject->transform_matrix.m[3][0];
        relative_hit.v[1] = hit->v[1] - pObject->transform_matrix.m[3][1];
        relative_hit.v[2] = hit->v[2] - pObject->transform_matrix.m[3][2];
        BrMatrix34TApplyV(&object_local_hit, &relative_hit, &pObject->transform_matrix);
        BrMatrix34ApplyP(&world_hit, &object_local_hit, &pObject->actor->t.t.mat);
        center_distance = (hit->v[0] - world_hit.v[0]) * normal->v[0]
            + (hit->v[1] - world_hit.v[1]) * normal->v[1]
            + (hit->v[2] - world_hit.v[2]) * normal->v[2];
        if (gFLOAT_00589978 < center_distance) {
            /* Into the body frame of the object's physics transform (esi = &transform_matrix in the
             * asm), not of its actor: the two differ while the object moves within a step. */
            BrMatrix34TApplyV(&world_normal, normal, &pObject->transform_matrix);
            pCollision_count = FUN_00422fe0((tCollision_contact*)pCollision_slot, (float*)&object_local_hit, gFLOAT_00589978,
                    (float*)&world_normal, *(undefined4*)&center_distance, pCollision_count, pObject, 1, hit_face, NULL);
        }
        *pHas_collision = 1;
    }
    return pCollision_count;
}
#endif
#pragma auto_inline(on)

// FUNCTION: CARMA2_HW 0x00423c00
int C2_HOOK_FASTCALL FUN_00423c00(tPhysics_object* pOwner, br_scalar* pSphere, void* pCollision_list, int pCollision_count, int pUnused5, br_vector3* pEdge_start, br_vector3* pEdge_end, void* pUnused8) {
    int i;
    tFace_ref* pFace;

    i = pOwner->box_face_start;
    pFace = &gFace_list__car[i];
    if (i < pOwner->box_face_end) {
        do {
            if ((pFace->flags & 0x80) == 0) {
                if ((pFace->flags & 1) == 0) {
                    pCollision_count = FUN_00423ce0(&pFace->v[0], &pFace->v[1], pOwner, pSphere,
                            pCollision_list, pCollision_count, pEdge_start, pEdge_end, pFace);
                }
                if ((pFace->flags & 2) == 0) {
                    pCollision_count = FUN_00423ce0(&pFace->v[1], &pFace->v[2], pOwner, pSphere,
                            pCollision_list, pCollision_count, pEdge_start, pEdge_end, pFace);
                }
                if ((pFace->flags & 4) == 0) {
                    pCollision_count = FUN_00423ce0(&pFace->v[2], &pFace->v[0], pOwner, pSphere,
                            pCollision_list, pCollision_count, pEdge_start, pEdge_end, pFace);
                }
            }
            i++;
            pFace++;
        } while (i < pOwner->box_face_end);
    }
    return pCollision_count;
}

#pragma auto_inline(off)
#ifdef C2_USE_ASM
#include "asm/game/raycast/00423ce0_FUN_00423ce0.c"
#else
// FUNCTION: CARMA2_C 0x00423ce0
int C2_HOOK_FASTCALL FUN_00423ce0(br_vector3* pStart, br_vector3* pEnd, tPhysics_object* pOwner, br_scalar* pSphere, void* pCollision_list, int pCollision_count, br_vector3* pEdge_start, br_vector3* pEdge_end, void* pCollision_data) {
    float fVar1;
    float fVar2;
    float fVar3;
    float* pfVar4;
    int uVar5;
    float scratch[18];

    pfVar4 = (float*)pSphere;
    FUN_0045d920((br_scalar*)pStart, (br_scalar*)pEnd, (br_scalar*)pEdge_start, (br_scalar*)pEdge_end,
            pSphere, &scratch[15], &scratch[9], (br_scalar*)&pSphere, 0, 0);
    if (*(br_scalar*)&pSphere <= gFLOAT_0058996c) {
        BrMatrix34TApplyV((br_vector3*)&scratch[0], (br_vector3*)&scratch[9], &pOwner->transform_matrix);
        BrMatrix34TApplyV((br_vector3*)&scratch[3], (br_vector3*)&scratch[9], &pOwner->actor->t.t.mat);
        fVar1 = gFLOAT_0058996c - *(br_scalar*)&pSphere;
        scratch[3] = *(br_scalar*)&pSphere * scratch[3];
        scratch[4] = *(br_scalar*)&pSphere * scratch[4];
        scratch[5] = *(br_scalar*)&pSphere * scratch[5];
        fVar3 = scratch[0] * fVar1 + scratch[3];
        fVar2 = scratch[1] * fVar1 + scratch[4];
        scratch[14] = scratch[2] * fVar1 + scratch[5];
        fVar1 = sqrtf(scratch[14] * scratch[14] + fVar2 * fVar2 + fVar3 * fVar3);
        if (fVar1 <= gFLOAT_005899a8) {
            scratch[14] = 0.0f;
            fVar2 = gFLOAT_00589978;
            fVar1 = gFLOAT_0058996c;
        } else {
            fVar1 = (float)(gDouble_005899b0 / fVar1);
            scratch[14] *= fVar1;
            fVar2 *= fVar1;
            fVar1 *= fVar3;
        }
        scratch[6] = pfVar4[1] + pfVar4[0] * fVar1;
        scratch[7] = pfVar4[2] + pfVar4[0] * fVar2;
        scratch[8] = pfVar4[3] + pfVar4[0] * scratch[14];
        scratch[0] = -scratch[0];
        scratch[1] = -scratch[1];
        scratch[2] = -scratch[2];
        uVar5 = FUN_00422fe0((tCollision_contact*)pCollision_list, &scratch[6], *(br_scalar*)&pSphere, &scratch[0], 0, pCollision_count, pOwner, 4, pCollision_data, NULL);
        return uVar5;
    }
    return pCollision_count;
}
#endif
#pragma auto_inline(on)

#pragma auto_inline(off)
#ifdef C2_USE_ASM
#include "asm/game/raycast/00423ed0_FUN_00423ed0.c"
#else
// FUNCTION: CARMA2_C 0x00423ed0
int C2_HOOK_FASTCALL FUN_00423ed0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch) {
    int point_index;
    register br_matrix34* object_matrix;

    (void)pShape;
    (void)pScratch;

    if (pMax_collisions < 4) {
        return 0;
    }
    object_matrix = &pObject->transform_matrix;
    gINT_00679434 = 0;
    for (point_index = 0; point_index < pShape_data->point_count; point_index++) {
        if (pShape_data->point_flags[point_index] == 0) {
            br_vector3 direction;
            br_vector3 hit_normal;
            br_vector3 hit_position;
            br_vector3 world_normal;
            float normal_and_direction[3];
            br_scalar best_t;
            br_scalar length;
            br_scalar normal_dot;
            br_vector3* point;
            tFace_ref* face;

            point = &pShape_data->points[point_index];
            direction.v[0] = pShape_data->points[64 + point_index].v[0] - point->v[0];
            direction.v[1] = pShape_data->points[64 + point_index].v[1] - point->v[1];
            direction.v[2] = pShape_data->points[64 + point_index].v[2] - point->v[2];
            length = sqrtf(direction.v[0] * direction.v[0] + direction.v[1] * direction.v[1] + direction.v[2] * direction.v[2]);
            if (length <= gFLOAT_005899a8) {
                normal_and_direction[0] = gFLOAT_005899c0;
                normal_and_direction[1] = 0.0f;
                normal_and_direction[2] = 0.0f;
            } else {
                br_scalar inverse_length;

                inverse_length = (br_scalar)(gDouble_005899b0 / length);
                normal_and_direction[0] = inverse_length * direction.v[0] * gFLOAT_005899c0;
                normal_and_direction[1] = inverse_length * direction.v[1] * gFLOAT_005899c0;
                normal_and_direction[2] = inverse_length * direction.v[2] * gFLOAT_005899c0;
            }
            direction.v[0] += normal_and_direction[0];
            direction.v[1] += normal_and_direction[1];
            direction.v[2] += normal_and_direction[2];

            face = RayCastThruFaceList(point, &direction, &hit_normal, &best_t, &hit_position,
                    &gFace_list__car[pObject->box_face_start], pObject->box_face_end - pObject->box_face_start);
            if (face != NULL) {
                br_scalar t;
                br_vector3 relative_position;

                BrMatrix34TApplyV(&world_normal, &hit_normal, object_matrix);
                normal_dot = world_normal.v[0] * direction.v[0] + world_normal.v[1] * direction.v[1] + world_normal.v[2] * direction.v[2];
                t = best_t;
                relative_position.v[0] = point->v[0] - object_matrix->m[3][0];
                relative_position.v[1] = point->v[1] - object_matrix->m[3][1];
                relative_position.v[2] = point->v[2] - object_matrix->m[3][2];
                BrMatrix34TApplyV(&hit_position, &relative_position, object_matrix);
                pCollision_count = FUN_00422fe0((tCollision_contact*)pCollision_slot, (float*)&hit_position, t,
                        (float*)&world_normal, *(undefined4*)&normal_dot, pCollision_count, pObject, 1, face, NULL);
            }
        }
    }
    if (pCollision_count > 3) {
        pCollision_count = 4;
    }
    return pCollision_count;
}
#endif
#pragma auto_inline(on)

// FUNCTION: CARMA2_HW 0x00424140
/* Test every unmasked edge of the track faces gathered for pObject (box_face_start..end) against
 * pBounds_shape, appending contacts to pCollision_list from index pCollision_count. Returns the new
 * contact count. pMax_collisions (remaining slots) and pScratch (the caller's br_vector3[8]) are
 * passed by the original but not read; pScratch was typed undefined4, which cut the pointer on 64-bit. */
int C2_HOOK_FASTCALL FUN_00424140(tPhysics_object* pObject, tPhysics_shape* pBounds_shape, tCollision_contact* pCollision_list, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pPolyhedron_data, void* pScratch) {
    br_vector3 actor_translation;
    int face_index;
    tFace_ref* face;

    (void)pMax_collisions;
    (void)pScratch;
    gCollision_face_mask__raycast = 0;
    BrMatrix34TApplyV(&actor_translation, (const br_vector3*)&pObject->actor->t.t.mat.m[3], &pObject->actor->t.t.mat);
    pBounds_shape->common.field_0x1c.min.v[0] += actor_translation.v[0];
    pBounds_shape->common.field_0x1c.min.v[1] += actor_translation.v[1];
    pBounds_shape->common.field_0x1c.min.v[2] += actor_translation.v[2];
    pBounds_shape->common.field_0x1c.max.v[0] += actor_translation.v[0];
    pBounds_shape->common.field_0x1c.max.v[1] += actor_translation.v[1];
    pBounds_shape->common.field_0x1c.max.v[2] += actor_translation.v[2];

    face_index = (int)pObject->box_face_start;
    face = &gFace_list__car[face_index];
    if (face_index < pObject->box_face_end) {
        do {
            if ((face->flags & 0x80) == 0) {
                if ((face->flags & 1) == 0) {
                    pCollision_count = FUN_00424270((float*)&face->v[0], (float*)&face->v[1], pObject, pBounds_shape,
                            pCollision_list, pCollision_count, face, pPolyhedron_data);
                }
                if ((face->flags & 2) == 0) {
                    pCollision_count = FUN_00424270((float*)&face->v[1], (float*)&face->v[2], pObject, pBounds_shape,
                            pCollision_list, pCollision_count, face, pPolyhedron_data);
                }
                if ((face->flags & 4) == 0) {
                    pCollision_count = FUN_00424270((float*)&face->v[2], (float*)&face->v[0], pObject, pBounds_shape,
                            pCollision_list, pCollision_count, face, pPolyhedron_data);
                }
            }
            face_index++;
            face++;
        } while (face_index < pObject->box_face_end);
    }
    return pCollision_count;
}

#pragma auto_inline(off)
#ifdef C2_USE_ASM
#include "asm/game/raycast/00424270_FUN_00424270.c"
#else
// FUNCTION: CARMA2_C 0x00424270
int C2_HOOK_FASTCALL FUN_00424270(float* pStart, float* pEnd, tPhysics_object* pObject, tPhysics_shape* pBounds_shape, tCollision_contact* pCollision_list, int pCollision_count, tFace_ref* pFace, tCollision_shape_test_data* pShape_data) {
    tCollision_contact local_contacts[2];
    /* One slot in the original: the per-axis upper bound in the reject loop, then the
     * single br_scalar ShapeRayCastWithSphere writes through pT. */
    float bound_or_t;
    float local_16c;
    tU32 local_168;
    tU32 local_164;
    /* ShapeRayCast's factor output in the final check is never read. The first port pointed it
     * at the tU32 flag local_168, punning an integer slot as a float. */
    float unused_face_t;
    /* each triple was 3 separate floats whose address was passed as float[3]: their
     * stack order is not guaranteed, so the callee read unrelated values. */
    float v160[3];
    float v154[3];
    float v148[3];
    float v13c[3];
    float v12c[3];
    float v114[3];
    float local_120[3];
    float local_108[3];
    float local_fc[3];
    float local_f0[3];
    float local_e4[3];
    float local_d8[3];
    float local_c[3];
    float fVar1;
    float fVar2;
    tU32 uVar3;
    int uVar4;
    tU32 uVar6;
    int iVar7;
    tU32 uVar8;
    int edge_idx;

    local_168 = 1;
    local_164 = 1;
    for (iVar7 = 0; iVar7 < 3; iVar7++) {
        fVar1 = pStart[1] * pObject->actor->t.t.mat.m[iVar7][1] + pStart[2] * pObject->actor->t.t.mat.m[iVar7][2] + pObject->actor->t.t.mat.m[iVar7][0] * *pStart;
        fVar2 = pBounds_shape->common.field_0x1c.min.v[iVar7] - gDouble_005899c8;
        local_16c = pEnd[1] * pObject->actor->t.t.mat.m[iVar7][1] + pEnd[2] * pObject->actor->t.t.mat.m[iVar7][2] + pObject->actor->t.t.mat.m[iVar7][0] * *pEnd;
        if (fVar1 < fVar2 && local_16c < fVar2) {
            return pCollision_count;
        }
        bound_or_t = pBounds_shape->common.field_0x1c.max.v[iVar7] - gDouble_005899d0;
        local_168 = local_168 | (tU32)(fVar1 < fVar2) | (tU32)(fVar1 < bound_or_t);
        local_164 = local_164 | (tU32)(local_16c < fVar2) | (tU32)(local_16c < bound_or_t);
        if (bound_or_t < fVar1 && bound_or_t < local_16c) {
            return pCollision_count;
        }
    }
    if (pObject->field_0xed == 0) {
        if (local_168 != 0) {
            v148[0] = *pStart - pObject->transform_matrix.m[3][0];
            v148[1] = pStart[1] - pObject->transform_matrix.m[3][1];
            v148[2] = pStart[2] - pObject->transform_matrix.m[3][2];
            BrMatrix34TApplyV((br_vector3*)local_fc, (br_vector3*)&v148[0], &pObject->transform_matrix);
            v160[0] = *pStart - pObject->actor->t.t.mat.m[3][0];
            v160[1] = pStart[1] - pObject->actor->t.t.mat.m[3][1];
            v160[2] = pStart[2] - pObject->actor->t.t.mat.m[3][2];
            BrMatrix34TApplyV((br_vector3*)local_f0, (br_vector3*)&v160[0], &pObject->actor->t.t.mat);
            iVar7 = ShapeRayCastWithSphere((br_vector3*)local_fc, (br_vector3*)local_f0, pBounds_shape, (br_vector3*)local_120, (br_vector3*)local_108, &bound_or_t);
            if (0 < iVar7) {
                if (0x40 < iVar7) {
                    bound_or_t = 1.1f;
                }
                pCollision_count = FUN_00422fe0(pCollision_list, local_120, bound_or_t, local_108, 0, pCollision_count, pObject, 2, pFace, NULL);
            }
        }
        if (local_164 != 0) {
            v160[0] = *pEnd - pObject->transform_matrix.m[3][0];
            v160[1] = pEnd[1] - pObject->transform_matrix.m[3][1];
            v160[2] = pEnd[2] - pObject->transform_matrix.m[3][2];
            BrMatrix34TApplyV((br_vector3*)local_108, (br_vector3*)&v160[0], &pObject->transform_matrix);
            v148[0] = *pEnd - pObject->actor->t.t.mat.m[3][0];
            v148[1] = pEnd[1] - pObject->actor->t.t.mat.m[3][1];
            v148[2] = pEnd[2] - pObject->actor->t.t.mat.m[3][2];
            BrMatrix34TApplyV((br_vector3*)local_120, (br_vector3*)&v148[0], &pObject->actor->t.t.mat);
            iVar7 = ShapeRayCastWithSphere((br_vector3*)local_108, (br_vector3*)local_120, pBounds_shape, (br_vector3*)local_f0, (br_vector3*)local_fc, &bound_or_t);
            if (0 < iVar7) {
                if (0x40 < iVar7) {
                    bound_or_t = 1.1f;
                }
                pCollision_count = FUN_00422fe0(pCollision_list, local_f0, bound_or_t, local_fc, 0, pCollision_count, pObject, 2, pFace, NULL);
            }
        }
    }
    v114[0] = pEnd[0] - *pStart;
    v114[1] = pEnd[1] - pStart[1];
    v114[2] = pEnd[2] - pStart[2];
    uVar8 = 0;
    local_contacts[0].field_0xc = pFace;
    local_contacts[1].field_0xc = pFace;
    local_contacts[0].impulse = gFLOAT_00589968;
    edge_idx = -1;
    local_contacts[1].impulse = gFLOAT_00589968;
    for (iVar7 = 0; iVar7 < (int)(tU32)pShape_data->edge_count; iVar7++) {
        uVar3 = pShape_data->edges[iVar7].index1;
        uVar6 = pShape_data->edges[iVar7].index2;
        v12c[0] = pShape_data->points[uVar3 + 64].v[0] - pShape_data->points[uVar3].v[0];
        v12c[1] = pShape_data->points[uVar3 + 64].v[1] - pShape_data->points[uVar3].v[1];
        v12c[2] = pShape_data->points[uVar3 + 64].v[2] - pShape_data->points[uVar3].v[2];
        v13c[0] = pShape_data->points[uVar6].v[0] - pShape_data->points[uVar3].v[0];
        v13c[1] = pShape_data->points[uVar6].v[1] - pShape_data->points[uVar3].v[1];
        v13c[2] = pShape_data->points[uVar6].v[2] - pShape_data->points[uVar3].v[2];
        v154[0] = (pShape_data->points[uVar6 + 64].v[0] - pShape_data->points[uVar3 + 64].v[0]) - v13c[0];
        v154[1] = (pShape_data->points[uVar6 + 64].v[1] - pShape_data->points[uVar3 + 64].v[1]) - v13c[1];
        v154[2] = (pShape_data->points[uVar6 + 64].v[2] - pShape_data->points[uVar3 + 64].v[2]) - v13c[2];
        if (FUN_00424990(pStart, &v114[0], pShape_data->points[uVar3].v, &v13c[0], &v12c[0], &v154[0], &local_contacts[uVar8], pCollision_count, pObject, NULL) != 0) {
            edge_idx = iVar7;
            if (local_contacts[uVar8].impulse < local_contacts[uVar8 == 0].impulse) {
                uVar8 = (tU32)(uVar8 == 0);
            }
        }
    }
    if (gFLOAT_00589968 <= local_contacts[0].impulse) {
        return pCollision_count;
    }
    if (pFace->normal.v[0] * local_contacts[0].field_0x38.v[0] + pFace->normal.v[1] * local_contacts[0].field_0x38.v[1] + pFace->normal.v[2] * local_contacts[0].field_0x38.v[2] < gFLOAT_00589978) {
        v160[0] = *pStart - pObject->transform_matrix.m[3][0];
        v160[1] = pStart[1] - pObject->transform_matrix.m[3][1];
        v160[2] = pStart[2] - pObject->transform_matrix.m[3][2];
        BrMatrix34TApplyV((br_vector3*)local_d8, (br_vector3*)&v160[0], &pObject->transform_matrix);
        v160[0] = *pEnd - pObject->transform_matrix.m[3][0];
        v160[1] = pEnd[1] - pObject->transform_matrix.m[3][1];
        v160[2] = pEnd[2] - pObject->transform_matrix.m[3][2];
        BrMatrix34TApplyV((br_vector3*)local_e4, (br_vector3*)&v160[0], &pObject->transform_matrix);
        if (ShapeRayCast((br_vector3*)local_d8, (br_vector3*)local_e4, pBounds_shape, (br_vector3*)local_c, &unused_face_t, NULL) != 0) {
            return pCollision_count;
        }
    }
    gCollision_face_mask__raycast = gCollision_face_mask__raycast | 1 << (edge_idx & 0x1f);
    uVar4 = FUN_00422fe0(pCollision_list, local_contacts[0].r1.v, local_contacts[0].impulse, local_contacts[0].normal.v, 0, pCollision_count, pObject, 0, pFace, local_contacts[0].r2.v);
    if (local_contacts[1].impulse < gFLOAT_00589968) {
        uVar4 = FUN_00422fe0(pCollision_list, local_contacts[1].r1.v, local_contacts[1].impulse, local_contacts[1].normal.v, 0, uVar4, pObject, 0, pFace, local_contacts[1].r2.v);
    }
    return uVar4;
}
#endif
#pragma auto_inline(on)

#pragma auto_inline(off)
#ifdef C2_USE_ASM
#include "asm/game/raycast/00424990_FUN_00424990.c"
#else
// FUNCTION: CARMA2_C 0x00424990
int C2_HOOK_FASTCALL FUN_00424990(float* p1, float* p2, float* p3, float* p4, float* p5, float* p6, tCollision_contact* p7, undefined4 p8, tPhysics_object* p9, tPhysics_object* p10) {
    br_vector3 cross1;
    br_vector3 cross2;
    br_vector3 normal;
    br_vector3 temp;
    float local_18[6];
    float diff_x;
    float diff_y;
    float diff_z;
    float sep_x;
    float sep_y;
    float sep_z;
    float a;
    float b;
    float c;
    float bb;
    float cc;
    float root;
    float two_a;
    float t;
    float s;
    float u;
    float length;
    float f;
    float dot;
    float tx;
    float ty;
    float tz;
    float sx;
    float sy;
    float sz;
    float cu;
    float cw;
    int axis;

    cross1.v[0] = p2[2] * p4[1] - p4[2] * p2[1];
    cross1.v[1] = p4[2] * p2[0] - p2[2] * p4[0];
    cross1.v[2] = p2[1] * p4[0] - p4[1] * p2[0];
    cross2.v[0] = p2[2] * p6[1] - p2[1] * p6[2];
    cross2.v[1] = p6[2] * p2[0] - p2[2] * p6[0];
    cross2.v[2] = p2[1] * p6[0] - p6[1] * p2[0];
    diff_x = p3[0] - p1[0];
    diff_y = p3[1] - p1[1];
    a = cross2.v[0] * p5[0] + p5[2] * cross2.v[2] + p5[1] * cross2.v[1];
    b = (cross1.v[0] * p5[0] + p5[2] * cross1.v[2] + p5[1] * cross1.v[1]
            + cross2.v[0] * p3[0] + p3[1] * cross2.v[1] + p3[2] * cross2.v[2])
        - (cross1.v[0] * p2[0] + p2[1] * cross1.v[1] + p2[2] * cross1.v[2]
            + cross2.v[0] * p1[0] + p1[1] * cross2.v[1] + p1[2] * cross2.v[2]);
    diff_z = p3[2] - p1[2];
    c = diff_z * cross1.v[2] + diff_y * cross1.v[1] + diff_x * cross1.v[0];
    if (a < gFLOAT_00589978) {
        a = -a;
        b = -b;
        c = -c;
    }
    bb = b * b;
    cc = c * a * gFLOAT_005899dc;
    if (bb < fabsf(cc) * gFLOAT_005899e0) {
        bb = bb - cc;
        if (bb < gFLOAT_00589978) {
            goto fallback;
        }
        root = sqrtf(bb);
        two_a = a + a;
        t = (-b - root) / two_a;
        if (gFLOAT_0058996c < t) {
            goto fallback;
        }
        if (gFLOAT_00589978 <= t) {
            normal.v[0] = t * cross2.v[0] + cross1.v[0];
            normal.v[1] = t * cross2.v[1] + cross1.v[1];
            normal.v[2] = t * cross2.v[2] + cross1.v[2];
            if (normal.v[2] * normal.v[2] + normal.v[1] * normal.v[1] + normal.v[0] * normal.v[0] < gDouble_005899e8) {
                goto fallback;
            }
        }
        if (t < gFLOAT_00589978) {
            t = (root - b) / two_a;
            goto check_t;
        }
    } else {
        if (fabsf(b) <= gDouble_005899e8) {
            goto fallback;
        }
        t = -(c / b) - ((c * c * a) / (bb * b)) * gFLOAT_005899f0;
        if (t < gFLOAT_00589978 || gFLOAT_0058996c < t || gSensible_place_collect_active != 0) {
            t = -(b / a) - t;
        }
check_t:
        if (t < gFLOAT_00589978 || gFLOAT_0058996c < t) {
            goto fallback;
        }
        normal.v[0] = t * cross2.v[0] + cross1.v[0];
        normal.v[1] = t * cross2.v[1] + cross1.v[1];
        normal.v[2] = t * cross2.v[2] + cross1.v[2];
        if (normal.v[2] * normal.v[2] + normal.v[1] * normal.v[1] + normal.v[0] * normal.v[0] < gDouble_005899e8) {
            goto fallback;
        }
    }
    if (p7->impulse <= t) {
        return 0;
    }
    length = sqrtf(normal.v[0] * normal.v[0] + normal.v[1] * normal.v[1] + normal.v[2] * normal.v[2]);
    if (length > gFLOAT_005899a8) {
        length = (float)gDouble_005899b0 / length;
        normal.v[0] = length * normal.v[0];
        normal.v[1] = length * normal.v[1];
        normal.v[2] = length * normal.v[2];
    } else {
        normal.v[0] = 1.0f;
        normal.v[1] = 0.0f;
        normal.v[2] = 0.0f;
    }
    local_18[0] = p6[0] * t + p4[0];
    local_18[1] = p6[1] * t + p4[1];
    local_18[2] = p6[2] * t + p4[2];
    local_18[3] = t * p5[0] + p3[0];
    local_18[4] = p5[1] * t + p3[1];
    local_18[5] = p5[2] * t + p3[2];
    dot = local_18[0] * p2[0] + p2[2] * local_18[2] + p2[1] * local_18[1];
    cu = -(p2[0] * p2[0] + p2[2] * p2[2] + p2[1] * p2[1]);
    tx = local_18[0] * cu + dot * p2[0];
    sep_x = p1[0] - local_18[3];
    sep_y = p1[1] - local_18[4];
    ty = local_18[1] * cu + p2[1] * dot;
    sep_z = p1[2] - local_18[5];
    tz = local_18[2] * cu + p2[2] * dot;
    s = (sep_z * tz + sep_y * ty + sep_x * tx) / (local_18[2] * tz + local_18[1] * ty + local_18[0] * tx);
    if (gFLOAT_00589978 <= s && s <= gFLOAT_0058996c) {
        axis = fabsf(p2[0]) < fabsf(p2[1]);
        if (fabsf(p2[axis]) < fabsf(p2[2])) {
            axis = 2;
        }
        u = ((local_18[axis] * s + local_18[axis + 3]) - p1[axis]) / p2[axis];
        if (gFLOAT_00589978 <= u && u <= gFLOAT_0058996c) {
            if (diff_z * cross1.v[2] + diff_y * cross1.v[1] + diff_x * cross1.v[0] < gFLOAT_00589978) {
                normal.v[0] = -normal.v[0];
                normal.v[1] = -normal.v[1];
                normal.v[2] = -normal.v[2];
            }
            if (p10 != NULL) {
                BrMatrix34ApplyV(&p7->normal, &normal, &p10->transform_matrix);
                BrMatrix34ApplyV(&temp, &normal, &p10->actor->t.t.mat);
                f = gFLOAT_0058996c - t;
                sx = temp.v[0] * f + p7->normal.v[0] * t;
                sy = temp.v[1] * f + p7->normal.v[1] * t;
                sz = temp.v[2] * f + p7->normal.v[2] * t;
                length = sqrtf(sz * sz + sy * sy + sx * sx);
                if (length > gFLOAT_005899a8) {
                    length = (float)gDouble_005899b0 / length;
                    p7->normal.v[0] = length * sx;
                    p7->normal.v[1] = length * sy;
                    p7->normal.v[2] = length * sz;
                } else {
                    p7->normal.v[0] = 1.0f;
                    p7->normal.v[1] = 0.0f;
                    p7->normal.v[2] = 0.0f;
                }
                p7->r2.v[0] = u * p2[0] + p1[0];
                p7->r2.v[1] = p2[1] * u + p1[1];
                p7->r2.v[2] = p2[2] * u + p1[2];
                temp.v[0] = s * p4[0] + p3[0];
                temp.v[1] = p4[1] * s + p3[1];
                temp.v[2] = p4[2] * s + p3[2];
                BrMatrix34ApplyP((br_vector3*)&local_18[0], &temp, &p10->transform_matrix);
                local_18[3] = local_18[0] - p9->transform_matrix.m[3][0];
                local_18[4] = local_18[1] - p9->transform_matrix.m[3][1];
                local_18[5] = local_18[2] - p9->transform_matrix.m[3][2];
                BrMatrix34TApplyV(&p7->r1, (br_vector3*)&local_18[3], &p9->transform_matrix);
                p7->impulse = t;
                return 1;
            }
            BrMatrix34TApplyV(&p7->normal, &normal, &p9->transform_matrix);
            p7->field_0x38.v[0] = normal.v[0];
            p7->field_0x38.v[1] = normal.v[1];
            p7->field_0x38.v[2] = normal.v[2];
            temp.v[0] = s * p4[0] + p3[0];
            temp.v[1] = p4[1] * s + p3[1];
            temp.v[2] = p4[2] * s + p3[2];
            local_18[3] = temp.v[0] - p9->transform_matrix.m[3][0];
            local_18[4] = temp.v[1] - p9->transform_matrix.m[3][1];
            local_18[5] = temp.v[2] - p9->transform_matrix.m[3][2];
            BrMatrix34TApplyV(&p7->r1, (br_vector3*)&local_18[3], &p9->transform_matrix);
            p7->r2.v[0] = u * p2[0];
            p7->r2.v[1] = p2[1] * u;
            p7->r2.v[2] = p2[2] * u;
            p7->r2.v[0] = p1[0] + p7->r2.v[0];
            p7->r2.v[1] = p7->r2.v[1] + p1[1];
            cw = p1[2];
            p7->impulse = t;
            p7->r2.v[2] = p7->r2.v[2] + cw;
            return 1;
        }
    }

fallback:
    return FUN_00425630(&cross1, &cross2, (const br_vector3*)p1, (const br_vector3*)p2, (const br_vector3*)p3, (const br_vector3*)p4,
        (const br_vector3*)p5, (const br_vector3*)p6, p7, p8, p9, p10);
}
#endif
#pragma auto_inline(on)

#pragma auto_inline(off)
#ifdef C2_USE_ASM
#include "asm/game/raycast/00425630_FUN_00425630.c"
#else
// FUNCTION: CARMA2_C 0x00425630
int C2_HOOK_FASTCALL FUN_00425630(const br_vector3* param_1, const br_vector3* param_2, register const br_vector3* param_3, register const br_vector3* param_4, const br_vector3* param_5, const br_vector3* param_6, const br_vector3* param_7, const br_vector3* param_8, register tCollision_contact* param_9, undefined4 param_10, const tPhysics_object* param_11, const tPhysics_object* param_12) {
    // The x87 code stores several values as float AND keeps the un-rounded value in an FPU register
    // for later use. The double locals below model those register copies (the CRT runs the FPU at 53 bit).
    float sum_dir[3];     // p1 + p2
    double sum_dir_ext[3];
    float len;
    double len_ext;
    float dir[3];         // (p5 + p7) - p3
    double dir_ext[3];
    float normal[3];      // sum_dir / len
    double normal_ext[3];
    float rel[3];         // p8 + p6
    double rel_x_ext;
    double cross[3];
    double denom;
    volatile float t;
    volatile float u; // must be rounded to float before use (the original reloads it from its stack slot)
    float qy;
    volatile float w_y;
    volatile float w_z;
    double dot;
    float point[3];
    float local_pos[3];
    float world_pos[3];
    int i;

    if (!(gDouble_005899b0 < param_9->impulse)) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        sum_dir_ext[i] = param_1->v[i] + param_2->v[i];
        sum_dir[i] = (float)sum_dir_ext[i];
    }
    len_ext = sqrt(sum_dir_ext[0] * sum_dir[0] + sum_dir_ext[1] * sum_dir[1] + sum_dir_ext[2] * sum_dir[2]);
    len = (float)len_ext;
    if (!(gDouble_005899e8 < len_ext)) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        dir_ext[i] = (param_5->v[i] + param_7->v[i]) - param_3->v[i];
        dir[i] = (float)dir_ext[i];
    }
    if (!(fabs((dir_ext[0] * sum_dir[0] + dir_ext[1] * sum_dir[1] + dir_ext[2] * sum_dir[2]) / len) < gDouble_005899f8)) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        normal_ext[i] = sum_dir[i] / len;
        normal[i] = (float)normal_ext[i];
    }
    rel_x_ext = param_8->v[0] + param_6->v[0];
    rel[0] = (float)rel_x_ext;
    rel[1] = param_8->v[1] + param_6->v[1];
    rel[2] = param_8->v[2] + param_6->v[2];
    cross[0] = param_4->v[1] * normal[2] - param_4->v[2] * normal[1];
    cross[1] = param_4->v[2] * normal[0] - normal_ext[2] * param_4->v[0];
    cross[2] = normal_ext[1] * param_4->v[0] - param_4->v[1] * normal[0];
    denom = rel_x_ext * cross[0] + rel[1] * cross[1] + rel[2] * cross[2];
    if (!(gDouble_005899e8 < fabs(denom))) {
        return 0;
    }
    t = (float)-((cross[0] * dir[0] + cross[1] * dir[1] + cross[2] * dir[2]) / denom);
    if (t < gFLOAT_00589978) {
        return 0;
    }
    if (t > gFLOAT_0058996c) {
        return 0;
    }
    w_y = (float)(t * rel[1] + dir[1]);
    w_z = (float)(t * rel[2] + dir[2]);
    u = (float)((param_4->v[1] * w_y + param_4->v[2] * w_z + (t * rel[0] + dir[0]) * param_4->v[0])
        / (param_4->v[1] * param_4->v[1] + param_4->v[2] * param_4->v[2] + param_4->v[0] * param_4->v[0]));
    if (u < gFLOAT_00589978) {
        return 0;
    }
    if (u > gFLOAT_0058996c) {
        return 0;
    }
    param_9->impulse = 1.0f;
    qy = (float)(param_5->v[1] - param_3->v[1]);
    if (param_1->v[1] * qy + param_1->v[2] * (param_5->v[2] - param_3->v[2]) + (param_5->v[0] - param_3->v[0]) * param_1->v[0] < gFLOAT_00589978) {
        normal[0] = -normal[0];
        normal[1] = -normal[1];
        normal[2] = -normal[2];
    }
    dot = dir_ext[0] * normal[0] + dir_ext[1] * normal[1] + dir_ext[2] * normal[2];
    if (dot < gFLOAT_00589978) {
        normal[0] = -normal[0];
        normal[1] = -normal[1];
        normal[2] = -normal[2];
    }
    if (param_12 != NULL) {
        point[0] = t * param_6->v[0] + param_5->v[0];
        point[1] = param_6->v[1] * t + param_5->v[1];
        point[2] = param_6->v[2] * t + param_5->v[2];
        BrMatrix34ApplyP((br_vector3*)world_pos, (br_vector3*)point, &param_12->transform_matrix);
        local_pos[0] = world_pos[0] - param_11->transform_matrix.m[3][0];
        local_pos[1] = world_pos[1] - param_11->transform_matrix.m[3][1];
        local_pos[2] = world_pos[2] - param_11->transform_matrix.m[3][2];
        BrMatrix34TApplyV(&param_9->r1, (br_vector3*)local_pos, &param_11->transform_matrix);
        BrMatrix34ApplyV(&param_9->normal, (br_vector3*)normal, &param_12->transform_matrix);
    } else {
        if (fabs(dot) < gDouble_00589a00) {
            param_9->impulse = 1.1f;
        }
        // Here the x87 code keeps the un-rounded t * p6 + p5 in a register for the subtraction.
        local_pos[0] = (t * param_6->v[0] + param_5->v[0]) - param_11->transform_matrix.m[3][0];
        local_pos[1] = (param_6->v[1] * t + param_5->v[1]) - param_11->transform_matrix.m[3][1];
        local_pos[2] = (param_6->v[2] * t + param_5->v[2]) - param_11->transform_matrix.m[3][2];
        BrMatrix34TApplyV(&param_9->r1, (br_vector3*)local_pos, &param_11->transform_matrix);
        BrMatrix34TApplyV(&param_9->normal, (br_vector3*)normal, &param_11->transform_matrix);
        param_9->field_0x38.v[0] = normal[0];
        param_9->field_0x38.v[1] = normal[1];
        param_9->field_0x38.v[2] = normal[2];
    }
    param_9->r2.v[0] = u * param_4->v[0] + param_3->v[0];
    param_9->r2.v[1] = param_4->v[1] * u + param_3->v[1];
    param_9->r2.v[2] = param_4->v[2] * u + param_3->v[2];
    return 1;
}
#endif
#pragma auto_inline(on)
