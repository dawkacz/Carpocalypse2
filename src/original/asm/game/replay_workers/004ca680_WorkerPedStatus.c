/* Original assembly of WorkerPedStatus. replay_workers.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ca680
void C2_NAKED C2_HOOK_FASTCALL WorkerPedStatus(uintptr_t field_0x0, tU8 field_0x4, tU8 field_0x5, tU8 field_0x6, tU8 field_0x7, tU8 field_0x9, tU8 field_0xb, br_vector3* p0xc, br_vector3* p0x18, br_vector3* p0x24) {
    __asm {
            mov al, byte ptr [esp + 4]
            push esi
            cmp al, 0xff
            mov esi, ecx
            je L004ca6ac
            test al, al
            je L004ca6a1
            movsx edx, byte ptr [esp + 0x14]
            mov ecx, dword ptr [esi]
            or byte ptr [esi + 8], 1
            call MakeCharacterRenderable2
            jmp L004ca6ac
    L004ca6a1:
            mov ecx, dword ptr [esi]
            and byte ptr [esi + 8], 0xfe
            call CharacterNoLongerRenderable
    L004ca6ac:
            mov al, byte ptr [esp + 0x10]
            cmp al, 0xff
            je L004ca6d9
            mov edx, dword ptr [esi]
            movsx ecx, al
            mov dword ptr [edx + 0x14], ecx
            mov ecx, dword ptr [esi]
            mov dl, byte ptr [esp + 0x18]
            mov byte ptr [ecx + 5], dl
            mov cl, byte ptr [esp + 0xc]
            test cl, 4
            je L004ca6d9
            test al, 4
            jne L004ca6d9
            mov ecx, dword ptr [esi]
            call RecalculateOrientationOfRoot
    L004ca6d9:
            pop esi
            ret 0x20
            nop
            nop
            nop
    }
}
