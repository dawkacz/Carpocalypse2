/* Original assembly of WorkerPedStatusUndo. replay_workers.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ca6e0
void C2_NAKED C2_HOOK_FASTCALL WorkerPedStatusUndo(uintptr_t field_0x0, tU8 field_0x4, tU8 field_0x5, tU8 field_0x6, tU8 field_0x7, tU8 field_0x8, tU8 field_0xa, br_vector3* p0xc, br_vector3* p0x18, br_vector3* p0x24) {
    __asm {
            push ebx
            push esi
            cmp dl, 0xff
            mov esi, ecx
            je L004ca70a
            test dl, dl
            je L004ca6ff
            movsx edx, byte ptr [esp + 0x18]
            mov ecx, dword ptr [esi]
            or byte ptr [esi + 8], 1
            call MakeCharacterRenderable2
            jmp L004ca70a
    L004ca6ff:
            mov ecx, dword ptr [esi]
            and byte ptr [esi + 8], 0xfe
            call CharacterNoLongerRenderable
    L004ca70a:
            mov bl, byte ptr [esp + 0x10]
            cmp bl, 0xff
            je L004ca7bd
            mov cl, byte ptr [esp + 0x14]
            mov al, bl
            and al, 4
            jne L004ca76c
            test cl, 4
            je L004ca771
            mov ecx, dword ptr [esi]
            movsx eax, bl
            mov dword ptr [ecx + 0x14], eax
            mov edx, dword ptr [esi]
            mov al, byte ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x24]
            mov byte ptr [edx + 5], al
            mov edx, dword ptr [esp + 0x20]
            push ecx
            mov ecx, dword ptr [esi]
            call SetCharacterDirection
            mov eax, dword ptr [esi]
            mov edx, dword ptr [esp + 0x28]
            add eax, 0x8c
            push edx
            push eax
            call BrMatrix34Copy
            mov ecx, dword ptr [esi]
            add esp, 8
            xor edx, edx
            push 0
            call SetCharacterBonePositions
            pop esi
            pop ebx
            ret 0x20
    L004ca76c:
            test cl, 4
            jne L004ca7ac
    L004ca771:
            test al, al
            je L004ca7ac
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [esp + 0x28]
            add edx, 0x8c
            push ecx
            push edx
            call BrMatrix34Copy
            mov ecx, dword ptr [esi]
            add esp, 8
            xor edx, edx
            push 0
            call SetCharacterBonePositions
            mov ecx, dword ptr [esi]
            movsx eax, bl
            mov dword ptr [ecx + 0x14], eax
            mov edx, dword ptr [esi]
            mov al, byte ptr [esp + 0x1c]
            mov byte ptr [edx + 5], al
            pop esi
            pop ebx
            ret 0x20
    L004ca7ac:
            mov edx, dword ptr [esi]
            movsx ecx, bl
            mov dword ptr [edx + 0x14], ecx
            mov eax, dword ptr [esi]
            mov cl, byte ptr [esp + 0x1c]
            mov byte ptr [eax + 5], cl
    L004ca7bd:
            pop esi
            pop ebx
            ret 0x20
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
            nop
            nop
    }
}
