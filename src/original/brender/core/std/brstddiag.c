#include "brstddiag.h"

#include "core/fw/brbegin.h"

#include <stdio.h>
#include "c2_stdlib.h"


// GLOBAL: CARMA2_HW 0x0066fe48
br_diaghandler BrStdioDiagHandler = {

    "Stdio DiagHandler",
    BrStdioWarning,
    BrStdioFailure,
};


// GLOBAL: CARMA2_HW 0x0066fe54
br_diaghandler* _BrDefaultDiagHandler = &BrStdioDiagHandler;

#ifdef CARPOCALYPSE2_MATCHING
extern br_error C2_HOOK_CDECL BrEnd();
extern char gQuickTime_call_component_with_storage[];
#endif
#ifdef C2_USE_ASM
#include "asm/brender/core/std/brstddiag/0053fa00_BrStdioWarning.c"
#else
// FUNCTION: CARMA2_C 0x0053fa00
void C2_HOOK_CDECL BrStdioWarning(char* message) {

    fflush(stdout);
    fputs(message, stderr);
    fputc('\n', stderr);
    fflush(stderr);
}
#endif

#ifdef C2_USE_ASM
#include "asm/brender/core/std/brstddiag/0053fa40_BrStdioFailure.c"
#else
// FUNCTION: CARMA2_C 0x0053fa40
void C2_HOOK_CDECL BrStdioFailure(char* message) {

#ifndef BRENDER_FIX_BUGS
    BrEnd(); /* ours says what is wrong first: this could fail too, in the middle of a frame */
#endif
    fflush(stdout);
    fputs(message, stderr);
    fputc('\n', stderr);
    fflush(stderr);
    exit(10);
}
#endif
