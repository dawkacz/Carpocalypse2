/* Original assembly of NetGameTypeDn. frontend_network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00467dc0
int C2_NAKED C2_HOOK_FASTCALL NetGameTypeDn(tFrontend_spec* pFrontend) {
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
            jbe L00467e0c
            call PDGetTotalTime
            mov dword ptr [gFrontend_last_scroll], eax
            mov eax, dword ptr [ebx + 0x87a0]
            mov ecx, dword ptr [ebx + 0x8798]
            mov ebp, dword ptr [ebx + 0x87a4]
            mov edx, dword ptr [ebx + 0x879c]
            add ecx, ebp
            add edx, eax
            cmp edx, ecx
            jge L00467e0c
            inc eax
            mov dword ptr [ebx + 0x87a0], eax
    L00467e0c:
            mov ebp, dword ptr [ebx + 0x87a4]
            mov ecx, dword ptr [ebx + 0x879c]
            mov eax, dword ptr [ebx + 0x87a0]
            add ecx, ebp
            sub eax, ebp
            cmp ebp, ecx
            mov dword ptr [esp + 0x10], eax
            jge L00467e9f
            mov ecx, ebp
            shl ecx, 3
            sub ecx, ebp
            lea edx, [ecx + ecx*2]
            lea ecx, [ebp + edx*2]
            lea edx, [ebx + ecx*8 + 0x189]
            mov dword ptr [esp + 0x14], edx
            jmp L00467e49
    L00467e45:
            mov eax, dword ptr [esp + 0x10]
    L00467e49:
            cmp eax, 2
            jl L00467e4f
            inc eax
    L00467e4f:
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
            mov eax, dword ptr [ebx + 0x87a4]
            mov edx, dword ptr [ebx + 0x879c]
            inc ecx
            inc ebp
            add eax, edx
            cmp ebp, eax
            mov dword ptr [esp + 0x10], ecx
            jl L00467e45
    L00467e9f:
            mov ecx, ebx
            call FuckWithWidths
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    }
}
