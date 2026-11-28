#include "car.h"
#include "opponent.h"
#include "smashing.h"
#include "sound.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int gNumber_of_powerups;
extern int gAmbient_sound;
extern br_scalar gFloat_005896d4;
extern const br_scalar gFloat_00589800;

static int g_failed;

static void expect_int(const char* name, int got, int want) {
    if (got != want) {
        printf("FAIL %s: got %d, want %d\n", name, got, want);
        g_failed = 1;
    }
}

static void expect_near(const char* name, float got, float want) {
    float d;

    d = got - want;
    if (d < 0.f) {
        d = -d;
    }
    if (d > 0.0001f) {
        printf("FAIL %s: got %f, want %f\n", name, got, want);
        g_failed = 1;
    }
}

static br_actor* ActorNamed(const char* identifier) {
    br_actor* actor;

    actor = calloc(1, sizeof(*actor));
    actor->identifier = (char*)identifier;
    return actor;
}

static void test_collectible_index(void) {
    char pickup[16];
    char model[16];
    br_actor* placed;
    br_actor* child;
    br_actor* ordinary;

    gNumber_of_powerups = 90;
    pickup[0] = '&';
    pickup[1] = (char)0xa3;
    memcpy(pickup + 2, "680005.ACT", 11);
    placed = ActorNamed(pickup);
    expect_int("pickup 68", ActorCollectibleIndex(placed), 68);

    child = ActorNamed(NULL);
    child->parent = placed;
    expect_int("pickup on parent", ActorCollectibleIndex(child), 68);

    pickup[2] = '9';
    pickup[3] = '9';
    expect_int("index past the table", ActorCollectibleIndex(placed), -1);

    memcpy(model, "&68POWERUP1.ACT", 16);
    ordinary = ActorNamed(model);
    expect_int("model file is not a placed pickup", ActorCollectibleIndex(ordinary), -1);
    expect_int("null actor", ActorCollectibleIndex(NULL), -1);

    free(child);
    free(placed);
    free(ordinary);
}

static void test_skid(void) {
    tCar_spec* car;
    tPhysics_object* collision;
    tFace_ref* face;
    br_material material;
    br_pixelmap map;
    tFace_ref* faces[1];
    float scale;
    float want_x;
    float want_z;

    car = calloc(1, sizeof(*car));
    collision = calloc(1, sizeof(*collision));
    face = calloc(1, sizeof(*face));
    car->collision_info = collision;
    BrMatrix34Identity(&collision->transform_matrix);
    car->wpos[0].v[0] = 1.f;
    car->wpos[0].v[1] = 4.f;
    car->wpos[0].v[2] = 2.f;
    car->oldd[0] = 1.f;
    face->normal.v[1] = 1.f;
    faces[0] = NULL;
    ConditionallyNoteSkid(car, faces, 0);
    expect_int("null face records nothing", car->new_skidding, 0);

    memset(&material, 0, sizeof(material));
    memset(&map, 0, sizeof(map));
    map.type = 0x12;
    material.colour_map = &map;
    face->material = &material;
    faces[0] = face;
    ConditionallyNoteSkid(car, faces, 0);
    expect_int("alpha map is not a skid", car->new_skidding, 0);

    material.colour_map = NULL;
    material.identifier = "XXXXX|XXXXX";
    ConditionallyNoteSkid(car, faces, 0);
    expect_int("smashable material is not a skid", car->new_skidding, 0);

    material.identifier = "ROAD";
    ConditionallyNoteSkid(car, faces, 0);
    expect_int("grounded wheel sets skid bit 0", car->new_skidding, 1);
    scale = gFloat_005896d4;
    want_x = (1.f - gFloat_00589800) * scale;
    want_z = 2.f * scale;
    expect_near("skid x", car->special_start[0].v[0], want_x);
    expect_near("skid dropped onto the face", car->special_start[0].v[1], 0.f);
    expect_near("skid z", car->special_start[0].v[2], want_z);

    car->wpos[0].v[0] = 50.f;
    ConditionallyNoteSkid(car, faces, 0);
    expect_near("second note keeps the first point", car->special_start[0].v[0], want_x);

    free(face);
    free(collision);
    free(car);
}

static void test_pursue_start(void) {
    tOpponent_spec* opponent;
    tCar_spec* car;

    opponent = calloc(1, sizeof(*opponent));
    car = calloc(1, sizeof(*car));
    memcpy(car->driver_name, "Test", 5);
    opponent->car_spec = car;
    ProcessPursueAndTwat(opponent, ePOC_start);
    expect_int("chase starts undecided", opponent->pursue_car_data.state, ePCS_what_now);
    expect_int("direct line has one section", opponent->pursue_car_data.direct_line_nodes[0].number_of_sections, 1);
    expect_int("direct line section id", opponent->pursue_car_data.direct_line_nodes[0].sections[0], 10000);
    expect_near("direct line width", opponent->pursue_car_data.direct_line_section.width, 0.5f);
    free(car);
    free(opponent);
}

static void test_env_sound_off(void) {
    gAmbient_sound = 0;
    DoEnvSound(NULL, NULL, kSoundFx_Saturated, NULL, 0.f, NULL);
    gAmbient_sound = 1;
    DoEnvSound(NULL, NULL, kSoundFx_None, NULL, 0.f, NULL);
    gAmbient_sound = 0;
}

int main(void) {
    test_collectible_index();
    test_skid();
    test_pursue_start();
    test_env_sound_off();
    if (g_failed) {
        printf("element tests failed\n");
        return 1;
    }
    printf("element tests passed\n");
    return 0;
}
