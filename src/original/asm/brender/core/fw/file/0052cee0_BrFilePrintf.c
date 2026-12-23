/* Original assembly of BrFilePrintf. file.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052cee0
int C2_NAKED C2_HOOK_CDECL BrFilePrintf(void* f, char* fmt, ...) {
    __asm {
            mov ecx, dword ptr [esp + 8]
            push esi
            lea eax, [esp + 0x10]
            push edi
            push eax
            push ecx
            call BrScratchString
            push eax
            call BrVSprintf
            mov edx, dword ptr [fw+0x428]
            mov esi, eax
            mov eax, dword ptr [esp + 0x18]
            add esp, 0xc
            lea edi, [edx + 0x24]
            mov ecx, dword ptr [eax]
            push ecx
            push esi
            push 1
            call BrScratchString
            push eax
            call dword ptr [edi]
            add esp, 0x10
            mov eax, esi
            pop edi
            pop esi
            ret
    }
}
