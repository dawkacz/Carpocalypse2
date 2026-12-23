/* Original assembly of FindNearestGeneralSection. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a82d0
tS16 C2_NAKED C2_HOOK_FASTCALL FindNearestGeneralSection(tCar_spec* pCar, const br_vector3* pActor_coords, br_vector3* pPath_direction, br_vector3* pIntersect, br_scalar* pDistance) {
    __asm {
            sub esp, 0x44
            fld dword ptr [gMatchData_0058a490]
            push ebx
            push ebp
            or ebx, 0xffffffff
            or ebp, 0xffffffff
            push esi
            push edi
            test ecx, ecx
            mov dword ptr [esp + 0x2c], edx
            mov dword ptr [esp + 0x14], ebx
            mov dword ptr [esp + 0x18], 0x7f7fffff
            je L004a8302
            xor eax, eax
            mov al, byte ptr [ecx + 0x1538]
            dec eax
            jmp L004a8307
    L004a8302:
            mov eax, dword ptr [gProgram_state+0x1c2c]
    L004a8307:
            mov edx, dword ptr [gProgram_state+0x5ec0]
            xor edi, edi
            test eax, eax
            mov dword ptr [esp + 0x24], eax
            jle L004a8556
            mov ebx, dword ptr [gProgram_state+0x5ec4]
            lea esi, [ecx + 0x1404]
            mov dword ptr [esp + 0x20], esi
    L004a832b:
            test ecx, ecx
            je L004a8334
            lea eax, [esi - 0xc]
            jmp L004a8345
    L004a8334:
            movsx eax, word ptr [ebx]
            movsx esi, word ptr [ebx + 2]
            shl eax, 5
            shl esi, 5
            add eax, edx
            add esi, edx
    L004a8345:
            mov edx, dword ptr [esp + 0x2c]
            fld dword ptr [esi + 4]
            fld dword ptr [edx + 4]
            fsub dword ptr [eax + 4]
            fxch st(1)
            fsub dword ptr [eax + 4]
            _emit 0xd9
        _emit 0x06
            _emit 0xd9
        _emit 0x02
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            _emit 0xd8
        _emit 0x20
            fld dword ptr [edx + 8]
            fxch st(4)
            fadd st(0), st(0)
            fld dword ptr [esi + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fxch st(4)
            fsub dword ptr [eax + 8]
            fxch st(3)
            fadd st(0), st(0)
            fxch st(1)
            fsub dword ptr [eax + 8]
            fxch st(2)
            fst dword ptr [esp + 0x3c]
            fxch st(4)
            fst dword ptr [esp + 0x40]
            fxch st(4)
            fsub dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fxch st(3)
            fsub dword ptr [esp + 0x34]
            fxch st(2)
            fst dword ptr [esp + 0x44]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fsub dword ptr [esp + 0x38]
            fxch st(2)
            fst dword ptr [esp + 0x48]
            fxch st(1)
            fst dword ptr [esp + 0x4c]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x10]
            fstp st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L004a83f2
            fstp st(0)
            fld dword ptr [esp + 0x10]
            test ecx, ecx
            mov ebp, edi
            jne L004a83ee
            movsx ebp, word ptr [ebx + 2]
    L004a83ee:
            mov dword ptr [esp + 0x28], edi
    L004a83f2:
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fmul dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x10]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L004a8437
            fstp st(0)
            fld dword ptr [esp + 0x10]
            test ecx, ecx
            lea ebp, [edi + 1]
            jne L004a8433
            movsx ebp, word ptr [ebx]
    L004a8433:
            mov dword ptr [esp + 0x28], edi
    L004a8437:
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fld st(0)
            fcomp dword ptr [gMatchFloat_0058a498]
            fnstsw ax
            test ah, 1
            jne L004a852f
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fdiv st(0), st(1)
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gOppo_render_zero]
            fnstsw ax
            test ah, 1
            jne L004a8531
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gOppo_pursuit_one]
            fnstsw ax
            test ah, 0x41
            je L004a8531
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fsubr dword ptr [esp + 0x3c]
            fxch st(2)
            fsubr dword ptr [esp + 0x40]
            fxch st(1)
            fsubr dword ptr [esp + 0x44]
            fxch st(2)
            fst dword ptr [esp + 0x48]
            fxch st(1)
            fst dword ptr [esp + 0x4c]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp st(1)
            fcom dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 1
            je L004a852f
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x14], edi
            fstp dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x1c], eax
            jmp L004a8531
    L004a852f:
            fstp st(0)
    L004a8531:
            mov esi, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x24]
            mov edx, dword ptr [gProgram_state+0x5ec0]
            inc edi
            add esi, 0xc
            add ebx, 0x14
            cmp edi, eax
            mov dword ptr [esp + 0x20], esi
            jl L004a832b
            mov ebx, dword ptr [esp + 0x14]
    L004a8556:
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 1
            je L004a856d
            mov eax, dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x14], eax
            mov ebx, eax
            jmp L004a8570
    L004a856d:
            or ebp, 0xffffffff
    L004a8570:
            test ecx, ecx
            je L004a85af
            lea eax, [ebx + 0x1ab]
            lea esi, [eax + eax*2]
            lea eax, [ebx + 0x1aa]
            fld dword ptr [ecx + esi*4]
            lea eax, [eax + eax*2]
            fsub dword ptr [ecx + eax*4]
            lea eax, [ebx + ebx*2]
            fld dword ptr [ecx + eax*4 + 0x1408]
            fsub dword ptr [ecx + eax*4 + 0x13fc]
            fld dword ptr [ecx + eax*4 + 0x140c]
            lea eax, [ecx + eax*4]
            fsub dword ptr [eax + 0x1400]
            jmp L004a85de
    L004a85af:
            mov esi, dword ptr [gProgram_state+0x5ec4]
            lea eax, [ebx + ebx*4]
            lea esi, [esi + eax*4]
            movsx eax, word ptr [esi + 2]
            movsx esi, word ptr [esi]
            shl eax, 5
            add eax, edx
            shl esi, 5
            _emit 0xd9
        _emit 0x00
            fsub dword ptr [esi + edx]
            fld dword ptr [eax + 4]
            fsub dword ptr [esi + edx + 4]
            add esi, edx
            fld dword ptr [eax + 8]
            fsub dword ptr [esi + 8]
    L004a85de:
            test ebp, ebp
            jl L004a865c
            test ecx, ecx
            je L004a85f4
            lea eax, [ebp + 0x1aa]
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*4]
            jmp L004a85fb
    L004a85f4:
            mov eax, ebp
            shl eax, 5
            add eax, edx
    L004a85fb:
            mov edx, dword ptr [eax]
            mov eax, dword ptr [esp + 0x5c]
            test ecx, ecx
            mov dword ptr [eax], edx
            je L004a8615
            lea esi, [ebp + 0x1aa]
            lea edx, [esi + esi*2]
            lea esi, [ecx + edx*4]
            jmp L004a8622
    L004a8615:
            mov edx, dword ptr [gProgram_state+0x5ec0]
            mov esi, ebp
            shl esi, 5
            add esi, edx
    L004a8622:
            mov edx, dword ptr [esi + 4]
            test ecx, ecx
            mov dword ptr [eax + 4], edx
            je L004a8644
            lea esi, [ebp + 0x1aa]
            lea edx, [esi + esi*2]
            lea esi, [ecx + edx*4]
            mov edx, dword ptr [ecx + edx*4 + 8]
            mov dword ptr [eax + 8], edx
            jmp L004a86f0
    L004a8644:
            mov edx, dword ptr [gProgram_state+0x5ec0]
            shl ebp, 5
            add ebp, edx
            mov esi, ebp
            mov edx, dword ptr [esi + 8]
            mov dword ptr [eax + 8], edx
            jmp L004a86f0
    L004a865c:
            fld st(2)
            fld st(2)
            fld st(2)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x5c]
            lea esi, [ebx + ebx*4]
            fld st(1)
            fxch st(3)
            fst dword ptr [esp + 0x5c]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fxch st(3)
            _emit 0xd9
        _emit 0x18
            shl esi, 2
            fstp dword ptr [eax + 4]
            fxch st(1)
            fstp dword ptr [eax + 8]
            mov edx, dword ptr [gProgram_state+0x5ec4]
            mov edi, dword ptr [gProgram_state+0x5ec0]
            movsx edx, word ptr [edx + esi]
            shl edx, 5
            fld dword ptr [edx + edi]
            fadd st(0), st(1)
            _emit 0xd9
        _emit 0x18
            mov edx, dword ptr [gProgram_state+0x5ec4]
            mov edi, dword ptr [gProgram_state+0x5ec0]
            fstp st(0)
            movsx edx, word ptr [edx + esi]
            shl edx, 5
            fld dword ptr [edx + edi + 4]
            fadd dword ptr [esp + 0x5c]
            fstp dword ptr [eax + 4]
            mov edx, dword ptr [gProgram_state+0x5ec4]
            movsx edx, word ptr [edx + esi]
            mov esi, dword ptr [gProgram_state+0x5ec0]
            shl edx, 5
            fld dword ptr [edx + esi + 8]
            fadd dword ptr [esp + 0x28]
            fstp dword ptr [eax + 8]
    L004a86f0:
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fld st(2)
            fxch st(2)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            test ecx, ecx
            mov ecx, dword ptr [esp + 0x58]
            faddp st(1), st(0)
            fsqrt
            fdivr qword ptr [DAT_0058a4a0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fxch st(1)
            fstp dword ptr [ecx + 4]
            fstp dword ptr [ecx + 8]
            mov ecx, dword ptr [esp + 0x2c]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [ecx + 4]
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 4]
            fld dword ptr [ecx + 8]
            fsub dword ptr [eax + 8]
            fxch st(2)
            fst dword ptr [esp + 0x48]
            fxch st(1)
            fst dword ptr [esp + 0x4c]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            mov eax, dword ptr [esp + 0x60]
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            _emit 0xd9
        _emit 0x18
            je L004a8784
            add ebx, 0x3a98
    L004a8784:
            pop edi
            pop esi
            mov ax, bx
            pop ebp
            pop ebx
            add esp, 0x44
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
            nop
            nop
            nop
    }
}
