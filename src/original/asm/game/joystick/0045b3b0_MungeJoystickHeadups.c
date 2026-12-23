/* Original assembly of MungeJoystickHeadups. joystick.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045b3b0
void C2_NAKED C2_HOOK_FASTCALL MungeJoystickHeadups(void) {
    __asm {
            mov eax, dword ptr [gINT_0068b8e8]
            sub esp, 0x58
            push ebx
            push ebp
            xor ebp, ebp
            or ebx, 0xffffffff
            push esi
            push edi
            test eax, eax
            je L0045b66f
            call PDGetTotalTime
            mov ecx, 0x41
            mov ebp, eax
            call PDKeyDown
            test eax, eax
            je L0045b45c
            cmp dword ptr [gINT_00596308], ebx
            je L0045b3ee
            mov dword ptr [gINT_00596308], ebx
            jmp L0045b440
    L0045b3ee:
            call PDGetCurrentJoystickData
            test eax, eax
            je L0045b64e
            mov ecx, dword ptr [gJoystick_headup_buffer_0079d8a0]
            xor edx, edx
            test ecx, ecx
            mov edi, ebx
            je L0045b41d
            mov esi, dword ptr [gJoystick_headup_buffer_0079d8a0+0x18]
    L0045b40f:
            cmp ecx, esi
            jne L0045b415
            mov edi, edx
    L0045b415:
            mov ecx, dword ptr [ecx + 0x38]
            inc edx
            test ecx, ecx
            jne L0045b40f
    L0045b41d:
            mov ecx, dword ptr [eax + 0x50]
            xor esi, esi
            test ecx, ecx
            jbe L0045b440
            lea ecx, [eax + 0x54]
    L0045b429:
            mov edx, dword ptr [ecx]
            cmp edx, edi
            jne L0045b435
            cmp edx, ebx
            je L0045b435
            mov dword ptr [ecx], ebx
    L0045b435:
            mov edx, dword ptr [eax + 0x50]
            inc esi
            add ecx, 4
            cmp esi, edx
            jb L0045b429
    L0045b440:
            mov ecx, 0x41
            call PDKeyDown
            test eax, eax
            je L0045b45c
    L0045b44e:
            mov ecx, 0x41
            call PDKeyDown
            test eax, eax
            jne L0045b44e
    L0045b45c:
            cmp dword ptr [gINT_00596308], ebx
            jne L0045b64e
            mov ecx, 0x40
            call PDKeyDown
            test eax, eax
            je L0045b4c1
            cmp dword ptr [gINT_00596308], ebx
            jne L0045b4c1
            mov eax, dword ptr [gJoystick_headup_buffer_0079d8a0]
            xor ecx, ecx
            test eax, eax
            mov edx, ebx
            je L0045b49f
            mov esi, dword ptr [gJoystick_headup_buffer_0079d8a0+0x18]
    L0045b491:
            cmp eax, esi
            jne L0045b497
            mov edx, ecx
    L0045b497:
            mov eax, dword ptr [eax + 0x38]
            inc ecx
            test eax, eax
            jne L0045b491
    L0045b49f:
            mov ecx, 0x40
            mov dword ptr [gINT_00596308], edx
            call PDKeyDown
            test eax, eax
            je L0045b4c1
    L0045b4b3:
            mov ecx, 0x40
            call PDKeyDown
            test eax, eax
            jne L0045b4b3
    L0045b4c1:
            mov ecx, 0x42
            call PDKeyDown
            test eax, eax
            je L0045b51f
            mov eax, offset gJoystick_headup_buffer_0079d8a0
            test eax, eax
            je L0045b50c
            mov ecx, dword ptr [gJoystick_headup_buffer_0079d8a0+0x18]
            test ecx, ecx
            je L0045b50c
            mov eax, dword ptr [gJoystick_headup_buffer_0079d8a0]
            cmp ecx, eax
            je L0045b50c
            mov ecx, dword ptr [gJoystick_headup_buffer_0079d8a0+0xc]
            mov dword ptr [gJoystick_headup_buffer_0079d8a0+0x18], eax
            dec ecx
            test ecx, ecx
            mov dword ptr [gJoystick_headup_buffer_0079d8a0+0xc], ecx
            jle L0045b50c
    L0045b501:
            mov eax, dword ptr [eax + 0x38]
            dec ecx
            mov dword ptr [gJoystick_headup_buffer_0079d8a0+0x18], eax
            jne L0045b501
    L0045b50c:
            xor cl, cl
            cmp cl, 0x64
            jae L0045b51f
    L0045b513:
            call PDGetTotalTime
            sub eax, ebp
            cmp eax, 0x64
            jb L0045b513
    L0045b51f:
            mov ecx, 0x43
            call PDKeyDown
            test eax, eax
            je L0045b568
            mov edx, offset gJoystick_headup_buffer_0079d8a0
            test edx, edx
            je L0045b556
            mov eax, dword ptr [gJoystick_headup_buffer_0079d8a0+0x18]
            test eax, eax
            je L0045b556
            mov eax, dword ptr [eax + 0x38]
            test eax, eax
            je L0045b556
            mov dword ptr [gJoystick_headup_buffer_0079d8a0+0x18], eax
            mov eax, dword ptr [gJoystick_headup_buffer_0079d8a0+0xc]
            inc eax
            mov dword ptr [gJoystick_headup_buffer_0079d8a0+0xc], eax
    L0045b556:
            xor al, al
            cmp al, 0x64
            jae L0045b568
    L0045b55c:
            call PDGetTotalTime
            sub eax, ebp
            cmp eax, 0x64
            jb L0045b55c
    L0045b568:
            mov ecx, 0x44
            call PDKeyDown
            test eax, eax
            je L0045b5e5
            mov ecx, dword ptr [gJoystick_headup_buffer_0079d8a0+0x10]
            lea eax, [ecx - 1]
            test eax, eax
            jle L0045b5c9
            mov esi, dword ptr [gJoystick_headup_buffer_0079d8a0]
            mov edx, dword ptr [gJoystick_headup_buffer_0079d8a0+0xc]
            mov edi, eax
            mov eax, dword ptr [gJoystick_headup_buffer_0079d8a0+0x18]
    L0045b596:
            mov ecx, offset gJoystick_headup_buffer_0079d8a0
            test ecx, ecx
            je L0045b5c6
            test eax, eax
            je L0045b5c6
            cmp eax, esi
            je L0045b5c6
            dec edx
            mov eax, esi
            test edx, edx
            mov dword ptr [gJoystick_headup_buffer_0079d8a0+0xc], edx
            mov dword ptr [gJoystick_headup_buffer_0079d8a0+0x18], eax
            jle L0045b5c6
            mov ecx, edx
    L0045b5bb:
            mov eax, dword ptr [eax + 0x38]
            dec ecx
            mov dword ptr [gJoystick_headup_buffer_0079d8a0+0x18], eax
            jne L0045b5bb
    L0045b5c6:
            dec edi
            jne L0045b596
    L0045b5c9:
            mov ecx, 0x44
            call PDKeyDown
            test eax, eax
            je L0045b5e5
    L0045b5d7:
            mov ecx, 0x44
            call PDKeyDown
            test eax, eax
            jne L0045b5d7
    L0045b5e5:
            mov ecx, 0x45
            call PDKeyDown
            test eax, eax
            je L0045b64e
            mov edx, dword ptr [gJoystick_headup_buffer_0079d8a0+0x10]
            lea eax, [edx - 1]
            test eax, eax
            jle L0045b632
            mov ecx, dword ptr [gJoystick_headup_buffer_0079d8a0+0x18]
            mov edx, eax
    L0045b608:
            mov eax, offset gJoystick_headup_buffer_0079d8a0
            test eax, eax
            je L0045b62f
            test ecx, ecx
            je L0045b62f
            mov eax, dword ptr [ecx + 0x38]
            test eax, eax
            je L0045b62f
            mov ecx, eax
            mov eax, dword ptr [gJoystick_headup_buffer_0079d8a0+0xc]
            inc eax
            mov dword ptr [gJoystick_headup_buffer_0079d8a0+0x18], ecx
            mov dword ptr [gJoystick_headup_buffer_0079d8a0+0xc], eax
    L0045b62f:
            dec edx
            jne L0045b608
    L0045b632:
            mov ecx, 0x45
            call PDKeyDown
            test eax, eax
            je L0045b64e
    L0045b640:
            mov ecx, 0x45
            call PDKeyDown
            test eax, eax
            jne L0045b640
    L0045b64e:
            mov ecx, offset gJoystick_headup_buffer_0079d8a0
            call AdjustHeadupTextBuffer
            mov ebx, dword ptr [gJoystick_headup_buffer_0079d8a0+0x4]
            call PDGetCurrentJoystickData
            mov ebp, eax
            test ebp, ebp
            je L0045b77d
            jmp L0045b680
    L0045b66f:
            mov eax, dword ptr [gINT_0068b8e4]
            test eax, eax
            jne L0045b77d
            mov ebx, dword ptr [esp + 0x14]
    L0045b680:
            mov dword ptr [esp + 0x14], 0x74d040
            mov dword ptr [esp + 0x10], 0
            mov edi, dword ptr [esp + 0x14]
    L0045b694:
            mov eax, dword ptr [gINT_0068b8e8]
            test eax, eax
            je L0045b755
            test ebx, ebx
            je L0045b755
            mov esi, dword ptr [esp + 0x10]
            mov eax, dword ptr [gINT_00596308]
            cmp eax, esi
            jne L0045b6bd
            mov edx, 0xfffffffd
            jmp L0045b6cf
    L0045b6bd:
            cmp ebx, dword ptr [gJoystick_headup_buffer_0079d8a0+0x18]
            jne L0045b6ca
            or edx, 0xffffffff
            jmp L0045b6cf
    L0045b6ca:
            mov edx, 0xfffffffe
    L0045b6cf:
            mov ecx, dword ptr [edi]
            call ChangeHeadupFont
            cmp dword ptr [gINT_00596308], esi
            jne L0045b6eb
            push ebx
            lea ecx, [esp + 0x1c]
            push offset gMatchString_00596458
            push ecx
            jmp L0045b73d
    L0045b6eb:
            push ebx
            lea edx, [esp + 0x1c]
            test ebp, ebp
            push 0x59101c
            push edx
            je L0045b73d
            call sprintf
            mov eax, dword ptr [ebp + 0x50]
            add esp, 0xc
            xor esi, esi
            test eax, eax
            jbe L0045b745
            lea edi, [ebp + 0x54]
    L0045b70e:
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [esp + 0x10]
            cmp eax, ecx
            jne L0045b72c
            push esi
            push ebx
            lea ecx, [esp + 0x20]
            push offset gMatchString_00596448
            push ecx
            call sprintf
            add esp, 0x10
    L0045b72c:
            mov eax, dword ptr [ebp + 0x50]
            inc esi
            add edi, 4
            cmp esi, eax
            jb L0045b70e
            mov edi, dword ptr [esp + 0x14]
            jmp L0045b745
    L0045b73d:
            call sprintf
            add esp, 0xc
    L0045b745:
            mov ecx, dword ptr [edi]
            lea edx, [esp + 0x18]
            call ChangeHeadupText
            mov ebx, dword ptr [ebx + 0x38]
            jmp L0045b761
    L0045b755:
            mov ecx, dword ptr [edi]
            mov edx, 0x676920
            call ChangeHeadupText
    L0045b761:
            mov edx, dword ptr [esp + 0x10]
            add edi, 4
            inc edx
            cmp edi, offset gMatchData_0074d098
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [esp + 0x14], edi
            jl L0045b694
    L0045b77d:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x58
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
    }
}
