/* Original assembly of ActuallySmashCarPart. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ed2b0
void C2_NAKED C2_HOOK_FASTCALL ActuallySmashCarPart(tCar_spec* pCar_spec, tCar_crush_smashable_part* pSmashable, int pLevel) {
    __asm {
            push ecx
            push ebx
            push ebp
            xor ebp, ebp
            push esi
            cmp ecx, ebp
            push edi
            mov esi, edx
            mov dword ptr [esp + 0x10], ecx
            je L004ed2e3
            xor ecx, ecx
            mov eax, offset gRepair_animations
    L004ed2c8:
            cmp dword ptr [eax], esi
            je L004ed2d9
            add eax, 0xc
            inc ecx
            cmp eax, offset gRepair_animations+0x12c
            jl L004ed2c8
            jmp L004ed2e3
    L004ed2d9:
            lea eax, [ecx + ecx*2]
            mov dword ptr [eax*4 + gRepair_animations], ebp
    L004ed2e3:
            mov edi, dword ptr [esp + 0x18]
            mov edx, dword ptr [esi + 0x50]
            lea ecx, [edi + edi*4]
            lea ebx, [edi + ecx*2]
            shl ebx, 4
            add ebx, edi
            shl ebx, 2
            mov eax, dword ptr [ebx + edx + 0xc]
            cmp eax, ebp
            je L004ed31d
            lea edx, [eax - 1]
            xor ecx, ecx
            call IRandomBetween
            lea ecx, [edi + edi*4]
            lea edx, [edi + ecx*2]
            mov ecx, dword ptr [esi + 0x50]
            shl edx, 4
            add edx, edi
            add eax, edx
            mov ebp, dword ptr [ecx + eax*4]
    L004ed31d:
            mov edx, dword ptr [esi + 0x44]
            mov ecx, dword ptr [esp + 0x10]
            push ebp
            call PipeSingleSmashTextureChange
            mov edx, dword ptr [esi + 0x44]
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            mov dword ptr [edx + 0x94], ebp
            je L004ed345
            mov ecx, dword ptr [eax + 0x1960]
            test ecx, ecx
            jne L004ed34b
    L004ed345:
            mov ecx, dword ptr [esi + 0x44]
            mov dword ptr [ecx + 0x40], ebp
    L004ed34b:
            mov edx, dword ptr [esi + 0x50]
            mov dword ptr [esi + 0x4c], edi
            test eax, eax
            mov ebx, dword ptr [ebx + edx + 0x2bc]
            je L004ed375
            test bl, 0x1c
            jne L004ed375
            mov eax, dword ptr [esi + 0x44]
            add eax, 0x24
            push eax
            call BrMatrix23Identity
            add esp, 4
            jmp L004ed445
    L004ed375:
            test bl, 4
            je L004ed397
            mov ecx, 0x32
            call PercentageChance
            test eax, eax
            je L004ed397
            mov eax, dword ptr [esi + 0x44]
            fld dword ptr [eax + 0x24]
            fmul dword ptr [gFLOAT_0058af20]
            fstp dword ptr [eax + 0x24]
    L004ed397:
            test bl, 8
            je L004ed3b9
            mov ecx, 0x32
            call PercentageChance
            test eax, eax
            je L004ed3b9
            mov eax, dword ptr [esi + 0x44]
            fld dword ptr [eax + 0x30]
            fmul dword ptr [gFLOAT_0058af20]
            fstp dword ptr [eax + 0x30]
    L004ed3b9:
            test bl, 0x10
            je L004ed445
            mov edx, 3
            xor ecx, ecx
            call IRandomBetween
            sub eax, 0
            je L004ed427
            dec eax
            je L004ed400
            dec eax
            jne L004ed445
            mov eax, dword ptr [esi + 0x44]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x28]
            fchs
            fstp dword ptr [eax + 0x24]
            mov ecx, dword ptr [esi + 0x44]
            fchs
            fstp dword ptr [ecx + 0x28]
            mov eax, dword ptr [esi + 0x44]
            mov edx, dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x2c]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [esi + 0x44]
            jmp L004ed442
    L004ed400:
            mov eax, dword ptr [esi + 0x44]
            mov ecx, dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x24]
            mov dword ptr [eax + 0x24], ecx
            mov edx, dword ptr [esi + 0x44]
            fstp dword ptr [edx + 0x28]
            mov eax, dword ptr [esi + 0x44]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x28]
            fchs
            fstp dword ptr [eax + 0x2c]
            mov eax, dword ptr [esi + 0x44]
            fchs
            jmp L004ed442
    L004ed427:
            mov eax, dword ptr [esi + 0x44]
            fld dword ptr [eax + 0x24]
            fmul dword ptr [gFLOAT_0058af20]
            fstp dword ptr [eax + 0x24]
            mov eax, dword ptr [esi + 0x44]
            fld dword ptr [eax + 0x30]
            fmul dword ptr [gFLOAT_0058af20]
    L004ed442:
            fstp dword ptr [eax + 0x30]
    L004ed445:
            mov ecx, dword ptr [esi + 0x44]
            push 0x7fff
            push ecx
            call BrMaterialUpdate
            mov ecx, dword ptr [esp + 0x18]
            add esp, 8
            cmp ecx, offset gProgram_state+0xac
            jne L004ed475
            cmp dword ptr [gAction_replay_camera_mode], 8
            jne L004ed475
            mov edx, 1
            call MungeCarMaterials
    L004ed475:
            mov ecx, dword ptr [esi + 0x40]
            test ecx, ecx
            jl L004ed481
            call DisableFunkotronic
    L004ed481:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret 4
    }
}
