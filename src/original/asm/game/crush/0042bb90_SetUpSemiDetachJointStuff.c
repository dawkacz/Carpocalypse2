/* Original assembly of SetUpSemiDetachJointStuff. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042bb90
void C2_NAKED C2_HOOK_FASTCALL SetUpSemiDetachJointStuff(tCar_crush_detach_data* pDetach_data, const br_model* pModel, const br_bounds3* pBounds) {
    __asm {
            sub esp, 0x2c
            mov eax, dword ptr [ecx + 0x24]
            push ebx
            push ebp
            mov ebp, edx
            mov ebx, dword ptr [esp + 0x38]
            cmp eax, 3
            lea eax, [ebp + 0x34]
            push esi
            mov dword ptr [esp + 0x18], eax
            lea eax, [ebp + 0x40]
            push edi
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x20], eax
            jne L0042bc83
            xor eax, eax
            mov dword ptr [esp + 0x10], 0x7f7fffff
            mov ax, word ptr [ecx + 0x30]
            mov ecx, dword ptr [ebp + 8]
            lea eax, [eax + eax*4]
            mov edx, dword ptr [ecx + eax*8]
            lea eax, [ecx + eax*8]
            mov dword ptr [esp + 0x30], edx
            mov ecx, dword ptr [eax + 4]
            mov dword ptr [esp + 0x34], ecx
            mov edx, dword ptr [eax + 8]
            mov dword ptr [esp + 0x38], edx
            mov dl, byte ptr [esp + 0x40]
            xor ecx, ecx
    L0042bbed:
            mov eax, ecx
            mov esi, ecx
            sar eax, 1
            and esi, 1
            and eax, 1
            mov edi, ecx
            mov esi, dword ptr [esp + esi*4 + 0x1c]
            mov eax, dword ptr [esp + eax*4 + 0x1c]
            sar edi, 2
            _emit 0xd9
        _emit 0x06
            fld dword ptr [eax + 4]
            and edi, 1
            mov eax, dword ptr [esp + edi*4 + 0x1c]
            fld dword ptr [eax + 8]
            fxch st(1)
            fxch st(2)
            fsub dword ptr [esp + 0x30]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fsub dword ptr [esp + 0x34]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fsub dword ptr [esp + 0x38]
            fxch st(2)
            fst dword ptr [esp + 0x40]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x40]
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcom dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L0042bc6e
            fstp dword ptr [esp + 0x10]
            mov dl, cl
            jmp L0042bc70
    L0042bc6e:
            fstp st(0)
    L0042bc70:
            inc ecx
            cmp ecx, 8
            jl L0042bbed
            mov ecx, dword ptr [esp + 0x18]
            jmp L0042bd63
    L0042bc83:
            mov dword ptr [esp + 0x10], 0x7f7fffff
            xor edx, edx
    L0042bc8d:
            mov eax, edx
            mov esi, ebx
            and eax, 1
            mov edi, 3
            mov ecx, dword ptr [esp + eax*4 + 0x1c]
            mov eax, edx
            sar eax, 1
            _emit 0xd9
        _emit 0x01
            and eax, 1
            mov ecx, dword ptr [esp + eax*4 + 0x1c]
            mov eax, edx
            fstp dword ptr [esp + 0x24]
            fld dword ptr [ecx + 4]
            sar eax, 2
            and eax, 1
            mov ecx, dword ptr [esp + eax*4 + 0x1c]
            lea eax, [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [ecx + 8]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [gMatchData_00589a50]
            lea ecx, [esp + 0x24]
            sub esi, eax
    L0042bcd8:
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [esi + ecx]
            fabs
            fst dword ptr [esp + 0x14]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L0042bcf2
            fstp st(0)
            fld dword ptr [esp + 0x14]
    L0042bcf2:
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [esi + ecx + 0xc]
            fabs
            fst dword ptr [esp + 0x14]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L0042bd0d
            fstp st(0)
            fld dword ptr [esp + 0x14]
    L0042bd0d:
            add ecx, 4
            dec edi
            jne L0042bcd8
            fcom dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L0042bd40
            mov ecx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x30], ecx
            mov ecx, dword ptr [esp + 0x2c]
            mov byte ptr [esp + 0x40], dl
            mov dword ptr [esp + 0x34], eax
            mov dword ptr [esp + 0x38], ecx
            jmp L0042bd42
    L0042bd40:
            fstp st(0)
    L0042bd42:
            inc edx
            cmp edx, 8
            jl L0042bc8d
            mov edx, ebp
            lea ecx, [esp + 0x30]
            call FindNearestVertex
            mov ecx, dword ptr [esp + 0x18]
            mov dl, byte ptr [esp + 0x40]
            mov word ptr [ecx + 0x30], ax
    L0042bd63:
            mov byte ptr [ecx + 0x32], dl
            lea eax, [ebx + 0xc]
            fld dword ptr [ebp + 0x34]
            fld dword ptr [ebp + 0x38]
            fld dword ptr [ebp + 0x3c]
            fxch st(2)
            fadd dword ptr [ebp + 0x40]
            fxch st(1)
            fadd dword ptr [ebp + 0x44]
            fxch st(2)
            fadd dword ptr [ebp + 0x48]
            fld st(1)
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(3)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [gFLOAT_00589a2c]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [gFLOAT_00589a2c]
            fld dword ptr [gMatchData_00589a50]
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            xor dl, dl
            mov dword ptr [esp + 0x1c], ebx
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            mov dword ptr [esp + 0x20], eax
            xor ecx, ecx
    L0042bdcb:
            cmp ecx, 2
            je L0042bdfe
            mov eax, ecx
            mov esi, ecx
            sar eax, 1
            and esi, 1
            shl eax, 2
            mov esi, dword ptr [esp + esi*4 + 0x1c]
            fld dword ptr [esp + eax + 0x24]
            fsub dword ptr [esi + eax]
            fabs
            fcom dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L0042bdfc
            fstp dword ptr [esp + 0x10]
            mov dl, cl
            jmp L0042bdfe
    L0042bdfc:
            fstp st(0)
    L0042bdfe:
            inc ecx
            cmp ecx, 6
            jl L0042bdcb
            mov ecx, dword ptr [esp + 0x18]
            pop edi
            pop esi
            pop ebp
            mov byte ptr [ecx + 0x33], dl
            pop ebx
            add esp, 0x2c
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
            nop
    }
}
