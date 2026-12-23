/* Original assembly of BonerOpenRemaps. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004cbbb0
C2_NAKED FILE* C2_HOOK_FASTCALL BonerOpenRemaps(const char* pFile_name) {
    __asm {
            mov eax, dword ptr [gPedsFolder]
            sub esp, 0x100
            mov edx, offset gApplication_path
            push esi
            mov esi, ecx
            push eax
            lea ecx, [esp + 8]
            call PathCat
            lea edx, [esp + 4]
            lea ecx, [esp + 4]
            push offset gMatchString_0065e65c
            call PathCat
            lea edx, [esp + 4]
            lea ecx, [esp + 4]
            push esi
            call PathCat
            mov edx, offset gFile_mode_rb
            lea ecx, [esp + 4]
            call DRfopen
            pop esi
            add esp, 0x100
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
