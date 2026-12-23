/* Original assembly of FindSpecialVolume. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ff120
C2_NAKED tSpecial_volume* C2_HOOK_FASTCALL FindSpecialVolume(br_vector3* pP, tSpecial_volume* pLast_vol, int pArg3) {
    __asm {
            sub esp, 0x38
            mov edx, dword ptr [gProgram_state+0x1bfc]
            push ebx
            xor eax, eax
            push ebp
            push esi
            mov esi, dword ptr [gProgram_state+0x1c00]
            cmp edx, eax
            push edi
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [esp + 0x2c], eax
            jle L004ff3e1
            lea edi, [esi + 4]
    L004ff14c:
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            je L004ff160
            mov eax, dword ptr [esp + 0x4c]
            test eax, eax
            je L004ff3e1
    L004ff160:
            mov eax, dword ptr [esi]
            xor ebx, ebx
            xor ebp, ebp
            sub eax, ebx
            mov dword ptr [esp + 0x18], 0x4b189680
            je L004ff1e1
            dec eax
            jne L004ff362
            mov eax, dword ptr [edi + 0xc]
            mov edx, edi
            push eax
            call DistanceFromFaceND
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [gFLOAT_0058b130+0x14]
            fnstsw ax
            test ah, 1
            je L004ff19c
            mov ebp, esi
            jmp L004ff35e
    L004ff19c:
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gFLOAT_0058b130+0x10]
            fnstsw ax
            test ah, 1
            je L004ff35e
            cmp dword ptr [edi + 0xb0], -1
            je L004ff35e
            mov edx, dword ptr [edi]
            mov ecx, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x30], edx
            mov eax, dword ptr [edi + 4]
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x34], eax
            mov ecx, dword ptr [edi + 8]
            mov ebx, esi
            mov dword ptr [esp + 0x38], ecx
            jmp L004ff35e
    L004ff1e1:
            _emit 0xd9
        _emit 0x01
            fcomp dword ptr [edi + 0x6c]
            fnstsw ax
            test ah, 0x41
            jne L004ff362
            _emit 0xd9
        _emit 0x01
            fcomp dword ptr [edi + 0x78]
            fnstsw ax
            test ah, 1
            je L004ff362
            fld dword ptr [ecx + 8]
            fcomp dword ptr [edi + 0x74]
            fnstsw ax
            test ah, 0x41
            jne L004ff362
            fld dword ptr [ecx + 8]
            fcomp dword ptr [edi + 0x80]
            fnstsw ax
            test ah, 1
            je L004ff362
            fld dword ptr [ecx + 4]
            fcomp dword ptr [edi + 0x70]
            fnstsw ax
            test ah, 0x41
            jne L004ff362
            fld dword ptr [ecx + 4]
            fcomp dword ptr [edi + 0x7c]
            fnstsw ax
            test ah, 1
            je L004ff362
            lea edx, [edi + 0x30]
            lea eax, [esp + 0x3c]
            push edx
            push ecx
            push eax
            call BrMatrix34ApplyP
            add esp, 0xc
            mov dword ptr [esp + 0x14], 0
            xor ecx, ecx
            lea edx, [esp + 0x3c]
    L004ff268:
            _emit 0xd9
        _emit 0x02
            fcomp dword ptr [gFLOAT_0058b130+0x18]
            fnstsw ax
            test ah, 1
            je L004ff288
            fld dword ptr [gFLOAT_0058b130+0x18]
            _emit 0xd8
        _emit 0x22
            lea eax, [ecx + 3]
            mov dword ptr [esp + 0x24], eax
            jmp L004ff2ab
    L004ff288:
            _emit 0xd9
        _emit 0x02
            fcomp dword ptr [gFLOAT_0058b130+0x1c]
            fnstsw ax
            test ah, 0x41
            jne L004ff2a5
            _emit 0xd9
        _emit 0x02
            fsub dword ptr [gFLOAT_0058b130+0x1c]
            mov dword ptr [esp + 0x24], ecx
            jmp L004ff2ab
    L004ff2a5:
            fld dword ptr [gFLOAT_0058b130+0x14]
    L004ff2ab:
            fcom dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 0x41
            jne L004ff2c4
            mov eax, dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x28], eax
            jmp L004ff2c6
    L004ff2c4:
            fstp st(0)
    L004ff2c6:
            inc ecx
            add edx, 4
            cmp ecx, 3
            jl L004ff268
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFLOAT_0058b130+0x14]
            fnstsw ax
            test ah, 0x40
            jne L004ff3ef
            cmp dword ptr [edi + 0xb0], -1
            je L004ff3ef
            mov eax, dword ptr [esp + 0x28]
            mov ecx, 3
            cdq
            fld dword ptr [esp + 0x14]
            idiv ecx
            fdiv dword ptr [esi + edx*4 + 0x64]
            fcom dword ptr [gFLOAT_0058b130+0x10]
            fnstsw ax
            test ah, 1
            je L004ff35c
            mov ecx, dword ptr [esp + 0x28]
            xor ebx, ebx
            cmp ecx, 3
            lea eax, [edx + edx*2]
            setl bl
            dec ebx
            lea eax, [esi + eax*4]
            and ebx, 0xfffffffe
            lea ecx, [edx + 1]
            inc ebx
            mov dword ptr [esp + 0x20], ebx
            lea ecx, [ecx + ecx*2]
            fild dword ptr [esp + 0x20]
            fld dword ptr [eax + 4]
            fmul st(0), st(1)
            mov ebx, esi
            fstp dword ptr [esp + 0x30]
            fld dword ptr [eax + 8]
            fmul st(0), st(1)
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esi + ecx*4]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x38]
    L004ff35c:
            fstp st(0)
    L004ff35e:
            mov ecx, dword ptr [esp + 0x10]
    L004ff362:
            test ebp, ebp
            je L004ff37c
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x18], 0
            test eax, eax
            mov ebx, ebp
            jne L004ff37c
            mov dword ptr [esp + 0x1c], ebp
    L004ff37c:
            mov eax, dword ptr [esp + 0x4c]
            test eax, eax
            je L004ff3be
            test ebx, ebx
            je L004ff3be
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFLOAT_0058b130+0x20]
            fnstsw ax
            test ah, 1
            je L004ff3be
            mov eax, dword ptr [esp + 0x18]
            lea edx, [esp + 0x30]
            push edx
            lea edx, [ebx + 0xb8]
            push eax
            mov eax, dword ptr [ebx + 0xb4]
            push edx
            mov edx, ecx
            push eax
            mov ecx, ebx
            call DoEnvSound
            mov ecx, dword ptr [esp + 0x10]
    L004ff3be:
            mov eax, dword ptr [esp + 0x2c]
            mov edx, dword ptr [gProgram_state+0x1bfc]
            inc eax
            add esi, 0xdc
            add edi, 0xdc
            cmp eax, edx
            mov dword ptr [esp + 0x2c], eax
            jl L004ff14c
    L004ff3e1:
            mov eax, dword ptr [esp + 0x1c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x38
            ret 4
    L004ff3ef:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFLOAT_0058b130+0x14]
            fnstsw ax
            test ah, 0x40
            je L004ff35e
            mov ebp, esi
            jmp L004ff35e
    }
}
