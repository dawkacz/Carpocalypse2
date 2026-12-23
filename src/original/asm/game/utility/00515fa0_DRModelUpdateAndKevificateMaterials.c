/* Original assembly of DRModelUpdateAndKevificateMaterials. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00515fa0
void C2_NAKED C2_HOOK_FASTCALL DRModelUpdateAndKevificateMaterials(br_model* pModel, br_uint_16 pFlags) {
    __asm {
            push ecx
            push esi
            mov esi, ecx
            mov word ptr [esp + 4], dx
            cmp word ptr [esi + 0x10], 0
            je L00516003
            cmp word ptr [esi + 0x12], 0
            je L00516003
            mov eax, dword ptr [esp + 4]
            push eax
            push esi
            call BrModelUpdate
            mov eax, dword ptr [esi + 0x4c]
            xor edx, edx
            add esp, 8
            cmp word ptr [eax + 8], dx
            jbe L00516003
            push edi
            push ebx
            xor edi, edi
    L00515fd4:
            mov ecx, dword ptr [eax + 0x18]
            xor eax, eax
            add ecx, edi
            inc edx
            add edi, 0x24
            mov ebx, dword ptr [ecx + 0xc]
            mov ecx, dword ptr [ecx + 8]
            mov ax, word ptr [ebx]
            mov ebx, dword ptr [esi + 0xc]
            lea eax, [eax + eax*4]
            mov eax, dword ptr [ebx + eax*8 + 8]
            mov dword ptr [ecx], eax
            mov eax, dword ptr [esi + 0x4c]
            xor ecx, ecx
            mov cx, word ptr [eax + 8]
            cmp edx, ecx
            jl L00515fd4
            pop ebx
            pop edi
    L00516003:
            pop esi
            pop ecx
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
