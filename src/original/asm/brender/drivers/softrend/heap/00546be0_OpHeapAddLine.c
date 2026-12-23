/* Original assembly of OpHeapAddLine. heap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00546be0
void C2_NAKED C2_HOOK_CDECL OpHeapAddLine(brp_block* block, brp_vertex* v0, brp_vertex* v1) {
    __asm {
            mov eax, dword ptr [rend+0x58]
            sub esp, 8
            mov ecx, dword ptr [eax + 0x588]
            push ebx
            push esi
            push edi
            mov edx, dword ptr [ecx + 4]
            mov esi, dword ptr [ecx]
            add edx, esi
            mov esi, dword ptr [ecx + 8]
            add esi, 0x98
            cmp esi, edx
            ja L00546e7a
            mov edx, dword ptr [eax + 0x40]
            test edx, edx
            jne L00546c6d
            mov edx, dword ptr [esp + 0x1c]
            fld dword ptr [edx + 0x10]
            mov edx, dword ptr [eax + 0x584]
            xor eax, eax
            mov ax, word ptr [edx + 0x20]
            dec eax
            je L00546c5e
            dec eax
            je L00546c43
            dec eax
            jne L00546c73
            mov edx, dword ptr [esp + 0x20]
            fld dword ptr [edx + 0x10]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L00546c73
            fstp st(0)
            fld dword ptr [edx + 0x10]
            jmp L00546c73
    L00546c43:
            mov eax, dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x10]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00546c73
            mov edx, dword ptr [esp + 0x20]
            fstp st(0)
            fld dword ptr [edx + 0x10]
            jmp L00546c73
    L00546c5e:
            mov eax, dword ptr [esp + 0x20]
            fadd dword ptr [eax + 0x10]
            fmul dword ptr [gMatchFloat_0058c92c]
            jmp L00546c73
    L00546c6d:
            fld dword ptr [gMatchData_0058c928]
    L00546c73:
            mov ebx, dword ptr [ecx + 8]
            lea edx, [ebx + 0x18]
            mov dword ptr [ecx + 8], edx
            mov dword ptr [ebx + 4], 0x10a
            mov eax, dword ptr [rend+0x58]
            mov ecx, dword ptr [eax + 0x79c]
            mov dword ptr [ebx + 8], ecx
            mov edx, dword ptr [rend+0x58]
            mov ecx, dword ptr [rend+0x4c]
            mov eax, dword ptr [edx + 0x588]
            mov edx, dword ptr [ecx + 0x18]
            test edx, edx
            jne L00546d06
            mov edx, dword ptr [rend+0xc]
            mov esi, dword ptr [esp + 0x1c]
            cmp esi, edx
            jb L00546d0a
            mov ecx, esi
            sub ecx, edx
            mov edx, dword ptr [rend+0x38]
            sar ecx, 6
            cmp ecx, edx
            jge L00546d0a
            lea edx, [ecx*4]
            mov ecx, dword ptr [rend+0x10]
            cmp dword ptr [ecx + edx], 0
            jne L00546d01
            mov edi, dword ptr [eax + 8]
            mov dword ptr [ecx + edx], edi
            mov edi, dword ptr [rend+0x10]
            mov ecx, 0x10
            mov edi, dword ptr [edi + edx]
            rep movsd
            mov ecx, dword ptr [eax + 8]
            add ecx, 0x40
            mov dword ptr [eax + 8], ecx
            mov ecx, dword ptr [rend+0x10]
    L00546d01:
            mov edx, dword ptr [ecx + edx]
            jmp L00546d1a
    L00546d06:
            mov esi, dword ptr [esp + 0x1c]
    L00546d0a:
            mov edx, dword ptr [eax + 8]
            mov ecx, 0x10
            mov edi, edx
            rep movsd
            add dword ptr [eax + 8], 0x40
    L00546d1a:
            mov dword ptr [ebx + 0xc], edx
            mov edx, dword ptr [rend+0x58]
            mov ecx, dword ptr [rend+0x4c]
            mov eax, dword ptr [edx + 0x588]
            mov edx, dword ptr [ecx + 0x14]
            not edx
            test dl, 2
            je L00546d95
            mov edx, dword ptr [rend+0xc]
            mov esi, dword ptr [esp + 0x20]
            cmp esi, edx
            jb L00546d99
            mov ecx, esi
            sub ecx, edx
            mov edx, dword ptr [rend+0x38]
            sar ecx, 6
            cmp ecx, edx
            jge L00546d99
            lea edx, [ecx*4]
            mov ecx, dword ptr [rend+0x10]
            cmp dword ptr [ecx + edx], 0
            jne L00546d90
            mov edi, dword ptr [eax + 8]
            mov dword ptr [ecx + edx], edi
            mov edi, dword ptr [rend+0x10]
            mov ecx, 0x10
            mov edi, dword ptr [edi + edx]
            rep movsd
            mov ecx, dword ptr [eax + 8]
            add ecx, 0x40
            mov dword ptr [eax + 8], ecx
            mov ecx, dword ptr [rend+0x10]
    L00546d90:
            mov edx, dword ptr [ecx + edx]
            jmp L00546da9
    L00546d95:
            mov esi, dword ptr [esp + 0x20]
    L00546d99:
            mov edx, dword ptr [eax + 8]
            mov ecx, 0x10
            mov edi, edx
            rep movsd
            add dword ptr [eax + 8], 0x40
    L00546da9:
            mov dword ptr [ebx + 0x10], edx
            mov eax, dword ptr [rend+0x58]
            mov ecx, dword ptr [eax + 0x58c]
            test ecx, ecx
            je L00546e05
            mov ecx, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x20]
            fstp st(0)
            fld dword ptr [ecx + 0x10]
            fstp dword ptr [esp + 0xc]
            fld dword ptr [edx + 0x10]
            fstp dword ptr [esp + 0x10]
            mov edx, dword ptr [eax + 0x584]
            lea ecx, [esp + 0xc]
            push ecx
            mov ecx, dword ptr [eax + 0x598]
            push edx
            mov edx, dword ptr [eax + 0x594]
            push ecx
            mov ecx, dword ptr [eax + 0x590]
            push edx
            push ecx
            push ebx
            call dword ptr [eax + 0x58c]
            add esp, 0x18
            pop edi
            pop esi
            pop ebx
            add esp, 8
            ret
    L00546e05:
            mov esi, dword ptr [eax + 0x584]
            test byte ptr [esi + 0x1c], 4
            je L00546e30
            mov edx, dword ptr [esi]
            fstp st(0)
            mov eax, dword ptr [edx]
            mov dword ptr [ebx], eax
            mov ecx, dword ptr [rend+0x58]
            mov edx, dword ptr [ecx + 0x584]
            mov eax, dword ptr [edx]
            mov dword ptr [eax], ebx
            pop edi
            pop esi
            pop ebx
            add esp, 8
            ret
    L00546e30:
            fsub dword ptr [esi + 0xc]
            fcom dword ptr [gMatchData_0058c928]
            fnstsw ax
            test ah, 1
            je L00546e46
            fstp st(0)
            xor eax, eax
            jmp L00546e5f
    L00546e46:
            fld dword ptr [esi + 0x18]
            fmul st(0), st(1)
            call _ftol
            xor ecx, ecx
            mov cx, word ptr [esi + 4]
            cmp eax, ecx
            fstp st(0)
            jl L00546e5f
            lea eax, [ecx - 1]
    L00546e5f:
            mov ecx, dword ptr [esi]
            shl eax, 2
            mov edx, dword ptr [eax + ecx]
            mov dword ptr [ebx], edx
            mov ecx, dword ptr [rend+0x58]
            mov edx, dword ptr [ecx + 0x584]
            mov ecx, dword ptr [edx]
            mov dword ptr [ecx + eax], ebx
    L00546e7a:
            pop edi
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
            nop
            nop
            nop
            nop
            nop
    }
}
