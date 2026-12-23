/* Original assembly of BonerPedMovedByPhysics. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040b770
void C2_NAKED C2_HOOK_FASTCALL BonerPedMovedByPhysics(tPed_character_instance* pCharacter, undefined4 pArg2) {
    __asm {
            sub esp, 0x30
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov ebp, edx
            test byte ptr [esi + 0x14], 1
            je L0040b855
            mov eax, dword ptr [esi]
            mov cl, byte ptr [esi + 4]
            test cl, cl
            mov eax, dword ptr [eax + 0x28]
            jge L0040b795
            lea edi, [esi + 0x2c]
            jmp L0040b7ae
    L0040b795:
            mov edi, dword ptr [esi + 0xe8]
            test edi, edi
            jne L0040b7ae
            mov edx, dword ptr [eax + 0x30]
            movsx ecx, cl
            mov ecx, dword ptr [edx + ecx*8 + 4]
            mov edi, dword ptr [ecx]
            add edi, 0x2c
    L0040b7ae:
            movsx edx, byte ptr [esi + 7]
            mov eax, dword ptr [eax + 0x40]
            mov ecx, dword ptr [eax + edx*8 + 4]
            movsx eax, word ptr [esi + 0x1c]
            mov ecx, dword ptr [ecx + 0x4c]
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            lea edx, [ecx + eax*4]
            lea eax, [esp + 0xc]
            push edx
            push eax
            call BrMatrix34LPInverse
            add esp, 8
            lea ecx, [esp + 0xc]
            lea edx, [esi + 0x8c]
            push edi
            push ecx
            push edx
            call BrMatrix34Mul
            add esp, 0xc
            mov edx, 3
            mov ecx, esi
            mov dword ptr [esi + 0xb0], 0
            push 0
            mov dword ptr [esi + 0xb4], 0
            mov dword ptr [esi + 0xb8], 0
            call SetCharacterBonePositions
            mov ecx, dword ptr [esi]
            movsx eax, byte ptr [esi + 5]
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x38]
            mov edx, dword ptr [ecx + eax*8 + 4]
            mov eax, dword ptr [edx + 0x68]
            mov dword ptr [esi + 0xd8], eax
            mov ecx, dword ptr [edx + 0x6c]
            mov dword ptr [esi + 0xdc], ecx
            mov eax, dword ptr [edx + 0x70]
            mov dword ptr [esi + 0xe0], eax
            mov ecx, dword ptr [gPed_67697c]
            mov eax, dword ptr [ecx + 8]
            test eax, eax
            je L0040b855
            push ebp
            mov ecx, esi
            call eax
    L0040b855:
            pop edi
            pop esi
            pop ebp
            add esp, 0x30
            ret
            nop
            nop
            nop
            nop
    }
}
