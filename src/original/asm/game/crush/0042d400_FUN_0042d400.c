/* Original assembly of FUN_0042d400. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042d400
void C2_NAKED C2_HOOK_FASTCALL FUN_0042d400(tCar_spec* pCar, int pPoint_count, const br_vector3* pPoints, const br_vector3* pForce, undefined4 pArg5) {
    __asm {
            sub esp, 0x50
            mov eax, dword ptr [ecx + 0x18d4]
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            test eax, eax
            mov dword ptr [esp + 0x14], ecx
            je L0042d759
            mov edx, dword ptr [ecx + 0x1b4]
            test edx, edx
            jne L0042d759
            mov dl, byte ptr [eax + 0x4b8]
            test dl, dl
            jne L0042d759
            mov esi, dword ptr [esp + 0x68]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fst dword ptr [esp + 0x68]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [ecx + 0x18d0]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(2)
            fmul st(0), st(1)
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gMin_crush_force]
            fnstsw ax
            test ah, 0x41
            jne L0042d757
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gFloat_00589a80]
            fnstsw ax
            test ah, 0x41
            jne L0042d4a3
            mov dword ptr [esp + 0x10], 0x41200000
    L0042d4a3:
            fdivr qword ptr [gDOUBLE_00589a60]
            mov eax, dword ptr [esp + 0x64]
            mov edx, 1
            cmp edi, 4
            mov dword ptr [esp + 0x68], edx
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 4]
            fld st(2)
            _emit 0xd8
        _emit 0x0e
            _emit 0xd9
        _emit 0x00
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(3)
            fstp dword ptr [esp + 0x24]
            _emit 0xd9
        _emit 0x00
            fxch st(4)
            fmul st(0), st(6)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 4]
            fxch st(5)
            fmul st(0), st(6)
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [eax + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            jle L0042d512
            mov edi, 4
    L0042d512:
            cmp edi, 1
            jle L0042d5da
            dec edi
            lea ecx, [esp + 0x40]
            lea esi, [eax + 0x14]
            mov dword ptr [esp + 0x64], edi
    L0042d527:
            xor ebp, ebp
            mov byte ptr [esp + 0x68], 1
            test edx, edx
            jle L0042d584
            lea ebx, [esi - 8]
            lea edi, [esp + 0x34]
    L0042d539:
            _emit 0xd9
        _emit 0x03
            fsub dword ptr [edi - 4]
            fabs
            fcomp qword ptr [gDOUBLE_00589a88]
            fnstsw ax
            test ah, 1
            je L0042d575
            fld dword ptr [esi - 4]
            _emit 0xd8
        _emit 0x27
            fabs
            fcomp qword ptr [gDOUBLE_00589a88]
            fnstsw ax
            test ah, 1
            je L0042d575
            _emit 0xd9
        _emit 0x06
            fsub dword ptr [edi + 4]
            fabs
            fcomp qword ptr [gDOUBLE_00589a88]
            fnstsw ax
            test ah, 1
            jne L0042d57f
    L0042d575:
            inc ebp
            add edi, 0xc
            cmp ebp, edx
            jl L0042d539
            jmp L0042d584
    L0042d57f:
            mov byte ptr [esp + 0x68], 0
    L0042d584:
            mov al, byte ptr [esp + 0x68]
            test al, al
            je L0042d5c0
            mov eax, dword ptr [esi - 8]
            inc edx
            fld dword ptr [esp + 0x18]
            mov dword ptr [ecx - 4], eax
            mov eax, dword ptr [esi - 4]
            mov dword ptr [ecx], eax
            mov eax, dword ptr [esi]
            mov dword ptr [ecx + 4], eax
            add ecx, 0xc
            fadd dword ptr [esi - 8]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fadd dword ptr [esi - 4]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            _emit 0xd8
        _emit 0x06
            fstp dword ptr [esp + 0x20]
    L0042d5c0:
            mov eax, dword ptr [esp + 0x64]
            add esi, 0xc
            dec eax
            mov dword ptr [esp + 0x64], eax
            jne L0042d527
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x68], edx
    L0042d5da:
            fild dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fdiv st(0), st(3)
            fxch st(1)
            mov eax, dword ptr [gCrush_lists]
            mov edi, 0
            test eax, eax
            fdiv st(0), st(3)
            fxch st(2)
            fdiv st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            je L0042d638
            mov esi, offset gCrush_lists
    L0042d61b:
            cmp eax, ecx
            je L0042d638
            cmp esi, offset gSplit_car_collision_infos
            jge L0042d638
            mov eax, dword ptr [esi + 0x158]
            add esi, 0x158
            inc edi
            test eax, eax
            jne L0042d61b
    L0042d638:
            mov eax, edi
            shl eax, 3
            sub eax, edi
            lea eax, [eax + eax*2]
            lea esi, [edi + eax*2]
            shl esi, 3
            mov eax, dword ptr [esi + gCrush_lists]
            test eax, eax
            je L0042d714
            mov ebx, dword ptr [esi + gCrush_lists+0x4]
            cmp ebx, 4
            jge L0042d6a2
            mov ecx, dword ptr [esp + 0x6c]
            mov eax, dword ptr [esp + 0x10]
            push ecx
            push eax
            lea ecx, [esp + 0x2c]
            lea eax, [esp + 0x20]
            push ecx
            push eax
            lea eax, [ebx*8]
            lea ecx, [esp + 0x40]
            sub eax, ebx
            push ecx
            lea eax, [eax + eax*2]
            lea ecx, [esi + eax*4 + gCrush_lists+0x8]
            call SetCrush
            inc dword ptr [esi + gCrush_lists+0x4]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x50
            ret 0xc
    L0042d6a2:
            fld dword ptr [esi + gCrush_lists+0x48]
            mov ecx, 1
            xor ebp, ebp
            cmp ebx, ecx
            jle L0042d6d0
            lea edi, [esi + gCrush_lists+0x9c]
    L0042d6b9:
            _emit 0xd8
        _emit 0x17
            fnstsw ax
            test ah, 0x41
            jne L0042d6c8
            fstp st(0)
            _emit 0xd9
        _emit 0x07
            mov ebp, ecx
    L0042d6c8:
            inc ecx
            add edi, 0x54
            cmp ecx, ebx
            jl L0042d6b9
    L0042d6d0:
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L0042d759
            mov ecx, dword ptr [esp + 0x6c]
            mov eax, dword ptr [esp + 0x10]
            push ecx
            push eax
            lea ecx, [esp + 0x2c]
            lea eax, [esp + 0x20]
            push ecx
            push eax
            mov eax, ebp
            lea ecx, [esp + 0x40]
            shl eax, 3
            sub eax, ebp
            push ecx
            lea eax, [eax + eax*2]
            lea ecx, [esi + eax*4 + gCrush_lists+0x8]
            call SetCrush
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x50
            ret 0xc
    L0042d714:
            cmp edi, 8
            jge L0042d759
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esi + gCrush_lists], ecx
            mov ecx, dword ptr [esp + 0x6c]
            mov dword ptr [esi + gCrush_lists+0x4], 1
            push ecx
            lea ecx, [esp + 0x28]
            push eax
            push ecx
            lea eax, [esp + 0x24]
            lea ecx, [esp + 0x3c]
            push eax
            push ecx
            lea ecx, [esi + gCrush_lists+0x8]
            call SetCrush
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x50
            ret 0xc
    L0042d757:
            fstp st(0)
    L0042d759:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x50
            ret 0xc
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
