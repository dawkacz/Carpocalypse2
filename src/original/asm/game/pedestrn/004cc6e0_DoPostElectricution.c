/* Original assembly of DoPostElectricution. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004cc6e0
void C2_NAKED C2_HOOK_FASTCALL DoPostElectricution(tPedestrian* pPed, tU32 pTime, float pF1, float pF2) {
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov esi, edx
            push 5
            push esi
            mov al, byte ptr [edi + 4]
            push 0
            test al, al
            push 0
            push -1
            jle L004cc7a5
            mov edx, 0x5d
            call SetPedMove
            mov al, byte ptr [edi + 4]
            test al, al
            jle L004cc7b1
            mov eax, dword ptr [edi + 0xc]
            test eax, eax
            je L004cc7b1
            mov dword ptr [eax + 0x1c], 0x65e4e0
            mov eax, dword ptr [edi + 0xc]
            xor ebx, ebx
            mov dword ptr [eax + 0x78], esi
            mov ecx, dword ptr [edi + 0xc]
            mov byte ptr [ecx + 0x1a], 0
            mov edx, dword ptr [edi + 0xc]
            mov esi, dword ptr [edi]
            mov eax, dword ptr [edx + 0x1c]
            mov ecx, dword ptr [esi]
            mov bl, byte ptr [eax + 1]
            mov al, byte ptr [esi + 4]
            mov edx, dword ptr [ecx + 0x28]
            test al, al
            movsx ebp, byte ptr [edx + 0x4d]
            jl L004cc7b1
            test ebp, ebp
            push 0
            mov ecx, esi
            jge L004cc779
            call GetCharacterModelSet
            mov ecx, dword ptr [esi + 0xe4]
            mov edx, ebp
            push eax
            push -1
            push 0
            call PipeSinglePedModelChange
            mov edx, ebx
            mov ecx, esi
            push 0
            call SetCharacterAllBonesModel
            jmp L004cc7b1
    L004cc779:
            call GetCharacterModelSet
            mov edx, ebp
            mov ecx, esi
            push eax
            push ebx
            call GetCharacterBoneModel
            mov ecx, dword ptr [esi + 0xe4]
            mov edx, ebp
            push eax
            call PipeSinglePedModelChange
            mov edx, ebp
            mov ecx, esi
            push 0
            push ebx
            call SetCharacterBoneModel
            jmp L004cc7b1
    L004cc7a5:
            mov edx, 0x5e
            mov ecx, edi
            call SetPedMove
    L004cc7b1:
            mov eax, dword ptr [edi]
            test byte ptr [eax + 0x14], 4
            jne L004cc7c4
            push 5
            push eax
            call SetCharacterPhysicsLevelAR
            add esp, 8
    L004cc7c4:
            mov edi, dword ptr [edi]
            mov ecx, dword ptr [edi]
            movsx eax, byte ptr [edi + 5]
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x38]
            mov esi, dword ptr [ecx + eax*8 + 4]
            test esi, esi
            je L004cc84e
            fld dword ptr [esp + 0x14]
            fmul qword ptr [gPed_electrocution_velocity_scale]
            fstp dword ptr [esp + 0x14]
            mov edi, dword ptr [esp + 0x14]
            push edi
            call SRandomPosNeg
            fstp dword ptr [esi + 0x68]
            push edi
            push 0
            call SRandomBetween
            fstp dword ptr [esi + 0x6c]
            push edi
            call SRandomPosNeg
            fld dword ptr [esp + 0x18]
            fmul qword ptr [gPed_electrocution_spin_scale]
            fxch st(1)
            fstp dword ptr [esi + 0x70]
            fstp dword ptr [esp + 0x14]
            mov edi, dword ptr [esp + 0x14]
            push edi
            call SRandomPosNeg
            fstp dword ptr [esi + 0x74]
            push edi
            call SRandomPosNeg
            fstp dword ptr [esi + 0x78]
            push edi
            call SRandomPosNeg
            fstp dword ptr [esi + 0x7c]
            mov byte ptr [esi + 0xec], 0
            mov edx, dword ptr [gPHIL_last_physics_tick]
            add edx, 0x28
            mov dword ptr [esi + 0x49c], edx
    L004cc84e:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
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
