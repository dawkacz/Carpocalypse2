/* Original assembly of DoPostRace. structur.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e3440
int C2_NAKED C2_HOOK_FASTCALL DoPostRace(tRace_result pRace_result) {
    __asm {
            push ecx
            push ebx
            push ebp
            xor edx, edx
            push esi
            cmp ecx, 3
            push edi
            mov dword ptr [esp + 0x10], edx
            jne L004e3611
            mov eax, dword ptr [gCurrent_race+0x98]
            mov ecx, dword ptr [eax + 0x184]
            inc ecx
            mov dword ptr [eax + 0x184], ecx
            mov eax, dword ptr [gProgram_state+0x84]
            cmp eax, edx
            je L004e34a2
            mov eax, dword ptr [gNumber_of_races]
            xor ecx, ecx
            lea edx, [eax - 1]
            call IRandomBetween
            lea ecx, [eax + eax*8]
            mov dword ptr [gProgram_state+0x78], eax
            shl ecx, 4
            add ecx, eax
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx*4 + gRace_list+0x240]
            mov dword ptr [gCurrent_race_group], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L004e34a2:
            mov eax, dword ptr [gCurrent_race+0x98]
            cmp dword ptr [eax + 0x190], edx
            je L004e3564
            mov esi, dword ptr [gCurrent_race_group]
            mov eax, dword ptr [gRace_groups]
            add esi, 0xc
            mov dword ptr [gIs_boundary_race], edx
            mov ecx, esi
            mov dword ptr [gCurrent_race_group], esi
            sub ecx, eax
            mov eax, 0x2aaaaaab
            imul ecx
            mov eax, dword ptr [gCountRaceGroups]
            sar edx, 1
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            cmp edx, eax
            jl L004e3538
            mov esi, 1
            mov dword ptr [gProgram_state+0x84], esi
            call DoGameCompletedAnimation
            mov ecx, 5
            call FrontEndProcessMenus
            mov edx, dword ptr [gNumber_of_races]
            xor ecx, ecx
            dec edx
            call IRandomBetween
            lea ecx, [eax + eax*8]
            mov dword ptr [gProgram_state+0x78], eax
            shl ecx, 4
            add ecx, eax
            mov dword ptr [esp + 0x10], esi
            mov eax, esi
            mov edx, dword ptr [ecx*4 + gRace_list+0x240]
            mov dword ptr [gCurrent_race_group], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L004e3538:
            mov ecx, dword ptr [esi + 4]
            mov eax, 0xe1fc780f
            sub ecx, offset gRace_list
            imul ecx
            add edx, ecx
            sar edx, 9
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [gProgram_state+0x78], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L004e3564:
            mov ebp, dword ptr [gCurrent_race_group]
            xor eax, eax
            mov esi, 0x2710
            mov ebx, dword ptr [ebp]
            cmp ebx, edx
            jle L004e359c
            mov edx, dword ptr [ebp + 4]
            mov edi, dword ptr [esp + 0x10]
            add edx, 0x184
    L004e3585:
            mov ecx, dword ptr [edx]
            cmp ecx, esi
            jge L004e358f
            mov esi, ecx
            mov edi, eax
    L004e358f:
            inc eax
            add edx, 0x244
            cmp eax, ebx
            jl L004e3585
            jmp L004e35a0
    L004e359c:
            mov edi, dword ptr [esp + 0x10]
    L004e35a0:
            test esi, esi
            je L004e35da
            mov dword ptr [gIs_boundary_race], 1
            mov ecx, dword ptr [ebp + 8]
            sub ecx, offset gRace_list
            mov eax, 0xe1fc780f
            imul ecx
            add edx, ecx
            mov eax, dword ptr [esp + 0x10]
            sar edx, 9
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov dword ptr [gProgram_state+0x78], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L004e35da:
            mov eax, dword ptr [ebp + 4]
            lea edx, [edi + edi*8]
            shl edx, 4
            add edx, edi
            lea ecx, [eax + edx*4]
            mov eax, 0xe1fc780f
            sub ecx, offset gRace_list
            imul ecx
            add edx, ecx
            mov eax, dword ptr [esp + 0x10]
            sar edx, 9
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov dword ptr [gProgram_state+0x78], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L004e3611:
            cmp dword ptr [gNo_credits_APO_restore], edx
            jne L004e3647
            mov edx, dword ptr [gMoney_pre_race]
            mov eax, dword ptr [gAPO_pre_race]
            mov ecx, dword ptr [gAPO_pre_race+0x4]
            mov dword ptr [gProgram_state], edx
            mov edx, dword ptr [gAPO_pre_race+0x8]
            mov dword ptr [gProgram_state+0x1954], eax
            mov dword ptr [gProgram_state+0x1958], ecx
            mov dword ptr [gProgram_state+0x195c], edx
    L004e3647:
            mov eax, dword ptr [esp + 0x10]
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    }
}
