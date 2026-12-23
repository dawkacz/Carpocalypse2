/* Original assembly of BrEulerToMatrix34. angles.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00531de0
C2_NAKED br_matrix34* C2_HOOK_CDECL BrEulerToMatrix34(br_matrix34* mat, const br_euler* euler) {
    __asm {
            sub esp, 0x20
            mov edx, dword ptr [esp + 0x28]
            push ebx
            push ebp
            push esi
            mov bl, byte ptr [edx + 6]
            push edi
            test bl, 0x10
            mov byte ptr [esp + 0x28], bl
            je L00531e04
            mov ax, word ptr [edx + 4]
            mov cx, word ptr [edx + 2]
            mov si, word ptr [edx]
            jmp L00531e0f
    L00531e04:
            mov ax, word ptr [edx]
            mov cx, word ptr [edx + 2]
            mov si, word ptr [edx + 4]
    L00531e0f:
            test bl, 4
            je L00531e1a
            neg eax
            neg ecx
            neg esi
    L00531e1a:
            and esi, 0xffff
            and eax, 0xffff
            mov dword ptr [esp + 0x2c], esi
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x2c]
            fild dword ptr [esp + 0x38]
            and ecx, 0xffff
            mov esi, dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x38], ecx
            and esi, 0xff
            fmul qword ptr [gMatchDouble_0058b898]
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058b898]
            fild dword ptr [esp + 0x38]
            fxch st(2)
            fst dword ptr [esp + 0x38]
            fld st(1)
            fld dword ptr [esp + 0x38]
            fxch st(4)
            fmul qword ptr [gMatchDouble_0058b898]
            fxch st(1)
            fcos
            shl esi, 2
            xor ecx, ecx
            xor edx, edx
            mov cl, byte ptr [esi + gMatchData_0066cba0]
            fxch st(2)
            fsin
            fxch st(3)
            fsin
            fxch st(4)
            fcos
            fxch st(1)
            fst dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            fst dword ptr [esp + 0x38]
            fxch st(4)
            fxch st(1)
            fcos
            fxch st(2)
            fsin
            fxch st(3)
            fst dword ptr [esp + 0x38]
            fxch st(1)
            fst dword ptr [esp + 0x38]
            fxch st(5)
            fst dword ptr [esp + 0x38]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(5)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fst dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x10]
            fxch st(5)
            fmul st(0), st(4)
            fxch st(3)
            fstp dword ptr [esp + 0x38]
            fxch st(4)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x38]
            fxch st(5)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(5)
            fstp dword ptr [esp + 0x38]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            mov dl, byte ptr [esi + gMatchData_0066cba1]
            xor eax, eax
            mov al, byte ptr [esi + gMatchData_0066cba2]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            test bl, 8
            mov esi, eax
            je L00531ff1
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x38]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x34]
            mov ebx, ecx
            lea edi, [edx + edx*2]
            shl ebx, 4
            lea ebp, [ecx + edi]
            fstp dword ptr [ebx + eax]
            fxch st(1)
            fstp dword ptr [eax + ebp*4]
            fld dword ptr [esp + 0x28]
            fxch st(5)
            fmul st(0), st(6)
            lea ebx, [esi + esi*2]
            lea ebp, [ecx + ecx*2]
            add ecx, ebx
            mov dword ptr [esp + 0x34], ebp
            fstp dword ptr [eax + ecx*4]
            fld dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            lea ecx, [edx + ebp]
            mov ebp, edx
            shl ebp, 4
            fstp dword ptr [eax + ecx*4]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fchs
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fsub dword ptr [esp + 0x2c]
            fxch st(1)
            fsubr dword ptr [esp + 0x28]
            fxch st(4)
            fadd dword ptr [esp + 0x1c]
            fxch st(3)
            fsub dword ptr [esp + 0x20]
            fxch st(4)
            fstp dword ptr [ebp + eax]
            mov ecx, dword ptr [esp + 0x34]
            add edx, ebx
            fxch st(1)
            fchs
            fxch st(1)
            fstp dword ptr [eax + edx*4]
            add ecx, esi
            mov ebx, esi
            add esi, edi
            fstp dword ptr [eax + ecx*4]
            fstp dword ptr [eax + esi*4]
            shl ebx, 4
            jmp L005320b7
    L00531ff1:
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x1c]
            fxch st(4)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(1)
            mov eax, dword ptr [esp + 0x34]
            mov ebx, ecx
            shl ebx, 4
            lea edi, [edx + edx*2]
            lea ebp, [ecx + ecx*2]
            fstp dword ptr [ebx + eax]
            fxch st(4)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            fsub dword ptr [esp + 0x1c]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fadd dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fxch st(5)
            mov dword ptr [esp + 0x34], ebp
            lea ebp, [ecx + edi]
            lea ebx, [esi + esi*2]
            fstp dword ptr [eax + ebp*4]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            add ecx, ebx
            mov ebp, edx
            shl ebp, 4
            fstp dword ptr [eax + ecx*4]
            mov ecx, dword ptr [esp + 0x34]
            fxch st(1)
            fadd dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x38]
            fxch st(3)
            add ecx, edx
            add edx, ebx
            mov ebx, esi
            fstp dword ptr [eax + ecx*4]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fsub dword ptr [esp + 0x2c]
            fxch st(1)
            fmul st(0), st(5)
            fxch st(4)
            fstp dword ptr [ebp + eax]
            mov ecx, dword ptr [esp + 0x34]
            fxch st(1)
            fchs
            fxch st(1)
            fstp dword ptr [eax + edx*4]
            add ecx, esi
            add esi, edi
            fstp dword ptr [eax + ecx*4]
            shl ebx, 4
            fstp dword ptr [eax + esi*4]
    L005320b7:
            fstp dword ptr [ebx + eax]
            pop edi
            xor ecx, ecx
            pop esi
            pop ebp
            fstp st(0)
            mov dword ptr [eax + 0x2c], ecx
            mov dword ptr [eax + 0x28], ecx
            mov dword ptr [eax + 0x24], ecx
            pop ebx
            add esp, 0x20
            ret
            nop
    }
}
