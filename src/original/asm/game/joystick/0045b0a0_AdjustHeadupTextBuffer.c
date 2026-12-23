/* Original assembly of AdjustHeadupTextBuffer. joystick.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045b0a0
void C2_NAKED C2_HOOK_FASTCALL AdjustHeadupTextBuffer(tHeadup_text_buffer* pText_buffer) {
    __asm {
            push ebx
            push ebp
            mov ebp, dword ptr [ecx]
            push esi
            test ebp, ebp
            push edi
            je L0045b13f
            mov eax, dword ptr [ecx + 4]
            test eax, eax
            jne L0045b0df
            mov eax, dword ptr [ecx + 8]
            mov ebx, dword ptr [ecx + 0xc]
            mov edx, dword ptr [ecx + 0x10]
            mov esi, eax
            sub esi, ebx
            mov dword ptr [ecx + 4], ebp
            cmp esi, edx
            jge L0045b0df
            sub eax, edx
            mov edx, ebp
            test eax, eax
            jle L0045b131
    L0045b0d1:
            mov edx, dword ptr [edx + 0x38]
            dec eax
            jne L0045b0d1
            mov dword ptr [ecx + 4], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0045b0df:
            mov edi, dword ptr [ecx + 4]
            mov eax, ebp
            xor edx, edx
            cmp eax, edi
            je L0045b0f2
    L0045b0ea:
            mov eax, dword ptr [eax + 0x38]
            inc edx
            cmp eax, edi
            jne L0045b0ea
    L0045b0f2:
            mov esi, dword ptr [ecx + 0x10]
            mov ebx, dword ptr [ecx + 0xc]
            lea eax, [edx + esi]
            cmp ebx, eax
            jge L0045b105
            cmp ebx, edx
            jg L0045b13f
            cmp ebx, eax
    L0045b105:
            mov eax, dword ptr [ecx + 8]
            jne L0045b11b
            sub eax, edx
            cmp eax, esi
            jl L0045b13f
            mov edx, dword ptr [edi + 0x38]
            mov dword ptr [ecx + 4], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0045b11b:
            mov edx, eax
            sub edx, ebx
            cmp edx, esi
            jge L0045b139
            sub eax, esi
            mov edx, ebp
            test eax, eax
            jle L0045b131
    L0045b12b:
            mov edx, dword ptr [edx + 0x38]
            dec eax
            jne L0045b12b
    L0045b131:
            mov dword ptr [ecx + 4], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0045b139:
            mov eax, dword ptr [ecx + 0x18]
            mov dword ptr [ecx + 4], eax
    L0045b13f:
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
            nop
    }
}
