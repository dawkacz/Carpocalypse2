/* Original assembly of RunFlicAt. flicplay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00462bb0
void C2_NAKED C2_HOOK_FASTCALL RunFlicAt(int pIndex, int pX, int pY) {
    __asm {
            push ebx
            push esi
            push edi
            mov ebx, edx
            mov esi, ecx
            call LoadFlic
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [gBack_screen]
            lea eax, [esi + esi*8]
            push 0
            shl eax, 2
            push 0
            push offset SwapScreen
            lea edi, [eax + gMain_flic_list+0x1c]
            push ecx
            push ebx
            push edx
            mov ecx, dword ptr [edi]
            mov edx, dword ptr [eax + gMain_flic_list+0x20]
            push ecx
            mov ecx, esi
            call PlayFlic
            test esi, esi
            jl L00462bfe
            cmp dword ptr [edi], 0
            je L00462bfe
            mov ecx, edi
            call MAMSUnlock
    L00462bfe:
            pop edi
            pop esi
            pop ebx
            ret 4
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
