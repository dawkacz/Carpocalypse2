/* The pictures that BRender's material files ask for by name. */
#include "c2_fn.h"

#include <brender/brender.h>

#include <string.h>

/* In BRender's reader of material files, after it has looked for the picture pName among the loaded ones: some files name it
 * with its extension (ROAD1.PIX), while the game has it as ROAD1. pMap is what was found, and gets the picture without the
 * extension when that was nothing. */
void C2_HOOK_FASTCALL FindMapWithoutExtension(br_pixelmap** pMap, const char* pName) {
    char name[256];
    size_t length = strlen(pName);

    if (*pMap != NULL || length <= 4 || length >= sizeof(name) || pName[length - 4] != '.'
        || (pName[length - 3] | 0x20) != 'p' || (pName[length - 2] | 0x20) != 'i' || (pName[length - 1] | 0x20) != 'x') {
        return;
    }
    memcpy(name, pName, length - 4);
    name[length - 4] = '\0';
    *pMap = BrMapFind(name);
}
