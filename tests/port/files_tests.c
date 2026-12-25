/* Tests for finding what the game asks for by name (src/port/files): its files in any mix of upper and lower case, and the
 * pictures of material files with or without an extension. Windows, and macOS as it comes, find files in another case by
 * themselves, so the same is expected there. */
#include "carpocalypse2_macros.h"
#include "packfile.h"
#include "world.h"

#include "core/fw/datafile.h"
#include "core/v1db/chunkids.h"
#include "core/v1db/stackids.h"
#include "core/v1db/v1dbfile.h"

#include "test_harness.h"

#include <brender/brender.h>

#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#include <sys/utime.h>
#define MAKE_FOLDER(P) _mkdir(P)
#define REMOVE_FOLDER(P) _rmdir(P)
#define utime _utime
#define utimbuf _utimbuf
#else
#include <sys/stat.h>
#include <unistd.h>
#include <utime.h>
#define MAKE_FOLDER(P) mkdir((P), 0700)
#define REMOVE_FOLDER(P) rmdir(P)
#endif

/* A folder of this suite's own, because suites run at the same time in one directory. */
#define FOLDER "c2_files_any_case"

/* Writes a file with pText in it, last written at pTime (seconds since 1970). */
static void WriteFileAt(const char* pPath, const char* pText, int pTime) {
    FILE* f = fopen(pPath, "wb");
    struct utimbuf times;

    if (ExpectTrue("file written", f != NULL)) {
        fputs(pText, f);
        fclose(f);
        times.actime = pTime;
        times.modtime = pTime;
        ExpectInt("time set", utime(pPath, &times), 0);
    }
}

/* What the game reads as the first line of pPath, or "" when it cannot open it. */
static const char* FirstLine(const char* pPath) {
    static char line[64];
    FILE* f = PFfopen(pPath, "rb");

    line[0] = '\0';
    if (f != NULL) {
        PFfgets(line, sizeof(line), f);
        PFfclose(f);
    }
    return line;
}

/* Invariant: the game finds a file, its date and its contents when the names of the folder and of the file are written in
 * other letter cases than on the disk. */
static void test_any_letter_case(void) {
    static const char* const spellings[] = {
        FOLDER "/Cars/eagle3.txt",
        FOLDER "/CARS/EAGLE3.TXT",
        FOLDER "/cars/Eagle3.Txt",
    };
    size_t i;

    MAKE_FOLDER(FOLDER);
    MAKE_FOLDER(FOLDER "/Cars");
    WriteFileAt(spellings[0], "eagle", 900000000);
    for (i = 0; i < sizeof(spellings) / sizeof(spellings[0]); i++) {
        ExpectTrue(spellings[i], IsValidFile(spellings[i]));
        ExpectInt("date", GetLastModificationTime(spellings[i]), 900000000);
        ExpectTrue("contents", strcmp(FirstLine(spellings[i]), "eagle") == 0);
    }
    ExpectTrue("a folder", IsValidFile(FOLDER "/CARS"));
    remove(spellings[0]);
    REMOVE_FOLDER(FOLDER "/Cars");
    REMOVE_FOLDER(FOLDER);
}

/* Invariant: a file that is there in no letter case is not found, whether its folder exists or not. */
static void test_no_such_file(void) {
    static const char* const missing[] = { FOLDER "/hawk.txt", FOLDER "/CARS/HAWK.TXT" };
    size_t i;

    MAKE_FOLDER(FOLDER);
    for (i = 0; i < sizeof(missing) / sizeof(missing[0]); i++) {
        ExpectTrue(missing[i], !IsValidFile(missing[i]));
        ExpectInt("date", GetLastModificationTime(missing[i]), 0);
        ExpectPtr("file", PFfopen(missing[i], "rb"), NULL);
    }
    REMOVE_FOLDER(FOLDER);
}

/* Invariant: where two names differ only in letter case, each one stands for its own file. (The dates of both used to be
 * those of the file that the disk lists first.) */
static void test_the_right_name_comes_first(void) {
    static const char* const names[] = {
        FOLDER "/HOOD.PIX", FOLDER "/hood.pix", FOLDER "/Hood.pix", FOLDER "/hood.PIX", FOLDER "/hOOD.pix", FOLDER "/HOOD.pix",
    };
    char text[8];
    int i;
    int count = (int)(sizeof(names) / sizeof(names[0]));

    MAKE_FOLDER(FOLDER);
    for (i = 0; i < count; i++) {
        sprintf(text, "%d", i);
        WriteFileAt(names[i], text, 900000000 + i * 1000);
    }
    if (strcmp(FirstLine(names[0]), "0") == 0) { /* else the disk has one file for all these names */
        for (i = 0; i < count; i++) {
            sprintf(text, "%d", i);
            ExpectTrue(names[i], IsValidFile(names[i]));
            ExpectInt("date", GetLastModificationTime(names[i]), 900000000 + i * 1000);
            ExpectTrue("contents", strcmp(FirstLine(names[i]), text) == 0);
        }
    }
    for (i = 0; i < count; i++) {
        remove(names[i]);
    }
    REMOVE_FOLDER(FOLDER);
}

static const char* gName_in_file;

/* Stands in for the reader of a material file, which is at a picture's name. */
static char* C2_HOOK_STDCALL ReadName(br_datafile* pFile, char* pName) {
    (void)pFile;
    return strcpy(pName, gName_in_file);
}

/* The picture that a material gets from a file with pName in it, through BRender's own reader. */
static br_pixelmap* MapInFile(int pChunk, const char* pName) {
    br_file_primitives reader = { 0 };
    br_datafile file = { 0 };
    br_pixelmap untouched = { 0 };
    br_material material = { 0 };

    material.colour_map = material.index_shade = &untouched;
    reader.name_read = ReadName;
    file.prims = &reader;
    gName_in_file = pName;
    DfPush(DF_MATERIAL, &material, 1);
    FopRead_PIXELMAP_REF(&file, pChunk, 0, 1);
    DfPop(DF_MATERIAL, NULL);
    ExpectTrue("only one field", (pChunk == CHUNKID_MATERIAL_COLOUR_MAP ? material.index_shade : material.colour_map) == &untouched);
    return pChunk == CHUNKID_MATERIAL_COLOUR_MAP ? material.colour_map : material.index_shade;
}

/* Invariant: a material file that names its picture with .PIX, in any case, gets the one that is loaded without. One that
 * is loaded under the whole name comes first, other extensions mean something, and shade tables are not searched. */
static void test_map_names_with_an_extension(void) {
    br_pixelmap road = { 0 };
    br_pixelmap wall = { 0 };
    br_pixelmap wall_with_extension = { 0 };
    br_pixelmap shade = { 0 };

    road.identifier = "FT_ROAD";
    wall.identifier = "FT_WALL";
    wall_with_extension.identifier = "FT_WALL.PIX";
    shade.identifier = "FT_SHADE";
    BrMapAdd(&road);
    BrMapAdd(&wall);
    BrMapAdd(&wall_with_extension);
    BrTableAdd(&shade);
    ExpectTrue("as it is loaded", MapInFile(CHUNKID_MATERIAL_COLOUR_MAP, "FT_ROAD") == &road);
    ExpectTrue("with the extension", MapInFile(CHUNKID_MATERIAL_COLOUR_MAP, "FT_ROAD.PIX") == &road);
    ExpectTrue("in lower case", MapInFile(CHUNKID_MATERIAL_COLOUR_MAP, "FT_ROAD.pix") == &road);
    ExpectTrue("the whole name first", MapInFile(CHUNKID_MATERIAL_COLOUR_MAP, "FT_WALL.PIX") == &wall_with_extension);
    ExpectTrue("another extension", MapInFile(CHUNKID_MATERIAL_COLOUR_MAP, "FT_ROAD.TIF") == NULL);
    ExpectTrue("not loaded", MapInFile(CHUNKID_MATERIAL_COLOUR_MAP, "FT_GRASS.PIX") == NULL);
    ExpectTrue("nothing but an extension", MapInFile(CHUNKID_MATERIAL_COLOUR_MAP, ".PIX") == NULL);
    ExpectTrue("a shade table", MapInFile(CHUNKID_MATERIAL_INDEX_SHADE, "FT_SHADE") == &shade);
    ExpectTrue("a shade table with an extension", MapInFile(CHUNKID_MATERIAL_INDEX_SHADE, "FT_SHADE.PIX") == NULL);
    BrTableRemove(&shade);
    BrMapRemove(&wall_with_extension);
    BrMapRemove(&wall);
    BrMapRemove(&road);
}

static const tC2_test g_tests[] = {
    C2_TEST(any_letter_case),
    C2_TEST(no_such_file),
    C2_TEST(the_right_name_comes_first),
    C2_TEST(map_names_with_an_extension),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("files", g_tests, argc, argv, NULL);
}
