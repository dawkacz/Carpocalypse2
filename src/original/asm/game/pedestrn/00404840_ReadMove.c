/* Original assembly of ReadMove. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00404840
C2_NAKED tPed_move* C2_HOOK_FASTCALL ReadMove(const char* pName, tPed_form* pForm, const char* pLooping_reset_flags, const br_vector3* pMovement_direction, tU32 pFlags) {
    __asm {
            sub esp, 0x7bc
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x84], esi
            call BonerOpenMoves
            mov ebx, eax
            test ebx, ebx
            mov dword ptr [esp + 0x34], ebx
            jne L00404874
            push esi
            push 0x86
            call FatalError
            add esp, 8
    L00404874:
            push 0x82
            push 0x50
            call BrMemAllocate
            mov ebp, eax
            add esp, 8
            test ebp, ebp
            mov dword ptr [esp + 0x70], ebp
            jne L0040489b
            push eax
            push 0x87
            call FatalError
            add esp, 8
    L0040489b:
            mov ecx, ebx
            call ReadS32
            mov edi, eax
            mov ecx, ebx
            mov dword ptr [esp + 0x80], edi
            call ReadS32
            test edi, edi
            mov word ptr [ebp + 0x28], ax
            jle L004048ed
            lea esi, [esp + 0xc4]
    L004048c1:
            push ebx
            push 0x21
            mov edx, 1
            mov ecx, esi
            call PFfread
            mov ecx, ebx
            call ReadS32
            lea edx, [eax*4]
            mov ecx, ebx
            push 1
            call PFfseek
            add esi, 0x24
            dec edi
            jne L004048c1
    L004048ed:
            movsx eax, word ptr [ebp + 0x28]
            push 0x9c
            mov dword ptr [esp + 0x1c], 0
            lea ecx, [eax + eax*2]
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x24], 0
            lea edx, [eax + ecx*4]
            shl edx, 2
            push edx
            call BrMemAllocate
            xor edi, edi
            add esp, 8
            cmp word ptr [ebp + 0x28], di
            mov ebx, eax
            mov dword ptr [ebp + 0x4c], eax
            mov dword ptr [esp + 0x28], 0
            mov dword ptr [esp + 0x14], ebx
            jle L00404c10
    L0040493d:
            mov ecx, dword ptr [esp + 0x30]
            xor eax, eax
            push 0x85
            mov al, byte ptr [ecx + 0x29]
            lea edx, [eax + eax*2]
            push edx
            call BrMemAllocate
            mov dword ptr [ebx + 0x30], eax
            mov eax, dword ptr [esp + 0x88]
            add esp, 8
            cmp eax, edi
            jle L00404bf4
            lea ecx, [esp + 0xc4]
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [esp + 0x2c], ecx
    L00404978:
            lea esi, [esp + 0x40]
            mov ebp, 4
    L00404981:
            mov edi, 3
    L00404986:
            mov ecx, dword ptr [esp + 0x34]
            call ReadF32
            _emit 0xd9
        _emit 0x1e
            add esi, 4
            dec edi
            jne L00404986
            dec ebp
            jne L00404981
            mov eax, dword ptr [esp + 0x30]
            xor edx, edx
            xor ebp, ebp
            mov dl, byte ptr [eax + 0x29]
            test edx, edx
            jle L00404bd4
            mov edi, dword ptr [eax + 0x3c]
    L004049b0:
            mov eax, dword ptr [esp + 0x2c]
            mov esi, edi
    L004049b6:
            mov bl, byte ptr [eax]
            mov cl, bl
            cmp bl, byte ptr [esi]
            jne L004049da
            test cl, cl
            je L004049d6
            mov bl, byte ptr [eax + 1]
            mov cl, bl
            cmp bl, byte ptr [esi + 1]
            jne L004049da
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004049b6
    L004049d6:
            xor eax, eax
            jmp L004049df
    L004049da:
            sbb eax, eax
            sbb eax, -1
    L004049df:
            test eax, eax
            je L004049f4
            inc ebp
            add edi, 0x34
            cmp ebp, edx
            jl L004049b0
            mov ebx, dword ptr [esp + 0x14]
            jmp L00404bd4
    L004049f4:
            fld dword ptr [esp + 0x50]
            mov edx, dword ptr [esp + 0x5c]
            mov eax, dword ptr [esp + 0x44]
            fld st(0)
            mov dword ptr [esp + 0x50], edx
            mov dword ptr [esp + 0x10], eax
            fld dword ptr [esp + 0x50]
            fxch st(1)
            fchs
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fst dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x68]
            fxch st(4)
            fst dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x4c]
            mov edx, dword ptr [esp + 0x58]
            mov dword ptr [esp + 0x88], ecx
            mov eax, dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x88]
            fxch st(4)
            fst dword ptr [esp + 0x90]
            fxch st(4)
            fchs
            fstp dword ptr [esp + 0x58]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(4)
            fst dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [gMatchFloat_00589364]
            fxch st(3)
            fchs
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589364]
            fxch st(1)
            fst dword ptr [esp + 0x60]
            mov ecx, dword ptr [esp + 0x48]
            mov dword ptr [esp + 0x54], eax
            fxch st(4)
            fmul dword ptr [gMatchFloat_00589364]
            fxch st(3)
            fstp dword ptr [esp + 0x48]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589364]
            fld dword ptr [esp + 0x6c]
            fxch st(2)
            fstp dword ptr [esp + 0x54]
            fxch st(3)
            fstp dword ptr [esp + 0x5c]
            fxch st(1)
            fstp dword ptr [esp + 0x60]
            mov dword ptr [esp + 0x4c], edx
            mov edx, eax
            fstp dword ptr [esp + 0x68]
            mov dword ptr [esp + 0x44], ecx
            lea eax, [esp + 0x40]
            fstp dword ptr [esp + 0x6c]
            lea ecx, [esp + 0x94]
            push eax
            push ecx
            mov dword ptr [esp + 0x58], edx
            fstp st(0)
            call BrMatrix34LPNormalise
            mov edx, dword ptr [esp + 0x38]
            lea ecx, [ebp + ebp*2]
            add esp, 8
            mov eax, dword ptr [edx + 0x3c]
            lea edx, [ebp + ecx*4]
            cmp byte ptr [eax + edx*4 + 0x28], 0xff
            jne L00404b8c
            mov ebx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x28]
            mov ecx, 9
            lea esi, [esp + 0x94]
            mov edi, ebx
            test eax, eax
            rep movsd
            je L00404b69
            fld dword ptr [esp + 0xb8]
            fsub dword ptr [esp + 0x74]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [ebx + 0x24]
            fld dword ptr [esp + 0xbc]
            fsub dword ptr [esp + 0x78]
            fld dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [ebx + 0x28]
            fld dword ptr [esp + 0xc0]
            fsub dword ptr [esp + 0x7c]
            fstp dword ptr [ebx + 0x2c]
            fxch st(1)
            fadd dword ptr [ebx + 0x24]
            fxch st(2)
            fadd dword ptr [ebx + 0x28]
            fxch st(1)
            fadd dword ptr [ebx + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
    L00404b69:
            mov eax, dword ptr [esp + 0xb8]
            mov ecx, dword ptr [esp + 0xbc]
            mov edx, dword ptr [esp + 0xc0]
            mov dword ptr [esp + 0x74], eax
            mov dword ptr [esp + 0x78], ecx
            mov dword ptr [esp + 0x7c], edx
            jmp L00404b90
    L00404b8c:
            mov ebx, dword ptr [esp + 0x14]
    L00404b90:
            lea eax, [esp + 0x94]
            lea ecx, [esp + 0x38]
            push eax
            push ecx
            mov byte ptr [esp + 0x46], 0
            call BrMatrix34ToEuler
            mov ecx, dword ptr [ebx + 0x30]
            xor edx, edx
            mov dl, byte ptr [esp + 0x41]
            lea eax, [ebp + ebp*2]
            add esp, 8
            mov byte ptr [ecx + eax], dl
            mov ecx, dword ptr [ebx + 0x30]
            xor edx, edx
            mov dl, byte ptr [esp + 0x3b]
            mov byte ptr [ecx + eax + 1], dl
            mov ecx, dword ptr [ebx + 0x30]
            xor edx, edx
            mov dl, byte ptr [esp + 0x3d]
            mov byte ptr [ecx + eax + 2], dl
    L00404bd4:
            mov ecx, dword ptr [esp + 0x2c]
            mov eax, dword ptr [esp + 0x24]
            add ecx, 0x24
            dec eax
            mov dword ptr [esp + 0x2c], ecx
            mov dword ptr [esp + 0x24], eax
            jne L00404978
            mov ebp, dword ptr [esp + 0x70]
            xor edi, edi
    L00404bf4:
            mov eax, dword ptr [esp + 0x28]
            add ebx, 0x34
            movsx edx, word ptr [ebp + 0x28]
            inc eax
            mov dword ptr [esp + 0x14], ebx
            cmp eax, edx
            mov dword ptr [esp + 0x28], eax
            jl L0040493d
    L00404c10:
            mov esi, dword ptr [esp + 0x7d0]
            push 0x58
            push esi
            call strchr
            add esp, 8
            test eax, eax
            je L00404c49
            fld dword ptr [esp + 0x18]
            mov eax, dword ptr [ebp + 0x4c]
            mov dword ptr [esp + 0x18], 0
            fchs
            fstp dword ptr [eax + 0x24]
            mov al, byte ptr [ebp + 0x2b]
            mov ebx, 1
            or al, 1
            mov byte ptr [ebp + 0x2b], al
            jmp L00404c70
    L00404c49:
            mov eax, dword ptr [ebp + 0x4c]
            mov ebx, 1
            cmp word ptr [ebp + 0x28], bx
            jle L00404c6d
            mov ecx, dword ptr [eax + 0x58]
            mov dword ptr [eax + 0x24], ecx
            mov edx, dword ptr [ebp + 0x4c]
            fld dword ptr [edx + 0x24]
            fadd dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x18]
            jmp L00404c70
    L00404c6d:
            mov dword ptr [eax + 0x24], edi
    L00404c70:
            push 0x59
            push esi
            call strchr
            add esp, 8
            test eax, eax
            je L00404c99
            fld dword ptr [esp + 0x1c]
            mov ecx, dword ptr [ebp + 0x4c]
            mov dword ptr [esp + 0x1c], 0
            fchs
            fstp dword ptr [ecx + 0x28]
            or byte ptr [ebp + 0x2b], 2
            jmp L00404cbe
    L00404c99:
            cmp word ptr [ebp + 0x28], bx
            jle L00404cb8
            mov eax, dword ptr [ebp + 0x4c]
            mov edx, dword ptr [eax + 0x5c]
            mov dword ptr [eax + 0x28], edx
            mov eax, dword ptr [ebp + 0x4c]
            fld dword ptr [eax + 0x28]
            fadd dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x1c]
            jmp L00404cbe
    L00404cb8:
            mov ecx, dword ptr [ebp + 0x4c]
            mov dword ptr [ecx + 0x28], edi
    L00404cbe:
            push 0x5a
            push esi
            call strchr
            add esp, 8
            test eax, eax
            je L00404ce7
            fld dword ptr [esp + 0x20]
            mov edx, dword ptr [ebp + 0x4c]
            mov dword ptr [esp + 0x20], 0
            fchs
            fstp dword ptr [edx + 0x2c]
            or byte ptr [ebp + 0x2b], 4
            jmp L00404d09
    L00404ce7:
            cmp word ptr [ebp + 0x28], bx
            mov eax, dword ptr [ebp + 0x4c]
            jle L00404d06
            mov ecx, dword ptr [eax + 0x60]
            mov dword ptr [eax + 0x2c], ecx
            mov edx, dword ptr [ebp + 0x4c]
            fld dword ptr [edx + 0x2c]
            fadd dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x20]
            jmp L00404d09
    L00404d06:
            mov dword ptr [eax + 0x2c], edi
    L00404d09:
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x24]
            fcomp dword ptr [gFloat_00589358]
            fnstsw ax
            test ah, 0x40
            jne L00404e07
            test byte ptr [ebp + 0x2b], 1
            jne L00404e07
            fld dword ptr [esp + 0x24]
            fsqrt
            fcom dword ptr [gMatchFloat_00589368]
            fnstsw ax
            test ah, 0x41
            jne L00404d8a
            fdivr qword ptr [gMatchDouble_00589370]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [ebp + 0x34]
            fxch st(1)
            fstp dword ptr [ebp + 0x38]
            fstp dword ptr [ebp + 0x3c]
            jmp L00404d99
    L00404d8a:
            fstp st(0)
            mov dword ptr [ebp + 0x34], 0x3f800000
            mov dword ptr [ebp + 0x38], edi
            mov dword ptr [ebp + 0x3c], edi
    L00404d99:
            mov ecx, dword ptr [esp + 0x7d4]
            mov byte ptr [ebp + 0x2a], 0
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gFloat_00589358]
            fnstsw ax
            test ah, 0x40
            fstp st(0)
            je L00404df4
            mov ecx, dword ptr [ebp + 0x34]
            mov edx, dword ptr [ebp + 0x38]
            mov eax, dword ptr [ebp + 0x3c]
            mov dword ptr [ebp + 0x40], ecx
            mov dword ptr [ebp + 0x44], edx
            mov dword ptr [ebp + 0x48], eax
            jmp L00404e74
    L00404df4:
            mov edx, dword ptr [ecx]
            mov dword ptr [ebp + 0x40], edx
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [ebp + 0x44], eax
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [ebp + 0x48], ecx
            jmp L00404e74
    L00404e07:
            mov ecx, dword ptr [esp + 0x7d4]
            mov byte ptr [ebp + 0x2a], 1
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gFloat_00589358]
            fnstsw ax
            test ah, 0x40
            fstp st(0)
            je L00404e5a
            mov dword ptr [ebp + 0x40], edi
            mov dword ptr [ebp + 0x44], edi
            mov dword ptr [ebp + 0x48], 0x3f800000
            jmp L00404e6b
    L00404e5a:
            mov edx, dword ptr [ecx]
            mov dword ptr [ebp + 0x40], edx
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [ebp + 0x44], eax
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [ebp + 0x48], ecx
    L00404e6b:
            mov dword ptr [ebp + 0x34], edi
            mov dword ptr [ebp + 0x38], edi
            mov dword ptr [ebp + 0x3c], edi
    L00404e74:
            mov edx, dword ptr [esp + 0x7d8]
            mov ecx, dword ptr [esp + 0x34]
            mov dword ptr [ebp + 0x30], edx
            call PFfclose
            mov edi, dword ptr [esp + 0x84]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, ebp
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, offset gPed_moves
            and ecx, 3
            rep movsb
            xor ecx, ecx
    L00404eb2:
            cmp dword ptr [eax], 0
            je L00404ede
            add eax, 4
            inc ecx
            cmp eax, offset gPedestrian_character_cloned_materials
            jl L00404eb2
            push 0
            push 0x8d
            call FatalError
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x7bc
            ret 0xc
    L00404ede:
            pop edi
            mov dword ptr [ecx*4 + gPed_moves], ebp
            mov eax, ebp
            pop esi
            pop ebp
            pop ebx
            add esp, 0x7bc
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
            nop
            nop
            nop
            sub esp, 0x10
            test edx, edx
            je L00404f56
            mov eax, ecx
            push edi
            push esi
            push ebx
            mov esi, dword ptr [eax]
            mov edi, 3
            mov dword ptr [esp + 0x10], esi
            mov esi, dword ptr [eax + 4]
            mov dword ptr [esp + 0x14], esi
            mov esi, ecx
            mov eax, dword ptr [eax + 8]
            lea ecx, [edx + 0x28]
            mov dword ptr [esp + 0x18], eax
    L00404f2a:
            mov eax, dword ptr [ecx]
            mov ebx, 3
            cdq
            idiv ebx
            fld dword ptr [esp + edx*4 + 0x10]
            fst dword ptr [esp + 0xc]
            _emit 0xd9
        _emit 0x1e
            cmp dword ptr [ecx], ebx
            jl L00404f4a
            fld dword ptr [esp + 0xc]
            fchs
            _emit 0xd9
        _emit 0x1e
    L00404f4a:
            add ecx, 4
            add esi, 4
            dec edi
            jne L00404f2a
            pop ebx
            pop esi
            pop edi
    L00404f56:
            add esp, 0x10
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
