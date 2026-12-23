/* Original assembly of StartJoystickEffectByName. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00457ef0
int C2_NAKED C2_HOOK_FASTCALL StartJoystickEffectByName(const char* pName) {
    __asm {
            mov eax, dword ptr [gCount_joystick_effects]
            push ebx
            push ebp
            xor ebp, ebp
            push esi
            push edi
            test eax, eax
            jle L00457f5d
            mov edi, offset gJoystick_effects+0x68
    L00457f04:
            mov esi, ecx
            mov eax, edi
    L00457f08:
            mov bl, byte ptr [eax]
            mov dl, bl
            cmp bl, byte ptr [esi]
            jne L00457f2c
            test dl, dl
            je L00457f28
            mov bl, byte ptr [eax + 1]
            mov dl, bl
            cmp bl, byte ptr [esi + 1]
            jne L00457f2c
            add eax, 2
            add esi, 2
            test dl, dl
            jne L00457f08
    L00457f28:
            xor eax, eax
            jmp L00457f31
    L00457f2c:
            sbb eax, eax
            sbb eax, -1
    L00457f31:
            test eax, eax
            je L00457f4c
            mov eax, dword ptr [gCount_joystick_effects]
            inc ebp
            add edi, 0xe8
            cmp ebp, eax
            jl L00457f04
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00457f4c:
            mov ecx, ebp
            call StartDinputEffect
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00457f5d:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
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
            mov eax, dword ptr [gCount_joystick_effects]
            push ebx
            push ebp
            xor ebp, ebp
            push esi
            push edi
            test eax, eax
            jle L00457fdd
            mov edi, offset gJoystick_effects+0x68
    L00457f84:
            mov esi, ecx
            mov eax, edi
    L00457f88:
            mov bl, byte ptr [eax]
            mov dl, bl
            cmp bl, byte ptr [esi]
            jne L00457fac
            test dl, dl
            je L00457fa8
            mov bl, byte ptr [eax + 1]
            mov dl, bl
            cmp bl, byte ptr [esi + 1]
            jne L00457fac
            add eax, 2
            add esi, 2
            test dl, dl
            jne L00457f88
    L00457fa8:
            xor eax, eax
            jmp L00457fb1
    L00457fac:
            sbb eax, eax
            sbb eax, -1
    L00457fb1:
            test eax, eax
            je L00457fcc
            mov eax, dword ptr [gCount_joystick_effects]
            inc ebp
            add edi, 0xe8
            cmp ebp, eax
            jl L00457f84
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00457fcc:
            mov ecx, ebp
            call StopDinputEffect
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00457fdd:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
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
    }
}
