/* Original assembly of MultiRayCheckSingleFace. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045f0d0
void C2_NAKED C2_HOOK_FASTCALL MultiRayCheckSingleFace(int pNum_rays, tFace_ref* pFace, br_vector3* ray_pos, br_vector3* ray_dir, br_vector3* normal, br_scalar* rt) {
    __asm {
            sub esp, 0xa0
            fld dword ptr [edx + 0x38]
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0xb0]
            mov ebx, ecx
            fld dword ptr [ebp + 4]
            fld dword ptr [edx + 0x34]
            fld dword ptr [ebp + 8]
            fld dword ptr [edx + 0x3c]
            fxch st(2)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(3)
            fmulp st(4), st(0)
            fxch st(3)
            faddp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            push esi
            mov esi, dword ptr [edx]
            test ebx, ebx
            faddp st(1), st(0)
            push edi
            mov dword ptr [esp + 0x2c], ebx
            fstp dword ptr [esp + 0x20]
            jle L0045f123
            mov edi, dword ptr [esp + 0xc0]
            mov eax, 0x42c80000
            rep stosd
    L0045f123:
            test esi, esi
            je L0045f16a
            mov eax, dword ptr [esi + 0x20]
            test ah, 0x18
            jne L0045f144
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x41
            je L0045f5a0
    L0045f144:
            test esi, esi
            je L0045f16a
            mov esi, dword ptr [esi + 4]
            test esi, esi
            je L0045f16a
            mov al, byte ptr [esi]
            cmp al, 0x21
            je L0045f15d
            cmp al, 0x3e
            je L0045f15d
            cmp al, 0x3f
            jne L0045f16a
    L0045f15d:
            mov eax, dword ptr [gPling_materials]
            test eax, eax
            jne L0045f5a0
    L0045f16a:
            fld dword ptr [esp + 0x20]
            fabs
            fst dword ptr [esp + 0x14]
            fcomp dword ptr [gUNK_00589fc4]
            fnstsw ax
            test ah, 1
            jne L0045f5a0
            test ebx, ebx
            mov dword ptr [esp + 0x1c], 0
            jle L0045f2ff
            mov eax, dword ptr [esp + 0xb4]
            lea ebx, [esp + 0x60]
            lea edi, [esp + 0x50]
            lea esi, [esp + 0x64]
            lea ecx, [eax + 8]
            sub ebx, eax
    L0045f1ad:
            fld dword ptr [ecx - 4]
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [edx + 0xc]
            fxch st(1)
            fsub dword ptr [edx + 8]
            fld dword ptr [edx + 0x3c]
            fld dword ptr [edx + 0x38]
            fld dword ptr [ecx - 8]
            fsub dword ptr [edx + 4]
            fxch st(2)
            fmulp st(4), st(0)
            fld dword ptr [esp + 0x14]
            fxch st(1)
            fmulp st(3), st(0)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            fcomp dword ptr [gUNK_00589fb0]
            fmul dword ptr [edx + 0x34]
            fnstsw ax
            faddp st(1), st(0)
            test ah, 1
            fstp dword ptr [esp + 0x10]
            je L0045f20f
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gMatchData_00589fbc]
            fxch st(1)
            fabs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L0045f5a0
    L0045f20f:
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x41
            je L0045f253
            fld dword ptr [esp + 0x10]
            fcomp qword ptr [gMatchDouble_0058a030]
            fnstsw ax
            test ah, 1
            jne L0045f2d7
            fld dword ptr [esp + 0x20]
            fsubr qword ptr [gMatchDouble_0058a020]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L0045f279
            jmp L0045f2d7
    L0045f253:
            fld dword ptr [esp + 0x10]
            fchs
            fcom qword ptr [gMatchDouble_0058a030]
            fnstsw ax
            test ah, 1
            jne L0045f2d5
            fld dword ptr [esp + 0x20]
            fsub qword ptr [gMatchDouble_0058a028]
            fcompp
            fnstsw ax
            test ah, 1
            jne L0045f2d7
    L0045f279:
            fld dword ptr [esp + 0x10]
            fdiv dword ptr [esp + 0x20]
            fchs
            fcom dword ptr [gUNK_00589fb0]
            _emit 0xd9
        _emit 0x1f
            fnstsw ax
            test ah, 0x41
            jne L0045f298
            mov dword ptr [edi], 0x3f800000
    L0045f298:
            _emit 0xd9
        _emit 0x07
            _emit 0xd9
        _emit 0x07
            fld dword ptr [ebp + 4]
            _emit 0xd9
        _emit 0x07
            fld dword ptr [ebp + 8]
            fxch st(4)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(3)
            fmulp st(3), st(0)
            fstp dword ptr [esi - 4]
            _emit 0xd9
        _emit 0x1e
            fstp dword ptr [ebx + ecx]
            fld dword ptr [esi - 4]
            fadd dword ptr [ecx - 8]
            fld dword ptr [ecx - 4]
            fxch st(1)
            fstp dword ptr [esi - 4]
            _emit 0xd8
        _emit 0x06
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [ebx + ecx]
            _emit 0xd8
        _emit 0x01
            fstp dword ptr [ebx + ecx]
            jmp L0045f2dd
    L0045f2d5:
            fstp st(0)
    L0045f2d7:
            mov dword ptr [edi], 0x42c80000
    L0045f2dd:
            mov eax, dword ptr [esp + 0x1c]
            add esi, 0xc
            inc eax
            add ecx, 0xc
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [esp + 0x2c]
            add edi, 4
            cmp dword ptr [esp + 0x1c], eax
            jl L0045f1ad
            mov ebx, eax
    L0045f2ff:
            fld dword ptr [edx + 0x34]
            fld dword ptr [edx + 0x38]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x18]
            fcompp
            xor ecx, ecx
            fnstsw ax
            test ah, 1
            je L0045f31f
            mov ecx, 1
    L0045f31f:
            fld dword ptr [edx + ecx*4 + 0x34]
            fld dword ptr [edx + 0x3c]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x18]
            fcompp
            fnstsw ax
            test ah, 1
            je L0045f33e
            mov ecx, 2
    L0045f33e:
            sub ecx, 0
            je L0045f35b
            dec ecx
            je L0045f352
            dec ecx
            jne L0045f367
            xor eax, eax
            mov edi, 1
            jmp L0045f36f
    L0045f352:
            xor eax, eax
            mov edi, 2
            jmp L0045f36f
    L0045f35b:
            mov eax, 1
            mov edi, 2
            jmp L0045f36f
    L0045f367:
            mov eax, dword ptr [esp + 0x18]
            mov edi, dword ptr [esp + 0x18]
    L0045f36f:
            fld dword ptr [edx + eax*4 + 4]
            fld dword ptr [edx + edi*4 + 4]
            fld dword ptr [edx + eax*4 + 0x10]
            fld dword ptr [edx + edi*4 + 0x10]
            fld dword ptr [edx + eax*4 + 0x1c]
            fld dword ptr [edx + edi*4 + 0x1c]
            fxch st(5)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fsub dword ptr [esp + 0x1c]
            fxch st(2)
            fsub dword ptr [esp + 0x1c]
            fxch st(3)
            fstp dword ptr [esp + 0x24]
            fsub dword ptr [esp + 0x24]
            fxch st(3)
            fsub dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(2)
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x4c]
            test ebx, ebx
            fstp dword ptr [esp + 0x48]
            mov ecx, 0
            jle L0045f5a0
            mov ebp, dword ptr [esp + 0xc0]
            lea edi, [esp + edi*4 + 0x60]
            mov dword ptr [esp + 0x28], edi
            mov edi, dword ptr [esp + 0xbc]
            lea esi, [esp + 0x50]
            lea ebx, [esp + eax*4 + 0x60]
    L0045f3e8:
            cmp dword ptr [esi], 0x42c80000
            je L0045f57f
            fld dword ptr [esp + 0x48]
            fmul dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            mov eax, dword ptr [esp + 0x28]
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fsub dword ptr [esp + 0x1c]
            fxch st(2)
            fsub dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fxch st(4)
            fstp dword ptr [esp + 0x30]
            fxch st(3)
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x30]
            fstp dword ptr [esp + ecx*4 + 0xa0]
            fxch st(4)
            fst dword ptr [esp + 0x44]
            fxch st(2)
            fstp dword ptr [esp + 0x40]
            fxch st(1)
            fsub dword ptr [esp + 0x40]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(1)
            fabs
            fmul qword ptr [gDouble_0058a018]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fabs
            fxch st(1)
            fcompp
            fld dword ptr [esp + 0x34]
            fstp dword ptr [esp + ecx*4 + 0x90]
            fnstsw ax
            test ah, 1
            jne L0045f57f
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x40
            jne L0045f57f
            fld dword ptr [esp + 0x14]
            fdiv dword ptr [esp + 0x10]
            fst dword ptr [esp + 0x18]
            fcomp qword ptr [gDouble_0058a010]
            fnstsw ax
            test ah, 1
            jne L0045f57f
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x48]
            fxch st(2)
            fsub dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fsubp st(2), st(0)
            fabs
            fmul qword ptr [gDouble_0058a018]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fabs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L0045f57f
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x40
            jne L0045f57f
            fld dword ptr [esp + 0x14]
            fdiv dword ptr [esp + 0x10]
            fcom qword ptr [gDouble_0058a010]
            fnstsw ax
            test ah, 1
            jne L0045f57d
            fld dword ptr [esp + 0x18]
            fadd st(0), st(1)
            fcomp qword ptr [gDouble_0058a018]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L0045f57f
            mov eax, dword ptr [esi]
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gUNK_00589fac]
            mov dword ptr [ebp], eax
            mov eax, dword ptr [edx + 0x34]
            mov dword ptr [edi], eax
            mov eax, dword ptr [edx + 0x38]
            mov dword ptr [edi + 4], eax
            mov eax, dword ptr [edx + 0x3c]
            mov dword ptr [edi + 8], eax
            fnstsw ax
            test ah, 0x41
            jne L0045f57f
            fld dword ptr [edx + 0x34]
            fchs
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [edx + 0x38]
            fchs
            fstp dword ptr [edi + 4]
            fld dword ptr [edx + 0x3c]
            fchs
            fstp dword ptr [edi + 8]
            jmp L0045f57f
    L0045f57d:
            fstp st(0)
    L0045f57f:
            mov eax, dword ptr [esp + 0x28]
            inc ecx
            add eax, 0xc
            add ebx, 0xc
            mov dword ptr [esp + 0x28], eax
            mov eax, dword ptr [esp + 0x2c]
            add esi, 4
            add ebp, 4
            cmp ecx, eax
            jl L0045f3e8
    L0045f5a0:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xa0
            ret 0x10
            nop
            nop
            nop
    }
}
