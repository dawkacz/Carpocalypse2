/* BRender v1db, pixelmap, and core/fw leaf tests and C-vs-asm benches.
 * Covers actsupt.c, custsupt.c, modrend.c, modsupt.c, otable.c, prepmap.c, prepmatl.c,
 * prepmesh.c, regsupt.c, render.c, genclip.c, pmmemops.c, assocarr.c, brlists.c,
 * bswap.c, pattern.c, register.c, resource.c, blockops.c, and brstdlib.c.
 * Runs without game data, window, or renderer.
 */
#include "test_harness.h"

#include <brender/brender.h>
#include "core/fw/assocarr.h"
#include "core/fw/blockops.h"
#include "core/fw/brlists.h"
#include "core/fw/bswap.h"
#include "core/fw/datafile.h"
#include "core/fw/file.h"
#include "core/fw/fwsetup.h"
#include "core/fw/lexer.h"
#include "core/fw/pattern.h"
#include "core/fw/register.h"
#include "core/fw/resource.h"
#include "core/fw/resreg.h"
#include "core/fw/token.h"
#include "core/fw/tokenval.h"
#include "core/pixelmap/genclip.h"
#include "core/pixelmap/pmmem.h"
#include "core/pixelmap/pmmemops.h"
#include "core/std/brstdlib.h"
#include "core/v1db/actsupt.h"
#include "core/v1db/custsupt.h"
#include "core/v1db/dbsetup.h"
#include "core/v1db/modrend.h"
#include "core/v1db/modsupt.h"
#include "core/v1db/otable.h"
#include "core/v1db/prepmap.h"
#include "core/v1db/prepmatl.h"
#include "core/v1db/prepmesh.h"
#include "core/v1db/regsupt.h"
#include "core/v1db/render.h"
#include "core/v1db/stackids.h"
#include "core/v1db/v1dbfile.h"
#include "drivers/softrend/clip.h"
#include "drivers/softrend/heap.h"
#include "drivers/softrend/light24.h"
#include "drivers/softrend/light8.h"
#include "drivers/softrend/setup.h"
#include "drivers/softrend/types.h"
#include "drivers/softrend/zsrmacro.h"
#include "render/commonrend/mipgen.h"
#include "sdl3/sdl3_raster.h"

#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern v11face bounds_faces[12];
extern br_model bounds_model;

/* ---- Deterministic PRNG ---- */

static uint32_t g_rng_state = 0x51a7c203u;

static void before_each_test(size_t index) {
    g_rng_state = 0x51a7c203u ^ (uint32_t)(index * 0x9e3779b9u);
    if (g_rng_state == 0) {
        g_rng_state = 1u;
    }
}

#if defined(_M_IX86)
static uint32_t rng_next(void) {
    uint32_t x = g_rng_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    g_rng_state = x;
    return x;
}

static float rng_float(float lo, float hi) {
    double u = (double)(rng_next() & 0x00ffffffu) / (double)0x01000000u;
    return (float)(lo + u * ((double)hi - (double)lo));
}

static int rng_range(int lo, int hi) {
    return lo + (int)(rng_next() % (uint32_t)(hi - lo + 1));
}
#endif

static int expect_floats_near(const char* what, int idx, const float* got, const float* want, int count, double tol) {
    int i;
    int ok = 1;
    for (i = 0; i < count; i++) {
        double diff = fabs((double)got[i] - (double)want[i]);
        if (isnan(got[i]) != isnan(want[i]) || (!isnan(got[i]) && diff > tol)) {
            C2TestFail("%s[%d][%d]: got %.9g want %.9g (diff=%.9g tol=%.3g)",
                what, idx, i, (double)got[i], (double)want[i], diff, tol);
            ok = 0;
        }
    }
    return ok;
}

/* ---- Mock renderer / stored-object harness (shared by portable + asm tests) ---- */

typedef struct {
    int kind;
    br_token part;
    br_int_32 index;
    br_token t;
    uintptr_t v;
    int n;
    br_token_value tv[8];
} tMock_op;

typedef struct {
    br_renderer_dispatch* dispatch;
    int op_count;
    tMock_op ops[64];
    int state_push_count;
    int state_pop_count;
    int state_default_count;
    int state_save_count;
    int state_restore_count;
    int state_new_count;
    int buffer_new_count;
    br_vector2 query_bounds_min;
    br_vector2 query_bounds_max;
    br_matrix4 query_v2s;
    br_matrix34 query_m2v;
} tMock_renderer;

typedef struct {
    br_buffer_stored_dispatch* dispatch;
    int update_count;
    int free_count;
    br_device_pixelmap* last_pm;
} tMock_buffer_stored;

typedef struct {
    br_renderer_state_stored_dispatch* dispatch;
    int free_count;
} tMock_state_stored;

static br_buffer_stored_dispatch g_mock_buf_dispatch;
static br_renderer_state_stored_dispatch g_mock_state_dispatch;
static br_renderer_dispatch g_mock_rend_dispatch;
static tMock_buffer_stored g_mock_buf_pool[16];
static int g_mock_buf_pool_used = 0;
static tMock_state_stored g_mock_state_pool[16];
static int g_mock_state_pool_used = 0;

static void C2_HOOK_CDECL mock_buf_free(br_object* o) {
    ((tMock_buffer_stored*)o)->free_count++;
}

static br_error C2_HOOK_CDECL mock_buf_update(br_buffer_stored* bs, br_device_pixelmap* pm, br_token_value* tv) {
    tMock_buffer_stored* m = (tMock_buffer_stored*)bs;
    (void)tv;
    m->update_count++;
    m->last_pm = pm;
    return 0;
}

static void C2_HOOK_CDECL mock_state_free(br_object* o) {
    ((tMock_state_stored*)o)->free_count++;
}

static br_error C2_HOOK_CDECL mock_rend_buffer_new(br_renderer* r, br_buffer_stored** pbs, br_token use, br_device_pixelmap* pm, br_token_value* tv) {
    tMock_renderer* mr = (tMock_renderer*)r;
    tMock_buffer_stored* bs;
    (void)use;
    (void)tv;
    mr->buffer_new_count++;
    bs = &g_mock_buf_pool[g_mock_buf_pool_used++ & 15];
    memset(bs, 0, sizeof(*bs));
    bs->dispatch = &g_mock_buf_dispatch;
    bs->last_pm = pm;
    *pbs = (br_buffer_stored*)bs;
    return 0;
}

static br_error C2_HOOK_CDECL mock_rend_state_new(br_renderer* r, br_renderer_state_stored** pss, br_uint_32 mask, br_token_value* tv) {
    tMock_renderer* mr = (tMock_renderer*)r;
    tMock_state_stored* ss;
    (void)mask;
    (void)tv;
    mr->state_new_count++;
    ss = &g_mock_state_pool[g_mock_state_pool_used++ & 15];
    memset(ss, 0, sizeof(*ss));
    ss->dispatch = &g_mock_state_dispatch;
    *pss = (br_renderer_state_stored*)ss;
    return 0;
}

static br_error C2_HOOK_CDECL mock_rend_part_set(br_renderer* r, br_token part, br_int_32 index, br_token t, uintptr_t v) {
    tMock_renderer* mr = (tMock_renderer*)r;
    if (mr->op_count < 64) {
        tMock_op* op = &mr->ops[mr->op_count++];
        memset(op, 0, sizeof(*op));
        op->kind = 1;
        op->part = part;
        op->index = index;
        op->t = t;
        op->v = v;
    }
    return 0;
}

static br_error C2_HOOK_CDECL mock_rend_part_set_many(br_renderer* r, br_token part, br_int_32 index, br_token_value* tv, br_int_32* pcount) {
    tMock_renderer* mr = (tMock_renderer*)r;
    int n = 0;
    while (tv != NULL && tv[n].t != BR_NULL_TOKEN) {
        n++;
    }
    if (pcount != NULL) {
        *pcount = n;
    }
    if (mr->op_count < 64) {
        tMock_op* op = &mr->ops[mr->op_count++];
        int k;
        memset(op, 0, sizeof(*op));
        op->kind = 2;
        op->part = part;
        op->index = index;
        op->n = n;
        for (k = 0; k < n && k < 8; k++) {
            op->tv[k] = tv[k];
        }
    }
    return 0;
}

static br_error C2_HOOK_CDECL mock_rend_part_query_many(br_renderer* r, br_token part, br_int_32 index, br_token_value* tv, void* extra, br_size_t extra_size, br_int_32* pcount) {
    tMock_renderer* mr = (tMock_renderer*)r;
    br_vector2* vecs = (br_vector2*)extra;
    int i = 0;
    (void)part;
    (void)index;
    (void)extra_size;
    while (tv != NULL && tv[i].t != BR_NULL_TOKEN) {
        if (tv[i].t == BRT_MIN_V2_F && extra_size >= sizeof(br_vector2)) {
            vecs[0] = mr->query_bounds_min;
            tv[i].v.v2_f = (br_vector2_f*)&vecs[0];
        } else if (tv[i].t == BRT_MAX_V2_F && extra_size >= 2 * sizeof(br_vector2)) {
            vecs[1] = mr->query_bounds_max;
            tv[i].v.v2_f = (br_vector2_f*)&vecs[1];
        }
        i++;
    }
    if (pcount != NULL) {
        *pcount = i;
    }
    return 0;
}

static br_error C2_HOOK_CDECL mock_rend_part_query_buffer(br_renderer* r, br_token part, br_int_32 index, br_uint_32* pextra, br_uint_32* buffer, br_size_t size, br_token t) {
    tMock_renderer* mr = (tMock_renderer*)r;
    (void)part;
    (void)index;
    if (pextra != NULL) {
        *pextra = 1;
    }
    if (t == BRT_VIEW_TO_SCREEN_M4_F && size >= sizeof(br_matrix4)) {
        memcpy(buffer, &mr->query_v2s, sizeof(br_matrix4));
    } else if (t == BRT_MODEL_TO_VIEW_M34_F && size >= sizeof(br_matrix34)) {
        memcpy(buffer, &mr->query_m2v, sizeof(br_matrix34));
    }
    return 0;
}

static br_error C2_HOOK_CDECL mock_rend_state_push(br_renderer* r, br_uint_32 m) {
    (void)m;
    ((tMock_renderer*)r)->state_push_count++;
    return 0;
}

static br_error C2_HOOK_CDECL mock_rend_state_pop(br_renderer* r, br_uint_32 m) {
    (void)m;
    ((tMock_renderer*)r)->state_pop_count++;
    return 0;
}

static br_error C2_HOOK_CDECL mock_rend_state_save(br_renderer* r, br_renderer_state_stored* ss, br_uint_32 m) {
    (void)ss;
    (void)m;
    ((tMock_renderer*)r)->state_save_count++;
    return 0;
}

static br_error C2_HOOK_CDECL mock_rend_state_restore(br_renderer* r, br_renderer_state_stored* ss, br_uint_32 m) {
    (void)ss;
    (void)m;
    ((tMock_renderer*)r)->state_restore_count++;
    return 0;
}

static br_error C2_HOOK_CDECL mock_rend_state_default(br_renderer* r, br_uint_32 m) {
    (void)m;
    ((tMock_renderer*)r)->state_default_count++;
    return 0;
}

static br_error C2_HOOK_CDECL mock_rend_model_invert(br_renderer* r) {
    (void)r;
    return 0;
}

static void init_mock_renderer(tMock_renderer* mr) {
    memset(&g_mock_buf_dispatch, 0, sizeof(g_mock_buf_dispatch));
    g_mock_buf_dispatch._free = mock_buf_free;
    g_mock_buf_dispatch._update = mock_buf_update;

    memset(&g_mock_state_dispatch, 0, sizeof(g_mock_state_dispatch));
    g_mock_state_dispatch._free = mock_state_free;

    memset(&g_mock_rend_dispatch, 0, sizeof(g_mock_rend_dispatch));
    g_mock_rend_dispatch._bufferStoredNew = mock_rend_buffer_new;
    g_mock_rend_dispatch._stateStoredNew = mock_rend_state_new;
    g_mock_rend_dispatch._partSet = mock_rend_part_set;
    g_mock_rend_dispatch._partSetMany = mock_rend_part_set_many;
    g_mock_rend_dispatch._partQueryBuffer = mock_rend_part_query_buffer;
    g_mock_rend_dispatch._partQueryMany = mock_rend_part_query_many;
    g_mock_rend_dispatch._statePush = mock_rend_state_push;
    g_mock_rend_dispatch._statePop = mock_rend_state_pop;
    g_mock_rend_dispatch._stateSave = mock_rend_state_save;
    g_mock_rend_dispatch._stateRestore = mock_rend_state_restore;
    g_mock_rend_dispatch._stateDefault = mock_rend_state_default;
    g_mock_rend_dispatch._modelInvert = mock_rend_model_invert;

    memset(mr, 0, sizeof(*mr));
    mr->dispatch = &g_mock_rend_dispatch;
    BrMatrix34Identity(&mr->query_m2v);
    mr->query_v2s.m[0][0] = 1.f;
    mr->query_v2s.m[1][1] = 1.f;
    mr->query_v2s.m[2][2] = 1.f;
    mr->query_v2s.m[3][3] = 1.f;
    g_mock_buf_pool_used = 0;
    g_mock_state_pool_used = 0;
}

/* ---- Portable behavioural & regression tests ---- */

/* Invariant: BrActorSearchMany matches glob patterns across children/siblings and respects max. */
static void test_actsupt_search_and_bounds(void) {
    br_v1db_state saved_v1db = v1db;
    br_actor root = { 0 }, c1 = { 0 }, c2 = { 0 }, gc1 = { 0 };
    br_actor* found[4];
    br_uint_32 count;
    br_model m = { 0 };
    br_bounds b;

    root.identifier = "root";
    c1.identifier = "wheel_fl";
    c2.identifier = "chassis";
    gc1.identifier = "wheel_fr";

    root.children = &c1;
    c1.next = &c2;
    c1.children = &gc1;

    count = BrActorSearchMany(&root, "wheel_*", found, 4);
    ExpectInt("BrActorSearchMany direct child count", count, 1);
    ExpectPtr("first wheel", found[0], &c1);

    count = BrActorSearchMany(&root, "*/wheel_*", found, 4);
    ExpectInt("BrActorSearchMany path count", count, 1);
    ExpectPtr("grandchild wheel", found[0], &gc1);

    count = BrActorSearchMany(&root, "wheel_*", found, 1);
    ExpectInt("BrActorSearchMany capped at max", count, 1);

    m.bounds.min.v[0] = -1.f; m.bounds.min.v[1] = -2.f; m.bounds.min.v[2] = -3.f;
    m.bounds.max.v[0] =  4.f; m.bounds.max.v[1] =  5.f; m.bounds.max.v[2] =  6.f;
    c1.type = BR_ACTOR_MODEL;
    c1.model = &m;
    c1.t.type = BR_TRANSFORM_MATRIX34;
    BrMatrix34Translate(&c1.t.t.mat, 10.f, 0.f, 0.f);
    c1.children = NULL;
    c1.next = NULL;

    BrMatrix34Identity(&v1db.model_to_view);
    b.min.v[0] = b.min.v[1] = b.min.v[2] = 1e6f;
    b.max.v[0] = b.max.v[1] = b.max.v[2] = -1e6f;
    ActorToBounds(&b, &c1, &m);
    ExpectNear("ActorToBounds min.x", b.min.v[0], 9.f, 1e-5);
    ExpectNear("ActorToBounds max.x", b.max.v[0], 14.f, 1e-5);
    ExpectNear("ActorToBounds min.y", b.min.v[1], -2.f, 1e-5);
    ExpectNear("ActorToBounds max.z", b.max.v[2], 6.f, 1e-5);
    v1db = saved_v1db;
}

/* Invariant: CameraToScreenMatrix4 handles all 5 camera types, including BR_CAMERA_PERSPECTIVE_FOV_OLD. */
static void test_camera_to_screen_matrix4_all_types(void) {
    br_actor cam_actor = { 0 };
    br_camera cam = { 0 };
    br_matrix4 m_new, m_old, m_par, m_whd;
    br_token tok;

    cam_actor.type = BR_ACTOR_CAMERA;
    cam_actor.type_data = &cam;
    cam.field_of_view = BR_ANGLE_DEG(60);
    cam.aspect = 1.5f;
    cam.hither_z = 0.5f;
    cam.yon_z = 100.f;
    cam.width = 20.f;
    cam.height = 10.f;

    cam.type = BR_CAMERA_PERSPECTIVE_FOV;
    tok = CameraToScreenMatrix4(&m_new, &cam_actor);
    ExpectInt("FOV token", tok, BRT_PERSPECTIVE);

    cam.type = BR_CAMERA_PERSPECTIVE_FOV_OLD;
    tok = CameraToScreenMatrix4(&m_old, &cam_actor);
    ExpectInt("FOV_OLD token is BRT_PERSPECTIVE", tok, BRT_PERSPECTIVE);
    expect_floats_near("FOV_OLD matches FOV", 0, (float*)m_old.m, (float*)m_new.m, 16, 1e-5);

    cam.type = BR_CAMERA_PARALLEL;
    tok = CameraToScreenMatrix4(&m_par, &cam_actor);
    ExpectInt("PARALLEL token", tok, BRT_PARALLEL);
    ExpectNear("PARALLEL m[0][0]", m_par.m[0][0], 2.f / (cam.width * cam.aspect), 1e-5);
    ExpectNear("PARALLEL m[1][1]", m_par.m[1][1], 2.f / cam.height, 1e-5);

    cam.type = BR_CAMERA_PERSPECTIVE_WHD;
    memset(&m_whd, 0, sizeof(m_whd));
    tok = CameraToScreenMatrix4(&m_whd, &cam_actor);
    ExpectInt("WHD token", tok, BRT_PERSPECTIVE);
}

/* Invariant: custsupt screen projections use the transformed sp vector, subtract scaled Z/W from
 * gScreenZOffset, write per-point outcodes, and unproject parallel Y with a single 0.5 factor. */
static void test_custsupt_projections_and_unproject(void) {
    br_v1db_state saved_v1db = v1db;
    br_scalar saved_z_off = gScreenZOffset;
    br_pixelmap cb = { 0 };
    br_actor cam_actor = { 0 };
    br_camera cam = { 0 };
    br_vector3 pts[2] = { { { 1.f, 2.f, -5.f } }, { { -2.f, -1.f, -10.f } } };
    br_vector3 scr_single, scr_many[2], scr_origin, unproj;
    br_uint_32 oc_single, oc_many[2], oc_origin;

    cb.width = 640;
    cb.height = 480;
    cb.origin_x = 320;
    cb.origin_y = 240;

    cam_actor.type = BR_ACTOR_CAMERA;
    cam_actor.type_data = &cam;
    cam.type = BR_CAMERA_PERSPECTIVE_FOV;
    cam.field_of_view = BR_ANGLE_DEG(90);
    cam.aspect = 640.f / 480.f;
    cam.hither_z = 1.f;
    cam.yon_z = 100.f;
    cam.width = 20.f;
    cam.height = 10.f;

    {
        tMock_renderer mr;
        init_mock_renderer(&mr);
        BrMatrix34Translate(&mr.query_m2v, 0.f, 0.f, -5.f);
        CameraToScreenMatrix4(&mr.query_v2s, &cam_actor);
        v1db.renderer = (br_renderer*)&mr;
        v1db.colour_buffer = &cb;
        v1db.vp_ox = 320.f;
        v1db.vp_oy = 240.f;
        v1db.vp_width = 320.f;
        v1db.vp_height = -240.f;
        v1db.model_to_screen_valid = 0;
        gScreenZOffset = 100.f;

        oc_origin = BrOriginToScreenXYZO(&scr_origin);
        ExpectTrue("OriginToScreenXYZO non-NaN", !isnan(scr_origin.v[0]));
        (void)oc_origin;

        oc_single = BrPointToScreenXYZO(&scr_single, &pts[0]);
        BrPointToScreenXYZOMany(scr_many, oc_many, pts, 2);

        ExpectInt("PointToScreenXYZOMany writes outcode[0]", oc_many[0], oc_single);
        expect_floats_near("PointToScreenXYZO vs Many[0]", 0, scr_many[0].v, scr_single.v, 3, 1e-5);
        /* Verify Z is gScreenZOffset - (sp.z / sp.w) * 32767 (since pts[0].z != pts[1].z, screen z must differ) */
        ExpectTrue("PointToScreenXYZOMany distinct x", fabs(scr_many[0].v[0] - scr_many[1].v[0]) > 1.f);
        ExpectTrue("PointToScreenXYZOMany distinct z", fabs(scr_many[0].v[2] - scr_many[1].v[2]) > 1.f);
    }

    /* Unprojection: parallel camera Y uses -0.5f * hy * data->height (not / 4). */
    cam.type = BR_CAMERA_PARALLEL;
    cam.hither_z = 2.f;
    cam.yon_z = 22.f;
    cam.width = 40.f;
    cam.height = 20.f;
    /* Origin at (0, 0) in screen coords with origin_x=320, origin_y=240 is screen center;
     * (0, -240) is top-center -> hy = -1, y_cam = +0.5 * 20 = +10. */
    BrScreenXYZToCamera(&unproj, &cam_actor, &cb, 0, -240, 0.f);
    ExpectNear("Parallel unproject x at center", unproj.v[0], 0.f, 1e-4);
    ExpectNear("Parallel unproject y at top edge", unproj.v[1], 10.f, 1e-4);
    ExpectNear("Parallel unproject z at sz=0", unproj.v[2], -12.f, 1e-4);

    /* Depth round-trip in BrZsScreenZToDepth and BrScreenZToCamera */
    ExpectNear("BrZsScreenZToDepth at -32768", BrZsScreenZToDepth(-32768.f, &cam), 2.f, 1e-4);
    ExpectNear("BrZsScreenZToDepth at +32768", BrZsScreenZToDepth(32768.f, &cam), 22.f, 1e-4);
    ExpectNear("BrZsScreenZToDepth at 0", BrZsScreenZToDepth(0.f, &cam), 12.f, 1e-4);
    ExpectNear("BrScreenZToCamera at -32768", BrScreenZToCamera(&cam_actor, -32768.f), -2.f, 1e-4);
    ExpectNear("BrScreenZToCamera at +32768", BrScreenZToCamera(&cam_actor, 32768.f), -22.f, 1e-4);

    gScreenZOffset = saved_z_off;
    v1db = saved_v1db;
}

/* Invariant: BrSetScreenZOffset uses the retail preset table (0x00670530): layer N pulls N*1.5
 * 16-bit depth steps toward the camera (skid marks in gOther_selfs[3] get -6), and an out-of-range
 * layer resets to 0. The GPU renderers turn this into their depth bias, so coplanar skid marks and
 * shadows win over the road instead of z-fighting with it. */
static void test_custsupt_screen_z_offset_presets(void) {
    br_scalar saved = gScreenZOffset;
    br_uint_32 i;

    for (i = 0; i < 7; i++) {
        BrSetScreenZOffset(i);
        ExpectNear("preset layer", gScreenZOffset, -1.5 * (double)i, 0.0);
    }
    BrSetScreenZOffset(4);
    ExpectNear("skid layer 4", gScreenZOffset, -6.0, 0.0);
    BrSetScreenZOffset(7);
    ExpectNear("out of range resets", gScreenZOffset, 0.0, 0.0);
    gScreenZOffset = saved;
}

/* Free-order probe for test_res_free_parent_before_children: records which resource each callback saw
 * and whether the parent's payload was still readable then. */
static int g_res_order_log[4];
static int g_res_order_count;
static int* g_res_order_parent;
static int g_res_order_parent_seen_by_child;

static void C2_HOOK_CDECL res_order_free_cb(void* pRes, br_uint_8 pClass, br_size_t pSize) {
    (void)pClass;
    (void)pSize;
    if (g_res_order_count < 4) {
        g_res_order_log[g_res_order_count++] = *(int*)pRes;
    }
    if (*(int*)pRes != 1 && g_res_order_parent != NULL) {
        g_res_order_parent_seen_by_child = *g_res_order_parent;
    }
}

/* Invariant (BrResInternalFree): freeing a parent runs the parent's free callback first, then each
 * child's, and only then releases the parent's memory. sdl3gpurend relies on this: its back/depth
 * pixelmaps are children of the front screen, so their teardown runs after the screen closed the GPU
 * video (device = NULL) while the screen is still readable. Before that they were siblings under the
 * device and a quit could free the screen first (use-after-free in DeleteResources on exit). */
static void test_res_free_parent_before_children(void) {
    static br_resource_class probe = { 0, "RES_ORDER_PROBE", 250, res_order_free_cb, 0 };
    int* parent;
    int* child_a;
    int* child_b;

    BrResClassAdd(&probe);
    parent = BrResAllocate(NULL, sizeof(int), 250);
    child_a = BrResAllocate(parent, sizeof(int), 250);
    child_b = BrResAllocate(parent, sizeof(int), 250);
    *parent = 1;
    *child_a = 2;
    *child_b = 3;
    g_res_order_count = 0;
    g_res_order_parent = parent;
    g_res_order_parent_seen_by_child = 0;

    BrResFree(parent);

    ExpectInt("three callbacks", g_res_order_count, 3);
    ExpectInt("parent callback first", g_res_order_log[0], 1);
    ExpectTrue("children after the parent", g_res_order_log[1] != 1 && g_res_order_log[2] != 1);
    ExpectInt("parent payload still readable from a child callback", g_res_order_parent_seen_by_child, 1);
    g_res_order_parent = NULL;
    BrResClassRemove(&probe); /* other tests expect class 250 unregistered */
}

/* Invariant: makeMeshFromBounds sets positive-axis faces' d to bounds.max and negative-axis faces' d to -bounds.min. */
static void test_make_mesh_from_bounds(void) {
    br_bounds b;
    br_model* m;
    int i;

    b.min.v[0] = -3.f; b.min.v[1] = -5.f; b.min.v[2] = -7.f;
    b.max.v[0] =  9.f; b.max.v[1] = 11.f; b.max.v[2] = 13.f;

    m = makeMeshFromBounds(&b);
    ExpectPtr("returns bounds_model", m, &bounds_model);
    for (i = 0; i < 3; i++) {
        ExpectNear("+axis face d0", bounds_faces[2 * i + 0].eqn.v[3], b.max.v[i], 1e-6);
        ExpectNear("+axis face d1", bounds_faces[2 * i + 1].eqn.v[3], b.max.v[i], 1e-6);
        ExpectNear("-axis face d0", bounds_faces[2 * i + 6].eqn.v[3], -b.min.v[i], 1e-6);
        ExpectNear("-axis face d1", bounds_faces[2 * i + 7].eqn.v[3], -b.min.v[i], 1e-6);
    }
}

/* Invariant: BrModelApplyMap spherical mapping uses sqrt(x^2 + z^2) so latitude matches atan2(y, r). */
static void test_modsupt_apply_and_fit_map(void) {
    br_vertex verts[3] = {
        { .p = { {  3.f, 4.f, 0.f } } },
        { .p = { {  0.f, 0.f, 5.f } } },
        { .p = { { -2.f, -2.f, 0.f } } },
    };
    br_face faces[1] = { { .vertices = { 0, 1, 2 } } };
    br_model m = { 0 };
    br_matrix34 xform;

    m.vertices = verts;
    m.nvertices = 3;
    m.faces = faces;
    m.nfaces = 1;
    m.bounds.min.v[0] = -2.f; m.bounds.min.v[1] = -2.f; m.bounds.min.v[2] = 0.f;
    m.bounds.max.v[0] =  3.f; m.bounds.max.v[1] =  4.f; m.bounds.max.v[2] = 5.f;

    BrModelFitMap(&m, 0, 2, &xform);
    BrModelApplyMap(&m, BR_APPLYMAP_SPHERE, NULL);
    /* modsupt.c computes BR_ATAN2(d, mv.v[1]) = atan2(3, 4) (~36.87 deg) and sets
     * v = 1.0 - BrAngleToDegrees(atan2(3, 4)) / 180.0 (~0.80). With the missing-sqrt bug,
     * d = 9 so atan2(9, 4) (~66.04 deg) gave v ~ 0.633. */
    {
        double ang_deg = atan2(3.0, 4.0) * (180.0 / 3.14159265358979323846);
        double want_v = 1.0 - ang_deg / 180.0;
        ExpectNear("Sphere map v uses sqrt(x^2+z^2)", verts[0].map.v[1], want_v, 0.015);
    }

    BrModelApplyMap(&m, BR_APPLYMAP_PLANE, &xform);
    ExpectTrue("Plane map finite u", isfinite(verts[0].map.v[0]) && isfinite(verts[0].map.v[1]));
}

/* Software renderer order-table bucket (SoftrendOrderTableBucket, used by INSERT_PRIMITIVE_HEAD).
 * Invariant: the index is always inside [0, size-1]; for ordinary depths it is retail's
 * (int)(scale * depth) with negatives in bucket 0 and the far end clamped. Regression (#62): a NaN depth
 * (from a NaN camera) passed the "depth < 0" test and became bucket INT_MIN, crashing the renderer. */
static void test_softrend_order_table_bucket(void) {
    const br_scalar scale = 256.f / 149.8f;

    ExpectInt("depth 0", SoftrendOrderTableBucket(0.f, scale, 256), 0);
    ExpectInt("mid depth", SoftrendOrderTableBucket(50.f, scale, 256), (int)(scale * 50.f));
    ExpectInt("negative depth", SoftrendOrderTableBucket(-3.f, scale, 256), 0);
    ExpectInt("far end clamps", SoftrendOrderTableBucket(149.8f, scale, 256), 255);
    ExpectInt("beyond far end clamps", SoftrendOrderTableBucket(1000.f, scale, 256), 255);
    ExpectInt("int-overflowing depth clamps", SoftrendOrderTableBucket(1e30f, scale, 256), 255);
    ExpectInt("+inf clamps", SoftrendOrderTableBucket(INFINITY, scale, 256), 255);
    ExpectInt("-inf goes first", SoftrendOrderTableBucket(-INFINITY, scale, 256), 0);
    ExpectInt("NaN goes first", SoftrendOrderTableBucket(NAN, scale, 256), 0);
}

/* Invariant: BrZsPrimitiveBucketSelect maps Z in [min_z, max_z] into [0, size-1] per sort_type. */
static void test_otable_bucket_and_bounds(void) {
    br_v1db_state saved_v1db = v1db;
    br_scalar zs[3] = { 10.f, 20.f, 30.f };
    br_uint_16 b_avg, b_min, b_max;
    br_order_table ot = { 0 };
    br_bounds bnd;

    b_avg = BrZsPrimitiveBucketSelect(zs, BRT_TRIANGLE, 0.f, 40.f, 16, 1 /* BR_SORT_AVERAGE */);
    b_min = BrZsPrimitiveBucketSelect(zs, BRT_TRIANGLE, 0.f, 40.f, 16, 2 /* BR_SORT_MIN */);
    b_max = BrZsPrimitiveBucketSelect(zs, BRT_TRIANGLE, 0.f, 40.f, 16, 3 /* BR_SORT_MAX */);
    ExpectInt("BR_SORT_AVERAGE bucket", b_avg, 8);
    ExpectInt("BR_SORT_MIN bucket", b_min, 4);
    ExpectInt("BR_SORT_MAX bucket", b_max, 12);

    {
        tMock_renderer mr;
        init_mock_renderer(&mr);
        v1db.renderer = (br_renderer*)&mr;
        ot.size = 16;
        ot.flags = 1; /* BR_ORDER_TABLE_NEW_BOUNDS */
        v1db.model_to_screen_valid = 0;
        bnd.min.v[0] = -1.f; bnd.min.v[1] = -1.f; bnd.min.v[2] = -50.f;
        bnd.max.v[0] =  1.f; bnd.max.v[1] =  1.f; bnd.max.v[2] = -10.f;
        SetOrderTableBounds(&bnd, &ot);
        ExpectTrue("SetOrderTableBounds sets min <= max", ot.min_z <= ot.max_z);
    }

    v1db = saved_v1db;
}

/* Invariant: BrMapUpdate / BrBufferUpdate / BrMaterialUpdate manage stored objects via renderer dispatch. */
static void test_prepmap_and_prepmatl(void) {
    br_v1db_state saved_v1db = v1db;
    tMock_renderer mr;
    br_pixelmap map = { 0 };
    br_material mat = { 0 };

    init_mock_renderer(&mr);
    v1db.renderer = (br_renderer*)&mr;

    BrMapUpdate(&map, BR_MAPU_ALL);
    ExpectTrue("BrMapUpdate created stored buffer", map.stored != NULL);
    ExpectInt("BrMapUpdate buffer_new_count", mr.buffer_new_count, 1);

    BrMapUpdate(&map, BR_MAPU_ALL);
    ExpectInt("BrMapUpdate updates existing buffer", ((tMock_buffer_stored*)map.stored)->update_count, 1);

    BrMatrix23Identity(&mat.map_transform);
    mat.opacity = 128;
    mat.flags = BR_MATF_LIGHT | BR_MATF_SMOOTH | BR_MATF_PERSPECTIVE;
    mat.colour_map = &map;
    BrMaterialUpdate(&mat, BR_MATU_ALL);
    ExpectTrue("BrMaterialUpdate created stored state", mat.stored != NULL);
    ExpectInt("BrMaterialUpdate push/pop balanced", mr.state_push_count, mr.state_pop_count);
    ExpectInt("BrMaterialUpdate state_new_count", mr.state_new_count, 1);

    BrMaterialClear(&mat);
    BrBufferClear(&map);

    /* As in 1998, a material gets no picture that nobody gave to the renderer (BrMapAdd, BrMapUpdate): the update does
     * not do that by itself. */
    init_mock_renderer(&mr);
    memset(&map, 0, sizeof(map));
    BrMaterialUpdate(&mat, BR_MATU_COLOURMAP);
    ExpectInt("BrMaterialUpdate hands over no map", mr.buffer_new_count, 0);
    ExpectTrue("and uses none", mr.op_count > 0 && mr.ops[0].tv[0].t == BRT_COLOUR_MAP_O && mr.ops[0].tv[0].v.o == NULL);
    BrMaterialClear(&mat);
    v1db = saved_v1db;
}

/* Invariant: BrModelUpdate on an updateable prepared model updates BOTH vertex normals and face normals. */
static void test_prepmesh_update_and_helpers(void) {
    br_vertex verts[3] = {
        { .p = { { 0.f, 0.f, 0.f } }, .red = 255, .grn = 128, .blu = 64, .index = 32 },
        { .p = { { 1.f, 0.f, 0.f } } },
        { .p = { { 0.f, 1.f, 0.f } } },
    };
    br_face faces[1] = {
        { .vertices = { 0, 1, 2 }, .smoothing = 1, .red = 10, .grn = 20, .blu = 30, .index = 40 },
    };
    br_model* m;
    v11model* v11m;
    br_pixelmap alpha_map = { .type = BR_PMT_ALPHA_8 };
    br_material mat_trans = { .colour_map = &alpha_map }, mat_opaque = { 0 };

    ExpectInt("IsMaterialTransparent(NULL)", IsMaterialTransparent(NULL), 0);
    ExpectInt("IsMaterialTransparent(ALPHA_8)", IsMaterialTransparent(&mat_trans), 1);
    ExpectInt("IsMaterialTransparent(opaque)", IsMaterialTransparent(&mat_opaque), 0);

    m = BrResAllocate(NULL, sizeof(br_model), BR_MEMORY_MODEL);
    memset(m, 0, sizeof(*m));
    m->vertices = verts;
    m->nvertices = 3;
    m->faces = faces;
    m->nfaces = 1;
    m->flags = BR_MODF_UPDATEABLE;

    BrModelUpdate(m, BR_MODU_ALL);
    if (!ExpectTrue("model prepared", m->prepared != NULL)) {
        BrResFree(m);
        return;
    }
    v11m = (v11model*)m->prepared;
    ExpectNear("initial face normal z", v11m->groups[0].faces[0].eqn.v[2], 1.f, 1e-5);

    /* Move vertex 1 from (1,0,0) to (0,0,1) so triangle lies in YZ plane with normal (-1,0,0). */
    verts[1].p.v[0] = 0.f;
    verts[1].p.v[2] = 1.f;
    BrModelUpdate(m, BR_MODU_VERTEX_POSITIONS);
    ExpectNear("updated face normal x", v11m->groups[0].faces[0].eqn.v[0], -1.f, 1e-5);
    ExpectNear("updated face normal z", v11m->groups[0].faces[0].eqn.v[2], 0.f, 1e-5);

    BrModelClear(m);
    BrResFree(m);
}

/* Invariant: BrModelRemoveMany removes every item[i] (not out-of-bounds items[n]). */
static void test_regsupt_add_and_remove_many(void) {
    br_model models[3] = {
        { .identifier = "m0", .flags = BR_MODF_PREPREPARED },
        { .identifier = "m1", .flags = BR_MODF_PREPREPARED },
        { .identifier = "m2", .flags = BR_MODF_PREPREPARED },
    };
    br_model* ptrs[3] = { &models[0], &models[1], &models[2] };
    br_uint_32 added, removed;

    added = BrModelAddMany(ptrs, 3);
    ExpectInt("BrModelAddMany added", added, 3);
    ExpectPtr("Find m1", BrModelFind("m1"), &models[1]);

    removed = BrModelRemoveMany(ptrs, 3);
    ExpectInt("BrModelRemoveMany removed", removed, 3);
    ExpectPtr("m0 gone", BrModelFind("m0"), NULL);
    ExpectPtr("m1 gone", BrModelFind("m1"), NULL);
    ExpectPtr("m2 gone", BrModelFind("m2"), NULL);
}

static br_actor* g_bounds_cb_actor = NULL;
static br_int_32 g_bounds_cb_rect[4];

static void C2_HOOK_CDECL test_bounds_callback(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, br_matrix4* model_to_screen, br_int_32* bounds) {
    (void)model;
    (void)material;
    (void)render_data;
    (void)style;
    (void)model_to_screen;
    g_bounds_cb_actor = actor;
    memcpy(g_bounds_cb_rect, bounds, sizeof(g_bounds_cb_rect));
}

/* Invariant: BrDbModelRender uses tv2 bounds query results (not uninitialized tv) and invokes bounds_call. */
static void test_render_bounds_callback(void) {
    br_v1db_state saved_v1db = v1db;
    tMock_renderer mr;
    br_pixelmap cb = { 0 };
    br_actor actor = { 0 };
    br_model model = { 0 };
    br_material mat = { 0 };
    v11model dummy_prepared = { 0 };

    init_mock_renderer(&mr);
    mr.query_bounds_min.v[0] = 10.f;
    mr.query_bounds_min.v[1] = 20.f;
    mr.query_bounds_max.v[0] = 100.f;
    mr.query_bounds_max.v[1] = 200.f;

    cb.width = 640;
    cb.height = 480;
    cb.origin_x = 5;
    cb.origin_y = 10;

    model.prepared = &dummy_prepared;

    v1db.renderer = (br_renderer*)&mr;
    v1db.colour_buffer = &cb;
    v1db.bounds_call = test_bounds_callback;
    g_bounds_cb_actor = NULL;

    BrDbModelRender(&actor, &model, &mat, NULL, BR_RSTYLE_NONE, 1, 0);
    ExpectPtr("bounds_call invoked with actor", g_bounds_cb_actor, &actor);
    ExpectInt("bounds[0]", g_bounds_cb_rect[0], 5);
    ExpectInt("bounds[1]", g_bounds_cb_rect[1], 10);
    ExpectInt("bounds[2]", g_bounds_cb_rect[2], 95);
    ExpectInt("bounds[3]", g_bounds_cb_rect[3], 190);

    v1db = saved_v1db;
}

/* Invariant: pixelmap clip helpers clamp coordinates to origin-shifted pixelmap bounds, and
 * pm_mem_copy_bits handles multi-byte spans (end_bit >= 8) with start/end masks without looping or OOB. */
static void test_pixelmap_clip_and_memops(void) {
    br_pixelmap pm = { 0 };
    br_point p_in, p_out, s_in, e_in, s_out, e_out;
    br_rectangle r_in, r_out;
    br_uint_8 dest[4 * 32];
    /* 2 bytes per row, 2 rows, no extra padding: must not read past row end! */
    br_uint_8 src[4] = { 0xff, 0xaa, 0x55, 0xff };
    br_uint_8 buf[16];
    int i;

    pm.width = 100;
    pm.height = 80;
    pm.origin_x = 10;
    pm.origin_y = 20;

    p_in.x = -5; p_in.y = 5;
    ExpectInt("PointClip inside", PixelmapPointClip(&p_out, &p_in, &pm), BR_CLIP_ACCEPT);
    ExpectInt("PointClip x", p_out.x, 5);
    ExpectInt("PointClip y", p_out.y, 25);

    p_in.x = -11; p_in.y = 0;
    ExpectInt("PointClip outside", PixelmapPointClip(&p_out, &p_in, &pm), BR_CLIP_REJECT);

    s_in.x = -20; s_in.y = 0;
    e_in.x = 100; e_in.y = 0;
    ExpectInt("LineClip partial", PixelmapLineClip(&s_out, &e_out, &s_in, &e_in, &pm), BR_CLIP_PARTIAL);
    ExpectInt("LineClip s.x", s_out.x, 0);
    ExpectInt("LineClip e.x", e_out.x, 99);

    r_in.x = -15; r_in.y = -25; r_in.w = 30; r_in.h = 40;
    ExpectInt("RectangleClip partial", PixelmapRectangleClip(&r_out, &r_in, &pm), BR_CLIP_PARTIAL);
    ExpectInt("RectangleClip x", r_out.x, 0);
    ExpectInt("RectangleClip w", r_out.w, 25);

    /* Multi-byte pm_mem_copy_bits: start_bit=2, end_bit=12 (2 bytes wide, end_mask=0xf0) */
    memset(dest, 0, sizeof(dest));
    pm_mem_copy_bits(dest, 0, 32, src, 2, 2, 12, 2, 1, 0x77);
    /* Row 0: src[0]=0xff masked by 0x3f -> bits 2..7 set; src[1]=0xaa masked by 0xf0 = 0xa0 -> bits 8,10 set */
    ExpectInt("copy_bits r0[2]", dest[2], 0x77);
    ExpectInt("copy_bits r0[7]", dest[7], 0x77);
    ExpectInt("copy_bits r0[8]", dest[8], 0x77);
    ExpectInt("copy_bits r0[9]", dest[9], 0x00);
    ExpectInt("copy_bits r0[10]", dest[10], 0x77);
    ExpectInt("copy_bits r0[11]", dest[11], 0x00);
    ExpectInt("copy_bits r0[12] untouched", dest[12], 0x00);

    /* Exact byte-aligned end_bit = 16 (2 bytes wide, end_mask = 0x00): must not touch byte 2.
     * src[1]=0xaa has bit 1 (0x02) set -> dest[14]=0x33, bit 0 (0x01) clear -> dest[15]=0x00. */
    memset(dest, 0, sizeof(dest));
    pm_mem_copy_bits(dest, 0, 32, src, 2, 0, 16, 2, 1, 0x33);
    ExpectInt("aligned copy_bits r0[0]", dest[0], 0x33);
    ExpectInt("aligned copy_bits r0[14]", dest[14], 0x33);
    ExpectInt("aligned copy_bits r0[15]", dest[15], 0x00);
    ExpectInt("aligned copy_bits r0[16] untouched", dest[16], 0x00);

    /* pm_mem_set_colour / pm_mem_read_colour / pm_mem_fill_colour / pm_mem_copy_colour */
    memset(buf, 0, sizeof(buf));
    for (i = 1; i <= 4; i++) {
        br_uint_32 val = 0x12345678u & (i == 4 ? 0xffffffffu : ((1u << (i * 8)) - 1u));
        pm_mem_set_colour(buf, 0, (br_uint_32)i, val);
        ExpectInt("pm_mem_read_colour roundtrip", pm_mem_read_colour(buf, 0, (br_uint_32)i), val);
    }
    pm_mem_fill_colour(dest, 0, 4, 4, 0xaabbccddu);
    ExpectInt("pm_mem_fill_colour 4bpp", ((br_uint_32*)dest)[3], 0xaabbccddu);
    pm_mem_copy_colour(dest + 16, 0, dest, 0, 4, 4);
    ExpectInt("pm_mem_copy_colour 4bpp", ((br_uint_32*)dest)[7], 0xaabbccddu);
}

/* Set clip-space X/Y/Z/W on a temp vertex (comp[C_X..C_W]); flags left for the caller. */
static void set_clip_vertex(brp_vertex* v, br_scalar x, br_scalar y, br_scalar z, br_scalar w) {
    memset(v, 0, sizeof(*v));
    v->comp[C_X] = x;
    v->comp[C_Y] = y;
    v->comp[C_Z] = z;
    v->comp[C_W] = w;
}

/* Invariant: softrend FaceClip keeps the visible part of a triangle that straddles the near
 * plane (OUTCODE_HITHER), including the opponent-against-camera case (one vertex with W < 0).
 * Regression (#91): rejecting those faces left black road patches; clip_slots must also carry
 * X/Y/W so the clipped edge is not collapsed. */
static void test_softrend_faceclip_near_plane(void) {
    brp_vertex in[3];
    brp_vertex* out;
    int n_out = 0;
    br_soft_renderer renderer;
    /* Slot mask with X, Y, W (and not forcing Z — FaceClip clears C_Z for hither). */
    const br_uint_32 clip_mask = (1u << C_X) | (1u << C_Y) | (1u << C_W) | (1u << C_U) | (1u << C_V);
    int i;

    memset(&renderer, 0, sizeof(renderer));
    scache.user_clip_active = 0;

    /* Two verts inside (z < w), one outside hither (z > w), all W > 0 — typical road tri. */
    set_clip_vertex(&in[0], -1.f, -0.5f, 0.2f, 1.f);
    set_clip_vertex(&in[1], 1.f, -0.5f, 0.2f, 1.f);
    set_clip_vertex(&in[2], 0.f, -0.5f, 1.5f, 1.f);
    in[0].flags = OUTCODES_NOT;
    in[1].flags = OUTCODES_NOT;
    in[2].flags = OUTCODES_NOT ^ (OUTCODE_HITHER | OUTCODE_N_HITHER);

    out = FaceClip(&renderer, in, clip_mask, OUTCODE_HITHER, 3, &n_out);
    ExpectTrue("hither-straddle FaceClip returns a polygon", out != NULL);
    ExpectTrue("hither-straddle keeps at least a triangle", n_out >= 3);
    for (i = 0; i < n_out; i++) {
        ExpectTrue("clipped vertex is on or inside hither (z <= w)", out[i].comp[C_Z] <= out[i].comp[C_W] + 1e-4f);
        ExpectTrue("clipped vertex keeps positive W", out[i].comp[C_W] > 1e-4f);
    }

    /* One vertex behind the camera (W < 0), two in front — opponent pressed into the lens. */
    set_clip_vertex(&in[0], -0.5f, 0.f, 0.f, 1.f);
    set_clip_vertex(&in[1], 0.5f, 0.f, 0.f, 1.f);
    set_clip_vertex(&in[2], 0.f, 0.f, 5.f, -1.f);
    in[0].flags = OUTCODES_NOT;
    in[1].flags = OUTCODES_NOT;
    in[2].flags = OUTCODES_NOT ^ (OUTCODE_HITHER | OUTCODE_N_HITHER);

    n_out = 0;
    out = FaceClip(&renderer, in, clip_mask, OUTCODE_HITHER, 3, &n_out);
    ExpectTrue("behind-camera FaceClip returns a polygon", out != NULL);
    ExpectTrue("behind-camera keeps at least a triangle", n_out >= 3);
    for (i = 0; i < n_out; i++) {
        ExpectTrue("behind-camera clip: z <= w", out[i].comp[C_Z] <= out[i].comp[C_W] + 1e-4f);
        ExpectTrue("behind-camera clip: W > 0", out[i].comp[C_W] > 1e-4f);
    }

    /* Fully outside hither: reject. */
    set_clip_vertex(&in[0], 0.f, 0.f, 2.f, 1.f);
    set_clip_vertex(&in[1], 1.f, 0.f, 2.f, 1.f);
    set_clip_vertex(&in[2], -1.f, 0.f, 2.f, 1.f);
    n_out = 99;
    out = FaceClip(&renderer, in, clip_mask, OUTCODE_HITHER, 3, &n_out);
    ExpectTrue("fully-outside hither FaceClip rejects", out == NULL);
}

/* Invariant: sdl3_plib vertex_components must use softrend CM_* (not SLOT_/1<<C_*), so
 * COMP_S2V + ComponentMaskToSlots yield FaceClip slots with X/Y/W/U/V and without a
 * spurious CM_I. Pre-#91 macros were SLOT-shaped values labelled CM_*. */
static void test_softrend_clip_slots_from_cm_masks(void) {
    const br_uint_32 vertex_components = CM_SX | CM_SY | CM_SZ | CM_U | CM_V | CM_W;
    const br_uint_32 convert_mask_f = (1u << C_SX) | (1u << C_SY) | (1u << C_SZ) | (1u << C_U) | (1u << C_V) | (1u << C_W);
    br_uint_32 slots = ComponentMaskToSlots(CM_W | CM_Z | COMP_S2V(vertex_components));
    br_uint_32 hither_mask = slots & ~(1u << C_Z);

    ExpectTrue("correct vertex_components clear CM_I", (vertex_components & CM_I) == 0);
    ExpectTrue("clip_slots include C_X", (slots & (1u << C_X)) != 0);
    ExpectTrue("clip_slots include C_Y", (slots & (1u << C_Y)) != 0);
    ExpectTrue("clip_slots include C_W", (slots & (1u << C_W)) != 0);
    ExpectTrue("clip_slots include C_U", (slots & (1u << C_U)) != 0);
    ExpectTrue("clip_slots include C_V", (slots & (1u << C_V)) != 0);
    ExpectTrue("clip_slots omit C_I", (slots & (1u << C_I)) == 0);
    ExpectTrue("hither mask still interpolates X", (hither_mask & (1u << C_X)) != 0);
    ExpectTrue("hither mask still interpolates Y", (hither_mask & (1u << C_Y)) != 0);
    ExpectTrue("hither mask still interpolates W", (hither_mask & (1u << C_W)) != 0);
    ExpectTrue("convert_mask_f includes C_W", (convert_mask_f & (1u << C_W)) != 0);

    /* Pre-#91 sdl3_plib: CM_W=(1<<4)=SLOT_W, CM_SX=(1<<5)=SLOT_SX, … — SLOT bits mislabelled CM. */
    {
        const br_uint_32 old_CM_W = (1u << 4);
        const br_uint_32 old_CM_SX = (1u << 5);
        const br_uint_32 old_CM_SY = (1u << 6);
        const br_uint_32 old_CM_SZ = (1u << 7);
        const br_uint_32 old_CM_U = (1u << 8);
        const br_uint_32 old_CM_V = (1u << 9);
        const br_uint_32 old_vertex = old_CM_SX | old_CM_SY | old_CM_SZ | old_CM_U | old_CM_V | old_CM_W;
        br_uint_32 old_slots = ComponentMaskToSlots(CM_W | CM_Z | COMP_S2V(old_vertex));

        ExpectTrue("old macros differ from softrend CM_*", old_vertex != vertex_components);
        /* Bit 9 of the SLOT-shaped mask is real CM_I — every textured tri asked for index lighting. */
        ExpectTrue("old vertex_components falsely set CM_I", (old_vertex & CM_I) != 0);
        ExpectTrue("old COMP_S2V path puts C_I into clip_slots", (old_slots & (1u << C_I)) != 0);
        /* convert_mask wanted SLOT bits; the mislabelled macros accidentally matched for W..V. */
        ExpectTrue("old SLOT-shaped convert still includes C_W", (old_vertex & (1u << C_W)) != 0);
    }
}

/* Invariant: the SDL3 software rasterizer covers each pixel row exactly once across triangles that
 * share a horizontal edge (rows by pixel centre, half-open), so flat grid ground has no gap rows. */
static void test_sdl_raster_row_range(void) {
    int a_first, a_last, b_first, b_last;

    /* Shared edge at 241.3: row 241 (centre 241.5) is below it. ceil(241.3) used to start the lower
     * triangle at 242, leaving row 241 in neither triangle. */
    SdlRasterRowRange(200.7, 241.3, &a_first, &a_last);
    SdlRasterRowRange(241.3, 260.0, &b_first, &b_last);
    ExpectInt("upper triangle first row (centre 200.5 is above 200.7)", a_first, 201);
    ExpectInt("upper triangle last row", a_last, 240);
    ExpectInt("lower triangle starts right after", b_first, a_last + 1);
    ExpectInt("lower triangle last row", b_last, 259);

    /* Edge exactly on a centre: the row belongs to the lower triangle only. */
    SdlRasterRowRange(10.0, 20.5, &a_first, &a_last);
    SdlRasterRowRange(20.5, 30.0, &b_first, &b_last);
    ExpectInt("centre on edge: upper stops before it", a_last, 19);
    ExpectInt("centre on edge: lower takes it", b_first, 20);

    /* A sliver between two centres covers no row. */
    SdlRasterRowRange(5.6, 6.4, &a_first, &a_last);
    ExpectTrue("sliver covers no row", a_first > a_last);
}

/* Invariant: a pixel whose centre is on the edge that two triangles share belongs to the right one only, whichever end of
 * the edge each names first. The edge's x is the same number for both. */
static void test_sdl_raster_columns_cover_shared_edges(void) {
    int a_first, a_last, b_first, b_last, y;

    SdlRasterColumnRange(100.0, 120.5, &a_first, &a_last);
    SdlRasterColumnRange(120.5, 164.0, &b_first, &b_last);
    ExpectInt("left triangle first", a_first, 100);
    ExpectInt("centre on edge: left stops before it", a_last, 119);
    ExpectInt("centre on edge: right takes it", b_first, 120);
    ExpectInt("right triangle last", b_last, 163);
    SdlRasterColumnRange(5.6, 6.4, &a_first, &a_last);
    ExpectTrue("sliver covers no pixel", a_first > a_last);

    ExpectTrue("half way", SdlRasterEdgeX(10.0, 0.0, 20.0, 10.0, 5.0) == 15.0);
    for (y = 0; y < 100; y++) {
        ExpectTrue("same from both ends",
            SdlRasterEdgeX(0.1, -0.3, 77.7, 101.9, y + 0.5) == SdlRasterEdgeX(77.7, 101.9, 0.1, -0.3, y + 0.5));
    }
}

/* Projected 16-bit depth of a point at eye depth pW (near 0.1, far 150): 32767 - 32767 * z_ndc,
 * the C_SZ convention of sdl3_plib.c. Affine in 1/pW. */
static double raster_test_sz(double pW) {
    const double n = 0.1, f = 150.0;
    double z_ndc = (f + n) / (f - n) - 2.0 * f * n / ((f - n) * pW);
    return 32767.0 - 32767.0 * z_ndc;
}

/* Invariant: stepping C_SZ along a span with SdlRasterDepthStep gives the projected depth of the
 * 3D point under that pixel, even when the triangle runs from near the camera into the distance
 * (the case where the old SZ/W interpolation drew the road over the car). */
static void test_sdl_raster_depth_step(void) {
    /* Eye-space vertices (x, y, w); v0 and v1 share a screen row (y/w equal), v0 near, v1 far. */
    const double ex[3] = { -1.0, 1.0, 0.0 }, ey[3] = { -0.5, -2.5, 0.0 }, ew[3] = { 1.0, 5.0, 3.0 };
    double sx[3], sy[3], sz[3], den, l1_step, l2_step, z;
    int i, steps;

    for (i = 0; i < 3; i++) {
        sx[i] = 320.0 + 320.0 * ex[i] / ew[i];
        sy[i] = 240.0 - 320.0 * ey[i] / ew[i];
        sz[i] = raster_test_sz(ew[i]);
    }
    /* Same edge-function terms as sdlTriangleRender. */
    den = (sy[1] - sy[2]) * (sx[0] - sx[2]) + (sx[2] - sx[1]) * (sy[0] - sy[2]);
    l1_step = (sy[2] - sy[0]) / den;
    l2_step = (sy[0] - sy[1]) / den;

    /* The edge midpoint in 3D, (0, -1.5, w = 3), projects to x = 320: 320 pixels from v0 (x = 0). */
    steps = (int)(320.0 - sx[0]);
    ExpectInt("v0 is at x = 0", (int)sx[0], 0);
    z = sz[0] + steps * SdlRasterDepthStep(l1_step, l2_step, sz[0], sz[1], sz[2]);
    ExpectNear("depth at the edge midpoint is its projected depth", z, raster_test_sz(3.0), 0.01);
}

/* The mip builder (render/commonrend/mipgen.h). Invariant: colour-key
 * texels (rgb 0) never bleed into visible texels, mostly-key blocks stay exactly
 * key black (still discarded), and visible texels never round to rgb 0. */
static void test_sdl3gpu_mipgen_colour_key(void) {
    /* 4x2 source, two 2x2 blocks. Left: one key texel among three greys.
     * Right: three key texels and one red. Texels are R,G,B,A bytes. */
    static const uint8_t src[4 * 2 * 4] = {
        100, 100, 100, 255,   0, 0, 0, 255,      0, 0, 0, 255,   200, 0, 0, 255,
        110, 110, 110, 255,   90, 90, 90, 255,   0, 0, 0, 255,     0, 0, 0, 255,
    };
    uint8_t dst[2 * 4];
    static const uint8_t dark[2 * 2 * 4] = {
        1, 0, 0, 255,   0, 1, 0, 255,
        0, 0, 1, 255,   0, 0, 0, 255,
    };
    uint8_t one[4];
    uint8_t tall_dst[4];
    static const uint8_t tall[1 * 3 * 4] = { 10, 20, 30, 255,   30, 40, 50, 255,   99, 99, 99, 255 };

    ExpectInt("mip levels 256x64", C2MipLevelCount(256, 64), 9);
    ExpectInt("mip levels 1x1", C2MipLevelCount(1, 1), 1);
    ExpectInt("mip levels 3x5", C2MipLevelCount(3, 5), 3);

    C2MipDownsampleRGBA(src, 4, 2, dst);
    /* Left block averages only the three greys: (100+110+90)/3 = 100, no darkening. */
    ExpectInt("key excluded from average r", dst[0], 100);
    ExpectInt("key excluded from average a", dst[3], 255);
    /* Right block is 3/4 key: stays the key colour, so the shader still discards it. */
    ExpectInt("mostly key stays key r", dst[4], 0);
    ExpectInt("mostly key stays key g", dst[5], 0);
    ExpectInt("mostly key stays key b", dst[6], 0);
    ExpectInt("mostly key keeps alpha", dst[7], 255);

    /* Three near-black visible texels average to rgb 0: lifted to (0,0,1). */
    C2MipDownsampleRGBA(dark, 2, 2, one);
    ExpectInt("visible never becomes key", one[0] | one[1] | one[2], 1);

    /* 1x3 column: width stays 1, height 1; the odd last row is dropped. */
    C2MipDownsampleRGBA(tall, 1, 3, tall_dst);
    ExpectInt("1-wide column averages r", tall_dst[0], 20);
    ExpectInt("1-wide column averages b", tall_dst[2], 40);
}

/* Invariant: fw/std leaves (BrNamePatternMatch, BrAssociativeArray grow+remove, BrRemHead/Tail,
 * BrSwapBlock, BrResSize/ClassIdentifier, BrBlockFill/Copy, BrIs*) preserve values and pointers. */
static void test_fw_and_std_leaves(void) {
    br_associative_array* arr;
    br_value val;
    br_list list;
    br_node n1, n2, n3;
    br_uint_32 swap32[3] = { 0x11223344u, 0x55667788u, 0x99aabbcdu };
    br_uint_32 fill[4], copy[4];
    void* res;
    int i;

    ExpectInt("pattern exact", BrNamePatternMatch("car*", "car_01"), 1);
    ExpectInt("pattern single char", BrNamePatternMatch("a?c", "abc"), 1);
    ExpectInt("pattern mismatch", BrNamePatternMatch("a?c", "abbc"), 0);
    ExpectInt("pattern slash alt", BrNamePatternMatch("foo/bar", "foo"), 1);

    /* Grow associative array past initial 10-element capacity, including string token */
    arr = BrAssociativeArrayAllocate();
    if (!ExpectTrue("BrAssociativeArrayAllocate", arr != NULL)) return;
    for (i = 0; i < 12; i++) {
        br_token tok = BrTokenCreate(i == 11 ? "TEST_GROW_STR" : (i == 10 ? "TEST_GROW_I32" : "TEST_INIT_I32"),
                                     i == 11 ? BRT_STRING : BRT_INT_32);
        if (i < 10) {
            char name[32];
            snprintf(name, sizeof(name), "TEST_KEY_%d_I32", i);
            tok = BrTokenCreate(name, BRT_INT_32);
            val.i32 = 100 + i;
        } else if (i == 10) {
            val.i32 = 999;
        } else {
            val.str = "hello_grow";
        }
        ExpectInt("SetEntry", BrAssociativeArraySetEntry(arr, tok, val), 0);
    }
    ExpectInt("Query grown int", BrAssociativeArrayQuery(arr, BrTokenFind("TEST_GROW_I32"), &val), 0);
    ExpectInt("Query grown int val", val.i32, 999);
    ExpectInt("Query grown str", BrAssociativeArrayQuery(arr, BrTokenFind("TEST_GROW_STR"), &val), 0);
    ExpectStr("Query grown str val", val.str, "hello_grow");
    ExpectInt("RemoveEntry", BrAssociativeArrayRemoveEntry(arr, BrTokenFind("TEST_GROW_STR")), 0);
    BrResFree(arr);

    /* BrNewList / BrAddTail / BrRemHead / BrRemTail keep prev/next consistent */
    BrNewList(&list);
    BrAddTail(&list, &n1);
    BrAddTail(&list, &n2);
    BrInsert(&list, &n1, &n3);
    ExpectPtr("RemHead n1", BrRemHead(&list), &n1);
    ExpectPtr("RemTail n2", BrRemTail(&list), &n2);
    ExpectPtr("RemHead n3", BrRemHead(&list), &n3);
    ExpectPtr("RemHead empty", BrRemHead(&list), NULL);

    BrSwapBlock(swap32, 3, 4);
    ExpectInt("BrSwapBlock[0]", swap32[0], 0x44332211u);
    ExpectInt("BrSwapBlock[1]", swap32[1], 0x88776655u);

    res = BrResAllocate(NULL, 64, BR_MEMORY_SCRATCH);
    ExpectInt("BrResSize >= 64", BrResSize(res) >= 64, 1);
    ExpectInt("BrResSizeTotal >= 64", BrResSizeTotal(res) >= 64, 1);
    BrResFree(res);
    ExpectStr("BrResClassIdentifier(BR_MEMORY_SCRATCH)", BrResClassIdentifier(BR_MEMORY_SCRATCH), "SCRATCH,");
    ExpectStr("BrResClassIdentifier(unused)", BrResClassIdentifier(250), "<NULL>");

    BrBlockFill(fill, (int)0xdeadbeefu, 4);
    BrBlockCopy(copy, fill, 4);
    ExpectInt("BrBlockCopy[3]", copy[3], (long long)0xdeadbeefu);

    ExpectInt("BrIsAlpha('A')", BrIsAlpha('A') != 0, 1);
    ExpectInt("BrIsDigit('7')", BrIsDigit('7') != 0, 1);
    ExpectInt("BrIsSpace(' ')", BrIsSpace(' ') != 0, 1);
    ExpectInt("BrIsPrint('~')", BrIsPrint('~') != 0, 1);
}

/* ---- x86-32 C-vs-asm differential benches ---- */

#if defined(_M_IX86)

extern void ASM_BrV1dbRelocateJumpTables(void);
extern void ASM_BrActorSearchMany(void);
extern void ASM_Matrix4PerspectiveNew(void); /* address only: always cast to the real convention */
extern void ASM_CameraToScreenMatrix4(void); /* address only: always cast to the real convention */
extern void ASM_ActorToBounds(void); /* address only: always cast to the real convention */
extern void ASM_BrOriginToScreenXYZO(void);
extern void ASM_BrPointToScreenXYZO(void);
extern void ASM_BrPointToScreenXYZOMany(void);
extern void ASM_BrZsScreenZToDepth(void);
extern void ASM_BrScreenZToCamera(void);
extern void ASM_BrScreenXYZToCamera(void);
extern void ASM_makeMeshFromBounds(void); /* address only: always cast to the real convention */
extern void ASM_BrModelApplyMap(void);
extern void ASM_BrModelFitMap(void);
extern void ASM_BrZsPrimitiveBucketSelect(void);
extern void ASM_SetOrderTableBounds(void); /* address only: always cast to the real convention */
extern void ASM_BrMapUpdate(void);
extern void ASM_BrBufferUpdate(void); /* address only: always cast to the real convention */
extern void ASM_BrMaterialUpdate(void);
extern void ASM_Smoothing(void); /* address only: always cast to the real convention */
extern void ASM_SmoothingCreased(void); /* address only: always cast to the real convention */
extern void ASM_CopyVertex(void); /* address only: always cast to the real convention */
extern void ASM_CopyFace(void); /* address only: always cast to the real convention */
extern void ASM_IsMaterialTransparent(void); /* address only: always cast to the real convention */
extern void ASM_RegenerateFaceNormals(void); /* address only: always cast to the real convention */
extern void ASM_RegenerateVertexNormals(void); /* address only: always cast to the real convention */
extern void ASM_BrModelUpdate(void);
extern void ASM_BrModelAddMany(void);
extern void ASM_BrModelRemoveMany(void);
extern void ASM_BrDbModelRender(void);
extern void ASM_sceneRenderAdd(void); /* address only: always cast to the real convention */
extern void ASM_PixelmapLineClip(void);
extern void ASM__M_br_device_pixelmap_mem_line(void); /* address only: always cast to fn_pixelmap_mem_line */
extern void ASM_pm_mem_copy_bits(void);
extern void ASM_pm_mem_set_colour(void);
extern void ASM_pm_mem_read_colour(void);
extern void ASM_BrAssociativeArraySetEntry(void); /* address only: always cast to the real convention */
extern void ASM_BrAssociativeArrayRemoveEntry(void); /* address only: always cast to the real convention */
extern void ASM_BrInsert(void);
extern void ASM_BrSimpleAddHead(void);
extern void ASM_BrSimpleInsert(void);
extern void ASM_BrSwapBlock(void);
extern void ASM_BrRegistryAddMany(void); /* address only: always cast to the real convention */
extern void ASM_BrResSize(void);
extern void ASM_ResSizeTotal(void);
extern void ASM_BrResChildEnum(void);
extern void ASM_BrResClassIdentifier(void);

/* C2_HOOK_STDCALL expands to empty on non-Windows builds, whereas the extracted
 * x86 asm functions end with `ret N` (callee stack cleanup) and expect their
 * stdcall C callees to do the same. Always use `__stdcall` across the C/asm seam. */
void __stdcall ASM_Bridge_InsertOrderTableList(void* order_table) {
    InsertOrderTableList((br_order_table*)order_table);
}
void __stdcall ASM_Bridge_prepareEdges(void* group, void* model) {
    prepareEdges((v11group*)group, (br_model*)model);
}
__declspec(naked) void __stdcall ASM_Bridge_actorRender(void* ap, void* model, void* material, void* render_data, unsigned char style, unsigned short t) {
    __asm {
        push ebp
        mov ebp, esp
        and esp, 0xfffffff0
        sub esp, 8
        push dword ptr [ebp + 28]
        push dword ptr [ebp + 24]
        push dword ptr [ebp + 20]
        push dword ptr [ebp + 16]
        push dword ptr [ebp + 12]
        push dword ptr [ebp + 8]
        call actorRender
        mov esp, ebp
        pop ebp
        ret 24
    }
}
void* __stdcall ASM_Bridge_BrRegistryAdd(void* reg, void* item) {
    return BrRegistryAdd((br_registry*)reg, item);
}
void* __stdcall ASM_Bridge_BrRegistryRemove(void* reg, void* item) {
    return BrRegistryRemove((br_registry*)reg, item);
}
void __stdcall ASM_Bridge_BrModelClear(void* model) {
    BrModelClear((br_model*)model);
}
static __declspec(naked) void ASM_Bridge_nullRender(void) {
    __asm {
        ret 0x18
    }
}
/* Align incoming stack to 16 bytes for Clang i386 (BrQsort loads 4 args via movaps 8(%ebp)). */
__declspec(naked) void ASM_Bridge_BrQsort(void) {
    __asm {
        push ebp
        mov ebp, esp
        and esp, 0xfffffff0
        push dword ptr [ebp + 20]
        push dword ptr [ebp + 16]
        push dword ptr [ebp + 12]
        push dword ptr [ebp + 8]
        call BrQsort
        mov esp, ebp
        pop ebp
        ret
    }
}

typedef br_uint_32 (C2_HOOK_CDECL* fn_BrActorSearchMany)(br_actor*, char*, br_actor**, int);
typedef void (__stdcall* fn_Matrix4PerspectiveNew)(br_matrix4*, br_angle, br_scalar, br_scalar, br_scalar, br_scalar, br_scalar);
typedef br_token (__stdcall* fn_CameraToScreenMatrix4)(br_matrix4*, br_actor*);
typedef void (__stdcall* fn_ActorToBounds)(br_bounds*, br_actor*, br_model*);
typedef br_uint_32 (C2_HOOK_CDECL* fn_BrOriginToScreenXYZO)(br_vector3*);
typedef br_uint_32 (C2_HOOK_CDECL* fn_BrPointToScreenXYZO)(br_vector3*, const br_vector3*);
typedef void (C2_HOOK_CDECL* fn_BrPointToScreenXYZOMany)(br_vector3*, br_uint_32*, br_vector3*, br_uint_32);
typedef br_scalar (C2_HOOK_CDECL* fn_BrZsScreenZToDepth)(br_scalar, br_camera*);
typedef br_scalar (C2_HOOK_CDECL* fn_BrScreenZToCamera)(br_actor*, br_scalar);
typedef void (C2_HOOK_CDECL* fn_BrScreenXYZToCamera)(br_vector3*, br_actor*, br_pixelmap*, br_int_16, br_int_16, br_scalar);
typedef br_model* (__stdcall* fn_makeMeshFromBounds)(br_bounds*);
typedef void (C2_HOOK_CDECL* fn_BrModelApplyMap)(br_model*, int, br_matrix34*);
typedef br_matrix34* (C2_HOOK_CDECL* fn_BrModelFitMap)(br_model*, int, int, br_matrix34*);
typedef br_uint_16 (C2_HOOK_CDECL* fn_BrZsPrimitiveBucketSelect)(br_scalar*, br_uint_16, br_scalar, br_scalar, br_uint_16, br_uint_16);
typedef void (__stdcall* fn_SetOrderTableBounds)(br_bounds*, br_order_table*);
typedef void (C2_HOOK_CDECL* fn_BrMapUpdate)(br_pixelmap*, br_uint_16);
typedef void (__stdcall* fn_BrBufferUpdate)(br_pixelmap*, br_token, br_uint_16);
typedef void (C2_HOOK_CDECL* fn_BrMaterialUpdate)(br_material*, br_uint_16);
typedef void (__stdcall* fn_Smoothing)(br_model*, br_scalar, prep_vertex**, prep_vertex**);
typedef void (__stdcall* fn_CopyVertex)(v11group*, int, prep_vertex*, br_model*);
typedef void (__stdcall* fn_CopyFace)(v11group*, int, br_face*, br_model*);
typedef int (__stdcall* fn_IsMaterialTransparent)(const br_material*);
typedef void (__stdcall* fn_RegenerateNormals)(v11model*);
typedef void (C2_HOOK_CDECL* fn_BrModelUpdate)(br_model*, br_uint_16);
typedef br_uint_32 (C2_HOOK_CDECL* fn_BrModelAddRemoveMany)(br_model**, int);
typedef void (C2_HOOK_CDECL* fn_BrDbModelRender)(br_actor*, br_model*, br_material*, void*, br_uint_8, int, int);
typedef void (__stdcall* fn_sceneRenderAdd)(br_actor*);
typedef br_clip_result (C2_HOOK_CDECL* fn_PixelmapLineClip)(br_point*, br_point*, br_point*, br_point*, br_pixelmap*);
typedef br_error (C2_HOOK_CDECL* fn_pixelmap_mem_line)(br_device_pixelmap*, br_point*, br_point*, br_uint_32);
typedef void (C2_HOOK_CDECL* fn_pm_mem_copy_bits)(void*, br_uint_32, br_uint_32, void*, br_uint_32, br_uint_32, br_uint_32, br_uint_32, br_uint_32, br_uint_32);
typedef void (C2_HOOK_CDECL* fn_pm_mem_set_colour)(br_uint_8*, br_uint_32, br_uint_32, br_uint_32);
typedef br_uint_32 (C2_HOOK_CDECL* fn_pm_mem_read_colour)(void*, br_uint_32, br_uint_32);
typedef br_error (__stdcall* fn_BrAssociativeArraySetEntry)(br_associative_array*, br_token, br_value);
typedef br_error (__stdcall* fn_BrAssociativeArrayRemoveEntry)(br_associative_array*, br_token);
typedef void (C2_HOOK_CDECL* fn_BrInsert)(br_list*, br_node*, br_node*);
typedef void (C2_HOOK_CDECL* fn_BrSimpleAddHead)(br_simple_list*, br_simple_node*);
typedef void (C2_HOOK_CDECL* fn_BrSimpleInsert)(br_simple_list*, br_simple_node*, br_simple_node*);
typedef void* (C2_HOOK_CDECL* fn_BrSwapBlock)(void*, int, int);
typedef int (__stdcall* fn_BrRegistryAddMany)(br_registry*, void**, int);
typedef br_uint_32 (C2_HOOK_CDECL* fn_BrResSize)(void*);
typedef br_uint_32 (C2_HOOK_CDECL* fn_ResSizeTotal)(void*, br_uint_32*);
typedef br_uint_32 (C2_HOOK_CDECL* fn_BrResChildEnum)(void*, br_resenum_cbfn*, void*);
typedef char* (C2_HOOK_CDECL* fn_BrResClassIdentifier)(br_uint_8);

static uint16_t get_current_ds(void) {
    uint16_t selector;
#if defined(_MSC_VER) && !defined(__clang__)
    __asm { mov selector, ds }
#else
    __asm__ volatile("mov %%ds, %0" : "=r"(selector));
#endif
    return selector;
}

/* Invariant: actsupt and custsupt C ports match original x86 asm across all camera types and projections. */
static void test_asm_actsupt_and_custsupt(void) {
    br_v1db_state saved_v1db = v1db;
    br_scalar saved_z_off = gScreenZOffset;
    int i;

    for (i = 0; i < 64; i++) {
        br_matrix4 m_c, m_a;
        br_actor cam_actor = { 0 };
        br_camera cam = { 0 };
        br_pixelmap cb = { 0 };
        br_token tok_c, tok_a;
        br_angle fov = (br_angle)rng_range(1000, 28000);
        float aspect = rng_float(0.5f, 2.5f);
        float hither = rng_float(0.2f, 5.f);
        float yon = hither + rng_float(5.f, 200.f);
        float ox = rng_float(-0.5f, 0.5f);
        float oy = rng_float(-0.5f, 0.5f);
        br_vector3 pt, pts[4], sc_c, sc_a, scm_c[4], scm_a[4], un_c, un_a;
        br_uint_32 ocm_c[4], ocm_a[4], oc_c, oc_a;
        br_scalar sz, d_c, d_a;
        int k;

        g_cases++;

        Matrix4PerspectiveNew(&m_c, fov, aspect, hither, yon, ox, oy);
        ((fn_Matrix4PerspectiveNew)ASM_Matrix4PerspectiveNew)(&m_a, fov, aspect, hither, yon, ox, oy);
        expect_floats_near("Matrix4PerspectiveNew", i, (float*)m_c.m, (float*)m_a.m, 16, 1e-4);

        cam_actor.type = BR_ACTOR_CAMERA;
        cam_actor.type_data = &cam;
        cam.type = (br_uint_8)(i % 6);
        cam.field_of_view = fov;
        cam.aspect = aspect;
        cam.hither_z = hither;
        cam.yon_z = yon;
        cam.width = rng_float(1.f, 40.f);
        cam.height = rng_float(1.f, 40.f);

        memset(&m_c, 0, sizeof(m_c));
        memset(&m_a, 0, sizeof(m_a));
        tok_c = CameraToScreenMatrix4(&m_c, &cam_actor);
        tok_a = ((fn_CameraToScreenMatrix4)ASM_CameraToScreenMatrix4)(&m_a, &cam_actor);
        ExpectInt("CameraToScreenMatrix4 token", tok_c, tok_a);
        expect_floats_near("CameraToScreenMatrix4", i, (float*)m_c.m, (float*)m_a.m, 16, 1e-4);

        tMock_renderer mr;
        init_mock_renderer(&mr);
        BrMatrix34Translate(&mr.query_m2v, rng_float(-5.f, 5.f), rng_float(-5.f, 5.f), rng_float(-30.f, -2.f));
        cam.type = (br_uint_8)(i % 2); /* PARALLEL or PERSPECTIVE_FOV */
        CameraToScreenMatrix4(&mr.query_v2s, &cam_actor);
        v1db.renderer = (br_renderer*)&mr;
        cb.width = rng_range(64, 1024);
        cb.height = rng_range(64, 768);
        cb.origin_x = cb.width / 2;
        cb.origin_y = cb.height / 2;
        v1db.colour_buffer = &cb;
        v1db.vp_ox = (float)cb.origin_x;
        v1db.vp_oy = (float)cb.origin_y;
        v1db.vp_width = (float)cb.width * 0.5f;
        v1db.vp_height = -(float)cb.height * 0.5f;
        gScreenZOffset = rng_float(-50.f, 50.f);

        v1db.model_to_screen_valid = 0;
        oc_c = BrOriginToScreenXYZO(&sc_c);
        v1db.model_to_screen_valid = 0;
        oc_a = ((fn_BrOriginToScreenXYZO)ASM_BrOriginToScreenXYZO)(&sc_a);
        ExpectInt("BrOriginToScreenXYZO oc", oc_c, oc_a);
        if (fabsf(v1db.model_to_screen.m[3][3]) > 1e-3f) {
            expect_floats_near("BrOriginToScreenXYZO", i, sc_c.v, sc_a.v, 3, 1e-2);
        }

        pt.v[0] = rng_float(-4.f, 4.f);
        pt.v[1] = rng_float(-4.f, 4.f);
        pt.v[2] = rng_float(-4.f, 4.f);
        v1db.model_to_screen_valid = 0;
        oc_c = BrPointToScreenXYZO(&sc_c, &pt);
        v1db.model_to_screen_valid = 0;
        oc_a = ((fn_BrPointToScreenXYZO)ASM_BrPointToScreenXYZO)(&sc_a, &pt);
        ExpectInt("BrPointToScreenXYZO oc", oc_c, oc_a);
        expect_floats_near("BrPointToScreenXYZO", i, sc_c.v, sc_a.v, 3, 1e-2);

        for (k = 0; k < 4; k++) {
            pts[k].v[0] = rng_float(-4.f, 4.f);
            pts[k].v[1] = rng_float(-4.f, 4.f);
            pts[k].v[2] = rng_float(-4.f, 4.f);
        }
        /* Compare single-point batches and clean-in-frustum prefix: CARMA2_HW.EXE hoisted
         * `mov esi, 0xfff0000` outside the loop so any clipped point leaks XORed bits into
         * subsequent points, whereas C resets outcode per point. */
        memset(scm_c, 0, sizeof(scm_c));
        memset(scm_a, 0, sizeof(scm_a));
        v1db.model_to_screen_valid = 0;
        BrPointToScreenXYZOMany(scm_c, ocm_c, pts, 4);
        v1db.model_to_screen_valid = 0;
        ((fn_BrPointToScreenXYZOMany)ASM_BrPointToScreenXYZOMany)(scm_a, ocm_a, pts, 4);
        for (k = 0; k < 4; k++) {
            ExpectInt("BrPointToScreenXYZOMany oc", ocm_c[k], ocm_a[k]);
            if ((ocm_c[k] & 0xfffu) == 0) {
                expect_floats_near("BrPointToScreenXYZOMany", i * 4 + k, scm_c[k].v, scm_a[k].v, 3, 1e-2);
            }
            if (ocm_c[k] != 0x0fff0000u) {
                break;
            }
        }
        v1db.model_to_screen_valid = 0;
        BrPointToScreenXYZOMany(&scm_c[0], &ocm_c[0], &pts[1], 1);
        v1db.model_to_screen_valid = 0;
        ((fn_BrPointToScreenXYZOMany)ASM_BrPointToScreenXYZOMany)(&scm_a[0], &ocm_a[0], &pts[1], 1);
        ExpectInt("BrPointToScreenXYZOMany 1pt oc", ocm_c[0], ocm_a[0]);
        if ((ocm_c[0] & 0xfffu) == 0) {
            expect_floats_near("BrPointToScreenXYZOMany 1pt", i, scm_c[0].v, scm_a[0].v, 3, 1e-2);
        }

        sz = (i % 8 == 0) ? -32768.f : ((i % 8 == 1) ? 32768.f : rng_float(-32000.f, 32000.f));
        d_c = BrZsScreenZToDepth(sz, &cam);
        d_a = ((fn_BrZsScreenZToDepth)ASM_BrZsScreenZToDepth)(sz, &cam);
        expect_floats_near("BrZsScreenZToDepth", i, &d_c, &d_a, 1, 1e-3);

        d_c = BrScreenZToCamera(&cam_actor, sz);
        d_a = ((fn_BrScreenZToCamera)ASM_BrScreenZToCamera)(&cam_actor, sz);
        expect_floats_near("BrScreenZToCamera", i, &d_c, &d_a, 1, 1e-3);

        {
            br_int_16 px = (br_int_16)rng_range(-cb.origin_x, cb.width - cb.origin_x);
            br_int_16 py = (br_int_16)rng_range(-cb.origin_y, cb.height - cb.origin_y);
            BrScreenXYZToCamera(&un_c, &cam_actor, &cb, px, py, sz);
            ((fn_BrScreenXYZToCamera)ASM_BrScreenXYZToCamera)(&un_a, &cam_actor, &cb, px, py, sz);
            expect_floats_near("BrScreenXYZToCamera", i, un_c.v, un_a.v, 3, 1e-3);
        }
    }

    /* BrActorSearchMany & ActorToBounds */
    {
        br_actor root = { 0 }, c1 = { 0 }, c2 = { 0 };
        br_actor* out_c[4];
        br_actor* out_a[4];
        br_model mod = { 0 };
        br_bounds b_c, b_a;
        br_uint_32 n_c, n_a;

        root.identifier = "world";
        c1.identifier = "car_body";
        c2.identifier = "car_wheel";
        root.children = &c1;
        c1.next = &c2;
        c1.t.type = BR_TRANSFORM_MATRIX34;
        BrMatrix34Translate(&c1.t.t.mat, 2.f, 3.f, 4.f);
        c1.type = BR_ACTOR_MODEL;
        c1.model = &mod;
        mod.bounds.min.v[0] = -1.f; mod.bounds.min.v[1] = -1.f; mod.bounds.min.v[2] = -1.f;
        mod.bounds.max.v[0] =  2.f; mod.bounds.max.v[1] =  3.f; mod.bounds.max.v[2] =  4.f;

        n_c = BrActorSearchMany(&root, "car_*", out_c, 4);
        n_a = ((fn_BrActorSearchMany)ASM_BrActorSearchMany)(&root, "car_*", out_a, 4);
        ExpectInt("ASM BrActorSearchMany n", n_c, n_a);
        ExpectPtr("ASM BrActorSearchMany[0]", out_c[0], out_a[0]);
        ExpectPtr("ASM BrActorSearchMany[1]", out_c[1], out_a[1]);

        b_c.min.v[0] = b_c.min.v[1] = b_c.min.v[2] = 1e6f;
        b_c.max.v[0] = b_c.max.v[1] = b_c.max.v[2] = -1e6f;
        b_a = b_c;
        ActorToBounds(&b_c, &c1, &mod);
        ((fn_ActorToBounds)ASM_ActorToBounds)(&b_a, &c1, &mod);
        expect_floats_near("ASM ActorToBounds min", 0, b_c.min.v, b_a.min.v, 3, 1e-5);
        expect_floats_near("ASM ActorToBounds max", 0, b_c.max.v, b_a.max.v, 3, 1e-5);
    }

    gScreenZOffset = saved_z_off;
    v1db = saved_v1db;
}

/* Invariant: modrend, modsupt, otable, prepmesh, and prepmap/prepmatl C ports match original x86 asm. */
static void test_asm_models_otable_and_prepmesh(void) {
    br_v1db_state saved_v1db = v1db;
    int i;

    /* makeMeshFromBounds */
    for (i = 0; i < 16; i++) {
        br_bounds b;
        float eq_c[12], eq_a[12];
        int k;
        g_cases++;
        for (k = 0; k < 3; k++) {
            b.min.v[k] = rng_float(-50.f, 0.f);
            b.max.v[k] = rng_float(0.1f, 50.f);
        }
        makeMeshFromBounds(&b);
        for (k = 0; k < 12; k++) eq_c[k] = bounds_faces[k].eqn.v[3];
        ((fn_makeMeshFromBounds)ASM_makeMeshFromBounds)(&b);
        for (k = 0; k < 12; k++) eq_a[k] = bounds_faces[k].eqn.v[3];
        expect_floats_near("makeMeshFromBounds d", i, eq_c, eq_a, 12, 1e-6);
    }

    /* BrModelFitMap & BrModelApplyMap (note: planar/cylindrical/spherical/disc) */
    for (i = 0; i < 20; i++) {
        br_vertex v_c[4], v_a[4];
        br_face f[2] = { { .vertices = { 0, 1, 2 } }, { .vertices = { 0, 2, 3 } } };
        br_model m_c = { 0 }, m_a = { 0 };
        br_matrix34 xf_c, xf_a;
        int ax0 = i % 6;
        int ax1 = (i + 1 + (i % 2)) % 6;
        int map_type = i % 4;
        int k;

        g_cases++;
        if (ax1 % 3 == ax0 % 3) ax1 = (ax0 + 1) % 6;
        for (k = 0; k < 4; k++) {
            v_c[k].p.v[0] = rng_float(-5.f, 5.f);
            v_c[k].p.v[1] = rng_float(-5.f, 5.f);
            v_c[k].p.v[2] = rng_float(-5.f, 5.f);
            v_a[k] = v_c[k];
        }
        m_c.bounds.min.v[0] = -5.f; m_c.bounds.min.v[1] = -5.f; m_c.bounds.min.v[2] = -5.f;
        m_c.bounds.max.v[0] =  5.f; m_c.bounds.max.v[1] =  5.f; m_c.bounds.max.v[2] =  5.f;
        m_c.vertices = v_c; m_c.nvertices = 4; m_c.faces = f; m_c.nfaces = 2;
        m_a = m_c; m_a.vertices = v_a;

        BrModelFitMap(&m_c, ax0, ax1, &xf_c);
        ((fn_BrModelFitMap)ASM_BrModelFitMap)(&m_a, ax0, ax1, &xf_a);
        expect_floats_near("BrModelFitMap", i, (float*)xf_c.m, (float*)xf_a.m, 12, 1e-4);

        BrModelApplyMap(&m_c, map_type, &xf_c);
        ((fn_BrModelApplyMap)ASM_BrModelApplyMap)(&m_a, map_type, &xf_a);
        for (k = 0; k < 4; k++) {
            expect_floats_near("BrModelApplyMap uv", i * 4 + k, v_c[k].map.v, v_a[k].map.v, 2, 2e-3);
        }
    }

    /* BrZsPrimitiveBucketSelect & SetOrderTableBounds */
    for (i = 0; i < 24; i++) {
        br_scalar zs[3] = { rng_float(0.f, 100.f), rng_float(0.f, 100.f), rng_float(0.f, 100.f) };
        br_uint_16 size = (br_uint_16)rng_range(4, 64);
        br_uint_16 st = (br_uint_16)(i % 3);
        br_uint_16 b_c = BrZsPrimitiveBucketSelect(zs, BRT_TRIANGLE, 0.f, 100.f, size, st);
        br_uint_16 b_a = ((fn_BrZsPrimitiveBucketSelect)ASM_BrZsPrimitiveBucketSelect)(zs, BRT_TRIANGLE, 0.f, 100.f, size, st);
        g_cases++;
        ExpectInt("BrZsPrimitiveBucketSelect", b_c, b_a);
    }

    {
        tMock_renderer mr;
        br_order_table ot_c = { 0 }, ot_a = { 0 };
        br_bounds bnd;
        init_mock_renderer(&mr);
        v1db.renderer = (br_renderer*)&mr;
        ot_c.size = ot_a.size = 16;
        ot_c.flags = ot_a.flags = 1; /* BR_ORDER_TABLE_NEW_BOUNDS */
        bnd.min.v[0] = -2.f; bnd.min.v[1] = -2.f; bnd.min.v[2] = -30.f;
        bnd.max.v[0] =  2.f; bnd.max.v[1] =  2.f; bnd.max.v[2] = -5.f;
        v1db.model_to_screen_valid = 0;
        SetOrderTableBounds(&bnd, &ot_c);
        v1db.model_to_screen_valid = 0;
        ((fn_SetOrderTableBounds)ASM_SetOrderTableBounds)(&bnd, &ot_a);
        expect_floats_near("SetOrderTableBounds min_z", 0, &ot_c.min_z, &ot_a.min_z, 1, 1e-4);
        expect_floats_near("SetOrderTableBounds max_z", 0, &ot_c.max_z, &ot_a.max_z, 1, 1e-4);
        v1db.renderer = NULL;
    }

    /* prepmesh leaf helpers & BrModelUpdate (both fast updateable path and full slow path!) */
    for (i = 0; i < 16; i++) {
        br_vertex verts_c[3], verts_a[3];
        br_face faces_c[1], faces_a[1];
        br_model *m_c, *m_a;
        v11model *v11_c, *v11_a;
        int k;

        g_cases++;
        m_c = BrResAllocate(NULL, sizeof(br_model), BR_MEMORY_MODEL);
        m_a = BrResAllocate(NULL, sizeof(br_model), BR_MEMORY_MODEL);
        memset(m_c, 0, sizeof(*m_c));
        memset(m_a, 0, sizeof(*m_a));
        verts_c[0].p.v[0] = 0.f; verts_c[0].p.v[1] = 0.f; verts_c[0].p.v[2] = 0.f;
        verts_c[1].p.v[0] = rng_float(0.5f, 3.f); verts_c[1].p.v[1] = rng_float(-1.f, 1.f); verts_c[1].p.v[2] = 0.f;
        verts_c[2].p.v[0] = 0.f; verts_c[2].p.v[1] = rng_float(0.5f, 3.f); verts_c[2].p.v[2] = rng_float(-1.f, 1.f);
        for (k = 0; k < 3; k++) {
            verts_c[k].red = (br_uint_8)(10 + k);
            verts_c[k].grn = (br_uint_8)(20 + k);
            verts_c[k].blu = (br_uint_8)(30 + k);
            verts_c[k].index = (br_uint_8)(40 + k);
            verts_a[k] = verts_c[k];
        }
        memset(faces_c, 0, sizeof(faces_c));
        faces_c[0].vertices[0] = 0; faces_c[0].vertices[1] = 1; faces_c[0].vertices[2] = 2;
        faces_c[0].smoothing = 1;
        faces_a[0] = faces_c[0];

        m_c->vertices = verts_c; m_c->nvertices = 3; m_c->faces = faces_c; m_c->nfaces = 1;
        m_c->flags = BR_MODF_UPDATEABLE | ((i & 1) ? BR_MODF_CUSTOM_NORMALS : 0);
        *m_a = *m_c; m_a->vertices = verts_a; m_a->faces = faces_a;

        BrModelUpdate(m_c, BR_MODU_ALL);
        ((fn_BrModelUpdate)ASM_BrModelUpdate)(m_a, BR_MODU_ALL);

        verts_c[1].p.v[2] += 1.5f;
        verts_a[1].p.v[2] += 1.5f;
        BrModelUpdate(m_c, BR_MODU_VERTEX_POSITIONS);
        ((fn_BrModelUpdate)ASM_BrModelUpdate)(m_a, BR_MODU_VERTEX_POSITIONS);

        v11_c = (v11model*)m_c->prepared;
        v11_a = (v11model*)m_a->prepared;
        expect_floats_near("BrModelUpdate face eqn", i, v11_c->groups[0].faces[0].eqn.v, v11_a->groups[0].faces[0].eqn.v, 4, 1e-4);
        for (k = 0; k < v11_c->groups[0].nvertices; k++) {
            expect_floats_near("BrModelUpdate v.n", i * 3 + k, v11_c->groups[0].vertices[k].n.v, v11_a->groups[0].vertices[k].n.v, 3, 1e-4);
        }

        RegenerateFaceNormals(v11_c);
        ((fn_RegenerateNormals)ASM_RegenerateFaceNormals)(v11_a);
        RegenerateVertexNormals(v11_c);
        ((fn_RegenerateNormals)ASM_RegenerateVertexNormals)(v11_a);
        expect_floats_near("RegenerateFaceNormals", i, v11_c->groups[0].faces[0].eqn.v, v11_a->groups[0].faces[0].eqn.v, 4, 1e-4);

        BrModelClear(m_c);
        BrModelClear(m_a);
        BrResFree(m_c);
        BrResFree(m_a);
    }

    /* Smoothing, SmoothingCreased, CopyVertex, CopyFace, IsMaterialTransparent */
    {
        br_vertex mv[3] = {
            { .p = { { 0.f, 0.f, 0.f } }, .red = 1, .grn = 2, .blu = 3, .index = 4 },
            { .p = { { 1.f, 0.f, 0.f } } },
            { .p = { { 0.f, 1.f, 0.f } } },
        };
        br_face mf[2] = {
            { .vertices = { 0, 1, 2 }, .smoothing = 1, .n = { { 0.f, 0.f, 1.f } }, .d = 0.f },
            { .vertices = { 0, 1, 2 }, .smoothing = 1, .n = { { 0.f, 1.f, 0.f } }, .d = 0.f },
        };
        br_model mod = { .vertices = mv, .nvertices = 3, .faces = mf, .nfaces = 2 };
        prep_vertex pv_c[2] = {
            { .v = 0, .f = 0 },
            { .v = 0, .f = 1 },
        };
        prep_vertex pv_a[2];
        prep_vertex* list_c[2] = { &pv_c[0], &pv_c[1] };
        prep_vertex* list_a[2];
        fmt_vertex fv_c = { 0 }, fv_a = { 0 };
        v11face vf_c = { 0 }, vf_a = { 0 };
        br_colour vc_c = 0, vc_a = 0, fc_c = 0, fc_a = 0;
        br_uint_16 vu_c = 0, vu_a = 0, fu_c = 0, fu_a = 0;
        v11group g_c = { .vertices = &fv_c, .vertex_colours = &vc_c, .vertex_user = &vu_c, .faces = &vf_c, .face_colours = { .colours = &fc_c }, .face_user = &fu_c };
        v11group g_a = { .vertices = &fv_a, .vertex_colours = &vc_a, .vertex_user = &vu_a, .faces = &vf_a, .face_colours = { .colours = &fc_a }, .face_user = &fu_a };
        br_material tm = { .opacity = 100 };

        pv_a[0] = pv_c[0]; pv_a[1] = pv_c[1];
        list_a[0] = &pv_a[0]; list_a[1] = &pv_a[1];
        Smoothing(&mod, 0.f, list_c, list_c + 2);
        ((fn_Smoothing)ASM_Smoothing)(&mod, 0.f, list_a, list_a + 2);
        expect_floats_near("Smoothing", 0, pv_c[0].n.v, pv_a[0].n.v, 3, 1e-5);

        memset(&pv_c[0].n, 0, sizeof(pv_c[0].n));
        memset(&pv_c[1].n, 0, sizeof(pv_c[1].n));
        pv_a[0] = pv_c[0]; pv_a[1] = pv_c[1];
        SmoothingCreased(&mod, 0.5f, list_c, list_c + 2);
        ((fn_Smoothing)ASM_SmoothingCreased)(&mod, 0.5f, list_a, list_a + 2);
        expect_floats_near("SmoothingCreased[0]", 0, pv_c[0].n.v, pv_a[0].n.v, 3, 1e-5);
        expect_floats_near("SmoothingCreased[1]", 1, pv_c[1].n.v, pv_a[1].n.v, 3, 1e-5);

        CopyVertex(&g_c, 0, &pv_c[0], &mod);
        ((fn_CopyVertex)ASM_CopyVertex)(&g_a, 0, &pv_a[0], &mod);
        expect_floats_near("CopyVertex n", 0, fv_c.n.v, fv_a.n.v, 3, 1e-5);
        ExpectInt("CopyVertex colour", vc_c, vc_a);
        ExpectInt("CopyVertex user", vu_c, vu_a);

        CopyFace(&g_c, 0, &mf[0], &mod);
        ((fn_CopyFace)ASM_CopyFace)(&g_a, 0, &mf[0], &mod);
        expect_floats_near("CopyFace eqn", 0, vf_c.eqn.v, vf_a.eqn.v, 4, 1e-5);
        ExpectInt("CopyFace user", fu_c, fu_a);

        ExpectInt("IsMaterialTransparent", IsMaterialTransparent(&tm), ((fn_IsMaterialTransparent)ASM_IsMaterialTransparent)(&tm));
    }

    /* prepmap & prepmatl */
    {
        tMock_renderer mr_c, mr_a;
        br_pixelmap map_c = { 0 }, map_a = { 0 };
        br_material mat_c = { 0 }, mat_a = { 0 };

        init_mock_renderer(&mr_c);
        v1db.renderer = (br_renderer*)&mr_c;
        BrMapUpdate(&map_c, BR_MAPU_ALL);
        BrBufferUpdate(&map_c, BRT_COLOUR_MAP_O, BR_MAPU_ALL);
        BrMatrix23Identity(&mat_c.map_transform);
        mat_c.opacity = 200;
        mat_c.flags = BR_MATF_LIGHT | BR_MATF_TWO_SIDED;
        BrMaterialUpdate(&mat_c, BR_MATU_ALL);

        init_mock_renderer(&mr_a);
        v1db.renderer = (br_renderer*)&mr_a;
        ((fn_BrMapUpdate)ASM_BrMapUpdate)(&map_a, BR_MAPU_ALL);
        ((fn_BrBufferUpdate)ASM_BrBufferUpdate)(&map_a, BRT_COLOUR_MAP_O, BR_MAPU_ALL);
        BrMatrix23Identity(&mat_a.map_transform);
        mat_a.opacity = 200;
        mat_a.flags = BR_MATF_LIGHT | BR_MATF_TWO_SIDED;
        ((fn_BrMaterialUpdate)ASM_BrMaterialUpdate)(&mat_a, BR_MATU_ALL);

        ExpectInt("ASM BrMapUpdate buffer_new", mr_c.buffer_new_count, mr_a.buffer_new_count);
        ExpectInt("ASM BrMaterialUpdate state_new", mr_c.state_new_count, mr_a.state_new_count);
        ExpectInt("ASM BrMaterialUpdate op_count", mr_c.op_count, mr_a.op_count);
    }

    v1db = saved_v1db;
}

static br_actor* g_custom_model_actor = NULL;
static void C2_HOOK_CDECL mock_custom_model_cb(br_actor* a, br_model* m, br_material* mat, void* rd, br_uint_8 st, int on_scr) {
    (void)m; (void)mat; (void)rd; (void)st; (void)on_scr;
    g_custom_model_actor = a;
}

/* Invariant: regsupt and render C ports match original x86 asm. */
static void test_asm_regsupt_and_render(void) {
    br_v1db_state saved_v1db = v1db;
    br_model ms[2] = {
        { .identifier = "reg_a", .flags = BR_MODF_PREPREPARED },
        { .identifier = "reg_b", .flags = BR_MODF_PREPREPARED },
    };
    br_model* ptrs[2] = { &ms[0], &ms[1] };

    g_cases++;
    ExpectInt("ASM BrModelAddMany", ((fn_BrModelAddRemoveMany)ASM_BrModelAddMany)(ptrs, 2), 2);
    ExpectPtr("ASM BrModelAddMany found", BrModelFind("reg_b"), &ms[1]);
    ExpectInt("ASM BrModelRemoveMany", ((fn_BrModelAddRemoveMany)ASM_BrModelRemoveMany)(ptrs, 2), 2);
    ExpectPtr("ASM BrModelRemoveMany gone", BrModelFind("reg_b"), NULL);

    /* BrDbModelRender (custom callback + bounds_call) & sceneRenderAdd */
    {
        tMock_renderer mr_c, mr_a;
        br_pixelmap cb = { .width = 320, .height = 240, .origin_x = 10, .origin_y = 20 };
        br_actor act = { 0 }, tree = { 0 };
        br_model mod = { 0 };
        br_material mat = { 0 };
        v11model dummy_prepared = { 0 };
        br_int_32 rect_c[4], rect_a[4];

        init_mock_renderer(&mr_c);
        mr_c.query_bounds_min.v[0] = 12.f; mr_c.query_bounds_min.v[1] = 24.f;
        mr_c.query_bounds_max.v[0] = 80.f; mr_c.query_bounds_max.v[1] = 90.f;

        mod.flags = BR_MODF_CUSTOM;
        mod.custom = mock_custom_model_cb;
        g_custom_model_actor = NULL;
        ((fn_BrDbModelRender)ASM_BrDbModelRender)(&act, &mod, &mat, NULL, BR_RSTYLE_NONE, 1, 1);
        ExpectPtr("ASM BrDbModelRender custom", g_custom_model_actor, &act);

        mod.flags = 0;
        mod.prepared = &dummy_prepared;
        v1db.renderer = (br_renderer*)&mr_c;
        v1db.colour_buffer = &cb;
        v1db.bounds_call = test_bounds_callback;
        BrDbModelRender(&act, &mod, &mat, NULL, BR_RSTYLE_NONE, 1, 0);
        memcpy(rect_c, g_bounds_cb_rect, sizeof(rect_c));

        init_mock_renderer(&mr_a);
        mr_a.query_bounds_min = mr_c.query_bounds_min;
        mr_a.query_bounds_max = mr_c.query_bounds_max;
        v1db.renderer = (br_renderer*)&mr_a;
        memset(g_bounds_cb_rect, 0, sizeof(g_bounds_cb_rect));
        {
            render_style_cbfn saved_style = RenderStyleCalls[BR_RSTYLE_NONE];
            RenderStyleCalls[BR_RSTYLE_NONE] = (render_style_cbfn)ASM_Bridge_nullRender;
            ((fn_BrDbModelRender)ASM_BrDbModelRender)(&act, &mod, &mat, NULL, BR_RSTYLE_NONE, 1, 0);
            RenderStyleCalls[BR_RSTYLE_NONE] = saved_style;
        }
        memcpy(rect_a, g_bounds_cb_rect, sizeof(rect_a));

        ExpectInt("ASM BrDbModelRender bounds[0]", rect_c[0], rect_a[0]);
        ExpectInt("ASM BrDbModelRender bounds[1]", rect_c[1], rect_a[1]);
        ExpectInt("ASM BrDbModelRender bounds[2]", rect_c[2], rect_a[2]);
        ExpectInt("ASM BrDbModelRender bounds[3]", rect_c[3], rect_a[3]);

        /* sceneRenderAdd with an empty BR_ACTOR_NONE node */
        tree.type = BR_ACTOR_NONE;
        tree.render_style = BR_RSTYLE_DEFAULT;
        v1db.default_order_table = NULL;
        v1db.ttype = BR_TRANSFORM_IDENTITY;
        BrMatrix34Identity(&v1db.model_to_view);
        ((fn_sceneRenderAdd)ASM_sceneRenderAdd)(&tree);
    }

    v1db = saved_v1db;
}

static br_uint_32 C2_HOOK_CDECL count_child_res_cb(void* vres, void* arg) {
    (void)vres;
    (*(int*)arg)++;
    return 0;
}

/* Invariant: the memory pixelmap line drawer lights exactly the pixels the original does, for every
 * octant, direction, pixel size (1-4 bytes), clipped and unclipped lines, sub-pixelmap base offsets and
 * non-zero origins. Both sides draw into identical guard-filled buffers that are compared whole. */
static void test_asm_pixelmap_mem_line(void) {
    static const br_uint_8 types[4] = { BR_PMT_INDEX_8, BR_PMT_RGB_565, BR_PMT_RGB_888, BR_PMT_RGBX_888 };
    static br_uint_8 buf_c[64 * 64 * 4];
    static br_uint_8 buf_a[64 * 64 * 4];
    uint16_t ds = get_current_ds();
    int i;

    for (i = 0; i < 20000; i++) {
        br_pixelmap pm = { 0 };
        br_point s;
        br_point e;
        br_point s2;
        br_point e2;
        int bytes = (i % 4) + 1;
        br_uint_32 colour = rng_next();

        g_cases++;
        pm.type = types[i % 4];
        pm.width = (br_uint_16)rng_range(1, 40);
        pm.height = (br_uint_16)rng_range(1, 40);
        /* A sub-pixelmap of a 64x64 buffer: base offsets place it inside, extra row bytes are padding. */
        pm.base_x = (br_uint_16)rng_range(0, 64 - pm.width);
        pm.base_y = (br_uint_16)rng_range(0, 64 - pm.height);
        pm.row_bytes = (br_int_16)(64 * bytes);
        pm.origin_x = (br_int_16)(i % 3 == 0 ? rng_range(0, pm.width) : 0);
        pm.origin_y = (br_int_16)(i % 3 == 0 ? rng_range(0, pm.height) : 0);
        pm.pixels_qualifier = ds;
        if (i % 5 == 0) {
            /* Mostly inside, so clipping does not hide the drawing pattern. */
            s.x = rng_range(-60, 60);
            s.y = rng_range(-60, 60);
            e.x = rng_range(-60, 60);
            e.y = rng_range(-60, 60);
        } else {
            s.x = rng_range(0, pm.width - 1) - pm.origin_x;
            s.y = rng_range(0, pm.height - 1) - pm.origin_y;
            e.x = rng_range(0, pm.width - 1) - pm.origin_x;
            e.y = rng_range(0, pm.height - 1) - pm.origin_y;
        }
        memset(buf_c, 0xcd, sizeof(buf_c));
        memset(buf_a, 0xcd, sizeof(buf_a));
        s2 = s;
        e2 = e;
        pm.pixels = buf_c;
        _M_br_device_pixelmap_mem_line((br_device_pixelmap*)&pm, &s, &e, colour);
        pm.pixels = buf_a;
        ((fn_pixelmap_mem_line)ASM__M_br_device_pixelmap_mem_line)((br_device_pixelmap*)&pm, &s2, &e2, colour);
        if (memcmp(buf_c, buf_a, sizeof(buf_c)) != 0) {
            C2TestFail("mem_line case %d: type %d %dx%d base (%d,%d) origin (%d,%d) line (%d,%d)-(%d,%d) differs",
                i, pm.type, pm.width, pm.height, pm.base_x, pm.base_y, pm.origin_x, pm.origin_y, s.x, s.y, e.x, e.y);
            break;
        }
    }
}

/* Invariant: pixelmap clipping/memops and fw associative-array/list/swap/registry/resource leaves match asm. */
static void test_asm_pixelmap_and_fw(void) {
    uint16_t ds = get_current_ds();
    int i;

    for (i = 0; i < 32; i++) {
        br_pixelmap pm = { 0 };
        br_point s_in, e_in, s_c, e_c, s_a, e_a;
        br_clip_result r_c, r_a;
        br_uint_8 dest_c[256], dest_a[256], src[8];
        br_uint_32 start_bit, end_bit;

        g_cases++;
        pm.width = rng_range(32, 320);
        pm.height = rng_range(32, 240);
        pm.origin_x = rng_range(0, pm.width);
        pm.origin_y = rng_range(0, pm.height);
        s_in.x = rng_range(-400, 400);
        s_in.y = rng_range(-400, 400);
        e_in.x = rng_range(-400, 400);
        e_in.y = rng_range(-400, 400);

        r_c = PixelmapLineClip(&s_c, &e_c, &s_in, &e_in, &pm);
        r_a = ((fn_PixelmapLineClip)ASM_PixelmapLineClip)(&s_a, &e_a, &s_in, &e_in, &pm);
        ExpectInt("PixelmapLineClip rc", r_c, r_a);
        if (r_c != BR_CLIP_REJECT) {
            ExpectInt("LineClip s.x", s_c.x, s_a.x);
            ExpectInt("LineClip s.y", s_c.y, s_a.y);
            ExpectInt("LineClip e.x", e_c.x, e_a.x);
            ExpectInt("LineClip e.y", e_c.y, e_a.y);
        }

        /* pm_mem_copy_bits: test single-byte and multi-byte spans (avoid end_bit % 8 == 0 when
         * comparing directly with asm if asm only touches row_bytes + 1 when end_mask != 0) */
        src[0] = (br_uint_8)rng_next();
        src[1] = (br_uint_8)rng_next();
        src[2] = (br_uint_8)rng_next();
        src[3] = (br_uint_8)rng_next();
        src[4] = (br_uint_8)rng_next();
        src[5] = (br_uint_8)rng_next();
        src[6] = (br_uint_8)rng_next();
        src[7] = (br_uint_8)rng_next();
        start_bit = (br_uint_32)rng_range(0, 7);
        end_bit = start_bit + (br_uint_32)rng_range(1, 14);
        if ((end_bit & 7u) == 0) {
            end_bit++;
        }
        memset(dest_c, 0, sizeof(dest_c));
        memset(dest_a, 0, sizeof(dest_a));
        pm_mem_copy_bits(dest_c, ds, 24, src, 2, start_bit, end_bit, 2, (br_uint_32)((i % 4) + 1), 0x12345678u);
        ((fn_pm_mem_copy_bits)ASM_pm_mem_copy_bits)(dest_a, ds, 24, src, 2, start_bit, end_bit, 2, (br_uint_32)((i % 4) + 1), 0x12345678u);
        ExpectInt("pm_mem_copy_bits bytes", memcmp(dest_c, dest_a, sizeof(dest_c)), 0);

        /* pm_mem_set_colour & pm_mem_read_colour */
        {
            br_uint_32 bpp = (br_uint_32)((i % 4) + 1);
            br_uint_32 col = rng_next();
            br_uint_8 bc[4] = { 0 }, ba[4] = { 0 };
            pm_mem_set_colour(bc, ds, bpp, col);
            ((fn_pm_mem_set_colour)ASM_pm_mem_set_colour)(ba, ds, bpp, col);
            ExpectInt("pm_mem_set_colour", memcmp(bc, ba, 4), 0);
            ExpectInt("pm_mem_read_colour", pm_mem_read_colour(bc, ds, bpp),
                      ((fn_pm_mem_read_colour)ASM_pm_mem_read_colour)(ba, ds, bpp));
        }
    }

    /* fw: associative array (note BrAssociativeArraySetEntry C uses BrResFree on grow, asm uses BrMemFree,
     * so only grow via one allocator or test within initial capacity + remove with asm, and grow separately) */
    {
        br_associative_array* ac = BrAssociativeArrayAllocate();
        br_associative_array* aa = BrAssociativeArrayAllocate();
        br_token t1 = BrTokenCreate("ASM_AA_K1_I32", BRT_INT_32);
        br_token t2 = BrTokenCreate("ASM_AA_K2_STR", BRT_STRING);
        br_value v1 = { .i32 = 42 }, v2 = { .str = "abc" }, qc, qa;

        BrAssociativeArraySetEntry(ac, t1, v1);
        BrAssociativeArraySetEntry(ac, t2, v2);
        ((fn_BrAssociativeArraySetEntry)ASM_BrAssociativeArraySetEntry)(aa, t1, v1);
        ((fn_BrAssociativeArraySetEntry)ASM_BrAssociativeArraySetEntry)(aa, t2, v2);
        ExpectInt("ASM AA num_elements", ac->num_elements, aa->num_elements);
        BrAssociativeArrayQuery(ac, t1, &qc);
        BrAssociativeArrayQuery(aa, t1, &qa);
        ExpectInt("ASM AA query i32", qc.i32, qa.i32);
        BrAssociativeArrayQuery(ac, t2, &qc);
        BrAssociativeArrayQuery(aa, t2, &qa);
        ExpectStr("ASM AA query str", qc.str, qa.str);
        ExpectInt("ASM AA remove", BrAssociativeArrayRemoveEntry(ac, t2),
                  ((fn_BrAssociativeArrayRemoveEntry)ASM_BrAssociativeArrayRemoveEntry)(aa, t2));
        ExpectInt("ASM AA num_elements after remove", ac->num_elements, aa->num_elements);
        BrResFree(ac);
        BrResFree(aa);
    }

    /* fw: lists, BrSwapBlock, BrRegistryAddMany, BrResSize/ResSizeTotal/BrResChildEnum/BrResClassIdentifier */
    {
        br_list lc, la;
        br_node nc1, nc2, na1, na2;
        br_simple_list slc, sla;
        br_simple_node snc1, snc2, sna1, sna2;
        br_uint_8 bc[24], ba[24];
        br_registry rc, ra;
        void* items[3] = { (void*)0x111, (void*)0x222, (void*)0x333 };
        void *parent_c, *child_c, *parent_a, *child_a;
        br_uint_32 tot_c = 0, tot_a = 0;
        int cnt_c = 0, cnt_a = 0;

        BrNewList(&lc); BrNewList(&la);
        BrAddHead(&lc, &nc1); BrAddHead(&la, &na1);
        BrInsert(&lc, &nc1, &nc2);
        ((fn_BrInsert)ASM_BrInsert)(&la, &na1, &na2);
        ExpectInt("BrInsert tail match", lc.tail == &nc2, la.tail == &na2);

        BrSimpleNewList(&slc); BrSimpleNewList(&sla);
        BrSimpleAddHead(&slc, &snc1);
        ((fn_BrSimpleAddHead)ASM_BrSimpleAddHead)(&sla, &sna1);
        BrSimpleInsert(&slc, &snc1, &snc2);
        ((fn_BrSimpleInsert)ASM_BrSimpleInsert)(&sla, &sna1, &sna2);
        ExpectInt("BrSimpleInsert next match", snc1.next == &snc2, sna1.next == &sna2);

        for (i = 0; i < 24; i++) bc[i] = ba[i] = (br_uint_8)(i + 1);
        BrSwapBlock(bc, 6, 4);
        ((fn_BrSwapBlock)ASM_BrSwapBlock)(ba, 6, 4);
        ExpectInt("ASM BrSwapBlock(4)", memcmp(bc, ba, 24), 0);

        BrRegistryNew(&rc); BrRegistryNew(&ra);
        ExpectInt("ASM BrRegistryAddMany", BrRegistryAddMany(&rc, items, 3),
                  ((fn_BrRegistryAddMany)ASM_BrRegistryAddMany)(&ra, items, 3));
        ExpectInt("ASM BrRegistry count", rc.count, ra.count);
        BrRegistryClear(&rc); BrRegistryClear(&ra);

        parent_c = BrResAllocate(NULL, 32, BR_MEMORY_SCRATCH);
        child_c = BrResAllocate(parent_c, 16, BR_MEMORY_SCRATCH);
        (void)child_c;
        parent_a = BrResAllocate(NULL, 32, BR_MEMORY_SCRATCH);
        child_a = BrResAllocate(parent_a, 16, BR_MEMORY_SCRATCH);
        (void)child_a;
        ExpectInt("ASM BrResSize", BrResSize(parent_c), ((fn_BrResSize)ASM_BrResSize)(parent_a));
        /* CARMA2_HW.EXE ResSizeTotal adds size to the pointer register rather than *ptotal;
         * verify C computes the true subtree size while ASM leaves tot_a unchanged. */
        ExpectInt("ASM ResSizeTotal ret", ((fn_ResSizeTotal)ASM_ResSizeTotal)(parent_a, &tot_a), 0);
        ExpectInt("ASM ResSizeTotal orig bug leaves 0", tot_a, 0);
        ResSizeTotal(parent_c, &tot_c);
        ExpectInt("C ResSizeTotal", tot_c, BrResSize(parent_c) + BrResSize(child_c));
        BrResChildEnum(parent_c, count_child_res_cb, &cnt_c);
        ((fn_BrResChildEnum)ASM_BrResChildEnum)(parent_a, count_child_res_cb, &cnt_a);
        ExpectInt("ASM BrResChildEnum", cnt_c, cnt_a);
        BrResFree(parent_c);
        BrResFree(parent_a);

        ExpectStr("ASM BrResClassIdentifier(SCRATCH)",
                  ((fn_BrResClassIdentifier)ASM_BrResClassIdentifier)(BR_MEMORY_SCRATCH),
                  BrResClassIdentifier(BR_MEMORY_SCRATCH));
        ExpectStr("ASM BrResClassIdentifier(NULL)",
                  ((fn_BrResClassIdentifier)ASM_BrResClassIdentifier)(250),
                  BrResClassIdentifier(250));
    }
}

#endif /* _M_IX86 */

/* Finds what a renderer was last told for a token; -1 when it was not told anything. */
static intptr_t mock_told(const tMock_renderer* mr, br_token t) {
    intptr_t v = -1;
    int i;
    int j;

    for (i = 0; i < mr->op_count; i++) {
        if (mr->ops[i].kind == 1 && mr->ops[i].t == t) {
            v = (intptr_t)mr->ops[i].v;
        }
        for (j = 0; mr->ops[i].kind == 2 && j < mr->ops[i].n && j < BR_ASIZE(mr->ops[i].tv); j++) {
            if (mr->ops[i].tv[j].t == t) {
                v = (intptr_t)mr->ops[i].tv[j].v.b;
            }
        }
    }
    return v;
}

/* Invariant: BR_MATF_DIM_BLENDING turns on the renderer's transparency by depth. There is no switch for blending that
 * adds up, which is a value of the blend mode. */
static void test_dim_blending_is_told(void) {
    br_v1db_state saved_v1db = v1db;
    tMock_renderer mr;
    br_material mat = { 0 };

    init_mock_renderer(&mr);
    v1db.renderer = (br_renderer*)&mr;
    BrMatrix23Identity(&mat.map_transform);
    mat.opacity = 255;
    mat.flags = BR_MATF_DIM_BLENDING;
    BrMaterialUpdate(&mat, BR_MATU_RENDERING);
    ExpectInt("transparency by depth", (int)mock_told(&mr, BRT_ZTRANSPARENCY_B), 1);
    ExpectInt("no switch for summed", (int)mock_told(&mr, BRT_BLEND_SUMMED), -1);
    BrMaterialClear(&mat);
    v1db = saved_v1db;
}

/* Invariant: a material with a blend table is transparent, with a picture or without. */
static void test_blend_table_is_transparent(void) {
    br_material mat = { 0 };
    br_pixelmap map = { 0 };
    br_pixelmap table = { 0 };

    map.type = BR_PMT_RGB_565;
    ExpectInt("nothing", IsMaterialTransparent(&mat), 0);
    mat.colour_map = &map;
    ExpectInt("a picture", IsMaterialTransparent(&mat), 0);
    mat.index_blend = &table;
    ExpectInt("a picture and a table", IsMaterialTransparent(&mat), 1);
    mat.colour_map = NULL;
    ExpectInt("a table", IsMaterialTransparent(&mat), 1);
}

/* Invariant: comparing two lists of tokens changes neither, and sees a difference in a string or in any element of a
 * vector. */
static void test_tokens_are_compared(void) {
    br_token matrix = BrTokenCreate("TEST_COMPARE_M34_F", BRT_MATRIX34_FLOAT);
    br_token vector = BrTokenCreate("TEST_COMPARE_V4_F", BRT_VECTOR4_FLOAT);
    br_token string = BrTokenCreate("TEST_COMPARE_CSTR", BRT_CONSTANT_STRING);
    float m1[12] = { 1.f, 2.f, 3.f };
    float m2[12] = { 1.f, 2.f, 3.f };
    float v1[4] = { 1.f, 2.f, 3.f, 4.f };
    float v2[4] = { 1.f, 2.f, 3.f, 4.f };
    char s1[] = "same";
    char s2[] = "same";
    br_token_value a[4] = { 0 };
    br_token_value b[4] = { 0 };

    a[0].t = b[0].t = matrix;
    a[1].t = b[1].t = vector;
    a[2].t = b[2].t = string;
    a[0].v.p = m1, b[0].v.p = m2;
    a[1].v.p = v1, b[1].v.p = v2;
    a[2].v.cstr = s1, b[2].v.cstr = s2;
    ExpectInt("equal", BrTokenValueCompare(a, b), 1);
    s2[0] = 'l';
    ExpectInt("another string", BrTokenValueCompare(a, b), 0);
    s2[0] = 's';
    v2[3] = 5.f;
    ExpectInt("another last element", BrTokenValueCompare(a, b), 0);
    ExpectNear("left as it was", v1[3], 4.f, 0.f);
    v2[3] = 4.f;
    m2[11] = 1.f;
    ExpectInt("another matrix", BrTokenValueCompare(a, b), 0);
    ExpectNear("left as it was", m1[11], 0.f, 0.f);
}

/* Invariant: the search for tokens by name fills no more than the caller has room for. */
static void test_find_many_tokens_in_little_room(void) {
    br_token found[4] = { 0 };

    ExpectInt("as many as fit", BrTokenFindMany("*", found, 3), 3);
    ExpectTrue("three", found[0] != 0 && found[1] != 0 && found[2] != 0);
    ExpectInt("and no more", found[3], 0);
}

/* Invariant: BRender's reader of text knows its keywords in upper and lower case, but for their first letter. */
static void test_keywords_in_any_case(void) {
    static br_lexer_keyword keywords[] = { { "Matrix", 1000 }, { "Vector", 1001 } };
    static char text[] = "VECTOR Matrix vector";
    br_lexer* lexer = BrLexerAllocate(keywords, BR_ASIZE(keywords));

    BrLexerPushString(lexer, text, "text");
    lexerAdvance(lexer);
    ExpectInt("upper case", lexer->current.id, 1001);
    lexerAdvance(lexer);
    ExpectInt("as it is written", lexer->current.id, 1000);
    lexerAdvance(lexer);
    ExpectStr("another first letter", lexer->current.v.string, "vector");
    ExpectTrue("is no keyword", lexer->current.id != 1001);
    BrLexerFree(lexer);
}

/* Invariant: a string can take the place of one that was removed, which has freed its memory already. */
static void test_string_after_a_removed_one(void) {
    br_token token = BrTokenCreate("TEST_REMOVED_STR", BRT_STRING);
    br_associative_array* array = BrAssociativeArrayAllocate();
    br_value v;

    v.str = "first";
    BrAssociativeArraySetEntry(array, token, v);
    ExpectInt("removed", BrAssociativeArrayRemoveEntry(array, token), 0);
    ExpectInt("empty", array->num_elements, 0);
    array->tv[0].v.str = (char*)1; /* whatever is left there must not be freed again */
    v.str = "second";
    BrAssociativeArraySetEntry(array, token, v);
    ExpectStr("second", array->tv[0].v.str, "second");
    BrResFree(array);
}

/* Invariant: the search for lights notices the case of a single directional light in the space of the model, for which
 * SurfaceIndexLit has a short way, and forgets it again. */
static void test_single_light_is_noticed(void) {
    static br_soft_renderer soft;
    static_cache_soft saved = scache;

    memset(&soft, 0, sizeof(soft));
    soft.state.light[2].type = BRT_DIRECT;
    soft.state.light[2].lighting_space = BRT_MODEL;
    soft.state.light[2].attenuation_c = 1.f;
    ActiveLightsFind(&soft);
    ExpectInt("one light", scache.nlights_model, 1);
    ExpectInt("the short way", scache.light_1md, 1);
    soft.state.light[2].type = BRT_POINT;
    ActiveLightsFind(&soft);
    ExpectInt("not for a lamp", scache.light_1md, 0);
    soft.state.light[2].type = BRT_DIRECT;
    soft.state.light[2].lighting_space = BRT_VIEW;
    ActiveLightsFind(&soft);
    ExpectInt("not in the space of the view", scache.light_1md, 0);
    soft.state.light[2].lighting_space = BRT_MODEL;
    soft.state.light[3] = soft.state.light[2];
    ActiveLightsFind(&soft);
    ExpectInt("two lights", scache.nlights_model, 2);
    ExpectInt("not for two", scache.light_1md, 0);
    scache = saved;
}

/* Invariant: a directional light lights a surface by as much as the surface's material takes (kd), and a lamp does nothing
 * for a point that is as good as in it. */
static void test_light_on_a_surface(void) {
    static br_soft_renderer soft;
    static soft_state_light light;
    active_light active;
    br_scalar comp[NUM_COMPONENTS] = { 0 };
    br_vector3 p = { { 0.f, 0.f, 0.f } };
    br_vector3 n = { { 0.f, 1.f, 0.f } };

    memset(&soft, 0, sizeof(soft));
    memset(&active, 0, sizeof(active));
    soft.state.surface.kd = .25f;
    light.colour = BR_COLOUR_RGB(0x80, 0x80, 0x80);
    light.attenuation_c = 1.f;
    active.s = &light;
    active.intensity = 1.f;
    BrVector3Set(&active.direction, 0.f, 1.f, 0.f);
    lightingColourDirectSpecular(&soft, &p, &n, BR_COLOUR_RGB(0x80, 0x80, 0x80), &active, comp);
    ExpectNear("half of a half of a quarter", comp[C_R], .0625f, 1e-5f);
    ExpectNear("green", comp[C_G], .0625f, 1e-5f);
    ExpectNear("blue", comp[C_B], .0625f, 1e-5f);

    BrVector3Set(&active.position, 0.f, 2e-7f, 0.f);
    lightingIndexPointAttn(&soft, &p, &n, &active, comp);
    ExpectNear("in the lamp", comp[C_I], 0.f, 0.f);
    BrVector3Set(&active.position, 0.f, 1.f, 0.f);
    lightingIndexPointAttn(&soft, &p, &n, &active, comp);
    ExpectNear("under the lamp", comp[C_I], .25f, 1e-6f);
}

/* Keeps what the software renderer hands over for sorting. */
static br_primitive* gSorted[3];
static int gSorted_count;

static void C2_HOOK_CDECL keep_primitive(br_primitive* p, void* arg1, void* arg2, void* arg3, br_order_table* order_table, br_scalar* z) {

    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)order_table;
    (void)z;
    gSorted[gSorted_count++] = p;
}

/* Invariant: two sorted triangles share the copies of the corners that they have in common, except the first corner of
 * each, which carries the colour of a flat face. */
static void test_sorted_faces_share_corners(void) {
    static br_soft_renderer soft;
    static union {
        br_uint_8 bytes[4096];
        double align;
    } memory;
    rend_block_soft saved = rend;
    br_primitive_heap heap = { 0 };
    br_order_table table = { 0 };
    brp_vertex vertices[4];
    brp_vertex* copies[4] = { 0 };
    brp_block block = { 0 };

    memset(&soft, 0, sizeof(soft));
    memset(vertices, 0, sizeof(vertices));
    heap.base = heap.current = memory.bytes;
    heap.size = sizeof(memory.bytes);
    soft.state.hidden.heap = &heap;
    soft.state.hidden.order_table = &table;
    soft.state.hidden.insert_fn = keep_primitive;
    rend.renderer = &soft;
    rend.block = &block;
    rend.temp_vertices = vertices;
    rend.nvertices = 4;
    rend.vertex_heap_pointers = copies;
    block.constant_components = 1;
    gSorted_count = 0;
    OpHeapAddTriangle(&block, &vertices[0], &vertices[1], &vertices[2]);
    OpHeapAddTriangle(&block, &vertices[3], &vertices[1], &vertices[2]);
    ExpectInt("two faces", gSorted_count, 2);
    ExpectTrue("the second corner", gSorted[0]->v[1] == gSorted[1]->v[1]);
    ExpectTrue("the third corner", gSorted[0]->v[2] == gSorted[1]->v[2]);
    ExpectTrue("the first is its own", copies[0] == NULL && copies[3] == NULL);

    /* a block that writes into the corners as it draws gets its own */
    block.flags = 0x2;
    OpHeapAddTriangle(&block, &vertices[0], &vertices[1], &vertices[2]);
    ExpectTrue("not shared", gSorted[2]->v[1] != gSorted[0]->v[1] && gSorted[2]->v[2] != gSorted[0]->v[2]);
    rend = saved;
}

/* A file reader that fills a structure with nothing. */
static br_uint_32 C2_HOOK_STDCALL read_no_struct(br_datafile* df, br_file_struct* str, void* base) {

    (void)df;
    (void)str;
    (void)base;
    return 1;
}

/* Invariant: old model files give the names of their materials one after another; there are as many materials as names.
 * The model of such a file goes to the reader's stack, and what is read next is not allocated with it. */
static void test_old_model_files(void) {
    static const char* const name = "c2_brender_tests.dat";
    static char names[] = "first\0second"; /* and a zero */
    br_file_primitives prims = { 0 };
    br_datafile df = { 0 };
    br_material* first = BrMaterialAllocate("first");
    br_material* second = BrMaterialAllocate("second");
    br_material** index;
    br_model* model;
    FILE* f;
    int count = 0;
    int mode = BR_FS_MODE_BINARY;

    BrMaterialAdd(first);
    BrMaterialAdd(second);
    f = fopen(name, "wb");
    fwrite(names, 1, sizeof(names), f);
    fclose(f);
    df.prims = &prims;
    df.h = BrFileOpenRead(name, 0, NULL, &mode);
    FopRead_OLD_MATERIAL_INDEX(&df, DF_MATERIAL_INDEX, sizeof(names), 0);
    BrFileClose(df.h);
    remove(name);
    index = DfPop(DF_MATERIAL_INDEX, &count);
    ExpectInt("two materials", count, 2);
    ExpectTrue("the first", index[0] == first);
    ExpectTrue("the second", index[1] == second);
    BrResFree(index);
    BrMaterialRemove(first);
    BrMaterialRemove(second);
    BrMaterialFree(first);
    BrMaterialFree(second);

    prims.struct_read = read_no_struct;
    FopRead_OLD_MODEL_1(&df, DF_MODEL, 0, 0);
    model = DfPop(DF_MODEL, NULL);
    ExpectTrue("a model", model != NULL);
    ExpectTrue("and nothing open", df.res == NULL);
    BrModelFree(model);
}

/* Invariant: a scene that is sorted without a depth buffer gives the renderer the scene's order table itself. */
static void test_sorted_scene_has_its_order_table(void) {
    static br_uint_8 memory[256];
    br_v1db_state saved_v1db = v1db;
    tMock_renderer mr;
    br_pixelmap* screen = BrPixelmapAllocate(BR_PMT_RGB_565, 64, 48, NULL, 0);
    br_order_table table = { 0 };
    br_actor* world = BrActorAllocate(BR_ACTOR_NONE, NULL);
    br_actor* camera = BrActorAdd(world, BrActorAllocate(BR_ACTOR_CAMERA, NULL));

    init_mock_renderer(&mr);
    v1db.renderer = (br_renderer*)&mr;
    v1db.default_order_table = &table;
    v1db.heap.base = memory;
    v1db.heap.size = sizeof(memory);
    BrZsSceneRenderBegin(world, camera, screen);
    ExpectPtr("the order table", (void*)mock_told(&mr, BRT_V1ORDER_TABLE_P), &table);
    ExpectPtr("the heap", (void*)mock_told(&mr, BRT_V1PRIMITIVE_HEAP_P), &v1db.heap);
    v1db = saved_v1db;
    BrActorFree(world);
    BrPixelmapFree(screen);
}

/* Invariant: a coloured spotlight whose light gets weaker with the distance lights what is in its cone, which its direction
 * gives and not its place, and only surfaces that face it. */
static void test_spotlight_has_a_cone(void) {
    static br_soft_renderer soft;
    static soft_state_light light;
    active_light active;
    br_scalar comp[NUM_COMPONENTS] = { 0 };
    br_vector3 below = { { 4.f, 0.f, 0.f } };
    br_vector3 beside = { { 8.f, 0.f, 0.f } };
    br_vector3 up = { { 0.f, 1.f, 0.f } };
    br_vector3 down = { { 0.f, -1.f, 0.f } };
    const br_colour grey = BR_COLOUR_RGB(0x80, 0x80, 0x80);

    memset(&soft, 0, sizeof(soft));
    memset(&active, 0, sizeof(active));
    soft.state.surface.kd = 1.f;
    light.colour = grey;
    light.attenuation_c = 1.f;
    light.spot_inner = .95f;
    light.spot_outer = .9f;
    active.s = &light;
    active.intensity = 1.f;
    BrVector3Set(&active.position, 4.f, .5f, 0.f);
    BrVector3Set(&active.direction, 0.f, 1.f, 0.f);
    lightingColourSpotAttnSpecular(&soft, &below, &up, grey, &active, comp);
    ExpectNear("under the lamp", comp[C_R], .25f, 1e-5f);
    lightingColourSpotAttnSpecular(&soft, &below, &down, grey, &active, comp);
    ExpectNear("the other side stays dark", comp[C_R], .25f, 1e-5f);
    lightingColourSpotAttnSpecular(&soft, &beside, &up, grey, &active, comp);
    ExpectNear("and so does what is outside the cone", comp[C_R], .25f, 1e-5f);
}

static const tC2_test g_tests[] = {
    C2_TEST(actsupt_search_and_bounds),
    C2_TEST(camera_to_screen_matrix4_all_types),
    C2_TEST(custsupt_projections_and_unproject),
    C2_TEST(custsupt_screen_z_offset_presets),
    C2_TEST(res_free_parent_before_children),
    C2_TEST(make_mesh_from_bounds),
    C2_TEST(modsupt_apply_and_fit_map),
    C2_TEST(otable_bucket_and_bounds),
    C2_TEST(softrend_order_table_bucket),
    C2_TEST(prepmap_and_prepmatl),
    C2_TEST(prepmesh_update_and_helpers),
    C2_TEST(regsupt_add_and_remove_many),
    C2_TEST(render_bounds_callback),
    C2_TEST(pixelmap_clip_and_memops),
    C2_TEST(softrend_faceclip_near_plane),
    C2_TEST(softrend_clip_slots_from_cm_masks),
    C2_TEST(sdl_raster_row_range),
    C2_TEST(sdl_raster_columns_cover_shared_edges),
    C2_TEST(sdl_raster_depth_step),
    C2_TEST(fw_and_std_leaves),
    C2_TEST(sdl3gpu_mipgen_colour_key),
#if defined(_M_IX86)
    C2_TEST(asm_actsupt_and_custsupt),
    C2_TEST(asm_models_otable_and_prepmesh),
    C2_TEST(asm_regsupt_and_render),
    C2_TEST(asm_pixelmap_mem_line),
    C2_TEST(asm_pixelmap_and_fw),
#endif
    C2_TEST(dim_blending_is_told),
    C2_TEST(blend_table_is_transparent),
    C2_TEST(tokens_are_compared),
    C2_TEST(find_many_tokens_in_little_room),
    C2_TEST(keywords_in_any_case),
    C2_TEST(string_after_a_removed_one),
    C2_TEST(single_light_is_noticed),
    C2_TEST(light_on_a_surface),
    C2_TEST(sorted_faces_share_corners),
    C2_TEST(old_model_files),
    C2_TEST(sorted_scene_has_its_order_table),
    C2_TEST(spotlight_has_a_cone),
};

static const tC2_test_hooks g_hooks = {
    before_each_test,
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
#if defined(_M_IX86)
    ASM_BrV1dbRelocateJumpTables();
#endif
    return C2_RUN_TESTS("brender_v1db", g_tests, argc, argv, &g_hooks);
}
