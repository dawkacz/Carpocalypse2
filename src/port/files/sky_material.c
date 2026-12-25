/* The material of the sky, for data that has none. */
#include "c2_fn.h"

#include <brender/brender.h>

/* InitDepthEffects, 0x00445620. The game ends with an error when DATA/REG/MATERIAL has no HORIZON.MAT. The data that we
 * generate lacked it at first, and stays on a phone when the app is updated, so it gets one: a material without lighting,
 * because the picture of the sky is as bright as it should be. The game sets its picture later. */
void C2_HOOK_FASTCALL InitDepthEffects(void) {
    br_material* material;

    if (BrMaterialFind("HORIZON.MAT") == NULL) {
        material = BrMaterialAllocate("HORIZON.MAT");
        material->flags &= ~BR_MATF_LIGHT;
        BrMaterialAdd(material);
    }
    InitDepthEffects__original();
}
