/* Original assembly of FindNearestVertex. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042bb00
tU16 C2_NAKED C2_HOOK_FASTCALL FindNearestVertex(br_vector3* pPoint, const br_model* pModel) {
    __asm {
            sub esp, 8
            push ebx
            push esi
            push edi
            mov di, word ptr [edx + 0x10]
            xor ebx, ebx
            xor esi, esi
            test di, di
            mov dword ptr [esp + 0x10], 0x7f7fffff
            jbe L0042bb7c
            mov edx, dword ptr [edx + 8]
    L0042bb1e:
            fld dword ptr [edx]
            fld dword ptr [ecx + 4]
            fld dword ptr [edx + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [edx + 8]
            fxch st(4)
            fsubr dword ptr [ecx]
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(3)
            fsubp st(3), st(0)
            fst dword ptr [esp + 0xc]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fstp st(1)
            fcom dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L0042bb71
            fstp dword ptr [esp + 0x10]
            mov ebx, esi
            jmp L0042bb73
    L0042bb71:
            fstp st(0)
    L0042bb73:
            inc esi
            add edx, 0x28
            cmp si, di
            jb L0042bb1e
    L0042bb7c:
            pop edi
            mov ax, bx
            pop esi
            pop ebx
            add esp, 8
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
    }
}
