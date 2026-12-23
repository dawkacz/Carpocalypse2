/* Original assembly of CrushBendFlapRend. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00436170
void C2_NAKED C2_HOOK_FASTCALL CrushBendFlapRend(void) {
    __asm {
            mov eax, dword ptr [gCount_car_damage_crush_list]
            sub esp, 0x3c
            push ebx
            push ebp
            push esi
            push edi
            xor ebx, ebx
            xor edi, edi
            cmp eax, ebx
            jle L004361a1
            mov esi, offset gCar_damage_crush_list
    L00436189:
            mov eax, dword ptr [esi + 4]
            mov ecx, dword ptr [esi]
            push eax
            call TotallySpamTheModel
            mov eax, dword ptr [gCount_car_damage_crush_list]
            inc edi
            add esi, 8
            cmp edi, eax
            jl L00436189
    L004361a1:
            mov eax, dword ptr [gCrush_lists]
            mov dword ptr [gCount_car_damage_crush_list], ebx
            cmp eax, ebx
            je L004362d4
            mov ebp, offset gCrush_lists
    L004361b9:
            mov eax, dword ptr [ebp + 4]
            mov dword ptr [esp + 0x10], ebx
            cmp eax, ebx
            jle L004362be
            lea esi, [ebp + 8]
            mov dword ptr [esp + 0x14], esi
    L004361cf:
            mov eax, dword ptr [ebp]
            test eax, eax
            mov ecx, dword ptr [eax + 0x18d4]
            fld dword ptr [ecx + 0x148]
            fmul dword ptr [esi + 0x40]
            je L004361eb
            cmp dword ptr [eax + 0xc], 8
            je L00436213
    L004361eb:
            fild dword ptr [gCurrent_race]
            fidiv dword ptr [gNumber_of_races]
            fsubr qword ptr [gDOUBLE_00589a60]
            fmul qword ptr [gDOUBLE_00589b18]
            fmul qword ptr [gDOUBLE_00589b20]
            fsubr qword ptr [gDOUBLE_00589a60]
            fxch st(1)
            fmulp st(1), st(0)
    L00436213:
            fcomp dword ptr [gMin_bend_force]
            fnstsw ax
            test ah, 0x41
            jne L00436240
            fld dword ptr [gChance_of_bending]
            call _ftol
            mov ecx, eax
            call PercentageChance
            test eax, eax
            je L004362a3
            fld dword ptr [esi + 0x40]
            fchs
            fstp dword ptr [esi + 0x40]
            jmp L004362a3
    L00436240:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00436297
            mov edx, esi
            lea ecx, [esp + 0x24]
            call CompressCrush
            mov edi, dword ptr [ebp]
            xor edx, edx
            mov cl, 0x20
            call NetStartBroadcastContents
            mov ebx, eax
            test ebx, ebx
            je L0043628c
            mov ecx, edi
            call NetPlayerFromCar
            mov edx, dword ptr [eax + 0x24]
            lea edi, [ebx + 8]
            mov ecx, 0xa
            lea esi, [esp + 0x24]
            mov dword ptr [ebx + 4], edx
            rep movsd
            mov ecx, ebx
            call NetBroadcastContents
            mov esi, dword ptr [esp + 0x14]
    L0043628c:
            lea edx, [esp + 0x24]
            mov ecx, esi
            call ExpandCrush
    L00436297:
            mov ecx, dword ptr [ebp]
            push esi
            mov edx, dword ptr [ecx + 0x10]
            call CrushCar
    L004362a3:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [ebp + 4]
            inc eax
            add esi, 0x54
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], esi
            jl L004361cf
    L004362be:
            mov eax, dword ptr [ebp + 0x158]
            add ebp, 0x158
            xor ebx, ebx
            cmp eax, ebx
            jne L004361b9
    L004362d4:
            mov eax, dword ptr [gCount_queued_drone_crushes]
            mov dword ptr [esp + 0x14], ebx
            cmp eax, ebx
            jle L00436366
            mov edi, offset gQueued_drone_crushes+0x4
    L004362ea:
            mov eax, dword ptr [edi]
            xor ebx, ebx
            test eax, eax
            jle L0043634d
            lea esi, [edi + 0x38]
    L004362f5:
            _emit 0xd9
        _emit 0x06
            fcomp dword ptr [gFLOAT_00589b28]
            fnstsw ax
            test ah, 0x41
            jne L0043630a
            mov dword ptr [esi], 0x40a00000
    L0043630a:
            _emit 0xd9
        _emit 0x06
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x0e
            fxch st(3)
            fmulp st(1), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            mov edx, dword ptr [esi - 0x34]
            mov ecx, dword ptr [edi - 4]
            _emit 0xd8
        _emit 0x0e
            lea eax, [esp + 0x18]
            lea ebp, [esi - 0x30]
            push eax
            push ebp
            fstp dword ptr [esp + 0x28]
            call CrushDroneObject
            mov eax, dword ptr [edi]
            inc ebx
            add esi, 0x44
            cmp ebx, eax
            jl L004362f5
    L0043634d:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gCount_queued_drone_crushes]
            inc eax
            add edi, 0x90
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L004362ea
    L00436366:
            mov eax, dword ptr [gNum_active_cars]
            xor edi, edi
            cmp eax, edi
            mov dword ptr [gCount_queued_drone_crushes], edi
            jle L004363af
            mov esi, offset gActive_car_list
            mov ebp, 5
            mov bl, 1
    L00436383:
            mov ecx, dword ptr [esi]
            test ecx, ecx
            je L004363a2
            cmp dword ptr [ecx + 0xc], ebp
            jle L004363a2
            mov eax, dword ptr [ecx + 0x18d4]
            test eax, eax
            je L004363a2
            test byte ptr [eax + 8], bl
            je L004363a2
            call SwapShapesIfPossible
    L004363a2:
            mov eax, dword ptr [gNum_active_cars]
            inc edi
            add esi, 4
            cmp edi, eax
            jl L00436383
    L004363af:
            call DoFlapping
            call DoDetaching
            call DoFullyDetaching
            call DoBending
            mov ecx, dword ptr [gCrush_lists]
            mov eax, offset gCrush_lists
            test ecx, ecx
            je L004363e7
    L004363d2:
            mov dword ptr [eax], 0
            mov ecx, dword ptr [eax + 0x158]
            add eax, 0x158
            test ecx, ecx
            jne L004363d2
    L004363e7:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret
    }
}
