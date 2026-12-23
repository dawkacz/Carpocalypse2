#include "sys_conf.h"

#include "core/fw/assocarr.h"
#include "core/fw/brprintf.h"
#include "core/fw/diag.h"
#include "core/fw/fwsetup.h"
#include "core/host/hostcfg.h"
#include "core/std/brstdlib.h"

// GLOBAL: CARMA2_HW 0x0066c870
const br_token valid_system_config_tokens[] = {
    BRT_BRENDER_PATH_STR,
    BRT_BRENDER_DRIVERS_STR,
    BRT_DEFAULT_DEVICE_STR,
    BRT_BRENDER_DEVICES_STR,
    BR_NULL_TOKEN,
};

br_boolean C2_HOOK_STDCALL Is_Valid_Sys_Config_Token(br_token t) {
    const br_token *tokens;
    br_boolean found;

    tokens = valid_system_config_tokens;
    found = 0;
    for (; *tokens != BR_NULL_TOKEN; ) {
        if (t == *tokens++) {
            found = 1;
            break;
        }
    }
    return found;
}

#ifdef CARPOCALYPSE2_MATCHING
extern br_associative_array* C2_HOOK_CDECL BrAssociativeArrayAllocate();
extern br_error C2_HOOK_STDCALL BrAssociativeArrayQuery(br_associative_array* pArray, br_token t, br_value* pValue);
extern br_error C2_HOOK_STDCALL BrAssociativeArraySetEntry(br_associative_array* pArray, br_token t, br_value v);
extern C2_NORETURN void C2_HOOK_CDECL BrFailure();
extern char* C2_HOOK_CDECL BrGetEnv();
extern br_int_32 C2_HOOK_CDECL BrSprintf();
extern char* C2_HOOK_CDECL BrStrNCpy();
extern br_error C2_HOOK_CDECL BrSystemConfigQueryString();
extern const char* C2_HOOK_CDECL HostDefaultDevice();
extern br_error C2_HOOK_CDECL HostIniQuery();
extern br_boolean C2_HOOK_CDECL HostIniSectionExists();
extern br_error C2_HOOK_CDECL HostRegistryQuery();
extern br_framework_state fw;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_0066c968[];
extern char gFloat_0066c8c4[];
extern char gFloat_0066c918[];
extern char gFloat_0066c9f4[];
extern char gFloat_0066ca0c[];
extern char gFloat_0066ca20[];
extern char gFloat_0066ca54[];
extern char gFloat_0066ca90[];
extern char gFloat_0066cabc[];
extern char gString_0066c884[];
extern char gString_0066c894[];
extern char gString_0066c8a4[];
extern char gString_0066c8b4[];
extern char gString_0066c8d8[];
extern char gString_0066c8e8[];
extern char gString_0066c8f8[];
extern char gString_0066c908[];
extern char gString_0066c99c[];
extern char gString_0066c9ac[];
extern char gString_0066c9bc[];
extern char gString_0066c9c8[];
extern char gString_0066c9d8[];
extern char gString_0066c9e4[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_0066c968[];
extern char gMatchFloat_0066c8c4[];
extern char gMatchFloat_0066c918[];
extern char gMatchFloat_0066c9f4[];
extern char gMatchFloat_0066ca0c[];
extern char gMatchFloat_0066ca20[];
extern char gMatchFloat_0066ca54[];
extern char gMatchFloat_0066ca90[];
extern char gMatchFloat_0066cabc[];
extern char gMatchString_0066c884[];
extern char gMatchString_0066c894[];
extern char gMatchString_0066c8a4[];
extern char gMatchString_0066c8b4[];
extern char gMatchString_0066c8d8[];
extern char gMatchString_0066c8e8[];
extern char gMatchString_0066c8f8[];
extern char gMatchString_0066c908[];
extern char gMatchString_0066c99c[];
extern char gMatchString_0066c9ac[];
extern char gMatchString_0066c9bc[];
extern char gMatchString_0066c9c8[];
extern char gMatchString_0066c9d8[];
extern char gMatchString_0066c9e4[];
#endif
// FUNCTION: CARMA2_HW 0x005308b0
br_boolean C2_HOOK_STDCALL LoadIniEntry(char* ini_file, char* section_name, br_token t, char* Entry) {
    br_uint_16 size;
    char temp[255];
    br_value v;

    HostIniQuery(ini_file, section_name, Entry, temp, sizeof(temp), &size);
    if (size != 0) {
        v.cstr = temp;
        BrAssociativeArraySetEntry(fw.sys_config, t, v);
        return 1;
    }
    return 0;
}

br_error C2_HOOK_STDCALL LoadIniConfig(char* ini_file, char* section_name) {

    if (!HostIniSectionExists(ini_file, section_name)) {
        return 0x1002;
    }
    LoadIniEntry(ini_file, section_name, BRT_BRENDER_PATH_STR, "BRENDER_PATH");
    LoadIniEntry(ini_file, section_name, BRT_BRENDER_DRIVERS_STR, "BRENDER_DRIVERS");
    LoadIniEntry(ini_file, section_name, BRT_BRENDER_DEVICES_STR, "BRENDER_DEVICES");
    LoadIniEntry(ini_file, section_name, BRT_DEFAULT_DEVICE_STR, "BRENDER_DOS_GFX");
    LoadIniEntry(ini_file, section_name, BRT_DEFAULT_DEVICE_STR, "BR_DEFAULT_DEVICE");
    return 0;
}

// FUNCTION: CARMA2_HW 0x00530920
br_boolean C2_HOOK_STDCALL LoadRegistryEntry(char* Reg_Path, void* hKey, br_token t, char* Entry) {
    char Temp[255];
    br_uint_16 size;
    br_value v;
    br_error r;

    r = HostRegistryQuery(hKey, Reg_Path, Entry, Temp, sizeof(Temp), &size);
    if (r != 0) {
        return 0;
    }
    v.cstr = Temp;
    BrAssociativeArraySetEntry(fw.sys_config, t, v);
    return 1;
}

br_error C2_HOOK_STDCALL LoadRegistryConfig(char* Reg_Path, void* hKey) {

    if (!LoadRegistryEntry(Reg_Path, hKey, BRT_BRENDER_PATH_STR, "BRENDER_PATH")) {
        return 0x1002;
    }
    if (!LoadRegistryEntry(Reg_Path, hKey, BRT_BRENDER_DRIVERS_STR, "BRENDER_DRIVERS")) {
        return 0x1002;
    }
    if (!LoadRegistryEntry(Reg_Path, hKey, BRT_BRENDER_DEVICES_STR, "BRENDER_DEVICES")) {
        return 0x1002;
    }
    if (!LoadRegistryEntry(Reg_Path, hKey, BRT_DEFAULT_DEVICE_STR, "BRENDER_DOS_GFX")) {
        return 0x1002;
    }
    if (!LoadRegistryEntry(Reg_Path, hKey, BRT_DEFAULT_DEVICE_STR, "BR_DEFAULT_DEVICE")) {
        return 0x1002;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00530990
br_error C2_HOOK_STDCALL BrSetDefaultConfig(br_token t, char* Entry) {
    char Reg_Path[255];
    int v0;
    int v1;
    int v2;
    br_value v;

    v0 = 1;
    v1 = 3;
    v2 = 0;
    BrSprintf(Reg_Path, "%s\\%d.%d.%d", "SOFTWARE\\Argonaut\\BRender", v0, v1, v2);
    if (LoadRegistryEntry(Reg_Path, NULL, t, Entry)) {
        return 0;
    }

    if (LoadIniEntry("BRender.ini", "BRender", t, Entry) != 0) {
        return 0;
    }

    v.cstr = BrGetEnv(Entry);
    if (v.cstr != NULL) {
        BrAssociativeArraySetEntry(fw.sys_config, t, v);
    }
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/brender/core/v1db/sys_conf/00530460_BrSystemConfigBegin.c"
#else
// FUNCTION: CARMA2_C 0x00530460
br_error C2_HOOK_CDECL BrSystemConfigBegin(void) {
    char temp[255];
    br_value v;

    fw.sys_config = BrAssociativeArrayAllocate();
    if (fw.sys_config == NULL) {
        BrFailure("System config associative array allocate failed.\n");
        return 0x1002;
    }
    BrSetDefaultConfig(BRT_BRENDER_PATH_STR, "BRENDER_PATH");
    BrSetDefaultConfig(BRT_BRENDER_DRIVERS_STR, "BRENDER_DRIVERS");
    BrSetDefaultConfig(BRT_BRENDER_DRIVERS_STR, "BR_DRIVERS");
    BrSetDefaultConfig(BRT_BRENDER_DEVICES_STR, "BRENDER_DEVICES");
    BrSetDefaultConfig(BRT_BRENDER_DEVICES_STR, "BR_DEVICES");
    BrSetDefaultConfig(BRT_DEFAULT_DEVICE_STR, "BRENDER_DOS_GFX");
    BrSetDefaultConfig(BRT_DEFAULT_DEVICE_STR, "BRENDER_DEFAULT_DEVICE");
    BrSetDefaultConfig(BRT_DEFAULT_DEVICE_STR, "BR_DEFAULT_DEVICE");
    BrSystemConfigQueryString(BRT_DEFAULT_DEVICE_STR, temp, sizeof(temp));
    if (temp[0] == '\0') {
        v.cstr = HostDefaultDevice();
        BrAssociativeArraySetEntry(fw.sys_config, BRT_DEFAULT_DEVICE_STR, v);
    }
    BrSystemConfigQueryString(BRT_BRENDER_PATH_STR, temp, sizeof(temp));
    if (temp[0] == '\0') {
        v.cstr = "dat;../dat;../../dat;../../../dat;../../../../dat";
        BrAssociativeArraySetEntry(fw.sys_config, BRT_BRENDER_PATH_STR, v);
    }
    return 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/brender/core/v1db/sys_conf/00530a90_BrSystemConfigLoad.c"
#else
// FUNCTION: CARMA2_C 0x00530a90
br_error C2_HOOK_CDECL BrSystemConfigLoad(br_token t, char* Param1, void* Param2) {

    switch (t) {
    case BRT_REGISTRY_STR:
        return LoadRegistryConfig(Param1, Param2);
        break;
    case BRT_INI_STR:
        return LoadIniConfig(Param1, Param2);
        break;
    default:
        BrFailure("Invalid system config load token. Must be REGISTRY or INI");
        return 0x1002;
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/brender/core/v1db/sys_conf/00530d80_BrSystemConfigSetString.c"
#else
// FUNCTION: CARMA2_C 0x00530d80
br_error C2_HOOK_CDECL BrSystemConfigSetString(br_token t, const char* string) {
    br_value v;

    if (!Is_Valid_Sys_Config_Token(t)) {
        BrFailure("Not a valid system configuration token.\n");
        return 0x1002;
    }
    v.cstr = string;
    return BrAssociativeArraySetEntry(fw.sys_config, t, v);
}
#endif

#ifdef C2_USE_ASM
#include "asm/brender/core/v1db/sys_conf/00530de0_BrSystemConfigQueryString.c"
#else
// FUNCTION: CARMA2_C 0x00530de0
br_error C2_HOOK_CDECL BrSystemConfigQueryString(br_token t, char* string, int max_size) {
    br_error r;
    br_value v;

    if (!Is_Valid_Sys_Config_Token(t)) {
        BrFailure("Not a valid system configuration token.\n");
        return 0x1002;
    }
    r = BrAssociativeArrayQuery(fw.sys_config, t, &v);
    if (r == 0) {
        if (v.cstr != NULL) {
            BrStrNCpy(string, v.cstr, max_size);
            return 0;
        } else {
            string[0] = '\0';
            return 0;
        }
    } else {
        string[0] = '\0';
        return r;
    }
}
#endif
