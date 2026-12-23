/* Original assembly of MurderLastActor. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005088b0
void C2_NAKED C2_HOOK_CDECL MurderLastActor(void) {
    __asm {
            mov edx, dword ptr [gLast_actor]
            sub esp, 0x100
            test edx, edx
            je L00508a3e
            mov eax, dword ptr [edx + 0xc]
            mov ecx, dword ptr [gAdditional_actors]
            push edi
            push esi
            push ebp
            cmp eax, ecx
            push ebx
            je L005088e2
            mov ecx, edx
            call RemoveNonCarFromActiveList
            mov edx, dword ptr [gLast_actor]
    L005088e2:
            mov edi, offset gDepth_effect_names+0x34c
            or ecx, 0xffffffff
            xor eax, eax
            lea ebx, [esp + 0x10]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, ebx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov edi, dword ptr [edx + 0x14]
            test edi, edi
            je L00508938
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x10]
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
    L00508938:
            lea eax, [esp + 0x10]
            xor edx, edx
            push eax
            push -2
            push 0x7d0
            mov ecx, 4
            call NewTextHeadupSlot
            mov ecx, dword ptr [gLast_actor]
            mov edx, offset RemoveAdditionalActorModel
            push 0
            call DRActorEnumRecurse
            mov ecx, dword ptr [gLast_actor]
            mov edx, offset DelGrooveRef
            push 0
            call DRActorEnumRecurse
            mov ecx, dword ptr [gLast_actor]
            push ecx
            call BrActorRemove
            mov edx, dword ptr [gLast_actor]
            add esp, 4
            push edx
            call BrActorFree
            or ecx, 0xffffffff
            mov edi, offset gAdditional_actor_path
            xor eax, eax
            add esp, 4
            repne scasb
            not ecx
            dec ecx
            mov edi, offset gAdditional_actor_path
            mov ebp, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            mov edi, offset gDepth_effect_names+0x230
            mov ebx, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov dword ptr [gLast_actor], 0
            mov esi, edi
            mov edx, ecx
            mov edi, offset gAdditional_actor_path
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov edi, offset gDepth_effect_names+0x230
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edx, ecx
            mov edi, offset gAdditional_model_path
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov eax, dword ptr [gSpec_vol_mode]
            mov ecx, edx
            and ecx, 3
            test eax, eax
            rep movsb
            je L00508a22
            call SaveSpecialVolumes
            jmp L00508a27
    L00508a22:
            call SaveAdditionalActors
    L00508a27:
            mov byte ptr [ebp + gAdditional_actor_path], 0
            mov byte ptr [ebx + gAdditional_model_path], 0
            call FlushAllPedCaches
            pop ebx
            pop ebp
            pop esi
            pop edi
    L00508a3e:
            add esp, 0x100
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
            push ecx
            mov ecx, dword ptr [gLast_actor]
            push ebx
            xor ebx, ebx
            cmp ecx, ebx
            je L00508c12
            mov eax, 0x3f800000
            push edi
            mov dword ptr [ecx + 0x2c], eax
            mov ecx, dword ptr [gLast_actor]
            mov edi, offset gAdditional_actor_path
            push esi
            mov dword ptr [ecx + 0x30], ebx
            mov edx, dword ptr [gLast_actor]
            push ebp
            mov dword ptr [edx + 0x34], ebx
            mov ecx, dword ptr [gLast_actor]
            mov dword ptr [ecx + 0x38], ebx
            mov edx, dword ptr [gLast_actor]
            mov dword ptr [edx + 0x3c], eax
            mov ecx, dword ptr [gLast_actor]
            mov dword ptr [ecx + 0x40], ebx
            mov edx, dword ptr [gLast_actor]
            mov dword ptr [edx + 0x44], ebx
            mov ecx, dword ptr [gLast_actor]
            mov dword ptr [ecx + 0x48], ebx
            mov edx, dword ptr [gLast_actor]
            or ecx, 0xffffffff
            mov dword ptr [edx + 0x4c], eax
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            mov edi, offset gAdditional_actor_path
            mov ebp, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            mov edi, offset gDepth_effect_names+0x230
            mov dword ptr [esp + 0x10], ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edx, ecx
            mov edi, offset gAdditional_actor_path
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov edi, offset gDepth_effect_names+0x230
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edx, ecx
            mov edi, offset gAdditional_model_path
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov eax, dword ptr [gSpec_vol_mode]
            mov ecx, edx
            and ecx, 3
            cmp eax, ebx
            rep movsb
            je L00508bf5
            mov edi, dword ptr [gLast_actor]
            cmp edi, ebx
            je L00508b61
            mov edx, dword ptr [gProgram_state+0x1bfc]
            xor eax, eax
            cmp edx, ebx
            jle L00508b61
            mov ecx, offset gSpec_vol_actors
    L00508b55:
            cmp dword ptr [ecx], edi
            je L00508b64
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L00508b55
    L00508b61:
            or eax, 0xffffffff
    L00508b64:
            cmp eax, ebx
            jl L00508bee
            lea ecx, [eax + eax*4]
            add edi, 0x2c
            push edi
            lea eax, [eax + ecx*2]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [gProgram_state+0x1c00]
            lea esi, [eax + edx*4]
            lea ecx, [esi + 4]
            push ecx
            call BrMatrix34Copy
            add esp, 8
            mov ecx, esi
            call FindInverseAndWorlBox
            mov eax, dword ptr [gLast_actor]
            push 1
            push ebx
            mov esi, dword ptr [eax + 0x18]
            lea edi, [eax + 0x2c]
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [ecx + 0x2b0]
            push edx
            mov edx, dword ptr [ecx + 0xd0]
            mov ecx, edi
            call MungeMaterialSV
            mov eax, dword ptr [esi + 0xc]
            push 2
            push 1
            mov ecx, dword ptr [eax + 0x3a0]
            mov edx, dword ptr [eax + 0x1c0]
            push ecx
            mov ecx, edi
            call MungeMaterialSV
            mov esi, dword ptr [esi + 0xc]
            mov ecx, edi
            push 2
            push ebx
            mov edx, dword ptr [esi + 0x300]
            push edx
            mov edx, dword ptr [esi + 0x120]
            call MungeMaterialSV
    L00508bee:
            call SaveSpecialVolumes
            jmp L00508bfa
    L00508bf5:
            call SaveAdditionalActors
    L00508bfa:
            mov eax, dword ptr [esp + 0x10]
            mov byte ptr [ebp + gAdditional_actor_path], bl
            mov byte ptr [eax + gAdditional_model_path], bl
            call FlushAllPedCaches
            pop ebp
            pop esi
            pop edi
    L00508c12:
            pop ebx
            pop ecx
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
            sub esp, 0x10
            push ebp
            mov ebp, dword ptr [gLast_actor]
            test ebp, ebp
            je L00508e3d
            mov eax, dword ptr [gSpec_vol_mode]
            push edi
            push esi
            push ebx
            test eax, eax
            jne L00508c5b
            mov eax, dword ptr [ebp + 0x14]
            test eax, eax
            je L00508c5b
            cmp byte ptr [eax], 0x40
            jne L00508c5b
            lea edx, [esp + 0x14]
            mov ecx, ebp
            call RecenterActorModels
            mov ebp, dword ptr [gLast_actor]
    L00508c5b:
            mov eax, dword ptr [gDepth_effect_names+0x1f0]
            sub eax, 0
            je L00508c8b
            dec eax
            je L00508c7b
            dec eax
            jne L00508ca2
            add ebp, 0x2c
            push 0x3ffc
            push ebp
            call BrMatrix34PreRotateZ
            jmp L00508c99
    L00508c7b:
            add ebp, 0x2c
            push 0x3ffc
            push ebp
            call BrMatrix34PreRotateY
            jmp L00508c99
    L00508c8b:
            add ebp, 0x2c
            push 0x3ffc
            push ebp
            call BrMatrix34PreRotateX
    L00508c99:
            mov ebp, dword ptr [gLast_actor]
            add esp, 8
    L00508ca2:
            mov eax, dword ptr [gSpec_vol_mode]
            test eax, eax
            jne L00508ce2
            mov eax, dword ptr [ebp + 0x14]
            test eax, eax
            je L00508ce2
            cmp byte ptr [eax], 0x40
            jne L00508ce2
            push 0
            push offset ApplyTransToModels
            xor edx, edx
            mov ecx, ebp
            call DRActorEnumRecurseWithTrans
            mov ecx, dword ptr [gLast_actor]
            lea eax, [esp + 0x14]
            push eax
            mov edx, offset MoveModelVertices
            call DRActorEnumRecurse
            mov ebp, dword ptr [gLast_actor]
    L00508ce2:
            or ecx, 0xffffffff
            mov edi, offset gAdditional_actor_path
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            mov edi, offset gAdditional_actor_path
            mov ebx, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            mov edi, offset gDepth_effect_names+0x230
            mov dword ptr [esp + 0x10], ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edx, ecx
            mov edi, offset gAdditional_actor_path
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov edi, offset gDepth_effect_names+0x230
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edx, ecx
            mov edi, offset gAdditional_model_path
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov eax, dword ptr [gSpec_vol_mode]
            mov ecx, edx
            and ecx, 3
            test eax, eax
            rep movsb
            je L00508e1e
            test ebp, ebp
            je L00508d88
            mov edx, dword ptr [gProgram_state+0x1bfc]
            xor eax, eax
            test edx, edx
            jle L00508d88
            mov ecx, offset gSpec_vol_actors
    L00508d7c:
            cmp dword ptr [ecx], ebp
            je L00508d8b
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L00508d7c
    L00508d88:
            or eax, 0xffffffff
    L00508d8b:
            test eax, eax
            jl L00508e17
            lea ecx, [eax + eax*4]
            add ebp, 0x2c
            push ebp
            lea eax, [eax + ecx*2]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [gProgram_state+0x1c00]
            lea esi, [eax + edx*4]
            lea ecx, [esi + 4]
            push ecx
            call BrMatrix34Copy
            add esp, 8
            mov ecx, esi
            call FindInverseAndWorlBox
            mov eax, dword ptr [gLast_actor]
            push 1
            push 0
            mov esi, dword ptr [eax + 0x18]
            lea edi, [eax + 0x2c]
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [ecx + 0x2b0]
            push edx
            mov edx, dword ptr [ecx + 0xd0]
            mov ecx, edi
            call MungeMaterialSV
            mov eax, dword ptr [esi + 0xc]
            push 2
            push 1
            mov ecx, dword ptr [eax + 0x3a0]
            mov edx, dword ptr [eax + 0x1c0]
            push ecx
            mov ecx, edi
            call MungeMaterialSV
            mov esi, dword ptr [esi + 0xc]
            mov ecx, edi
            push 2
            push 0
            mov edx, dword ptr [esi + 0x300]
            push edx
            mov edx, dword ptr [esi + 0x120]
            call MungeMaterialSV
    L00508e17:
            call SaveSpecialVolumes
            jmp L00508e23
    L00508e1e:
            call SaveAdditionalActors
    L00508e23:
            mov eax, dword ptr [esp + 0x10]
            mov byte ptr [ebx + gAdditional_actor_path], 0
            mov byte ptr [eax + gAdditional_model_path], 0
            call FlushAllPedCaches
            pop ebx
            pop esi
            pop edi
    L00508e3d:
            pop ebp
            add esp, 0x10
            ret
    }
}
