/* Original assembly of ClippedRenderLine. clip.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054c320
void C2_NAKED C2_HOOK_STDCALL ClippedRenderLine(br_soft_renderer* renderer, brp_block* block, brp_vertex* cp_in) {
    __asm {
            mov edx, dword ptr [esp + 4]
            push esi
            push edi
            mov edi, dword ptr [esp + 0x14]
            mov esi, 2
            lea ecx, [edi + 0x10]
    L0054c332:
            fld dword ptr [ecx - 0xc]
            fmul dword ptr [edx + 0x5f8]
            _emit 0xd8
        _emit 0x31
            fadd dword ptr [edx + 0x5b8]
            fstp dword ptr [ecx + 4]
            fld dword ptr [edx + 0x5fc]
            fmul dword ptr [ecx - 8]
            _emit 0xd8
        _emit 0x31
            fadd dword ptr [edx + 0x5bc]
            fld dword ptr [ecx - 4]
            fxch st(1)
            fstp dword ptr [ecx + 8]
            fmul dword ptr [edx + 0x600]
            _emit 0xd8
        _emit 0x31
            fadd dword ptr [gScreenZOffset]
            fld dword ptr [ecx + 4]
            fxch st(1)
            fadd dword ptr [edx + 0x5c0]
            fstp dword ptr [ecx + 0xc]
            fcomp dword ptr [scache+0xec]
            fnstsw ax
            test ah, 0x41
            jne L0054c390
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [scache+0xec], eax
    L0054c390:
            fld dword ptr [ecx + 4]
            fcomp dword ptr [scache+0xe4]
            fnstsw ax
            test ah, 1
            je L0054c3a8
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [scache+0xe4], eax
    L0054c3a8:
            fld dword ptr [ecx + 8]
            fcomp dword ptr [scache+0xf0]
            fnstsw ax
            test ah, 0x41
            jne L0054c3c0
            mov eax, dword ptr [ecx + 8]
            mov dword ptr [scache+0xf0], eax
    L0054c3c0:
            fld dword ptr [ecx + 8]
            fcomp dword ptr [scache+0xe8]
            fnstsw ax
            test ah, 1
            je L0054c3d8
            mov eax, dword ptr [ecx + 8]
            mov dword ptr [scache+0xe8], eax
    L0054c3d8:
            add ecx, 0x40
            dec esi
            jne L0054c332
            mov eax, dword ptr [esp + 0x10]
            lea ecx, [edi + 0x40]
            push ecx
            push edi
            push eax
            call dword ptr [eax]
            add esp, 0xc
            pop edi
            pop esi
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
    }
}
