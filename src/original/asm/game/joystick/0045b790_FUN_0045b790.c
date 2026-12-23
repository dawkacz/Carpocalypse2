/* Original assembly of FUN_0045b790. joystick.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045b790
void C2_NAKED C2_HOOK_FASTCALL FUN_0045b790(void* pThis) {
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            mov ebx, ecx
            mov edi, offset gJoystick_headup_texts
            xor ebp, ebp
    L0045b79d:
            push 0x3c
            call malloc
            mov esi, eax
            add esp, 4
            cmp esi, ebp
            je L0045b7c8
            mov dword ptr [esi + 0x38], ebp
            mov eax, dword ptr [edi]
            push 0x28
            push eax
            push esi
            call strncpy
            add esp, 0xc
            mov edx, esi
            mov ecx, ebx
            push ebp
            call FUN_0045a920
    L0045b7c8:
            add edi, 8
            cmp edi, offset gAccent_poly_prims
            jl L0045b79d
            pop edi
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
    }
}
