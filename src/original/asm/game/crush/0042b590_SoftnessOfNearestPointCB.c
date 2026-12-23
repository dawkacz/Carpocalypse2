/* Original assembly of SoftnessOfNearestPointCB. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042b590
intptr_t C2_NAKED C2_HOOK_FASTCALL SoftnessOfNearestPointCB(br_actor* pActor, br_vector3* pPoint, void* pData) {
    __asm {
            mov eax, dword ptr [ecx + 0x60]
            sub esp, 0x24
            test eax, eax
            push ebx
            push esi
            push edi
            je L0042b74e
            mov edi, dword ptr [eax + 8]
            test edi, edi
            je L0042b74e
            mov ecx, dword ptr [eax]
            test ecx, ecx
            je L0042b74e
            mov esi, dword ptr [esp + 0x34]
            mov eax, dword ptr [esi]
            fld dword ptr [eax + 4]
            fld dword ptr [eax]
            fsub dword ptr [edx]
            fxch st(1)
            fsub dword ptr [edx + 4]
            fld dword ptr [eax + 8]
            fsub dword ptr [edx + 8]
            fld dword ptr [ecx + 0x40]
            fld dword ptr [ecx + 0x40]
            fld dword ptr [ecx + 0x34]
            fxch st(5)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ecx + 0x44]
            fxch st(4)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 0x44]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0x38]
            fxch st(1)
            fsub dword ptr [ecx + 0x34]
            fst dword ptr [esp + 0x24]
            fxch st(3)
            fsub dword ptr [ecx + 0x38]
            fst dword ptr [esp + 0x28]
            fld dword ptr [ecx + 0x48]
            fsub dword ptr [ecx + 0x3c]
            fxch st(4)
            fmul dword ptr [esp + 0x24]
            fld st(4)
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            faddp st(1), st(0)
            fxch st(1)
            fmul st(0), st(4)
            faddp st(1), st(0)
            fxch st(5)
            fsub dword ptr [esp + 0x18]
            fxch st(5)
            fstp dword ptr [esp + 0x14]
            fxch st(4)
            fst dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            fld dword ptr [ecx + 0x3c]
            fld dword ptr [ecx + 0x48]
            fxch st(6)
            fsub dword ptr [esp + 0x1c]
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fsub dword ptr [esp + 0x20]
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            faddp st(2), st(0)
            fxch st(2)
            fsub dword ptr [esp + 0x18]
            fxch st(4)
            fsub dword ptr [esp + 0x1c]
            fxch st(5)
            fsub dword ptr [esp + 0x20]
            fxch st(4)
            fst dword ptr [esp + 0x34]
            fxch st(5)
            fst dword ptr [esp + 0xc]
            fxch st(5)
            fmul dword ptr [esp + 0x34]
            fxch st(5)
            fmul dword ptr [esp + 0xc]
            fxch st(4)
            fst dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            faddp st(5), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L0042b6c3
            fld dword ptr [esp + 0x34]
            jmp L0042b6c7
    L0042b6c3:
            fld dword ptr [esp + 0x10]
    L0042b6c7:
            fsub dword ptr [esp + 0x14]
            fcomp dword ptr [esi + 4]
            fnstsw ax
            test ah, 0x41
            je L0042b74e
            xor edx, edx
            cmp word ptr [ecx + 0x10], dx
            jbe L0042b74e
    L0042b6dd:
            mov ebx, dword ptr [ecx + 8]
            mov eax, edx
            and eax, 0xffff
            lea eax, [eax + eax*4]
            fld dword ptr [ebx + eax*8]
            fld dword ptr [ebx + eax*8 + 4]
            fld dword ptr [ebx + eax*8 + 8]
            fxch st(2)
            fsub dword ptr [esp + 0x18]
            fxch st(1)
            fsub dword ptr [esp + 0x1c]
            fxch st(2)
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            lea eax, [ebx + eax*8]
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fld st(2)
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp st(1)
            fcom dword ptr [esi + 4]
            fnstsw ax
            test ah, 1
            je L0042b745
            fstp dword ptr [esi + 4]
            mov eax, dword ptr [edi + 0x28]
            mov dword ptr [esi + 8], eax
            jmp L0042b747
    L0042b745:
            fstp st(0)
    L0042b747:
            inc edx
            cmp dx, word ptr [ecx + 0x10]
            jb L0042b6dd
    L0042b74e:
            pop edi
            pop esi
            xor eax, eax
            pop ebx
            add esp, 0x24
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
