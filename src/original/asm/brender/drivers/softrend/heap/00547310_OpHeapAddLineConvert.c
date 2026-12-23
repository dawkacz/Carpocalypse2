/* Original assembly of OpHeapAddLineConvert. heap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00547310
void C2_NAKED C2_HOOK_CDECL OpHeapAddLineConvert(brp_block* block, brp_vertex* v0, brp_vertex* v1) {
    __asm {
            mov eax, dword ptr [rend+0x58]
            sub esp, 0x88
            mov ecx, dword ptr [eax + 0x588]
            push ebx
            push ebp
            push esi
            mov edx, dword ptr [ecx + 4]
            mov ebx, dword ptr [ecx]
            mov ecx, dword ptr [ecx + 8]
            add edx, ebx
            add ecx, 0x98
            push edi
            cmp ecx, edx
            ja L00547524
            mov ecx, dword ptr [eax + 0x40]
            mov ebp, dword ptr [esp + 0xa4]
            test ecx, ecx
            jne L005473af
            mov edx, dword ptr [esp + 0xa0]
            mov ecx, dword ptr [eax + 0x584]
            xor eax, eax
            fld dword ptr [edx + 0x10]
            mov ax, word ptr [ecx + 0x20]
            fstp dword ptr [esp + 0x10]
            dec eax
            je L0054739c
            dec eax
            je L00547385
            dec eax
            jne L005473b7
            fld dword ptr [ebp + 0x10]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L005473b7
            fld dword ptr [ebp + 0x10]
            fstp dword ptr [esp + 0x10]
            jmp L005473b7
    L00547385:
            fld dword ptr [ebp + 0x10]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L005473b7
            fld dword ptr [ebp + 0x10]
            fstp dword ptr [esp + 0x10]
            jmp L005473b7
    L0054739c:
            fld dword ptr [ebp + 0x10]
            fadd dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058c92c]
            fstp dword ptr [esp + 0x10]
            jmp L005473b7
    L005473af:
            mov dword ptr [esp + 0x10], 0
    L005473b7:
            mov edx, dword ptr [esp + 0xa0]
            lea eax, [esp + 0x18]
            push edx
            push eax
            call ConvertVertex
            lea ecx, [esp + 0x58]
            push ebp
            push ecx
            call ConvertVertex
            mov edx, dword ptr [rend+0x58]
            lea esi, [esp + 0x18]
            mov eax, dword ptr [edx + 0x588]
            mov ebx, dword ptr [eax + 8]
            lea ecx, [ebx + 0x18]
            mov dword ptr [eax + 8], ecx
            mov dword ptr [ebx + 4], 0x10a
            mov edx, dword ptr [rend+0x58]
            mov eax, dword ptr [edx + 0x79c]
            mov dword ptr [ebx + 8], eax
            mov ecx, dword ptr [rend+0x58]
            mov eax, dword ptr [ecx + 0x588]
            mov ecx, 0x10
            mov edx, dword ptr [eax + 8]
            mov edi, edx
            rep movsd
            mov edi, dword ptr [eax + 8]
            mov ecx, 0x10
            add edi, 0x40
            lea esi, [esp + 0x58]
            mov dword ptr [eax + 8], edi
            mov dword ptr [ebx + 0xc], edx
            mov edx, dword ptr [rend+0x58]
            mov eax, dword ptr [edx + 0x588]
            mov edx, dword ptr [eax + 8]
            mov edi, edx
            rep movsd
            mov esi, dword ptr [eax + 8]
            add esi, 0x40
            mov dword ptr [eax + 8], esi
            mov dword ptr [ebx + 0x10], edx
            mov eax, dword ptr [rend+0x58]
            mov ecx, dword ptr [eax + 0x58c]
            test ecx, ecx
            je L005474a9
            mov ecx, dword ptr [esp + 0xa0]
            lea edx, [esp + 0x10]
            push edx
            fld dword ptr [ecx + 0x10]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [ebp + 0x10]
            fstp dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax + 0x584]
            mov edx, dword ptr [eax + 0x598]
            push ecx
            mov ecx, dword ptr [eax + 0x594]
            push edx
            mov edx, dword ptr [eax + 0x590]
            push ecx
            push edx
            push ebx
            call dword ptr [eax + 0x58c]
            add esp, 0x18
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x88
            ret
    L005474a9:
            mov esi, dword ptr [eax + 0x584]
            test byte ptr [esi + 0x1c], 4
            je L005474d6
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax]
            mov dword ptr [ebx], ecx
            mov edx, dword ptr [rend+0x58]
            mov eax, dword ptr [edx + 0x584]
            mov ecx, dword ptr [eax]
            mov dword ptr [ecx], ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x88
            ret
    L005474d6:
            fld dword ptr [esi + 0xc]
            fsubr dword ptr [esp + 0x10]
            fcom dword ptr [gMatchData_0058c928]
            fnstsw ax
            test ah, 1
            je L005474f0
            fstp st(0)
            xor eax, eax
            jmp L00547509
    L005474f0:
            fld dword ptr [esi + 0x18]
            fmul st(0), st(1)
            call _ftol
            xor ecx, ecx
            mov cx, word ptr [esi + 4]
            cmp eax, ecx
            fstp st(0)
            jl L00547509
            lea eax, [ecx - 1]
    L00547509:
            mov edx, dword ptr [esi]
            shl eax, 2
            mov ecx, dword ptr [eax + edx]
            mov dword ptr [ebx], ecx
            mov edx, dword ptr [rend+0x58]
            mov ecx, dword ptr [edx + 0x584]
            mov edx, dword ptr [ecx]
            mov dword ptr [edx + eax], ebx
    L00547524:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x88
            ret
            nop
    }
}
