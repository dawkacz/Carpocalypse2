/* Original assembly of GetItemAtMousePos. interface-scrollers.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004677d0
int C2_NAKED C2_HOOK_FASTCALL GetItemAtMousePos(tFrontend_spec *pFrontend, int pX, int pY) {
    __asm {
            push ecx
            push ebx
            mov ebx, dword ptr [ecx + 0x104]
            mov dword ptr [esp + 4], edx
            push esi
            xor edx, edx
            push edi
            test ebx, ebx
            jle L00467878
            fild dword ptr [esp + 0xc]
            mov eax, dword ptr [gCurrent_frontend_spec]
            mov edi, offset gFrontend_brender_items+0x4
            fstp dword ptr [esp + 0xc]
            lea ecx, [eax + 0x15c]
    L00467800:
            mov eax, dword ptr [edi]
            fld dword ptr [esp + 0xc]
            mov esi, dword ptr [eax + 8]
            fcomp dword ptr [esi + 0x28]
            fnstsw ax
            test ah, 1
            jne L00467857
            fld dword ptr [esi + 0x78]
            fld dword ptr [esp + 0xc]
            fcompp
            fnstsw ax
            test ah, 0x41
            je L00467857
            fild dword ptr [esp + 0x14]
            fld dword ptr [esi + 4]
            fchs
            fld st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L00467855
            fld dword ptr [esi + 0x2c]
            fchs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            je L00467857
            mov eax, dword ptr [ecx - 4]
            test eax, eax
            jle L00467857
            cmp dword ptr [ecx], 0
            jne L0046786f
            jmp L00467857
    L00467855:
            fstp st(0)
    L00467857:
            inc edx
            add edi, 0x2c
            add ecx, 0x158
            cmp edx, ebx
            jl L00467800
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebx
            pop ecx
            ret 4
    L0046786f:
            mov eax, edx
            pop edi
            pop esi
            pop ebx
            pop ecx
            ret 4
    L00467878:
            pop edi
            pop esi
            or eax, 0xffffffff
            pop ebx
            pop ecx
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
            nop
            nop
            nop
    }
}
