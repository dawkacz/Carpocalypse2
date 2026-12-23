/* Original assembly of FUN_004269c0. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004269c0
int C2_NAKED C2_HOOK_FASTCALL FUN_004269c0(tPhysics_object* pObject1, tPhysics_object* pObject2, tPhysics_shape* pShape1, tPhysics_shape* pShape2, const br_vector3* pVertices1, const br_vector3* pVertices2, int pCount1, int pCount2, void* pRecords, int pRecord_count, int pRemaining) {
    __asm {
            sub esp, 0x1c4
            mov eax, dword ptr [esp + 0x1dc]
            push ebx
            push ebp
            push esi
            push edi
            mov dword ptr [esp + 0x30], ecx
            xor edi, edi
            xor ecx, ecx
            cmp eax, edi
            mov dword ptr [esp + 0x44], edx
            mov byte ptr [esp + 0x23], 0xff
            jle L00426b63
            mov eax, dword ptr [esp + 0x1d8]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x10]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x18]
            fxch st(5)
            fsub dword ptr [gFLOAT_00589a10]
            fxch st(4)
            fsub dword ptr [gFLOAT_00589a10]
            fxch st(3)
            fsub dword ptr [gFLOAT_00589a10]
            fxch st(2)
            fsub dword ptr [gFLOAT_00589a14]
            fxch st(1)
            fsub dword ptr [gFLOAT_00589a14]
            fxch st(5)
            fsub dword ptr [gFLOAT_00589a14]
            fxch st(4)
            fxch st(5)
            fxch st(3)
            fxch st(4)
            fxch st(2)
            fxch st(3)
            fxch st(1)
            fxch st(2)
            mov eax, dword ptr [esp + 0x1e4]
            lea esi, [eax + 4]
            jmp L00426a51
    L00426a4f:
            xor edi, edi
    L00426a51:
            fld dword ptr [esi - 4]
            fcomp st(6)
            fnstsw ax
            test ah, 1
            je L00426a74
            fld dword ptr [esi + 8]
            fcomp st(6)
            fnstsw ax
            test ah, 1
            je L00426a74
            mov ebp, 1
            mov dword ptr [esp + 0x54], ebp
            jmp L00426a7d
    L00426a74:
            mov dword ptr [esp + 0x54], edi
            mov ebp, 1
    L00426a7d:
            _emit 0xd9
        _emit 0x06
            fcomp st(5)
            fnstsw ax
            test ah, 1
            je L00426a98
            fld dword ptr [esi + 0xc]
            fcomp st(5)
            mov dword ptr [esp + 0x10], ebp
            fnstsw ax
            test ah, 1
            jne L00426a9c
    L00426a98:
            mov dword ptr [esp + 0x10], edi
    L00426a9c:
            fld dword ptr [esi + 4]
            fcomp st(4)
            fnstsw ax
            test ah, 1
            je L00426ab8
            fld dword ptr [esi + 0x10]
            fcomp st(4)
            mov dword ptr [esp + 0x40], ebp
            fnstsw ax
            test ah, 1
            jne L00426abc
    L00426ab8:
            mov dword ptr [esp + 0x40], edi
    L00426abc:
            fld dword ptr [esi - 4]
            fcomp st(3)
            fnstsw ax
            test ah, 0x41
            jne L00426ad8
            fld dword ptr [esi + 8]
            fcomp st(3)
            fnstsw ax
            test ah, 0x41
            jne L00426ad8
            mov ebx, ebp
            jmp L00426ada
    L00426ad8:
            xor ebx, ebx
    L00426ada:
            _emit 0xd9
        _emit 0x06
            fcomp st(2)
            fnstsw ax
            test ah, 0x41
            jne L00426af5
            fld dword ptr [esi + 0xc]
            fcomp st(2)
            fnstsw ax
            test ah, 0x41
            jne L00426af5
            mov edx, ebp
            jmp L00426af7
    L00426af5:
            xor edx, edx
    L00426af7:
            fcom dword ptr [esi + 4]
            fnstsw ax
            test ah, 1
            je L00426b0f
            fcom dword ptr [esi + 0x10]
            fnstsw ax
            test ah, 1
            je L00426b0f
            mov eax, ebp
            jmp L00426b11
    L00426b0f:
            xor eax, eax
    L00426b11:
            shl al, 1
            add al, dl
            mov dl, byte ptr [esp + 0x40]
            shl al, 1
            add al, bl
            mov bl, byte ptr [esp + 0x10]
            shl al, 1
            add al, dl
            mov dl, byte ptr [esp + 0x54]
            shl al, 1
            add al, bl
            mov bl, byte ptr [esp + 0x23]
            shl al, 1
            add al, dl
            add esi, 0x18
            mov byte ptr [esp + ecx + 0x104], al
            and bl, al
            mov eax, dword ptr [esp + 0x1ec]
            inc ecx
            cmp ecx, eax
            mov byte ptr [esp + 0x23], bl
            jl L00426a4f
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            xor edi, edi
    L00426b63:
            mov al, byte ptr [esp + 0x23]
            test al, al
            je L00426b7f
            mov eax, dword ptr [esp + 0x1f4]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c4
            ret 0x24
    L00426b7f:
            mov edx, dword ptr [esp + 0x1dc]
            mov eax, dword ptr [edx]
            cmp eax, 3
            ja L00426bef
            jmp dword ptr [eax*4 + 0x427844]
            lea ecx, [esp + 0x174]
            xor eax, eax
            mov dword ptr [esp + 0x40], ecx
            lea ecx, [esp + 0x178]
    L00426ba8:
            test al, 2
            je L00426bb1
            fld dword ptr [edx + 4]
            jmp L00426bb4
    L00426bb1:
            fld dword ptr [edx + 0x10]
    L00426bb4:
            fstp dword ptr [ecx - 4]
            test al, 1
            je L00426bc0
            fld dword ptr [edx + 8]
            jmp L00426bc3
    L00426bc0:
            fld dword ptr [edx + 0x14]
    L00426bc3:
            _emit 0xd9
        _emit 0x19
            test al, 4
            je L00426bce
            fld dword ptr [edx + 0xc]
            jmp L00426bd1
    L00426bce:
            fld dword ptr [edx + 0x18]
    L00426bd1:
            fstp dword ptr [ecx + 4]
            inc eax
            add ecx, 0xc
            cmp eax, 8
            jl L00426ba8
            jmp L00426bef
            mov eax, dword ptr [edx + 0x40]
            mov dword ptr [esp + 0x40], eax
            jmp L00426bef
            mov ecx, dword ptr [edx + 0x44]
            mov dword ptr [esp + 0x40], ecx
    L00426bef:
            mov eax, dword ptr [esp + 0x1ec]
            xor ebx, ebx
            cmp eax, edi
            jle L00426dbb
            mov esi, dword ptr [esp + 0x40]
            mov edi, dword ptr [esp + 0x1e4]
            mov ebp, dword ptr [esp + 0x1f4]
    L00426c12:
            mov al, byte ptr [esp + ebx + 0x104]
            test al, al
            jne L00426da3
            lea edx, [esp + 0x10]
            lea eax, [esp + 0x58]
            push edx
            mov edx, dword ptr [esp + 0x1dc]
            lea ecx, [esp + 0x78]
            push eax
            add edx, 0x38
            push ecx
            push edx
            lea edx, [edi + 0xc]
            mov ecx, edi
            call LineSphereCollWithSphere
            test eax, eax
            je L00426d9c
            cmp eax, -1
            jne L00426c5f
            mov byte ptr [esp + ebx + 0x104], 0xff
            jmp L00426d9c
    L00426c5f:
            mov eax, dword ptr [esp + 0x30]
            lea edx, [esp + 0x58]
            mov ecx, dword ptr [eax]
            lea eax, [esp + 0x24]
            add ecx, 0x2c
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyV
            mov ecx, dword ptr [esp + 0x3c]
            add esp, 0xc
            add ecx, 0x8c
            lea edx, [esp + 0x58]
            lea eax, [esp + 0x14]
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyV
            fld dword ptr [gFLOAT_0058996c]
            fsub dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x30]
            fxch st(3)
            fmul st(0), st(4)
            fld dword ptr [esp + 0x28]
            fxch st(3)
            fmul st(0), st(5)
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            add esp, 0xc
            fmul dword ptr [esp + 0x2c]
            fxch st(3)
            fadd dword ptr [esp + 0x14]
            fxch st(2)
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fadd dword ptr [esp + 0x1c]
            fxch st(1)
            fstp st(3)
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_005899a8]
            fnstsw ax
            test ah, 0x41
            jne L00426d4b
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L00426d6b
    L00426d4b:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x24], 0x3f800000
            mov dword ptr [esp + 0x28], 0
            mov dword ptr [esp + 0x2c], 0
    L00426d6b:
            mov ecx, dword ptr [esp + 0x44]
            mov edx, dword ptr [esp + 0x30]
            push 0
            push 0
            push 5
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            push edx
            lea eax, [esp + 0x38]
            push ebp
            push eax
            push esi
            push ecx
            mov ecx, dword ptr [esp + 0x214]
            lea edx, [esp + 0x98]
            call AddObjectObjectForce
            mov ebp, eax
    L00426d9c:
            mov edx, dword ptr [esp + 0x1dc]
    L00426da3:
            mov eax, dword ptr [esp + 0x1ec]
            inc ebx
            add edi, 0x18
            add esi, 0xc
            cmp ebx, eax
            jl L00426c12
            jmp L00426dc2
    L00426dbb:
            mov ebp, dword ptr [esp + 0x1f4]
    L00426dc2:
            mov eax, dword ptr [edx]
            sub eax, 0
            je L00426e0a
            dec eax
            je L00426ddb
            sub eax, 2
            je L00426ddb
            mov dword ptr [esp + 0x10], 0x42c80000
            jmp L00426e3b
    L00426ddb:
            lea eax, [esp + 0x10]
            lea ecx, [esp + 0x58]
            push eax
            lea eax, [esp + 0x78]
            push ecx
            push eax
            mov eax, dword ptr [esp + 0x1ec]
            add edx, 0x38
            lea ecx, [eax + 0xc]
            push ecx
            push eax
            mov eax, dword ptr [esp + 0x1ec]
            lea ecx, [eax + 0x38]
            call FUN_0045e200
            jmp L00426e34
    L00426e0a:
            lea ecx, [esp + 0x10]
            lea eax, [esp + 0x58]
            push ecx
            push eax
            mov eax, dword ptr [esp + 0x1e8]
            lea ecx, [esp + 0x7c]
            push ecx
            lea ecx, [eax + 0xc]
            push ecx
            push eax
            mov eax, dword ptr [esp + 0x1ec]
            lea ecx, [eax + 0x38]
            call FUN_0045e4e0
    L00426e34:
            mov edx, dword ptr [esp + 0x1dc]
    L00426e3b:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gFLOAT_0058996c]
            fnstsw ax
            test ah, 0x41
            je L004271ca
            mov ecx, dword ptr [esp + 0x44]
            lea eax, [esp + 0x58]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x24]
            add edx, 0x2c
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyV
            mov edx, dword ptr [esp + 0x50]
            add esp, 0xc
            lea eax, [esp + 0x58]
            lea ecx, [esp + 0x14]
            lea esi, [edx + 0x8c]
            push esi
            push eax
            push ecx
            call BrMatrix34ApplyV
            fld dword ptr [gFLOAT_0058996c]
            fsub dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x30]
            fxch st(3)
            fmul st(0), st(4)
            fld dword ptr [esp + 0x28]
            fxch st(3)
            fmul st(0), st(5)
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            add esp, 0xc
            fmul dword ptr [esp + 0x2c]
            fxch st(3)
            fadd dword ptr [esp + 0x14]
            fxch st(2)
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fadd dword ptr [esp + 0x1c]
            fxch st(1)
            fstp st(3)
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_005899a8]
            fnstsw ax
            test ah, 0x41
            jne L00426f3c
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L00426f5c
    L00426f3c:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x24], 0x3f800000
            mov dword ptr [esp + 0x28], 0
            mov dword ptr [esp + 0x2c], 0
    L00426f5c:
            mov edi, dword ptr [esp + 0x30]
            lea edx, [esp + 0x24]
            lea eax, [edi + 0x8c]
            push eax
            lea eax, [esp + 0x18]
            push edx
            push eax
            call BrMatrix34TApplyV
            mov ecx, dword ptr [edi]
            add esp, 0xc
            add ecx, 0x2c
            lea edx, [esp + 0x24]
            push ecx
            lea eax, [esp + 0x38]
            push edx
            push eax
            call BrMatrix34TApplyV
            fld dword ptr [gFLOAT_0058996c]
            fsub dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x40]
            fxch st(3)
            fmul st(0), st(4)
            fld dword ptr [esp + 0x28]
            fxch st(3)
            fmul st(0), st(5)
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            add esp, 0xc
            fmul dword ptr [esp + 0x3c]
            fxch st(3)
            fadd dword ptr [esp + 0x14]
            fxch st(2)
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fadd dword ptr [esp + 0x1c]
            fxch st(1)
            fstp st(3)
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_005899a8]
            fnstsw ax
            test ah, 0x41
            jne L0042702a
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L00427044
    L0042702a:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_0058996c]
            fld dword ptr [gFLOAT_00589978]
            fld dword ptr [gFLOAT_00589978]
    L00427044:
            mov ecx, dword ptr [esp + 0x1d8]
            lea edx, [esp + 0x14]
            mov eax, ecx
            lea ebx, [ecx + 0x3c]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x38]
            fxch st(2)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [eax + 0x40]
            fld dword ptr [eax + 0x44]
            fxch st(3)
            fst dword ptr [esp + 0x34]
            _emit 0xd8
        _emit 0x03
            fxch st(4)
            fstp dword ptr [esp + 0x38]
            lea eax, [edi + 0x8c]
            fadd dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fxch st(1)
            fadd dword ptr [esp + 0x3c]
            fxch st(2)
            fstp dword ptr [esp + 0x34]
            push eax
            push ebx
            fstp dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x44]
            push edx
            fstp st(0)
            fstp st(0)
            fstp st(0)
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fsub dword ptr [esi + 0x24]
            fxch st(1)
            fsub dword ptr [esi + 0x28]
            fxch st(2)
            fsub dword ptr [esi + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x74]
            add esp, 0xc
            lea eax, [esp + 0x68]
            fxch st(1)
            fstp dword ptr [esp + 0x6c]
            push esi
            lea ecx, [esp + 0x84]
            fstp dword ptr [esp + 0x74]
            push eax
            push ecx
            call BrMatrix34TApplyV
            mov edx, dword ptr [edi]
            add esp, 0xc
            add edx, 0x2c
            lea eax, [esp + 0x14]
            push edx
            push ebx
            push eax
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x20]
            mov esi, dword ptr [esp + 0x50]
            add esp, 0xc
            fld dword ptr [esp + 0x18]
            mov eax, dword ptr [esi]
            fld dword ptr [esp + 0x1c]
            add eax, 0x2c
            lea ecx, [esp + 0x68]
            fxch st(2)
            fsub dword ptr [eax + 0x24]
            fxch st(1)
            fsub dword ptr [eax + 0x28]
            fxch st(2)
            fsub dword ptr [eax + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x68]
            fxch st(1)
            fstp dword ptr [esp + 0x6c]
            lea edx, [esp + 0x48]
            push eax
            fstp dword ptr [esp + 0x74]
            push ecx
            push edx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x54]
            fsub dword ptr [esp + 0x8c]
            add esp, 0xc
            lea eax, [esp + 0x24]
            lea edx, [esp + 0x74]
            push ecx
            lea ecx, [esp + 0x38]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fsub dword ptr [esp + 0x88]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fsub dword ptr [esp + 0x8c]
            fstp dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x50]
            fmul dword ptr [esp + 0x60]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x54]
            fmul dword ptr [esp + 0x64]
            faddp st(1), st(0)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push 0
            push 8
            push edi
            push esi
            push ebp
            push eax
            mov eax, dword ptr [esp + 0x2c]
            push ecx
            mov ecx, dword ptr [esp + 0x210]
            push eax
            call AddObjectObjectForce
            mov ebp, eax
            mov edx, dword ptr [esp + 0x1dc]
    L004271ca:
            mov eax, dword ptr [edx]
            cmp eax, 3
            ja L004271f4
            jmp dword ptr [eax*4 + 0x427854]
            mov eax, offset gBox_edges_0058f7f0
            mov edx, 0xc
            jmp L0042720b
            mov eax, dword ptr [edx + 0x44]
            mov edx, dword ptr [edx + 0x3c]
            jmp L0042720b
            mov eax, dword ptr [edx + 0x48]
            mov edx, dword ptr [edx + 0x3c]
            jmp L0042720b
    L004271f4:
            mov edx, 0x676920
            mov ecx, 1
            call PhysicsError
            mov eax, dword ptr [esp + 0x64]
            mov edx, dword ptr [esp + 0x64]
    L0042720b:
            test edx, edx
            jle L00427833
            mov dword ptr [esp + 0x54], eax
            mov dword ptr [esp + 0x64], edx
    L0042721b:
            xor ecx, ecx
            xor edx, edx
            mov cl, byte ptr [eax]
            mov dl, byte ptr [eax + 1]
            mov esi, edx
            mov al, byte ptr [esp + ecx + 0x104]
            mov bl, byte ptr [esp + esi + 0x104]
            mov dl, al
            and dl, bl
            test dl, 0x3f
            jne L00427819
            or al, 0x80
            mov edx, dword ptr [esp + 0x1d8]
            mov byte ptr [esp + ecx + 0x104], al
            mov bl, byte ptr [esp + esi + 0x104]
            or bl, 0x80
            mov al, bl
            mov byte ptr [esp + esi + 0x104], bl
            push eax
            mov al, byte ptr [esp + ecx + 0x108]
            lea ebx, [edx + 0x38]
            push eax
            lea edx, [esp + 0x18]
            lea eax, [esp + 0x60]
            push edx
            push eax
            mov eax, dword ptr [esp + 0x1f0]
            lea edx, [esp + 0x84]
            push edx
            push ebx
            lea edx, [eax + 0xc]
            push edx
            mov edx, dword ptr [esp + 0x5c]
            push eax
            lea eax, [esi + esi*2]
            lea edx, [edx + eax*4]
            lea eax, [ecx + ecx*2]
            mov ecx, dword ptr [esp + 0x60]
            lea ecx, [ecx + eax*4]
            call FUN_0045d920
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gFLOAT_0058996c]
            fnstsw ax
            test ah, 0x41
            je L00427819
            mov esi, dword ptr [esp + 0x44]
            lea eax, [esp + 0x58]
            lea ecx, [esp + 0x24]
            mov edx, dword ptr [esi]
            add edx, 0x2c
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyV
            add esp, 0xc
            add esi, 0x8c
            lea edx, [esp + 0x58]
            lea eax, [esp + 0x14]
            push esi
            push edx
            push eax
            call BrMatrix34ApplyV
            fld dword ptr [gFLOAT_0058996c]
            fsub dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x30]
            fxch st(3)
            fmul st(0), st(4)
            fld dword ptr [esp + 0x28]
            fxch st(3)
            fmul st(0), st(5)
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            add esp, 0xc
            fmul dword ptr [esp + 0x2c]
            fxch st(3)
            fadd dword ptr [esp + 0x14]
            fxch st(2)
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fadd dword ptr [esp + 0x1c]
            fxch st(1)
            fstp st(3)
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_005899a8]
            fnstsw ax
            test ah, 0x41
            jne L004273a5
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L004273c5
    L004273a5:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x24], 0x3f800000
            mov dword ptr [esp + 0x28], 0
            mov dword ptr [esp + 0x2c], 0
    L004273c5:
            mov ecx, dword ptr [esp + 0x30]
            lea edx, [esp + 0x24]
            lea eax, [esp + 0x14]
            lea edi, [ecx + 0x8c]
            push edi
            push edx
            push eax
            call BrMatrix34TApplyV
            mov ecx, dword ptr [esp + 0x3c]
            add esp, 0xc
            lea eax, [esp + 0x24]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x34]
            add edx, 0x2c
            push edx
            push eax
            push ecx
            call BrMatrix34TApplyV
            fld dword ptr [gFLOAT_0058996c]
            fsub dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x40]
            fxch st(3)
            fmul st(0), st(4)
            fld dword ptr [esp + 0x28]
            fxch st(3)
            fmul st(0), st(5)
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            add esp, 0xc
            fmul dword ptr [esp + 0x3c]
            fxch st(3)
            fadd dword ptr [esp + 0x14]
            fxch st(2)
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fadd dword ptr [esp + 0x1c]
            fxch st(1)
            fstp st(3)
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_005899a8]
            fnstsw ax
            test ah, 0x41
            jne L00427497
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L004274b1
    L00427497:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_0058996c]
            fld dword ptr [gFLOAT_00589978]
            fld dword ptr [gFLOAT_00589978]
    L004274b1:
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x03
            fxch st(2)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            mov ebx, dword ptr [esp + 0x1d8]
            push edi
            lea edx, [esp + 0x18]
            fld dword ptr [ebx + 0x40]
            fld dword ptr [ebx + 0x44]
            fxch st(3)
            fst dword ptr [esp + 0x38]
            fadd dword ptr [ebx + 0x3c]
            fxch st(4)
            fstp dword ptr [esp + 0x3c]
            add ebx, 0x3c
            fadd dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            fxch st(1)
            fadd dword ptr [esp + 0x40]
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            push ebx
            push edx
            fstp dword ptr [esp + 0x44]
            fstp dword ptr [esp + 0x48]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fsub dword ptr [esi + 0x24]
            fxch st(1)
            fsub dword ptr [esi + 0x28]
            fxch st(2)
            fsub dword ptr [esi + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x74]
            add esp, 0xc
            lea eax, [esp + 0x68]
            fxch st(1)
            fstp dword ptr [esp + 0x6c]
            push esi
            lea ecx, [esp + 0x84]
            fstp dword ptr [esp + 0x74]
            push eax
            push ecx
            call BrMatrix34TApplyV
            mov edx, dword ptr [esp + 0x3c]
            add esp, 0xc
            lea ecx, [esp + 0x14]
            mov eax, dword ptr [edx]
            add eax, 0x2c
            push eax
            push ebx
            push ecx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x50]
            add esp, 0xc
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            mov eax, dword ptr [ebx]
            fsub dword ptr [eax + 0x50]
            fxch st(1)
            fsub dword ptr [eax + 0x54]
            fxch st(2)
            fsub dword ptr [eax + 0x58]
            fxch st(1)
            fstp dword ptr [esp + 0x8c]
            add eax, 0x2c
            lea edx, [esp + 0x8c]
            fxch st(1)
            fstp dword ptr [esp + 0x90]
            lea ecx, [esp + 0x48]
            push eax
            fstp dword ptr [esp + 0x98]
            push edx
            push ecx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x54]
            fsub dword ptr [esp + 0x8c]
            mov edx, dword ptr [esp + 0x3c]
            add esp, 0xc
            lea eax, [esp + 0x24]
            push ecx
            lea ecx, [esp + 0x38]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fsub dword ptr [esp + 0x88]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fsub dword ptr [esp + 0x8c]
            fstp dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x50]
            fmul dword ptr [esp + 0x60]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x54]
            fmul dword ptr [esp + 0x64]
            faddp st(1), st(0)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push 0
            push 8
            push edx
            push ebx
            push ebp
            push eax
            mov eax, dword ptr [esp + 0x2c]
            push ecx
            mov ecx, dword ptr [esp + 0x210]
            lea edx, [esp + 0x94]
            push eax
            call AddObjectObjectForce
            mov ebp, eax
            cmp ebp, 0x1f4
            jne L00427819
            lea ecx, [esp + 0x74]
            push esi
            lea edx, [esp + 0xa8]
            push ecx
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [ebx]
            add esp, 0xc
            add eax, 0x2c
            lea ecx, [esp + 0x74]
            push eax
            lea edx, [esp + 0xe4]
            push ecx
            push edx
            call BrMatrix34ApplyP
            add esp, 0xc
            lea eax, [esp + 0x34]
            lea ecx, [esp + 0xb0]
            push edi
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov edx, dword ptr [esp + 0x3c]
            add esp, 0xc
            lea ecx, [esp + 0x34]
            mov eax, dword ptr [edx]
            lea edx, [esp + 0xd4]
            add eax, 0x2c
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0xb0]
            fsub dword ptr [edi + 0x24]
            add esp, 0xc
            lea eax, [esp + 0xec]
            lea ecx, [esp + 0x168]
            push edi
            push eax
            fstp dword ptr [esp + 0xf4]
            fld dword ptr [esp + 0xb0]
            fsub dword ptr [edi + 0x28]
            push ecx
            fstp dword ptr [esp + 0xfc]
            fld dword ptr [esp + 0xb8]
            fsub dword ptr [edi + 0x2c]
            fstp dword ptr [esp + 0x100]
            call BrMatrix34TApplyV
            mov edx, dword ptr [esp + 0x3c]
            add esp, 0xc
            fld dword ptr [esp + 0xe0]
            mov eax, dword ptr [edx]
            lea ecx, [esp + 0x15c]
            add eax, 0x2c
            push eax
            fsub dword ptr [eax + 0x24]
            fstp dword ptr [esp + 0xcc]
            fld dword ptr [esp + 0xe8]
            fsub dword ptr [eax + 0x28]
            fstp dword ptr [esp + 0xd0]
            fld dword ptr [esp + 0xec]
            fsub dword ptr [eax + 0x2c]
            lea eax, [esp + 0xcc]
            push eax
            push ecx
            fstp dword ptr [esp + 0xdc]
            call BrMatrix34TApplyV
            add esp, 0xc
            lea edx, [esp + 0x24]
            lea eax, [esp + 0xf8]
            push edi
            push edx
            push eax
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0xbc]
            fsub dword ptr [esi + 0x24]
            add esp, 0xc
            fstp dword ptr [esp + 0xbc]
            fld dword ptr [esp + 0xb4]
            fsub dword ptr [esi + 0x28]
            fstp dword ptr [esp + 0xc0]
            fld dword ptr [esp + 0xb8]
            fsub dword ptr [esi + 0x2c]
            lea ecx, [esp + 0xbc]
            push esi
            lea edx, [esp + 0x148]
            push ecx
            push edx
            fstp dword ptr [esp + 0xd0]
            call BrMatrix34TApplyV
            mov eax, dword ptr [ebx]
            add esp, 0xc
            fld dword ptr [esp + 0xd4]
            fsub dword ptr [eax + 0x50]
            add eax, 0x2c
            lea ecx, [esp + 0x150]
            push eax
            fstp dword ptr [esp + 0x9c]
            fld dword ptr [esp + 0xdc]
            fsub dword ptr [eax + 0x28]
            fstp dword ptr [esp + 0xa0]
            fld dword ptr [esp + 0xe0]
            fsub dword ptr [eax + 0x2c]
            lea eax, [esp + 0x9c]
            push eax
            push ecx
            fstp dword ptr [esp + 0xac]
            call BrMatrix34TApplyV
            add esp, 0xc
            lea edx, [esp + 0x24]
            lea eax, [esp + 0xf8]
            push esi
            push edx
            push eax
            call BrMatrix34TApplyV
            add esp, 0xc
    L00427819:
            mov eax, dword ptr [esp + 0x54]
            mov ecx, dword ptr [esp + 0x64]
            add eax, 2
            dec ecx
            mov dword ptr [esp + 0x54], eax
            mov dword ptr [esp + 0x64], ecx
            jne L0042721b
    L00427833:
            pop edi
            mov eax, ebp
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c4
            ret 0x24
            mov edi, edi
            _emit 0x94
            _emit 0x6b
            _emit 0x42
            _emit 0x00
            _emit 0xe8
            _emit 0x6b
            _emit 0x42
            _emit 0x00
            _emit 0xdf
            _emit 0x6b
            _emit 0x42
            _emit 0x00
            _emit 0xe8
            _emit 0x6b
            _emit 0x42
            _emit 0x00
            _emit 0xd8
            _emit 0x71
            _emit 0x42
            _emit 0x00
            _emit 0xec
            _emit 0x71
            _emit 0x42
            _emit 0x00
            _emit 0xe4
            _emit 0x71
            _emit 0x42
            _emit 0x00
            _emit 0xec
            _emit 0x71
            _emit 0x42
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
