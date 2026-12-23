/* Original assembly of FUN_0041deb0. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0041deb0
void C2_NAKED C2_HOOK_FASTCALL FUN_0041deb0(tCar_spec* pCar, const br_vector3* pPosition, const br_vector3* pImpulse, tCar_spec* pOtherCar, undefined4 pArg5, const br_vector3* pPoints, br_actor* pActor) {
    __asm {
            sub esp, 0x58
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [esp + 0x70]
            mov dword ptr [esp + 0x10], edx
            test edi, edi
            mov esi, ecx
            mov ebp, 5
            je L0041defc
            mov eax, dword ptr [edi + 0xc8]
            test eax, eax
            je L0041ded9
            cmp dword ptr [edi + 0xc], ebp
            jle L0041dedf
    L0041ded9:
            mov dword ptr [edi + 0xc8], esi
    L0041dedf:
            mov eax, dword ptr [esi + 0xc8]
            test eax, eax
            je L0041def6
            test esi, esi
            je L0041e2ff
            cmp dword ptr [esi + 0xc], ebp
            jle L0041defc
    L0041def6:
            mov dword ptr [esi + 0xc8], edi
    L0041defc:
            test esi, esi
            je L0041e2ff
            mov ecx, dword ptr [esi + 0xc]
            cmp ecx, ebp
            jle L0041e2ff
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0041df29
            mov eax, dword ptr [gCurrent_net_game]
            mov edx, dword ptr [eax + 0x74]
            fld dword ptr [edx*4 + gCar_softness+0xc]
            jmp L0041df35
    L0041df29:
            mov eax, dword ptr [gProgram_state+0x20]
            fld dword ptr [eax*4 + gCar_softness]
    L0041df35:
            fst dword ptr [esp + 0x70]
            cmp ecx, 6
            jne L0041df90
            fld dword ptr [esi + 0x50]
            fld dword ptr [esi + 0x4c]
            fsub dword ptr [gCamera_to_world+0x24]
            fxch st(1)
            fsub dword ptr [gCamera_to_world+0x28]
            fld dword ptr [esi + 0x54]
            fsub dword ptr [gCamera_to_world+0x2c]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gFloat_005896d0]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L0041e2fd
    L0041df90:
            test edi, edi
            mov ebx, 7
            je L0041e04b
            cmp dword ptr [edi + 0xc], ebp
            jle L0041dfb1
            mov edx, edi
            mov ecx, esi
            fstp st(0)
            call TwoCarsHitEachOther
            fld dword ptr [esp + 0x70]
    L0041dfb1:
            mov ecx, dword ptr [esi + 0xc]
            cmp ecx, ebx
            jl L0041dfcd
            mov edx, dword ptr [esi + 0x18a8]
            fld dword ptr [edx*4 + gArmour_starting_value]
            fmul qword ptr [gDouble_00589858]
            fmulp st(1), st(0)
    L0041dfcd:
            mov eax, dword ptr [edi + 0xc]
            cmp eax, ebx
            jl L0041e01e
            mov edx, dword ptr [gNet_mode]
            test edx, edx
            je L0041dff0
            mov edx, dword ptr [gCurrent_net_game]
            mov edx, dword ptr [edx + 0x74]
            fld dword ptr [edx*4 + gCar_car_damage_multiplier+0xc]
            jmp L0041dffd
    L0041dff0:
            mov edx, dword ptr [gProgram_state+0x20]
            fld dword ptr [edx*4 + gCar_car_damage_multiplier]
    L0041dffd:
            mov edx, dword ptr [edi + 0x18b0]
            fld dword ptr [edx*4 + gOffensive_starting_value]
            fmul dword ptr [edi + 0x4cc]
            fxch st(1)
            fmulp st(1), st(0)
            fmul qword ptr [gDouble_00589860]
            fxch st(1)
            fmulp st(1), st(0)
    L0041e01e:
            cmp ecx, 6
            jne L0041e02d
            cmp eax, ecx
            jne L0041e02d
            fmul dword ptr [gFloat_00589868]
    L0041e02d:
            cmp eax, ebp
            jle L0041e047
            fld dword ptr [edi + 0x18d0]
            fsub qword ptr [gDouble_00589870]
            fmul qword ptr [gDouble_00589878]
            fdivp st(1), st(0)
            jmp L0041e07c
    L0041e047:
            xor edi, edi
            jmp L0041e07c
    L0041e04b:
            cmp ecx, 6
            jne L0041e07c
            fld dword ptr [esi + 0x18d0]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x70]
            fstp st(0)
            call PDGetTotalTime
            mov edx, dword ptr [esi + 0x13e4]
            fld dword ptr [esp + 0x70]
            sub eax, edx
            cmp eax, 0x1388
            jle L0041e07c
            fmul dword ptr [gFloat_00589868]
    L0041e07c:
            mov eax, dword ptr [esp + 0x6c]
            mov ecx, dword ptr [esi + 0xc]
            fmul dword ptr [gFloat_00589868]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            cmp ecx, ebp
            fstp dword ptr [esp + 0x70]
            fstp st(0)
            jle L0041e0d5
            mov eax, dword ptr [esi + 0x1b8]
            test eax, eax
            jne L0041e0e5
    L0041e0d5:
            fld dword ptr [esp + 0x70]
            fadd dword ptr [esi + 0x133c]
            fstp dword ptr [esi + 0x133c]
    L0041e0e5:
            cmp ecx, ebx
            mov ebp, 8
            jl L0041e172
            fld dword ptr [esi + 0x4c8]
            fcomp qword ptr [gZero]
            fnstsw ax
            test ah, 0x40
            jne L0041e12f
            fld dword ptr [esi + 0x4c8]
            fdivr dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x4c8]
            fdivr dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x4c8]
            fdivr dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x1c]
    L0041e12f:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [gFloat_00589650]
            fxch st(1)
            fmul dword ptr [gFloat_00589650]
            fxch st(2)
            fmul dword ptr [gFloat_00589650]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            cmp ecx, ebp
            fstp dword ptr [esp + 0x28]
            jne L0041e1a6
            lea ecx, [esp + 0x14]
            call DoPratcamHit
            jmp L0041e1a6
    L0041e172:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [gFloat_00589880]
            fxch st(1)
            fmul dword ptr [gFloat_00589880]
            fxch st(2)
            fmul dword ptr [gFloat_00589880]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
    L0041e1a6:
            cmp dword ptr [gNet_mode], 2
            jne L0041e20b
            mov eax, dword ptr [gCurrent_net_game]
            cmp dword ptr [eax + 0x74], ebx
            jne L0041e20b
            test edi, edi
            je L0041e20b
            cmp dword ptr [esi + 0xc], ebx
            jl L0041e20b
            cmp dword ptr [edi + 0xc], ebx
            jl L0041e20b
            mov eax, dword ptr [gIt_or_fox]
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov eax, dword ptr [ecx*4 + gNet_players+0xc8]
            cmp esi, eax
            jne L0041e1ef
            mov ecx, dword ptr [edi + 0x1d4]
            test ecx, ecx
            jne L0041e1ef
            mov ecx, edi
            jmp L0041e1ff
    L0041e1ef:
            cmp edi, eax
            jne L0041e20b
            mov eax, dword ptr [esi + 0x1d4]
            test eax, eax
            jne L0041e20b
            mov ecx, esi
    L0041e1ff:
            call NetPlayerFromCar
            mov ecx, eax
            call CarInContactWithFox
    L0041e20b:
            cmp dword ptr [gNet_mode], 3
            jne L0041e218
            test edi, edi
            jne L0041e230
    L0041e218:
            xor edx, edx
            lea eax, [esp + 0x14]
            test edi, edi
            setne dl
            push edx
            mov edx, dword ptr [esp + 0x14]
            push eax
            mov ecx, esi
            call DamageCarInDirection
    L0041e230:
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            mov eax, dword ptr [esp + 0x78]
            lea edx, [esp + 0x20]
            push ecx
            push edx
            mov edx, dword ptr [esp + 0x7c]
            push eax
            mov ecx, esi
            call FUN_0042d400
            test edi, edi
            mov ebx, dword ptr [esp + 0x70]
            je L0041e276
            cmp dword ptr [edi + 0xc], ebp
            jne L0041e276
            fld dword ptr [esp + 0x70]
            fcomp qword ptr [gDouble_00589888]
            fnstsw ax
            test ah, 0x41
            jne L0041e276
            mov edx, dword ptr [esp + 0x10]
            mov ecx, esi
            push ebx
            call PipeSingleCarIncident
    L0041e276:
            test edi, edi
            jne L0041e2ff
            cmp dword ptr [esi + 0xc], ebp
            jne L0041e2ff
            fld dword ptr [esp + 0x70]
            fcomp qword ptr [gDouble_00589888]
            fnstsw ax
            test ah, 0x41
            jne L0041e2ff
            mov ecx, dword ptr [esi + 0x10]
            lea edx, [esp + 0x38]
            add ecx, 0x2c
            push ecx
            push edx
            call BrMatrix34Copy
            fld dword ptr [esp + 0x64]
            fmul dword ptr [gFloat_005896d4]
            mov ecx, dword ptr [esp + 0x18]
            add esp, 8
            lea eax, [esp + 0x38]
            lea edx, [esp + 0x2c]
            fstp dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x60]
            fmul dword ptr [gFloat_005896d4]
            push eax
            push ecx
            push edx
            fstp dword ptr [esp + 0x6c]
            fld dword ptr [esp + 0x70]
            fmul dword ptr [gFloat_005896d4]
            fstp dword ptr [esp + 0x70]
            call BrMatrix34ApplyP
            add esp, 0xc
            lea ecx, [esp + 0x2c]
            push ebx
            call PipeSingleLocalCarIncident
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x58
            ret 0x14
    L0041e2fd:
            fstp st(0)
    L0041e2ff:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x58
            ret 0x14
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
