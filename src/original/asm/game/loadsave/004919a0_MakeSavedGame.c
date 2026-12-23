/* Original assembly of MakeSavedGame. loadsave.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004919a0
void C2_NAKED C2_HOOK_FASTCALL MakeSavedGame(tSave_game* pSave_game) {
    __asm {
            mov eax, dword ptr [gProgram_state+0x20]
            push ebx
            mov ebx, ecx
            push esi
            push edi
            mov edi, offset gProgram_state+0x1a5e
            mov dword ptr [ebx + 0x208], eax
            mov dword ptr [ebx], 0x12345678
            mov ecx, dword ptr [gProgram_state+0x84]
            mov dword ptr [ebx + 0x20c], ecx
            mov edx, dword ptr [gProgram_state+0x78]
            mov dword ptr [ebx + 0x308], edx
            mov eax, dword ptr [gIs_boundary_race]
            mov dword ptr [ebx + 0x30c], eax
            mov ecx, dword ptr [gProgram_state]
            mov dword ptr [ebx + 0x204], ecx
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [ebx + 0x12]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [ebx + 4]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, offset gProgram_state+0x1a10
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [ebx + 0x52]
            call PDGetCurrentTime
            lea ecx, [ebx + 0x32]
            call PDGetCurrentDate
            mov ecx, dword ptr [gNumber_of_races]
            xor eax, eax
            test ecx, ecx
            jle L00491a6b
            mov edx, offset gRace_list+0x184
            lea ecx, [ebx + 0x74]
    L00491a53:
            mov esi, dword ptr [edx]
            inc eax
            mov dword ptr [ecx], esi
            mov esi, dword ptr [gNumber_of_races]
            add ecx, 4
            add edx, 0x244
            cmp eax, esi
            jl L00491a53
    L00491a6b:
            mov ecx, dword ptr [gProgram_state+0x88]
            lea edi, [ebx + 0x214]
            mov dword ptr [ebx + 0x210], ecx
            mov edx, dword ptr [gProgram_state+0x8c]
            mov ecx, 0x3c
            mov esi, offset gProgram_state+0x1aa0
            mov dword ptr [ebx + 0x304], edx
            xor eax, eax
            rep movsd
            lea ecx, [ebx + 0x31c]
    L00491a9d:
            mov edx, dword ptr [eax + gCurrent_APO_levels]
            add eax, 4
            mov dword ptr [ecx - 0xc], edx
            mov edx, dword ptr [eax + gCamera_to_world+0x2c]
            mov dword ptr [ecx], edx
            add ecx, 4
            cmp eax, 0xc
            jl L00491a9d
            pop edi
            pop esi
            pop ebx
            ret
            nop
            nop
            nop
    }
}
