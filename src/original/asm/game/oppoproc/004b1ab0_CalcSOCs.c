/* Original assembly of CalcSOCs. oppoproc.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b1ab0
int C2_NAKED C2_HOOK_FASTCALL CalcSOCs(int pNext_section, int pCount_corners, tCorner* pCorners, tOpponent_spec* pOpponent_spec, tSOC* pSocs, tCar_spec* pCar) {
    __asm {
            sub esp, 0x24
            xor eax, eax
            push esi
            cmp edx, eax
            mov dword ptr [esp + 0xc], edx
            mov dword ptr [esp + 4], eax
            mov esi, ecx
            mov dword ptr [esp + 8], eax
            jle L004b1c8a
            mov ecx, dword ptr [esp + 0x2c]
            push edi
            mov edi, dword ptr [esp + 0x34]
            push ebp
            push ebx
            lea ebp, [ecx + 0x14]
    L004b1ada:
            cmp esi, -1
            je L004b1b75
            mov edx, dword ptr [esp + 0x40]
            lea ebx, [edx + eax*8]
            jmp L004b1af0
    L004b1aec:
            mov eax, dword ptr [esp + 0x10]
    L004b1af0:
            cmp eax, 0xa
            jge L004b1c6f
            cmp esi, dword ptr [ebp]
            je L004b1b75
            mov dx, word ptr [ebp]
            mov ecx, edi
            call GetOpponentsSectionStartNodePoint
            mov edx, esi
            mov ecx, edi
            mov dword ptr [esp + 0x38], eax
            call GetOpponentsSectionFinishNodePoint
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            mov eax, dword ptr [esp + 0x38]
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 8]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcomp dword ptr [ebp - 8]
            fnstsw ax
            test ah, 0x41
            jne L004b1b71
            mov eax, dword ptr [ebx]
            mov edx, dword ptr [esp + 0x10]
            or al, 1
            inc edx
            mov dword ptr [ebx], eax
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [ebx + 4], esi
            mov edx, esi
            mov ecx, edi
            add ebx, 8
            call GetOpponentsNextSection
            mov esi, eax
            cmp esi, -1
            jne L004b1aec
    L004b1b71:
            mov eax, dword ptr [esp + 0x10]
    L004b1b75:
            cmp eax, 0xa
            jge L004b1c6f
            mov ecx, dword ptr [esp + 0x40]
            lea ebx, [ebp + 4]
            mov edx, dword ptr [ecx + eax*8]
            and edx, 0xfffffffe
            mov dword ptr [ecx + eax*8], edx
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [ecx + eax*8 + 4], edx
            fld dword ptr [ebp - 0xc]
            fmul dword ptr [gFLOAT_0058a620]
            fmul dword ptr [gMatchFloat_0058a6a8]
            fmul dword ptr [gMatchFloat_0058a6ac]
            fsqrt
            call _ftol
            mov dword ptr [ebx], eax
            mov eax, dword ptr [ebp]
            cmp esi, eax
            je L004b1beb
    L004b1bbb:
            push 1
            mov edx, esi
            mov ecx, edi
            call GetOpponentsSectionMaxSpeed
            mov ecx, ebx
            cmp dword ptr [ecx], eax
            jle L004b1bd9
            push 1
            mov edx, esi
            mov ecx, edi
            call GetOpponentsSectionMaxSpeed
            mov dword ptr [ebx], eax
    L004b1bd9:
            mov edx, esi
            mov ecx, edi
            call GetOpponentsNextSection
            mov esi, eax
            mov eax, dword ptr [ebp]
            cmp esi, eax
            jne L004b1bbb
    L004b1beb:
            cmp esi, -1
            je L004b1c66
    L004b1bf0:
            mov dx, word ptr [ebp]
            mov ecx, edi
            call GetOpponentsSectionStartNodePoint
            mov edx, esi
            mov ecx, edi
            mov dword ptr [esp + 0x38], eax
            call GetOpponentsSectionFinishNodePoint
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            mov eax, dword ptr [esp + 0x38]
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 8]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcomp dword ptr [ebp - 8]
            fnstsw ax
            test ah, 1
            je L004b1c66
            push 1
            mov edx, esi
            mov ecx, edi
            call GetOpponentsSectionMaxSpeed
            cmp dword ptr [ebx], eax
            jle L004b1c56
            push 1
            mov edx, esi
            mov ecx, edi
            call GetOpponentsSectionMaxSpeed
            mov dword ptr [ebx], eax
    L004b1c56:
            mov edx, esi
            mov ecx, edi
            call GetOpponentsNextSection
            mov esi, eax
            cmp esi, -1
            jne L004b1bf0
    L004b1c66:
            mov eax, dword ptr [esp + 0x10]
            inc eax
            mov dword ptr [esp + 0x10], eax
    L004b1c6f:
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x18]
            inc ecx
            add ebp, 0x1c
            cmp ecx, edx
            mov dword ptr [esp + 0x14], ecx
            jl L004b1ada
            pop ebx
            pop ebp
            pop edi
    L004b1c8a:
            pop esi
            add esp, 0x24
            ret 0x10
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
