#ifndef C2_TESTS_TEST_FONT_H
#define C2_TESTS_TEST_FONT_H

/* Small fonts for tests: written below the current directory as the loose files that the game reads, and loaded with the
 * game's own CreatePolyFont, so that they go through whatever the port and the mods add there. */

#include "carpocalypse2_types.h"
#include "font.h"
#include "globvars.h"
#include "graphics.h"
#include "test_harness.h"

#include <brender/brender.h>

#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#define C2_TEST_FONT_MKDIR(P) _mkdir(P)
#define C2_TEST_FONT_RMDIR(P) _rmdir(P)
#else
#include <sys/stat.h>
#include <unistd.h>
#define C2_TEST_FONT_MKDIR(P) mkdir((P), 0700)
#define C2_TEST_FONT_RMDIR(P) rmdir(P)
#endif

extern int gDecode_thing;
extern int gDisableTiffConversion;
extern int gGraf_spec_index;
extern tGraf_spec gGraf_specs[2];

/* What EnterTestFolder changes, for LeaveTestFolder. */
static struct {
    char path[sizeof(gApplication_path)];
    char* dir;
    int spec;
    const char* separator;
    int decode;
    int no_tiff;
    tPixelFlags flags;
} g_test_font_saved;

/* Makes the folder pFolder with an empty FONTS in it, and has the game read its data and its fonts there, as plain text
 * and .P16 files. pFolder is a name of the caller's own, because suites run at the same time in one directory. */
static inline void EnterTestFolder(const char* pFolder) {
    char path[128];

    memcpy(g_test_font_saved.path, gApplication_path, sizeof(gApplication_path));
    g_test_font_saved.dir = gGraf_specs[0].data_dir_name;
    g_test_font_saved.spec = gGraf_spec_index;
    g_test_font_saved.separator = gDir_separator;
    g_test_font_saved.decode = gDecode_thing;
    g_test_font_saved.no_tiff = gDisableTiffConversion;
    g_test_font_saved.flags = gPixelFlags;

    strcpy(gApplication_path, pFolder);
    gGraf_specs[0].data_dir_name = (char*)".";
    gGraf_spec_index = 0;
    gDir_separator = "/"; /* set by PDSystemInit in the game */
    gDecode_thing = 0; /* the text files are not encoded */
    gDisableTiffConversion = 1; /* read the .P16 files as they are */
    gPixelFlags = kPixelFlags_16bbp;

    C2_TEST_FONT_MKDIR(pFolder);
    sprintf(path, "%s/FONTS", pFolder);
    C2_TEST_FONT_MKDIR(path);
}

/* Undoes EnterTestFolder. The caller has removed the files it wrote. */
static inline void LeaveTestFolder(const char* pFolder) {
    char path[128];

    sprintf(path, "%s/FONTS", pFolder);
    C2_TEST_FONT_RMDIR(path);
    C2_TEST_FONT_RMDIR(pFolder);

    memcpy(gApplication_path, g_test_font_saved.path, sizeof(gApplication_path));
    gGraf_specs[0].data_dir_name = g_test_font_saved.dir;
    gGraf_spec_index = g_test_font_saved.spec;
    gDir_separator = g_test_font_saved.separator;
    gDecode_thing = g_test_font_saved.decode;
    gDisableTiffConversion = g_test_font_saved.no_tiff;
    gPixelFlags = g_test_font_saved.flags;
}

/* Writes pMap as <folder>/FONTS/<font>/<name>.P16. */
static inline void SaveLetter(const char* pFolder, const char* pFont, const char* pName, br_pixelmap* pMap) {
    char path[128];

    sprintf(path, "%s/FONTS/%s/%s.P16", pFolder, pFont, pName);
    ExpectTrue("letter written", BrPixelmapSave(path, pMap) != 0);
}

/* Writes the font pFont with pCount letters from 'A' on, or none. A letter is a 16-bit image of pType, pSize square:
 * pTexel gives each texel. */
static inline void WriteTestFont(const char* pFolder, const char* pFont, br_uint_8 pType, int pSize, int pCount, tU16 (*pTexel)(int pLetter, int pX, int pY)) {
    char path[128];
    char name[16];
    br_pixelmap* map;
    FILE* f;
    int i, x, y;

    sprintf(path, "%s/FONTS/%s", pFolder, pFont);
    C2_TEST_FONT_MKDIR(path);
    map = BrPixelmapAllocate(pType, pSize, pSize, NULL, 0);
    BrPixelmapFill(map, 0);
    SaveLetter(pFolder, pFont, "BLANK", map);
    for (i = 0; i < pCount; i++) {
        for (y = 0; y < pSize; y++) {
            for (x = 0; x < pSize; x++) {
                ((tU16*)((char*)map->pixels + y * map->row_bytes))[x] = pTexel(i, x, y);
            }
        }
        sprintf(name, "%d", 'A' + i);
        SaveLetter(pFolder, pFont, name, map);
    }
    BrPixelmapFree(map);
    sprintf(path, "%s/FONTS/%s/FONT.TXT", pFolder, pFont);
    f = fopen(path, "wb");
    if (ExpectTrue("FONT.TXT written", f != NULL)) {
        /* letters, spacing, the first letter, height, width of a blank */
        fprintf(f, "%d\n1\n%d\n%d\n4\n", pCount, 'A', pSize);
        fclose(f);
    }
}

/* Removes what WriteTestFont wrote. */
static inline void RemoveTestFont(const char* pFolder, const char* pFont, int pCount) {
    char path[128];
    int i;

    sprintf(path, "%s/FONTS/%s/FONT.TXT", pFolder, pFont);
    remove(path);
    sprintf(path, "%s/FONTS/%s/BLANK.P16", pFolder, pFont);
    remove(path);
    for (i = 0; i < pCount; i++) {
        sprintf(path, "%s/FONTS/%s/%d.P16", pFolder, pFont, 'A' + i);
        remove(path);
    }
    sprintf(path, "%s/FONTS/%s", pFolder, pFont);
    C2_TEST_FONT_RMDIR(path);
}

/* Loads a font of pCount letters into slot pIndex (see EnterTestFolder and WriteTestFont). */
static inline void LoadTestFont(int pIndex, const char* pFolder, br_uint_8 pType, int pSize, int pCount, tU16 (*pTexel)(int pLetter, int pX, int pY)) {
    EnterTestFolder(pFolder);
    WriteTestFont(pFolder, "SMALL", pType, pSize, pCount, pTexel);
    CreatePolyFont("SMALL", pSize, pIndex);
    RemoveTestFont(pFolder, "SMALL", pCount);
    LeaveTestFolder(pFolder);
}

#endif
