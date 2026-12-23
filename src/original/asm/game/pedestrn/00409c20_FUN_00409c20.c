/* Original assembly of FUN_00409c20. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00409c20
int C2_NAKED C2_HOOK_FASTCALL FUN_00409c20(tPed_character_instance* pCharacter, undefined4 pTime) {
    __asm {
            push ecx
            push esi
            push edi
            mov esi, ecx
            mov edi, edx
            xor eax, eax
            mov edx, dword ptr [esi]
            movsx ecx, byte ptr [esi + 7]
            mov edx, dword ptr [edx + 0x28]
            mov edx, dword ptr [edx + 0x40]
            mov ecx, dword ptr [edx + ecx*8 + 4]
            mov dx, word ptr [ecx + 0x28]
            mov cl, byte ptr [esi + 9]
            dec dx
            test cl, 2
            mov word ptr [esi + 0x1c], dx
            je L00409c5b
            and cl, 0xfd
            mov byte ptr [esi + 9], cl
            mov eax, dword ptr [gPed_67697c]
            mov ecx, esi
            call dword ptr [eax + 0xc]
    L00409c5b:
            mov cl, byte ptr [esi + 8]
            test cl, cl
            jl L00409c92
            mov dl, byte ptr [esi + 9]
            push edi
            movsx eax, word ptr [esi + 0x20]
            and edx, 4
            mov dword ptr [esp + 0xc], eax
            fild dword ptr [esp + 0xc]
            shr edx, 2
            push edx
            push 0
            push ecx
            movsx edx, cl
            fstp dword ptr [esp]
            mov ecx, esi
            call SetCharacterMove
            mov eax, 1
            pop edi
            pop esi
            pop ecx
            ret
    L00409c92:
            mov word ptr [esi + 0x1c], 0
            pop edi
            pop esi
            pop ecx
            ret
            nop
            nop
            nop
            nop
    }
}
