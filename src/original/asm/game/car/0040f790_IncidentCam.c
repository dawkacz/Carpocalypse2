/* Original assembly of IncidentCam. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040f790
int C2_NAKED C2_HOOK_FASTCALL IncidentCam(tCar_spec* c, tU32 pTime) {
    __asm {
    L0040f790:
            sub esp, 0x94
            mov eax, dword ptr [gCamera]
            push ebx
            push ebp
            push esi
            lea esi, [eax + 0x2c]
            mov eax, dword ptr [gCamera_incident_mode]
            push edi
            mov edi, ecx
            xor ebp, ebp
            cmp eax, 3
            mov dword ptr [esp + 0x90], edx
            mov dword ptr [esp + 0x70], edi
            mov dword ptr [gPed_actor], ebp
            jne L0040fc6c
            push offset gIncident_time
            push offset gIncident_car_data
            push offset gIncident_towards
            mov edx, offset gCamera_incident_mode
            or ecx, 0xffffffff
            call GetPipeCarStateAtTime
            test eax, eax
            jne L0040f7f4
            mov eax, 3
            mov dword ptr [gCamera_incident_mode], eax
            jmp L0040fc76
    L0040f7f4:
            cmp dword ptr [gIncident_time], ebp
            jge L0040f814
            call ARGetReplayDirection
            test eax, eax
            jl L0040f814
            mov eax, 3
            mov dword ptr [gCamera_incident_mode], eax
            jmp L0040fc76
    L0040f814:
            mov eax, dword ptr [gIncident_time]
            cdq
            xor eax, edx
            sub eax, edx
            cmp eax, 0x9c4
            jle L0040f834
            mov eax, 3
            mov dword ptr [gCamera_incident_mode], eax
            jmp L0040fc76
    L0040f834:
            lea ecx, [esp + 0x2c]
            lea edx, [esp + 0x94]
            push ecx
            lea ecx, [esp + 0x78]
            push edx
            push ecx
            lea edx, [esp + 0x3c]
            mov ecx, eax
            call GetPipeCarStateAtTime
            test eax, eax
            je L0040f904
    L0040f859:
            inc ebp
            cmp ebp, 0xa
            jg L0040f904
            mov ebx, dword ptr [esp + 0x2c]
            mov eax, ebx
            cdq
            mov ecx, eax
            xor ecx, edx
            sub ecx, edx
            cmp ecx, 0xdac
            jg L0040f904
            mov edx, dword ptr [esp + 0x30]
            mov eax, dword ptr [gCamera_incident_mode]
            cmp edx, eax
            jl L0040f89c
            jne L0040f8e1
            fld dword ptr [esp + 0x74]
            fcomp dword ptr [gIncident_towards]
            fnstsw ax
            test ah, 1
            jne L0040f8e1
    L0040f89c:
            mov eax, dword ptr [esp + 0x94]
            mov dword ptr [gCamera_incident_mode], edx
            mov dword ptr [gIncident_car_data], eax
            mov eax, dword ptr [esp + 0x98]
            mov dword ptr [gIncident_car_data+0x4], eax
            mov eax, dword ptr [esp + 0x9c]
            mov dword ptr [gIncident_car_data+0x8], eax
            mov eax, dword ptr [esp + 0xa0]
            mov dword ptr [gIncident_car_data+0xc], eax
            mov eax, dword ptr [esp + 0x74]
            mov dword ptr [gIncident_towards], eax
            mov dword ptr [gIncident_time], ebx
    L0040f8e1:
            lea edx, [esp + 0x2c]
            lea eax, [esp + 0x94]
            push edx
            lea edx, [esp + 0x78]
            push eax
            push edx
            lea edx, [esp + 0x3c]
            call GetPipeCarStateAtTime
            test eax, eax
            jne L0040f859
    L0040f904:
            mov eax, dword ptr [gIncident_time]
            cdq
            mov ecx, eax
            xor ecx, edx
            sub ecx, edx
            cmp ecx, 0x9c4
            jle L0040f927
            mov eax, 3
            mov dword ptr [gCamera_incident_mode], eax
            jmp L0040fc76
    L0040f927:
            mov eax, dword ptr [gCamera_incident_mode]
            sub eax, 0
            je L0040fc52
            sub eax, 2
            jne L0040fc52
            fld dword ptr [gIncident_towards]
            fcomp dword ptr [gMatchFloat_00589470]
            fnstsw ax
            test ah, 1
            je L0040f960
            mov eax, 3
            mov dword ptr [gCamera_incident_mode], eax
            jmp L0040fc76
    L0040f960:
            lea eax, [esp + 0x2c]
            lea edx, [esp + 0x20]
            push eax
            push edx
            lea ebx, [edi + 0x4c]
            push ecx
            push -1
            push 0x47c35000
            mov edx, ebx
            mov ecx, edi
            call ScanCarsPositions
            mov eax, dword ptr [esp + 0x2c]
            test eax, eax
            je L0040fc48
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x20]
            _emit 0xd8
        _emit 0x23
            fxch st(1)
            fsub dword ptr [edi + 0x50]
            fld dword ptr [esp + 0x28]
            fsub dword ptr [edi + 0x54]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fst dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp qword ptr [gDOUBLE_00589478]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L0040fc48
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x20]
            fsub dword ptr [gIncident_car_data]
            fxch st(1)
            fsub dword ptr [gIncident_car_data+0x4]
            fld dword ptr [esp + 0x28]
            fsub dword ptr [gIncident_car_data+0x8]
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
            fld dword ptr [esp + 0x24]
            fsub dword ptr [gMatchFloat_00589480]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x10]
            fcom dword ptr [gFLOAT_00589430]
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            fnstsw ax
            test ah, 0x41
            jne L0040fa4c
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x3c]
            fstp st(0)
            jmp L0040fa68
    L0040fa4c:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
            mov dword ptr [esp + 0x3c], 0
    L0040fa68:
            fld dword ptr [esp + 0x3c]
            fadd st(0), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fld dword ptr [gFLOAT_00589418]
            fxch st(2)
            fadd st(0), st(0)
            fld dword ptr [esp + 0x50]
            fxch st(4)
            fst dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x3c]
            fxch st(3)
            fst dword ptr [esp + 0x34]
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fxch st(4)
            fadd dword ptr [esp + 0x38]
            fxch st(3)
            fstp dword ptr [esp + 0x10]
            fxch st(3)
            fsub dword ptr [esp + 0x10]
            fxch st(2)
            fst dword ptr [esp + 0x50]
            fxch st(2)
            fst dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x44], 0
            push 0
            fld dword ptr [esp + 0x48]
            fadd dword ptr [esp + 0x54]
            fxch st(3)
            fsub dword ptr [esp + 0x48]
            fxch st(4)
            fsubr dword ptr [esp + 0x14]
            fxch st(3)
            fstp dword ptr [esp + 0x80]
            fxch st(3)
            fstp dword ptr [esp + 0x60]
            fxch st(1)
            fst dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x38]
            fadd dword ptr [esp + 0x24]
            fxch st(2)
            fadd dword ptr [esp + 0x2c]
            fxch st(2)
            fst dword ptr [esp + 0x50]
            fxch st(2)
            fst dword ptr [esp + 0x58]
            fxch st(3)
            fadd dword ptr [esp + 0x50]
            fxch st(1)
            fadd dword ptr [esp + 0x58]
            fxch st(2)
            fsub dword ptr [esp + 0x44]
            fxch st(3)
            fsub dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x7c]
            fxch st(1)
            fstp dword ptr [esp + 0x84]
            fxch st(1)
            fstp dword ptr [esp + 0x5c]
            push 1
            push 0
            fstp dword ptr [esp + 0x6c]
            lea edx, [esp + 0x84]
            lea ecx, [esp + 0x2c]
            call CollideCamera2
            lea edx, [esp + 0x58]
            lea ecx, [esp + 0x20]
            push 0
            push 1
            push 0
            call CollideCamera2
            fld dword ptr [esp + 0x78]
            fld dword ptr [esp + 0x7c]
            fld dword ptr [esp + 0x80]
            fld dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x60]
            fxch st(5)
            fsub dword ptr [esp + 0x20]
            fxch st(4)
            fsub dword ptr [esp + 0x24]
            fxch st(3)
            fsub dword ptr [esp + 0x28]
            fxch st(2)
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            fsub dword ptr [esp + 0x24]
            fxch st(5)
            fsub dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            fxch st(4)
            fstp dword ptr [esp + 0x50]
            fxch st(3)
            fstp dword ptr [esp + 0x54]
            fld st(1)
            fld st(1)
            fld dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fxch st(3)
            fmul st(0), st(5)
            fld st(6)
            fxch st(3)
            fmul st(0), st(5)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x54]
            fxch st(3)
            fmul st(0), st(7)
            faddp st(2), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x50]
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            faddp st(2), st(0)
            fxch st(1)
            fcompp
            fxch st(2)
            fstp st(0)
            fxch st(1)
            fstp st(0)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0040fc10
            mov eax, dword ptr [esp + 0x7c]
            mov ecx, dword ptr [esp + 0x80]
            fld dword ptr [esp + 0x78]
            mov dword ptr [esp + 0x38], eax
            mov dword ptr [esp + 0x3c], ecx
            jmp L0040fc24
    L0040fc10:
            mov edx, dword ptr [esp + 0x5c]
            mov eax, dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x58]
            mov dword ptr [esp + 0x38], edx
            mov dword ptr [esp + 0x3c], eax
    L0040fc24:
            mov ecx, dword ptr [gCamera]
            fstp dword ptr [ecx + 0x50]
            fld dword ptr [esp + 0x38]
            mov edx, dword ptr [gCamera]
            fstp dword ptr [edx + 0x54]
            fld dword ptr [esp + 0x3c]
            mov eax, dword ptr [gCamera]
            fstp dword ptr [eax + 0x58]
            jmp L0040fc52
    L0040fc48:
            mov dword ptr [gCamera_incident_mode], 3
    L0040fc52:
            call GetTotalTime
            mov ecx, dword ptr [gIncident_time]
            add ecx, eax
            mov eax, dword ptr [gCamera_incident_mode]
            mov dword ptr [gIncident_time], ecx
            jmp L0040fc76
    L0040fc6c:
            mov dword ptr [gCamera_incident_flag], 1
    L0040fc76:
            cmp eax, 3
            je L0040fd1a
            sub eax, 0
            je L00410009
            dec eax
            je L0040fe20
            dec eax
            je L0040fd27
            mov dword ptr [gCamera_incident_mode], 3
    L0040fca0:
            cmp dword ptr [gCamera_incident_mode], 3
            je L0040fcb9
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L0040fcb9:
            cmp dword ptr [gIncident_camera_stack], 1
            jle L0040fcd8
            mov ecx, dword ptr [esp + 0x70]
            call SetUpPanningCamera
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L0040fcd8:
            mov edx, dword ptr [gIncident_camera_stack]
            mov ecx, dword ptr [esp + 0x70]
            inc edx
            mov dword ptr [gIncident_camera_stack], edx
            mov edx, dword ptr [esp + 0x90]
            call L0040f790
            test eax, eax
            mov eax, dword ptr [gIncident_camera_stack]
            je L0040fd14
            dec eax
            mov dword ptr [gIncident_camera_stack], eax
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L0040fd14:
            dec eax
            mov dword ptr [gIncident_camera_stack], eax
    L0040fd1a:
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L0040fd27:
            lea ebx, [edi + 0x4c]
            mov edx, esi
            mov ecx, ebx
            call PangToCamera
            fld dword ptr [esi + 0x24]
            _emit 0xd8
        _emit 0x23
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x28]
            fsub dword ptr [edi + 0x50]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x2c]
            fsub dword ptr [edi + 0x54]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x2c]
            call GetTotalTime
            sub eax, dword ptr [gIncident_time]
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fabs
            fcomp dword ptr [gMatchFloat_00589488]
            fnstsw ax
            test ah, 0x41
            jne L0040fd9e
            mov dword ptr [gCamera_incident_mode], 3
    L0040fd9e:
            call ARReplayPlaying
            test eax, eax
            je L0040fdb4
            call GetTotalTime
            cmp dword ptr [gIncident_time], eax
            jmp L0040fdbf
    L0040fdb4:
            call GetTotalTime
            cmp eax, dword ptr [gIncident_time]
    L0040fdbf:
            sbb eax, eax
            neg eax
            test eax, eax
            je L0040fca0
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gFLOAT_0058948c]
            fnstsw ax
            test ah, 0x41
            je L0040fffa
            fld dword ptr [esi + 0x24]
            _emit 0xd8
        _emit 0x23
            lea ecx, [esp + 0x30]
            lea edx, [esp + 0x10]
            push ecx
            lea eax, [esp + 0x5c]
            push edx
            push eax
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esi + 0x28]
            fsub dword ptr [ebx + 4]
            lea edx, [esp + 0x4c]
            mov ecx, ebx
            fstp dword ptr [esp + 0x50]
            fld dword ptr [esi + 0x2c]
            fsub dword ptr [ebx + 8]
            fstp dword ptr [esp + 0x54]
            call FindFace
            fld dword ptr [esp + 0x10]
            jmp L0040ffe9
    L0040fe20:
            mov eax, dword ptr [gIncident_car_data]
            lea ebp, [edi + 0x4c]
            fld dword ptr [eax + 0x4c]
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            lea ebx, [eax + 0x4c]
            lea ecx, [eax + 0x50]
            add eax, 0x54
            mov dword ptr [esp + 0x10], eax
            fstp dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [edi + 0x50]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            _emit 0xd9
        _emit 0x00
            fsub dword ptr [edi + 0x54]
            fxch st(1)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L0040fe8a
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fmul dword ptr [esp + 0x14]
            fld dword ptr [gFLOAT_00589418]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp st(3)
            jmp L0040fea0
    L0040fe8a:
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
            fld dword ptr [gFLOAT_00589418]
    L0040fea0:
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fadd st(0), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            lea edi, [esi + 0x24]
            mov eax, dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x1c]
            push 0
            push 1
            _emit 0xd8
        _emit 0x03
            push 0
            mov edx, edi
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [esp + 0x24]
            _emit 0xd8
        _emit 0x01
            mov ecx, ebx
            fstp dword ptr [esi + 0x28]
            fld dword ptr [esi + 0x28]
            fld dword ptr [esp + 0x28]
            _emit 0xd8
        _emit 0x00
            fxch st(1)
            _emit 0xd8
        _emit 0x25
        _emit 0x90
        _emit 0x94
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fstp dword ptr [esi + 0x2c]
            fstp dword ptr [esi + 0x28]
            call CollideCamera2
            mov edx, esi
            mov ecx, ebx
            call PangToCamera
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            mov eax, dword ptr [esp + 0x70]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x28]
            fsub dword ptr [eax + 0x50]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x2c]
            fsub dword ptr [eax + 0x54]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x2c]
            call GetTotalTime
            sub eax, dword ptr [gIncident_time]
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fabs
            fcomp dword ptr [gMatchFloat_00589488]
            fnstsw ax
            test ah, 0x41
            jne L0040ff70
            mov dword ptr [gCamera_incident_mode], 3
    L0040ff70:
            call ARReplayPlaying
            test eax, eax
            je L0040ff86
            call GetTotalTime
            cmp dword ptr [gIncident_time], eax
            jmp L0040ff91
    L0040ff86:
            call GetTotalTime
            cmp eax, dword ptr [gIncident_time]
    L0040ff91:
            sbb eax, eax
            neg eax
            test eax, eax
            je L0040fca0
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gFLOAT_0058948c]
            fnstsw ax
            test ah, 0x41
            je L0040fffa
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            lea ecx, [esp + 0x30]
            lea edx, [esp + 0x10]
            push ecx
            lea eax, [esp + 0x5c]
            push edx
            push eax
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [edi + 4]
            fsub dword ptr [ebp + 4]
            lea edx, [esp + 0x4c]
            mov ecx, ebp
            fstp dword ptr [esp + 0x50]
            fld dword ptr [edi + 8]
            fsub dword ptr [ebp + 8]
            fstp dword ptr [esp + 0x54]
            call FindFace
            fld dword ptr [esp + 0x10]
    L0040ffe9:
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            je L0040fca0
    L0040fffa:
            mov dword ptr [gCamera_incident_mode], 3
            jmp L0040fca0
    L00410009:
            mov ecx, dword ptr [esi + 0x24]
            mov eax, dword ptr [esi + 0x2c]
            mov edx, dword ptr [esi + 0x28]
            lea ebx, [esi + 0x24]
            mov dword ptr [esp + 0x40], ecx
            mov ecx, dword ptr [gIncident_car_data]
            mov dword ptr [esp + 0x48], eax
            mov eax, dword ptr [gIncident_car_data+0x4]
            mov dword ptr [esp + 0x44], edx
            mov dword ptr [gPed_actor], ecx
            mov edx, dword ptr [eax + 0x58]
            mov ebp, eax
            mov eax, dword ptr [eax + 0x50]
            push offset gProgram_state+0x1ba0
            push edx
            push eax
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x3c]
            call XZToColumnXZ
            mov eax, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x10]
            and eax, 0xff
            and ecx, 0xff
            lea edx, [eax + eax*2]
            mov eax, dword ptr [gProgram_state+0x1bb8]
            mov ecx, dword ptr [eax + ecx*4]
            mov eax, dword ptr [ebp + 0xc]
            mov edx, dword ptr [ecx + edx*4]
            cmp edx, eax
            jne L00410086
            push ebp
            call BrActorRemove
            add esp, 4
            mov ebp, 1
            jmp L00410088
    L00410086:
            xor ebp, ebp
    L00410088:
            mov eax, dword ptr [gIncident_car_data]
            mov ecx, dword ptr [eax + 0x50]
            mov dword ptr [esp + 0x64], ecx
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [esp + 0x68], edx
            mov eax, dword ptr [eax + 0x58]
            mov dword ptr [esp + 0x6c], eax
            mov eax, dword ptr [edi + 0x10]
            test eax, eax
            mov dword ptr [gIncident_car_data+0x4], eax
            je L004100d1
            mov ecx, dword ptr [edi + 0x4c]
            mov edx, dword ptr [edi + 0x50]
            mov eax, dword ptr [edi + 0x54]
            mov dword ptr [esp + 0x84], ecx
            mov dword ptr [esp + 0x88], edx
            mov dword ptr [esp + 0x8c], eax
            jmp L0041017b
    L004100d1:
            _emit 0xa1
        _emit 0x18
        _emit 0x00
        _emit 0x00
        _emit 0x00
            test eax, eax
            je L00410155
            mov ecx, eax
            mov edx, eax
            lea eax, [esp + 0x14]
            push 0x2c
            fld dword ptr [ecx + 0x40]
            fsub dword ptr [edx + 0x34]
            push eax
            lea ecx, [esp + 0x8c]
            push ecx
            fstp dword ptr [esp + 0x20]
            _emit 0x8b
        _emit 0x15
        _emit 0x18
        _emit 0x00
        _emit 0x00
        _emit 0x00
            fld dword ptr [esp + 0x20]
            fld dword ptr [edx + 0x44]
            mov eax, edx
            fsub dword ptr [eax + 0x38]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589494]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            _emit 0x8b
        _emit 0x0d
        _emit 0x18
        _emit 0x00
        _emit 0x00
        _emit 0x00
            fld dword ptr [esp + 0x24]
            fld dword ptr [ecx + 0x48]
            mov edx, ecx
            fsub dword ptr [edx + 0x3c]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589494]
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589494]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            call BrMatrix34ApplyP
            add esp, 0xc
            jmp L0041017b
    L00410155:
            _emit 0xa1
        _emit 0x50
        _emit 0x00
        _emit 0x00
        _emit 0x00
            mov dword ptr [esp + 0x84], eax
            _emit 0x8b
        _emit 0x0d
        _emit 0x54
        _emit 0x00
        _emit 0x00
        _emit 0x00
            mov dword ptr [esp + 0x88], ecx
            _emit 0x8b
        _emit 0x15
        _emit 0x58
        _emit 0x00
        _emit 0x00
        _emit 0x00
            mov dword ptr [esp + 0x8c], edx
    L0041017b:
            call GetTotalTime
            cmp eax, dword ptr [gIncident_time]
            jb L00410196
            call ARGetReplayDirection
            cmp eax, 1
            je L004102e4
    L00410196:
            fld dword ptr [esp + 0x6c]
            fld dword ptr [esp + 0x64]
            fsub dword ptr [esp + 0x84]
            fxch st(1)
            fsub dword ptr [esp + 0x8c]
            fld st(1)
            fmul st(0), st(2)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L004101ed
            fdivr qword ptr [gOne_00589438]
            mov dword ptr [esp + 0x18], 0
            fld st(0)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            fstp st(0)
            jmp L0041020b
    L004101ed:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x14], 0x3f800000
            mov dword ptr [esp + 0x18], 0
            mov dword ptr [esp + 0x1c], 0
    L0041020b:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [gFLOAT_00589418]
            fxch st(2)
            fmul dword ptr [gMatchFloat_00589498]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589498]
            fld dword ptr [gFLOAT_00589418]
            fxch st(2)
            fsub st(0), st(3)
            fxch st(1)
            fsubr st(0), st(3)
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            mov eax, dword ptr [gCamera_incident_direction]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            test eax, eax
            fstp dword ptr [esp + 0x28]
            fstp st(0)
            je L00410270
            fld dword ptr [esp + 0x20]
            fchs
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fchs
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fchs
            fstp dword ptr [esp + 0x28]
    L00410270:
            call ARReplayPlaying
            fld dword ptr [esp + 0x20]
            test eax, eax
            je L004102a3
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fadd dword ptr [esp + 0x14]
            fxch st(1)
            fadd dword ptr [esp + 0x18]
            fxch st(2)
            fadd dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
    L004102a3:
            fld dword ptr [esp + 0x64]
            fadd st(0), st(1)
            push 0
            push 1
            push 0
            mov edx, ebx
            lea ecx, [esp + 0x70]
            _emit 0xd9
        _emit 0x1b
            fstp st(0)
            fld dword ptr [esp + 0x74]
            fadd dword ptr [esp + 0x30]
            fstp dword ptr [esi + 0x28]
            fld dword ptr [esi + 0x28]
            fld dword ptr [esp + 0x78]
            fadd dword ptr [esp + 0x34]
            fxch st(1)
            fsub dword ptr [gMatchFloat_0058949c]
            fxch st(1)
            fstp dword ptr [esi + 0x2c]
            fstp dword ptr [esi + 0x28]
            call CollideCamera2
    L004102e4:
            mov edx, esi
            lea ecx, [esp + 0x64]
            call PangToCamera
            mov eax, dword ptr [gIncident_car_data+0x4]
            _emit 0xd9
        _emit 0x03
            fsub dword ptr [eax + 0x50]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x28]
            fsub dword ptr [eax + 0x54]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x2c]
            fsub dword ptr [eax + 0x58]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x2c]
            call GetTotalTime
            sub eax, dword ptr [gIncident_time]
            cdq
            xor eax, edx
            sub eax, edx
            cmp eax, 0x9c4
            jle L00410354
            mov dword ptr [gCamera_incident_mode], 3
    L00410354:
            call ARReplayPlaying
            test eax, eax
            je L00410372
            call GetTotalTime
            mov ecx, dword ptr [gIncident_time]
            add ecx, 0x12c
            cmp ecx, eax
            jmp L00410385
    L00410372:
            call GetTotalTime
            mov edx, dword ptr [gIncident_time]
            add edx, 0xfffffda8
            cmp eax, edx
    L00410385:
            sbb eax, eax
            neg eax
            test eax, eax
            je L004103f6
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gFLOAT_0058948c]
            fnstsw ax
            test ah, 0x41
            je L004103ec
            mov eax, dword ptr [gIncident_car_data+0x4]
            lea edx, [esp + 0x30]
            _emit 0xd9
        _emit 0x03
            fsub dword ptr [eax + 0x50]
            lea ecx, [eax + 0x50]
            push edx
            lea eax, [esp + 0x14]
            lea edx, [esp + 0x7c]
            push eax
            push edx
            fstp dword ptr [esp + 0x64]
            fld dword ptr [ebx + 4]
            fsub dword ptr [ecx + 4]
            lea edx, [esp + 0x64]
            fstp dword ptr [esp + 0x68]
            fld dword ptr [ebx + 8]
            fsub dword ptr [ecx + 8]
            fstp dword ptr [esp + 0x6c]
            call FindFace
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            je L004103f6
    L004103ec:
            mov dword ptr [gCamera_incident_mode], 3
    L004103f6:
            test ebp, ebp
            je L00410446
            mov eax, dword ptr [gIncident_car_data+0x4]
            push offset gProgram_state+0x1ba0
            mov edi, eax
            mov ecx, dword ptr [eax + 0x58]
            mov edx, dword ptr [eax + 0x50]
            push ecx
            push edx
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x3c]
            call XZToColumnXZ
            mov eax, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x10]
            and eax, 0xff
            and ecx, 0xff
            push edi
            lea edx, [eax + eax*2]
            mov eax, dword ptr [gProgram_state+0x1bb8]
            mov ecx, dword ptr [eax + ecx*4]
            mov edx, dword ptr [ecx + edx*4]
            push edx
            call BrActorAdd
            add esp, 8
    L00410446:
            fld dword ptr [esp + 0x6c]
            fld dword ptr [esp + 0x64]
            _emit 0xd8
        _emit 0x23
            fxch st(1)
            fsub dword ptr [esi + 0x2c]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fcomp qword ptr [gMatchDouble_005894a0]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0040fca0
            mov ecx, dword ptr [esp + 0x44]
            mov edx, dword ptr [esp + 0x48]
            mov eax, dword ptr [esp + 0x40]
            mov dword ptr [esi + 0x28], ecx
            mov dword ptr [esi + 0x2c], edx
            pop edi
            pop esi
            mov dword ptr [ebx], eax
            pop ebp
            mov dword ptr [gPed_actor], 0
            xor eax, eax
            pop ebx
            add esp, 0x94
            ret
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
