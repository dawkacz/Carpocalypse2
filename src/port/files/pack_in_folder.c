/* Pack files (.TWT) in the folder that they are named after. */
#include "c2_fn.h"
#include "packfile.h"

#include <stdio.h>
#include <string.h>

/* OpenPackFile, 0x004b45b0: opens the pack pPath.TWT, with the files that belong in the folder pPath. Returns its number,
 * or -1 when there is none. The original only looks next to the folder, for <game>/DATA.TWT; this one goes on to look inside,
 * for <game>/DATA/DATA.TWT, because some copies of the game have it there. */
tTWTVFS C2_HOOK_FASTCALL OpenPackFile(const char* pPath) {
    tTWTVFS twt = OpenPackFile__original(pPath);
    const char* name = strrchr(pPath, '/');
    tPath_name inside;

    if (twt < 0 && name != NULL && name[1] != '\0' && strlen(pPath) + strlen(name) < sizeof(inside) - sizeof(".TWT")) {
        sprintf(inside, "%s%s", pPath, name);
        twt = OpenPackFile__original(inside);
        if (twt >= 0) {
            strcpy(gTwatVfsMountPoints[twt].path, pPath);
        }
    }
    return twt;
}
