/* Original assembly of SaveAdditionalActors. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00506f40
void C2_NAKED C2_HOOK_FASTCALL SaveAdditionalActors(void) {
    __asm {
            sub esp, 0x204
            mov eax, dword ptr [gNum_active_non_cars]
            push ebx
            push ebp
            push esi
            push edi
            xor edi, edi
            xor ebp, ebp
            cmp eax, edi
            mov dword ptr [esp + 0x10], edi
            jle L00506fa5
            mov ebx, offset gActive_non_car_list
    L00506f60:
            mov esi, dword ptr [ebx]
            cmp word ptr [esi + 0x80], 0xffff
            jne L00506f98
            mov eax, dword ptr [esi + 0x10]
            mov edx, dword ptr [gNon_track_actor]
            mov ecx, dword ptr [eax + 0xc]
            cmp ecx, edx
            jne L00506f98
            push eax
            call BrActorRemove
            mov edx, dword ptr [esi + 0x10]
            mov eax, dword ptr [gAdditional_actors]
            add esp, 4
            push edx
            push eax
            call BrActorAdd
            add esp, 8
    L00506f98:
            mov eax, dword ptr [gNum_active_non_cars]
            inc edi
            add ebx, 4
            cmp edi, eax
            jl L00506f60
    L00506fa5:
            mov ecx, dword ptr [gAdditional_actors]
            push 0
            push offset DeleteBastards
            xor edx, edx
            mov dword ptr [gDelete_count], 0
            call DRActorEnumRecurseWithTrans
            mov ecx, dword ptr [gDelete_count]
            lea eax, [ecx - 1]
            test eax, eax
            jl L00506feb
            lea esi, [eax*4 + gDelete_list]
            lea edi, [eax + 1]
    L00506fda:
            mov edx, dword ptr [esi]
            push edx
            call BrActorRemove
            add esp, 4
            sub esi, 4
            dec edi
            jne L00506fda
    L00506feb:
            mov ecx, dword ptr [gLast_actor]
            test ecx, ecx
            je L00507003
            push 0
            push offset ApplyTransToModels
            xor edx, edx
            call DRActorEnumRecurseWithTrans
    L00507003:
            push offset gDepth_effect_names+0x20c
            push offset gAdditional_actor_path
            call strstr
            add esp, 8
            test eax, eax
            je L00507039
            mov eax, dword ptr [gAdditional_actors]
            push eax
            push offset gAdditional_actor_path
            call BrActorSave
            mov cx, word ptr [gNumber_of_additional_models]
            add esp, 8
            push ecx
            jmp L0050718f
    L00507039:
            push offset gAdditional_actor_path
            lea edx, [esp + 0x18]
            push offset gCancel_recover+0xbc
            push edx
            call sprintf
            add esp, 0xc
            lea eax, [esp + 0x14]
            push offset gPed_flags_0058f2e4+0x178
            push eax
            call strstr
            add esp, 8
            test eax, eax
            je L00507069
            mov byte ptr [eax], 0
    L00507069:
            lea ecx, [esp + 0x14]
            push ebp
            push ecx
            lea edx, [esp + 0x11c]
            push offset gDepth_effect_names+0x200
            push edx
            call sprintf
            add esp, 0x10
            mov edx, offset gCancel_recover+0x1a4
            lea ecx, [esp + 0x114]
            call DRfopen
            test eax, eax
            je L005070a3
            mov ecx, eax
            call PFfclose
            inc ebp
            jmp L005070ab
    L005070a3:
            mov dword ptr [esp + 0x10], 1
    L005070ab:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L00507069
            lea edi, [esp + 0x14]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x114]
            repne scasb
            not ecx
            sub edi, ecx
            push ebp
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x18]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x118]
            push ecx
            push offset gDepth_effect_names+0x200
            push edx
            call sprintf
            mov eax, dword ptr [gAdditional_actors]
            add esp, 0x10
            lea ecx, [esp + 0x14]
            push eax
            push ecx
            call BrActorSave
            mov edx, dword ptr [gAdditional_actors]
            add esp, 8
            push edx
            push offset gAdditional_actor_path
            call BrActorSave
            add esp, 8
            lea eax, [esp + 0x114]
            push offset gAdditional_model_path
            push offset gCancel_recover+0xbc
            push eax
            call sprintf
            add esp, 0xc
            lea ecx, [esp + 0x114]
            push offset gPed_flags_0058f2e4+0x178
            push ecx
            call strstr
            add esp, 8
            test eax, eax
            je L00507153
            mov byte ptr [eax], 0
    L00507153:
            lea edx, [esp + 0x114]
            push ebp
            push edx
            lea eax, [esp + 0x1c]
            push offset gDepth_effect_names+0x1f4
            push eax
            call sprintf
            mov cx, word ptr [gNumber_of_additional_models]
            add esp, 0x10
            lea edx, [esp + 0x14]
            push ecx
            push offset gAdditional_models
            push edx
            call BrModelSaveMany
            mov ax, word ptr [gNumber_of_additional_models]
            add esp, 0xc
            push eax
    L0050718f:
            push offset gAdditional_models
            push offset gAdditional_model_path
            call BrModelSaveMany
            mov eax, dword ptr [gNum_active_non_cars]
            add esp, 0xc
            xor ebx, ebx
            test eax, eax
            jle L005071f6
            mov edi, offset gActive_non_car_list
    L005071b1:
            mov esi, dword ptr [edi]
            cmp word ptr [esi + 0x80], 0xffff
            jne L005071e9
            mov eax, dword ptr [esi + 0x10]
            mov edx, dword ptr [gAdditional_actors]
            mov ecx, dword ptr [eax + 0xc]
            cmp ecx, edx
            jne L005071e9
            push eax
            call BrActorRemove
            mov edx, dword ptr [esi + 0x10]
            mov eax, dword ptr [gNon_track_actor]
            add esp, 4
            push edx
            push eax
            call BrActorAdd
            add esp, 8
    L005071e9:
            mov eax, dword ptr [gNum_active_non_cars]
            inc ebx
            add edi, 4
            cmp ebx, eax
            jl L005071b1
    L005071f6:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x204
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
            nop
            nop
            nop
            nop
    }
}
