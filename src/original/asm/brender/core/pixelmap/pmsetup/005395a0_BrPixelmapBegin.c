/* Original assembly of BrPixelmapBegin. pmsetup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005395a0
void C2_NAKED C2_HOOK_CDECL BrPixelmapBegin(void) {
    __asm {
            push esi
            push 0xc
            push 0
            push offset _pixelmap
            call BrMemSet
            add esp, 0xc
            push 0x16
            push 0
            push 0
            call BrResAllocate
            add esp, 0xc
            mov dword ptr [_pixelmap], eax
            mov esi, offset pm_resourceClasses
    L005395ca:
            push esi
            call BrResClassAdd
            add esi, 0x14
            add esp, 4
            cmp esi, offset pmTypeInfo
            jb L005395ca
            push offset Image_BRMAP1
            call BrImageAdd
            add esp, 4
            pop esi
            ret
    }
}
