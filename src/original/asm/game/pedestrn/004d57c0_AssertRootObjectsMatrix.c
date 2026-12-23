/* Original assembly of AssertRootObjectsMatrix. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d57c0
void C2_NAKED C2_HOOK_FASTCALL AssertRootObjectsMatrix(tPed_character_instance* pPed) {
    __asm {
            mov al, byte ptr [ecx + 0x14]
            push esi
            test al, 1
            push edi
            je L004d57db
            movsx eax, byte ptr [ecx + 5]
            mov ecx, dword ptr [ecx]
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x38]
            mov eax, dword ptr [ecx + eax*8 + 4]
            jmp L004d57e0
    L004d57db:
            call GetRootObject
    L004d57e0:
            mov ecx, 0x2c
            lea edx, [eax + 0x8c]
    L004d57eb:
            mov esi, 3
    L004d57f0:
            mov edi, dword ptr [eax]
            add ecx, 4
            add edx, 4
            dec esi
            mov edi, dword ptr [edi + ecx - 4]
            mov dword ptr [edx - 4], edi
            jne L004d57f0
            cmp ecx, 0x50
            jl L004d57eb
            mov ecx, dword ptr [eax + 0x19c]
            pop edi
            or ch, 1
            pop esi
            mov dword ptr [eax + 0x19c], ecx
            ret
    }
}
