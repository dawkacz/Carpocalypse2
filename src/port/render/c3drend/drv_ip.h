#ifndef _DRV_IP_H_
#define _DRV_IP_H_

#include "commonrend.h"

#ifndef NO_PROTOTYPES

#ifdef __cplusplus
extern "C" {
#endif

/*
 * device.c
 */
br_device* DeviceC3DAllocate(const char* identifier, const char* arguments);

/*
 * rendfcty.c
 */
br_renderer_facility* RendererFacilityC3DInit(br_device* dev);

/*
 * outfcty.c
 */
br_output_facility* OutputFacilityC3DInit(br_device* dev, br_renderer_facility* rendfcty);

/*
 * devpmc3d.c
 */
br_device_pixelmap* DevicePixelmapC3DAllocateFront(br_device* dev, br_output_facility* outfcty, br_token_value* tv);

/*
 * renderer.c
 */
br_renderer* RendererC3DAllocate(br_device* device, br_renderer_facility* facility, br_device_pixelmap* dest);

/*
 * sstate.c
 */
br_renderer_state_stored* RendererStateStoredC3DAllocate(br_renderer* renderer, state_stack* base_state, br_uint_32 m,
    br_token_value* tv);

/*
 * state.c and friends
 */
void StateC3DInit(state_all* state, void* res);
void StateC3DInitMatrix(state_all* state);
void StateC3DInitCull(state_all* state);
void StateC3DInitClip(state_all* state);
void StateC3DInitSurface(state_all* state);
void StateC3DInitPrimitive(state_all* state);
void StateC3DInitOutput(state_all* state);
void StateC3DInitHidden(state_all* state);
void StateC3DInitLight(state_all* state);

struct br_tv_template* StateC3DGetStateTemplate(state_all* state, br_token part, br_int_32 index);

void StateC3DReset(state_cache* cache);

br_boolean StateC3DPush(state_all* state, uint32_t mask);
br_boolean StateC3DPop(state_all* state, uint32_t mask);
void StateC3DTouchLights(state_stack* state);
void StateC3DDefault(state_all* state, uint32_t mask);

void StateC3DUpdateScene(state_cache* cache, state_stack* state);
void StateC3DUpdateModel(state_cache* cache, state_matrix* matrix);
void StateC3DFillModel(state_stack* state, uint32_t states, shader_data_model* model);
void StateC3DFillModelTexture(state_stack* state, uint32_t states, shader_data_model* model,
    struct br_buffer_stored** colour_map, br_boolean* filter_linear, br_boolean* palette_dirty,
    const br_uint_32** palette_entries);
void StateC3DCopy(state_stack* dst, state_stack* src, uint32_t mask);

/*
 * gstored.c
 */
br_geometry_stored* GeometryStoredC3DAllocate(struct br_geometry_v1_model* gv1model, const char* id, struct br_renderer* r, struct v11model* model);
void StoredC3DRenderGroup(struct br_geometry_stored* self, struct br_renderer* renderer, struct c3d_groupinfo* groupinfo);

/*
 * cache.c
 */

/*
 * sbuffer.c
 */
struct br_buffer_stored* BufferStoredC3DAllocate(struct br_renderer* renderer, br_token use, struct br_device_pixelmap* pm, br_token_value* tv);

/*
 * onscreen.c
 */
br_token C3DOnScreenCheck(br_renderer* self, const br_matrix4* model_to_screen, const br_bounds3_f* bounds);

/*
 * devclut.c
 */
struct br_device_clut* DeviceClutC3DAllocate(br_device* dev, char* identifier);

/*
 * Hijack nulldev's no-op implementations.
 */
br_geometry_lighting* GeometryLightingNullAllocate(br_renderer_facility* type, const char* id);
br_geometry_v1_model* BREND_FN(GeometryV1Model, Allocate)(br_renderer_facility* type, const char* id);

#ifdef __cplusplus
};
#endif

#endif
#endif /* _DRV_IP_H_ */
