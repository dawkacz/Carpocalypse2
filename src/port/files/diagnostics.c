/* DIAGNOST.TXT, a log of what the game does, in the folder it runs in. The retail game kept the calls that write it, but
 * the functions behind them are empty. */
#include "c2_fn.h"
#include "platform.h"

#include <stdarg.h>
#include <stdio.h>

FILE* gDiagnostic_file; /* NULL until something is written; the tests look into it */
static int g_cannot_write;

/* OpenDiagnostics, 0x0044c580: starts a new log. Without one, when the folder cannot be written to, the game goes on. */
void C2_HOOK_FASTCALL OpenDiagnostics(void) {
    if (gDiagnostic_file != NULL) {
        fclose(gDiagnostic_file);
    }
    gDiagnostic_file = fopen("DIAGNOST.TXT", "w");
    g_cannot_write = gDiagnostic_file == NULL;
    if (gDiagnostic_file != NULL) {
        fputs("DIAGNOSTIC OUTPUT\n", gDiagnostic_file);
        fprintf(gDiagnostic_file, "Date / time : %s\n\n\n", __DATE__ " : " __TIME__);
    }
}

/* dr_dprintf, 0x0044c590 (`dprintf` in the original): adds a line with the time in seconds. It is on disk when this returns,
 * so that the log shows what came before a crash. */
void C2_HOOK_CDECL dr_dprintf(const char* pFormat, ...) {
    va_list args;
    tU32 time;

    if (gDiagnostic_file == NULL && !g_cannot_write) {
        OpenDiagnostics();
    }
    if (gDiagnostic_file == NULL) {
        return;
    }
    time = PDGetTotalTime();
    fprintf(gDiagnostic_file, "%7u.%03u: ", time / 1000, time % 1000);
    va_start(args, pFormat);
    vfprintf(gDiagnostic_file, pFormat, args);
    va_end(args);
    fputs("\n", gDiagnostic_file);
    fflush(gDiagnostic_file);
}
