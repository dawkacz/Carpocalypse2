/* Original assembly of DRModelPick2D_raycast. raycast.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e3d90
int C2_NAKED C2_HOOK_FASTCALL DRModelPick2D_raycast(br_model* model, br_material* material, br_vector3* ray_pos, br_vector3* ray_dir, br_scalar t_near, br_scalar t_far, dr_modelpick2d_raycast_cbfn* callback, void* arg) {
    __asm {
            push ebp
            mov ebp, esp
            and esp, 0xfffffff8
            sub esp, 0x7c
            fld dword ptr [ebp + 0x10]
            fsub dword ptr [gMatchFloat_0058ad28]
            mov dword ptr [esp + 0x3c], edx
            push ebx
            mov edx, ecx
            push esi
            push edi
            xor edi, edi
            fstp dword ptr [ebp + 0x10]
            fld dword ptr [ebp + 0x14]
            fsub dword ptr [gMatchFloat_0058ad2c]
            mov eax, dword ptr [edx + 0x4c]
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x44], edi
            cmp word ptr [eax + 8], di
            fstp dword ptr [ebp + 0x14]
            jbe L004e42f4
            mov ebx, dword ptr [ebp + 0xc]
            mov dword ptr [esp + 0x20], edi
    L004e3dd8:
            lea ecx, [eax + 0x18]
            mov dword ptr [esp + 0x2c], 0
            mov dword ptr [esp + 0x34], ecx
            mov eax, dword ptr [ecx]
            add eax, edi
            cmp word ptr [eax + 0x1c], 0
            mov esi, dword ptr [eax + 4]
            jbe L004e42d3
    L004e3df9:
            mov edx, dword ptr [eax + 8]
            mov eax, dword ptr [edx]
            test eax, eax
            mov edx, eax
            jne L004e3e08
            mov edx, dword ptr [esp + 0x48]
    L004e3e08:
            fld dword ptr [ebx + 4]
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x10]
            fld dword ptr [ebx + 8]
            fld dword ptr [esi + 0x14]
            fxch st(3)
            _emit 0xd8
        _emit 0x0b
            fxch st(2)
            fmulp st(4), st(0)
            fxch st(3)
            faddp st(1), st(0)
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            mov dword ptr [esp + 0x40], edx
            fst dword ptr [esp + 0x10]
            fabs
            fst dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchFloat_0058ad08]
            fnstsw ax
            test ah, 1
            jne L004e42a1
            test edx, edx
            je L004e3e56
            mov eax, dword ptr [edx + 0x20]
            test ah, 0x18
            jne L004e3e6b
    L004e3e56:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gMatchData_0058ad30]
            fnstsw ax
            test ah, 0x41
            je L004e42a1
    L004e3e6b:
            fld dword ptr [esi + 0xc]
            mov edx, dword ptr [ebp + 8]
            fld dword ptr [esi + 0x10]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [esi + 0x14]
            fxch st(4)
            _emit 0xd8
        _emit 0x0a
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchFloat_0058ad0c]
            fsub dword ptr [esi + 0x18]
            fnstsw ax
            test ah, 1
            je L004e3ec4
            fld st(0)
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [gMatchData_0058ad10]
            fxch st(1)
            fabs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L004e429f
    L004e3ec4:
            fdiv dword ptr [esp + 0x10]
            fchs
            fst dword ptr [esp + 0x1c]
            fcomp dword ptr [ebp + 0x10]
            fnstsw ax
            test ah, 1
            jne L004e42a1
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [ebp + 0x14]
            fnstsw ax
            test ah, 0x41
            je L004e42a1
            fld dword ptr [ebx + 4]
            fld dword ptr [ebx + 8]
            fld dword ptr [esp + 0x1c]
            _emit 0xd8
        _emit 0x0b
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            _emit 0xd8
        _emit 0x02
            fxch st(1)
            fst dword ptr [esp + 0x80]
            fadd dword ptr [edx + 4]
            fxch st(2)
            fst dword ptr [esp + 0x84]
            fadd dword ptr [edx + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x7c]
            fxch st(1)
            fstp dword ptr [esp + 0x80]
            xor ebx, ebx
            xor edx, edx
            fstp dword ptr [esp + 0x84]
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x10]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x38]
            fcompp
            fnstsw ax
            test ah, 1
            je L004e3f5a
            mov edx, 1
    L004e3f5a:
            fld dword ptr [esi + edx*4 + 0xc]
            fld dword ptr [esi + 0x14]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x38]
            fcompp
            fnstsw ax
            test ah, 1
            je L004e3f79
            mov edx, 2
    L004e3f79:
            sub edx, ebx
            je L004e3f98
            dec edx
            je L004e3f92
            dec edx
            jne L004e3fa8
            mov dword ptr [esp + 0x28], ebx
            mov ebx, 1
            mov dword ptr [esp + 0x24], ebx
            jmp L004e3fac
    L004e3f92:
            mov dword ptr [esp + 0x28], ebx
            jmp L004e3fa0
    L004e3f98:
            mov dword ptr [esp + 0x28], 1
    L004e3fa0:
            mov dword ptr [esp + 0x24], 2
    L004e3fa8:
            mov ebx, dword ptr [esp + 0x24]
    L004e3fac:
            mov ecx, dword ptr [ecx]
            xor eax, eax
            mov ax, word ptr [esi]
            xor edx, edx
            mov ecx, dword ptr [edi + ecx + 0x10]
            mov edi, dword ptr [esp + 0x28]
            mov dx, word ptr [esi + 2]
            shl eax, 3
            add edi, eax
            mov dword ptr [esp + 0x4c], edx
            shl edx, 3
            fld dword ptr [ecx + edi*4]
            mov edi, dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x10]
            add edi, edx
            add edx, ebx
            mov dword ptr [esp + 0x38], edi
            lea edi, [ebx + eax]
            mov eax, dword ptr [esp + 0x38]
            fld dword ptr [ecx + eax*4]
            fsub dword ptr [esp + 0x10]
            xor eax, eax
            mov ax, word ptr [esi + 4]
            fst qword ptr [esp + 0x70]
            fld st(0)
            fld dword ptr [ecx + edi*4]
            fld dword ptr [ecx + edx*4]
            mov edx, dword ptr [esp + 0x28]
            shl eax, 3
            fld dword ptr [esp + edx*4 + 0x7c]
            fld dword ptr [esp + ebx*4 + 0x7c]
            fxch st(4)
            fabs
            fcomp qword ptr [gMatchDouble_0058ad38]
            add edx, eax
            add ebx, eax
            fsub dword ptr [esp + 0x10]
            fld dword ptr [ecx + edx*4]
            fld dword ptr [ecx + ebx*4]
            fxch st(3)
            fsub st(0), st(4)
            fxch st(3)
            fsub st(0), st(4)
            fxch st(5)
            fsub st(0), st(4)
            fxch st(3)
            fstp qword ptr [esp + 0x38]
            fxch st(4)
            fstp qword ptr [esp + 0x60]
            fxch st(1)
            fstp qword ptr [esp + 0x68]
            fxch st(2)
            fsub dword ptr [esp + 0x10]
            fnstsw ax
            fstp qword ptr [esp + 0x10]
            fxch st(1)
            fstp qword ptr [esp + 0x58]
            test ah, 0x41
            fstp st(0)
            je L004e4078
            fstp st(0)
            fld qword ptr [esp + 0x58]
            fdiv qword ptr [esp + 0x10]
            fld st(0)
            fmul qword ptr [esp + 0x60]
            fsubr qword ptr [esp + 0x68]
            fdiv qword ptr [esp + 0x38]
            jmp L004e40c7
    L004e4078:
            fld qword ptr [esp + 0x38]
            fld qword ptr [esp + 0x60]
            fmul st(0), st(2)
            fld qword ptr [esp + 0x68]
            fxch st(2)
            fmul qword ptr [esp + 0x10]
            fld qword ptr [esp + 0x38]
            fxch st(3)
            fmul st(0), st(4)
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul qword ptr [esp + 0x58]
            fxch st(1)
            fstp st(3)
            fld st(2)
            fcomp qword ptr [gMatchData_0058ad40]
            fnstsw ax
            test ah, 0x40
            fsubp st(1), st(0)
            jne L004e4292
            fdivrp st(1), st(0)
            fld st(0)
            fmul qword ptr [esp + 0x10]
            fsubr qword ptr [esp + 0x58]
            fdiv qword ptr [esp + 0x70]
    L004e40c7:
            fcom qword ptr [gMatchData_0058ad40]
            fnstsw ax
            test ah, 1
            jne L004e4292
            fld st(1)
            fcomp qword ptr [gMatchData_0058ad40]
            fnstsw ax
            test ah, 1
            jne L004e4292
            fld st(1)
            fadd st(0), st(1)
            fcomp qword ptr [gMatchDouble_0058ad48]
            fnstsw ax
            test ah, 0x41
            je L004e4292
            mov eax, dword ptr [esp + 0x4c]
            mov edi, dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x10]
            shl eax, 5
            xor edx, edx
            mov dword ptr [esp + 0x38], 0
            fld dword ptr [eax + ecx + 0xc]
            mov ecx, dword ptr [esp + 0x34]
            xor eax, eax
            fmul dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x34], 1
            fstp dword ptr [esp + 0x50]
            mov ebx, dword ptr [ecx]
            mov ax, word ptr [esi + 2]
            shl eax, 5
            mov ebx, dword ptr [edi + ebx + 0x10]
            fld dword ptr [ebx + eax + 0x10]
            fmul dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x54]
            mov eax, dword ptr [ecx]
            mov dx, word ptr [esi + 4]
            fadd dword ptr [esp + 0x10]
            mov eax, dword ptr [edi + eax + 0x10]
            shl edx, 5
            fld dword ptr [eax + edx + 0xc]
            lea eax, [eax + edx + 0xc]
            xor edx, edx
            fmul st(0), st(2)
            fadd dword ptr [esp + 0x50]
            fxch st(1)
            fsubr dword ptr [gMatchFloat_0058ad0c]
            fld dword ptr [esp + 0x10]
            fcomp st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            fld dword ptr [eax + 4]
            fmul st(0), st(2)
            fnstsw ax
            fadd dword ptr [esp + 0x54]
            fstp dword ptr [esp + 0x54]
            mov ecx, dword ptr [ecx]
            mov dx, word ptr [esi]
            shl edx, 5
            mov ecx, dword ptr [edi + ecx + 0x10]
            test ah, 0x41
            fld dword ptr [ecx + edx + 0xc]
            lea eax, [ecx + edx + 0xc]
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x50]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [eax + 4]
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x54]
            fstp dword ptr [esp + 0x54]
            fstp st(0)
            fld st(0)
            jne L004e420e
            fadd st(0), st(0)
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fsubr dword ptr [gMatchFloat_0058ad0c]
            fxch st(1)
            fcompp
            mov ecx, 2
            fnstsw ax
            test ah, 1
            jne L004e41ea
            mov ecx, dword ptr [esp + 0x34]
    L004e41ea:
            fmul dword ptr [gMatchFloat_0058ad54]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fsubr dword ptr [gMatchFloat_0058ad54]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L004e4253
            mov eax, 2
            jmp L004e4257
    L004e420e:
            fmul dword ptr [gMatchFloat_0058ad54]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fsubr dword ptr [gMatchFloat_0058ad54]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L004e422f
            xor ecx, ecx
            jmp L004e4233
    L004e422f:
            mov ecx, dword ptr [esp + 0x34]
    L004e4233:
            fadd st(0), st(0)
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fsubr dword ptr [gMatchFloat_0058ad0c]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L004e4253
            mov eax, 1
            jmp L004e4257
    L004e4253:
            mov eax, dword ptr [esp + 0x38]
    L004e4257:
            mov edx, dword ptr [ebp + 0x1c]
            mov ebx, dword ptr [ebp + 0xc]
            push edx
            lea edx, [esp + 0x54]
            push edx
            lea edx, [esp + 0x84]
            push edx
            mov edx, dword ptr [ebp + 8]
            push eax
            mov eax, dword ptr [esp + 0x3c]
            push ecx
            mov ecx, dword ptr [esp + 0x30]
            push eax
            mov eax, dword ptr [esp + 0x58]
            push ecx
            mov ecx, dword ptr [esp + 0x4c]
            push ebx
            push edx
            push eax
            push ecx
            call dword ptr [ebp + 0x18]
            add esp, 0x2c
            test eax, eax
            jne L004e42f6
            jmp L004e42a1
    L004e4292:
            mov edi, dword ptr [esp + 0x20]
            mov ebx, dword ptr [ebp + 0xc]
            fstp st(0)
            fstp st(0)
            jmp L004e42a1
    L004e429f:
            fstp st(0)
    L004e42a1:
            mov edx, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x2c]
            inc ecx
            add esi, 0x1c
            mov eax, dword ptr [edx + 0x4c]
            mov dword ptr [esp + 0x2c], ecx
            xor edx, edx
            lea ecx, [eax + 0x18]
            mov dword ptr [esp + 0x34], ecx
            mov eax, dword ptr [ecx]
            add eax, edi
            mov dx, word ptr [eax + 0x1c]
            cmp dword ptr [esp + 0x2c], edx
            jl L004e3df9
            mov edx, dword ptr [esp + 0x30]
    L004e42d3:
            mov eax, dword ptr [edx + 0x4c]
            mov ecx, dword ptr [esp + 0x44]
            xor esi, esi
            inc ecx
            mov si, word ptr [eax + 8]
            add edi, 0x24
            cmp ecx, esi
            mov dword ptr [esp + 0x44], ecx
            mov dword ptr [esp + 0x20], edi
            jl L004e3dd8
    L004e42f4:
            xor eax, eax
    L004e42f6:
            pop edi
            pop esi
            pop ebx
            mov esp, ebp
            pop ebp
            ret 0x18
            nop
    }
}
