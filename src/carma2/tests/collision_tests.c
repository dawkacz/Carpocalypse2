/* Collision, raycast, bounding-box, and hull unit tests (c2_common).
 * Runs without game data, window, or renderer.
 */
#include "drmem.h"
#include "finteray.h"
#include "hull.h"
#include "physics.h"
#include "raycast.h"

#include <brender/brender.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int C2_HOOK_FASTCALL Collinear(const br_vector3* pV1, const br_vector3* pV2, const br_vector3* pV3);
extern void C2_HOOK_FASTCALL SetCollisionInfoDoNothingChain(tPhysics_object* pCollision_info, tU32 pDisable);
extern void C2_HOOK_FASTCALL SetCollisionInfoDoNothing(tPhysics_object* pCollision_info, tU32 pDisable);
extern int C2_HOOK_FASTCALL TestObjectOverlap(tPhysics_object* pObject1, tPhysics_object* pObject2);
extern int C2_HOOK_FASTCALL TestObjectOverlapIgnoreCloseRelatives(tPhysics_object* pObject1, tPhysics_object* pObject2);

static int g_failed;
static const char* g_test;

static void FailInt(const char* what, int got, int want) {
    printf("FAIL %s: %s: got %d, want %d\n", g_test, what, got, want);
    g_failed = 1;
}

static void FailFloat(const char* what, double got, double want) {
    printf("FAIL %s: %s: got %g, want %g\n", g_test, what, got, want);
    g_failed = 1;
}

static void ExpectInt(const char* what, int got, int want) {
    if (got != want) {
        FailInt(what, got, want);
    }
}

static void ExpectTrue(const char* what, int cond) {
    if (!cond) {
        printf("FAIL %s: %s: expected true\n", g_test, what);
        g_failed = 1;
    }
}

static void ExpectNear(const char* what, double got, double want, double tol) {
    if (!(fabs(got - want) <= tol)) {
        FailFloat(what, got, want);
    }
}

static void ExpectVec3Near(const char* what, const br_vector3* got, float wx, float wy, float wz, double tol) {
    if (!(fabs(got->v[0] - wx) <= tol && fabs(got->v[1] - wy) <= tol && fabs(got->v[2] - wz) <= tol)) {
        printf("FAIL %s: %s: got (%g, %g, %g), want (%g, %g, %g)\n",
            g_test, what, got->v[0], got->v[1], got->v[2], wx, wy, wz);
        g_failed = 1;
    }
}

static void MakeFace(tFace_ref* f, float ax, float ay, float az, float bx, float by, float bz, float cx, float cy, float cz, br_material* mat) {
    br_vector3 e1, e2;
    float len;

    memset(f, 0, sizeof(*f));
    BrVector3Set(&f->v[0], ax, ay, az);
    BrVector3Set(&f->v[1], bx, by, bz);
    BrVector3Set(&f->v[2], cx, cy, cz);
    BrVector3Sub(&e1, &f->v[1], &f->v[0]);
    BrVector3Sub(&e2, &f->v[2], &f->v[0]);
    BrVector3Cross(&f->normal, &e1, &e2);
    len = sqrtf(BrVector3Dot(&f->normal, &f->normal));
    if (len > 0.f) {
        BrVector3InvScale(&f->normal, &f->normal, len);
    }
    f->d = BrVector3Dot(&f->v[0], &f->normal);
    f->material = mat;
}

/* ---- hull.c ---- */

static void test_collinear(void) {
    br_vector3 a = { { 0.f, 0.f, 0.f } };
    br_vector3 b = { { 1.f, 2.f, 3.f } };
    br_vector3 c = { { 2.f, 4.f, 6.f } };
    br_vector3 d = { { 2.f, 4.1f, 6.f } };
    br_vector3 ax1 = { { -5.f, 1.f, 1.f } };
    br_vector3 ax2 = { { 5.f, 1.f, 1.f } };
    br_vector3 ax3 = { { 10.f, 1.f, 1.f } };

    ExpectInt("diagonal collinear", Collinear(&a, &b, &c), 1);
    ExpectInt("identical points", Collinear(&a, &a, &b), 1);
    ExpectInt("axis-aligned collinear", Collinear(&ax1, &ax2, &ax3), 1);
    ExpectInt("non-collinear", Collinear(&a, &b, &d), 0);
}

/* ---- AABB / bounds tests ---- */

static void test_bounds_overlap(void) {
    br_bounds b1 = { { { -1.f, -1.f, -1.f } }, { { 1.f, 1.f, 1.f } } };
    br_bounds b2 = { { { 0.f, 0.f, 0.f } }, { { 2.f, 2.f, 2.f } } };
    br_bounds b3 = { { { 1.f, -1.f, -1.f } }, { { 3.f, 1.f, 1.f } } };
    br_bounds b4 = { { { 1.01f, -1.f, -1.f } }, { { 3.f, 1.f, 1.f } } };
    br_bounds b_nan = b1;

    ExpectInt("overlapping boxes", BoundsOverlapTest__finteray(&b1, &b2), 1);
    ExpectInt("touching face", BoundsOverlapTest__finteray(&b1, &b3), 1);
    ExpectInt("separated on X", BoundsOverlapTest__finteray(&b1, &b4), 0);

    b4 = b1;
    b4.min.v[1] = 1.5f;
    b4.max.v[1] = 2.5f;
    ExpectInt("separated on Y", BoundsOverlapTest__finteray(&b1, &b4), 0);

    b4 = b1;
    b4.min.v[2] = -3.f;
    b4.max.v[2] = -1.5f;
    ExpectInt("separated on Z", BoundsOverlapTest__finteray(&b1, &b4), 0);

    b_nan.min.v[0] = NAN;
    ExpectInt("NaN bounds rejected", BoundsOverlapTest__finteray(&b_nan, &b1), 0);
}

static void test_test_segment_box(void) {
    br_bounds3 box = { { { -1.f, -1.f, -1.f } }, { { 1.f, 1.f, 1.f } } };
    br_vector3 a, b;

    BrVector3Set(&a, -3.f, 0.f, 0.f);
    BrVector3Set(&b, 3.f, 0.f, 0.f);
    ExpectInt("segment crosses box", TestSegmentBox(&a, &b, &box), 1);

    BrVector3Set(&a, 0.f, 0.f, 0.f);
    BrVector3Set(&b, 0.5f, 0.5f, 0.5f);
    ExpectInt("segment inside box", TestSegmentBox(&a, &b, &box), 1);

    BrVector3Set(&a, -3.f, 2.f, 0.f);
    BrVector3Set(&b, 3.f, 2.f, 0.f);
    ExpectInt("parallel segment outside", TestSegmentBox(&a, &b, &box), 0);

    BrVector3Set(&a, -3.f, 0.f, 0.f);
    BrVector3Set(&b, -1.5f, 0.f, 0.f);
    ExpectInt("segment stops short of box", TestSegmentBox(&a, &b, &box), 0);

    BrVector3Set(&a, -2.f, 2.f, 0.f);
    BrVector3Set(&b, 2.f, 0.5f, 0.f);
    ExpectInt("diagonal segment hits", TestSegmentBox(&a, &b, &box), 1);

    BrVector3Set(&a, -2.f, 2.5f, 0.f);
    BrVector3Set(&b, 2.f, 2.5f, 0.f);
    ExpectInt("diagonal segment misses", TestSegmentBox(&a, &b, &box), 0);
}

static void test_pick_bounds_test_ray(void) {
    br_bounds b = { { { -1.f, -1.f, -1.f } }, { { 1.f, 1.f, 1.f } } };
    br_vector3 rp, rd;
    br_scalar t0, t1;

    BrVector3Set(&rp, 0.f, 0.f, -5.f);
    BrVector3Set(&rd, 0.f, 0.f, 1.f);
    ExpectInt("finteray ray hits box", PickBoundsTestRay__finteray(&b, &rp, &rd, 0.f, 20.f, &t0, &t1), 1);
    ExpectNear("finteray t_near", t0, 4.f, 1e-4);
    ExpectNear("finteray t_far", t1, 6.f, 1e-4);

    ExpectInt("raycast ray hits box", PickBoundsTestRay__raycast(&b, &rp, &rd, 0.f, 20.f, &t0, &t1), 1);
    ExpectNear("raycast t_near", t0, 4.f, 1e-4);
    ExpectNear("raycast t_far", t1, 6.f, 1e-4);

    BrVector3Set(&rp, 3.f, 0.f, -5.f);
    ExpectInt("finteray ray misses", PickBoundsTestRay__finteray(&b, &rp, &rd, 0.f, 20.f, &t0, &t1), 0);
    ExpectInt("raycast ray misses", PickBoundsTestRay__raycast(&b, &rp, &rd, 0.f, 20.f, &t0, &t1), 0);

    BrVector3Set(&rp, 0.f, 0.f, -5.f);
    ExpectInt("ray too short", PickBoundsTestRay__finteray(&b, &rp, &rd, 0.f, 3.f, &t0, &t1), 0);
}

static void test_get_new_bounding_box(void) {
    br_bounds src = { { { -1.f, -2.f, -3.f } }, { { 1.f, 2.f, 3.f } } };
    br_bounds dst;
    br_matrix34 m;
    float s;

    BrMatrix34Translate(&m, 10.f, -5.f, 2.f);
    GetNewBoundingBox(&dst, &src, &m);
    ExpectVec3Near("translated min", &dst.min, 9.f, -7.f, -1.f, 1e-4);
    ExpectVec3Near("translated max", &dst.max, 11.f, -3.f, 5.f, 1e-4);

    BrMatrix34RotateY(&m, BR_ANGLE_DEG(90));
    GetNewBoundingBox(&dst, &src, &m);
    ExpectVec3Near("90-deg Y rotated min", &dst.min, -3.f, -2.f, -1.f, 1e-3);
    ExpectVec3Near("90-deg Y rotated max", &dst.max, 3.f, 2.f, 1.f, 1e-3);

    BrMatrix34RotateZ(&m, BR_ANGLE_DEG(45));
    src.min.v[0] = -1.f; src.min.v[1] = -1.f; src.min.v[2] = -1.f;
    src.max.v[0] = 1.f;  src.max.v[1] = 1.f;  src.max.v[2] = 1.f;
    GetNewBoundingBox(&dst, &src, &m);
    s = sqrtf(2.f);
    ExpectVec3Near("45-deg Z rotated min", &dst.min, -s, -s, -1.f, 1e-3);
    ExpectVec3Near("45-deg Z rotated max", &dst.max, s, s, 1.f, 1e-3);
}

static void test_line_box_coll(void) {
    br_bounds b = { { { -1.f, -1.f, -1.f } }, { { 1.f, 1.f, 1.f } } };
    br_vector3 start, end, pt, normal;
    br_scalar t;
    int hit;

    /* Hit -X face (min X -> axis 0, quadrant 1 -> 0 + 1 + 4*1 = 5) */
    BrVector3Set(&start, -3.f, 0.f, 0.f);
    BrVector3Set(&end, 3.f, 0.f, 0.f);
    hit = LineBoxColl(&start, &end, &b, &pt, &t);
    ExpectInt("hit -X face code", hit, 5);
    ExpectNear("hit -X t", t, 2.f / 6.f, 1e-4);
    ExpectVec3Near("hit -X point", &pt, -1.f, 0.f, 0.f, 1e-4);

    /* Hit +Y face (max Y -> axis 1, quadrant 0 -> 1 + 1 + 4*0 = 2) */
    BrVector3Set(&start, 0.f, 5.f, 0.f);
    BrVector3Set(&end, 0.f, -1.f, 0.f);
    hit = LineBoxColl(&start, &end, &b, &pt, &t);
    ExpectInt("hit +Y face code", hit, 2);
    ExpectNear("hit +Y t", t, 4.f / 6.f, 1e-4);
    ExpectVec3Near("hit +Y point", &pt, 0.f, 1.f, 0.f, 1e-4);

    /* Start inside box -> -1 */
    BrVector3Set(&start, 0.f, 0.f, 0.f);
    BrVector3Set(&end, 3.f, 0.f, 0.f);
    hit = LineBoxColl(&start, &end, &b, &pt, &t);
    ExpectInt("start inside returns -1", hit, -1);

    /* Miss */
    BrVector3Set(&start, -3.f, 2.f, 0.f);
    BrVector3Set(&end, 3.f, 2.f, 0.f);
    hit = LineBoxColl(&start, &end, &b, &pt, &t);
    ExpectInt("miss returns 0", hit, 0);

    /* LineBoxCollWithSphere: hit +Z face -> normal = (0, 0, 1) */
    BrVector3Set(&start, 0.f, 0.f, 3.f);
    BrVector3Set(&end, 0.f, 0.f, 0.f);
    hit = LineBoxCollWithSphere(&start, &end, &b, &pt, &normal, &t);
    ExpectTrue("LineBoxCollWithSphere hits", hit != 0);
    ExpectVec3Near("LineBoxCollWithSphere +Z normal", &normal, 0.f, 0.f, 1.f, 1e-4);
    ExpectVec3Near("LineBoxCollWithSphere +Z point", &pt, 0.f, 0.f, 1.f, 1e-4);
}

static void test_sphere_box_intersection(void) {
    br_bounds b = { { { -1.f, -1.f, -1.f } }, { { 1.f, 1.f, 1.f } } };
    br_vector3 pt, closest;

    BrVector3Set(&pt, 0.f, 2.f, 0.f);
    ExpectInt("sphere overlaps top face", SphereBoxIntersection(&b, &pt, 1.25f * 1.25f, &closest), 1);
    ExpectVec3Near("closest on top face", &closest, 0.f, 1.f, 0.f, 1e-4);

    BrVector3Set(&pt, 2.f, 2.f, 2.f);
    ExpectInt("sphere misses corner", SphereBoxIntersection(&b, &pt, 1.0f, &closest), 0);
    ExpectInt("sphere hits corner", SphereBoxIntersection(&b, &pt, 3.1f, &closest), 1);
    ExpectVec3Near("closest on corner", &closest, 1.f, 1.f, 1.f, 1e-4);

    BrVector3Set(&pt, 0.2f, -0.3f, 0.4f);
    ExpectInt("center inside box", SphereBoxIntersection(&b, &pt, 0.01f, &closest), 1);
    ExpectVec3Near("closest inside is center", &closest, 0.2f, -0.3f, 0.4f, 1e-4);
}

/* ---- Sphere & Face & Ray collision ---- */

static void test_line_sphere_coll(void) {
    tCollision_shape_sphere_data s;
    br_vector3 start, end, pt, normal;
    br_scalar t;

    memset(&s, 0, sizeof(s));
    BrVector3Set(&s.center, 0.f, 0.f, 0.f);
    s.radius = 2.f;
    s.radius_squared = 4.f;

    BrVector3Set(&start, -5.f, 0.f, 0.f);
    BrVector3Set(&end, 5.f, 0.f, 0.f);
    ExpectInt("ray hits sphere", LineSphereColl(&start, &end, &s, &pt, &normal, &t), 1);
    ExpectNear("ray sphere t", t, 3.f / 10.f, 1e-4);
    ExpectVec3Near("ray sphere hit point", &pt, -2.f, 0.f, 0.f, 1e-4);
    /* LineSphereColl computes normal pointing inward toward sphere center */
    ExpectVec3Near("ray sphere normal", &normal, 1.f, 0.f, 0.f, 1e-4);

    BrVector3Set(&start, 0.f, 0.f, 0.f);
    BrVector3Set(&end, 5.f, 0.f, 0.f);
    ExpectInt("start inside sphere returns -1", LineSphereColl(&start, &end, &s, &pt, &normal, &t), -1);

    BrVector3Set(&start, -5.f, 3.f, 0.f);
    BrVector3Set(&end, 5.f, 3.f, 0.f);
    ExpectInt("ray misses sphere", LineSphereColl(&start, &end, &s, &pt, &normal, &t), 0);

    /* LineSphereCollWithSphere: end within 0.002 tolerance of surface */
    BrVector3Set(&start, -5.f, 0.f, 0.f);
    BrVector3Set(&end, -2.001f, 0.f, 0.f);
    ExpectInt("endpoint near surface returns 2", LineSphereCollWithSphere(&start, &end, &s, &pt, &normal, &t), 2);
    ExpectNear("endpoint near surface t", t, 1.f, 1e-4);
}

static void test_point_sphere_collision(void) {
    br_vector3 pt, center, normal;
    br_scalar t;

    BrVector3Set(&center, 0.f, 0.f, 0.f);
    BrVector3Set(&pt, 0.f, 1.f, 0.f);
    t = 100.f;
    PointSphereCollision(&pt, &center, 2.f, &normal, &t);
    ExpectTrue("point inside sphere sets t <= 1", t <= 1.f);
    ExpectVec3Near("point sphere normal", &normal, 0.f, 1.f, 0.f, 1e-4);

    BrVector3Set(&pt, 0.f, 5.f, 0.f);
    t = 100.f;
    PointSphereCollision(&pt, &center, 2.f, &normal, &t);
    ExpectNear("point outside sphere leaves t untouched", t, 100.f, 1e-4);
}

static void test_sphere_face_collide(void) {
    tFace_ref face;
    br_material mat;
    br_vector3 start, end, normal;
    br_scalar t;

    memset(&mat, 0, sizeof(mat));
    mat.identifier = "ROAD";
    MakeFace(&face, -5.f, 0.f, -5.f, -5.f, 0.f, 5.f, 5.f, 0.f, 5.f, &mat);

    /* Sphere of radius 1 dropping from y=3 to y=-1 */
    BrVector3Set(&start, 0.f, 3.f, 0.f);
    BrVector3Set(&end, 0.f, -1.f, 0.f);
    SphereFaceCollide(&face, &start, &end, 1.f, NULL, &normal, &t);
    ExpectNear("sphere hits face at t=0.5", t, 0.5f, 1e-4);
    ExpectVec3Near("sphere face normal", &normal, 0.f, 1.f, 0.f, 1e-4);

    /* Misses triangle (outside X) */
    BrVector3Set(&start, 10.f, 3.f, 0.f);
    BrVector3Set(&end, 10.f, -1.f, 0.f);
    SphereFaceCollide(&face, &start, &end, 1.f, NULL, &normal, &t);
    ExpectNear("sphere outside triangle misses (t=100)", t, 100.f, 1e-4);

    /* Ignored material '!' */
    mat.identifier = "!IGNORE";
    BrVector3Set(&start, 0.f, 3.f, 0.f);
    BrVector3Set(&end, 0.f, -1.f, 0.f);
    SphereFaceCollide(&face, &start, &end, 1.f, NULL, &normal, &t);
    ExpectNear("'!' material ignored", t, 100.f, 1e-4);

    /* Two-sided material hit from below */
    mat.identifier = "ROAD";
    mat.flags = BR_MATF_TWO_SIDED;
    BrVector3Set(&start, 0.f, -3.f, 0.f);
    BrVector3Set(&end, 0.f, 1.f, 0.f);
    SphereFaceCollide(&face, &start, &end, 1.f, NULL, &normal, &t);
    ExpectNear("two-sided hit from below", t, 0.5f, 1e-4);
    ExpectVec3Near("two-sided normal points down", &normal, 0.f, -1.f, 0.f, 1e-4);
}

static void test_check_single_face_and_cast_down(void) {
    tFace_ref faces[2];
    br_material mat;
    br_vector3 pos, dir, normal, hit, down_hit;
    br_scalar t;
    tFace_ref* best;

    memset(&mat, 0, sizeof(mat));
    mat.identifier = "ROAD";
    MakeFace(&faces[0], -5.f, 2.f, -5.f, -5.f, 2.f, 5.f, 5.f, 2.f, 5.f, &mat);
    MakeFace(&faces[1], -5.f, 5.f, -5.f, -5.f, 5.f, 5.f, 5.f, 5.f, 5.f, &mat);

    BrVector3Set(&pos, 0.f, 10.f, 0.f);
    BrVector3Set(&dir, 0.f, -20.f, 0.f);
    t = 100.f;
    CheckSingleFace(&faces[0], &pos, &dir, &normal, &t, &hit);
    ExpectNear("CheckSingleFace t", t, 8.f / 20.f, 1e-4);
    ExpectVec3Near("CheckSingleFace hit", &hit, 0.f, 2.f, 0.f, 1e-4);
    ExpectVec3Near("CheckSingleFace normal", &normal, 0.f, 1.f, 0.f, 1e-4);

    /* CastRayDownThruFaces: picks highest face below pos (y=5 over y=2) */
    BrVector3Set(&pos, 0.f, 10.f, 0.f);
    best = CastRayDownThruFaces(&pos, faces, 2, 1.f, &down_hit);
    ExpectTrue("CastRayDownThruFaces hit", best == &faces[1]);
    ExpectVec3Near("CastRayDownThruFaces hit pos", &down_hit, 0.f, 5.f, 0.f, 1e-4);

    /* FUN_004226d0: raycast through face list */
    t = 100.f;
    best = FUN_004226d0(&pos, &dir, &normal, &t, &hit, faces, 2);
    ExpectTrue("FUN_004226d0 hit upper face", best == &faces[1]);
    ExpectNear("FUN_004226d0 t", t, 5.f / 20.f, 1e-4);
}

/* ---- Polyhedron / shape raycast ---- */

static void test_line_poly_coll(void) {
    /* Unit cube polyhedron [-1, 1]^3 */
    tCollision_shape_polyhedron shape;
    br_vector3 planes[6];
    br_scalar d[6];
    br_vector3 start, end, pt, normal;
    br_scalar t;
    int hit;

    memset(&shape, 0, sizeof(shape));
    shape.common.type = kCollisionShapeType_Polyhedron;
    shape.polyhedron.count_planes = 6;
    shape.polyhedron.planes = (br_vector4*)planes; /* Wait: planes is br_vector4* in struct! */
    (void)d;
}

static void test_line_poly_coll_real(void) {
    tCollision_shape_polyhedron shape;
    br_vector4 planes[6] = {
        { {  1.f,  0.f,  0.f, 1.f } },
        { { -1.f,  0.f,  0.f, 1.f } },
        { {  0.f,  1.f,  0.f, 1.f } },
        { {  0.f, -1.f,  0.f, 1.f } },
        { {  0.f,  0.f,  1.f, 1.f } },
        { {  0.f,  0.f, -1.f, 1.f } },
    };
    br_vector3 start, end, pt, normal;
    br_scalar t;
    int hit;

    memset(&shape, 0, sizeof(shape));
    shape.common.type = kCollisionShapeType_Polyhedron;
    shape.polyhedron.count_planes = 6;
    shape.polyhedron.planes = planes;

    BrVector3Set(&start, -3.f, 0.f, 0.f);
    BrVector3Set(&end, 3.f, 0.f, 0.f);
    hit = LinePolyColl(&start, &end, &shape.polyhedron, &pt, 0.f, &t);
    ExpectTrue("LinePolyColl hits cube", hit != 0);
    ExpectNear("LinePolyColl t", t, 2.f / 6.f, 1e-4);
    ExpectVec3Near("LinePolyColl hit point", &pt, -1.f, 0.f, 0.f, 1e-4);

    BrVector3Set(&start, 0.f, 4.f, 0.f);
    BrVector3Set(&end, 0.f, 0.f, 0.f);
    hit = ShapeRayCastWithSphere(&start, &end, (tPhysics_shape*)&shape, &pt, &normal, &t);
    ExpectTrue("ShapeRayCastWithSphere hits cube", hit != 0);
    ExpectNear("ShapeRayCastWithSphere t", t, 3.f / 4.f, 1e-4);
    ExpectVec3Near("ShapeRayCastWithSphere normal", &normal, 0.f, 1.f, 0.f, 1e-4);

    BrVector3Set(&start, 5.f, 5.f, 0.f);
    BrVector3Set(&end, 5.f, -5.f, 0.f);
    hit = LinePolyCollWithSphere(&start, &end, &shape, &pt, &normal, &t);
    ExpectInt("LinePolyCollWithSphere misses", hit, 0);
}

/* ---- raycast.c & physics_collision.c & physics.c ---- */

static void test_matrix_apply_lp_inverse(void) {
    br_matrix34 m;
    br_vector3 pt, out;

    BrMatrix34RotateY(&m, BR_ANGLE_DEG(90));
    BrVector3Set(&m.m[3], 10.f, 2.f, -3.f);
    BrMatrix34ApplyP(&pt, &(br_vector3){ { 1.f, 2.f, 3.f } }, &m);
    DrMatrix34ApplyLPInverse(&out, &pt, &m);
    ExpectVec3Near("LPInverse recovers original point", &out, 1.f, 2.f, 3.f, 1e-3);
}

static void test_collision_info_do_nothing(void) {
    tPhysics_object root, child, sibling, chain_b;

    memset(&root, 0, sizeof(root));
    memset(&child, 0, sizeof(child));
    memset(&sibling, 0, sizeof(sibling));
    memset(&chain_b, 0, sizeof(chain_b));

    root.child = &child;
    child.next = &sibling;
    root.field_0x1df = 1;
    child.field_0x1df = 1;
    sibling.field_0x1df = 1;

    SetCollisionInfoDoNothing(&root, 1);
    ExpectInt("root disabled", root.disable_move_rotate, 1);
    ExpectInt("child disabled", child.disable_move_rotate, 1);
    ExpectInt("sibling disabled", sibling.disable_move_rotate, 1);
    ExpectInt("root field_0x1df cleared", root.field_0x1df, 0);

    /* Cyclic chain via field183_0x1d8 */
    root.field183_0x1d8 = &chain_b;
    chain_b.field183_0x1d8 = &root;
    SetCollisionInfoDoNothingChain(&root, 0);
    ExpectInt("chain root re-enabled", root.disable_move_rotate, 0);
    ExpectInt("chain_b re-enabled", chain_b.disable_move_rotate, 0);
}

static void test_object_overlap(void) {
    br_model* m1;
    br_model* m2;
    tPhysics_object* o1;
    tPhysics_object* o2;
    br_actor* a1;
    br_actor* a2;

    PHILInit();
    m1 = BrModelAllocate("box1", 8, 12);
    m1->bounds.min.v[0] = -1.f; m1->bounds.min.v[1] = -1.f; m1->bounds.min.v[2] = -1.f;
    m1->bounds.max.v[0] = 1.f;  m1->bounds.max.v[1] = 1.f;  m1->bounds.max.v[2] = 1.f;
    m2 = BrModelAllocate("box2", 8, 12);
    m2->bounds = m1->bounds;

    o1 = MungeBoxObject(m1, 0, 10.f);
    o2 = MungeBoxObject(m2, 0, 10.f);
    a1 = BrActorAllocate(BR_ACTOR_NONE, NULL);
    a2 = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrMatrix34Identity(&a1->t.t.mat);
    BrMatrix34Translate(&a2->t.t.mat, 1.5f, 0.f, 0.f);
    o1->actor = a1;
    o2->actor = a2;
    o1->transform_matrix = a1->t.t.mat;
    o2->transform_matrix = a2->t.t.mat;

    ExpectTrue("overlapping boxes", TestObjectOverlap(o1, o2) != 0);

    BrMatrix34Translate(&a2->t.t.mat, 5.f, 0.f, 0.f);
    o2->transform_matrix = a2->t.t.mat;
    ExpectInt("separated boxes", TestObjectOverlap(o1, o2), 0);

    /* Parent-child relationship ignored by TestObjectOverlapIgnoreCloseRelatives */
    BrMatrix34Translate(&a2->t.t.mat, 0.5f, 0.f, 0.f);
    o2->transform_matrix = a2->t.t.mat;
    o2->parent = o1;
    o1->child = o2;
    ExpectInt("parent-child overlap ignored", TestObjectOverlapIgnoreCloseRelatives(o1, o2), 0);

    PHILDisable();
}

typedef struct {
    const char* name;
    void (*fn)(void);
} tTest;

static const tTest g_tests[] = {
    { "collinear", test_collinear },
    { "bounds_overlap", test_bounds_overlap },
    { "test_segment_box", test_test_segment_box },
    { "pick_bounds_test_ray", test_pick_bounds_test_ray },
    { "get_new_bounding_box", test_get_new_bounding_box },
    { "line_box_coll", test_line_box_coll },
    { "sphere_box_intersection", test_sphere_box_intersection },
    { "line_sphere_coll", test_line_sphere_coll },
    { "point_sphere_collision", test_point_sphere_collision },
    { "sphere_face_collide", test_sphere_face_collide },
    { "check_single_face_and_cast_down", test_check_single_face_and_cast_down },
    { "line_poly_coll", test_line_poly_coll_real },
    { "matrix_apply_lp_inverse", test_matrix_apply_lp_inverse },
    { "collision_info_do_nothing", test_collision_info_do_nothing },
    { "object_overlap", test_object_overlap },
};

int main(int argc, char** argv) {
    size_t i;
    int ran = 0;
    int total_failed = 0;

    BrV1dbBeginWrapper_Float();
    CreateStainlessClasses();
    for (i = 0; i < sizeof(g_tests) / sizeof(g_tests[0]); i++) {
        if (argc > 1 && strstr(g_tests[i].name, argv[1]) == NULL) {
            continue;
        }
        g_test = g_tests[i].name;
        g_failed = 0;
        g_tests[i].fn();
        printf("%s %s\n", g_failed ? "FAIL" : "ok  ", g_test);
        total_failed |= g_failed;
        ran++;
    }
    printf("%d test(s), %s\n", ran, total_failed ? "FAILED" : "all passed");
    return total_failed;
}
