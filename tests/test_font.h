#ifndef C2_TESTS_TEST_FONT_H
#define C2_TESTS_TEST_FONT_H

/* A small font for tests: written to the current directory as the loose files that the game reads, and loaded with the
 * game's own CreatePolyFont, so that it goes through whatever the port and the mods add there. */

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

/* Writes pMap as <folder>/FONTS/SMALL/<name>.P16. */
static void SaveLetter(const char* pFolder, const char* pName, br_pixelmap* pMap) {
    char path[128];

    sprintf(path, "%s/FONTS/SMALL/%s.P16", pFolder, pName);
    ExpectTrue("letter written", BrPixelmapSave(path, pMap) != 0);
}

/* Loads a font of pCount letters from 'A' on into slot pIndex. A letter is a 16-bit image of pType, pSize square: pTexel
 * gives each texel. pFolder is a name of the caller's own, because suites run at the same time in one directory. */
static void LoadTestFont(int pIndex, const char* pFolder, br_uint_8 pType, int pSize, int pCount, tU16 (*pTexel)(int pLetter, int pX, int pY)) {
    char path[128];
    char name[16];
    char saved_path[sizeof(gApplication_path)];
    char* saved_dir = gGraf_specs[0].data_dir_name;
    int saved_spec = gGraf_spec_index;
    const char* saved_separator = gDir_separator;
    int saved_decode = gDecode_thing;
    int saved_no_tiff = gDisableTiffConversion;
    tPixelFlags saved_flags = gPixelFlags;
    br_pixelmap* map;
    FILE* f;
    int i, x, y;

    gDir_separator = "/"; /* set by PDSystemInit in the game */
    gDecode_thing = 0; /* FONT.TXT below is plain text */
    gDisableTiffConversion = 1; /* read the .P16 files as they are */
    gPixelFlags = kPixelFlags_16bbp;
    memcpy(saved_path, gApplication_path, sizeof(saved_path));
    strcpy(gApplication_path, ".");
    gGraf_specs[0].data_dir_name = (char*)pFolder;
    gGraf_spec_index = 0;

    C2_TEST_FONT_MKDIR(pFolder);
    sprintf(path, "%s/FONTS", pFolder);
    C2_TEST_FONT_MKDIR(path);
    sprintf(path, "%s/FONTS/SMALL", pFolder);
    C2_TEST_FONT_MKDIR(path);
    map = BrPixelmapAllocate(pType, pSize, pSize, NULL, 0);
    BrPixelmapFill(map, 0);
    SaveLetter(pFolder, "BLANK", map);
    for (i = 0; i < pCount; i++) {
        for (y = 0; y < pSize; y++) {
            for (x = 0; x < pSize; x++) {
                ((tU16*)((char*)map->pixels + y * map->row_bytes))[x] = pTexel(i, x, y);
            }
        }
        sprintf(name, "%d", 'A' + i);
        SaveLetter(pFolder, name, map);
    }
    BrPixelmapFree(map);
    sprintf(path, "%s/FONTS/SMALL/FONT.TXT", pFolder);
    f = fopen(path, "wb");
    if (ExpectTrue("FONT.TXT written", f != NULL)) {
        /* letters, spacing, the first letter, height, width of a blank */
        fprintf(f, "%d\n1\n%d\n%d\n4\n", pCount, 'A', pSize);
        fclose(f);
        CreatePolyFont("SMALL", pSize, pIndex);
        remove(path);
    }

    sprintf(path, "%s/FONTS/SMALL/BLANK.P16", pFolder);
    remove(path);
    for (i = 0; i < pCount; i++) {
        sprintf(path, "%s/FONTS/SMALL/%d.P16", pFolder, 'A' + i);
        remove(path);
    }
    sprintf(path, "%s/FONTS/SMALL", pFolder);
    C2_TEST_FONT_RMDIR(path);
    sprintf(path, "%s/FONTS", pFolder);
    C2_TEST_FONT_RMDIR(path);
    C2_TEST_FONT_RMDIR(pFolder);
    memcpy(gApplication_path, saved_path, sizeof(saved_path));
    gGraf_specs[0].data_dir_name = saved_dir;
    gGraf_spec_index = saved_spec;
    gDir_separator = saved_separator;
    gDecode_thing = saved_decode;
    gDisableTiffConversion = saved_no_tiff;
    gPixelFlags = saved_flags;
}

#endif
