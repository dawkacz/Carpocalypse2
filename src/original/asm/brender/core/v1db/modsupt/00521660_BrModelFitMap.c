/* Original assembly of BrModelFitMap. modsupt.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00521660
C2_NAKED br_matrix34* C2_HOOK_CDECL BrModelFitMap(br_model* model, int axis_0, int axis_1, br_matrix34* transform) {
    __asm {
            sub esp, 0x18
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x30]
            push esi
            push edi
            push ebp
            call BrMatrix34Identity
            mov eax, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x34]
            add esp, 4
            lea esi, [esp + 0x10]
            lea ecx, [eax + eax*2]
            lea edx, [edx + edx*2]
            shl ecx, 2
            shl edx, 2
            lea edi, [ecx + gMatchFloat_00663348]
            lea eax, [ebp + 8]
            fld dword ptr [edx + gMatchData_0066334c]
            fld dword ptr [ecx + gMatchData_00663350]
            fld dword ptr [ecx + gMatchData_00663350]
            fld dword ptr [edx + gMatchData_0066334c]
            fld dword ptr [ecx + gMatchData_0066334c]
            fxch st(3)
            fmulp st(4), st(0)
            fld dword ptr [edx + gMatchData_00663350]
            fxch st(3)
            fmul dword ptr [edx + gMatchData_00663350]
            lea ebx, [edx + gMatchFloat_00663348]
            mov edx, edi
            fsubp st(4), st(0)
            _emit 0xd9
        _emit 0x07
            fxch st(4)
            fstp dword ptr [esp + 0x10]
            _emit 0xd9
        _emit 0x03
            fld dword ptr [ecx + gMatchData_0066334c]
            fxch st(4)
            fmulp st(5), st(0)
            _emit 0xd9
        _emit 0x03
            fxch st(1)
            fmulp st(3), st(0)
            fxch st(2)
            fsubp st(4), st(0)
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x07
            fmulp st(2), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            mov ecx, ebx
            mov edi, 3
            fstp dword ptr [esp + 0x18]
    L0052170a:
            mov ebx, dword ptr [ecx]
            add ecx, 4
            mov dword ptr [eax - 8], ebx
            mov ebx, dword ptr [edx]
            mov dword ptr [eax - 4], ebx
            mov ebx, dword ptr [esi]
            mov dword ptr [eax], ebx
            add edx, 4
            add esi, 4
            add eax, 0xc
            dec edi
            jne L0052170a
            mov eax, dword ptr [esp + 0x2c]
            lea edx, [esp + 0x1c]
            mov esi, 3
            lea ecx, [eax + 0x34]
            mov eax, ecx
    L00521739:
            _emit 0xd9
        _emit 0x00
            fld dword ptr [eax + 0xc]
            fmul dword ptr [gMatchFloat_0058b7ac]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058b7ac]
            add eax, 4
            add edx, 4
            faddp st(1), st(0)
            dec esi
            fchs
            fstp dword ptr [edx - 4]
            jne L00521739
            lea edx, [esp + 0x10]
            mov esi, 3
    L00521765:
            fld dword ptr [ecx + 0xc]
            _emit 0xd8
        _emit 0x19
            fnstsw ax
            test ah, 0x40
            jne L00521790
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 0xc]
            fmul dword ptr [gMatchFloat_0058b7ac]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058b7ac]
            fsubp st(1), st(0)
            fdivr qword ptr [gMatchDouble_0058b7d0]
            _emit 0xd9
        _emit 0x1a
            jmp L00521796
    L00521790:
            mov dword ptr [edx], 0x3f800000
    L00521796:
            add ecx, 4
            add edx, 4
            dec esi
            jne L00521765
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x10]
            push ecx
            push edx
            push eax
            push ebp
            call BrMatrix34PreScale
            mov ecx, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x30]
            mov eax, dword ptr [esp + 0x2c]
            add esp, 0x10
            push ecx
            push edx
            push eax
            push ebp
            call BrMatrix34PreTranslate
            add esp, 0x10
            mov eax, ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
