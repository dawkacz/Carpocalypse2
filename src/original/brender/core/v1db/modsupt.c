#include "modsupt.h"

#include "dbsetup.h"

#include "core/fw/resource.h"
#include "core/math/matrix34.h"

#include "c2_math.h"

// FIXME: move this definition (+BR_MAC3+BR_MAC4) to br_defs.h (and remove from matrix34.c matrix4.c ...)
#define BR_MAC2(A, B, C, D) ((A) * (B) + (C) * (D))

#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMatrix34Identity();
extern void C2_HOOK_CDECL BrMatrix34PreScale();
extern void C2_HOOK_CDECL BrMatrix34PreTranslate();
extern char IID_IDirectInputDevice2A[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gZlib_filesystem[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMatrix34ApplyP();
extern void __cdecl _ftol();
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_0066334c[];
extern char gData_00663350[];
extern char gDouble_0058b7b0[];
extern char gDouble_0058b7b8[];
extern char gDouble_0058b7d0[];
extern char gFloat_0058b7a8[];
extern char gFloat_0058b7ac[];
extern char gFloat_0058b7c0[];
extern char gFloat_0058b7c4[];
extern char gFloat_0058b7c8[];
extern char gFloat_00663348[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_0066334c[];
extern char gMatchData_00663350[];
extern char gMatchDouble_0058b7b0[];
extern char gMatchDouble_0058b7b8[];
extern char gMatchDouble_0058b7d0[];
extern char gMatchFloat_0058b7a8[];
extern char gMatchFloat_0058b7ac[];
extern char gMatchFloat_0058b7c0[];
extern char gMatchFloat_0058b7c4[];
extern char gMatchFloat_0058b7c8[];
extern char gMatchFloat_00663348[];
#endif
#ifdef C2_USE_ASM
#include "asm/brender/core/v1db/modsupt/00521490_BrModelApplyMap.c"
#else
// FUNCTION: CARMA2_C 0x00521490
void C2_HOOK_CDECL BrModelApplyMap(br_model* model, int map_type, br_matrix34* xform) {
    int v;
    br_vertex* vp;
    br_vector3 mv;
    br_matrix34 default_xform;
    br_scalar d;

    if (xform == NULL) {
        BrMatrix34Identity(&default_xform);
        xform = &default_xform;
    }
    for (v = 0; v < model->nvertices; v++, vp++) {
        vp = &model->vertices[v];
        BrMatrix34ApplyP(&mv, &vp->p, xform);
        switch (map_type) {
        case BR_APPLYMAP_PLANE:
            vp->map.v[0] = (mv.v[0] + 1.f) * 0.5f;
            vp->map.v[1] = (mv.v[1] + 1.f) * 0.5f;
            break;
        case BR_APPLYMAP_SPHERE:
            /* Match original x86 asm: br_angle is converted in float degrees (angle * 360 / 65536)
             * rather than integer-truncated BrAngleToDegrees. */
            vp->map.v[0] = (float)BR_ATAN2(-mv.v[2], mv.v[0]) * (360.0f / 65536.0f) / 360.f;
            d = (br_scalar)sqrt(BR_MAC2(mv.v[0], mv.v[0], mv.v[2], mv.v[2]));
            vp->map.v[1] = 1.f - (float)BR_ATAN2(d, mv.v[1]) * (360.0f / 65536.0f) / 180.f;
            break;
        case BR_APPLYMAP_CYLINDER:
            vp->map.v[0] = (float)BR_ATAN2(-mv.v[2], mv.v[0]) * (360.0f / 65536.0f) / 360.f;
            vp->map.v[1] = (mv.v[1] + 1.f) * 0.5f;
            break;
        case BR_APPLYMAP_DISC:
            vp->map.v[0] = (float)BR_ATAN2(-mv.v[1], mv.v[0]) * (360.0f / 65536.0f) / 360.f;
            vp->map.v[1] = (br_scalar)sqrt(BR_MAC2(mv.v[0], mv.v[0], mv.v[1], mv.v[1]));
            break;
        case BR_APPLYMAP_NONE:
            vp->map.v[0] = 0.f;
            vp->map.v[1] = 0.f;
            break;
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/brender/core/v1db/modsupt/00521660_BrModelFitMap.c"
#else
// FUNCTION: CARMA2_C 0x00521660
br_matrix34* C2_HOOK_CDECL BrModelFitMap(br_model* model, int axis_0, int axis_1, br_matrix34* transform) {
    br_vector3 axis_3;
    br_vector3 tr;
    br_vector3 sc;
    int i;
    static br_vector3 axis_vectors[6] = {
        { {  1.f,  0.f,  0.f } },
        { {  0.f,  1.f,  0.f } },
        { {  0.f,  0.f,  1.f } },
        { { -1.f,  0.f,  0.f } },
        { {  0.f, -1.f,  0.f } },
        { {  0.f,  0.f, -1.f } },
    };

    BrMatrix34Identity(transform);
    axis_3.v[0] = axis_vectors[axis_1].v[2] * axis_vectors[axis_0].v[1] - axis_vectors[axis_1].v[1] * axis_vectors[axis_0].v[2];
    axis_3.v[1] = axis_vectors[axis_1].v[0] * axis_vectors[axis_0].v[2] - axis_vectors[axis_1].v[2] * axis_vectors[axis_0].v[0];
    axis_3.v[2] = axis_vectors[axis_1].v[1] * axis_vectors[axis_0].v[0] - axis_vectors[axis_1].v[0] * axis_vectors[axis_0].v[1];
    for (i = 0; i < 3; i++) {
        transform->m[i][0] = axis_vectors[axis_0].v[i];
        transform->m[i][1] = axis_vectors[axis_1].v[i];
        transform->m[i][2] = axis_3.v[i];
    }
    for (i = 0; i < 3; i++) {
        tr.v[i] = -(model->bounds.max.v[i] * .5f + model->bounds.min.v[i] * .5f);
    }
    for (i = 0; i < 3; i++) {
        if (model->bounds.max.v[i] == model->bounds.min.v[i]) {
            sc.v[i] = 1.f;
        } else {
            sc.v[i] = 1.f / (model->bounds.max.v[i] * .5f - model->bounds.min.v[i] * .5f);
        }
    }

    BrMatrix34PreScale(transform, sc.v[0], sc.v[1], sc.v[2]);
    BrMatrix34PreTranslate(transform, tr.v[0], tr.v[1], tr.v[2]);
    return transform;
}
#endif

// FUNCTION: CARMA2_HW 0x005217e0
void C2_HOOK_CDECL BrModelFree(br_model* m) {

    BrResFree(m);
}

// FUNCTION: CARMA2_HW 0x005217f0
br_model* C2_HOOK_CDECL BrModelAllocate(const char* name, int nvertices, int nfaces) {
    br_model* m;

    C2_HOOK_BUG_ON(sizeof(br_model) != 92);
    C2_HOOK_BUG_ON(sizeof(br_vertex) != 40);
    C2_HOOK_BUG_ON(sizeof(br_face) != 40);

    m = BrResAllocate(v1db.res, sizeof(br_model), BR_MEMORY_MODEL);
    m->nvertices = nvertices;
    m->nfaces = nfaces;
    if (name != NULL) {
        m->identifier = BrResStrDup(m, name);
    }
    if (nvertices != 0) {
        m->vertices = BrResAllocate(m, sizeof(br_vertex) * nvertices, BR_MEMORY_VERTICES);
    }
    if (nfaces != 0) {
        m->faces = BrResAllocate(m, sizeof(br_face) * nfaces, BR_MEMORY_FACES);
    }
    return m;
}

// FUNCTION: CARMA2_HW 0x00521870
br_primitive_list* C2_HOOK_CDECL BrPrimitiveListAllocate(br_uint_32 prim_type, br_uint_16 num_prims) {

    return NULL;
}

// FUNCTION: CARMA2_HW 0x00521880
br_uint_32 C2_HOOK_CDECL BrModelAddPrimitiveList(br_model* model, br_primitive_list* primitive_list) {

    return 0;
}
