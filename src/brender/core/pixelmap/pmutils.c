#include "pmutils.h"

#if defined(CARPOCALYPSE2_MATCHING)
C2_NAKED
#endif
// FUNCTION: CARMA2_HW 0x0053e682
/* Returns the DS segment selector, which BRender stores as pm_pixels_qualifier and hands to the
 * pixel copy routines as the far-pointer segment. Under a flat address space it carries no
 * meaning, so every build but the matching one returns 0: C2_NAKED is empty outside
 * CARPOCALYPSE2_MATCHING, and the bare `ret` in a non-naked MSVC x86 body would skip the
 * compiler's epilogue. */
br_uint_16 C2_HOOK_CDECL GetSysQual(void) {
#if defined(CARPOCALYPSE2_MATCHING)
    __asm {
            mov ax, ds
            ret
    }
#else
    return 0;
#endif
}
