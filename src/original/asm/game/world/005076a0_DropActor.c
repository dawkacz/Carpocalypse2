/* Original assembly of DropActor. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005076a0
void C2_NAKED C2_HOOK_FASTCALL DropActor(int pIndex, int pPowerup) {
    __asm {
            mov eax, 0x1430
            call _chkstk
            mov eax, dword ptr [gSelected_actor_name]
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            test eax, eax
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x14], esi
            jne L00507767
            mov ecx, 4
            call PDKeyDown
            test eax, eax
            je L005076dc
            add esi, 0x50
            mov dword ptr [esp + 0x14], esi
    L005076dc:
            mov ecx, 2
            call PDKeyDown
            test eax, eax
            je L005076f1
            add esi, 0x28
            mov dword ptr [esp + 0x14], esi
    L005076f1:
            mov ecx, 1
            call PDKeyDown
            test eax, eax
            je L00507706
            add esi, 0x14
            mov dword ptr [esp + 0x14], esi
    L00507706:
            xor ecx, ecx
            call PDKeyDown
            test eax, eax
            je L00507718
            add esi, 0xa
            mov dword ptr [esp + 0x14], esi
    L00507718:
            test edi, edi
            mov eax, offset gMass_mine+0xec
            jne L00507726
            mov eax, offset gDepth_effect_names+0x31c
    L00507726:
            push eax
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x3a4]
            call PathCat
            mov edx, offset gNext_crush_actor_id+0x180
            lea ecx, [esp + 0x3a0]
            call DRfopen
            mov edi, eax
            test esi, esi
            mov dword ptr [esp + 0x24], edi
            jl L0050777d
            inc esi
    L00507754:
            lea edx, [esp + 0xa0]
            mov ecx, edi
            call GetAString
            dec esi
            jne L00507754
            jmp L0050777d
    L00507767:
            push eax
            lea eax, [esp + 0xa4]
            push offset gCancel_recover+0xbc
            push eax
            call sprintf
            add esp, 0xc
    L0050777d:
            lea ecx, [esp + 0xa0]
            call LoadActor
            mov edx, eax
            test edx, edx
            mov dword ptr [gLast_actor], edx
            je L00507e3e
            mov eax, dword ptr [edx + 0x18]
            test eax, eax
            je L00507e3e
            mov esi, dword ptr [edx + 0x14]
            test esi, esi
            je L005077fe
            cmp byte ptr [esi], 0x26
            je L005077fe
            cmp word ptr [eax + 0x10], 0
            jne L005077fe
            lea ecx, [esp + 0xa0]
            lea edx, [esp + 0x1a0]
            push ecx
            push offset gDepth_effect_names+0x2dc
            push edx
            call sprintf
            add esp, 0xc
            lea eax, [esp + 0x1a0]
            xor edx, edx
            mov ecx, 4
            push eax
            push -2
            push 0x7d0
            call NewTextHeadupSlot
            mov dword ptr [gLast_actor], 0
            jmp L00507e76
    L005077fe:
            lea edi, [esp + 0xa0]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 3
            jbe L00507840
            test esi, esi
            je L00507840
            mov edi, esi
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 3
            jbe L00507840
    L00507827:
            mov ecx, dword ptr [edx + 0x14]
            mov dl, byte ptr [esp + eax + 0xa0]
            mov byte ptr [ecx + eax], dl
            mov edx, dword ptr [gLast_actor]
            inc eax
            cmp eax, 3
            jl L00507827
    L00507840:
            mov eax, dword ptr [edx + 0x14]
            cmp byte ptr [eax], 0x26
            jne L005078aa
            mov cl, byte ptr [eax + 1]
            cmp cl, 0x30
            jl L005078aa
            cmp cl, 0x39
            jg L005078aa
            movsx esi, byte ptr [eax + 2]
            movsx eax, cl
            lea eax, [eax + eax*4]
            mov cl, byte ptr [esi + eax*2 + gNon_car_indices]
            test cl, cl
            jne L005078aa
            lea ecx, [esp + 0xa0]
            lea edx, [esp + 0x1a0]
            push ecx
            push offset gDepth_effect_names+0x2a4
            push edx
            call sprintf
            add esp, 0xc
            lea eax, [esp + 0x1a0]
            xor edx, edx
            mov ecx, 4
            push eax
            push -2
            push 0x7d0
            call NewTextHeadupSlot
            xor edx, edx
            mov dword ptr [gLast_actor], edx
    L005078aa:
            test edx, edx
            je L00507e76
            add edx, 0x2c
            push edx
            call BrMatrix34Identity
            mov ecx, dword ptr [gProgram_state+0xbc]
            add esp, 4
            add ecx, 0x2c
            mov dword ptr [esp + 0x2c], 0xbd4ccccd
            mov dword ptr [esp + 0x30], 0xbd4ccccd
            mov dword ptr [esp + 0x34], 0xbd4ccccd
            mov dword ptr [esp + 0x38], 0x3d4ccccd
            mov dword ptr [esp + 0x3c], 0x3d4ccccd
            mov dword ptr [esp + 0x40], 0x3d4ccccd
            mov dword ptr [esp + 0x28], ecx
    L005078fb:
            push 0
            push 0x32
            lea edx, [esp + 0x4a8]
            lea ecx, [esp + 0x30]
            call FindFacesInBox
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fxch st(5)
            fadd st(0), st(0)
            mov edi, eax
            test edi, edi
            fstp dword ptr [esp + 0x2c]
            fxch st(3)
            fadd st(0), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fadd st(0), st(0)
            fxch st(3)
            fadd st(0), st(0)
            fxch st(4)
            fadd st(0), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
            je L005078fb
            or ebx, 0xffffffff
            xor esi, esi
            test edi, edi
            mov dword ptr [esp + 0x18], 0x7f7fffff
            jle L005079bf
            lea ebp, [esp + 0x4a0]
    L0050797b:
            mov ecx, dword ptr [gOur_pos]
            mov edx, ebp
            call DistanceFromFace
            fld dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fabs
            fxch st(1)
            fabs
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L005079b7
            mov edx, dword ptr [esp + 0x10]
            mov ebx, esi
            mov dword ptr [esp + 0x18], edx
    L005079b7:
            inc esi
            add ebp, 0x50
            cmp esi, edi
            jl L0050797b
    L005079bf:
            test ebx, ebx
            jl L00507e76
            mov edx, dword ptr [gLast_actor]
            mov esi, dword ptr [edx + 0x14]
            cmp byte ptr [esi], 0x26
            jne L00507a04
            mov al, byte ptr [esi + 1]
            cmp al, 0x30
            jl L00507a04
            cmp al, 0x39
            jg L00507a04
            mov ecx, dword ptr [edx + 0x18]
            fld dword ptr [ecx + 0x38]
            fcomp qword ptr [gDouble_0058b1e0]
            fnstsw ax
            test ah, 1
            je L00507a04
            fld dword ptr [ecx + 0x38]
            fsub qword ptr [gDouble_0058b1e0]
            fadd dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x18]
    L00507a04:
            fld dword ptr [esp + 0x18]
            lea eax, [ebx + ebx*4]
            mov ecx, 4
            shl eax, 4
            fld dword ptr [esp + eax + 0x4d4]
            fxch st(1)
            fchs
            fxch st(1)
            fmul st(0), st(1)
            lea esi, [esp + eax + 0x4d4]
            lea ebp, [esp + eax + 0x4d8]
            lea edi, [esp + eax + 0x4dc]
            mov eax, dword ptr [gOur_pos]
            _emit 0xd8
        _emit 0x00
            fstp dword ptr [edx + 0x50]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            mov edx, dword ptr [gOur_pos]
            mov eax, dword ptr [gLast_actor]
            fmul st(0), st(1)
            fadd dword ptr [edx + 4]
            fstp dword ptr [eax + 0x54]
            _emit 0xd9
        _emit 0x07
            mov edx, dword ptr [gOur_pos]
            mov eax, dword ptr [gLast_actor]
            fmul st(0), st(1)
            fadd dword ptr [edx + 8]
            fstp dword ptr [eax + 0x58]
            fstp st(0)
            call PDKeyDown
            test eax, eax
            jne L00507b3e
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [gOne_0058b1ec]
            fld dword ptr [gNegative_one]
            fxch st(1)
            mov dword ptr [esp + 0x10], eax
            fsubr dword ptr [esp + 0x10]
            fld dword ptr [gZero_0058b1c8]
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x1c]
            fcomp qword ptr [gDouble_0058b1f0]
            fnstsw ax
            test ah, 0x41
            jne L00507abe
            fstp st(0)
            fstp st(0)
            fld dword ptr [gZero_0058b1c8]
            fld dword ptr [gNegative_one]
    L00507abe:
            _emit 0xd9
        _emit 0x07
            fmul st(0), st(1)
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [esi + 4]
            mov dword ptr [esp + 0x84], eax
            fsub dword ptr [esp + 0x10]
            mov eax, dword ptr [gLast_actor]
            mov dword ptr [esp + 0x7c], ecx
            mov word ptr [esp + 0x6c], 4
            mov dword ptr [esp + 0x80], edx
            lea ecx, [eax + 0x50]
            add eax, 0x28
            fstp dword ptr [esp + 0x70]
            _emit 0xd9
        _emit 0x07
            fmul st(0), st(2)
            fchs
            fstp dword ptr [esp + 0x74]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fmul st(0), st(2)
            _emit 0xd9
        _emit 0x06
            fmul st(0), st(2)
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x78]
            mov edx, dword ptr [ecx]
            mov dword ptr [esp + 0x94], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [esp + 0x98], edx
            lea edx, [esp + 0x6c]
            mov ecx, dword ptr [ecx + 8]
            push edx
            fstp st(0)
            push eax
            mov dword ptr [esp + 0xa4], ecx
            fstp st(0)
            call BrTransformToTransform
            add esp, 8
    L00507b3e:
            mov ecx, dword ptr [gLast_actor]
            mov edi, dword ptr [esp + 0x20]
            mov dword ptr [gLast_actor_position_cache_actor], ecx
            mov ebx, dword ptr [esp + 0x14]
            lea eax, [ecx + 0x50]
            xor ebp, ebp
            cmp edi, ebp
            mov edx, dword ptr [eax]
            mov dword ptr [gLast_actor_position_cache], edx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [gLast_actor_position_cache+0x4], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [gLast_actor_position_cache+0x8], eax
            je L00507ba0
            cmp ebx, 0x42
            jl L00507b8b
            cmp ebx, 0x55
            jg L00507b8b
            xor edx, edx
            call SetSpinningPowerup
            mov ecx, dword ptr [gLast_actor]
    L00507b8b:
            cmp ebx, 0x56
            jl L00507ba0
            cmp ebx, 0x57
            jg L00507ba0
            call SetChangingPowerup
            mov ecx, dword ptr [gLast_actor]
    L00507ba0:
            cmp edi, ebp
            jne L00507bde
            mov esi, ecx
            mov eax, dword ptr [esi + 0x14]
            cmp eax, ebp
            je L00507bea
            cmp byte ptr [eax], 0x26
            je L00507bea
            lea ecx, [esp + 0x10]
            mov edx, offset FindHighestPowerupActorNumber
            push ecx
            mov ecx, dword ptr [gUniverse_actor]
            mov dword ptr [esp + 0x14], ebp
            call DRActorEnumRecurse
            lea edx, [esp + 0x10]
            mov ecx, esi
            push edx
            mov edx, offset DuplicatePowerupActorModel
            call DRActorEnumRecurse
            jmp L00507be4
    L00507bde:
            mov eax, dword ptr [ecx + 0x14]
            mov byte ptr [eax], 0x26
    L00507be4:
            mov ecx, dword ptr [gLast_actor]
    L00507bea:
            cmp edi, ebp
            jne L00507bf1
            or ebx, 0xffffffff
    L00507bf1:
            mov edi, dword ptr [gUniverse_actor]
            mov esi, ecx
            mov eax, dword ptr [esi + 0x14]
            cmp eax, ebp
            je L00507c38
            cmp byte ptr [eax], 0x40
            je L00507c38
            lea ecx, [esp + 0x10]
            mov edx, offset FindHighestSpecialActorNumber
            push ecx
            mov ecx, edi
            mov dword ptr [esp + 0x14], ebp
            call DRActorEnumRecurse
            mov ecx, esi
            mov dword ptr [gCurrent_dropped_actor_index], ebx
            mov edx, dword ptr [esp + 0x10]
            inc edx
            push edx
            mov edx, offset RenameSpecialActor
            call DRActorEnumRecurse
            mov ecx, dword ptr [gLast_actor]
    L00507c38:
            mov eax, dword ptr [gAdditional_actors]
            push ecx
            push eax
            call BrActorAdd
            or ecx, 0xffffffff
            mov edi, offset gAdditional_actor_path
            xor eax, eax
            add esp, 8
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
            mov ebp, ecx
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
            je L00507d87
            mov edi, dword ptr [gLast_actor]
            test edi, edi
            je L00507cf1
            mov edx, dword ptr [gProgram_state+0x1bfc]
            xor eax, eax
            test edx, edx
            jle L00507cf1
            mov ecx, offset gSpec_vol_actors
    L00507ce5:
            cmp dword ptr [ecx], edi
            je L00507cf4
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L00507ce5
    L00507cf1:
            or eax, 0xffffffff
    L00507cf4:
            test eax, eax
            jl L00507d80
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
    L00507d80:
            call SaveSpecialVolumes
            jmp L00507d8c
    L00507d87:
            call SaveAdditionalActors
    L00507d8c:
            mov byte ptr [ebx + gAdditional_actor_path], 0
            mov byte ptr [ebp + gAdditional_model_path], 0
            call FlushAllPedCaches
            mov eax, dword ptr [esp + 0x20]
            test eax, eax
            je L00507dd3
            mov ecx, dword ptr [esp + 0x14]
            call GetPowerupMessage
            push eax
            lea eax, [esp + 0xa4]
            push offset gDepth_effect_names+0x294
            push eax
            call sprintf
            add esp, 0xc
            lea ecx, [esp + 0xa0]
            push ecx
            jmp L00507e63
    L00507dd3:
            mov edi, offset gDepth_effect_names+0x288
            or ecx, 0xffffffff
            xor eax, eax
            lea ebx, [esp + 0x2a0]
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, dword ptr [gLast_actor]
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
            je L00507e35
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x2a0]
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
    L00507e35:
            lea eax, [esp + 0x2a0]
            jmp L00507e62
    L00507e3e:
            lea ecx, [esp + 0xa0]
            lea edx, [esp + 0x1a0]
            push ecx
            push offset gDepth_effect_names+0x278
            push edx
            call sprintf
            add esp, 0xc
            lea eax, [esp + 0x1a0]
    L00507e62:
            push eax
    L00507e63:
            push -2
            push 0x7d0
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
    L00507e76:
            mov eax, dword ptr [gSelected_actor_name]
            test eax, eax
            jne L00507e88
            mov ecx, dword ptr [esp + 0x24]
            call PFfclose
    L00507e88:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1430
            ret
    }
}
