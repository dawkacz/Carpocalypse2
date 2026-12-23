/* Original assembly of NetGameTypeUp. frontend_network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00467ce0
int C2_NAKED C2_HOOK_FASTCALL NetGameTypeUp(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            push esi
            push edi
            mov ebx, ecx
            call PDGetTotalTime
            sub eax, dword ptr [gFrontend_last_scroll]
            cmp eax, 0x190
            jbe L00467d1a
            call PDGetTotalTime
            mov dword ptr [gFrontend_last_scroll], eax
            mov eax, dword ptr [ebx + 0x87a0]
            cmp eax, dword ptr [ebx + 0x87a4]
            jle L00467d1a
            dec eax
            mov dword ptr [ebx + 0x87a0], eax
    L00467d1a:
            mov ebp, dword ptr [ebx + 0x87a4]
            mov ecx, dword ptr [ebx + 0x879c]
            mov eax, dword ptr [ebx + 0x87a0]
            add ecx, ebp
            sub eax, ebp
            cmp ebp, ecx
            mov dword ptr [esp + 0x10], eax
            jge L00467dad
            mov ecx, ebp
            shl ecx, 3
            sub ecx, ebp
            lea edx, [ecx + ecx*2]
            lea ecx, [ebp + edx*2]
            lea edx, [ebx + ecx*8 + 0x189]
            mov dword ptr [esp + 0x14], edx
            jmp L00467d57
    L00467d53:
            mov eax, dword ptr [esp + 0x10]
    L00467d57:
            cmp eax, 2
            jl L00467d5d
            inc eax
    L00467d5d:
            lea ecx, [eax + 0x3b]
            call GetMiscString
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            mov eax, dword ptr [esp + 0x14]
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov edi, eax
            add eax, 0x158
            shr ecx, 2
            rep movsd
            mov ecx, edx
            mov dword ptr [esp + 0x14], eax
            and ecx, 3
            rep movsb
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [ebx + 0x879c]
            mov edx, dword ptr [ebx + 0x87a4]
            inc ecx
            inc ebp
            add eax, edx
            cmp ebp, eax
            mov dword ptr [esp + 0x10], ecx
            jl L00467d53
    L00467dad:
            mov ecx, ebx
            call FuckWithWidths
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
            nop
            nop
    }
}
