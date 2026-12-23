/* Original assembly of InitForceFeedback. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00457760
int C2_NAKED C2_HOOK_FASTCALL InitForceFeedback(void) {
    __asm {
    L00457760:
            mov eax, dword ptr [gCountEnumeratedJoystickDinputDevices]
            sub esp, 0x15c
            push ebx
            xor ebx, ebx
            push ebp
            push esi
            cmp eax, ebx
            push edi
            mov ebp, 1
            jne L004578ca
            mov eax, dword ptr [gDirectInputJoystickHandle]
            cmp eax, ebx
            jne L004577fc
            mov ecx, 0x10
            xor eax, eax
            mov edi, offset gDirectInputJoystickDevices
            mov edx, offset gDirectInputJoystickInfos+0x4
            rep stosd
    L0045779a:
            mov dword ptr [edx - 4], ebx
            mov dword ptr [edx], ebx
            mov dword ptr [edx + 4], ebx
            mov byte ptr [edx + 8], 0
            mov dword ptr [edx + 0x5c], ebx
            mov dword ptr [edx + 0x60], ebx
            add edx, 0x68
            cmp edx, offset gMatchData_0079e044
            jl L0045779a
            push ebx
            mov ecx, 0x1e
            xor eax, eax
            mov edi, offset gDirectInputEffects
            push offset gDirectInputJoystickHandle
            push 0x500
            rep stosd
            push ebx
            mov dword ptr [gJoystickFFB], ebx
            mov dword ptr [gCountEnumeratedJoystickDinputDevices], ebx
            _emit 0xff
        _emit 0x15
        _emit 0x98
        _emit 0x90
        _emit 0x58
        _emit 0x00
            push eax
            call DirectInputCreateA
            mov eax, dword ptr [gDirectInputJoystickHandle]
            cmp eax, ebx
            je L004578ca
            mov dword ptr [gDirectInputJoystickEnumerated], ebx
    L004577fc:
            cmp dword ptr [gDirectInputJoystickEnumerated], ebx
            jne L004578ca
            mov ecx, dword ptr [gCountEnumeratedJoystickDinputDevices]
            mov dword ptr [gDirectInputJoystickEnumerated], ebp
            cmp ecx, ebx
            jne L00457827
            mov ecx, dword ptr [eax]
            push ebp
            push eax
            push offset Win32DInputJoystickEnum
            push 4
            push eax
            call dword ptr [ecx + 0x10]
    L00457827:
            cmp dword ptr [gCountEnumeratedJoystickDinputDevices], ebx
            je L004578a9
            xor esi, esi
            mov edi, offset gDirectInputJoystickDevices
    L00457836:
            push ebx
            xor edx, edx
            mov ecx, esi
            call JoystickDInputGetInfo
            cmp dword ptr [gDirectInputJoystickHandle], ebx
            je L00457897
            mov eax, dword ptr [edi]
            cmp eax, ebx
            je L00457897
            mov edx, dword ptr [eax]
            push eax
            call dword ptr [edx + 0x1c]
            cmp eax, ebx
            jne L00457860
            push esi
            push offset gMatchData_0059602c
            jmp L0045788f
    L00457860:
            cmp eax, ebp
            jne L0045786c
            push esi
            push offset gMatchData_0059600c
            jmp L0045788f
    L0045786c:
            cmp eax, 0x80070057
            jne L0045787b
            push esi
            push offset gMatchData_00595fec
            jmp L0045788f
    L0045787b:
            cmp eax, 0x80070005
            push esi
            jne L0045788a
            push offset gMatchData_00595fc8
            jmp L0045788f
    L0045788a:
            push offset gMatchFloat_00595fa0
    L0045788f:
            call dr_dprintf
            add esp, 8
    L00457897:
            add edi, 4
            inc esi
            cmp edi, offset gDirectInputEffects
            jl L00457836
            mov dword ptr [gJoystick_index], ebx
    L004578a9:
            cmp dword ptr [gJoystick_index], ebx
            jl L004578ca
            call L00457760
            test eax, eax
            je L004578ca
            mov ecx, dword ptr [gJoystick_index]
            call ResetDInputJoystickFFB
            call RegisterJoystickFFBForces
    L004578ca:
            cmp dword ptr [gJoystickFFB], ebx
            je L00457908
            xor edi, edi
            mov esi, offset gDirectInputJoystickDevices
    L004578d9:
            mov eax, dword ptr [esi]
            cmp eax, ebx
            je L004578fc
            mov edx, ebp
            mov ecx, edi
            shl edx, cl
            mov ecx, dword ptr [gJoystickFFB]
            test edx, ecx
            je L004578fc
            mov edx, dword ptr [eax]
            push ebp
            push eax
            call dword ptr [edx + 0x58]
            mov dword ptr [gForceFeedbackAvailable], ebp
    L004578fc:
            add esi, 4
            inc edi
            cmp esi, offset gDirectInputEffects
            jl L004578d9
    L00457908:
            cmp dword ptr [gForceFeedbackAvailable], ebx
            je L00457a4b
            push offset gMatchString_00596058
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x70]
            call PathCat
            mov eax, dword ptr [gJoystick_index]
            lea edx, [esp + 0x6c]
            mov ecx, dword ptr [eax*4 + gDirectInputJoystickDevices]
            push ecx
            push edx
            _emit 0xff
        _emit 0x15
        _emit 0x34
        _emit 0x90
        _emit 0x58
        _emit 0x00
            cmp eax, ebx
            mov dword ptr [gIfr_project], eax
            je L00457a41
            push 0x14
            lea edx, [esp + 0x20]
            lea ecx, [esp + 0x70]
            call ReadIforceEffectsNames
            cmp eax, ebx
            jle L00457a24
            lea ebp, [esp + 0x1c]
            mov dword ptr [esp + 0x10], eax
    L0045796b:
            mov ecx, dword ptr [ebp]
            mov edx, dword ptr [gIfr_project]
            lea eax, [esp + 0x18]
            push eax
            push ecx
            push edx
            _emit 0xff
        _emit 0x15
        _emit 0x38
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov ecx, dword ptr [ebp]
            mov edx, dword ptr [eax]
            mov eax, dword ptr [gCount_joystick_effects]
            mov dword ptr [esp + 0x14], ecx
            mov ecx, eax
            mov esi, dword ptr [edx + 0x10]
            shl ecx, 3
            sub ecx, eax
            push 0
            lea ecx, [eax + ecx*4]
            lea eax, [eax*4 + gDirectInputEffects]
            push eax
            lea ebx, [ecx*8 + gJoystick_effects]
            mov ecx, 0xd
            mov edi, ebx
            push ebx
            rep movsd
            mov ecx, dword ptr [gJoystick_index]
            push edx
            mov ecx, dword ptr [ecx*4 + gDirectInputJoystickDevices]
            push ecx
            mov esi, dword ptr [ecx]
            call dword ptr [esi + 0x48]
            mov edx, dword ptr [gCount_joystick_effects]
            mov ecx, edx
            mov edi, dword ptr [esp + 0x14]
            shl ecx, 3
            sub ecx, edx
            lea eax, [edx + ecx*4]
            or ecx, 0xffffffff
            lea ebx, [eax*8 + gJoystick_effects+0x68]
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, ebx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            inc edx
            rep movsb
            mov ecx, dword ptr [ebp]
            mov dword ptr [gCount_joystick_effects], edx
            call UnloadDinputFFBEfectwithName
            mov eax, dword ptr [esp + 0x10]
            add ebp, 4
            dec eax
            mov dword ptr [esp + 0x10], eax
            jne L0045796b
    L00457a24:
            mov ecx, dword ptr [gIfr_project]
            push ecx
            _emit 0xff
        _emit 0x15
        _emit 0x30
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov eax, dword ptr [gForceFeedbackAvailable]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x15c
            ret
    L00457a41:
            mov ecx, offset gMatchData_00596044
            call PDFatalError
    L00457a4b:
            mov eax, dword ptr [gForceFeedbackAvailable]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x15c
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
