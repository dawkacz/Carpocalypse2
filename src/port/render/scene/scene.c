/* Tells the renderers of the port about a scene what the BRender of 1998 leaves out. They come from BRender 1.4, whose core
 * told them. How this attaches to the original is in src/overrides.h. */
#include "scene.h"

#include "c2_fn.h"

#include "core/v1db/dbsetup.h"
#include "core/v1db/modrend.h"
#include "core/v1db/render.h"

#include <stddef.h>

/* The driver that wants to know when a scene starts. */
static const struct br_renderer_dispatch* gScene_dispatch;
static tScene_begin_cbfn* gScene_begin;

/* See Scene_ModelDefaultState(). */
static br_renderer_state_stored* gModel_default_state;

void C2_HOOK_FASTCALL Scene_OnBegin(const struct br_renderer_dispatch* pDispatch, tScene_begin_cbfn* pBegin) {
    gScene_dispatch = pDispatch;
    gScene_begin = pBegin;
}

br_renderer_state_stored* C2_HOOK_FASTCALL Scene_ModelDefaultState(void) {
    return gModel_default_state;
}

/* Wraps the original (0x00521c10), which every kind of scene goes through and which draws nothing itself. */
void C2_HOOK_CDECL BrDbSceneRenderBegin(br_actor* world, br_actor* camera) {
    BrDbSceneRenderBegin__original(world, camera);
    if (gScene_begin != NULL && v1db.renderer->dispatch == gScene_dispatch) {
        gScene_begin(v1db.renderer);
    }
}

/* Wraps the original (0x00525fc0), which draws the faces of a model. A stored model (one that is already on the graphics
 * card) gets drawn without a word about the actor's material. */
void C2_HOOK_STDCALL renderFaces(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {
    gModel_default_state = material != NULL ? material->stored : NULL;
    renderFaces__original(actor, model, material, render_data, style, on_screen);
}

const br_uint_32* C2_HOOK_FASTCALL Scene_TexturePalette(const br_pixelmap* pTexture) {
    const br_pixelmap* palette = pTexture->map;

    if (palette == NULL || palette->pixels == NULL || palette->type != BR_PMT_RGBX_888 || palette->width * palette->height < 256) {
        return NULL;
    }
    return (const br_uint_32*)palette->pixels;
}
