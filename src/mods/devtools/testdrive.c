/*
 * Test-drive autopilot and handling telemetry: see testdrive.h for the
 * environment variables and the manoeuvres.
 */
#include "testdrive.h"

#include "c2_fn.h"
#include "camera.h"
#include "controls.h"
#include "globvars.h"
#include "graphics.h"
#include "physics.h"
#include "utility.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Model units (car files, actor positions, collision_info->v per second) are
 * 6.9 m; CalcForce works in metres (see ReadMechanics). */
#define TD_WORLD_SCALE 6.9f

/* Launch: accelerate until either limit, then brake. The synthetic track's
 * start straight is about 117 m from the grid to its first bend, so the
 * distance cap leaves room to stop. */
#define TD_LAUNCH_MAX_SPEED_MS 30.f
#define TD_LAUNCH_MAX_DIST_M 60.f
#define TD_LAUNCH_MAX_TIME_S 12.f
#define TD_LAUNCH_STOPPED_MS 0.5f
/* Circle: full left lock while a speed target ramps up from
 * TD_CIRCLE_V0_MS at TD_CIRCLE_RAMP_MS2, so the lateral acceleration climbs
 * slowly enough to stay quasi-steady. It ends once the car has slid out to
 * TD_CIRCLE_SLIDE times the full-lock radius from the circle's centre (the
 * front tyres gave up), when it spins, or after TD_CIRCLE_TIME_S. Turning
 * left from the synthetic track's grid keeps even the lorry's circle on the
 * flat grid and kerb, clear of the poles and bins along the straight. */
#define TD_CIRCLE_V0_MS 2.f
#define TD_CIRCLE_RAMP_MS2 0.4f
#define TD_CIRCLE_SLIDE 1.4f
#define TD_CIRCLE_TIME_S 35.f
/* Throttle gain on the speed error, pedal fraction per m/s. */
#define TD_CIRCLE_SPEED_GAIN 0.5f
/* Crash / ram: hit a wall or opponent hard enough to exercise damage programs.
 * Crash ends once any damage unit rises, or after a sharp speed loss following
 * a run-up; ram also accepts a lateral clip against the neighbour car. */
#define TD_CRASH_MAX_TIME_S 10.f
#define TD_CRASH_MIN_SPEED_MS 8.f
#define TD_CRASH_HIT_SPEED_MS 2.f
#define TD_CRASH_POST_HIT_S 1.5f
/* Bumps: cruise the verge long enough for the springs to cycle on the ripple. */
#define TD_BUMPS_MAX_TIME_S 8.f
#define TD_BUMPS_TARGET_MS 12.f
/* Wait this long after the race clock starts, so the car has settled on its
 * suspension before the first input. */
#define TD_SETTLE_S 0.5f
/* Full analogue pedal: CalcEngineForce scales joystick.acc by 1/54613, so
 * 65535 is the keyboard's 1.2 throttle factor. */
#define TD_FULL_PEDAL 65535

typedef enum {
    kTD_none,
    kTD_launch,
    kTD_circle,
    kTD_crash,
    kTD_ram,
    kTD_bumps
} tTD_manoeuvre;

typedef enum {
    kTD_phase_waiting,
    kTD_phase_settle,
    kTD_phase_accelerate,
    kTD_phase_brake,
    kTD_phase_done
} tTD_phase;

static struct {
    int initialised;
    tTD_manoeuvre manoeuvre;
    FILE* log;
    tTD_phase phase;
    tU32 phase_start;
    tU32 start;
    float heading0;
    br_vector3 pos0;
    br_vector3 centre; /* circle manoeuvre: centre of the full-lock circle (model units) */
    int damage0[12];
    int had_speed;
    int hit_seen;
    tU32 hit_time;
    int camera_forced;
} gTD;

float C2_HOOK_FASTCALL TestDrive_WrapAngle(float pAngle) {
    while (pAngle > (float)M_PI) {
        pAngle -= 2.f * (float)M_PI;
    }
    while (pAngle <= -(float)M_PI) {
        pAngle += 2.f * (float)M_PI;
    }
    return pAngle;
}

float C2_HOOK_FASTCALL TestDrive_HeadingHoldCurvature(float pHeading_error_rad, float pYaw_rate, float pSpeed_ms, float pMax_curvature) {
    float speed;
    float yaw_rate;
    float curvature;

    /* Command a yaw rate that removes the error with a ~0.7 s time constant,
     * damped by the yaw rate the car already has. Curvature is yaw rate over
     * speed; below walking pace the car barely turns, so the speed floor
     * keeps the command finite at the start. */
    yaw_rate = -1.5f * pHeading_error_rad - 0.3f * pYaw_rate;
    speed = pSpeed_ms < 2.f ? 2.f : pSpeed_ms;
    curvature = yaw_rate / speed;
    if (curvature > pMax_curvature) {
        curvature = pMax_curvature;
    }
    if (curvature < -pMax_curvature) {
        curvature = -pMax_curvature;
    }
    return curvature;
}

tS32 C2_HOOK_FASTCALL TestDrive_SteerStick(float pCurvature_fraction) {
    if (pCurvature_fraction <= 0.f) {
        return 0;
    }
    if (pCurvature_fraction >= 1.f) {
        return TD_FULL_PEDAL;
    }
    /* ControlCar squares the stick, so take the root to get a linear command. */
    return (tS32)(sqrtf(pCurvature_fraction) * 65536.f);
}

/* Heading of the car (radians, 0 = facing -z, positive = turned left), from
 * its actor matrix: the car's forward axis is -z in its own space. */
static float TD_Heading(const tCar_spec* pCar) {
    const br_matrix34* m;

    m = &pCar->car_master_actor->t.t.mat;
    return atan2f(m->m[2][0], m->m[2][2]);
}

static const char* TD_ManoeuvreName(tTD_manoeuvre pManoeuvre) {
    switch (pManoeuvre) {
    case kTD_launch:
        return "launch";
    case kTD_circle:
        return "circle";
    case kTD_crash:
        return "crash";
    case kTD_ram:
        return "ram";
    case kTD_bumps:
        return "bumps";
    default:
        return "none";
    }
}

static int TD_DamageSum(const tCar_spec* pCar) {
    int i;
    int sum;

    sum = 0;
    for (i = 0; i < 12; i++) {
        sum += pCar->damage_units[i].damage_level;
    }
    return sum;
}

static void TD_SnapshotDamage(const tCar_spec* pCar) {
    int i;

    for (i = 0; i < 12; i++) {
        gTD.damage0[i] = pCar->damage_units[i].damage_level;
    }
}

static int TD_DamageRose(const tCar_spec* pCar) {
    int i;

    for (i = 0; i < 12; i++) {
        if (pCar->damage_units[i].damage_level > gTD.damage0[i]) {
            return 1;
        }
    }
    return 0;
}

/* FNV-1a over pSize bytes, going on from pHash. */
static tU32 TD_Hash(tU32 pHash, const void* pData, size_t pSize) {
    const tU8* byte = pData;

    while (pSize-- > 0) {
        pHash = (pHash ^ *byte++) * 16777619u;
    }
    return pHash;
}

tU32 C2_HOOK_FASTCALL TestDrive_WorldChecksum(void) {
    extern int gPed_count;
    extern tPedestrian* gPedestrian_array;
    tPhysics_object* object;
    tU32 hash = 2166136261u;
    int i;

    for (object = PHILGetFirstObject(); object != NULL; object = PHILGetNextObject(object)) {
        if (object->actor != NULL) {
            hash = TD_Hash(hash, &object->actor->t.t.mat, sizeof(object->actor->t.t.mat));
        }
        hash = TD_Hash(hash, &object->v, sizeof(object->v));
        hash = TD_Hash(hash, &object->omega, sizeof(object->omega));
    }
    for (i = 0; i < gPed_count; i++) {
        hash = TD_Hash(hash, &gPedestrian_array[i].pos, sizeof(gPedestrian_array[i].pos));
        hash = TD_Hash(hash, &gPedestrian_array[i].hit_points, sizeof(gPedestrian_array[i].hit_points));
    }
    return hash;
}

static void TD_ForceInternalCamera(void) {
    const char* s;

    if (gTD.camera_forced) {
        return;
    }
    s = getenv("C2_CAMERA");
    if (s == NULL || strcmp(s, "internal") != 0) {
        return;
    }
    /* Internal is allowed in gameplay (gCamera_type_allowed_gameplay[8]);
     * SetCameraType also rematerialises the car for the car-mounted view. */
    SetCameraType(kActionReplayCameraMode_Internal);
    gCamera_type = kActionReplayCameraMode_Internal;
    gTD.camera_forced = 1;
}

static void TD_Init(void) {
    const char* s;

    gTD.initialised = 1;
    gTD.manoeuvre = kTD_none;
    s = getenv("C2_TESTDRIVE");
    if (s != NULL) {
        if (strcmp(s, "launch") == 0) {
            gTD.manoeuvre = kTD_launch;
        } else if (strcmp(s, "circle") == 0) {
            gTD.manoeuvre = kTD_circle;
        } else if (strcmp(s, "crash") == 0 || strcmp(s, "wall") == 0) {
            gTD.manoeuvre = kTD_crash;
        } else if (strcmp(s, "ram") == 0) {
            gTD.manoeuvre = kTD_ram;
        } else if (strcmp(s, "bumps") == 0) {
            gTD.manoeuvre = kTD_bumps;
        }
    }
    s = getenv("C2_TELEMETRY");
    if (s != NULL && s[0] != '\0') {
        gTD.log = fopen(s, "w");
        if (gTD.log != NULL) {
            fprintf(gTD.log, "# manoeuvre=%s\n", TD_ManoeuvreName(gTD.manoeuvre));
            fprintf(gTD.log, "t,phase,throttle,steer,gear,revs,target_revs,v_fwd,v_lat,yaw_rate,heading,"
                             "dist,x,z,acc_force,max_force_rear,max_force_front,mass,wheel_slip,wheels_on_ground,"
                             "curvature,maxcurve,traction_control,brake_force,"
                             "dmg_engine,dmg_transmission,dmg_driver,dmg_steering,"
                             "dmg_lf_brake,dmg_rf_brake,dmg_lr_brake,dmg_rr_brake,"
                             "dmg_lf_wheel,dmg_rf_wheel,dmg_lr_wheel,dmg_rr_wheel,"
                             "dmg_sum,last_impact,oldd0,oldd1,oldd2,oldd3,"
                             "susp_h_f,susp_h_r,ride_height,"
                             "cam_bump_x,cam_bump_y,cam_bump_z,cam_cock_x,cam_cock_y,cam_cock_z,"
                             "cam_world_x,cam_world_y,cam_world_z,camera_mode,world\n");
        }
    }
    gTD.phase = kTD_phase_waiting;
}

static void TD_SetPhase(tTD_phase pPhase, tU32 pNow) {
    gTD.phase = pPhase;
    gTD.phase_start = pNow;
}

void C2_HOOK_FASTCALL TestDrive_Poll(tCar_spec* pCar, tCar_controls* pKeys, tJoystick* pJoystick, tU32 pTime_difference) {
    tU32 now;
    float t_phase;
    float v_fwd;
    float v_lat;
    float yaw_rate;
    float heading;
    float dist;
    float throttle;
    float steer;
    const br_matrix34* m;
    int i;

    (void)pTime_difference;
    if (!gTD.initialised) {
        TD_Init();
    }
    if (gTD.manoeuvre == kTD_none && gTD.log == NULL) {
        return;
    }
    if (pCar == NULL || pCar->collision_info == NULL || pCar->car_master_actor == NULL) {
        return;
    }
    now = GetTotalTime();
    m = &pCar->car_master_actor->t.t.mat;
    /* velocity_car_space is model units per second in the car's frame
     * (forward = -z); omega is car-space rad/s (positive y = turning left). */
    v_fwd = -pCar->collision_info->velocity_car_space.v[2] * TD_WORLD_SCALE;
    v_lat = pCar->collision_info->velocity_car_space.v[0] * TD_WORLD_SCALE;
    yaw_rate = pCar->collision_info->omega.v[1];
    heading = TD_Heading(pCar);

    /* The race clock runs once the countdown is over. */
    if (gTD.phase == kTD_phase_waiting && !gWait_for_it && gCountdown == 0) {
        TD_SetPhase(kTD_phase_settle, now);
        gTD.start = now;
        TD_ForceInternalCamera();
    }
    if (gTD.phase == kTD_phase_settle && now - gTD.phase_start >= (tU32)(TD_SETTLE_S * 1000.f)) {
        gTD.heading0 = heading;
        gTD.pos0.v[0] = m->m[3][0];
        gTD.pos0.v[1] = m->m[3][1];
        gTD.pos0.v[2] = m->m[3][2];
        TD_SnapshotDamage(pCar);
        gTD.had_speed = 0;
        gTD.hit_seen = 0;
        gTD.hit_time = 0;
        /* The car's +x axis (m[0]) points right, so the centre of a left
         * turn is the full-lock radius (1 / maxcurve metres) to -x. */
        if (pCar->maxcurve > 0.f) {
            float r = 1.f / pCar->maxcurve / TD_WORLD_SCALE;

            gTD.centre.v[0] = m->m[3][0] - r * m->m[0][0];
            gTD.centre.v[1] = m->m[3][1];
            gTD.centre.v[2] = m->m[3][2] - r * m->m[0][2];
        }
        TD_SetPhase(kTD_phase_accelerate, now);
        gTD.start = now;
        TD_ForceInternalCamera();
    }
    t_phase = (now - gTD.phase_start) / 1000.f;
    dist = 0.f;
    if (gTD.phase >= kTD_phase_accelerate) {
        float dx = m->m[3][0] - gTD.pos0.v[0];
        float dz = m->m[3][2] - gTD.pos0.v[2];
        dist = sqrtf(dx * dx + dz * dz) * TD_WORLD_SCALE;
    }

    throttle = 0.f;
    steer = 0.f;
    if (gTD.manoeuvre != kTD_none && gTD.phase >= kTD_phase_accelerate && gTD.phase != kTD_phase_done) {
        float curvature = 0.f;

        /* The autopilot owns every pedal and the wheel: start from nothing so
         * a stray key on the test machine cannot leak in. */
        memset(pKeys, 0, sizeof(*pKeys));
        pJoystick->acc = -1;
        pJoystick->dec = -1;
        if (gTD.manoeuvre == kTD_launch) {
            if (gTD.phase == kTD_phase_accelerate) {
                throttle = 1.f;
                pKeys->acc = 1;
                if (v_fwd >= TD_LAUNCH_MAX_SPEED_MS || dist >= TD_LAUNCH_MAX_DIST_M || t_phase >= TD_LAUNCH_MAX_TIME_S) {
                    TD_SetPhase(kTD_phase_brake, now);
                }
            } else if (gTD.phase == kTD_phase_brake) {
                throttle = -1.f;
                pKeys->dec = 1;
                if (v_fwd <= TD_LAUNCH_STOPPED_MS || t_phase >= TD_LAUNCH_MAX_TIME_S) {
                    pKeys->dec = 0;
                    TD_SetPhase(kTD_phase_done, now);
                }
            }
            curvature = TestDrive_HeadingHoldCurvature(TestDrive_WrapAngle(heading - gTD.heading0), yaw_rate, v_fwd, pCar->maxcurve);
        } else if (gTD.manoeuvre == kTD_circle) {
            float target = TD_CIRCLE_V0_MS + TD_CIRCLE_RAMP_MS2 * t_phase;
            float dx = m->m[3][0] - gTD.centre.v[0];
            float dz = m->m[3][2] - gTD.centre.v[2];
            float radius = sqrtf(dx * dx + dz * dz) * TD_WORLD_SCALE;

            throttle = 0.3f + TD_CIRCLE_SPEED_GAIN * (target - v_fwd);
            if (throttle < 0.f) {
                throttle = 0.f;
            }
            if (throttle > 1.f) {
                throttle = 1.f;
            }
            /* A zero pedal still counts as "accelerating" in CalcEngineForce
             * (joystick.acc >= 0), which keeps the gear engaged. */
            pJoystick->acc = (tS32)(throttle * TD_FULL_PEDAL);
            curvature = pCar->maxcurve; /* full left lock */
            if (t_phase >= TD_CIRCLE_TIME_S
                || (pCar->maxcurve > 0.f && radius * pCar->maxcurve > TD_CIRCLE_SLIDE)
                || (fabsf(v_lat) > fabsf(v_fwd) && fabsf(v_lat) > 2.f)) {
                pJoystick->acc = -1;
                TD_SetPhase(kTD_phase_done, now);
            }
        } else if (gTD.manoeuvre == kTD_crash || gTD.manoeuvre == kTD_ram) {
            /* Full throttle holding the start heading. The playtest script aims
             * the grid: crash at the cliff/pines, ram yaw-90° at the neighbour
             * car one unit to -x. Car-car hits latch last_impact_location even
             * when PercentageChance skips the damage units. */
            throttle = 1.f;
            pKeys->acc = 1;
            curvature = TestDrive_HeadingHoldCurvature(TestDrive_WrapAngle(heading - gTD.heading0), yaw_rate, v_fwd, pCar->maxcurve);
            if (v_fwd >= TD_CRASH_MIN_SPEED_MS) {
                gTD.had_speed = 1;
            }
            if (!gTD.hit_seen
                && (TD_DamageRose(pCar)
                    || (gTD.had_speed && v_fwd <= TD_CRASH_HIT_SPEED_MS)
                    || (gTD.manoeuvre == kTD_ram && pCar->last_impact_location != eImpact_unknown))) {
                gTD.hit_seen = 1;
                gTD.hit_time = now;
            }
            if (t_phase >= TD_CRASH_MAX_TIME_S
                || (gTD.hit_seen && now - gTD.hit_time >= (tU32)(TD_CRASH_POST_HIT_S * 1000.f))) {
                pKeys->acc = 0;
                TD_SetPhase(kTD_phase_done, now);
            }
        } else if (gTD.manoeuvre == kTD_bumps) {
            /* Hold the start heading on the verge; a modest speed keeps the
             * wheels loaded so the grass ripple shows in oldd. */
            float target = TD_BUMPS_TARGET_MS;

            throttle = 0.35f + TD_CIRCLE_SPEED_GAIN * (target - v_fwd);
            if (throttle < 0.f) {
                throttle = 0.f;
            }
            if (throttle > 1.f) {
                throttle = 1.f;
            }
            pJoystick->acc = (tS32)(throttle * TD_FULL_PEDAL);
            curvature = TestDrive_HeadingHoldCurvature(TestDrive_WrapAngle(heading - gTD.heading0), yaw_rate, v_fwd, pCar->maxcurve);
            if (t_phase >= TD_BUMPS_MAX_TIME_S) {
                pJoystick->acc = -1;
                TD_SetPhase(kTD_phase_done, now);
            }
        }
        /* Analogue steering sets the curvature directly (ControlCar's
         * joystick path), so the command is exact every frame. */
        steer = pCar->maxcurve > 0.f ? curvature / pCar->maxcurve : 0.f;
        if (steer >= 0.f) {
            pJoystick->left = TestDrive_SteerStick(steer);
            pJoystick->right = -1;
        } else {
            pJoystick->left = 0;
            pJoystick->right = TestDrive_SteerStick(-steer);
        }
    }

    if (gTD.log != NULL && gTD.phase >= kTD_phase_settle) {
        float cam_x = 0.f;
        float cam_y = 0.f;
        float cam_z = 0.f;

        if (gCamera != NULL) {
            cam_x = gCamera->t.t.mat.m[3][0];
            cam_y = gCamera->t.t.mat.m[3][1];
            cam_z = gCamera->t.t.mat.m[3][2];
        }
        fprintf(gTD.log, "%.3f,%d,%.3f,%.3f,%d,%.1f,%.1f,%.3f,%.3f,%.4f,%.4f,%.2f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%d,%d,%.5f,%.5f,%d,%.3f",
            (now - gTD.start) / 1000.f, (int)gTD.phase, throttle, steer, pCar->gear, pCar->revs, pCar->target_revs,
            v_fwd, v_lat, yaw_rate, TestDrive_WrapAngle(heading - gTD.heading0), dist, m->m[3][0], m->m[3][2],
            pCar->acc_force, pCar->max_force_rear, pCar->max_force_front, pCar->collision_info->M,
            pCar->wheel_slip, pCar->number_of_wheels_on_ground, pCar->curvature, pCar->maxcurve,
            pCar->traction_control, pCar->brake_force);
        for (i = 0; i < 12; i++) {
            fprintf(gTD.log, ",%d", pCar->damage_units[i].damage_level);
        }
        fprintf(gTD.log, ",%d,%d,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%d,%u\n",
            TD_DamageSum(pCar),
            (int)pCar->last_impact_location,
            pCar->oldd[0], pCar->oldd[1], pCar->oldd[2], pCar->oldd[3],
            pCar->susp_height[0], pCar->susp_height[1], pCar->ride_height,
            pCar->camera_bumper_position.v[0], pCar->camera_bumper_position.v[1], pCar->camera_bumper_position.v[2],
            pCar->camera_cockpit_position.v[0], pCar->camera_cockpit_position.v[1], pCar->camera_cockpit_position.v[2],
            cam_x, cam_y, cam_z,
            (int)gAction_replay_camera_mode,
            TestDrive_WorldChecksum());
        if (gTD.phase == kTD_phase_done) {
            fprintf(gTD.log, "# done\n");
            fclose(gTD.log);
            gTD.log = NULL;
        }
    }
}

/* Wraps the original (0x00443e80), which reads the player's input into
 * gProgram_state.current_car: the autopilot then replaces those controls and
 * logs the frame. pTime_difference is the frame period in milliseconds.
 * While a network message is being typed the original stores "no input" and
 * stops there, so the autopilot does not act either. */
void C2_HOOK_FASTCALL PollCarControls(tU32 pTime_difference) {
    tCar_spec* car;

    PollCarControls__original(pTime_difference);
    if (!gEntering_message) {
        car = &gProgram_state.current_car;
        TestDrive_Poll(car, &car->keys, &car->joystick, pTime_difference);
    }
}
