/* Original assembly of BrTokenValueQueryAllSize. tokenval.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052e510
br_error C2_NAKED C2_HOOK_CDECL BrTokenValueQueryAllSize(br_size_t* psize, void* block, br_tv_template* template) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x1c]
            push esi
            push edi
            xor edi, edi
            mov eax, dword ptr [ebp + 0x18]
            mov dword ptr [esp + 0x14], 1
            cmp eax, edi
            mov dword ptr [esp + 0x10], edi
            jne L0052e559
            mov eax, dword ptr [ebp]
            mov esi, dword ptr [ebp + 4]
            cmp eax, edi
            jle L0052e559
    L0052e53a:
            mov eax, dword ptr [esi + 4]
            test eax, eax
            je L0052e54e
            push 0
            push eax
            call BrTokenCreate
            add esp, 8
            mov dword ptr [esi], eax
    L0052e54e:
            mov eax, dword ptr [ebp]
            add esi, 0x18
            inc edi
            cmp edi, eax
            jl L0052e53a
    L0052e559:
            mov eax, dword ptr [ebp]
            mov esi, dword ptr [ebp + 4]
            xor edi, edi
            test eax, eax
            jle L0052e593
            mov ebx, dword ptr [esp + 0x20]
    L0052e569:
            cmp dword ptr [esi], 0
            je L0052e588
            test byte ptr [esi + 0xc], 4
            je L0052e588
            mov ecx, dword ptr [esp + 0x14]
            push esi
            inc ecx
            push ebx
            mov dword ptr [esp + 0x1c], ecx
            call ValueExtraSize
            add dword ptr [esp + 0x10], eax
    L0052e588:
            mov eax, dword ptr [ebp]
            add esi, 0x18
            inc edi
            cmp edi, eax
            jl L0052e569
    L0052e593:
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x14]
            pop edi
            pop esi
            lea eax, [ecx + edx*8]
            mov ecx, dword ptr [esp + 0x14]
            pop ebp
            pop ebx
            mov dword ptr [ecx], eax
            xor eax, eax
            add esp, 8
            ret
    }
}
