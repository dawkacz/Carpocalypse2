/* Tests of the pedestrian engine (pedestrn.c): portable behavioural tests that run on any target, and, on 32-bit
 * x86 MSVC builds only (_M_IX86), differential benches that run each ported "naked" routine's C body against the
 * original asm (asm_pedestrn.c) on thousands of randomised worlds.
 *
 * Both halves share one synthetic world (tPedWorld): a character instance with its personality, form, bones,
 * actors, models and collision objects, all inside one static struct so that the asm and C runs can be reset and
 * compared byte-for-byte.  Nothing here needs game data, a window or a renderer. */
#include "pedestrn.h"

#include "globvars.h"
#include "globvrpb.h"
#include "loading.h"
#include "physics.h"
#include "piping.h"

#include "test_harness.h"

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern float gPed_cos_table[256];
extern float gPed_sin_table[256];

/* ---- the synthetic world ---- */

#define PW_BONES 4
#define PW_POSES 4
#define PW_VERTICES 6

/* Everything a pedestrian routine under test can reach.  One instance (g_pw) is reset by BuildPedWorld() and the
 * whole struct is snapshot/compared, so any stray write by either implementation is caught. */
typedef struct {
    br_matrix34 m[3];
    br_vector3 v[6];
    float f[4];
    int ret;
    float fret;
    tPed_character_instance character;
    tPed_personality personality;
    tPed_personality_bone bones[PW_BONES];
    tPed_form form;
    tPed_form_bone form_bones[PW_BONES];
    tPed_form_move form_moves[8];
    tPed_form_actor_set actor_sets[2];
    br_actor* actor_ptrs[2][PW_BONES];
    br_actor actors[2][PW_BONES];
    br_model models[PW_BONES][PW_POSES][2];
    br_vertex vertices[PW_VERTICES];
    tPed_form_boned_phys boned[3];
    tPed_form_simple_phys simple[3];
    tPhysics_object* collision_ptrs[3][PW_BONES];
    tPhysics_object phys[3][PW_BONES];
    br_actor phys_actors[3][PW_BONES];
    br_vertex model_vertices[PW_BONES][PW_POSES][2][PW_VERTICES];
    tPed_remap_bone remaps[PW_BONES];
    tPed_move moves[8];
    tPed_move_frame frames[8][3];
    tPed_move_frame_axis axes[8][3][PW_BONES];
    tPed_personality_move personality_moves[8];
    tPed_morph morph;
    br_matrix34 bone_matrices[PW_BONES];
    br_model model_a;
    br_model model_b;
    br_vertex vertices_a[PW_VERTICES];
    br_vertex vertices_b[PW_VERTICES];
} tPedWorld;

static tPedWorld g_pw;
static tPedWorld g_pw_unchanged;

static unsigned int g_rng;

/* Deterministic LCG (portable: no libc rand() differences between the asm and C runs). */
static unsigned int Rnd(void) {
    g_rng = g_rng * 1664525u + 1013904223u;
    return g_rng >> 8;
}

/* Uniform float in [pLo, pHi). */
static float RndF(float pLo, float pHi) {
    return pLo + (pHi - pLo) * (float)(Rnd() & 0xffff) / 65536.f;
}

static void RndVec(br_vector3* pV, float pRange) {
    pV->v[0] = RndF(-pRange, pRange);
    pV->v[1] = RndF(-pRange, pRange);
    pV->v[2] = RndF(-pRange, pRange);
}

/* Fills pM with a random rotation (from the pedestrian angle tables, so it is exactly orthonormal to float
 * precision) and a random translation.  Well-conditioned matrices keep inverse/product comparisons meaningful. */
static void RndPose(br_matrix34* pM) {
    MakeRotationMatrix(pM, (tU8)Rnd(), Rnd() & 0xff, Rnd() & 0xff);
    pM->m[3][0] = RndF(-5.f, 5.f);
    pM->m[3][1] = RndF(-5.f, 5.f);
    pM->m[3][2] = RndF(-5.f, 5.f);
}

/* Fills the sin/cos tables the way InitPedestrianHandling() does, so MakeRotationMatrix() works without it. */
static void FillPedTrigTables(void) {
    int i;

    for (i = 0; i < 256; i++) {
        double a = (i << 8) * (2 * 3.14159265358979323846) / 65536.0;

        gPed_sin_table[i] = (float)sin(a);
        gPed_cos_table[i] = (float)cos(a);
    }
}

/* Builds a fully linked, randomised world from pSeed.  Every pointer links into g_pw itself, so a memcpy of g_pw
 * restores a bit-identical world. */
static void BuildPedWorld(unsigned int pSeed) {
    tPedWorld* w = &g_pw;
    int i;
    int j;
    int k;

    g_rng = pSeed * 2654435761u + 12345u;
    memset(w, 0, sizeof(*w));
    FillPedTrigTables();

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 3; k++) {
                w->m[i].m[j][k] = RndF(-1.f, 1.f);
            }
        }
    }
    RndPose(&w->character.field_0x2c);
    RndPose(&w->character.field_0x5c);
    RndPose(&w->character.field_0x8c);
    for (i = 0; i < PW_BONES; i++) {
        RndPose(&w->bone_matrices[i]);
    }
    for (i = 0; i < 6; i++) {
        RndVec(&w->v[i], (pSeed % 3 == 0) ? 1.f : 20.f);
    }
    for (i = 0; i < 4; i++) {
        w->f[i] = RndF(-2.f, 2.f);
    }

    for (i = 0; i < PW_VERTICES; i++) {
        RndVec(&w->vertices[i].p, 5.f);
        RndVec(&w->vertices_a[i].p, 5.f);
        RndVec(&w->vertices_b[i].p, 5.f);
    }
    /* BrModelUpdate() returns early for preprepared models, so the scaling routines can be tested without the
     * renderer's model machinery. */
    w->model_a.flags = BR_MODF_PREPREPARED;
    w->model_b.flags = BR_MODF_PREPREPARED;
    w->model_a.vertices = w->vertices_a;
    w->model_a.nvertices = 1 + (int)(Rnd() % PW_VERTICES);
    w->model_b.vertices = w->vertices_b;
    w->model_b.nvertices = (int)(Rnd() % (PW_VERTICES + 1));

    for (i = 0; i < 8; i++) {
        w->form_moves[i].id = (int)(Rnd() % 400) - 50;
    }
    for (i = 0; i < PW_BONES; i++) {
        w->form_bones[i].indices[0] = (tS8)((int)(Rnd() % (PW_BONES + 1)) - 1);
        for (j = 0; j < 2; j++) {
            w->actor_ptrs[j][i] = &w->actors[j][i];
        }
        for (j = 0; j < PW_POSES; j++) {
            for (k = 0; k < 2; k++) {
                int n;

                for (n = 0; n < PW_VERTICES; n++) {
                    RndVec(&w->model_vertices[i][j][k][n].p, 3.f);
                }
                w->models[i][j][k].vertices = w->model_vertices[i][j][k];
                w->models[i][j][k].nvertices = (int)(Rnd() % (PW_VERTICES + 1));
                w->models[i][j][k].flags = BR_MODF_PREPREPARED;
                w->bones[i].models[j].models[k] = ((Rnd() % 5) == 0) ? NULL : &w->models[i][j][k];
            }
        }
        RndPose(&w->actors[0][i].t.t.mat);
        RndPose(&w->actors[1][i].t.t.mat);
        w->actors[0][i].model = &w->models[i][Rnd() % PW_POSES][Rnd() % 2];
        w->actors[1][i].model = &w->models[i][Rnd() % PW_POSES][Rnd() % 2];
    }
    for (i = 0; i < 2; i++) {
        w->actor_sets[i].actors = w->actor_ptrs[i];
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < PW_BONES; j++) {
            w->collision_ptrs[i][j] = &w->phys[i][j];
            w->phys[i][j].actor = &w->phys_actors[i][j];
            w->phys[i][j].shape = (void*)((Rnd() % 3) ? &w->vertices[j] : NULL);
            w->phys[i][j].flags = Rnd();
            for (k = 0; k < 9; k++) {
                ((float*)&w->phys_actors[i][j].t.t.mat)[k] = RndF(-1.f, 1.f);
                ((float*)&w->phys[i][j].transform_matrix)[k] = RndF(-1.f, 1.f);
            }
        }
        /* The game always has a shaped root bone; GetRootObject() would return NULL (and crash its callers) otherwise. */
        w->phys[i][Rnd() % PW_BONES].shape = (void*)&w->vertices[0];
        w->boned[i].collision_infos = w->collision_ptrs[i];
        w->simple[i].collision_info = &w->phys[i][Rnd() % PW_BONES];
    }

    for (i = 0; i < PW_BONES; i++) {
        int perm[3] = { 0, 1, 2 };

        /* Every bone has a remap whose powerup axes are a signed permutation of x/y/z (the routines leave
         * their scale vector uninitialised otherwise, as the original does). */
        for (j = 2; j > 0; j--) {
            int swap = (int)(Rnd() % (j + 1));
            int t = perm[j];

            perm[j] = perm[swap];
            perm[swap] = t;
        }
        for (j = 0; j < 3; j++) {
            w->remaps[i].powerup_axis[j] = (tPed_remap_axis)(perm[j] + ((Rnd() & 1) ? 3 : 0));
        }
        w->form_bones[i].remapped_bone = &w->remaps[i];
        RndVec(&w->bones[i].field_0x20, 2.f);
        RndVec(&w->bones[i].field_0x2c, 2.f);
    }
    for (i = 0; i < 8; i++) {
        w->form_moves[i].move = &w->moves[i];
        w->moves[i].frames = w->frames[i];
        w->personality_moves[i].grounding_offset = RndF(-1.f, 1.f);
        w->personality_moves[i].scale_factor = RndF(0.5f, 2.f);
        for (j = 0; j < 3; j++) {
            w->frames[i][j].axis = w->axes[i][j];
            RndPose(&w->frames[i][j].mat);
            for (k = 0; k < PW_BONES; k++) {
                w->axes[i][j][k].euler1 = (tU8)Rnd();
                w->axes[i][j][k].euler2 = (tU8)Rnd();
                w->axes[i][j][k].euler3 = (tU8)Rnd();
            }
        }
    }
    w->morph.field_0x0 = RndF(0.f, 1.f);
    w->morph.field_0x4 = RndF(0.f, 0.02f);
    RndVec(&w->morph.field_0x8, 1.f);
    RndVec(&w->morph.field_0x14, 1.f);
    w->morph.field_0x2c = (tU8)(Rnd() & 1);
    for (i = 0; i < 16 * 6; i++) {
        ((tS8*)w->morph.field_0x2d)[i] = (tS8)Rnd();
    }

    w->form.count_bones = PW_BONES;
    w->form.count_moves = 8;
    w->form.actor_sets = w->actor_sets;
    w->form.bones = w->form_bones;
    w->form.moves = w->form_moves;
    w->form.boned_physicing = w->boned;
    w->form.simple_physicing = w->simple;
    w->personality.form = &w->form;
    w->personality.bones = w->bones;
    w->personality.moves = w->personality_moves;
    w->personality.M = RndF(1.f, 100.f);
    w->personality.radius = RndF(0.1f, 2.f);
    RndVec(&w->personality.bb.min, 1.f);
    RndVec(&w->personality.bb.max, 1.f);

    w->character.personality = &w->personality;
    w->character.field_0x4 = (tS8)(Rnd() % 2);
    w->character.field_0x5 = (tS8)(Rnd() % 3);
    w->character.field_0x7 = (tS8)(Rnd() % 8);
    w->character.field_0xa = (tS8)(Rnd() % 2);
    w->character.field_0x14 = (Rnd() & 1) ? 1 : 0;
    w->character.field_0x1c = (undefined2)(Rnd() % 3);
    w->character.field_0xc = (Rnd() % 3 == 0) ? (undefined4)(Rnd() & 0xf) : 0;
    w->character.field_0xe8 = (Rnd() % 3 == 0) ? w->bone_matrices : NULL;
}

/* ---- portable behavioural tests ---- */

/* Invariant: the move id of the character's current move is returned plus one (0 is reserved for "no move"). */
static void test_get_character_move_id_plus_one(void) {
    unsigned int seed;

    for (seed = 1; seed <= 50; seed++) {
        BuildPedWorld(seed);
        g_pw.ret = GetCharacterMoveIdPlusOne(&g_pw.character);
        ExpectInt("id + 1", g_pw.ret, g_pw.form_moves[g_pw.character.field_0x7].id + 1);
    }
}

/* Invariant: DropPointOntoPlane projects a point onto the plane through the origin whose unit normal is pPlane:
 * the result has no component along the normal and keeps the in-plane component of the point. */
static void test_drop_point_onto_plane(void) {
    static const br_vector3 point = { { 3.f, 4.f, 5.f } };
    static const br_vector3 normal = { { 0.f, 1.f, 0.f } };
    br_vector3 dest;
    unsigned int seed;

    DropPointOntoPlane(&point, &normal, &dest);
    ExpectNear("x kept", dest.v[0], 3.f, 1e-6);
    ExpectNear("y removed", dest.v[1], 0.f, 1e-6);
    ExpectNear("z kept", dest.v[2], 5.f, 1e-6);

    for (seed = 1; seed <= 200; seed++) {
        br_vector3 n;
        float len;

        BuildPedWorld(seed);
        n = g_pw.v[1];
        len = sqrtf(n.v[0] * n.v[0] + n.v[1] * n.v[1] + n.v[2] * n.v[2]);
        n.v[0] /= len;
        n.v[1] /= len;
        n.v[2] /= len;
        DropPointOntoPlane(&g_pw.v[0], &n, &dest);
        ExpectNear("dropped point lies in plane", dest.v[0] * n.v[0] + dest.v[1] * n.v[1] + dest.v[2] * n.v[2], 0., 1e-3);
    }
}

/* Invariant: OrientationChanged is 1 as soon as one axis pair of the two matrices has a dot product below the
 * cosine threshold, and 0 when all three axes agree at least that well. */
static void test_orientation_changed(void) {
    br_matrix34 a;
    br_matrix34 b;

    memset(&a, 0, sizeof(a));
    a.m[0][0] = 1.f;
    a.m[1][1] = 1.f;
    a.m[2][2] = 1.f;
    b = a;
    ExpectInt("identical", OrientationChanged(&a, &b, 0.99f), 0);
    b.m[1][1] = 0.5f;
    ExpectInt("one axis off", OrientationChanged(&a, &b, 0.99f), 1);
    ExpectInt("off but within a loose threshold", OrientationChanged(&a, &b, 0.4f), 0);
    b = a;
    b.m[2][2] = -1.f;
    ExpectInt("axis flipped", OrientationChanged(&a, &b, 0.f), 1);
}

/* Invariant: SetCharacterBoneModel installs bones[bone].models[model].models[set] on the actor of the current actor
 * set, rejects out-of-range bones/models and characters without actors, and refuses NULL models without touching
 * the actor; a negative model index re-selects the same pose in a different model set. */
static void test_set_character_bone_model(void) {
    tPedWorld* w = &g_pw;
    br_model* before;

    BuildPedWorld(7);
    w->character.field_0x4 = 1;
    w->bones[2].models[3].models[1] = &w->models[2][3][1];
    ExpectInt("valid swap", SetCharacterBoneModel(&w->character, 2, 3, 1), 1);
    ExpectPtr("actor model", w->actors[1][2].model, &w->models[2][3][1]);
    ExpectInt("model set remembered", w->character.field_0xa, 1);

    w->bones[1].models[2].models[0] = NULL;
    before = w->actors[1][1].model;
    ExpectInt("NULL model refused", SetCharacterBoneModel(&w->character, 1, 2, 0), 0);
    ExpectPtr("actor untouched on NULL model", w->actors[1][1].model, before);

    before = w->actors[1][0].model;
    ExpectInt("bone out of range", SetCharacterBoneModel(&w->character, PW_BONES, 0, 0), 0);
    ExpectInt("negative bone", SetCharacterBoneModel(&w->character, -1, 0, 0), 0);
    ExpectInt("model out of range", SetCharacterBoneModel(&w->character, 0, PW_POSES, 0), 0);
    w->character.field_0x4 = -1;
    ExpectInt("character without actors", SetCharacterBoneModel(&w->character, 0, 0, 0), 0);
    ExpectPtr("actor untouched on rejection", w->actors[1][0].model, before);
}

/* Invariant: MakeRotationMatrix builds an orthonormal rotation with a zero translation row from three byte
 * angles (256 steps per turn); angle 0 is the identity. */
static void test_make_rotation_matrix(void) {
    br_matrix34 m;
    unsigned int seed;
    int i;
    int j;

    FillPedTrigTables();
    memset(&m, 0x55, sizeof(m));
    MakeRotationMatrix(&m, 0, 0, 0);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            ExpectNear("identity", m.m[i][j], (i == j) ? 1. : 0., 1e-6);
        }
    }
    for (seed = 1; seed <= 200; seed++) {
        tU8 ax;
        tU32 ay;
        tU32 az;
        float dot01;
        float len0;

        g_rng = seed;
        ax = (tU8)Rnd();
        ay = Rnd() & 0xff;
        az = Rnd() & 0xff;
        MakeRotationMatrix(&m, ax, ay, az);
        dot01 = m.m[0][0] * m.m[1][0] + m.m[0][1] * m.m[1][1] + m.m[0][2] * m.m[1][2];
        len0 = m.m[0][0] * m.m[0][0] + m.m[0][1] * m.m[0][1] + m.m[0][2] * m.m[0][2];
        ExpectNear("rows orthogonal", dot01, 0., 1e-4);
        ExpectNear("row unit length", len0, 1., 1e-4);
        ExpectNear("translation", m.m[3][0] + m.m[3][1] + m.m[3][2], 0., 0.);
    }
}

/* Invariant: OrthogonalVector and DRVector3SafeCross return the cross product when it is non-degenerate and
 * otherwise a non-zero vector perpendicular to the first argument (they never return a zero vector). */
static void test_orthogonal_vectors(void) {
    br_vector3 a = { { 1.f, 2.f, 3.f } };
    br_vector3 b = { { 4.f, 5.f, 6.f } };
    br_vector3 parallel = { { 2.f, 4.f, 6.f } };
    br_vector3 d;

    OrthogonalVector(&d, &a, &b);
    ExpectNear("OrthogonalVector cross x", d.v[0], -3., 1e-5);
    ExpectNear("OrthogonalVector cross y", d.v[1], 6., 1e-5);
    ExpectNear("OrthogonalVector cross z", d.v[2], -3., 1e-5);
    OrthogonalVector(&d, &a, &parallel);
    ExpectTrue("OrthogonalVector fallback non-zero", fabsf(d.v[0]) + fabsf(d.v[1]) + fabsf(d.v[2]) > 0.1f);
    ExpectNear("OrthogonalVector fallback perpendicular", d.v[0] * a.v[0] + d.v[1] * a.v[1] + d.v[2] * a.v[2], 0., 1e-5);

    DRVector3SafeCross(&d, &a, &b);
    ExpectNear("DRVector3SafeCross cross x", d.v[0], -3., 1e-5);
    DRVector3SafeCross(&d, &a, &parallel);
    ExpectTrue("DRVector3SafeCross fallback non-zero", fabsf(d.v[0]) + fabsf(d.v[1]) + fabsf(d.v[2]) > 0.1f);
    ExpectNear("DRVector3SafeCross fallback perpendicular", d.v[0] * a.v[0] + d.v[1] * a.v[1] + d.v[2] * a.v[2], 0., 1e-5);
}

/* Invariant: AssertRootObjectsMatrix copies the 3x3 rotation of the root collision object's actor into its
 * physics transform and marks the object dirty (flag 0x100), using the simple-physics object when bit 0 of
 * field_0x14 is set and the first shaped bone of the boned set otherwise; the translation row is left alone. */
static void test_assert_root_objects_matrix(void) {
    tPedWorld* w = &g_pw;
    tPhysics_object* obj;
    unsigned int seed;
    int i;

    for (seed = 1; seed <= 50; seed++) {
        float trans[3];

        BuildPedWorld(seed);
        w->phys[w->character.field_0x5][0].shape = (void*)&w->vertices[0];
        if (w->character.field_0x14 & 1) {
            obj = w->simple[w->character.field_0x5].collision_info;
        } else {
            obj = &w->phys[w->character.field_0x5][0];
        }
        memcpy(trans, ((float*)&obj->transform_matrix) + 9, sizeof(trans));
        AssertRootObjectsMatrix(&w->character);
        for (i = 0; i < 9; i++) {
            ExpectNear("rotation copied", ((float*)&obj->transform_matrix)[i], ((float*)&obj->actor->t.t.mat)[i], 0.);
        }
        ExpectTrue("dirty flag", (obj->flags & 0x100) != 0);
        ExpectNear("translation kept", ((float*)&obj->transform_matrix)[9], trans[0], 0.);
    }
}

/* Invariant: ScaleModel multiplies every vertex of the model by one factor, ScaleModelXYZ by one factor per axis. */
static void test_scale_model(void) {
    tPedWorld* w = &g_pw;
    br_vertex before[PW_VERTICES];
    int i;

    BuildPedWorld(3);
    w->model_a.nvertices = PW_VERTICES;
    memcpy(before, w->vertices_a, sizeof(before));
    ScaleModel(&w->model_a, 0, 2.5f);
    for (i = 0; i < PW_VERTICES; i++) {
        ExpectNear("ScaleModel x", w->vertices_a[i].p.v[0], before[i].p.v[0] * 2.5, 1e-4);
        ExpectNear("ScaleModel y", w->vertices_a[i].p.v[1], before[i].p.v[1] * 2.5, 1e-4);
        ExpectNear("ScaleModel z", w->vertices_a[i].p.v[2], before[i].p.v[2] * 2.5, 1e-4);
    }

    memcpy(before, w->vertices_b, sizeof(before));
    w->model_b.nvertices = 3;
    ScaleModelXYZ(&w->model_b, 0, 2.f, -1.f, 0.5f);
    for (i = 0; i < 3; i++) {
        ExpectNear("ScaleModelXYZ x", w->vertices_b[i].p.v[0], before[i].p.v[0] * 2., 1e-4);
        ExpectNear("ScaleModelXYZ y", w->vertices_b[i].p.v[1], -before[i].p.v[1], 1e-4);
        ExpectNear("ScaleModelXYZ z", w->vertices_b[i].p.v[2], before[i].p.v[2] * 0.5, 1e-4);
    }
    ExpectNear("ScaleModelXYZ vertex beyond nvertices untouched", w->vertices_b[3].p.v[0], before[3].p.v[0], 0.);
}

/* Invariant: with identity powerup remaps ScalePedPersonality multiplies every vertex of the bone's models, the
 * bone offset (field_0x20) and, for a child bone, the attachment offset (field_0x2c) by the per-axis factors;
 * pMode != 0 additionally scales the personality's bounds, mass, radius and move grounding offsets. */
static void test_scale_ped_personality(void) {
    tPedWorld* w = &g_pw;
    br_vertex before[PW_VERTICES];
    br_vector3 offset_before;
    br_vector3 child_attach_before;
    float scale[3] = { 2.f, 3.f, 4.f };
    float mass_before;
    float radius_before;
    float grounding_before;
    int i;

    BuildPedWorld(9);
    for (i = 0; i < PW_BONES; i++) {
        w->remaps[i].powerup_axis[0] = ePed_remap_axis_positive_x;
        w->remaps[i].powerup_axis[1] = ePed_remap_axis_positive_y;
        w->remaps[i].powerup_axis[2] = ePed_remap_axis_positive_z;
        w->form_bones[i].indices[0] = (tS8)(i - 1);
    }
    w->models[2][1][0].nvertices = PW_VERTICES;
    w->bones[2].models[1].models[0] = &w->models[2][1][0];
    memcpy(before, w->model_vertices[2][1][0], sizeof(before));
    offset_before = w->bones[2].field_0x20;
    child_attach_before = w->bones[3].field_0x2c;
    mass_before = w->personality.M;
    radius_before = w->personality.radius;
    grounding_before = w->personality_moves[1].grounding_offset;

    ScalePedPersonality(&w->personality, 2, scale, 0);
    for (i = 0; i < PW_VERTICES; i++) {
        ExpectNear("vertex x", w->model_vertices[2][1][0][i].p.v[0], before[i].p.v[0] * 2., 1e-4);
        ExpectNear("vertex y", w->model_vertices[2][1][0][i].p.v[1], before[i].p.v[1] * 3., 1e-4);
        ExpectNear("vertex z", w->model_vertices[2][1][0][i].p.v[2], before[i].p.v[2] * 4., 1e-4);
    }
    ExpectNear("bone offset x", w->bones[2].field_0x20.v[0], offset_before.v[0] * 2., 1e-4);
    ExpectNear("bone offset z", w->bones[2].field_0x20.v[2], offset_before.v[2] * 4., 1e-4);
    ExpectNear("mass untouched without pMode", w->personality.M, mass_before, 0.);

    ExpectNear("attachment of child bone 3 scaled", w->bones[3].field_0x2c.v[1], child_attach_before.v[1] * 3., 1e-4);

    ScalePedPersonality(&w->personality, 2, scale, 1);
    ExpectNear("mass", w->personality.M, mass_before * 24.f, 1e-3);
    ExpectNear("radius", w->personality.radius, radius_before * (2.f + 3.f + 4.f) / 3.f, 1e-4);
    ExpectNear("grounding offset", w->personality_moves[1].grounding_offset, grounding_before * 2., 1e-4);

    /* Regression: the original ends a bone's model set at the first missing pose (it does not skip it), so a pose
     * after a NULL one is left unscaled.  The C port used to scale it. */
    w->models[0][2][0].nvertices = 1;
    w->bones[0].models[1].models[0] = NULL;
    w->bones[0].models[2].models[0] = &w->models[0][2][0];
    before[0] = w->model_vertices[0][2][0][0];
    ScalePedPersonality(&w->personality, 0, scale, 0);
    ExpectNear("pose after a NULL pose untouched", w->model_vertices[0][2][0][0].p.v[0], before[0].p.v[0], 0.);
}

/* Invariant: SetBoner places a bone: its rotation is the byte-angle rotation post-multiplied by the character's
 * root orientation (pArg4), and its translation is the parent's translation plus the parent-rotated attachment
 * offset (pParg9) minus the bone-rotated pivot offset (pArg8). */
static void test_set_boner(void) {
    tPedWorld* w = &g_pw;
    br_matrix34 parent;
    br_matrix34 identity;
    br_matrix34 bone;
    br_vector3 pivot = { { 0.5f, 0.25f, 0.125f } };
    br_vector3 attach = { { 4.f, 5.f, 6.f } };
    int i;

    BuildPedWorld(5);
    memset(&identity, 0, sizeof(identity));
    identity.m[0][0] = identity.m[1][1] = identity.m[2][2] = 1.f;
    parent = identity;
    parent.m[3][0] = 1.f;
    parent.m[3][1] = 2.f;
    parent.m[3][2] = 3.f;

    memset(&bone, 0x55, sizeof(bone));
    SetBoner(&w->character, &bone, &parent, NULL, 0, 0, 0, &pivot, &attach);
    for (i = 0; i < 3; i++) {
        ExpectNear("identity rotation", bone.m[i][i], 1., 1e-6);
    }
    ExpectNear("translation x", bone.m[3][0], 1. + 4. - 0.5, 1e-5);
    ExpectNear("translation y", bone.m[3][1], 2. + 5. - 0.25, 1e-5);
    ExpectNear("translation z", bone.m[3][2], 3. + 6. - 0.125, 1e-5);

    memset(&bone, 0x55, sizeof(bone));
    SetBoner(&w->character, &bone, &parent, &identity, 0, 0, 0, &pivot, &attach);
    ExpectNear("same translation with an identity root orientation: x", bone.m[3][0], 1. + 4. - 0.5, 1e-5);
    ExpectNear("same translation with an identity root orientation: z", bone.m[3][2], 3. + 6. - 0.125, 1e-5);

    {
        br_matrix34 expected;

        memset(&bone, 0, sizeof(bone));
        MakeRotationMatrix(&expected, 10, 20, 30);
        BrMatrix34Post(&expected, &w->character.field_0x8c);
        SetBoner(&w->character, &bone, &parent, &w->character.field_0x8c, 10, 20, 30, &pivot, &attach);
        for (i = 0; i < 9; i++) {
            ExpectNear("rotation = angles * root orientation", ((float*)&bone)[i], ((float*)&expected)[i], 1e-5);
        }
    }
}

/* Invariant: SetCharacterBonePositions does nothing for a character without a move (field_0x7 < 0) or one whose
 * physics owns a missing matrix array; otherwise it clears the "bone positions dirty" bit (0x1 of field_0x9),
 * keeps the root bone in place when pArg3 is 0, and orients the root bone as move-frame * character orientation. */
static void test_set_character_bone_positions(void) {
    tPedWorld* w = &g_pw;
    br_matrix34 expected;
    br_matrix34* root;
    float root_pos[3];
    int i;

    BuildPedWorld(21);
    for (i = 0; i < PW_BONES; i++) {
        w->form_bones[i].indices[0] = (tS8)(i == 0 ? -1 : 0);
    }
    w->character.field_0x4 = 0;
    w->character.field_0x7 = 3;
    w->character.field_0x1c = 1;
    w->character.field_0x14 = 0;
    w->character.field_0xc = 0;
    w->character.field_0xe8 = NULL;
    w->character.field_0xbc = NULL;
    w->character.field_0x9 = 0xff;
    root = &w->actors[0][0].t.t.mat;
    memcpy(root_pos, root->m[3], sizeof(root_pos));

    SetCharacterBonePositions(&w->character, 0, 0);
    ExpectInt("dirty bit cleared", w->character.field_0x9, 0xfe);
    BrMatrix34Mul(&expected, &w->frames[3][1].mat, &w->character.field_0x8c);
    for (i = 0; i < 9; i++) {
        ExpectNear("root rotation = frame * orientation", ((float*)root)[i], ((float*)&expected)[i], 1e-5);
    }
    for (i = 0; i < 3; i++) {
        ExpectNear("root stays in place", root->m[3][i], root_pos[i], 0.);
    }

    BuildPedWorld(21);
    g_pw_unchanged = g_pw;
    w->character.field_0x7 = -1;
    g_pw_unchanged = g_pw;
    SetCharacterBonePositions(&w->character, 0, 0);
    ExpectInt("no move: nothing touched", memcmp(&g_pw_unchanged, &g_pw, sizeof(g_pw)), 0);

    w->character.field_0x7 = 2;
    w->character.field_0x14 = 6;
    w->character.field_0xe8 = NULL;
    g_pw_unchanged = g_pw;
    SetCharacterBonePositions(&w->character, 0, 0);
    ExpectInt("flags 2|4 without a matrix array: nothing touched", memcmp(&g_pw_unchanged, &g_pw, sizeof(g_pw)), 0);
}

/* Invariant (regression for a decompilation slip in the "up" correction axis): after SetCharacterDirection the
 * orientation matrix field_0x8c is a proper rotation that carries the world Y axis (row vector convention) onto the
 * requested up vector, whatever the direction and the move's rest direction are. */
static void test_set_character_direction(void) {
    unsigned int seed;

    for (seed = 1; seed <= 200; seed++) {
        tPedWorld* w = &g_pw;
        br_vector3 up;
        float len;
        int row;
        int col;
        float dot_rows;

        BuildPedWorld(seed);
        w->character.field_0x7 = (tS8)(seed % 8);
        w->character.field_0x14 = 0;
        w->character.field_0xbc = NULL;
        RndVec(&w->moves[w->character.field_0x7].field_0x40, 1.f);
        len = sqrtf(w->v[1].v[0] * w->v[1].v[0] + w->v[1].v[1] * w->v[1].v[1] + w->v[1].v[2] * w->v[1].v[2]);
        for (col = 0; col < 3; col++) {
            up.v[col] = w->v[1].v[col] / len;
        }

        SetCharacterDirection(&w->character, &w->v[0], &w->v[1]);

        for (col = 0; col < 3; col++) {
            ExpectNear("Y axis maps to up", w->character.field_0x8c.m[1][col], up.v[col], 2e-3);
        }
        for (row = 0; row < 3; row++) {
            int other;

            for (other = row; other < 3; other++) {
                dot_rows = 0.f;
                for (col = 0; col < 3; col++) {
                    dot_rows += w->character.field_0x8c.m[row][col] * w->character.field_0x8c.m[other][col];
                }
                ExpectNear("rotation rows orthonormal", dot_rows, row == other ? 1.f : 0.f, 2e-3);
            }
        }
    }
}

/* Invariant: MorphCharacterBonePositions advances the morph by rate * elapsed time and returns 1 while it runs;
 * once the morph position reaches 1 it detaches the morph (field_0xbc = NULL), poses the bones normally and
 * returns 0. */
static void test_morph_character_bone_positions(void) {
    tPedWorld* w = &g_pw;
    float before;

    BuildPedWorld(33);
    w->character.field_0x7 = 1;
    w->character.field_0x4 = 0;
    w->character.field_0xbc = &w->morph;
    w->morph.field_0x0 = 0.25f;
    w->morph.field_0x4 = 0.001f;
    before = w->morph.field_0x0;
    ExpectInt("still morphing", MorphCharacterBonePositions(&w->character, 100), 1);
    ExpectNear("morph advanced", w->morph.field_0x0, before + 0.001f * 100.f, 1e-6);
    ExpectPtr("morph kept", w->character.field_0xbc, &w->morph);

    w->morph.field_0x0 = 0.95f;
    w->morph.field_0x4 = 0.001f;
    ExpectInt("morph finished", MorphCharacterBonePositions(&w->character, 100), 0);
    ExpectPtr("morph detached", w->character.field_0xbc, NULL);
    ExpectNear("rate cleared", w->morph.field_0x4, 0., 0.);
}

#if defined(_M_IX86)
/* ---- C vs original asm benches (32-bit x86 MSVC only) ----
 * Each routine's C body (what non-matching builds run) is run on a world, the world is reset, and the original asm
 * runs on the same world; the two resulting worlds must agree (floats within a small tolerance because the C and
 * the asm round intermediate float results differently). */

int CALL_ASM_GetCharacterMoveIdPlusOne(tPed_character_instance* pCharacter);
int CALL_ASM_DropPointOntoPlane(const br_vector3* pPoint, const br_vector3* pPlane, br_vector3* pDest);
int CALL_ASM_OrientationChanged(const br_matrix34* pA, const br_matrix34* pB, float pCos_angle);
int CALL_ASM_SetCharacterBoneModel(tPed_character_instance* pCharacter, int pBone, int pModel, int pSet);
int CALL_ASM_MakeRotationMatrix(br_matrix34* pMat, tU8 pAx, tU32 pAy, tU32 pAz);
int CALL_ASM_OrthogonalVector(br_vector3* pDest, const br_vector3* pA, const br_vector3* pB);
int CALL_ASM_DRVector3SafeCross(br_vector3* pDest, const br_vector3* pA, const br_vector3* pB);
int CALL_ASM_AssertRootObjectsMatrix(tPed_character_instance* pPed);
int CALL_ASM_ScaleModel(br_model* pModel, int pArg2, float pScale);
int CALL_ASM_ScaleModelXYZ(br_model* pModel, int pArg2, float pX, float pY, float pZ);
int CALL_ASM_ScalePedPersonality(tPed_personality* pPersonality, int pIndex, br_scalar* pScale, int pMode);
int CALL_ASM_SetBoner(tPed_character_instance* pPed, br_matrix34* pMat, br_matrix34* pParent_mat, br_matrix34* pArg4, tU8 pAx, tU8 pAy, tU8 pAz, br_vector3* pArg8, br_vector3* pArg9);
int CALL_ASM_SetCharacterBonePositions(tPed_character_instance* pPed, int pArg2, int pArg3);
int CALL_ASM_MorphCharacterBonePositions(tPed_character_instance* pPed, tU32 pTime);
int CALL_ASM_SetCharacterDirection(tPed_character_instance* pPed, const br_vector3* pDir, const br_vector3* pUp);
int CALL_ASM_SetCharacterDirectionAR(tPed_character_instance* pPed, br_vector3* pDir, br_vector3* pUp);

/* Words equal, or both plausible floats within 1e-4 relative / 1e-5 absolute.  Integers and pointers must match
 * exactly. */
static int LooksLikeFloatWord(unsigned int pW) {
    unsigned int e = (pW >> 23) & 0xff;

    return pW == 0 || pW == 0x80000000u || (e >= 0x60 && e < 0xa0);
}

static tPedWorld g_pw_snapshot;
static tPedWorld g_pw_c;
static double g_ped_rel_tol = 1e-4;
static double g_ped_abs_tol = 1e-5;

/* Compares g_pw_c (C result) with g_pw (asm result); prints the first differing word. */
static int ComparePedWorlds(const char* pName, unsigned int pSeed) {
    const unsigned int* a = (const unsigned int*)&g_pw_c;
    const unsigned int* b = (const unsigned int*)&g_pw;
    size_t i;

    for (i = 0; i < sizeof(tPedWorld) / 4; i++) {
        float fa;
        float fb;

        if (a[i] == b[i]) {
            continue;
        }
        memcpy(&fa, &a[i], 4);
        memcpy(&fb, &b[i], 4);
        if (LooksLikeFloatWord(a[i]) && LooksLikeFloatWord(b[i]) && fabs(fa - fb) <= g_ped_abs_tol + g_ped_rel_tol * fabs(fb)) {
            continue;
        }
        C2TestFail("%s seed %u: world word %u (+0x%x): C 0x%08x (%g), asm 0x%08x (%g); ret C %d asm %d", pName, pSeed, (unsigned)i, (unsigned)(i * 4), a[i], fa, b[i], fb, g_pw_c.ret, g_pw.ret);
        if (getenv("C2_TEST_VERBOSE") != NULL) {
            /* List every further differing word to help locate the field that diverges. */
            size_t j;
            for (j = i + 1; j < sizeof(tPedWorld) / 4; j++) {
                if (a[j] != b[j]) {
                    memcpy(&fa, &a[j], 4);
                    memcpy(&fb, &b[j], 4);
                    printf("    also +0x%x: C 0x%08x (%g), asm 0x%08x (%g)\n", (unsigned)(j * 4), a[j], fa, b[j], fb);
                }
            }
        }
        return 0;
    }
    return 1;
}

/* Runs one routine's C then asm form on the same world.  Each call argument is written against `w`. */
#define PED_DIFF(NAME, SETUP, C_CALL, ASM_CALL)                           \
    do {                                                                  \
        unsigned int seed_;                                               \
        int bad_ = 0;                                                     \
        if (getenv("C2_TEST_VERBOSE") != NULL) {                          \
            printf("bench %s\n", NAME);                                   \
        }                                                                 \
        for (seed_ = 1; seed_ <= 3000 && bad_ < 3; seed_++) {             \
            tPedWorld* w = &g_pw;                                         \
            BuildPedWorld(seed_);                                         \
            SETUP;                                                        \
            g_pw_snapshot = g_pw;                                         \
            C_CALL;                                                       \
            g_pw_c = g_pw;                                                \
            g_pw = g_pw_snapshot;                                         \
            w = &g_pw;                                                    \
            ASM_CALL;                                                     \
            if (!ComparePedWorlds(NAME, seed_)) {                         \
                bad_++;                                                   \
            }                                                             \
        }                                                                 \
    } while (0)

/* Makes v[1] parallel/antiparallel/axis-aligned for some seeds so the degenerate-cross fallbacks are exercised. */
static void MakeDegenerateVectors(tPedWorld* w, unsigned int pSeed) {
    switch (pSeed % 6) {
    case 1:
        w->v[1] = w->v[0];
        break;
    case 2:
        w->v[1].v[0] = -w->v[0].v[0] * 3.f;
        w->v[1].v[1] = -w->v[0].v[1] * 3.f;
        w->v[1].v[2] = -w->v[0].v[2] * 3.f;
        break;
    case 3:
        w->v[0].v[0] = 0.f;
        w->v[0].v[1] = 0.f;
        w->v[1].v[0] = 0.f;
        w->v[1].v[1] = 0.f;
        break;
    case 4:
        w->v[0].v[0] = w->v[0].v[2];
        w->v[0].v[1] = w->v[0].v[2];
        w->v[1] = w->v[0];
        break;
    default:
        break;
    }
}

/* Makes m[1] equal to or a small perturbation of m[0] for some seeds so OrientationChanged sees near-threshold
 * dot products. */
static void MakeNearbyMatrices(tPedWorld* w, unsigned int pSeed) {
    int i;
    int j;

    if (pSeed % 3 == 0) {
        return;
    }
    w->m[1] = w->m[0];
    if (pSeed % 3 == 1) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                w->m[1].m[i][j] += RndF(-0.2f, 0.2f);
            }
        }
    }
}

/* Scale factors in [0.5, 2) so repeated scaling stays finite. */
static void MakeScaleVector(tPedWorld* w) {
    w->v[3].v[0] = RndF(0.5f, 2.f);
    w->v[3].v[1] = RndF(0.5f, 2.f);
    w->v[3].v[2] = RndF(0.5f, 2.f);
}

/* Varies the character state so every branch of the bone-positioning routines is reached: no move, physics-owned
 * matrices, missing actor set, an active morph. */
static void TweakBoneWorld(tPedWorld* w, unsigned int pSeed) {
    if (pSeed % 11 == 0) {
        w->character.field_0x7 = -1;
    }
    if (pSeed % 7 == 0) {
        w->character.field_0x14 |= 6;
    } else if (pSeed % 5 == 0) {
        w->character.field_0x14 |= 4;
    }
    if (pSeed % 13 == 0) {
        w->character.field_0x4 = -1;
    }
    if (pSeed % 3 == 0) {
        w->character.field_0xbc = &w->morph;
    }
    w->character.field_0x9 = (tU8)Rnd();
}

static void test_asm_pedestrn(void) {
    PED_DIFF("GetCharacterMoveIdPlusOne", (void)0,
        w->ret = GetCharacterMoveIdPlusOne(&w->character),
        w->ret = CALL_ASM_GetCharacterMoveIdPlusOne(&w->character));
    PED_DIFF("DropPointOntoPlane", (void)0,
        DropPointOntoPlane(&w->v[0], &w->v[1], &w->v[2]),
        CALL_ASM_DropPointOntoPlane(&w->v[0], &w->v[1], &w->v[2]));
    PED_DIFF("OrientationChanged", MakeNearbyMatrices(w, seed_),
        w->ret = OrientationChanged(&w->m[0], &w->m[1], w->f[0] * 0.5f),
        w->ret = CALL_ASM_OrientationChanged(&w->m[0], &w->m[1], w->f[0] * 0.5f));
    PED_DIFF("SetCharacterBoneModel", (void)0,
        w->ret = SetCharacterBoneModel(&w->character, (int)(seed_ % 7) - 1, (int)((seed_ / 7) % 7) - 1, (int)(seed_ & 1)),
        w->ret = CALL_ASM_SetCharacterBoneModel(&w->character, (int)(seed_ % 7) - 1, (int)((seed_ / 7) % 7) - 1, (int)(seed_ & 1)));
    PED_DIFF("MakeRotationMatrix", (void)0,
        MakeRotationMatrix(&w->m[0], (tU8)(seed_ * 7), (tU32)(seed_ * 13), (tU32)(seed_ * 29)),
        CALL_ASM_MakeRotationMatrix(&w->m[0], (tU8)(seed_ * 7), (tU32)(seed_ * 13), (tU32)(seed_ * 29)));
    PED_DIFF("OrthogonalVector", MakeDegenerateVectors(w, seed_),
        OrthogonalVector(&w->v[2], &w->v[0], &w->v[1]),
        CALL_ASM_OrthogonalVector(&w->v[2], &w->v[0], &w->v[1]));
    PED_DIFF("DRVector3SafeCross", MakeDegenerateVectors(w, seed_),
        DRVector3SafeCross(&w->v[2], &w->v[0], &w->v[1]),
        CALL_ASM_DRVector3SafeCross(&w->v[2], &w->v[0], &w->v[1]));
    PED_DIFF("AssertRootObjectsMatrix", (void)0,
        AssertRootObjectsMatrix(&w->character),
        CALL_ASM_AssertRootObjectsMatrix(&w->character));
    PED_DIFF("ScaleModel", (void)0,
        ScaleModel(&w->model_a, 0, w->f[0]),
        CALL_ASM_ScaleModel(&w->model_a, 0, w->f[0]));
    PED_DIFF("ScaleModelXYZ", (void)0,
        ScaleModelXYZ(&w->model_b, 0, w->f[0], w->f[1], w->f[2]),
        CALL_ASM_ScaleModelXYZ(&w->model_b, 0, w->f[0], w->f[1], w->f[2]));
    PED_DIFF("ScalePedPersonality", MakeScaleVector(w),
        ScalePedPersonality(&w->personality, (int)(seed_ % 5) - 1, w->v[3].v, (int)((seed_ / 5) & 1)),
        CALL_ASM_ScalePedPersonality(&w->personality, (int)(seed_ % 5) - 1, w->v[3].v, (int)((seed_ / 5) & 1)));
    PED_DIFF("SetBoner", (void)0,
        SetBoner(&w->character, &w->m[0], &w->m[1], (seed_ & 1) ? &w->m[2] : NULL, (tU8)(seed_ * 3), (tU8)(seed_ * 5), (tU8)(seed_ * 11), &w->v[0], &w->v[1]),
        CALL_ASM_SetBoner(&w->character, &w->m[0], &w->m[1], (seed_ & 1) ? &w->m[2] : NULL, (tU8)(seed_ * 3), (tU8)(seed_ * 5), (tU8)(seed_ * 11), &w->v[0], &w->v[1]));
    PED_DIFF("SetCharacterBonePositions", TweakBoneWorld(w, seed_),
        SetCharacterBonePositions(&w->character, (int)(seed_ % 5), (int)((seed_ / 5) & 1)),
        CALL_ASM_SetCharacterBonePositions(&w->character, (int)(seed_ % 5), (int)((seed_ / 5) & 1)));
    /* Chains of normalisations and rotations: the C and asm float rounding drifts a little more here (near-parallel
     * vectors cancel to tiny values whose relative error is large). */
    g_ped_rel_tol = 1e-3;
    g_ped_abs_tol = 1e-3;
    PED_DIFF("SetCharacterDirection", (TweakBoneWorld(w, seed_), RndVec(&w->character.field_0xc0, 1.f), RndVec(&w->character.field_0xcc, 1.f), RndVec(&w->moves[w->character.field_0x7 & 7].field_0x40, 1.f), RndVec(&w->morph.field_0x20, 1.f)),
        SetCharacterDirection(&w->character, (seed_ % 9) ? &w->v[0] : NULL, &w->v[1]),
        CALL_ASM_SetCharacterDirection(&w->character, (seed_ % 9) ? &w->v[0] : NULL, &w->v[1]));
    PED_DIFF("SetCharacterDirectionAR", (TweakBoneWorld(w, seed_), RndVec(&w->moves[w->character.field_0x7 & 7].field_0x40, 1.f), RndVec(&w->morph.field_0x20, 1.f)),
        SetCharacterDirectionAR(&w->character, &w->v[0], &w->v[1]),
        CALL_ASM_SetCharacterDirectionAR(&w->character, &w->v[0], &w->v[1]));
    g_ped_rel_tol = 1e-4;
    g_ped_abs_tol = 1e-5;
    PED_DIFF("MorphCharacterBonePositions", (void)0,
        (w->character.field_0xbc = &w->morph, w->ret = MorphCharacterBonePositions(&w->character, 1 + seed_ % 100)),
        (w->character.field_0xbc = &w->morph, w->ret = CALL_ASM_MorphCharacterBonePositions(&w->character, 1 + seed_ % 100)));
}
#endif

extern int gPed_676914;

extern const tReplay_callback gReplay_callbacks[70];

extern void C2_HOOK_FAKE_THISCALL FUN_004d6c10(tPed_character_instance* pCharacter, br_matrix34* pArg2, char* pX, char* pY, char* pZ);
extern tPedForms_vtable gPed_forms_vtable;
extern tPed_morph gPed_morphs[20];
extern tPed_personality* gPed_personalities[50];
extern tPed_remap* gPed_remaps[10];

/* Invariant: the pedestrian pointer walks compare real pointers (they cast to int, which truncates on x64), so
 * ClearOutMorphs clears every morph, and the personality / remap lookups find entries and return the same pointer. */
static void test_ped_table_walks(void) {
    static tPed_personality personality;
    static tPed_remap remap;
    int i;

    for (i = 0; i < (int)(sizeof(gPed_morphs) / sizeof(gPed_morphs[0])); i++) {
        gPed_morphs[i].field_0x4 = 1.f;
    }
    ClearOutMorphs();
    for (i = 0; i < (int)(sizeof(gPed_morphs) / sizeof(gPed_morphs[0])); i++) {
        ExpectNear("morph cleared", gPed_morphs[i].field_0x4, 0.f, 1e-4);
    }

    strcpy(personality.name, "WALKER");
    gPed_personalities[49] = &personality;
    ExpectPtr("personality found in the last slot", FindOrOpenPersonality("WALKER"), &personality);
    gPed_personalities[49] = NULL;

    strcpy(remap.name, "REMAPPED");
    gPed_remaps[9] = &remap;
    ExpectPtr("remap found in the last slot", FindOrOpenRemap("REMAPPED"), &remap);
    gPed_remaps[9] = NULL;
}

/* Invariant: the ped form vtable carries correctly typed callbacks (dispose_form / dispose_personality used
 * undefined4*), AddPedToDistanceList only lists peds with a cache and no napalm bolt, and a dead ped's bone
 * angles are jittered by at most +-30 while the matrix argument (a pointer, not undefined4) is never read. */
static void test_ped_callbacks(void) {
    void (C2_HOOK_FASTCALL* dispose_form)(tPed_form*) = gPed_forms_vtable.dispose_form;
    void (C2_HOOK_FASTCALL* dispose_personality)(tPed_personality*) = gPed_forms_vtable.dispose_personality;
    int (C2_HOOK_FASTCALL* active_halted)(tPed_character_instance*, tPhysics_object*, const tFace_ref*) = CBActiveHaltedInternal;
    static tPedestrian ped;
    static tPed_cache_006944c0 cache;
    static tPed_character_instance character;
    static struct {
        int count;
        struct {
            float distance;
            tPedestrian* ped;
        } entries[4];
    } list;
    char x = 10;
    char y = 20;
    char z = 30;
    int i;
    int changed;

    ExpectInt("dispose_form callback", dispose_form == CBDisposeForm, 1);
    ExpectInt("dispose_personality callback", dispose_personality == CBDisposePersonality, 1);
    ExpectInt("active halted takes a face ref", active_halted != NULL, 1);

    ped.field_0x0c = NULL;
    list.count = 0;
    ExpectInt("ped without a cache is skipped", AddPedToDistanceList(&ped, NULL, 1.f, 0, (tPedestrian_distances*)&list), 0);
    ExpectInt("skipped ped is not listed", list.count, 0);
    ped.field_0x0c = &cache;
    cache.field_0x98 = 0;
    ExpectInt("ped with a cache is listed", AddPedToDistanceList(&ped, NULL, 2.5f, 0, (tPedestrian_distances*)&list), 1);
    ExpectInt("listed ped count", list.count, 1);
    ExpectPtr("listed ped", list.entries[0].ped, &ped);
    ExpectNear("listed distance", list.entries[0].distance, 2.5f, 1e-4);
    cache.field_0x98 = -1;
    ExpectInt("ped hit by napalm is reported but not listed", AddPedToDistanceList(&ped, NULL, 1.f, 0, (tPedestrian_distances*)&list) != 0, 1);
    ExpectInt("napalm ped not listed again", list.count, 1);

    character.ped = &ped;
    ped.hit_points = 10;
    gPeds_already_munged = 0;
    FUN_004d6c10(&character, C2TestTaggedPointer(0x40), &x, &y, &z);
    ExpectInt("living ped keeps its bone angles", x == 10 && y == 20 && z == 30, 1);

    ped.hit_points = 0;
    ped.action = ePed_action_dead;
    changed = 0;
    for (i = 0; i < 50; i++) {
        x = 10;
        y = 20;
        z = 30;
        FUN_004d6c10(&character, C2TestTaggedPointer(0x40), &x, &y, &z);
        if (x != 10 || y != 20 || z != 30) {
            changed = 1;
        }
        ExpectInt("dead ped x jitter in range", x >= 10 - 30 && x <= 10 + 30, 1);
        ExpectInt("dead ped y jitter in range", y >= 20 - 30 && y <= 20 + 30, 1);
        ExpectInt("dead ped z jitter in range", z >= 30 - 30 && z <= 30 + 30, 1);
    }
    ExpectInt("dead ped bone angles are munged", changed, 1);
    gPeds_already_munged = 1;
    x = 10;
    y = 20;
    z = 30;
    FUN_004d6c10(&character, C2TestTaggedPointer(0x40), &x, &y, &z);
    ExpectInt("already munged ped is left alone", x == 10 && y == 20 && z == 30, 1);
    gPeds_already_munged = 0;
}

/* Invariant: SetCharacterBoneModelAR swaps the bone actor to bones[bone].models[pose].models[set] (the move
 * completion handler used to hand SetCharacterBoneModel a br_model* as the bone index) and records the full
 * old br_model* pointer in the replay stream; a negative bone index swaps every bone. */
static void test_character_bone_model_ar(void) {
    /* Pipe buffers start C2_PIPE_ALIGNMENT-aligned in the game (malloc); round the static ones up to match. */
    static tU8 local_buffer_raw[15000 + C2_PIPE_ALIGNMENT];
    static tU8 record_raw[0x1000 + C2_PIPE_ALIGNMENT];
    tU8* local_buffer = (tU8*)C2_PIPE_PAD((uintptr_t)local_buffer_raw);
    tU8* record = (tU8*)C2_PIPE_PAD((uintptr_t)record_raw);
    static br_actor actors[3];
    static br_actor* actor_ptrs[3];
    static br_model models[3][4][2];
    static tPed_personality_bone bones[3];
    static tPed_form_actor_set actor_set;
    static tPed_form form;
    static tPed_personality personality;
    static tPed_character_instance character;
    static tPedestrian ped;
    tPipe_chunk_ped_model_change* chunk;
    int b;
    int p;

    for (b = 0; b < 3; b++) {
        actor_ptrs[b] = &actors[b];
        actors[b].model = &models[b][0][0];
        for (p = 0; p < 4; p++) {
            bones[b].models[p].models[0] = &models[b][p][0];
            bones[b].models[p].models[1] = &models[b][p][1];
        }
    }
    actor_set.actors = actor_ptrs;
    form.count_bones = 3;
    form.actor_sets = &actor_set;
    personality.form = &form;
    personality.bones = bones;
    character.personality = &personality;
    character.field_0x4 = 0;
    character.field_0xa = 0;
    character.ped = &ped;

    memset(record, 0, 0x1000);
    gLocal_buffer = local_buffer;
    gPipe_buffer_start = record;
    gPipe_record_ptr = record;
    gPipe_buffer_oldest = NULL;
    gPipe_buffer_working_end = record;
    gPipe_buffer_phys_end = record + 0x1000;
    gPipe_callbacks = gReplay_callbacks;
    gPed_676914 = 0;
    gProgram_state.racing = 1;

    SetCharacterBoneModelAR(&character, 1, 2, 0);
    ExpectPtr("bone 1 swapped to pose 2", actors[1].model, &models[1][2][0]);
    ExpectPtr("bone 0 untouched", actors[0].model, &models[0][0][0]);
    ExpectPtr("bone 2 untouched", actors[2].model, &models[2][0][0]);
    ExpectInt("model change recorded", ((tPipe_chunk*)record)->type, ePipe_chunk_single_ped_model_change);
    chunk = (tPipe_chunk_ped_model_change*)(record + sizeof(tPipe_chunk));
    ExpectPtr("model change owner", (void*)chunk->field_0x0, &ped);
    ExpectPtr("model change keeps the full model pointer", chunk->field_0xc, &models[1][0][0]);

    SetCharacterBoneModelAR(&character, -1, 3, 0);
    for (b = 0; b < 3; b++) {
        ExpectPtr("all bones swapped to pose 3", actors[b].model, &models[b][3][0]);
    }

    character.field_0x4 = -1;
    SetCharacterBoneModelAR(&character, 1, 0, 0);
    ExpectPtr("no swap while the character has no actors", actors[1].model, &models[1][3][0]);

    gPipe_buffer_start = NULL;
    gPipe_record_ptr = NULL;
    gPipe_buffer_working_end = NULL;
    gPipe_buffer_phys_end = NULL;
    gLocal_buffer = NULL;
    gProgram_state.racing = 0;
}

extern void C2_HOOK_FASTCALL MakeCharacterPhysicsSetup(tPhysics_object* obj, br_bounds3* frame, int bone_pos_null, br_vector3* bone_vec, br_vector3* bone_ptr);

/* Invariant: MakeCharacterPhysicsSetup (0x004087b0) gives a part of a pedestrian the moments of inertia
 * mass * (a * a + b * b) * 0.025 on each axis, a and b the lengths of its box on the other two. */
static void test_inertia_of_a_body_part(void) {
    static tPhysics_shape shape;
    static tPhysics_object obj;
    br_bounds3 box = { { { -1.f, 0.f, 2.f } }, { { 1.f, 3.f, 6.f } } };

    memset(&shape, 0, sizeof(shape));
    memset(&obj, 0, sizeof(obj));
    shape.common.type = kCollisionShapeType_Sphere;
    obj.shape = &shape;
    obj.M = 2.f;
    MakeCharacterPhysicsSetup(&obj, &box, 1, NULL, NULL);
    ExpectNear("x", obj.I.v[0], 2.0 * (9.0 + 16.0) * 0.025, 1e-5);
    ExpectNear("y", obj.I.v[1], 2.0 * (4.0 + 16.0) * 0.025, 1e-5);
    ExpectNear("z", obj.I.v[2], 2.0 * (4.0 + 9.0) * 0.025, 1e-5);
    ExpectNear("centre x", obj.cmpos.v[0], 0.0, 1e-5);
    ExpectNear("centre y", obj.cmpos.v[1], 1.5, 1e-5);
    ExpectNear("centre z", obj.cmpos.v[2], 4.0, 1e-5);
}

extern tPedestrian* gPedestrians_in_sight;
extern tNapalm_bolt gNapalm_bolts[5];
extern void C2_HOOK_FASTCALL PutOutNapalmedPed(tPedestrian* pPed);
extern br_actor* gTrack_actor;
extern int C2_HOOK_FASTCALL NapalmPedestrianNearCar(tCar_spec* car);

/* Invariant: a fireball finds the nearest pedestrian also in a crowd: 100 can be active (NapalmPedestrianNearCar,
 * 0x004ce550). The list on the stack had room for 49 where pointers have 64 bits. */
static void test_napalm_in_a_crowd(void) {
    enum { CROWD = 100 };
    static tPedestrian peds[CROWD];
    static tPed_cache_006944c0 states[CROWD];
    static tPed_character_instance character;
    static tPed_personality personality;
    static tPed_form form;
    static tCar_spec car;
    static tPhysics_object car_body;
    static tPhysics_object body;
    static br_actor flame;
    static br_actor track; /* nothing on it stands between the car and the crowd */
    tPed_form_simple_phys simple;
    int i;

    memset(&simple, 0, sizeof(simple));
    simple.collision_info = &body;
    form.simple_physicing = &simple;
    personality.form = &form;
    character.personality = &personality;
    character.field_0x14 = 1;
    for (i = 0; i < CROWD; i++) {
        peds[i].character = &character;
        peds[i].hit_points = 100;
        peds[i].field_0x0c = &states[i];
        peds[i].pos.v[0] = (float)(200 - i); /* the last is the nearest */
        peds[i].next = i + 1 < CROWD ? &peds[i + 1] : NULL;
    }
    car.collision_info = &car_body;
    car.driver = eDriver_local_human;
    gNapalm_bolts[0].ped = NULL;
    gNapalm_bolts[0].actors[0] = &flame;
    gPedestrians_in_sight = peds;
    BrMatrix34Identity(&track.t.t.mat);
    gTrack_actor = &track;

    ExpectInt("a fireball flies", NapalmPedestrianNearCar(&car), 1);
    ExpectInt("at the nearest", (int)(gNapalm_bolts[0].ped - peds), CROWD - 1);

    gPedestrians_in_sight = NULL;
    gTrack_actor = NULL;
    memset(&gNapalm_bolts[0], 0, sizeof(gNapalm_bolts[0]));
}

extern int gPed_spurty_lumps_count;
extern void C2_HOOK_FASTCALL DoSpurt(br_matrix34* pTransform, br_vector3* pPosition, br_vector3* pDirection, br_vector3* pRandom_direction);

/* Invariant: the action replay gets the seed that the drops of a spray of blood were made with, so that it draws the same
 * ones (DoSpurt, 0x004d5820), and the game goes on with its own random numbers. */
static void test_blood_spurt_is_recorded_with_its_seed(void) {
    static tU8 local_buffer_raw[0x1000 + C2_PIPE_ALIGNMENT];
    static tU8 record_raw[0x1000 + C2_PIPE_ALIGNMENT];
    tU8* record = (tU8*)C2_PIPE_PAD((uintptr_t)record_raw);
    int lumps = gPed_spurty_lumps_count;
    tPipe_chunk_blood_spurt* chunk;
    br_matrix34 mat;
    br_vector3 pos = { { 5.f, 9.f, 2.f } };
    br_vector3 direction = { { 0.f, 1.f, 0.f } };

    memset(record, 0, 0x1000);
    gLocal_buffer = (tU8*)C2_PIPE_PAD((uintptr_t)local_buffer_raw);
    gPipe_buffer_start = record;
    gPipe_record_ptr = record;
    gPipe_buffer_oldest = NULL;
    gPipe_buffer_working_end = record;
    gPipe_buffer_phys_end = record + 0x1000;
    gPipe_callbacks = gReplay_callbacks;
    gPed_676914 = 0;
    gProgram_state.racing = 1;
    gPed_spurty_lumps_count = 0;
    BrMatrix34Translate(&mat, 0.f, 0.f, 4.f);

    DoSpurt(&mat, &pos, &direction, &direction);
    ExpectInt("recorded", ((tPipe_chunk*)record)->type, ePipe_chunk_blood_spurt);
    chunk = (tPipe_chunk_blood_spurt*)(record + sizeof(tPipe_chunk));
    ExpectInt("its seed", (int)chunk->field_0x4, 5 ^ 9 ^ 6);
    ExpectNear("its place", chunk->field_0xc.v[2], 6.0, 1e-6);

    gPed_spurty_lumps_count = lumps;
    gPipe_buffer_start = NULL;
    gPipe_record_ptr = NULL;
    gPipe_buffer_working_end = NULL;
    gPipe_buffer_phys_end = NULL;
    gLocal_buffer = NULL;
    gProgram_state.racing = 0;
}

/* Invariant: a part of a pedestrian without a joint gets the line through the middle of its box, along the longest side; one
 * with a joint the line from the joint to the end of that line that is further away (MakeCharacterPhysicsSetup, 0x004087b0).
 * In the port the first one read the joint that is not there, and the second one took the nearer end most times. */
static void test_collision_line_of_a_body_part(void) {
    static tPhysics_shape shape;
    static tPhysics_object obj;
    static br_vector3 points[2];
    static tPolyhedron_edge_indexes edges[1] = { { 0, 1 } };
    br_bounds3 box = { { { -1.f, 0.f, 2.f } }, { { 1.f, 6.f, 4.f } } };
    br_vector3 joint = { { 3.f, 5.f, 3.f } };

    shape.common.type = kCollisionShapeType_Wireframe;
    shape.wireframe.wireframe.count_points = 2;
    shape.wireframe.wireframe.count_lines = 1;
    shape.wireframe.wireframe.points = points;
    shape.wireframe.wireframe.lines = edges;
    obj.shape = &shape;
    obj.M = 1.f;
    MakeCharacterPhysicsSetup(&obj, &box, 0, NULL, NULL);
    ExpectNear("from the bottom, x", points[0].v[0], 0., 1e-6);
    ExpectNear("from the bottom, y", points[0].v[1], 0., 1e-6);
    ExpectNear("from the bottom, z", points[0].v[2], 3., 1e-6);
    ExpectNear("to the top, x", points[1].v[0], 0., 1e-6);
    ExpectNear("to the top, y", points[1].v[1], 6., 1e-6);
    ExpectNear("to the top, z", points[1].v[2], 3., 1e-6);

    MakeCharacterPhysicsSetup(&obj, &box, 0, &joint, NULL);
    ExpectNear("the bottom is further away", points[0].v[1], 0., 1e-6);
    ExpectNear("to the joint", points[1].v[1], 5., 1e-6);
    joint.v[1] = 1.f;
    MakeCharacterPhysicsSetup(&obj, &box, 0, NULL, &joint);
    ExpectNear("the top is further away", points[0].v[1], 6., 1e-6);
    ExpectNear("to the other joint", points[1].v[1], 1., 1e-6);
}

extern void C2_HOOK_FASTCALL ScalePedForm(tPed_form* pForm, int pIndex, br_scalar* pScale, int pMode);

/* Invariant: when a pedestrian grows, the centre of mass of each of its parts moves out with it (ScalePedForm, 0x0040bee0).
 * In the port it stayed, and the moments of inertia, which are calculated anew afterwards, were scaled. */
static void test_centre_of_mass_grows_with_a_pedestrian(void) {
    static tPed_character_instance character;
    static tPed_personality personality;
    static tPed_personality_bone bones[1];
    static tPhysics_object obj;
    static tPhysics_shape shape;
    static br_model model;
    tPed_remap_bone remap;
    tPed_form form;
    tPed_form_bone form_bone;
    tPed_form_boned_phys physicing;
    tPhysics_object* infos[1];
    br_scalar scale[3] = { 2.f, 3.f, 4.f };

    memset(&remap, 0, sizeof(remap));
    memset(&form, 0, sizeof(form));
    memset(&form_bone, 0, sizeof(form_bone));
    remap.powerup_axis[0] = ePed_remap_axis_positive_x;
    remap.powerup_axis[1] = ePed_remap_axis_positive_y;
    remap.powerup_axis[2] = ePed_remap_axis_positive_z;
    form_bone.remapped_bone = &remap;
    form.count_bones = 1;
    form.bones = &form_bone;
    form.max_boned_physicing_at_once = 1;
    form.boned_physicing = &physicing;
    infos[0] = &obj;
    physicing.collision_infos = infos;
    BrVector3Set(&model.bounds.max, 1.f, 1.f, 1.f);
    bones[0].models[0].models[0] = &model;
    personality.bones = bones;
    character.personality = &personality;
    shape.common.type = kCollisionShapeType_Box;
    obj.shape = &shape;
    obj.owner = &character;
    obj.M = 1.f;
    BrVector3Set(&obj.cmpos, .1f, .2f, .3f);
    ScalePedForm(&form, -1, scale, 0);
    ExpectNear("mass", obj.M, 24., 1e-5);
    ExpectNear("x", obj.cmpos.v[0], .2, 1e-6);
    ExpectNear("y", obj.cmpos.v[1], .6, 1e-6);
    ExpectNear("z", obj.cmpos.v[2], 1.2, 1e-6);
}

/* Invariant: when a burning pedestrian goes out, its own flame does (PutOutNapalmedPed, a part of MungePedestrians 0x004d3740
 * and others). The original forgets which one it is before it looks for it, so it always puts out the second one
 * (docs/deviations.md). */
static void test_the_right_flame_goes_out(void) {
    static tPedestrian ped;
    static tPed_cache_006944c0 state;
    static br_actor flames[2];
    int i;

    memset(gNapalm_bolts, 0, sizeof(gNapalm_bolts));
    for (i = 0; i < 7; i++) {
        gNapalm_bolts[1].actors[i] = &flames[0];
        gNapalm_bolts[3].actors[i] = &flames[1];
    }
    flames[0].render_style = flames[1].render_style = BR_RSTYLE_FACES;
    gNapalm_bolts[1].ped = &ped;
    gNapalm_bolts[3].ped = &ped;
    ped.field_0x0c = &state;
    state.field_0x98 = -4;
    PutOutNapalmedPed(&ped);
    ExpectPtr("its own", gNapalm_bolts[3].ped, NULL);
    ExpectPtr("not another one", gNapalm_bolts[1].ped, &ped);
    ExpectInt("its flame is gone", flames[1].render_style, BR_RSTYLE_NONE);
    ExpectInt("the other one is not", flames[0].render_style, BR_RSTYLE_FACES);
    ExpectInt("it does not burn", state.field_0x98, 0);
    memset(gNapalm_bolts, 0, sizeof(gNapalm_bolts));
}

extern tPed_group_spec* gPed_groups;
extern int gCount_race_pedestrian_specs;
extern tRace_ped_spec* gRace_pedestrian_specs;
extern float gPed_cos_max_slope;
extern br_actor* gY_picking_camera;

/* A flat triangle of 2 square BRender units with the material pMaterial. */
static void PedFace(br_face* pFace, br_model* pModel, br_vertex* pVertices, br_material* pMaterial) {
    memset(pFace, 0, sizeof(*pFace));
    memset(pModel, 0, sizeof(*pModel));
    memset(pVertices, 0, 3 * sizeof(*pVertices));
    pVertices[1].p.v[2] = 2.f;
    pVertices[2].p.v[0] = 2.f;
    pModel->vertices = pVertices;
    pFace->vertices[1] = 1;
    pFace->vertices[2] = 2;
    pFace->n.v[1] = 1.f;
    pFace->material = pMaterial;
}

/* Invariant: a face with a pedestrian material that the race does not name gets no pedestrians (SpawnPedsOnFace,
 * 0x004d2cc0). In the port it got those of the last material that the race does name. */
static void test_a_face_of_another_race_stays_empty(void) {
    static tRace_ped_spec specs[2];
    static br_material named;
    static br_material other;
    br_vertex vertices[3];
    br_model model;
    br_face face;

    named.identifier = "WALKERS?0001";
    other.identifier = "WALKERS?0002";
    specs[0].spawn_material = &named;
    specs[1].spawn_material = &named;
    specs[1].density = .001f; /* less than one pedestrian: only the rest of the division is kept */
    gNet_mode = eNet_mode_none;
    gPed_cos_max_slope = .5f;
    gPed_count = 0;
    gRace_pedestrian_specs = specs;
    gCount_race_pedestrian_specs = 2;

    PedFace(&face, &model, vertices, &other);
    SpawnPedsOnFace(&face, &model);
    ExpectInt("nobody", gPed_count, 0);
    ExpectNear("the last material is not touched", specs[1].field_0x10, 0.f, 0.f);

    specs[1].spawn_material = &other;
    SpawnPedsOnFace(&face, &model);
    ExpectInt("a named material", specs[1].field_0x10 > 0.f, 1);

    gRace_pedestrian_specs = NULL;
    gCount_race_pedestrian_specs = 0;
}

/* Invariant: in a race to kill pedestrians those of every group that the race names count (SpawnPedsOnFace, 0x004d2cc0).
 * In the port only the first group did, and with a count of -1, which means everybody, it was right. */
static void test_every_named_group_counts(void) {
    static tPed_group_member_spec member = { "WALKER" };
    static tPed_group_spec groups[4];
    static tRace_ped_spec spec;
    static tPed_movement_spec movement;
    static tPedestrian peds[4];
    static tRace_list_spec race;
    static br_material material;
    static br_pixelmap texture;
    static br_actor eye; /* looks for the ground, of which there is none */
    const struct {
        int count;      /* groups that the race names */
        int group;      /* the group on the face */
        int counts;
    } cases[] = {
        { 2, 1, 1 },
        { 2, 3, 1 },    /* the second one */
        { 2, 0, 0 },
        { 1, 3, 0 },    /* named after the end of the list */
        { -1, 0, 1 },
    };
    br_vertex vertices[3];
    br_model model;
    br_face face;
    int i;

    BuildPedWorld(11);
    strcpy(g_pw.personality.name, "WALKER");
    g_pw.form_moves[0].id = 0; /* standing */
    for (i = 1; i < 8; i++) {
        g_pw.form_moves[i].id = 1000 + i;
    }
    gPed_personalities[0] = &g_pw.personality;
    texture.identifier = "WALKERB";
    BrMapAdd(&texture);

    material.identifier = "WALKERS?0001";
    spec.spawn_material = &material;
    spec.density = -1.f; /* exactly one */
    spec.movement = &movement;
    gNet_mode = eNet_mode_none;
    gPed_cos_max_slope = .5f;
    gPed_groups = groups;
    gRace_pedestrian_specs = &spec;
    gCount_race_pedestrian_specs = 1;
    gPedestrian_array = peds;
    gAnimalsOn = 1;
    race.race_type = kRaceType_Peds;
    race.options.peds.ped_groups[0] = 1;
    race.options.peds.ped_groups[1] = 3;
    gCurrent_race.race_spec = &race;
    gY_picking_camera = &eye;
    PedFace(&face, &model, vertices, &material);

    for (i = 0; i < (int)(sizeof(cases) / sizeof(cases[0])); i++) {
        memset(peds, 0, sizeof(peds));
        gPed_count = 0;
        gTotal_count_smash_peds = 0;
        race.options.peds.count_ped_groups = cases[i].count;
        groups[cases[i].group].count = 1;
        groups[cases[i].group].members = &member;
        spec.group = &groups[cases[i].group];
        SpawnPedsOnFace(&face, &model);
        ExpectInt("one pedestrian", gPed_count, 1);
        ExpectInt("has to be killed", (peds[0].flags & 0x200) != 0, cases[i].counts);
        ExpectInt("is counted", gTotal_count_smash_peds, cases[i].counts);
        BrMemFree(peds[0].character);
    }

    BrMapRemove(&texture);
    gPed_personalities[0] = NULL;
    gPed_groups = NULL;
    gRace_pedestrian_specs = NULL;
    gCount_race_pedestrian_specs = 0;
    gPedestrian_array = NULL;
    gCurrent_race.race_spec = NULL;
    gY_picking_camera = NULL;
    gPed_count = 0;
    gTotal_count_smash_peds = 0;
}

extern tPed_face_cache_0x34* C2_HOOK_FASTCALL RecacheAndSetFace(tPedestrian* pPed, int* pArg2, int* pArg3, br_vector3* pArg4, int pArg5, tU32 pTime);

/* A triangle of ground around (pX, 0) with the normal pNormal, at the height 0 in its middle. */
static void GroundFace(tFace_ref* pFace, float pX, br_vector3 pNormal) {
    static const float corners[3][2] = { { -1.f, -1.f }, { 0.f, 2.f }, { 1.f, -1.f } };
    int i;

    memset(pFace, 0, sizeof(*pFace));
    for (i = 0; i < 3; i++) {
        BrVector3Set(&pFace->v[i], pX + corners[i][0],
            -(corners[i][0] * pNormal.v[0] + corners[i][1] * pNormal.v[2]) / pNormal.v[1], corners[i][1]);
    }
    pFace->normal = pNormal;
    pFace->d = BrVector3Dot(&pFace->v[0], &pNormal);
}

/* Invariant: a pedestrian who steps from one face to another needs the direction anew when the face that they leave was
 * not level with them, whatever the one that they come to is like (RecacheAndSetFace, 0x004d1fc9). The port looked at the
 * new face. */
static void test_stepping_from_a_slope(void) {
    static tPedestrian ped;
    static tPed_character_instance character;
    static tPed_personality personality;
    static tPed_form form;
    static tPed_personality_move moves[1];
    static tPed_cache_006944c0 slot;
    static tPed_face_cache_0x34 cache;
    tFace_ref faces[2];
    br_vector3 level;
    br_vector3 slope;
    br_vector3 up;
    br_vector3 ground;
    int moved;
    int turned;

    BrVector3Set(&level, 0.f, 1.f, 0.f);
    BrVector3Set(&slope, .6f, .8f, 0.f);
    BrVector3Set(&up, 0.f, 1.f, 0.f);
    personality.form = &form;
    personality.moves = moves;
    character.personality = &personality;
    character.field_0x4 = -1; /* the place is field_0x2c */
    BrMatrix34Identity(&character.field_0x2c);
    BrVector3Set((br_vector3*)character.field_0x2c.m[3], 5.f, 1.f, 0.f); /* over the second face */
    ped.character = &character;
    ped.field_0x0c = &slot;
    slot.field_0x00 = up;
    slot.field_0xb0 = &cache;
    BrVector3Set(&cache.bounds.min, -10.f, -10.f, -10.f);
    BrVector3Set(&cache.bounds.max, 10.f, 10.f, 10.f);
    cache.field_0x0 = faces;
    cache.field_0x4 = 2;

    GroundFace(&faces[0], 0.f, slope);
    GroundFace(&faces[1], 5.f, level);
    cache.field_0x30 = &faces[0];
    ExpectPtr("the faces stay", RecacheAndSetFace(&ped, &moved, &turned, &ground, 0, 0), &cache);
    ExpectPtr("on the second face", cache.field_0x30, &faces[1]);
    ExpectInt("found a face", moved, 1);
    ExpectInt("from a slope to level ground", turned, 1);

    GroundFace(&faces[0], 0.f, level);
    GroundFace(&faces[1], 5.f, slope);
    cache.field_0x30 = &faces[0];
    RecacheAndSetFace(&ped, &moved, &turned, &ground, 0, 0);
    ExpectPtr("on the second face again", cache.field_0x30, &faces[1]);
    ExpectInt("from level ground to a slope", turned, 0);

    cache.field_0x30 = NULL;
    RecacheAndSetFace(&ped, &moved, &turned, &ground, 0, 0);
    ExpectInt("from nowhere", turned, 1);
}

static const tC2_test g_tests[] = {
    C2_TEST(get_character_move_id_plus_one),
    C2_TEST(drop_point_onto_plane),
    C2_TEST(orientation_changed),
    C2_TEST(set_character_bone_model),
    C2_TEST(make_rotation_matrix),
    C2_TEST(orthogonal_vectors),
    C2_TEST(assert_root_objects_matrix),
    C2_TEST(scale_model),
    C2_TEST(scale_ped_personality),
    C2_TEST(set_boner),
    C2_TEST(set_character_bone_positions),
    C2_TEST(morph_character_bone_positions),
    C2_TEST(set_character_direction),
#if defined(_M_IX86)
    C2_TEST(asm_pedestrn),
#endif
    C2_TEST(ped_table_walks),
    C2_TEST(ped_callbacks),
    C2_TEST(character_bone_model_ar),
    C2_TEST(inertia_of_a_body_part),
    C2_TEST(napalm_in_a_crowd),
    C2_TEST(blood_spurt_is_recorded_with_its_seed),
    C2_TEST(collision_line_of_a_body_part),
    C2_TEST(centre_of_mass_grows_with_a_pedestrian),
    C2_TEST(the_right_flame_goes_out),
    C2_TEST(a_face_of_another_race_stays_empty),
    C2_TEST(every_named_group_counts),
    C2_TEST(stepping_from_a_slope),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("pedestrn", g_tests, argc, argv, NULL);
}
