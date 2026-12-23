/* Fire and car lights: see lights.h and MOD.md. */
#include "lights/lights.h"

#include "mods.h"

#include "c2_fn.h"
#include "car.h"
#include "carpocalypse2_macros.h"
#include "errors.h"
#include "explosions.h"
#include "globvars.h"
#include "powerups.h"
#include "smash.h"
#include "spark.h"
#include "utility.h"

#include "brender/brender.h"

#include <ctype.h>
#include <math.h>
#include <string.h>

int gFire_lights_on;
int gCar_lights_on;

void C2_HOOK_FASTCALL Lights_RendererOpens(void) {
    gFire_lights_on = Mods_SwitchedOn("C2_FIRE_LIGHT");
    gCar_lights_on = Mods_SwitchedOn("C2_CAR_LIGHTS");
    dr_dprintf("Fire lights %s (C2_FIRE_LIGHT), car lights %s (C2_CAR_LIGHTS)", gFire_lights_on ? "on" : "off", gCar_lights_on ? "on" : "off");
}

/* Wraps the original (0x004eaaf0), which moves the explosion sprites once per race frame: the lights follow what it
 * shows this frame. */
void C2_HOOK_FASTCALL MungeExplosions(void) {
    MungeExplosions__original();
    UpdateFireLights();
    UpdateCarLights();
}

static br_actor* gFire_lights[C2_FIRE_LIGHT_POOL];

int C2_HOOK_FASTCALL SelectFireLights(const tFire_light_candidate* pFires, int pCount, const br_vector3* pEye, int pMax, int* pOut) {
    int picked = 0;
    int i;
    int j;

    for (i = 0; i < pCount; i++) {
        br_vector3 d;
        float dist;

        if (!(pFires[i].strength > 0.f)) {
            continue;
        }
        BrVector3Sub(&d, &pFires[i].pos, pEye);
        dist = BrVector3LengthSquared(&d);
        /* Insertion into the nearest-first list; a fire farther than all pMax kept ones is dropped. */
        for (j = picked; j > 0; j--) {
            br_vector3 e;
            BrVector3Sub(&e, &pFires[pOut[j - 1]].pos, pEye);
            if (BrVector3LengthSquared(&e) <= dist) {
                break;
            }
            if (j < pMax) {
                pOut[j] = pOut[j - 1];
            }
        }
        if (j < pMax) {
            pOut[j] = i;
            if (picked < pMax) {
                picked++;
            }
        }
    }
    return picked;
}

void C2_HOOK_FASTCALL UpdateFireLights(void) {
    tFire_light_candidate fires[CARPOCALYPSE2_ASIZE(gExplosions) + CARPOCALYPSE2_ASIZE(gSmoke_column)];
    int is_explosion[CARPOCALYPSE2_ASIZE(fires)];
    int chosen[C2_FIRE_LIGHT_POOL];
    int count = 0;
    int picked = 0;
    int i;
    tU32 now;
    br_vector3 eye;

    if (gFire_lights_on) {
        now = GetTotalTime();
        for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gExplosions); i++) {
            const tExplosion* explosion = &gExplosions[i];
            tU32 length;

            if (explosion->start == 0 || explosion->finished || explosion->field_0xb == C2_EXPLOSION_LIGHT_NONE || explosion->actor == NULL || explosion->actor->parent == NULL ||
                now < explosion->start) {
                continue;
            }
            length = explosion->period * explosion->count_frames;
            fires[count].pos = explosion->actor->t.t.translate.t;
            /* Brightest at the bang, fading out with the animation. */
            fires[count].strength = length != 0 ? 1.f - (float)(now - explosion->start) / (float)length : 0.f;
            is_explosion[count] = explosion->field_0xb == C2_EXPLOSION_LIGHT_COLD ? 2 : 1; /* 2: cold light */
            count++;
        }
        for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gSmoke_column); i++) {
            br_actor* flame = gSmoke_column[i].flame_actor;

            /* The flame actor is in the world only while the column burns (CreateSmokeColumn). */
            if (flame == NULL || flame->parent == NULL) {
                continue;
            }
            BrVector3Set(&fires[count].pos, flame->t.t.mat.m[3][0], flame->t.t.mat.m[3][1], flame->t.t.mat.m[3][2]);
            /* A steady fire, flickering a little so the glow looks alive. */
            fires[count].strength = 0.55f + 0.1f * (float)((now / 70u + (tU32)i * 37u) % 4u) / 3.f;
            is_explosion[count] = 0;
            count++;
        }
        BrVector3Set(&eye, gCamera_to_world.m[3][0], gCamera_to_world.m[3][1], gCamera_to_world.m[3][2]);
        picked = SelectFireLights(fires, count, &eye, C2_FIRE_LIGHT_POOL, chosen);
    }

    for (i = 0; i < C2_FIRE_LIGHT_POOL; i++) {
        br_actor* light = gFire_lights[i];

        if (i >= picked) {
            if (light != NULL && light->parent != NULL) {
                BrActorRemove(light);
            }
            continue;
        }
        if (light == NULL) {
            /* Enabled once and kept enabled: a light outside the world is skipped by BrSetupLights. */
            light = gFire_lights[i] = BrActorAllocate(BR_ACTOR_LIGHT, NULL);
            BrLightEnable(light);
        }
        {
            br_light* data = light->type_data;
            const tFire_light_candidate* fire = &fires[chosen[i]];
            /* Explosions hold full brightness for the first third of their animation, then fade. */
            float s = is_explosion[chosen[i]] ? fire->strength * 1.5f : fire->strength;
            /* The shader lights per pixel with a gain of 1.5 (fireGlow): a full-strength explosion at 75%
             * floods its surroundings without turning them white. */
            float tint = is_explosion[chosen[i]] ? 0.75f : 1.f;
            int cold = is_explosion[chosen[i]] == 2;
            /* Explosions reach further than a burning wreck. Radii in world units (the commonrend
             * shader: full strength inside attenuation_c, linear fade to zero at attenuation_q). */
            float outer = cold ? 6.f : is_explosion[chosen[i]] ? 10.f : 5.f;
            float inner = cold ? 1.5f : is_explosion[chosen[i]] ? 2.f : 1.f;

            if (cold) {
                /* The pickup burst is a short pulse: bright only at the start, gone by mid-animation, and
                 * weaker than a fire at its peak. */
                float f = fire->strength;
                s = 0.6f * f * f * f * f;
            }

            data->type = BR_LIGHT_POINT;
            if (s > 1.f)
                s = 1.f;
            /* Fire is warm orange; the pickup burst a cold blue-white, about 9000 K. */
            data->colour = cold ? BR_COLOUR_RGB((int)(200.f * s * tint), (int)(220.f * s * tint), (int)(255.f * s * tint))
                                : BR_COLOUR_RGB((int)(255.f * s * tint), (int)(150.f * s * tint), (int)(60.f * s * tint));
            data->attenuation_c = inner;
            data->attenuation_l = 1.f / (outer - inner);
            data->attenuation_q = outer;
            BrMatrix34Translate(&light->t.t.mat, fire->pos.v[0], fire->pos.v[1], fire->pos.v[2]);
        }
        if (light->parent == NULL) {
            BrActorAdd(gNon_track_actor, light);
        }
    }
}

extern tExplosion_animation gPed_large_blood_cloud;           /* pedestrn.c */
extern tExplosion_animation gPed_medium_blood_cloud;          /* pedestrn.c */
extern tExplosion_animation gPed_explosion_small_blood_cloud; /* pedestrn.c */

int C2_HOOK_FASTCALL IsBloodExplosion(const tExplosion_animation* pAnimation) {
    return pAnimation == &gPed_large_blood_cloud || pAnimation == &gPed_medium_blood_cloud ||
        pAnimation == &gPed_explosion_small_blood_cloud;
}

int C2_HOOK_FASTCALL ExplosionLightKind(const tExplosion_animation* pAnimation) {
    if (IsBloodExplosion(pAnimation)) {
        return C2_EXPLOSION_LIGHT_NONE;
    }
    /* The pickup burst the track file stores on the powerup smashable (SmashCollectible, smashing.c). */
    if (pAnimation == &gPowerup_pickup_smashable.mode_data.shrapnel.connotations.special_effects.explosion_animation) {
        return C2_EXPLOSION_LIGHT_COLD;
    }
    return C2_EXPLOSION_LIGHT_FIRE;
}

void C2_HOOK_FASTCALL Lights_MarkExplosion(tExplosion* pSlot, const tExplosion_animation* pAnimation) {
    pSlot->field_0xb = (tU8)ExplosionLightKind(pAnimation);
}

static br_actor* gCar_lights[2 * C2_CAR_LIGHT_CARS];

int C2_HOOK_FASTCALL IsCarLightMaterialName(const char* pName) {
    static const char* const marks[] = { "lit", "light", "tail", "brake" }; /* "lite" is covered by "lit" */
    char lower[64];
    size_t i;

    if (pName == NULL) {
        return 0;
    }
    for (i = 0; i + 1 < sizeof(lower) && pName[i] != '\0'; i++) {
        lower[i] = (char)tolower((unsigned char)pName[i]);
    }
    lower[i] = '\0';
    for (i = 0; i < CARPOCALYPSE2_ASIZE(marks); i++) {
        if (strstr(lower, marks[i]) != NULL) {
            return 1;
        }
    }
    return 0;
}

int C2_HOOK_FASTCALL CarLightSpotsFromPoints(const br_vector3* pPoints, int pCount, float pMid_z, float pLength, br_vector3* pFront, br_vector3* pRear) {
    float min_z = 1e30f, max_z = -1e30f;
    float sum[2][3] = { { 0.f } };
    int n[2] = { 0, 0 };
    int i, k;

    for (i = 0; i < pCount; i++) {
        if (pPoints[i].v[2] < min_z)
            min_z = pPoints[i].v[2];
        if (pPoints[i].v[2] > max_z)
            max_z = pPoints[i].v[2];
    }
    for (i = 0; i < pCount; i++) {
        float z = pPoints[i].v[2];
        int side;

        /* Only the frontmost / rearmost lamps: a lamp-named face mid-car must not drag the light inward. */
        if (z < pMid_z && z <= min_z + 0.15f * pLength) {
            side = 0; /* cars face -z */
        } else if (z > pMid_z && z >= max_z - 0.15f * pLength) {
            side = 1;
        } else {
            continue;
        }
        for (k = 0; k < 3; k++) {
            sum[side][k] += pPoints[i].v[k];
        }
        n[side]++;
    }
    if (n[0] != 0) {
        BrVector3Set(pFront, sum[0][0] / n[0], sum[0][1] / n[0], sum[0][2] / n[0]);
    }
    if (n[1] != 0) {
        BrVector3Set(pRear, sum[1][0] / n[1], sum[1][1] / n[1], sum[1][2] / n[1]);
    }
    return (n[0] != 0 ? 1 : 0) | (n[1] != 0 ? 2 : 0);
}

/* Appends the centres of pActor's lamp faces (IsCarLightMaterialName), and of its children's, to pPoints
 * in pRoot's space. */
static void GatherCarLampPoints(br_actor* pActor, br_actor* pRoot, br_vector3* pPoints, int pMax, int* pCount) {
    br_actor* child;

    if (pActor->type == BR_ACTOR_MODEL && pActor->model != NULL && pActor->model->faces != NULL && pActor->model->vertices != NULL) {
        const br_model* model = pActor->model;
        br_matrix34 to_root;
        int i, k;

        BrActorToActorMatrix34(&to_root, pActor, pRoot);
        for (i = 0; i < model->nfaces && *pCount < pMax; i++) {
            const br_face* face = &model->faces[i];
            br_vector3 c;

            if (face->material == NULL || !IsCarLightMaterialName(face->material->identifier)) {
                continue;
            }
            BrVector3Set(&c, 0.f, 0.f, 0.f);
            for (k = 0; k < 3; k++) {
                BrVector3Accumulate(&c, &model->vertices[face->vertices[k]].p);
            }
            BrVector3Scale(&c, &c, 1.f / 3.f);
            BrMatrix34ApplyP(&pPoints[*pCount], &c, &to_root);
            (*pCount)++;
        }
    }
    for (child = pActor->children; child != NULL; child = child->next) {
        GatherCarLampPoints(child, pRoot, pPoints, pMax, pCount);
    }
}

void C2_HOOK_FASTCALL CarHeadlightFrame(const br_vector3* pPos, br_matrix34* pOut) {
    float t = 8.f * 3.14159265f / 180.f;
    float s = sinf(t), c = cosf(t);

    /* Rows: x, y, z axes and position. The spot shines down -z = (0, -sin, -cos): forward, a bit down. */
    BrVector3Set((br_vector3*)pOut->m[0], 1.f, 0.f, 0.f);
    BrVector3Set((br_vector3*)pOut->m[1], 0.f, c, -s);
    BrVector3Set((br_vector3*)pOut->m[2], 0.f, s, c);
    BrVector3Copy((br_vector3*)pOut->m[3], pPos);
}

/* Lamp spots of the cars seen so far, in each car_model_actor's space: found once per car, since a scan
 * walks every face of every part. A part knocked off later keeps its lamp's light: a shortcut. */
typedef struct tCar_light_spots {
    const br_actor* root;
    int mask;
    br_vector3 front;
    br_vector3 rear;
} tCar_light_spots;

static tCar_light_spots gCar_light_spots[32];
static int gNext_car_light_spots;

static const tCar_light_spots* CarLightSpots(br_actor* pRoot) {
    static br_vector3 points[1024];
    const br_bounds3* b = &pRoot->model->bounds;
    tCar_light_spots* e;
    int count = 0;
    int i;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gCar_light_spots); i++) {
        if (gCar_light_spots[i].root == pRoot) {
            return &gCar_light_spots[i];
        }
    }
    e = &gCar_light_spots[gNext_car_light_spots];
    gNext_car_light_spots = (gNext_car_light_spots + 1) % (int)CARPOCALYPSE2_ASIZE(gCar_light_spots);
    e->root = pRoot;
    GatherCarLampPoints(pRoot, pRoot, points, (int)CARPOCALYPSE2_ASIZE(points), &count);
    e->mask = CarLightSpotsFromPoints(points, count, (b->min.v[2] + b->max.v[2]) * 0.5f, b->max.v[2] - b->min.v[2], &e->front, &e->rear);
    if (!(e->mask & 2)) {
        /* Rear lamps painted into the body texture (the Eagle, among others): brake glow from the middle of
         * the rear face, 45% up. Headlights get no such stand-in: some cars really have none. */
        BrVector3Set(&e->rear, (b->min.v[0] + b->max.v[0]) * 0.5f, b->min.v[1] + 0.45f * (b->max.v[1] - b->min.v[1]), b->max.v[2]);
        e->mask |= 2;
    }
    return e;
}

/* Returns car-light pool slot pIndex, allocated and enabled on first use, in the world under gNon_track_actor. */
static br_actor* CarLightActor(int pIndex) {
    br_actor* light = gCar_lights[pIndex];

    if (light == NULL) {
        light = gCar_lights[pIndex] = BrActorAllocate(BR_ACTOR_LIGHT, NULL);
        BrLightEnable(light); /* kept enabled: a light outside the world is skipped by BrSetupLights */
    }
    if (light->parent == NULL) {
        BrActorAdd(gNon_track_actor, light);
    }
    return light;
}

void C2_HOOK_FASTCALL UpdateCarLights(void) {
    tFire_light_candidate cars[CARPOCALYPSE2_ASIZE(gActive_car_list)];
    tCar_spec* specs[CARPOCALYPSE2_ASIZE(gActive_car_list)];
    int chosen[C2_CAR_LIGHT_CARS];
    int used[2 * C2_CAR_LIGHT_CARS] = { 0 };
    int count = 0;
    int picked = 0;
    int i;

    if (gCar_lights_on) {
        br_vector3 eye;

        for (i = 0; i < gNum_active_cars && count < (int)CARPOCALYPSE2_ASIZE(cars); i++) {
            tCar_spec* car = gActive_car_list[i];

            if (car == NULL || car->knackered || car->car_master_actor == NULL || car->car_master_actor->parent == NULL ||
                car->car_master_actor->render_style == BR_RSTYLE_NONE || car->car_model_actor == NULL ||
                car->car_model_actor->model == NULL) {
                continue;
            }
            BrVector3Set(&cars[count].pos, car->car_master_actor->t.t.mat.m[3][0], car->car_master_actor->t.t.mat.m[3][1],
                car->car_master_actor->t.t.mat.m[3][2]);
            cars[count].strength = 1.f;
            specs[count] = car;
            count++;
        }
        BrVector3Set(&eye, gCamera_to_world.m[3][0], gCamera_to_world.m[3][1], gCamera_to_world.m[3][2]);
        picked = SelectFireLights(cars, count, &eye, C2_CAR_LIGHT_CARS, chosen);
    }

    for (i = 0; i < picked; i++) {
        tCar_spec* car = specs[chosen[i]];
        const br_model* model = car->car_model_actor->model;
        const tCar_light_spots* spots = CarLightSpots(car->car_model_actor);
        float length = model->bounds.max.v[2] - model->bounds.min.v[2];
        br_matrix34 model_to_world, local;
        br_actor* light;
        br_light* data;

        /* The lamp spots are in car_model_actor's space. */
        BrActorToActorMatrix34(&model_to_world, car->car_model_actor, gNon_track_actor);

        /* Headlights: one faint warm-white spot from the front lamps. Every track is daylit (all share the
         * same GLOBAL LIGHTING data), so the beam stays barely visible. A car without front lamps gets none. */
        if (spots->mask & 1) {
            light = CarLightActor(2 * i);
            data = light->type_data;
            CarHeadlightFrame(&spots->front, &local);
            BrMatrix34Mul(&light->t.t.mat, &local, &model_to_world);
            data->type = BR_LIGHT_SPOT;
            data->colour = BR_COLOUR_RGB(36, 34, 28);
            data->cone_inner = BR_ANGLE_DEG(14);
            data->cone_outer = BR_ANGLE_DEG(28);
            data->attenuation_c = 0.1f * length;
            data->attenuation_q = 6.f * length;
            data->attenuation_l = 1.f / (data->attenuation_q - data->attenuation_c);
            used[2 * i] = 1;
        }

        /* Brake lights: red glow just behind the rear lamps while the car brakes. */
        if ((spots->mask & 2) && car->brake_force > 0.f) {
            br_vector3 p, w;

            light = CarLightActor(2 * i + 1);
            data = light->type_data;
            p = spots->rear;
            p.v[2] += 0.05f * length;
            BrMatrix34ApplyP(&w, &p, &model_to_world);
            BrMatrix34Translate(&light->t.t.mat, w.v[0], w.v[1], w.v[2]);
            data->type = BR_LIGHT_POINT;
            data->colour = BR_COLOUR_RGB(150, 12, 6);
            data->attenuation_c = 0.1f * length;
            data->attenuation_q = 0.8f * length;
            data->attenuation_l = 1.f / (data->attenuation_q - data->attenuation_c);
            used[2 * i + 1] = 1;
        }
    }
    for (i = 0; i < 2 * C2_CAR_LIGHT_CARS; i++) {
        if (!used[i] && gCar_lights[i] != NULL && gCar_lights[i]->parent != NULL) {
            BrActorRemove(gCar_lights[i]);
        }
    }
}
