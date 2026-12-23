/* Original assembly of DfNameReadText. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052c7c0
C2_NAKED char* C2_HOOK_STDCALL DfNameReadText(br_datafile* df, char* name) {
    __asm {
            push ecx
            mov edx, dword ptr [esp + 8]
            lea eax, [esp + 8]
            push esi
            lea ecx, [esp + 4]
            push eax
            push ecx
            push edx
            call TextReadLine
            push offset gMatchString_00667dbc
            mov eax, dword ptr [esp + 8]
            push eax
            call BrStrCmp
            add esp, 8
            test eax, eax
            je L0052c7f9
            push offset gMatchString_00667dc4
            call BrFailure
            add esp, 4
    L0052c7f9:
            mov eax, dword ptr [esp + 0xc]
            test eax, eax
            je L0052c806
            cmp byte ptr [eax], 0x22
            je L0052c817
    L0052c806:
            push offset gMatchString_00667dcc
            call BrFailure
            mov eax, dword ptr [esp + 0x10]
            add esp, 4
    L0052c817:
            mov esi, dword ptr [esp + 0x10]
            inc eax
            push 0xff
            push eax
            push esi
            call BrStrNCpy
            add esp, 0xc
            mov byte ptr [esi + 0xff], 0
            mov eax, esi
            pop esi
            pop ecx
            ret 8
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
