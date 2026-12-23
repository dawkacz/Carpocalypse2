/* Original assembly of SkidSection. skidmark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e9f20
int C2_NAKED C2_HOOK_FASTCALL SkidSection(tS16* pSkid_id, br_vector3* pSkid_start, br_vector3* pSkid_end, br_material* pMaterial, br_vector3* pPos, br_vector3* pNorm, br_vector3* pPrev_pos, br_vector3* pPrev_norm, br_scalar pTexture_start, br_scalar pTexture_step) {
    __asm {
            sub esp, 8
            mov eax, dword ptr [esp + 0x20]
            push ebx
            push ebp
            push esi
            fld dword ptr [eax + 4]
            mov esi, dword ptr [esp + 0x24]
            push edi
            fld dword ptr [eax + 8]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fmulp st(4), st(0)
            mov dword ptr [esp + 0x28], ecx
            fmulp st(2), st(0)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchFloat_0058ae90]
            fnstsw ax
            test ah, 1
            jne L004ea2a0
            mov ebx, dword ptr [esp + 0x24]
            mov ebp, dword ptr [esp + 0x2c]
            fld dword ptr [ebx + 4]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [ebp + 4]
            fld dword ptr [ebx + 8]
            fxch st(3)
            fmulp st(4), st(0)
            fld dword ptr [esi + 4]
            fld dword ptr [ebp + 8]
            fxch st(3)
            fmulp st(4), st(0)
            fxch st(3)
            faddp st(4), st(0)
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x06
            _emit 0xd8
        _emit 0x0b
            faddp st(5), st(0)
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fxch st(4)
            fmulp st(2), st(0)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x0e
            faddp st(1), st(0)
            fsubp st(1), st(0)
            fabs
            fcomp dword ptr [gMatchFloat_0058ae94]
            fnstsw ax
            test ah, 0x41
            je L004ea2a0
            mov ax, word ptr [ecx]
            mov edi, dword ptr [esp + 0x1c]
            cmp ax, 0x64
            jae L004ea1a0
            and eax, 0xffff
            mov dword ptr [esp + 0x30], eax
            lea ecx, [eax*8]
            sub ecx, eax
            lea eax, [ecx*4 + gSkids]
            mov ecx, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x24], eax
            mov eax, dword ptr [eax]
            cmp ecx, dword ptr [eax + 0x1c]
            jne L004ea1a0
            mov ecx, dword ptr [esp + 0x30]
            mov eax, ecx
            fld dword ptr [esp + 0x38]
            shl eax, 3
            sub eax, ecx
            mov eax, dword ptr [eax*4 + gSkids]
            fld dword ptr [eax + 0x44]
            fld dword ptr [eax + 0x48]
            fld dword ptr [eax + 0x4c]
            fxch st(2)
            fst dword ptr [esp + 0x30]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x30]
            fxch st(4)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fstp st(1)
            fld st(0)
            fadd st(0), st(0)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            fcomp st(2)
            fxch st(1)
            fnstsw ax
            test ah, 1
            jne L004ea19c
            fadd st(0), st(0)
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            je L004ea1a0
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            mov eax, dword ptr [eax*4 + gSkids]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x34]
            fxch st(2)
            fst dword ptr [esp + 0x30]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcomp dword ptr [gMatchFloat_0058ae9c]
            fnstsw ax
            test ah, 0x41
            je L004ea1a0
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x22
            fld dword ptr [edi + 8]
            fsub dword ptr [edx + 8]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld st(1)
            fmul st(0), st(2)
            _emit 0xd9
        _emit 0x03
            fld dword ptr [ebx + 8]
            fxch st(2)
            faddp st(3), st(0)
            _emit 0xd8
        _emit 0x27
            fxch st(1)
            fsub dword ptr [edi + 8]
            fxch st(2)
            fsqrt
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fmul st(0), st(4)
            fxch st(2)
            fchs
            fmulp st(3), st(0)
            fst dword ptr [esp + 0x30]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x0d
        _emit 0xa0
        _emit 0xae
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fabs
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L004ea1a0
            fld dword ptr [ebp + 8]
            fld dword ptr [ebx + 8]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x03
            fxch st(3)
            fsub dword ptr [edx + 8]
            fxch st(2)
            fsub dword ptr [ebp + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x22
            fxch st(3)
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            fxch st(1)
            fmulp st(2), st(0)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            _emit 0xd8
        _emit 0x1d
        _emit 0xa4
        _emit 0xae
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L004ea1a0
            mov ecx, dword ptr [esp + 0x38]
            mov eax, dword ptr [esp + 0x34]
            push ecx
            mov ecx, dword ptr [esp + 0x28]
            push eax
            push ebx
            call StretchMark
            xor ecx, ecx
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x20]
            push eax
            mov cx, word ptr [edx]
            lea edx, [ecx*8]
            sub edx, ecx
            mov edx, dword ptr [edx*4 + gSkids]
            add edx, 0x2c
            call PipeSingleSkidAdjustment
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0x20
    L004ea19c:
            fstp st(0)
            fstp st(0)
    L004ea1a0:
            mov eax, ebp
            mov ecx, dword ptr [eax]
            mov dword ptr [edx], ecx
            mov ecx, dword ptr [eax + 4]
            mov dword ptr [edx + 4], ecx
            mov ecx, ebx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [edx + 8], eax
            mov edx, dword ptr [ecx]
            mov dword ptr [edi], edx
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [edi + 4], eax
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [edi + 8], ecx
            mov eax, dword ptr [gCurrent_skid]
            and eax, 0xffff
            mov edi, dword ptr [esp + 0x20]
            mov edx, eax
            shl edx, 3
            sub edx, eax
            mov eax, dword ptr [edx*4 + gSkids]
            mov byte ptr [eax + 0x20], 0
            mov eax, dword ptr [gCurrent_skid]
            and eax, 0xffff
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            mov edx, dword ptr [ecx*4 + gSkids]
            mov dword ptr [edx + 0x1c], edi
            mov ecx, dword ptr [gCurrent_skid]
            and ecx, 0xffff
            mov edx, dword ptr [esi]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            shl eax, 2
            lea ecx, [eax + gSkids+0x4]
            mov dword ptr [eax + gSkids+0x4], edx
            mov edx, dword ptr [esi + 4]
            mov dword ptr [ecx + 4], edx
            mov edx, dword ptr [esi + 8]
            mov dword ptr [ecx + 8], edx
            mov ecx, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x34]
            push ecx
            push edx
            push ebx
            mov edx, ebp
            lea ecx, [eax + gSkids]
            call StretchMark
            mov ecx, dword ptr [gCurrent_skid]
            and ecx, 0xffff
            push edi
            lea eax, [ecx*8]
            sub eax, ecx
            mov edx, dword ptr [eax*4 + gSkids]
            add edx, 0x2c
            call PipeSingleSkidAdjustment
            mov cx, word ptr [gCurrent_skid]
            mov edx, dword ptr [esp + 0x28]
            mov word ptr [edx], cx
            mov eax, dword ptr [gCurrent_skid]
            and eax, 0xffff
            mov ecx, 0x64
            inc eax
            cdq
            idiv ecx
            xor eax, eax
            mov word ptr [gCurrent_skid], dx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0x20
    L004ea2a0:
            pop edi
            pop esi
            pop ebp
            mov word ptr [ecx], 0xffff
            mov eax, 1
            pop ebx
            add esp, 8
            ret 0x20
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
