#ifndef CARPOCALYPSE2_SDL3_DEBUGGER_H
#define CARPOCALYPSE2_SDL3_DEBUGGER_H

/*
 * Debugger detection for PDEnterDebugger (sdl3.c), header-only so the tests can
 * exercise the parsing without the SDL3 platform layer.
 *
 * The game calls PDEnterDebugger for "can't happen" conditions it then carries
 * on from (for example the opponent AI's "No path section near us"). Retail just
 * logs them; a breakpoint trap with no debugger attached kills the process
 * (SIGTRAP/SIGILL on Linux and Android), so the trap is only taken when a
 * debugger is there.
 */

#include <string.h>

/* Returns the TracerPid value from the text of a Linux /proc/<pid>/status file
 * (pStatus, NUL-terminated): the pid of the process tracing this one, 0 when
 * none is or when the field is missing or malformed. Pure: exposed for tests. */
static inline long C2TracerPidInStatus(const char* pStatus) {
    const char* p;
    long pid;

    if (pStatus == NULL) {
        return 0;
    }
    for (p = pStatus; (p = strstr(p, "TracerPid:")) != NULL; p++) {
        /* Only a field at the start of a line counts. */
        if (p != pStatus && p[-1] != '\n') {
            continue;
        }
        p += strlen("TracerPid:");
        while (*p == ' ' || *p == '\t') {
            p++;
        }
        pid = 0;
        while (*p >= '0' && *p <= '9') {
            pid = pid * 10 + (*p - '0');
            p++;
        }
        return pid;
    }
    return 0;
}

#endif
