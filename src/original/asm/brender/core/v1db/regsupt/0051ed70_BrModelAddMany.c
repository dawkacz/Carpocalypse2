/* Original assembly of BrModelAddMany. regsupt.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051ed70
br_uint_32 C2_NAKED C2_HOOK_CDECL BrModelAddMany(br_model** items, int n) {
    __asm {
            mov eax, dword ptr [esp + 8]
            push ebx
            xor ebx, ebx
            test eax, eax
            jle L0051edad
            push edi
            mov edi, dword ptr [esp + 0xc]
            push esi
            push ebp
            mov ebp, eax
    L0051ed84:
            mov esi, dword ptr [edi]
            add edi, 4
            push esi
            push offset v1db+0x464
            call BrRegistryAdd
            push 0x7fff
            push esi
            call BrModelUpdate
            add esp, 8
            test esi, esi
            je L0051eda7
            inc ebx
    L0051eda7:
            dec ebp
            jne L0051ed84
            pop ebp
            pop esi
            pop edi
    L0051edad:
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
