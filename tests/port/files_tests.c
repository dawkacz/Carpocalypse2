/* Tests for the game's files (src/port/files): files in any mix of upper and lower case, the pictures of material files with
 * or without an extension, encoded text files, and the log that the game writes. Windows, and macOS as it comes, find files in another case by
 * themselves, so the same is expected there. */
#include "carpocalypse2_macros.h"
#include "errors.h"
#include "loading1.h"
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
#define CHANGE_FOLDER(P) _chdir(P)
#define utime _utime
#define utimbuf _utimbuf
#else
#include <sys/stat.h>
#include <unistd.h>
#include <utime.h>
#define MAKE_FOLDER(P) mkdir((P), 0700)
#define REMOVE_FOLDER(P) rmdir(P)
#define CHANGE_FOLDER(P) chdir(P)
#endif

extern int gDecode_thing;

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

/* Invariant: the lines of an encoded text file are read as they were before EncodeFile, without comments and empty lines,
 * until the end of the file. While the game wants plain files, encoded lines are passed over like comments, as in the
 * original. */
static void test_encoded_text_is_read(void) {
    static const char* const want[] = { "1.5, -2", "word with @ and / in it", "last" };
    static const char text[] = "1.5, -2 // a comment after a number\r\n// a line of comment\r\n\r\n\r\n  word with @ and / in it\r\nlast";
    int saved = gDecode_thing;
    char line[256];
    FILE* f;
    int i;

    MAKE_FOLDER(FOLDER);
    WriteFileAt(FOLDER "/CODED.TXT", text, 900000000);
    gDecode_thing = 0;
    EncodeFile(FOLDER "/CODED.TXT");
    ExpectInt("the file is encoded", FirstLine(FOLDER "/CODED.TXT")[0], '@');

    gDecode_thing = '@';
    f = PFfopen(FOLDER "/CODED.TXT", "rt");
    for (i = 0; i < 3; i++) {
        ExpectInt("there is more", PFfeof(f), 0);
        ExpectPtr("the line is in the buffer", GetALineWithNoPossibleService(f, line), line);
        ExpectTrue(want[i], strncmp(line, want[i], strlen(want[i])) == 0);
    }
    ExpectTrue("that was the last line", PFfeof(f) != 0);
    ExpectPtr("the end", GetALineWithNoPossibleService(f, line), NULL);
    PFfclose(f);

    gDecode_thing = 0;
    f = PFfopen(FOLDER "/CODED.TXT", "rt");
    ExpectPtr("nothing to read in it", GetALineWithNoPossibleService(f, line), NULL);
    PFfclose(f);

    gDecode_thing = saved;
    remove(FOLDER "/CODED.TXT");
    REMOVE_FOLDER(FOLDER);
}

/* Invariant: a file may have plain lines among the encoded ones; each kind is read for what it is. */
static void test_plain_lines_in_encoded_text(void) {
    int saved = gDecode_thing;
    char line[256];
    FILE* f;

    MAKE_FOLDER(FOLDER);
    WriteFileAt(FOLDER "/MIXED.TXT", "encoded", 900000000);
    gDecode_thing = 0;
    EncodeFile(FOLDER "/MIXED.TXT");
    f = fopen(FOLDER "/MIXED.TXT", "ab");
    fputs("# plain comment\nplain\n", f);
    fclose(f);

    gDecode_thing = '@';
    f = PFfopen(FOLDER "/MIXED.TXT", "rt");
    GetALineWithNoPossibleService(f, line);
    ExpectTrue("the encoded line", strcmp(line, "encoded") == 0);
    GetALineWithNoPossibleService(f, line);
    ExpectTrue("the plain line", strcmp(line, "plain") == 0);
    PFfclose(f);

    gDecode_thing = saved;
    remove(FOLDER "/MIXED.TXT");
    REMOVE_FOLDER(FOLDER);
}

/* Invariant: the game's log has a head and a line for each message, on the disk at once. Where it cannot be written, the
 * game goes on without it. Regression: the game ended with a crash in a folder that it may not write to. */
static void test_log_of_the_game(void) {
    char text[512];
    size_t length;
    FILE* f;

    MAKE_FOLDER(FOLDER);
    ExpectInt("in the folder", CHANGE_FOLDER(FOLDER), 0);
    MAKE_FOLDER("DIAGNOST.TXT"); /* no file can have this name now */
    OpenDiagnostics();
    dr_dprintf("nobody hears %s", "this");
    REMOVE_FOLDER("DIAGNOST.TXT");

    OpenDiagnostics();
    dr_dprintf("message %d", 1);
    dr_dprintf("message %d", 2);
    f = fopen("DIAGNOST.TXT", "r");
    if (ExpectTrue("the log is there", f != NULL)) {
        length = fread(text, 1, sizeof(text) - 1, f);
        text[length] = '\0';
        fclose(f);
        ExpectTrue("head", strncmp(text, "DIAGNOSTIC OUTPUT\n", 18) == 0);
        ExpectTrue("first message", strstr(text, ": message 1\n") != NULL);
        ExpectTrue("second message, after a new line", strstr(text, ": message 2\n") != NULL);
        ExpectTrue("not what was said before the log", strstr(text, "nobody") == NULL);
    }
    ExpectInt("back", CHANGE_FOLDER(".."), 0);
    OpenDiagnostics(); /* lets go of the file in the folder */
    remove(FOLDER "/DIAGNOST.TXT");
    REMOVE_FOLDER(FOLDER);
}

/* Invariant: the game can open a file while it is taking a line apart with strtok, as it does with the dials of a car.
 * Regression: looking for the file's name in other letter cases used strtok as well, and the rest of the line was lost. */
static void test_opening_a_file_within_a_line(void) {
    char line[] = "a,37,b";

    MAKE_FOLDER(FOLDER);
    WriteFileAt(FOLDER "/Dial.txt", "dial", 900000000);
    ExpectTrue("first word", strcmp(strtok(line, ","), "a") == 0);
    ExpectTrue("a file with its name in another case", strcmp(FirstLine(FOLDER "/DIAL.TXT"), "dial") == 0);
    ExpectTrue("second word", strcmp(strtok(NULL, ","), "37") == 0);
    ExpectTrue("third word", strcmp(strtok(NULL, ","), "b") == 0);
    remove(FOLDER "/Dial.txt");
    REMOVE_FOLDER(FOLDER);
}

/* Invariant: the files of a folder may be in a pack next to it, NAME.TWT, or inside, NAME/NAME.TWT. The one next to it counts
 * when both are there, and either way the game asks for its files as if they were in the folder. */
static void test_pack_in_its_folder(void) {
    static const unsigned char empty_pack[8] = { 8, 0, 0, 0, 0, 0, 0, 0 }; /* its size, and how many files are in it */
    static const char* const places[] = { FOLDER "/PACK/PACK.TWT", FOLDER "/PACK.TWT" };
    tTWTVFS twt;
    FILE* f;
    int i;

    InitPackFiles();
    MAKE_FOLDER(FOLDER);
    MAKE_FOLDER(FOLDER "/PACK");
    ExpectInt("no pack", OpenPackFile(FOLDER "/PACK"), -1);
    for (i = 0; i < 2; i++) {
        f = fopen(places[i], "wb");
        fwrite(empty_pack, 1, sizeof(empty_pack), f);
        fclose(f);
        twt = OpenPackFile(FOLDER "/PACK");
        if (ExpectInt(places[i], twt, 0)) {
            ExpectTrue("its files are those of the folder", strcmp(gTwatVfsMountPoints[twt].path, FOLDER "/PACK") == 0);
            ClosePackFile(twt);
        }
        remove(places[i]);
    }
    REMOVE_FOLDER(FOLDER "/PACK");
    REMOVE_FOLDER(FOLDER);
}

static const tC2_test g_tests[] = {
    C2_TEST(any_letter_case),
    C2_TEST(no_such_file),
    C2_TEST(the_right_name_comes_first),
    C2_TEST(map_names_with_an_extension),
    C2_TEST(encoded_text_is_read),
    C2_TEST(plain_lines_in_encoded_text),
    C2_TEST(log_of_the_game),
    C2_TEST(opening_a_file_within_a_line),
    C2_TEST(pack_in_its_folder),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("files", g_tests, argc, argv, NULL);
}
