/* Original assembly of BrModelRemoveMany. regsupt.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051edc0
br_uint_32 C2_NAKED C2_HOOK_CDECL BrModelRemoveMany(br_model** items, int n) {
    __asm {
            mov eax, dword ptr [esp + 8]
            push ebx
            xor ebx, ebx
            test eax, eax
            jle L0051edf5
            push edi
            mov edi, dword ptr [esp + 0xc]
            push esi
            push ebp
            mov ebp, eax
    L0051edd4:
            mov esi, dword ptr [edi]
            add edi, 4
            push esi
            call BrModelClear
            push esi
            push offset v1db+0x464
            call BrRegistryRemove
            test eax, eax
            je L0051edef
            inc ebx
    L0051edef:
            dec ebp
            jne L0051edd4
            pop ebp
            pop esi
            pop edi
    L0051edf5:
            mov eax, ebx
            pop ebx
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
