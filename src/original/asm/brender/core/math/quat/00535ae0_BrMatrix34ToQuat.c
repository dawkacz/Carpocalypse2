/* Original assembly of BrMatrix34ToQuat. quat.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00535ae0
C2_NAKED br_quat* C2_HOOK_CDECL BrMatrix34ToQuat(br_quat* q, const br_matrix34* mat) {
    __asm {
            mov ecx, dword ptr [esp + 8]
            sub esp, 0x14
            _emit 0xd9
        _emit 0x01
            fadd dword ptr [ecx + 0x20]
            fadd dword ptr [ecx + 0x10]
            fcom dword ptr [gMatchData_0058b920]
            fnstsw ax
            test ah, 1
            jne L00535b4f
            fsub dword ptr [gMatchFloat_0058b93c]
            fld dword ptr [gMatchFloat_0058b918]
            fxch st(1)
            fsqrt
            mov eax, dword ptr [esp + 0x18]
            fxch st(1)
            fxch st(1)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            _emit 0xd8
        _emit 0x74
        _emit 0x24
        _emit 0x00
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fmul dword ptr [gMatchFloat_0058b918]
            fstp dword ptr [eax + 0xc]
            fld dword ptr [ecx + 0x14]
            fsub dword ptr [ecx + 0x1c]
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x18
            fld dword ptr [ecx + 0x18]
            fsub dword ptr [ecx + 8]
            fmul st(0), st(1)
            fstp dword ptr [eax + 4]
            fld dword ptr [ecx + 4]
            fsub dword ptr [ecx + 0xc]
            fmul st(0), st(1)
            fstp dword ptr [eax + 8]
            fstp st(0)
            add esp, 0x14
            ret
    L00535b4f:
            fstp st(0)
            fld dword ptr [ecx + 0x10]
            _emit 0xd8
        _emit 0x19
            push edi
            push esi
            xor edx, edx
            push ebp
            push ebx
            mov dword ptr [esp + 0x10], edx
            fnstsw ax
            test ah, 0x41
            jne L00535b70
            mov edx, 1
            mov dword ptr [esp + 0x10], edx
    L00535b70:
            fld dword ptr [ecx + 0x20]
            mov eax, edx
            shl eax, 4
            fcomp dword ptr [eax + ecx]
            fnstsw ax
            test ah, 0x41
            jne L00535b8b
            mov edx, 2
            mov dword ptr [esp + 0x10], edx
    L00535b8b:
            lea eax, [edx*4]
            mov edi, edx
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [eax + gMatchData_0066cc20]
            mov dword ptr [esp + 0x18], eax
            lea edx, [eax*4]
            mov dword ptr [esp + 0x20], edx
            mov edx, dword ptr [edx + gMatchData_0066cc20]
            mov dword ptr [esp + 0x14], edx
            shl edx, 4
            shl eax, 4
            fld dword ptr [edx + ecx]
            fld dword ptr [gMatchFloat_0058b918]
            fxch st(1)
            fadd dword ptr [eax + ecx]
            mov eax, dword ptr [esp + 0x18]
            shl edi, 4
            fsubr dword ptr [edi + ecx]
            mov ecx, dword ptr [esp + 0x14]
            lea esi, [eax + eax*2]
            fsub dword ptr [gMatchFloat_0058b93c]
            lea edx, [ecx + esi]
            lea edi, [ecx + ecx*2]
            mov dword ptr [esp + 0x18], edx
            mov edx, dword ptr [esp + 0x10]
            fsqrt
            lea ebx, [eax + edi]
            add esi, edx
            add edi, edx
            lea edx, [edx + edx*2]
            lea ebp, [eax + edx]
            mov eax, dword ptr [esp + 0x1c]
            add edx, ecx
            mov ecx, dword ptr [esp + 0x28]
            fxch st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fdiv dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058b918]
            fstp dword ptr [ecx + eax]
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x2c]
            fld dword ptr [ecx + eax*4]
            fsub dword ptr [ecx + ebx*4]
            mov eax, dword ptr [esp + 0x28]
            pop ebx
            fmul st(0), st(1)
            fstp dword ptr [eax + 0xc]
            fld dword ptr [ecx + ebp*4]
            fadd dword ptr [ecx + esi*4]
            mov esi, dword ptr [esp + 0x1c]
            pop ebp
            fmul st(0), st(1)
            fstp dword ptr [eax + esi]
            fld dword ptr [ecx + edx*4]
            fadd dword ptr [ecx + edi*4]
            mov ecx, dword ptr [esp + 0xc]
            pop esi
            pop edi
            fmul st(0), st(1)
            fstp dword ptr [eax + ecx*4]
            fstp st(0)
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
            nop
    }
}
