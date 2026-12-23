/* Original assembly of OpHeapAddPoint. heap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00546e90
void C2_NAKED C2_HOOK_CDECL OpHeapAddPoint(brp_block* block, brp_vertex* v0) {
    __asm {
            mov ecx, dword ptr [rend+0x58]
            push ebx
            push ebp
            push esi
            mov eax, dword ptr [ecx + 0x588]
            push edi
            mov edx, dword ptr [eax + 4]
            mov ebp, dword ptr [eax]
            mov esi, dword ptr [eax + 8]
            add edx, ebp
            add esi, 0x58
            cmp esi, edx
            ja L00547020
            mov edx, dword ptr [ecx + 0x40]
            mov ebp, dword ptr [esp + 0x18]
            test edx, edx
            jne L00546ec5
            fld dword ptr [ebp + 0x10]
            jmp L00546ecb
    L00546ec5:
            fld dword ptr [gMatchData_0058c928]
    L00546ecb:
            mov ebx, dword ptr [eax + 8]
            lea ecx, [ebx + 0x18]
            mov dword ptr [eax + 8], ecx
            mov dword ptr [ebx + 4], 0xd1
            mov edx, dword ptr [rend+0x58]
            mov eax, dword ptr [edx + 0x79c]
            mov dword ptr [ebx + 8], eax
            mov ecx, dword ptr [rend+0x58]
            mov edx, dword ptr [rend+0xc]
            mov eax, dword ptr [ecx + 0x588]
            cmp ebp, edx
            jb L00546f50
            mov ecx, ebp
            sub ecx, edx
            mov edx, dword ptr [rend+0x38]
            sar ecx, 6
            cmp ecx, edx
            jge L00546f50
            lea edx, [ecx*4]
            mov ecx, dword ptr [rend+0x10]
            cmp dword ptr [ecx + edx], 0
            jne L00546f4b
            mov esi, dword ptr [eax + 8]
            mov dword ptr [ecx + edx], esi
            mov edi, dword ptr [rend+0x10]
            mov ecx, 0x10
            mov esi, ebp
            mov edi, dword ptr [edi + edx]
            rep movsd
            mov ecx, dword ptr [eax + 8]
            add ecx, 0x40
            mov dword ptr [eax + 8], ecx
            mov ecx, dword ptr [rend+0x10]
    L00546f4b:
            mov edx, dword ptr [ecx + edx]
            jmp L00546f62
    L00546f50:
            mov edx, dword ptr [eax + 8]
            mov ecx, 0x10
            mov esi, ebp
            mov edi, edx
            rep movsd
            add dword ptr [eax + 8], 0x40
    L00546f62:
            mov dword ptr [ebx + 0xc], edx
            mov eax, dword ptr [rend+0x58]
            mov ecx, dword ptr [eax + 0x58c]
            test ecx, ecx
            je L00546fad
            fstp st(0)
            fld dword ptr [ebp + 0x10]
            fstp dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax + 0x584]
            lea edx, [esp + 0x18]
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
            ret
    L00546fad:
            mov esi, dword ptr [eax + 0x584]
            test byte ptr [esi + 0x1c], 4
            je L00546fd6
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
            ret
    L00546fd6:
            fsub dword ptr [esi + 0xc]
            fcom dword ptr [gMatchData_0058c928]
            fnstsw ax
            test ah, 1
            je L00546fec
            fstp st(0)
            xor eax, eax
            jmp L00547005
    L00546fec:
            fld dword ptr [esi + 0x18]
            fmul st(0), st(1)
            call _ftol
            xor ecx, ecx
            mov cx, word ptr [esi + 4]
            cmp eax, ecx
            fstp st(0)
            jl L00547005
            lea eax, [ecx - 1]
    L00547005:
            mov edx, dword ptr [esi]
            shl eax, 2
            mov ecx, dword ptr [eax + edx]
            mov dword ptr [ebx], ecx
            mov edx, dword ptr [rend+0x58]
            mov ecx, dword ptr [edx + 0x584]
            mov edx, dword ptr [ecx]
            mov dword ptr [edx + eax], ebx
    L00547020:
            pop edi
            pop esi
            pop ebp
            pop ebx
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
    }
}
