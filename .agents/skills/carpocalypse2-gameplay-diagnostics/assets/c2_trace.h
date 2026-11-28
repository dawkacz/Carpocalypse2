/* c2_trace.h - drop-in, TEMPORARY tracing for diagnosing game behaviour in the running game.
 *
 * Copy to src/carma2/common/, #include it in the file you are investigating, add C2_TRACE lines,
 * rebuild, have the user play with C2_TRACE set, read build32/c2_trace.log, then remove the
 * include and every C2_TRACE line again (grep C2_TRACE) and delete this copy.
 *
 *   C2_TRACE("powerup", "SetEngineFactor car %p factor %g", (void*)car, car->field_0x4d4);
 *   C2_TRACE_EVERY(25, "engine", "boost %g acc %d", pCar->field_0x4d4, pCar->keys.acc);
 *
 *   set C2_TRACE=powerup,engine     (comma list; "all" enables every category)
 *
 * Every line: "<ms> <category> rva <caller> | <message>". The caller is the code that called the
 * function containing the C2_TRACE (its return address), as an RVA: resolve with
 *   python .agents/skills/carpocalypse2-gameplay-diagnostics/scripts/resolve_trace.py build32\c2_trace.log build32\carpocalypse2.map
 *
 * Why a file and not stderr: the game is a windowed (GUI) program, its stderr goes nowhere.
 * Why no <windows.h>: it clashes with BRender/game types in the common sources.
 */
#ifndef C2_TRACE_H
#define C2_TRACE_H

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_MSC_VER)
#pragma warning(disable : 4996) /* getenv / fopen "unsafe" warnings (the game build disables them too) */
#include <intrin.h>
__declspec(dllimport) void* __stdcall GetModuleHandleA(const char* pName);
__declspec(dllimport) unsigned long __stdcall GetTickCount(void);
#define C2_TRACE_CALLER() _ReturnAddress()
#define C2_TRACE_MS() ((unsigned)GetTickCount())
#define C2_TRACE_RVA(p) ((unsigned)((const char*)(p) - (const char*)GetModuleHandleA(NULL)))
#else
#define C2_TRACE_CALLER() __builtin_return_address(0)
#define C2_TRACE_MS() 0u
#define C2_TRACE_RVA(p) 0u
#endif

/* is category pCat enabled by C2_TRACE? (read once) */
static int C2TraceEnabled(const char* pCat) {
    static const char* list;
    static int read;
    if (!read) {
        list = getenv("C2_TRACE");
        read = 1;
    }
    return list != NULL && (strcmp(list, "all") == 0 || strstr(list, pCat) != NULL);
}

static void C2TraceWrite(const char* pCat, void* pCaller, const char* pFmt, ...) {
    va_list ap;
    FILE* f = fopen("c2_trace.log", "a"); /* open/close per line: nothing is lost if the game crashes */
    if (f == NULL) {
        return;
    }
    fprintf(f, "%10u %-10s rva %08x | ", C2_TRACE_MS(), pCat, C2_TRACE_RVA(pCaller));
    va_start(ap, pFmt);
    vfprintf(f, pFmt, ap);
    va_end(ap);
    fputc('\n', f);
    fclose(f);
}

#define C2_TRACE(cat, ...)                                                   \
    do {                                                                     \
        if (C2TraceEnabled(cat)) {                                           \
            C2TraceWrite(cat, C2_TRACE_CALLER(), __VA_ARGS__);               \
        }                                                                    \
    } while (0)

/* per-frame code: only every n-th time this line is reached */
#define C2_TRACE_EVERY(n, cat, ...)                                          \
    do {                                                                     \
        static unsigned c2_trace_count_;                                     \
        if (C2TraceEnabled(cat) && (c2_trace_count_++ % (unsigned)(n)) == 0) { \
            C2TraceWrite(cat, C2_TRACE_CALLER(), __VA_ARGS__);               \
        }                                                                    \
    } while (0)

#endif
