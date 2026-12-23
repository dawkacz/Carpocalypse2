/* Original assembly of SetCharacterDirection. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040a730
void C2_NAKED C2_HOOK_FASTCALL SetCharacterDirection(tPed_character_instance* pPed, const br_vector3* pDir, const br_vector3* pUp) {
    __asm {
            sub esp, 0x140
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov dword ptr [esp + 0x78], edx
            mov cl, byte ptr [esi + 7]
            test cl, cl
            jl L0040aeb9
            test byte ptr [esi + 0x14], 4
            je L0040a762
            mov eax, dword ptr [gPed_676914]
            xor ebp, ebp
            cmp eax, ebp
            je L0040aeb9
            jmp L0040a764
    L0040a762:
            xor ebp, ebp
    L0040a764:
            cmp edx, ebp
            jne L0040a785
            lea eax, [esi + 0xc0]
            lea ebx, [esi + 0xcc]
            mov dword ptr [esp + 0x78], eax
            mov dword ptr [esp + 0x7c], 1
            jmp L0040a825
    L0040a785:
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            _emit 0xd9
        _emit 0x02
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_00589368]
            fnstsw ax
            test ah, 0x41
            jne L0040a7ea
            fdivr qword ptr [gMatchDouble_00589370]
            _emit 0xd9
        _emit 0x02
            fmul st(0), st(1)
            fstp dword ptr [esi + 0xc0]
            fld dword ptr [edx + 4]
            fmul st(0), st(1)
            fstp dword ptr [esi + 0xc4]
            fld dword ptr [edx + 8]
            fmul st(0), st(1)
            fstp dword ptr [esi + 0xc8]
            fstp st(0)
            jmp L0040a802
    L0040a7ea:
            fstp st(0)
            mov dword ptr [esi + 0xc0], 0x3f800000
            mov dword ptr [esi + 0xc4], ebp
            mov dword ptr [esi + 0xc8], ebp
    L0040a802:
            mov ebx, dword ptr [esp + 0x154]
            lea edx, [esi + 0xcc]
            mov eax, ebx
            mov dword ptr [esp + 0x7c], ebp
            mov edi, dword ptr [eax]
            mov dword ptr [edx], edi
            mov edi, dword ptr [eax + 4]
            mov dword ptr [edx + 4], edi
            mov eax, dword ptr [eax + 8]
            mov dword ptr [edx + 8], eax
    L0040a825:
            mov edx, dword ptr [esi]
            movsx ecx, cl
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x40]
            mov ecx, dword ptr [edx + ecx*8 + 4]
            mov dword ptr [esp + 0x8c], ecx
            mov cl, byte ptr [esi + 4]
            test cl, cl
            jge L0040a847
            lea edi, [esi + 0x2c]
            jmp L0040a860
    L0040a847:
            mov edi, dword ptr [esi + 0xe8]
            cmp edi, ebp
            jne L0040a860
            mov eax, dword ptr [eax + 0x30]
            movsx edx, cl
            mov ecx, dword ptr [eax + edx*8 + 4]
            mov edi, dword ptr [ecx]
            add edi, 0x2c
    L0040a860:
            lea ebp, [esi + 0x8c]
            lea edx, [esp + 0xc0]
            push ebp
            push edx
            call BrMatrix34Inverse
            lea eax, [edi + 0x24]
            add esp, 8
            mov ecx, eax
            fstp st(0)
            mov edx, dword ptr [ecx]
            mov dword ptr [esp + 0x80], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [esp + 0x84], edx
            lea edx, [esp + 0xc0]
            mov ecx, dword ptr [ecx + 8]
            push edx
            mov dword ptr [esp + 0x8c], ecx
            xor ecx, ecx
            mov dword ptr [eax], ecx
            lea eax, [esp + 0x94]
            push edi
            push eax
            mov dword ptr [edi + 0x28], ecx
            mov dword ptr [edi + 0x2c], ecx
            call BrMatrix34Mul
            add esp, 0xc
            test ebx, ebx
            je L0040a947
            fld dword ptr [ebx + 4]
            fld dword ptr [ebx + 8]
            _emit 0xd9
        _emit 0x03
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_00589368]
            fnstsw ax
            test ah, 0x41
            jne L0040a933
            fdivr qword ptr [gMatchDouble_00589370]
            fld dword ptr [ebx + 4]
            fld dword ptr [ebx + 8]
            _emit 0xd9
        _emit 0x03
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x48]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            fstp dword ptr [esp + 0x50]
            fstp st(0)
            jmp L0040a95f
    L0040a933:
            fstp st(0)
            mov dword ptr [esp + 0x48], 0x3f800000
            mov dword ptr [esp + 0x4c], 0
            jmp L0040a957
    L0040a947:
            mov dword ptr [esp + 0x48], 0
            mov dword ptr [esp + 0x4c], 0x3f800000
    L0040a957:
            mov dword ptr [esp + 0x50], 0
    L0040a95f:
            mov ecx, dword ptr [esp + 0x78]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_00589368]
            fnstsw ax
            test ah, 0x41
            jne L0040a9d0
            fdivr qword ptr [gMatchDouble_00589370]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x60]
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            fstp dword ptr [esp + 0x68]
            fstp st(0)
            jmp L0040a9ea
    L0040a9d0:
            fstp st(0)
            mov dword ptr [esp + 0x60], 0x3f800000
            mov dword ptr [esp + 0x64], 0
            mov dword ptr [esp + 0x68], 0
    L0040a9ea:
            mov eax, dword ptr [esp + 0x8c]
            mov ecx, dword ptr [eax + 0x40]
            mov dword ptr [esp + 0x24], ecx
            mov edx, dword ptr [eax + 0x44]
            mov dword ptr [esp + 0x28], edx
            mov eax, dword ptr [eax + 0x48]
            mov dword ptr [esp + 0x2c], eax
            mov eax, dword ptr [esi + 0xbc]
            test eax, eax
            je L0040aae2
            fld dword ptr [gFloat_0058935c]
            _emit 0xd8
        _emit 0x20
            fld dword ptr [esp + 0x24]
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            fmul dword ptr [eax + 0x20]
            fld dword ptr [gFloat_0058935c]
            fld dword ptr [esp + 0x28]
            fxch st(3)
            faddp st(2), st(0)
            fld dword ptr [gFloat_0058935c]
            fld dword ptr [esp + 0x2c]
            fxch st(3)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            _emit 0xd8
        _emit 0x20
            fxch st(3)
            _emit 0xd8
        _emit 0x08
            fld dword ptr [esp + 0x24]
            fxch st(4)
            fmul dword ptr [eax + 0x24]
            fxch st(4)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(4), st(0)
            fxch st(3)
            fstp dword ptr [esp + 0x28]
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            _emit 0xd8
        _emit 0x08
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [eax + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(2), st(0)
            fxch st(1)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_00589368]
            fnstsw ax
            test ah, 0x41
            jne L0040aac6
            fdivr qword ptr [gMatchDouble_00589370]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            fstp st(0)
            jmp L0040aae2
    L0040aac6:
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x24], 0x3f800000
            mov dword ptr [esp + 0x28], 0
            mov dword ptr [esp + 0x2c], 0
    L0040aae2:
            lea ecx, [esp + 0x6c]
            lea edx, [esp + 0x48]
            push ecx
            lea ecx, [esp + 0x64]
            call DropPointOntoPlane
            lea eax, [esp + 0x3c]
            lea edx, [esp + 0x48]
            push eax
            lea ecx, [esp + 0x28]
            call DropPointOntoPlane
            fld dword ptr [esp + 0x70]
            fld dword ptr [esp + 0x6c]
            fmul dword ptr [esp + 0x6c]
            fld dword ptr [esp + 0x74]
            fxch st(2)
            fmul dword ptr [esp + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x74]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_00589368]
            fnstsw ax
            test ah, 0x41
            jne L0040ab67
            fdivr qword ptr [gMatchDouble_00589370]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x6c]
            fxch st(1)
            fmul dword ptr [esp + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x74]
            fxch st(1)
            fstp dword ptr [esp + 0x54]
            fxch st(1)
            fstp dword ptr [esp + 0x58]
            fstp dword ptr [esp + 0x5c]
            jmp L0040ab81
    L0040ab67:
            fstp st(0)
            mov dword ptr [esp + 0x54], 0x3f800000
            mov dword ptr [esp + 0x58], 0
            mov dword ptr [esp + 0x5c], 0
    L0040ab81:
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fmul dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_00589368]
            fnstsw ax
            test ah, 0x41
            jne L0040abe2
            fdivr qword ptr [gMatchDouble_00589370]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x44]
            jmp L0040abfc
    L0040abe2:
            fstp st(0)
            mov dword ptr [esp + 0x3c], 0x3f800000
            mov dword ptr [esp + 0x40], 0
            mov dword ptr [esp + 0x44], 0
    L0040abfc:
            fld dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x54]
            fmul dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x5c]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            lea ecx, [esp + 0x54]
            lea edx, [esp + 0x3c]
            push ecx
            lea ecx, [esp + 0x1c]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x14]
            call OrthogonalVector
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_00589368]
            fnstsw ax
            test ah, 0x41
            jne L0040ac97
            fdivr qword ptr [gMatchDouble_00589370]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            jmp L0040acb1
    L0040ac97:
            fstp st(0)
            mov dword ptr [esp + 0x30], 0x3f800000
            mov dword ptr [esp + 0x34], 0
            mov dword ptr [esp + 0x38], 0
    L0040acb1:
            mov eax, dword ptr [esp + 0x10]
            lea edx, [esp + 0x30]
            push eax
            mov ecx, ebp
            call DRMatrix34RotateCos
            fld dword ptr [esp + 0x48]
            fchs
            fld dword ptr [esp + 0x50]
            fmul dword ptr [esp + 0x50]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x1c], 0
            mov dword ptr [esp + 0x18], ecx
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_00589368]
            fnstsw ax
            test ah, 0x41
            jne L0040ad20
            fdivr qword ptr [gMatchDouble_00589370]
            mov dword ptr [esp + 0x34], 0
            fld st(0)
            fmul dword ptr [esp + 0x50]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x38]
            jmp L0040ad3a
    L0040ad20:
            fstp st(0)
            mov dword ptr [esp + 0x30], 0x3f800000
            mov dword ptr [esp + 0x34], 0
            mov dword ptr [esp + 0x38], 0
    L0040ad3a:
            mov eax, dword ptr [esp + 0x4c]
            lea edx, [esp + 0x30]
            push eax
            lea ecx, [esp + 0xf4]
            call DRMatrix34RotateCos
            lea ecx, [esp + 0xf0]
            push ecx
            push ebp
            call BrMatrix34Pre
            fld dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x5c]
            fmul dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x64]
            fxch st(2)
            fmul dword ptr [esp + 0x6c]
            fxch st(2)
            fmul dword ptr [esp + 0x70]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            add esp, 8
            lea edx, [esp + 0x60]
            lea ecx, [esp + 0x18]
            faddp st(1), st(0)
            push edx
            lea edx, [esp + 0x58]
            fstp dword ptr [esp + 0x14]
            call DRVector3SafeCross
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_00589368]
            fnstsw ax
            test ah, 0x41
            jne L0040adfb
            fdivr qword ptr [gMatchDouble_00589370]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            jmp L0040ae15
    L0040adfb:
            fstp st(0)
            mov dword ptr [esp + 0x30], 0x3f800000
            mov dword ptr [esp + 0x34], 0
            mov dword ptr [esp + 0x38], 0
    L0040ae15:
            mov eax, dword ptr [esp + 0x10]
            lea edx, [esp + 0x30]
            push eax
            lea ecx, [esp + 0x124]
            call DRMatrix34RotateCos
            lea ecx, [esp + 0x120]
            lea edx, [esi + 0x5c]
            push ecx
            push ebp
            push edx
            call BrMatrix34Mul
            add esp, 0xc
            lea eax, [esp + 0x90]
            push ebp
            push eax
            call BrMatrix34Post
            fld dword ptr [esp + 0x88]
            fadd dword ptr [esp + 0xbc]
            add esp, 8
            lea ecx, [esp + 0x90]
            push ecx
            push edi
            fstp dword ptr [esp + 0xbc]
            fld dword ptr [esp + 0x8c]
            fadd dword ptr [esp + 0xc0]
            fstp dword ptr [esp + 0xc0]
            fld dword ptr [esp + 0x90]
            fadd dword ptr [esp + 0xc4]
            fstp dword ptr [esp + 0xc4]
            call BrMatrix34LPNormalise
            mov eax, dword ptr [esp + 0x84]
            add esp, 8
            test eax, eax
            jne L0040aeb9
            push 0
            mov edx, 3
            mov ecx, esi
            call SetCharacterBonePositions
    L0040aeb9:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x140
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
    }
}
