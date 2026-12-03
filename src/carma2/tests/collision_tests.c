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
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* BrMatrix34RotateZ is in BRender (matrix34.c) but missing from brender.h. */
extern void C2_HOOK_CDECL BrMatrix34RotateZ(br_matrix34* mat, br_angle rz);

extern int C2_HOOK_FASTCALL Collinear(const br_vector3* pV1, const br_vector3* pV2, const br_vector3* pV3);
extern void C2_HOOK_FASTCALL SetCollisionInfoDoNothingChain(tPhysics_object* pCollision_info, tU32 pDisable);
extern void C2_HOOK_FASTCALL SetCollisionInfoDoNothing(tPhysics_object* pCollision_info, tU32 pDisable);
extern int C2_HOOK_FASTCALL TestObjectOverlap(tPhysics_object* pObject1, tPhysics_object* pObject2);
/* The original's TestObjectOverlapIgnoreCloseRelatives is TestPairOverlap (0x004293c0) here. */
extern int C2_HOOK_FASTCALL TestPairOverlap(tPhysics_object* pObject1, tPhysics_object* pObject2);
/* bit i set: shape edge i produced the last FUN_00424140 / FUN_00424270 edge contact */
extern int gCollision_face_mask__raycast;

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

    /* The raycast.c copy (BRender pick convention) takes the direction
     * negated: it computes (rp - bound) / rd where finteray uses -1/rd. */
    BrVector3Set(&rd, 0.f, 0.f, -1.f);
    ExpectInt("raycast ray hits box", PickBoundsTestRay__raycast(&b, &rp, &rd, 0.f, 20.f, &t0, &t1), 1);
    ExpectNear("raycast t_near", t0, 4.f, 1e-4);
    ExpectNear("raycast t_far", t1, 6.f, 1e-4);

    BrVector3Set(&rp, 3.f, 0.f, -5.f);
    ExpectInt("raycast ray misses", PickBoundsTestRay__raycast(&b, &rp, &rd, 0.f, 20.f, &t0, &t1), 0);
    BrVector3Set(&rd, 0.f, 0.f, 1.f);
    ExpectInt("finteray ray misses", PickBoundsTestRay__finteray(&b, &rp, &rd, 0.f, 20.f, &t0, &t1), 0);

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

    /* 16384 is exactly 90 degrees; BR_ANGLE_DEG(90) is 16380. */
    BrMatrix34RotateY(&m, (br_angle)16384);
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

    /* LineBoxCollWithSphere: hit +Z face.  Like the polyhedron planes, the
     * reported normal faces into the box: (0, 0, -1). */
    BrVector3Set(&start, 0.f, 0.f, 3.f);
    BrVector3Set(&end, 0.f, 0.f, 0.f);
    hit = LineBoxCollWithSphere(&start, &end, &b, &pt, &normal, &t);
    ExpectTrue("LineBoxCollWithSphere hits", hit != 0);
    ExpectVec3Near("LineBoxCollWithSphere +Z normal", &normal, 0.f, 0.f, -1.f, 1e-4);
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
    /* Only a point in the thin shell r < d < r + 0.002 counts as touching:
     * t is set to 1 and the normal points from the centre to the point. */
    BrVector3Set(&pt, 0.f, 2.001f, 0.f);
    t = 100.f;
    PointSphereCollision(&pt, &center, 2.f, &normal, &t);
    ExpectNear("point on sphere shell sets t = 1", t, 1.f, 1e-6);
    ExpectVec3Near("point sphere normal", &normal, 0.f, 1.f, 0.f, 1e-4);

    /* A point well inside is left alone (penetration is handled elsewhere). */
    BrVector3Set(&pt, 0.f, 1.f, 0.f);
    t = 100.f;
    PointSphereCollision(&pt, &center, 2.f, &normal, &t);
    ExpectNear("point inside sphere leaves t untouched", t, 100.f, 1e-4);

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
    /* Original quirk (asm 0x0045e850 matches): the back-face path flips the
     * normal but not the start distance, so the ratio exceeds 1 and t is
     * clamped to 1 rather than the geometric 0.5. */
    ExpectNear("two-sided hit from below", t, 1.f, 1e-4);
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

    /* CastRayDownThruFaces: casts a unit-length ray down (retrying from
     * pOffset higher), so only a face within reach is found: from y=5.5 the
     * y=5 face is hit, the y=2 one is out of reach. */
    BrVector3Set(&pos, 0.f, 5.5f, 0.f);
    best = CastRayDownThruFaces(&pos, faces, 2, 1.f, &down_hit);
    ExpectTrue("CastRayDownThruFaces hit", best == &faces[1]);
    ExpectVec3Near("CastRayDownThruFaces hit pos", &down_hit, 0.f, 5.f, 0.f, 1e-4);

    /* FUN_004226d0: raycast through face list */
    BrVector3Set(&pos, 0.f, 10.f, 0.f);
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
    /* The normal is the hit plane's stored normal.  Planes are "inside when
     * n.p + d >= 0", so the top face y = 1 is (0, -1, 0, 1): inward-facing. */
    ExpectVec3Near("ShapeRayCastWithSphere normal", &normal, 0.f, -1.f, 0.f, 1e-4);

    BrVector3Set(&start, 5.f, 5.f, 0.f);
    BrVector3Set(&end, 5.f, -5.f, 0.f);
    hit = LinePolyCollWithSphere(&start, &end, &shape, &pt, &normal, &t);
    ExpectInt("LinePolyCollWithSphere misses", hit, 0);
}

/* ---- raycast.c & physics_collision.c & physics.c ---- */

static void test_matrix_apply_lp_inverse(void) {
    br_matrix34 m;
    br_vector3 in, pt, out;

    BrMatrix34RotateY(&m, BR_ANGLE_DEG(90));
    BrVector3Set((br_vector3*)m.m[3], 10.f, 2.f, -3.f);
    BrVector3Set(&in, 1.f, 2.f, 3.f);
    BrMatrix34ApplyP(&pt, &in, &m);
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
    ExpectInt("parent-child overlap ignored", TestPairOverlap(o1, o2), 0);

    PHILDisable();
}

/* ---- FUN_00427fd0: edges of one box object cast against another box ---- */

static void MakeBoxShape(tPhysics_shape* pShape, float x0, float y0, float z0, float x1, float y1, float z1) {
    memset(pShape, 0, sizeof(*pShape));
    pShape->common.type = kCollisionShapeType_Box;
    BrVector3Set(&pShape->common.bb.min, x0, y0, z0);
    BrVector3Set(&pShape->common.bb.max, x1, y1, z1);
    pShape->common.field_0x1c = pShape->common.bb;
}

/* Box 1 is [-1, 1]^3 and box 2 covers one of its corners (pCorner_sign +1: the max corner,
 * -1: the min corner) from 0.8 to 2.8 along each axis. Both bodies sit at the origin unrotated,
 * so box 1's corners are already in box 2's space. Box 1 moves at pSpeed along pCorner_sign
 * (1, 1, 1). Returns the contact count; the contacts are written from pForces[0]. */
static int CornerIntoBox(float pCorner_sign, float pSpeed, const tU8* pVisibility, tPhysics_joint_force* pForces, int* pCollided) {
    static tPhysics_object obj1, obj2;
    static tPhysics_shape box1, box2;
    br_vector3 vertices[16];
    float normal[3];
    float lo = pCorner_sign > 0.f ? .8f : -2.8f;
    int i;

    memset(&obj1, 0, sizeof(obj1));
    memset(&obj2, 0, sizeof(obj2));
    BrMatrix34Identity(&obj1.transform_matrix);
    BrMatrix34Identity(&obj2.transform_matrix);
    BrVector3Set(&obj1.velocity_car_space, pCorner_sign * pSpeed, pCorner_sign * pSpeed, pCorner_sign * pSpeed);
    MakeBoxShape(&box1, -1.f, -1.f, -1.f, 1.f, 1.f, 1.f);
    MakeBoxShape(&box2, lo, lo, lo, lo + 2.f, lo + 2.f, lo + 2.f);
    /* the caller passes each point twice (start and end of the step); edges use the first */
    for (i = 0; i < 8; i++) {
        GetShapePoint(&vertices[2 * i], &box1, i);
        vertices[2 * i + 1] = vertices[2 * i];
    }
    /* points from box 2 towards box 1 */
    normal[0] = normal[1] = normal[2] = -pCorner_sign * .57735f;
    *pCollided = 0;
    return FUN_00427fd0(&obj1, &obj2, &box1, &box2, vertices, (tCollision_contact*)pForces, 0, 0, pVisibility, pCollided, normal);
}

/* The three edges that run into the covered corner each give one contact where they cross box 2's
 * face, at the fraction ShapeRayCast reports through its single float out-parameter: from the
 * outside end (min corner: the forward cast) or from the inside end (max corner: the reverse
 * cast, 1 - t). Box 1 moving away still marks the pair as touching but adds no contact; edges
 * masked as hidden on both ends are skipped. */
static void test_object_edges_into_box(void) {
    /* AddObjectObjectForce shifts the list from index -1 while inserting at 0, so keep a slot in
     * front of the contacts it is given. */
    static tPhysics_joint_force forces[1 + 8];
    static const tU8 visible[8] = { 0 };
    tU8 hidden[8];
    float signs[2] = { 1.f, -1.f };
    int s, i, count, collided;

    for (s = 0; s < 2; s++) {
        float corner = signs[s];
        float face = corner * .8f;
        int seen[3] = { 0, 0, 0 };

        memset(forces, 0, sizeof(forces));
        count = CornerIntoBox(corner, 1.f, visible, &forces[1], &collided);
        ExpectInt(corner > 0.f ? "max corner: edge contacts" : "min corner: edge contacts", count, 3);
        ExpectInt("edges touching box 2 flag the pair", collided, 1);
        for (i = 0; i < count && i < 3; i++) {
            tPhysics_joint_force* f = &forces[1 + i];
            int axis;
            /* each contact sits on box 2's face on one axis, at box 1's corner on the other two */
            for (axis = 0; axis < 3; axis++) {
                if (fabs(f->point_a.v[axis] - face) < 1e-5) {
                    seen[axis]++;
                    ExpectNear("contact other coordinate", f->point_a.v[(axis + 1) % 3], corner, 1e-5);
                    ExpectNear("contact other coordinate", f->point_a.v[(axis + 2) % 3], corner, 1e-5);
                    ExpectNear("contact normal points out of box 2's face", f->direction_a.v[axis], -corner, 1e-6);
                }
            }
            ExpectVec3Near("point on box 2 is the same point", &f->point_b, f->point_a.v[0], f->point_a.v[1], f->point_a.v[2], 1e-5);
            ExpectTrue("contact links the two bodies", f->object_a != NULL && f->object_b != NULL && f->object_a != f->object_b);
            ExpectInt("contact type", f->type, 6);
        }
        ExpectInt("one contact on the x face", seen[0], 1);
        ExpectInt("one contact on the y face", seen[1], 1);
        ExpectInt("one contact on the z face", seen[2], 1);

        memset(forces, 0, sizeof(forces));
        count = CornerIntoBox(corner, -1.f, visible, &forces[1], &collided);
        ExpectInt("separating: no contacts", count, 0);
        ExpectInt("separating: still touching", collided, 1);

        /* the covered corner and its three neighbours: every edge into the corner is hidden */
        memset(hidden, 0, sizeof(hidden));
        if (corner > 0.f) {
            hidden[0] = hidden[1] = hidden[2] = hidden[4] = 1;
        } else {
            hidden[7] = hidden[3] = hidden[5] = hidden[6] = 1;
        }
        memset(forces, 0, sizeof(forces));
        count = CornerIntoBox(corner, 1.f, hidden, &forces[1], &collided);
        ExpectInt("hidden edges: no contacts", count, 0);
        ExpectInt("hidden edges: not touching", collided, 0);
    }
}

/* ---- FUN_00424270: one track-face edge against a moving box ---- */

/* A box [-1, 1]^3 that was centred at (3, 0, 0) (transform_matrix) and is now at (1, 0, 0)
 * (actor), so a track point at (1.5, 0, 0) swept from -1.5 to +0.5 along x in box space. */
static void SweptBox(tPhysics_object* pObj, br_actor* pActor, tPhysics_shape* pShape, int pDoing_nothing) {
    memset(pObj, 0, sizeof(*pObj));
    pObj->actor = pActor;
    BrMatrix34Translate(&pActor->t.t.mat, 1.f, 0.f, 0.f);
    BrMatrix34Translate(&pObj->transform_matrix, 3.f, 0.f, 0.f);
    pObj->field_0xed = (tU8)pDoing_nothing;
    MakeBoxShape(pShape, -1.f, -1.f, -1.f, 1.f, 1.f, 1.f);
    /* the reject test reads field_0x1c in world axes: FUN_00424140 shifts it by the actor position */
    BrVector3Set(&pShape->common.field_0x1c.min, 0.f, -1.f, -1.f);
    BrVector3Set(&pShape->common.field_0x1c.max, 2.f, 1.f, 1.f);
}

/* A track point the box sweeps over gives one type-2 contact on the box's -x face at the sweep
 * fraction ShapeRayCastWithSphere writes through its single br_scalar out-parameter (the same slot
 * the reject loop uses for the per-axis bound). An edge wholly outside the box's bounds is
 * rejected before any cast. A box edge sweeping across the track edge gives a type-0 contact and
 * marks the edge in gCollision_face_mask__raycast, unless the face normal opposes the contact and
 * the face check's ShapeRayCast (whose factor output is discarded) finds the track edge inside
 * the box. */
static void test_track_edge_vs_moving_box(void) {
    static tPhysics_object obj;
    static tPhysics_shape shape;
    static tCollision_shape_test_data shape_data;
    static tCollision_contact contacts[5];
    static tPolyhedron_edge_indexes edge = { 0, 1 };
    br_actor* actor;
    tFace_ref face;
    float start[3] = { 1.5f, 0.f, 0.f };
    float end[3] = { 1.5f, 0.f, 5.f };
    float far_start[3] = { 10.f, 0.f, 0.f };
    float far_end[3] = { 10.f, 0.f, 5.f };
    float cross_start[3] = { 1.5f, 0.f, -.5f };
    float cross_end[3] = { 1.5f, 0.f, .5f };
    int count;
    int variant;

    actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    memset(&face, 0, sizeof(face));
    BrVector3Set(&face.normal, 0.f, 1.f, 0.f);
    memset(&shape_data, 0, sizeof(shape_data));

    SweptBox(&obj, actor, &shape, 0);
    memset(contacts, 0, sizeof(contacts));
    count = FUN_00424270(start, end, &obj, &shape, contacts, 0, &face, &shape_data);
    ExpectInt("swept point: contacts", count, 1);
    ExpectInt("swept point: contact type", contacts[0].type, 2);
    ExpectNear("swept point: sweep fraction (-1.5 -> 0.5 enters at -1)", contacts[0].impulse, .25, 1e-5);
    ExpectVec3Near("swept point: contact on the -x face", &contacts[0].r1, -1.f, 0.f, 0.f, 1e-5);
    ExpectNear("swept point: normal along x", fabs(contacts[0].normal.v[0]), 1., 1e-5);
    ExpectTrue("swept point: contact owner and face", contacts[0].object1 == &obj && contacts[0].field_0xc == &face);

    SweptBox(&obj, actor, &shape, 0);
    memset(contacts, 0, sizeof(contacts));
    count = FUN_00424270(far_start, far_end, &obj, &shape, contacts, 0, &face, &shape_data);
    ExpectInt("edge outside the bounds: no contacts", count, 0);
    ExpectNear("edge outside the bounds: list untouched", contacts[0].impulse, 0., 0.);

    /* box edge (points 0-1, box space = world here) sweeping from y = 0.5 to y = -0.5 across the
     * track edge; field_0xed set so only this edge test runs. Variant 0: face normal along the
     * contact normal. 1: opposing, track edge outside the box at the start of the step. 2: opposing,
     * track edge inside the box at the start of the step (transform_matrix moved onto it). */
    for (variant = 0; variant < 3; variant++) {
        SweptBox(&obj, actor, &shape, 1);
        if (variant == 2) {
            BrMatrix34Translate(&obj.transform_matrix, 1.f, 0.f, 0.f);
        }
        memset(&shape_data, 0, sizeof(shape_data));
        shape_data.edge_count = 1;
        shape_data.point_count = 2;
        shape_data.edges = &edge;
        BrVector3Set(&shape_data.points[0], .5f, .5f, 0.f);
        BrVector3Set(&shape_data.points[1], 2.5f, .5f, 0.f);
        BrVector3Set(&shape_data.points[64], .5f, -.5f, 0.f);
        BrVector3Set(&shape_data.points[65], 2.5f, -.5f, 0.f);
        BrVector3Set(&face.normal, 0.f, variant == 0 ? 1.f : -1.f, 0.f);
        memset(contacts, 0, sizeof(contacts));
        count = FUN_00424270(cross_start, cross_end, &obj, &shape, contacts, 0, &face, &shape_data);
        if (variant < 2) {
            ExpectInt("crossing edge: contacts", count, 1);
            ExpectInt("crossing edge: contact type", contacts[0].type, 0);
            ExpectNear("crossing edge: sweep fraction", contacts[0].impulse, .5, 1e-5);
            ExpectVec3Near("crossing edge: normal", &contacts[0].normal, 0.f, 1.f, 0.f, 1e-5);
            ExpectInt("crossing edge: face mask bit", gCollision_face_mask__raycast & 1, 1);
        } else {
            ExpectInt("track edge inside the box: contact suppressed", count, 0);
        }
    }
}

/* ---- CollectPlacementFaces / FUN_004228b0 (0x004228b0): every shape against the track faces ---- */

extern tFace_ref gFace_list__car[300];
extern int gSensible_place_collect_active;

static br_material g_place_material;
static char g_place_identifier[] = "ROAD";

static void MakeSphereShape(tPhysics_shape* pShape, float pRadius, float cx, float cy, float cz) {
    memset(pShape, 0, sizeof(*pShape));
    pShape->common.type = kCollisionShapeType_Sphere;
    BrVector3Set(&pShape->common.bb.min, cx - pRadius, cy - pRadius, cz - pRadius);
    BrVector3Set(&pShape->common.bb.max, cx + pRadius, cy + pRadius, cz + pRadius);
    pShape->common.field_0x1c = pShape->common.bb;
    pShape->sphere.sphere.radius = pRadius;
    pShape->sphere.sphere.radius_squared = pRadius * pRadius;
    BrVector3Set(&pShape->sphere.sphere.center, cx, cy, cz);
}

/* The body moved from pFrom (transform_matrix, the start of the step) to pTo (actor, the end).
 * The only gathered track face is one ground triangle at y = 0 facing +y with its edges at least
 * 20 away from the origin, so no track edge is ever near. CullPlacementFaces flags faces it culls,
 * so every run rebuilds the face. */
static void PlaceBody(tPhysics_object* pObj, br_actor* pActor, tPhysics_shape* pShapes, const br_matrix34* pFrom, const br_matrix34* pTo) {
    memset(pObj, 0, sizeof(*pObj));
    pObj->actor = pActor;
    pObj->shape = pShapes;
    pObj->transform_matrix = *pFrom;
    pActor->t.t.mat = *pTo;
    BrVector3Set(&pObj->rotate_omega, .1f, .2f, .3f);
    BrVector3Set(&pObj->omega, 7.f, 8.f, 9.f);
    g_place_material.identifier = g_place_identifier;
    MakeFace(&gFace_list__car[0], -50.f, 0.f, 50.f, 50.f, 0.f, 50.f, 0.f, 0.f, -50.f, &g_place_material);
    pObj->box_face_start = 0;
    pObj->box_face_end = 1;
}

/* pRotation with its translation row replaced by (x, y, z). The row is written as floats: a
 * br_vector3 store through a cast of m[3] breaks strict aliasing and GCC 15 -O3 drops it. */
static void Translated(br_matrix34* pMat, const br_matrix34* pRotation, float x, float y, float z) {
    *pMat = *pRotation;
    pMat->m[3][0] = x;
    pMat->m[3][1] = y;
    pMat->m[3][2] = z;
}

/* Invariant: CollectPlacementFaces (physics.c) is the same function as FUN_004228b0 (raycast.c):
 * same return, same contact records and the same side effects on the body. */
static void test_collect_placement_faces_forwards(void) {
    static tPhysics_object obj_a, obj_b;
    static tPhysics_shape shapes_a[2], shapes_b[2];
    static tCollision_contact contacts_a[0x28], contacts_b[0x28];
    br_actor* actor;
    br_matrix34 rot, from, to;
    int count_a, count_b, i;

    actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrMatrix34Identity(&rot);
    Translated(&from, &rot, 0.f, 1.3f, 0.f);
    Translated(&to, &rot, 0.f, .9f, 0.f);
    MakeBoxShape(&shapes_a[0], -1.f, -1.f, -1.f, 1.f, 1.f, 1.f);
    MakeSphereShape(&shapes_a[1], .5f, 0.f, -.6f, 0.f);
    shapes_a[0].common.next = &shapes_a[1];
    memcpy(shapes_b, shapes_a, sizeof(shapes_a));
    shapes_b[0].common.next = &shapes_b[1];

    PlaceBody(&obj_a, actor, shapes_a, &from, &to);
    memset(contacts_a, 0, sizeof(contacts_a));
    count_a = CollectPlacementFaces(&obj_a, contacts_a, 2);
    PlaceBody(&obj_b, actor, shapes_b, &from, &to);
    memset(contacts_b, 0, sizeof(contacts_b));
    count_b = FUN_004228b0(&obj_b, contacts_b, 2);

    ExpectTrue("the body touches the ground", count_a > 0);
    ExpectInt("same return as FUN_004228b0", count_a, count_b);
    for (i = 0; i < 0x28; i++) {
        tCollision_contact* a = &contacts_a[i];
        tCollision_contact* b = &contacts_b[i];
        int same = a->impulse == b->impulse && a->object2 == b->object2 && a->field_0xc == b->field_0xc
            && memcmp(&a->field_0x10, &b->field_0x10, sizeof(*a) - offsetof(tCollision_contact, field_0x10)) == 0
            && (a->object1 == b->object1 || (a->object1 == &obj_a && b->object1 == &obj_b));
        if (!same) {
            FailInt("same contact record at index", i, -1);
            break;
        }
    }
    ExpectTrue("contacts appended after the caller's pCount", contacts_a[0].object1 == NULL && contacts_a[2].object1 == &obj_a);
    ExpectInt("same edge flag", obj_a.field_0xed, obj_b.field_0xed);
    ExpectVec3Near("omega reloaded from rotate_omega", &obj_a.omega, .1f, .2f, .3f, 0.);
    ExpectInt("pCount > 0x24: nothing", CollectPlacementFaces(&obj_a, contacts_a, 0x25), 0);
    obj_a.box_face_end = obj_a.box_face_start;
    ExpectInt("no gathered faces: nothing", CollectPlacementFaces(&obj_a, contacts_a, 0), 0);
}

/* Invariant (L00422d57..L00422edc): a sphere shape's face contact carries the face normal in
 * the body's transform_matrix frame (TApplyV of the world normal), and sits at centre - radius *
 * (the same normal in the actor frame). The port used to pass the world-space normal. Here the body
 * is turned 90 degrees about z, so world up is body +x, and the sphere (r 0.5) drops from y 0.8 to
 * 0.4: it touches the ground at 3/4 of the step. */
static void test_placement_sphere_normal_in_body_frame(void) {
    static tPhysics_object obj;
    static tPhysics_shape sphere;
    static tCollision_contact contacts[0x28];
    br_actor* actor;
    br_matrix34 rot, from, to;
    int count;

    actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrMatrix34RotateZ(&rot, BR_ANGLE_DEG(90));
    Translated(&from, &rot, 0.f, .8f, 0.f);
    Translated(&to, &rot, 0.f, .4f, 0.f);
    MakeSphereShape(&sphere, .5f, 0.f, 0.f, 0.f);
    PlaceBody(&obj, actor, &sphere, &from, &to);
    memset(contacts, 0, sizeof(contacts));
    count = CollectPlacementFaces(&obj, contacts, 0);
    ExpectInt("one face contact", count, 1);
    ExpectInt("sphere-face contact type", contacts[0].type, 3);
    ExpectTrue("contact owner and face", contacts[0].object1 == &obj && contacts[0].field_0xc == &gFace_list__car[0]);
    /* BR_ANGLE_DEG(90) is a 16-bit fixed-point angle, so the turn is not exact: 1e-3 */
    ExpectVec3Near("normal is world up in the body frame (+x)", &contacts[0].normal, 1.f, 0.f, 0.f, 1e-3);
    ExpectVec3Near("contact point: centre - r * normal", &contacts[0].r1, -.5f, 0.f, 0.f, 1e-3);
    ExpectNear("touches at 3/4 of the step", contacts[0].impulse, .75, 1e-3);
}

/* Invariant (L00422edc..L00422f29, L00422f38): a sphere shape adds at most one to the count
 * (count before the shape + (edge scan result > count before)), and the final normal scan always
 * starts at index 1. The port started the scan at the last sphere's edge-scan result, so a sphere
 * that touched nothing (result 0) followed by a shape with one contact returned 0, "no contact". */
static void test_placement_sphere_then_point(void) {
    static tPhysics_object obj;
    static tPhysics_shape shapes[2];
    static tCollision_contact contacts[0x28];
    static br_vector3 point;
    br_actor* actor;
    br_matrix34 rot, from, to;
    int count;

    actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrMatrix34Identity(&rot);
    Translated(&from, &rot, 0.f, .5f, 0.f);
    Translated(&to, &rot, 0.f, -.5f, 0.f);
    /* a sphere that ends the step 3 mm above the ground (inside the 5 mm cull margin, so it is
     * tested, but never touching), then a one-point wireframe at the body origin */
    MakeSphereShape(&shapes[0], .2f, 0.f, .703f, 0.f);
    memset(&shapes[1], 0, sizeof(shapes[1]));
    shapes[1].common.type = kCollisionShapeType_Wireframe;
    BrVector3Set(&shapes[1].common.bb.min, -.1f, -.1f, -.1f);
    BrVector3Set(&shapes[1].common.bb.max, .1f, .1f, .1f);
    shapes[1].common.field_0x1c = shapes[1].common.bb;
    BrVector3Set(&point, 0.f, 0.f, 0.f);
    shapes[1].wireframe.wireframe.count_points = 1;
    shapes[1].wireframe.wireframe.points = &point;
    shapes[0].common.next = &shapes[1];
    PlaceBody(&obj, actor, shapes, &from, &to);
    memset(contacts, 0, sizeof(contacts));
    count = CollectPlacementFaces(&obj, contacts, 0);
    ExpectInt("the point's contact is reported", count, 1);
    ExpectVec3Near("point contact normal up", &contacts[0].normal, 0.f, 1.f, 0.f, 1e-5);
    ExpectNear("point crosses at half the step", contacts[0].impulse, .5, 1e-3);
    ExpectVec3Near("omega reloaded from rotate_omega", &obj.omega, .1f, .2f, .3f, 0.);
}

/* Invariant (L00422c11..L00422c7b): in a sensible-place test (gSensible_place_collect_active)
 * every point of a shape is swept from the body's world centre of mass to where the shape puts it,
 * so a box resting with its bottom 0.2 below the ground is found penetrating. Each bottom corner's
 * hit is recorded at the sweep start (the centre), so FUN_00422fe0 merges the four into one record.
 * The port used to overwrite the end points with the centre instead (sweeping corners towards the
 * centre, and point 0 not at all) and reported nothing. */
static void test_placement_sensible_sweeps_from_centre(void) {
    static tPhysics_object obj;
    static tPhysics_shape box;
    static tCollision_contact contacts[0x28];
    br_actor* actor;
    br_matrix34 rot, at;
    int count;

    actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrMatrix34Identity(&rot);
    Translated(&at, &rot, 0.f, .8f, 0.f);
    MakeBoxShape(&box, -1.f, -1.f, -1.f, 1.f, 1.f, 1.f);
    PlaceBody(&obj, actor, &box, &at, &at);
    memset(contacts, 0, sizeof(contacts));
    gSensible_place_collect_active = 1;
    count = CollectPlacementFaces(&obj, contacts, 0);
    gSensible_place_collect_active = 0;
    ExpectInt("bottom corners below the ground: one merged contact", count, 1);
    ExpectInt("point-face contact type", contacts[0].type, 1);
    ExpectVec3Near("contact normal up", &contacts[0].normal, 0.f, 1.f, 0.f, 1e-5);
    ExpectVec3Near("hit recorded at the sweep start, the centre of mass", &contacts[0].r1, 0.f, 0.f, 0.f, 1e-5);
    ExpectNear("centre -> corner crosses the ground at 0.8", contacts[0].impulse, .8, 1e-3);

    /* the same box stationary in a normal (non-placement) step has nothing moving through the ground */
    PlaceBody(&obj, actor, &box, &at, &at);
    memset(contacts, 0, sizeof(contacts));
    ExpectInt("no sweep, no point contacts", CollectPlacementFaces(&obj, contacts, 0), 0);
}

/* ---- FUN_004236a0 (0x004236a0): a box's world-space edges cast through the gathered track faces ---- */

/* One edge, points[0] -> points[1] (world space), of a box body whose physics transform is pFrom
 * and whose actor is at pTo. The faces are gFace_list__car[0..pFace_count), single-sided "ROAD".
 * Returns FUN_004236a0's contact count; pData keeps the point flags it sets. */
static int EdgeThroughFaces(tPhysics_object* pObj, br_actor* pActor, const br_matrix34* pFrom, const br_matrix34* pTo,
    float y0, float y1, int pFace_count, tCollision_contact* pContacts, tCollision_shape_test_data* pData) {
    static tPhysics_shape box;
    static tPolyhedron_edge_indexes edge = { 0, 1 };
    int has_collision = 0;

    MakeBoxShape(&box, -1.f, -1.f, -1.f, 1.f, 1.f, 1.f);
    memset(pObj, 0, sizeof(*pObj));
    pObj->actor = pActor;
    pObj->shape = &box;
    pObj->transform_matrix = *pFrom;
    pActor->t.t.mat = *pTo;
    pObj->box_face_start = 0;
    pObj->box_face_end = pFace_count;
    memset(pData, 0, sizeof(*pData));
    BrVector3Set(&pData->points[0], 0.f, y0, 0.f);
    BrVector3Set(&pData->points[1], 0.f, y1, 0.f);
    pData->point_count = 2;
    pData->edge_count = 1;
    pData->edges = &edge;
    memset(pContacts, 0, 4 * sizeof(*pContacts));
    return FUN_004236a0(pObj, &box, pContacts, 0, 4, pData, NULL, &has_collision);
}

/* Invariant (L00423aa6..L00423bb9): the contact normal is the face normal in the frame of the
 * body's transform_matrix (esi = &transform_matrix is reused for the second TApplyV), whatever
 * the actor's orientation. The port used the actor matrix. Here the body is turned 90 degrees
 * about z at the start of the step (world up = body +x) and 60 degrees at its end. */
static void test_edge_contact_normal_in_physics_frame(void) {
    static tPhysics_object obj;
    static tCollision_contact contacts[4];
    static tCollision_shape_test_data data;
    br_actor* actor;
    br_matrix34 rot, from, to;
    int count;

    actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    g_place_material.identifier = g_place_identifier;
    MakeFace(&gFace_list__car[0], -50.f, 0.f, 50.f, 50.f, 0.f, 50.f, 0.f, 0.f, -50.f, &g_place_material);
    BrMatrix34RotateZ(&rot, BR_ANGLE_DEG(90));
    Translated(&from, &rot, 0.f, 1.3f, 0.f);
    BrMatrix34RotateZ(&rot, BR_ANGLE_DEG(60));
    Translated(&to, &rot, 0.f, .9f, 0.f);
    /* down through the ground at y 0; the reverse cast meets the face's back and misses */
    count = EdgeThroughFaces(&obj, actor, &from, &to, .5f, -.5f, 1, contacts, &data);
    ExpectInt("one edge contact", count, 1);
    ExpectInt("point-face contact type", contacts[0].type, 1);
    ExpectTrue("contact owner and face", contacts[0].object1 == &obj && contacts[0].field_0xc == &gFace_list__car[0]);
    /* BR_ANGLE_DEG is 16-bit fixed point, so the turns are not exact: 1e-3 */
    ExpectVec3Near("normal: world up in the transform_matrix frame (+x)", &contacts[0].normal, 1.f, 0.f, 0.f, 1e-3);
    ExpectVec3Near("contact point: the hit in the transform_matrix frame", &contacts[0].r1, -1.3f, 0.f, 0.f, 1e-3);
    ExpectInt("the edge's end point is flagged", data.point_flags[1], 1);
    ExpectInt("its start point is not", data.point_flags[0], 0);
}

/* Invariant (L00423a18..L00423a6b): when both casts of an edge hit and the reverse hit wins
 * (its normal faces the body's centre more), the contact takes the reverse hit and normal but
 * still names the forward cast's face: the asm stores only the first cast's face. The port named
 * the reverse face. The edge runs from y 1 to y -1 between an up-facing face at y 0.5 and a
 * down-facing one at y -0.5, with the centre of mass below both. */
static void test_edge_contact_keeps_forward_face(void) {
    static tPhysics_object obj;
    static tCollision_contact contacts[4];
    static tCollision_shape_test_data data;
    br_actor* actor;
    br_matrix34 rot, from, to;
    int count;

    actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    g_place_material.identifier = g_place_identifier;
    MakeFace(&gFace_list__car[0], -50.f, .5f, 50.f, 50.f, .5f, 50.f, 0.f, .5f, -50.f, &g_place_material);
    MakeFace(&gFace_list__car[1], -50.f, -.5f, 50.f, 0.f, -.5f, -50.f, 50.f, -.5f, 50.f, &g_place_material);
    BrMatrix34Identity(&rot);
    Translated(&from, &rot, 0.f, -3.f, 0.f);
    Translated(&to, &rot, 0.f, -2.8f, 0.f);
    count = EdgeThroughFaces(&obj, actor, &from, &to, 1.f, -1.f, 2, contacts, &data);
    ExpectInt("one edge contact", count, 1);
    ExpectTrue("contact names the forward cast's face", contacts[0].field_0xc == &gFace_list__car[0]);
    ExpectVec3Near("normal: the reverse hit's (down)", &contacts[0].normal, 0.f, -1.f, 0.f, 1e-5);
    ExpectVec3Near("contact point: the reverse hit in the body frame", &contacts[0].r1, 0.f, 2.5f, 0.f, 1e-5);
    ExpectInt("the edge's start point is flagged", data.point_flags[0], 1);
    ExpectInt("its end point is not", data.point_flags[1], 0);
}

/* ---- C ports vs the original asm (asm_collision.c, x86 only) ----
 * The leaf collision routines are naked functions: reccmp scores their asm,
 * so nothing else checks the C that the game actually runs.  Each case builds
 * a random but valid "world" (line, spheres, box, convex polyhedron,
 * triangle), snapshots it, runs the C, restores the snapshot into the same
 * memory, runs the original asm, and compares the whole world word by word
 * plus the return value.  Regenerate the asm: sh src/carma2/tests/regen_asm_collision.sh */
#if defined(_M_IX86)
extern int gPling_materials;

int CALL_ASM_GetNewBoundingBox(br_bounds* b2, br_bounds* b1, br_matrix34* m);
int CALL_ASM_PickBoundsTestRay__finteray(br_bounds* b, br_vector3* rp, br_vector3* rd, br_scalar t_near, br_scalar t_far, br_scalar* new_t_near, br_scalar* new_t_far);
int CALL_ASM_PickBoundsTestRay__raycast(br_bounds* b, br_vector3* rp, br_vector3* rd, br_scalar t_near, br_scalar t_far, br_scalar* new_t_near, br_scalar* new_t_far);
int CALL_ASM_StationarySphereEdgeCollide(br_vector3* pEdge_start, br_vector3* pEdge_end, br_vector3* pEdge_direction, br_scalar pEdge_length_squared, br_vector3* pSphere_end, tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);
int CALL_ASM_FUN_0045e020(br_vector3* pVertex, br_vector3* pSphere_start, br_vector3* pSphere_end, br_vector3* pSphere_direction, tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);
int CALL_ASM_SphereFaceCollide(tFace_ref* pFace, br_vector3* pStart, br_vector3* pEnd, br_scalar pRadius, void* pUnused_point, br_vector3* pNormal, br_scalar* pT);
int CALL_ASM_SphereBoxIntersection(br_bounds* pBounds, br_vector3* pPoint, br_scalar pRadius_squared, br_vector3* pClosest);
int CALL_ASM_LineBoxCollWithSphere(br_vector3* pStart, br_vector3* pEnd, br_bounds* pBounds, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);
int CALL_ASM_LineSphereColl(br_vector3* pStart, br_vector3* pEnd, tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);
int CALL_ASM_LineSphereCollWithSphere(br_vector3* pStart, br_vector3* pEnd, tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);
int CALL_ASM_LinePolyColl(br_vector3* pStart, br_vector3* pEnd, tCollision_shape_polyhedron_data* pPoly, br_vector3* pPoint, br_scalar pRadius, br_scalar* pT);
int CALL_ASM_LinePolyCollWithSphere(br_vector3* pStart, br_vector3* pEnd, tCollision_shape_polyhedron* pShape, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);
int CALL_ASM_LineBoxColl(br_vector3* pStart, br_vector3* pEnd, br_bounds* pBounds, br_vector3* pPoint, br_scalar* pT);
int CALL_ASM_FUN_0045d5e0(tCollision_shape_sphere_data* pSphere1, tCollision_shape_sphere_data* pSphere2, br_vector3* pStart, br_vector3* pEnd, br_vector3* pNormal, float* pFactor);
int CALL_ASM_FUN_0045d920(br_scalar* pStart, br_scalar* pEnd, br_scalar* pEdge_start, br_scalar* pEdge_end, br_scalar* pSphere, br_scalar* pCollision_pos, br_scalar* pNormal, br_scalar* pT, tU32 pStart_flags, tU32 pEnd_flags);
int CALL_ASM_FUN_0045e200(br_scalar* pClearance, tCollision_shape_polyhedron_data* pShape, const br_vector3* pStart, const br_vector3* pEnd, br_vector3* pHit_position, br_vector3* pNormal, br_scalar* pFactor);
int CALL_ASM_FUN_0045e4e0(float* p1, float* p2, float* p3, float* p4, float* p5, float* p6, float* p7);
int CALL_ASM_MultiRayCheckSingleFace(int pNum_rays, tFace_ref* pFace, br_vector3* ray_pos, br_vector3* ray_dir, br_vector3* normal, br_scalar* rt);

extern void C2_HOOK_FASTCALL StationarySphereEdgeCollide(const br_vector3* pEdge_start, const br_vector3* pEdge_end, br_vector3* pEdge_direction, br_scalar pEdge_length_squared, const br_vector3* pSphere_end, const tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);
extern void C2_HOOK_FASTCALL FUN_0045e020(const br_vector3* pVertex, const br_vector3* pSphere_start, const br_vector3* pSphere_end, const br_vector3* pSphere_direction, const tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);
extern int C2_HOOK_FASTCALL SphereBoxIntersection(br_bounds* pBounds, br_vector3* pPoint, br_scalar pRadius_squared, br_vector3* pClosest);
extern int C2_HOOK_FASTCALL LineSphereColl(const br_vector3* pStart, const br_vector3* pEnd, tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);
extern int C2_HOOK_FASTCALL LineSphereCollWithSphere(const br_vector3* pStart, const br_vector3* pEnd, tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);
extern void C2_HOOK_FASTCALL FUN_0045d5e0(tCollision_shape_sphere_data* pSphere1, tCollision_shape_sphere_data* pSphere2, br_vector3* pStart, br_vector3* pEnd, br_vector3* pNormal, float* pFactor);
extern void C2_HOOK_FASTCALL FUN_0045d920(br_scalar* pStart, br_scalar* pEnd, br_scalar* pEdge_start, br_scalar* pEdge_end, br_scalar* pSphere, br_scalar* pCollision_pos, br_scalar* pNormal, br_scalar* pT, tU32 pStart_flags, tU32 pEnd_flags);
extern void C2_HOOK_FASTCALL FUN_0045e200(br_scalar* pClearance, tCollision_shape_polyhedron_data* pShape, const br_vector3* pStart, const br_vector3* pEnd, br_vector3* pHit_position, br_vector3* pNormal, br_scalar* pFactor);
extern void C2_HOOK_FASTCALL FUN_0045e4e0(float* p1, float* p2, float* p3, float* p4, float* p5, float* p6, float* p7);
extern void C2_HOOK_FASTCALL MultiRayCheckSingleFace(int pNum_rays, tFace_ref* pFace, br_vector3* ray_pos, br_vector3* ray_dir, br_vector3* normal, br_scalar* rt);
extern int C2_HOOK_FASTCALL PickBoundsTestRay__raycast(br_bounds* b, br_vector3* rp, br_vector3* rd, br_scalar t_near, br_scalar t_far, br_scalar* new_t_near, br_scalar* new_t_far);

/* Everything one call can read or write.  Outputs land in out[] / t[]. */
typedef struct {
    br_vector3 v[8];                 /* line ends, ray directions, edge ends, ... */
    br_bounds bounds;
    br_bounds bounds_out;
    br_matrix34 m;
    tCollision_shape_sphere_data sphere[2];
    tCollision_shape_polyhedron poly;
    br_vector4 planes[10];
    br_vector3 points[8];
    tPolyhedron_edge_indexes edges[12];
    tFace_ref face;
    br_material material;
    char identifier[8];
    br_vector3 out[6];
    float t[8];
    int ret;
} tColl_world;

static tColl_world g_cw;
static tColl_world g_cw_snapshot;
static tColl_world g_cw_c;
static unsigned int g_coll_rng;

static float CollRand(float pLo, float pHi) {
    g_coll_rng = g_coll_rng * 1103515245u + 12345u;
    return pLo + (pHi - pLo) * (float)((g_coll_rng >> 8) & 0xffff) / 65535.f;
}

static void CollRandVec(br_vector3* pV, float pRange) {
    BrVector3Set(pV, CollRand(-pRange, pRange), CollRand(-pRange, pRange), CollRand(-pRange, pRange));
}

/* A random but valid world: a box, two spheres, a convex polyhedron (box
 * planes, inward normals with n.p + d >= 0 inside, plus two corner cuts), a
 * triangle with its plane, and lines that often cross all of them. */
static void BuildCollWorld(unsigned int pSeed) {
    tColl_world* w = &g_cw;
    br_vector3 e1;
    br_vector3 e2;
    float half[3];
    int i;
    static const char* ids[] = { "ROAD", "!WALL", ">GATE", "?SOFT" };

    memset(w, 0, sizeof(*w));
    g_coll_rng = pSeed * 2654435761u + 1u;
    for (i = 0; i < 8; i++) {
        CollRandVec(&w->v[i], 4.f);
    }
    if (pSeed % 5 == 0) {
        w->v[1] = w->v[0]; /* zero-length line */
    }
    /* v[5]: edge v[2]->v[3]; v[6]: line v[0]->v[1] (direction arguments) */
    BrVector3Sub(&w->v[5], &w->v[3], &w->v[2]);
    BrVector3Sub(&w->v[6], &w->v[1], &w->v[0]);
    for (i = 0; i < 3; i++) {
        half[i] = CollRand(0.3f, 2.f);
        w->bounds.min.v[i] = -half[i] + CollRand(-0.5f, 0.5f);
        w->bounds.max.v[i] = w->bounds.min.v[i] + 2.f * half[i];
    }
    for (i = 0; i < 12; i++) {
        ((float*)w->m.m)[i] = CollRand(-2.f, 2.f);
    }
    for (i = 0; i < 2; i++) {
        w->sphere[i].radius = CollRand(0.1f, 2.f);
        w->sphere[i].radius_squared = w->sphere[i].radius * w->sphere[i].radius;
        CollRandVec(&w->sphere[i].center, 2.f);
    }
    for (i = 0; i < 3; i++) {
        w->planes[2 * i].v[i] = 1.f;
        w->planes[2 * i].v[3] = -w->bounds.min.v[i];
        w->planes[2 * i + 1].v[i] = -1.f;
        w->planes[2 * i + 1].v[3] = w->bounds.max.v[i];
    }
    for (i = 6; i < 8; i++) {
        br_vector3 n;
        CollRandVec(&n, 1.f);
        BrVector3Normalise(&n, &n);
        w->planes[i].v[0] = -n.v[0];
        w->planes[i].v[1] = -n.v[1];
        w->planes[i].v[2] = -n.v[2];
        w->planes[i].v[3] = CollRand(0.3f, 1.5f);
    }
    for (i = 0; i < 8; i++) {
        BrVector3Set(&w->points[i], (i & 1) ? w->bounds.max.v[0] : w->bounds.min.v[0],
            (i & 2) ? w->bounds.max.v[1] : w->bounds.min.v[1], (i & 4) ? w->bounds.max.v[2] : w->bounds.min.v[2]);
    }
    for (i = 0; i < 12; i++) {
        w->edges[i].index1 = (tU8)(i % 8);
        w->edges[i].index2 = (tU8)((i * 3 + 1) % 8);
    }
    w->poly.common.type = kCollisionShapeType_Polyhedron;
    w->poly.common.bb = w->bounds;
    w->poly.polyhedron.count_points = 8;
    w->poly.polyhedron.count_edges = 12;
    w->poly.polyhedron.count_planes = (pSeed & 1) ? 8 : 6;
    w->poly.polyhedron.points = w->points;
    w->poly.polyhedron.edges = w->edges;
    w->poly.polyhedron.planes = w->planes;

    for (i = 0; i < 3; i++) {
        CollRandVec(&w->face.v[i], 3.f);
    }
    BrVector3Sub(&e1, &w->face.v[1], &w->face.v[0]);
    BrVector3Sub(&e2, &w->face.v[2], &w->face.v[0]);
    BrVector3Cross(&w->face.normal, &e1, &e2);
    BrVector3Normalise(&w->face.normal, &w->face.normal);
    w->face.d = BrVector3Dot(&w->face.normal, &w->face.v[0]);
    strcpy(w->identifier, ids[(pSeed / 2) % 4]);
    w->material.identifier = w->identifier;
    w->material.flags = (pSeed & 2) ? BR_MATF_TWO_SIDED : 0;
    /* face.a stays NULL: the port's ActorIsPowerup skip is a deliberate addition */
    w->face.material = (pSeed % 7 == 3) ? NULL : &w->material;
    gPling_materials = (pSeed / 3) & 1;
    for (i = 0; i < 8; i++) {
        w->t[i] = 100.f;
    }
}

/* Words equal, or both plausible floats within 1e-4 relative / 1e-5 absolute.
 * Integers and pointers must match exactly (see damage-tests.md). */
static int LooksLikeFloatWord(unsigned int pW) {
    unsigned int e = (pW >> 23) & 0xff;
    return pW == 0 || pW == 0x80000000u || (e >= 0x60 && e < 0xa0);
}

/* Which tColl_world field a byte offset falls in, for failure messages. */
static const char* CollWorldField(size_t pOffset, size_t* pField_offset) {
    static const struct { size_t offset; const char* name; } fields[] = {
        { offsetof(tColl_world, v), "v" }, { offsetof(tColl_world, bounds), "bounds" },
        { offsetof(tColl_world, bounds_out), "bounds_out" }, { offsetof(tColl_world, m), "m" },
        { offsetof(tColl_world, sphere), "sphere" }, { offsetof(tColl_world, poly), "poly" },
        { offsetof(tColl_world, planes), "planes" }, { offsetof(tColl_world, points), "points" },
        { offsetof(tColl_world, edges), "edges" }, { offsetof(tColl_world, face), "face" },
        { offsetof(tColl_world, material), "material" }, { offsetof(tColl_world, identifier), "identifier" },
        { offsetof(tColl_world, out), "out" }, { offsetof(tColl_world, t), "t" }, { offsetof(tColl_world, ret), "ret" },
    };
    size_t i;

    for (i = sizeof(fields) / sizeof(fields[0]); i-- > 0;) {
        if (pOffset >= fields[i].offset) {
            *pField_offset = pOffset - fields[i].offset;
            return fields[i].name;
        }
    }
    *pField_offset = pOffset;
    return "?";
}

/* Relative float tolerance of the comparison; see test_asm_collision_leaves. */
static double g_coll_rel_tol = 1e-4;

static int CompareCollWorlds(const char* pName, unsigned int pSeed) {
    const unsigned int* a = (const unsigned int*)&g_cw_c;
    const unsigned int* b = (const unsigned int*)&g_cw;
    size_t i;

    for (i = 0; i < sizeof(tColl_world) / 4; i++) {
        float fa;
        float fb;

        if (a[i] == b[i]) {
            continue;
        }
        memcpy(&fa, &a[i], 4);
        memcpy(&fb, &b[i], 4);
        if (LooksLikeFloatWord(a[i]) && LooksLikeFloatWord(b[i])
            && fabs(fa - fb) <= 1e-5 + g_coll_rel_tol * fabs(fb)) {
            continue;
        }
        {
            size_t field_offset_;
            const char* field_ = CollWorldField(i * 4, &field_offset_);
            printf("FAIL %s: %s seed %u: %s+0x%x: C 0x%08x (%g), asm 0x%08x (%g)\n", g_test, pName, pSeed,
                field_, (unsigned)field_offset_, a[i], fa, b[i], fb);
            printf("     ret C %d asm %d, t[0] C %g asm %g\n", g_cw_c.ret, g_cw.ret, g_cw_c.t[0], g_cw.t[0]);
        }
        g_failed = 1;
        return 0;
    }
    return 1;
}

/* Runs one routine's C then asm form on the same world.  Each RUN_ macro
 * argument is the call written against `w`. */
#define COLL_DIFF(NAME, C_CALL, ASM_CALL)                         \
    do {                                                          \
        unsigned int seed_;                                       \
        int bad_ = 0;                                             \
        for (seed_ = 1; seed_ <= 4000 && bad_ < 3; seed_++) {     \
            tColl_world* w = &g_cw;                               \
            BuildCollWorld(seed_);                                \
            g_cw_snapshot = g_cw;                                 \
            C_CALL;                                               \
            g_cw_c = g_cw;                                        \
            g_cw = g_cw_snapshot;                                 \
            w = &g_cw;                                            \
            ASM_CALL;                                             \
            if (!CompareCollWorlds(NAME, seed_)) {                \
                bad_++;                                           \
            }                                                     \
        }                                                         \
    } while (0)

/* Every leaf collision routine: C port and original asm agree on 4000 random worlds. */
static void test_asm_collision_leaves(void) {
    COLL_DIFF("GetNewBoundingBox",
        GetNewBoundingBox(&w->bounds_out, &w->bounds, &w->m),
        CALL_ASM_GetNewBoundingBox(&w->bounds_out, &w->bounds, &w->m));
    COLL_DIFF("PickBoundsTestRay__finteray",
        w->ret = PickBoundsTestRay__finteray(&w->bounds, &w->v[0], &w->v[1], 0.f, w->t[0] * 0.05f, &w->t[1], &w->t[2]),
        w->ret = CALL_ASM_PickBoundsTestRay__finteray(&w->bounds, &w->v[0], &w->v[1], 0.f, w->t[0] * 0.05f, &w->t[1], &w->t[2]));
    COLL_DIFF("PickBoundsTestRay__raycast",
        w->ret = PickBoundsTestRay__raycast(&w->bounds, &w->v[0], &w->v[1], 0.f, w->t[0] * 0.05f, &w->t[1], &w->t[2]),
        w->ret = CALL_ASM_PickBoundsTestRay__raycast(&w->bounds, &w->v[0], &w->v[1], 0.f, w->t[0] * 0.05f, &w->t[1], &w->t[2]));
    COLL_DIFF("StationarySphereEdgeCollide",
        StationarySphereEdgeCollide(&w->v[2], &w->v[3], &w->v[5], BrVector3LengthSquared(&w->v[5]), &w->v[1], &w->sphere[0], &w->out[0], &w->out[1], &w->t[0]),
        CALL_ASM_StationarySphereEdgeCollide(&w->v[2], &w->v[3], &w->v[5], BrVector3LengthSquared(&w->v[5]), &w->v[1], &w->sphere[0], &w->out[0], &w->out[1], &w->t[0]));
    COLL_DIFF("FUN_0045e020",
        FUN_0045e020(&w->v[2], &w->v[0], &w->v[1], &w->v[6], &w->sphere[0], &w->out[0], &w->out[1], &w->t[0]),
        CALL_ASM_FUN_0045e020(&w->v[2], &w->v[0], &w->v[1], &w->v[6], &w->sphere[0], &w->out[0], &w->out[1], &w->t[0]));
    COLL_DIFF("SphereFaceCollide",
        SphereFaceCollide(&w->face, &w->v[0], &w->v[1], w->sphere[0].radius, NULL, &w->out[1], &w->t[0]),
        CALL_ASM_SphereFaceCollide(&w->face, &w->v[0], &w->v[1], w->sphere[0].radius, NULL, &w->out[1], &w->t[0]));
    COLL_DIFF("SphereBoxIntersection",
        w->ret = SphereBoxIntersection(&w->bounds, &w->v[0], w->sphere[0].radius_squared * 4.f, &w->out[0]),
        w->ret = CALL_ASM_SphereBoxIntersection(&w->bounds, &w->v[0], w->sphere[0].radius_squared * 4.f, &w->out[0]));
    COLL_DIFF("LineBoxCollWithSphere",
        w->ret = LineBoxCollWithSphere(&w->v[0], &w->v[1], &w->bounds, &w->out[0], &w->out[1], &w->t[0]),
        w->ret = CALL_ASM_LineBoxCollWithSphere(&w->v[0], &w->v[1], &w->bounds, &w->out[0], &w->out[1], &w->t[0]));
    COLL_DIFF("LineSphereColl",
        w->ret = LineSphereColl(&w->v[0], &w->v[1], &w->sphere[0], &w->out[0], &w->out[1], &w->t[0]),
        w->ret = CALL_ASM_LineSphereColl(&w->v[0], &w->v[1], &w->sphere[0], &w->out[0], &w->out[1], &w->t[0]));
    COLL_DIFF("LineSphereCollWithSphere",
        w->ret = LineSphereCollWithSphere(&w->v[0], &w->v[1], &w->sphere[0], &w->out[0], &w->out[1], &w->t[0]),
        w->ret = CALL_ASM_LineSphereCollWithSphere(&w->v[0], &w->v[1], &w->sphere[0], &w->out[0], &w->out[1], &w->t[0]));
    COLL_DIFF("LinePolyColl",
        w->ret = LinePolyColl(&w->v[0], &w->v[1], &w->poly.polyhedron, &w->out[0], w->sphere[0].radius * 0.25f, &w->t[0]),
        w->ret = CALL_ASM_LinePolyColl(&w->v[0], &w->v[1], &w->poly.polyhedron, &w->out[0], w->sphere[0].radius * 0.25f, &w->t[0]));
    COLL_DIFF("LinePolyCollWithSphere",
        w->ret = LinePolyCollWithSphere(&w->v[0], &w->v[1], &w->poly, &w->out[0], &w->out[1], &w->t[0]),
        w->ret = CALL_ASM_LinePolyCollWithSphere(&w->v[0], &w->v[1], &w->poly, &w->out[0], &w->out[1], &w->t[0]));
    COLL_DIFF("LineBoxColl",
        w->ret = LineBoxColl(&w->v[0], &w->v[1], &w->bounds, &w->out[0], &w->t[0]),
        w->ret = CALL_ASM_LineBoxColl(&w->v[0], &w->v[1], &w->bounds, &w->out[0], &w->t[0]));
    COLL_DIFF("FUN_0045d5e0",
        FUN_0045d5e0(&w->sphere[0], &w->sphere[1], &w->v[0], &w->v[1], &w->out[1], &w->t[0]),
        CALL_ASM_FUN_0045d5e0(&w->sphere[0], &w->sphere[1], &w->v[0], &w->v[1], &w->out[1], &w->t[0]));
    /* FUN_0045d920 keeps float temporaries where the asm uses 80-bit ones
     * (see the shortcut note in finteray.c): grazing hits differ by ~1e-4. */
    g_coll_rel_tol = 1e-3;
    COLL_DIFF("FUN_0045d920",
        FUN_0045d920(w->v[0].v, w->v[1].v, w->v[2].v, w->v[3].v, (br_scalar*)&w->sphere[0], w->out[0].v, w->out[1].v, &w->t[0], seed_ & 3, (seed_ >> 2) & 3),
        CALL_ASM_FUN_0045d920(w->v[0].v, w->v[1].v, w->v[2].v, w->v[3].v, (br_scalar*)&w->sphere[0], w->out[0].v, w->out[1].v, &w->t[0], seed_ & 3, (seed_ >> 2) & 3));
    g_coll_rel_tol = 1e-4;
    COLL_DIFF("FUN_0045e200",
        FUN_0045e200(&w->sphere[0].radius, &w->poly.polyhedron, &w->v[0], &w->v[1], &w->out[0], &w->out[1], &w->t[0]),
        CALL_ASM_FUN_0045e200(&w->sphere[0].radius, &w->poly.polyhedron, &w->v[0], &w->v[1], &w->out[0], &w->out[1], &w->t[0]));
    COLL_DIFF("FUN_0045e4e0",
        FUN_0045e4e0(&w->sphere[0].radius, (float*)&w->poly.common, w->v[0].v, w->v[1].v, w->out[0].v, w->out[1].v, &w->t[0]),
        CALL_ASM_FUN_0045e4e0(&w->sphere[0].radius, (float*)&w->poly.common, w->v[0].v, w->v[1].v, w->out[0].v, w->out[1].v, &w->t[0]));
    COLL_DIFF("MultiRayCheckSingleFace",
        MultiRayCheckSingleFace(1 + seed_ % 4, &w->face, &w->v[0], &w->v[4], &w->out[0], &w->t[0]),
        CALL_ASM_MultiRayCheckSingleFace(1 + seed_ % 4, &w->face, &w->v[0], &w->v[4], &w->out[0], &w->t[0]));
}
#endif

/* ---- convex-hull builders: C ports vs the original asm (asm_hull.c, x86 only) ----
 * These build the polyhedron collision shapes of cars and objects from model
 * vertices at load time.  Each case: a random point cloud / model (sometimes
 * flat, collinear or with duplicates, to reach the error paths), snapshot,
 * C, restore, original asm, compare everything.
 * Regenerate the asm: sh src/carma2/tests/regen_asm_hull.sh */
#if defined(_M_IX86)
int CALL_ASM_ConvexHull3D(tCollision_shape_polyhedron_data* pPolyhedron, int pUnused);
int CALL_ASM_FUN_00422030(br_model* pModel, int pCount_vertices, int* pVertex_indices);
int CALL_ASM_FUN_00422400(tCollision_shape_polyhedron_data* pPolyhedron, int* pVertex_indices, br_model* pModel, int pCount_vertices);
int CALL_ASM_FUN_004222c0(int* pOut_point_count, int* pVertex_indices, br_model* pModel, int pMin_point_count, int pMax_point_count);

#define HULL_MAX_POINTS 300 /* ConvexHull3D's scratch size: the original copies all 300 */

typedef struct {
    tCollision_shape_polyhedron_data poly;
    br_vector3 points[HULL_MAX_POINTS];
    tPolyhedron_edge_indexes edges[3 * HULL_MAX_POINTS];
    br_vector4 planes[2 * HULL_MAX_POINTS];
    br_model model;
    br_vertex vertices[64];
    int indices[64];
    int out_count;
    int ret;
} tHull_world;

static tHull_world g_hw;
/* Collinear clouds make FUN_00422030's "sum of distances" tie for many vertex
 * pairs; which one goes then follows the x87's 80-bit rounding (the C sums in
 * double).  Real hulls are never a line, so the vertex-reduction tests skip it. */
static int g_hull_allow_collinear = 1;
static tHull_world g_hw_snapshot;
static tHull_world g_hw_c;

/* A cloud of 4..63 points: random in a box, or flat, collinear, or with duplicates. */
static void BuildHullWorld(unsigned int pSeed) {
    tHull_world* w = &g_hw;
    int n;
    int i;

    memset(w, 0, sizeof(*w));
    g_coll_rng = pSeed * 2246822519u + 3u;
    n = 4 + (int)(pSeed % 60);
    for (i = 0; i < n; i++) {
        CollRandVec(&w->vertices[i].p, 2.f);
        switch (pSeed % 9) {
        case 0: /* flat */
            w->vertices[i].p.v[1] = 0.25f;
            break;
        case 1: /* collinear */
            if (!g_hull_allow_collinear) {
                break;
            }
            w->vertices[i].p.v[1] = w->vertices[i].p.v[0] * 0.5f;
            w->vertices[i].p.v[2] = w->vertices[i].p.v[0] * -2.f;
            break;
        case 2: /* duplicates */
            if (i > 0 && i % 3 == 0) {
                w->vertices[i].p = w->vertices[i - 1].p;
            }
            break;
        }
        w->points[i] = w->vertices[i].p;
    }
    w->model.vertices = w->vertices;
    w->model.nvertices = (br_uint_16)n;
    w->poly.points = w->points;
    w->poly.edges = w->edges;
    w->poly.planes = w->planes;
    w->poly.count_points = n;
}

static int CompareHullWorlds(const char* pName, unsigned int pSeed) {
    const unsigned int* a = (const unsigned int*)&g_hw_c;
    const unsigned int* b = (const unsigned int*)&g_hw;
    size_t i;

    for (i = 0; i < sizeof(tHull_world) / 4; i++) {
        float fa;
        float fb;

        if (a[i] == b[i]) {
            continue;
        }
        memcpy(&fa, &a[i], 4);
        memcpy(&fb, &b[i], 4);
        if (LooksLikeFloatWord(a[i]) && LooksLikeFloatWord(b[i]) && fabs(fa - fb) <= 1e-5 + 1e-4 * fabs(fb)) {
            continue;
        }
        printf("FAIL %s: %s seed %u: hull world byte 0x%x: C 0x%08x, asm 0x%08x (ret C %d asm %d, points C %d asm %d)\n",
            g_test, pName, pSeed, (unsigned)(i * 4), a[i], b[i], g_hw_c.ret, g_hw.ret,
            g_hw_c.poly.count_points, g_hw.poly.count_points);
        printf("     (points at 0x%x, edges at 0x%x, planes at 0x%x, model at 0x%x, indices at 0x%x)\n",
            (unsigned)offsetof(tHull_world, points), (unsigned)offsetof(tHull_world, edges),
            (unsigned)offsetof(tHull_world, planes), (unsigned)offsetof(tHull_world, model),
            (unsigned)offsetof(tHull_world, indices));
        g_failed = 1;
        return 0;
    }
    return 1;
}

#define HULL_DIFF(NAME, C_CALL, ASM_CALL)                         \
    do {                                                          \
        unsigned int seed_;                                       \
        int bad_ = 0;                                             \
        for (seed_ = 1; seed_ <= 1500 && bad_ < 3; seed_++) {     \
            tHull_world* w = &g_hw;                               \
            BuildHullWorld(seed_);                                \
            g_hw_snapshot = g_hw;                                 \
            C_CALL;                                               \
            g_hw_c = g_hw;                                        \
            g_hw = g_hw_snapshot;                                 \
            w = &g_hw;                                            \
            ASM_CALL;                                             \
            if (!CompareHullWorlds(NAME, seed_)) {                \
                bad_++;                                           \
            }                                                     \
        }                                                         \
    } while (0)

/* The hull builders: C port and original asm agree on 1500 random point clouds. */
static void test_asm_hull(void) {
    HULL_DIFF("ConvexHull3D",
        w->ret = ConvexHull3D(&w->poly),
        w->ret = CALL_ASM_ConvexHull3D(&w->poly, 0));
    g_hull_allow_collinear = 0;
    HULL_DIFF("FUN_00422030",
        w->ret = FUN_00422030(&w->model, 4 + (int)(seed_ % 7), w->indices),
        w->ret = CALL_ASM_FUN_00422030(&w->model, 4 + (int)(seed_ % 7), w->indices));
    HULL_DIFF("FUN_00422400",
        w->ret = FUN_00422400(&w->poly, w->indices, &w->model, 4 + (int)(seed_ % 12)),
        w->ret = CALL_ASM_FUN_00422400(&w->poly, w->indices, &w->model, 4 + (int)(seed_ % 12)));
    HULL_DIFF("FUN_004222c0",
        w->ret = FUN_004222c0(&w->out_count, w->indices, &w->model, (int)(seed_ % 6), 3 + (int)(seed_ % 20)),
        w->ret = CALL_ASM_FUN_004222c0(&w->out_count, w->indices, &w->model, (int)(seed_ % 6), 3 + (int)(seed_ % 20)));
}
#endif

/* ---- contact builders: C ports vs the original asm (asm_collision.c, x86 only) ----
 * The routines one level above the leaves: contact-list insertion (FUN_00422fe0),
 * nearest hit in a face list (FUN_004226d0 / FUN_004227a0), tBounds fill, the
 * edge-vs-moving-edge contact (FUN_00424990 and its fallback FUN_00425630), the
 * car-box face cull (FUN_00423320), and the sphere-edge / point / edge contacts
 * against the car's box faces (FUN_00423ce0, FUN_00423ed0, FUN_004236a0).
 * gFace_list__car, gINT_00679434 and the flags the routines read are globals: they
 * live in the world and are loaded before / saved after each side, so both sides
 * start from the same state and their writes are compared.
 * RayCastThruFaceList and RayCastInBox have no asm body (C-only, thunked): both
 * sides share the C, so they are not themselves covered here.
 * Regenerate the asm: sh src/carma2/tests/regen_asm_collision.sh */
#if defined(_M_IX86)
int CALL_ASM_FUN_00422fe0(tCollision_contact* pCollision_list, float* pContact_pos, float pT, float* pNormal, undefined4 pUnk5, int pCollision_count, tPhysics_object* pOwner, int pType, void* pCollision_data, float* pOptional_normal);
int CALL_ASM_FUN_004226d0(const br_vector3* pRay_pos, const br_vector3* pRay_dir, br_vector3* pHit_normal, br_scalar* pDistance, br_vector3* pHit_position, tFace_ref* pFaces, int pFace_count);
int CALL_ASM_FUN_004227a0(br_vector3* pRay_pos, br_vector3* pRay_dir, br_vector3* pHit_normal, br_scalar* pBest_t, br_vector3* pHit_pos, tFace_ref** pFaces, int pFace_count);
int CALL_ASM_FillInBounds(tBounds* pBounds);
int CALL_ASM_FUN_00425630(const br_vector3* p1, const br_vector3* p2, const br_vector3* p3, const br_vector3* p4, const br_vector3* p5, const br_vector3* p6, const br_vector3* p7, const br_vector3* p8, tCollision_contact* p9, undefined4 p10, const tPhysics_object* p11, const tPhysics_object* p12);
int CALL_ASM_FUN_00423320(tPhysics_object* pObject, tPhysics_shape* pShape, br_matrix34* pMatrix);
int CALL_ASM_FUN_00423ce0(br_vector3* pStart, br_vector3* pEnd, tPhysics_object* pOwner, br_scalar* pSphere, void* pCollision_list, int pCollision_count, br_vector3* pEdge_start, br_vector3* pEdge_end, void* pCollision_data);
int CALL_ASM_FUN_00423ed0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch);
int CALL_ASM_FUN_004236a0(tPhysics_object* pObject, tPhysics_shape* pShape, void* pCollision_slot, int pCollision_count, int pMax_collisions, tCollision_shape_test_data* pShape_data, void* pScratch, int* pHas_collision);
int CALL_ASM_FUN_00424990(float* p1, float* p2, float* p3, float* p4, float* p5, float* p6, tCollision_contact* p7, undefined4 p8, tPhysics_object* p9, tPhysics_object* p10);
int CALL_ASM_FUN_0041e3f0(br_vector3* pRay_pos, br_vector3* pRay_dir, br_vector3* pHit_pos, br_scalar* pT, void* pRay_context);

extern tFace_ref gFace_list__car[300];
extern int gINT_00679434;

#define CB_CAR_FACES 12 /* gFace_list__car[0..CB_CAR_FACES) is part of the world */

/* Everything one contact-builder call can read or write. */
typedef struct {
    tPhysics_object obj;      /* the owner / car */
    tPhysics_object obj2;     /* the other body (FUN_00425630 / FUN_00424990 with two bodies) */
    br_actor actor;
    br_actor actor2;
    float joint_raw[32];      /* obj.physics_joint2: tPhysics_joint has a flexible array */
    tCollision_contact contacts[6];
    tCollision_shape_test_data shape_data;
    tPolyhedron_edge_indexes edges[16];
    tPhysics_shape shape;
    tFace_ref faces[8];       /* a free face list (FUN_004226d0 / FUN_004227a0) */
    tFace_ref* face_ptrs[8];
    tFace_ref car_faces[CB_CAR_FACES]; /* loaded into / saved from gFace_list__car */
    br_material material[4];
    char identifier[4][8];
    tBounds bounds;
    br_matrix34 bounds_mat;
    br_matrix34 part_mat;
    void* ray_context[3];     /* FUN_0041e3f0 reads the object at +8 */
    br_vector3 v[12];
    br_vector3 e[8];          /* FUN_00425630's arguments: edges that touch at the end of the step */
    br_vector3 out[4];
    float sphere[5];          /* tCollision_shape_sphere_data: radius, centre, radius^2 */
    float t[4];
    int globals[4];           /* gINT_00679434, gUNK_006793d0, gSensible_place_collect_active, gPling_materials */
    int has_collision;
    int ret;
} tCb_world;

static tCb_world g_cbw;
static tCb_world g_cbw_snapshot;
static tCb_world g_cbw_c;

/* Loads the globals the routines read from the world (before each side). */
static void CbLoadGlobals(void) {
    memcpy(gFace_list__car, g_cbw.car_faces, sizeof(g_cbw.car_faces));
    gINT_00679434 = g_cbw.globals[0];
    gUNK_006793d0 = g_cbw.globals[1];
    gSensible_place_collect_active = g_cbw.globals[2];
    gPling_materials = g_cbw.globals[3];
}

/* Saves what the routines wrote to globals into the world (after each side). */
static void CbSaveGlobals(void) {
    memcpy(g_cbw.car_faces, gFace_list__car, sizeof(g_cbw.car_faces));
    g_cbw.globals[0] = gINT_00679434;
    g_cbw.globals[1] = gUNK_006793d0;
    g_cbw.globals[2] = gSensible_place_collect_active;
    g_cbw.globals[3] = gPling_materials;
}

/* A random rigid transform: Gram-Schmidt rows of random vectors, translation in +/- pRange. */
static void CbRandRigid(br_matrix34* pM, float pRange) {
    br_vector3 a;
    br_vector3 b;
    br_vector3 c;
    float d;

    do {
        CollRandVec(&a, 1.f);
    } while (BrVector3LengthSquared(&a) < 0.05f);
    BrVector3Normalise(&a, &a);
    do {
        CollRandVec(&b, 1.f);
        d = BrVector3Dot(&a, &b);
        b.v[0] -= d * a.v[0];
        b.v[1] -= d * a.v[1];
        b.v[2] -= d * a.v[2];
    } while (BrVector3LengthSquared(&b) < 0.05f);
    BrVector3Normalise(&b, &b);
    BrVector3Cross(&c, &a, &b);
    BrVector3Copy((br_vector3*)pM->m[0], &a);
    BrVector3Copy((br_vector3*)pM->m[1], &b);
    BrVector3Copy((br_vector3*)pM->m[2], &c);
    CollRandVec((br_vector3*)pM->m[3], pRange);
}

/* A triangle around pCentre (size pSize) with its unit normal and plane distance. */
static void CbRandFace(tFace_ref* pFace, const br_vector3* pCentre, float pSize, br_material* pMaterial) {
    br_vector3 e1;
    br_vector3 e2;
    int i;

    memset(pFace, 0, sizeof(*pFace));
    do {
        for (i = 0; i < 3; i++) {
            CollRandVec(&pFace->v[i], pSize);
            BrVector3Accumulate(&pFace->v[i], pCentre);
        }
        BrVector3Sub(&e1, &pFace->v[1], &pFace->v[0]);
        BrVector3Sub(&e2, &pFace->v[2], &pFace->v[0]);
        BrVector3Cross(&pFace->normal, &e1, &e2);
    } while (BrVector3LengthSquared(&pFace->normal) < 0.01f);
    BrVector3Normalise(&pFace->normal, &pFace->normal);
    pFace->d = BrVector3Dot(&pFace->normal, &pFace->v[0]);
    /* face.a stays NULL: the port's ActorIsPowerup skip in CheckSingleFace is a deliberate addition */
    pFace->material = pMaterial;
}

/* A random but valid world: two bodies with rigid transforms and actors, a joint,
 * a partly filled contact list, faces (free and car-box) crossing the space the
 * rays and edges sweep, a shape test buffer with points, ray ends and edges, an
 * edge pair built to cross at a chosen time (FUN_00424990), and a swept sphere. */
static void BuildCbWorld(unsigned int pSeed) {
    tCb_world* w = &g_cbw;
    static const char* ids[] = { "ROAD", "!WALL", ">GATE", "3MUD" };
    br_vector3 centre;
    br_vector3 x;
    br_vector3 d;
    float t0;
    float u0;
    float s0;
    int i;

    memset(w, 0, sizeof(*w));
    g_coll_rng = pSeed * 2654435761u + 7u;
    for (i = 0; i < 4; i++) {
        strcpy(w->identifier[i], ids[(i + pSeed) % 4]);
        w->material[i].identifier = w->identifier[i];
        w->material[i].flags = (i & 1) ? BR_MATF_TWO_SIDED : 0;
    }
    CbRandRigid(&w->obj.transform_matrix, 1.f);
    CbRandRigid(&w->actor.t.t.mat, 1.f);
    if (pSeed % 4 == 0) {
        w->actor.t.t.mat = w->obj.transform_matrix; /* at rest: actor == object */
    }
    CbRandRigid(&w->obj2.transform_matrix, 2.f);
    CbRandRigid(&w->actor2.t.t.mat, 2.f);
    w->obj.actor = &w->actor;
    w->obj2.actor = &w->actor2;
    CollRandVec(&w->obj.cmpos, 0.2f);
    for (i = 0; i < 3; i++) {
        w->obj.bb1.min.v[i] = CollRand(-1.f, -0.2f);
        w->obj.bb1.max.v[i] = CollRand(0.2f, 1.f);
    }
    w->obj.parent = (pSeed % 3 == 0) ? &w->obj2 : NULL;
    if (pSeed % 5 != 1) {
        tPhysics_joint* joint = (tPhysics_joint*)w->joint_raw;
        joint->type = (pSeed / 5) % 3;
        CollRandVec(&joint->field_0x08, 0.5f);
        w->obj.physics_joint2 = joint;
    }

    /* contacts: some filled, impulses (= contact times) sorted or not */
    for (i = 0; i < 6; i++) {
        w->contacts[i].impulse = CollRand(0.f, 1.2f);
        CollRandVec(&w->contacts[i].r1, 1.f);
        CollRandVec(&w->contacts[i].normal, 1.f);
        BrVector3Normalise(&w->contacts[i].normal, &w->contacts[i].normal);
        w->contacts[i].type = i;
    }
    if (pSeed & 8) {
        w->contacts[0].impulse = 1.5f; /* FUN_00425630 / FUN_00424990 need a later best time */
    }

    /* free faces and car box faces, crossing the unit-ish box around the origin */
    for (i = 0; i < 8; i++) {
        CollRandVec(&centre, 0.8f);
        CbRandFace(&w->faces[i], &centre, 2.f, (pSeed % 11 == 4) ? NULL : &w->material[(i + pSeed / 3) % 4]);
        w->face_ptrs[i] = &w->faces[(i * 3 + pSeed) % 8];
    }
    for (i = 0; i < CB_CAR_FACES; i++) {
        CollRandVec(&centre, 1.f);
        CbRandFace(&w->car_faces[i], &centre, 2.f, &w->material[(i + pSeed) % 4]);
        w->car_faces[i].flags = (i % 5 == 4) ? 0x80 : 0;
    }
    w->obj.box_face_start = (tU16)(pSeed % 3);
    w->obj.box_face_end = (tU16)(w->obj.box_face_start + (pSeed / 3) % (CB_CAR_FACES - 2));

    /* shape test data: points[i] -> points[64 + i] rays, edges between points */
    w->shape_data.point_count = (tU16)(1 + pSeed % 10);
    w->shape_data.edge_count = (tU16)(pSeed % 14);
    w->shape_data.edges = w->edges;
    for (i = 0; i < 16; i++) {
        CollRandVec(&w->shape_data.points[i], 1.2f);
        CollRandVec(&d, 1.f);
        BrVector3Add(&w->shape_data.points[64 + i], &w->shape_data.points[i], &d);
        w->shape_data.point_flags[i] = (i % 7 == 6);
        w->edges[i].index1 = (tU8)(i % 10);
        w->edges[i].index2 = (tU8)((i * 3 + 1 + pSeed) % 10);
    }
    w->shape.common.type = (pSeed % 6 == 5) ? kCollisionShapeType_Sphere : kCollisionShapeType_Box;
    for (i = 0; i < 3; i++) {
        w->shape.common.bb.min.v[i] = CollRand(-0.8f, -0.1f);
        w->shape.common.bb.max.v[i] = CollRand(0.1f, 0.8f);
    }
    CbRandRigid(&w->part_mat, 0.3f);

    /* tBounds for FillInBounds: any affine matrix */
    for (i = 0; i < 12; i++) {
        ((float*)w->bounds_mat.m)[i] = CollRand(-2.f, 2.f);
    }
    w->bounds.mat = &w->bounds_mat;
    for (i = 0; i < 3; i++) {
        w->bounds.original_bounds.min.v[i] = CollRand(-2.f, 0.f);
        w->bounds.original_bounds.max.v[i] = w->bounds.original_bounds.min.v[i] + CollRand(0.1f, 3.f);
    }

    /* v[0..1]: a ray / sphere sweep; v[2..3]: an edge near it; v[4]: insertion point near a contact */
    CollRandVec(&w->v[0], 1.5f);
    CollRandVec(&d, 1.5f);
    BrVector3Add(&w->v[1], &w->v[0], &d);
    CollRandVec(&w->v[2], 1.5f);
    CollRandVec(&w->v[3], 1.5f);
    BrVector3Add(&w->v[4], &w->contacts[pSeed % 4].r1, &w->obj.cmpos);
    if (pSeed & 16) {
        CollRandVec(&d, 0.05f);
        BrVector3Accumulate(&w->v[4], &d); /* near an existing contact: the duplicate checks */
    } else {
        CollRandVec(&w->v[4], 1.f);
    }
    CollRandVec(&w->v[5], 1.f);
    BrVector3Normalise(&w->v[5], &w->v[5]);
    if (pSeed & 32) {
        BrVector3Copy(&w->v[5], &w->contacts[pSeed % 4].normal);
    }
    BrVector3Sub(&w->v[11], &w->v[1], &w->v[0]); /* ray direction for the face-list casts */

    /* v[6..9] (FUN_00424990 p1..p6 = v[6], v[7], v[8], v[9], v[10], out[3]): edge A = p1 + u p2;
     * edge B at time t = (p3 + t p5) + s (p4 + t p6), built to cross A at t0. */
    CollRandVec(&w->v[6], 1.f);
    CollRandVec(&w->v[7], 1.5f);
    t0 = CollRand(0.f, 1.f);
    u0 = CollRand(0.f, 1.f);
    s0 = CollRand(0.f, 1.f);
    x.v[0] = w->v[6].v[0] + u0 * w->v[7].v[0];
    x.v[1] = w->v[6].v[1] + u0 * w->v[7].v[1];
    x.v[2] = w->v[6].v[2] + u0 * w->v[7].v[2];
    CollRandVec(&d, 1.5f);
    CollRandVec(&w->v[10], 1.f);
    CollRandVec(&w->out[3], (pSeed & 64) ? 0.3f : 0.f);
    for (i = 0; i < 3; i++) {
        w->v[9].v[i] = d.v[i] - t0 * w->out[3].v[i];
        w->v[8].v[i] = x.v[i] - s0 * d.v[i] - t0 * w->v[10].v[i];
    }

    /* e[2..7]: the same kind of edge pair, crossing at the end of the step (t = 1), which is
     * FUN_00425630's case (FUN_00424990's fallback); e[0] = p4 x p2, e[1] = p6 x p2 as there.
     * Every fifth world edge B is lifted past the coplanarity gate so it rejects the pair. */
    CollRandVec(&w->e[2], 1.f);
    CollRandVec(&w->e[3], 1.5f);
    u0 = CollRand(0.f, 1.f);
    s0 = CollRand(-0.1f, 1.1f);
    CollRandVec(&d, 1.5f);
    CollRandVec(&w->e[6], 1.f);
    CollRandVec(&w->e[7], 0.3f);
    for (i = 0; i < 3; i++) {
        x.v[i] = w->e[2].v[i] + u0 * w->e[3].v[i];
        w->e[5].v[i] = d.v[i] - w->e[7].v[i];
        w->e[4].v[i] = x.v[i] - s0 * d.v[i] - w->e[6].v[i];
    }
    /* Off the plane by a margin both sides agree on: touching exactly leaves the final normal flip
     * (sign of dir . normal, which the 0.002 coplanarity gate bounds) to rounding noise. */
    BrVector3Cross(&x, &w->e[3], &d);
    BrVector3Normalise(&x, &x);
    u0 = (pSeed % 5 == 2) ? 0.004f : CollRand(3e-4f, 1.5e-3f);
    BrVector3Scale(&x, &x, (pSeed & 32) ? -u0 : u0);
    BrVector3Accumulate(&w->e[4], &x);
    BrVector3Cross(&w->e[0], &w->e[5], &w->e[3]);
    BrVector3Cross(&w->e[1], &w->e[7], &w->e[3]);

    w->sphere[0] = CollRand(0.1f, 1.f);
    CollRandVec((br_vector3*)&w->sphere[1], 0.3f);
    w->sphere[4] = w->sphere[0] * w->sphere[0];
    w->ray_context[2] = &w->obj;
    w->globals[0] = 7;
    w->globals[1] = (pSeed / 7) & 1;
    w->globals[2] = (pSeed / 13) & 1;
    w->globals[3] = (pSeed / 17) & 1;
    for (i = 0; i < 4; i++) {
        w->t[i] = 100.f;
    }
}

/* Which tCb_world field a byte offset falls in, for failure messages. */
static const char* CbWorldField(size_t pOffset, size_t* pField_offset) {
    static const struct { size_t offset; const char* name; } fields[] = {
        { offsetof(tCb_world, obj), "obj" }, { offsetof(tCb_world, obj2), "obj2" },
        { offsetof(tCb_world, actor), "actor" }, { offsetof(tCb_world, actor2), "actor2" },
        { offsetof(tCb_world, joint_raw), "joint" }, { offsetof(tCb_world, contacts), "contacts" },
        { offsetof(tCb_world, shape_data), "shape_data" }, { offsetof(tCb_world, edges), "edges" },
        { offsetof(tCb_world, shape), "shape" }, { offsetof(tCb_world, faces), "faces" },
        { offsetof(tCb_world, face_ptrs), "face_ptrs" }, { offsetof(tCb_world, car_faces), "car_faces" },
        { offsetof(tCb_world, material), "material" }, { offsetof(tCb_world, identifier), "identifier" },
        { offsetof(tCb_world, bounds), "bounds" }, { offsetof(tCb_world, bounds_mat), "bounds_mat" },
        { offsetof(tCb_world, part_mat), "part_mat" }, { offsetof(tCb_world, ray_context), "ray_context" },
        { offsetof(tCb_world, v), "v" }, { offsetof(tCb_world, e), "e" }, { offsetof(tCb_world, out), "out" },
        { offsetof(tCb_world, sphere), "sphere" }, { offsetof(tCb_world, t), "t" },
        { offsetof(tCb_world, globals), "globals" }, { offsetof(tCb_world, has_collision), "has_collision" },
        { offsetof(tCb_world, ret), "ret" },
    };
    size_t i;

    for (i = sizeof(fields) / sizeof(fields[0]); i-- > 0;) {
        if (pOffset >= fields[i].offset) {
            *pField_offset = pOffset - fields[i].offset;
            return fields[i].name;
        }
    }
    *pField_offset = pOffset;
    return "?";
}

/* Same rule as CompareCollWorlds: equal words, or plausible floats within tolerance. */
static int CompareCbWorlds(const char* pName, unsigned int pSeed) {
    const unsigned int* a = (const unsigned int*)&g_cbw_c;
    const unsigned int* b = (const unsigned int*)&g_cbw;
    size_t i;

    if (getenv("C2_TRACE") != NULL && memcmp(a, b, sizeof(tCb_world)) != 0) {
        int shown = 0;
        for (i = 0; i < sizeof(tCb_world) / 4 && shown < 24; i++) {
            size_t field_offset_;
            if (a[i] != b[i]) {
                const char* field_ = CbWorldField(i * 4, &field_offset_);
                printf("     %s seed %u %s+0x%x: C 0x%08x asm 0x%08x\n", pName, pSeed, field_, (unsigned)field_offset_, a[i], b[i]);
                shown++;
            }
        }
    }
    for (i = 0; i < sizeof(tCb_world) / 4; i++) {
        float fa;
        float fb;

        if (a[i] == b[i]) {
            continue;
        }
        memcpy(&fa, &a[i], 4);
        memcpy(&fb, &b[i], 4);
        if (LooksLikeFloatWord(a[i]) && LooksLikeFloatWord(b[i])
            && fabs(fa - fb) <= 1e-5 + g_coll_rel_tol * fabs(fb)) {
            continue;
        }
        {
            size_t field_offset_;
            const char* field_ = CbWorldField(i * 4, &field_offset_);
            printf("FAIL %s: %s seed %u: %s+0x%x: C 0x%08x (%g), asm 0x%08x (%g)\n", g_test, pName, pSeed,
                field_, (unsigned)field_offset_, a[i], fa, b[i], fb);
            printf("     ret C %d asm %d\n", g_cbw_c.ret, g_cbw.ret);
        }
        g_failed = 1;
        return 0;
    }
    return 1;
}

static int g_cb_hits; /* worlds where the routine returned non-zero / changed something, per routine */
static int g_cb_skipped; /* worlds the routine's skip predicate excluded */

/* Edge pair v[6..10], out[3] (FUN_00424990's p1..p6) near tangency: the time-of-impact quadratic
 * a t^2 + b t + c has |b^2 - 4ac| within 1e-4 of b^2. There t ~ sqrt(discriminant) is so badly
 * conditioned that one ulp on a float input moves it as far as the C (float temporaries) and the
 * asm (53-bit x87 temporaries) drift apart, so neither result is more right than the other. */
static int CbNearTangentEdges(const tCb_world* pW) {
    const float* p1 = pW->v[6].v;
    const float* p2 = pW->v[7].v;
    const float* p3 = pW->v[8].v;
    const float* p4 = pW->v[9].v;
    const float* p5 = pW->v[10].v;
    const float* p6 = pW->out[3].v;
    double c1[3], c2[3], a, b, c, bb, ac4;
    int i;

    c1[0] = (double)p2[2] * p4[1] - (double)p4[2] * p2[1];
    c1[1] = (double)p4[2] * p2[0] - (double)p2[2] * p4[0];
    c1[2] = (double)p2[1] * p4[0] - (double)p4[1] * p2[0];
    c2[0] = (double)p2[2] * p6[1] - (double)p2[1] * p6[2];
    c2[1] = (double)p6[2] * p2[0] - (double)p2[2] * p6[0];
    c2[2] = (double)p2[1] * p6[0] - (double)p6[1] * p2[0];
    a = b = c = 0.;
    for (i = 0; i < 3; i++) {
        a += c2[i] * p5[i];
        b += c1[i] * p5[i] + c2[i] * (p3[i] - (double)p1[i]);
        c += c1[i] * (p3[i] - (double)p1[i]);
    }
    bb = b * b;
    ac4 = 4. * a * c;
    return fabs(bb - ac4) <= 1e-4 * (fabs(bb) > fabs(ac4) ? fabs(bb) : fabs(ac4));
}

#define CB_DIFF(NAME, C_CALL, ASM_CALL) CB_DIFF_SKIP(NAME, 0, C_CALL, ASM_CALL)

/* Runs C_CALL and ASM_CALL on the same 3000 random worlds (w = the world) and compares the
 * results word by word; worlds for which SKIP (an expression of w) is true are not run. */
#define CB_DIFF_SKIP(NAME, SKIP, C_CALL, ASM_CALL)                \
    do {                                                          \
        unsigned int seed_;                                       \
        int bad_ = 0;                                             \
        g_cb_hits = 0;                                            \
        g_cb_skipped = 0;                                         \
        for (seed_ = 1; seed_ <= 3000 && bad_ < 3; seed_++) {     \
            tCb_world* w = &g_cbw;                                \
            BuildCbWorld(seed_);                                  \
            if (SKIP) {                                           \
                g_cb_skipped++;                                   \
                continue;                                         \
            }                                                     \
            g_cbw_snapshot = g_cbw;                               \
            CbLoadGlobals();                                      \
            C_CALL;                                               \
            CbSaveGlobals();                                      \
            g_cbw_c = g_cbw;                                      \
            g_cbw = g_cbw_snapshot;                               \
            w = &g_cbw;                                           \
            CbLoadGlobals();                                      \
            ASM_CALL;                                             \
            CbSaveGlobals();                                      \
            if (memcmp(&g_cbw, &g_cbw_snapshot, sizeof(g_cbw)) != 0) { \
                g_cb_hits++;                                      \
            }                                                     \
            if (!CompareCbWorlds(NAME, seed_)) {                  \
                bad_++;                                           \
            }                                                     \
        }                                                         \
        if (getenv("C2_TRACE") != NULL) {                         \
            printf("  %-14s %d/3000 worlds changed, %d skipped\n", NAME, g_cb_hits, g_cb_skipped); \
        }                                                         \
    } while (0)

/* The contact builders: C port and original asm agree on 3000 random worlds each. */
static void test_asm_contact_builders(void) {
    CB_DIFF("FUN_00422fe0",
        w->ret = FUN_00422fe0(w->contacts, w->v[4].v, w->t[0] * 0.01f * (float)(seed_ % 7) / 7.f, w->v[5].v, 0, (int)(seed_ % 5), &w->obj, 1 + (int)(seed_ % 5), &w->faces[0], (seed_ & 4) ? w->v[3].v : NULL),
        w->ret = CALL_ASM_FUN_00422fe0(w->contacts, w->v[4].v, w->t[0] * 0.01f * (float)(seed_ % 7) / 7.f, w->v[5].v, 0, (int)(seed_ % 5), &w->obj, 1 + (int)(seed_ % 5), &w->faces[0], (seed_ & 4) ? w->v[3].v : NULL));
    CB_DIFF("FUN_004226d0",
        w->ret = (int)(intptr_t)FUN_004226d0(&w->v[0], &w->v[11], &w->out[0], &w->t[0], &w->out[1], w->faces, 1 + (int)(seed_ % 8)),
        w->ret = CALL_ASM_FUN_004226d0(&w->v[0], &w->v[11], &w->out[0], &w->t[0], &w->out[1], w->faces, 1 + (int)(seed_ % 8)));
    CB_DIFF("FUN_004227a0",
        w->ret = (int)(intptr_t)FUN_004227a0(&w->v[0], &w->v[11], &w->out[0], &w->t[0], &w->out[1], w->face_ptrs, 1 + (int)(seed_ % 8)),
        w->ret = CALL_ASM_FUN_004227a0(&w->v[0], &w->v[11], &w->out[0], &w->t[0], &w->out[1], w->face_ptrs, 1 + (int)(seed_ % 8)));
    CB_DIFF("FillInBounds",
        FillInBounds(&w->bounds),
        CALL_ASM_FillInBounds(&w->bounds));
    CB_DIFF("FUN_00425630",
        w->ret = FUN_00425630(&w->e[0], &w->e[1], &w->e[2], &w->e[3], &w->e[4], &w->e[5], &w->e[6], &w->e[7], &w->contacts[0], 0, &w->obj, (seed_ & 1) ? &w->obj2 : NULL),
        w->ret = CALL_ASM_FUN_00425630(&w->e[0], &w->e[1], &w->e[2], &w->e[3], &w->e[4], &w->e[5], &w->e[6], &w->e[7], &w->contacts[0], 0, &w->obj, (seed_ & 1) ? &w->obj2 : NULL));
    CB_DIFF_SKIP("FUN_00424990", CbNearTangentEdges(w),
        w->ret = FUN_00424990(w->v[6].v, w->v[7].v, w->v[8].v, w->v[9].v, w->v[10].v, w->out[3].v, &w->contacts[0], 0, &w->obj, (seed_ & 1) ? &w->obj2 : NULL),
        w->ret = CALL_ASM_FUN_00424990(w->v[6].v, w->v[7].v, w->v[8].v, w->v[9].v, w->v[10].v, w->out[3].v, &w->contacts[0], 0, &w->obj, (seed_ & 1) ? &w->obj2 : NULL));
    CB_DIFF("FUN_00423320",
        w->ret = FUN_00423320(&w->obj, &w->shape, &w->part_mat),
        w->ret = CALL_ASM_FUN_00423320(&w->obj, &w->shape, &w->part_mat));
    CB_DIFF("FUN_00423ce0",
        w->ret = FUN_00423ce0(&w->v[0], &w->v[1], &w->obj, w->sphere, w->contacts, (int)(seed_ % 5), &w->v[2], &w->v[3], &w->faces[1]),
        w->ret = CALL_ASM_FUN_00423ce0(&w->v[0], &w->v[1], &w->obj, w->sphere, w->contacts, (int)(seed_ % 5), &w->v[2], &w->v[3], &w->faces[1]));
    CB_DIFF("FUN_00423ed0",
        w->ret = FUN_00423ed0(&w->obj, &w->shape, w->contacts, (int)(seed_ % 4), 3 + (int)(seed_ % 3), &w->shape_data, NULL),
        w->ret = CALL_ASM_FUN_00423ed0(&w->obj, &w->shape, w->contacts, (int)(seed_ % 4), 3 + (int)(seed_ % 3), &w->shape_data, NULL));
    CB_DIFF("FUN_004236a0",
        w->ret = FUN_004236a0(&w->obj, &w->shape, w->contacts, (int)(seed_ % 4), 4, &w->shape_data, NULL, &w->has_collision),
        w->ret = CALL_ASM_FUN_004236a0(&w->obj, &w->shape, w->contacts, (int)(seed_ % 4), 4, &w->shape_data, NULL, &w->has_collision));
    CB_DIFF("FUN_0041e3f0",
        FUN_0041e3f0(&w->v[0], &w->v[11], &w->out[0], &w->t[0], w->ray_context),
        CALL_ASM_FUN_0041e3f0(&w->v[0], &w->v[11], &w->out[0], &w->t[0], w->ray_context));
}
#endif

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
    { "object_edges_into_box", test_object_edges_into_box },
    { "track_edge_vs_moving_box", test_track_edge_vs_moving_box },
    { "collect_placement_faces_forwards", test_collect_placement_faces_forwards },
    { "placement_sphere_normal_in_body_frame", test_placement_sphere_normal_in_body_frame },
    { "placement_sphere_then_point", test_placement_sphere_then_point },
    { "placement_sensible_sweeps_from_centre", test_placement_sensible_sweeps_from_centre },
    { "edge_contact_normal_in_physics_frame", test_edge_contact_normal_in_physics_frame },
    { "edge_contact_keeps_forward_face", test_edge_contact_keeps_forward_face },
#if defined(_M_IX86)
    { "asm_collision_leaves", test_asm_collision_leaves },
    { "asm_hull", test_asm_hull },
    { "asm_contact_builders", test_asm_contact_builders },
#endif
};

int main(int argc, char** argv) {
    size_t i;
    int ran = 0;
    int total_failed = 0;

    /* unbuffered: a crash in a C-vs-asm bench must not swallow the lines before it */
    setvbuf(stdout, NULL, _IONBF, 0);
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
