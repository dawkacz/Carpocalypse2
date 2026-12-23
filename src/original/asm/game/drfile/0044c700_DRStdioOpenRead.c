/* Original assembly of DRStdioOpenRead. drfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044c700
C2_NAKED void* C2_HOOK_CDECL DRStdioOpenRead(const char* name, br_size_t n_magics, br_mode_test_cbfn* identify, int* mode_result) {
    __asm {
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L0044c70e
            mov dword ptr [eax], 0
    L0044c70e:
            mov ecx, dword ptr [esp + 4]
            mov edx, offset gFile_mode_rb
            jmp DRfopen
    }
}
