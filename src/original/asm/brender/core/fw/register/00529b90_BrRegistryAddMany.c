/* Original assembly of BrRegistryAddMany. register.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00529b90
int C2_NAKED C2_HOOK_STDCALL BrRegistryAddMany(br_registry* reg, void** items, int n) {
    __asm {
            mov eax, dword ptr [esp + 0xc]
            test eax, eax
            jle L00529bdc
            push edi
            push esi
            mov esi, dword ptr [esp + 0xc]
            push ebp
            push ebx
            mov ebx, dword ptr [esp + 0x18]
            mov ebp, eax
    L00529ba6:
            mov eax, dword ptr [fw+0x438]
            mov edi, dword ptr [ebx]
            push 0x12
            push 0xc
            push eax
            add ebx, 4
            call BrResAllocate
            add esp, 0xc
            mov dword ptr [eax + 8], edi
            push eax
            push esi
            call BrAddHead
            mov ecx, dword ptr [esi + 0xc]
            add esp, 8
            inc ecx
            dec ebp
            mov dword ptr [esi + 0xc], ecx
            jne L00529ba6
            mov eax, dword ptr [esp + 0x1c]
            pop ebx
            pop ebp
            pop esi
            pop edi
    L00529bdc:
            ret 0xc
    }
}
