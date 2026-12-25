/* The game's files in any letter case. The original leaves that to Windows: it asks for CARS/64X48X8/EAGLE3.TXT where the
 * disk may have cars/64x48x8/eagle3.txt. Other systems find only the name as it is on the disk. */
#include "c2_fn.h"
#include "packfile.h"
#include "world.h"

#ifndef _WIN32
#include "sdl3/sdl3_casefix.h"
#endif

/* pPath as its file or folder is called on the disk, or pPath itself when nothing is found or the device does not want
 * the search (tHost.match_path_case). The name as it is comes first: searching reads every folder on the way, and most
 * names are right. The result is valid until the next call. */
static const char* PathOnDisk(const char* pPath) {
#ifndef _WIN32
    if (!IsValidFile__original(pPath) && carpocalypse2_case_fix_enabled()) {
        return carpocalypse2_fix_path_case(pPath);
    }
#endif
    return pPath;
}

/* Wraps the original (0x00486c00): whether there is a file or folder called path. */
int C2_HOOK_FASTCALL IsValidFile(const char* path) {
    return IsValidFile__original(PathOnDisk(path));
}

/* Wraps the original (0x00486be0): when the file was last written, in seconds since 1970, or 0 when there is none. */
int C2_HOOK_FASTCALL GetLastModificationTime(const char* path) {
    return GetLastModificationTime__original(PathOnDisk(path));
}

/* Wraps the original (0x004b4780), which opens a file from a pack or from the disk. On Linux and Android every fopen()
 * of the program already looks for other letter cases (port/sdl3/sdl3_casefix.c), the one in the original included.
 * Apple's linker cannot arrange that, so there it happens here. */
FILE* C2_HOOK_FASTCALL PFfopen(const char* pPath, const char* mode) {
    FILE* f = PFfopen__original(pPath, mode);

#if !defined(_WIN32) && !defined(CARPOCALYPSE2_CASEFIX_WRAP)
    if (f == NULL) {
        const char* path = PathOnDisk(pPath);

        if (path != pPath) {
            f = fopen(path, mode);
        }
    }
#endif
    return f;
}
