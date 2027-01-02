#include "file_index.h"

#include <ctype.h>
#include <dirent.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATH_LENGTH 512
#define HASH_START 14695981039346656037ull

/* The paths by their hashes: names of folders that were read, and names in them. A path that is not there but has the same
 * hash as another only costs the question to the card. 0 is a free place. Always at least a quarter is free. */
static struct {
    uint64_t* items;
    size_t size; /* a power of 2 */
    size_t count;
} g_paths;

/* FNV-1a, in capital letters. */
static uint64_t Hash(uint64_t hash, const char* text) {
    for (; *text != '\0'; text++) {
        hash = (hash ^ (uint64_t)toupper((unsigned char)*text)) * 1099511628211ull;
    }
    return hash != 0 ? hash : 1;
}

/* The hash that tells that a folder was read: no name in a folder has a '*'. */
static uint64_t FolderHash(const char* folder) {
    return Hash(Hash(HASH_START, folder), "/*");
}

static uint64_t NameHash(const char* folder, const char* name) {
    return Hash(Hash(Hash(HASH_START, folder), "/"), name);
}

/* Where the hash is, or the free place for it. */
static size_t PlaceOf(uint64_t hash) {
    size_t i = (size_t)hash & (g_paths.size - 1);

    while (g_paths.items[i] != 0 && g_paths.items[i] != hash) {
        i = (i + 1) & (g_paths.size - 1);
    }
    return i;
}

static int Has(uint64_t hash) {
    return g_paths.size != 0 && g_paths.items[PlaceOf(hash)] == hash;
}

/* Returns 0 when there is no memory. */
static int Put(uint64_t hash) {
    size_t i;

    if (g_paths.count >= g_paths.size / 4 * 3) {
        uint64_t* old = g_paths.items;
        size_t old_size = g_paths.size;
        size_t size = old_size != 0 ? old_size * 2 : 1024;
        uint64_t* items = calloc(size, sizeof(*items));

        if (items == NULL) {
            return 0;
        }
        g_paths.items = items;
        g_paths.size = size;
        for (i = 0; i < old_size; i++) {
            if (old[i] != 0) {
                items[PlaceOf(old[i])] = old[i];
            }
        }
        free(old);
    }
    i = PlaceOf(hash);
    if (g_paths.items[i] == 0) {
        g_paths.items[i] = hash;
        g_paths.count++;
    }
    return 1;
}

/* Splits a path into its folder ("." for none) and its name, without needless slashes. Returns 0 for a path that is not for
 * the index: empty, too long, a root, or with a ".." in it. */
static int Split(const char* path, char* folder, const char** name) {
    size_t n = 0;
    char* slash;

    while (path[0] == '.' && (path[1] == '/' || path[1] == '\\')) {
        path += 2;
    }
    for (; *path != '\0'; path++) {
        char c = *path == '\\' ? '/' : *path;

        if (c == '/' && n != 0 && folder[n - 1] == '/') {
            continue;
        }
        if (n + 1 >= MAX_PATH_LENGTH) {
            return 0;
        }
        folder[n++] = c;
    }
    while (n > 0 && folder[n - 1] == '/') {
        n--;
    }
    folder[n] = '\0';
    if (n == 0 || folder[n - 1] == ':' || folder[n - 1] == '.' || strstr(folder, "../") != NULL) {
        return 0;
    }
    slash = strrchr(folder, '/');
    if (slash == NULL) {
        if (strchr(folder, ':') != NULL || n + 3 > MAX_PATH_LENGTH) {
            return 0;
        }
        memmove(folder + 2, folder, n + 1);
        folder[0] = '.';
        folder[1] = '\0';
        *name = folder + 2;
    } else {
        *slash = '\0';
        *name = slash + 1;
    }
    return 1;
}

/* Puts the names in a folder into the index, or none when there is no such folder. */
static int ReadFolder(const char* folder) {
    char path[MAX_PATH_LENGTH + 1];
    struct dirent* entry;
    DIR* dir;
    int complete = 1;

    /* "sdmc:" is no folder, "sdmc:/" is one. */
    strcpy(path, folder);
    strcat(path, "/");
    dir = opendir(path);
    if (dir != NULL) {
        while (complete && (entry = readdir(dir)) != NULL) {
            complete = Put(NameHash(folder, entry->d_name));
        }
        closedir(dir);
    }
    return complete && Put(FolderHash(folder));
}

int FileIndex_MayExist(const char* path) {
    char folder[MAX_PATH_LENGTH];
    const char* name;

    if (path == NULL || !Split(path, folder, &name)) {
        return 1;
    }
    if (!Has(FolderHash(folder)) && !ReadFolder(folder)) {
        return 1;
    }
    return Has(NameHash(folder, name));
}

void FileIndex_Add(const char* path) {
    char folder[MAX_PATH_LENGTH];
    const char* name;

    if (path == NULL || !Split(path, folder, &name) || !Put(NameHash(folder, name))) {
        FileIndex_Forget();
    }
}

void FileIndex_Forget(void) {
    free(g_paths.items);
    memset(&g_paths, 0, sizeof(g_paths));
}
