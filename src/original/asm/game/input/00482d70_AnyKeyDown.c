/* Original assembly of AnyKeyDown. input.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00482d70
int C2_NAKED C2_HOOK_FASTCALL AnyKeyDown(void) {
    __asm {
            sub esp, 0x18
            push ebx
            push ebp
            push esi
            push edi
            call PDGetTotalTime
            mov edx, dword ptr [gLast_poll_keys]
            or ebp, 0xffffffff
            sub eax, edx
            xor ebx, ebx
            cmp eax, 0x1f4
            jbe L00482e16
            mov ecx, 0x97
            xor eax, eax
            mov edi, offset gKey_array
            rep stosd
            mov ecx, 8
            mov eax, ebp
            mov edi, offset gJoy_array
            rep stosd
            mov ecx, dword ptr [gKey_poll_counter]
            xor eax, eax
    L00482db8:
            cmp dword ptr [eax + gKey_array], ecx
            jle L00482dd3
            cmp eax, 0x23c
            mov dword ptr [eax + gKey_array], ebx
            jle L00482dd3
            mov dword ptr [eax + gMatchData_0074b384], ebp
    L00482dd3:
            add eax, 4
            cmp eax, 0x25c
            jl L00482db8
            mov edx, 1
            mov ecx, offset gKey_array
            mov dword ptr [gKey_poll_counter], edx
            call PDSetKeyArray
            mov edx, dword ptr [gKey_poll_counter]
            mov ecx, offset gKey_array
            call SetJoystickArrays
            mov ecx, offset gKey_array
            call PDSetKeysFromJoystick
            call PDGetTotalTime
            mov dword ptr [gLast_poll_keys], eax
    L00482e16:
            mov edi, 0x8e
            mov esi, offset gKey_array+0x238
    L00482e20:
            cmp dword ptr [esi], ebx
            je L00482e49
            cmp esi, offset gKey_array+0x10
            je L00482e49
            cmp dword ptr [gEdge_trigger_mode], ebx
            je L00482e6b
            xor edx, edx
            mov ecx, edi
            call EdgeTriggeryKey
            cmp eax, 3
            ja L00482e49
            jmp dword ptr [eax*4 + 0x482ef4]
    L00482e49:
            sub esi, 4
            dec edi
            cmp esi, offset gKey_array
            jge L00482e20
            cmp dword ptr [gEdge_trigger_mode], ebx
            je L00482e69
            mov edx, 1
            xor ecx, ecx
            call EdgeTriggeryKey
    L00482e69:
            mov edi, ebp
    L00482e6b:
            cmp edi, ebp
            je L00482e74
            cmp edi, 4
            jne L00482ee5
    L00482e74:
            mov esi, dword ptr [gCurrent_mouse_position]
            mov edi, dword ptr [gCurrent_mouse_position + 4]
            lea edx, [esp + 0x14]
            lea ecx, [esp + 0x10]
            call GetMousePosition
            cmp esi, dword ptr [esp + 0x10]
            jne L00482ec2
            cmp edi, dword ptr [esp + 0x14]
            jne L00482ec2
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x18]
            call PDGetMouseClickPosition
            test eax, eax
            je L00482ec2
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x18]
            cmp eax, ecx
            jne L00482ec2
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x1c]
            cmp ecx, eax
            je L00482ee5
    L00482ec2:
            lea edx, [esp + 0x24]
            lea ecx, [esp + 0x20]
            call PDMouseButtons
            cmp dword ptr [esp + 0x20], ebx
            jne L00482ee5
            cmp dword ptr [esp + 0x24], ebx
            jne L00482ee5
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret
    L00482ee5:
            pop edi
            pop esi
            pop ebp
            mov eax, 1
            pop ebx
            add esp, 0x18
            ret
            mov edi, edi
            _emit 0x69
            _emit 0x2e
            _emit 0x48
            _emit 0x00
            _emit 0x6b
            _emit 0x2e
            _emit 0x48
            _emit 0x00
            _emit 0x69
            _emit 0x2e
            _emit 0x48
            _emit 0x00
            _emit 0x6b
            _emit 0x2e
            _emit 0x48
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
