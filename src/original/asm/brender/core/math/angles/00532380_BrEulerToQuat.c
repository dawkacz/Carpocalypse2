/* Original assembly of BrEulerToQuat. angles.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00532380
C2_NAKED br_quat* C2_HOOK_CDECL BrEulerToQuat(br_quat* q, const br_euler* euler) {
    __asm {
            sub esp, 0x10
            mov edx, dword ptr [esp + 0x18]
            push ebx
            push esi
            mov bl, byte ptr [edx + 6]
            test bl, 0x10
            mov byte ptr [esp + 0xc], bl
            je L005323a8
            mov ax, word ptr [edx + 4]
            mov cx, word ptr [edx + 2]
            mov si, word ptr [edx]
            shr ax, 1
            shr cx, 1
            jmp L005323b9
    L005323a8:
            mov ax, word ptr [edx]
            mov cx, word ptr [edx + 2]
            mov si, word ptr [edx + 4]
            shr ax, 1
            shr cx, 1
    L005323b9:
            mov dl, bl
            shr si, 1
            and dl, 4
            mov byte ptr [esp + 0x20], dl
            je L005323c9
            neg ecx
    L005323c9:
            and esi, 0xffff
            and eax, 0xffff
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x10]
            fild dword ptr [esp + 0x14]
            and ecx, 0xffff
            mov eax, dword ptr [esp + 0xc]
            mov dword ptr [esp + 0x14], ecx
            and eax, 0xff
            fmul qword ptr [gMatchDouble_0058b898]
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058b898]
            fild dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fld st(1)
            fld st(2)
            fld dword ptr [esp + 0x14]
            fxch st(5)
            fmul qword ptr [gMatchDouble_0058b898]
            fxch st(2)
            fcos
            shl eax, 2
            xor ecx, ecx
            mov cl, byte ptr [eax + gMatchData_0066cba0]
            mov esi, ecx
            xor ecx, ecx
            fxch st(3)
            fsin
            fxch st(1)
            fsin
            fxch st(5)
            fcos
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x14]
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x10]
            fcos
            fxch st(2)
            fsin
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(5)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(5)
            fst dword ptr [esp + 8]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x14]
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fstp st(5)
            fxch st(5)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fxch st(5)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            fmul dword ptr [esp + 8]
            fxch st(3)
            fstp dword ptr [esp + 0x10]
            mov cl, byte ptr [eax + gMatchData_0066cba1]
            xor edx, edx
            fstp dword ptr [esp + 8]
            mov dl, byte ptr [eax + gMatchData_0066cba2]
            fstp dword ptr [esp + 0xc]
            fstp dword ptr [esp + 0x14]
            test bl, 8
            fxch st(1)
            je L0053251a
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0xc]
            fadd dword ptr [esp + 8]
            fld dword ptr [esp + 8]
            fxch st(2)
            fadd dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fxch st(3)
            fsub dword ptr [esp + 0xc]
            fxch st(3)
            fsub dword ptr [esp + 0x14]
            fxch st(2)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(3)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(5)
            fxch st(1)
            mov eax, dword ptr [esp + 0x1c]
            fstp dword ptr [eax + esi*4]
            fxch st(2)
            fstp dword ptr [eax + ecx*4]
            fstp dword ptr [eax + edx*4]
            jmp L00532575
    L0053251a:
            fld dword ptr [esp + 0xc]
            fld dword ptr [esp + 8]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fxch st(3)
            fmul st(0), st(5)
            fld dword ptr [esp + 8]
            fxch st(3)
            fmul st(0), st(5)
            fld dword ptr [esp + 0xc]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul st(0), st(5)
            fxch st(1)
            mov eax, dword ptr [esp + 0x1c]
            fstp dword ptr [eax + esi*4]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            fmul st(0), st(5)
            fxch st(2)
            faddp st(3), st(0)
            fmul st(0), st(3)
            fxch st(2)
            fstp dword ptr [eax + ecx*4]
            fld dword ptr [esp + 0x10]
            fmul st(0), st(4)
            fxch st(2)
            fsubp st(1), st(0)
            fld dword ptr [esp + 0x14]
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [eax + edx*4]
            faddp st(1), st(0)
    L00532575:
            fstp dword ptr [eax + 0xc]
            mov dl, byte ptr [esp + 0x20]
            fstp st(0)
            test dl, dl
            fstp st(0)
            je L0053258c
            fld dword ptr [eax + ecx*4]
            fchs
            fstp dword ptr [eax + ecx*4]
    L0053258c:
            pop esi
            pop ebx
            add esp, 0x10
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
    }
}
