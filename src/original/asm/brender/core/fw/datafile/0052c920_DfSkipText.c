/* Original assembly of DfSkipText. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052c920
int C2_NAKED C2_HOOK_STDCALL DfSkipText(br_datafile* df, br_uint_32 length) {
    __asm {
            push ecx
            push esi
            mov esi, dword ptr [esp + 0xc]
            push edi
            mov eax, dword ptr [esi]
            push eax
            call BrFileEof
            add esp, 4
            test eax, eax
            jne L0052c960
            mov edi, dword ptr [esp + 0x14]
    L0052c93a:
            mov ecx, edi
            dec edi
            test ecx, ecx
            je L0052c960
            lea edx, [esp + 0x10]
            lea eax, [esp + 8]
            push edx
            push eax
            push esi
            call TextReadLine
            mov ecx, dword ptr [esi]
            push ecx
            call BrFileEof
            add esp, 4
            test eax, eax
            je L0052c93a
    L0052c960:
            pop edi
            xor eax, eax
            pop esi
            pop ecx
            ret 8
    }
}
