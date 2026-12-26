/* Original assembly of WaitForNoKeys. input.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004833b0
void C2_NAKED C2_HOOK_FASTCALL WaitForNoKeys(void) {
    __asm {
            sub esp, 0x30
            push ebx
            push ebp
            push esi
            or ebp, 0xffffffff
            push edi
            xor ebx, ebx
    L004833bc:
            call CheckQuit
            call PDGetTotalTime
            sub eax, dword ptr [gLast_poll_keys]
            cmp eax, 0x1f4
            jbe L00483459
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
    L004833fb:
            cmp dword ptr [eax + gKey_array], ecx
            jle L00483416
            cmp eax, 0x23c
            mov dword ptr [eax + gKey_array], ebx
            jle L00483416
            mov dword ptr [eax + gMatchData_0074b384], ebp
    L00483416:
            add eax, 4
            cmp eax, 0x25c
            jl L004833fb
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
    L00483459:
            mov edi, 0x8e
            mov esi, offset gKey_array+0x238
    L00483463:
            cmp dword ptr [esi], ebx
            je L0048348c
            cmp esi, offset gKey_array+0x10
            je L0048348c
            cmp dword ptr [gEdge_trigger_mode], ebx
            je L004834ae
            xor edx, edx
            mov ecx, edi
            call EdgeTriggeryKey
            cmp eax, 3
            ja L0048348c
            jmp dword ptr [eax*4 + 0x4835bc]
    L0048348c:
            sub esi, 4
            dec edi
            cmp esi, offset gKey_array
            jge L00483463
            cmp dword ptr [gEdge_trigger_mode], ebx
            je L004834ac
            mov edx, 1
            xor ecx, ecx
            call EdgeTriggeryKey
    L004834ac:
            mov edi, ebp
    L004834ae:
            cmp edi, ebp
            je L004834b7
            cmp edi, 4
            jne L00483522
    L004834b7:
            mov esi, dword ptr [gCurrent_mouse_position]
            mov edi, dword ptr [gCurrent_mouse_position + 4]
            lea edx, [esp + 0x14]
            lea ecx, [esp + 0x10]
            call GetMousePosition
            cmp esi, dword ptr [esp + 0x10]
            jne L00483505
            cmp edi, dword ptr [esp + 0x14]
            jne L00483505
            lea edx, [esp + 0x24]
            lea ecx, [esp + 0x20]
            call PDGetMouseClickPosition
            test eax, eax
            je L00483505
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x20]
            cmp eax, ecx
            jne L00483505
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x24]
            cmp ecx, eax
            je L00483522
    L00483505:
            lea edx, [esp + 0x2c]
            lea ecx, [esp + 0x28]
            call PDMouseButtons
            cmp dword ptr [esp + 0x28], ebx
            jne L00483522
            cmp dword ptr [esp + 0x2c], ebx
            jne L00483522
            xor eax, eax
            jmp L00483527
    L00483522:
            mov eax, 1
    L00483527:
            cmp eax, ebx
            jne L004833bc
            mov esi, dword ptr [gCurrent_mouse_position]
            mov edi, dword ptr [gCurrent_mouse_position + 4]
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x18]
            call GetMousePosition
            cmp esi, dword ptr [esp + 0x18]
            jne L00483584
            cmp edi, dword ptr [esp + 0x1c]
            jne L00483584
            lea edx, [esp + 0x34]
            lea ecx, [esp + 0x30]
            call PDGetMouseClickPosition
            test eax, eax
            je L00483584
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x30]
            cmp edx, eax
            jne L00483584
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x34]
            cmp eax, ecx
            jne L00483584
            mov eax, 2
            jmp L004835a6
    L00483584:
            lea edx, [esp + 0x3c]
            lea ecx, [esp + 0x38]
            call PDMouseButtons
            cmp dword ptr [esp + 0x38], ebx
            jne L004835a1
            cmp dword ptr [esp + 0x3c], ebx
            jne L004835a1
            xor eax, eax
            jmp L004835a6
    L004835a1:
            mov eax, 1
    L004835a6:
            cmp eax, ebx
            jne L004833bc
            call CheckQuit
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret
            nop
            _emit 0xac
            _emit 0x34
            _emit 0x48
            _emit 0x00
            _emit 0xae
            _emit 0x34
            _emit 0x48
            _emit 0x00
            _emit 0xac
            _emit 0x34
            _emit 0x48
            _emit 0x00
            _emit 0xae
            _emit 0x34
            _emit 0x48
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
