/* Original assembly of GetNewBoundingBox. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045f5b0
void C2_NAKED C2_HOOK_FASTCALL GetNewBoundingBox(br_bounds* b2, br_bounds* b1, br_matrix34* m) {
    __asm {
            sub esp, 0x30
            push ebx
            mov ebx, dword ptr [esp + 0x38]
            push esi
            push edi
            mov esi, edx
            mov edi, ecx
            push ebx
            push esi
            push edi
            call BrMatrix34ApplyP
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [edi + 4]
            mov edx, dword ptr [edi + 8]
            mov dword ptr [edi + 0xc], eax
            mov dword ptr [edi + 0x10], ecx
            mov dword ptr [edi + 0x14], edx
            fld dword ptr [esi + 0xc]
            fsub dword ptr [esi]
            add esp, 0xc
            lea eax, [ebx + 8]
            lea ecx, [esp + 0xc]
            lea edx, [esp + 0x1c]
            fstp dword ptr [esp + 0xc]
            fld dword ptr [esi + 0x10]
            fsub dword ptr [esi + 4]
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esi + 0x14]
            fsub dword ptr [esi + 8]
            lea esi, [esp + 0x18]
            sub esi, ebx
            mov ebx, 3
            fstp dword ptr [esp + 0x14]
    L0045f60d:
            fld dword ptr [ecx]
            fld dword ptr [eax - 8]
            fld dword ptr [eax - 4]
            fld dword ptr [ecx]
            fld dword ptr [eax]
            fxch st(4)
            fmulp st(3), st(0)
            fxch st(1)
            fmul dword ptr [ecx]
            fxch st(2)
            fstp dword ptr [edx - 4]
            fxch st(1)
            fstp dword ptr [edx]
            fmulp st(1), st(0)
            add edx, 0xc
            add ecx, 4
            add eax, 0xc
            dec ebx
            fstp dword ptr [esi + eax - 0xc]
            jne L0045f60d
            lea ebx, [esp + 0x18]
            mov ecx, edi
            sub ebx, edi
            mov edi, 3
    L0045f649:
            lea edx, [ebx + ecx]
            mov esi, 3
    L0045f651:
            fld dword ptr [edx]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L0045f668
            fld dword ptr [ecx]
            fadd dword ptr [edx]
            fstp dword ptr [ecx]
            jmp L0045f670
    L0045f668:
            fld dword ptr [ecx + 0xc]
            fadd dword ptr [edx]
            fstp dword ptr [ecx + 0xc]
    L0045f670:
            add edx, 0xc
            dec esi
            jne L0045f651
            add ecx, 4
            dec edi
            jne L0045f649
            pop edi
            pop esi
            pop ebx
            add esp, 0x30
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
