/* Original assembly of ApplySmashTriggerEffect. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f4e20
float C2_NAKED C2_HOOK_FASTCALL ApplySmashTriggerEffect(tSmashable_item_spec* pSpec, tPhysics_object* pObject, br_actor* pActor, float pArg3, br_vector3* pArg4, br_vector3* pArg5, br_vector3* pArg6, int* pFlag, int pArg8) {
    __asm {
            sub esp, 0x64
            push ebp
            push esi
            mov esi, edx
            mov ebp, ecx
            mov dword ptr [esp + 8], esi
            mov dword ptr [esp + 0xc], 0xbf800000
            call GetTotalTime
            fld dword ptr [esp + 0x74]
            mov dword ptr [esp + 0x10], eax
            mov eax, dword ptr [esp + 0x84]
            mov dword ptr [gINT_006a3334], 0
            mov dword ptr [eax], 0
            fcomp dword ptr [ebp + 0x14]
            fnstsw ax
            test ah, 1
            je L004f4e71
            fld dword ptr [gFLOAT_0058af20]
            pop esi
            pop ebp
            add esp, 0x64
            ret 0x1c
    L004f4e71:
            fld dword ptr [esi + 0x1b4]
            fmul qword ptr [gDOUBLE_0058af40]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x1b8]
            fmul qword ptr [gDOUBLE_0058af40]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esi + 0x1bc]
            push edi
            mov edi, dword ptr [esp + 0x84]
            fmul qword ptr [gDOUBLE_0058af40]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [edi + 4]
            push ebx
            call _ftol
            fld dword ptr [edi + 8]
            mov esi, eax
            call _ftol
            fld dword ptr [edi]
            xor esi, eax
            call _ftol
            mov ebx, dword ptr [esp + 0x78]
            xor esi, eax
            mov dword ptr [esp + 0x1c], esi
            mov ecx, 6
            mov esi, dword ptr [ebx + 0x18]
            lea edi, [esp + 0x2c]
            add esi, 0x34
            rep movsd
            xor edi, edi
            mov dword ptr [gINT_006a3334], edi
            mov eax, dword ptr [ebp + 0xc]
            sub eax, edi
            mov dword ptr [esp + 0x78], edi
            je L004f505b
            sub eax, 3
            je L004f4fdb
            dec eax
            jne L004f5071
            mov edx, dword ptr [ebx + 0x18]
            mov eax, dword ptr [ebp + 0x2c0]
            cmp edx, eax
            je L004f4fb4
            push eax
            mov ecx, ebx
            mov dword ptr [esp + 0x7c], 1
            call PipeSingleSmashModelChange
            mov ecx, dword ptr [ebp + 0x2c0]
            mov dword ptr [ebx + 0x18], ecx
            mov ecx, dword ptr [ebp + 0x2c4]
            call PercentageChance
            test eax, eax
            je L004f4f90
            mov eax, dword ptr [ebp + 0x2c8]
            xor esi, esi
            cmp eax, edi
            jle L004f4f90
    L004f4f4c:
            mov edx, dword ptr [ebx + 0x18]
            push 0x989680
            mov eax, dword ptr [edx + 0x4c]
            xor edx, edx
            mov ecx, dword ptr [eax + 0x18]
            mov dx, word ptr [ecx + 0x1e]
            xor ecx, ecx
            call IRandomBetween
            mov edx, dword ptr [ebp + 0x2d0]
            mov ecx, dword ptr [ebp + 0x2cc]
            push eax
            call IRandomBetween
            mov edx, ebx
            xor ecx, ecx
            push eax
            push edi
            push edi
            call CreateSmokeColumn2
            mov eax, dword ptr [ebp + 0x2c8]
            inc esi
            cmp esi, eax
            jl L004f4f4c
    L004f4f90:
            mov esi, dword ptr [ebx + 8]
            cmp esi, edi
            je L004f4fac
    L004f4f97:
            mov edx, dword ptr [esi + 0x18]
            push edi
            mov ecx, esi
            call PipeSingleSmashModelChange
            mov byte ptr [esi + 0x20], 1
            mov esi, dword ptr [esi]
            cmp esi, edi
            jne L004f4f97
    L004f4fac:
            lea ecx, [ebx + 0x50]
            call AddChangedPoint
    L004f4fb4:
            mov edx, dword ptr [gFace_num__car]
            mov eax, dword ptr [esp + 0x10]
            add edx, -2
            mov word ptr [eax + 0x178], dx
            mov word ptr [eax + 0x176], di
            mov word ptr [eax + 0x174], di
            jmp L004f5071
    L004f4fdb:
            cmp byte ptr [ebx + 0x20], 1
            je L004f5037
            mov edx, dword ptr [ebx + 0x18]
            push edi
            mov ecx, ebx
            mov dword ptr [esp + 0x7c], 1
            mov byte ptr [ebx + 0x20], 1
            call PipeSingleSmashModelChange
            cmp ebx, edi
            je L004f5037
            mov eax, dword ptr [ebx + 0x14]
            cmp eax, edi
            je L004f5037
            cmp byte ptr [eax], 0x26
            jne L004f5037
            movsx ecx, byte ptr [eax + 2]
            movsx eax, byte ptr [eax + 1]
            lea edx, [eax + eax*4]
            lea eax, [ecx + edx*2]
            cmp dword ptr [eax*4 + gSmashable_triggers_by_identifier], edi
            je L004f5037
            mov eax, dword ptr [esp + 0x10]
            cmp ebx, dword ptr [eax]
            jne L004f503b
            mov ecx, 0xc47a0000
            mov dword ptr [ebx + 0x54], ecx
            mov dword ptr [eax + 0xb4], ecx
            jmp L004f503b
    L004f5037:
            mov eax, dword ptr [esp + 0x10]
    L004f503b:
            mov ecx, dword ptr [gFace_num__car]
            mov word ptr [eax + 0x176], di
            add ecx, -2
            mov word ptr [eax + 0x174], di
            mov word ptr [eax + 0x178], cx
            jmp L004f5071
    L004f505b:
            mov eax, dword ptr [ebp + 0x10]
            xor edx, edx
            cmp eax, edi
            sete dl
            mov dword ptr [esp + 0x78], edx
            call GetTotalTime
            mov dword ptr [ebp + 0x10], eax
    L004f5071:
            cmp dword ptr [esp + 0x78], edi
            je L004f50fd
            mov ecx, dword ptr [esp + 0x8c]
            mov eax, dword ptr [ebp + 0x14]
            mov dword ptr [esp + 0x14], eax
            lea eax, [esp + 0x44]
            mov dword ptr [ecx], 1
            mov edx, dword ptr [gUniverse_actor]
            push edx
            push ebx
            push eax
            call BrActorToActorMatrix34
            mov ecx, dword ptr [esp + 0x9c]
            mov edx, dword ptr [esp + 0x94]
            mov eax, dword ptr [esp + 0x88]
            add esp, 0xc
            push ecx
            push edx
            push eax
            mov eax, dword ptr [gCount_shrapnel_shower_calls]
            lea ecx, [esp + 0x38]
            push offset gZero_vector__smash
            lea edx, [esp + 0x54]
            push ecx
            mov ecx, dword ptr [esp + 0x2c]
            push edx
            mov edx, dword ptr [esp + 0x98]
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x3c]
            push ebx
            add ebx, 0x50
            push edx
            lea eax, [esp + 0x48]
            push ebx
            push eax
            lea edx, [ebp + 0x18]
            push ecx
            mov ecx, dword ptr [esp + 0x44]
            push edx
            push edi
            mov edx, ebp
            call SmashItIntoVerySmallPiecesIndeed
    L004f50fd:
            fld dword ptr [esp + 0x14]
            pop ebx
            pop edi
            pop esi
            pop ebp
            add esp, 0x64
            ret 0x1c
            nop
            nop
            nop
            nop
            nop
    }
}
