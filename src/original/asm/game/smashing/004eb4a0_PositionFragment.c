/* Original assembly of PositionFragment. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004eb4a0
float C2_NAKED C2_HOOK_FASTCALL PositionFragment(br_actor* pActor, tSmashable_initial_position_spec* pInitial_position, br_actor* pSource_actor, br_vector3* pPosition4, br_vector3* pPosition5, br_actor* pRotation_actor, float* pRandom_ranges, br_matrix34* pPost_matrix) {
    __asm {
            sub esp, 0x1c
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov ebx, ecx
            mov dword ptr [esp + 0x10], 0x3f800000
            mov eax, dword ptr [edi]
            sub eax, 0
            je L004eb5c9
            dec eax
            je L004eb52a
            dec eax
            jne L004eb690
            mov edx, dword ptr [esp + 0x44]
            lea eax, [ebx + 0x2c]
            test edx, edx
            je L004eb4fb
            mov ecx, dword ptr [esp + 0x30]
            mov edi, eax
            push edx
            push eax
            lea esi, [ecx + 0x2c]
            mov ecx, 0xc
            rep movsd
            call BrMatrix34Post
            fld dword ptr [esp + 0x18]
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 0x18
    L004eb4fb:
            mov edx, dword ptr [esp + 0x30]
            mov ecx, 0xc
            mov edi, eax
            lea esi, [edx + 0x2c]
            rep movsd
            mov ecx, dword ptr [esp + 0x3c]
            add ecx, 0x2c
            push ecx
            push eax
            call BrMatrix34Post
            fld dword ptr [esp + 0x18]
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 0x18
    L004eb52a:
            lea ecx, [ebx + 0x2c]
            call FUN_004eb6a0
            mov eax, dword ptr [esp + 0x40]
            lea ebp, [esp + 0x20]
            add edi, 4
            mov esi, eax
            sub ebp, eax
            mov dword ptr [esp + 0x30], 3
    L004eb549:
            test eax, eax
            je L004eb55f
            mov edx, dword ptr [esi + 0xc]
            mov eax, dword ptr [esi]
            push edx
            push eax
            call FRandomBetween
            mov eax, dword ptr [esp + 0x40]
            jmp L004eb565
    L004eb55f:
            fld dword ptr [gFloat_0058aec0]
    L004eb565:
            _emit 0xd9
        _emit 0x07
            mov ecx, dword ptr [esp + 0x30]
            add esi, 4
            fmul st(0), st(1)
            add edi, 4
            dec ecx
            mov dword ptr [esp + 0x30], ecx
            fstp dword ptr [ebp + esi - 4]
            fstp st(0)
            jne L004eb549
            mov ecx, dword ptr [esp + 0x3c]
            lea edx, [esp + 0x20]
            add ecx, 0x2c
            lea eax, [esp + 0x14]
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyV
            mov eax, dword ptr [esp + 0x40]
            add esp, 0xc
            fld dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x00
            fstp dword ptr [ebx + 0x50]
            fld dword ptr [eax + 4]
            fadd dword ptr [esp + 0x18]
            fstp dword ptr [ebx + 0x54]
            fld dword ptr [eax + 8]
            fadd dword ptr [esp + 0x1c]
            fstp dword ptr [ebx + 0x58]
            fld dword ptr [esp + 0x10]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 0x18
    L004eb5c9:
            lea ecx, [ebx + 0x2c]
            call FUN_004eb6a0
            mov eax, dword ptr [edi + 8]
            mov esi, dword ptr [esp + 0x38]
            test eax, eax
            je L004eb5e0
            mov esi, dword ptr [esp + 0x34]
    L004eb5e0:
            lea ebp, [ebx + 0x50]
            mov ecx, esi
            mov edx, ebp
            push 0x3f800000
            mov eax, dword ptr [ecx]
            mov dword ptr [edx], eax
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [edx + 4], eax
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [edx + 8], ecx
            call FRandomPosNeg
            fstp dword ptr [esp + 0x30]
            push 0x3f800000
            call FRandomPosNeg
            fstp dword ptr [esp + 0x40]
            push 0x3f800000
            call FRandomPosNeg
            mov edx, dword ptr [edi + 4]
            fstp dword ptr [esp + 0x3c]
            push edx
            push 0
            call FRandomBetween
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(3)
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x34]
            fdiv dword ptr [edi + 4]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fsqrt
            fdivr dword ptr [esp + 0x34]
            fld st(0)
            fmul dword ptr [esp + 0x30]
            fld st(1)
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            _emit 0xd8
        _emit 0x06
            fxch st(2)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fadd dword ptr [esi + 4]
            fstp dword ptr [ebx + 0x54]
            fadd dword ptr [esi + 8]
            fstp dword ptr [ebx + 0x58]
    L004eb690:
            fld dword ptr [esp + 0x10]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 0x18
            nop
            nop
    }
}
