/* Original assembly of DuplicatePowerupActorModel. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005080d0
intptr_t C2_NAKED C2_HOOK_CDECL DuplicatePowerupActorModel(br_actor* pActor, int* pHighest) {
    __asm {
            sub esp, 0x200
            push ebx
            mov ebx, dword ptr [esp + 0x208]
            push ebp
            push esi
            mov eax, dword ptr [ebx + 0x14]
            push edi
            test eax, eax
            je L005082be
            cmp byte ptr [eax], 0x40
            je L005082be
            mov ebp, dword ptr [esp + 0x218]
            xor eax, eax
            lea edx, [esp + 0x10]
            push offset gPed_flags_0058f2e4+0x178
            mov ecx, dword ptr [ebp]
            inc ecx
            mov dword ptr [ebp], ecx
            mov edi, dword ptr [ebx + 0x14]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x14]
            mov byte ptr [esp + 0x14], 0x40
            push ecx
            call strtok
            mov edi, offset gDepth_effect_names+0x32c
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 8
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x10]
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov eax, dword ptr [ebp]
            mov ecx, edx
            and ecx, 3
            push eax
            rep movsb
            lea ecx, [esp + 0x18]
            push offset gRender_alternative_track_actors+0x4
            push ecx
            call sprintf
            lea edi, [esp + 0x1c]
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 0xc
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x110]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x10]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, offset gDefault_drone_direction+0x6dc
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov eax, dword ptr [ebx + 0x14]
            mov ecx, ebp
            and ecx, 3
            push eax
            rep movsb
            call BrResFree
            add esp, 4
            lea ecx, [esp + 0x10]
            push ecx
            push ebx
            call BrResStrDup
            mov edx, dword ptr [ebx + 0x18]
            add esp, 8
            test edx, edx
            mov dword ptr [ebx + 0x14], eax
            je L005082be
            mov edi, offset gFrontend_QUIT+0xbb7c
            or ecx, 0xffffffff
            xor eax, eax
            lea ebp, [esp + 0x110]
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, ebp
            mov ebp, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            and ecx, 3
            rep movsb
            mov ax, word ptr [edx + 0x12]
            xor ecx, ecx
            mov cx, word ptr [edx + 0x10]
            push eax
            lea edx, [esp + 0x114]
            push ecx
            push edx
            call BrModelAllocate
            mov edx, dword ptr [ebx + 0x18]
            mov ebp, eax
            xor eax, eax
            add esp, 0xc
            mov ax, word ptr [edx + 0x10]
            mov esi, dword ptr [edx + 8]
            mov edi, dword ptr [ebp + 8]
            push ebp
            lea ecx, [eax + eax*4]
            shl ecx, 3
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edx, dword ptr [ebx + 0x18]
            mov edi, dword ptr [ebp + 0xc]
            mov ax, word ptr [edx + 0x12]
            mov esi, dword ptr [edx + 0xc]
            lea ecx, [eax + eax*4]
            shl ecx, 3
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov eax, dword ptr [ebx + 0x18]
            mov cx, word ptr [eax + 0x20]
            mov word ptr [ebp + 0x20], cx
            call BrModelAdd
            mov dword ptr [ebx + 0x18], ebp
            mov eax, dword ptr [gNumber_of_additional_models]
            add esp, 4
            mov dword ptr [eax*4 + gAdditional_models], ebp
            inc eax
            mov dword ptr [gNumber_of_additional_models], eax
    L005082be:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x200
            ret
            nop
            nop
            nop
            nop
            nop
            xor edx, edx
            xor ecx, ecx
            jmp DropActor
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            xor edx, edx
            mov ecx, 1
            jmp DropActor
            nop
            nop
            nop
            nop
            xor edx, edx
            mov ecx, 2
            jmp DropActor
            nop
            nop
            nop
            nop
            xor edx, edx
            mov ecx, 3
            jmp DropActor
            nop
            nop
            nop
            nop
            xor edx, edx
            mov ecx, 4
            jmp DropActor
            nop
            nop
            nop
            nop
            xor edx, edx
            mov ecx, 5
            jmp DropActor
            nop
            nop
            nop
            nop
            xor edx, edx
            mov ecx, 6
            jmp DropActor
            nop
            nop
            nop
            nop
            xor edx, edx
            mov ecx, 7
            jmp DropActor
            nop
            nop
            nop
            nop
            xor edx, edx
            mov ecx, 8
            jmp DropActor
            nop
            nop
            nop
            nop
            xor edx, edx
            mov ecx, 9
            jmp DropActor
            nop
            nop
            nop
            nop
            mov edx, 1
            xor ecx, ecx
            jmp DropActor
            nop
            nop
            nop
            nop
            mov edx, 1
            mov ecx, edx
            jmp DropActor
            nop
            nop
            nop
            nop
            mov edx, 1
            mov ecx, 2
            jmp DropActor
            nop
            mov edx, 1
            mov ecx, 3
            jmp DropActor
            nop
            mov edx, 1
            mov ecx, 4
            jmp DropActor
            nop
            mov edx, 1
            mov ecx, 5
            jmp DropActor
            nop
            mov edx, 1
            mov ecx, 6
            jmp DropActor
            nop
            mov edx, 1
            mov ecx, 7
            jmp DropActor
            nop
            mov edx, 1
            mov ecx, 8
            jmp DropActor
            nop
            mov edx, 1
            mov ecx, 9
            jmp DropActor
            nop
            mov eax, dword ptr [gCar_to_view]
            sub esp, 0x110
            cmp eax, offset gProgram_state+0xac
            push ebx
            push ebp
            push esi
            push edi
            je L00508438
            xor ecx, ecx
            call FUN_0040e530
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x110
            ret
    L00508438:
            mov eax, dword ptr [gAdditional_actors]
            xor ebp, ebp
            mov dword ptr [esp + 0x1c], 0x7f7fffff
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L00508523
            mov edx, dword ptr [gOur_pos]
    L00508458:
            mov eax, dword ptr [ecx + 0x18]
            test eax, eax
            je L00508519
            fld dword ptr [eax + 0x34]
            fadd dword ptr [eax + 0x40]
            fmul dword ptr [gDouble_0058b1f0+0x8]
            fstp dword ptr [esp + 0x10]
            mov eax, dword ptr [ecx + 0x18]
            fld dword ptr [eax + 0x38]
            fadd dword ptr [eax + 0x44]
            fmul dword ptr [gDouble_0058b1f0+0x8]
            fstp dword ptr [esp + 0x14]
            mov eax, dword ptr [ecx + 0x18]
            fld dword ptr [eax + 0x3c]
            fadd dword ptr [eax + 0x48]
            fmul dword ptr [gDouble_0058b1f0+0x8]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ecx + 0x50]
            fadd dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x10]
            fld dword ptr [ecx + 0x54]
            fadd dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [ecx + 0x58]
            fadd dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            _emit 0xd8
        _emit 0x22
            fld dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fsub dword ptr [edx + 4]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fsub dword ptr [edx + 8]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcom dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 1
            je L00508517
            fstp dword ptr [esp + 0x1c]
            mov ebp, ecx
            jmp L00508519
    L00508517:
            fstp st(0)
    L00508519:
            mov ecx, dword ptr [ecx]
            test ecx, ecx
            jne L00508458
    L00508523:
            mov eax, dword ptr [gNum_active_non_cars]
            xor edi, edi
            test eax, eax
            jle L005085cc
            mov ebx, offset gActive_non_car_list
    L00508537:
            mov eax, dword ptr [ebx]
            cmp word ptr [eax + 0x80], 0xffff
            jne L005085bb
            mov esi, dword ptr [eax + 0x10]
            mov ecx, dword ptr [eax + 8]
            add ecx, 0x14
            lea eax, [esp + 0x10]
            lea edx, [esi + 0x2c]
            push edx
            push ecx
            push eax
            call BrMatrix34ApplyP
            mov eax, dword ptr [gOur_pos]
            add esp, 0xc
            fld dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x20
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fsub dword ptr [eax + 4]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fsub dword ptr [eax + 8]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcom dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 1
            je L005085b9
            fstp dword ptr [esp + 0x1c]
            mov ebp, esi
            jmp L005085bb
    L005085b9:
            fstp st(0)
    L005085bb:
            mov eax, dword ptr [gNum_active_non_cars]
            inc edi
            add ebx, 4
            cmp edi, eax
            jl L00508537
    L005085cc:
            test ebp, ebp
            je L00508678
            mov edi, offset gDepth_effect_names+0x33c
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x20]
            repne scasb
            not ecx
            sub edi, ecx
            mov dword ptr [gLast_actor], ebp
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov edi, dword ptr [ebp + 0x14]
            test edi, edi
            je L00508630
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x20]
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
    L00508630:
            lea eax, [esp + 0x20]
            xor edx, edx
            push eax
            push -2
            push 0x7d0
            mov ecx, 4
            call NewTextHeadupSlot
            mov eax, dword ptr [ebp + 0x14]
            test eax, eax
            je L00508678
            cmp byte ptr [eax], 0x26
            jne L00508678
            mov al, byte ptr [eax + 1]
            cmp al, 0x30
            jl L00508678
            cmp al, 0x39
            jg L00508678
            mov ecx, dword ptr [gLast_actor]
            call FUN_0040e530
            mov eax, dword ptr [gCar_flying]
            test eax, eax
            jne L00508678
            call ToggleFlying
    L00508678:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x110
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
            sub esp, 0xc
            mov eax, dword ptr [gNum_active_non_cars]
            mov dword ptr [esp + 8], ecx
            test eax, eax
            mov dword ptr [esp + 4], 0
            jle L00508826
            push edi
            push esi
            push ebp
            push ebx
            mov dword ptr [esp + 0x10], 0x79eda0
    L005086b8:
            mov eax, dword ptr [esp + 0x10]
            mov eax, dword ptr [eax]
            cmp word ptr [eax + 0x80], 0xffff
            jne L00508800
            mov esi, dword ptr [eax + 0x10]
            test esi, esi
            je L00508800
            mov ecx, dword ptr [esi + 0x14]
            test ecx, ecx
            je L00508800
            mov edx, dword ptr [esp + 0x18]
            call DRStricmp
            test eax, eax
            jne L00508800
            mov eax, dword ptr [esi + 0x14]
            cmp byte ptr [eax], 0x26
            jne L00508800
            mov al, byte ptr [eax + 1]
            cmp al, 0x30
            jl L00508800
            cmp al, 0x39
            jg L00508800
            mov ecx, dword ptr [esi + 0xc]
            mov eax, dword ptr [gAdditional_actors]
            cmp ecx, eax
            je L00508800
            mov ecx, esi
            call RemoveNonCarFromActiveList
            mov edx, offset RemoveAdditionalActorModel
            mov ecx, esi
            push 0
            call DRActorEnumRecurse
            mov edx, offset DelGrooveRef
            mov ecx, esi
            push 0
            call DRActorEnumRecurse
            push esi
            call BrActorRemove
            add esp, 4
            push esi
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
            je L005087e8
            call SaveSpecialVolumes
            jmp L005087ed
    L005087e8:
            call SaveAdditionalActors
    L005087ed:
            mov byte ptr [ebp + gAdditional_actor_path], 0
            mov byte ptr [ebx + gAdditional_model_path], 0
            call FlushAllPedCaches
    L00508800:
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gNum_active_non_cars]
            inc eax
            add edx, 4
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x10], edx
            jl L005086b8
            pop ebx
            pop ebp
            pop esi
            pop edi
    L00508826:
            add esp, 0xc
            ret
    }
}
