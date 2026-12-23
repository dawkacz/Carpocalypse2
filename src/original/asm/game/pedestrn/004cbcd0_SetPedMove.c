/* Original assembly of SetPedMove. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004cbcd0
void C2_NAKED C2_HOOK_FASTCALL SetPedMove(tPedestrian* pPed, int pMove_action, int pWalk_speed_factor, int pArg4, int pArg5, int pArg6, int pAction) {
    __asm {
            sub esp, 0x128
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov esi, edx
            xor ebx, ebx
            mov ecx, dword ptr [edi]
            mov eax, dword ptr [edi + 0x10]
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [esp + 0x10], ebx
            mov edx, dword ptr [ecx]
            mov eax, dword ptr [edx + 0x28]
            movsx edx, byte ptr [ecx + 7]
            mov eax, dword ptr [eax + 0x40]
            mov edx, dword ptr [eax + edx*8]
            movsx eax, word ptr [ecx + 0x1e]
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [esp + 0x18], eax
            movsx edx, word ptr [ecx + 0x1c]
            mov dword ptr [esp + 0x20], edx
            call GetCharacterMatrixPtr
            lea ecx, [eax + 0x24]
            mov dword ptr [esp + 0x28], ecx
            mov ecx, dword ptr [ecx]
            mov dword ptr [esp + 0x2c], ecx
            mov edx, dword ptr [eax + 0x28]
            mov dword ptr [esp + 0x30], edx
            mov eax, dword ptr [eax + 0x2c]
            mov dword ptr [esp + 0x34], eax
            mov eax, dword ptr [esp + 0x14c]
            cmp eax, ebx
            jl L004cbd48
            cmp esi, ebx
            jl L004cbd48
            cmp dword ptr [edi + 0x10], 6
            je L004cbd48
            mov dword ptr [edi + 0x10], eax
    L004cbd48:
            cmp dword ptr [gDrunk_pedestrians], ebx
            je L004cbd57
            mov eax, 4
            jmp L004cbd98
    L004cbd57:
            cmp dword ptr [gDancing_peds], ebx
            je L004cbd66
            mov eax, 3
            jmp L004cbd98
    L004cbd66:
            cmp dword ptr [gPanicking_peds], ebx
            je L004cbd75
            mov eax, 5
            jmp L004cbd98
    L004cbd75:
            mov ecx, dword ptr [edi]
            mov eax, dword ptr [ecx + 0xc]
            mov ecx, dword ptr [gPed_flags_0058f2e4]
            test ecx, eax
            je L004cbd8b
            mov eax, 1
            jmp L004cbd98
    L004cbd8b:
            test dword ptr [gPed_flags_0058f2e4+0x8], eax
            je L004cbda8
            mov eax, 2
    L004cbd98:
            mov edx, esi
            shl edx, 3
            sub edx, esi
            add edx, eax
            mov esi, dword ptr [edx*4 + gPed_move_fsm+0x4]
    L004cbda8:
            cmp esi, 0x70
            je L004cbdb7
            cmp esi, 0x1f
            je L004cbdb7
            cmp esi, 0x6f
            jne L004cbdbe
    L004cbdb7:
            mov dword ptr [edi + 0x10], 1
    L004cbdbe:
            mov eax, dword ptr [edi + 0xc]
            cmp eax, ebx
            je L004cbde4
            cmp esi, 0x70
            je L004cbde4
            cmp esi, 0x1f
            je L004cbde4
            cmp esi, 0x28
            je L004cbde4
            cmp esi, 0x29
            je L004cbde4
            cmp esi, 0x2a
            je L004cbde4
            mov dword ptr [eax + 0x80], ebx
    L004cbde4:
            mov ebp, dword ptr [esp + 0x144]
    L004cbdeb:
            fld dword ptr [gPedestrian_speed_factor]
            fcomp dword ptr [gConst_replay_rate_zero]
            fild dword ptr [esp + 0x13c]
            fnstsw ax
            test ah, 0x40
            jne L004cbe0b
            fdiv dword ptr [gPedestrian_speed_factor]
    L004cbe0b:
            mov eax, dword ptr [esp + 0x148]
            mov ecx, dword ptr [esp + 0x140]
            fstp dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x14]
            push eax
            push ebp
            push ecx
            mov ecx, dword ptr [edi]
            push edx
            mov edx, esi
            call SetCharacterMove
            mov ebx, eax
            cmp ebx, 2
            jne L004cbe7c
            mov eax, esi
            shl eax, 3
            sub eax, esi
            mov esi, dword ptr [eax*4 + gPed_move_fsm+0x4]
            cmp esi, -2
            jg L004cbe7c
            push esi
            lea ecx, [esp + 0x3c]
            push 0x58f418
            push ecx
            call sprintf
            mov edx, dword ptr [edi]
            add esp, 0xc
            lea ecx, [esp + 0x38]
            mov eax, dword ptr [edx]
            xor edx, edx
            cmp esi, -2
            push eax
            setne dl
            add edx, 0xa1
            push ecx
            push edx
            call FatalError
            add esp, 0xc
    L004cbe7c:
            cmp esi, -1
            je L004cbe98
            cmp ebx, 2
            jne L004cbe98
            mov eax, dword ptr [esp + 0x10]
            inc eax
            cmp eax, 0xa
            mov dword ptr [esp + 0x10], eax
            jl L004cbdeb
    L004cbe98:
            cmp dword ptr [esp + 0x10], 0xa
            jl L004cbec9
            push esi
            lea eax, [esp + 0x3c]
            push 0x58f418
            push eax
            call sprintf
            mov ecx, dword ptr [edi]
            add esp, 0xc
            lea eax, [esp + 0x38]
            mov edx, dword ptr [ecx]
            push edx
            push eax
            push 0xa3
            call FatalError
            add esp, 0xc
    L004cbec9:
            mov ecx, dword ptr [edi]
            mov edx, dword ptr [edi + 0x10]
            mov eax, dword ptr [esp + 0x24]
            add ecx, 0x8c
            fild dword ptr [esp + 0x13c]
            push ecx
            mov ecx, dword ptr [esp + 0x2c]
            push edx
            push eax
            mov eax, dword ptr [esp + 0x14c]
            lea edx, [esp + 0x38]
            push ecx
            push edx
            push eax
            push ebp
            push ecx
            mov edx, dword ptr [esp + 0x40]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fild dword ptr [esp + 0x38]
            push ecx
            mov ecx, dword ptr [esp + 0x40]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push esi
            push ecx
            mov ecx, edi
            call PipeSinglePedMove
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x128
            ret 0x14
            nop
    }
}
