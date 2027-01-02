/* What the console's C library (newlib) does not have, or does too slowly for the game. */
#include "file_index.h"

#include <errno.h>
#include <libgen.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

/* Every call of these functions in the program ends in __wrap_<name> (the linker options in CMakeLists.txt). */
FILE* __real_fopen(const char* path, const char* mode);
FILE* __wrap_fopen(const char* path, const char* mode);
int __real_fseek(FILE* f, long offset, int origin);
int __wrap_fseek(FILE* f, long offset, int origin);
int __real_stat(const char* path, struct stat* info);
int __wrap_stat(const char* path, struct stat* info);
int __real_mkdir(const char* path, mode_t mode);
int __wrap_mkdir(const char* path, mode_t mode);
int __real_rename(const char* from, const char* to);
int __wrap_rename(const char* from, const char* to);
int __real_chdir(const char* path);
int __wrap_chdir(const char* path);

/* Each read from the SD card is a message to another processor, and the library reads 1 kB at a time. The game reads
 * thousands of files from start to end. */
FILE* __wrap_fopen(const char* path, const char* mode) {
    int reads = mode[0] == 'r';
    FILE* f;

    if (reads && !FileIndex_MayExist(path)) {
        errno = ENOENT;
        return NULL;
    }
    f = __real_fopen(path, mode);
    if (f != NULL) {
        setvbuf(f, NULL, _IOFBF, 0x8000);
        if (!reads) {
            FileIndex_Add(path);
        }
    }
    return f;
}

/* The library throws away what it has read ahead, and reads it again. BRender's files are read by skipping: here a skip that
 * ends in the buffer only moves the place in it. (_ub: a character that ungetc() has put back.) */
int __wrap_fseek(FILE* f, long offset, int origin) {
    if (origin == SEEK_CUR && offset >= 0 && offset <= f->_r && (f->_flags & (__SRD | __SWR | __SRW)) == __SRD
        && f->_ub._base == NULL) {
        f->_p += offset;
        f->_r -= (int)offset;
        f->_flags &= ~__SEOF;
        return 0;
    }
    return __real_fseek(f, offset, origin);
}

int __wrap_stat(const char* path, struct stat* info) {
    if (!FileIndex_MayExist(path)) {
        errno = ENOENT;
        return -1;
    }
    return __real_stat(path, info);
}

int __wrap_mkdir(const char* path, mode_t mode) {
    FileIndex_Forget();
    return __real_mkdir(path, mode);
}

int __wrap_rename(const char* from, const char* to) {
    FileIndex_Forget();
    return __real_rename(from, to);
}

/* The index has paths as the game writes them, which begin in the current folder. */
int __wrap_chdir(const char* path) {
    FileIndex_Forget();
    return __real_chdir(path);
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
