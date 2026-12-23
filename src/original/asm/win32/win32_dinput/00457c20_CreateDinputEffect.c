/* Original assembly of CreateDinputEffect. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00457c20
int C2_NAKED C2_HOOK_FASTCALL CreateDinputEffect(int joystick_index, tJoystick_effect_description* description, const char *name) {
    __asm {
            push ecx
            mov eax, dword ptr [gCount_joystick_effects]
            push ebx
            push ebp
            push esi
            cmp eax, 0x1e
            push edi
            jl L00457c47
            push offset gMatchFloat_00596074
            call dr_dprintf
            add esp, 4
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret 4
    L00457c47:
            mov esi, dword ptr [ecx*4 + gDirectInputJoystickDevices]
            xor edi, edi
            cmp esi, edi
            mov dword ptr [esp + 0x10], esi
            je L00457e63
            mov ebx, dword ptr [gJoystickFFB]
            mov esi, 1
            shl esi, cl
            test ebx, esi
            je L00457e63
            mov esi, dword ptr [edx + 0x34]
            cmp esi, 0xffffff
            jne L00457c81
            or esi, 0xffffffff
            jmp L00457c8d
    L00457c81:
            lea esi, [esi + esi*4]
            lea esi, [esi + esi*4]
            lea esi, [esi + esi*4]
            shl esi, 3
    L00457c8d:
            mov ebx, eax
            shl ebx, 3
            sub ebx, eax
            lea eax, [eax + ebx*4]
            shl eax, 3
            mov dword ptr [eax + gJoystick_effects+0x8], esi
            mov esi, dword ptr [edx + 0x3c]
            mov dword ptr [eax + gJoystick_effects+0x10], esi
            mov esi, dword ptr [edx + 0x44]
            cmp esi, -1
            jne L00457cb5
            or esi, esi
            jmp L00457cb8
    L00457cb5:
            add esi, 0x30
    L00457cb8:
            mov dword ptr [eax + gJoystick_effects+0x14], esi
            mov esi, dword ptr [edx + 0x48]
            mov dword ptr [eax + gJoystick_effects+0x18], esi
            mov esi, dword ptr [edx + 0x4c]
            lea ebp, [eax + gJoystick_effects+0x60]
            lea esi, [esi + esi*4]
            lea esi, [esi + esi*4]
            shl esi, 2
            mov dword ptr [ebp], esi
            mov esi, dword ptr [edx + 0x40]
            cmp esi, edi
            je L00457d3a
            lea ebx, [ecx + ecx*2]
            lea ebx, [ecx + ebx*4]
            mov ecx, 2
            test byte ptr [ebx*8 + gDirectInputJoystickInfos+0x8], cl
            jne L00457d3a
            cmp esi, 1
            jne L00457d18
            mov dword ptr [eax + gJoystick_effects+0x1c], esi
            mov dword ptr [eax + gJoystick_effects+0x20], 0x684620
            _emit 0xc7
        _emit 0x05
        _emit 0x20
        _emit 0x46
        _emit 0x68
        _emit 0x00
        _emit 0x04
        _emit 0x00
        _emit 0x00
        _emit 0x00
            jmp L00457d54
    L00457d18:
            mov dword ptr [eax + gJoystick_effects+0x1c], ecx
            mov dword ptr [eax + gJoystick_effects+0x20], 0x684620
            _emit 0x89
        _emit 0x3d
        _emit 0x20
        _emit 0x46
        _emit 0x68
        _emit 0x00
            mov dword ptr [gMatchData_00684624], 4
            jmp L00457d54
    L00457d3a:
            mov dword ptr [eax + gJoystick_effects+0x1c], 1
            mov dword ptr [eax + gJoystick_effects+0x20], 0x684620
            _emit 0x89
        _emit 0x3d
        _emit 0x20
        _emit 0x46
        _emit 0x68
        _emit 0x00
    L00457d54:
            lea ebx, [eax + gJoystick_effects+0x34]
            lea esi, [edx + 4]
            mov ecx, 6
            mov edi, ebx
            rep movsd
            lea ecx, [eax + gJoystick_effects]
            xor edi, edi
            mov dword ptr [ecx], 0x34
            mov dword ptr [eax + gJoystick_effects+0x4], 0x22
            mov dword ptr [eax + gJoystick_effects+0xc], edi
            mov dword ptr [eax + gJoystick_effects+0x24], ebp
            mov dword ptr [eax + gJoystick_effects+0x64], edi
            mov dword ptr [eax + gJoystick_effects+0x28], edi
            mov dword ptr [eax + gJoystick_effects+0x30], ebx
            mov esi, dword ptr [edx]
            cmp esi, 0xc
            ja L00457e56
            jmp dword ptr [esi*4 + 0x457e70]
            mov dword ptr [eax + gJoystick_effects+0x2c], 4
            jmp L00457de8
            mov dword ptr [eax + gJoystick_effects+0x2c], 8
            jmp L00457de8
            mov dword ptr [eax + gJoystick_effects+0x2c], 0x10
            jmp L00457de8
            mov dword ptr [eax + gJoystick_effects+0x2c], 0x18
            jmp L00457de8
            mov dword ptr [eax + gJoystick_effects+0x2c], 0x30
    L00457de8:
            push edi
            mov edi, dword ptr [gCount_joystick_effects]
            mov eax, dword ptr [esp + 0x14]
            lea edi, [edi*4 + gDirectInputEffects]
            mov esi, dword ptr [eax]
            push edi
            push ecx
            mov ecx, dword ptr [edx]
            mov edx, dword ptr [ecx*4 + gJoystick_effect_guids]
            push edx
            push eax
            call dword ptr [esi + 0x48]
            mov edx, dword ptr [gCount_joystick_effects]
            mov eax, edx
            mov edi, dword ptr [esp + 0x18]
            shl eax, 3
            sub eax, edx
            lea ecx, [edx + eax*4]
            xor eax, eax
            lea ebx, [ecx*8 + gJoystick_effects+0x68]
            or ecx, 0xffffffff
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
            mov dword ptr [gCount_joystick_effects], edx
            lea eax, [edx - 1]
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret 4
    L00457e56:
            push offset gMatchFloat_00596060
            call dr_dprintf
            add esp, 4
    L00457e63:
            pop edi
            pop esi
            pop ebp
            or eax, 0xffffffff
            pop ebx
            pop ecx
            ret 4
            mov edi, edi
            _emit 0xae
            _emit 0x7d
            _emit 0x45
            _emit 0x00
            _emit 0xba
            _emit 0x7d
            _emit 0x45
            _emit 0x00
            _emit 0xc6
            _emit 0x7d
            _emit 0x45
            _emit 0x00
            _emit 0xc6
            _emit 0x7d
            _emit 0x45
            _emit 0x00
            _emit 0xc6
            _emit 0x7d
            _emit 0x45
            _emit 0x00
            _emit 0xc6
            _emit 0x7d
            _emit 0x45
            _emit 0x00
            _emit 0xc6
            _emit 0x7d
            _emit 0x45
            _emit 0x00
            _emit 0xc6
            _emit 0x7d
            _emit 0x45
            _emit 0x00
            _emit 0xd2
            _emit 0x7d
            _emit 0x45
            _emit 0x00
            _emit 0xde
            _emit 0x7d
            _emit 0x45
            _emit 0x00
            _emit 0xd2
            _emit 0x7d
            _emit 0x45
            _emit 0x00
            _emit 0xd2
            _emit 0x7d
            _emit 0x45
            _emit 0x00
            _emit 0xd2
            _emit 0x7d
            _emit 0x45
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
