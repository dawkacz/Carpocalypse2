/* Original assembly of DrawDial. oppoproc.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b1d80
void C2_NAKED C2_HOOK_FASTCALL DrawDial(int pDial_index, volatile int pFrom_value, int pTo_value) {
    __asm {
    L004b1d80:
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            mov esi, ecx
            mov ebp, edx
            push edi
            mov ecx, 1
            mov dword ptr [esp + 0x18], ebp
            call RemoveTransientBitmaps
            mov eax, dword ptr [gDials_pix]
            mov edx, ebp
            push 0x40
            lea edi, [esi*4 + 0x11c]
            mov cx, word ptr [eax + 0x34]
            lea ebx, [esi*4 + 0x114]
            shl edx, 6
            push ecx
            push edx
            push 0
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            mov cx, word ptr [eax + edi]
            mov dx, word ptr [eax + ebx]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            call DRPixelmapRectangleMaskedCopy
            mov ecx, dword ptr [gFrame_period]
            call ProcessFlicQueue
            call DoMouseCursor
            xor ecx, ecx
            call PDScreenBufferSwap
            call PDGetTotalTime
            mov dword ptr [esp + 0x10], eax
            call PDGetTotalTime
            mov ecx, dword ptr [esp + 0x10]
            mov esi, eax
            sub esi, ecx
            cmp esi, 0x64
            jge L004b1e91
            mov eax, dword ptr [esp + 0x20]
            sub eax, ebp
            mov dword ptr [esp + 0x14], eax
    L004b1e15:
            mov ecx, 1
            call RemoveTransientBitmaps
            mov ebp, dword ptr [gDials_pix]
            mov ecx, esi
            imul ecx, dword ptr [esp + 0x14]
            mov dx, word ptr [ebp + 0x34]
            push 0x40
            mov eax, 0x51eb851f
            push edx
            imul ecx
            sar edx, 5
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, dword ptr [esp + 0x20]
            add edx, eax
            mov eax, dword ptr [gCurrent_graf_data]
            shl edx, 6
            mov cx, word ptr [eax + edi]
            push edx
            mov dx, word ptr [eax + ebx]
            push 0
            push ebp
            push ecx
            mov ecx, dword ptr [gBack_screen]
            call DRPixelmapRectangleMaskedCopy
            mov ecx, dword ptr [gFrame_period]
            call ProcessFlicQueue
            call DoMouseCursor
            xor ecx, ecx
            call PDScreenBufferSwap
            call PDGetTotalTime
            sub eax, dword ptr [esp + 0x10]
            mov esi, eax
            cmp esi, 0x64
            jl L004b1e15
    L004b1e91:
            mov ecx, 1
            call RemoveTransientBitmaps
            mov esi, dword ptr [esp + 0x20]
            mov ecx, dword ptr [gDials_pix]
            mov eax, esi
            push 0x40
            mov dx, word ptr [ecx + 0x34]
            shl eax, 6
            push edx
            mov dword ptr [esp + 0x18], eax
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            push 0
            push ecx
            mov cx, word ptr [eax + edi]
            mov dx, word ptr [eax + ebx]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            call DRPixelmapRectangleMaskedCopy
            mov ecx, dword ptr [gFrame_period]
            call ProcessFlicQueue
            call DoMouseCursor
            xor ecx, ecx
            call PDScreenBufferSwap
            call PDGetTotalTime
            cmp esi, 0x18
            mov ebp, eax
            jge L004b1ef8
            inc esi
            jmp L004b1efd
    L004b1ef8:
            mov esi, 0x16
    L004b1efd:
            mov ecx, 1
            call RemoveTransientBitmaps
            mov eax, dword ptr [gDials_pix]
            push 0x40
            mov dx, word ptr [eax + 0x34]
            shl esi, 6
            push edx
            push esi
            push 0
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            mov cx, word ptr [eax + edi]
            mov dx, word ptr [eax + ebx]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            call DRPixelmapRectangleMaskedCopy
            mov ecx, dword ptr [gFrame_period]
            call ProcessFlicQueue
            call DoMouseCursor
            xor ecx, ecx
            call PDScreenBufferSwap
            call PDGetTotalTime
            sub eax, ebp
            cmp eax, 0x14
            jae L004b1f62
    L004b1f56:
            call PDGetTotalTime
            sub eax, ebp
            cmp eax, 0x14
            jb L004b1f56
    L004b1f62:
            call PDGetTotalTime
            mov esi, dword ptr [esp + 0x20]
            mov ebp, eax
            test esi, esi
            je L004b1f74
            dec esi
            jmp L004b1f79
    L004b1f74:
            mov esi, 2
    L004b1f79:
            mov ecx, 1
            call RemoveTransientBitmaps
            mov eax, dword ptr [gDials_pix]
            push 0x40
            mov dx, word ptr [eax + 0x34]
            shl esi, 6
            push edx
            push esi
            push 0
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            mov cx, word ptr [eax + edi]
            mov dx, word ptr [eax + ebx]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            call DRPixelmapRectangleMaskedCopy
            mov ecx, dword ptr [gFrame_period]
            call ProcessFlicQueue
            call DoMouseCursor
            xor ecx, ecx
            call PDScreenBufferSwap
            call PDGetTotalTime
            sub eax, ebp
            cmp eax, 0x14
            jae L004b1fde
    L004b1fd2:
            call PDGetTotalTime
            sub eax, ebp
            cmp eax, 0x14
            jb L004b1fd2
    L004b1fde:
            call PDGetTotalTime
            mov esi, dword ptr [esp + 0x20]
            mov ebp, eax
            cmp esi, 0x18
            jge L004b1ff1
            inc esi
            jmp L004b1ff6
    L004b1ff1:
            mov esi, 0x16
    L004b1ff6:
            mov ecx, 1
            call RemoveTransientBitmaps
            mov eax, dword ptr [gDials_pix]
            push 0x40
            mov dx, word ptr [eax + 0x34]
            shl esi, 6
            push edx
            push esi
            push 0
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            mov cx, word ptr [eax + edi]
            mov dx, word ptr [eax + ebx]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            call DRPixelmapRectangleMaskedCopy
            mov ecx, dword ptr [gFrame_period]
            call ProcessFlicQueue
            call DoMouseCursor
            xor ecx, ecx
            call PDScreenBufferSwap
            call PDGetTotalTime
            sub eax, ebp
            cmp eax, 0x14
            jae L004b205b
    L004b204f:
            call PDGetTotalTime
            sub eax, ebp
            cmp eax, 0x14
            jb L004b204f
    L004b205b:
            call PDGetTotalTime
            mov ecx, 1
            mov esi, eax
            call RemoveTransientBitmaps
            mov eax, dword ptr [gDials_pix]
            mov ecx, dword ptr [esp + 0x10]
            push 0x40
            mov dx, word ptr [eax + 0x34]
            push edx
            push ecx
            push 0
            mov ecx, dword ptr [gBack_screen]
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            mov dx, word ptr [eax + edi]
            push edx
            mov dx, word ptr [eax + ebx]
            call DRPixelmapRectangleMaskedCopy
            mov ecx, dword ptr [gFrame_period]
            call ProcessFlicQueue
            call DoMouseCursor
            xor ecx, ecx
            call PDScreenBufferSwap
            call PDGetTotalTime
            sub eax, esi
            cmp eax, 0x14
            jae L004b20c8
    L004b20bc:
            call PDGetTotalTime
            sub eax, esi
            cmp eax, 0x14
            jb L004b20bc
    L004b20c8:
            call PDGetTotalTime
            mov esi, dword ptr [esp + 0x20]
            mov ebp, eax
            test esi, esi
            je L004b20da
            dec esi
            jmp L004b20df
    L004b20da:
            mov esi, 2
    L004b20df:
            mov ecx, 1
            call RemoveTransientBitmaps
            mov eax, dword ptr [gDials_pix]
            push 0x40
            mov cx, word ptr [eax + 0x34]
            shl esi, 6
            push ecx
            push esi
            push 0
            mov ecx, dword ptr [gBack_screen]
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            mov dx, word ptr [eax + edi]
            push edx
            mov dx, word ptr [eax + ebx]
            call DRPixelmapRectangleMaskedCopy
            mov ecx, dword ptr [gFrame_period]
            call ProcessFlicQueue
            call DoMouseCursor
            xor ecx, ecx
            call PDScreenBufferSwap
            call PDGetTotalTime
            sub eax, ebp
            cmp eax, 0x14
            jae L004b2144
    L004b2138:
            call PDGetTotalTime
            sub eax, ebp
            cmp eax, 0x14
            jb L004b2138
    L004b2144:
            mov ecx, 1
            call RemoveTransientBitmaps
            mov eax, dword ptr [gDials_pix]
            mov edx, dword ptr [esp + 0x10]
            push 0x40
            mov cx, word ptr [eax + 0x34]
            push ecx
            push edx
            push 0
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            mov cx, word ptr [eax + edi]
            mov dx, word ptr [eax + ebx]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            call DRPixelmapRectangleMaskedCopy
            mov ecx, dword ptr [gFrame_period]
            call ProcessFlicQueue
            call DoMouseCursor
            xor ecx, ecx
            call PDScreenBufferSwap
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 4
            nop
            nop
            nop
            nop
            mov eax, dword ptr [gProgram_state+0x70]
            push esi
            mov esi, ecx
            push 0
            lea edx, [eax*4]
            xor ecx, ecx
            call L004b1d80
            mov ecx, dword ptr [gProgram_state+0x74]
            push 0
            lea edx, [ecx*4]
            mov ecx, 1
            call L004b1d80
            mov eax, esi
            pop esi
            ret 0xc
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            push ebx
            mov ebx, ecx
            mov eax, dword ptr [ebx]
            cmp eax, 2
            je L004b2238
            push edi
            push esi
            test eax, eax
            mov esi, offset gProgram_state+0x70
            je L004b21fa
            mov esi, offset gProgram_state+0x74
    L004b21fa:
            mov edi, dword ptr [esi]
            lea eax, [edi - 1]
            test eax, eax
            mov dword ptr [esi], eax
            jge L004b220b
            mov dword ptr [esi], 0
    L004b220b:
            xor ecx, ecx
            call SetSoundVolumes
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0xbb8
            call DRS3StartSound
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [ebx]
            shl eax, 2
            push eax
            lea edx, [edi*4]
            call L004b1d80
            pop esi
            pop edi
    L004b2238:
            xor eax, eax
            pop ebx
            ret
            nop
            nop
            nop
            nop
            push ebx
            mov ebx, ecx
            mov eax, dword ptr [ebx]
            cmp eax, 2
            je L004b2299
            push edi
            push esi
            test eax, eax
            mov esi, offset gProgram_state+0x70
            je L004b225a
            mov esi, offset gProgram_state+0x74
    L004b225a:
            mov edi, dword ptr [esi]
            lea eax, [edi + 1]
            cmp eax, 6
            mov dword ptr [esi], eax
            jle L004b226c
            mov dword ptr [esi], 6
    L004b226c:
            xor ecx, ecx
            call SetSoundVolumes
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0xbb8
            call DRS3StartSound
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [ebx]
            shl eax, 2
            push eax
            lea edx, [edi*4]
            call L004b1d80
            pop esi
            pop edi
    L004b2299:
            xor eax, eax
            pop ebx
            ret
            nop
            nop
            nop
            push ecx
            mov eax, dword ptr [gCurrent_graf_data]
            push ebx
            mov ebx, ecx
            push esi
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [eax + 0x124]
            sub ecx, edx
            mov edx, dword ptr [eax + 0x128]
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x10], ecx
            fild dword ptr [esp + 0x10]
            sub edx, eax
            push edi
            mov dword ptr [esp + 0x14], edx
            fstp dword ptr [esp + 0xc]
            fild dword ptr [esp + 0x14]
            fst dword ptr [esp + 0x14]
            fcomp dword ptr [gMatchData_0058a6b0]
            fnstsw ax
            test ah, 0x41
            jne L004b23c2
            fld dword ptr [esp + 0xc]
            fcomp dword ptr [gMatchData_0058a6b0]
            fnstsw ax
            test ah, 0x40
            jne L004b230b
            fld dword ptr [esp + 0x14]
            fdiv dword ptr [esp + 0xc]
            fld1
            fpatan
            jmp L004b2311
    L004b230b:
            fld dword ptr [gMatchFloat_0058a6b4]
    L004b2311:
            fcom dword ptr [gMatchData_0058a6b0]
            fnstsw ax
            test ah, 1
            je L004b2324
            fsub qword ptr [gMatchDouble_0058a6b8]
    L004b2324:
            fcom qword ptr [gMatchDouble_0058a6c0]
            fnstsw ax
            test ah, 0x41
            jne L004b23c0
            fcom qword ptr [gMatchDouble_0058a6c8]
            fnstsw ax
            test ah, 1
            je L004b23c0
            mov eax, dword ptr [ebx]
            mov esi, offset gProgram_state+0x70
            test eax, eax
            je L004b2352
            mov esi, offset gProgram_state+0x74
    L004b2352:
            fsub qword ptr [gMatchDouble_0058a6c8]
            mov edi, dword ptr [esi]
            fsubr qword ptr [gMatchDouble_0058a6d0]
            fmul qword ptr [gMatchDouble_0058a6d8]
            call _ftol
            cmp eax, 6
            mov dword ptr [esi], eax
            jle L004b237a
            mov dword ptr [esi], 6
            jmp L004b2384
    L004b237a:
            test eax, eax
            jge L004b2384
            mov dword ptr [esi], 0
    L004b2384:
            cmp dword ptr [esi], edi
            je L004b23c2
            xor ecx, ecx
            call SetSoundVolumes
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0xbb8
            cmp eax, edi
            call DRS3StartSound
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [ebx]
            shl eax, 2
            push eax
            lea edx, [edi*4]
            call L004b1d80
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            pop ecx
            ret 8
    L004b23c0:
            fstp st(0)
    L004b23c2:
            pop edi
            pop esi
            xor eax, eax
            pop ebx
            pop ecx
            ret 8
            nop
            nop
            nop
            nop
            nop
            push esi
            push edi
            mov ecx, 1
            call RemoveTransientBitmaps
            call DontLetFlicFuckWithPalettes
            call TurnFlicTransparencyOn
            xor edi, edi
            mov esi, offset gUNK_0065bd80
    L004b23ed:
            mov ecx, dword ptr [esi]
            mov eax, dword ptr [esi - 4]
            add ecx, edi
            push eax
            mov edx, dword ptr [ecx*4 + gDial_flic_options+0xc]
            mov ecx, 0x120
            call RunFlicAt
            add esi, 0x20
            add edi, 8
            cmp esi, offset gDial_flic_options+0x188
            jl L004b23ed
            call TurnFlicTransparencyOff
            call LetFlicFuckWithPalettes
            pop edi
            pop esi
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
            nop
            nop
    }
}
