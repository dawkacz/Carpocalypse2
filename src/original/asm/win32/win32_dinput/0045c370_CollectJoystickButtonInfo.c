/* Original assembly of CollectJoystickButtonInfo. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045c370
void C2_NAKED C2_HOOK_FASTCALL CollectJoystickButtonInfo(tButtonJoystickInfo* pInfo) {
    __asm {
            push ebx
            mov ebx, ecx
            test ebx, ebx
            je L0045c401
            push edi
            push esi
            call GetCurrentJoystickName
            mov edi, eax
            or ecx, 0xffffffff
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
            rep movsb
            call GetCurrentJoystickCountButtons
            mov dword ptr [ebx + 0x50], eax
            xor eax, eax
            lea ecx, [ebx + 0x54]
    L0045c3ae:
            cmp eax, dword ptr [ebx + 0x50]
            jae L0045c3b7
            mov dword ptr [ecx], eax
            jmp L0045c3bd
    L0045c3b7:
            mov dword ptr [ecx], 0xffffffff
    L0045c3bd:
            inc eax
            add ecx, 4
            cmp eax, 0x20
            jb L0045c3ae
            mov eax, 0x3f800000
            pop esi
            mov dword ptr [ebx + 0xd4], 1
            mov dword ptr [ebx + 0xd8], eax
            mov dword ptr [ebx + 0xdc], eax
            mov dword ptr [ebx + 0xe0], 0
            mov dword ptr [ebx + 0xe4], 0x32
            mov dword ptr [ebx + 0xe8], 0
            pop edi
    L0045c401:
            pop ebx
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
            nop
            nop
            nop
            nop
    }
}
