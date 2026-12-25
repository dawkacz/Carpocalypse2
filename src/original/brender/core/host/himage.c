#include "himage.h"

#include "c2_windows.h"

// FUNCTION: CARMA2_HW 0x0053fb50
void* C2_HOOK_CDECL HostImageLoad(const char* name) {

    return LoadLibraryA(name);
}


// FUNCTION: CARMA2_HW 0x0053fb60
void C2_HOOK_CDECL HostImageUnload(void* image) {

}

// FUNCTION: CARMA2_HW 0x0053fb70
void* C2_HOOK_CDECL HostImageLookupName(void* img, const char* name, br_uint_32 hint) {

    return GetProcAddress((HMODULE)img, name);
}

// FUNCTION: CARMA2_HW 0x0053fb90
void* C2_HOOK_CDECL HostImageLookupOrdinal(void* img, br_uint_32 ordinal) {

    return NULL;
}
