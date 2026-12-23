/* Original assembly of CheckOtherRacingKeys. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00442f90
void C2_NAKED C2_HOOK_FASTCALL CheckOtherRacingKeys(void) {
    __asm {
            push ebp
            mov ebp, esp
            and esp, 0xfffffff8
            sub esp, 0x120
            push ebx
            push ebp
            push esi
            push edi
            xor edx, edx
            xor ecx, ecx
            call GetCarSpec
            mov ecx, dword ptr [gMap_render_y]
            mov dword ptr [esp + 0x24], eax
            mov eax, dword ptr [gMap_render_x]
            xor ebx, ebx
            mov dword ptr [esp + 0x20], eax
            mov eax, dword ptr [gMap_view]
            cmp eax, 2
            mov dword ptr [esp + 0x10], ecx
            jne L0044318a
            mov edx, dword ptr [gFrame_period]
            mov dword ptr [esp + 0x1c], ebx
            mov dword ptr [esp + 0x18], edx
            fild qword ptr [esp + 0x18]
            fmul qword ptr [gMatchDouble_00589c88]
            call _ftol
            mov ecx, 8
            mov dword ptr [esp + 0x18], eax
            call KeyIsDown
            mov ecx, 0x1f
            call KeyIsDown
            test eax, eax
            je L00443015
            fild dword ptr [esp + 0x18]
            fsubr dword ptr [gMap_render_y]
            jmp L0044302d
    L00443015:
            mov ecx, 0x20
            call KeyIsDown
            test eax, eax
            je L00443033
            fild dword ptr [esp + 0x18]
            fadd dword ptr [gMap_render_y]
    L0044302d:
            fstp dword ptr [gMap_render_y]
    L00443033:
            mov ecx, 0x21
            call KeyIsDown
            test eax, eax
            je L0044304d
            fild dword ptr [esp + 0x18]
            fsubr dword ptr [gMap_render_x]
            jmp L00443065
    L0044304d:
            mov ecx, 0x22
            call KeyIsDown
            test eax, eax
            je L0044306b
            fild dword ptr [esp + 0x18]
            fadd dword ptr [gMap_render_x]
    L00443065:
            fstp dword ptr [gMap_render_x]
    L0044306b:
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gMap_render_x]
            fnstsw ax
            test ah, 0x40
            je L00443091
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gMap_render_y]
            fnstsw ax
            test ah, 0x40
            jne L0044318a
    L00443091:
            call SetIntegerMapRenders
            mov ecx, dword ptr [gCurrent_graf_data]
            mov edi, dword ptr [gMap_render_x_i]
            mov ebp, dword ptr [gGraf_data_index]
            mov eax, dword ptr [ecx + 0x3e8]
            cmp edi, eax
            jge L004430d8
            cmp ebp, ebx
            je L004430c5
            add eax, 3
            and al, 0xfc
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            jmp L004430d2
    L004430c5:
            add eax, 3
            and al, 0xfc
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
    L004430d2:
            fstp dword ptr [gMap_render_x]
    L004430d8:
            mov eax, dword ptr [ecx + 0x3ec]
            mov esi, dword ptr [gMap_render_y_i]
            cmp esi, eax
            jge L0044310a
            cmp ebp, ebx
            je L004430f9
            inc eax
            and al, 0xfe
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            jmp L00443104
    L004430f9:
            inc eax
            and al, 0xfe
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
    L00443104:
            fstp dword ptr [gMap_render_y]
    L0044310a:
            mov edx, dword ptr [gBack_screen]
            xor eax, eax
            mov ax, word ptr [edx + 0x34]
            sub eax, dword ptr [gMap_render_width_i]
            sub eax, dword ptr [ecx + 0x3e8]
            cmp edi, eax
            jle L00443146
            cmp ebp, ebx
            je L00443136
            and al, 0xfc
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            jmp L00443140
    L00443136:
            and al, 0xfc
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
    L00443140:
            fstp dword ptr [gMap_render_x]
    L00443146:
            mov edi, dword ptr [gMap_render_height_i]
            xor eax, eax
            mov ax, word ptr [edx + 0x36]
            mov edx, dword ptr [ecx + 0x3ec]
            sub eax, edi
            sub eax, edx
            cmp esi, eax
            jle L00443180
            cmp ebp, ebx
            je L00443170
            and al, 0xfe
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            jmp L0044317a
    L00443170:
            and al, 0xfe
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
    L0044317a:
            fstp dword ptr [gMap_render_y]
    L00443180:
            call SetIntegerMapRenders
            call AdjustRenderScreenSize
    L0044318a:
            cmp dword ptr [gNet_mode], ebx
            jne L0044320c
            mov eax, dword ptr [gProgram_state+0x137c]
            mov ecx, dword ptr [gProgram_state+0x196c]
            and eax, 0x8000000
            je L004431bf
            cmp ecx, ebx
            jne L004431bf
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0x1459
            call DRS3StartSound
            mov dword ptr [gProgram_state+0x196c], eax
            jmp L00443233
    L004431bf:
            cmp eax, ebx
            jne L00443233
            cmp ecx, ebx
            je L00443233
            call S3SoundStillPlaying
            test eax, eax
            je L004431f5
    L004431d0:
            mov ecx, dword ptr [gProgram_state+0x196c]
            call DRS3StopSound
            mov ecx, dword ptr [gEffects_outlet]
            call DRS3StopOutletSound
            mov ecx, dword ptr [gProgram_state+0x196c]
            call S3SoundStillPlaying
            test eax, eax
            jne L004431d0
    L004431f5:
            mov ecx, dword ptr [gProgram_state+0x196c]
            call S3SoundStillPlaying
            test eax, eax
            jne L00443233
            mov dword ptr [gProgram_state+0x196c], ebx
            jmp L00443233
    L0044320c:
            mov eax, dword ptr [gNumber_of_net_players]
            xor esi, esi
            cmp eax, ebx
            jle L00443233
            mov edi, offset gNet_players+0xc8
    L0044321c:
            mov ecx, dword ptr [edi]
            call CheckHorn3D
            mov eax, dword ptr [gNumber_of_net_players]
            inc esi
            add edi, 0xd4
            cmp esi, eax
            jl L0044321c
    L00443233:
            call PDGetTotalTime
            _emit 0x8b
        _emit 0x0d
        _emit 0xf4
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            sub eax, ecx
            add ecx, eax
            mov eax, dword ptr [gProgram_state+0xb0]
            cmp eax, ebx
            _emit 0x89
        _emit 0x0d
        _emit 0xf4
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            je L0044325c
            mov dword ptr [gRecover_timer], ebx
            jmp L004432de
    L0044325c:
            mov eax, dword ptr [gRecover_timer]
            cmp eax, ebx
            je L00443292
            cmp dword ptr [gProgram_state+0x110], ebx
            jne L00443279
            cmp dword ptr [gProgram_state+0x1394], ebx
            je L00443aae
    L00443279:
            call IsCarInTheSea
            test eax, eax
            jne L00443aa9
            _emit 0x8b
        _emit 0x0d
        _emit 0xf4
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            mov dword ptr [gRecover_timer], ebx
    L00443292:
            _emit 0x8b
        _emit 0x35
        _emit 0x80
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            mov eax, ecx
            sub eax, esi
            mov esi, 0xbb8
            cmp eax, 0xc8
            jbe L004432c7
            _emit 0x89
        _emit 0x0d
        _emit 0x80
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            mov edx, 1
            mov ecx, offset gProgram_state+0xac
            call CarWorldOffFallenCheckThingy
            test eax, eax
            je L004432c7
            mov dword ptr [gRecover_timer], esi
    L004432c7:
            call IsCarInTheSea
            test eax, eax
            je L004432de
            cmp dword ptr [gRecover_timer], ebx
            jne L004432de
            mov dword ptr [gRecover_timer], esi
    L004432de:
            cmp dword ptr [gPalette_fade_time], ebx
            je L004433ba
            call GetRaceTime
            mov edi, eax
            mov eax, dword ptr [gPalette_fade_time]
            sub edi, eax
            jns L00443306
            mov dword ptr [gPalette_fade_time], ebx
            _emit 0x89
        _emit 0x1d
        _emit 0x94
        _emit 0xc4
        _emit 0x67
        _emit 0x00
    L00443306:
            cmp edi, 0x1f4
            jl L00443386
            _emit 0xa1
        _emit 0x94
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            mov ebp, dword ptr [esp + 0x24]
            cmp eax, 0x1f4
            jge L0044332c
            mov ecx, ebp
            call FlipUpCar
            xor ecx, ecx
            call PipeSingleSpecial
    L0044332c:
            lea ecx, [edi - 0x3e8]
            mov eax, 0x10624dd3
            shl ecx, 8
            imul ecx
            sar edx, 5
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov esi, edx
            cmp esi, 0x100
            jl L0044336d
            mov dword ptr [gPalette_fade_time], ebx
            _emit 0x89
        _emit 0x1d
        _emit 0x94
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            mov ecx, dword ptr [ebp + 8]
            xor edx, edx
            mov esi, 0x100
            call SetCollisionInfoChildsDoNothing
            jmp L004433a3
    L0044336d:
            mov ecx, dword ptr [ebp + 8]
            mov al, byte ptr [ecx + 0xec]
            test al, al
            jne L004433a3
            mov edx, 1
            call SetCollisionInfoChildsDoNothing
            jmp L004433a3
    L00443386:
            mov ecx, edi
            mov eax, 0x10624dd3
            shl ecx, 8
            imul ecx
            sar edx, 5
            mov eax, edx
            mov esi, 0x100
            shr eax, 0x1f
            add edx, eax
            sub esi, edx
    L004433a3:
            xor ecx, ecx
            cmp esi, ebx
            setle cl
            dec ecx
            and ecx, esi
            call SetFadedPalette
            _emit 0x89
        _emit 0x3d
        _emit 0x94
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            jmp L004433d6
    L004433ba:
            cmp dword ptr [gNet_mode], ebx
            je L004433d6
            call NetGetPlayerStatus
            cmp eax, 8
            jne L004433d6
            mov ecx, 6
            call NetPlayerStatusChanged
    L004433d6:
            cmp dword ptr [gAuto_repair], ebx
            jne L004433f0
            mov ecx, 0x2d
            call KeyIsDown
            test eax, eax
            je L0044373c
    L004433f0:
            cmp dword ptr [gRace_finished], ebx
            jne L0044373c
            cmp dword ptr [gProgram_state+0x280], ebx
            jne L0044373c
            cmp dword ptr [gWait_for_it], ebx
            jne L0044373c
            cmp dword ptr [gEntering_message], ebx
            jne L0044373c
            mov eax, dword ptr [gProgram_state+0x1980]
            cmp eax, ebx
            je L0044343d
            mov cl, byte ptr [eax + 0x4b8]
            test cl, cl
            je L0044343d
            mov ecx, offset gProgram_state+0xac
            call FlipUpCar
    L0044343d:
            cmp dword ptr [gAuto_repair], ebx
            jne L0044346c
            cmp dword ptr [gRepair_last_time], ebx
            jne L0044346c
            call GetTotalTime
            sub eax, dword ptr [gLast_repair_time]
            cmp eax, 0x4b0
            jae L0044346c
            mov esi, 1
            mov dword ptr [gAuto_repair], esi
            jmp L00443471
    L0044346c:
            mov esi, 1
    L00443471:
            call GetTotalTime
            mov dword ptr [gLast_repair_time], eax
            _emit 0xa1
        _emit 0x8c
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            cmp eax, ebx
            mov dword ptr [gRepair_last_time], esi
            jne L00443787
            mov edx, dword ptr [gFrame_period]
            mov ecx, dword ptr [gProgram_state+0x12c]
            push 0x67c3fc
            call RepairCar
            _emit 0x89
        _emit 0x35
        _emit 0x8c
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            fst dword ptr [esp + 0x18]
            _emit 0xd8
        _emit 0x1d
        _emit 0x50
        _emit 0x9c
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            je L004434c1
            _emit 0x89
        _emit 0x1d
        _emit 0x8c
        _emit 0xc4
        _emit 0x67
        _emit 0x00
    L004434c1:
            mov esi, offset gProgram_state+0x58c
    L004434c6:
            _emit 0xd9
        _emit 0x05
        _emit 0xfc
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            _emit 0xd8
        _emit 0x1d
        _emit 0x50
        _emit 0x9c
        _emit 0x58
        _emit 0x00
            mov edi, dword ptr [esi]
            mov dword ptr [esp + 0x20], edi
            fnstsw ax
            test ah, 0x40
            jne L00443514
            fld dword ptr [esp + 0x18]
            _emit 0xd8
        _emit 0x35
        _emit 0xfc
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            sub esp, 8
            fild dword ptr [esp + 0x28]
            fild dword ptr [esp + 0x28]
            fxch st(1)
            fmulp st(2), st(0)
            fstp qword ptr [esp + 0x18]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            call floor
            fsubr qword ptr [esp + 0x18]
            add esp, 8
            call _ftol
            mov ebp, eax
            jmp L00443516
    L00443514:
            xor ebp, ebp
    L00443516:
            test ebp, ebp
            jge L00443522
            mov dword ptr [esi], 0
            jmp L00443531
    L00443522:
            cmp ebp, 0x64
            jl L0044352f
            mov dword ptr [esi], 0x63
            jmp L00443531
    L0044352f:
            mov dword ptr [esi], ebp
    L00443531:
            mov eax, dword ptr [gNet_mode]
            mov ecx, dword ptr [esi]
            test eax, eax
            mov dword ptr [esi + 8], ecx
            je L00443551
            mov edx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [edx + 0x74]
            fld dword ptr [eax*4 + gRepair_cost+0xc]
            jmp L0044355e
    L00443551:
            mov ecx, dword ptr [gProgram_state+0x20]
            fld dword ptr [ecx*4 + gRepair_cost]
    L0044355e:
            mov ecx, dword ptr [esi]
            mov edx, edi
            sub edx, ecx
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [esp + 0x2c], 0
            fild dword ptr [esp + 0x10]
            fmul st(0), st(1)
            fiadd dword ptr [esp + 0x28]
            call _ftol
            _emit 0x8b
        _emit 0x15
        _emit 0xc0
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            sub edi, ebp
            add esi, 0x2c
            add edx, edi
            cmp esi, offset gProgram_state+0x79c
            mov ebx, eax
            fstp st(0)
            _emit 0x89
        _emit 0x15
        _emit 0xc0
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            jl L004434c6
            mov eax, edx
            mov ecx, 0x64
            cdq
            idiv ecx
            mov eax, 0xcccccccd
            xor ebp, ebp
            _emit 0x89
        _emit 0x15
        _emit 0xc0
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            mul ebx
            _emit 0xa1
        _emit 0x84
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            shr edx, 3
            lea ebx, [edx + edx*4]
            shl ebx, 1
            cmp eax, ebp
            jne L004435d4
            cmp ebx, ebp
            jne L004435e5
    L004435d4:
            fld dword ptr [esp + 0x18]
            _emit 0xd8
        _emit 0x1d
        _emit 0x50
        _emit 0x9c
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x40
            jne L00443602
    L004435e5:
            _emit 0x39
        _emit 0x2d
        _emit 0x88
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            jne L00443602
            mov ecx, dword ptr [gXXX_outlet]
            mov edx, 0x1450
            call DRS3StartSound
            _emit 0xa3
        _emit 0x88
        _emit 0xc4
        _emit 0x67
        _emit 0x00
    L00443602:
            mov ecx, offset gProgram_state+0xac
            call StopCarSmoking
            cmp ebx, ebp
            jne L00443627
            fld dword ptr [esp + 0x18]
            _emit 0xd8
        _emit 0x1d
        _emit 0x50
        _emit 0x9c
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x40
            je L00443627
            mov dword ptr [gAuto_repair], ebp
    L00443627:
            cmp dword ptr [gFree_repairs], ebp
            jne L004436d7
            cmp dword ptr [gProgram_state], ebx
            jae L004436d0
            cmp ebx, ebp
            mov edi, ebx
            jle L004436d0
    L00443649:
            cmp dword ptr [gProgram_state+0x1954], ebp
            jne L00443661
            cmp dword ptr [gProgram_state+0x1958], ebp
            jne L00443661
            cmp dword ptr [gProgram_state+0x195c], ebp
            je L004436d0
    L00443661:
            mov edx, 2
            xor ecx, ecx
            call IRandomBetween
            mov ecx, dword ptr [eax*4 + gProgram_state+0x1954]
            cmp ecx, ebp
            je L004436c8
            mov esi, dword ptr [gCurrent_net_game]
            dec ecx
            mov dword ptr [eax*4 + gProgram_state+0x1954], ecx
            mov ecx, dword ptr [gNet_mode]
            mov edx, dword ptr [gProgram_state+0x20]
            cmp ecx, ebp
            je L004436a2
            mov eax, dword ptr [esi + 0x74]
            mov eax, dword ptr [eax*4 + gTrade_in_value_APO+0xc]
            jmp L004436a9
    L004436a2:
            mov eax, dword ptr [edx*4 + gTrade_in_value_APO]
    L004436a9:
            sub edi, eax
            cmp ecx, ebp
            je L004436bb
            mov ecx, dword ptr [esi + 0x74]
            mov eax, dword ptr [ecx*4 + gTrade_in_value_APO+0xc]
            jmp L004436c2
    L004436bb:
            mov eax, dword ptr [edx*4 + gTrade_in_value_APO]
    L004436c2:
            add dword ptr [gProgram_state], eax
    L004436c8:
            cmp edi, ebp
            jg L00443649
    L004436d0:
            mov ecx, ebx
            call SpendCredits
    L004436d7:
            _emit 0xa1
        _emit 0x84
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            add eax, ebx
            _emit 0xa3
        _emit 0x84
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            je L00443789
            cmp dword ptr [gFree_repairs], ebp
            je L004436fe
            mov ecx, 4
            call GetMiscString
            push eax
            jmp L00443727
    L004436fe:
            _emit 0x8b
        _emit 0x15
        _emit 0x84
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            mov ecx, 5
            push edx
            call GetMiscString
            push eax
            lea eax, [esp + 0x38]
            push offset gMatchString_0058fd6c
            push eax
            call sprintf
            add esp, 0x10
            lea ecx, [esp + 0x30]
            push ecx
    L00443727:
            push -4
            push 0x3e8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            jmp L00443789
    L0044373c:
            _emit 0x8b
        _emit 0x0d
        _emit 0x88
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            mov dword ptr [gRepair_last_time], ebx
            cmp ecx, ebx
            _emit 0x89
        _emit 0x1d
        _emit 0x90
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            _emit 0x89
        _emit 0x1d
        _emit 0x84
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            _emit 0x89
        _emit 0x1d
        _emit 0xc0
        _emit 0xc3
        _emit 0x67
        _emit 0x00
            je L00443787
            call S3SoundStillPlaying
            test eax, eax
            je L00443781
    L00443767:
            _emit 0x8b
        _emit 0x0d
        _emit 0x88
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            call DRS3StopSound
            _emit 0x8b
        _emit 0x0d
        _emit 0x88
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            call S3SoundStillPlaying
            test eax, eax
            jne L00443767
    L00443781:
            _emit 0x89
        _emit 0x1d
        _emit 0x88
        _emit 0xc4
        _emit 0x67
        _emit 0x00
    L00443787:
            xor ebp, ebp
    L00443789:
            _emit 0x39
        _emit 0x2d
        _emit 0x8c
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            je L0044379f
            mov edx, dword ptr [gProgram_state+0x1980]
            mov eax, dword ptr [edx + 8]
            _emit 0xa3
        _emit 0x8c
        _emit 0xc4
        _emit 0x67
        _emit 0x00
    L0044379f:
            cmp dword ptr [gToo_poor_for_recovery_timeout], ebp
            je L0044380b
            call PDGetTotalTime
            cmp eax, dword ptr [gToo_poor_for_recovery_timeout]
            jae L00443805
            mov ecx, 0x33
            call PDKeyDown
            test eax, eax
            je L0044380b
            mov ecx, 0x60
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0x3e8
            call NewTextHeadupSlot
            mov ecx, 0x1b
            call DoFancyHeadup
            mov ecx, offset gProgram_state+0xac
            call KnackerThisCar
            xor edx, edx
            mov ecx, 3
            push ebp
            push ebp
            push ebp
            call SendGameplayToHost
            jmp L0044380b
    L00443805:
            mov dword ptr [gToo_poor_for_recovery_timeout], ebp
    L0044380b:
            cmp dword ptr [gRecover_car], ebp
            je L00443a95
            cmp dword ptr [gProgram_state+0x280], ebp
            jne L00443a95
            mov eax, dword ptr [gNet_mode]
            mov ecx, dword ptr [esp + 0x24]
            cmp eax, ebp
            mov dword ptr [gRecover_timer], ebp
            je L0044385b
            cmp ecx, ebp
            je L0044385b
            cmp dword ptr [ecx + 0xc], 8
            jne L0044385b
            call DisableCar
            call GetRaceTime
            mov ecx, 8
            mov dword ptr [gPalette_fade_time], eax
            call NetPlayerStatusChanged
            jmp L00443860
    L0044385b:
            call FlipUpCar
    L00443860:
            mov esi, dword ptr [gNet_mode]
            cmp esi, ebp
            je L00443888
            push 0x58f640
            push -4
            push 0x5dc
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            mov esi, dword ptr [gNet_mode]
    L00443888:
            cmp dword ptr [gRecovery_voucher_count], ebp
            jne L00443a40
            cmp esi, ebp
            je L004438ca
            mov ecx, offset gProgram_state+0xac
            call NetPlayerFromCar
            test eax, eax
            je L004438bc
            mov ecx, offset gProgram_state+0xac
            call NetPlayerFromCar
            cmp dword ptr [eax + 0x80], ebp
            jne L00443a38
    L004438bc:
            mov esi, dword ptr [gNet_mode]
            cmp esi, ebp
            jne L004439ef
    L004438ca:
            mov eax, dword ptr [gProgram_state+0x280]
            mov edi, dword ptr [gProgram_state+0x20]
            cmp eax, ebp
            jne L004439bc
            fild dword ptr [gProgram_state]
            fcomp dword ptr [edi*4 + gRecovery_cost]
            fnstsw ax
            test ah, 1
            je L004439bc
            fld dword ptr [edi*4 + gRecovery_cost]
            call _ftol
            mov ebx, eax
            cmp ebx, ebp
            jle L004439bc
            mov edx, dword ptr [gCurrent_net_game]
    L00443911:
            cmp dword ptr [gProgram_state+0x1954], ebp
            jne L0044392d
            cmp dword ptr [gProgram_state+0x1958], ebp
            jne L0044392d
            cmp dword ptr [gProgram_state+0x195c], ebp
            je L004439c2
    L0044392d:
            mov edx, 2
            xor ecx, ecx
            call IRandomBetween
            mov ecx, dword ptr [eax*4 + gProgram_state+0x1954]
            mov esi, dword ptr [gNet_mode]
            mov edx, dword ptr [gCurrent_net_game]
            cmp ecx, ebp
            je L004439ac
            dec ecx
            cmp esi, ebp
            mov dword ptr [eax*4 + gProgram_state+0x1954], ecx
            mov edi, dword ptr [gProgram_state+0x20]
            je L0044396e
            mov ecx, dword ptr [edx + 0x74]
            mov eax, dword ptr [ecx*4 + gTrade_in_value_APO+0xc]
            jmp L00443975
    L0044396e:
            mov eax, dword ptr [edi*4 + gTrade_in_value_APO]
    L00443975:
            sub ebx, eax
            cmp esi, ebp
            je L00443995
            mov eax, dword ptr [edx + 0x74]
            mov ecx, dword ptr [gProgram_state]
            mov eax, dword ptr [eax*4 + gTrade_in_value_APO+0xc]
            add ecx, eax
            mov dword ptr [gProgram_state], ecx
            jmp L004439b2
    L00443995:
            mov eax, dword ptr [edi*4 + gTrade_in_value_APO]
            mov ecx, dword ptr [gProgram_state]
            add ecx, eax
            mov dword ptr [gProgram_state], ecx
            jmp L004439b2
    L004439ac:
            mov edi, dword ptr [gProgram_state+0x20]
    L004439b2:
            cmp ebx, ebp
            jg L00443911
            jmp L004439c2
    L004439bc:
            mov edx, dword ptr [gCurrent_net_game]
    L004439c2:
            cmp esi, ebp
            je L004439d2
            mov ecx, dword ptr [edx + 0x74]
            fld dword ptr [ecx*4 + gRecovery_cost+0xc]
            jmp L004439d9
    L004439d2:
            fld dword ptr [edi*4 + gRecovery_cost]
    L004439d9:
            call _ftol
            mov ecx, eax
            call SpendCredits
            mov esi, dword ptr [gNet_mode]
            cmp esi, ebp
            je L00443a01
    L004439ef:
            mov edx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [edx + 0x74]
            fld dword ptr [eax*4 + gRecovery_cost+0xc]
            jmp L00443a0e
    L00443a01:
            mov ecx, dword ptr [gProgram_state+0x20]
            fld dword ptr [ecx*4 + gRecovery_cost]
    L00443a0e:
            call _ftol
            push eax
            mov ecx, 7
            call GetMiscString
            lea edx, [esp + 0x34]
            push eax
            push offset gMatchString_0058fd6c
            push edx
            call sprintf
            add esp, 0x10
            lea eax, [esp + 0x30]
            push eax
            jmp L00443a68
    L00443a38:
            cmp dword ptr [gRecovery_voucher_count], ebp
            je L00443a46
    L00443a40:
            dec dword ptr [gRecovery_voucher_count]
    L00443a46:
            mov ecx, 0x30
            call GetMiscString
            lea ecx, [esp + 0x30]
            push eax
            push 0x59101c
            push ecx
            call sprintf
            add esp, 0xc
            lea edx, [esp + 0x30]
            push edx
    L00443a68:
            push -4
            push 0x5dc
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
            call CancelPendingCunningStunt
            xor ecx, ecx
            call PipeSingleSpecial
            mov dword ptr [gRecover_car], ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            mov esp, ebp
            pop ebp
            ret
    L00443a95:
            pop edi
            mov dword ptr [gHad_auto_recover], ebp
            mov dword ptr [gRecover_car], ebp
            pop esi
            pop ebp
            pop ebx
            mov esp, ebp
            pop ebp
            ret
    L00443aa9:
            mov eax, dword ptr [gRecover_timer]
    L00443aae:
            sub eax, dword ptr [gFrame_period]
            cmp eax, ebx
            mov dword ptr [gRecover_timer], eax
            jle L00443acb
            call IsCarInTheSea
            cmp eax, 2
            jne L004432de
    L00443acb:
            mov eax, dword ptr [gNet_mode]
            mov dword ptr [gRecover_timer], ebx
            cmp eax, ebx
            je L00443b7f
            cmp dword ptr [gProgram_state+0x194c], ebx
            jne L00443b47
            call CheckRecoverCost
            test eax, eax
            jne L00443b3f
            mov ecx, 0x60
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0x3e8
            call NewTextHeadupSlot
            mov ecx, 0x1b
            call DoFancyHeadup
            mov ecx, offset gProgram_state+0xac
            call KnackerThisCar
            xor edx, edx
            mov ecx, 3
            push ebx
            push ebx
            push ebx
            call SendGameplayToHost
            mov dword ptr [gHad_auto_recover], 1
            jmp L004432de
    L00443b3f:
            cmp dword ptr [gProgram_state+0x194c], ebx
            je L00443b5b
    L00443b47:
            call GetRaceTime
            mov ecx, dword ptr [gProgram_state+0x194c]
            add eax, 0x1f4
            cmp ecx, eax
            jbe L00443b8f
    L00443b5b:
            call GetRaceTime
            add eax, 0x1f4
            mov dword ptr [gCancel_recover], ebx
            mov dword ptr [gProgram_state+0x194c], eax
            mov dword ptr [gHad_auto_recover], 1
            jmp L004432de
    L00443b7f:
            mov dword ptr [gRecover_car], 1
            mov dword ptr [gProgram_state+0x194c], ebx
    L00443b8f:
            mov dword ptr [gHad_auto_recover], 1
            jmp L004432de
            nop
            nop
    }
}
