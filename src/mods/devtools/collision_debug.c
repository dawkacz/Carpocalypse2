#include "collision_debug.h"

#include "c2_fn.h"
#include "font.h"
#include "globvars.h"
#include "input.h"
#include "physics.h"

#include "brender/brender.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

extern tFace_ref gFace_list__car[300];
extern br_actor* gDont_render_actor;
extern int gKey_poll_counter;
extern tCar_spec* gActive_car_list[139];
extern int gNum_active_cars;

/* PDSetKeyArray writes pKeys[i] from gScan_code[12 + i]. F12 is gScan_code[114]. */
#define COLLISION_DEBUG_F12_KEY 102

/* SDL GPU drops BRT_LINE. Each edge is two crossed ribbons. */
#define COLLISION_DEBUG_MAX_CARS 139
#define COLLISION_DEBUG_EXTRA_EDGES 12
#define COLLISION_DEBUG_RIBBON 0.005f

static int gCollision_debug_on;
static int gCollision_debug_wall;
static br_vector3 gCollision_debug_wall_point;
static br_vector3 gCollision_debug_wall_normal;
static br_vector3 gCollision_debug_wall_right;
static float gCollision_debug_half_w;
static float gCollision_debug_half_h;

static int gCollision_debug_contacts;
static br_vector3 gCollision_debug_point[8];
static br_vector3 gCollision_debug_normal[8];
static float gCollision_debug_impulse[8];
static float gCollision_debug_depth[8];

static br_model* gCollision_debug_model;
static br_actor* gCollision_debug_actor;

static const int kBox_edge[12][2] = {
    { 0, 1 }, { 2, 3 }, { 4, 5 }, { 6, 7 },
    { 0, 2 }, { 1, 3 }, { 4, 6 }, { 5, 7 },
    { 0, 4 }, { 1, 5 }, { 2, 6 }, { 3, 7 },
};

static float Dot3(const br_vector3* a, const br_vector3* b) {
    return a->v[0] * b->v[0] + a->v[1] * b->v[1] + a->v[2] * b->v[2];
}

static void SetVert(int v, const br_vector3* p) {
    gCollision_debug_model->vertices[v].p = *p;
    gCollision_debug_model->vertices[v].red = 0;
    gCollision_debug_model->vertices[v].grn = 255;
    gCollision_debug_model->vertices[v].blu = 64;
    gCollision_debug_model->vertices[v].index = 255;
}

static void SetTri(int tri, const br_vector3* a, const br_vector3* b, const br_vector3* c) {
    int v;

    v = tri * 3;
    SetVert(v, a);
    SetVert(v + 1, b);
    SetVert(v + 2, c);
}

static void AddRibbon(int* tri, const br_vector3* a, const br_vector3* b, const br_vector3* n) {
    br_vector3 p0;
    br_vector3 p1;
    br_vector3 p2;
    br_vector3 p3;

    p0.v[0] = a->v[0] - n->v[0];
    p0.v[1] = a->v[1] - n->v[1];
    p0.v[2] = a->v[2] - n->v[2];
    p1.v[0] = a->v[0] + n->v[0];
    p1.v[1] = a->v[1] + n->v[1];
    p1.v[2] = a->v[2] + n->v[2];
    p2.v[0] = b->v[0] - n->v[0];
    p2.v[1] = b->v[1] - n->v[1];
    p2.v[2] = b->v[2] - n->v[2];
    p3.v[0] = b->v[0] + n->v[0];
    p3.v[1] = b->v[1] + n->v[1];
    p3.v[2] = b->v[2] + n->v[2];
    SetTri(*tri, &p0, &p2, &p1);
    *tri += 1;
    SetTri(*tri, &p1, &p2, &p3);
    *tri += 1;
}

static void AddEdge(int* tri, const br_vector3* a, const br_vector3* b) {
    br_vector3 d;
    br_vector3 side;
    br_vector3 n;
    br_vector3 n2;
    float len;

    d.v[0] = b->v[0] - a->v[0];
    d.v[1] = b->v[1] - a->v[1];
    d.v[2] = b->v[2] - a->v[2];
    len = sqrtf(Dot3(&d, &d));
    if (len < 1.e-5f) {
        SetTri(*tri, a, a, a);
        *tri += 1;
        SetTri(*tri, a, a, a);
        *tri += 1;
        SetTri(*tri, a, a, a);
        *tri += 1;
        SetTri(*tri, a, a, a);
        *tri += 1;
        return;
    }
    if (fabsf(d.v[1]) < 0.9f * len) {
        BrVector3SetFloat(&side, 0.f, 1.f, 0.f);
    } else {
        BrVector3SetFloat(&side, 1.f, 0.f, 0.f);
    }
    n.v[0] = d.v[1] * side.v[2] - d.v[2] * side.v[1];
    n.v[1] = d.v[2] * side.v[0] - d.v[0] * side.v[2];
    n.v[2] = d.v[0] * side.v[1] - d.v[1] * side.v[0];
    len = sqrtf(Dot3(&n, &n));
    if (len < 1.e-8f) {
        BrVector3SetFloat(&n, 0.f, COLLISION_DEBUG_RIBBON, 0.f);
    } else {
        n.v[0] *= COLLISION_DEBUG_RIBBON / len;
        n.v[1] *= COLLISION_DEBUG_RIBBON / len;
        n.v[2] *= COLLISION_DEBUG_RIBBON / len;
    }
    n2.v[0] = d.v[1] * n.v[2] - d.v[2] * n.v[1];
    n2.v[1] = d.v[2] * n.v[0] - d.v[0] * n.v[2];
    n2.v[2] = d.v[0] * n.v[1] - d.v[1] * n.v[0];
    len = sqrtf(Dot3(&n2, &n2));
    if (len < 1.e-8f) {
        BrVector3SetFloat(&n2, COLLISION_DEBUG_RIBBON, 0.f, 0.f);
    } else {
        n2.v[0] *= COLLISION_DEBUG_RIBBON / len;
        n2.v[1] *= COLLISION_DEBUG_RIBBON / len;
        n2.v[2] *= COLLISION_DEBUG_RIBBON / len;
    }
    AddRibbon(tri, a, b, &n);
    AddRibbon(tri, a, b, &n2);
}

static void EnsureModel(int tris) {
    static br_material* material;
    int i;

    /* The whole model is uploaded again every frame. Size it to the cars actually racing. */
    if (tris < 1) {
        return;
    }
    if (gCollision_debug_model != NULL && gCollision_debug_model->nfaces >= tris) {
        return;
    }
    if (gCollision_debug_actor != NULL && gCollision_debug_actor->parent != NULL) {
        BrActorRemove(gCollision_debug_actor);
    }
    if (gCollision_debug_model != NULL) {
        BrModelRemove(gCollision_debug_model);
        BrModelFree(gCollision_debug_model);
        gCollision_debug_model = NULL;
    }
    gCollision_debug_model = BrModelAllocate("collision_debug", tris * 3, tris);
    if (material == NULL) {
        material = BrMaterialAllocate("collision_debug");
    }
    if (gCollision_debug_actor == NULL) {
        gCollision_debug_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    }
    if (gCollision_debug_model == NULL || material == NULL || gCollision_debug_actor == NULL) {
        return;
    }
    memset(gCollision_debug_model->vertices, 0, sizeof(br_vertex) * (size_t)tris * 3);
    memset(gCollision_debug_model->faces, 0, sizeof(br_face) * (size_t)tris);
    if (material->identifier == NULL || gCollision_debug_actor->material != material) {
        material->colour = BR_COLOUR_RGB(0, 255, 64);
        material->flags = BR_MATF_PRELIT | BR_MATF_TWO_SIDED | BR_MATF_ALWAYS_VISIBLE;
        BrMaterialAdd(material);
        BrMaterialUpdate(material, BR_MATU_ALL);
    }
    for (i = 0; i < tris; i++) {
        gCollision_debug_model->faces[i].vertices[0] = i * 3;
        gCollision_debug_model->faces[i].vertices[1] = i * 3 + 1;
        gCollision_debug_model->faces[i].vertices[2] = i * 3 + 2;
        gCollision_debug_model->faces[i].material = material;
        gCollision_debug_model->vertices[i * 3].index = 255;
        gCollision_debug_model->vertices[i * 3 + 1].index = 255;
        gCollision_debug_model->vertices[i * 3 + 2].index = 255;
    }
    gCollision_debug_model->flags = BR_MODF_KEEP_ORIGINAL | BR_MODF_QUICK_UPDATE | BR_MODF_DONT_WELD;
    BrModelAdd(gCollision_debug_model);
    gCollision_debug_actor->model = gCollision_debug_model;
    gCollision_debug_actor->material = material;
    gCollision_debug_actor->render_style = BR_RSTYLE_FACES;
    BrMatrix34Identity(&gCollision_debug_actor->t.t.mat);
    if (gDont_render_actor != NULL) {
        BrActorAdd(gDont_render_actor, gCollision_debug_actor);
    }
}

void C2_HOOK_FASTCALL CollisionDebug_Toggle(void) {
    tPhysics_object* object;
    br_matrix34* mat;
    br_vector3 forward;
    br_vector3 right;
    float len;

    gCollision_debug_on = !gCollision_debug_on;
    gCollision_debug_wall = 0;
    gCollision_debug_contacts = 0;
    if (!gCollision_debug_on) {
        return;
    }
    object = gProgram_state.current_car.collision_info;
    if (object == NULL || object->actor == NULL) {
        return;
    }
    mat = &object->actor->t.t.mat;
    forward.v[0] = mat->m[2][0];
    forward.v[1] = 0.f;
    forward.v[2] = mat->m[2][2];
    len = sqrtf(forward.v[0] * forward.v[0] + forward.v[2] * forward.v[2]);
    if (len < 0.001f) {
        forward.v[0] = 0.f;
        forward.v[2] = 1.f;
        len = 1.f;
    }
    forward.v[0] /= len;
    forward.v[2] /= len;
    right.v[0] = forward.v[2];
    right.v[1] = 0.f;
    right.v[2] = -forward.v[0];
    gCollision_debug_wall_normal.v[0] = -forward.v[0];
    gCollision_debug_wall_normal.v[1] = 0.f;
    gCollision_debug_wall_normal.v[2] = -forward.v[2];
    gCollision_debug_wall_right = right;
    gCollision_debug_wall_point.v[0] = mat->m[3][0] + forward.v[0] * 6.f;
    gCollision_debug_wall_point.v[1] = mat->m[3][1] + 1.f;
    gCollision_debug_wall_point.v[2] = mat->m[3][2] + forward.v[2] * 6.f;
    gCollision_debug_half_w = 3.f;
    gCollision_debug_half_h = 2.f;
    gCollision_debug_wall = 1;
}

void C2_HOOK_FASTCALL CollisionDebug_Begin(void) {
    if (gCollision_debug_on) {
        gCollision_debug_contacts = 0;
    }
}

/* Wraps the original (0x004ba6b0), which resolves the collisions of one physics
 * step: the overlay shows the contacts of the last step only. */
void C2_HOOK_FASTCALL DoCollisions(tPhysics_object** pObject_list, tWorld_callbacks* pWorld_callbacks) {
    CollisionDebug_Begin();
    DoCollisions__original(pObject_list, pWorld_callbacks);
}

void C2_HOOK_FASTCALL CollisionDebug_Note(tCollision_contact* pContact, float pImpulse) {
    tPhysics_object* player;
    tPhysics_object* object;
    br_vector3 local;
    br_vector3 world;
    br_vector3 normal;
    int slot;
    float len;

    if (!gCollision_debug_on || pContact == NULL || gCollision_debug_contacts >= 8) {
        return;
    }
    player = gProgram_state.current_car.collision_info;
    object = pContact->object1;
    if (player == NULL || (object != player && pContact->object2 != player)) {
        return;
    }
    if (object == NULL || object->actor == NULL) {
        return;
    }
    local.v[0] = pContact->r1.v[0] + object->cmpos.v[0];
    local.v[1] = pContact->r1.v[1] + object->cmpos.v[1];
    local.v[2] = pContact->r1.v[2] + object->cmpos.v[2];
    BrMatrix34ApplyP(&world, &local, &object->actor->t.t.mat);
    BrMatrix34ApplyV(&normal, &pContact->normal, &object->transform_matrix);
    len = sqrtf(Dot3(&normal, &normal));
    if (len < 1.e-8f) {
        return;
    }
    normal.v[0] /= len;
    normal.v[1] /= len;
    normal.v[2] /= len;
    slot = gCollision_debug_contacts++;
    gCollision_debug_point[slot] = world;
    gCollision_debug_normal[slot] = normal;
    gCollision_debug_impulse[slot] = pImpulse;
    gCollision_debug_depth[slot] = pContact->field_0x10;
}

void C2_HOOK_FASTCALL CollisionDebug_InjectWall(tPhysics_object* pObject) {
    tFace_ref* face;
    br_vector3 rel;
    float into;
    float side;
    float up;

    if (!gCollision_debug_wall || pObject == NULL || pObject->actor == NULL) {
        return;
    }
    if (pObject != gProgram_state.current_car.collision_info) {
        return;
    }
    if (pObject->box_face_end >= 300) {
        return;
    }
    if (pObject->box_face_end > pObject->box_face_start
            && gFace_list__car[pObject->box_face_end - 1].g == 0x4344) {
        return;
    }
    rel.v[0] = pObject->actor->t.t.mat.m[3][0] - gCollision_debug_wall_point.v[0];
    rel.v[1] = pObject->actor->t.t.mat.m[3][1] - gCollision_debug_wall_point.v[1];
    rel.v[2] = pObject->actor->t.t.mat.m[3][2] - gCollision_debug_wall_point.v[2];
    into = Dot3(&rel, &gCollision_debug_wall_normal);
    side = Dot3(&rel, &gCollision_debug_wall_right);
    up = rel.v[1];
    if (fabsf(into) > 4.f || fabsf(side) > gCollision_debug_half_w + 3.f || fabsf(up) > gCollision_debug_half_h + 3.f) {
        return;
    }
    face = &gFace_list__car[pObject->box_face_end];
    memset(face, 0, sizeof(*face));
    face->normal = gCollision_debug_wall_normal;
    face->d = Dot3(&gCollision_debug_wall_normal, &gCollision_debug_wall_point);
    face->g = 0x4344;
    pObject->box_face_end++;
}

static void AddBox(int* tri, tPhysics_object* object) {
    br_vector3 corner[8];
    int i;

    for (i = 0; i < 8; i++) {
        br_vector3 local;

        local.v[0] = (i & 4) ? object->bb1.max.v[0] : object->bb1.min.v[0];
        local.v[1] = (i & 2) ? object->bb1.max.v[1] : object->bb1.min.v[1];
        local.v[2] = (i & 1) ? object->bb1.max.v[2] : object->bb1.min.v[2];
        BrMatrix34ApplyP(&corner[i], &local, &object->actor->t.t.mat);
    }
    for (i = 0; i < 12; i++) {
        AddEdge(tri, &corner[kBox_edge[i][0]], &corner[kBox_edge[i][1]]);
    }
}

void C2_HOOK_FASTCALL CollisionDebug_Draw(void) {
    br_vector3 a;
    br_vector3 b;
    br_vector3 zero;
    int i;
    int tri;
    int n;
    int f12_down;
    static int f12_was_down;
    static int live_tris;

    f12_down = gKey_array[COLLISION_DEBUG_F12_KEY] != 0 && gKey_array[COLLISION_DEBUG_F12_KEY] == gKey_poll_counter;
    if (f12_down && !f12_was_down) {
        CollisionDebug_Toggle();
    }
    f12_was_down = f12_down;
    n = gNum_active_cars;
    if (n > COLLISION_DEBUG_MAX_CARS) {
        n = COLLISION_DEBUG_MAX_CARS;
    }
    EnsureModel(n * 12 * 4 + COLLISION_DEBUG_EXTRA_EDGES * 4);
    if (gCollision_debug_model == NULL) {
        return;
    }
    BrVector3SetFloat(&zero, 0.f, 0.f, 0.f);
    tri = 0;
    /* The car boxes are part of the F12 overlay too: drawing them while it is off
     * left a black wire cage around every car whose body is smaller than its box. */
    for (i = 0; gCollision_debug_on && i < n; i++) {
        tCar_spec* car;
        tPhysics_object* object;

        car = gActive_car_list[i];
        if (car == NULL) {
            continue;
        }
        object = car->collision_info;
        if (object == NULL || object->actor == NULL) {
            continue;
        }
        AddBox(&tri, object);
    }
    if (gCollision_debug_on && gCollision_debug_wall) {
        br_vector3 quad[4];
        static const int kQuad[4][2] = { { 0, 1 }, { 1, 3 }, { 3, 2 }, { 2, 0 } };
        int s;
        int h;

        s = 0;
        for (h = 0; h < 2; h++) {
            int w;

            for (w = 0; w < 2; w++) {
                float ry;
                float rx;

                rx = (w == 0) ? -gCollision_debug_half_w : gCollision_debug_half_w;
                ry = (h == 0) ? -gCollision_debug_half_h : gCollision_debug_half_h;
                quad[s].v[0] = gCollision_debug_wall_point.v[0] + gCollision_debug_wall_right.v[0] * rx;
                quad[s].v[1] = gCollision_debug_wall_point.v[1] + ry;
                quad[s].v[2] = gCollision_debug_wall_point.v[2] + gCollision_debug_wall_right.v[2] * rx;
                s++;
            }
        }
        for (i = 0; i < 4; i++) {
            AddEdge(&tri, &quad[kQuad[i][0]], &quad[kQuad[i][1]]);
        }
    }
    if (gCollision_debug_on) {
        for (i = 0; i < 8; i++) {
            if (i < gCollision_debug_contacts) {
                a = gCollision_debug_point[i];
                b.v[0] = a.v[0] + gCollision_debug_normal[i].v[0] * 1.5f;
                b.v[1] = a.v[1] + gCollision_debug_normal[i].v[1] * 1.5f;
                b.v[2] = a.v[2] + gCollision_debug_normal[i].v[2] * 1.5f;
                AddEdge(&tri, &a, &b);
            } else {
                AddEdge(&tri, &zero, &zero);
            }
        }
    }
    {
        int drawn;

        drawn = tri;
        while (tri < live_tris) {
            SetTri(tri, &zero, &zero, &zero);
            tri += 1;
        }
        live_tris = drawn;
    }
    if (live_tris == 0) {
        return;
    }
    BrModelUpdate(gCollision_debug_model, BR_MODU_VERTEX_POSITIONS | BR_MODU_VERTEX_COLOURS);
    BrZbsSceneRenderAdd(gCollision_debug_actor);
}

void C2_HOOK_FASTCALL CollisionDebug_DrawText(void) {
    char line[128];

    if (!gCollision_debug_on || gProgram_state.current_car.collision_info == NULL) {
        return;
    }
    sprintf(line, "collision debug  %s  contacts %d", gCollision_debug_wall ? "test wall ahead" : "no wall", gCollision_debug_contacts);
    PolyFontText(line, 8, 8, kPolyfont_ingame_tiny_yellow, eJust_left, 1);
    if (gCollision_debug_contacts > 0) {
        sprintf(line, "n %.2f %.2f %.2f  J %.2f  depth %.2f",
            gCollision_debug_normal[0].v[0], gCollision_debug_normal[0].v[1], gCollision_debug_normal[0].v[2],
            gCollision_debug_impulse[0], gCollision_debug_depth[0]);
        PolyFontText(line, 8, 22, kPolyfont_ingame_tiny_yellow, eJust_left, 1);
    }
}
