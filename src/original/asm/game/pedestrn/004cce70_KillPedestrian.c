/* Original assembly of KillPedestrian. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004cce70
void C2_NAKED C2_HOOK_FASTCALL KillPedestrian(tPedestrian* pPed, tPhysics_object* pCollision_info) {
    __asm {
            push ecx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            mov ecx, dword ptr [ebp]
            mov dword ptr [esp + 0xc], edx
            test byte ptr [ecx + 0x14], 1
            je L004cce95
            movsx eax, byte ptr [ecx + 5]
            mov ecx, dword ptr [ecx]
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x38]
            mov eax, dword ptr [ecx + eax*8 + 4]
            jmp L004cce9a
    L004cce95:
            call GetRootObject
    L004cce9a:
            mov ecx, dword ptr [eax + 0x258]
            test ecx, ecx
            je L004ccee1
            mov ecx, dword ptr [ebp]
            test byte ptr [ecx + 0x14], 1
            je L004ccebf
            mov eax, dword ptr [ecx]
            movsx edx, byte ptr [ecx + 5]
            mov ecx, dword ptr [eax + 0x28]
            mov eax, dword ptr [ecx + 0x38]
            mov eax, dword ptr [eax + edx*8 + 4]
            jmp L004ccec4
    L004ccebf:
            call GetRootObject
    L004ccec4:
            mov ecx, dword ptr [eax + 0x258]
            fld dword ptr [ecx + 0x88]
            fcomp dword ptr [gFLOAT_0058a9d8]
            fnstsw ax
            test ah, 1
            jne L004ccfd4
    L004ccee1:
            mov eax, dword ptr [gGoreLevel]
            test eax, eax
            jle L004ccfd4
            mov esi, dword ptr [ebp]
            mov al, byte ptr [esi + 4]
            test al, al
            jl L004ccf1f
            push 1
            mov ecx, esi
            call GetCharacterModelSet
            mov ecx, dword ptr [esi + 0xe4]
            or edx, 0xffffffff
            push eax
            push -1
            push 0
            call PipeSinglePedModelChange
            xor edx, edx
            mov ecx, esi
            push 1
            call SetCharacterAllBonesModel
    L004ccf1f:
            mov esi, dword ptr [ebp]
            mov edx, dword ptr [esi]
            mov eax, dword ptr [edx + 0x28]
            movsx edi, byte ptr [eax + 0x4d]
            mov al, byte ptr [esi + 4]
            test al, al
            jl L004ccf8d
            test edi, edi
            push 1
            mov ecx, esi
            jge L004ccf61
            call GetCharacterModelSet
            mov ecx, dword ptr [esi + 0xe4]
            mov edx, edi
            push eax
            push -1
            push 0
            call PipeSinglePedModelChange
            mov edx, 2
            mov ecx, esi
            push 1
            call SetCharacterAllBonesModel
            jmp L004ccf8d
    L004ccf61:
            call GetCharacterModelSet
            mov edx, edi
            mov ecx, esi
            push eax
            push 2
            call GetCharacterBoneModel
            mov ecx, dword ptr [esi + 0xe4]
            mov edx, edi
            push eax
            call PipeSinglePedModelChange
            mov edx, edi
            mov ecx, esi
            push 1
            push 2
            call SetCharacterBoneModel
    L004ccf8d:
            mov eax, dword ptr [ebp + 0xc]
            test eax, eax
            je L004ccf9b
            mov dword ptr [eax + 0x1c], 0
    L004ccf9b:
            mov ecx, dword ptr [ebp]
            test byte ptr [ecx + 0x14], 1
            je L004ccfb6
            mov eax, dword ptr [ecx]
            movsx edx, byte ptr [ecx + 5]
            mov ecx, dword ptr [eax + 0x28]
            mov eax, dword ptr [ecx + 0x38]
            mov eax, dword ptr [eax + edx*8 + 4]
            jmp L004ccfbb
    L004ccfb6:
            call GetRootObject
    L004ccfbb:
            mov edx, dword ptr [esp + 0xc]
            lea ecx, [ebp + 0x1c]
            push 1
            push ecx
            push 0x3ecccccd
            push edx
            mov edx, eax
            mov ecx, ebp
            call DoGiblets
    L004ccfd4:
            mov ecx, ebp
            call OneLessPed
            mov ecx, ebp
            push 0
            call ScoreForKilledPedestrian
            pop edi
            pop esi
            pop ebp
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
