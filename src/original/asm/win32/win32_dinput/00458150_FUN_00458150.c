/* Original assembly of FUN_00458150. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00458150
int C2_NAKED C2_HOOK_FASTCALL FUN_00458150(int pEffect_index, int pStart_effect, int* pDirection, tU32* pDuration, tU32* pGain, char* pType_specific_params, int* pTrigger_button, int* pEffect_data) {
    __asm {
    L00458150:
            sub esp, 8
            push ebx
            mov ebx, ecx
            mov ecx, dword ptr [esp + 0x10]
            push ebp
            push esi
            xor esi, esi
            test ecx, ecx
            push edi
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x10], esi
            je L004581b6
            mov eax, dword ptr [ecx]
            cmp eax, 0x168
            jle L0045817c
            mov dword ptr [ecx], 0x168
            jmp L00458186
    L0045817c:
            test eax, eax
            jge L00458186
            mov dword ptr [ecx], 0
    L00458186:
            mov eax, dword ptr [ecx]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            shl eax, 2
            mov dword ptr [ecx], eax
            mov ecx, ebx
            shl ecx, 3
            sub ecx, ebx
            lea ecx, [ebx + ecx*4]
            cmp dword ptr [ecx*8 + gJoystick_effects+0x60], eax
            je L004581b6
            mov esi, 0x40
            mov dword ptr [ecx*8 + gJoystick_effects+0x60], eax
            mov dword ptr [esp + 0x10], esi
    L004581b6:
            mov eax, dword ptr [esp + 0x20]
            test eax, eax
            je L00458211
            mov ecx, dword ptr [eax]
            cmp ecx, 0xffffff
            jne L004581d0
            mov dword ptr [eax], 0xffffffff
            jmp L004581ee
    L004581d0:
            cmp ecx, 0x5dc
            jbe L004581de
            mov dword ptr [eax], 0x5dc
    L004581de:
            mov ecx, dword ptr [eax]
            lea ecx, [ecx + ecx*4]
            lea ecx, [ecx + ecx*4]
            lea edx, [ecx + ecx*4]
            shl edx, 3
            mov dword ptr [eax], edx
    L004581ee:
            mov ecx, ebx
            mov eax, dword ptr [eax]
            shl ecx, 3
            sub ecx, ebx
            lea ecx, [ebx + ecx*4]
            cmp dword ptr [ecx*8 + gJoystick_effects+0x8], eax
            je L00458211
            or esi, 1
            mov dword ptr [ecx*8 + gJoystick_effects+0x8], eax
            mov dword ptr [esp + 0x10], esi
    L00458211:
            mov ecx, dword ptr [esp + 0x24]
            test ecx, ecx
            je L0045824a
            cmp dword ptr [ecx], 0x2710
            jbe L00458227
            mov dword ptr [ecx], 0x2710
    L00458227:
            mov edx, ebx
            mov ecx, dword ptr [ecx]
            shl edx, 3
            sub edx, ebx
            lea eax, [ebx + edx*4]
            cmp dword ptr [eax*8 + gJoystick_effects+0x10], ecx
            je L0045824a
            or esi, 4
            mov dword ptr [eax*8 + gJoystick_effects+0x10], ecx
            mov dword ptr [esp + 0x10], esi
    L0045824a:
            mov edi, dword ptr [esp + 0x28]
            test edi, edi
            je L00458299
            mov eax, ebx
            shl eax, 3
            sub eax, ebx
            lea eax, [ebx + eax*4]
            shl eax, 3
            xor ebp, ebp
            mov edx, dword ptr [eax + gJoystick_effects+0x2c]
            lea eax, [eax + gJoystick_effects+0x34]
            mov ecx, edx
            mov esi, eax
            repe cmpsb
            je L00458295
            mov esi, dword ptr [esp + 0x28]
            mov ecx, edx
            mov edi, eax
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov esi, dword ptr [esp + 0x10]
            or esi, 0x100
            jmp L00458299
    L00458295:
            mov esi, dword ptr [esp + 0x10]
    L00458299:
            mov eax, dword ptr [esp + 0x2c]
            test eax, eax
            je L004582c8
            mov eax, dword ptr [eax]
            cmp eax, 0x20
            jge L004582c8
            cmp eax, -1
            jne L004582b1
            or eax, eax
            jmp L004582b4
    L004582b1:
            add eax, 0x30
    L004582b4:
            mov ecx, ebx
            shl ecx, 3
            sub ecx, ebx
            or esi, 8
            lea edx, [ebx + ecx*4]
            mov dword ptr [edx*8 + gJoystick_effects+0x14], eax
    L004582c8:
            mov ecx, dword ptr [esp + 0x30]
            test ecx, ecx
            je L00458335
            mov eax, ebx
            mov edx, dword ptr [ecx]
            shl eax, 3
            sub eax, ebx
            lea eax, [ebx + eax*4]
            shl eax, 3
            cmp dword ptr [eax + gJoystick_effects+0x50], edx
            jne L0045830e
            mov edi, dword ptr [eax + gJoystick_effects+0x54]
            mov ebp, dword ptr [ecx + 4]
            cmp edi, ebp
            jne L0045830e
            mov edi, dword ptr [eax + gJoystick_effects+0x58]
            mov ebp, dword ptr [ecx + 8]
            cmp edi, ebp
            jne L0045830e
            mov edi, dword ptr [eax + gJoystick_effects+0x5c]
            mov ebp, dword ptr [ecx + 0xc]
            cmp edi, ebp
            je L00458335
    L0045830e:
            mov dword ptr [eax + gJoystick_effects+0x50], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [eax + gJoystick_effects+0x54], edx
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + gJoystick_effects+0x58], edx
            mov ecx, dword ptr [ecx + 0xc]
            mov dword ptr [eax + gJoystick_effects+0x5c], ecx
            or esi, 0x80
    L00458335:
            test esi, esi
            jne L00458353
            cmp dword ptr [esp + 0x14], 1
            jne L00458347
            mov ecx, ebx
            call StartDinputEffect
    L00458347:
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0x18
    L00458353:
            mov eax, dword ptr [ebx*4 + gDirectInputEffects]
            test eax, eax
            je L00458377
            mov ecx, ebx
            mov edx, dword ptr [eax]
            shl ecx, 3
            sub ecx, ebx
            push esi
            lea ecx, [ebx + ecx*4]
            lea ecx, [ecx*8 + gJoystick_effects]
            push ecx
            push eax
            call dword ptr [edx + 0x18]
    L00458377:
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L00458386
            mov ecx, ebx
            call StartDinputEffect
    L00458386:
            pop edi
            pop esi
            pop ebp
            mov eax, 1
            pop ebx
            add esp, 8
            ret 0x18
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
            push ecx
            mov eax, dword ptr [gCount_joystick_effects]
            push ebx
            push ebp
            xor ebp, ebp
            push esi
            push edi
            test eax, eax
            mov dword ptr [esp + 0x10], edx
            jle L00458425
            mov edi, offset gJoystick_effects+0x68
    L004583b9:
            mov esi, ecx
            mov eax, edi
    L004583bd:
            mov bl, byte ptr [eax]
            mov dl, bl
            cmp bl, byte ptr [esi]
            jne L004583e1
            test dl, dl
            je L004583dd
            mov bl, byte ptr [eax + 1]
            mov dl, bl
            cmp bl, byte ptr [esi + 1]
            jne L004583e1
            add eax, 2
            add esi, 2
            test dl, dl
            jne L004583bd
    L004583dd:
            xor eax, eax
            jmp L004583e6
    L004583e1:
            sbb eax, eax
            sbb eax, -1
    L004583e6:
            test eax, eax
            je L00458402
            mov eax, dword ptr [gCount_joystick_effects]
            inc ebp
            add edi, 0xe8
            cmp ebp, eax
            jl L004583b9
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L00458402:
            lea eax, [esp + 0x10]
            push 0
            push eax
            push 0
            push 0
            push 0
            push 0
            xor edx, edx
            mov ecx, ebp
            call L00458150
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L00458425:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            pop ecx
            ret
            nop
            nop
            nop
    }
}
