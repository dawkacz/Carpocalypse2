/* Original assembly of FUN_004f5a70. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f5a70
intptr_t C2_NAKED C2_HOOK_CDECL FUN_004f5a70(br_actor* pActor, void* pContext) {
    __asm {
            mov eax, dword ptr [esp + 4]
            push ebx
            push ebp
            push esi
            mov eax, dword ptr [eax + 0x60]
            push edi
            test eax, eax
            je L004f5ad2
            mov esi, dword ptr [eax + 8]
            test esi, esi
            je L004f5ad2
            xor ebp, ebp
            cmp word ptr [esi + 0x38], bp
            jbe L004f5ad2
            mov ebx, dword ptr [esp + 0x18]
            xor edi, edi
    L004f5a94:
            mov eax, dword ptr [esi + 0x3c]
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [ebx + 8]
            push 0
            add eax, edi
            push 0
            push 0x447a0000
            push eax
            push 0
            push ecx
            lea eax, [ebx + 0x4c]
            push 0
            push eax
            mov ecx, ebx
            mov dword ptr [gINT_006a3334], 0
            call FUN_004ee290
            xor edx, edx
            inc ebp
            mov dx, word ptr [esi + 0x38]
            add edi, 0x7c
            cmp ebp, edx
            jl L004f5a94
    L004f5ad2:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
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
