/* What the console's C library (newlib) does not have, or does too slowly for the game. */
#include <libgen.h>
#include <stdio.h>
#include <string.h>

FILE* __real_fopen(const char* path, const char* mode);
FILE* __wrap_fopen(const char* path, const char* mode);

/* Every fopen() of the program ends here (the linker option in CMakeLists.txt). Each read from the SD card is a message to
 * another processor, and the library reads 1 kB at a time. The game reads thousands of files from start to end. */
FILE* __wrap_fopen(const char* path, const char* mode) {
    FILE* f = __real_fopen(path, mode);

    if (f != NULL) {
        setvbuf(f, NULL, _IOFBF, 0x8000);
    }
    return f;
}

/* Cuts off slashes at the end of a path, but not the one that is all of it. */
static void CutSlashes(char* path) {
    size_t n = strlen(path);

    while (n > 1 && path[n - 1] == '/') {
        path[--n] = '\0';
    }
}

/* POSIX: the last part of a path. May change the path. */
char* basename(char* path) {
    char* slash;

    if (path == NULL || path[0] == '\0') {
        return ".";
    }
    CutSlashes(path);
    slash = strrchr(path, '/');
    return slash != NULL && slash[1] != '\0' ? slash + 1 : path;
}

/* POSIX: the path without its last part. Changes the path. */
char* dirname(char* path) {
    char* slash;

    if (path == NULL || path[0] == '\0') {
        return ".";
    }
    CutSlashes(path);
    slash = strrchr(path, '/');
    if (slash == NULL) {
        return ".";
    }
    slash[slash == path ? 1 : 0] = '\0';
    CutSlashes(path);
    return path;
}
