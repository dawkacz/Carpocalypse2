/* The order in which the game mixes 2D and 3D.
 *
 * The game draws its 2D into memory (VIDEO.pixels) at any time, and the driver lays that picture over the finished 3D. What
 * the game drew before a scene belongs under the 3D, though. So when a scene starts, its part of the picture becomes the
 * scene's background and is then made clear. The exception is a frame that is a picture first, like the map: there the
 * "scene" is only a black, see-through rectangle that dims the picture for the text on it.
 *
 * These are the rules of the SDL3 GPU driver (sceneBegin and sceneEnd in commonrend/renderer.c, and commonrend/modelrender.c),
 * which has the reasons for each. */
#include "drv.h"

#include <string.h>

/* Makes a part of the 2D picture clear. */
static void Purge(HVIDEO video, const br_rectangle* r) {
    if (video->pixels != NULL && video->pm_type == BR_PMT_RGB_565) {
        C2PicaFill(video->pixels, video->pm_row_bytes / 2, video->pm_width, video->pm_height, r->x, r->y, r->w, r->h, C2_PICA_KEY);
    }
}

/* Sorts the lights of the scene by kind. BRender has put them into view space. */
static void SortLights(tC3d_scene_lights* out, const shader_data_scene* scene) {
    br_uint_32 i;
    int c;

    memset(out, 0, offsetof(tC3d_scene_lights, lamp));
    for (i = 0; i < scene->num_lights; i++) {
        const shader_data_light* light = &scene->lights[i];
        float intensity = light->iclq.v[0];

        if (light->colour.v[3] != 0.f) {
            for (c = 0; c < 3; c++) {
                out->ambient[c] += intensity * light->colour.v[c];
            }
            out->has_ambient = 1;
        } else if (light->position.v[3] == 0.f) {
            if (out->suns < C3DREND_MAX_SUNS) {
                br_vector3 d;

                /* The direction comes multiplied with the intensity, which must not go into the angle. */
                BrVector3Set(&d, light->direction.v[0], light->direction.v[1], light->direction.v[2]);
                BrVector3Normalise(&d, &d);
                for (c = 0; c < 3; c++) {
                    out->sun_dir[out->suns][c] = d.v[c];
                    out->sun_colour[out->suns][c] = light->colour.v[c];
                }
                out->suns++;
            }
        } else if (out->lamps < C3DREND_MAX_SCENE_LAMPS) {
            tC3d_lamp* lamp = &out->lamp[out->lamps++];

            for (c = 0; c < 3; c++) {
                lamp->position[c] = light->position.v[c];
                lamp->colour[c] = intensity * light->colour.v[c];
            }
            /* As lightingColourPointAtten in brender.vert.glsl. Without the linear part, the light does not fade. */
            if (light->iclq.v[2] != 0.f || light->iclq.v[3] != 0.f) {
                lamp->fade_from = light->iclq.v[1];
                lamp->fade_slope = light->iclq.v[2];
                lamp->reach = light->iclq.v[3];
            } else {
                lamp->fade_from = 0.f;
                lamp->fade_slope = 0.f;
                lamp->reach = 60000.f;
            }
        }
    }
}

void C3DREND_SceneBegin(br_renderer* self, br_device_pixelmap* target) {
    br_device_pixelmap* screen = self->pixelmap->screen;
    HVIDEO video = &screen->asFront.video;
    int first = !video->scene_started;
    int whole = target->pm_width >= screen->pm_width && target->pm_height >= screen->pm_height;
    int written = target->asBack.possiblyDirty;
    tC3d_rect viewport;

    C3DREND_BeginFrame(video);
    if (first) {
        video->overlay_primary = video->overlay_dirty || written;
    } else {
        video->purge_pending = 0;
    }
    if (video->scene_depth == 0) {
        video->scene_started = 1;
        if (whole) {
            video->primary_target = target;
        }
    }
    video->scene_depth++;

    SortLights(&video->lights, &self->state.cache.scene);
    C3DREND_ScreenRect(target->pm_base_x, target->pm_base_y, target->pm_width, target->pm_height, &viewport);
    C3DREND_SetViewport(video, &viewport);

    /* What the game drew before the scene goes under it. A flush in the middle of the frame says that the 2D is the cockpit
     * around the mirror, which stays on top. */
    if (whole ? first && (video->overlay_dirty || written) : first || !video->overlay_dirty) {
        C3DREND_DrawBackground(video, target->pm_base_x, target->pm_base_y, target->pm_width, target->pm_height);
    }
    if (whole && first && video->pixels != NULL) {
        video->main_rect.x = target->pm_base_x;
        video->main_rect.y = target->pm_base_y;
        video->main_rect.w = target->pm_width;
        video->main_rect.h = target->pm_height;
        video->purge_pending = 1;
    }
}

void C3DREND_SceneEnd(br_renderer* self) {
    br_device_pixelmap* screen = self->pixelmap->screen;
    HVIDEO video = &screen->asFront.video;
    br_device_pixelmap* target;

    C3DREND_DrawQueue(video, &video->transparent, 1);
    if (video->scene_depth > 0) {
        video->scene_depth--;
    }
    if (!(self->state.current->valid & BR_STATE_OUTPUT) || self->state.current->output.colour == NULL) {
        return;
    }
    target = self->state.current->output.colour;
    if ((target->pm_width < screen->pm_width || target->pm_height < screen->pm_height) && target != video->primary_target) {
        /* Now, and not at the end of the frame: the game draws the frame of the mirror over it after the scene. */
        br_rectangle r;

        r.x = target->pm_base_x;
        r.y = target->pm_base_y;
        r.w = target->pm_width;
        r.h = target->pm_height;
        Purge(video, &r);
        video->overlay_dirty = 1;
    }
}

void C3DREND_ModelDrawn(HVIDEO video, const br_rectangle* bounds, int dims, int picture) {
    if (video->purge_pending) {
        video->purge_pending = 0;
        if (!dims) {
            /* A race: the 2D from before was the sky. */
            video->overlay_primary = 0;
            Purge(video, &video->main_rect);
        }
    }
    if (dims) {
        if (!video->overlay_primary) {
            Purge(video, bounds);
        } else if (video->pixels != NULL && video->pm_type == BR_PMT_RGB_565) {
            C2PicaDim(video->pixels, video->pm_row_bytes / 2, video->pm_width, video->pm_height,
                bounds->x, bounds->y, bounds->w, bounds->h);
        }
    } else if (picture) {
        video->picture_in_picture = *bounds;
    }
}
