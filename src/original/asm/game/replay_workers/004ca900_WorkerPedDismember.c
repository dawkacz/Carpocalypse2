/* Original assembly of WorkerPedDismember. replay_workers.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ca900
void C2_NAKED C2_HOOK_FASTCALL WorkerPedDismember(uintptr_t field_0x0, int field_0x4, int field_0x7) {
    __asm {
            push ebx
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            push 0
            lea ebx, [edi*4]
            push 1
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [ebx + gPow2_array]
            mov edx, dword ptr [eax + 0xc]
            or edx, ecx
            mov dword ptr [eax + 0xc], edx
            mov edx, dword ptr [esi]
            mov al, byte ptr [esp + 0x18]
            mov byte ptr [edx + 6], al
            mov ecx, dword ptr [esi]
            mov edx, edi
            call MakeCharacterPhysicsForBone
            mov esi, dword ptr [esi]
            mov edx, dword ptr [esi]
            movsx ecx, byte ptr [esi + 4]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x30]
            mov eax, dword ptr [edx + ecx*8 + 4]
            mov eax, dword ptr [eax + ebx]
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            jne L004ca971
            test edi, edi
            je L004ca961
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [ebx + gPow2_array]
            test ecx, edx
            je L004ca971
    L004ca961:
            mov edx, dword ptr [gNon_track_actor]
            push eax
            push edx
            call BrActorAdd
            add esp, 8
    L004ca971:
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
    }
}
