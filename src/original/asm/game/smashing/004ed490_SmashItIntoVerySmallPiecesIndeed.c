/* Original assembly of SmashItIntoVerySmallPiecesIndeed. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ed490
void C2_NAKED C2_HOOK_FASTCALL SmashItIntoVerySmallPiecesIndeed(tPhysics_object* pObject, tSmashable_item_spec* pSpec, uintptr_t pArg3, tConnotations* pConnotations, tU32 pSeed, const br_vector3* pArg6, const br_vector3* pPoint, const br_vector3* pSound_position, br_actor* pActor, tU32 pTime, undefined4 pArg11, br_matrix34* pTransform, br_bounds3* pBounds, br_vector3* pPosition, float pDistance, const br_vector3* pArg16, int pFlag) {
    __asm {
            push ecx
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x14]
            push esi
            mov esi, ecx
            push edi
            mov eax, dword ptr [ebp]
            mov ebx, edx
            test eax, eax
            mov dword ptr [esp + 0x10], esi
            je L004ed4e8
            push 0x10000
            mov edx, 0x12000
            mov ecx, 0xe000
            call IRandomBetween
            mov edx, dword ptr [ebp]
            xor ecx, ecx
            push eax
            mov eax, dword ptr [esp + 0x34]
            push 0xff
            push 1
            push offset gZero_v__car
            push eax
            dec edx
            call IRandomBetween
            mov edx, dword ptr [ebp + eax*4 + 4]
            mov ecx, dword ptr [gXXX_outlet]
            call DRS3StartSound3D
    L004ed4e8:
            mov eax, dword ptr [esp + 0x50]
            test eax, eax
            jne L004ed5a9
            mov eax, dword ptr [ebp + 0x25c]
            lea edi, [ebp + 0x25c]
            test eax, eax
            je L004ed510
            mov ecx, dword ptr [esp + 0x30]
            push esi
            mov edx, edi
            call QueueNonCarCuboidActivation
    L004ed510:
            mov ecx, dword ptr [edi + 8]
            lea eax, [edi + 8]
            test ecx, ecx
            je L004ed52e
            mov ecx, dword ptr [esp + 0x48]
            mov edx, dword ptr [esp + 0x4c]
            push ecx
            push edx
            push eax
            mov edx, esi
            mov ecx, ebx
            call FUN_004edbe0
    L004ed52e:
            mov edx, dword ptr [edi + 0x18]
            test edx, edx
            je L004ed5a9
            test esi, esi
            je L004ed5a9
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L004ed5a9
            cmp byte ptr [esi + 0x238], 1
            jne L004ed5a9
            cmp dword ptr [eax + 0xc], 8
            jne L004ed5a9
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x58]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [ecx + 4]
            fxch st(1)
            fsub dword ptr [ecx + 8]
            fld dword ptr [eax + 0x50]
            _emit 0xd8
        _emit 0x21
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fcomp qword ptr [gDouble_0058af28]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004ed5a9
            push 0
            mov ecx, esi
            call FUN_004f1030
    L004ed5a9:
            mov eax, dword ptr [ebp + 0x10]
            xor edi, edi
            test eax, eax
            jle L004ed61a
            mov ebx, dword ptr [esp + 0x44]
            add esi, 0xb0
            mov dword ptr [esp + 0x1c], esi
            lea esi, [ebp + 0x14]
    L004ed5c3:
            mov eax, dword ptr [esp + 0x50]
            mov ecx, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x48]
            push eax
            mov eax, dword ptr [esp + 0x44]
            push ecx
            mov ecx, dword ptr [esp + 0x44]
            push edx
            mov edx, dword ptr [esp + 0x44]
            push ebx
            push eax
            mov eax, dword ptr [esp + 0x48]
            push ecx
            mov ecx, dword ptr [esp + 0x48]
            push edx
            mov edx, dword ptr [esp + 0x48]
            push eax
            mov eax, dword ptr [esp + 0x48]
            push ecx
            mov ecx, dword ptr [esp + 0x48]
            push edx
            mov edx, dword ptr [esp + 0x48]
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x48]
            push edx
            mov edx, esi
            call WorkerShrapnelShower
            mov eax, dword ptr [ebp + 0x10]
            inc edi
            add esi, 0x58
            cmp edi, eax
            jl L004ed5c3
            mov esi, dword ptr [esp + 0x10]
    L004ed61a:
            mov eax, dword ptr [esp + 0x50]
            test eax, eax
            jne L004ed756
            test esi, esi
            je L004ed63d
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L004ed63d
            cmp byte ptr [esi + 0x238], 1
            je L004ed63f
    L004ed63d:
            xor eax, eax
    L004ed63f:
            test eax, eax
            je L004ed663
            mov ecx, dword ptr [ebp + 0x278]
            cmp ecx, 2
            je L004ed65d
            cmp ecx, 1
            jne L004ed663
            mov ecx, dword ptr [ebp + 0x28c]
            test ecx, ecx
            jne L004ed663
    L004ed65d:
            cmp dword ptr [eax + 0xc], 8
            je L004ed670
    L004ed663:
            cmp dword ptr [ebp + 0x278], 3
            jne L004ed756
    L004ed670:
            fld dword ptr [ebp + 0x27c]
            fcomp dword ptr [gFloat_0058aec0]
            mov dword ptr [ebp + 0x28c], 1
            fnstsw ax
            test ah, 0x41
            jne L004ed6a1
            fld dword ptr [ebp + 0x27c]
            call _ftol
            mov ecx, eax
            call EarnCredits
            jmp L004ed6ce
    L004ed6a1:
            fld dword ptr [esp + 0x48]
            fmul dword ptr [ebp + 0x27c]
            fchs
            fcom dword ptr [gFloat_0058af30]
            fnstsw ax
            test ah, 1
            jne L004ed6c2
            fstp st(0)
            fld dword ptr [gFloat_0058af30]
    L004ed6c2:
            call _ftol
            mov ecx, eax
            call EarnCredits100
    L004ed6ce:
            fld dword ptr [ebp + 0x280]
            fcomp dword ptr [gFloat_0058aec0]
            fnstsw ax
            test ah, 0x41
            jne L004ed6f5
            fld dword ptr [ebp + 0x280]
            call _ftol
            mov ecx, eax
            call AwardTime
            jmp L004ed722
    L004ed6f5:
            fld dword ptr [esp + 0x48]
            fmul dword ptr [ebp + 0x280]
            fchs
            fcom dword ptr [gFloat_0058af34]
            fnstsw ax
            test ah, 1
            jne L004ed716
            fstp st(0)
            fld dword ptr [gFloat_0058af34]
    L004ed716:
            call _ftol
            mov ecx, eax
            call AwardTime5
    L004ed722:
            mov ecx, dword ptr [ebp + 0x284]
            test ecx, ecx
            je L004ed747
            push 0
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0xbb8
            call NewTextHeadupSlot2
    L004ed747:
            mov ecx, dword ptr [ebp + 0x288]
            test ecx, ecx
            je L004ed756
            call DoFancyHeadup
    L004ed756:
            mov eax, dword ptr [gYon_squared]
            lea esi, [ebp + 0x224]
            mov dword ptr [esp + 0x48], eax
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L004ed785
            mov ecx, dword ptr [esp + 0x48]
            mov edi, dword ptr [esp + 0x30]
            push ecx
            lea ecx, [edi + 0x50]
            call PointOutOfSight
            test eax, eax
            jne L004ed79e
            jmp L004ed789
    L004ed785:
            mov edi, dword ptr [esp + 0x30]
    L004ed789:
            cmp dword ptr [esi], 0
            je L004ed79e
            mov edx, dword ptr [esp + 0x40]
            push 0
            push edx
            mov edx, edi
            mov ecx, esi
            call Explode
    L004ed79e:
            mov eax, dword ptr [esi + 0x30]
            test eax, eax
            je L004ed7e2
            mov eax, dword ptr [esi + 0x34]
            mov ecx, dword ptr [esi + 0x30]
            mov edx, dword ptr [esi + 0x24]
            push eax
            mov eax, dword ptr [esi + 0x20]
            push ecx
            mov ecx, dword ptr [esi + 0x2c]
            push edx
            mov edx, dword ptr [esi + 0x28]
            push eax
            mov eax, dword ptr [esi + 0x1c]
            push ecx
            mov ecx, dword ptr [esi + 0x18]
            push edx
            mov edx, dword ptr [esi + 0x14]
            push eax
            mov eax, dword ptr [esi + 0x10]
            push ecx
            mov ecx, dword ptr [esi + 0xc]
            push edx
            mov edx, dword ptr [esi + 8]
            push eax
            mov eax, dword ptr [edi + 0x18]
            push ecx
            push edx
            push eax
            mov edx, edi
            xor ecx, ecx
            call QueueOilSpill2
    L004ed7e2:
            mov al, byte ptr [ebp + 0x290]
            xor edi, edi
            test al, al
            lea esi, [ebp + 0x292]
            jbe L004ed827
    L004ed7f4:
            movsx edx, word ptr [esi]
            cmp edx, 0x270f
            je L004ed80c
            xor ecx, ecx
            mov cx, word ptr [esi + 2]
            call AccumulateRuntimeVariable
            jmp L004ed817
    L004ed80c:
            xor ecx, ecx
            mov cx, word ptr [esi + 2]
            call ToggleRuntimeVariable
    L004ed817:
            xor ecx, ecx
            inc edi
            mov cl, byte ptr [ebp + 0x290]
            add esi, 4
            cmp edi, ecx
            jl L004ed7f4
    L004ed827:
            mov eax, dword ptr [gCurrent_race+0x98]
            cmp dword ptr [eax + 0x210], 4
            jl L004ed858
            mov ecx, dword ptr [eax + 0x214]
            call GetRuntimeVariable
            mov edx, dword ptr [gCurrent_race+0x98]
            cmp eax, dword ptr [edx + 0x218]
            jl L004ed858
            mov ecx, 3
            call RaceCompleted
    L004ed858:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret 0x3c
    }
}
