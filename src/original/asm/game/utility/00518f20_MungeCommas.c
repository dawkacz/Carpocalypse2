/* Original assembly of MungeCommas. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00518f20
C2_NAKED char* C2_HOOK_FASTCALL MungeCommas(int pValue) {
    __asm {
            sub esp, 0x20
            lea eax, [esp]
            push esi
            push edi
            push ecx
            push 0x655aa0
            push eax
            call sprintf
            lea edi, [esp + 0x14]
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 0xc
            repne scasb
            not ecx
            dec ecx
            xor esi, esi
            xor edi, edi
            test ecx, ecx
            jle L00518f86
            push ebp
            push ebx
            mov ebx, ecx
    L00518f52:
            mov eax, ebx
            mov ebp, 3
            cdq
            idiv ebp
            test edx, edx
            jne L00518f73
            test esi, esi
            je L00518f73
            mov edx, dword ptr [gMisc_strings+0x498]
            inc edi
            mov al, byte ptr [edx]
            mov byte ptr [edi + gMatchData_006b5f1f], al
    L00518f73:
            mov dl, byte ptr [esp + esi + 0x10]
            inc esi
            mov byte ptr [edi + 0x6b5f20], dl
            dec ebx
            inc edi
            cmp esi, ecx
            jl L00518f52
            pop ebx
            pop ebp
    L00518f86:
            mov byte ptr [edi + 0x6b5f20], 0
            pop edi
            mov eax, 0x6b5f20
            pop esi
            add esp, 0x20
            ret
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
