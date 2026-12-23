/* Original assembly of ZlibFsOpenRead. loadtif_zlib.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051dc10
C2_NAKED void* C2_HOOK_CDECL ZlibFsOpenRead(const char* buffer, br_size_t capacity, br_mode_test_cbfn* cbfn, int* type) {
    __asm {
            mov ecx, dword ptr [esp + 4]
            mov edx, offset gFile_mode_rb
            jmp gzopen
    }
}
