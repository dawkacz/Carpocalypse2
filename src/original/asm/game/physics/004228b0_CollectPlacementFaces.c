/* Original assembly of CollectPlacementFaces. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// UNLABELED: CARMA2_HW 0x004228b0
int C2_NAKED C2_HOOK_FASTCALL CollectPlacementFaces(tPhysics_object* pObject, tCollision_contact* pContacts, int pCount) {
    __asm {
            sub esp, 0x7d8
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            xor eax, eax
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x2c], eax
            mov ax, word ptr [edi + 0x174]
            mov esi, dword ptr [edi + 0x20]
            cmp ax, word ptr [edi + 0x176]
            mov ebx, 1
            mov dword ptr [esp + 0x20], edx
            mov dword ptr [esp + 0x44], edi
            mov dword ptr [esp + 0x64], ebx
            jne L004228f9
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x7d8
            ret 4
    L004228f9:
            mov ebp, dword ptr [esp + 0x7ec]
            cmp ebp, 0x24
            jle L00422914
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x7d8
            ret 4
    L00422914:
            mov ecx, dword ptr [edi]
            lea edx, [esp + 0xb0]
            add ecx, 0x2c
            push ecx
            push edx
            call BrMatrix34LPInverse
            add esp, 8
            lea ecx, [esp + 0xb0]
            lea eax, [edi + 0x8c]
            lea edx, [esp + 0x80]
            push ecx
            push eax
            push edx
            mov dword ptr [esp + 0x28], eax
            call BrMatrix34Mul
            add esp, 0xc
            test esi, esi
            je L00422f38
    L00422955:
            lea eax, [esp + 0x80]
            mov edx, esi
            push eax
            mov ecx, edi
            call CullPlacementFaces
            test eax, eax
            je L00422f29
            mov eax, dword ptr [gSensible_place_collect_active]
            test eax, eax
            je L0042297d
            mov ebx, dword ptr [esp + 0x1c]
            jmp L00422982
    L0042297d:
            mov ebx, dword ptr [edi]
            add ebx, 0x2c
    L00422982:
            mov eax, dword ptr [esi]
            cmp eax, 4
            ja L00422c02
            jmp dword ptr [eax*4 + 0x422fcc]
            xor eax, eax
            lea ecx, [esp + 0x6e0]
            mov word ptr [esp + 0x7e0], 8
            mov word ptr [esp + 0x7e2], 0xc
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], ecx
            lea ebp, [esp + 0x3e0]
            jmp L004229c6
    L004229c2:
            mov eax, dword ptr [esp + 0x10]
    L004229c6:
            test al, 2
            je L004229d3
            mov edx, dword ptr [esi + 4]
            mov dword ptr [esp + 0x48], edx
            jmp L004229da
    L004229d3:
            mov ecx, dword ptr [esi + 0x10]
            mov dword ptr [esp + 0x48], ecx
    L004229da:
            test al, 1
            je L004229e7
            mov edx, dword ptr [esi + 8]
            mov dword ptr [esp + 0x4c], edx
            jmp L004229ee
    L004229e7:
            mov ecx, dword ptr [esi + 0x14]
            mov dword ptr [esp + 0x4c], ecx
    L004229ee:
            test al, 4
            je L004229fb
            mov edx, dword ptr [esi + 0xc]
            mov dword ptr [esp + 0x50], edx
            jmp L00422a02
    L004229fb:
            mov eax, dword ptr [esi + 0x18]
            mov dword ptr [esp + 0x50], eax
    L00422a02:
            mov ecx, dword ptr [esp + 0x1c]
            lea edx, [esp + 0x48]
            push ecx
            lea eax, [ebp - 0x300]
            push edx
            push eax
            call BrMatrix34ApplyP
            add esp, 0xc
            lea ecx, [esp + 0x48]
            push ebx
            push ecx
            push ebp
            call BrMatrix34ApplyP
            mov ecx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x1c]
            add esp, 0xc
            inc eax
            mov dword ptr [ecx], 0
            add ebp, 0xc
            add ecx, 4
            cmp eax, 8
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], ecx
            jl L004229c2
            mov ebp, dword ptr [esp + 0x7ec]
            mov dword ptr [esp + 0x7e4], 0x58f7f0
            jmp L00422c11
            mov ax, word ptr [esi + 0x38]
            mov dword ptr [esp + 0x10], 0
            mov word ptr [esp + 0x7e0], ax
            mov dx, word ptr [esi + 0x3c]
            test ax, ax
            mov word ptr [esp + 0x7e2], dx
            jbe L00422b03
            lea eax, [esp + 0x6e0]
            xor edi, edi
            mov dword ptr [esp + 0x14], eax
    L00422a99:
            mov edx, dword ptr [esi + 0x40]
            mov ecx, dword ptr [esp + 0x1c]
            lea ebp, [esp + edi + 0x3e0]
            add edx, edi
            push ecx
            push edx
            lea eax, [ebp - 0x300]
            push eax
            call BrMatrix34ApplyP
            mov ecx, dword ptr [esi + 0x40]
            add esp, 0xc
            add ecx, edi
            push ebx
            push ecx
            push ebp
            call BrMatrix34ApplyP
            mov ecx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x1c]
            add esp, 0xc
            inc eax
            mov dword ptr [ecx], 0
            mov edx, dword ptr [esp + 0x7e0]
            and edx, 0xffff
            add edi, 0xc
            add ecx, 4
            cmp eax, edx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], ecx
            jl L00422a99
            mov edi, dword ptr [esp + 0x44]
            mov ebp, dword ptr [esp + 0x7ec]
    L00422b03:
            mov eax, dword ptr [esi + 0x44]
            mov dword ptr [esp + 0x7e4], eax
            jmp L00422c11
            mov ax, word ptr [esi + 0x38]
            mov dword ptr [esp + 0x10], 0
            mov word ptr [esp + 0x7e0], ax
            mov cx, word ptr [esi + 0x3c]
            test ax, ax
            mov word ptr [esp + 0x7e2], cx
            jbe L00422bb2
            lea edx, [esp + 0x6e0]
            xor edi, edi
            mov dword ptr [esp + 0x14], edx
    L00422b44:
            mov eax, dword ptr [esp + 0x1c]
            lea ebp, [esp + edi + 0x3e0]
            push eax
            mov eax, dword ptr [esi + 0x44]
            mov ecx, edi
            lea edx, [ebp - 0x300]
            add ecx, eax
            push ecx
            push edx
            call BrMatrix34ApplyP
            mov edx, dword ptr [esi + 0x44]
            add esp, 0xc
            mov eax, edi
            add eax, edx
            push ebx
            push eax
            push ebp
            call BrMatrix34ApplyP
            mov ecx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x1c]
            add esp, 0xc
            inc eax
            mov dword ptr [ecx], 0
            add ecx, 4
            mov dword ptr [esp + 0x14], ecx
            mov ecx, dword ptr [esp + 0x7e0]
            and ecx, 0xffff
            add edi, 0xc
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L00422b44
            mov edi, dword ptr [esp + 0x44]
            mov ebp, dword ptr [esp + 0x7ec]
    L00422bb2:
            mov edx, dword ptr [esi + 0x48]
            mov dword ptr [esp + 0x7e4], edx
            jmp L00422c11
            mov ecx, dword ptr [esp + 0x1c]
            lea eax, [esi + 0x3c]
            push ecx
            lea edx, [esp + 0xe4]
            push eax
            push edx
            mov word ptr [esp + 0x7ec], 1
            mov word ptr [esp + 0x7ee], 0
            call BrMatrix34ApplyP
            add esp, 0xc
            lea eax, [esi + 0x3c]
            push ebx
            push eax
            lea eax, [esp + 0x3e8]
            push eax
            call BrMatrix34ApplyP
            add esp, 0xc
            jmp L00422c11
    L00422c02:
            mov edx, 0x676920
            mov ecx, 1
            call PhysicsError
    L00422c11:
            mov eax, dword ptr [gSensible_place_collect_active]
            test eax, eax
            je L00422c7b
            mov ecx, dword ptr [esp + 0x1c]
            lea edx, [edi + 0x14]
            push ecx
            lea eax, [esp + 0xe4]
            push edx
            push eax
            call BrMatrix34ApplyP
            mov ecx, 1
            add esp, 0xc
            cmp word ptr [esp + 0x7e0], cx
            jbe L00422c7b
            lea eax, [esp + 0xf0]
    L00422c49:
            mov edx, dword ptr [esp + 0xe0]
            inc ecx
            mov dword ptr [eax - 4], edx
            mov edx, dword ptr [esp + 0xe4]
            mov dword ptr [eax], edx
            mov edx, dword ptr [esp + 0xe8]
            mov dword ptr [eax + 4], edx
            mov edx, dword ptr [esp + 0x7e0]
            and edx, 0xffff
            add eax, 0xc
            cmp ecx, edx
            jl L00422c49
    L00422c7b:
            cmp dword ptr [esi], 4
            je L00422d57
            mov al, byte ptr [edi + 0xed]
            mov dword ptr [esp + 0x30], 0
            test al, al
            je L00422cd3
            lea eax, [esp + 0x30]
            lea ecx, [esp + 0x80]
            push eax
            mov eax, 0x28
            lea edx, [esp + 0xe4]
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            sub eax, ebp
            push edx
            push eax
            lea edx, [ebp + ebp*2]
            push ecx
            mov ecx, dword ptr [esp + 0x34]
            shl edx, 5
            add edx, ecx
            mov ecx, edi
            push edx
            mov edx, esi
            call FUN_004236a0
            mov dword ptr [esp + 0x18], eax
    L00422cd3:
            mov eax, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x2c]
            or edx, eax
            lea ecx, [ebp + ebp*2]
            mov dword ptr [esp + 0x2c], edx
            mov edx, dword ptr [esp + 0x20]
            shl ecx, 5
            mov ebx, 0x28
            lea eax, [ecx + edx]
            lea ecx, [esp + 0x80]
            lea edx, [esp + 0xe0]
            sub ebx, ebp
            push ecx
            mov ecx, dword ptr [esp + 0x1c]
            push edx
            push ebx
            push ecx
            push eax
            mov edx, esi
            mov ecx, edi
            mov dword ptr [esp + 0x38], eax
            call FUN_00423ed0
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            jne L00422f29
            mov ecx, dword ptr [esp + 0x18]
            lea edx, [esp + 0x80]
            lea eax, [esp + 0xe0]
            push edx
            mov edx, dword ptr [esp + 0x28]
            push eax
            push ebx
            push ecx
            push edx
            mov edx, esi
            mov ecx, edi
            call FUN_00424140
            mov dword ptr [esp + 0x18], eax
            jmp L00422f29
    L00422d57:
            mov eax, dword ptr [esp + 0x18]
            xor ecx, ecx
            mov cx, word ptr [edi + 0x176]
            mov dword ptr [esp + 0x24], eax
            xor eax, eax
            lea ebx, [esi + 0x38]
            mov ax, word ptr [edi + 0x174]
            mov dword ptr [esp + 0x28], 0x40000000
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jge L00422e20
            lea ecx, [eax + eax*4]
            shl ecx, 4
            add ecx, offset gFace_list__car
            mov dword ptr [esp + 0x10], ecx
            jmp L00422d9e
    L00422d9a:
            mov ecx, dword ptr [esp + 0x10]
    L00422d9e:
            lea edx, [esp + 0x40]
            lea eax, [esp + 0x54]
            push edx
            lea edx, [esp + 0x38]
            push eax
            mov eax, dword ptr [ebx]
            push edx
            lea edx, [esp + 0x3ec]
            push eax
            push edx
            lea edx, [esp + 0xf4]
            call SphereFaceCollide
            fld dword ptr [esp + 0x40]
            fcomp dword ptr [esp + 0x28]
            fnstsw ax
            test ah, 1
            je L00422dfb
            mov eax, dword ptr [esp + 0x40]
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x28], eax
            mov eax, dword ptr [esp + 0x58]
            mov dword ptr [esp + 0x60], ecx
            mov ecx, dword ptr [esp + 0x5c]
            mov dword ptr [esp + 0x68], edx
            mov dword ptr [esp + 0x6c], eax
            mov dword ptr [esp + 0x70], ecx
    L00422dfb:
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x14]
            add edx, 0x50
            inc eax
            mov dword ptr [esp + 0x10], edx
            xor edx, edx
            mov dx, word ptr [edi + 0x176]
            mov dword ptr [esp + 0x14], eax
            cmp eax, edx
            jl L00422d9a
    L00422e20:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFLOAT_0058996c]
            fnstsw ax
            test ah, 0x41
            je L00422edc
            mov eax, dword ptr [esp + 0x1c]
            lea ecx, [esp + 0x68]
            push eax
            lea edx, [esp + 0x58]
            push ecx
            push edx
            call BrMatrix34TApplyV
            mov eax, dword ptr [edi]
            add esp, 0xc
            add eax, 0x2c
            lea ecx, [esp + 0x68]
            push eax
            lea edx, [esp + 0x78]
            push ecx
            push edx
            call BrMatrix34TApplyV
            _emit 0xd9
        _emit 0x03
            fchs
            fld dword ptr [esp + 0x80]
            fmul st(0), st(1)
            mov eax, dword ptr [esp + 0x6c]
            mov ecx, dword ptr [esp + 0x24]
            add esp, 0xc
            lea edx, [esp + 0x54]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x78]
            fmul st(0), st(1)
            push 0
            push eax
            mov eax, dword ptr [esp + 0x30]
            push 3
            fstp dword ptr [esp + 0x44]
            push edi
            push ecx
            fmul dword ptr [esp + 0x90]
            fld dword ptr [ebx + 4]
            fadd dword ptr [esp + 0x48]
            push 0
            push edx
            lea ecx, [ebp + ebp*2]
            push eax
            mov eax, dword ptr [esp + 0x40]
            lea edx, [esp + 0x54]
            fstp dword ptr [esp + 0x54]
            fld dword ptr [ebx + 8]
            fadd dword ptr [esp + 0x58]
            shl ecx, 5
            add ecx, eax
            fstp dword ptr [esp + 0x58]
            fld dword ptr [ebx + 0xc]
            fadd st(0), st(1)
            fstp dword ptr [esp + 0x5c]
            fstp st(0)
            call FUN_00422fe0
            mov dword ptr [esp + 0x24], eax
    L00422edc:
            lea ecx, [esp + 0x80]
            lea edx, [esp + 0x3e0]
            push ecx
            mov ecx, 0x28
            lea eax, [esp + 0xe4]
            push edx
            mov edx, dword ptr [esp + 0x2c]
            sub ecx, ebp
            push eax
            push ecx
            lea eax, [ebp + ebp*2]
            push edx
            mov edx, dword ptr [esp + 0x34]
            mov ecx, edi
            shl eax, 5
            add eax, edx
            mov edx, ebx
            push eax
            call FUN_00423c00
            xor edx, edx
            mov ecx, dword ptr [esp + 0x18]
            cmp eax, ecx
            setg dl
            add ecx, edx
            mov dword ptr [esp + 0x18], ecx
    L00422f29:
            mov esi, dword ptr [esi + 0x34]
            test esi, esi
            jne L00422955
            mov ebx, dword ptr [esp + 0x64]
    L00422f38:
            mov esi, dword ptr [esp + 0x18]
            mov al, byte ptr [esp + 0x2c]
            test esi, esi
            mov byte ptr [edi + 0xed], al
            jne L00422f59
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x7d8
            ret 4
    L00422f59:
            cmp esi, 1
            jle L00422fa1
            mov edx, dword ptr [esp + 0x20]
            lea ecx, [ebp + ebp*2]
            shl ecx, 5
            add edx, ecx
            lea ecx, [edx + 0x90]
    L00422f71:
            fld dword ptr [ecx - 4]
            fld dword ptr [edx + 0x2c]
            _emit 0xd9
        _emit 0x01
            fld dword ptr [edx + 0x30]
            fld dword ptr [ecx + 4]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [edx + 0x34]
            faddp st(1), st(0)
            fcomp qword ptr [gDouble_00589970]
            fnstsw ax
            test ah, 0x41
            jne L00422fa1
            inc ebx
            add ecx, 0x60
            cmp ebx, esi
            jl L00422f71
    L00422fa1:
            mov eax, dword ptr [edi + 0x1c0]
            mov ecx, dword ptr [edi + 0x1c4]
            mov edx, dword ptr [edi + 0x1c8]
            mov dword ptr [edi + 0x74], eax
            mov dword ptr [edi + 0x78], ecx
            mov dword ptr [edi + 0x7c], edx
            pop edi
            pop esi
            mov eax, ebx
            pop ebp
            pop ebx
            add esp, 0x7d8
            ret 4
            nop
            _emit 0x94
            _emit 0x29
            _emit 0x42
            _emit 0x00
            _emit 0x12
            _emit 0x2b
            _emit 0x42
            _emit 0x00
            _emit 0x67
            _emit 0x2a
            _emit 0x42
            _emit 0x00
            _emit 0x12
            _emit 0x2b
            _emit 0x42
            _emit 0x00
            _emit 0xbe
            _emit 0x2b
            _emit 0x42
            _emit 0x00
    }
}
