/* Original assembly of PollCarControls. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00443e80
void C2_NAKED C2_HOOK_FASTCALL PollCarControls(tU32 pTime_difference) {
    __asm {
            sub esp, 0x14
            push ebx
            push ebp
            push esi
            push edi
            or edi, 0xffffffff
            xor esi, esi
            mov ebx, edi
            mov ebp, edi
            mov dword ptr [esp + 0x1c], edi
            mov dword ptr [esp + 0x20], edi
            call CheckKeysForMouldiness
            mov eax, dword ptr [gEntering_message]
            test eax, eax
            je L00443eb1
            mov dword ptr [gProgram_state+0x137c], esi
            jmp L00444244
    L00443eb1:
            mov ecx, dword ptr [gKey_mapping+0xbc]
            mov eax, 0x8f
            cmp ecx, eax
            jge L00443eef
            cmp dword ptr [gKey_mapping+0xc0], eax
            jge L00443eef
            mov ecx, 0x2f
            call KeyIsDownNoMouldiness
            test eax, eax
            je L00443edb
            mov esi, 0x10000
    L00443edb:
            mov ecx, 0x30
            call KeyIsDownNoMouldiness
            test eax, eax
            je L00443eef
            or esi, 0x20000
    L00443eef:
            test esi, 0x30000
            jne L00443f3b
            call PDIsJoystickDPadEnabled
            test eax, eax
            je L00443f25
            mov ecx, dword ptr [gJoy_array]
            mov eax, 0xa
            cmp ecx, eax
            jle L00443f15
            or esi, 0x10000
    L00443f15:
            cmp dword ptr [gJoy_array+0x4], eax
            jle L00443f3b
            or esi, 0x20000
            jmp L00443f3b
    L00443f25:
            mov ebx, dword ptr [gJoy_array]
            mov ebp, dword ptr [gJoy_array+0x4]
            test ebx, ebx
            jge L00443f3b
            test ebp, ebp
            jge L00443f3b
            xor ebx, ebx
    L00443f3b:
            mov ecx, 0xd
            call KeyIsDownNoMouldiness
            test eax, eax
            je L00443f4f
            or esi, 0x800000
    L00443f4f:
            mov ecx, 0x36
            call KeyIsDownNoMouldiness
            test eax, eax
            mov eax, dword ptr [gRace_finished]
            jne L00443f6a
            test eax, eax
            je L00444047
    L00443f6a:
            mov ecx, dword ptr [gInstant_handbrake]
            test ecx, ecx
            je L00444041
            test eax, eax
            jne L00444041
            mov ecx, dword ptr [gProgram_state+0xb4]
            mov dword ptr [gProgram_state+0x13ec], eax
            mov eax, dword ptr [gProgram_state+0x1394]
            fld dword ptr [ecx + 0x68]
            fld dword ptr [ecx + 0x6c]
            fld dword ptr [ecx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            test eax, eax
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            je L00444007
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gMatchFloat_00589c90]
            fnstsw ax
            test ah, 0x41
            jne L00444007
            mov ecx, 0x29
            call PratcamEvent
            xor edi, edi
    L00443fe6:
            mov ecx, dword ptr [gXXX_outlet]
            lea edx, [edi + 0x2328]
            call DRS3StartSound
            inc edi
            cmp edi, 5
            jl L00443fe6
            mov ecx, dword ptr [gProgram_state+0xb4]
            mov edi, dword ptr [esp + 0x1c]
    L00444007:
            fld dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x1d
        _emit 0x94
        _emit 0x9c
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L00444028
            mov ecx, offset gMatchData_00591020
            call PDPlayFFBEffect
            mov ecx, dword ptr [gProgram_state+0xb4]
    L00444028:
            xor eax, eax
            mov dword ptr [ecx + 0x68], eax
            mov ecx, dword ptr [gProgram_state+0xb4]
            mov dword ptr [ecx + 0x6c], eax
            mov edx, dword ptr [gProgram_state+0xb4]
            mov dword ptr [edx + 0x70], eax
            jmp L00444047
    L00444041:
            or esi, 0x100000
    L00444047:
            mov ecx, 0x31
            call KeyIsDownNoMouldiness
            test eax, eax
            je L00444076
            mov eax, dword ptr [gRace_finished]
            test eax, eax
            jne L00444076
            mov eax, dword ptr [gProgram_state+0x280]
            test eax, eax
            jne L00444076
            mov eax, dword ptr [gWait_for_it]
            test eax, eax
            jne L00444076
            or esi, 0x40000
    L00444076:
            test esi, 0x40000
            jne L004440ac
            call PDIsJoystickDPadEnabled
            test eax, eax
            je L00444098
            cmp dword ptr [gJoy_array+0x8], 0xa
            jle L004440ac
            or esi, 0x40000
            jmp L004440ac
    L00444098:
            call HasCurrentJoystick
            test eax, eax
            je L004440ac
            mov eax, dword ptr [gJoy_array+0x8]
            mov dword ptr [esp + 0x1c], eax
            mov edi, eax
    L004440ac:
            mov ecx, 0x32
            call KeyIsDownNoMouldiness
            test eax, eax
            je L004440db
            mov eax, dword ptr [gRace_finished]
            test eax, eax
            jne L004440db
            mov eax, dword ptr [gProgram_state+0x280]
            test eax, eax
            jne L004440db
            mov eax, dword ptr [gWait_for_it]
            test eax, eax
            jne L004440db
            or esi, 0x80000
    L004440db:
            test esi, 0x80000
            jne L00444110
            call PDIsJoystickDPadEnabled
            test eax, eax
            je L004440fd
            cmp dword ptr [gJoy_array+0xc], 0xa
            jle L00444110
            or esi, 0x80000
            jmp L00444110
    L004440fd:
            call HasCurrentJoystick
            test eax, eax
            je L00444110
            mov ecx, dword ptr [gJoy_array+0xc]
            mov dword ptr [esp + 0x20], ecx
    L00444110:
            mov eax, dword ptr [gCredit_multiplier]
            test eax, eax
            je L0044417b
            mov eax, dword ptr [esp + 0x20]
            mov ecx, esi
            mov dword ptr [esp + 0x1c], eax
            mov eax, ebx
            mov ebx, ebp
            mov ebp, eax
            mov eax, esi
            and esi, 0x40000
            shr eax, 0x13
            and eax, 1
            and ecx, 0xfff7ffff
            shl esi, 1
            or ecx, esi
            and eax, 1
            and ecx, 0xfffbffff
            mov dword ptr [esp + 0x20], edi
            shl eax, 0x12
            or ecx, eax
            mov edi, dword ptr [esp + 0x1c]
            mov eax, ecx
            mov edx, ecx
            shr eax, 0x10
            and eax, 1
            and edx, 0xfffcffff
            and eax, 1
            shl eax, 0x11
            shr ecx, 1
            or edx, eax
            and ecx, 0x10000
            or edx, ecx
            mov esi, edx
    L0044417b:
            mov ecx, 0x38
            call KeyIsDownNoMouldiness
            test eax, eax
            je L004441f0
            mov eax, dword ptr [gProgram_state+0x1408]
            test eax, eax
            jl L004441f0
            mov ecx, dword ptr [gProgram_state+0x137c]
            or esi, 0x4000000
            test esi, 0x40000
            mov dword ptr [gProgram_state+0x140c], 1
            jne L004441d0
            cmp edi, 0x7d00
            jg L004441d0
            cmp eax, 1
            jle L004441da
            mov edx, ecx
            not edx
            shr edx, 0x1a
            and edx, 1
            sub eax, edx
            mov dword ptr [gProgram_state+0x1408], eax
            jmp L004441da
    L004441d0:
            mov dword ptr [gProgram_state+0x1370], 0
    L004441da:
            mov eax, dword ptr [gCountdown]
            test eax, eax
            je L004441f0
            test ecx, 0x4000000
            jne L004441f0
            call JumpTheStart
    L004441f0:
            mov eax, dword ptr [gCar_flying]
            test eax, eax
            je L00444221
            mov ecx, 0xe
            call KeyIsDownNoMouldiness
            test eax, eax
            je L0044420d
            or esi, 0x200000
    L0044420d:
            mov ecx, 0xc
            call KeyIsDownNoMouldiness
            test eax, eax
            je L00444221
            or esi, 0x400000
    L00444221:
            mov ecx, 0x3b
            call KeyIsDownNoMouldiness
            test eax, eax
            je L0044423e
            mov eax, dword ptr [gEntering_message]
            test eax, eax
            jne L0044423e
            or esi, 0x8000000
    L0044423e:
            mov dword ptr [gProgram_state+0x137c], esi
    L00444244:
            mov eax, dword ptr [esp + 0x20]
            mov dword ptr [gProgram_state+0x1388], edi
            pop edi
            mov dword ptr [gProgram_state+0x1384], ebp
            pop esi
            mov dword ptr [gProgram_state+0x1380], ebx
            pop ebp
            mov dword ptr [gProgram_state+0x138c], eax
            pop ebx
            add esp, 0x14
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
