/*
 * Tinted polygon system (ported from tinted.c — real implementation).
 */
#include "tintedpoly.h"

#include "globvars.h"
#include "globvrkm.h"
#include "input.h"
#include "loading1.h"
#include "platform.h"
#include "utility.h"
#include "structur.h"

#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "brender/brender.h"

#include "c2_string.h"

extern br_pixelmap* gRender_palette;

/* forward declarations */
br_model* C2_HOOK_FASTCALL BuildTintedPolyModel(int x0, int y0, int width, int height, int class, int arg1);
br_material* C2_HOOK_FASTCALL BuildTintedPolyMaterial(int pIndex);
void C2_HOOK_FASTCALL SetTintedPolyColour(int pTintedIndex, int pRed, int pGreen, int pBlue);
void C2_HOOK_FASTCALL DisablePlingMaterials(void);
void C2_HOOK_FASTCALL EnablePlingMaterials(void);
void C2_HOOK_FASTCALL ProcessTintedPoly(int pIndex);
void C2_HOOK_FASTCALL UpdatePulsePoly(int pIndex);
void C2_HOOK_FASTCALL TintedAnimateFire(int pIndex);
void C2_HOOK_FASTCALL TintedAnimatePulse(int pIndex);
void C2_HOOK_FASTCALL TintedAnimateWater(int pIndex);
void C2_HOOK_FASTCALL UpdateFirePoly(int pIndex);
void C2_HOOK_FASTCALL GetRangeOfValuesFromPixelmap(br_pixelmap* pPixelmap, int* pMin, int* pMax);
void C2_HOOK_FASTCALL UpdateTintedPolyByMaterial(int pTintedIndex);
void C2_HOOK_FASTCALL TurnTintedPolyOn(int pTintedIndex);
// (removed unused mismatched fwd-decl; real impl below)
extern void C2_HOOK_FASTCALL LoadAllImagesInDirectory(tBrender_storage* pStorage_space, const char* path);
extern void C2_HOOK_FASTCALL FindFace(br_vector3* pPosition, br_vector3* pDir, br_vector3* pNorm, br_scalar* pDistance, br_material** pMaterial);
// GLOBAL: CARMA2_HW 0x00705c80
tTintedPoly gTintedPolys[10];

br_colour* gTinted_poly_palette = NULL;

#define TINTED_COUNT_TOKENS 2

// GLOBAL: CARMA2_HW 0x0065e840
br_token_value gTinted_poly_material_tokens[TINTED_COUNT_TOKENS] = {
  { BRT_BLEND_B, { 1 } },
  { BRT_OPACITY_X, { BR_FIXED_INT(0x80) } },
};

// GLOBAL: CARMA2_HW 0x0065e850
br_token_value gTinted_poly_zero_opacity_tokens[TINTED_COUNT_TOKENS] = {
  { BRT_BLEND_B, { 1 } },
  { BRT_OPACITY_X, { BR_FIXED_INT(0x80) } },
};

// GLOBAL: CARMA2_HW 0x0065e860
br_token_value gTinted_poly_custom_opacity_tokens[TINTED_COUNT_TOKENS] = {
  { BRT_BLEND_B, { 1 } },
  { BRT_OPACITY_X, { BR_FIXED_INT(0x80) } },
};

// GLOBAL: CARMA2_HW 0x006a0430
br_actor* gTintedPolyCamera;

// GLOBAL: CARMA2_HW 0x0065e874
int gDefaultOpacity_TintedPoly = 0x80;

// GLOBAL: CARMA2_HW 0x0065e870
br_uint_32 gTintedColourMap_red = 0x80;

// GLOBAL: CARMA2_HW 0x006a0438
br_uint_32 gTintedColourMap_grn;

// GLOBAL: CARMA2_HW 0x006a043c
br_uint_32 gTintedColourMap_blu;


// GLOBAL: CARMA2_HW 0x006a0440
int gINT_006a0440;

// GLOBAL: CARMA2_HW 0x006a0444
int gINT_006a0444;

// GLOBAL: CARMA2_HW 0x006a0448
int gINT_006a0448;

// GLOBAL: CARMA2_HW 0x006a044c
int gINT_006a044c;

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrActorFree();
extern br_actor* C2_HOOK_CDECL BrActorRemove();
extern void C2_HOOK_CDECL BrMaterialFree();
extern void C2_HOOK_CDECL BrModelFree();
extern char gEthereal_pedestrians[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMapUpdate();
extern br_model* C2_HOOK_CDECL BrModelAllocate();
extern void C2_HOOK_CDECL BrModelUpdate();
extern void C2_HOOK_CDECL BrPixelmapPixelSet();
extern br_uint_32 C2_HOOK_CDECL BrPixelmapSave();
extern FILE* C2_HOOK_FASTCALL DRfopen(const char* pFilename, const char* pMode);
extern int C2_HOOK_FASTCALL IRandomBetween(int pA, int pB);
extern void C2_HOOK_FASTCALL PathCat(char* pDestn_str, const char* pStr_1, const char* pStr_2);
extern tPath_name gApplication_path;
extern int gCancel_recover;
extern char gNext_crush_actor_id[];
extern int gUNK_00596310;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMaterialUpdate();
extern br_uint_32 C2_HOOK_CDECL BrPixelmapPixelGet();
extern tU32 C2_HOOK_FASTCALL GetTotalTime(void);
extern void __cdecl _ftol();
extern char gConst_average_ped_scale_factor[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL PDKeyDown(int pKey_index);
extern tCar_spec* gCar_to_view;
extern int gPed_676914;
extern int gPickup_respawn_min_time_ms;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern br_actor* C2_HOOK_CDECL BrActorAdd();
extern br_actor* C2_HOOK_CDECL BrActorAllocate();
extern br_pixelmap* C2_HOOK_CDECL BrMapFind();
extern br_material* C2_HOOK_CDECL BrMaterialAdd();
extern br_material* C2_HOOK_CDECL BrMaterialAllocate();
extern br_model* C2_HOOK_CDECL BrModelAdd();
extern void C2_NORETURN C2_HOOK_FASTCALL PDFatalError(const char* pThe_str);
extern char gBlind_pedestrians[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_006a0434[];
extern char gData_00705c98[];
extern char gData_00705c9c[];
extern char gData_00705ca0[];
extern char gData_00705ca4[];
extern char gData_00705cc4[];
extern char gData_00705cc8[];
extern char gData_007060c8[];
extern char gData_007080c8[];
extern char gData_007081b4[];
extern char gData_007081c8[];
extern char gData_0070a0c8[];
extern char gData_0070c0c8[];
extern char gData_0070c0cc[];
extern char gDouble_0058aba8[];
extern char gDouble_0058abb0[];
extern char gDouble_0058abb8[];
extern char gDouble_0058abc0[];
extern char gDouble_0058abc8[];
extern char gFloat_0065e890[];
extern char gString_0059641c[];
extern char gString_0065e8ac[];
extern char gString_0065e8b8[];
extern char gString_0065e8c4[];
extern char gString_0065e8d0[];
extern char gString_0065e8d8[];
extern char gString_0065e8e8[];
extern char gString_0065e8f0[];
extern char gString_0065e8f4[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchFloat_0065e890[];
extern char gMatchString_0059641c[];
extern char gMatchString_0065e8ac[];
extern char gMatchString_0065e8b8[];
extern char gMatchString_0065e8c4[];
extern char gMatchString_0065e8d0[];
extern char gMatchString_0065e8d8[];
extern char gMatchString_0065e8e8[];
extern char gMatchString_0065e8f0[];
extern char gMatchString_0065e8f4[];
#endif
// FUNCTION: CARMA2_HW 0x004d7040
void C2_HOOK_FASTCALL InitTintedPolyStuff(void) {
    br_camera *camera;

    C2_HOOK_BUG_ON(sizeof(tTintedPoly) != 0x6450);

    memset(gTintedPolys, 0, sizeof(gTintedPolys));

    if (gTintedPolyCamera == NULL) {
        gTintedPolyCamera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
        gTintedPolyCamera->identifier = "tinted_poly_camera";

        camera = gTintedPolyCamera->type_data;
        camera->type = BR_CAMERA_PARALLEL;
        camera->hither_z = 1.0f;
        camera->yon_z = 3.0f;
        camera->width = gScreen->width;
        camera->height = gScreen->height;
    }
}

br_material* C2_HOOK_FASTCALL BuildTintedPolyMaterial(int pOpacity) {
    br_material *material;

    material = BrMaterialAllocate("Tint Poly Mat");
    if (material == NULL) {
        return NULL;
    }
    material->colour = BR_COLOUR_RGB(0xc8, 0xc8, 0xc8);
    material->flags = BR_MATF_ALWAYS_VISIBLE;
    BrMaterialAdd(material);
    if (pOpacity != 0) {
        material->extra_prim = gTinted_poly_material_tokens;
        material->extra_prim[1].v.x = BR_FIXED_INT(pOpacity);
        BrMaterialUpdate(material, BR_MATU_EXTRA_PRIM);
    }
    return material;
}

void C2_HOOK_FASTCALL GetRangeOfValuesFromPixelmap(br_pixelmap* pMap, int* pDarkest, int* pBrightest) {
    int y;
    int x;
    br_uint_32 colour;
    int colour_component;

    *pDarkest = 255;
    *pBrightest = 0;
    for (y = 0; y < pMap->height; y++) {
        for (x = 0; x < pMap->width; x++) {
            colour = BrPixelmapPixelGet(pMap, x, y);
            colour_component = CARPOCALYPSE2_RGB555_B(colour);
            if (colour_component < *pDarkest) {
                *pDarkest = colour_component;
            }
            if (colour_component > *pBrightest) {
                *pBrightest = colour_component;
            }
        }
    }
}

#ifdef C2_USE_ASM
#include "asm/game/tintedpoly/004d70c0_CreateTintedPoly.c"
#else
// FUNCTION: CARMA2_C 0x004d70c0
int C2_HOOK_FASTCALL CreateTintedPoly(int x0, int y0, int width, int height, int class, int arg1, int arg2, int arg3) {
    tPath_name the_path;
    int i;
    int x;
    int y;
    int tintedIndex;
    br_pixelmap* map;
    int darkest_colour;
    int brightest_colour;
    br_uint_32 colour;
    br_scalar colour_scale;
    br_uint_32* pTint;

    tintedIndex = -1;
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gTintedPolys); i++) {
        if (!gTintedPolys[i].used) {
            tintedIndex = i;
            break;
        }
    }
    if (tintedIndex == -1) {
        return -1;
    }
    switch (class) {
        case 2:
            gTintedPolys[tintedIndex].class = class;
            gTintedPolys[tintedIndex].material = BuildTintedPolyMaterial(gDefaultOpacity_TintedPoly);
            gTintedPolys[tintedIndex].model = BuildTintedPolyModel(x0, y0, width, height, 1, 1);
            gTintedPolys[tintedIndex].actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
            gTintedPolys[tintedIndex].actor->material = gTintedPolys[tintedIndex].material;
            for (i = 0; i < gTintedPolys[tintedIndex].model->nfaces; i++) {
                gTintedPolys[tintedIndex].model->faces[i].material = gTintedPolys[tintedIndex].material;
            }
            gTintedPolys[tintedIndex].actor->model = gTintedPolys[tintedIndex].model;
            BrModelAdd(gTintedPolys[tintedIndex].model);
            break;
        case 3:
            gTintedPolys[tintedIndex].class = class;
            gTintedPolys[tintedIndex].material = BuildTintedPolyMaterial(gDefaultOpacity_TintedPoly);
            gTintedPolys[tintedIndex].material->flags |= BR_MATF_PRELIT | BR_MATF_SMOOTH;
            BrMaterialUpdate(gTintedPolys[tintedIndex].material, BR_MATU_ALL);
            gTintedPolys[tintedIndex].model = BuildTintedPolyModel(x0, y0, width, height, 4, 4);
            gTintedPolys[tintedIndex].actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
            gTintedPolys[tintedIndex].actor->material = gTintedPolys[tintedIndex].material;
            for (i = 0; i < gTintedPolys[tintedIndex].model->nfaces; i++) {
                gTintedPolys[tintedIndex].model->faces[i].material = gTintedPolys[tintedIndex].material;
            }
            gTintedPolys[tintedIndex].actor->model = gTintedPolys[tintedIndex].model;
            gTintedPolys[tintedIndex].colour = arg1;
            BrModelAdd(gTintedPolys[tintedIndex].model);
            break;
        case 5:
            gTintedPolys[tintedIndex].class = class;
            gTintedPolys[tintedIndex].material = BuildTintedPolyMaterial(gDefaultOpacity_TintedPoly);
            gTintedPolys[tintedIndex].material->flags |= BR_MATF_PRELIT | BR_MATF_SMOOTH;
            gTintedPolys[tintedIndex].material->extra_prim = gTinted_poly_zero_opacity_tokens;
            gTintedPolys[tintedIndex].material->extra_prim[1].v.x = BR_FIXED_INT(0);
            BrMaterialUpdate(gTintedPolys[tintedIndex].material, BR_MATU_ALL);
            gTintedPolys[tintedIndex].model = BuildTintedPolyModel(x0, y0, width, height, 1, 1);
            gTintedPolys[tintedIndex].actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
            gTintedPolys[tintedIndex].actor->material = gTintedPolys[tintedIndex].material;
            for (i = 0; i < gTintedPolys[tintedIndex].model->nfaces; i++) {
                gTintedPolys[tintedIndex].model->faces[i].material = gTintedPolys[tintedIndex].material;
            }
            gTintedPolys[tintedIndex].actor->model = gTintedPolys[tintedIndex].model;
            gTintedPolys[tintedIndex].unknown_1 = 0;
            gTintedPolys[tintedIndex].unknown_2 = arg1;
            BrModelAdd(gTintedPolys[tintedIndex].model);
            SetTintedPolyColour(tintedIndex, 0, 0, 0);
            break;
        case 4:
            gTintedPolys[tintedIndex].class = class;
            gTintedPolys[tintedIndex].material = BuildTintedPolyMaterial(0);
            gTintedPolys[tintedIndex].material->flags |= BR_MATF_QUAD_MAPPING;
            PathCat(the_path, gApplication_path, "fire");
            LoadAllImagesInDirectory(&gMisc_storage_space, the_path);
            map = BrMapFind("testfire");
            gTintedPolys[tintedIndex].pixelmap = map;
            gTintedPolys[tintedIndex].material->colour_map = map;
            BrMaterialUpdate(gTintedPolys[tintedIndex].material, BR_MATU_ALL);

            map = BrMapFind("firepal1");
            for (i = 0; i < 256; i++) {
                gTintedPolys[tintedIndex].colours[i] = BrPixelmapPixelGet(map, 0, i);
            }

            map = BrMapFind("coolmapx");
            GetRangeOfValuesFromPixelmap(map, &darkest_colour, &brightest_colour);

            // Map `coolmapx` colors to [0, arg1]
            colour_scale = (br_scalar)(br_uint_32)arg1 / (brightest_colour - darkest_colour);
            for (y = 0; y < 64; y++) {
                pTint = &gTintedPolys[tintedIndex].tints1[y];
                for (x = 0; x < 32; x++, pTint += 64) {
                    int v;
                    colour = BrPixelmapPixelGet(map, x, y);
                    v = (int)(br_int_64)(((int)CARPOCALYPSE2_RGB555_B(colour) - darkest_colour) * (double)colour_scale);
                    if (v < 0) {
                        *pTint = 0;
                    } else if ((br_uint_32)v > (br_uint_32)arg1) {
                        *pTint = (br_uint_32)arg1;
                    } else {
                        *pTint = (br_uint_32)v;
                    }
                }
            }
            memset(gTintedPolys[tintedIndex].tints2, 0, sizeof(gTintedPolys[tintedIndex].tints2));
            memset(gTintedPolys[tintedIndex].tints3, 0, sizeof(gTintedPolys[tintedIndex].tints3));

            gTintedPolys[tintedIndex].model = BuildTintedPolyModel(x0, y0, width, height, 1, 1);
            gTintedPolys[tintedIndex].actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
            gTintedPolys[tintedIndex].actor->material = gTintedPolys[tintedIndex].material;
            for (i = 0; i < gTintedPolys[tintedIndex].model->nfaces; i++) {
                gTintedPolys[tintedIndex].model->faces[i].material = gTintedPolys[tintedIndex].material;
            }
            gTintedPolys[tintedIndex].actor->model = gTintedPolys[tintedIndex].model;
            BrModelAdd(gTintedPolys[tintedIndex].model);
            break;
        case 6:
            gTintedPolys[tintedIndex].class = class;
            gTintedPolys[tintedIndex].material = BuildTintedPolyMaterial(gDefaultOpacity_TintedPoly);
            gTintedPolys[tintedIndex].model = BuildTintedPolyModel(x0, y0, width, height, 1, 1);
            gTintedPolys[tintedIndex].actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
            gTintedPolys[tintedIndex].actor->material = gTintedPolys[tintedIndex].material;
            for (i = 0; i < gTintedPolys[tintedIndex].model->nfaces; i++) {
                gTintedPolys[tintedIndex].model->faces[i].material = gTintedPolys[tintedIndex].material;
            }
            gTintedPolys[tintedIndex].actor->model = gTintedPolys[tintedIndex].model;
            BrModelAdd(gTintedPolys[tintedIndex].model);
            gTintedPolys[tintedIndex].subClass = arg1;
            switch (arg1) {
                case 0:
                    gTintedPolys[tintedIndex].color2_red = CARPOCALYPSE2_RGB888_R(arg2);
                    gTintedPolys[tintedIndex].color2_grn = CARPOCALYPSE2_RGB888_G(arg2);
                    gTintedPolys[tintedIndex].color2_blu = CARPOCALYPSE2_RGB888_B(arg2);
                    gTintedPolys[tintedIndex].colour = arg3;
                    gTintedPolys[tintedIndex].material->colour = BR_COLOUR_RGB(gTintedPolys[tintedIndex].color2_red, gTintedPolys[tintedIndex].color2_grn, gTintedPolys[tintedIndex].color2_blu);
                    BrMaterialUpdate(gTintedPolys[tintedIndex].material, BR_MATU_ALL);
                    break;
                case 1:
                    gTintedPolys[tintedIndex].material->flags |= BR_MATF_PRELIT | BR_MATF_SMOOTH;
                    BrMaterialUpdate(gTintedPolys[tintedIndex].material, BR_MATU_ALL);
                    gTintedPolys[tintedIndex].colour = arg2;
                    break;
                default:
                    PDFatalError("Invalid Pulse Poly subclass");
            }
            break;
        default:
            gTintedPolys[tintedIndex].class = class;
            gTintedPolys[tintedIndex].material = BuildTintedPolyMaterial(gDefaultOpacity_TintedPoly);
            gTintedPolys[tintedIndex].model = BuildTintedPolyModel(x0, y0, width, height, 1, 1);
            gTintedPolys[tintedIndex].actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
            gTintedPolys[tintedIndex].actor->material = gTintedPolys[tintedIndex].material;
            for (i = 0; i < gTintedPolys[tintedIndex].model->nfaces; i++) {
                gTintedPolys[tintedIndex].model->faces[i].material = gTintedPolys[tintedIndex].material;
            }
            gTintedPolys[tintedIndex].actor->model = gTintedPolys[tintedIndex].model;
            BrModelAdd(gTintedPolys[tintedIndex].model);
            gTintedPolys[tintedIndex].material->colour = arg1;
            gTintedPolys[tintedIndex].material->extra_prim = gTinted_poly_custom_opacity_tokens;
            gTintedPolys[tintedIndex].material->extra_prim[1].v.x = BR_FIXED_INT(arg2);
            BrMaterialUpdate(gTintedPolys[tintedIndex].material, BR_MATU_ALL);
            break;
    }
    if (gTintedPolys[tintedIndex].actor != NULL) {
        BrActorAdd(gTintedPolyCamera, gTintedPolys[tintedIndex].actor);
    }
    gTintedPolys[tintedIndex].used = 1;
    if (gTintedPolys[tintedIndex].actor != NULL) {
        (gTintedPolys[tintedIndex].actor)->render_style = BR_RSTYLE_NONE;
    }
    gTintedPolys[tintedIndex].color_red = 0;
    gTintedPolys[tintedIndex].color_grn = 0;
    gTintedPolys[tintedIndex].color_blu = 0;
    gTintedPolys[tintedIndex].visible = 0;
    return tintedIndex;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/tintedpoly/004d7ad0_BuildTintedPolyModel.c"
#else
// FUNCTION: CARMA2_C 0x004d7ad0
br_model* C2_HOOK_FASTCALL BuildTintedPolyModel(int x0, int y0, int width, int height, int nbX, int nbY) {
    br_model* model;
    int dx;
    int dy;
    int step_x;
    int step_y;
    int i;
    int j;
    int vert_below;
    int vert_above;
    br_vertex* vertex;
    br_face* face;

    if (nbX <= 0 || nbY < 0) {
        return NULL;
    }
    model = BrModelAllocate("Tint Poly", (nbX + 1) * (nbY + 1), 2 * nbX * nbY);
    if (model == NULL) {
        return NULL;
    }
    step_x = width / nbX;
    step_y = height / nbY;
    vertex = model->vertices;
    for (j = 0; j < nbY + 1; j++) {
        dy = j * step_y;
        for (i = 0; i < nbX + 1; i++) {
            dx = i * step_x;
            vertex->p.v[0] = (br_scalar)(x0 + dx);
            vertex->p.v[1] = (br_scalar)(-(y0 + dy));
            vertex->p.v[2] = -1.02f;
            vertex->map.v[0] = (br_scalar)((double)dx / width);
            vertex->map.v[1] = (br_scalar)((double)dy / height);
            vertex++;
        }
    }
    face = model->faces;
    for (j = 0; j < nbY; j++) {
        vert_above = j * (nbX + 1);
        vert_below = (j + 1) * (nbX + 1);
        for (i = 0; i < nbX; i++) {
            face[0].vertices[0] = (br_uint_16)(vert_above + i);
            face[0].vertices[1] = (br_uint_16)(vert_above + i + 1);
            face[0].vertices[2] = (br_uint_16)(vert_below + i);
            face[1].vertices[0] = (br_uint_16)(vert_above + i + 1);
            face[1].vertices[1] = (br_uint_16)(vert_below + i + 1);
            face[1].vertices[2] = (br_uint_16)(vert_below + i);
            face += 2;
        }
    }
    model->flags |= BR_MODF_DONT_WELD | BR_MODF_KEEP_ORIGINAL;
    return model;
}
#endif

// FUNCTION: CARMA2_HW 0x004d7c80
void C2_HOOK_FASTCALL FreeTintedPolyActor(int pTintedIndex) {
    if (!gTintedPolys[pTintedIndex].used) {
        return;
    }
    if (gTintedPolys[pTintedIndex].material != NULL) {
        BrMaterialFree(gTintedPolys[pTintedIndex].material);
    }
    if (gTintedPolys[pTintedIndex].model != NULL) {
        BrModelFree(gTintedPolys[pTintedIndex].model);
    }
    if (gTintedPolys[pTintedIndex].actor != NULL) {
        BrActorRemove(gTintedPolys[pTintedIndex].actor);
        BrActorFree(gTintedPolys[pTintedIndex].actor);
        gTintedPolys[pTintedIndex].actor = NULL;
    }
    gTintedPolys[pTintedIndex].class = 0;
    gTintedPolys[pTintedIndex].material2 =NULL;
    gTintedPolys[pTintedIndex].visible = 0;
    gTintedPolys[pTintedIndex].used = 0;
}

#ifdef C2_USE_ASM
#include "asm/game/tintedpoly/004d7d10_FreeAllTintedPolyActor.c"
#else
// FUNCTION: CARMA2_C 0x004d7d10
void C2_HOOK_FASTCALL FreeAllTintedPolyActor(void) {
    int i;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gTintedPolys); i++) {
        if (!gTintedPolys[i].used) {
            continue;
        }
        if (gTintedPolys[i].material != NULL) {
            BrMaterialFree(gTintedPolys[i].material);
        }
        if (gTintedPolys[i].model != NULL) {
            BrModelFree(gTintedPolys[i].model);
        }
        if (gTintedPolys[i].actor != NULL) {
            BrActorRemove(gTintedPolys[i].actor);
            BrActorFree(gTintedPolys[i].actor);
            gTintedPolys[i].actor = NULL;
        }
        gTintedPolys[i].class = 0;
        gTintedPolys[i].material2 = NULL;
        gTintedPolys[i].visible = 0;
        gTintedPolys[i].used = 0;
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/tintedpoly/004d7d80_UpdateTintedPolyByMaterial.c"
#else
// FUNCTION: CARMA2_C 0x004d7d80
void C2_HOOK_FASTCALL UpdateTintedPolyByMaterial(int pIndex) {
    br_uint_32 new_red, new_grn, new_blu;
    tU32 time;
    tU32 colour_sum;
    int material_changed;
    tU32 time_since_last_update_s;

    if (!gTintedPolys[pIndex].visible || gTintedPolys[pIndex].material2 == NULL) {
        return;
    }
    if (gTintedPolys[pIndex].material2->colour_map == NULL || gTintedPolys[pIndex].material2->colour_map->pixels == NULL) {
        new_red = gTintedColourMap_red;
        new_grn = gTintedColourMap_grn;
        new_blu = gTintedColourMap_blu;
    } else {
        br_uint_32 v;
        br_uint_32 w = gTintedPolys[pIndex].material2->colour_map->width;
        br_uint_32 h = gTintedPolys[pIndex].material2->colour_map->height;
        br_uint_32 quarter_width = w / 4;
        br_uint_32 quarter_height = h / 4;

        v = BrPixelmapPixelGet(gTintedPolys[pIndex].material2->colour_map, quarter_width, quarter_height);
        new_red = CARPOCALYPSE2_RGB888_R(v);
        new_grn = CARPOCALYPSE2_RGB888_G(v);
        new_blu = CARPOCALYPSE2_RGB888_B(v);
        v = BrPixelmapPixelGet(gTintedPolys[pIndex].material2->colour_map, w - quarter_width, quarter_height);
        new_red += CARPOCALYPSE2_RGB888_R(v);
        new_grn += CARPOCALYPSE2_RGB888_G(v);
        new_blu += CARPOCALYPSE2_RGB888_B(v);
        v = BrPixelmapPixelGet(gTintedPolys[pIndex].material2->colour_map, quarter_width, h - quarter_height);
        new_red += CARPOCALYPSE2_RGB888_R(v);
        new_grn += CARPOCALYPSE2_RGB888_G(v);
        new_blu += CARPOCALYPSE2_RGB888_B(v);
        v = BrPixelmapPixelGet(gTintedPolys[pIndex].material2->colour_map, w - quarter_width, h - quarter_height);
        new_red += CARPOCALYPSE2_RGB888_R(v);
        new_grn += CARPOCALYPSE2_RGB888_G(v);
        new_blu += CARPOCALYPSE2_RGB888_B(v);
        new_red = (br_int_32)new_red >> 2;
        new_grn = (br_int_32)new_grn >> 2;
        new_blu = (br_int_32)new_blu >> 2;
    }
    time = GetTotalTime();
    colour_sum = gTintedPolys[pIndex].color_blu;
    colour_sum += gTintedPolys[pIndex].color_grn;
    if (gTintedPolys[pIndex].color_red + colour_sum == 0) {
        gTintedPolys[pIndex].color_red = new_red;
        gTintedPolys[pIndex].color_grn = new_grn;
        gTintedPolys[pIndex].color_blu = new_blu;
        gTintedPolys[pIndex].lastTime = time;
        gTintedPolys[pIndex].material->colour = BR_COLOUR_RGB(new_red, new_grn, new_blu);
        BrMaterialUpdate(gTintedPolys[pIndex].material, BR_MATU_LIGHTING);
        return;
    }

    material_changed = 0;
    time_since_last_update_s = (time - (tU32)gTintedPolys[pIndex].lastTime) >> 12;
    if ((br_int_32)time_since_last_update_s < 0) {
        time_since_last_update_s = 0;
    }
    if (time_since_last_update_s != 0) {
        if (gTintedPolys[pIndex].color_red != new_red) {
            if ((br_int_32)gTintedPolys[pIndex].color_red < (br_int_32)new_red) {
                gTintedPolys[pIndex].color_red += time_since_last_update_s;
            } else {
                gTintedPolys[pIndex].color_red -= time_since_last_update_s;
            }
            if ((br_int_32)gTintedPolys[pIndex].color_red > (br_int_32)(new_red - time_since_last_update_s) && (br_int_32)gTintedPolys[pIndex].color_red < (br_int_32)(time_since_last_update_s + new_red)) {
                gTintedPolys[pIndex].color_red = new_red;
            }
            material_changed = 1;
        }
        if (gTintedPolys[pIndex].color_grn != new_grn) {
            if ((br_int_32)gTintedPolys[pIndex].color_grn < (br_int_32)new_grn) {
                gTintedPolys[pIndex].color_grn += time_since_last_update_s;
            } else {
                gTintedPolys[pIndex].color_grn -= time_since_last_update_s;
            }
            if ((br_int_32)gTintedPolys[pIndex].color_grn > (br_int_32)(new_grn - time_since_last_update_s) && (br_int_32)gTintedPolys[pIndex].color_grn < (br_int_32)(time_since_last_update_s + new_grn)) {
                gTintedPolys[pIndex].color_grn = new_grn;
            }
            material_changed = 1;
        }
        if (gTintedPolys[pIndex].color_blu != new_blu) {
            if ((br_int_32)gTintedPolys[pIndex].color_blu < (br_int_32)new_blu) {
                gTintedPolys[pIndex].color_blu += time_since_last_update_s;
            } else {
                gTintedPolys[pIndex].color_blu -= time_since_last_update_s;
            }
            if ((br_int_32)gTintedPolys[pIndex].color_blu > (br_int_32)(new_blu - time_since_last_update_s) && (br_int_32)gTintedPolys[pIndex].color_blu < (br_int_32)(time_since_last_update_s + new_blu)) {
                gTintedPolys[pIndex].color_blu = new_blu;
            }
            material_changed = 1;
        }
        if (material_changed) {
            gTintedPolys[pIndex].material->colour = BR_COLOUR_RGB(gTintedPolys[pIndex].color_red, gTintedPolys[pIndex].color_grn, gTintedPolys[pIndex].color_blu);
            BrMaterialUpdate(gTintedPolys[pIndex].material, BR_MATU_LIGHTING);
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004d8220
void C2_HOOK_FASTCALL TurnTintedPolyOn(int pTintedIndex) {
    if (gTintedPolys[pTintedIndex].used) {
        gTintedPolys[pTintedIndex].actor->render_style = BR_RSTYLE_FACES;
        gTintedPolys[pTintedIndex].visible = 1;
    }
}

// FUNCTION: CARMA2_HW 0x004d8250
void C2_HOOK_FASTCALL TurnTintedPolyOff(int pTintedIndex) {

#ifdef CARPOCALYPSE2_FIX_BUGS
    if (pTintedIndex < 0) {
        return;
    }
#endif
    if (gTintedPolys[pTintedIndex].used) {
        (gTintedPolys[pTintedIndex].actor)->render_style = BR_RSTYLE_NONE;
        gTintedPolys[pTintedIndex].color_red = 0;
        gTintedPolys[pTintedIndex].color_grn = 0;
        gTintedPolys[pTintedIndex].color_blu = 0;
        gTintedPolys[pTintedIndex].visible = 0;
    }
}

#ifndef CARPOCALYPSE2_MATCHING
/* port: widescreen. True when tinted poly pIndex covers the whole 640x480 game screen (the underwater
 * and pulse tints, created as CreateTintedPoly(0, 0, 640, 480, ...)). Judged from the model's vertices
 * plus the actor's translation, in the tinted-poly camera's space: x right, y = -(screen y). */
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

/* port: widescreen. The tinted-poly scene is drawn in the 4:3 HUD area, so a screen-wide tint (the
 * underwater colour, the pulse flash) left the pillarbox sides of a widescreen view untinted. Those
 * are drawn in a widescreen world pass (PDSetWidescreenWorld: the 640-wide parallel camera then spans
 * the whole output) and every other tinted poly (map cursor, fire) in the usual HUD pass. Without
 * widescreen, or with no screen-wide tint showing, this is the single retail render. */
static void RenderTintedPolysWidescreen(void) {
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
    if (wide_count == 0 || PDSetWidescreenWorld(1) <= 1.f) {
        PDSetWidescreenWorld(0);
        BrZbsSceneRender(gTintedPolyCamera, gTintedPolyCamera, gBack_screen, gDepth_buffer);
        return;
    }
    /* Screen-wide pass: hide the others. */
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gTintedPolys); i++) {
        if (gTintedPolys[i].used && gTintedPolys[i].actor != NULL && !wide[i]) {
            gTintedPolys[i].actor->render_style = BR_RSTYLE_NONE;
        }
    }
    BrZbsSceneRender(gTintedPolyCamera, gTintedPolyCamera, gBack_screen, gDepth_buffer);
    PDSetWidescreenWorld(0);
    /* HUD pass: the others only, then every style back as it was. */
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gTintedPolys); i++) {
        if (gTintedPolys[i].used && gTintedPolys[i].actor != NULL) {
            gTintedPolys[i].actor->render_style = wide[i] ? BR_RSTYLE_NONE : styles[i];
        }
    }
    if (other_count != 0) {
        BrZbsSceneRender(gTintedPolyCamera, gTintedPolyCamera, gBack_screen, gDepth_buffer);
    }
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gTintedPolys); i++) {
        if (gTintedPolys[i].used && gTintedPolys[i].actor != NULL) {
            gTintedPolys[i].actor->render_style = styles[i];
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004d8290
void C2_HOOK_FASTCALL RenderTintedPolys(void) {
#ifndef CARPOCALYPSE2_MATCHING
    RenderTintedPolysWidescreen();
#else
    BrZbsSceneRender(gTintedPolyCamera, gTintedPolyCamera, gBack_screen, gDepth_buffer);
#endif
}

// FUNCTION: CARMA2_HW 0x004d82b0
void C2_HOOK_FASTCALL SetTintedPolyColour(int pTintedIndex, int pRed, int pGreen, int pBlue) {
    int changed;

    changed = 0;
    if (gTintedPolys[pTintedIndex].color_red != (br_uint_32)pRed) {
        gTintedPolys[pTintedIndex].color_red = pRed;
        changed = 1;
    }
    if (gTintedPolys[pTintedIndex].color_grn != (br_uint_32)pGreen) {
        gTintedPolys[pTintedIndex].color_grn = pGreen;
        changed = 1;
    }
    if (gTintedPolys[pTintedIndex].color_blu != (br_uint_32)pBlue) {
        gTintedPolys[pTintedIndex].color_blu = pBlue;
        changed = 1;
    }
    if (changed) {
        (gTintedPolys[pTintedIndex].material)->colour = BR_COLOUR_RGB(gTintedPolys[pTintedIndex].color_red, gTintedPolys[pTintedIndex].color_grn, gTintedPolys[pTintedIndex].color_blu);
        BrMaterialUpdate(gTintedPolys[pTintedIndex].material ,BR_MATU_LIGHTING);
    }
}

void C2_HOOK_FASTCALL SetTintedPolyRefMaterial(int pTintedIndex, br_vector3* pPosition) {
    tSpecial_volume* volume;
    br_vector3 dir;
    br_vector3 nor;
    br_scalar t;
    br_material* mat;

    volume = gCar_to_view->collision_info->last_special_volume;
    if ((volume != NULL && volume->gravity_multiplier < 1.f) || gAction_replay_mode) {
        BrVector3Set(&dir, 0.f, 200.f, 0.f);
        DisablePlingMaterials();
        FindFace(pPosition, &dir, &nor, &t, &mat);
        EnablePlingMaterials();
        if (t >= 100.f || mat == NULL || mat->identifier == NULL || strlen(mat->identifier) == 0) {
            gTintedPolys[pTintedIndex].field_0x28 = 0;
            gTintedPolys[pTintedIndex].material2 = NULL;
        } else if (mat->identifier[0] == '!' || mat->identifier[0] == '#') {
            gTintedPolys[pTintedIndex].field_0x28 = '#';
            gTintedPolys[pTintedIndex].material2 = mat;
        } else if (mat->identifier[0] == '@') {
            gTintedPolys[pTintedIndex].field_0x28 = '@';
            gTintedPolys[pTintedIndex].material2 = mat;
        }
    } else {
        gTintedPolys[pTintedIndex].field_0x28 = 0;
        gTintedPolys[pTintedIndex].material2 = NULL;
    }
}

// FUNCTION: CARMA2_HW 0x004d8470
br_material* C2_HOOK_FASTCALL InWater(int pTintedIndex) {

    if (gTintedPolys[pTintedIndex].field_0x28 == '#') {
        return gTintedPolys[pTintedIndex].material2;
    }
    return NULL;
}

#ifdef C2_USE_ASM
#include "asm/game/tintedpoly/004d8a20_UpdateTintedPolys.c"
#else
// FUNCTION: CARMA2_C 0x004d8a20
void C2_HOOK_FASTCALL UpdateTintedPolys(void) {
    int i;
    br_uint_32 red = 0;
    br_uint_32 grn = 0;
    br_uint_32 blu = 0;

    /* The original inlined pulse path retains these colours between slots. */
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gTintedPolys); i++) {
        if (!gTintedPolys[i].used) {
            continue;
        }
        switch (gTintedPolys[i].class) {
        case 2: {
            tSpecial_volume *volume = gCar_to_view->collision_info->last_special_volume;
            if ((volume != NULL && !(volume->gravity_multiplier >= 1.0f)) || gAction_replay_mode) {
                UpdateTintedPolyByMaterial(i);
            }
            break;
        }
        case 3:
            UpdatePulsePoly(i);
            break;
        case 4:
            if (PDKeyDown(32) || (gINT_006a0444 > 0 && gINT_006a0444 <= 200)) {
                UpdateFirePoly(i);
            }
            if (PDKeyDown(35) || (gINT_006a0444 > 0 && gINT_006a0444 <= 200)) {
                gINT_006a0440 = 1;
                UpdateFirePoly(i);
            }
            break;
        case 6:
            if (gTintedPolys[i].visible) {
                if (gTintedPolys[i].subClass == 0) {
                    unsigned int mask;
                    mask = GetTotalTime() >> (gTintedPolys[i].colour & 31);
                    if ((mask & 0x1ff) > 254) {
                        mask = -2 - (mask & 0x1ff);
                    }
                    mask &= 0xff;
                    red = gTintedPolys[i].color2_red & mask;
                    grn = gTintedPolys[i].color2_grn & mask;
                    blu = gTintedPolys[i].color2_blu & mask;
                } else {
                    if (gTintedPolys[i].subClass == 1) {
                        UpdatePulsePoly(i);
                    }
                }
                gTintedPolys[i].material->colour = BR_COLOUR_RGB(red, grn, blu);
                BrMaterialUpdate(gTintedPolys[i].material, BR_MATU_LIGHTING);
            }
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/tintedpoly/004d8bb0_SetTintedPolySize.c"
#else
// FUNCTION: CARMA2_C 0x004d8bb0
void C2_HOOK_FASTCALL SetTintedPolySize(int pTintedIndex, int x0, int y0, int width, int height) {
    tTintedPoly* tinted;
    int nb_x;
    int nb_y;
    int step_x;
    int step_y;
    int i;
    int j;
    br_vertex* vertex;

    if (pTintedIndex == -1) {
        return;
    }
    tinted = &gTintedPolys[pTintedIndex];
    if (tinted->class == 3) {
        nb_x = 4;
        nb_y = 4;
    } else {
        nb_x = 1;
        nb_y = 1;
    }
    if (tinted->model == NULL) {
        return;
    }
    step_x = width / nb_x;
    step_y = height / nb_y;
    vertex = tinted->model->vertices;
    for (i = 0; i <= nb_y; i++) {
        int dy = i * step_y;
        for (j = 0; j <= nb_x; j++) {
            int dx = j * step_x;

            BrVector3Set(&vertex->p, (br_scalar)(x0 + dx), (br_scalar)(-(y0 + dy)), -1.02f);
            BrVector2Set(&vertex->map, (br_scalar)dx / (br_scalar)width, (br_scalar)dy / (br_scalar)height);
            vertex++;
        }
    }
    BrModelUpdate(tinted->model, BR_MODU_VERTICES);
}
#endif

// FUNCTION: CARMA2_HW 0x004d8350
void C2_HOOK_FASTCALL SetTintedFromSpecialVolume(int pIndex, br_vector3* pPosition) {
    tSpecial_volume* volume;
    br_vector3 dir;
    br_vector3 nor;
    br_scalar t;
    br_material* mat;

    volume = gCar_to_view->collision_info->last_special_volume;
    if ((volume != NULL && volume->gravity_multiplier < 1.0f) || gAction_replay_mode) {
        BrVector3Set(&dir, 0.0f, 200.0f, 0.0f);
        DisablePlingMaterials();
        FindFace(pPosition, &dir, &nor, &t, &mat);
        EnablePlingMaterials();
        if (!(t < 100.0f) || mat == NULL || mat->identifier == NULL || strlen(mat->identifier) == 0) {
            gTintedPolys[pIndex].field_0x28 = 0;
            gTintedPolys[pIndex].material2 = NULL;
        } else if (mat->identifier[0] == '!' || mat->identifier[0] == '#') {
            gTintedPolys[pIndex].field_0x28 = '#';
            gTintedPolys[pIndex].material2 = mat;
        } else if (mat->identifier[0] == '@') {
            gTintedPolys[pIndex].field_0x28 = '@';
            gTintedPolys[pIndex].material2 = mat;
        } else {
            gTintedPolys[pIndex].field_0x28 = 0;
            gTintedPolys[pIndex].material2 = NULL;
        }
    } else {
        gTintedPolys[pIndex].field_0x28 = 0;
        gTintedPolys[pIndex].material2 = NULL;
    }
}

#ifdef C2_USE_ASM
#include "asm/game/tintedpoly/004d84a0_ProcessTintedPoly.c"
#else
// FUNCTION: CARMA2_C 0x004d84a0
void C2_HOOK_FASTCALL ProcessTintedPoly(int pIndex) {

    if (gTintedPolys[pIndex].used) {
        switch (gTintedPolys[pIndex].class) {
        case 2: {
            tSpecial_volume *volume = gCar_to_view->collision_info->last_special_volume;
            if ((volume != NULL && volume->gravity_multiplier < 1.0f) || gAction_replay_mode) {
                UpdateTintedPolyByMaterial(pIndex);
                return;
            }
            break;
        }
        case 3:
            UpdatePulsePoly(pIndex);
            return;
        case 4:
            if (PDKeyDown(32) || (gINT_006a0444 > 0 && gINT_006a0444 <= 200)) {
                UpdateFirePoly(pIndex);
            }
            if (PDKeyDown(35) || (gINT_006a0444 > 0 && gINT_006a0444 <= 200)) {
                gINT_006a0448 = 1;
                UpdateFirePoly(pIndex);
                return;
            }
            break;
        case 6:
            if (gTintedPolys[pIndex].visible) {
                unsigned int red;
                unsigned int grn;
                unsigned int blu;
                unsigned int value;

                switch (gTintedPolys[pIndex].subClass) {
                case 1:
                    UpdatePulsePoly(pIndex);
                    /* fall through */
                default:
                    red = grn = blu = pIndex;
                    break;
                case 0:
                    value = (GetTotalTime() >> gTintedPolys[pIndex].colour) & 0x1ff;
                    if (value < 255) {
                        value &= 0xff;
                    } else {
                        value = (-2 - value) & 0xff;
                    }
                    red = gTintedPolys[pIndex].color2_red & value;
                    grn = gTintedPolys[pIndex].color2_grn & value;
                    blu = gTintedPolys[pIndex].color2_blu & value;
                    break;
                }
                gTintedPolys[pIndex].material->colour = BR_COLOUR_RGB(red, grn, blu);
                BrMaterialUpdate(gTintedPolys[pIndex].material, BR_MATU_LIGHTING);
            }
        }
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/tintedpoly/004d8050_UpdatePolyVertexColours.c"
#else
// FUNCTION: CARMA2_C 0x004d8050
void C2_HOOK_FASTCALL UpdatePolyVertexColours(int pTintedIndex) {
    br_uint_32 maximum;
    double scale;
    double tint_red;
    double tint_grn;
    double tint_blu;
    int i;

    if (gTinted_poly_palette == NULL || pTintedIndex == -1) {
        return;
    }
    maximum = (br_int_32)gTintedPolys[pTintedIndex].color_red > (br_int_32)gTintedPolys[pTintedIndex].color_grn
        ? gTintedPolys[pTintedIndex].color_red : gTintedPolys[pTintedIndex].color_grn;
    if (maximum <= gTintedPolys[pTintedIndex].color_blu) {
        maximum = gTintedPolys[pTintedIndex].color_blu;
    }
    scale = 50.0 / maximum;
    tint_red = 0.5 - ((br_int_32)gTintedPolys[pTintedIndex].color_red * scale) * -0.01;
    tint_grn = 0.5 - ((br_int_32)gTintedPolys[pTintedIndex].color_grn * scale) * -0.01;
    tint_blu = 0.5 - ((br_int_32)gTintedPolys[pTintedIndex].color_blu * scale) * -0.01;
    for (i = 1; i < 256; i++) {
        br_colour colour = gTinted_poly_palette[i];
        br_uint_32 red = CARPOCALYPSE2_RGB888_R(colour);
        br_uint_32 grn = CARPOCALYPSE2_RGB888_G(colour);
        br_uint_32 blu = CARPOCALYPSE2_RGB888_B(colour);
        br_uint_32 half_brightness = ((red + grn + blu) / 3) >> 1;

        if (2 * half_brightness != 0) {
            double amount = (100.0 / (2 * half_brightness)) * half_brightness * 0.01;
            br_uint_32 new_grn = (br_uint_32)(br_int_64)((half_brightness + grn) * tint_grn * amount) & 0xff;
            br_uint_32 new_red = (br_uint_32)(br_int_64)((half_brightness + red) * tint_red * amount) & 0xff;
            br_uint_32 new_blu = (br_uint_32)(br_int_64)((half_brightness + blu) * tint_blu * amount) & 0xff;

            ((br_colour*)gRender_palette->pixels)[i] = BR_COLOUR_RGB(new_red, new_grn, new_blu);
        }
    }
}
#endif

#pragma auto_inline(off)
// FUNCTION: CARMA2_HW 0x004d8630
void C2_HOOK_FASTCALL UpdatePulsePoly(int pIndex) {
    int i;
    int new_color;

    if (gTintedPolys[pIndex].actor->render_style == BR_RSTYLE_FACES) {
        new_color = GetTotalTime() >> gTintedPolys[pIndex].colour;
        for (i = 0; i < gTintedPolys[pIndex].model->nvertices; i++) {
            gTintedPolys[pIndex].model->vertices[i].red = new_color + 128;
            gTintedPolys[pIndex].model->vertices[i].grn = new_color + 30 * i;
            gTintedPolys[pIndex].model->vertices[i].blu = new_color;
        }
        BrModelUpdate(gTintedPolys[pIndex].model, BR_MODU_VERTICES);
    }
}
#pragma auto_inline(on)

#ifdef C2_USE_ASM
#include "asm/game/tintedpoly/004d86e0_UpdateFirePoly.c"
#else
// FUNCTION: CARMA2_C 0x004d86e0
void C2_HOOK_FASTCALL UpdateFirePoly(int pIndex) {
    int i;
    int j;

    if (!gINT_006a0444) {
        C2_HOOK_BUG_ON(sizeof(gTintedPolys[pIndex].tints2) != 8192);
        C2_HOOK_BUG_ON(sizeof(gTintedPolys[pIndex].tints3) != 8192);

        memset(gTintedPolys[pIndex].tints2, 0, sizeof(gTintedPolys[pIndex].tints2));
        memset(gTintedPolys[pIndex].tints3, 0, sizeof(gTintedPolys[pIndex].tints2));
    }

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            gTintedPolys[pIndex].tints2[(IRandomBetween(-(5 - i), 5 - i) + IRandomBetween(13, 19)) * 64 + i + 64 - 5] = 255 - gINT_006a044c;
        }
    }
    if (gINT_006a0444 > 150) {
        gINT_006a044c += 1;
    }
    gINT_006a0440 += 1;
    if (gINT_006a0440 >= 64) {
        gINT_006a0440 = 0;
    }

    for (i = 1; i < 64 - 1; i++) {
        for (j = 1; j < 32 - 1; j++) {
            int avg =
                ((gTintedPolys[pIndex].tints2[(j + 1) * 64 + i]
                + gTintedPolys[pIndex].tints2[(j - 1) * 64 + i]
                + gTintedPolys[pIndex].tints2[j * 64 + i + 1]
                + gTintedPolys[pIndex].tints2[j * 64 + i - 1]) / 4
                + gTintedPolys[pIndex].tints2[j * 64 + i]) / 2
            - gTintedPolys[pIndex].tints1[j * 64 + i]
            - gINT_006a044c;
            gTintedPolys[pIndex].tints3[j * 64 + i + 1] = MAX(0, avg);
        }
    }

    if (gINT_006a0444 < 150 && IRandomBetween(0, 6) > 3) {
        int idx;

        idx = IRandomBetween(12, 20) * 64 + IRandomBetween(30,55);
        gTintedPolys[pIndex].tints2[idx] = 0xff;
        gTintedPolys[pIndex].tints3[idx] = 0xbf;
    }
    memcpy(gTintedPolys[pIndex].tints2, gTintedPolys[pIndex].tints3, sizeof(gTintedPolys[pIndex].tints2));

    for (i = 0; i < 64; i++) {
        for (j = 0; j < 32; j++) {
            int idx = gTintedPolys[pIndex].tints3[j * 64 + i];
            BrPixelmapPixelSet(gTintedPolys[pIndex].pixelmap, i, j, gTintedPolys[pIndex].colours[idx]);
        }
    }
    BrMapUpdate(gTintedPolys[pIndex].pixelmap, BR_MAPU_ALL);

    if (gINT_006a0444 % 10 == 0 && gINT_006a0448 && gINT_006a0444 > 10) {
        tPath_name save_path;
        for (i = 1; i < 10000; i++) {
            tPath_name path;
            FILE* f;

            PathCat(path, gApplication_path, "FLM");
            sprintf(&path[strlen(path)], "%02d.%s", i, "PIX");
            f = DRfopen(path, "rt");
            if (f == NULL) {
                sprintf(save_path, "%s", path);
                break;
            }
        }
        BrPixelmapSave(save_path, gTintedPolys[pIndex].pixelmap);
    }
    gINT_006a0444 += 1;
    if (gINT_006a0444 >= 200) {
        gINT_006a0444 = 0;
        gINT_006a0448 = 0;
        gINT_006a044c = 0;
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004d8cf0
int C2_HOOK_FASTCALL TintedPolyIsOn(int pIndex) {

    return gTintedPolys[pIndex].visible;
}
