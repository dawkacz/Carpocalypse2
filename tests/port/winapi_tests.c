/* Tests of what the original code asks Windows for (c2_windows.h): memory, the registry, ini files and DLLs. On Windows
 * they run against Windows itself, elsewhere against our stand-ins (src/port/winapi), and expect the same of both. */
#include "carpocalypse2_macros.h"
#include "c2_windows.h"
#include "drmem.h"
#include "loading1.h"

#include "core/host/himage.h"
#include "core/host/hostcfg.h"

#include "test_harness.h"

#include <brender/brender.h>

#include <string.h>

/* drmem.c */
extern br_size_t gPage_size;

/* What BRender returns when it finds no setting. */
#define NOT_FOUND 0x1002

#define NO_FILE ".\\c2_winapi_tests_no_such_file.ini"

/* A block is the size that was asked for and keeps what is in it. The original also visits each page of a large block, to
 * have it in memory at once: that must neither end late nor change anything. */
static void test_memory(void) {
    static const br_size_t sizes[] = { 1, 100, 65536, 65537, 40 * 65536 + 3 };
    size_t i;
    br_size_t j;

    ExpectTrue("nothing for no bytes", DRStdlibAllocate(0, BR_MEMORY_SCRATCH) == NULL);
    for (i = 0; i < CARPOCALYPSE2_ASIZE(sizes); i++) {
        br_uint_8* block = DRStdlibAllocate(sizes[i], BR_MEMORY_SCRATCH);
        int same = 1;

        if (!ExpectTrue("block", block != NULL)) {
            return;
        }
        for (j = 0; j < sizes[i]; j++) {
            block[j] = (br_uint_8)(j * 7 + i);
        }
        TouchMemoryPages(block, sizes[i]);
        for (j = 0; j < sizes[i]; j++) {
            same = same && block[j] == (br_uint_8)(j * 7 + i);
        }
        ExpectTrue("contents kept", same);
        DRStdlibFree(block);
    }
    ExpectTrue("page size known", gPage_size >= 4096 && (gPage_size & (gPage_size - 1)) == 0);
}

#ifndef _WIN32
/* TouchMemoryPages goes through a block in steps of what it reads from dwOemId. Windows has 0 there, or a small number. Our
 * stand-in must have the page size, or a call before the first large block would never end. */
static void test_page_size(void) {
    SYSTEM_INFO info = { 0, 0 };

    GetSystemInfo(&info);
    ExpectTrue("a page size", info.dwPageSize >= 4096 && (info.dwPageSize & (info.dwPageSize - 1)) == 0);
    ExpectInt("where TouchMemoryPages reads it", (int)info.dwOemId, (int)info.dwPageSize);
}
#endif

/* AddressSanitizer asks for its options here, when the suite is built with it: malloc() returns NULL for more memory than
 * there is, as it does without it. By itself it ends the program. ASAN_OPTIONS adds to this. */
const char* __asan_default_options(void);
const char* __asan_default_options(void) {
    return "allocator_may_return_null=1";
}

/* More memory than there is: the game can ask not to end over it, and gets NULL. */
static void test_out_of_memory(void) {
    SetNonFatalAllocationErrors();
    ExpectTrue("no block", DRStdlibAllocate((br_size_t)0 - 65536, BR_MEMORY_SCRATCH) == NULL);
    ResetNonFatalAllocationErrors();
}

/* The original ends the game here. Getting past the call is what is tested. */
static void test_free_of_nothing(void) {
    DRStdlibFree(NULL);
}

/* The data is in DATA, whatever the registry of a computer with the original game says. */
static void test_source_location(void) {
    char location[256] = "?";

    ExpectInt("found", GetRegisterSourceLocation(location), 1);
    ExpectStr("folder", location, "DATA");
}

/* BRender looks for its settings in the registry and in an ini file. Without them it gets to know that, and an empty text,
 * not one that nobody has written. */
static void test_brender_settings(void) {
    char text[16];
    br_uint_16 size = 77;
    HKEY key;

    ExpectInt("no such key", (int)RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\c2_winapi_tests_no_such_key", 0, KEY_READ, &key), ERROR_FILE_NOT_FOUND);
    ExpectInt("registry", (int)HostRegistryQuery(NULL, "SOFTWARE\\c2_winapi_tests_no_such_key", "BRENDER_PATH", text, sizeof(text), &size), NOT_FOUND);
    ExpectInt("registry, length", size, 0);

    ExpectInt("section of an ini file", HostIniSectionExists(NO_FILE, "BRENDER"), 0);
    size = 77;
    strcpy(text, "unwritten");
    HostIniQuery(NO_FILE, "BRENDER", "BRENDER_PATH", text, sizeof(text), &size);
    ExpectInt("ini file, length", size, 0);
    ExpectStr("ini file, text", text, "");
}

/* For a key that is not there, the caller's default is copied as far as it fits. */
static void test_ini_default(void) {
    char text[8];

    ExpectInt("length", (int)GetPrivateProfileStringA("section", "key", "road", text, sizeof(text), NO_FILE), 4);
    ExpectStr("text", text, "road");
    ExpectInt("cut off, length", (int)GetPrivateProfileStringA("section", "key", "roadkill", text, 5, NO_FILE), 4);
    ExpectStr("cut off, text", text, "road");
}

/* A DLL that is not there is no DLL: BRender goes on to look for a driver that is built in. */
static void test_missing_dll(void) {
    ExpectTrue("as BRender loads it", HostImageLoad("c2_winapi_tests_no_such_dll") == NULL);
    ExpectTrue("as QuickTime is looked for", GetModuleHandleA("c2_winapi_tests_no_such_dll") == NULL);
}

static const tC2_test g_tests[] = {
    C2_TEST(memory),
#ifndef _WIN32
    C2_TEST(page_size),
#endif
    C2_TEST(out_of_memory),
    C2_TEST(free_of_nothing),
    C2_TEST(source_location),
    C2_TEST(brender_settings),
    C2_TEST(ini_default),
    C2_TEST(missing_dll),
};

int main(int argc, char** argv) {
    return C2_RUN_TESTS("winapi", g_tests, argc, argv, NULL);
}
