/* Gives memory back to the system: see DRStdlibFree. */
#include "drmem.h"

#include "c2_fn.h"

/* Gives back a block of DRStdlibAllocate. The original ends the game when there is no block ("NULL POINTER BEING FREED"),
 * which helped its programmers to find mistakes. Here it does nothing then, as free() does: the original game never gets
 * there, and where our C is not exact yet, a race should not end over it. */
void C2_HOOK_CDECL DRStdlibFree(void* mem) {
    if (mem != NULL) {
        C2_BY_PORT(DRStdlibFree)(mem);
    }
}
