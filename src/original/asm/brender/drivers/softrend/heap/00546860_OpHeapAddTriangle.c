/* Original assembly of OpHeapAddTriangle. heap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00546860
void C2_NAKED C2_HOOK_CDECL OpHeapAddTriangle(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2) {
    __asm {
            mov eax, dword ptr [rend+0x58]
            sub esp, 0xc
            mov ecx, dword ptr [eax + 0x588]
            push ebx
            push ebp
            push esi
            mov edx, dword ptr [ecx + 4]
            mov ebp, dword ptr [ecx]
            mov esi, dword ptr [ecx + 8]
            add edx, ebp
            add esi, 0xd8
            push edi
            cmp esi, edx
            ja L00546bd1
            mov edx, dword ptr [eax + 0x40]
            test edx, edx
            jne L00546925
            mov edx, dword ptr [esp + 0x24]
            fld dword ptr [edx + 0x10]
            mov edx, dword ptr [eax + 0x584]
            xor eax, eax
            mov ax, word ptr [edx + 0x20]
            dec eax
            je L0054690d
            dec eax
            je L005468dd
            dec eax
            jne L0054692b
            mov edx, dword ptr [esp + 0x28]
            fld dword ptr [edx + 0x10]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L005468c6
            fstp st(0)
            fld dword ptr [edx + 0x10]
    L005468c6:
            mov edx, dword ptr [esp + 0x2c]
            fld dword ptr [edx + 0x10]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L0054692b
            fstp st(0)
            fld dword ptr [edx + 0x10]
            jmp L0054692b
    L005468dd:
            mov edx, dword ptr [esp + 0x28]
            fld dword ptr [edx + 0x10]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L005468f2
            fstp st(0)
            fld dword ptr [edx + 0x10]
    L005468f2:
            mov eax, dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x10]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L0054692b
            mov edx, dword ptr [esp + 0x2c]
            fstp st(0)
            fld dword ptr [edx + 0x10]
            jmp L0054692b
    L0054690d:
            mov eax, dword ptr [esp + 0x28]
            mov edx, dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x10]
            fadd dword ptr [edx + 0x10]
            faddp st(1), st(0)
            fmul dword ptr [gMatchFloat_0058c924]
            jmp L0054692b
    L00546925:
            fld dword ptr [gMatchData_0058c928]
    L0054692b:
            mov ebx, dword ptr [ecx + 8]
            lea eax, [ebx + 0x18]
            mov dword ptr [ecx + 8], eax
            mov dword ptr [ebx + 4], 0x10b
            mov ecx, dword ptr [rend+0x58]
            mov edx, dword ptr [ecx + 0x79c]
            mov dword ptr [ebx + 8], edx
            mov ecx, dword ptr [rend+0x4c]
            mov eax, dword ptr [rend+0x58]
            mov edx, dword ptr [ecx + 0x18]
            mov eax, dword ptr [eax + 0x588]
            test edx, edx
            jne L005469c2
            mov edx, dword ptr [rend+0xc]
            mov esi, dword ptr [esp + 0x24]
            cmp esi, edx
            jb L005469c6
            mov ecx, esi
            sub ecx, edx
            mov edx, dword ptr [rend+0x38]
            sar ecx, 6
            cmp ecx, edx
            jge L005469c6
            lea edx, [ecx*4]
            mov ecx, dword ptr [rend+0x10]
            mov ebp, 0x40
            cmp dword ptr [ecx + edx], 0
            jne L005469bd
            mov edi, dword ptr [eax + 8]
            mov dword ptr [ecx + edx], edi
            mov edi, dword ptr [rend+0x10]
            mov ecx, 0x10
            mov edi, dword ptr [edi + edx]
            rep movsd
            mov ecx, dword ptr [eax + 8]
            add ecx, ebp
            mov dword ptr [eax + 8], ecx
            mov ecx, dword ptr [rend+0x10]
    L005469bd:
            mov edx, dword ptr [ecx + edx]
            jmp L005469da
    L005469c2:
            mov esi, dword ptr [esp + 0x24]
    L005469c6:
            mov edx, dword ptr [eax + 8]
            mov ecx, 0x10
            mov edi, edx
            mov ebp, 0x40
            rep movsd
            add dword ptr [eax + 8], ebp
    L005469da:
            mov dword ptr [ebx + 0xc], edx
            mov edx, dword ptr [rend+0x58]
            mov ecx, dword ptr [rend+0x4c]
            mov eax, dword ptr [edx + 0x588]
            mov edx, dword ptr [ecx + 0x14]
            not edx
            test dl, 2
            je L00546a54
            mov edx, dword ptr [rend+0xc]
            mov esi, dword ptr [esp + 0x28]
            cmp esi, edx
            jb L00546a58
            mov ecx, esi
            sub ecx, edx
            mov edx, dword ptr [rend+0x38]
            sar ecx, 6
            cmp ecx, edx
            jge L00546a58
            lea edx, [ecx*4]
            mov ecx, dword ptr [rend+0x10]
            cmp dword ptr [ecx + edx], 0
            jne L00546a4f
            mov edi, dword ptr [eax + 8]
            mov dword ptr [ecx + edx], edi
            mov edi, dword ptr [rend+0x10]
            mov ecx, 0x10
            mov edi, dword ptr [edi + edx]
            rep movsd
            mov ecx, dword ptr [eax + 8]
            add ecx, ebp
            mov dword ptr [eax + 8], ecx
            mov ecx, dword ptr [rend+0x10]
    L00546a4f:
            mov edx, dword ptr [ecx + edx]
            jmp L00546a67
    L00546a54:
            mov esi, dword ptr [esp + 0x28]
    L00546a58:
            mov edx, dword ptr [eax + 8]
            mov ecx, 0x10
            mov edi, edx
            rep movsd
            add dword ptr [eax + 8], ebp
    L00546a67:
            mov dword ptr [ebx + 0x10], edx
            mov ecx, dword ptr [rend+0x4c]
            mov eax, dword ptr [rend+0x58]
            mov edx, dword ptr [ecx + 0x14]
            mov eax, dword ptr [eax + 0x588]
            not edx
            test dl, 2
            je L00546ae0
            mov edx, dword ptr [rend+0xc]
            mov esi, dword ptr [esp + 0x2c]
            cmp esi, edx
            jb L00546ae4
            mov ecx, esi
            sub ecx, edx
            mov edx, dword ptr [rend+0x38]
            sar ecx, 6
            cmp ecx, edx
            jge L00546ae4
            lea edx, [ecx*4]
            mov ecx, dword ptr [rend+0x10]
            cmp dword ptr [ecx + edx], 0
            jne L00546adb
            mov edi, dword ptr [eax + 8]
            mov dword ptr [ecx + edx], edi
            mov edi, dword ptr [rend+0x10]
            mov ecx, 0x10
            mov edi, dword ptr [edi + edx]
            rep movsd
            mov ecx, dword ptr [eax + 8]
            add ecx, ebp
            mov dword ptr [eax + 8], ecx
            mov ecx, dword ptr [rend+0x10]
    L00546adb:
            mov edx, dword ptr [ecx + edx]
            jmp L00546af3
    L00546ae0:
            mov esi, dword ptr [esp + 0x2c]
    L00546ae4:
            mov edx, dword ptr [eax + 8]
            mov ecx, 0x10
            mov edi, edx
            rep movsd
            add dword ptr [eax + 8], ebp
    L00546af3:
            mov dword ptr [ebx + 0x14], edx
            mov eax, dword ptr [rend+0x58]
            mov ecx, dword ptr [eax + 0x58c]
            test ecx, ecx
            je L00546b5b
            mov ecx, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x28]
            fstp st(0)
            fld dword ptr [ecx + 0x10]
            mov ecx, dword ptr [esp + 0x2c]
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
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    L00546b5b:
            mov esi, dword ptr [eax + 0x584]
            test byte ptr [esi + 0x1c], 4
            je L00546b87
            mov eax, dword ptr [esi]
            fstp st(0)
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
            add esp, 0xc
            ret
    L00546b87:
            fsub dword ptr [esi + 0xc]
            fcom dword ptr [gMatchData_0058c928]
            fnstsw ax
            test ah, 1
            je L00546b9d
            fstp st(0)
            xor eax, eax
            jmp L00546bb6
    L00546b9d:
            fld dword ptr [esi + 0x18]
            fmul st(0), st(1)
            call _ftol
            xor ecx, ecx
            mov cx, word ptr [esi + 4]
            cmp eax, ecx
            fstp st(0)
            jl L00546bb6
            lea eax, [ecx - 1]
    L00546bb6:
            mov edx, dword ptr [esi]
            shl eax, 2
            mov ecx, dword ptr [eax + edx]
            mov dword ptr [ebx], ecx
            mov edx, dword ptr [rend+0x58]
            mov ecx, dword ptr [edx + 0x584]
            mov edx, dword ptr [ecx]
            mov dword ptr [edx + eax], ebx
    L00546bd1:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
