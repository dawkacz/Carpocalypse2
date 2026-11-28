/* TEMP DEBUG: in-game launch detector for the player's car.
 * C2_LAUNCH_LOG=1: every physics tick, compare the player car's velocity / spin / kinetic energy
 * before and after the collision pass. When the energy jumps (a launch), write that tick's and the
 * previous tick's solver rows for the car (contacts, solver input b, impulse a before and after
 * the game's process_forces callback) to c2_launch.log. Remove with its three hook calls. */
#include "launch_probe.h"

#include "globvars.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 48

typedef struct {
    int solve;
    int stage; /* 0 after the solve, 1 after process_forces */
    int type;
    br_vector3 normal;
    br_vector3 r1;
    br_vector3 r2;
    br_vector3 n2;
    float depth;
    float b;
    float a;
    int player_is_object2;
    void* partner;
    void* face;
} tRow;

typedef struct {
    const char* phase;
    int solve;
    br_vector3 v, w, rw;
    int disable_move_rotate;
    int in_group;
} tPhase;

#define MAX_PHASES 256

typedef struct {
    unsigned tick;
    int nphases;
    tPhase phases[MAX_PHASES];
    br_vector3 v0, w0, v1, w1, pos;
    double e0, e1;
    int solves;
    int nrows;
    tRow rows[MAX_ROWS];
    int children;
    int has_group;
} tTick;

static int gEnabled = -1;
static FILE* gLog;
static tTick gTicks[2];
static int gCur;
static int gLaunches;

static tPhysics_object* Player(void) {
    return gProgram_state.current_car.collision_info;
}

static double Energy(tPhysics_object* o) {
    return .5 * o->M * BrVector3Dot(&o->v, &o->v)
        + .5 * (o->I.v[0] * o->omega.v[0] * o->omega.v[0] + o->I.v[1] * o->omega.v[1] * o->omega.v[1]
               + o->I.v[2] * o->omega.v[2] * o->omega.v[2]);
}

static int Enabled(void) {
    if (gEnabled < 0) {
        gEnabled = getenv("C2_LAUNCH_LOG") != NULL;
        if (gEnabled) {
            gLog = fopen("c2_launch.log", "w");
            gEnabled = gLog != NULL;
        }
    }
    return gEnabled;
}

void LaunchProbe_TickBegin(unsigned pTick) {
    tPhysics_object* p;
    tPhysics_object* c;
    tTick* t;
    if (!Enabled() || (p = Player()) == NULL) {
        return;
    }
    gCur ^= 1;
    t = &gTicks[gCur];
    memset(t, 0, sizeof(*t));
    t->tick = pTick;
    t->v0 = p->v;
    t->w0 = p->omega;
    t->e0 = Energy(p);
    for (c = p->child; c != NULL; c = c->next) {
        t->children++;
    }
    t->has_group = p->field_0x218 != NULL;
}

void LaunchProbe_Solve(int pStage, tCollision_contact* pContacts, int pTotal, const float* pB, const float* pA) {
    tPhysics_object* p;
    tTick* t;
    int i;
    if (!Enabled() || (p = Player()) == NULL) {
        return;
    }
    t = &gTicks[gCur];
    if (pStage == 0) {
        t->solves++;
    }
    for (i = 0; i < pTotal && t->nrows < MAX_ROWS; i++) {
        tCollision_contact* c = &pContacts[i];
        tRow* r;
        if (c->object1 != p && c->object2 != p) {
            continue;
        }
        r = &t->rows[t->nrows++];
        r->solve = t->solves;
        r->stage = pStage;
        r->type = c->type;
        r->normal = c->normal;
        r->r1 = c->r1;
        r->r2 = c->r2;
        r->n2 = c->field_0x38;
        r->depth = c->impulse;
        r->b = pB != NULL ? pB[i] : 0.f;
        r->a = pA[i];
        r->player_is_object2 = c->object2 == p;
        r->partner = c->object1 == p ? (void*)c->object2 : (void*)c->object1;
        r->face = c->field_0xc;
    }
}

void LaunchProbe_Phase(const char* pPhase) {
    LaunchProbe_PhaseInGroup(pPhase, NULL);
}

void LaunchProbe_PhaseInGroup(const char* pPhase, tPhysics_object* pGroup) {
    tPhysics_object* o;
    tPhysics_object* p;
    tTick* t;
    tPhase* ph;
    if (!Enabled() || (p = Player()) == NULL) {
        return;
    }
    t = &gTicks[gCur];
    if (t->nphases >= MAX_PHASES) {
        return;
    }
    ph = &t->phases[t->nphases++];
    ph->phase = pPhase;
    ph->solve = t->solves;
    ph->v = p->v;
    ph->w = p->omega;
    ph->rw = p->rotate_omega;
    ph->disable_move_rotate = p->disable_move_rotate;
    ph->in_group = -1;
    if (pGroup != NULL) {
        int guard = 0;
        ph->in_group = 0;
        o = pGroup;
        do {
            if (o == p) {
                ph->in_group = 1;
            }
            o = o->field183_0x1d8;
        } while (o != NULL && o != pGroup && ++guard < 200);
    }
}

static void Dump(const tTick* t, const char* label) {
    int i;
    fprintf(gLog, "  %s tick %u: v (%.3f %.3f %.3f) -> (%.3f %.3f %.3f)  w (%.2f %.2f %.2f) -> (%.2f %.2f %.2f)  E %.3f -> %.3f  solves %d children %d group %d pos (%.2f %.2f %.2f)\n",
        label, t->tick, t->v0.v[0], t->v0.v[1], t->v0.v[2], t->v1.v[0], t->v1.v[1], t->v1.v[2],
        t->w0.v[0], t->w0.v[1], t->w0.v[2], t->w1.v[0], t->w1.v[1], t->w1.v[2], t->e0, t->e1, t->solves,
        t->children, t->has_group, t->pos.v[0], t->pos.v[1], t->pos.v[2]);
    for (i = 0; i < t->nphases; i++) {
        const tPhase* ph = &t->phases[i];
        /* only phases where the car's motion changed */
        if (i > 0 && memcmp(&ph->v, &t->phases[i - 1].v, sizeof(br_vector3)) == 0 && memcmp(&ph->w, &t->phases[i - 1].w, sizeof(br_vector3)) == 0
            && memcmp(&ph->rw, &t->phases[i - 1].rw, sizeof(br_vector3)) == 0 && ph->in_group < 0) {
            continue;
        }
        fprintf(gLog, "    phase solve %2d %-28s v (%.3f %.3f %.3f) w (%.3f %.3f %.3f) rotate_w (%.3f %.3f %.3f) dmr %d in_group %d\n", ph->solve, ph->phase,
            ph->v.v[0], ph->v.v[1], ph->v.v[2], ph->w.v[0], ph->w.v[1], ph->w.v[2], ph->rw.v[0], ph->rw.v[1], ph->rw.v[2],
            ph->disable_move_rotate, ph->in_group);
    }
    for (i = 0; i < t->nrows; i++) {
        const tRow* r = &t->rows[i];
        fprintf(gLog, "    solve %d %s type %2d n (%.3f %.3f %.3f) r1 (%.3f %.3f %.3f) r2 (%.3f %.3f %.3f) n2 (%.3f %.3f %.3f) depth %.4f b %9.4f a %9.4f %s partner %p face %p\n",
            r->solve, r->stage ? "after forces" : "solved      ", r->type, r->normal.v[0], r->normal.v[1], r->normal.v[2],
            r->r1.v[0], r->r1.v[1], r->r1.v[2], r->r2.v[0], r->r2.v[1], r->r2.v[2], r->n2.v[0], r->n2.v[1], r->n2.v[2], r->depth, r->b, r->a, r->player_is_object2 ? "(player is object2)" : "",
            r->partner, r->face);
    }
}

void LaunchProbe_TickEnd(void) {
    tPhysics_object* p;
    tTick* t;
    double dv, dw;
    if (!Enabled() || (p = Player()) == NULL) {
        return;
    }
    t = &gTicks[gCur];
    t->v1 = p->v;
    t->w1 = p->omega;
    t->e1 = Energy(p);
    t->pos = *(br_vector3*)p->actor->t.t.mat.m[3];
    dv = sqrt((t->v1.v[0] - t->v0.v[0]) * (t->v1.v[0] - t->v0.v[0]) + (t->v1.v[1] - t->v0.v[1]) * (t->v1.v[1] - t->v0.v[1])
        + (t->v1.v[2] - t->v0.v[2]) * (t->v1.v[2] - t->v0.v[2]));
    dw = sqrt((t->w1.v[0] - t->w0.v[0]) * (t->w1.v[0] - t->w0.v[0]) + (t->w1.v[1] - t->w0.v[1]) * (t->w1.v[1] - t->w0.v[1])
        + (t->w1.v[2] - t->w0.v[2]) * (t->w1.v[2] - t->w0.v[2]));
    /* a launch: energy grows by more than gravity or the engine can add in one 40 ms tick */
    if ((t->e1 > t->e0 * 1.3 + 0.5 * p->M) || dw > 8. || (t->v1.v[1] - t->v0.v[1]) > 1.0 || getenv("C2_LAUNCH_ALL") != NULL) {
        if (++gLaunches <= 60) {
            fprintf(gLog, "LAUNCH %d: |dv| %.3f |dw| %.3f dvy %.3f mass %.3f\n", gLaunches, dv, dw, t->v1.v[1] - t->v0.v[1], p->M);
            Dump(&gTicks[gCur ^ 1], "previous");
            Dump(t, "this    ");
            fflush(gLog);
        }
    }
}
