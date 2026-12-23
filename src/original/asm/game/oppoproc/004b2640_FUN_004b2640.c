/* Original assembly of FUN_004b2640. oppoproc.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b2640
int C2_NAKED C2_HOOK_FAKE_THISCALL FUN_004b2640(int* pDial_index, undefined4 pArg2, int pX_offset, undefined4 pArg3) {
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov eax, dword ptr [edi]
            add eax, -2
            mov ecx, eax
            shl ecx, 5
            mov esi, dword ptr [ecx + gDial_flic_options]
            dec esi
            js L004b2734
            mov edx, dword ptr [gUNK_006918cc]
            lea eax, [esi + eax*8]
            mov ecx, dword ptr [edx + 0x120]
            mov edx, dword ptr [gReal_graf_data_index]
            lea eax, [eax*4 + gUNK_0065bd80+0x4]
            mov ecx, dword ptr [ecx + edx*4 + 0x60]
            mov edx, dword ptr [esp + 0x14]
            lea ecx, [ecx + edx + 3]
    L004b2685:
            cmp ecx, dword ptr [eax]
            jge L004b269a
            dec esi
            sub eax, 4
            test esi, esi
            jge L004b2685
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
    L004b269a:
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0xbb8
            call DRS3StartSound
            mov ebx, dword ptr [edi]
            mov ecx, 1
            sub ebx, 2
            mov edi, ebx
            shl edi, 5
            mov ebp, dword ptr [edi + gUNK_0065bd80]
            call RemoveTransientBitmaps
            call DontLetFlicFuckWithPalettes
            call TurnFlicTransparencyOn
            mov ecx, dword ptr [edi + gDial_flic_options+0x4]
            shl ebx, 3
            add ebp, ebx
            push ecx
            mov ecx, 0x11f
            mov edx, dword ptr [ebp*4 + gUNK_0065bd80+0x4]
            call RunFlicAt
            call TurnFlicTransparencyOff
            call LetFlicFuckWithPalettes
            mov ecx, 1
            call RemoveTransientBitmaps
            call DontLetFlicFuckWithPalettes
            call TurnFlicTransparencyOn
            mov edx, dword ptr [edi + gDial_flic_options+0x4]
            lea eax, [esi + ebx]
            push edx
            mov ecx, 0x120
            mov edx, dword ptr [eax*4 + gUNK_0065bd80+0x4]
            call RunFlicAt
            call TurnFlicTransparencyOff
            call LetFlicFuckWithPalettes
            mov dword ptr [edi + gUNK_0065bd80], esi
    L004b2734:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret 8
            nop
            nop
            nop
    }
}
