/* Original assembly of PDS3GetWorkingDirectory. win32_sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00569b30
C2_NAKED const char* C2_HOOK_FASTCALL PDS3GetWorkingDirectory(void) {
    __asm {
            push ebp
            mov ebp, esp
            push ecx
            push esi
            mov dword ptr [ebp - 4], ecx
            cmp dword ptr [gS3_working_directory_initialized], 0
            jne L00569b7c
            mov byte ptr [gS3_working_directory], 0
            push offset gS3_working_directory
            push 0x104
            _emit 0xff
        _emit 0x15
        _emit 0x68
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov esi, eax
            push offset gS3_working_directory
            call strlen
            add esp, 4
            cmp esi, eax
            je L00569b72
            mov byte ptr [gS3_working_directory], 0
    L00569b72:
            mov dword ptr [gS3_working_directory_initialized], 1
    L00569b7c:
            mov eax, offset gS3_working_directory
            pop esi
            mov esp, ebp
            pop ebp
            ret
    }
}
