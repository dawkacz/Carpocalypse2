/* Original assembly of FUN_004bc190. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004bc190
void C2_NAKED C2_HOOK_FASTCALL FUN_004bc190(tCollision_contact** pObject_list, float* pVectors, int pCount, tWorld_callbacks* pUnused) {
    __asm {
            sub esp, 0xa0
            push ebx
            push esi
            mov esi, dword ptr [esp + 0xac]
            push edi
            mov edi, ecx
            mov ebx, edx
            xor ecx, ecx
            mov dword ptr [esp + 0x68], ebx
            test esi, esi
            mov dword ptr [esp + 0x58], edi
            mov dword ptr [esp + 0x1c], ecx
            jle L004bc879
            push ebp
            jmp L004bc1c5
    L004bc1bd:
            mov ebx, dword ptr [esp + 0x6c]
            mov edi, dword ptr [esp + 0x5c]
    L004bc1c5:
            mov edx, dword ptr [edi + ecx*4]
            lea eax, [edi + ecx*4]
            mov dword ptr [esp + 0x70], eax
            mov edx, dword ptr [edx + 4]
            mov dword ptr [esp + 0x30], edx
            mov ebp, dword ptr [edx + 0x224]
            test ebp, ebp
            je L004bc7c1
            cmp ecx, esi
            mov dword ptr [esp + 0x18], ecx
            jge L004bc7c1
            mov dword ptr [esp + 0x10], eax
            lea esi, [ebx + ecx*4]
            lea eax, [ebx + ecx*4 + 8]
            lea ebp, [edi + ecx*4 + 8]
            lea ecx, [ecx*4 + 4]
            mov dword ptr [esp + 0x38], esi
            add ebx, ecx
            mov dword ptr [esp + 0x40], eax
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x3c], ebx
            add edi, ecx
    L004bc21a:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [eax]
            cmp dword ptr [ecx + 8], edx
            jne L004bc60b
            fld dword ptr [edx + 0x1c0]
            fld dword ptr [edx + 0x1c4]
            fld dword ptr [edx + 0x74]
            fld dword ptr [edx + 0x78]
            fld dword ptr [edx + 0x1c8]
            fxch st(4)
            fst dword ptr [esp + 0x48]
            fxch st(3)
            fst dword ptr [esp + 0x44]
            fxch st(4)
            fst dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fst dword ptr [esp + 0x4c]
            fld dword ptr [edx + 0x7c]
            fxch st(4)
            fmul dword ptr [esp + 0x48]
            fld st(4)
            fxch st(6)
            fmul dword ptr [esp + 0x44]
            faddp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            faddp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(4)
            fmul st(0), st(3)
            fxch st(4)
            faddp st(1), st(0)
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fcompp
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004bc60b
            mov eax, dword ptr [ecx + 4]
            mov edx, dword ptr [edx + 0x188]
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [eax + 0x188]
            fld dword ptr [edx + 8]
            mov edx, dword ptr [esp + 0x3c]
            fsub dword ptr [eax + 0x14]
            mov eax, dword ptr [esp + 0x38]
            _emit 0xd9
        _emit 0x02
            mov edx, dword ptr [esp + 0x40]
            _emit 0xd9
        _emit 0x00
            _emit 0xd9
        _emit 0x02
            fxch st(3)
            fstp dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x24]
            mov edx, dword ptr [eax + 0x188]
            mov eax, dword ptr [esp + 0x1c]
            mov eax, dword ptr [eax + 0x188]
            fld dword ptr [edx + 0xc]
            fsub dword ptr [eax + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            mov edx, dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x28]
            mov eax, dword ptr [edx + 0x188]
            mov edx, dword ptr [esp + 0x1c]
            mov edx, dword ptr [edx + 0x188]
            fld dword ptr [eax + 0x10]
            fsub dword ptr [edx + 0x1c]
            mov edx, dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x28]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x28]
            fxch st(1)
            fsqrt
            fld st(0)
            fstp dword ptr [esp + 0x34]
            fxch st(2)
            fdiv dword ptr [esp + 0x34]
            fxch st(1)
            fdiv dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fdiv dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [edx + 4]
            fxch st(4)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(3)
            fmul qword ptr [gDOUBLE_0058a7f0]
            fxch st(1)
            faddp st(3), st(0)
            fstp st(1)
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            jne L004bc885
            fld dword ptr [ecx + 0x40]
            mov eax, dword ptr [edi]
            mov edx, dword ptr [ebp]
            fld dword ptr [ecx + 0x38]
            fld dword ptr [eax + 0x3c]
            fld dword ptr [eax + 0x38]
            fld dword ptr [ecx + 0x3c]
            fxch st(4)
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x40]
            fxch st(4)
            fmul dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x14]
            faddp st(1), st(0)
            fld dword ptr [edx + 0x3c]
            fxch st(5)
            fmul dword ptr [esp + 0x28]
            faddp st(1), st(0)
            fld dword ptr [edx + 0x38]
            _emit 0xd9
        _emit 0x06
            fmulp st(2), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            faddp st(2), st(0)
            fld dword ptr [edx + 0x40]
            fxch st(4)
            fmul dword ptr [esp + 0x2c]
            faddp st(2), st(0)
            _emit 0xd9
        _emit 0x03
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            _emit 0xd8
        _emit 0x08
            faddp st(1), st(0)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L004bc607
            mov eax, dword ptr [esp + 0x30]
            lea ecx, [esp + 0x74]
            push ecx
            fld dword ptr [eax + 0x74]
            fld dword ptr [eax + 0x78]
            fld dword ptr [eax + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 0x38]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [eax + 0x74]
            fxch st(3)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x20]
            fstp st(1)
            fxch st(1)
            fdiv st(0), st(1)
            fstp dword ptr [esp + 0x78]
            fld dword ptr [eax + 0x78]
            fdiv st(0), st(1)
            fstp dword ptr [esp + 0x7c]
            fld dword ptr [eax + 0x7c]
            fdiv st(0), st(1)
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a7f8]
            fxch st(1)
            fstp dword ptr [esp + 0x80]
            fmul qword ptr [gDOUBLE_0058a770]
            call _ftol
            lea edx, [esp + 0x84]
            push eax
            push edx
            call BrMatrix34Rotate
            add esp, 0xc
            lea eax, [esp + 0x80]
            lea ecx, [esp + 0x24]
            lea edx, [esp + 0x50]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esp + 0x44]
            mov ecx, dword ptr [esp + 0x48]
            mov edx, dword ptr [esp + 0x4c]
            add esp, 0xc
            _emit 0xd9
        _emit 0x00
            _emit 0xd9
        _emit 0x01
            _emit 0xd9
        _emit 0x02
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_0058a7fc]
            fnstsw ax
            test ah, 0x41
            jne L004bc51c
            fdivr qword ptr [gDOUBLE_0058a780]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x68]
            fstp st(0)
            jmp L004bc538
    L004bc51c:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_0058a800]
            fld dword ptr [gFLOAT_0058a768]
            mov dword ptr [esp + 0x68], 0
    L004bc538:
            fld dword ptr [esp + 0x68]
            fld st(1)
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(3)
            fmul dword ptr [esp + 0x54]
            fld st(5)
            fxch st(3)
            fmul dword ptr [esp + 0x58]
            fsubp st(1), st(0)
            fld dword ptr [esp + 0x68]
            fxch st(2)
            fmul dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x2c]
            fxch st(5)
            fmul st(0), st(6)
            fsubp st(1), st(0)
            fmulp st(1), st(0)
            fld dword ptr [esp + 0x24]
            fxch st(3)
            fmul dword ptr [esp + 0x58]
            fxch st(2)
            fmul dword ptr [esp + 0x50]
            fsubp st(2), st(0)
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            fmul dword ptr [esp + 0x68]
            fsubp st(2), st(0)
            fld st(3)
            fxch st(2)
            fmulp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x50]
            fld st(4)
            fxch st(2)
            faddp st(3), st(0)
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(3)
            fmul dword ptr [esp + 0x54]
            fsubp st(2), st(0)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(5)
            fsubp st(2), st(0)
            fxch st(1)
            fmulp st(1), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            fstp st(0)
            test ah, 1
            fstp st(0)
            je L004bc607
            mov ecx, dword ptr [esp + 0x30]
            push 0x41c80000
            fld dword ptr [ecx + 0x74]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [ecx + 0x7c]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a804]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a804]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a804]
            fxch st(1)
            fstp dword ptr [ecx + 0x74]
            fxch st(1)
            fstp dword ptr [ecx + 0x78]
            fstp dword ptr [ecx + 0x7c]
            call FUN_004bc8e0
    L004bc607:
            mov edx, dword ptr [esp + 0x30]
    L004bc60b:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [eax]
            mov dword ptr [esp + 0x1c], ecx
            mov eax, dword ptr [ecx + 4]
            mov eax, dword ptr [eax + 0x188]
            test eax, eax
            je L004bc70f
            mov eax, dword ptr [eax]
            dec eax
            cmp eax, 3
            ja L004bc6f8
            jmp dword ptr [eax*4 + 0x4bc88c]
            mov eax, dword ptr [esp + 0x18]
            add esi, 0x14
            add eax, 5
            add edi, 0x14
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x14]
            add eax, 0x14
            add ebx, 0x14
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esp + 0x10]
            add ebp, 0x14
            add eax, 0x14
            mov dword ptr [esp + 0x10], eax
            jmp L004bc70f
            mov eax, dword ptr [esp + 0x18]
            add esi, 0x10
            add eax, 4
            add edi, 0x10
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x14]
            add eax, 0x10
            add ebx, 0x10
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esp + 0x10]
            add ebp, 0x10
            add eax, 0x10
            mov dword ptr [esp + 0x10], eax
            jmp L004bc70f
            mov eax, dword ptr [esp + 0x18]
            add esi, 0xc
            add eax, 3
            add edi, 0xc
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x14]
            add eax, 0xc
            add ebx, 0xc
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esp + 0x10]
            add ebp, 0xc
            add eax, 0xc
            mov dword ptr [esp + 0x10], eax
            jmp L004bc70f
            mov eax, dword ptr [esp + 0x18]
            add esi, 8
            add eax, 2
            add edi, 8
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x14]
            add eax, 8
            add ebx, 8
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esp + 0x10]
            add ebp, 8
            add eax, 8
            mov dword ptr [esp + 0x10], eax
            jmp L004bc70f
    L004bc6f8:
            mov edx, 0x676920
            mov ecx, 5
            call PhysicsError
            mov edx, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x1c]
    L004bc70f:
            mov ecx, dword ptr [ecx + 4]
            mov eax, dword ptr [ecx + 0x18c]
            test eax, eax
            je L004bc7a6
            mov eax, dword ptr [eax]
            dec eax
            cmp eax, 4
            ja L004bc793
            jmp dword ptr [eax*4 + 0x4bc89c]
            mov eax, dword ptr [esp + 0x18]
            add eax, 5
            mov dword ptr [esp + 0x18], eax
            mov eax, 0x14
            jmp L004bc775
            mov eax, dword ptr [esp + 0x18]
            add eax, 4
            mov dword ptr [esp + 0x18], eax
            mov eax, 0x10
            jmp L004bc775
            mov eax, dword ptr [esp + 0x18]
            add eax, 3
            mov dword ptr [esp + 0x18], eax
            mov eax, 0xc
            jmp L004bc775
            mov eax, dword ptr [esp + 0x18]
            add eax, 2
            mov dword ptr [esp + 0x18], eax
            mov eax, 8
    L004bc775:
            mov ecx, dword ptr [esp + 0x14]
            add esi, eax
            add ecx, eax
            add edi, eax
            mov dword ptr [esp + 0x14], ecx
            mov ecx, dword ptr [esp + 0x10]
            add ebx, eax
            add ebp, eax
            add ecx, eax
            mov dword ptr [esp + 0x10], ecx
            jmp L004bc7a6
    L004bc793:
            mov edx, 0x676920
            mov ecx, 5
            call PhysicsError
            mov edx, dword ptr [esp + 0x30]
    L004bc7a6:
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0xb4]
            cmp eax, ecx
            jl L004bc21a
            mov eax, dword ptr [esp + 0x70]
            mov ecx, dword ptr [esp + 0x20]
    L004bc7c1:
            mov esi, dword ptr [eax]
            mov edx, dword ptr [esi + 4]
            mov eax, dword ptr [edx + 0x188]
            test eax, eax
            je L004bc816
            mov eax, dword ptr [eax]
            dec eax
            cmp eax, 3
            ja L004bc803
            jmp dword ptr [eax*4 + 0x4bc8b0]
            add ecx, 5
            mov dword ptr [esp + 0x20], ecx
            jmp L004bc816
            add ecx, 4
            mov dword ptr [esp + 0x20], ecx
            jmp L004bc816
            add ecx, 3
            mov dword ptr [esp + 0x20], ecx
            jmp L004bc816
            add ecx, 2
            mov dword ptr [esp + 0x20], ecx
            jmp L004bc816
    L004bc803:
            mov edx, 0x676920
            mov ecx, 5
            call PhysicsError
            mov ecx, dword ptr [esp + 0x20]
    L004bc816:
            mov eax, dword ptr [esi + 4]
            mov eax, dword ptr [eax + 0x18c]
            test eax, eax
            je L004bc869
            mov eax, dword ptr [eax]
            dec eax
            cmp eax, 4
            ja L004bc856
            jmp dword ptr [eax*4 + 0x4bc8c0]
            add ecx, 5
            mov dword ptr [esp + 0x20], ecx
            jmp L004bc869
            add ecx, 4
            mov dword ptr [esp + 0x20], ecx
            jmp L004bc869
            add ecx, 3
            mov dword ptr [esp + 0x20], ecx
            jmp L004bc869
            add ecx, 2
            mov dword ptr [esp + 0x20], ecx
            jmp L004bc869
    L004bc856:
            mov edx, 0x676920
            mov ecx, 5
            call PhysicsError
            mov ecx, dword ptr [esp + 0x20]
    L004bc869:
            mov esi, dword ptr [esp + 0xb4]
            cmp ecx, esi
            jl L004bc1bd
            pop ebp
    L004bc879:
            pop edi
            pop esi
            pop ebx
            add esp, 0xa0
            ret 8
    L004bc885:
            fstp st(0)
            jmp L004bc60b
            _emit 0x39
            _emit 0xc6
            _emit 0x4b
            _emit 0x00
            _emit 0x6b
            _emit 0xc6
            _emit 0x4b
            _emit 0x00
            _emit 0x9a
            _emit 0xc6
            _emit 0x4b
            _emit 0x00
            _emit 0xc9
            _emit 0xc6
            _emit 0x4b
            _emit 0x00
            _emit 0x2f
            _emit 0xc7
            _emit 0x4b
            _emit 0x00
            _emit 0x41
            _emit 0xc7
            _emit 0x4b
            _emit 0x00
            _emit 0x53
            _emit 0xc7
            _emit 0x4b
            _emit 0x00
            _emit 0x93
            _emit 0xc7
            _emit 0x4b
            _emit 0x00
            _emit 0x65
            _emit 0xc7
            _emit 0x4b
            _emit 0x00
            _emit 0xdf
            _emit 0xc7
            _emit 0x4b
            _emit 0x00
            _emit 0xe8
            _emit 0xc7
            _emit 0x4b
            _emit 0x00
            _emit 0xf1
            _emit 0xc7
            _emit 0x4b
            _emit 0x00
            _emit 0xfa
            _emit 0xc7
            _emit 0x4b
            _emit 0x00
            _emit 0x32
            _emit 0xc8
            _emit 0x4b
            _emit 0x00
            _emit 0x3b
            _emit 0xc8
            _emit 0x4b
            _emit 0x00
            _emit 0x44
            _emit 0xc8
            _emit 0x4b
            _emit 0x00
            _emit 0x56
            _emit 0xc8
            _emit 0x4b
            _emit 0x00
            _emit 0x4d
            _emit 0xc8
            _emit 0x4b
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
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
