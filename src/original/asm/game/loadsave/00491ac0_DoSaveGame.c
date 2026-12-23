/* Original assembly of DoSaveGame. loadsave.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00491ac0
void C2_NAKED C2_HOOK_FASTCALL DoSaveGame(void) {
    __asm {
            mov eax, dword ptr [gNet_mode]
            sub esp, 0x428
            test eax, eax
            push esi
            jne L00491b9c
            push offset gSaved_games_filename
            mov edx, offset gApplication_path
            lea ecx, [esp + 8]
            call PathCat
            lea ecx, [esp + 4]
            call PDFileUnlock
            mov edx, offset gMatchString_00658744
            lea ecx, [esp + 4]
            call DRfopen
            mov esi, eax
            test esi, esi
            je L00491b9c
            push 2
            xor edx, edx
            mov ecx, esi
            call PFfseek
            mov ecx, dword ptr [gProgram_state+0x1964]
            mov eax, dword ptr [gProgram_state+0x1960]
            mov edx, dword ptr [gProgram_state+0x1968]
            mov dword ptr [gCurrent_APO_potential_levels+0x4], ecx
            mov ecx, dword ptr [gProgram_state+0x1958]
            mov dword ptr [gCurrent_APO_potential_levels], eax
            mov eax, dword ptr [gProgram_state+0x1954]
            mov dword ptr [gCurrent_APO_potential_levels+0x8], edx
            mov edx, dword ptr [gProgram_state+0x195c]
            mov dword ptr [gCurrent_APO_levels+0x4], ecx
            lea ecx, [esp + 0x104]
            mov dword ptr [gCurrent_APO_levels], eax
            mov dword ptr [gCurrent_APO_levels+0x8], edx
            call MakeSavedGame
            mov edx, 0x328
            lea ecx, [esp + 0x104]
            call SplungeSomeData
            mov edx, 1
            lea ecx, [esp + 0x104]
            push esi
            push 0x328
            call PFfwrite
            mov ecx, esi
            call PFfclose
            mov dword ptr [gSave_game_out_of_sync], 0
    L00491b9c:
            pop esi
            add esp, 0x428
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
    }
}
