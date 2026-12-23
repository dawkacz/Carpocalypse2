/* Original assembly of LoadGeneralParameters. loading2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00486ef0
void C2_NAKED C2_HOOK_FASTCALL LoadGeneralParameters(void) {
    __asm {
            sub esp, 0x310
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x210]
            push ebx
            push esi
            push edi
            push 0x6579fc
            call PathCat
            lea edx, [esp + 0x21c]
            lea ecx, [esp + 0x21c]
            push offset gMatchString_00657a4c
            call PathCat
            mov edx, offset gFile_mode_rb
            lea ecx, [esp + 0x21c]
            call PFfopen
            test eax, eax
            mov dword ptr [gTempFile], eax
            je L0048705b
            push eax
            mov edx, 0xff
            lea ecx, [esp + 0x120]
            call PFfgets
            mov ecx, dword ptr [gTempFile]
            call PFfclose
            mov edi, offset gDecode_string
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            je L00486f99
            mov bl, 0xce
    L00486f77:
            mov cl, byte ptr [edx + gDecode_string]
            mov edi, offset gDecode_string
            add cl, bl
            xor eax, eax
            mov byte ptr [edx + gDecode_string], cl
            or ecx, 0xffffffff
            inc edx
            repne scasb
            not ecx
            dec ecx
            cmp edx, ecx
            jb L00486f77
    L00486f99:
            mov al, byte ptr [esp + 0x11c]
            test al, al
            je L00486fe2
    L00486fa4:
            lea edi, [esp + 0x11c]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp byte ptr [esp + ecx + 0x11b], 0x20
            jge L00486fe2
            lea edi, [esp + 0x11c]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            mov byte ptr [esp + ecx + 0x11b], al
            mov al, byte ptr [esp + 0x11c]
            test al, al
            jne L00486fa4
    L00486fe2:
            mov esi, offset gDecode_string
            lea eax, [esp + 0x11c]
    L00486fee:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L00487016
            test cl, cl
            je L00487012
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L00487016
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00486fee
    L00487012:
            xor eax, eax
            jmp L0048701b
    L00487016:
            sbb eax, eax
            sbb eax, -1
    L0048701b:
            test eax, eax
            jne L00487024
            mov dword ptr [gDecode_thing], eax
    L00487024:
            mov edi, offset gDecode_string
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            je L0048705b
            mov bl, 0x32
    L00487039:
            mov cl, byte ptr [edx + gDecode_string]
            mov edi, offset gDecode_string
            add cl, bl
            xor eax, eax
            mov byte ptr [edx + gDecode_string], cl
            or ecx, 0xffffffff
            inc edx
            repne scasb
            not ecx
            dec ecx
            cmp edx, ecx
            jb L00487039
    L0048705b:
            push 0x657a40
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x220]
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x21c]
            call DRfopen
            test eax, eax
            mov dword ptr [gTempFile], eax
            jne L0048709a
            push 8
            call FatalError
            mov eax, dword ptr [gTempFile]
            add esp, 4
    L0048709a:
            mov ecx, eax
            call GetAnInt
            mov ecx, dword ptr [gTempFile]
            mov dword ptr [gDisableTiffConversion], eax
            mov eax, dword ptr [gMatchData_00657a3c]
            lea edx, [esp + 0x1c]
            mov dword ptr [esp + 0xc], eax
            call GetALineAndDontArgue
            lea ecx, [esp + 0xc]
            lea edx, [esp + 0x1c]
            push ecx
            push edx
            call strspn
            add esp, 8
            lea ecx, [esp + 0x14]
            lea edx, [esp + 0x10]
            mov dword ptr [esp + 0x14], eax
            push ecx
            push edx
            lea eax, [esp + eax + 0x24]
            push offset gMatchString_00657a34
            push eax
            call sscanf
            add esp, 0x10
            test eax, eax
            jne L0048710b
            lea ecx, [esp + 0x1c]
            push 0x657a40
            push ecx
            push 0xb2
            call FatalError
            add esp, 0xc
    L0048710b:
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [gCamera_hither], edx
            lea eax, [esp + 0xc]
            lea edx, [esp + ecx + 0x1c]
            push eax
            push edx
            call strspn
            mov ecx, dword ptr [esp + 0x1c]
            add esp, 8
            add ecx, eax
            lea eax, [esp + 0x10]
            mov dword ptr [esp + 0x14], ecx
            push eax
            lea ecx, [esp + ecx + 0x20]
            push 0x65718c
            push ecx
            call sscanf
            add esp, 0xc
            test eax, eax
            jne L00487158
            fld dword ptr [gCamera_hither]
            jmp L0048715c
    L00487158:
            fld dword ptr [esp + 0x10]
    L0048715c:
            fld dword ptr [gCamera_hither]
            fadd st(0), st(0)
            mov ecx, dword ptr [gTempFile]
            fstp dword ptr [gCamera_hither]
            fadd st(0), st(0)
            fstp dword ptr [gCamera_cockpit_hither]
            call GetAFloat
            fstp dword ptr [gCamera_yon]
            mov ecx, dword ptr [gTempFile]
            call GetAFloat
            mov ecx, dword ptr [gTempFile]
            fstp dword ptr [gCamera_angle]
            call GetAnInt
            mov ecx, dword ptr [gTempFile]
            mov dword ptr [gMatchData_0079ec14], eax
            call GetAnInt
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gCredits_per_rank
            push offset gCredits_per_rank+0x8
            push offset gCredits_per_rank+0x4
            mov dword ptr [gInitial_rank], eax
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            call ReadCrushSettings
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gTime_per_ped_kill
            push offset gTime_per_ped_kill+0x8
            push offset gTime_per_ped_kill+0x4
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gSeconds_per_unit_car_damage
            push offset gSeconds_per_unit_car_damage+0x8
            push offset gSeconds_per_unit_car_damage+0x4
            call GetThreeFloats
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gCredits_per_unit_car_damage
            push offset gCredits_per_unit_car_damage+0x8
            push offset gCredits_per_unit_car_damage+0x4
            call GetThreeFloats
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gTime_wasting_car
            push offset gTime_wasting_car+0x8
            push offset gTime_wasting_car+0x4
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gCredits_wasting_car
            push offset gCredits_wasting_car+0x8
            push offset gCredits_wasting_car+0x4
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gTime_rolling_car
            push offset gTime_rolling_car+0x8
            push offset gTime_rolling_car+0x4
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gCredits_rolling_car
            push offset gCredits_rolling_car+0x8
            push offset gCredits_rolling_car+0x4
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gCredits_checkpoint
            push offset gCredits_checkpoint+0x8
            push offset gCredits_checkpoint+0x4
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gJump_start_fine
            push offset gJump_start_fine+0x8
            push offset gJump_start_fine+0x4
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gCredits_per_second_time_bonus
            push offset gCredits_per_second_time_bonus+0x8
            push offset gCredits_per_second_time_bonus+0x4
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gCunning_stunt_bonus
            push offset gCunning_stunt_bonus+0x8
            push offset gCunning_stunt_bonus+0x4
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gDefaultCar
            call GetAString
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gBasic_car_name
            call GetAString
            mov ecx, dword ptr [gTempFile]
            mov dword ptr [gKnobbled_frame_period], 0
            mov dword ptr [gOpponent_nastyness_frigger], 0x3f800000
            call GetAScalar
            call _ftol
            mov ecx, dword ptr [gTempFile]
            mov dword ptr [gMinTimeOpponentRepair], eax
            call GetAScalar
            call _ftol
            mov ecx, dword ptr [gTempFile]
            push 0
            push offset gUnderwater_screen_name
            mov edx, offset gDefault_default_water_spec_vol
            mov dword ptr [gMaxTimeOpponentRepair], eax
            call ParseSpecialVolume
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gInitial_APO
            push offset gInitial_APO+0x8
            push offset gInitial_APO+0x4
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea edx, [esp + 0x1c]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            mov esi, offset gInitial_APO+0xc
    L004873ac:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gInitial_APO+0x2c
            jl L004873ac
            mov ecx, dword ptr [gTempFile]
            push offset gInitial_APO+0x34
            push offset gInitial_APO+0x30
            mov edx, offset gInitial_APO+0x2c
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea eax, [esp + 0x1c]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            mov esi, offset gInitial_APO+0x38
    L00487415:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gInitial_APO+0x58
            jl L00487415
            mov ecx, dword ptr [gTempFile]
            push offset gInitial_APO+0x60
            push offset gInitial_APO+0x5c
            mov edx, offset gInitial_APO+0x58
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea ecx, [esp + 0x1c]
            push 0x58f41c
            push ecx
            call strtok
            add esp, 8
            mov esi, offset gInitial_APO+0x64
    L0048747e:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gMatchData_0074d544
            jl L0048747e
            mov ecx, dword ptr [gTempFile]
            push offset gInitial_APO_potential+0x8
            push offset gInitial_APO_potential+0x4
            mov edx, offset gInitial_APO_potential
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea edx, [esp + 0x1c]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            mov esi, offset gInitial_APO_potential+0xc
    L004874e7:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gInitial_APO_potential+0x2c
            jl L004874e7
            mov ecx, dword ptr [gTempFile]
            push offset gInitial_APO_potential+0x34
            push offset gInitial_APO_potential+0x30
            mov edx, offset gInitial_APO_potential+0x2c
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea eax, [esp + 0x1c]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            mov esi, offset gInitial_APO_potential+0x38
    L00487550:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gInitial_APO_potential+0x58
            jl L00487550
            mov ecx, dword ptr [gTempFile]
            push offset gInitial_APO_potential+0x60
            push offset gInitial_APO_potential+0x5c
            mov edx, offset gInitial_APO_potential+0x58
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea ecx, [esp + 0x1c]
            push 0x58f41c
            push ecx
            call strtok
            add esp, 8
            mov esi, offset gInitial_APO_potential+0x64
    L004875b9:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gGraf_spec_index
            jl L004875b9
            mov ecx, dword ptr [gTempFile]
            push offset gMax_APO+0x8
            push offset gMax_APO+0x4
            mov edx, offset gMax_APO
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea edx, [esp + 0x1c]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            mov esi, offset gMax_APO+0xc
    L00487622:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gMax_APO+0x2c
            jl L00487622
            mov ecx, dword ptr [gTempFile]
            push offset gMax_APO+0x34
            push offset gMax_APO+0x30
            mov edx, offset gMax_APO+0x2c
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea eax, [esp + 0x1c]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            mov esi, offset gMax_APO+0x38
    L0048768b:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gMax_APO+0x58
            jl L0048768b
            mov ecx, dword ptr [gTempFile]
            push offset gMax_APO+0x60
            push offset gMax_APO+0x5c
            mov edx, offset gMax_APO+0x58
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea ecx, [esp + 0x1c]
            push 0x58f41c
            push ecx
            call strtok
            add esp, 8
            mov esi, offset gMax_APO+0x64
    L004876f4:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gMatchData_0074d024
            jl L004876f4
            mov ecx, dword ptr [gTempFile]
            push offset gCost_APO+0x8
            push offset gCost_APO+0x4
            mov edx, offset gCost_APO
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea edx, [esp + 0x1c]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            mov esi, offset gCost_APO+0xc
    L0048775d:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gCamera_cockpit_hither
            jl L0048775d
            mov ecx, dword ptr [gTempFile]
            push offset gTrade_in_value_APO+0x8
            push offset gTrade_in_value_APO+0x4
            mov edx, offset gTrade_in_value_APO
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea eax, [esp + 0x1c]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            mov esi, offset gTrade_in_value_APO+0xc
    L004877c6:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gMatchData_0075b92c
            jl L004877c6
            mov ecx, dword ptr [gTempFile]
            push offset gSubstitution_value_APO+0x8
            push offset gSubstitution_value_APO+0x4
            mov edx, offset gSubstitution_value_APO
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea ecx, [esp + 0x1c]
            push 0x58f41c
            push ecx
            call strtok
            add esp, 8
            mov esi, offset gSubstitution_value_APO+0xc
    L0048782f:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gMatchData_0074d3ac
            jl L0048782f
            mov ecx, dword ptr [gTempFile]
            push offset gPotential_substitution_value_APO+0x8
            push offset gPotential_substitution_value_APO+0x4
            mov edx, offset gPotential_substitution_value_APO
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea edx, [esp + 0x1c]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            mov esi, offset gPotential_substitution_value_APO+0xc
    L00487898:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gMatchData_00761c8c
            jl L00487898
            mov ecx, dword ptr [gTempFile]
            call GetAScalar
            fstp dword ptr [gArmour_starting_value]
            mov ecx, dword ptr [gTempFile]
            call GetAScalar
            fstp dword ptr [gPower_starting_value]
            mov ecx, dword ptr [gTempFile]
            call GetAScalar
            fstp dword ptr [gOffensive_starting_value]
            mov ecx, dword ptr [gTempFile]
            call GetAScalar
            fstp dword ptr [esp + 0xc]
            mov ecx, dword ptr [gTempFile]
            call GetAScalar
            fstp dword ptr [esp + 0x10]
            mov ecx, dword ptr [gTempFile]
            call GetAScalar
            mov ecx, offset gOffensive_starting_value+0x4
            xor eax, eax
    L00487924:
            fld dword ptr [ecx - 4]
            lea esi, [eax + gPower_starting_value+0x4]
            lea edx, [eax + gArmour_starting_value+0x4]
            fmul st(0), st(1)
            fld dword ptr [esi - 4]
            fld dword ptr [edx - 4]
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            _emit 0xd9
        _emit 0x19
            add eax, 4
            add ecx, 4
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            _emit 0xd9
        _emit 0x1a
            cmp eax, 0x18c
            _emit 0xd9
        _emit 0x1e
            jl L00487924
            mov ecx, dword ptr [gTempFile]
            fstp st(0)
            call GetAnInt
            mov ecx, dword ptr [gTempFile]
            mov edx, offset gStarting_money
            push offset gStarting_money+0x8
            push offset gStarting_money+0x4
            mov dword ptr [gNet_powerup_time_replacement], eax
            call GetThreeInts
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x11c]
            call GetALineAndDontArgue
            lea eax, [esp + 0x11c]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            mov esi, offset gNet_starting_money
    L004879b2:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gNet_starting_money+0x14
            jl L004879b2
            mov ecx, dword ptr [gTempFile]
            push offset gRepair_cost+0x8
            push offset gRepair_cost+0x4
            mov edx, offset gRepair_cost
            call GetThreeFloats
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea ecx, [esp + 0x1c]
            push 0x58f41c
            push ecx
            call strtok
            add esp, 8
            mov esi, offset gRepair_cost+0xc
    L00487a1b:
            push esi
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gMatchData_00761d2c
            jl L00487a1b
            mov ecx, dword ptr [gTempFile]
            push offset gRecovery_cost+0x8
            push offset gRecovery_cost+0x4
            mov edx, offset gRecovery_cost
            call GetThreeFloats
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea edx, [esp + 0x1c]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            mov esi, offset gRecovery_cost+0xc
    L00487a84:
            push esi
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gCountRaceGroups
            jl L00487a84
            mov ecx, dword ptr [gTempFile]
            push offset gCar_softness+0x8
            push offset gCar_softness+0x4
            mov edx, offset gCar_softness
            call GetThreeFloats
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea eax, [esp + 0x1c]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            mov esi, offset gCar_softness+0xc
    L00487aed:
            push esi
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gMatchData_0075ba4c
            jl L00487aed
            mov ecx, dword ptr [gTempFile]
            push offset gCar_car_damage_multiplier+0x8
            push offset gCar_car_damage_multiplier+0x4
            mov edx, offset gCar_car_damage_multiplier
            call GetThreeFloats
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x1c]
            call GetALineAndDontArgue
            lea ecx, [esp + 0x1c]
            push 0x58f41c
            push ecx
            call strtok
            add esp, 8
            mov esi, offset gCar_car_damage_multiplier+0xc
    L00487b56:
            push esi
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gRace_finished
            jl L00487b56
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x11c]
            call GetALineAndDontArgue
            lea edx, [esp + 0x11c]
            push 0x58f41c
            push edx
            call strtok
            add esp, 8
            mov esi, offset gNet_score_targets
    L00487bab:
            push esi
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, offset gFrontend_net_car_index
            jl L00487bab
            mov ecx, dword ptr [gTempFile]
            call GetAnInt
            lea eax, [eax + eax*4]
            mov ecx, dword ptr [gTempFile]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov dword ptr [gPickup_respawn_min_time_ms], eax
            call GetAnInt
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea ecx, [eax + eax*4]
            shl ecx, 3
            mov dword ptr [gPickup_respawn_max_extra_time_ms], ecx
            mov ecx, dword ptr [gTempFile]
            call GetAnInt
            mov ecx, dword ptr [gTempFile]
            mov dword ptr [gDemo_race_rank_equivalent], eax
            call GetAnInt
            xor esi, esi
            mov dword ptr [gCount_demo_opponents], eax
            test eax, eax
            jle L00487c52
            mov edi, offset gDemo_opponents
    L00487c38:
            mov ecx, dword ptr [gTempFile]
            call GetAnInt
            mov dword ptr [edi], eax
            mov eax, dword ptr [gCount_demo_opponents]
            inc esi
            add edi, 4
            cmp esi, eax
            jl L00487c38
    L00487c52:
            mov ecx, dword ptr [gTempFile]
            call GetAScalar
            fstp dword ptr [gDefault_gravity]
            mov ecx, dword ptr [gTempFile]
            call GetAFloat
            fstp dword ptr [gFlic_sound_delay_pre_smack]
            mov ecx, dword ptr [gTempFile]
            call GetAFloat
            fstp dword ptr [gFlic_sound_delay_post_smack]
            mov ecx, dword ptr [gTempFile]
            call GetAFloat
            fstp dword ptr [gFlic_sound_delay_not_in_demo]
            mov ecx, dword ptr [gTempFile]
            call GetAFloat
            mov ecx, dword ptr [gTempFile]
            fstp dword ptr [gFlic_sound_delay_post_demo]
            call GetAnInt
            mov dword ptr [esp + 0x18], eax
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea edx, [eax + eax*4]
            shl edx, 3
            mov dword ptr [esp + 0xc], edx
            xor esi, esi
            fild dword ptr [esp + 0xc]
    L00487ccc:
            fld dword ptr [esi + gRecovery_cost]
            fmul dword ptr [gMatchFloat_0058a228]
            fdivr st(0), st(1)
            call _ftol
            mov dword ptr [esi + gAuto_increase_credits_dt], eax
            add esi, 4
            cmp esi, 0xc
            jl L00487ccc
            mov ecx, dword ptr [gTempFile]
            lea edx, [esp + 0x11c]
            fstp st(0)
            call GetALineAndDontArgue
            lea eax, [esp + 0x11c]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            xor esi, esi
    L00487d18:
            lea ecx, [esp + 0x18]
            push ecx
            push 0x58f418
            push eax
            call sscanf
            mov eax, dword ptr [esp + 0x24]
            add esp, 0xc
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea edx, [eax + eax*4]
            shl edx, 3
            mov dword ptr [esp + 0xc], edx
            fild dword ptr [esp + 0xc]
            fld dword ptr [esi + gRecovery_cost+0xc]
            fmul dword ptr [gMatchFloat_0058a228]
            fdivp st(1), st(0)
            call _ftol
            push 0x58f41c
            push 0
            mov dword ptr [esi + gNet_auto_increase_credits_dt], eax
            call strtok
            add esi, 4
            add esp, 8
            cmp esi, 0x20
            jl L00487d18
            mov ecx, dword ptr [gTempFile]
            call GetAnInt
            mov ecx, dword ptr [gTempFile]
            mov dword ptr [gCount_mutant_tail_parts], eax
            call GetAFloat
            fstp dword ptr [gMass_mutant_tail_link]
            mov ecx, dword ptr [gTempFile]
            call GetAFloat
            fstp dword ptr [gMass_mutant_tail_ball]
            mov ecx, dword ptr [gTempFile]
            call GetAFloat
            fstp dword ptr [gMass_mine]
            pop edi
            pop esi
            pop ebx
            add esp, 0x310
            ret
    }
}
