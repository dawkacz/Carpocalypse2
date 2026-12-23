/* Original assembly of DRModelPick2D__finteray. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045cf60
int C2_NAKED C2_HOOK_FASTCALL DRModelPick2D__finteray(br_model* model, br_material* material, br_actor* actor, br_vector3* ray_pos, br_vector3* ray_dir, br_scalar t_near, br_scalar t_far, dr_modelpick2d_cbfn* callback, void* arg) {
    __asm {
            sub esp, 0x60
            fld dword ptr [esp + 0x70]
            fsub dword ptr [gMatchFloat_00589fc8]
            mov eax, dword ptr [ecx + 0x4c]
            push ebx
            push ebp
            push esi
            push edi
            xor edi, edi
            fstp dword ptr [esp + 0x80]
            fld dword ptr [esp + 0x84]
            fsub dword ptr [gMatchFloat_00589fcc]
            cmp word ptr [eax + 8], di
            mov dword ptr [esp + 0x58], edx
            mov dword ptr [esp + 0x30], ecx
            mov dword ptr [esp + 0x34], edi
            fstp dword ptr [esp + 0x84]
            jbe L0045d55c
            mov ebp, dword ptr [esp + 0x7c]
            mov ebx, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x2c], edi
    L0045cfb3:
            lea edx, [eax + 0x18]
            mov dword ptr [esp + 0x28], 0
            mov dword ptr [esp + 0x54], edx
            mov eax, dword ptr [edx]
            add eax, edi
            cmp word ptr [eax + 0x1c], 0
            mov esi, dword ptr [eax + 4]
            jbe L0045d53b
    L0045cfd4:
            mov ecx, dword ptr [eax + 8]
            mov ecx, dword ptr [ecx]
            test ecx, ecx
            jne L0045cfe1
            mov ecx, dword ptr [esp + 0x58]
    L0045cfe1:
            fld dword ptr [ebp + 4]
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x10]
            fld dword ptr [ebp + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(3)
            fmulp st(1), st(0)
            mov dword ptr [esp + 0x50], ecx
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x14]
            faddp st(1), st(0)
            fst dword ptr [esp + 0x18]
            fabs
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [gUNK_00589fc4]
            fnstsw ax
            test ah, 1
            jne L0045d507
            test ecx, ecx
            je L0045d063
            mov eax, dword ptr [ecx + 4]
            test eax, eax
            je L0045d042
            mov al, byte ptr [eax]
            cmp al, 0x21
            je L0045d035
            cmp al, 0x3e
            je L0045d035
            cmp al, 0x3f
            jne L0045d042
    L0045d035:
            mov eax, dword ptr [gPling_materials]
            test eax, eax
            jne L0045d507
    L0045d042:
            test ecx, ecx
            je L0045d063
            mov eax, dword ptr [ecx + 0x20]
            test ah, 0x18
            jne L0045d063
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x41
            je L0045d507
    L0045d063:
            fld dword ptr [esi + 0xc]
            mov ecx, dword ptr [esp + 0x78]
            fld dword ptr [esi + 0x14]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fld dword ptr [esi + 0x10]
            fxch st(4)
            _emit 0xd8
        _emit 0x09
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gUNK_00589fb0]
            fsub dword ptr [esi + 0x18]
            fnstsw ax
            test ah, 1
            je L0045d0bd
            fld st(0)
            fld dword ptr [esp + 0x20]
            fmul dword ptr [gMatchData_00589fbc]
            fxch st(1)
            fabs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L0045d568
    L0045d0bd:
            fdiv dword ptr [esp + 0x18]
            fchs
            fst dword ptr [esp + 0x18]
            fcomp dword ptr [esp + 0x80]
            fnstsw ax
            test ah, 1
            jne L0045d507
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [esp + 0x84]
            fnstsw ax
            test ah, 0x41
            je L0045d507
            fld dword ptr [ebp + 4]
            fld dword ptr [ebp + 8]
            fld dword ptr [esp + 0x18]
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            _emit 0xd8
        _emit 0x01
            fxch st(1)
            fst dword ptr [esp + 0x68]
            fadd dword ptr [ecx + 4]
            fxch st(2)
            fst dword ptr [esp + 0x6c]
            fadd dword ptr [ecx + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            fxch st(1)
            fstp dword ptr [esp + 0x68]
            xor ecx, ecx
            fstp dword ptr [esp + 0x6c]
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x10]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x4c]
            fcompp
            fnstsw ax
            test ah, 1
            je L0045d14e
            mov ecx, 1
    L0045d14e:
            fld dword ptr [esi + ecx*4 + 0xc]
            fld dword ptr [esi + 0x14]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x4c]
            fcompp
            fnstsw ax
            test ah, 1
            je L0045d16d
            mov ecx, 2
    L0045d16d:
            sub ecx, 0
            je L0045d18c
            dec ecx
            je L0045d188
            dec ecx
            jne L0045d19d
            xor ebx, ebx
            mov dword ptr [esp + 0x1c], 1
            mov dword ptr [esp + 0x24], ebx
            jmp L0045d19d
    L0045d188:
            xor ebx, ebx
            jmp L0045d191
    L0045d18c:
            mov ebx, 1
    L0045d191:
            mov dword ptr [esp + 0x24], ebx
            mov dword ptr [esp + 0x1c], 2
    L0045d19d:
            mov ecx, dword ptr [edx]
            xor ebp, ebp
            mov bp, word ptr [esi + 4]
            xor eax, eax
            mov ax, word ptr [esi]
            mov ecx, dword ptr [edi + ecx + 0x10]
            mov edi, ebp
            mov ebp, dword ptr [esp + 0x1c]
            shl eax, 3
            add ebp, eax
            xor edx, edx
            mov dx, word ptr [esi + 2]
            add eax, ebx
            fld dword ptr [ecx + ebp*4]
            mov ebp, dword ptr [esp + 0x1c]
            lea ebx, [ebx + edx*8]
            fld dword ptr [ecx + eax*4]
            mov eax, dword ptr [esp + 0x1c]
            shl edi, 3
            add ebp, edi
            fld dword ptr [ecx + ebp*4]
            fld dword ptr [ecx + ebx*4]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x24]
            lea ebp, [eax + edx*8]
            add edi, ebx
            fld dword ptr [ecx + ebp*4]
            fxch st(1)
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            fsub dword ptr [esp + 0x20]
            fld dword ptr [ecx + edi*4]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fxch st(3)
            fsub dword ptr [esp + 0x14]
            fxch st(2)
            fsub dword ptr [esp + 0x14]
            fld dword ptr [esp + eax*4 + 0x64]
            fld dword ptr [esp + ebx*4 + 0x64]
            fxch st(4)
            fstp dword ptr [esp + 0x10]
            fsub dword ptr [esp + 0x20]
            fxch st(3)
            fsub dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x3c]
            fmul dword ptr [esp + 0x10]
            fld st(4)
            fxch st(2)
            fstp dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fxch st(3)
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 0x48]
            fxch st(3)
            fmul dword ptr [esp + 0x48]
            fxch st(3)
            fst dword ptr [esp + 0x4c]
            fxch st(2)
            fstp dword ptr [esp + 0x44]
            fxch st(1)
            fsub dword ptr [esp + 0x44]
            fxch st(2)
            fsubp st(1), st(0)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fabs
            fxch st(1)
            fabs
            fcompp
            fnstsw ax
            test ah, 1
            jne L0045d4ff
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x40
            jne L0045d4ff
            fld dword ptr [esp + 0x20]
            fdiv dword ptr [esp + 0x14]
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            jne L0045d4ff
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            fsub dword ptr [esp + 0x4c]
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fabs
            fxch st(1)
            fabs
            fcompp
            fnstsw ax
            test ah, 1
            jne L0045d4ff
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x40
            jne L0045d4ff
            fld dword ptr [esp + 0x20]
            fdiv dword ptr [esp + 0x14]
            fst dword ptr [esp + 0x14]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            jne L0045d4ff
            fld dword ptr [esp + 0x10]
            fadd dword ptr [esp + 0x14]
            fcom dword ptr [gUNK_00589fb0]
            fnstsw ax
            test ah, 0x41
            je L0045d4fd
            shl edx, 5
            mov edi, dword ptr [esp + 0x2c]
            xor eax, eax
            fld dword ptr [edx + ecx + 0xc]
            mov ecx, dword ptr [esp + 0x54]
            xor edx, edx
            fmul dword ptr [esp + 0x14]
            xor ebx, ebx
            mov dword ptr [esp + 0x48], 0
            mov dword ptr [esp + 0x4c], 1
            fstp dword ptr [esp + 0x5c]
            mov ebp, dword ptr [ecx]
            mov ax, word ptr [esi + 2]
            fld dword ptr [gUNK_00589fb0]
            mov ebp, dword ptr [edi + ebp + 0x10]
            shl eax, 5
            fld dword ptr [ebp + eax + 0x10]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fsubrp st(2), st(0)
            fld dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x60]
            mov eax, dword ptr [ecx]
            mov dx, word ptr [esi + 4]
            shl edx, 5
            mov eax, dword ptr [edi + eax + 0x10]
            fld dword ptr [eax + edx + 0xc]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fcomp dword ptr [esp + 0x10]
            lea edx, [eax + edx + 0xc]
            fadd dword ptr [esp + 0x5c]
            fnstsw ax
            fstp dword ptr [esp + 0x5c]
            fld dword ptr [edx + 4]
            fmul dword ptr [esp + 0x10]
            fadd dword ptr [esp + 0x60]
            fstp dword ptr [esp + 0x60]
            mov ecx, dword ptr [ecx]
            mov bx, word ptr [esi]
            shl ebx, 5
            mov edx, dword ptr [edi + ecx + 0x10]
            test ah, 0x41
            fld dword ptr [edx + ebx + 0xc]
            lea eax, [edx + ebx + 0xc]
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x5c]
            fstp dword ptr [esp + 0x5c]
            fld dword ptr [eax + 4]
            fmul st(0), st(1)
            fadd dword ptr [esp + 0x60]
            fstp dword ptr [esp + 0x60]
            fstp st(0)
            fld dword ptr [esp + 0x10]
            jne L0045d455
            fadd st(0), st(0)
            fld dword ptr [esp + 0x14]
            fxch st(1)
            fsubr dword ptr [gUNK_00589fb0]
            fxch st(1)
            fcompp
            mov ecx, 2
            fnstsw ax
            test ah, 1
            jne L0045d42d
            mov ecx, dword ptr [esp + 0x4c]
    L0045d42d:
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_00589fd4]
            fld dword ptr [esp + 0x14]
            fxch st(1)
            fsubr dword ptr [gMatchFloat_00589fd4]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L0045d49e
            mov eax, 2
            jmp L0045d4a2
    L0045d455:
            fmul dword ptr [gMatchFloat_00589fd4]
            fld dword ptr [esp + 0x14]
            fxch st(1)
            fsubr dword ptr [gMatchFloat_00589fd4]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L0045d476
            xor ecx, ecx
            jmp L0045d47a
    L0045d476:
            mov ecx, dword ptr [esp + 0x4c]
    L0045d47a:
            fld dword ptr [esp + 0x10]
            fadd st(0), st(0)
            fld dword ptr [esp + 0x14]
            fxch st(1)
            fsubr dword ptr [gUNK_00589fb0]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L0045d49e
            mov eax, 1
            jmp L0045d4a2
    L0045d49e:
            mov eax, dword ptr [esp + 0x48]
    L0045d4a2:
            mov edx, dword ptr [esp + 0x34]
            mov ebp, dword ptr [esp + 0x7c]
            mov dword ptr [gTemp_group], edx
            mov edx, dword ptr [esp + 0x8c]
            push edx
            lea edx, [esp + 0x60]
            push edx
            lea edx, [esp + 0x6c]
            push edx
            mov edx, dword ptr [esp + 0x84]
            push eax
            mov eax, dword ptr [esp + 0x38]
            push ecx
            mov ecx, dword ptr [esp + 0x2c]
            push eax
            mov eax, dword ptr [esp + 0x68]
            push ecx
            mov ecx, dword ptr [esp + 0x90]
            push ebp
            push edx
            mov edx, dword ptr [esp + 0x54]
            push eax
            push ecx
            push edx
            call dword ptr [esp + 0xb8]
            add esp, 0x30
            test eax, eax
            jne L0045d55e
            mov ebx, dword ptr [esp + 0x24]
            jmp L0045d507
    L0045d4fd:
            fstp st(0)
    L0045d4ff:
            mov ebp, dword ptr [esp + 0x7c]
            mov edi, dword ptr [esp + 0x2c]
    L0045d507:
            mov eax, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x28]
            inc ecx
            add esi, 0x1c
            mov eax, dword ptr [eax + 0x4c]
            mov dword ptr [esp + 0x28], ecx
            mov ecx, dword ptr [eax + 0x18]
            lea edx, [eax + 0x18]
            mov dword ptr [esp + 0x54], edx
            lea eax, [edi + ecx]
            xor ecx, ecx
            mov cx, word ptr [eax + 0x1c]
            cmp dword ptr [esp + 0x28], ecx
            jl L0045cfd4
            mov ecx, dword ptr [esp + 0x30]
    L0045d53b:
            mov eax, dword ptr [ecx + 0x4c]
            mov edx, dword ptr [esp + 0x34]
            xor esi, esi
            inc edx
            mov si, word ptr [eax + 8]
            add edi, 0x24
            cmp edx, esi
            mov dword ptr [esp + 0x34], edx
            mov dword ptr [esp + 0x2c], edi
            jl L0045cfb3
    L0045d55c:
            xor eax, eax
    L0045d55e:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x60
            ret 0x1c
    L0045d568:
            fstp st(0)
            jmp L0045d507
            nop
            nop
            nop
            nop
    }
}
