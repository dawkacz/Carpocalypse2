/* Original assembly of DfTop. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052a0b0
C2_NAKED void* C2_HOOK_STDCALL DfTop(int type, int* countp) {
    __asm {
            mov eax, dword ptr [DatafileStackTop]
            test eax, eax
            jg L0052a0cb
            push offset gMatchFloat_00667578
            call BrFailure
            mov eax, dword ptr [DatafileStackTop]
            add esp, 4
    L0052a0cb:
            mov edx, dword ptr [esp + 4]
            lea ecx, [eax + eax*2]
            cmp edx, dword ptr [ecx*4 + _diag_scratch+0x7c]
            je L0052a0f6
            mov eax, dword ptr [ecx*4 + DatafileStack]
            push eax
            push edx
            push offset gMatchFloat_00667590
            call BrFailure
            mov eax, dword ptr [DatafileStackTop]
            add esp, 0xc
    L0052a0f6:
            mov ecx, dword ptr [esp + 8]
            test ecx, ecx
            je L0052a10f
            lea edx, [eax + eax*2]
            mov eax, dword ptr [edx*4 + last_begin_screen]
            mov dword ptr [ecx], eax
            mov eax, dword ptr [DatafileStackTop]
    L0052a10f:
            dec eax
            lea ecx, [eax + eax*2]
            mov eax, dword ptr [ecx*4 + DatafileStack+0x4]
            ret 8
            nop
            nop
            nop
    }
}
