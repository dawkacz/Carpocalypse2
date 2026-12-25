/* The order of a model's faces when runs have to repeat: see steady_order.h and MOD.md. A library of its own, because
 * BRender calls it and is linked into programs that do not have the game. */
#include "devtools/steady_order.h"

#include "c2_fn.h"

#include "core/v1db/prepmesh.h"

#include <string.h>

static int g_on;

void SteadyOrder_Switch(int pOn) {
    g_on = pOn;
}

/* Which of two materials of the model that is being prepared comes first: like strcmp. By name; no material and no name
 * come before any name. Of two with the same name, the one that the model uses first. */
static int CompareMaterials(const br_material* pA, const br_material* pB) {
    extern br_model* compareModel;
    int order;
    int i;

    if (pA == pB) {
        return 0;
    }
    if (pA == NULL || pB == NULL) {
        return pA == NULL ? -1 : 1;
    }
    order = strcmp(pA->identifier != NULL ? pA->identifier : "", pB->identifier != NULL ? pB->identifier : "");
    for (i = 0; order == 0 && i < compareModel->nfaces; i++) {
        if (compareModel->faces[i].material == pA) {
            order = -1;
        } else if (compareModel->faces[i].material == pB) {
            order = 1;
        }
    }
    return order;
}

/* Wraps the original (0x00520840), which compares the materials of two faces. */
int C2_HOOK_CDECL FacesCompare(const void* p1, const void* p2) {
    int order = g_on ? CompareMaterials((*(br_face**)p1)->material, (*(br_face**)p2)->material) : 0;

    return order != 0 ? order : FacesCompare__original(p1, p2);
}

/* The same for two corners of faces, whose vertices are grouped by material first. */
static int CompareCorners(const void* p1, const void* p2) {
    extern br_model* compareModel;

    if (!g_on) {
        return 0;
    }
    return CompareMaterials(compareModel->faces[(*(prep_vertex**)p1)->f].material,
        compareModel->faces[(*(prep_vertex**)p2)->f].material);
}

/* Wraps the original (0x005208e0): material, then place, texture place and normal. */
int C2_HOOK_CDECL TVCompare_MXYZUVN(const void* p1, const void* p2) {
    int order = CompareCorners(p1, p2);

    return order != 0 ? order : TVCompare_MXYZUVN__original(p1, p2);
}

/* Wraps the original (0x005209f0): material, then vertex and normal. */
int C2_HOOK_CDECL TVCompare_MVN(const void* p1, const void* p2) {
    int order = CompareCorners(p1, p2);

    return order != 0 ? order : TVCompare_MVN__original(p1, p2);
}
