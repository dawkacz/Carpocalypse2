/* Original assembly of LoadInOppoPaths. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a9610
void C2_NAKED C2_HOOK_FASTCALL LoadInOppoPaths(FILE* pF) {
    __asm {
            sub esp, 0x14c
            push ebx
            push ebp
            push esi
            push edi
            mov ebx, ecx
            push offset gMatchData_0065a730
            mov dword ptr [esp + 0x14], ebx
            call DoNotDprintf_opponent
            add esp, 4
            xor eax, eax
            mov dword ptr [gProgram_state+0x1c28], eax
            mov dword ptr [gProgram_state+0x1c2c], eax
            mov dword ptr [gProgram_state+0x5ec0], eax
            mov dword ptr [gProgram_state+0x5ec4], eax
            mov dword ptr [gBit_per_node], eax
            mov dword ptr [gBIG_APC_index], 0xffffffff
    L004a9652:
            lea edx, [esp + 0x5c]
            mov ecx, ebx
            call GetALineAndDontArgue
            mov edi, eax
            test edi, edi
            je L004a9c43
            lea esi, [esp + 0x5c]
            mov ecx, offset gMatchFloat_0065a718
    L004a9670:
            mov al, byte ptr [ecx]
            mov dl, al
            cmp al, byte ptr [esi]
            jne L004a9694
            test dl, dl
            je L004a9690
            mov al, byte ptr [ecx + 1]
            mov dl, al
            cmp al, byte ptr [esi + 1]
            jne L004a9694
            add ecx, 2
            add esi, 2
            test dl, dl
            jne L004a9670
    L004a9690:
            xor ecx, ecx
            jmp L004a9699
    L004a9694:
            sbb ecx, ecx
            sbb ecx, -1
    L004a9699:
            test ecx, ecx
            jne L004a9652
            test edi, edi
            je L004a9c43
            mov ecx, ebx
            call GetAnInt
            mov ebp, eax
            test ebp, ebp
            je L004a9716
            mov ecx, dword ptr [gProgram_state+0x1c28]
            push 0xba
            lea edx, [ebp + ecx]
            shl edx, 5
            push edx
            call BrMemAllocate
            mov ecx, dword ptr [gProgram_state+0x1c28]
            mov esi, dword ptr [gProgram_state+0x5ec0]
            shl ecx, 5
            mov ebx, eax
            mov eax, ecx
            mov edi, ebx
            add esp, 8
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov eax, dword ptr [gProgram_state+0x5ec0]
            test eax, eax
            je L004a9700
            push eax
            call BrMemFree
            add esp, 4
    L004a9700:
            mov eax, dword ptr [gProgram_state+0x1c28]
            mov dword ptr [gProgram_state+0x5ec0], ebx
            mov ebx, dword ptr [esp + 0x10]
            add eax, ebp
            mov dword ptr [gProgram_state+0x1c28], eax
    L004a9716:
            mov ecx, dword ptr [gProgram_state+0x1c28]
            push ebp
            add ebp, ecx
            shl ebp, 5
            push ebp
            push offset gMatchFloat_0065a6d8
            call DoNotDprintf_opponent
            mov eax, dword ptr [gProgram_state+0x1c28]
            add esp, 0xc
            test eax, eax
            je L004a9796
            xor edi, edi
            test eax, eax
            jle L004a9796
            xor esi, esi
    L004a9741:
            lea edx, [esp + 0x40]
            lea eax, [esp + 0x48]
            push edx
            push eax
            lea edx, [esp + 0x4c]
            mov ecx, ebx
            call GetThreeFloats
            fld dword ptr [esp + 0x44]
            mov ecx, dword ptr [gProgram_state+0x5ec0]
            inc edi
            fstp dword ptr [ecx + esi]
            fld dword ptr [esp + 0x48]
            mov edx, dword ptr [gProgram_state+0x5ec0]
            add esi, 0x20
            fstp dword ptr [edx + esi - 0x1c]
            fld dword ptr [esp + 0x40]
            mov eax, dword ptr [gProgram_state+0x5ec0]
            fstp dword ptr [eax + esi - 0x18]
            mov ecx, dword ptr [gProgram_state+0x5ec0]
            mov byte ptr [ecx + esi - 4], 0
            mov eax, dword ptr [gProgram_state+0x1c28]
            cmp edi, eax
            jl L004a9741
    L004a9796:
            mov ecx, ebx
            call GetAnInt
            mov ebp, eax
            test ebp, ebp
            je L004a980c
            mov edx, dword ptr [gProgram_state+0x1c2c]
            push 0xbb
            lea eax, [ebp + edx]
            lea eax, [eax + eax*4]
            shl eax, 2
            push eax
            call BrMemAllocate
            mov ebx, eax
            mov eax, dword ptr [gProgram_state+0x1c2c]
            mov esi, dword ptr [gProgram_state+0x5ec4]
            mov edi, ebx
            lea ecx, [eax + eax*4]
            add esp, 8
            shl ecx, 2
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov eax, dword ptr [gProgram_state+0x5ec4]
            test eax, eax
            je L004a97f6
            push eax
            call BrMemFree
            add esp, 4
    L004a97f6:
            mov eax, dword ptr [gProgram_state+0x1c2c]
            mov dword ptr [gProgram_state+0x5ec4], ebx
            mov ebx, dword ptr [esp + 0x10]
            add eax, ebp
            mov dword ptr [gProgram_state+0x1c2c], eax
    L004a980c:
            mov eax, dword ptr [gProgram_state+0x1c2c]
            push ebp
            add ebp, eax
            lea ecx, [ebp + ebp*4]
            shl ecx, 2
            push ecx
            push offset gMatchFloat_0065a694
            call DoNotDprintf_opponent
            mov eax, dword ptr [gProgram_state+0x1c2c]
            add esp, 0xc
            test eax, eax
            je L004a9a09
            xor ebp, ebp
            test eax, eax
            jle L004a9a09
            xor esi, esi
    L004a9842:
            call PossibleService
            lea edx, [esp + 0x20]
            mov ecx, ebx
            push edx
            mov edx, 8
            call GetNScalars
            fld dword ptr [esp + 0x20]
            call _ftol
            mov ecx, dword ptr [gProgram_state+0x5ec4]
            mov word ptr [ecx + esi], ax
            fld dword ptr [esp + 0x24]
            call _ftol
            mov edx, dword ptr [gProgram_state+0x5ec4]
            mov word ptr [edx + esi + 2], ax
            fld dword ptr [esp + 0x28]
            call _ftol
            mov ecx, dword ptr [gProgram_state+0x5ec4]
            mov byte ptr [ecx + esi + 4], al
            fld dword ptr [esp + 0x2c]
            call _ftol
            mov edx, dword ptr [gProgram_state+0x5ec4]
            mov byte ptr [edx + esi + 6], al
            fld dword ptr [esp + 0x30]
            call _ftol
            mov ecx, dword ptr [gProgram_state+0x5ec4]
            mov byte ptr [ecx + esi + 5], al
            fld dword ptr [esp + 0x34]
            call _ftol
            mov edx, dword ptr [gProgram_state+0x5ec4]
            mov byte ptr [edx + esi + 7], al
            mov eax, dword ptr [gProgram_state+0x5ec4]
            fld dword ptr [esp + 0x38]
            fstp dword ptr [eax + esi + 8]
            mov ecx, dword ptr [gProgram_state+0x5ec4]
            mov eax, dword ptr [gProgram_state+0x5ec0]
            movsx edx, word ptr [ecx + esi + 2]
            movsx edi, word ptr [ecx + esi]
            shl edx, 5
            shl edi, 5
            fld dword ptr [edx + eax]
            fsub dword ptr [edi + eax]
            fstp dword ptr [esp + 0x14]
            movsx edx, word ptr [ecx + esi + 2]
            movsx edi, word ptr [ecx + esi]
            shl edx, 5
            shl edi, 5
            fld dword ptr [edx + eax + 4]
            fsub dword ptr [edi + eax + 4]
            fstp dword ptr [esp + 0x18]
            movsx edx, word ptr [ecx + esi + 2]
            movsx edi, word ptr [ecx + esi]
            shl edx, 5
            shl edi, 5
            fld dword ptr [edx + eax + 8]
            fsub dword ptr [edi + eax + 8]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            faddp st(1), st(0)
            fsqrt
            fstp dword ptr [ecx + esi + 0xc]
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [gMatchFloat_0058a4f4]
            fld dword ptr [esp + 0x3c]
            fnstsw ax
            test ah, 1
            jne L004a998b
            fsub dword ptr [gMatchFloat_0058a4f4]
            call _ftol
            mov ecx, dword ptr [gProgram_state+0x5ec4]
            mov byte ptr [ecx + esi + 0x10], al
            mov edx, dword ptr [gProgram_state+0x5ec4]
            mov byte ptr [edx + esi + 0x11], 1
            jmp L004a99a5
    L004a998b:
            call _ftol
            mov ecx, dword ptr [gProgram_state+0x5ec4]
            mov byte ptr [ecx + esi + 0x10], al
            mov edx, dword ptr [gProgram_state+0x5ec4]
            mov byte ptr [edx + esi + 0x11], 0
    L004a99a5:
            mov edi, esi
            mov ebx, 2
    L004a99ac:
            mov eax, dword ptr [gProgram_state+0x5ec4]
            mov ecx, dword ptr [gProgram_state+0x5ec0]
            movsx edx, word ptr [eax + edi]
            mov eax, edx
            shl eax, 5
            add eax, ecx
            mov cl, byte ptr [eax + 0x1c]
            cmp cl, 8
            jae L004a99df
            and ecx, 0xff
            mov word ptr [eax + ecx*2 + 0xc], bp
            mov cl, byte ptr [eax + 0x1c]
            inc cl
            mov byte ptr [eax + 0x1c], cl
            jmp L004a99ee
    L004a99df:
            push edx
            push ebp
            push offset gMatchFloat_0065a64c
            call DoNotDprintf_opponent
            add esp, 0xc
    L004a99ee:
            add edi, 2
            dec ebx
            jne L004a99ac
            mov eax, dword ptr [gProgram_state+0x1c2c]
            mov ebx, dword ptr [esp + 0x10]
            inc ebp
            add esi, 0x14
            cmp ebp, eax
            jl L004a9842
    L004a9a09:
            mov eax, dword ptr [gAusterity_mode]
            test eax, eax
            jne L004a9b63
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            jne L004a9b63
            mov ecx, ebx
            call GetAnInt
            test eax, eax
            mov dword ptr [gProgram_state+0x1c24], eax
            je L004a9b94
            xor edi, edi
            test eax, eax
            jle L004a9b94
            mov esi, offset gProgram_state+0x1c30
    L004a9a46:
            call PossibleService
            lea ecx, [esp + 0x20]
            mov edx, 6
            push ecx
            mov ecx, ebx
            call GetNScalars
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gMatchFloat_0058a4f8]
            mov edx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x24]
            mov ecx, dword ptr [esp + 0x28]
            mov dword ptr [esi], edx
            mov dword ptr [esi + 4], eax
            mov dword ptr [esi + 8], ecx
            fnstsw ax
            test ah, 0x40
            je L004a9aa9
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [gMatchFloat_0058a4f8]
            fnstsw ax
            test ah, 0x40
            je L004a9aa9
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [gMatchFloat_0058a4f8]
            fnstsw ax
            test ah, 0x40
            je L004a9aa9
            mov dword ptr [gBIG_APC_index], edi
    L004a9aa9:
            lea edx, [esp + 0x58]
            lea eax, [esp + 0x4c]
            push edx
            lea ecx, [esp + 0x18]
            push eax
            push ecx
            mov edx, esi
            xor ecx, ecx
            call FindNearestGeneralSection
            fld dword ptr [gOppo_render_zero]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x14]
            fsubr st(0), st(2)
            fxch st(1)
            fsub st(0), st(2)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x4c]
            fxch st(3)
            fstp dword ptr [esi + 0x78]
            fld dword ptr [esp + 0x50]
            fxch st(2)
            mov dword ptr [esi + 0x7c], 0
            fstp dword ptr [esi + 0x80]
            fsub dword ptr [esi + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x26
            fld dword ptr [esi + 0x78]
            fxch st(2)
            fsub dword ptr [esi + 4]
            fld dword ptr [esi + 0x7c]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gOppo_render_zero]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004a9b50
            fld dword ptr [esi + 0x78]
            fchs
            fstp dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fchs
            fstp dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x80]
            fchs
            fstp dword ptr [esi + 0x80]
    L004a9b50:
            mov eax, dword ptr [gProgram_state+0x1c24]
            inc edi
            add esi, 0xc
            cmp edi, eax
            jl L004a9a46
            jmp L004a9b94
    L004a9b63:
            mov ecx, ebx
            call GetAnInt
            xor esi, esi
            mov dword ptr [gProgram_state+0x1c24], eax
            test eax, eax
            jle L004a9b8a
    L004a9b75:
            lea edx, [esp + 0x5c]
            mov ecx, ebx
            call GetALineAndDontArgue
            mov eax, dword ptr [gProgram_state+0x1c24]
            inc esi
            cmp esi, eax
            jl L004a9b75
    L004a9b8a:
            mov dword ptr [gProgram_state+0x1c24], 0
    L004a9b94:
            lea edx, [esp + 0x5c]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea esi, [esp + 0x5c]
            mov eax, offset gMatchFloat_0065a634
    L004a9ba8:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L004a9bcc
            test cl, cl
            je L004a9bc8
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L004a9bcc
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004a9ba8
    L004a9bc8:
            xor eax, eax
            jmp L004a9bd1
    L004a9bcc:
            sbb eax, eax
            sbb eax, -1
    L004a9bd1:
            test eax, eax
            jne L004a9b94
            mov eax, dword ptr [gProgram_state+0x1c2c]
            test eax, eax
            je L004a9c04
            mov eax, dword ptr [gProgram_state+0x1c28]
            push 0xbd
            add eax, 7
            cdq
            and edx, 7
            add eax, edx
            sar eax, 3
            push eax
            call BrMemAllocate
            add esp, 8
            mov dword ptr [gBit_per_node], eax
            jmp L004a9c0e
    L004a9c04:
            mov dword ptr [gBit_per_node], 0
    L004a9c0e:
            push offset gMatchFloat_0065a610
            call DoNotDprintf_opponent
            mov ecx, dword ptr [gProgram_state+0x1c28]
            add esp, 4
            push ecx
            push offset gMatchString_00594fa8
            call DoNotDprintf_opponent
            mov edx, dword ptr [gProgram_state+0x1c2c]
            add esp, 8
            push edx
            push offset gMatchString_0065a600
            call DoNotDprintf_opponent
            add esp, 8
    L004a9c43:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14c
            ret
            nop
            nop
    }
}
