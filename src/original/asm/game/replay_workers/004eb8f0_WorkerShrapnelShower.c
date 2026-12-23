/* Original assembly of WorkerShrapnelShower. replay_workers.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004eb8f0
void C2_NAKED C2_HOOK_FASTCALL WorkerShrapnelShower(uintptr_t pOwner, int* pShrapnel_spec, tU32 pSeed, br_vector3* pArg4, br_vector3* pArg5, br_vector3* pArg6, br_actor* pArg7, int pTime, undefined4 pArg9, br_matrix34* pTransform, void* pFragment_owner, br_vector3* pPosition, float pDistance, br_vector3* pArg14, undefined4 pArg15) {
    __asm {
            sub esp, 0xc8
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov ebp, ecx
            mov edx, dword ptr [gPed_676914]
            mov dword ptr [esp + 0x1c], ebp
            test edx, edx
            je L004ec153
            mov eax, dword ptr [esp + 0xf8]
            lea ecx, [esp + 0x38]
            push eax
            push ecx
            call BrMatrix34Copy
            mov edx, dword ptr [gPed_676914]
            add esp, 8
    L004eb92b:
            mov ecx, dword ptr [gINT_006a3334]
    L004eb931:
            mov eax, dword ptr [edi]
            mov ebx, dword ptr [esp + 0xf0]
            cmp eax, 3
            ja L004ec079
            jmp dword ptr [eax*4 + 0x4ec35c]
            mov ecx, dword ptr [gYon_squared]
            test edx, edx
            mov dword ptr [esp + 0x10], ecx
            jne L004eb96f
            mov edx, ecx
            mov ecx, dword ptr [esp + 0xe8]
            push edx
            call PointOutOfSight
            test eax, eax
            jne L004ec079
    L004eb96f:
            mov eax, dword ptr [esp + 0x100]
            test eax, eax
            jne L004eb97f
            mov eax, offset gVector3_00661678
    L004eb97f:
            fld dword ptr [esp + 0x104]
            fsqrt
            mov edx, dword ptr [edi + 0x38]
            lea ecx, [edi + 0x3c]
            push ecx
            push edx
            push ecx
            mov ecx, dword ptr [esp + 0xf4]
            mov edx, offset gZero_vector__smash
            fmul dword ptr [gFloat_0058aee0]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push eax
            call FUN_004f8b50
            jmp L004ec079
            mov eax, dword ptr [gYon_squared]
            test edx, edx
            mov dword ptr [esp + 0x10], eax
            jne L004eb9d5
            mov ecx, eax
            push ecx
            mov ecx, dword ptr [esp + 0xec]
            call PointOutOfSight
            test eax, eax
            jne L004ec079
    L004eb9d5:
            test ebp, ebp
            je L004eb9de
            mov esi, dword ptr [ebp + 0x70]
            jmp L004eb9e0
    L004eb9de:
            xor esi, esi
    L004eb9e0:
            test ebp, ebp
            je L004eb9e9
            mov edx, dword ptr [ebp + 0x6c]
            jmp L004eb9eb
    L004eb9e9:
            xor edx, edx
    L004eb9eb:
            test ebp, ebp
            je L004eb9f4
            mov ecx, dword ptr [ebp + 0x78]
            jmp L004eb9f6
    L004eb9f4:
            xor ecx, ecx
    L004eb9f6:
            test ebp, ebp
            je L004eb9ff
            mov eax, dword ptr [ebp + 0x74]
            jmp L004eba01
    L004eb9ff:
            xor eax, eax
    L004eba01:
            mov ebp, dword ptr [esp + 0xf8]
            push ebp
            mov ebp, dword ptr [esp + 0xf8]
            push ebp
            lea ebp, [edi + 0x20]
            push ebp
            lea ebp, [edi + 4]
            push ebp
            mov ebp, dword ptr [edi + 0x3c]
            push ebp
            mov ebp, dword ptr [edi + 0x40]
            push ebp
            mov ebp, dword ptr [edi + 0x38]
            push ebp
            push esi
            push edx
            mov edx, dword ptr [esp + 0x110]
            push ecx
            mov ecx, dword ptr [esp + 0x104]
            push eax
            push ebx
            push edx
            mov edx, dword ptr [esp + 0x114]
            call CreateSmashedGlassFragments
            jmp L004ec075
            mov eax, dword ptr [gYon_squared]
            test edx, edx
            mov dword ptr [esp + 0x10], eax
            jne L004eba74
            mov ecx, eax
            push ecx
            mov ecx, dword ptr [esp + 0xec]
            call PointOutOfSight
            test eax, eax
            jne L004ec079
            mov ecx, dword ptr [gINT_006a3334]
    L004eba74:
            neg ecx
            sbb ecx, ecx
            lea edx, [esp + 0x38]
            and ecx, edx
            mov ebp, ecx
            mov dword ptr [esp + 0x10], ebp
            call rand
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [esp + 0xdc]
            push eax
            call srand
            mov ecx, dword ptr [edi + 0x38]
            add esp, 4
            xor edx, edx
            test ecx, ecx
            setl dl
            mov esi, edx
            test esi, esi
            mov dword ptr [esp + 0x34], esi
            je L004ebab6
            mov eax, dword ptr [edi + 0x40]
            jmp L004ebabe
    L004ebab6:
            mov edx, dword ptr [edi + 0x3c]
            call IRandomBetween
    L004ebabe:
            test ebp, ebp
            mov dword ptr [esp + 0x18], eax
            je L004ebc18
            fld dword ptr [edi + 0x44]
            fcomp dword ptr [gFloat_0058aec0]
            fnstsw ax
            test ah, 0x40
            jne L004ebc18
            fld dword ptr [edi + 0x48]
            fcomp dword ptr [gFloat_0058aec0]
            fnstsw ax
            test ah, 0x40
            jne L004ebc18
            fld dword ptr [gMatrix34_006b78a0+0x10]
            fld dword ptr [gMatrix34_006b78a0+0xc]
            fsub dword ptr [gMatrix34_006b78a0]
            fxch st(1)
            fsub dword ptr [gMatrix34_006b78a0+0x4]
            fld dword ptr [gMatrix34_006b78a0+0x14]
            fsub dword ptr [gMatrix34_006b78a0+0x8]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [gMatrix34_006b78a0+0x18]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [gMatrix34_006b78a0+0x1c]
            fxch st(5)
            fst dword ptr [esp + 0x28]
            fxch st(3)
            fsub dword ptr [gMatrix34_006b78a0]
            fxch st(5)
            fsub dword ptr [gMatrix34_006b78a0+0x4]
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [gMatrix34_006b78a0+0x20]
            fxch st(6)
            fst dword ptr [esp + 0x20]
            fxch st(4)
            fst dword ptr [esp + 0x24]
            fxch st(6)
            fsub dword ptr [gMatrix34_006b78a0+0x8]
            fst dword ptr [esp + 0x28]
            fxch st(2)
            faddp st(3), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            faddp st(2), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fsqrt
            fxch st(1)
            faddp st(2), st(0)
            fst dword ptr [esp + 0x10]
            fst dword ptr [esp + 0x10]
            fcomp qword ptr [gDouble_0058aee8]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            faddp st(2), st(0)
            fxch st(1)
            fnstsw ax
            fsqrt
            test ah, 1
            fstp st(1)
            fstp dword ptr [esp + 0x14]
            jne L004ec075
            fld dword ptr [esp + 0x14]
            fcomp qword ptr [gDouble_0058aee8]
            fnstsw ax
            test ah, 1
            jne L004ec075
            fld dword ptr [esp + 0x14]
            fdiv dword ptr [edi + 0x48]
            push 0x3f800000
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esp + 0x18]
            fdiv dword ptr [edi + 0x44]
            push ecx
            lea ecx, [esp + 0x84]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            call BrMatrix34Scale
            add esp, 0x10
            lea edx, [esp + 0x78]
            lea eax, [esp + 0xa8]
            push ebp
            push edx
            push eax
            call BrMatrix34Mul
            lea ecx, [esp + 0xb4]
            add esp, 0xc
            mov dword ptr [esp + 0x10], ecx
    L004ebc18:
            mov eax, dword ptr [esp + 0x18]
            xor ebp, ebp
            test eax, eax
            jle L004ebd04
            jmp L004ebc2c
    L004ebc28:
            mov esi, dword ptr [esp + 0x34]
    L004ebc2c:
            test esi, esi
            je L004ebc3c
            mov edx, dword ptr [edi + 0x4c]
            mov eax, dword ptr [edx + ebp*4]
            mov dword ptr [esp + 0x14], eax
            jmp L004ebc51
    L004ebc3c:
            mov edx, dword ptr [edi + 0x40]
            xor ecx, ecx
            dec edx
            call IRandomBetween
            mov ecx, dword ptr [edi + 0x4c]
            mov edx, dword ptr [ecx + eax*4]
            mov dword ptr [esp + 0x14], edx
    L004ebc51:
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0xf4]
            push 4
            mov ecx, dword ptr [eax + 0x18]
            call FindShrapnelFragment
            mov esi, eax
            test esi, esi
            je L004ebd04
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0xfc]
            mov eax, dword ptr [esp + 0xec]
            push ecx
            mov ecx, dword ptr [esp + 0xec]
            push edx
            mov edx, dword ptr [esp + 0xec]
            push eax
            mov eax, dword ptr [esp + 0x20]
            push ecx
            mov ecx, dword ptr [esi]
            push edx
            push eax
            lea edx, [edi + 0x28]
            call PositionFragment
            mov ecx, dword ptr [esi]
            fstp dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x108]
            mov eax, dword ptr [esp + 0x14]
            add ecx, 0x50
            push ecx
            push edx
            push offset gZero_vector__smash
            lea ecx, [esi + 0x28]
            push eax
            lea edx, [esi + 0x1c]
            push ecx
            push edx
            mov edx, dword ptr [esp + 0xf8]
            lea ecx, [edi + 4]
            call ApplyInitialMovement
            mov dword ptr [esi + 0xc], ebx
            mov dword ptr [esi + 0x14], ebx
            mov ecx, dword ptr [edi + 0x24]
            mov eax, ebx
            add eax, ecx
            mov dword ptr [esi + 8], eax
            mov edx, dword ptr [edi + 0x24]
            mov ecx, dword ptr [edi + 0x20]
            call IRandomBetween
            add eax, ebx
            inc ebp
            mov dword ptr [esi + 0x10], eax
            mov eax, dword ptr [esp + 0x18]
            cmp ebp, eax
            jl L004ebc28
    L004ebd04:
            mov ecx, dword ptr [esp + 0x30]
            push ecx
            call srand
            add esp, 4
            jmp L004ec075
            mov eax, dword ptr [gNet_mode]
            lea edx, [esp + 0x38]
            neg ecx
            sbb ecx, ecx
            xor esi, esi
            and ecx, edx
            cmp eax, 3
            mov dword ptr [esp + 0x34], ecx
            mov dword ptr [esp + 0x18], esi
            jne L004ebd41
            mov eax, dword ptr [gINT_006a8294]
            test eax, eax
            je L004ec079
    L004ebd41:
            mov ecx, dword ptr [edi + 0x38]
            xor eax, eax
            test ecx, ecx
            setl al
            test eax, eax
            mov dword ptr [esp + 0x30], eax
            je L004ebd58
            mov eax, dword ptr [edi + 0x40]
            jmp L004ebd60
    L004ebd58:
            mov edx, dword ptr [edi + 0x3c]
            call IRandomBetween
    L004ebd60:
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], 0
            jle L004ec079
    L004ebd74:
            call rand
            mov ecx, dword ptr [gMax_count_non_cars]
            mov ebp, eax
            mov eax, dword ptr [gProgram_state+0x1bbc]
            mov dword ptr [esp + 0x68], ebp
            cmp eax, ecx
            jge L004ec075
            cmp dword ptr [gNet_mode], 2
            jne L004ebdb8
            xor edx, edx
            mov cl, 0x22
            call NetBuildGuaranteedMessage
            mov esi, eax
            mov dword ptr [esp + 0x18], esi
            mov dword ptr [esi + 0x1c], ebp
            mov cx, word ptr [gProgram_state+0x1bbc]
            mov word ptr [esi + 0x20], cx
    L004ebdb8:
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            je L004ebdcc
            mov edx, dword ptr [edi + 0x44]
            mov eax, dword ptr [esp + 0x14]
            mov eax, dword ptr [edx + eax*4]
            jmp L004ebddd
    L004ebdcc:
            mov edx, dword ptr [edi + 0x40]
            xor ecx, ecx
            dec edx
            call IRandomBetween
            mov ecx, dword ptr [edi + 0x44]
            mov eax, dword ptr [ecx + eax*4]
    L004ebddd:
            cmp dword ptr [gNet_mode], 2
            jne L004ebdf1
            mov edx, dword ptr [eax + 0x14]
            mov cx, word ptr [edx + 1]
            mov word ptr [esi + 0x22], cx
    L004ebdf1:
            mov ecx, eax
            call CloneActor
            mov edx, dword ptr [gProgram_state+0x1bbc]
            mov esi, eax
            push edx
            push offset gMatchString_00660084
            mov eax, dword ptr [esi + 0x14]
            add eax, 4
            push eax
            call sprintf
            mov ecx, dword ptr [gProgram_state+0x1bbc]
            mov edx, dword ptr [gProgram_state+0x1bc0]
            add esp, 0xc
            mov dword ptr [edx + ecx*4], esi
            mov eax, dword ptr [gProgram_state+0x1bbc]
            inc eax
            push esi
            mov dword ptr [gProgram_state+0x1bbc], eax
            mov eax, dword ptr [gDont_render_actor]
            push eax
            call BrActorAdd
            mov ecx, dword ptr [esp + 0x3c]
            mov edx, dword ptr [esp + 0x104]
            mov eax, dword ptr [esp + 0xf4]
            add esp, 8
            push ecx
            mov ecx, dword ptr [esp + 0xec]
            push edx
            mov edx, dword ptr [esp + 0xec]
            push eax
            push ecx
            push edx
            push esi
            lea edx, [edi + 0x28]
            mov ecx, esi
            call PositionFragment
            mov eax, dword ptr [esi + 0x5c]
            fstp dword ptr [esp + 0x2c]
            test eax, eax
            jne L004ec058
            mov ecx, esi
            call DoPullActorFromWorld
            mov ebp, eax
            test ebp, ebp
            je L004ec058
            call rand
            mov ecx, dword ptr [esp + 0x2c]
            lea edx, [esi + 0x50]
            push edx
            mov edx, dword ptr [esp + 0x10c]
            push edx
            push offset gZero_vector__smash
            lea edx, [esp + 0x78]
            push ecx
            lea ebx, [esp + 0x30]
            push edx
            mov edx, dword ptr [esp + 0xf4]
            lea ecx, [edi + 4]
            push ebx
            mov dword ptr [esp + 0x44], eax
            call ApplyInitialMovement
            fld dword ptr [esp + 0x20]
            fmul qword ptr [gDouble_0058aeb8]
            mov ecx, dword ptr [ebp + 8]
            mov eax, dword ptr [esp + 0x68]
            push eax
            fstp dword ptr [ecx + 0x68]
            fld dword ptr [esp + 0x28]
            fmul qword ptr [gDouble_0058aeb8]
            mov edx, dword ptr [ebp + 8]
            fstp dword ptr [edx + 0x6c]
            fld dword ptr [esp + 0x2c]
            fmul qword ptr [gDouble_0058aeb8]
            mov eax, dword ptr [ebp + 8]
            fstp dword ptr [eax + 0x70]
            fld dword ptr [esp + 0x70]
            fmul qword ptr [gDouble_0058aef0]
            mov ecx, dword ptr [ebp + 8]
            fstp dword ptr [ecx + 0x74]
            fld dword ptr [esp + 0x74]
            fmul qword ptr [gDouble_0058aef0]
            mov edx, dword ptr [ebp + 8]
            fstp dword ptr [edx + 0x78]
            fld dword ptr [esp + 0x78]
            fmul qword ptr [gDouble_0058aef0]
            mov eax, dword ptr [ebp + 8]
            fstp dword ptr [eax + 0x7c]
            mov ecx, dword ptr [ebp + 8]
            mov byte ptr [ecx + 0xec], 0
            call srand
            mov ecx, dword ptr [edi + 0x48]
            add esp, 4
            call PercentageChance
            test eax, eax
            je L004ebf91
            mov eax, dword ptr [edi + 0x4c]
            xor ebx, ebx
            test eax, eax
            jle L004ebf91
    L004ebf52:
            mov edx, dword ptr [esi + 0x18]
            push 0x989680
            mov eax, dword ptr [edx + 0x4c]
            xor edx, edx
            mov ecx, dword ptr [eax + 0x18]
            mov dx, word ptr [ecx + 0x1e]
            xor ecx, ecx
            call IRandomBetween
            mov edx, dword ptr [edi + 0x54]
            mov ecx, dword ptr [edi + 0x50]
            push eax
            call IRandomBetween
            mov edx, esi
            mov ecx, 2
            push eax
            push 0
            push ebp
            call CreateSmokeColumn2
            mov eax, dword ptr [edi + 0x4c]
            inc ebx
            cmp ebx, eax
            jl L004ebf52
    L004ebf91:
            mov eax, dword ptr [gNet_mode]
            mov ebx, 2
            cmp eax, ebx
            jne L004ec005
            add esi, 0x2c
            push esi
            mov esi, dword ptr [esp + 0x1c]
            lea edx, [esi + 0x3c]
            push edx
            call BrMatrix34Copy
            mov eax, dword ptr [ebp + 8]
            add esp, 8
            mov ecx, dword ptr [eax + 0x68]
            mov dword ptr [esi + 0x24], ecx
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [edx + 0x6c]
            mov dword ptr [esi + 0x28], eax
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [ecx + 0x70]
            mov dword ptr [esi + 0x2c], edx
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [eax + 0x74]
            mov dword ptr [esi + 0x30], ecx
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [edx + 0x78]
            mov dword ptr [esi + 0x34], eax
            mov ecx, dword ptr [ebp + 8]
            lea eax, [esi + 0x6c]
            mov edx, dword ptr [ecx + 0x7c]
            mov dword ptr [esi + 0x38], edx
            mov ecx, dword ptr [edi + 0x48]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [edi + 0x4c]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [edi + 0x50]
            mov dword ptr [eax + 8], ecx
            mov edx, dword ptr [edi + 0x54]
            mov dword ptr [eax + 0xc], edx
            jmp L004ec009
    L004ec005:
            mov esi, dword ptr [esp + 0x18]
    L004ec009:
            mov eax, dword ptr [gProgram_state+0x1bbc]
            lea ecx, [eax - 1]
            call FUN_004c8940
            cmp dword ptr [gNet_mode], ebx
            jne L004ec02d
            mov ecx, dword ptr [gCurrent_net_game]
            push 0
            mov edx, esi
            call NetGuaranteedSendMessageToAllPlayers
    L004ec02d:
            mov ecx, dword ptr [esp + 0x2c]
            push ecx
            call srand
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x14]
            mov ebx, dword ptr [esp + 0xf4]
            add esp, 4
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L004ebd74
            jmp L004ec075
    L004ec058:
            push esi
            call BrActorRemove
            add esp, 4
            push esi
            call BrActorFree
            mov eax, dword ptr [gProgram_state+0x1bbc]
            add esp, 4
            dec eax
            mov dword ptr [gProgram_state+0x1bbc], eax
    L004ec075:
            mov ebp, dword ptr [esp + 0x1c]
    L004ec079:
            mov eax, dword ptr [edi]
            cmp eax, 2
            jne L004ec0d6
            mov edx, dword ptr [esp + 0x108]
            mov ecx, dword ptr [esp + 0xec]
            push offset gMatrix34_006b78a0
            lea eax, [esp + 0x3c]
            push edx
            mov edx, dword ptr [esp + 0x104]
            push eax
            mov eax, dword ptr [esp + 0xf4]
            push ecx
            mov ecx, dword ptr [esp + 0xf4]
            push edx
            mov edx, dword ptr [esp + 0x118]
            push edi
            push eax
            mov eax, dword ptr [esp + 0x11c]
            push ecx
            mov ecx, dword ptr [esp + 0x100]
            push edx
            mov edx, dword ptr [esp + 0x100]
            push eax
            push ecx
            push ebp
            push edx
            jmp L004ec132
    L004ec0d6:
            cmp eax, 1
            jne L004ec146
            mov eax, dword ptr [esp + 0x108]
            mov ecx, dword ptr [esp + 0xf8]
            mov edx, dword ptr [esp + 0xec]
            push offset gMatrix34_006b78a0
            push eax
            mov eax, dword ptr [esp + 0x104]
            push ecx
            mov ecx, dword ptr [esp + 0xf4]
            push edx
            mov edx, dword ptr [esp + 0xf4]
            push eax
            mov eax, dword ptr [esp + 0x118]
            push edi
            push ecx
            mov ecx, dword ptr [esp + 0x11c]
            push edx
            mov edx, dword ptr [esp + 0x100]
            push eax
            mov eax, dword ptr [esp + 0x100]
            push ecx
            push edx
            push ebp
            push eax
    L004ec132:
            mov ecx, dword ptr [esp + 0x128]
            mov edx, ebx
            call PipeSingleShrapnelShower
            inc dword ptr [gCount_shrapnel_shower_calls]
    L004ec146:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc8
            ret 0x34
    L004ec153:
            mov eax, dword ptr [edi]
            cmp eax, 2
            je L004ec163
            cmp eax, 3
            jne L004eb92b
    L004ec163:
            cmp dword ptr [edi + 0x28], 2
            jne L004eb92b
            mov ecx, dword ptr [gINT_006a3334]
            test ecx, ecx
            je L004eb931
            fld dword ptr [gMatrix34_006b78a0+0x10]
            fld dword ptr [gMatrix34_006b78a0+0xc]
            fsub dword ptr [gMatrix34_006b78a0]
            fxch st(1)
            fsub dword ptr [gMatrix34_006b78a0+0x4]
            fld dword ptr [gMatrix34_006b78a0+0x14]
            fsub dword ptr [gMatrix34_006b78a0+0x8]
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFloat_0058aec4]
            fnstsw ax
            test ah, 0x41
            jne L004ec1f4
            fdivr qword ptr [gDouble_0058aec8]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L004ec214
    L004ec1f4:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x38], 0x3f800000
            mov dword ptr [esp + 0x3c], 0
            mov dword ptr [esp + 0x40], 0
    L004ec214:
            fld dword ptr [gMatrix34_006b78a0+0x1c]
            fld dword ptr [gMatrix34_006b78a0+0x18]
            fsub dword ptr [gMatrix34_006b78a0]
            fxch st(1)
            fsub dword ptr [gMatrix34_006b78a0+0x4]
            fld dword ptr [gMatrix34_006b78a0+0x20]
            fsub dword ptr [gMatrix34_006b78a0+0x8]
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFloat_0058aec4]
            fnstsw ax
            test ah, 0x41
            jne L004ec28d
            fdivr qword ptr [gDouble_0058aec8]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x44]
            fxch st(1)
            fstp dword ptr [esp + 0x48]
            fstp dword ptr [esp + 0x4c]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L004ec2ad
    L004ec28d:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x44], 0x3f800000
            mov dword ptr [esp + 0x48], 0
            mov dword ptr [esp + 0x4c], 0
    L004ec2ad:
            fld dword ptr [gVector3_006a4688+0x4]
            fld dword ptr [gVector3_006a4688]
            fmul dword ptr [gVector3_006a4688]
            fld dword ptr [gVector3_006a4688+0x8]
            fxch st(2)
            fmul dword ptr [gVector3_006a4688+0x4]
            fxch st(2)
            fmul dword ptr [gVector3_006a4688+0x8]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFloat_0058aec4]
            fnstsw ax
            test ah, 0x41
            jne L004ec320
            fdivr qword ptr [gDouble_0058aec8]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [gVector3_006a4688]
            fxch st(1)
            fmul dword ptr [gVector3_006a4688+0x4]
            fxch st(2)
            fmul dword ptr [gVector3_006a4688+0x8]
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            fxch st(1)
            fstp dword ptr [esp + 0x54]
            fstp dword ptr [esp + 0x58]
            jmp L004ec33a
    L004ec320:
            fstp st(0)
            mov dword ptr [esp + 0x50], 0x3f800000
            mov dword ptr [esp + 0x54], 0
            mov dword ptr [esp + 0x58], 0
    L004ec33a:
            mov eax, dword ptr [gMatrix34_006b78a0+0xc]
            mov dword ptr [esp + 0x5c], eax
            mov eax, dword ptr [gMatrix34_006b78a0+0x10]
            mov dword ptr [esp + 0x60], eax
            mov eax, dword ptr [gMatrix34_006b78a0+0x14]
            mov dword ptr [esp + 0x64], eax
            jmp L004eb931
            mov edi, edi
            _emit 0x4a
            _emit 0xb9
            _emit 0x4e
            _emit 0x00
            _emit 0xb1
            _emit 0xb9
            _emit 0x4e
            _emit 0x00
            _emit 0x4a
            _emit 0xba
            _emit 0x4e
            _emit 0x00
            _emit 0x16
            _emit 0xbd
            _emit 0x4e
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
