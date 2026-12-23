/* Original assembly of OpHeapAddTriangleConvert. heap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00547030
void C2_NAKED C2_HOOK_CDECL OpHeapAddTriangleConvert(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2) {
    __asm {
            mov eax, dword ptr [rend+0x58]
            sub esp, 0xd0
            mov ecx, dword ptr [eax + 0x588]
            push ebx
            push esi
            push edi
            mov edx, dword ptr [ecx + 4]
            mov ebx, dword ptr [ecx]
            mov ecx, dword ptr [ecx + 8]
            add edx, ebx
            add ecx, 0xd8
            cmp ecx, edx
            ja L005472f9
            mov ecx, dword ptr [eax + 0x40]
            test ecx, ecx
            jne L0054712c
            mov edx, dword ptr [esp + 0xe4]
            mov ecx, dword ptr [eax + 0x584]
            xor eax, eax
            fld dword ptr [edx + 0x10]
            mov ax, word ptr [ecx + 0x20]
            fstp dword ptr [esp + 0xc]
            dec eax
            je L00547108
            dec eax
            je L005470cc
            dec eax
            jne L00547134
            mov ecx, dword ptr [esp + 0xe8]
            fld dword ptr [ecx + 0x10]
            fcomp dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 0x41
            jne L005470ae
            fld dword ptr [ecx + 0x10]
            fstp dword ptr [esp + 0xc]
    L005470ae:
            mov ecx, dword ptr [esp + 0xec]
            fld dword ptr [ecx + 0x10]
            fcomp dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 0x41
            jne L00547134
            fld dword ptr [ecx + 0x10]
            fstp dword ptr [esp + 0xc]
            jmp L00547134
    L005470cc:
            mov ecx, dword ptr [esp + 0xe8]
            fld dword ptr [ecx + 0x10]
            fcomp dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 1
            je L005470e8
            fld dword ptr [ecx + 0x10]
            fstp dword ptr [esp + 0xc]
    L005470e8:
            mov edx, dword ptr [esp + 0xec]
            fld dword ptr [edx + 0x10]
            fcomp dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 1
            je L00547134
            mov eax, edx
            fld dword ptr [eax + 0x10]
            fstp dword ptr [esp + 0xc]
            jmp L00547134
    L00547108:
            mov ecx, dword ptr [esp + 0xec]
            mov edx, dword ptr [esp + 0xe8]
            fld dword ptr [ecx + 0x10]
            fadd dword ptr [edx + 0x10]
            fadd dword ptr [esp + 0xc]
            fmul dword ptr [gMatchFloat_0058c924]
            fstp dword ptr [esp + 0xc]
            jmp L00547134
    L0054712c:
            mov dword ptr [esp + 0xc], 0
    L00547134:
            mov eax, dword ptr [esp + 0xe4]
            lea ecx, [esp + 0x1c]
            push eax
            push ecx
            call ConvertVertex
            mov edx, dword ptr [esp + 0xe8]
            lea eax, [esp + 0x5c]
            push edx
            push eax
            call ConvertVertex
            mov ecx, dword ptr [esp + 0xec]
            lea edx, [esp + 0x9c]
            push ecx
            push edx
            call ConvertVertex
            mov eax, dword ptr [rend+0x58]
            lea esi, [esp + 0x1c]
            mov eax, dword ptr [eax + 0x588]
            mov ebx, dword ptr [eax + 8]
            lea ecx, [ebx + 0x18]
            mov dword ptr [eax + 8], ecx
            mov dword ptr [ebx + 4], 0x10b
            mov edx, dword ptr [rend+0x58]
            mov eax, dword ptr [edx + 0x79c]
            mov dword ptr [ebx + 8], eax
            mov ecx, dword ptr [rend+0x58]
            mov eax, dword ptr [ecx + 0x588]
            mov ecx, 0x10
            mov edx, dword ptr [eax + 8]
            mov edi, edx
            rep movsd
            mov ecx, dword ptr [eax + 8]
            lea esi, [esp + 0x5c]
            add ecx, 0x40
            mov dword ptr [eax + 8], ecx
            mov dword ptr [ebx + 0xc], edx
            mov edx, dword ptr [rend+0x58]
            mov ecx, 0x10
            mov eax, dword ptr [edx + 0x588]
            mov edx, dword ptr [eax + 8]
            mov edi, edx
            rep movsd
            mov edi, dword ptr [eax + 8]
            mov ecx, 0x10
            add edi, 0x40
            lea esi, [esp + 0x9c]
            mov dword ptr [eax + 8], edi
            mov dword ptr [ebx + 0x10], edx
            mov eax, dword ptr [rend+0x58]
            mov eax, dword ptr [eax + 0x588]
            mov edx, dword ptr [eax + 8]
            mov edi, edx
            rep movsd
            mov esi, dword ptr [eax + 8]
            add esi, 0x40
            mov dword ptr [eax + 8], esi
            mov dword ptr [ebx + 0x14], edx
            mov eax, dword ptr [rend+0x58]
            mov ecx, dword ptr [eax + 0x58c]
            test ecx, ecx
            je L0054727f
            mov ecx, dword ptr [esp + 0xe4]
            mov edx, dword ptr [esp + 0xe8]
            fld dword ptr [ecx + 0x10]
            mov ecx, dword ptr [esp + 0xec]
            fstp dword ptr [esp + 0x10]
            fld dword ptr [edx + 0x10]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [ecx + 0x10]
            fstp dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax + 0x584]
            lea edx, [esp + 0x10]
            push edx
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
            pop ebx
            add esp, 0xd0
            ret
    L0054727f:
            mov esi, dword ptr [eax + 0x584]
            test byte ptr [esi + 0x1c], 4
            je L005472ab
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax]
            mov dword ptr [ebx], ecx
            mov edx, dword ptr [rend+0x58]
            mov eax, dword ptr [edx + 0x584]
            mov ecx, dword ptr [eax]
            mov dword ptr [ecx], ebx
            pop edi
            pop esi
            pop ebx
            add esp, 0xd0
            ret
    L005472ab:
            fld dword ptr [esi + 0xc]
            fsubr dword ptr [esp + 0xc]
            fcom dword ptr [gMatchData_0058c928]
            fnstsw ax
            test ah, 1
            je L005472c5
            fstp st(0)
            xor eax, eax
            jmp L005472de
    L005472c5:
            fld dword ptr [esi + 0x18]
            fmul st(0), st(1)
            call _ftol
            xor ecx, ecx
            mov cx, word ptr [esi + 4]
            cmp eax, ecx
            fstp st(0)
            jl L005472de
            lea eax, [ecx - 1]
    L005472de:
            mov edx, dword ptr [esi]
            shl eax, 2
            mov ecx, dword ptr [eax + edx]
            mov dword ptr [ebx], ecx
            mov edx, dword ptr [rend+0x58]
            mov ecx, dword ptr [edx + 0x584]
            mov edx, dword ptr [ecx]
            mov dword ptr [edx + eax], ebx
    L005472f9:
            pop edi
            pop esi
            pop ebx
            add esp, 0xd0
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
    }
}
