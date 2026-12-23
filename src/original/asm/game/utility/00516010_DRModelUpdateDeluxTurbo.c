/* Original assembly of DRModelUpdateDeluxTurbo. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00516010
int C2_NAKED C2_HOOK_FASTCALL DRModelUpdateDeluxTurbo(br_actor* pActor, br_model* pModel, br_uint_16 pFlags) {
    __asm {
            push ebx
            push esi
            mov esi, edx
            xor ebx, ebx
            push edi
            cmp word ptr [esi + 0x12], bx
            je L00516076
            cmp word ptr [esi + 0x10], bx
            je L00516076
            mov eax, dword ptr [esp + 0x10]
            push eax
            push esi
            call BrModelUpdate
            mov eax, dword ptr [esi + 0x4c]
            add esp, 8
            xor edx, edx
            cmp word ptr [eax + 8], bx
            jbe L0051606b
            xor edi, edi
    L0051603e:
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
            jl L0051603e
    L0051606b:
            mov eax, 1
            pop edi
            pop esi
            pop ebx
            ret 4
    L00516076:
            pop edi
            mov byte ptr [ecx + 0x12], bl
            mov dword ptr [ecx + 0x18], ebx
            pop esi
            xor eax, eax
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
