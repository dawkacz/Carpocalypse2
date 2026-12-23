/* Original assembly of ResetShrapnel. replay_callbacks.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f87b0
void C2_NAKED C2_HOOK_FASTCALL ResetShrapnel(void) {
    __asm {
            mov eax, dword ptr [gShrapnel_flags]
            test eax, eax
            je L004f87ff
            push edi
            push esi
            xor edi, edi
            mov esi, offset gShrapnel
    L004f87c2:
            mov eax, 1
            mov ecx, edi
            shl eax, cl
            mov ecx, dword ptr [gShrapnel_flags]
            test eax, ecx
            je L004f87e7
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            je L004f87e7
            push eax
            call BrActorRemove
            add esp, 4
    L004f87e7:
            add esi, 0x2c
            inc edi
            cmp esi, offset gSmoke_column
            jl L004f87c2
            pop esi
            mov dword ptr [gShrapnel_flags], 0
            pop edi
    L004f87ff:
            ret
    }
}
