/* Original assembly of SetCharacterMoveAR. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d1c60
void C2_NAKED C2_HOOK_FASTCALL SetCharacterMoveAR(tPed_character_instance* pCharacter, int pMove_action, float pSpeed, undefined4 pArg4, undefined4 pArg5, tU32 pTime) {
    __asm {
            mov eax, dword ptr [gPed_676914]
            sub esp, 0x18
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            je L004d1c81
            mov eax, dword ptr [gBOOL_00744804]
            test eax, eax
            je L004d1d62
    L004d1c81:
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            je L004d1c9a
            mov dword ptr [esp + 0x2c], 0
    L004d1c9a:
            mov ecx, esi
            call GetCharacterMatrixPtr
            mov ecx, dword ptr [eax + 0x24]
            lea ebx, [eax + 0x24]
            mov dword ptr [esp + 0x1c], ecx
            mov edx, dword ptr [eax + 0x28]
            mov ecx, dword ptr [esi]
            mov dword ptr [esp + 0x20], edx
            mov eax, dword ptr [eax + 0x2c]
            mov ebp, dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x24], eax
            mov edx, dword ptr [ecx + 0x28]
            movsx eax, byte ptr [esi + 7]
            mov ecx, dword ptr [edx + 0x40]
            mov edx, dword ptr [ecx + eax*8]
            movsx eax, word ptr [esi + 0x1c]
            movsx ecx, word ptr [esi + 0x1e]
            mov dword ptr [esp + 0x14], edx
            mov edx, dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x10], ecx
            mov ecx, dword ptr [esp + 0x30]
            fild dword ptr [esp + 0x10]
            push edx
            push eax
            push ecx
            push ebp
            fstp dword ptr [esp + 0x20]
            mov edx, edi
            mov ecx, esi
            call SetCharacterMove
            cmp edi, -1
            jne L004d1d2c
            movsx edx, word ptr [esi + 0x1e]
            mov dword ptr [esp + 0x2c], edx
            push ebp
            fild dword ptr [esp + 0x30]
            push ecx
            mov ecx, dword ptr [esi + 0xe4]
            fstp dword ptr [esp]
            call PipeSinglePedMoveStatus
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret 0x10
    L004d1d2c:
            mov edx, dword ptr [esp + 0x30]
            lea eax, [esi + 0x8c]
            push eax
            mov eax, dword ptr [esp + 0x38]
            push -1
            push -1
            lea ecx, [esp + 0x28]
            push ebx
            push ecx
            mov ecx, dword ptr [esp + 0x24]
            push edx
            mov edx, dword ptr [esp + 0x2c]
            push eax
            push ebp
            push ecx
            mov ecx, dword ptr [esi + 0xe4]
            push edi
            push edx
            mov edx, dword ptr [esp + 0x44]
            call PipeSinglePedMove
    L004d1d62:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret 0x10
            nop
            nop
            nop
            nop
    }
}
