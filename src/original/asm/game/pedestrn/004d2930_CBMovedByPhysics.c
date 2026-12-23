/* Original assembly of CBMovedByPhysics. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d2930
void C2_NAKED C2_HOOK_FASTCALL CBMovedByPhysics(tPed_character_instance* pCharacter, tPhysics_object* pPhysics, undefined4 pArg3) {
    __asm {
            push ecx
            push ebx
            push ebp
            push esi
            mov esi, edx
            mov ebp, ecx
            push edi
            mov eax, dword ptr [esi]
            push 0x3dcccccd
            mov edi, dword ptr [ebp + 0xe4]
            push 0x3fb1eb85
            mov ecx, dword ptr [eax + 0x50]
            mov dword ptr [edi + 0x1c], ecx
            mov edx, dword ptr [esi]
            mov eax, dword ptr [edx + 0x54]
            mov dword ptr [edi + 0x20], eax
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0x58]
            mov dword ptr [edi + 0x24], edx
            mov eax, dword ptr [esi + 0x68]
            lea edx, [esi + 0x68]
            mov dword ptr [ebp + 0xd8], eax
            mov ecx, dword ptr [esi + 0x6c]
            mov dword ptr [ebp + 0xdc], ecx
            mov eax, dword ptr [esi + 0x70]
            mov dword ptr [ebp + 0xe0], eax
            mov ecx, esi
            _emit 0xd9
        _emit 0x02
            fld dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x70]
            fld st(2)
            fmulp st(3), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(3), st(0)
            fld st(0)
            fmul st(0), st(1)
            faddp st(3), st(0)
            fxch st(2)
            fsqrt
            fxch st(2)
            fstp st(0)
            fstp st(0)
            fstp dword ptr [esp + 0x18]
            call ApplyNonCarTumble
            mov edx, dword ptr [ebp]
            mov bl, 1
            movsx ecx, byte ptr [ebp + 7]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x40]
            mov eax, dword ptr [edx + ecx*8]
            cmp eax, 0x5d
            je L004d29d1
            cmp eax, 0x5e
            je L004d29d1
            cmp eax, 0x61
            jne L004d2ac0
    L004d29d1:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            jne L004d2a9c
            push 0x3fb33333
            push 0x3f19999a
            call FRandomBetween
            fld dword ptr [esp + 0x10]
            fdivr qword ptr [gMatchDouble_0058ab38]
            fmulp st(1), st(0)
            call _ftol
            cmp eax, 0x14
            mov dword ptr [esp + 0x10], eax
            jge L004d2a19
            mov dword ptr [esp + 0x10], 0x14
            jmp L004d2a28
    L004d2a19:
            cmp eax, 0x96
            jle L004d2a28
            mov dword ptr [esp + 0x10], 0x96
    L004d2a28:
            mov ecx, dword ptr [edi]
            test byte ptr [ecx + 0x14], bl
            je L004d2a41
            mov eax, dword ptr [ecx]
            mov edx, dword ptr [eax + 0x28]
            movsx eax, byte ptr [ecx + 5]
            mov ecx, dword ptr [edx + 0x38]
            mov eax, dword ptr [ecx + eax*8 + 4]
            jmp L004d2a46
    L004d2a41:
            call GetRootObject
    L004d2a46:
            mov ecx, dword ptr [eax + 0x258]
            test ecx, ecx
            je L004d2aa4
            mov ecx, dword ptr [edi]
            test byte ptr [ecx + 0x14], bl
            je L004d2a69
            mov edx, dword ptr [ecx]
            movsx ecx, byte ptr [ecx + 5]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x38]
            mov eax, dword ptr [edx + ecx*8 + 4]
            jmp L004d2a6e
    L004d2a69:
            call GetRootObject
    L004d2a6e:
            mov eax, dword ptr [eax + 0x258]
            fld dword ptr [eax + 0x88]
            fcomp dword ptr [gFLOAT_0058a9d8]
            fnstsw ax
            test ah, 1
            je L004d2aa4
            fild dword ptr [esp + 0x10]
            fmul qword ptr [gPed_impact_base]
            call _ftol
            mov dword ptr [esp + 0x10], eax
            jmp L004d2aa4
    L004d2a9c:
            mov dword ptr [esp + 0x10], 0
    L004d2aa4:
            call GetTotalTime
            fild dword ptr [esp + 0x10]
            push eax
            push 0
            push 0
            push ecx
            or edx, 0xffffffff
            mov ecx, ebp
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call SetCharacterMoveAR
    L004d2ac0:
            mov ecx, dword ptr [edi]
            test byte ptr [ecx + 0x14], bl
            je L004d2ad9
            mov edx, dword ptr [ecx]
            movsx ecx, byte ptr [ecx + 5]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x38]
            mov eax, dword ptr [edx + ecx*8 + 4]
            jmp L004d2ade
    L004d2ad9:
            call GetRootObject
    L004d2ade:
            mov ecx, dword ptr [eax + 0x258]
            test ecx, ecx
            je L004d2bea
            mov ecx, dword ptr [edi]
            test byte ptr [ecx + 0x14], bl
            je L004d2b05
            mov eax, dword ptr [ecx]
            mov edx, dword ptr [eax + 0x28]
            movsx eax, byte ptr [ecx + 5]
            mov ecx, dword ptr [edx + 0x38]
            mov eax, dword ptr [ecx + eax*8 + 4]
            jmp L004d2b0a
    L004d2b05:
            call GetRootObject
    L004d2b0a:
            mov edx, dword ptr [eax + 0x258]
            fld dword ptr [edx + 0x88]
            fcomp dword ptr [gFLOAT_0058a9d8]
            fnstsw ax
            test ah, 1
            je L004d2bea
            mov al, byte ptr [edi + 4]
            test al, al
            jle L004d2bea
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcomp qword ptr [gPed_kill_min_height]
            fnstsw ax
            test ah, 1
            je L004d2ba2
            push 0x40a00000
            call SRandomPosNeg
            fadd dword ptr [esi + 0x74]
            push 0x40a00000
            fstp dword ptr [esi + 0x74]
            call SRandomPosNeg
            fadd dword ptr [esi + 0x78]
            push 0x40a00000
            fstp dword ptr [esi + 0x78]
            call SRandomPosNeg
            fadd dword ptr [esi + 0x7c]
            fstp dword ptr [esi + 0x7c]
    L004d2ba2:
            fld dword ptr [esi + 0x254]
            fcomp qword ptr [gPed_kill_min_height]
            fnstsw ax
            test ah, 0x41
            je L004d2bea
            fld dword ptr [esi + 0x6c]
            fcomp qword ptr [gMatchDouble_0058ab40]
            fnstsw ax
            test ah, 0x41
            jne L004d2bea
            fld dword ptr [esi + 0x254]
            fcomp qword ptr [gPed_kill_min_height]
            fnstsw ax
            test ah, 1
            je L004d2bea
            push 0xbe99999a
            push 0
            call FRandomBetween
            fadd dword ptr [esi + 0x6c]
            fstp dword ptr [esi + 0x6c]
    L004d2bea:
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L004d2c29
            mov ecx, ebp
            call GetCharacterMatrixPtr
            mov edx, dword ptr [gPedestrian_array]
            mov ecx, edi
            mov esi, eax
            sub ecx, edx
            mov eax, 0x30c30c31
            imul ecx
            mov ecx, edx
            movsx edx, word ptr [edi + 6]
            sar ecx, 4
            mov eax, ecx
            shr eax, 0x1f
            add ecx, eax
            shl edx, 0x10
            or ecx, edx
            mov edx, esi
            call PipeSinglePedPhysics
    L004d2c29:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret 4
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
            nop
    }
}
