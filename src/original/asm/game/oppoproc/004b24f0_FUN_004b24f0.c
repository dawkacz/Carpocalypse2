/* Original assembly of FUN_004b24f0. oppoproc.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b24f0
int C2_NAKED C2_HOOK_FASTCALL FUN_004b24f0(int* pDial_index) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, ecx
            mov ecx, dword ptr [gEffects_outlet]
            push edi
            mov edx, 0xbb8
            call DRS3StartSound
            mov esi, dword ptr [esi]
            lea ebx, [esi - 2]
            mov eax, ebx
            shl eax, 5
            mov edi, dword ptr [eax + gUNK_0065bd80]
            mov ecx, dword ptr [eax + gDial_flic_options]
            inc edi
            cmp edi, ecx
            jne L004b2523
            xor edi, edi
    L004b2523:
            mov esi, ebx
            mov ecx, 1
            shl esi, 5
            mov ebp, dword ptr [esi + gUNK_0065bd80]
            call RemoveTransientBitmaps
            call DontLetFlicFuckWithPalettes
            call TurnFlicTransparencyOn
            mov eax, dword ptr [esi + gDial_flic_options+0x4]
            mov ecx, 0x11f
            shl ebx, 3
            add ebp, ebx
            push eax
            mov edx, dword ptr [ebp*4 + gUNK_0065bd80+0x4]
            call RunFlicAt
            call TurnFlicTransparencyOff
            call LetFlicFuckWithPalettes
            mov ecx, 1
            call RemoveTransientBitmaps
            call DontLetFlicFuckWithPalettes
            call TurnFlicTransparencyOn
            mov ecx, dword ptr [esi + gDial_flic_options+0x4]
            lea edx, [edi + ebx]
            push ecx
            mov ecx, 0x120
            mov edx, dword ptr [edx*4 + gUNK_0065bd80+0x4]
            call RunFlicAt
            call TurnFlicTransparencyOff
            call LetFlicFuckWithPalettes
            mov dword ptr [esi + gUNK_0065bd80], edi
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    }
}
