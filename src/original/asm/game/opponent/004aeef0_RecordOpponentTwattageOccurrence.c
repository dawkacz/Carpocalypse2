/* Original assembly of RecordOpponentTwattageOccurrence. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004aeef0
void C2_NAKED C2_HOOK_FASTCALL RecordOpponentTwattageOccurrence(tCar_spec* pTwatter, tCar_spec* pTwattee) {
    __asm {
            sub esp, 0x14
            push ebx
            push ebp
            push esi
            push edi
            mov ebx, ecx
            mov edi, edx
            test ebx, ebx
            mov dword ptr [esp + 0x10], edi
            mov eax, 6
            je L004aef0d
            cmp dword ptr [ebx + 0xc], eax
            je L004aef1e
    L004aef0d:
            test edi, edi
            je L004af464
            cmp dword ptr [edi + 0xc], eax
            jne L004af464
    L004aef1e:
            fld dword ptr [edi + 0x133c]
            fst dword ptr [esp + 0x14]
            fld qword ptr [gMatchDouble_0058a5e8]
            fxch st(1)
            fst qword ptr [esp + 0x1c]
            fmul qword ptr [gMatchDouble_0058a5e0]
            fsqrt
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L004aef51
            fstp st(0)
            fld qword ptr [gMatchDouble_0058a5e8]
            jmp L004aef59
    L004aef51:
            fld dword ptr [esp + 0x14]
            fstp qword ptr [esp + 0x1c]
    L004aef59:
            call _ftol
            mov esi, eax
            mov eax, 0x66666667
            imul esi
            sar edx, 2
            mov eax, edx
            xor ecx, ecx
            mov cx, word ptr [edi + 0x80]
            mov dword ptr [esp + 0x18], esi
            shr eax, 0x1f
            add edx, eax
            and cl, 0
            xor eax, eax
            cmp ecx, 0x300
            sete al
            mov ecx, dword ptr [gBig_bang]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea edx, [edx + eax*2]
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x14], edx
            push edx
            mov edx, dword ptr [esp + 0x24]
            push ecx
            push esi
            push edx
            lea ecx, [edi + 0xec]
            push eax
            mov eax, dword ptr [gAcme_frame_count]
            lea edx, [ebx + 0xec]
            push ecx
            push edx
            push eax
            push offset gMatchFloat_0065b980
            call DoNotDprintf_opponent
            add esp, 0x24
            cmp esi, 5
            jl L004af464
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [ebx + 0x1564], edi
            mov dword ptr [ebx + 0x1544], ecx
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [edi + 0x1544], edx
            mov edx, dword ptr [edi + 0x153c]
            or edx, 1
            mov dword ptr [edi + 0x1560], ebx
            mov dword ptr [edi + 0x153c], edx
            mov ecx, dword ptr [gBig_bang]
            cmp esi, ecx
            mov eax, edx
            mov ebp, 2
            jge L004af02e
            xor ecx, ecx
            mov cx, word ptr [edi + 0x80]
            and cl, 0
            cmp ecx, 0x300
            jne L004af036
    L004af02e:
            or eax, ebp
            mov dword ptr [edi + 0x153c], eax
    L004af036:
            cmp esi, 0x50
            jl L004af049
            mov eax, dword ptr [edi + 0x153c]
            or al, 4
            mov dword ptr [edi + 0x153c], eax
    L004af049:
            test ebx, ebx
            mov eax, 8
            je L004af193
            cmp dword ptr [ebx + 0xc], eax
            jne L004af193
            xor eax, eax
            mov ax, word ptr [edi + 0x80]
            and al, 0
            cmp eax, 0x200
            jne L004af0a5
            mov edx, dword ptr [gProgram_state+0x1c20]
            xor eax, eax
            mov ecx, offset gProgram_state+0x1d28
    L004af07e:
            cmp eax, edx
            jge L004af0e0
            cmp dword ptr [ecx], edi
            je L004af08f
            inc eax
            add ecx, 0x1a4
            jmp L004af07e
    L004af08f:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea eax, [ecx + ecx*2]
            lea edx, [eax + eax*4]
            lea eax, [edx*4 + gProgram_state+0x1d20]
            jmp L004af0e2
    L004af0a5:
            cmp eax, 0x300
            jne L004af0e0
            mov edx, dword ptr [gNumber_of_cops_before_faffage]
            xor eax, eax
            mov ecx, offset gProgram_state+0x4e60
    L004af0b9:
            cmp eax, edx
            jge L004af0e0
            cmp dword ptr [ecx], edi
            je L004af0ca
            inc eax
            add ecx, 0x1a4
            jmp L004af0b9
    L004af0ca:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea eax, [ecx + ecx*2]
            lea eax, [eax + eax*4]
            lea eax, [eax*4 + gProgram_state+0x4e58]
            jmp L004af0e2
    L004af0e0:
            xor eax, eax
    L004af0e2:
            test byte ptr [edi + 0x153c], 4
            je L004af151
            mov ecx, dword ptr [eax]
            mov edx, ecx
            shl edx, 3
            sub edx, ecx
            mov ecx, dword ptr [gOpponents]
            shl edx, 6
            cmp dword ptr [edx + ecx + 0x19c], 5
            jge L004af151
            cmp esi, 0x64
            mov ecx, 0x64
            jg L004af113
            mov ecx, esi
    L004af113:
            mov esi, dword ptr [eax + 8]
            lea ecx, [ecx + ecx*2]
            lea edx, [ecx + ecx*4]
            lea ecx, [edx + edx + 0x3e8]
            xor edx, edx
            mov dword ptr [esi + 0x12b8], edx
            mov esi, dword ptr [eax + 8]
            mov dword ptr [esi + 0x12c0], edx
            mov esi, dword ptr [eax + 8]
            mov dword ptr [esi + 0x1254], edx
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            add ecx, edx
            mov edx, dword ptr [eax + 0x5c]
            cmp edx, ecx
            jbe L004af14e
            mov ecx, edx
    L004af14e:
            mov dword ptr [eax + 0x5c], ecx
    L004af151:
            mov eax, dword ptr [eax]
            mov edx, dword ptr [gOpponents]
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            xor eax, eax
            shl ecx, 6
            mov al, byte ptr [ecx + edx + 0x1b8]
            lea ecx, [ecx + edx + 0x1b8]
            mov edx, eax
            mov eax, dword ptr [esp + 0x14]
            add eax, edx
            cmp eax, 0x64
            jle L004af462
            mov eax, 0x64
            mov byte ptr [ecx], al
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret
    L004af193:
            test edi, edi
            je L004af283
            cmp dword ptr [edi + 0xc], eax
            jne L004af283
            xor eax, eax
            mov ax, word ptr [ebx + 0x80]
            and al, 0
            cmp eax, 0x200
            jne L004af1ea
            mov edx, dword ptr [gProgram_state+0x1c20]
            xor eax, eax
            mov ecx, offset gProgram_state+0x1d28
    L004af1c3:
            cmp eax, edx
            jge L004af225
            cmp dword ptr [ecx], ebx
            je L004af1d4
            inc eax
            add ecx, 0x1a4
            jmp L004af1c3
    L004af1d4:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea eax, [ecx + ecx*2]
            lea eax, [eax + eax*4]
            lea eax, [eax*4 + gProgram_state+0x1d20]
            jmp L004af227
    L004af1ea:
            cmp eax, 0x300
            jne L004af225
            mov edx, dword ptr [gNumber_of_cops_before_faffage]
            xor eax, eax
            mov ecx, offset gProgram_state+0x4e60
    L004af1fe:
            cmp eax, edx
            jge L004af225
            cmp dword ptr [ecx], ebx
            je L004af20f
            inc eax
            add ecx, 0x1a4
            jmp L004af1fe
    L004af20f:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea eax, [ecx + ecx*2]
            lea ecx, [eax + eax*4]
            lea eax, [ecx*4 + gProgram_state+0x4e58]
            jmp L004af227
    L004af225:
            xor eax, eax
    L004af227:
            cmp dword ptr [eax + 4], ebp
            jne L004af240
            cmp dword ptr [eax + 0x114], edi
            jne L004af240
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [eax + 0x120], edx
    L004af240:
            mov edx, dword ptr [eax + 4]
            mov ecx, dword ptr [eax]
            cmp edx, ebp
            jne L004af24d
            xor edx, edx
            jmp L004af254
    L004af24d:
            mov eax, dword ptr [esp + 0x14]
            lea edx, [eax + eax]
    L004af254:
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            mov ecx, dword ptr [gOpponents]
            shl eax, 6
            lea ecx, [eax + ecx + 0x1b8]
            xor eax, eax
            mov al, byte ptr [ecx]
            sub eax, edx
            jns L004af462
            xor eax, eax
            mov byte ptr [ecx], al
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret
    L004af283:
            mov esi, dword ptr [gProgram_state+0x1c20]
            xor eax, eax
            mov ax, word ptr [ebx + 0x80]
            and al, 0
            cmp eax, 0x200
            jne L004af2c9
            xor eax, eax
            mov ecx, offset gProgram_state+0x1d28
    L004af2a2:
            cmp eax, esi
            jge L004af304
            cmp dword ptr [ecx], ebx
            je L004af2b3
            inc eax
            add ecx, 0x1a4
            jmp L004af2a2
    L004af2b3:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea eax, [ecx + ecx*2]
            lea edx, [eax + eax*4]
            lea ebp, [edx*4 + gProgram_state+0x1d20]
            jmp L004af306
    L004af2c9:
            cmp eax, 0x300
            jne L004af304
            mov edx, dword ptr [gNumber_of_cops_before_faffage]
            xor eax, eax
            mov ecx, offset gProgram_state+0x4e60
    L004af2dd:
            cmp eax, edx
            jge L004af304
            cmp dword ptr [ecx], ebx
            je L004af2ee
            inc eax
            add ecx, 0x1a4
            jmp L004af2dd
    L004af2ee:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea eax, [ecx + ecx*2]
            lea eax, [eax + eax*4]
            lea ebp, [eax*4 + gProgram_state+0x4e58]
            jmp L004af306
    L004af304:
            xor ebp, ebp
    L004af306:
            xor eax, eax
            mov ax, word ptr [edi + 0x80]
            and al, 0
            cmp eax, 0x200
            jne L004af346
            xor eax, eax
            mov ecx, offset gProgram_state+0x1d28
    L004af31f:
            cmp eax, esi
            jge L004af389
            cmp dword ptr [ecx], edi
            je L004af330
            inc eax
            add ecx, 0x1a4
            jmp L004af31f
    L004af330:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea eax, [ecx + ecx*2]
            lea ecx, [eax + eax*4]
            lea eax, [ecx*4 + gProgram_state+0x1d20]
            jmp L004af38b
    L004af346:
            cmp eax, 0x300
            jne L004af389
            mov ecx, 3
            xor esi, esi
            call GetCarCount
            test eax, eax
            jle L004af389
            mov edi, offset gProgram_state+0x4e60
    L004af362:
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [edi]
            cmp eax, edx
            je L004af46c
            mov ecx, 3
            inc esi
            add edi, 0x1a4
            call GetCarCount
            cmp esi, eax
            jl L004af362
            mov edi, dword ptr [esp + 0x10]
    L004af389:
            xor eax, eax
    L004af38b:
            test byte ptr [edi + 0x153c], 4
            je L004af3f2
            mov ecx, dword ptr [eax]
            mov edx, ecx
            shl edx, 3
            sub edx, ecx
            mov ecx, dword ptr [gOpponents]
            shl edx, 6
            cmp dword ptr [edx + ecx + 0x19c], 5
            jge L004af3f2
            mov ecx, dword ptr [esp + 0x18]
            mov esi, dword ptr [eax + 8]
            lea ecx, [ecx + ecx*2]
            lea edx, [ecx + ecx*4]
            lea ecx, [edx + edx + 0x3e8]
            xor edx, edx
            mov dword ptr [esi + 0x12b8], edx
            mov esi, dword ptr [eax + 8]
            mov dword ptr [esi + 0x12c0], edx
            mov esi, dword ptr [eax + 8]
            mov dword ptr [esi + 0x1254], edx
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            add ecx, edx
            mov edx, dword ptr [eax + 0x5c]
            cmp edx, ecx
            jbe L004af3ef
            mov ecx, edx
    L004af3ef:
            mov dword ptr [eax + 0x5c], ecx
    L004af3f2:
            mov ecx, dword ptr [ebp + 4]
            mov eax, dword ptr [eax]
            cmp ecx, 2
            jne L004af410
            cmp dword ptr [ebp + 0x114], edi
            jne L004af410
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [ebp + 0x120], ecx
    L004af410:
            xor edx, edx
            mov dx, word ptr [ebx + 0x80]
            and dl, 0
            cmp edx, 0x200
            jne L004af464
            xor ecx, ecx
            mov cx, word ptr [edi + 0x80]
            and cl, 0
            cmp ecx, 0x300
            jne L004af464
            mov edx, eax
            shl edx, 3
            sub edx, eax
            mov eax, dword ptr [gOpponents]
            shl edx, 6
            lea ecx, [edx + eax + 0x1b8]
            mov eax, dword ptr [esp + 0x14]
            xor edx, edx
            mov dl, byte ptr [ecx]
            add eax, edx
            cmp eax, 0x64
            jle L004af462
            mov eax, 0x64
    L004af462:
            mov byte ptr [ecx], al
    L004af464:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret
    L004af46c:
            mov eax, esi
            mov edi, dword ptr [esp + 0x10]
            shl eax, 3
            sub eax, esi
            lea eax, [eax + eax*2]
            lea eax, [eax + eax*4]
            lea eax, [eax*4 + gProgram_state+0x4e58]
            jmp L004af38b
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
