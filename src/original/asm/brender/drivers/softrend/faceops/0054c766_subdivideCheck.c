/* Original assembly of subdivideCheck. faceops.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054c766
br_boolean C2_NAKED C2_HOOK_CDECL subdivideCheck(brp_vertex* v0, brp_vertex* v1, brp_vertex* v2) {
    __asm {
            push ebp
            mov ebp, esp
            push ebx
            push edi
            push esi
            mov eax, dword ptr [ebp + 8]
            mov ebx, dword ptr [ebp + 0xc]
            mov ecx, dword ptr [ebp + 0x10]
            mov eax, dword ptr [eax + 0xc]
            mov ebx, dword ptr [ebx + 0xc]
            mov ecx, dword ptr [ecx + 0xc]
            and eax, 0x7fffffff
            and ebx, 0x7fffffff
            and ecx, 0x7fffffff
            xor edx, edx
            cmp ebx, eax
            rcl edx, 1
            cmp ecx, eax
            rcl edx, 1
            cmp ecx, ebx
            rcl edx, 1
            fld dword ptr [rend+0x60]
            mov eax, dword ptr [edx*4 + gMatchData_006707d8]
            mov ebx, dword ptr [edx*4 + gMatchData_006707cc]
            mov eax, dword ptr ss:[eax + ebp + 8]
            mov ebx, dword ptr ss:[ebx + ebp + 8]
            fmul dword ptr [eax + 0xc]
            fstp dword ptr [gMatchData_006707f8]
            mov eax, dword ptr [gMatchData_006707f8]
            mov ebx, dword ptr [ebx + 0xc]
            and eax, 0x7fffffff
            and ebx, 0x7fffffff
            cmp eax, ebx
            jge L0054c7e5
            mov eax, 0
            pop esi
            pop edi
            pop ebx
            pop ebp
            ret
    L0054c7e5:
            mov eax, 1
            pop esi
            pop edi
            pop ebx
            pop ebp
            ret
    }
}
