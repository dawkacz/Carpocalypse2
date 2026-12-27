/* Physics behaviour tests: run the real PHIL simulation (c2_common) on simple boxes, with a
 * test-supplied flat ground, and check what any correct rigid-body port must do. They need no
 * game data, window or renderer.
 *
 * Each test states one physical expectation. A failure prints the numbers that broke it.
 *   c2_physics_tests            run all
 *   c2_physics_tests rest       run tests whose name contains "rest"
 *   C2_PHYS_TRACE=1             print the body state every tick of every test
 */
#include "drmem.h"
#include "finteray.h"
#include "physics.h"
#include "test_harness.h"

#include <brender/brender.h>

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern float gGravity_multiplier;
extern br_actor* gTrack_actor;

#define TICK_MS 40
#define MAX_BODIES 4

/* same layout the game passes at startup: 3 x 40000 matrix buffers + scratch */
static tU8 g_physics_workspace[3 * 40000 + 200000];

static int g_trace;
/* ---- the test world ---- */

static br_material g_ground_material;
#define MAX_GROUND_FACES 64
static tFace_ref g_ground[MAX_GROUND_FACES];
static int g_ground_count;

/* one world-space triangle; normal from the winding (a, b, c) must point up/out; d = v0 . n */
static void AddTriangle(const br_vector3* a, const br_vector3* b, const br_vector3* c) {
    tFace_ref* f = &g_ground[g_ground_count++];
    br_vector3 e1, e2;
    float len;

    memset(f, 0, sizeof(*f));
    f->v[0] = *a;
    f->v[1] = *b;
    f->v[2] = *c;
    BrVector3Sub(&e1, b, a);
    BrVector3Sub(&e2, c, a);
    BrVector3Cross(&f->normal, &e1, &e2);
    len = sqrtf(BrVector3Dot(&f->normal, &f->normal));
    BrVector3InvScale(&f->normal, &f->normal, len);
    if (f->normal.v[1] < 0.f) { /* keep every test face facing up */
        BrVector3Negate(&f->normal, &f->normal);
        f->v[1] = *c;
        f->v[2] = *b;
    }
    f->d = BrVector3Dot(&f->v[0], &f->normal);
    f->material = &g_ground_material;
}

/* quad across the whole x range [-50, 50], from z0 (height y0) to z1 (height y1) */
static void AddStrip(float z0, float y0, float z1, float y1) {
    br_vector3 p00 = { { -50.f, y0, z0 } }, p10 = { { 50.f, y0, z0 } };
    br_vector3 p01 = { { -50.f, y1, z1 } }, p11 = { { 50.f, y1, z1 } };
    AddTriangle(&p00, &p01, &p11);
    AddTriangle(&p00, &p11, &p10);
}

static void MarkCoplanarEdges(void);

static void FlatGround(float y) {
    g_ground_count = 0;
    AddStrip(-50.f, y, 50.f, y);
    MarkCoplanarEdges();
}

/* Like the game's FindFacesInBox: only faces whose triangle's bounding box overlaps the query
 * box (world space). Returning every face would make far-away faces act as infinite planes. */
static int SamePoint(const br_vector3* a, const br_vector3* b) {
    return fabsf(a->v[0] - b->v[0]) < 1e-5f && fabsf(a->v[1] - b->v[1]) < 1e-5f && fabsf(a->v[2] - b->v[2]) < 1e-5f;
}

/* As BRender's model prep does: flags bit i (BR_FACEF_COPLANAR_i) = the face across edge i
 * (v[i] -> v[i+1]) is coplanar, so that edge is not a real edge and gives no edge contacts. */
static void MarkCoplanarEdges(void) {
    int f, g, e, k;

    for (f = 0; f < g_ground_count; f++) {
        g_ground[f].flags = 0;
        for (e = 0; e < 3; e++) {
            const br_vector3* a = &g_ground[f].v[e];
            const br_vector3* b = &g_ground[f].v[(e + 1) % 3];
            for (g = 0; g < g_ground_count; g++) {
                if (g == f || BrVector3Dot(&g_ground[f].normal, &g_ground[g].normal) < 0.9999f) {
                    continue;
                }
                for (k = 0; k < 3; k++) {
                    if (SamePoint(a, &g_ground[g].v[(k + 1) % 3]) && SamePoint(b, &g_ground[g].v[k])) {
                        g_ground[f].flags |= 1 << e;
                    }
                }
            }
        }
    }
}

static int C2_HOOK_FASTCALL GroundFacesInBox(tBounds* pBounds, tFace_ref* pFaces, int pMax, struct tWorld_callbacks* pCallbacks) {
    int f, i, n = 0;

    (void)pCallbacks;
    FillInBounds(pBounds);
    for (f = 0; f < g_ground_count && n < pMax; f++) {
        int overlaps = 1;
        for (i = 0; i < 3; i++) {
            float lo = g_ground[f].v[0].v[i], hi = lo;
            if (g_ground[f].v[1].v[i] < lo) lo = g_ground[f].v[1].v[i];
            if (g_ground[f].v[2].v[i] < lo) lo = g_ground[f].v[2].v[i];
            if (g_ground[f].v[1].v[i] > hi) hi = g_ground[f].v[1].v[i];
            if (g_ground[f].v[2].v[i] > hi) hi = g_ground[f].v[2].v[i];
            if (hi < pBounds->real_bounds.min.v[i] || lo > pBounds->real_bounds.max.v[i]) {
                overlaps = 0;
            }
        }
        if (overlaps) {
            pFaces[n++] = g_ground[f];
        }
    }
    return n;
}

static float C2_HOOK_FASTCALL GroundFriction(void* pFace) {
    (void)pFace;
    return 0.5f;
}

static tWorld_callbacks g_world = {
    NULL, NULL, NULL, GroundFacesInBox, NULL, NULL, GroundFriction, NULL,
};
static tPhysics_callbacks g_callbacks = {
    &g_world, NULL, NULL, NULL, NULL, NULL, NULL,
};

typedef struct {
    tPhysics_object* obj;
    br_model model;
} tBody;

static tBody g_bodies[MAX_BODIES];
static int g_body_count;
static tU32 g_time;

static void ResetWorld(float pGround_y, int pGround_on) {
    PHILInit();
    g_body_count = 0;
    g_time = 0;
    g_ground_count = 0;
    if (pGround_on) {
        FlatGround(pGround_y);
    }
    gGravity_multiplier = 1.f;
}

/* a car-sized box: half extents (hx, hy, hz), centre at pos, given velocity / spin */
static tPhysics_object* AddBox(float hx, float hy, float hz, float mass, const br_vector3* pPos, const br_vector3* pVel, const br_vector3* pOmega) {
    tBody* body = &g_bodies[g_body_count++];
    tPhysics_object* obj;

    memset(&body->model, 0, sizeof(body->model));
    BrVector3Set(&body->model.bounds.min, -hx, -hy, -hz);
    BrVector3Set(&body->model.bounds.max, hx, hy, hz);
    obj = MungeBoxObject(&body->model, 0, mass);
    BrMatrix34Translate(&obj->actor->t.t.mat, pPos->v[0], pPos->v[1], pPos->v[2]);
    BrMatrix34Copy(&obj->transform_matrix, &obj->actor->t.t.mat);
    BrVector3Set(&obj->v, 0.f, 0.f, 0.f);
    BrVector3Set(&obj->omega, 0.f, 0.f, 0.f);
    UpdateCollisionObject(obj);
    PHILAddObject(obj);
    PHILMakeObjectActive(obj, pVel, pOmega, 1);
    PHILSetObjectProperty(obj, 0, 1.0); /* gravity factor 1, as the game sets for drones and peds */
    body->obj = obj;
    return obj;
}

static tPhysics_object* AddSphere(float radius, float mass, const br_vector3* pPos, const br_vector3* pVel, int pActive) {
    tBody* body = &g_bodies[g_body_count++];
    tPhysics_object* obj;

    memset(&body->model, 0, sizeof(body->model));
    BrVector3Set(&body->model.bounds.min, -radius, -radius, -radius);
    BrVector3Set(&body->model.bounds.max, radius, radius, radius);
    body->model.radius = radius;
    obj = MungeSphereObject(&body->model, mass);
    BrMatrix34Translate(&obj->actor->t.t.mat, pPos->v[0], pPos->v[1], pPos->v[2]);
    BrMatrix34Copy(&obj->transform_matrix, &obj->actor->t.t.mat);
    BrVector3Set(&obj->v, 0.f, 0.f, 0.f);
    BrVector3Set(&obj->omega, 0.f, 0.f, 0.f);
    UpdateCollisionObject(obj);
    PHILAddObject(obj);
    if (pActive) {
        PHILMakeObjectActive(obj, pVel, NULL, 1);
    }
    PHILSetObjectProperty(obj, 0, 1.0);
    body->obj = obj;
    return obj;
}

static const br_vector3* Pos(tPhysics_object* pObj) {
    return (const br_vector3*)pObj->actor->t.t.mat.m[3];
}

static double Len(const br_vector3* v) {
    return sqrt(v->v[0] * v->v[0] + v->v[1] * v->v[1] + v->v[2] * v->v[2]);
}

/* linear + rotational kinetic energy (I is the body-axis diagonal) */
static double Energy(tPhysics_object* o) {
    return .5 * o->M * (o->v.v[0] * o->v.v[0] + o->v.v[1] * o->v.v[1] + o->v.v[2] * o->v.v[2])
        + .5 * (o->I.v[0] * o->omega.v[0] * o->omega.v[0] + o->I.v[1] * o->omega.v[1] * o->omega.v[1]
               + o->I.v[2] * o->omega.v[2] * o->omega.v[2]);
}

static void Step(int pTicks) {
    int t, b;
    for (t = 0; t < pTicks; t++) {
        PHILDoPhysics(&g_callbacks, g_time, TICK_MS);
        g_time += TICK_MS;
        if (g_trace) {
            for (b = 0; b < g_body_count; b++) {
                tPhysics_object* o = g_bodies[b].obj;
                printf("  %s t=%4u body %d pos (%.4f %.4f %.4f) v (%.4f %.4f %.4f) w (%.4f %.4f %.4f)\n",
                    g_test, g_time, b, Pos(o)->v[0], Pos(o)->v[1], Pos(o)->v[2],
                    o->v.v[0], o->v.v[1], o->v.v[2], o->omega.v[0], o->omega.v[1], o->omega.v[2]);
            }
        }
    }
}

/* ---- the expectations ---- */

/* Nothing touches the body: gravity changes only the vertical speed, and nothing starts a spin. */
static void test_free_fall(void) {
    br_vector3 pos = { { 0.f, 10.f, 0.f } };
    tPhysics_object* box;
    double vy_after_1s;

    ResetWorld(0.f, 0);
    box = AddBox(.1f, .05f, .2f, 1.f, &pos, NULL, NULL);
    Step(25);
    vy_after_1s = box->v.v[1];
    ExpectAtMost("falls (vertical speed after 1 s is negative)", vy_after_1s, -0.1);
    ExpectNear("no sideways drift x", Pos(box)->v[0], 0., 1e-4);
    ExpectNear("no sideways drift z", Pos(box)->v[2], 0., 1e-4);
    ExpectAtMost("no spin from nothing |omega|", Len(&box->omega), 1e-4);
    Step(25);
    /* constant acceleration: speed after 2 s is twice the speed after 1 s */
    ExpectNear("constant gravity (v at 2 s = 2 x v at 1 s)", box->v.v[1], 2. * vy_after_1s, fabs(vy_after_1s) * 0.05);
}

/* A box placed on flat ground stays there: no bounce, no creep, no spin. */
static void test_rest_on_ground(void) {
    br_vector3 pos = { { 0.f, .0505f, 0.f } };
    tPhysics_object* box;
    double max_y = 0., max_speed = 0.;
    int t;

    ResetWorld(0.f, 1);
    box = AddBox(.1f, .05f, .2f, 1.f, &pos, NULL, NULL);
    for (t = 0; t < 100; t++) {
        Step(1);
        if (Pos(box)->v[1] > max_y) {
            max_y = Pos(box)->v[1];
        }
        if (Len(&box->v) > max_speed) {
            max_speed = Len(&box->v);
        }
    }
    ExpectAtMost("never rises (max height above start)", max_y - pos.v[1], 0.005);
    ExpectAtMost("never moves fast (max speed)", max_speed, 0.1);
    ExpectNear("does not sink through the ground (final height)", Pos(box)->v[1], .05, 0.01);
    ExpectAtMost("ends at rest |v|", Len(&box->v), 0.02);
    ExpectAtMost("ends without spin |omega|", Len(&box->omega), 0.05);
    ExpectNear("does not slide x", Pos(box)->v[0], 0., 0.005);
    ExpectNear("does not slide z", Pos(box)->v[2], 0., 0.005);
}

/* Dropped from 0.5 above the ground: it never bounces higher than it fell, and settles. */
static void test_drop_onto_ground(void) {
    br_vector3 pos = { { 0.f, .55f, 0.f } };
    tPhysics_object* box;
    double max_rebound = 0.;
    int t, landed = 0;

    ResetWorld(0.f, 1);
    box = AddBox(.1f, .05f, .2f, 1.f, &pos, NULL, NULL);
    for (t = 0; t < 150; t++) {
        Step(1);
        if (box->v.v[1] > 0.) {
            landed = 1;
        }
        if (landed && Pos(box)->v[1] > max_rebound) {
            max_rebound = Pos(box)->v[1];
        }
    }
    ExpectAtMost("rebound never higher than the drop height", max_rebound, pos.v[1]);
    ExpectNear("rests on the ground at the end (height)", Pos(box)->v[1], .05, 0.01);
    ExpectAtMost("ends at rest |v|", Len(&box->v), 0.05);
    ExpectAtMost("ends without spin |omega|", Len(&box->omega), 0.1);
}

/* Two equal boxes drive into each other head on (no ground, no gravity effect between them):
 * total momentum is kept, total kinetic energy does not grow, and a centred hit adds no spin. */
static void test_head_on(void) {
    br_vector3 pa = { { -0.5f, 10.f, 0.f } }, pb = { { 0.5f, 10.f, 0.f } };
    br_vector3 va = { { 3.f, 0.f, 0.f } }, vb = { { -3.f, 0.f, 0.f } };
    tPhysics_object* a;
    tPhysics_object* b;
    double e_before, e_max = 0., px_before;
    int t, touched = 0;

    ResetWorld(0.f, 0);
    gGravity_multiplier = 0.f;
    a = AddBox(.1f, .05f, .2f, 1.f, &pa, &va, NULL);
    b = AddBox(.1f, .05f, .2f, 1.f, &pb, &vb, NULL);
    e_before = Energy(a) + Energy(b);
    px_before = a->M * a->v.v[0] + b->M * b->v.v[0];
    for (t = 0; t < 50; t++) {
        Step(1);
        if (a->v.v[0] < 2.9f) {
            touched = 1;
        }
        if (Energy(a) + Energy(b) > e_max) {
            e_max = Energy(a) + Energy(b);
        }
    }
    if (!touched) {
        C2TestFail("the boxes collide: box a speed stayed %g (want < %g)", a->v.v[0], 2.9);
        return;
    }
    ExpectNear("momentum x is kept", a->M * a->v.v[0] + b->M * b->v.v[0], px_before, 0.05);
    ExpectAtMost("kinetic energy never grows (max / before)", e_max / e_before, 1.01);
    ExpectAtMost("no vertical launch |vy a|", fabs(a->v.v[1]), 0.1);
    ExpectAtMost("no vertical launch |vy b|", fabs(b->v.v[1]), 0.1);
    /* the bodies end up resting face to face, settled one corner contact at a time: a little of
     * the leftover motion may turn into spin, but nothing like the impact energy */
    ExpectAtMost("spin energy after a centred hit (fraction of the impact energy)",
        (Energy(a) - .5 * a->M * BrVector3Dot(&a->v, &a->v) + Energy(b) - .5 * b->M * BrVector3Dot(&b->v, &b->v)) / e_before, 0.05);
    ExpectAtMost("they separate or stop, they do not pass through each other", Pos(a)->v[0], Pos(b)->v[0]);
}

/* A box driving along flat ground over time keeps to the ground: no launch. */
static void test_drive_on_ground(void) {
    br_vector3 pos = { { 0.f, .0505f, 0.f } };
    br_vector3 vel = { { 0.f, 0.f, 5.f } };
    tPhysics_object* box;
    double max_y = 0.;
    int t;

    ResetWorld(0.f, 1);
    box = AddBox(.1f, .05f, .2f, 1.f, &pos, &vel, NULL);
    for (t = 0; t < 50; t++) {
        Step(1);
        if (Pos(box)->v[1] > max_y) {
            max_y = Pos(box)->v[1];
        }
    }
    ExpectAtMost("stays on the ground (max height above start)", max_y - pos.v[1], 0.02);
    ExpectAtMost("friction never speeds it up (speed / start speed)", Len(&box->v) / 5., 1.0);
    ExpectAtMost("no spin builds up |omega|", Len(&box->omega), 0.5);
}

/* Driving over a low ramp and a curb at road speed: the box may hop a little, but it must not be
 * launched (bounded height), must not pick up spin, and must not gain speed. */
static void test_drive_over_bump(void) {
    br_vector3 pos = { { 0.f, .0505f, 0.f } };
    br_vector3 vel = { { 0.f, 0.f, 5.f } };
    tPhysics_object* box;
    double max_y = 0., max_w = 0., max_speed = 0.;
    int t;

    ResetWorld(0.f, 0);
    AddStrip(-50.f, 0.f, 1.f, 0.f);    /* road */
    AddStrip(1.f, 0.f, 1.3f, .03f);    /* ramp up 3 cm over 30 cm */
    AddStrip(1.3f, .03f, 2.f, .03f);   /* plateau */
    AddStrip(2.f, .03f, 2.05f, 0.f);   /* sharp drop (curb) */
    AddStrip(2.05f, 0.f, 50.f, 0.f);   /* road */
    MarkCoplanarEdges();
    if (g_trace) {
        int f;
        for (f = 0; f < g_ground_count; f++) {
            printf("  face %d flags %d v (%.2f %.2f %.2f) (%.2f %.2f %.2f) (%.2f %.2f %.2f)\n", f, g_ground[f].flags,
                g_ground[f].v[0].v[0], g_ground[f].v[0].v[1], g_ground[f].v[0].v[2], g_ground[f].v[1].v[0], g_ground[f].v[1].v[1],
                g_ground[f].v[1].v[2], g_ground[f].v[2].v[0], g_ground[f].v[2].v[1], g_ground[f].v[2].v[2]);
        }
    }
    box = AddBox(.1f, .05f, .2f, 1.f, &pos, &vel, NULL);
    for (t = 0; t < 30; t++) {
        Step(1);
        if (Pos(box)->v[1] > max_y) {
            max_y = Pos(box)->v[1];
        }
        if (Len(&box->omega) > max_w) {
            max_w = Len(&box->omega);
        }
        if (Len(&box->v) > max_speed) {
            max_speed = Len(&box->v);
        }
    }
    ExpectAtMost("crossed the bump (want z >= 2.5; this is 2.5 - z)", 2.5 - Pos(box)->v[2], 0.);
    /* a 3 cm ramp at 5 u/s gives at most ~0.5 u/s upward: a hop of a few cm, never a launch */
    ExpectAtMost("not launched (max height of the box centre)", max_y, .05 + .03 + .10);
    ExpectAtMost("no big spin from the bump (max |omega|)", max_w, 3.);
    ExpectAtMost("the bump never adds speed (max speed / start speed)", max_speed / 5., 1.02);
}

/* A body spinning freely in empty space (no gravity, nothing to hit) keeps its kinetic energy,
 * also with car-like uneven inertia where the spin axis wobbles. */
static void test_free_tumble_keeps_energy(void) {
    br_vector3 pos = { { 0.f, 10.f, 0.f } };
    br_vector3 w = { { 1.f, 4.f, 2.f } };
    tPhysics_object* box;
    double e0, e_max = 0.;
    int t;

    ResetWorld(0.f, 0);
    gGravity_multiplier = 0.f;
    box = AddBox(.1f, .05f, .2f, 1.5f, &pos, NULL, &w);
    Step(1);
    e0 = Energy(box);
    for (t = 0; t < 100; t++) {
        Step(1);
        if (Energy(box) > e_max) {
            e_max = Energy(box);
        }
    }
    ExpectAtMost("spin energy never grows (max / start)", e_max / e0, 1.05);
    ExpectAtMost("no drift from spinning (|v|)", Len(&box->v), 1e-3);
}

/* ---- CheckSingleFace (ray vs one triangle) ---- */

static unsigned g_rng = 12345u;

static float Rand(float lo, float hi) {
    g_rng = g_rng * 1664525u + 1013904223u;
    return lo + (hi - lo) * (float)(g_rng >> 8) / (float)(1u << 24);
}

static void RandomTriangle(tFace_ref* f) {
    br_vector3 e1, e2;
    int i;
    float len;

    memset(f, 0, sizeof(*f));
    do {
        for (i = 0; i < 3; i++) {
            BrVector3Set(&f->v[i], Rand(-1.f, 1.f), Rand(-1.f, 1.f), Rand(-1.f, 1.f));
        }
        BrVector3Sub(&e1, &f->v[1], &f->v[0]);
        BrVector3Sub(&e2, &f->v[2], &f->v[0]);
        BrVector3Cross(&f->normal, &e1, &e2);
        len = sqrtf(BrVector3Dot(&f->normal, &f->normal));
    } while (len < 0.05f);
    BrVector3InvScale(&f->normal, &f->normal, len);
    f->d = BrVector3Dot(&f->v[0], &f->normal);
    f->material = &g_ground_material;
}

/* a ray towards a point of the triangle: inside, on an edge, or on a vertex (the hard cases) */
static void RandomRay(const tFace_ref* f, br_vector3* pPos, br_vector3* pDir) {
    float a = Rand(0.f, 1.f), b = Rand(0.f, 1.f - a), c;
    int kind = (int)Rand(0.f, 3.f);
    br_vector3 target;
    int i;

    if (kind == 1) { /* on an edge */
        b = 1.f - a;
    } else if (kind == 2) { /* on a vertex */
        a = 1.f;
        b = 0.f;
    }
    c = 1.f - a - b;
    for (i = 0; i < 3; i++) {
        target.v[i] = a * f->v[0].v[i] + b * f->v[1].v[i] + c * f->v[2].v[i];
    }
    BrVector3Set(pPos, Rand(-2.f, 2.f), Rand(-2.f, 2.f), Rand(-2.f, 2.f));
    BrVector3Sub(pDir, &target, pPos);
    BrVector3Scale(pDir, pDir, Rand(0.5f, 1.5f)); /* sometimes stops short of the face */
}

#if defined(_M_IX86)
int CALL_ASM_CheckSingleFace(tFace_ref* pFace, br_vector3* ray_pos, br_vector3* ray_dir, br_vector3* normal, br_scalar* rt, br_vector3* coll_pos);
/* matching-build-only constants the original asm reads (bytes from matching_globals.c) */
const unsigned char gMatchData_00589fbc[16] = { 0xff, 0xff, 0x7f, 0x7f, 0xff, 0xff, 0x7f, 0xff, 0x00, 0x00, 0x80, 0x34, 0xac, 0xc5, 0x27, 0x37 };
const unsigned char gMatchDouble_0058a020[8] = { 0xfa, 0x7e, 0x6a, 0xbc, 0x74, 0x93, 0x68, 0x3f };
const unsigned char gMatchDouble_0058a028[8] = { 0xfa, 0x7e, 0x6a, 0xbc, 0x74, 0x93, 0x68, 0xbf };
#endif

/* A ray that hits a triangle reports that triangle's plane normal (either side), and a hit point
 * on the triangle's plane. Anything else (e.g. a sideways normal at an edge) turns flat ground
 * into a wall for the contact code. */
static void test_ray_hit_normal_is_face_normal(void) {
    int n, hits = 0, bad = 0;

    g_rng = 1;
    for (n = 0; n < 20000; n++) {
        tFace_ref face;
        br_vector3 pos, dir, normal, hit;
        br_scalar t;
        double dot;

        RandomTriangle(&face);
        RandomRay(&face, &pos, &dir);
        CheckSingleFace(&face, &pos, &dir, &normal, &t, &hit);
        if (!(t >= 0.f && t <= 1.f)) {
            continue;
        }
        hits++;
        dot = fabs(BrVector3Dot(&normal, &face.normal));
        /* the original accepts a ray that ends up to 0.003 short of the plane (gMatchDouble_0058a020),
         * reporting the ray's end (t = 1) as the hit */
        if (dot < 0.999 || fabs(BrVector3Dot(&hit, &face.normal) - face.d) > 0.0031) {
            if (bad++ < 5) {
                printf("  ray %d: t %g normal (%g %g %g) face normal (%g %g %g) hit off-plane by %g\n", n, t,
                    normal.v[0], normal.v[1], normal.v[2], face.normal.v[0], face.normal.v[1], face.normal.v[2],
                    BrVector3Dot(&hit, &face.normal) - face.d);
            }
        }
    }
    ExpectAtMost("some rays hit (sanity)", 100 - hits, 0);
    ExpectAtMost("hits with a wrong normal or an off-plane point", bad, 0);
}

/* The C port of CheckSingleFace gives the same answer as the original asm on 20000 rays. */
static void test_ray_matches_original(void) {
#if defined(_M_IX86)
    int n, bad = 0;

    g_rng = 2;
    for (n = 0; n < 20000; n++) {
        tFace_ref face;
        br_vector3 pos, dir, nc, na, hc, ha;
        br_scalar tc, ta;
        int same;

        RandomTriangle(&face);
        RandomRay(&face, &pos, &dir);
        memset(&nc, 0, sizeof(nc));
        memset(&na, 0, sizeof(na));
        memset(&hc, 0, sizeof(hc));
        memset(&ha, 0, sizeof(ha));
        CheckSingleFace(&face, &pos, &dir, &nc, &tc, &hc);
        CALL_ASM_CheckSingleFace(&face, &pos, &dir, &na, &ta, &ha);
        same = fabsf(tc - ta) <= 1e-4f * fmaxf(1.f, fabsf(ta));
        if (same && ta >= 0.f && ta <= 1.f) {
            same = fabsf(nc.v[0] - na.v[0]) < 1e-4f && fabsf(nc.v[1] - na.v[1]) < 1e-4f && fabsf(nc.v[2] - na.v[2]) < 1e-4f
                && fabsf(hc.v[0] - ha.v[0]) < 1e-3f && fabsf(hc.v[1] - ha.v[1]) < 1e-3f && fabsf(hc.v[2] - ha.v[2]) < 1e-3f;
        }
        if (!same && bad++ < 5) {
            printf("  ray %d: C t %g n (%g %g %g) hit (%g %g %g) | asm t %g n (%g %g %g) hit (%g %g %g)\n", n,
                tc, nc.v[0], nc.v[1], nc.v[2], hc.v[0], hc.v[1], hc.v[2], ta, na.v[0], na.v[1], na.v[2], ha.v[0], ha.v[1], ha.v[2]);
        }
    }
    ExpectAtMost("rays where the C port differs from the original asm", bad, 0);
#endif
}

/* Two car-sized boxes on the ground, under gravity. Box a drives into box b (va, vb along z),
 * hitting off-centre by `offset` in x. Whatever happens, the crash must not create energy and
 * must not throw either car into the air. */
static br_vector3 g_crash_cmpos; /* centre of mass offset given to both cars (real cars have one) */

static void CarCrash(float va, float vb, float offset) {
    br_vector3 pa = { { 0.f, .0505f, 0.f } }, pb = { { offset, .0505f, 0.7f } };
    br_vector3 vel_a = { { 0.f, 0.f, va } }, vel_b = { { 0.f, 0.f, vb } };
    tPhysics_object* a;
    tPhysics_object* b;
    double e_start, e_max = 0., max_y = 0., max_w = 0.;
    int t, touched = 0;

    ResetWorld(0.f, 1);
    a = AddBox(.1f, .05f, .2f, 1.5f, &pa, &vel_a, NULL);
    b = AddBox(.1f, .05f, .2f, 1.5f, &pb, &vel_b, NULL);
    a->cmpos = g_crash_cmpos;
    b->cmpos = g_crash_cmpos;
    e_start = Energy(a) + Energy(b);
    for (t = 0; t < 50; t++) {
        Step(1);
        if (fabsf(a->v.v[2] - va) > 0.5f) {
            touched = 1;
        }
        if (Energy(a) + Energy(b) > e_max) {
            e_max = Energy(a) + Energy(b);
        }
        if (Pos(a)->v[1] > max_y) {
            max_y = Pos(a)->v[1];
        }
        if (Pos(b)->v[1] > max_y) {
            max_y = Pos(b)->v[1];
        }
        if (Len(&a->omega) > max_w) {
            max_w = Len(&a->omega);
        }
        if (Len(&b->omega) > max_w) {
            max_w = Len(&b->omega);
        }
    }
    if (!touched) {
        C2TestFail("the cars collide: car a speed stayed %g (start %g)", a->v.v[2], va);
        return;
    }
    ExpectAtMost("kinetic energy never grows (max / start)", e_max / e_start, 1.05);
    ExpectAtMost("no car is thrown up (max height of a centre)", max_y, .05 + .1);
    /* bound from the impulse: |J| <= m * closing speed, lever <= half diagonal, I_min of the box */
    ExpectAtMost("spin no larger than the impact can give (max |omega|)", max_w,
        1.5 * fabs(va - vb) * sqrt(.1 * .1 + .2 * .2) / (1.5 * (.2 * .2 + .1 * .1) / 12.));
}

static void test_car_hits_parked_car(void) {
    CarCrash(8.f, 0.f, 0.08f);
}

static void test_cars_head_on_on_ground(void) {
    CarCrash(6.f, -6.f, 0.05f);
}

/* A car sliding sideways into a street lamp: a tall, thin, light (0.1 against the car's 1.5)
 * non-car standing on the ground. In game this threw the car hundreds of units per second
 * (solver impulse ~600 where ~0.3 stops the pole). The hit must not create energy and must not
 * throw the car up. */
static void LampHit(float pSpeed, float pPole_half_width) {
    br_vector3 pc = { { 0.f, .0505f, 0.f } };
    br_vector3 pp = { { .1f + pPole_half_width + .15f, .7005f, .05f } };
    br_vector3 vel = { { pSpeed, 0.f, 0.f } };
    tPhysics_object* car;
    tPhysics_object* pole;
    double e_start, e_max = 0., max_v = 0.;
    int t, touched = 0;

    ResetWorld(0.f, 1);
    car = AddBox(.1f, .05f, .2f, 1.5f, &pc, &vel, NULL);
    pole = AddBox(pPole_half_width, .7f, pPole_half_width, .1f, &pp, NULL, NULL);
    e_start = Energy(car) + Energy(pole);
    for (t = 0; t < 40; t++) {
        Step(1);
        if (Len(&pole->v) > .05f) {
            touched = 1;
        }
        if (Energy(car) + Energy(pole) > e_max) {
            e_max = Energy(car) + Energy(pole);
        }
        if (Len(&car->v) > max_v) {
            max_v = Len(&car->v);
        }
    }
    if (!touched) {
        C2TestFail("the car hits the pole: pole speed stayed %g (car %g)", Len(&pole->v), car->v.v[0]);
        return;
    }
    ExpectAtMost("kinetic energy never grows (max / start)", e_max / e_start, 1.05);
    ExpectAtMost("the car is never faster than before the hit (max |v| / start)", max_v / pSpeed, 1.05);
}

static void test_car_hits_lamp_post(void) {
    LampHit(2.f, .12f);
    LampHit(8.f, .12f);
    LampHit(2.f, .02f);
}

/* the same crashes with the centre of mass off the box centre, as on a real car */
static void test_crash_with_cm_offset(void) {
    BrVector3Set(&g_crash_cmpos, 0.f, -.02f, .05f);
    CarCrash(8.f, 0.f, 0.08f);
    CarCrash(6.f, -6.f, 0.05f);
    BrVector3Set(&g_crash_cmpos, 0.f, 0.f, 0.f);
}

/* ---- FUN_004b7960: apply a solved impulse to the two bodies of a contact row ---- */

#if defined(_M_IX86)
int CALL_ASM_FUN_004b7960(tPhysics_joint_data* pJoint_data, int pUnused_edx, float pDt);
#endif

static void RandomRotation(br_matrix34* m) {
    BrMatrix34Identity(m);
    BrMatrix34PostRotateX(m, BrDegreeToAngle(Rand(-180.f, 180.f)));
    BrMatrix34PostRotateY(m, BrDegreeToAngle(Rand(-180.f, 180.f)));
    BrMatrix34PostRotateZ(m, BrDegreeToAngle(Rand(-180.f, 180.f)));
    BrMatrix34PostTranslate(m, Rand(-5.f, 5.f), Rand(-5.f, 5.f), Rand(-5.f, 5.f));
}

static void RandomBody(tPhysics_object* o) {
    memset(o, 0, sizeof(*o));
    o->M = Rand(0.5f, 3.f);
    BrVector3Set(&o->I, Rand(0.01f, 0.5f), Rand(0.01f, 0.5f), Rand(0.01f, 0.5f));
    RandomRotation(&o->transform_matrix);
    BrVector3Set(&o->v, Rand(-5.f, 5.f), Rand(-5.f, 5.f), Rand(-5.f, 5.f));
    BrVector3Set(&o->omega, Rand(-3.f, 3.f), Rand(-3.f, 3.f), Rand(-3.f, 3.f));
    BrVector3Set(&o->velocity_car_space, Rand(-5.f, 5.f), Rand(-5.f, 5.f), Rand(-5.f, 5.f));
}

static int SameVec(const br_vector3* a, const br_vector3* b) {
    int i;
    for (i = 0; i < 3; i++) {
        if (fabsf(a->v[i] - b->v[i]) > 1e-4f * fmaxf(1.f, fabsf(b->v[i]))) {
            return 0;
        }
    }
    return 1;
}

/* The C port of FUN_004b7960 changes both bodies exactly as the original asm does, for contact
 * rows of every common type, with and without a second body. */
static void test_apply_impulse_matches_original(void) {
#if defined(_M_IX86)
    static const int types[] = { 0, 1, 2, 5, 6 };
    static tPhysics_object c1, c2, a1, a2;
    int n, bad = 0;

    g_rng = 3;
    for (n = 0; n < 5000; n++) {
        tCollision_contact rec;
        float impulse = Rand(-2.f, 2.f);
        int with_o2 = n % 3 != 0;

        RandomBody(&c1);
        RandomBody(&c2);
        memset(&rec, 0, sizeof(rec));
        rec.object1 = &c1;
        rec.object2 = with_o2 ? &c2 : NULL;
        rec.type = types[n % 5];
        BrVector3Set(&rec.r1, Rand(-.3f, .3f), Rand(-.1f, .1f), Rand(-.5f, .5f));
        BrVector3Set(&rec.r2, Rand(-.3f, .3f), Rand(-.1f, .1f), Rand(-.5f, .5f));
        BrVector3Set(&rec.normal, Rand(-1.f, 1.f), Rand(-1.f, 1.f), Rand(-1.f, 1.f));
        BrVector3Normalise(&rec.normal, &rec.normal);
        BrVector3Set(&rec.field_0x38, Rand(-1.f, 1.f), Rand(-1.f, 1.f), Rand(-1.f, 1.f));
        BrVector3Normalise(&rec.field_0x38, &rec.field_0x38);
        a1 = c1;
        a2 = c2;
        FUN_004b7960((tPhysics_joint_data*)&rec, impulse);
        rec.object1 = &a1;
        rec.object2 = with_o2 ? &a2 : NULL;
        CALL_ASM_FUN_004b7960((tPhysics_joint_data*)&rec, 0, impulse);
        if (!SameVec(&c1.v, &a1.v) || !SameVec(&c1.omega, &a1.omega) || !SameVec(&c1.velocity_car_space, &a1.velocity_car_space)
            || !SameVec(&c2.v, &a2.v) || !SameVec(&c2.omega, &a2.omega) || !SameVec(&c2.velocity_car_space, &a2.velocity_car_space)) {
            if (bad++ < 6) {
                printf("  case %d type %d object2 %d impulse %g\n", n, rec.type, with_o2, impulse);
                printf("    o1 v   C (%g %g %g) asm (%g %g %g)\n", c1.v.v[0], c1.v.v[1], c1.v.v[2], a1.v.v[0], a1.v.v[1], a1.v.v[2]);
                printf("    o1 w   C (%g %g %g) asm (%g %g %g)\n", c1.omega.v[0], c1.omega.v[1], c1.omega.v[2], a1.omega.v[0], a1.omega.v[1], a1.omega.v[2]);
                printf("    o1 vcs C (%g %g %g) asm (%g %g %g)\n", c1.velocity_car_space.v[0], c1.velocity_car_space.v[1], c1.velocity_car_space.v[2],
                    a1.velocity_car_space.v[0], a1.velocity_car_space.v[1], a1.velocity_car_space.v[2]);
                printf("    o2 v   C (%g %g %g) asm (%g %g %g)\n", c2.v.v[0], c2.v.v[1], c2.v.v[2], a2.v.v[0], a2.v.v[1], a2.v.v[2]);
                printf("    o2 w   C (%g %g %g) asm (%g %g %g)\n", c2.omega.v[0], c2.omega.v[1], c2.omega.v[2], a2.omega.v[0], a2.omega.v[1], a2.omega.v[2]);
                printf("    o2 vcs C (%g %g %g) asm (%g %g %g)\n", c2.velocity_car_space.v[0], c2.velocity_car_space.v[1], c2.velocity_car_space.v[2],
                    a2.velocity_car_space.v[0], a2.velocity_car_space.v[1], a2.velocity_car_space.v[2]);
            }
        }
    }
    ExpectAtMost("rows where the C port changes the bodies differently from the original asm", bad, 0);
#endif
}

/* ---- FUN_004be550: velocity change of a quick-hinge pair for a unit impulse ---- */

/* Reference for FUN_004be550 written with whole vectors (cross / dot / matrix applies), from the
 * original's arithmetic at 0x004be550. The port once kept each 3-float run as separate scalars and
 * passed the first one's address to BrMatrix34ApplyV, which only worked while the compiler kept
 * them adjacent. Returns the partner, or NULL without a quick hinge. */
static tPhysics_object* RefHingeImpulse(br_vector3* pAng, br_vector3* pLin, br_vector3* pAng_other, br_vector3* pLin_other,
    const br_vector3* pImpulse, tPhysics_object* pObject) {
    tPhysics_object* partner;
    tPhysics_joint* joint;
    br_vector3 arm, arm2, in, out, tmp, sum, h, p, c;
    int i;

    for (i = 0; i < 3; i++) {
        pAng->v[i] = (pObject->flags & 0x800) ? 0.f : pImpulse->v[i] / pObject->I.v[i];
    }
    if (pObject->field_0x1e4 == NULL) {
        BrVector3Set(pLin, 0.f, 0.f, 0.f);
        return NULL;
    }
    partner = pObject->field_0x1e4->partner;
    if (partner == pObject->field_0x230) {
        /* pObject is the hinged child: its own joint, hinge rows mapped through its mat1 */
        joint = pObject->physics_joint1;
        BrVector3Sub(&arm, &joint->field_0x08, &pObject->cmpos);
        BrVector3Cross(&c, pAng, &arm);
        in.v[0] = -BrVector3Dot(&c, &joint->hinge_axis);
        in.v[1] = -BrVector3Dot(pAng, &joint->hinge_axis2);
        in.v[2] = -BrVector3Dot(pAng, &joint->hinge_axis3);
        BrMatrix34ApplyV(&out, &in, &pObject->field_0x1e4->mat1);
        BrVector3Scale(pLin, &joint->hinge_axis, out.v[0] / pObject->M);
        BrVector3Scale(pLin_other, &joint->parent_bone_axis, -(out.v[0] / partner->M));
        for (i = 0; i < 3; i++) {
            tmp.v[i] = joint->hinge_axis2.v[i] * out.v[1] + joint->hinge_axis3.v[i] * out.v[2];
        }
        BrVector3Scale(&h, &joint->hinge_axis, out.v[0]);
        BrVector3Cross(&sum, &arm, &h);
        BrVector3Accumulate(&sum, &tmp);
        for (i = 0; i < 3; i++) {
            pAng->v[i] += sum.v[i] / pObject->I.v[i];
        }
        BrMatrix34ApplyV(&sum, &tmp, &pObject->transform_matrix);
        BrMatrix34TApplyV(pAng_other, &sum, &partner->transform_matrix);
        BrVector3Sub(&arm2, &joint->field_0x14, &partner->cmpos);
        BrVector3Scale(&p, &joint->parent_bone_axis, out.v[0]);
        BrVector3Cross(&c, &arm2, &p);
        BrVector3Accumulate(pAng_other, &c);
        for (i = 0; i < 3; i++) {
            pAng_other->v[i] = -(pAng_other->v[i] / partner->I.v[i]);
        }
        return partner;
    }
    /* pObject is the hinge's parent: the partner's joint, rows through the partner's mat1 */
    joint = partner->physics_joint1;
    BrVector3Sub(&arm, &joint->field_0x14, &pObject->cmpos);
    BrVector3Cross(&c, pAng, &arm);
    in.v[0] = BrVector3Dot(&c, &joint->parent_bone_axis);
    BrMatrix34ApplyV(&tmp, pAng, &pObject->transform_matrix);
    BrMatrix34TApplyV(&sum, &tmp, &partner->transform_matrix);
    in.v[1] = BrVector3Dot(&sum, &joint->hinge_axis2);
    in.v[2] = BrVector3Dot(&sum, &joint->hinge_axis3);
    BrMatrix34ApplyV(&out, &in, &partner->field_0x1e4->mat1);
    BrVector3Scale(pLin_other, &joint->hinge_axis, out.v[0] / partner->M);
    BrVector3Scale(pLin, &joint->parent_bone_axis, -(out.v[0] / pObject->M));
    for (i = 0; i < 3; i++) {
        pAng_other->v[i] = joint->hinge_axis2.v[i] * out.v[1] + joint->hinge_axis3.v[i] * out.v[2];
    }
    BrMatrix34ApplyV(&sum, pAng_other, &partner->transform_matrix);
    BrMatrix34TApplyV(&tmp, &sum, &pObject->transform_matrix);
    BrVector3Scale(&p, &joint->parent_bone_axis, out.v[0]);
    BrVector3Cross(&c, &arm, &p);
    BrVector3Accumulate(&tmp, &c);
    BrVector3Scale(&h, &joint->hinge_axis, out.v[0]);
    BrVector3Sub(&arm2, &joint->field_0x08, &partner->cmpos);
    BrVector3Cross(&c, &arm2, &h);
    BrVector3Accumulate(pAng_other, &c);
    for (i = 0; i < 3; i++) {
        pAng->v[i] -= tmp.v[i] / pObject->I.v[i];
        pAng_other->v[i] /= partner->I.v[i];
    }
    return partner;
}

static void RandUnit(br_vector3* v) {
    BrVector3Set(v, Rand(-1.f, 1.f), Rand(-1.f, 1.f), Rand(-1.f, 1.f));
    BrVector3Normalise(v, v);
}

static void RandomJoint(tPhysics_joint* j) {
    memset(j, 0, sizeof(*j));
    j->type = eJoint_quick_hinge;
    BrVector3Set(&j->field_0x08, Rand(-1.f, 1.f), Rand(-1.f, 1.f), Rand(-1.f, 1.f));
    BrVector3Set(&j->field_0x14, Rand(-1.f, 1.f), Rand(-1.f, 1.f), Rand(-1.f, 1.f));
    RandUnit(&j->hinge_axis);
    RandUnit(&j->hinge_axis2);
    RandUnit(&j->hinge_axis3);
    RandUnit(&j->parent_bone_axis);
}

static void RandomHingeMatrix(br_matrix34* m) {
    int r, c;
    for (r = 0; r < 4; r++) {
        for (c = 0; c < 3; c++) {
            m->m[r][c] = Rand(-2.f, 2.f);
        }
    }
}

/* FUN_004be550 gives the same four velocity deltas and partner as the whole-vector reference, for
 * both sides of a quick hinge, a body with frozen spin (flag 0x800) and a body without a hinge.
 * Every 3-float input and output goes through a real br_vector3, on 32- and 64-bit alike. */
static void test_hinge_impulse_uses_whole_vectors(void) {
    static tPhysics_object child, parent;
    static tPhysics_quick_hinge_data hinge[2];
    static tPhysics_joint joint;
    int n, bad = 0;

    g_rng = 77;
    for (n = 0; n < 2000; n++) {
        br_vector3 impulse;
        br_vector3 c_ang, c_lin, c_ang_o, c_lin_o;
        br_vector3 r_ang, r_lin, r_ang_o, r_lin_o;
        tPhysics_object* subject;
        tPhysics_object* c_partner;
        tPhysics_object* r_partner;
        int side = n % 4;

        RandomBody(&child);
        RandomBody(&parent);
        BrVector3Set(&child.cmpos, Rand(-.3f, .3f), Rand(-.3f, .3f), Rand(-.3f, .3f));
        BrVector3Set(&parent.cmpos, Rand(-.3f, .3f), Rand(-.3f, .3f), Rand(-.3f, .3f));
        RandomJoint(&joint);
        memset(hinge, 0, sizeof(hinge));
        RandomHingeMatrix(&hinge[0].mat1);
        RandomHingeMatrix(&hinge[1].mat1);
        hinge[0].active = hinge[1].active = 1;
        hinge[0].partner = &parent;
        hinge[1].partner = &child;
        child.physics_joint1 = &joint;
        child.field_0x230 = &parent;
        child.field_0x1e4 = &hinge[0];
        parent.field_0x1e4 = &hinge[1];
        subject = side == 1 ? &parent : &child;
        if (side == 2) {
            subject->flags |= 0x800;
        }
        if (side == 3) {
            subject->field_0x1e4 = NULL;
        }
        BrVector3Set(&impulse, Rand(-2.f, 2.f), Rand(-2.f, 2.f), Rand(-2.f, 2.f));

        /* outputs start poisoned so a component the port forgets to write shows up */
        BrVector3Set(&c_ang, 1e30f, 1e30f, 1e30f);
        c_lin = c_ang_o = c_lin_o = c_ang;
        r_ang = r_lin = r_ang_o = r_lin_o = c_ang;
        c_partner = FUN_004be550(&c_ang, &c_lin, &c_ang_o, &c_lin_o, &impulse, subject);
        r_partner = RefHingeImpulse(&r_ang, &r_lin, &r_ang_o, &r_lin_o, &impulse, subject);
        if (c_partner != r_partner || !SameVec(&c_ang, &r_ang) || !SameVec(&c_lin, &r_lin)
            || (r_partner != NULL && (!SameVec(&c_ang_o, &r_ang_o) || !SameVec(&c_lin_o, &r_lin_o)))) {
            if (bad++ < 6) {
                printf("  case %d side %d partner C %p ref %p\n", n, side, (void*)c_partner, (void*)r_partner);
                printf("    ang   C (%g %g %g) ref (%g %g %g)\n", c_ang.v[0], c_ang.v[1], c_ang.v[2], r_ang.v[0], r_ang.v[1], r_ang.v[2]);
                printf("    lin   C (%g %g %g) ref (%g %g %g)\n", c_lin.v[0], c_lin.v[1], c_lin.v[2], r_lin.v[0], r_lin.v[1], r_lin.v[2]);
                printf("    ang_o C (%g %g %g) ref (%g %g %g)\n", c_ang_o.v[0], c_ang_o.v[1], c_ang_o.v[2], r_ang_o.v[0], r_ang_o.v[1], r_ang_o.v[2]);
                printf("    lin_o C (%g %g %g) ref (%g %g %g)\n", c_lin_o.v[0], c_lin_o.v[1], c_lin_o.v[2], r_lin_o.v[0], r_lin_o.v[1], r_lin_o.v[2]);
            }
        }
    }
    ExpectAtMost("cases where FUN_004be550 differs from the whole-vector reference", bad, 0);
}

/* ---- MoveJointedObject: joint solve + integration of a hinged pair ---- */

typedef struct {
    tPhysics_object parent;
    tPhysics_object child;
    tPhysics_joint joint;
} tHinged_pair;

/* A parent body with one child on a joint of pType at the parent-space point (0, 0, 1), which is
 * (0, 0, -0.5) in the child's space. Both start moving and spinning so the solve has work to do. */
static void BuildHingedPair(tHinged_pair* pPair, tPhysics_joint_type pType) {
    tPhysics_object* p = &pPair->parent;
    tPhysics_object* c = &pPair->child;
    br_actor* p_actor = p->actor;
    br_actor* c_actor = c->actor;

    memset(p, 0, sizeof(*p));
    memset(c, 0, sizeof(*c));
    memset(&pPair->joint, 0, sizeof(pPair->joint));
    p->actor = p_actor;
    c->actor = c_actor;
    p->M = 2.f;
    BrVector3Set(&p->I, .4f, .5f, .3f);
    c->M = .5f;
    BrVector3Set(&c->I, .05f, .06f, .02f);
    BrMatrix34Translate(&p->actor->t.t.mat, 0.f, 1.f, 0.f);
    BrMatrix34Translate(&c->actor->t.t.mat, 0.f, 1.f, 1.5f);
    BrMatrix34Copy(&p->transform_matrix, &p->actor->t.t.mat);
    BrMatrix34Copy(&c->transform_matrix, &c->actor->t.t.mat);
    BrVector3Set(&p->v, 1.f, 0.f, .5f);
    BrVector3Set(&p->omega, 0.f, .8f, 0.f);
    BrVector3Set(&c->v, -.5f, .3f, 1.f);
    BrVector3Set(&c->omega, 1.5f, -.4f, .2f);
    p->rotate_omega = p->omega;
    c->rotate_omega = c->omega;
    BrMatrix34TApplyV(&p->velocity_car_space, &p->v, &p->transform_matrix);
    BrMatrix34TApplyV(&c->velocity_car_space, &c->v, &c->transform_matrix);

    pPair->joint.type = pType;
    BrVector3Set(&pPair->joint.field_0x08, 0.f, 0.f, -.5f);
    BrVector3Set(&pPair->joint.field_0x14, 0.f, 0.f, 1.f);
    BrVector3Set(&pPair->joint.hinge_axis, 1.f, 0.f, 0.f);
    BrVector3Set(&pPair->joint.hinge_axis2, 0.f, 1.f, 0.f);
    BrVector3Set(&pPair->joint.hinge_axis3, 0.f, 0.f, 1.f);
    BrVector3Set(&pPair->joint.parent_bone_axis, 1.f, 0.f, 0.f);
    p->child = c;
    c->parent = p;
    c->physics_joint1 = &pPair->joint;
}

/* world-space distance between the joint point as the child sees it and as the parent sees it */
static double AnchorGap(tHinged_pair* pPair) {
    br_vector3 a, b;

    BrMatrix34ApplyP(&a, &pPair->joint.field_0x08, &pPair->child.actor->t.t.mat);
    BrMatrix34ApplyP(&b, &pPair->joint.field_0x14, &pPair->parent.actor->t.t.mat);
    BrVector3Sub(&a, &a, &b);
    return Len(&a);
}

static int AllFinite(const tHinged_pair* pPair) {
    const br_actor* actors[2];
    const tPhysics_object* objs[2];
    int i, r, c;

    actors[0] = pPair->parent.actor;
    actors[1] = pPair->child.actor;
    objs[0] = &pPair->parent;
    objs[1] = &pPair->child;
    for (i = 0; i < 2; i++) {
        for (r = 0; r < 4; r++) {
            for (c = 0; c < 3; c++) {
                if (!isfinite(actors[i]->t.t.mat.m[r][c])) {
                    return 0;
                }
            }
        }
        for (c = 0; c < 3; c++) {
            if (!isfinite(objs[i]->v.v[c]) || !isfinite(objs[i]->omega.v[c])) {
                return 0;
            }
        }
    }
    return 1;
}


/* World velocity of body-space point pPoint: (velocity_car_space + omega x r) rotated to world. */
static void PointVelocity(br_vector3* pOut, tPhysics_object* pObj, const br_vector3* pPoint) {
    br_vector3 r, spin, local;

    BrVector3Sub(&r, pPoint, &pObj->cmpos);
    BrVector3Cross(&spin, &pObj->omega, &r);
    BrVector3Add(&local, &pObj->velocity_car_space, &spin);
    BrMatrix34ApplyV(pOut, &local, &pObj->transform_matrix);
}

/* speed of the joint point on the child relative to the same point on the parent (m/s) */
static double JointSlip(tHinged_pair* pPair) {
    br_vector3 a, b;

    PointVelocity(&a, &pPair->child, &pPair->joint.field_0x08);
    PointVelocity(&b, &pPair->parent, &pPair->joint.field_0x14);
    BrVector3Sub(&a, &a, &b);
    return Len(&a);
}

/* MoveJointedObject ignores its fake-thiscall EDX slot (pArg2): callers used to pass a list pointer
 * cut to undefined4 there. With pDelta_time 0 it only builds the joint group (rows for the hinge's
 * 3 position + 2 axis constraints) and leaves the bodies where they are; with a real step it moves
 * both bodies, applies the solved impulses so the two bodies' velocities agree at the joint point,
 * and keeps them joined, whatever pArg2 holds. A quick hinge gets real quick-hinge data
 * in place of FUN_004b9650's -1 placeholders, linking the two bodies to each other. */
static void test_move_jointed_object_hinge(void) {
    static tHinged_pair pair_a, pair_b;
    const int* group; /* physics.c's private tPhysics_group_data: the row count is its first field */
    br_matrix34 parent_before, child_before;

    pair_a.parent.actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    pair_a.child.actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    pair_b.parent.actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    pair_b.child.actor = BrActorAllocate(BR_ACTOR_NONE, NULL);

    ClearPhysicsScratchSpace();
    BuildHingedPair(&pair_a, eJoint_hinge);
    parent_before = pair_a.parent.actor->t.t.mat;
    child_before = pair_a.child.actor->t.t.mat;
    MoveJointedObject(&pair_a.parent, 0, 0.f);
    group = (const int*)pair_a.parent.field_0x218;
    if (group == NULL) {
        C2TestFail("dt 0 builds the joint group: field_0x218 is %g, want non-NULL (%g)", 0., 1.);
        return;
    }
    ExpectNear("joint rows for a hinge", *group, 5, 0);
    ExpectNear("dt 0 leaves the parent in place", memcmp(&parent_before, &pair_a.parent.actor->t.t.mat, sizeof(br_matrix34)) != 0, 0, 0);
    ExpectNear("dt 0 leaves the child in place", memcmp(&child_before, &pair_a.child.actor->t.t.mat, sizeof(br_matrix34)) != 0, 0, 0);

    /* the same step with two different EDX slots must give bit-identical bodies */
    ClearPhysicsScratchSpace();
    BuildHingedPair(&pair_a, eJoint_hinge);
    ExpectNear("the pair starts with the joint point slipping (m/s)", JointSlip(&pair_a) > 1., 1, 0);
    MoveJointedObject(&pair_a.parent, 0, TICK_MS / 1000.f);
    ClearPhysicsScratchSpace();
    BuildHingedPair(&pair_b, eJoint_hinge);
    MoveJointedObject(&pair_b.parent, (undefined4)0xa5a5a5a5u, TICK_MS / 1000.f);
    ExpectNear("bodies stay finite", AllFinite(&pair_a), 1, 0);
    ExpectNear("the parent moved", memcmp(&parent_before, &pair_a.parent.actor->t.t.mat, sizeof(br_matrix34)) != 0, 1, 0);
    ExpectNear("parent matrix independent of pArg2",
        memcmp(&pair_a.parent.actor->t.t.mat, &pair_b.parent.actor->t.t.mat, sizeof(br_matrix34)) != 0, 0, 0);
    ExpectNear("child matrix independent of pArg2",
        memcmp(&pair_a.child.actor->t.t.mat, &pair_b.child.actor->t.t.mat, sizeof(br_matrix34)) != 0, 0, 0);
    ExpectNear("child spin independent of pArg2", memcmp(&pair_a.child.omega, &pair_b.child.omega, sizeof(br_vector3)) != 0, 0, 0);
    ExpectAtMost("joint point slip after the solve (m/s)", JointSlip(&pair_a), 1e-3);
    ExpectAtMost("joint point gap after one step (m)", AnchorGap(&pair_a), 1e-3);

    /* quick hinge: dt 0 swaps the -1 placeholders for linked quick-hinge records */
    ClearPhysicsScratchSpace();
    BuildHingedPair(&pair_a, eJoint_quick_hinge);
    MoveJointedObject(&pair_a.parent, 0, 0.f);
    if (pair_a.child.field_0x1e4 == NULL || pair_a.child.field_0x1e4 == (tPhysics_quick_hinge_data*)(intptr_t)-1
        || pair_a.parent.field_0x1e4 == NULL || pair_a.parent.field_0x1e4 == (tPhysics_quick_hinge_data*)(intptr_t)-1) {
        C2TestFail("quick hinge data replaces the placeholders: child/parent field_0x1e4 still unset (%g, %g)", 0., 0.);
        return;
    }
    ExpectNear("child's quick hinge partner is the parent", pair_a.child.field_0x1e4->partner == &pair_a.parent, 1, 0);
    ExpectNear("parent's quick hinge partner is the child", pair_a.parent.field_0x1e4->partner == &pair_a.child, 1, 0);
    ExpectNear("quick hinge pair stays finite", AllFinite(&pair_a), 1, 0);
}

/* ---- ApplySpinDampingFactor (0x004bc8e0) and ClampObjectSpin ---- */

extern void C2_HOOK_FASTCALL ApplySpinDampingFactor(tPhysics_object* pObject, float pFactor);

/* Mirrors physics.c's private tPhysics_group_data, the joint group MoveJointedObject leaves in
 * field_0x218: count constraint rows at data, and the solver's two count x count matrices. */
typedef struct {
    int count;
    tCollision_contact* data;
    undefined field_0x8[0x14 - 0x8];
    br_scalar* field_0x14;
    br_scalar* field_0x18;
} tTest_joint_group;

/* bit-identical floats, so a forwarding wrapper cannot drift from the function it wraps */
static int SameBits(const void* a, const void* b, size_t size) {
    return memcmp(a, b, size) == 0;
}

/* Invariant: ApplySpinDampingFactor scales a lone body's inertia I and field_0x21c by the factor
 * and writes nothing else (it used to be an empty stub, so the inertia never changed). */
static void test_spin_damping_scales_inertia(void) {
    static tPhysics_object obj, before;

    memset(&obj, 0, sizeof(obj));
    BrVector3Set(&obj.I, .4f, .5f, .3f);
    obj.field_0x21c = 2.f;
    BrVector3Set(&obj.omega, 1.f, 2.f, 3.f);
    before = obj;
    ApplySpinDampingFactor(&obj, 4.f);
    ExpectNear("I.x scaled", obj.I.v[0], .4f * 4.f, 0.);
    ExpectNear("I.y scaled", obj.I.v[1], .5f * 4.f, 0.);
    ExpectNear("I.z scaled", obj.I.v[2], .3f * 4.f, 0.);
    ExpectNear("field_0x21c scaled", obj.field_0x21c, 8., 0.);
    obj.I = before.I;
    obj.field_0x21c = before.field_0x21c;
    ExpectNear("nothing else written", SameBits(&obj, &before, sizeof(obj)), 1, 0);
}

/* Invariant: once omega^2 * 0.0016 > 2.4649 ClampObjectSpin divides the spin by 2a and scales the
 * inertia by a^2 (a = 1.27388525 * sqrt(omega^2 * 0.0016)), so angular momentum I*omega shrinks by
 * a/2 instead of the spin alone; a slow spin is left untouched. */
static void test_clamp_spin_scales_inertia(void) {
    static tPhysics_object obj;
    double a;

    memset(&obj, 0, sizeof(obj));
    BrVector3Set(&obj.I, .4f, .5f, .3f);
    obj.field_0x21c = 1.f;
    BrVector3Set(&obj.omega, 100.f, 0.f, 0.f);
    a = 1.27388525 * sqrt(100. * 100. * .0016);
    ExpectNear("runaway spin is clamped", ClampObjectSpin(&obj), 1, 0);
    ExpectNear("spin divided by 2a", obj.omega.v[0], 100. / (2. * a), 1e-4);
    ExpectNear("I.x scaled by a^2", obj.I.v[0], .4 * a * a, 1e-4);
    ExpectNear("I.y scaled by a^2", obj.I.v[1], .5 * a * a, 1e-4);
    ExpectNear("I.z scaled by a^2", obj.I.v[2], .3 * a * a, 1e-4);
    ExpectNear("field_0x21c scaled by a^2", obj.field_0x21c, a * a, 1e-4);

    BrVector3Set(&obj.I, .4f, .5f, .3f);
    BrVector3Set(&obj.omega, 10.f, 0.f, 0.f);
    ExpectNear("slow spin is not clamped", ClampObjectSpin(&obj), 0, 0);
    ExpectNear("slow spin keeps I", obj.I.v[0], .4f, 0.);
    ExpectNear("slow spin keeps omega", obj.omega.v[0], 10.f, 0.);
}

/* Invariant: on a jointed body ApplySpinDampingFactor walks up to the ancestor that owns the joint
 * group and rebuilds that group's solver matrices from its rows (FUN_004bf490, then
 * MatrixProcess), only scales the body it was given when no quick hinge links it, scales the
 * quick-hinge partner too when one does, and is bit-identical to calling 0x004bc8e0's port
 * (FUN_004bc8e0) directly. */
static void test_spin_damping_rebuilds_joint_group(void) {
    static tHinged_pair pair_a, pair_b;
    static br_scalar ref_r[40 * 40], ref_q[40 * 40];
    tCollision_contact* rows[40];
    tTest_joint_group* group;
    br_vector3 parent_i;
    int n, i;

    if (pair_a.parent.actor == NULL) {
        pair_a.parent.actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
        pair_a.child.actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
        pair_b.parent.actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
        pair_b.child.actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    }

    ClearPhysicsScratchSpace();
    BuildHingedPair(&pair_a, eJoint_hinge);
    MoveJointedObject(&pair_a.parent, 0, 0.f);
    group = (tTest_joint_group*)pair_a.parent.field_0x218;
    if (group == NULL || group->count <= 0 || group->count > 40) {
        C2TestFail("dt 0 builds the joint group: field_0x218 count %g, want 1..%g", group != NULL ? (double)group->count : -1., 40.);
        return;
    }
    n = group->count;
    /* poison both matrices: only a real rebuild can bring them back */
    for (i = 0; i < n * n; i++) {
        group->field_0x18[i] = 1e30f;
        group->field_0x14[i] = 1e30f;
    }
    parent_i = pair_a.parent.I;
    ApplySpinDampingFactor(&pair_a.child, 2.f);
    ExpectNear("child I.x doubled", pair_a.child.I.v[0], .05f * 2.f, 0.);
    ExpectNear("parent (no quick hinge) keeps its I", SameBits(&parent_i, &pair_a.parent.I, sizeof(parent_i)), 1, 0);
    /* the reference reads the bodies' inertia as it is now, after the scaling */
    for (i = 0; i < n; i++) {
        rows[i] = &group->data[i];
    }
    FUN_004bf490(ref_r, n, rows, n);
    MatrixProcess(ref_r, ref_q, n);
    ExpectNear("group R rebuilt from the rows", SameBits(group->field_0x18, ref_r, n * n * sizeof(br_scalar)), 1, 0);
    ExpectNear("group Q rebuilt from the rows", SameBits(group->field_0x14, ref_q, n * n * sizeof(br_scalar)), 1, 0);

    /* quick hinge: the partner linked through field_0x1e4 is scaled as well; same result as
     * 0x004bc8e0. The hinge data lives in physics scratch, so the two pairs run one after the other. */
    ClearPhysicsScratchSpace();
    BuildHingedPair(&pair_a, eJoint_quick_hinge);
    MoveJointedObject(&pair_a.parent, 0, 0.f);
    if (pair_a.child.field_0x1e4 == NULL || pair_a.child.field_0x1e4 == (tPhysics_quick_hinge_data*)(intptr_t)-1) {
        C2TestFail("quick hinge links the pair: child field_0x1e4 unset (%g, %g)", 0., 0.);
        return;
    }
    ApplySpinDampingFactor(&pair_a.child, 3.f);
    ExpectNear("quick-hinge child I.y tripled", pair_a.child.I.v[1], .06f * 3.f, 1e-7);
    ExpectNear("quick-hinge partner I.y tripled", pair_a.parent.I.v[1], .5f * 3.f, 1e-6);
    ExpectNear("quick hinge pair stays finite", AllFinite(&pair_a), 1, 0);

    ClearPhysicsScratchSpace();
    BuildHingedPair(&pair_b, eJoint_quick_hinge);
    MoveJointedObject(&pair_b.parent, 0, 0.f);
    FUN_004bc8e0(&pair_b.child, 3.f);
    ExpectNear("child same as 0x004bc8e0", SameBits(&pair_a.child.I, &pair_b.child.I, sizeof(br_vector3)), 1, 0);
    ExpectNear("partner same as 0x004bc8e0", SameBits(&pair_a.parent.I, &pair_b.parent.I, sizeof(br_vector3)), 1, 0);
    ExpectNear("partner field_0x21c same as 0x004bc8e0", SameBits(&pair_a.parent.field_0x21c, &pair_b.parent.field_0x21c, sizeof(float)), 1, 0);
}

/* ---- RotateObject: one integration step of the orientation and spin ---- */

#if defined(_M_IX86)
int CALL_ASM_RotateObject(tPhysics_object* pObject, int pUnused_edx, float pDelta_time);

/* SameFloatBlock is only used by the x86 C-vs-asm benches. */
static int SameFloatBlock(const void* c, const void* a, size_t size, const char* what, int report) {
    size_t i;
    int same = 1;
    for (i = 0; i + 4 <= size; i += 4) {
        float fc, fa;
        memcpy(&fc, (const char*)c + i, 4);
        memcpy(&fa, (const char*)a + i, 4);
        tU32 wc, wa;
        int floats;
        memcpy(&wc, &fc, 4);
        memcpy(&wa, &fa, 4);
        /* Read as floats, small integers (flags, counts) are denormals and pointers are ~1e-38, which
         * any absolute tolerance accepts: only words that look like real floats get one. */
        floats = ((wc & 0x7fffffffu) == 0 || (((wc >> 23) & 0xff) >= 0x20 && ((wc >> 23) & 0xff) != 0xff))
            && ((wa & 0x7fffffffu) == 0 || (((wa >> 23) & 0xff) >= 0x20 && ((wa >> 23) & 0xff) != 0xff));
        /* same value: identical bits, or within 1e-4 relative (the original rounds through 80-bit
         * x87 registers, the port through 32-bit floats) */
        if (wc != wa && !(floats && fabsf(fc - fa) <= 1e-4f * fmaxf(1.f, fabsf(fa)))) {
            if (report) {
                printf("    %s+0x%03x: C %g  asm %g\n", what, (unsigned)i, fc, fa);
            }
            same = 0;
        }
    }
    return same;
}
#endif

/* The C RotateObject integrates a spinning body exactly like the original, including car-like
 * uneven inertia and fast spins. */
static void test_rotate_matches_original(void) {
#if defined(_M_IX86)
    static tPhysics_object c, a;
    static br_actor actor_c, actor_a;
    int n, bad = 0;

    g_rng = 4;
    for (n = 0; n < 3000; n++) {
        float m = Rand(0.8f, 3.f);
        RandomBody(&c);
        c.M = m;
        BrVector3Set(&c.I, m * Rand(0.005f, 0.05f), m * Rand(0.01f, 0.08f), m * Rand(0.005f, 0.05f));
        BrVector3Set(&c.omega, Rand(-6.f, 6.f), Rand(-6.f, 6.f), Rand(-6.f, 6.f));
        c.rotate_omega = c.omega;
        BrVector3Set(&c.cmpos, Rand(-.05f, .05f), Rand(-.05f, .05f), Rand(-.1f, .1f));
        memset(&actor_c, 0, sizeof(actor_c));
        actor_c.t.t.mat = c.transform_matrix;
        c.actor = &actor_c;
        a = c;
        actor_a = actor_c;
        a.actor = &actor_a;
        RotateObject(&c, 0, 0.04f);
        CALL_ASM_RotateObject(&a, 0, 0.04f);
        c.actor = &actor_a; /* pointers differ by construction: compare the rest */
        if (!SameFloatBlock(&c, &a, sizeof(c), "obj", 0) || !SameFloatBlock(&actor_c.t.t.mat, &actor_a.t.t.mat, sizeof(br_matrix34), "actor mat", 0)) {
            if (bad++ < 4) {
                printf("  case %d: I (%g %g %g) omega in (%g %g %g)\n", n, c.I.v[0], c.I.v[1], c.I.v[2],
                    a.rotate_omega.v[0], a.rotate_omega.v[1], a.rotate_omega.v[2]);
                SameFloatBlock(&c, &a, sizeof(c), "obj", 1);
                SameFloatBlock(&actor_c.t.t.mat, &actor_a.t.t.mat, sizeof(br_matrix34), "actor mat", 1);
            }
        }
    }
    ExpectAtMost("integration steps where the C port differs from the original asm", bad, 0);
#endif
}

/* ---- RotateObjectFirstOrder: friction for one solved contact ---- */

#if defined(_M_IX86)
int CALL_ASM_RotateObjectFirstOrder(void* pContact, tWorld_callbacks* pWorld_callbacks);
/* the original asm calls the friction callback fastcall (face in ECX); native code calls cdecl */
static float __fastcall FrictionFastcall(void* pFace) {
    (void)pFace;
    return 0.5f;
}
#endif

/* The C friction step changes both bodies exactly like the original, for car-vs-car contacts and
 * for body-vs-ground contacts. */
static void test_friction_matches_original(void) {
#if defined(_M_IX86)
    static tPhysics_object c1, c2, a1, a2;
    static br_actor ac1, ac2, aa1, aa2;
    tWorld_callbacks world_c = g_world;
    tWorld_callbacks world_a = g_world;
    int n, bad = 0;

    world_a.get_friction_from_face = (float (C2_HOOK_FASTCALL*)(void*))(void*)FrictionFastcall;
    g_rng = 5;
    for (n = 0; n < 5000; n++) {
        tCollision_contact rec, rec_a;
        int with_o2 = n % 2 == 0;

        RandomBody(&c1);
        RandomBody(&c2);
        c1.object_friction = Rand(0.f, 1.f);
        c2.object_friction = Rand(0.f, 1.f);
        memset(&ac1, 0, sizeof(ac1));
        memset(&ac2, 0, sizeof(ac2));
        RandomRotation(&ac1.t.t.mat);
        RandomRotation(&ac2.t.t.mat);
        c1.actor = &ac1;
        c2.actor = &ac2;
        memset(&rec, 0, sizeof(rec));
        rec.object1 = &c1;
        rec.object2 = with_o2 ? &c2 : NULL;
        rec.field_0xc = with_o2 ? NULL : (void*)&g_ground[0];
        rec.type = with_o2 ? 5 : 1;
        rec.impulse = Rand(0.f, 3.f); /* the solved normal impulse */
        BrVector3Set(&rec.r1, Rand(-.3f, .3f), Rand(-.1f, .1f), Rand(-.5f, .5f));
        BrVector3Set(&rec.r2, Rand(-.3f, .3f), Rand(-.1f, .1f), Rand(-.5f, .5f));
        BrVector3Set(&rec.normal, Rand(-1.f, 1.f), Rand(-1.f, 1.f), Rand(-1.f, 1.f));
        BrVector3Normalise(&rec.normal, &rec.normal);
        BrVector3Set(&rec.field_0x38, Rand(-1.f, 1.f), Rand(-1.f, 1.f), Rand(-1.f, 1.f));
        BrVector3Normalise(&rec.field_0x38, &rec.field_0x38);
        a1 = c1;
        a2 = c2;
        aa1 = ac1;
        aa2 = ac2;
        a1.actor = &aa1;
        a2.actor = &aa2;
        /* each side gets its own copy of the contact: the step writes into it (type |= 0x100,
         * impulse1/2), and the original reads type to decide how to treat the contact point */
        rec_a = rec;
        rec_a.object1 = &a1;
        rec_a.object2 = with_o2 ? &a2 : NULL;
        RotateObjectFirstOrder(&rec, &world_c);
        CALL_ASM_RotateObjectFirstOrder(&rec_a, &world_a);
        if (!SameFloatBlock(&rec.impulse1, &rec_a.impulse1, 2 * sizeof(br_vector3), "contact impulses", 0) || rec.type != rec_a.type) {
            if (bad++ < 4) {
                printf("  case %d: contact record differs (type C %d asm %d)\n", n, rec.type, rec_a.type);
                SameFloatBlock(&rec.impulse1, &rec_a.impulse1, 2 * sizeof(br_vector3), "impulse1/2", 1);
            }
        }
        c1.actor = a1.actor;
        c2.actor = a2.actor;
        if (!SameFloatBlock(&c1, &a1, sizeof(c1), "o1", 0) || !SameFloatBlock(&c2, &a2, sizeof(c2), "o2", 0)) {
            if (bad++ < 4) {
                printf("  case %d object2 %d normal impulse %g\n", n, with_o2, rec.impulse);
                SameFloatBlock(&c1, &a1, sizeof(c1), "o1", 1);
                SameFloatBlock(&c2, &a2, sizeof(c2), "o2", 1);
            }
        }
    }
    ExpectAtMost("contacts where the C friction step differs from the original asm", bad, 0);
#endif
}

static void test_sphere_drop_and_rest(void) {
    br_vector3 pos = { { 0.f, 0.5f, 0.f } };
    tPhysics_object* sphere;
    double max_rebound = 0.;
    int t, landed = 0;

    ResetWorld(0.f, 1);
    sphere = AddSphere(0.1f, 1.f, &pos, NULL, 1);
    for (t = 0; t < 150; t++) {
        Step(1);
        if (sphere->v.v[1] > 0.) {
            landed = 1;
        }
        if (landed && Pos(sphere)->v[1] > max_rebound) {
            max_rebound = Pos(sphere)->v[1];
        }
    }
    ExpectAtMost("sphere rebound never higher than drop", max_rebound, pos.v[1]);
    ExpectNear("sphere rests on ground at radius", Pos(sphere)->v[1], 0.1, 0.02);
    ExpectAtMost("sphere ends at rest |v|", Len(&sphere->v), 0.1);
}

static void test_sphere_hits_sphere(void) {
    br_vector3 pa = { { -0.5f, 10.f, 0.f } }, pb = { { 0.5f, 10.f, 0.f } };
    br_vector3 va = { { 3.f, 0.f, 0.f } }, vb = { { -3.f, 0.f, 0.f } };
    tPhysics_object* a;
    tPhysics_object* b;
    double e_before, e_max = 0., px_before;
    int t, touched = 0;

    ResetWorld(0.f, 0);
    gGravity_multiplier = 0.f;
    a = AddSphere(0.15f, 1.f, &pa, &va, 1);
    b = AddSphere(0.15f, 1.f, &pb, &vb, 1);
    e_before = Energy(a) + Energy(b);
    px_before = a->M * a->v.v[0] + b->M * b->v.v[0];
    for (t = 0; t < 50; t++) {
        Step(1);
        if (a->v.v[0] < 2.9f) {
            touched = 1;
        }
        if (Energy(a) + Energy(b) > e_max) {
            e_max = Energy(a) + Energy(b);
        }
    }
    if (!touched) {
        C2TestFail("spheres collide: sphere a vx stayed %g (want < %g)", a->v.v[0], 2.9);
        return;
    }
    ExpectNear("sphere momentum x is kept", a->M * a->v.v[0] + b->M * b->v.v[0], px_before, 0.05);
    ExpectAtMost("sphere energy never grows", e_max / e_before, 1.02);
    ExpectAtMost("spheres do not pass through", Pos(a)->v[0], Pos(b)->v[0]);
}

static void test_ramp_slide(void) {
    br_vector3 pos = { { 0.f, 2.06f, 0.f } };
    tPhysics_object* box;

    ResetWorld(0.f, 0);
    /* Ramp sloping down from z=-5 (y=4.5) to z=5 (y=-0.5) */
    AddStrip(-5.f, 4.5f, 5.f, -0.5f);
    MarkCoplanarEdges();
    box = AddBox(.1f, .05f, .2f, 1.f, &pos, NULL, NULL);
    Step(25);
    ExpectAtMost("slides downhill (+z, want z > 0.1)", 0.1 - Pos(box)->v[2], 0.);
    ExpectAtMost("descends (-y, want y < 1.95)", Pos(box)->v[1] - 1.95, 0.);
}

static void test_phil_lifecycle_and_properties(void) {
    br_vector3 pos = { { 0.f, 1.f, 0.f } };
    tPhysics_object* a;
    tPhysics_object* b;
    tPhysics_object* first;
    int count = 0;
    tPhysics_object* cur;

    ResetWorld(0.f, 0);
    a = AddBox(.1f, .05f, .2f, 2.f, &pos, NULL, NULL);
    b = AddSphere(0.1f, 3.f, &pos, NULL, 1);

    PHILSetObjectProperty(a, 0, 0.5);
    ExpectNear("gravity factor property roundtrip", PHILGetObjectProperty(a, 0), 0.5, 1e-4);

    first = PHILGetFirstObject();
    for (cur = first; cur != NULL; cur = PHILGetNextObject(cur)) {
        count++;
    }
    ExpectAtMost("2 objects in PHIL list (want >= 2)", 2 - count, 0);

    PHILRemoveObject(b);
    count = 0;
    for (cur = PHILGetFirstObject(); cur != NULL; cur = PHILGetNextObject(cur)) {
        count++;
    }
    ExpectNear("1 object remains after remove", (double)count, 1., 0.1);
    PHILDisable();
}

static tPhysics_object* g_wake_object;
static tPhysics_object* g_wake_activator;

/* activate_passive hook for test_passive_wakes_on_hit: records the first wake-up it sees. */
static void C2_HOOK_FASTCALL RecordActivatePassive(tPhysics_object* pObject, tPhysics_object* pActivator) {
    if (g_wake_object == NULL) {
        g_wake_object = pObject;
        g_wake_activator = pActivator;
    }
}

static void test_passive_wakes_on_hit(void) {
    br_vector3 pa = { { -0.5f, 10.f, 0.f } }, pb = { { 0.f, 10.f, 0.f } };
    br_vector3 va = { { 4.f, 0.f, 0.f } };
    tPhysics_object* active_box;
    tPhysics_object* passive_sphere;

    ResetWorld(0.f, 0);
    gGravity_multiplier = 0.f;
    active_box = AddBox(.1f, .1f, .1f, 2.f, &pa, &va, NULL);
    passive_sphere = AddSphere(0.1f, 1.f, &pb, NULL, 0);
    g_wake_object = NULL;
    g_wake_activator = NULL;
    g_world.activate_passive = RecordActivatePassive;
    Step(25);
    g_world.activate_passive = NULL;
    ExpectAtMost("passive object pushed +x (want vx > 0.1)", 0.1 - passive_sphere->v.v[0], 0.);
    /* The woken body must be told which body hit it (0x004bd9e0 passes the contact partner): peds use the
     * activator's mass and velocity to decide whether a car hit kills them. */
    ExpectNear("passive wake reports the passive object", (double)(g_wake_object == passive_sphere), 1., 0.1);
    ExpectNear("passive wake reports the hitting body as activator", (double)(g_wake_activator == active_box), 1., 0.1);
}

static void test_zero_gravity(void) {
    br_vector3 pos = { { 0.f, 5.f, 0.f } };
    tPhysics_object* box;

    ResetWorld(0.f, 0);
    gGravity_multiplier = 0.f;
    box = AddBox(.1f, .05f, .2f, 1.f, &pos, NULL, NULL);
    Step(25);
    ExpectNear("zero gravity keeps y", Pos(box)->v[1], 5.0, 1e-4);
    ExpectAtMost("zero gravity keeps |v| near 0", Len(&box->v), 1e-4);
}

/* ---- small physics.c routines: C ports vs the original asm (x86 only) ----
 * These are naked functions: reccmp scores their asm, so only this bench checks
 * the C the game runs.  Each case builds a random but valid world (three linked
 * physics objects with actors, joints, shapes and a parent/child chain),
 * snapshots it, runs the C, restores the snapshot into the same memory, runs the
 * original asm (asm_physics_leaves.c) and compares the whole world word by word.
 * Regenerate the asm: sh tests/regen_asm_physics_leaves.sh */
#if defined(_M_IX86)
int CALL_ASM_PhysicsObjectApplyTorque(tPhysics_object* pObject, const br_vector3* pTorque);
float CALL_ASM_SignedTwiceAreaOf3DTriangle(const br_vector3* pV1, const br_vector3* pV2);
int CALL_ASM_FlagsAreGo(tPhysics_object* pObj1, tPhysics_object* pObj2);
int CALL_ASM_ApplyWaterOmegaBrake(tPhysics_object* pObject, const br_vector3* pV);
int CALL_ASM_UpdateCollisionObject(tPhysics_object* pCollision_info, int pUnused);
int CALL_ASM_LevelOutOnSurface(tPhysics_object* pObject, int pUnused);
int CALL_ASM_InterpolateSingleObject(tPhysics_object* pObject, int pUnused, float pDt);
int CALL_ASM_FUN_004b8fe0(tPhysics_object* pObject, int pUnused, float pDelta_time);
int CALL_ASM_TranslateObject(tPhysics_object* pObject, int pUnused);
int CALL_ASM_FUN_004be350(float* pDestination, const float* pSource);
int CALL_ASM_AddDoubleTorqueToMatrix(tPhysics_object* pObject, int pUnused);
int CALL_ASM_FUN_0049cb00(tPhysics_object* pObject, br_matrix34* pMatrix, br_matrix34* pParent_matrix);
int CALL_ASM_FUN_004b77b0(float* pDestination, tPhysics_joint_data** pJoint_data, int pCount);
int CALL_ASM_FUN_004c5830(br_scalar* pMatrix, int pDim, br_scalar* pQ);
int CALL_ASM_FUN_004c53b0(float* pMatrix, float* pData, float* pJoint_data, float* pJoint_dt, int pCount);
int ASM_RelocateJumpTables(void);
int CALL_ASM_FUN_004c6200(tPhysics_object* pObject, tPhysics_object* pBuffer, int pRemaining);
int CALL_ASM_MakeObjectListDoSomething(tPhysics_object* pObject, int pUnused);
int CALL_ASM_FUN_004b9650(tPhysics_object* pObject, tPhysics_object* pParent_context);
int CALL_ASM_RepositionObjectGroup(tPhysics_object* pObject, int pUnused, float pDt);
int CALL_ASM_FUN_004c28a0(tPhysics_object* pObject, int pUnused, float pDt);
int CALL_ASM_MergeBoundsIntoParent(tPhysics_object* pObject, br_bounds3* pBox);
int CALL_ASM_ProcessDrag2(tPHIL_queued_header* pObject_info, tPhysics_object* pObject, float pDrag, int pObject_info_flags, tSpecial_volume* pSpecial_volume);
int CALL_ASM_DRVector3Diminish(br_vector3* pV1, const br_vector3* pV2);
float CALL_ASM_PHILGetObjectProperty(tPhysics_object* pCollision_info, int pParam);
extern int C2_HOOK_FASTCALL FUN_004c6200(tPhysics_object* pObject, tPhysics_object* pBuffer, int pRemaining);
extern void C2_HOOK_FASTCALL MakeObjectListDoSomething(tPhysics_object* pObject);
extern int C2_HOOK_FASTCALL FUN_004b9650(tPhysics_object* pObject, tPhysics_object* pParent_context);
extern void C2_HOOK_FAKE_THISCALL RepositionObjectGroup(tPhysics_object* pObject, float pDt);
extern void C2_HOOK_FAKE_THISCALL FUN_004c28a0(tPhysics_object* pObject, float pDt);
extern void C2_HOOK_FASTCALL MergeBoundsIntoParent(tPhysics_object* pObject, br_bounds3* pBox);
extern void C2_HOOK_FASTCALL ProcessDrag2(tPHIL_queued_header* pObject_info, tPhysics_object* pObject, float pDrag, int pObject_info_flags, tSpecial_volume* pSpecial_volume);
extern void C2_HOOK_FASTCALL DRVector3Diminish(br_vector3* pV1, const br_vector3* pV2);
extern float C2_HOOK_FASTCALL PHILGetObjectProperty(tPhysics_object* pCollision_info, int pParam);
extern int gFace_num__car;
extern int gPHIL_enabled;
extern br_scalar gFLOAT_00692dd0;
extern br_scalar gFLOAT_00692dd4;
int CALL_ASM_BuildUniversalJointAxes(br_matrix34* pMatA, br_matrix34* pMatB, br_vector3* pChild0, br_vector3* pParent0, br_vector3* pChild1, br_vector3* pParent1, br_vector3* pAxis, br_vector3* pNormal);
extern void C2_HOOK_FASTCALL BuildUniversalJointAxes(br_matrix34* pMatA, br_matrix34* pMatB, br_vector3* pChild0, br_vector3* pParent0, br_vector3* pChild1, br_vector3* pParent1, br_vector3* pAxis, br_vector3* pNormal);
extern br_vector3 gPhysics_reference_normal_comparison;

/* A joint with room for two limits (tPhysics_joint ends in a flexible array). */
typedef struct {
    float raw[(sizeof(tPhysics_joint) + 2 * sizeof(tPhysics_joint_limit) + 3) / 4];
} tPhys_joint_slot;
#define PHYS_JOINT(W, I) ((tPhysics_joint*)(W)->joint[I].raw)

/* Everything one call can read or write. */
typedef struct {
    tPhysics_object o[5];       /* o[0] tested, o[1] its parent / linked body, o[2] its child, o[3..4] its siblings */
    br_actor actor[5];
    tPhysics_shape shape[2];    /* o[0]'s shape list */
    tPhys_joint_slot joint[5];
    br_matrix34 m[3];
    br_vector3 v[8];
    float f[24];
    tPhysics_joint_data jd[4];  /* solver rows for FUN_004b77b0 */
    tPhysics_joint_data* jdp[4];
    float mat[64];              /* square system (dim <= 8) for the RQ solver */
    float q[64];
    float rhs[8];
    float x[8];
    int dim;
    tPhysics_object flat[6];    /* FUN_004c6200's output */
    tCollision_info_owner owner;
    tPHIL_queued_header header;
    tSpecial_volume volume;
    br_bounds3 box;
    float globals[2];           /* gFLOAT_00692dd0 / dd4 after the call */
    int ret;
    /* Only test_asm_physics_batch fills these (BuildPhysWorld zeroes them): */
    tCollision_contact contacts[6];
    tCollision_contact* contact_ptrs[6];
    float factors[8];           /* FUN_004c0430's output */
    tFace_ref faces[8];         /* loaded into / saved from gFace_list__car[0..8) */
    br_material material[3];
    char identifier[3][8];
    tU8 scratch[256];           /* gPhysics_other_buffer for the scratch allocator */
    int marks[2];               /* gINT_006940a0 and the scratch pointer's offset after the call */
} tPhys_world;

static tPhys_world g_pw;
static tPhys_world g_pw_snapshot;
static tPhys_world g_pw_c;

static void RandVec(br_vector3* pV, float pRange) {
    BrVector3Set(pV, Rand(-pRange, pRange), Rand(-pRange, pRange), Rand(-pRange, pRange));
}

static void RandBounds(br_bounds3* pB, float pRange) {
    int i;

    for (i = 0; i < 3; i++) {
        pB->min.v[i] = Rand(-pRange, 0.f);
        pB->max.v[i] = Rand(0.f, pRange);
    }
}

/* A random object: physical state plus the pointers the routines follow. */
static void RandomPhysObject(tPhys_world* w, int i, unsigned int pSeed) {
    tPhysics_object* o = &w->o[i];

    RandomBody(o);
    o->actor = &w->actor[i];
    RandomRotation(&w->actor[i].t.t.mat);
    RandVec(&o->cmpos, 0.3f);
    RandBounds(&o->bb1, 2.f);
    RandBounds(&o->bb2, 2.f);
    RandVec(&o->pos, 5.f);
    RandVec(&o->field_0x17c, 5.f);
    RandVec(&o->rotate_omega, 3.f);
    RandVec(&o->water_normal, 1.f);
    BrVector3Normalise(&o->water_normal, &o->water_normal);
    o->water_d = Rand(-2.f, 2.f);
    o->water_depth_factor = Rand(0.f, 1.f);
    o->disable_move_rotate = (tU8)((pSeed >> i) % 5 == 0);
    o->flags = (int)((pSeed * 2654435761u) >> (8 + i)) & 0xff;
    o->field_0x1a0 = (int)((pSeed * 40503u) >> i) & 0x0f;
    o->field_0x1a4 = (undefined4)(((pSeed * 9973u) >> i) & 0x0f);
    o->physics_joint1 = PHYS_JOINT(w, i);
    o->physics_joint2 = PHYS_JOINT(w, (i + 1) % 5);
}

static void BuildPhysWorld(unsigned int pSeed) {
    tPhys_world* w = &g_pw;
    int i;

    memset(w, 0, sizeof(*w));
    g_rng = pSeed * 2654435761u + 7u;
    for (i = 0; i < 5; i++) {
        tPhysics_joint* j = PHYS_JOINT(w, i);

        j->type = (tPhysics_joint_type)((pSeed + i) % 6);
        j->friction = (pSeed + i) % 3 == 0 ? 0.f : Rand(0.f, 50.f);
        RandVec(&j->field_0x08, 1.f);
        RandVec(&j->field_0x14, 1.f);
        RandVec(&j->hinge_axis2, 1.f);
        RandVec(&j->hinge_axis3, 1.f);
        RandVec(&j->hinge_axis, 1.f);
        BrVector3Normalise(&j->hinge_axis, &j->hinge_axis);
        RandVec(&j->parent_bone_axis, 1.f);
        j->count_limits = 0;
    }
    for (i = 0; i < 5; i++) {
        RandomPhysObject(w, i, pSeed);
    }
    /* sibling list o[0] -> o[3] -> o[4], finite */
    w->o[0].next = (pSeed & 16) ? &w->o[3] : NULL;
    w->o[3].next = (pSeed & 32) ? &w->o[4] : NULL;
    w->o[3].parent = w->o[0].parent;
    w->o[4].parent = w->o[0].parent;
    w->o[0].field_0x240 = (pSeed % 9 == 0) ? NULL : &w->owner;
    w->owner.field_0x04 = (tU16)(pSeed * 7u);
    w->owner.field_0x0c = Rand(0.f, 5.f);
    w->owner.field_0x10 = Rand(0.f, 5.f);
    w->owner.field_0x14 = Rand(0.f, 5.f);
    w->header.collision_info = &w->o[0];
    w->header.field_0x14 = (pSeed & 64) ? 0.f : Rand(0.1f, 2.f);
    w->volume.viscosity_multiplier = Rand(0.f, 4.f);
    RandBounds(&w->box, 3.f);
    /* o[1] -> o[0] -> o[2]: parent chain and child list, both finite */
    w->o[0].parent = (pSeed & 1) ? &w->o[1] : NULL;
    w->o[1].child = (pSeed & 1) ? &w->o[0] : NULL;
    w->o[0].child = (pSeed & 2) ? &w->o[2] : NULL;
    w->o[2].parent = (pSeed & 2) ? &w->o[0] : NULL;
    w->o[0].field_0x230 = (pSeed & 4) ? &w->o[1] : NULL;
    for (i = 0; i < 2; i++) {
        w->shape[i].common.type = kCollisionShapeType_Box;
        RandBounds(&w->shape[i].common.bb, 2.f);
    }
    w->shape[0].common.next = (pSeed & 8) ? &w->shape[1] : NULL;
    w->o[0].shape = (pSeed % 7 == 0) ? NULL : &w->shape[0];
    for (i = 0; i < 3; i++) {
        RandomRotation(&w->m[i]);
    }
    for (i = 0; i < 8; i++) {
        RandVec(&w->v[i], 3.f);
    }
    for (i = 0; i < 24; i++) {
        w->f[i] = Rand(-3.f, 3.f);
    }
    for (i = 0; i < 4; i++) {
        tPhysics_joint_data* jd = &w->jd[i];

        jd->object1 = &w->o[i % 3];
        jd->object2 = (pSeed + i) % 3 == 0 ? NULL : &w->o[(i + 1) % 3];
        jd->field_0x5c = (pSeed + i) % 4 == 0 ? eJoint_limit_11 : (int)((pSeed + i) % 4);
        RandVec(&jd->anchor1, 1.f);
        RandVec(&jd->anchor2, 1.f);
        RandVec(&jd->axis1, 1.f);
        RandVec(&jd->axis2, 1.f);
        w->jdp[i] = jd;
    }
    /* a diagonally dominant system, now and then with a zero row (singular path) */
    w->dim = 1 + (int)(pSeed % 8);
    for (i = 0; i < 64; i++) {
        w->mat[i] = Rand(-1.f, 1.f);
    }
    for (i = 0; i < w->dim; i++) {
        w->mat[i * w->dim + i] += 4.f;
        w->rhs[i] = Rand(-3.f, 3.f);
    }
    if (pSeed % 11 == 0) {
        memset(&w->mat[(w->dim - 1) * w->dim], 0, w->dim * sizeof(float));
    }
    RandVec(&gPhysics_reference_normal_comparison, 1.f);
}

/* Globals the routines read or write: the same values before each side, and
 * what they hold afterwards is copied into the world for the comparison. */
static void ResetPhysGlobals(unsigned int pSeed) {
    gFace_num__car = 5 + (int)(pSeed % 50);
    gPHIL_enabled = (pSeed % 13 == 0);
    gFLOAT_00692dd0 = -1.f;
    gFLOAT_00692dd4 = 1.f;
}

/* FUN_004b9650 reports a translation joint as physics_joint1 through
 * PhysicsError (exit), in the original too: give it hinges there instead. */
static void NoTranslationJoint1(tPhys_world* w) {
    int i;

    for (i = 0; i < 5; i++) {
        if (PHYS_JOINT(w, i)->type == eJoint_translation) {
            PHYS_JOINT(w, i)->type = eJoint_hinge;
        }
    }
}

static void CapturePhysGlobals(tPhys_world* w) {
    w->globals[0] = gFLOAT_00692dd0;
    w->globals[1] = gFLOAT_00692dd4;
}

static int ComparePhysWorlds(const char* pName, unsigned int pSeed) {
    const unsigned int* a = (const unsigned int*)&g_pw_c;
    const unsigned int* b = (const unsigned int*)&g_pw;
    size_t i;

    for (i = 0; i < sizeof(tPhys_world) / 4; i++) {
        unsigned int ea = (a[i] >> 23) & 0xff;
        unsigned int eb = (b[i] >> 23) & 0xff;
        float fa;
        float fb;

        if (a[i] == b[i]) {
            continue;
        }
        memcpy(&fa, &a[i], 4);
        memcpy(&fb, &b[i], 4);
        /* float slack only for words that look like real floats (see damage-tests.md) */
        if ((a[i] << 1 == 0 || (ea >= 0x20 && ea < 0xa0)) && (b[i] << 1 == 0 || (eb >= 0x20 && eb < 0xa0))
            && fabs(fa - fb) <= 1e-5 + 1e-4 * fabs(fb)) {
            continue;
        }
        printf("FAIL %s: %s seed %u: world byte 0x%x: C 0x%08x (%g), asm 0x%08x (%g)\n",
            g_test, pName, pSeed, (unsigned)(i * 4), a[i], fa, b[i], fb);
        printf("     (o[] is 0x%x bytes each, actor[] at 0x%x, joint[] at 0x%x, m at 0x%x, v at 0x%x, f at 0x%x)\n",
            (unsigned)sizeof(tPhysics_object), (unsigned)offsetof(tPhys_world, actor),
            (unsigned)offsetof(tPhys_world, joint), (unsigned)offsetof(tPhys_world, m),
            (unsigned)offsetof(tPhys_world, v), (unsigned)offsetof(tPhys_world, f));
        g_failed = 1;
        return 0;
    }
    return 1;
}

#define PHYS_DIFF(NAME, C_CALL, ASM_CALL)                         \
    do {                                                          \
        unsigned int seed_;                                       \
        int bad_ = 0;                                             \
        if (g_trace) printf("  %s\n", NAME);                      \
        for (seed_ = 1; seed_ <= 3000 && bad_ < 3; seed_++) {     \
            tPhys_world* w = &g_pw;                               \
            br_vector3 ref_;                                      \
            BuildPhysWorld(seed_);                                \
            ref_ = gPhysics_reference_normal_comparison;          \
            g_pw_snapshot = g_pw;                                 \
            ResetPhysGlobals(seed_);                              \
            C_CALL;                                               \
            CapturePhysGlobals(&g_pw);                            \
            g_pw_c = g_pw;                                        \
            g_pw = g_pw_snapshot;                                 \
            gPhysics_reference_normal_comparison = ref_;          \
            ResetPhysGlobals(seed_);                              \
            w = &g_pw;                                            \
            ASM_CALL;                                             \
            CapturePhysGlobals(&g_pw);                            \
            if (!ComparePhysWorlds(NAME, seed_)) {                \
                bad_++;                                           \
            }                                                     \
        }                                                         \
    } while (0)

/* Each routine: C port and original asm agree on 3000 random worlds. */
static void test_asm_physics_leaves(void) {
    /* PHILGetObjectProperty switches through a jump table of original addresses */
    if (ASM_RelocateJumpTables() != 0) {
        C2TestFail("a jump table in asm_physics_leaves.c is not where the original has it (layout changed)");
        return;
    }
    PHYS_DIFF("PhysicsObjectApplyTorque",
        PhysicsObjectApplyTorque(&w->o[0], &w->v[0]),
        CALL_ASM_PhysicsObjectApplyTorque(&w->o[0], &w->v[0]));
    PHYS_DIFF("SignedTwiceAreaOf3DTriangle",
        w->f[0] = SignedTwiceAreaOf3DTriangle(&w->v[0], &w->v[1]),
        w->f[0] = CALL_ASM_SignedTwiceAreaOf3DTriangle(&w->v[0], &w->v[1]));
    PHYS_DIFF("FlagsAreGo",
        w->ret = FlagsAreGo(&w->o[0], &w->o[1]),
        w->ret = CALL_ASM_FlagsAreGo(&w->o[0], &w->o[1]));
    PHYS_DIFF("ApplyWaterOmegaBrake",
        ApplyWaterOmegaBrake(&w->o[0], &w->v[0]),
        CALL_ASM_ApplyWaterOmegaBrake(&w->o[0], &w->v[0]));
    PHYS_DIFF("UpdateCollisionObject",
        UpdateCollisionObject(&w->o[0]),
        CALL_ASM_UpdateCollisionObject(&w->o[0], 0));
    PHYS_DIFF("LevelOutOnSurface",
        LevelOutOnSurface(&w->o[0]),
        CALL_ASM_LevelOutOnSurface(&w->o[0], 0));
    PHYS_DIFF("InterpolateSingleObject",
        InterpolateSingleObject(&w->o[0], w->f[0] * 0.05f),
        CALL_ASM_InterpolateSingleObject(&w->o[0], 0, w->f[0] * 0.05f));
    PHYS_DIFF("FUN_004b8fe0",
        FUN_004b8fe0(&w->o[0], w->f[0] * 0.05f),
        CALL_ASM_FUN_004b8fe0(&w->o[0], 0, w->f[0] * 0.05f));
    PHYS_DIFF("TranslateObject",
        TranslateObject(&w->o[0]),
        CALL_ASM_TranslateObject(&w->o[0], 0));
    PHYS_DIFF("FUN_004be350",
        /* a rotation's 3x3 part: well conditioned (a near-singular random
         * matrix amplifies x87-vs-SSE rounding past any sane tolerance) */
        FUN_004be350(&w->f[12], &w->m[2].m[0][0]),
        CALL_ASM_FUN_004be350(&w->f[12], &w->m[2].m[0][0]));
    PHYS_DIFF("AddDoubleTorqueToMatrix",
        w->ret = AddDoubleTorqueToMatrix(&w->o[0]),
        w->ret = CALL_ASM_AddDoubleTorqueToMatrix(&w->o[0], 0));
    PHYS_DIFF("FUN_0049cb00",
        FUN_0049cb00(&w->o[0], &w->m[0], w->o[0].parent != NULL ? &w->m[1] : NULL),
        CALL_ASM_FUN_0049cb00(&w->o[0], &w->m[0], w->o[0].parent != NULL ? &w->m[1] : NULL));
    PHYS_DIFF("FUN_004b77b0",
        FUN_004b77b0(w->f, w->jdp, 1 + (int)(seed_ % 4)),
        CALL_ASM_FUN_004b77b0(w->f, w->jdp, 1 + (int)(seed_ % 4)));
    PHYS_DIFF("FUN_004c5830",
        w->ret = FUN_004c5830(w->mat, w->dim, (undefined4*)w->q),
        w->ret = CALL_ASM_FUN_004c5830(w->mat, w->dim, w->q));
    PHYS_DIFF("FUN_004c53b0",
        FUN_004c53b0(w->mat, w->q, w->rhs, w->x, w->dim),
        CALL_ASM_FUN_004c53b0(w->mat, w->q, w->rhs, w->x, w->dim));
    PHYS_DIFF("FUN_004c6200",
        w->ret = FUN_004c6200(&w->o[0], w->flat, 1 + (int)(seed_ % 6)),
        w->ret = CALL_ASM_FUN_004c6200(&w->o[0], w->flat, 1 + (int)(seed_ % 6)));
    PHYS_DIFF("MakeObjectListDoSomething",
        MakeObjectListDoSomething(&w->o[0]),
        CALL_ASM_MakeObjectListDoSomething(&w->o[0], 0));
    PHYS_DIFF("FUN_004b9650",
        (NoTranslationJoint1(w), w->ret = FUN_004b9650(&w->o[0], &w->o[1])),
        (NoTranslationJoint1(w), w->ret = CALL_ASM_FUN_004b9650(&w->o[0], &w->o[1])));
    PHYS_DIFF("RepositionObjectGroup",
        RepositionObjectGroup(&w->o[0], w->f[0] * 0.05f),
        CALL_ASM_RepositionObjectGroup(&w->o[0], 0, w->f[0] * 0.05f));
    PHYS_DIFF("FUN_004c28a0",
        FUN_004c28a0(&w->o[0], w->f[0] * 0.05f),
        CALL_ASM_FUN_004c28a0(&w->o[0], 0, w->f[0] * 0.05f));
    PHYS_DIFF("MergeBoundsIntoParent",
        MergeBoundsIntoParent(&w->o[0], (seed_ & 1) ? &w->box : NULL),
        CALL_ASM_MergeBoundsIntoParent(&w->o[0], (seed_ & 1) ? &w->box : NULL));
    PHYS_DIFF("ProcessDrag2",
        ProcessDrag2(&w->header, &w->o[0], w->f[1] + 3.f, (int)(seed_ & 8), &w->volume),
        CALL_ASM_ProcessDrag2(&w->header, &w->o[0], w->f[1] + 3.f, (int)(seed_ & 8), &w->volume));
    PHYS_DIFF("DRVector3Diminish",
        DRVector3Diminish(&w->v[0], &w->v[1]),
        CALL_ASM_DRVector3Diminish(&w->v[0], &w->v[1]));
    PHYS_DIFF("PHILGetObjectProperty",
        w->f[0] = PHILGetObjectProperty(&w->o[0], (int)(seed_ % 10)),
        w->f[0] = CALL_ASM_PHILGetObjectProperty(&w->o[0], (int)(seed_ % 10)));
    PHYS_DIFF("BuildUniversalJointAxes",
        BuildUniversalJointAxes(&w->m[0], &w->m[1], &w->v[0], &w->v[1], &w->v[2], &w->v[3], &w->v[4], &w->v[5]),
        CALL_ASM_BuildUniversalJointAxes(&w->m[0], &w->m[1], &w->v[0], &w->v[1], &w->v[2], &w->v[3], &w->v[4], &w->v[5]));
}

/* ---- more physics.c routines vs the original asm (asm_physics_leaves.c): contact correction
 * factors, placement face culling, pair overlap, grouping marks, joint frames, the scratch
 * allocator, and the row updates of the joint solver ---- */

int CALL_ASM_FUN_004c4850(float* pA, const float* pMatrix, int pFrom, int pTo, float* pB, const tU8* pPivot_indices);
int CALL_ASM_FUN_004c4f40(float* pA, const float* pSource, int pCount, float* pB, const tU8* pTable);
int CALL_ASM_FUN_004c5220(float* pParam1, float* pParam2, const float* pArg1, float* pArg2, const float* pArg3, const tU8* pArg4, int pArg5, void** pArg6, int pCount);
int CALL_ASM_FUN_004bddd0(tPhysics_object* pObject1, tPhysics_object* pObject2);
int CALL_ASM_FUN_004c0430(float* pFactors, void* pContact_list, int pCapacity, int pCount);
int CALL_ASM_FUN_004b73a0(tPhysics_object* pObject, const br_matrix34* pParent_matrix, const br_matrix34* pRoot_matrix);
int CALL_ASM_CullPlacementFaces(tPhysics_object* pObject, tPhysics_shape* pShape, br_matrix34* pMat);
int CALL_ASM_TestPairOverlap(tPhysics_object* pObj1, tPhysics_object* pObj2);
void* CALL_ASM_GetPhysicsScratchPointer(int pSize);
int CALL_ASM_IncreasePhysicsScratchPointer(int pSize);
/* not in physics.h: their real prototypes use physics.c-private types */
extern void C2_HOOK_FASTCALL FUN_004c4f40(float* pA, const float* pSource, int pCount, float* pB, const tU8* pTable);
extern void C2_HOOK_FASTCALL FUN_004c5220(float* pParam1, float* pParam2, const float* pArg1, float* pArg2, const float* pArg3, const tU8* pArg4, int pArg5, void** pArg6, int pCount);
extern tFace_ref gFace_list__car[300];
extern int gINT_006940a0;
extern void* gPhysics_other_buffer;
extern int gPhysics_other_buffer_capacity;
extern void* gPhysics_scratch_ptr;

/* The routine's inputs beyond BuildPhysWorld's, built from the seed alone (each side reseeds, as
 * g_rng is not part of the snapshot) and pushed into the globals they live in. */
static void PbPrepare(tPhys_world* w, unsigned int pSeed) {
    static const char* const identifiers[3] = { "ROAD", "!WALL", ">GATE" };
    br_vector3 centre;
    int i;
    int k;

    g_rng = pSeed * 40503u + 99u;
    for (i = 0; i < 3; i++) {
        strcpy(w->identifier[i], identifiers[i]);
        w->material[i].identifier = w->identifier[i];
        w->o[i].field_0x1df = (tU8)((pSeed >> i) & 1);
        /* small motion now and then, so FUN_004c0430 also takes its "no bad contact" path */
        if (pSeed % 3 == 0) {
            BrVector3Scale(&w->o[i].omega, &w->o[i].omega, 1e-3f);
            BrVector3Scale(&w->o[i].velocity_car_space, &w->o[i].velocity_car_space, 1e-3f);
        }
    }
    for (i = 0; i < 6; i++) {
        tCollision_contact* c = &w->contacts[i];

        c->object1 = &w->o[i % 3];
        c->object2 = (pSeed + i) % 3 == 0 ? NULL : &w->o[(i + 1) % 3];
        c->type = (pSeed + i) % 5 == 0 ? 0xb : ((pSeed + i) % 5 == 1 ? 5 : 1);
        RandVec(&c->normal, 1.f);
        BrVector3Normalise(&c->normal, &c->normal);
        RandVec(&c->field_0x38, 1.f);
        BrVector3Normalise(&c->field_0x38, &c->field_0x38);
        RandVec(&c->r1, 1.f);
        RandVec(&c->r2, 1.f);
        c->impulse = Rand(0.f, 2.f);
        c->field_0x10 = Rand(-.01f, .02f);
        w->contact_ptrs[i] = c;
    }
    for (i = 0; i < 8; i++) {
        w->factors[i] = -7.f;
    }
    /* faces around the actor, some well clear of the shape's box, some through it */
    for (i = 0; i < 8; i++) {
        tFace_ref* f = &w->faces[i];
        br_vector3 e1;
        br_vector3 e2;

        for (k = 0; k < 3; k++) {
            centre.v[k] = w->actor[0].t.t.mat.m[3][k] + Rand(-3.f, 3.f);
        }
        for (k = 0; k < 3; k++) {
            RandVec(&f->v[k], 1.5f);
            BrVector3Accumulate(&f->v[k], &centre);
        }
        BrVector3Sub(&e1, &f->v[1], &f->v[0]);
        BrVector3Sub(&e2, &f->v[2], &f->v[0]);
        BrVector3Cross(&f->normal, &e1, &e2);
        BrVector3Normalise(&f->normal, &f->normal);
        f->d = BrVector3Dot(&f->normal, &f->v[0]);
        /* never NULL: the original dereferences a face's material (and its identifier) unconditionally
         * on the keep path, as every track face has one */
        f->material = &w->material[(pSeed + i) % 3];
        f->flags = (pSeed + i) % 7 == 0 ? 0x80 : 0;
    }
    w->o[0].box_face_start = (int)(pSeed % 3);
    w->o[0].box_face_end = w->o[0].box_face_start + (int)((pSeed / 3) % 6);
    memcpy(gFace_list__car, w->faces, sizeof(w->faces));
    /* object bounds (field_0xf4) that overlap about half the time, and a second shape list */
    for (i = 0; i < 5; i++) {
        RandBounds(&w->o[i].field_0xf4, 1.5f);
        RandVec(&centre, 1.2f);
        BrVector3Accumulate(&w->o[i].field_0xf4.min, &centre);
        BrVector3Accumulate(&w->o[i].field_0xf4.max, &centre);
    }
    w->o[1].shape = (pSeed & 2) ? &w->shape[1] : NULL;
    w->o[2].shape = (pSeed & 2) ? &w->shape[1] : &w->shape[0];
    /* for half the worlds, o[1] and o[2] sit next to o[0] with collisions enabled, so that
     * TestPairOverlap gets past FlagsAreGo and the bounds test to the shape edge tests */
    if (pSeed & 4) {
        for (i = 0; i < 3; i++) {
            w->o[i].field_0x1a0 = 0;
            w->o[i].field_0x1a4 = 0;
            w->o[i].flags &= ~4;
            if (i != 0) {
                w->o[i].transform_matrix = w->o[0].transform_matrix;
                for (k = 0; k < 3; k++) {
                    w->o[i].transform_matrix.m[3][k] += Rand(-1.5f, 1.5f);
                }
            }
        }
    }
    /* frame flags (0x400 needs a parent) and joint limits for FUN_004b73a0 */
    for (i = 0; i < 5; i++) {
        tPhysics_joint* j = PHYS_JOINT(w, i);

        if (w->o[i].parent != NULL && ((pSeed >> (i + 3)) & 1)) {
            w->o[i].flags |= 0x400;
        }
        j->count_limits = (int)((pSeed + i) % 3);
        for (k = 0; k < j->count_limits; k++) {
            RandVec(&j->limits[k].child, 1.f);
            RandVec(&j->limits[k].parent, 1.f);
        }
    }
    /* grouping state for FUN_004bddd0: objects that share a non-zero mark form one ring through
     * field183_0x1d8 (it walks the ring to relabel a group), unmarked ones are in none */
    {
        tPhysics_object* first[3] = { NULL, NULL, NULL };
        tPhysics_object* last[3] = { NULL, NULL, NULL };

        for (i = 0; i < 5; i++) {
            int g = (int)((pSeed >> (2 * i)) % 3);

            w->o[i].field_0x1dc = g == 0 ? 0 : (tU8)(g + 2 * (int)(pSeed % 3));
            w->o[i].field183_0x1d8 = NULL;
            if (g != 0) {
                if (last[g] != NULL) {
                    last[g]->field183_0x1d8 = &w->o[i];
                } else {
                    first[g] = &w->o[i];
                }
                last[g] = &w->o[i];
            }
        }
        for (i = 1; i < 3; i++) {
            if (last[i] != NULL) {
                last[i]->field183_0x1d8 = first[i];
            }
        }
    }
    gINT_006940a0 = 7 + (int)(pSeed % 5);
    gPhysics_other_buffer = w->scratch;
    gPhysics_other_buffer_capacity = sizeof(w->scratch);
    gPhysics_scratch_ptr = w->scratch + 4 * (pSeed % 32);
}

/* What the routine left in the globals, copied into the world for the comparison. */
static void PbCapture(tPhys_world* w) {
    memcpy(w->faces, gFace_list__car, sizeof(w->faces));
    w->marks[0] = gINT_006940a0;
    w->marks[1] = (int)((tU8*)gPhysics_scratch_ptr - w->scratch);
}

#define PB_DIFF(NAME, C_CALL, ASM_CALL)                                  \
    PHYS_DIFF(NAME, (PbPrepare(w, seed_), C_CALL, PbCapture(w)),         \
        (PbPrepare(w, seed_), ASM_CALL, PbCapture(w)))

/* Each routine: C port and original asm agree on 3000 random worlds. */
static void test_asm_physics_batch(void) {
    static tFace_ref saved_faces[8];
    void* saved_buffer = gPhysics_other_buffer;
    void* saved_ptr = gPhysics_scratch_ptr;
    int saved_capacity = gPhysics_other_buffer_capacity;
    int saved_mark = gINT_006940a0;

    memcpy(saved_faces, gFace_list__car, sizeof(saved_faces));
    PB_DIFF("FUN_004c0430",
        w->ret = FUN_004c0430(w->factors, w->contact_ptrs, 8, 1 + (int)(seed_ % 6)),
        w->ret = CALL_ASM_FUN_004c0430(w->factors, w->contact_ptrs, 8, 1 + (int)(seed_ % 6)));
    PB_DIFF("CullPlacementFaces",
        w->ret = CullPlacementFaces(&w->o[0], &w->shape[0], &w->m[0]),
        w->ret = CALL_ASM_CullPlacementFaces(&w->o[0], &w->shape[0], &w->m[0]));
    PB_DIFF("TestPairOverlap",
        w->ret = TestPairOverlap(&w->o[(seed_ / 2) % 3], &w->o[1 + seed_ % 2]),
        w->ret = CALL_ASM_TestPairOverlap(&w->o[(seed_ / 2) % 3], &w->o[1 + seed_ % 2]));
    /* never a NULL second object: the original reads pObject2->parent first (its NULL branch is dead) */
    PB_DIFF("FUN_004bddd0",
        FUN_004bddd0(&w->o[(seed_ / 5) % 3], &w->o[seed_ % 5]),
        CALL_ASM_FUN_004bddd0(&w->o[(seed_ / 5) % 3], &w->o[seed_ % 5]));
    PB_DIFF("FUN_004b73a0",
        FUN_004b73a0(&w->o[0], &w->m[0], &w->m[1]),
        CALL_ASM_FUN_004b73a0(&w->o[0], &w->m[0], &w->m[1]));
    PB_DIFF("GetPhysicsScratchPointer",
        w->ret = (int)((tU8*)GetPhysicsScratchPointer(4 * (int)(seed_ % 30)) - w->scratch),
        w->ret = (int)((tU8*)CALL_ASM_GetPhysicsScratchPointer(4 * (int)(seed_ % 30)) - w->scratch));
    PB_DIFF("IncreasePhysicsScratchPointer",
        IncreasePhysicsScratchPointer(4 * (int)(seed_ % 30)),
        CALL_ASM_IncreasePhysicsScratchPointer(4 * (int)(seed_ % 30)));
    memcpy(gFace_list__car, saved_faces, sizeof(saved_faces));
    gPhysics_other_buffer = saved_buffer;
    gPhysics_scratch_ptr = saved_ptr;
    gPhysics_other_buffer_capacity = saved_capacity;
    gINT_006940a0 = saved_mark;
}

/* FUN_004c5220's per-group block: the layout of physics.c's private tPhysics_group_data (x86). */
typedef struct {
    int count;
    void* data;
    tU8 unknown[0x14 - 0x8];
    float* field_0x14;
    float* field_0x18;
} tPs_group;

/* The joint solver's 100-wide row-major systems (only the top-left pTo x pTo block is live). */
typedef struct {
    float a[100 * 100];
    float b[100 * 100];
    float src[100 * 100];
    tU8 table[100];
    float out[16];
    float rhs[100];
    tPs_group groups[3];
    void* group_ptrs[3];
    float group_rows[3][2][16];
    int from;
    int to;
    int group_count;
} tPs_world;

static tPs_world g_ps;
static tPs_world g_ps_snapshot;
static tPs_world g_ps_c;

/* A random system of pTo <= 12 rows with a permutation table, and up to three groups that
 * together cover at most pTo rows (FUN_004c5220 hands the rest to FUN_004c4850 / FUN_004c4f40). */
static void BuildPsWorld(unsigned int pSeed) {
    tPs_world* w = &g_ps;
    int i;
    int j;
    int total;

    memset(w, 0, sizeof(*w));
    g_rng = pSeed * 2246822519u + 3u;
    w->from = (int)(pSeed % 6);
    w->to = w->from + 1 + (int)((pSeed / 6) % 6);
    for (i = 0; i < 100; i++) {
        w->table[i] = (tU8)i;
    }
    for (i = 0; i < w->to + 2; i++) {
        int k = (int)(Rand(0.f, 15.99f));
        tU8 t = w->table[i];
        w->table[i] = w->table[k];
        w->table[k] = t;
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            w->a[i * 100 + j] = Rand(-1.f, 1.f);
            w->b[i * 100 + j] = Rand(-1.f, 1.f);
            w->src[i * 100 + j] = Rand(-1.f, 1.f);
        }
        w->rhs[i] = Rand(-3.f, 3.f);
    }
    /* well-conditioned B: diagonally dominant, as the solver's Q/R factors are */
    for (i = 0; i < 16; i++) {
        w->b[i * 101] += 3.f;
        w->src[i * 101] += 3.f;
    }
    w->group_count = 1 + (int)(pSeed % 3);
    total = 0;
    for (i = 0; i < w->group_count; i++) {
        tPs_group* g = &w->groups[i];
        int count = 1 + (int)((pSeed >> (2 * i)) % 3);

        if (total + count > w->to) {
            count = w->to - total;
        }
        g->count = count;
        g->field_0x14 = w->group_rows[i][0];
        g->field_0x18 = w->group_rows[i][1];
        for (j = 0; j < 16; j++) {
            w->group_rows[i][0][j] = Rand(-1.f, 1.f);
            w->group_rows[i][1][j] = Rand(-1.f, 1.f);
        }
        w->group_ptrs[i] = g;
        total += count;
    }
}

static int ComparePsWorlds(const char* pName, unsigned int pSeed) {
    const unsigned int* a = (const unsigned int*)&g_ps_c;
    const unsigned int* b = (const unsigned int*)&g_ps;
    size_t i;

    for (i = 0; i < sizeof(tPs_world) / 4; i++) {
        unsigned int ea = (a[i] >> 23) & 0xff;
        unsigned int eb = (b[i] >> 23) & 0xff;
        float fa;
        float fb;

        if (a[i] == b[i]) {
            continue;
        }
        memcpy(&fa, &a[i], 4);
        memcpy(&fb, &b[i], 4);
        if ((a[i] << 1 == 0 || (ea >= 0x20 && ea < 0xa0)) && (b[i] << 1 == 0 || (eb >= 0x20 && eb < 0xa0))
            && fabs(fa - fb) <= 1e-5 + 1e-4 * fabs(fb)) {
            continue;
        }
        C2TestFail("%s seed %u: solver world byte 0x%x (b at 0x%x, src at 0x%x, table at 0x%x): C 0x%08x (%g), asm 0x%08x (%g)", pName, pSeed, (unsigned)(i * 4), (unsigned)offsetof(tPs_world, b), (unsigned)offsetof(tPs_world, src),
            (unsigned)offsetof(tPs_world, table), a[i], fa, b[i], fb);
        return 0;
    }
    return 1;
}

#define PS_DIFF(NAME, C_CALL, ASM_CALL)                           \
    do {                                                          \
        unsigned int seed_;                                       \
        int bad_ = 0;                                             \
        for (seed_ = 1; seed_ <= 1500 && bad_ < 3; seed_++) {     \
            tPs_world* w = &g_ps;                                 \
            BuildPsWorld(seed_);                                  \
            g_ps_snapshot = g_ps;                                 \
            C_CALL;                                               \
            g_ps_c = g_ps;                                        \
            g_ps = g_ps_snapshot;                                 \
            ASM_CALL;                                             \
            if (!ComparePsWorlds(NAME, seed_)) {                  \
                bad_++;                                           \
            }                                                     \
        }                                                         \
    } while (0)

/* The joint solver's row updates: C port and original asm agree on 1500 random systems each
 * (each world is ~120 KB, so fewer seeds than the small benches; every from/to pair is covered). */
static void test_asm_physics_solver(void) {
    PS_DIFF("FUN_004c4850",
        FUN_004c4850(w->a, w->src, w->from, w->to, w->b, w->table),
        CALL_ASM_FUN_004c4850(w->a, w->src, w->from, w->to, w->b, w->table));
    PS_DIFF("FUN_004c4f40",
        FUN_004c4f40(w->a, w->src, w->to - 1, w->b, w->table),
        CALL_ASM_FUN_004c4f40(w->a, w->src, w->to - 1, w->b, w->table));
    PS_DIFF("FUN_004c5220",
        FUN_004c5220(w->a, w->b, w->src, w->out, w->rhs, w->table, w->to, w->group_ptrs, w->group_count),
        CALL_ASM_FUN_004c5220(w->a, w->b, w->src, w->out, w->rhs, w->table, w->to, w->group_ptrs, w->group_count));
}
#endif

/* ---- CullPlacementFaces (0x00423320): the same function as raycast.c's FUN_00423320 ---- */

extern tFace_ref gFace_list__car[300];

/* Triangle a, b, c (counter-clockwise seen from its front) with plane normal and d. */
static void MakeCullFace(tFace_ref* f, float ax, float ay, float az, float bx, float by, float bz,
    float cx, float cy, float cz, br_material* pMaterial, int pFlags) {
    br_vector3 e1;
    br_vector3 e2;

    memset(f, 0, sizeof(*f));
    BrVector3Set(&f->v[0], ax, ay, az);
    BrVector3Set(&f->v[1], bx, by, bz);
    BrVector3Set(&f->v[2], cx, cy, cz);
    BrVector3Sub(&e1, &f->v[1], &f->v[0]);
    BrVector3Sub(&e2, &f->v[2], &f->v[0]);
    BrVector3Cross(&f->normal, &e1, &e2);
    BrVector3Normalise(&f->normal, &f->normal);
    f->d = BrVector3Dot(&f->normal, &f->v[0]);
    f->material = pMaterial;
    f->flags = pFlags;
}

/* A unit-half-size box body with its actor at (0, 1, 0), and five track faces: the ground just
 * under it ("ROAD", flagged from an earlier cull), the same ground as a "!WALL" and a ">GATE"
 * (pass-through materials), the ground far below, and a ground triangle beside the box. */
static void CullScene(tPhysics_object* pObj, br_actor* pActor, tPhysics_shape* pShape, br_material* pMaterials) {
    static char road[] = "ROAD";
    static char wall[] = "!WALL";
    static char gate[] = ">GATE";

    memset(pObj, 0, sizeof(*pObj));
    memset(pActor, 0, sizeof(*pActor));
    memset(pShape, 0, sizeof(*pShape));
    memset(pMaterials, 0, 3 * sizeof(*pMaterials));
    pMaterials[0].identifier = road;
    pMaterials[1].identifier = wall;
    pMaterials[2].identifier = gate;
    pObj->actor = pActor;
    BrMatrix34Translate(&pActor->t.t.mat, 0.f, 1.f, 0.f);
    pObj->transform_matrix = pActor->t.t.mat;
    pShape->common.type = kCollisionShapeType_Box;
    BrVector3Set(&pShape->common.bb.min, -1.f, -1.f, -1.f);
    BrVector3Set(&pShape->common.bb.max, 1.f, 1.f, 1.f);
    MakeCullFace(&gFace_list__car[0], -5.f, .5f, 5.f, 5.f, .5f, 5.f, 0.f, .5f, -5.f, &pMaterials[0], 0x80);
    MakeCullFace(&gFace_list__car[1], -5.f, .5f, 5.f, 5.f, .5f, 5.f, 0.f, .5f, -5.f, &pMaterials[1], 0);
    MakeCullFace(&gFace_list__car[2], -5.f, .5f, 5.f, 5.f, .5f, 5.f, 0.f, .5f, -5.f, &pMaterials[2], 0);
    MakeCullFace(&gFace_list__car[3], -5.f, -9.f, 5.f, 5.f, -9.f, 5.f, 0.f, -9.f, -5.f, &pMaterials[0], 0);
    MakeCullFace(&gFace_list__car[4], 20.f, .5f, 5.f, 30.f, .5f, 5.f, 25.f, .5f, -5.f, &pMaterials[0], 0);
    pObj->box_face_start = 0;
    pObj->box_face_end = 5;
}

/* Invariant: CullPlacementFaces keeps (counts and unflags) the faces whose plane crosses the
 * shape's world box, flags the rest 0x80, flags kept '!' and '>' faces without counting them, and
 * leaves the same faces and bounds as FUN_00423320, whose asm is the same code. A triangle in a
 * crossing plane but beside the box is kept too: the original's per-axis vertex test sets 0x80,
 * but the keep path clears it again (L0042364a: `and dl, 0x7f`). The old C body culled every face
 * here (its per-axis slab test rejects any plane with a zero normal component, i.e. all flat
 * ground), flagged none of them, and shifted the refreshed bounds into the world frame. */
static void test_cull_placement_faces(void) {
    static tPhysics_object obj;
    static br_actor actor;
    static tPhysics_shape shape_a, shape_b;
    static br_material materials[3];
    static tFace_ref faces_a[5];
    br_matrix34 identity;
    int count_a;
    int count_b;

    BrMatrix34Identity(&identity);
    CullScene(&obj, &actor, &shape_a, materials);
    count_a = CullPlacementFaces(&obj, &shape_a, &identity);
    memcpy(faces_a, gFace_list__car, sizeof(faces_a));
    CullScene(&obj, &actor, &shape_b, materials);
    count_b = FUN_00423320(&obj, &shape_b, &identity);

    ExpectNear("two faces kept", count_a, 2, 0.);
    ExpectNear("the ground under the box is kept and unflagged", faces_a[0].flags & 0x80, 0, 0.);
    ExpectNear("a kept '!' face is flagged", faces_a[1].flags & 0x80, 0x80, 0.);
    ExpectNear("a kept '>' face is flagged", faces_a[2].flags & 0x80, 0x80, 0.);
    ExpectNear("the ground far below is flagged", faces_a[3].flags & 0x80, 0x80, 0.);
    ExpectNear("the triangle beside the box is kept (vertex test result discarded)", faces_a[4].flags & 0x80, 0, 0.);
    ExpectNear("refreshed bounds stay in the shape's frame (min y)", shape_a.common.field_0x1c.min.v[1], -1., 1e-6);
    ExpectNear("refreshed bounds stay in the shape's frame (max y)", shape_a.common.field_0x1c.max.v[1], 1., 1e-6);
    ExpectNear("same count as FUN_00423320", count_a, count_b, 0.);
    ExpectNear("same faces as FUN_00423320", memcmp(faces_a, gFace_list__car, sizeof(faces_a)), 0, 0.);
    ExpectNear("same refreshed bounds as FUN_00423320",
        memcmp(&shape_a.common.field_0x1c, &shape_b.common.field_0x1c, sizeof(br_bounds3)), 0, 0.);
    memset(gFace_list__car, 0, sizeof(faces_a));
}

/* ---- GetPhysicsScratchPointer / IncreasePhysicsScratchPointer (0x004c5c70 / 0x004c5cb0) ---- */

extern void* gPhysics_other_buffer;
extern int gPhysics_other_buffer_capacity;
extern void* gPhysics_scratch_ptr;

/* Invariant: Get returns the current scratch pointer without moving it, Increase moves it by
 * exactly pSize bytes, and a request that ends exactly at the buffer's end is allowed (the
 * original tests ptr + size > end, with `jbe` passing equality). */
static void test_physics_scratch_pointer(void) {
    static tU8 buffer[64];
    void* saved_buffer = gPhysics_other_buffer;
    void* saved_ptr = gPhysics_scratch_ptr;
    int saved_capacity = gPhysics_other_buffer_capacity;

    gPhysics_other_buffer = buffer;
    gPhysics_other_buffer_capacity = sizeof(buffer);
    gPhysics_scratch_ptr = buffer + 8;
    ExpectNear("Get returns the current pointer", (double)((tU8*)GetPhysicsScratchPointer(16) - buffer), 8., 0.);
    ExpectNear("Get does not move it", (double)((tU8*)gPhysics_scratch_ptr - buffer), 8., 0.);
    IncreasePhysicsScratchPointer(16);
    ExpectNear("Increase moves it by the size", (double)((tU8*)gPhysics_scratch_ptr - buffer), 24., 0.);
    ExpectNear("a request ending at the buffer end is allowed", (double)((tU8*)GetPhysicsScratchPointer(40) - buffer), 24., 0.);
    IncreasePhysicsScratchPointer(40);
    ExpectNear("the pointer reaches the end", (double)((tU8*)gPhysics_scratch_ptr - buffer), 64., 0.);
    gPhysics_other_buffer = saved_buffer;
    gPhysics_scratch_ptr = saved_ptr;
    gPhysics_other_buffer_capacity = saved_capacity;
}

/* ---- FUN_004bddd0 (0x004bddd0): put two bodies' groups together ---- */

extern int gINT_006940a0;

/* Invariant: two ungrouped bodies get the next free mark (gINT_006940a0, then incremented) and
 * form a ring of two through field183_0x1d8; a hinged child takes its parent's mark; joining a
 * third, already grouped body relabels its whole ring with the first group's mark and splices
 * the two rings into one. A body jointed to a parent stands for its root. */
static void test_group_marks(void) {
    static tPhysics_object a, b, c, d, child;
    static float joint_raw[(sizeof(tPhysics_joint) + 3) / 4];
    tPhysics_joint* hinge = (tPhysics_joint*)joint_raw;
    int saved_mark = gINT_006940a0;

    memset(&a, 0, sizeof(a));
    memset(&b, 0, sizeof(b));
    memset(&c, 0, sizeof(c));
    memset(&d, 0, sizeof(d));
    memset(&child, 0, sizeof(child));
    memset(joint_raw, 0, sizeof(joint_raw));
    hinge->type = eJoint_hinge;
    child.parent = &a;
    child.physics_joint1 = hinge;
    a.child = &child;
    gINT_006940a0 = 5;

    FUN_004bddd0(&child, &b);
    ExpectNear("the root takes the next mark", a.field_0x1dc, 5., 0.);
    ExpectNear("the other body too", b.field_0x1dc, 5., 0.);
    ExpectNear("the hinged child too", child.field_0x1dc, 5., 0.);
    ExpectNear("the mark counter moves on", gINT_006940a0, 6., 0.);
    ExpectNear("a ring of two", (double)(a.field183_0x1d8 == &b && b.field183_0x1d8 == &a), 1., 0.);

    /* c and d: a second group of two, mark 6 */
    FUN_004bddd0(&c, &d);
    ExpectNear("second group's mark", c.field_0x1dc, 6., 0.);
    FUN_004bddd0(&a, &c);
    ExpectNear("the second group is relabelled", (double)(c.field_0x1dc == 5 && d.field_0x1dc == 5), 1., 0.);
    ExpectNear("one ring of four", (double)(a.field183_0x1d8 == &c && c.field183_0x1d8 == &d && d.field183_0x1d8 == &b && b.field183_0x1d8 == &a), 1., 0.);
    ExpectNear("joining groups takes no new mark", gINT_006940a0, 7., 0.);
    FUN_004bddd0(&b, &d);
    ExpectNear("bodies already in one group: nothing changes", (double)(a.field183_0x1d8 == &c && b.field183_0x1d8 == &a), 1., 0.);
    gINT_006940a0 = saved_mark;
}

/* The offsets go through size_t arguments: VS 2019 x86 crashes (C1001) on `(double)offsetof(...)` here. */
static void ExpectSameOffset(const char* pWhat, size_t pA, size_t pB) {
    ExpectNear(pWhat, (double)pA, (double)pB, 0.0);
}

#define EXPECT_SAME_OFFSET(A, fa, B, fb) \
    ExpectSameOffset(#A "." #fa " offset == " #B "." #fb, offsetof(A, fa), offsetof(B, fb))

/* Invariant: tCollision_contact, tQuickHinge_record, tPhysics_joint_force and
 * tPhysics_joint_data are views of one constraint record (contacts and joint
 * limits share a buffer that the solver walks with a single stride), so they
 * have the same size and every field shared between them sits at the same
 * offset on every target. tQuickHinge_record's slot at 0x0c used to be a float,
 * which on 64-bit shifted everything after it by 4 bytes against the other views. */
static void test_constraint_record_views_share_layout(void) {
    ExpectNear("sizeof tQuickHinge_record == sizeof tCollision_contact",
        (double)sizeof(tQuickHinge_record), (double)sizeof(tCollision_contact), 0.0);
    ExpectNear("sizeof tPhysics_joint_force == sizeof tCollision_contact",
        (double)sizeof(tPhysics_joint_force), (double)sizeof(tCollision_contact), 0.0);
    ExpectNear("sizeof tPhysics_joint_data == sizeof tCollision_contact",
        (double)sizeof(tPhysics_joint_data), (double)sizeof(tCollision_contact), 0.0);
    if (sizeof(void*) == 4) {
        ExpectNear("sizeof tCollision_contact is the original 0x60", (double)sizeof(tCollision_contact), 0x60, 0.0);
    }

    EXPECT_SAME_OFFSET(tQuickHinge_record, object1, tCollision_contact, object1);
    EXPECT_SAME_OFFSET(tQuickHinge_record, object2, tCollision_contact, object2);
    EXPECT_SAME_OFFSET(tQuickHinge_record, field_0x0c, tCollision_contact, field_0xc);
    EXPECT_SAME_OFFSET(tQuickHinge_record, field_0x10, tCollision_contact, field_0x10);
    EXPECT_SAME_OFFSET(tQuickHinge_record, field_0x14, tCollision_contact, r1);
    EXPECT_SAME_OFFSET(tQuickHinge_record, field_0x20, tCollision_contact, r2);
    EXPECT_SAME_OFFSET(tQuickHinge_record, field_0x2c, tCollision_contact, normal);
    EXPECT_SAME_OFFSET(tQuickHinge_record, field_0x38, tCollision_contact, field_0x38);
    EXPECT_SAME_OFFSET(tQuickHinge_record, field_0x44, tCollision_contact, impulse1);
    EXPECT_SAME_OFFSET(tQuickHinge_record, type, tCollision_contact, type);

    EXPECT_SAME_OFFSET(tPhysics_joint_force, object_a, tCollision_contact, object1);
    EXPECT_SAME_OFFSET(tPhysics_joint_force, field_0xc, tCollision_contact, field_0xc);
    EXPECT_SAME_OFFSET(tPhysics_joint_force, point_a, tCollision_contact, r1);
    EXPECT_SAME_OFFSET(tPhysics_joint_force, direction_a, tCollision_contact, normal);
    EXPECT_SAME_OFFSET(tPhysics_joint_force, field_0x44, tCollision_contact, impulse1);
    EXPECT_SAME_OFFSET(tPhysics_joint_force, type, tCollision_contact, type);

    EXPECT_SAME_OFFSET(tPhysics_joint_data, object1, tCollision_contact, object1);
    EXPECT_SAME_OFFSET(tPhysics_joint_data, field_0x0c, tCollision_contact, field_0xc);
    EXPECT_SAME_OFFSET(tPhysics_joint_data, anchor1, tCollision_contact, r1);
    EXPECT_SAME_OFFSET(tPhysics_joint_data, axis1, tCollision_contact, normal);
    EXPECT_SAME_OFFSET(tPhysics_joint_data, field_0x5c, tCollision_contact, type);
}

/* Insert one contact at t into the sorted list pForces (n records so far) of two identity-placed
 * objects; returns the new record count. */
static int InsertTestContact(tPhysics_joint_force* pForces, int pCount, float pT, tPhysics_object* pA, tPhysics_object* pB) {
    br_vector3 point = { { 0.f, 0.f, 0.f } };
    br_vector3 normal = { { 0.f, 1.f, 0.f } };

    return AddObjectObjectForce(pForces, &point, pT, &point, &normal, pCount, pA, pB, 5, NULL, 0.f);
}

/* Invariant: the buffers DoCollisions hands to SetUpQuickHingeData keep every access of
 * AddObjectObjectForce inside the buffer object. That function shifts the contact list with
 * `j >= i` (original behaviour), so inserting at slot 0 reads the record in front of the list, and
 * it writes a sentinel up to 3 records after the list start. Regression for the
 * stack-buffer-overflow AddressSanitizer reported in test_head_on (DoCollisions' plain 0x28-record
 * buffers had nothing in front of the first contact). This test pins the buffer contract (guard
 * record read by the slot-0 insert, tail slack for the sentinel, nothing written outside); the
 * end-to-end check that DoCollisions really uses such buffers is test_head_on under
 * AddressSanitizer (see the CI "ASan physics" step). */
static void test_contact_scratch_bounds(void) {
    static tPhysics_object obj_a, obj_b;
    const size_t pad = 4 * sizeof(tCollision_contact);
    const size_t scratch_size = sizeof(tContact_scratch);
    unsigned char* block = (unsigned char*)malloc(pad + scratch_size + pad);
    tContact_scratch* scratch;
    tCollision_contact* contacts;
    tPhysics_joint_force* forces;
    size_t i;
    int count;
    int canaries_intact = 1;

    if (block == NULL) {
        C2TestFail("allocate scratch block: malloc failed");
        return;
    }
    memset(block, 0xa5, pad + scratch_size + pad);
    BrMatrix34Identity(&obj_a.transform_matrix);
    BrMatrix34Identity(&obj_b.transform_matrix);
    scratch = (tContact_scratch*)(block + pad);
    memset(scratch, 0, scratch_size);
    contacts = InitContactScratch(scratch);

    ExpectNear("usable contacts start after the guard record",
        (double)((unsigned char*)contacts - (unsigned char*)scratch), (double)sizeof(tCollision_contact), 0.0);
    ExpectNear("guard + capacity + tail records",
        (double)scratch_size, (double)((1 + 0x28 + 4) * sizeof(tCollision_contact)), 0.0);

    /* the record in front of the list is what an insertion at slot 0 reads: it has to be ours */
    scratch->records[0].impulse1.v[0] = 123.f;
    forces = (tPhysics_joint_force*)contacts;
    count = InsertTestContact(forces, 0, .5f, &obj_a, &obj_b);
    ExpectNear("first insert: count", count, 1, 0.0);
    count = InsertTestContact(forces, count, .25f, &obj_a, &obj_b);
    ExpectNear("insert before the first: count", count, 2, 0.0);
    count = InsertTestContact(forces, count, .75f, &obj_a, &obj_b);
    ExpectNear("insert at the end: count", count, 3, 0.0);
    ExpectNear("sorted: slot 0", forces[0].field_0x0, .25, 1e-6);
    ExpectNear("sorted: slot 1", forces[1].field_0x0, .5, 1e-6);
    ExpectNear("sorted: slot 2", forces[2].field_0x0, .75, 1e-6);
    ExpectNear("end-of-list sentinel", forces[3].field_0x0, 2., 1e-6);
    ExpectNear("slot 0 took its untouched field from the guard record in front", forces[0].field_0x44.v[0], 123., 0.0);

    /* a list that starts at the last contact slot puts its sentinel into the tail records */
    forces = (tPhysics_joint_force*)&contacts[0x28 - 1];
    count = InsertTestContact(forces, 0, .5f, &obj_a, &obj_b);
    count = InsertTestContact(forces, count, .25f, &obj_a, &obj_b);
    count = InsertTestContact(forces, count, .75f, &obj_a, &obj_b);
    ExpectNear("list at the end of the buffer: count", count, 3, 0.0);
    ExpectNear("list at the end: sentinel lands in the tail slack", ((tPhysics_joint_force*)&contacts[0x28 - 1])[3].field_0x0, 2., 1e-6);

    for (i = 0; i < pad; i++) {
        if (block[i] != 0xa5 || block[pad + scratch_size + i] != 0xa5) {
            canaries_intact = 0;
        }
    }
    ExpectNear("nothing written outside the scratch object", canaries_intact, 1, 0.0);
    free(block);
}

extern tCollision_shape_polyhedron_data* C2_HOOK_FASTCALL FUN_00421fd0(int pCount_points);

/* An allocator that puts a fence behind every block and looks at it when the block is freed. */
enum { FENCE_SIZE = 64 };
static size_t g_fenced_size;  /* of the last block */
static int g_broken_fences;

static void* C2_HOOK_CDECL FencedAllocate(br_size_t pSize, br_uint_8 pType) {
    size_t* block = malloc(2 * sizeof(size_t) + pSize + FENCE_SIZE);

    (void)pType;
    block[0] = g_fenced_size = pSize;
    memset(block + 2, 0, pSize);
    memset((tU8*)(block + 2) + pSize, 0xa5, FENCE_SIZE);
    return block + 2;
}

static void C2_HOOK_CDECL FencedFree(void* pBlock) {
    size_t* block = (size_t*)pBlock - 2;
    int i;

    for (i = 0; i < FENCE_SIZE; i++) {
        if (((tU8*)pBlock)[block[0] + i] != 0xa5) {
            g_broken_fences++;
            break;
        }
    }
    free(block);
}

static br_size_t C2_HOOK_CDECL FencedInquire(br_uint_8 pType) {
    (void)pType;
    return 0;
}

static br_uint_32 C2_HOOK_CDECL FencedAlign(br_uint_8 pType) {
    (void)pType;
    return 1;
}

static br_allocator g_fenced_allocator = { "physics_tests", FencedAllocate, FencedFree, FencedInquire, FencedAlign };

/* The planes of a polyhedron in the block that was allocated last: at an address that floats can be read from on every
 * processor, and with room for pCount_planes. */
static void ExpectPlanesFit(const char* pWhat, const void* pBlock, const tCollision_shape_polyhedron_data* pPolyhedron, int pCount_planes) {
    char name[96];

    sprintf(name, "%s: planes start at a multiple of 4", pWhat);
    ExpectInt(name, (long long)((uintptr_t)pPolyhedron->planes % 4), 0);
    sprintf(name, "%s: planes fit", pWhat);
    ExpectTrue(name, (size_t)((const tU8*)(pPolyhedron->planes + pCount_planes) - (const tU8*)pBlock) <= g_fenced_size);
}

/* The points, edges and planes of a polyhedron follow its header in one block. Invariant: there is room for all that the
 * number of points can lead to, and the planes are aligned. Regressions: the sizes counted on the header of a 32-bit game,
 * so that the last planes did not fit elsewhere, and with an odd number of points the planes began in the middle of a word,
 * where 32-bit ARM processors cannot read floats. */
static void test_polyhedron_blocks_have_room(void) {
    br_allocator* previous = BrAllocatorSet(&g_fenced_allocator);
    int n;

    for (n = 4; n <= 9; n++) {
        tCollision_shape_polyhedron_data* bare;
        tCollision_shape_polyhedron* shape;

        bare = FUN_00421fd0(n);
        ExpectPlanesFit("bare polyhedron", bare, bare, 2 * (n - 2));
        BrMemFree(bare);
        shape = AllocateShapePolyhedron(n, kMem_collision_shape);
        ExpectPlanesFit("polyhedron", shape, &shape->polyhedron, 2 * (n - 2));
        BrMemFree(shape);
        shape = AllocateShapeWireframePolyhedron(n, kMem_collision_shape);
        ExpectPlanesFit("wireframe polyhedron", shape, &shape->polyhedron, n + 2);
        BrMemFree(shape);
    }
    BrAllocatorSet(previous);
}

/* FUN_004222c0 builds the hull of a model in a block of its own. Invariant: a hull that needs all 12 planes that 8 points
 * can lead to stays inside it. */
static void test_hull_of_eight_points_has_room(void) {
    /* On a sphere, no four in one plane: 12 triangles. */
    static const br_vector3 points[8] = {
        { { 0.f, 1.f, 0.f } }, { { 0.9f, 0.4f, 0.17f } }, { { -0.3f, 0.5f, 0.81f } }, { { -0.6f, 0.45f, -0.66f } },
        { { 0.75f, -0.35f, 0.56f } }, { { -0.8f, -0.4f, 0.45f } }, { { 0.2f, -0.45f, -0.87f } }, { { 0.05f, -1.f, 0.05f } },
    };
    br_model* model = BrModelAllocate("ball", 8, 12);
    br_allocator* previous;
    int indices[8];
    int count_points = 0;
    int i;

    for (i = 0; i < 8; i++) {
        model->vertices[i].p = points[i];
    }
    previous = BrAllocatorSet(&g_fenced_allocator);
    g_broken_fences = 0;
    FUN_004222c0(&count_points, indices, model, 8, 8);
    ExpectInt("all points", count_points, 8);
    ExpectInt("nothing is written behind the block", g_broken_fences, 0);
    BrAllocatorSet(previous);
    BrModelFree(model);
}

/* The rows of pObject's matrix as the receiver of a network message sees them, against what was sent. */
static void ExpectSentPosition(const char* pName, int pJoint_type, int pSize) {
    static tPhysics_object sent;
    static tPhysics_object received;
    static tPhysics_object parent;
    static tPhysics_joint joint;
    tU8 buffer[0x28];
    br_matrix34 turn;
    char name[96];
    int i;

    memset(&sent, 0, sizeof(sent));
    memset(&parent, 0, sizeof(parent));
    memset(&joint, 0, sizeof(joint));
    BrMatrix34Identity(&parent.transform_matrix);
    /* A turn on all three axes, so that the four numbers of the quaternion differ. */
    BrMatrix34RotateX(&turn, BR_ANGLE_DEG(20));
    BrMatrix34PostRotateY(&turn, BR_ANGLE_DEG(50));
    BrMatrix34PostRotateZ(&turn, BR_ANGLE_DEG(100));
    sent.transform_matrix = turn;
    if (pJoint_type != 0) {
        joint.type = pJoint_type;
        joint.hinge_axis.v[0] = 1.f;
        sent.physics_joint1 = &joint;
        sent.parent = &parent;
    }
    received = sent;
    BrMatrix34Identity(&received.transform_matrix);

    sprintf(name, "%s: size of the message", pName);
    ExpectInt(name, GetObjectNetworkStuff(&sent, buffer, sizeof(buffer)), pSize);
    sprintf(name, "%s: bytes read", pName);
    ExpectInt(name, SetObjectNetworkStuff(buffer, &received, 0), pSize);
    for (i = 0; i < 9; i++) {
        sprintf(name, "%s: matrix %d,%d", pName, i / 3, i % 3);
        ExpectNear(name, received.transform_matrix.m[i / 3][i % 3], turn.m[i / 3][i % 3], 1e-3);
    }
}

/* Invariant: what GetObjectNetworkStuff packs for the other players, SetObjectNetworkStuff unpacks to the same
 * orientation, for a loose object and for one on a hinge or a ball joint. */
static void test_object_orientation_over_the_network(void) {
    ExpectSentPosition("loose", 0, 0x28);
    ExpectSentPosition("hinge", 1, 0xc);
    ExpectSentPosition("ball joint", 2, 0x10);
}

extern void C2_HOOK_FASTCALL FUN_004bc190(tCollision_contact** pObject_list, float* pVectors, int pCount, tWorld_callbacks* pUnused);

/* Invariant: a part on a joint that is pushed off its joint as fast as it turns is slowed down to a tenth of its spin, and
 * gets heavier to turn. How far the joint's forces push it is measured along the directions of the joint's own rows
 * (FUN_004bc190, 0x004bc190); the port took the contacts' normals, which joints do not have. */
static void test_a_joint_that_is_overpowered(void) {
    static tPhysics_object part;
    static tPhysics_object body;
    static tPhysics_joint joint;
    static tPhysics_joint body_joint;
    static tCollision_contact rows[3];
    tCollision_contact* row_list[3];
    float forces[3] = { 100.f, 30.f, 0.f };
    int along;
    int i;

    for (along = 0; along < 2; along++) {
        memset(&part, 0, sizeof(part));
        memset(&body, 0, sizeof(body));
        memset(&joint, 0, sizeof(joint));
        memset(&body_joint, 0, sizeof(body_joint));
        memset(rows, 0, sizeof(rows));
        for (i = 0; i < 3; i++) {
            row_list[i] = &rows[i];
            rows[i].object1 = &body;
            rows[i].object2 = &part;
        }
        /* the first row is of the part itself: the code asks for its object to be on both sides */
        rows[0].object1 = &part;
        rows[0].field_0x38.v[0] = along ? 1.f : 0.f;
        rows[1].field_0x38.v[1] = along ? 1.f : 0.f;
        rows[2].field_0x38.v[2] = along ? 1.f : 0.f;
        joint.type = body_joint.type = 3; /* a ball joint has three rows */
        joint.field_0x08.v[0] = 1.f;
        part.physics_joint1 = &joint;
        body.physics_joint1 = &body_joint;
        part.child = &body;
        part.M = 1.f;
        part.omega.v[2] = 12.f;
        BrVector3Set(&part.I, 1.f, 1.f, 1.f);
        FUN_004bc190(row_list, forces, 3, NULL);
        ExpectNear(along ? "slowed down" : "not pushed: goes on", part.omega.v[2], along ? 1.2 : 12.0, 1e-4);
        ExpectNear(along ? "heavier" : "as heavy as before", part.I.v[2], along ? 25.0 : 1.0, 1e-4);
    }
}

extern void C2_HOOK_FASTCALL MakeObjectDoSomething(tPhysics_object* pObject, tPhysics_object* pList);

/* Invariant: a touch wakes the whole of a group of joined objects, starting at the one that the others hang on
 * (MakeObjectDoSomething). An object is joined to its parent when it has a joint itself; the port looked at the
 * parent's joint, and so left the parent asleep. */
static void test_a_touched_part_wakes_the_whole(void) {
    static tPhysics_object body;
    static tPhysics_object part;
    static tPhysics_joint joint;
    static tPhysics_joint none;

    memset(&body, 0, sizeof(body));
    memset(&part, 0, sizeof(part));
    joint.type = eJoint_ball_n_socket;
    none.type = eJoint_none;
    body.disable_move_rotate = part.disable_move_rotate = 1;
    body.field_0x218 = part.field_0x218 = &joint;
    body.child = &part;
    part.parent = &body;
    part.physics_joint1 = &joint;
    MakeObjectDoSomething(&part, NULL);
    ExpectInt("the body is awake", body.disable_move_rotate, 0);
    ExpectInt("the part as well", part.disable_move_rotate, 0);

    body.disable_move_rotate = part.disable_move_rotate = 1;
    part.physics_joint1 = &none;
    MakeObjectDoSomething(&part, NULL);
    ExpectInt("not joined: the part alone", part.disable_move_rotate, 0);
    ExpectInt("the body sleeps", body.disable_move_rotate, 1);
}

extern int C2_HOOK_FASTCALL GetObjectNetworkStuff(tPhysics_object* pObject, tU8* pBuffer, int pSize);

/* Invariant: what a network game sends about how an object turns is rounded to the nearest step, so that something that does not
 * turn is sent as the middle of the range (GetObjectNetworkStuff, 0x0049c0d0). In the port it was one step less, so that parts
 * of cars that stood still turned for the other players. */
static void test_standing_still_over_the_network(void) {
    static tPhysics_object object;
    static tPhysics_joint joint;
    tU16 packet[0x14];

    BrMatrix34Identity(&object.transform_matrix);
    ExpectInt("free object", GetObjectNetworkStuff(&object, (tU8*)packet, sizeof(packet)), 0x28);
    ExpectInt("free object, x", packet[1], 32767);
    ExpectInt("free object, z", packet[3], 32767);
    object.physics_joint1 = &joint;
    joint.type = eJoint_hinge;
    ExpectInt("on a hinge", GetObjectNetworkStuff(&object, (tU8*)packet, sizeof(packet)), 0xc);
    ExpectInt("on a hinge, turn", packet[1], 32767);
    joint.type = eJoint_ball_n_socket;
    ExpectInt("on a ball", GetObjectNetworkStuff(&object, (tU8*)packet, sizeof(packet)), 0x10);
    ExpectInt("on a ball, y", packet[2], 32767);
}

/* ---- CollectJointLimitsIntoBuffer (0x004bca10): where a joint stops ---- */

/* Invariant: a body on a rail is stopped at the end of it wherever it was before, and a universal joint at its angle: both
 * within a thousandth. In the port it was within 1, so that a rail ended only for bodies that began the frame on the other
 * side of its middle, and a joint bent further than a right angle. */
static void test_joints_stop_at_their_limits(void) {
    static tPhysics_object rail_body, body, base;
    static br_actor actor, base_actor;
    static float raw[(sizeof(tPhysics_joint) + 2 * sizeof(tPhysics_joint_limit) + 3) / 4];
    tPhysics_joint* joint = (tPhysics_joint*)raw;
    tQuickHinge_record records[4];

    memset(records, 0, sizeof(records));
    BrMatrix34Identity(&actor.t.t.mat);
    BrMatrix34Identity(&base_actor.t.t.mat);
    BrMatrix34Identity(&rail_body.transform_matrix);
    BrMatrix34Identity(&body.transform_matrix);
    BrMatrix34Identity(&base.transform_matrix);
    rail_body.actor = &actor;
    body.actor = &actor;
    base.actor = &base_actor;

    /* a rail along y that ends at 1 */
    rail_body.physics_joint2 = joint;
    joint->count_limits = 1;
    BrVector3Set(&joint->hinge_axis, 0.f, 1.f, 0.f);
    joint->limits[0].type = eJoint_limit_11;
    joint->limits[0].value = 1.f;
    rail_body.transform_matrix.m[3][1] = .5f;
    actor.t.t.mat.m[3][1] = 1.5f;
    ExpectInt("over the end of the rail", CollectJointLimitsIntoBuffer(&rail_body, records, 0, 4), 1);
    ExpectNear("half way through the frame", records[0].depth, .5f, 1e-6);
    ExpectNear("pushed back", records[0].field_0x2c.v[1], -1.f, 0.f);
    actor.t.t.mat.m[3][1] = .9f;
    ExpectInt("on the rail", CollectJointLimitsIntoBuffer(&rail_body, records, 0, 4), 0);

    /* a universal joint that turns 60 degrees around y */
    memset(raw, 0, sizeof(raw));
    body.physics_joint1 = joint;
    body.field_0x230 = &base;
    joint->count_limits = 2;
    joint->limits[0].type = eJoint_limit_universal;
    joint->limits[0].value = .5f;
    BrVector3Set(&joint->limits[0].child, 0.f, 1.f, 0.f);
    BrVector3Set(&joint->limits[0].parent, 0.f, 1.f, 0.f);
    BrVector3Set(&joint->limits[1].child, 1.f, 0.f, 0.f);
    BrVector3Set(&joint->limits[1].parent, 1.f, 0.f, 0.f);
    BrMatrix34RotateY(&actor.t.t.mat, BR_ANGLE_DEG(70));
    ExpectInt("past its angle", CollectJointLimitsIntoBuffer(&body, records, 0, 4), 1);
    BrMatrix34RotateY(&actor.t.t.mat, BR_ANGLE_DEG(50));
    ExpectInt("within its angle", CollectJointLimitsIntoBuffer(&body, records, 0, 4), 0);
}

static const tC2_test g_tests[] = {
    C2_TEST(constraint_record_views_share_layout),
    C2_TEST(contact_scratch_bounds),
    C2_TEST(ray_hit_normal_is_face_normal),
    C2_TEST(ray_matches_original),
    C2_TEST(apply_impulse_matches_original),
    C2_TEST(hinge_impulse_uses_whole_vectors),
    C2_TEST(move_jointed_object_hinge),
    C2_TEST(spin_damping_scales_inertia),
    C2_TEST(clamp_spin_scales_inertia),
    C2_TEST(spin_damping_rebuilds_joint_group),
    C2_TEST(rotate_matches_original),
    C2_TEST(friction_matches_original),
    C2_TEST(free_fall),
    C2_TEST(free_tumble_keeps_energy),
    C2_TEST(rest_on_ground),
    C2_TEST(drop_onto_ground),
    C2_TEST(head_on),
    C2_TEST(drive_on_ground),
    C2_TEST(drive_over_bump),
    C2_TEST(car_hits_parked_car),
    C2_TEST(cars_head_on_on_ground),
    C2_TEST(crash_with_cm_offset),
    C2_TEST(car_hits_lamp_post),
    C2_TEST(sphere_drop_and_rest),
    C2_TEST(sphere_hits_sphere),
    C2_TEST(ramp_slide),
    C2_TEST(phil_lifecycle_and_properties),
    C2_TEST(passive_wakes_on_hit),
    C2_TEST(zero_gravity),
    C2_TEST(cull_placement_faces),
    C2_TEST(physics_scratch_pointer),
    C2_TEST(group_marks),
#if defined(_M_IX86)
    C2_TEST(asm_physics_leaves),
    C2_TEST(asm_physics_batch),
    C2_TEST(asm_physics_solver),
#endif
    C2_TEST(polyhedron_blocks_have_room),
    C2_TEST(hull_of_eight_points_has_room),
    C2_TEST(object_orientation_over_the_network),
    C2_TEST(a_joint_that_is_overpowered),
    C2_TEST(a_touched_part_wakes_the_whole),
    C2_TEST(standing_still_over_the_network),
    C2_TEST(joints_stop_at_their_limits),
};

int main(int argc, char** argv) {
    g_trace = getenv("C2_PHYS_TRACE") != NULL;
    BrV1dbBeginWrapper_Float();
    CreateStainlessClasses();
    /* the game looks up special volumes (water) under each new body on the track; give it an empty track */
    InitPhysicsWorkspace(g_physics_workspace, (int)sizeof(g_physics_workspace));
    gTrack_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    g_ground_material.identifier = "TESTGROUND"; /* contact code reads identifier[0] ('!' = special) */
    return C2_RUN_TESTS("physics", g_tests, argc, argv, NULL);
}
