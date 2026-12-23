/* Original assembly of CheckRecoverCost. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00442750
int C2_NAKED C2_HOOK_FASTCALL CheckRecoverCost(void) {
    __asm {
            mov eax, dword ptr [gNet_mode]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            je L00442962
            mov eax, dword ptr [gProgram_state+0x280]
            test eax, eax
            jne L00442958
            mov eax, dword ptr [gRecovery_voucher_count]
            test eax, eax
            jne L00442958
            mov ecx, offset gProgram_state+0xac
            call NetPlayerFromCar
            test eax, eax
            je L004427a1
            mov ecx, offset gProgram_state+0xac
            call NetPlayerFromCar
            mov ecx, dword ptr [eax + 0x80]
            test ecx, ecx
            jne L00442958
    L004427a1:
            mov esi, dword ptr [gNet_mode]
            mov edi, dword ptr [gProgram_state+0x20]
            mov ebp, dword ptr [gCurrent_net_game]
            mov dword ptr [gINT_0067c470], 0
            test esi, esi
            je L004427cd
            mov eax, dword ptr [ebp + 0x74]
            fld dword ptr [eax*4 + gRecovery_cost+0xc]
            jmp L004427d4
    L004427cd:
            fld dword ptr [edi*4 + gRecovery_cost]
    L004427d4:
            fild dword ptr [gProgram_state]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004428bb
            test esi, esi
            je L004427f9
            mov ecx, dword ptr [ebp + 0x74]
            fld dword ptr [ecx*4 + gRecovery_cost+0xc]
            jmp L00442800
    L004427f9:
            fld dword ptr [edi*4 + gRecovery_cost]
    L00442800:
            call _ftol
            mov ebx, eax
            test ebx, ebx
            jle L004428bb
    L0044280f:
            mov eax, dword ptr [gProgram_state+0x1954]
            test eax, eax
            jne L0044282e
            mov eax, dword ptr [gProgram_state+0x1958]
            test eax, eax
            jne L0044282e
            mov eax, dword ptr [gProgram_state+0x195c]
            test eax, eax
            je L004428bb
    L0044282e:
            mov edx, 2
            xor ecx, ecx
            call IRandomBetween
            mov ecx, dword ptr [eax*4 + gProgram_state+0x1954]
            mov esi, dword ptr [gNet_mode]
            mov ebp, dword ptr [gCurrent_net_game]
            test ecx, ecx
            je L004428ad
            dec ecx
            mov dword ptr [eax*4 + gProgram_state+0x1954], ecx
            mov edi, dword ptr [gProgram_state+0x20]
            test esi, esi
            je L0044286f
            mov edx, dword ptr [ebp + 0x74]
            mov eax, dword ptr [edx*4 + gTrade_in_value_APO+0xc]
            jmp L00442876
    L0044286f:
            mov eax, dword ptr [edi*4 + gTrade_in_value_APO]
    L00442876:
            sub ebx, eax
            test esi, esi
            je L00442896
            mov eax, dword ptr [ebp + 0x74]
            mov ecx, dword ptr [gProgram_state]
            mov eax, dword ptr [eax*4 + gTrade_in_value_APO+0xc]
            add ecx, eax
            mov dword ptr [gProgram_state], ecx
            jmp L004428b3
    L00442896:
            mov eax, dword ptr [edi*4 + gTrade_in_value_APO]
            mov ecx, dword ptr [gProgram_state]
            add ecx, eax
            mov dword ptr [gProgram_state], ecx
            jmp L004428b3
    L004428ad:
            mov edi, dword ptr [gProgram_state+0x20]
    L004428b3:
            test ebx, ebx
            jg L0044280f
    L004428bb:
            test esi, esi
            je L004428cb
            mov ecx, dword ptr [ebp + 0x74]
            fld dword ptr [ecx*4 + gRecovery_cost+0xc]
            jmp L004428d2
    L004428cb:
            fld dword ptr [edi*4 + gRecovery_cost]
    L004428d2:
            fild dword ptr [gProgram_state]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L00442917
            call PDGetTotalTime
            add eax, 0x7d0
            mov ecx, 0x11e
            mov dword ptr [gToo_poor_for_recovery_timeout], eax
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0x3e8
            call NewTextHeadupSlot
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00442917:
            test esi, esi
            je L0044293b
            mov edx, dword ptr [ebp + 0x74]
            fld dword ptr [edx*4 + gRecovery_cost+0xc]
            call _ftol
            mov ecx, eax
            call SpendCredits
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0044293b:
            fld dword ptr [edi*4 + gRecovery_cost]
            call _ftol
            mov ecx, eax
            call SpendCredits
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00442958:
            mov dword ptr [gINT_0067c470], 1
    L00442962:
            pop edi
            pop esi
            pop ebp
            mov eax, 1
            pop ebx
            ret
            nop
            nop
            nop
            nop
    }
}
