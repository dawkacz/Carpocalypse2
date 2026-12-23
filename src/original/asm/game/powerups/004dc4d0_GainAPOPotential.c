/* Original assembly of GainAPOPotential. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004dc4d0
int C2_NAKED C2_HOOK_FASTCALL GainAPOPotential(tPowerup* powerup, tCar_spec* car) {
    __asm {
            sub esp, 0x14
            push ebx
            push ebp
            push esi
            mov esi, edx
            push edi
            mov edi, dword ptr [gPowerup_array]
            mov edx, ecx
            mov eax, 0x2fa0be83
            sub edx, edi
            imul edx
            sar edx, 5
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, dword ptr [esi + 0x18b8]
            mov dword ptr [esp + 0x10], edx
            mov edx, dword ptr [esi + 0x18b4]
            mov dword ptr [esp + 0x18], edx
            mov edx, dword ptr [esi + 0x18bc]
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [ecx + 0x24]
            mov dword ptr [esp + 0x20], edx
            mov edx, dword ptr [eax]
            test edx, edx
            je L004dc5b0
            mov edi, dword ptr [eax + 4]
            test edi, edi
            je L004dc5a6
            mov edi, dword ptr [eax + 8]
            test edi, edi
            je L004dc5a6
            mov ebx, dword ptr [esi + 0x18b4]
            add ebx, edx
            mov dword ptr [esi + 0x18b4], ebx
            mov edx, dword ptr [gInitial_powerup_slots]
            mov eax, ebx
            cmp eax, edx
            jle L004dc551
            mov dword ptr [esi + 0x18b4], edx
    L004dc551:
            mov eax, dword ptr [ecx + 0x24]
            mov ebx, dword ptr [esi + 0x18b8]
            mov eax, dword ptr [eax + 4]
            add ebx, eax
            mov dword ptr [esi + 0x18b8], ebx
            mov edx, dword ptr [gInitial_powerup_slots+0x4]
            mov eax, ebx
            cmp eax, edx
            jle L004dc577
            mov dword ptr [esi + 0x18b8], edx
    L004dc577:
            mov ecx, dword ptr [ecx + 0x24]
            mov edi, dword ptr [esi + 0x18bc]
            mov edx, dword ptr [ecx + 8]
            add edi, edx
            mov dword ptr [esi + 0x18bc], edi
            mov ecx, dword ptr [gInitial_powerup_slots+0x8]
            mov eax, edi
            cmp eax, ecx
            jle L004dc696
            mov dword ptr [esi + 0x18bc], ecx
            jmp L004dc696
    L004dc5a6:
            test edx, edx
            je L004dc5b0
            xor edi, edi
            mov ebp, edx
            jmp L004dc5c6
    L004dc5b0:
            mov ebp, dword ptr [eax + 4]
            test ebp, ebp
            je L004dc5be
            mov edi, 1
            jmp L004dc5c6
    L004dc5be:
            mov ebp, dword ptr [eax + 8]
            mov edi, 2
    L004dc5c6:
            mov edx, dword ptr [esi + edi*4 + 0x18b4]
            lea eax, [ebp + edx]
            mov dword ptr [esi + edi*4 + 0x18b4], eax
            mov ecx, dword ptr [edi*4 + gInitial_powerup_slots]
            cmp eax, ecx
            jle L004dc5ea
            mov dword ptr [esi + edi*4 + 0x18b4], ecx
    L004dc5ea:
            mov eax, dword ptr [esi + edi*4 + 0x18b4]
            sub eax, edx
            jne L004dc696
            mov ecx, 0x32
            mov dword ptr [esp + 0x14], edi
            call PercentageChance
            neg eax
            sbb eax, eax
            and eax, 2
            dec eax
            add edi, eax
            jns L004dc61a
            mov edi, 2
            jmp L004dc621
    L004dc61a:
            cmp edi, 2
            jle L004dc621
            xor edi, edi
    L004dc621:
            mov ebx, dword ptr [esi + edi*4 + 0x18b4]
            lea ecx, [ebp + ebx]
            mov dword ptr [esi + edi*4 + 0x18b4], ecx
            mov edx, dword ptr [edi*4 + gInitial_powerup_slots]
            cmp ecx, edx
            jle L004dc645
            mov dword ptr [esi + edi*4 + 0x18b4], edx
    L004dc645:
            mov ecx, dword ptr [esi + edi*4 + 0x18b4]
            sub ecx, ebx
            jne L004dc686
            add edi, eax
            jns L004dc65b
            mov edi, 2
            jmp L004dc662
    L004dc65b:
            cmp edi, 2
            jle L004dc662
            xor edi, edi
    L004dc662:
            mov ebx, dword ptr [esi + edi*4 + 0x18b4]
            add ebx, ebp
            mov dword ptr [esi + edi*4 + 0x18b4], ebx
            mov eax, dword ptr [edi*4 + gInitial_powerup_slots]
            mov ecx, ebx
            cmp ecx, eax
            jle L004dc686
            mov dword ptr [esi + edi*4 + 0x18b4], eax
    L004dc686:
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x10]
            sub edi, ecx
            add eax, edi
            mov dword ptr [esp + 0x10], eax
    L004dc696:
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esi + 0x18b4]
            cmp edx, eax
            jne L004dc706
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esi + 0x18b8]
            cmp eax, ecx
            jne L004dc706
            mov ecx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esi + 0x18bc]
            cmp ecx, eax
            jne L004dc706
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004dc6e9
            mov edx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [edx + 0x74]
            mov ecx, dword ptr [eax*4 + gPotential_substitution_value_APO+0xc]
            call EarnCredits
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret
    L004dc6e9:
            mov ecx, dword ptr [gProgram_state+0x20]
            mov ecx, dword ptr [ecx*4 + gPotential_substitution_value_APO]
            call EarnCredits
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret
    L004dc706:
            mov eax, dword ptr [esp + 0x10]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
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
            nop
    }
}
