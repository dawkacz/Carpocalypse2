/* Original assembly of GetObjectNetworkStuff. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049c0d0
int C2_NAKED C2_HOOK_FASTCALL GetObjectNetworkStuff(tPhysics_object* pObject, tU8* pBuffer, int pSize) {
    __asm {
            sub esp, 0x10
            push ebx
            mov ebx, ecx
            push ebp
            push esi
            mov eax, dword ptr [ebx + 0x188]
            push edi
            test eax, eax
            mov esi, edx
            je L0049c419
            mov ecx, dword ptr [eax]
            cmp ecx, 4
            ja L0049c40a
            jmp dword ptr [ecx*4 + 0x49c5c4]
            cmp dword ptr [esp + 0x24], 0xc
            jae L0049c10f
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 4
    L0049c10f:
            mov al, byte ptr [eax]
            mov byte ptr [esi], al
            mov cl, byte ptr [ebx + 0x190]
            mov byte ptr [esi + 1], cl
            mov eax, dword ptr [ebx + 0x188]
            fld dword ptr [ebx + 0x74]
            fld dword ptr [eax + 0x38]
            fld dword ptr [ebx + 0x78]
            fld dword ptr [eax + 0x3c]
            fld dword ptr [ebx + 0x7c]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x40]
            faddp st(1), st(0)
            fcom dword ptr [gFLOAT_0058a414]
            fnstsw ax
            test ah, 0x41
            jne L0049c153
            fstp st(0)
            fld dword ptr [gFLOAT_0058a414]
    L0049c153:
            fcom dword ptr [gMatchFloat_0058a418]
            fnstsw ax
            test ah, 1
            je L0049c168
            fstp st(0)
            fld dword ptr [gMatchFloat_0058a418]
    L0049c168:
            fsub dword ptr [gMatchFloat_0058a418]
            fmul dword ptr [gMatchFloat_0058a41c]
            fmul dword ptr [gFLOAT_0058a404]
            fsub dword ptr [gFLOAT_0058a408]
            call _ftol
            add ebx, 0x8c
            lea edx, [esp + 0x10]
            push ebx
            push edx
            lea edi, [esi + 4]
            mov word ptr [esi + 2], ax
            call BrMatrix34ToQuat
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFLOAT_0058a3f8]
            fld dword ptr [esp + 0x18]
            add esp, 8
            fnstsw ax
            test ah, 0x41
            jne L0049c1bd
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3f8]
    L0049c1bd:
            fcom dword ptr [gFLOAT_0058a3fc]
            fnstsw ax
            test ah, 1
            je L0049c1d2
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3fc]
    L0049c1d2:
            fsub dword ptr [gFLOAT_0058a3fc]
            fmul dword ptr [gFLOAT_0058a400]
            fmul dword ptr [gFLOAT_0058a404]
            fsub dword ptr [gFLOAT_0058a408]
            call _ftol
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFLOAT_0058a3f8]
            fld dword ptr [esp + 0x14]
            mov word ptr [edi], ax
            fnstsw ax
            test ah, 0x41
            jne L0049c20f
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3f8]
    L0049c20f:
            fcom dword ptr [gFLOAT_0058a3fc]
            fnstsw ax
            test ah, 1
            je L0049c224
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3fc]
    L0049c224:
            fsub dword ptr [gFLOAT_0058a3fc]
            fmul dword ptr [gFLOAT_0058a400]
            fmul dword ptr [gFLOAT_0058a404]
            fsub dword ptr [gFLOAT_0058a408]
            call _ftol
            mov word ptr [edi + 2], ax
            mov eax, dword ptr [esp + 0x18]
            push 0x3f800000
            push 0xbf800000
            push eax
            call QuantizeFloatToInt
            mov word ptr [edi + 4], ax
            mov ecx, dword ptr [esp + 0x1c]
            push 0x3f800000
            push 0xbf800000
            push ecx
            call QuantizeFloatToInt
            mov word ptr [edi + 6], ax
            mov eax, 0xc
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 4
            cmp dword ptr [esp + 0x24], 0x10
            jae L0049c298
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 4
    L0049c298:
            mov dl, byte ptr [eax]
            lea edi, [esi + 2]
            mov byte ptr [esi], dl
            mov al, byte ptr [ebx + 0x190]
            mov byte ptr [esi + 1], al
            lea ebp, [ebx + 0x74]
            mov dword ptr [esp + 0x24], 3
    L0049c2b3:
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fcom dword ptr [gFLOAT_0058a414]
            fnstsw ax
            test ah, 0x41
            jne L0049c2cb
            fstp st(0)
            fld dword ptr [gFLOAT_0058a414]
    L0049c2cb:
            fcom dword ptr [gMatchFloat_0058a418]
            fnstsw ax
            test ah, 1
            je L0049c2e0
            fstp st(0)
            fld dword ptr [gMatchFloat_0058a418]
    L0049c2e0:
            fsub dword ptr [gMatchFloat_0058a418]
            fmul dword ptr [gMatchFloat_0058a41c]
            fmul dword ptr [gFLOAT_0058a404]
            fsub dword ptr [gFLOAT_0058a408]
            call _ftol
            mov word ptr [edi], ax
            mov eax, dword ptr [esp + 0x24]
            add ebp, 4
            add edi, 2
            dec eax
            mov dword ptr [esp + 0x24], eax
            jne L0049c2b3
            add ebx, 0x8c
            lea ecx, [esp + 0x10]
            push ebx
            push ecx
            call BrMatrix34ToQuat
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFLOAT_0058a3f8]
            add esp, 8
            fnstsw ax
            test ah, 0x41
            jne L0049c342
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3f8]
    L0049c342:
            fcom dword ptr [gFLOAT_0058a3fc]
            fnstsw ax
            test ah, 1
            je L0049c357
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3fc]
    L0049c357:
            fsub dword ptr [gFLOAT_0058a3fc]
            fmul dword ptr [gFLOAT_0058a400]
            fmul dword ptr [gFLOAT_0058a404]
            fsub dword ptr [gFLOAT_0058a408]
            call _ftol
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFLOAT_0058a3f8]
            fld dword ptr [esp + 0x14]
            mov word ptr [esi + 8], ax
            fnstsw ax
            test ah, 0x41
            jne L0049c395
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3f8]
    L0049c395:
            fcom dword ptr [gFLOAT_0058a3fc]
            fnstsw ax
            test ah, 1
            je L0049c3aa
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3fc]
    L0049c3aa:
            fsub dword ptr [gFLOAT_0058a3fc]
            fmul dword ptr [gFLOAT_0058a400]
            fmul dword ptr [gFLOAT_0058a404]
            fsub dword ptr [gFLOAT_0058a408]
            call _ftol
            mov edx, dword ptr [esp + 0x18]
            push 0x3f800000
            push 0xbf800000
            push edx
            mov word ptr [esi + 0xa], ax
            call QuantizeFloatToInt
            mov word ptr [esi + 0xc], ax
            mov eax, dword ptr [esp + 0x1c]
            push 0x3f800000
            push 0xbf800000
            push eax
            call QuantizeFloatToInt
            mov word ptr [esi + 0xe], ax
            mov eax, 0x10
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 4
    L0049c40a:
            mov edx, 0x659d18
            mov ecx, 9
            call PhysicsError
    L0049c419:
            cmp dword ptr [esp + 0x24], 0x28
            jae L0049c42d
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 4
    L0049c42d:
            mov byte ptr [esi], 0
            mov cl, byte ptr [ebx + 0x190]
            mov byte ptr [esi + 1], cl
            lea edi, [esi + 2]
            lea ebp, [ebx + 0x74]
            mov dword ptr [esp + 0x24], 3
    L0049c447:
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fcom dword ptr [gFLOAT_0058a414]
            fnstsw ax
            test ah, 0x41
            jne L0049c45f
            fstp st(0)
            fld dword ptr [gFLOAT_0058a414]
    L0049c45f:
            fcom dword ptr [gMatchFloat_0058a418]
            fnstsw ax
            test ah, 1
            je L0049c474
            fstp st(0)
            fld dword ptr [gMatchFloat_0058a418]
    L0049c474:
            fsub dword ptr [gMatchFloat_0058a418]
            fmul dword ptr [gMatchFloat_0058a41c]
            fmul dword ptr [gFLOAT_0058a404]
            fsub dword ptr [gFLOAT_0058a408]
            call _ftol
            mov word ptr [edi], ax
            mov eax, dword ptr [esp + 0x24]
            add ebp, 4
            add edi, 2
            dec eax
            mov dword ptr [esp + 0x24], eax
            jne L0049c447
            mov edx, dword ptr [ebx + 0x68]
            add ebx, 0x8c
            mov dword ptr [esi + 8], edx
            mov eax, dword ptr [ebx - 0x20]
            mov dword ptr [esi + 0xc], eax
            mov ecx, dword ptr [ebx - 0x1c]
            mov dword ptr [esi + 0x10], ecx
            mov edx, dword ptr [ebx + 0x24]
            mov dword ptr [esi + 0x1c], edx
            mov eax, dword ptr [ebx + 0x28]
            mov dword ptr [esi + 0x20], eax
            mov ecx, dword ptr [ebx + 0x2c]
            lea edx, [esp + 0x10]
            push ebx
            push edx
            mov dword ptr [esi + 0x24], ecx
            call BrMatrix34ToQuat
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFLOAT_0058a3f8]
            add esp, 8
            fnstsw ax
            test ah, 0x41
            jne L0049c4fa
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3f8]
    L0049c4fa:
            fcom dword ptr [gFLOAT_0058a3fc]
            fnstsw ax
            test ah, 1
            je L0049c50f
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3fc]
    L0049c50f:
            fsub dword ptr [gFLOAT_0058a3fc]
            fmul dword ptr [gFLOAT_0058a400]
            fmul dword ptr [gFLOAT_0058a404]
            fsub dword ptr [gFLOAT_0058a408]
            call _ftol
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFLOAT_0058a3f8]
            fld dword ptr [esp + 0x14]
            mov word ptr [esi + 0x14], ax
            fnstsw ax
            test ah, 0x41
            jne L0049c54d
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3f8]
    L0049c54d:
            fcom dword ptr [gFLOAT_0058a3fc]
            fnstsw ax
            test ah, 1
            je L0049c562
            fstp st(0)
            fld dword ptr [gFLOAT_0058a3fc]
    L0049c562:
            fsub dword ptr [gFLOAT_0058a3fc]
            fmul dword ptr [gFLOAT_0058a400]
            fmul dword ptr [gFLOAT_0058a404]
            fsub dword ptr [gFLOAT_0058a408]
            call _ftol
            mov word ptr [esi + 0x16], ax
            mov eax, dword ptr [esp + 0x18]
            push 0x3f800000
            push 0xbf800000
            push eax
            call QuantizeFloatToInt
            mov word ptr [esi + 0x18], ax
            mov ecx, dword ptr [esp + 0x1c]
            push 0x3f800000
            push 0xbf800000
            push ecx
            call QuantizeFloatToInt
            mov word ptr [esi + 0x1a], ax
            mov eax, 0x28
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 4
            mov edi, edi
            _emit 0x19
            _emit 0xc4
            _emit 0x49
            _emit 0x00
            _emit 0xfb
            _emit 0xc0
            _emit 0x49
            _emit 0x00
            _emit 0x84
            _emit 0xc2
            _emit 0x49
            _emit 0x00
            _emit 0x84
            _emit 0xc2
            _emit 0x49
            _emit 0x00
            _emit 0xfb
            _emit 0xc0
            _emit 0x49
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
