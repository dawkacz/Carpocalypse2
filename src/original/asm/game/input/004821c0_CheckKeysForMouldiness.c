/* Original assembly of CheckKeysForMouldiness. input.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004821c0
void C2_NAKED C2_HOOK_FASTCALL CheckKeysForMouldiness(void) {
    __asm {
            call PDGetTotalTime
            sub eax, dword ptr [gLast_poll_keys]
            cmp eax, 0x1f4
            jbe L004824bd
            push edi
            push esi
            push ebp
            mov ecx, 0x97
            xor eax, eax
            mov edi, offset gKey_array
            push ebx
            or ebx, 0xffffffff
            rep stosd
            mov ecx, 8
            mov eax, ebx
            mov edi, offset gJoy_array
            xor ebp, ebp
            rep stosd
            mov ecx, dword ptr [gKey_poll_counter]
            xor eax, eax
    L00482203:
            cmp dword ptr [eax + gKey_array], ecx
            jle L0048221e
            cmp eax, 0x23c
            mov dword ptr [eax + gKey_array], ebp
            jle L0048221e
            mov dword ptr [eax + gMatchData_0074b384], ebx
    L0048221e:
            add eax, 4
            cmp eax, 0x25c
            jl L00482203
            mov edx, 1
            mov ecx, offset gKey_array
            mov dword ptr [gKey_poll_counter], edx
            call PDSetKeyArray
            mov esi, dword ptr [gKey_poll_counter]
            mov ecx, 0x2c
            xor eax, eax
            mov edi, offset gKey_array+0x1ac
            rep stosd
            call PDReadJoysticks
            mov ecx, 8
            mov eax, ebx
            mov edi, offset gJoy_array
            rep stosd
            mov ecx, 0x24
            xor eax, eax
            mov edi, offset gKey_array+0x1ac
            rep stosd
            cmp dword ptr [gINT_006621e4], ebp
            jne L00482282
            cmp dword ptr [gINT_006621e8], ebp
            je L004822be
    L00482282:
            call PDGetJoy1Button1
            test eax, eax
            je L00482291
            mov dword ptr [gKey_array+0x1ac], esi
    L00482291:
            call PDGetJoy1Button2
            test eax, eax
            je L004822a0
            mov dword ptr [gKey_array+0x1b0], esi
    L004822a0:
            call PDGetJoy1Button3
            test eax, eax
            je L004822af
            mov dword ptr [gKey_array+0x1b4], esi
    L004822af:
            call PDGetJoy1Button4
            test eax, eax
            je L004822be
            mov dword ptr [gKey_array+0x1b8], esi
    L004822be:
            cmp dword ptr [gINT_006621ec], ebp
            jne L004822ce
            cmp dword ptr [gINT_006621f0], ebp
            je L0048230a
    L004822ce:
            call PDGetJoy2Button1
            test eax, eax
            je L004822dd
            mov dword ptr [gKey_array+0x22c], esi
    L004822dd:
            call PDGetJoy2Button2
            test eax, eax
            je L004822ec
            mov dword ptr [gKey_array+0x230], esi
    L004822ec:
            call PDGetJoy2Button3
            test eax, eax
            je L004822fb
            mov dword ptr [gKey_array+0x234], esi
    L004822fb:
            call PDGetJoy2Button4
            test eax, eax
            je L0048230a
            mov dword ptr [gKey_array+0x238], esi
    L0048230a:
            mov eax, dword ptr [gINT_006621e4]
            mov edi, 0x4000
            cmp eax, ebp
            mov ebx, 0xc000
            je L00482375
            call PDGetJoy1X
            cmp eax, -1
            je L00482370
            cmp eax, 0x8000
            jge L00482351
            cmp eax, edi
            jge L00482340
            cmp dword ptr [gJoy1_x], edi
            jl L00482340
            mov dword ptr [gKey_array+0x23c], esi
    L00482340:
            mov ecx, 0x8000
            sub ecx, eax
            shl ecx, 1
            mov dword ptr [gJoy_array], ecx
            jmp L00482370
    L00482351:
            cmp eax, ebx
            jle L00482363
            cmp dword ptr [gJoy1_x], ebx
            jg L00482363
            mov dword ptr [gKey_array+0x240], esi
    L00482363:
            lea edx, [eax + eax - 0x10000]
            mov dword ptr [gJoy_array+0x4], edx
    L00482370:
            mov dword ptr [gJoy1_x], eax
    L00482375:
            cmp dword ptr [gINT_006621e8], ebp
            je L004823d5
            call PDGetJoy1Y
            cmp eax, -1
            je L004823d0
            cmp eax, 0x8000
            jge L004823b1
            cmp eax, edi
            jge L004823a0
            cmp dword ptr [gJoy1_y], edi
            jl L004823a0
            mov dword ptr [gKey_array+0x244], esi
    L004823a0:
            mov ecx, 0x8000
            sub ecx, eax
            shl ecx, 1
            mov dword ptr [gJoy_array+0x8], ecx
            jmp L004823d0
    L004823b1:
            cmp eax, ebx
            jle L004823c3
            cmp dword ptr [gJoy1_y], ebx
            jg L004823c3
            mov dword ptr [gKey_array+0x248], esi
    L004823c3:
            lea edx, [eax + eax - 0x10000]
            mov dword ptr [gJoy_array+0xc], edx
    L004823d0:
            mov dword ptr [gJoy1_y], eax
    L004823d5:
            cmp dword ptr [gINT_006621ec], ebp
            je L00482435
            call PDGetJoy2X
            cmp eax, -1
            je L00482430
            cmp eax, 0x8000
            jge L00482411
            cmp eax, edi
            jge L00482400
            cmp dword ptr [gJoy2_x], edi
            jl L00482400
            mov dword ptr [gKey_array+0x24c], esi
    L00482400:
            mov ecx, 0x8000
            sub ecx, eax
            shl ecx, 1
            mov dword ptr [gJoy_array+0x10], ecx
            jmp L00482430
    L00482411:
            cmp eax, ebx
            jle L00482423
            cmp dword ptr [gJoy2_x], ebx
            jg L00482423
            mov dword ptr [gKey_array+0x250], esi
    L00482423:
            lea edx, [eax + eax - 0x10000]
            mov dword ptr [gJoy_array+0x14], edx
    L00482430:
            mov dword ptr [gJoy2_x], eax
    L00482435:
            cmp dword ptr [gINT_006621f0], ebp
            je L004824a5
            call PDGetJoy2Y
            cmp eax, -1
            je L004824a0
            cmp eax, 0x8000
            jge L00482471
            cmp eax, edi
            jge L00482460
            cmp dword ptr [gJoy2_y], edi
            jl L00482460
            mov dword ptr [gKey_array+0x254], esi
    L00482460:
            mov ecx, 0x8000
            sub ecx, eax
            shl ecx, 1
            mov dword ptr [gJoy_array+0x18], ecx
            jmp L004824a0
    L00482471:
            mov edx, dword ptr [gJoystick_deadzone]
            add edx, 0x8000
            cmp eax, edx
            jle L004824a0
            cmp eax, ebx
            jle L00482493
            cmp dword ptr [gJoy2_y], ebx
            jg L00482493
            mov dword ptr [gKey_array+0x258], esi
    L00482493:
            lea ecx, [eax + eax - 0x10000]
            mov dword ptr [gJoy_array+0x1c], ecx
    L004824a0:
            mov dword ptr [gJoy2_y], eax
    L004824a5:
            mov ecx, offset gKey_array
            call PDSetKeysFromJoystick
            call PDGetTotalTime
            mov dword ptr [gLast_poll_keys], eax
            pop ebx
            pop ebp
            pop esi
            pop edi
    L004824bd:
            ret
            nop
            nop
    }
}
