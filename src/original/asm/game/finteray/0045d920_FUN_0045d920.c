/* Original assembly of FUN_0045d920. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045d920
void C2_NAKED C2_HOOK_FASTCALL FUN_0045d920(br_scalar* pStart, br_scalar* pEnd, br_scalar* pEdge_start, br_scalar* pEdge_end, br_scalar* pSphere, br_scalar* pCollision_pos, br_scalar* pNormal, br_scalar* pT, tU32 pStart_flags, tU32 pEnd_flags) {
    __asm {
            sub esp, 0x4c
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x6c]
            mov ebx, edx
            push esi
            push edi
            mov edi, dword ptr [esp + 0x64]
            mov dword ptr [ebp], 0x42c80000
            _emit 0xd9
        _emit 0x03
            fld dword ptr [ebx + 4]
            _emit 0xd9
        _emit 0x07
            fld dword ptr [edi + 4]
            fxch st(3)
            mov edx, dword ptr [esp + 0x60]
            mov esi, ecx
            _emit 0xd8
        _emit 0x26
            fxch st(2)
            fsub dword ptr [esi + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x22
            fld dword ptr [ebx + 8]
            fxch st(4)
            fsub dword ptr [edx + 4]
            fld dword ptr [edi + 8]
            fxch st(4)
            fst dword ptr [esp + 0x14]
            fxch st(3)
            fst dword ptr [esp + 0x18]
            fxch st(5)
            fsub dword ptr [esi + 8]
            fst dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x44]
            fxch st(1)
            fst dword ptr [esp + 0x48]
            fxch st(4)
            fsub dword ptr [edx + 8]
            fst dword ptr [esp + 0x4c]
            fxch st(3)
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x14]
            fxch st(6)
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            faddp st(2), st(0)
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x44]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x48]
            fxch st(2)
            fdiv st(0), st(3)
            fstp dword ptr [esp + 0x64]
            fxch st(5)
            fmul dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            fxch st(5)
            fsub dword ptr [esp + 0x50]
            fxch st(4)
            fmul dword ptr [esp + 0x64]
            _emit 0xd9
        _emit 0x06
            fxch st(1)
            fstp dword ptr [esp + 0x54]
            fxch st(1)
            fsub dword ptr [esp + 0x54]
            fxch st(3)
            fmul dword ptr [esp + 0x64]
            fxch st(4)
            fstp dword ptr [esp + 0x20]
            _emit 0xd8
        _emit 0x22
            fxch st(3)
            fstp dword ptr [esp + 0x58]
            fxch st(3)
            fsub dword ptr [esp + 0x58]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fld dword ptr [esi + 4]
            fsub dword ptr [edx + 4]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esi + 8]
            fsub dword ptr [edx + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x74]
            fld dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fdiv dword ptr [esp + 0x74]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(3), st(0)
            fxch st(1)
            fxch st(2)
            fxch st(1)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(4)
            fchs
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fcomp qword ptr [gDouble_00589fd8]
            fxch st(2)
            fstp dword ptr [esp + 0x64]
            fmul dword ptr [esp + 0x64]
            fxch st(1)
            fmul dword ptr [esp + 0x64]
            fxch st(2)
            fmul dword ptr [esp + 0x64]
            fxch st(1)
            fadd dword ptr [esp + 0x38]
            fxch st(2)
            fadd dword ptr [esp + 0x3c]
            fxch st(1)
            fadd dword ptr [esp + 0x40]
            fxch st(2)
            fstp dword ptr [esp + 0x2c]
            fnstsw ax
            fstp dword ptr [esp + 0x30]
            test ah, 1
            fstp dword ptr [esp + 0x34]
            je L0045db1f
            mov eax, dword ptr [esp + 0x70]
            mov ecx, dword ptr [esp + 0x6c]
            mov edx, dword ptr [esp + 0x68]
            push ebp
            push eax
            mov eax, dword ptr [esp + 0x7c]
            push ecx
            push edx
            push edi
            lea ecx, [esp + 0x28]
            push eax
            push ecx
            mov edx, ebx
            mov ecx, esi
            call StationarySphereEdgeCollide
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4c
            ret 0x20
    L0045db1f:
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            faddp st(3), st(0)
            fld dword ptr [esp + 0x2c]
            fxch st(3)
            fdiv dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x68]
            fstp dword ptr [esp + 0x64]
            fxch st(3)
            fmul dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(4)
            fmul dword ptr [esp + 0x64]
            fst dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x64]
            fld st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x34]
            fxch st(3)
            fmul dword ptr [esp + 0x30]
            faddp st(1), st(0)
            fxch st(5)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x24]
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            _emit 0xd9
        _emit 0x01
            fxch st(1)
            faddp st(5), st(0)
            fxch st(3)
            fmul st(0), st(1)
            faddp st(2), st(0)
            fxch st(2)
            fmul dword ptr [gFLOAT_00589ff4]
            fmul dword ptr [gFLOAT_00589ff8]
            fxch st(1)
            fsubp st(3), st(0)
            fsubr dword ptr [ecx + 0x10]
            fxch st(2)
            fst dword ptr [esp + 0x60]
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fcompp
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L0045de8d
            fld dword ptr [esp + 0x60]
            fcomp dword ptr [ecx + 0x10]
            fnstsw ax
            test ah, 0x41
            je L0045de6a
            fld dword ptr [ecx + 0x10]
            fsub dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fdiv dword ptr [esp + 0x10]
            fsqrt
            fld st(0)
            fsubr dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x58]
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            fxch st(2)
            fmul dword ptr [esp + 0x64]
            fxch st(3)
            fmul dword ptr [esp + 0x64]
            fxch st(2)
            fmul dword ptr [esp + 0x64]
            fxch st(3)
            fadd dword ptr [esp + 0x2c]
            fxch st(2)
            fadd dword ptr [esp + 0x30]
            fxch st(3)
            fadd dword ptr [esp + 0x34]
            fxch st(2)
            fsub dword ptr [esp + 0x38]
            fxch st(3)
            fsub dword ptr [esp + 0x3c]
            fxch st(2)
            fsub dword ptr [esp + 0x40]
            fxch st(3)
            fst dword ptr [esp + 0x50]
            fxch st(2)
            fst dword ptr [esp + 0x54]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            fstp dword ptr [esp + 0x58]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x58]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(3), st(0)
            faddp st(2), st(0)
            fxch st(1)
            fdiv dword ptr [esp + 0x74]
            fstp st(1)
            fcom dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L0045dcdf
            test byte ptr [esp + 0x78], 0x80
            fstp st(0)
            jne L0045dd10
            mov eax, dword ptr [esp + 0x70]
            push ebp
            push eax
            mov eax, dword ptr [esp + 0x74]
            push eax
            push ecx
            lea ecx, [esp + 0x54]
            push ecx
            push edi
            mov ecx, esi
            call FUN_0045e020
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fcomp dword ptr [gFloat_00589fd0]
            mov ecx, dword ptr [esp + 0x68]
            fnstsw ax
            test ah, 1
            jne L0045de8d
            mov edx, dword ptr [esp + 0x70]
            mov eax, dword ptr [esp + 0x6c]
            push ebp
            push edx
            push eax
            jmp L0045de75
    L0045dcdf:
            fcomp dword ptr [gUNK_00589fb0]
            fnstsw ax
            test ah, 0x41
            jne L0045dd34
            test byte ptr [esp + 0x7c], 0x80
            jne L0045dd10
            mov eax, dword ptr [esp + 0x70]
            push ebp
            push eax
            mov eax, dword ptr [esp + 0x74]
            push eax
            push ecx
            lea ecx, [esp + 0x54]
            push ecx
            push edi
            mov ecx, ebx
            call FUN_0045e020
            mov ecx, dword ptr [esp + 0x68]
    L0045dd10:
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fcomp dword ptr [gFloat_00589fd0]
            fnstsw ax
            test ah, 1
            jne L0045de8d
            mov edx, dword ptr [esp + 0x70]
            mov eax, dword ptr [esp + 0x6c]
            push ebp
            push edx
            push eax
            jmp L0045de75
    L0045dd34:
            fld dword ptr [esp + 0x64]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            jne L0045de6a
            fld dword ptr [esp + 0x64]
            fcomp dword ptr [gUNK_00589fb0]
            fnstsw ax
            test ah, 0x41
            je L0045de6a
            _emit 0xd9
        _emit 0x06
            fadd dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x58]
            fxch st(2)
            mov eax, dword ptr [esp + 0x6c]
            _emit 0xd9
        _emit 0x18
            fadd dword ptr [esi + 4]
            fstp dword ptr [eax + 4]
            fadd dword ptr [esi + 8]
            fst dword ptr [esp + 0x78]
            fstp dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x07
            fld dword ptr [edi + 4]
            fsub dword ptr [edx + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x22
            fld dword ptr [edi + 8]
            fsub dword ptr [edx + 8]
            fxch st(2)
            fmul dword ptr [esp + 0x64]
            fxch st(1)
            fmul dword ptr [esp + 0x64]
            fxch st(2)
            fmul dword ptr [esp + 0x64]
            _emit 0xd9
        _emit 0x02
            fld st(2)
            fadd dword ptr [edx + 4]
            fxch st(4)
            fstp dword ptr [esp + 0x20]
            fadd dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fadd dword ptr [edx + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x28
            fxch st(3)
            fsubr dword ptr [eax + 4]
            fxch st(1)
            fsubr dword ptr [esp + 0x78]
            fxch st(3)
            fstp st(2)
            fld st(1)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            fld st(4)
            fmul st(0), st(5)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gUNK_00589fc4]
            fxch st(2)
            fxch st(3)
            fxch st(1)
            fxch st(2)
            fnstsw ax
            test ah, 0x41
            jne L0045de3f
            fdivr qword ptr [gDouble_00589fe8]
            mov eax, dword ptr [esp + 0x70]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x18
            fxch st(1)
            fstp dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
            mov eax, dword ptr [esp + 0x64]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [ebp], eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4c
            ret 0x20
    L0045de3f:
            mov eax, dword ptr [esp + 0x70]
            xor ecx, ecx
            fstp st(0)
            fstp st(0)
            mov dword ptr [eax], 0x3f800000
            mov dword ptr [eax + 4], ecx
            mov dword ptr [eax + 8], ecx
            mov eax, dword ptr [esp + 0x64]
            fstp st(0)
            fstp st(0)
            mov dword ptr [ebp], eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4c
            ret 0x20
    L0045de6a:
            mov edx, dword ptr [esp + 0x70]
            mov eax, dword ptr [esp + 0x6c]
            push ebp
            push edx
            push eax
    L0045de75:
            push ecx
            mov ecx, dword ptr [esp + 0x84]
            push edi
            lea edx, [esp + 0x28]
            push ecx
            push edx
            mov edx, ebx
            mov ecx, esi
            call StationarySphereEdgeCollide
    L0045de8d:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4c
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
    }
}
