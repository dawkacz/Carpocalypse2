/* Original assembly of FlagsAreGo. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ba4f0
int C2_NAKED C2_HOOK_FASTCALL FlagsAreGo(tPhysics_object* pCollision_1, tPhysics_object* pCollision_2) {
    __asm {
            mov eax, dword ptr [edx + 0x1a4]
            push ebx
            push esi
            mov esi, dword ptr [ecx + 0x1a0]
            test eax, esi
            jne L004ba534
            mov eax, dword ptr [ecx + 0x1a4]
            mov esi, dword ptr [edx + 0x1a0]
            test eax, esi
            jne L004ba534
            mov bl, byte ptr [ecx + 0x19c]
            mov al, 4
            test bl, al
            jne L004ba534
            test byte ptr [edx + 0x19c], al
            jne L004ba534
            xor eax, eax
            xor ecx, ecx
            test eax, eax
            sete cl
            mov eax, ecx
            pop esi
            pop ebx
            ret
    L004ba534:
            mov eax, 1
            xor ecx, ecx
            test eax, eax
            sete cl
            pop esi
            mov eax, ecx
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
            nop
    }
}
