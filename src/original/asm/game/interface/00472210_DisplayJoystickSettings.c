/* Original assembly of DisplayJoystickSettings. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00472210
void C2_NAKED C2_HOOK_FASTCALL DisplayJoystickSettings(tFrontend_spec *pFrontend) {
    __asm {
            push ecx
            mov eax, dword ptr [gJoystick_index]
            push ebx
            push ebp
            push esi
            push edi
            or edi, 0xffffffff
            cmp eax, edi
            mov esi, ecx
            jne L004722bf
            xor ebp, ebp
            mov ebx, 1
            mov dword ptr [esi + 0xeb0], ebp
            mov dword ptr [esi + 0xeb4], ebp
            mov dword ptr [esi + 0x1008], ebx
            mov dword ptr [esi + 0x100c], ebx
            mov byte ptr [gControls_slider_1], bl
            mov byte ptr [gControls_slider_2], bl
            mov byte ptr [gControls_slider_3], bl
            lea eax, [esi + 0x6b8]
            mov ecx, 3
    L00472263:
            mov dword ptr [eax - 0x408], edi
            mov dword ptr [eax], edi
            mov dword ptr [eax + 0x408], edi
            mov dword ptr [eax + 0xd70], edi
            mov dword ptr [eax + 0x1428], edi
            mov dword ptr [eax + 0x1988], edi
            add eax, 0x158
            dec ecx
            jne L00472263
            mov edx, offset gFrontend_controls_indices
    L00472290:
            mov eax, dword ptr [edx]
            add edx, 4
            inc eax
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            cmp edx, offset gMatchData_0060493c
            lea ecx, [ecx + ecx*2]
            lea eax, [eax + ecx*2]
            mov dword ptr [esi + eax*8], edi
            jl L00472290
            mov dword ptr [esi + 0x31b8], edi
            mov dword ptr [esi + 0x3310], edi
            jmp L00472351
    L004722bf:
            mov ebx, 1
            xor eax, eax
            mov dword ptr [esi + 0xeb0], ebx
            mov dword ptr [esi + 0xeb4], ebx
            mov dword ptr [esi + 0x1008], eax
            mov dword ptr [esi + 0x100c], eax
            mov byte ptr [gControls_slider_1], al
            mov byte ptr [gControls_slider_2], al
            mov byte ptr [gControls_slider_3], al
            lea eax, [esi + 0x6b8]
            mov ecx, 3
    L004722f8:
            mov dword ptr [eax - 0x408], ebx
            mov dword ptr [eax], ebx
            mov dword ptr [eax + 0x408], ebx
            mov dword ptr [eax + 0xd70], ebx
            mov dword ptr [eax + 0x1428], ebx
            mov dword ptr [eax + 0x1988], ebx
            add eax, 0x158
            dec ecx
            jne L004722f8
            mov edx, offset gFrontend_controls_indices
    L00472325:
            mov eax, dword ptr [edx]
            add edx, 4
            inc eax
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            cmp edx, offset gMatchData_0060493c
            lea ecx, [ecx + ecx*2]
            lea eax, [eax + ecx*2]
            mov dword ptr [esi + eax*8], ebx
            jl L00472325
            mov dword ptr [esi + 0x31b8], ebx
            mov dword ptr [esi + 0x3310], ebx
            xor ebp, ebp
    L00472351:
            call GetJoystickX
            fld dword ptr [gControls_slider_1+0x18]
            fsub dword ptr [gControls_slider_1+0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fdivr dword ptr [esp + 0x10]
            fadd dword ptr [gControls_slider_1+0x14]
            fstp dword ptr [gControls_slider_1+0x10]
            call GetJoystickY
            fld dword ptr [gControls_slider_2+0x18]
            fsub dword ptr [gControls_slider_2+0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fdivr dword ptr [esp + 0x10]
            fadd dword ptr [gControls_slider_2+0x14]
            fstp dword ptr [gControls_slider_2+0x10]
            call GetJoystickFBBGain
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_0058a0e8]
            fstp dword ptr [gControls_slider_3+0x10]
            call PDIsJoystickDPadEnabled
            test eax, eax
            je L004723df
            mov dword ptr [esi + 0x31a0], ebx
            mov dword ptr [esi + 0x31a4], ebx
            mov dword ptr [esi + 0x32f8], ebp
            mov dword ptr [esi + 0x32fc], ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L004723df:
            mov dword ptr [esi + 0x31a0], ebp
            mov dword ptr [esi + 0x31a4], ebp
            mov dword ptr [esi + 0x32f8], ebx
            mov dword ptr [esi + 0x32fc], ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
            nop
            nop
            nop
    }
}
