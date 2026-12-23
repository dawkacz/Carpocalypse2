/* Original assembly of AttachJoystickButtonInfos. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00459fe0
void C2_NAKED C2_HOOK_FASTCALL AttachJoystickButtonInfos(size_t pSize, tWin32_void_voidptr_cbfn pCallback) {
    __asm {
            sub esp, 8
            mov eax, dword ptr [gJoystick_index]
            push ebx
            push ebp
            push esi
            push edi
            mov dword ptr [esp + 0x10], edx
            mov ebp, ecx
            mov dword ptr [esp + 0x14], eax
            xor edi, edi
            mov ebx, offset gDirectInputJoystickInfos+0x64
            mov esi, offset gDirectInputJoystickDevices
    L0045a002:
            cmp dword ptr [esi], 0
            je L0045a04d
            cmp dword ptr [ebx], 0
            jne L0045a04d
            test ebp, ebp
            mov dword ptr [gJoystick_index], edi
            je L0045a043
            cmp edi, -1
            je L0045a043
            push ebp
            call malloc
            mov ecx, dword ptr [gJoystick_index]
            add esp, 4
            lea edx, [ecx + ecx*2]
            lea ecx, [ecx + edx*4]
            shl ecx, 3
            test eax, eax
            mov dword ptr [ecx + gDirectInputJoystickInfos+0x64], eax
            je L0045a043
            mov dword ptr [ecx + gDirectInputJoystickInfos+0x60], ebp
    L0045a043:
            mov ecx, dword ptr [ebx]
            test ecx, ecx
            je L0045a04d
            call dword ptr [esp + 0x10]
    L0045a04d:
            add esi, 4
            inc edi
            add ebx, 0x68
            cmp esi, offset gDirectInputEffects
            jl L0045a002
            mov eax, dword ptr [esp + 0x14]
            pop edi
            pop esi
            pop ebp
            mov dword ptr [gJoystick_index], eax
            pop ebx
            add esp, 8
            ret
            nop
            nop
            nop
    }
}
