/* Original assembly of FUN_0043aa20. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043aa20
void C2_NAKED C2_HOOK_FASTCALL FUN_0043aa20(void* pThis, void* pArg2) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, ecx
            xor ebx, ebx
            mov ebp, edx
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            jle L0043aa72
            push edi
            xor edi, edi
    L0043aa33:
            mov eax, dword ptr [esi + 0x18]
            add eax, edi
            mov ecx, dword ptr [eax + 0x2c]
            mov dword ptr [eax + 0x18], ecx
            mov edx, dword ptr [esi + 0x18]
            mov ecx, dword ptr [edx + edi + 0x30]
            lea eax, [edx + edi]
            mov dword ptr [eax + 0x1c], ecx
            mov edx, dword ptr [esi + 0x18]
            mov ecx, dword ptr [edx + edi + 0x34]
            lea eax, [edx + edi]
            mov edx, ebp
            mov dword ptr [eax + 0x20], ecx
            mov eax, dword ptr [esi + 0x18]
            lea ecx, [eax + edi + 0x18]
            call FUN_00434f60
            mov eax, dword ptr [esi + 0xc]
            inc ebx
            add edi, 0x38
            cmp ebx, eax
            jl L0043aa33
            pop edi
    L0043aa72:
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
    }
}
