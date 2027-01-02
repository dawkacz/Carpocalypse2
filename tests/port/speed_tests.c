/* Race startup on slower machines. Compare the accelerated path with the original on small track pieces. */
#include "test_harness.h"
#include "car.h"
#include "globvrkm.h"
#include "physics.h"
#include "world3.h"
#include "c2_fn.h"

#include <brender/brender.h>

/* Two triangles on either side of x=0. Their separate vertices straddle a spatial hash cell boundary. */
static br_model* TrackPiece(float gap, float height, br_material* material) {
    br_model* model = BrModelAllocate(NULL, 6, 2);
    int i;

    BrVector3Set(&model->vertices[0].p, -gap, 0.f, 0.f);
    BrVector3Set(&model->vertices[1].p, -gap, 1.f, 0.f);
    BrVector3Set(&model->vertices[2].p, -1.f, 0.f, 0.f);
    BrVector3Set(&model->vertices[3].p, 1.f, 0.f, height);
    BrVector3Set(&model->vertices[4].p, gap, 1.f, 0.f);
    BrVector3Set(&model->vertices[5].p, gap, 0.f, 0.f);
    for (i = 0; i < 6; i++) {
        model->faces[i / 3].vertices[i % 3] = (br_uint_16)i;
    }
    model->faces[0].material = material;
    model->flags |= BR_MODF_KEEP_ORIGINAL | BR_MODF_UPDATEABLE;
    BrModelAdd(model);
    return model;
}

/* Hashing must preserve all flags, including which face owns an exposed edge and how a two-sided
 * material changes the result. The gap is half the distance between duplicate vertices. */
static void test_track_edges(void) {
    const float gaps[] = { 0.f, .00004f, .00006f };
    br_material* material = BrMaterialAllocate(NULL);
    int i, height, two_sided;

    for (two_sided = 0; two_sided <= 1; two_sided++) {
        material->flags = two_sided ? BR_MATF_TWO_SIDED : 0;
        for (height = -1; height <= 1; height++) {
            for (i = 0; i < 3; i++) {
                br_model* slow = TrackPiece(gaps[i], (float)height, material);
                br_model* fast = TrackPiece(gaps[i], (float)height, material);

                MungeTrackModel__original(slow);
                MungeTrackModel(fast);
                ExpectInt("first face", fast->faces[0].flags, slow->faces[0].flags);
                ExpectInt("second face", fast->faces[1].flags, slow->faces[1].flags);
                if (height == 0) {
                    ExpectInt("flat seam or gap", fast->faces[0].flags & 7, i == 2 ? 0 : 1);
                }
                BrModelRemove(fast);
                BrModelFree(fast);
                BrModelRemove(slow);
                BrModelFree(slow);
                g_cases++;
            }
        }
    }
    BrMaterialFree(material);
}

/* The camera took 20 ms to set up before the race clock started. The first step must reach
 * tick 40 instead of leaving the clock near UINT32_MAX. A later frame keeps its timestamp. */
static void test_first_tick(void) {
    static tCar_spec stationary;
    tCar_spec* saved_view = gCar_to_view;
    tPhysics_callbacks saved = gCar_physics_callbacks;

    /* No moving objects. FinishCars still checks the camera car's speed between physics ticks. */
    PHILInit();
    gCar_to_view = &stationary;
    gCar_physics_callbacks.pre_collision = NULL;
    gCar_physics_callbacks.post_collision = NULL;
    ApplyPhysicsToCars(0u - 20u, 32);
    ExpectInt("first tick in milliseconds", gPHIL_last_physics_tick, 40);
    ApplyPhysicsToCars(80, 16);
    ExpectInt("later tick in milliseconds", gPHIL_last_physics_tick, 120);
    gCar_physics_callbacks = saved;
    gCar_to_view = saved_view;
}

static const tC2_test g_tests[] = {
    C2_TEST(track_edges),
    C2_TEST(first_tick),
};

/* Install BRender's in-memory model database for the selected tests. */
int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("speed", g_tests, argc, argv, NULL);
}
