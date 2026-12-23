/* Original assembly of QueueNonCarCuboidActivation. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ed860
void C2_NAKED C2_HOOK_FASTCALL QueueNonCarCuboidActivation(br_actor* pActor, tNon_car_cuboid_activations* pActivations, void* pContext) {
    __asm {
            sub esp, 0x154
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            mov dword ptr [esp + 0x28], edi
            call GetTotalTime
            test esi, esi
            mov dword ptr [esp + 0x2c], eax
            je L004ed894
            mov eax, dword ptr [esi + 0x14]
            test eax, eax
            je L004ed894
            cmp byte ptr [eax], 0x26
            jne L004ed894
            add esi, 0x2c
            mov dword ptr [esp + 0x10], esi
            jmp L004ed8a6
    L004ed894:
            mov eax, dword ptr [esp + 0x168]
            add eax, 0x8c
            mov dword ptr [esp + 0x10], eax
            mov esi, eax
    L004ed8a6:
            mov eax, dword ptr [edi]
            mov ebx, dword ptr [edi + 4]
            test eax, eax
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x14], ebx
            jle L004edb07
            add ebx, 0xc
            jmp L004ed8c8
    L004ed8c4:
            mov esi, dword ptr [esp + 0x10]
    L004ed8c8:
            mov byte ptr [esp + 0x51], 0
            mov eax, dword ptr [ebx - 8]
            cmp eax, 1
            jne L004ed8e4
            mov ecx, 6
            mov esi, ebx
            lea edi, [esp + 0x34]
            rep movsd
            jmp L004ed92a
    L004ed8e4:
            push esi
            lea ecx, [esp + 0x38]
            push ebx
            push ecx
            call BrMatrix34ApplyP
            add esp, 0xc
            lea edx, [ebx + 0xc]
            lea eax, [esp + 0x40]
            push esi
            push edx
            push eax
            call BrMatrix34ApplyP
            add esp, 0xc
            lea ecx, [esp + 0x40]
            mov edx, 3
    L004ed90e:
            fld dword ptr [ecx - 0xc]
            _emit 0xd8
        _emit 0x19
            fnstsw ax
            test ah, 0x41
            jne L004ed924
            fld dword ptr [ecx - 0xc]
            mov eax, dword ptr [ecx]
            mov dword ptr [ecx - 0xc], eax
            _emit 0xd9
        _emit 0x19
    L004ed924:
            add ecx, 4
            dec edx
            jne L004ed90e
    L004ed92a:
            mov eax, dword ptr [esp + 0x3c]
            lea ecx, [esp + 0x34]
            mov dword ptr [esp + 0x4c], ecx
            mov dl, byte ptr [ebx - 4]
            mov ecx, dword ptr [esp + 0x34]
            push offset gProgram_state+0x1ba0
            push eax
            mov byte ptr [esp + 0x58], dl
            push ecx
            lea edx, [esp + 0x3c]
            lea ecx, [esp + 0x30]
            call XZToColumnXZ
            lea ecx, [esp + 0x1c]
            mov edx, dword ptr [esp + 0x48]
            mov eax, dword ptr [esp + 0x40]
            push offset gProgram_state+0x1ba0
            push edx
            push eax
            lea edx, [esp + 0x24]
            call XZToColumnXZ
            mov ebp, dword ptr [esp + 0x24]
            mov ecx, dword ptr [esp + 0x1c]
            and ebp, 0xff
            and ecx, 0xff
            cmp ebp, ecx
            jg L004ed9ed
            lea edi, [ebp + ebp*2]
            shl edi, 2
    L004ed990:
            mov esi, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x18]
            and esi, 0xff
            and edx, 0xff
            cmp esi, edx
            jg L004ed9db
    L004ed9a8:
            mov eax, dword ptr [gProgram_state+0x1bb8]
            mov ecx, dword ptr [eax + esi*4]
            lea eax, [ecx + edi]
            mov ecx, dword ptr [ecx + edi]
            test ecx, ecx
            je L004ed9cd
            lea edx, [esp + 0x4c]
            push edx
            mov edx, offset FUN_004edb20
            call DRActorEnumRecurse
            test eax, eax
            jne L004ed9db
    L004ed9cd:
            mov eax, dword ptr [esp + 0x18]
            inc esi
            and eax, 0xff
            cmp esi, eax
            jle L004ed9a8
    L004ed9db:
            mov ecx, dword ptr [esp + 0x1c]
            inc ebp
            and ecx, 0xff
            add edi, 0xc
            cmp ebp, ecx
            jle L004ed990
    L004ed9ed:
            mov edx, dword ptr [esp + 0x168]
            xor edi, edi
            add edx, 0x68
            mov eax, dword ptr [edx]
            mov dword ptr [esp + 0xa4], eax
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edx + 4]
            add eax, 0x24
            mov dword ptr [esp + 0xa8], ecx
            mov edx, dword ptr [edx + 8]
            mov ecx, dword ptr [eax]
            mov dword ptr [esp + 0xac], edx
            mov dword ptr [esp + 0xb0], ecx
            mov edx, dword ptr [eax + 4]
            lea ecx, [ebx + 0x18]
            mov dword ptr [esp + 0xb4], edx
            mov dword ptr [esp + 0xbc], ecx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esp + 0xb8], eax
            movsx eax, byte ptr [esp + 0x51]
            test eax, eax
            mov dword ptr [esp + 0xc0], eax
            jle L004eda93
            lea esi, [esp + 0xc8]
            lea ebp, [esp + 0x54]
    L004eda5f:
            mov edx, dword ptr [ebp]
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [esi - 4], edx
            xor edx, edx
            mov dx, word ptr [ebx - 0xa]
            xor ecx, ecx
            mov cx, word ptr [eax]
            call IRandomBetween
            mov ecx, dword ptr [esp + 0x2c]
            add ebp, 4
            add eax, ecx
            inc edi
            mov dword ptr [esi], eax
            mov eax, dword ptr [esp + 0xc0]
            add esi, 8
            cmp edi, eax
            jl L004eda5f
    L004eda93:
            xor ecx, ecx
            mov eax, offset gSmash_explosions+0x4
    L004eda9a:
            cmp dword ptr [eax], 0
            je L004edaae
            add eax, 0xc8
            inc ecx
            cmp eax, offset gPowerup_respawn_smashable+0x4
            jl L004eda9a
            jmp L004edae2
    L004edaae:
            lea eax, [ecx + ecx*4]
            mov ecx, dword ptr [esp + 0x168]
            lea esi, [esp + 0xa4]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov dword ptr [eax + gSmash_explosions], 0
            mov dword ptr [eax + gSmash_explosions+0x4], ecx
            mov ecx, 0x30
            lea edi, [eax + gSmash_explosions+0x8]
            rep movsd
    L004edae2:
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x20]
            mov esi, dword ptr [esp + 0x14]
            inc eax
            mov ecx, dword ptr [edx]
            add esi, 0x40
            add ebx, 0x40
            cmp eax, ecx
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x14], esi
            jl L004ed8c4
    L004edb07:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x154
            ret 4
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
