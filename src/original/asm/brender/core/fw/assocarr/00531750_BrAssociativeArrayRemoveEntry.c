/* Original assembly of BrAssociativeArrayRemoveEntry. assocarr.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00531750
br_error C2_NAKED C2_HOOK_STDCALL BrAssociativeArrayRemoveEntry(br_associative_array* pArray, br_token t) {
    __asm {
            push ebx
            push ebp
            push esi
            mov edx, dword ptr [esp + 0x14]
            push edi
            mov edi, dword ptr [esp + 0x14]
            xor ebx, ebx
            xor esi, esi
            mov cx, word ptr [edi + 4]
            test cx, cx
            jbe L00531785
            mov eax, dword ptr [edi]
    L0053176b:
            mov ebp, esi
            and ebp, 0xffff
            cmp dword ptr [eax + ebp*8], edx
            je L00531780
            inc esi
            cmp si, cx
            jb L0053176b
            jmp L00531785
    L00531780:
            mov ebx, 1
    L00531785:
            test ebx, ebx
            jne L00531795
            mov eax, 0x1002
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
    L00531795:
            push edx
            call BrTokenType
            add esp, 4
            cmp eax, 0x1f
            jne L005317bd
            mov ecx, dword ptr [edi]
            mov eax, esi
            and eax, 0xffff
            mov eax, dword ptr [ecx + eax*8 + 4]
            test eax, eax
            je L005317bd
            push eax
            call BrResFree
            add esp, 4
    L005317bd:
            xor edx, edx
            mov eax, esi
            mov dx, word ptr [edi + 4]
            and eax, 0xffff
            dec edx
            cmp eax, edx
            jge L005317f7
    L005317cf:
            mov edx, dword ptr [edi]
            lea ecx, [edi + eax*8 + 8]
            push 8
            push ecx
            lea eax, [edx + eax*8]
            push eax
            call BrMemCpy
            add esp, 0xc
            inc esi
            xor ecx, ecx
            mov eax, esi
            mov cx, word ptr [edi + 4]
            and eax, 0xffff
            dec ecx
            cmp eax, ecx
            jl L005317cf
    L005317f7:
            dec word ptr [edi + 4]
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret 8
    }
}
