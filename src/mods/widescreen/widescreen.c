/* Widescreen: see widescreen.h and MOD.md. */
#include "widescreen/widescreen.h"

#include "mods.h"

#include "c2_fn.h"
#include "carpocalypse2_macros.h"
#include "depth.h"
#include "errors.h"
#include "globvars.h"
#include "globvrpb.h"
#include "tinted.h"

#include "brender/brender.h"

#include <stddef.h>

/* What the port offers for a wider view. NULL: this mod is off or the renderer cannot do it. */
static float (C2_HOOK_FASTCALL* gSet_wide_view)(int pOn);

/* The aspect of the race camera between Widescreen_BeginView and Widescreen_EndView. */
static br_scalar gOriginal_aspect;

/* Whether we are between Widescreen_BeginView and Widescreen_EndView. */
static int gIn_view;

void C2_HOOK_FASTCALL Widescreen_ScreenOpened(float (C2_HOOK_FASTCALL* pSet_wide_view)(int pOn)) {
    gSet_wide_view = Mods_SwitchedOn("C2_WIDESCREEN") ? pSet_wide_view : NULL;
    dr_dprintf("Widescreen race view %s (C2_WIDESCREEN)", gSet_wide_view != NULL ? "on" : "off");
}

/* Switches the wide view on or off. Returns the factor for the camera's aspect. */
static float SetWideView(int pOn) {
    return gSet_wide_view != NULL ? gSet_wide_view(pOn) : 1.f;
}

void C2_HOOK_FASTCALL Widescreen_BeginView(br_camera* pCamera) {
    gOriginal_aspect = pCamera->aspect;
    gIn_view = 1;
    pCamera->aspect *= SetWideView(1);
}

void C2_HOOK_FASTCALL Widescreen_EndView(br_camera* pCamera) {
    gIn_view = 0;
    SetWideView(0);
    pCamera->aspect = gOriginal_aspect;
}

/* Wraps the original (0x00445cb0). It builds the curtain of the sky for the camera's view and rebuilds it when the field
 * of view or the far plane changes, but in the original the aspect never changes. Here it is wider in the race view
 * only, so a curtain built for 4:3 would end short of the sides. */
void C2_HOOK_FASTCALL DepthEffectSky(br_pixelmap* pRender_buffer, br_pixelmap* pDepth_buffer, br_actor* pCamera, br_matrix34* pCamera_to_world) {
    static br_scalar built_aspect;
    const br_camera* race_camera = gCamera->type_data;

    if (gSet_wide_view != NULL && !gRendering_mirror && built_aspect != race_camera->aspect) {
        built_aspect = race_camera->aspect;
        gOld_fov = (br_angle)-1; /* no camera has this field of view: the original rebuilds the curtain */
    }
    DepthEffectSky__original(pRender_buffer, pDepth_buffer, pCamera, pCamera_to_world);
}

int C2_HOOK_FASTCALL TintedPolyCoversScreen(int pIndex) {
    const tTintedPoly* poly = &gTintedPolys[pIndex];
    br_scalar min_x = 1e9f, max_x = -1e9f, min_y = 1e9f, max_y = -1e9f;
    int i;

    if (!poly->used || poly->actor == NULL || poly->model == NULL || poly->model->nvertices == 0) {
        return 0;
    }
    for (i = 0; i < poly->model->nvertices; i++) {
        const br_vector3* p = &poly->model->vertices[i].p;

        min_x = p->v[0] < min_x ? p->v[0] : min_x;
        max_x = p->v[0] > max_x ? p->v[0] : max_x;
        min_y = p->v[1] < min_y ? p->v[1] : min_y;
        max_y = p->v[1] > max_y ? p->v[1] : max_y;
    }
    min_x += poly->actor->t.t.translate.t.v[0];
    max_x += poly->actor->t.t.translate.t.v[0];
    min_y += poly->actor->t.t.translate.t.v[1];
    max_y += poly->actor->t.t.translate.t.v[1];
    return min_x <= 0.f && max_x >= 640.f && max_y >= 0.f && min_y <= -480.f;
}

/* Wraps the original (0x004d8290), which draws all tinted polys in the 4:3 area. A screen-wide tint (the underwater
 * colour, the pulse flash) would leave the sides of a wide view untinted. Those are drawn across the whole window, where
 * the 640-wide parallel camera then spans it, and every other tinted poly (map cursor, fire) in the 4:3 area as before.
 * Without a wide view, or with no screen-wide tint showing, this is the original's single pass.
 * In network games of type 6 and foxy the original also calls this in the middle of the race view. What it draws there
 * afterwards needs the wide view again. */
void C2_HOOK_FASTCALL RenderTintedPolys(void) {
    br_uint_8 styles[CARPOCALYPSE2_ASIZE(gTintedPolys)];
    int wide[CARPOCALYPSE2_ASIZE(gTintedPolys)];
    int wide_count = 0;
    int other_count = 0;
    int i;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gTintedPolys); i++) {
        wide[i] = 0;
        if (!gTintedPolys[i].used || gTintedPolys[i].actor == NULL) {
            continue;
        }
        styles[i] = gTintedPolys[i].actor->render_style;
        if (styles[i] == BR_RSTYLE_NONE) {
            continue;
        }
        wide[i] = TintedPolyCoversScreen(i);
        if (wide[i]) {
            wide_count++;
        } else {
            other_count++;
        }
    }
    if (wide_count == 0 || SetWideView(1) <= 1.f) {
        SetWideView(0);
        RenderTintedPolys__original();
        SetWideView(gIn_view);
        return;
    }
    /* Screen-wide pass: hide the others. */
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gTintedPolys); i++) {
        if (gTintedPolys[i].used && gTintedPolys[i].actor != NULL && !wide[i]) {
            gTintedPolys[i].actor->render_style = BR_RSTYLE_NONE;
        }
    }
    RenderTintedPolys__original();
    SetWideView(0);
    /* HUD pass: the others only, then every style back as it was. */
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gTintedPolys); i++) {
        if (gTintedPolys[i].used && gTintedPolys[i].actor != NULL) {
            gTintedPolys[i].actor->render_style = wide[i] ? BR_RSTYLE_NONE : styles[i];
        }
    }
    if (other_count != 0) {
        RenderTintedPolys__original();
    }
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gTintedPolys); i++) {
        if (gTintedPolys[i].used && gTintedPolys[i].actor != NULL) {
            gTintedPolys[i].actor->render_style = styles[i];
        }
    }
    SetWideView(gIn_view);
}
