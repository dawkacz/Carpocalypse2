/* Original assembly of FUN_00425ca0. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00425ca0
int C2_NAKED C2_HOOK_FASTCALL FUN_00425ca0(tPhysics_object* pObject1, tPhysics_object* pObject2, void* pRecords, int pRecord_count) {
    __asm {
            mov eax, 0x19ac
            call _chkstk
            mov eax, dword ptr [esp + 0x19b4]
            mov dword ptr [esp + 0x1c], edx
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [edx + 0x20]
            push edi
            mov edi, dword ptr [ecx + 0x20]
            cmp eax, 0x24
            mov dword ptr [esp + 0x30], ecx
            mov dword ptr [esp + 0x28], 0
            jle L00425cdf
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x19ac
            ret 8
    L00425cdf:
            mov ebp, dword ptr [ecx]
            mov ebx, dword ptr [edx]
            lea eax, [ecx + 0x8c]
            add ebp, 0x2c
            mov dword ptr [esp + 0x8c], eax
            push eax
            lea eax, [esp + 0x160]
            add ebx, 0x2c
            push eax
            call BrMatrix34LPInverse
            mov ecx, dword ptr [esp + 0x34]
            add esp, 8
            lea edx, [esp + 0x15c]
            lea eax, [ecx + 0x8c]
            push edx
            mov dword ptr [esp + 0x98], eax
            push eax
            lea eax, [esp + 0xd4]
            push eax
            call BrMatrix34Mul
            add esp, 0xc
            lea ecx, [esp + 0x18c]
            push ebp
            push ecx
            call BrMatrix34LPInverse
            add esp, 8
            lea edx, [esp + 0x18c]
            lea eax, [esp + 0x9c]
            push edx
            push ebx
            push eax
            call BrMatrix34Mul
            xor edx, edx
            add esp, 0xc
            lea ebp, [esp + 0xdbc]
            cmp esi, edx
            mov dword ptr [esp + 0x10], ebp
            je L00425f6e
            lea ecx, [esp + 0x114]
            mov dword ptr [esp + 0x18], ecx
            jmp L00425d87
    L00425d7d:
            mov ebp, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x18]
            xor edx, edx
    L00425d87:
            mov eax, dword ptr [esi]
            cmp eax, 4
            ja L00425f47
            jmp dword ptr [eax*4 + 0x426878]
            mov ecx, dword ptr [esp + 0x18]
            mov ebp, dword ptr [esp + 0x10]
            xor ebx, ebx
            mov word ptr [ecx], 8
    L00425da8:
            test bl, 2
            je L00425db6
            mov edx, dword ptr [esi + 4]
            mov dword ptr [esp + 0x44], edx
            jmp L00425dbd
    L00425db6:
            mov eax, dword ptr [esi + 0x10]
            mov dword ptr [esp + 0x44], eax
    L00425dbd:
            test bl, 1
            je L00425dcb
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [esp + 0x48], ecx
            jmp L00425dd2
    L00425dcb:
            mov edx, dword ptr [esi + 0x14]
            mov dword ptr [esp + 0x48], edx
    L00425dd2:
            test bl, 4
            je L00425de0
            mov eax, dword ptr [esi + 0xc]
            mov dword ptr [esp + 0x4c], eax
            jmp L00425de7
    L00425de0:
            mov ecx, dword ptr [esi + 0x18]
            mov dword ptr [esp + 0x4c], ecx
    L00425de7:
            lea edx, [esp + 0xcc]
            lea eax, [esp + 0x44]
            push edx
            push eax
            push ebp
            call BrMatrix34ApplyP
            add esp, 0xc
            lea ecx, [esp + 0x9c]
            lea edx, [esp + 0x44]
            lea eax, [ebp + 0xc]
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyP
            add esp, 0xc
            inc ebx
            add ebp, 0x18
            cmp ebx, 8
            jl L00425da8
            add dword ptr [esp + 0x10], 0xc0
            jmp L00425f56
            mov ax, word ptr [esi + 0x38]
            mov dword ptr [esp + 0x14], edx
            mov word ptr [ecx], ax
            mov eax, dword ptr [esi + 0x38]
            cmp eax, edx
            jle L00425ef8
            mov ebp, dword ptr [esp + 0x10]
            xor ebx, ebx
    L00425e48:
            mov eax, dword ptr [esi + 0x40]
            mov edx, ebx
            lea ecx, [esp + 0xcc]
            add edx, eax
            push ecx
            push edx
            push ebp
            call BrMatrix34ApplyP
            add esp, 0xc
            lea eax, [esp + 0x9c]
            mov ecx, ebx
            lea edx, [ebp + 0xc]
            push eax
            mov eax, dword ptr [esi + 0x40]
            add ecx, eax
            push ecx
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esi + 0x38]
            add esp, 0xc
            inc eax
            add ebx, 0xc
            add ebp, 0x18
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L00425e48
            jmp L00425ef8
            mov ax, word ptr [esi + 0x38]
            mov dword ptr [esp + 0x14], edx
            mov word ptr [ecx], ax
            mov eax, dword ptr [esi + 0x38]
            cmp eax, edx
            jle L00425ef8
            mov ebp, dword ptr [esp + 0x10]
            xor ebx, ebx
    L00425ead:
            mov eax, dword ptr [esi + 0x44]
            mov edx, ebx
            lea ecx, [esp + 0xcc]
            add edx, eax
            push ecx
            push edx
            push ebp
            call BrMatrix34ApplyP
            add esp, 0xc
            lea eax, [esp + 0x9c]
            mov ecx, ebx
            lea edx, [ebp + 0xc]
            push eax
            mov eax, dword ptr [esi + 0x44]
            add ecx, eax
            push ecx
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esi + 0x38]
            add esp, 0xc
            inc eax
            add ebx, 0xc
            add ebp, 0x18
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L00425ead
    L00425ef8:
            mov eax, dword ptr [esi + 0x38]
            mov ecx, dword ptr [esp + 0x10]
            lea eax, [eax + eax*2]
            lea edx, [ecx + eax*8]
            mov dword ptr [esp + 0x10], edx
            jmp L00425f56
            lea eax, [esp + 0xcc]
            lea ebx, [esi + 0x3c]
            push eax
            push ebx
            push ebp
            call BrMatrix34ApplyP
            add esp, 0xc
            lea ecx, [esp + 0x9c]
            lea edx, [ebp + 0xc]
            push ecx
            push ebx
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esp + 0x24]
            add esp, 0xc
            add ebp, 0x18
            mov word ptr [eax], 1
            mov dword ptr [esp + 0x10], ebp
            jmp L00425f56
    L00425f47:
            mov edx, 0x676920
            mov ecx, 1
            call PhysicsError
    L00425f56:
            mov ecx, dword ptr [esp + 0x18]
            mov esi, dword ptr [esi + 0x34]
            add ecx, 2
            test esi, esi
            mov dword ptr [esp + 0x18], ecx
            jne L00425d7d
            xor edx, edx
    L00425f6e:
            lea esi, [esp + 0x1bc]
            cmp edi, edx
            mov dword ptr [esp + 0x10], esi
            je L0042631f
            lea ecx, [esp + 0x138]
            mov dword ptr [esp + 0x14], ecx
    L00425f8c:
            mov eax, dword ptr [edi]
            cmp eax, 4
            ja L004262fa
            jmp dword ptr [eax*4 + 0x42688c]
            mov edx, dword ptr [esp + 0x14]
            xor ebx, ebx
            mov ebp, esi
            mov word ptr [edx], 8
    L00425fab:
            test bl, 2
            je L00425fb9
            mov eax, dword ptr [edi + 4]
            mov dword ptr [esp + 0x44], eax
            jmp L00425fc0
    L00425fb9:
            mov ecx, dword ptr [edi + 0x10]
            mov dword ptr [esp + 0x44], ecx
    L00425fc0:
            test bl, 1
            je L00425fce
            mov edx, dword ptr [edi + 8]
            mov dword ptr [esp + 0x48], edx
            jmp L00425fd5
    L00425fce:
            mov eax, dword ptr [edi + 0x14]
            mov dword ptr [esp + 0x48], eax
    L00425fd5:
            test bl, 4
            je L00425fe3
            mov ecx, dword ptr [edi + 0xc]
            mov dword ptr [esp + 0x4c], ecx
            jmp L00425fea
    L00425fe3:
            mov edx, dword ptr [edi + 0x18]
            mov dword ptr [esp + 0x4c], edx
    L00425fea:
            fld dword ptr [esp + 0x44]
            fsub dword ptr [esp + 0xf0]
            lea eax, [esp + 0xcc]
            lea ecx, [esp + 0x68]
            push eax
            push ecx
            push ebp
            fstp dword ptr [esp + 0x74]
            fld dword ptr [esp + 0x54]
            fsub dword ptr [esp + 0x100]
            fstp dword ptr [esp + 0x78]
            fld dword ptr [esp + 0x58]
            fsub dword ptr [esp + 0x104]
            fstp dword ptr [esp + 0x7c]
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x50]
            fsub dword ptr [esp + 0xcc]
            add esp, 0xc
            lea edx, [esp + 0x9c]
            lea eax, [esp + 0x74]
            lea ecx, [ebp + 0xc]
            push edx
            push eax
            fstp dword ptr [esp + 0x7c]
            fld dword ptr [esp + 0x50]
            fsub dword ptr [esp + 0xcc]
            push ecx
            fstp dword ptr [esp + 0x84]
            fld dword ptr [esp + 0x58]
            fsub dword ptr [esp + 0xd4]
            fstp dword ptr [esp + 0x88]
            call BrMatrix34TApplyV
            add esp, 0xc
            inc ebx
            add ebp, 0x18
            cmp ebx, 8
            jl L00425fab
            add esi, 0xc0
            mov dword ptr [esp + 0x10], esi
            jmp L00426309
            mov eax, dword ptr [esp + 0x14]
            mov dx, word ptr [edi + 0x38]
            xor ebp, ebp
            mov word ptr [eax], dx
            mov eax, dword ptr [edi + 0x38]
            test eax, eax
            jle L00426158
            mov ebx, dword ptr [esp + 0x10]
            xor esi, esi
    L004260b3:
            mov ecx, dword ptr [edi + 0x40]
            mov eax, esi
            add eax, ecx
            lea ecx, [esp + 0xcc]
            lea edx, [esp + 0x58]
            push ecx
            _emit 0xd9
        _emit 0x00
            fsub dword ptr [esp + 0xf4]
            push edx
            push ebx
            fstp dword ptr [esp + 0x64]
            fld dword ptr [eax + 4]
            fsub dword ptr [esp + 0x100]
            fstp dword ptr [esp + 0x68]
            fld dword ptr [eax + 8]
            fsub dword ptr [esp + 0x104]
            fstp dword ptr [esp + 0x6c]
            call BrMatrix34TApplyV
            mov edx, dword ptr [edi + 0x40]
            mov eax, esi
            add eax, edx
            add esp, 0xc
            lea ecx, [esp + 0x34]
            lea edx, [ebx + 0xc]
            _emit 0xd9
        _emit 0x00
            fsub dword ptr [esp + 0xc0]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [eax + 4]
            fsub dword ptr [esp + 0xc4]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [eax + 8]
            fsub dword ptr [esp + 0xc8]
            lea eax, [esp + 0x9c]
            push eax
            push ecx
            push edx
            fstp dword ptr [esp + 0x48]
            call BrMatrix34TApplyV
            mov eax, dword ptr [edi + 0x38]
            add esp, 0xc
            inc ebp
            add esi, 0xc
            add ebx, 0x18
            cmp ebp, eax
            jl L004260b3
            mov esi, dword ptr [esp + 0x10]
    L00426158:
            mov eax, dword ptr [edi + 0x38]
            lea eax, [eax + eax*2]
            lea esi, [esi + eax*8]
            mov dword ptr [esp + 0x10], esi
            jmp L00426309
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [edi + 0x38]
            mov cx, word ptr [edi + 0x38]
            xor ebp, ebp
            test eax, eax
            mov word ptr [edx], cx
            jle L00426235
            mov ebx, dword ptr [esp + 0x10]
            xor esi, esi
    L00426188:
            mov edx, dword ptr [edi + 0x44]
            mov eax, esi
            add eax, edx
            lea ecx, [esp + 0x1c]
            _emit 0xd9
        _emit 0x00
            fsub dword ptr [esp + 0xf0]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 4]
            fsub dword ptr [esp + 0xf4]
            fstp dword ptr [esp + 0x20]
            fld dword ptr [eax + 8]
            fsub dword ptr [esp + 0xf8]
            lea eax, [esp + 0xcc]
            push eax
            push ecx
            push ebx
            fstp dword ptr [esp + 0x30]
            call BrMatrix34TApplyV
            mov ecx, dword ptr [edi + 0x44]
            mov eax, esi
            add eax, ecx
            add esp, 0xc
            lea edx, [esp + 0x9c]
            lea ecx, [ebx + 0xc]
            _emit 0xd9
        _emit 0x00
            fsub dword ptr [esp + 0xc0]
            push edx
            fstp dword ptr [esp + 0x100]
            fld dword ptr [eax + 4]
            fsub dword ptr [esp + 0xc8]
            fstp dword ptr [esp + 0x104]
            fld dword ptr [eax + 8]
            fsub dword ptr [esp + 0xcc]
            lea eax, [esp + 0x100]
            push eax
            push ecx
            fstp dword ptr [esp + 0x110]
            call BrMatrix34TApplyV
            mov eax, dword ptr [edi + 0x38]
            add esp, 0xc
            inc ebp
            add esi, 0xc
            add ebx, 0x18
            cmp ebp, eax
            jl L00426188
    L00426235:
            mov eax, dword ptr [edi + 0x38]
            lea edx, [eax + eax*2]
            mov eax, dword ptr [esp + 0x10]
            lea ecx, [eax + edx*8]
            mov dword ptr [esp + 0x10], ecx
            mov esi, ecx
            jmp L00426309
            fld dword ptr [edi + 0x3c]
            fsub dword ptr [esp + 0xf0]
            lea edx, [esp + 0xcc]
            lea eax, [esp + 0x108]
            push edx
            push eax
            push esi
            fstp dword ptr [esp + 0x114]
            fld dword ptr [edi + 0x40]
            fsub dword ptr [esp + 0x100]
            fstp dword ptr [esp + 0x118]
            fld dword ptr [edi + 0x44]
            fsub dword ptr [esp + 0x104]
            fstp dword ptr [esp + 0x11c]
            call BrMatrix34TApplyV
            fld dword ptr [edi + 0x3c]
            fsub dword ptr [esp + 0xcc]
            add esp, 0xc
            lea ecx, [esp + 0x9c]
            lea edx, [esp + 0x80]
            lea eax, [esi + 0xc]
            push ecx
            push edx
            fstp dword ptr [esp + 0x88]
            fld dword ptr [edi + 0x40]
            fsub dword ptr [esp + 0xcc]
            push eax
            fstp dword ptr [esp + 0x90]
            fld dword ptr [edi + 0x44]
            fsub dword ptr [esp + 0xd4]
            fstp dword ptr [esp + 0x94]
            call BrMatrix34TApplyV
            mov ecx, dword ptr [esp + 0x20]
            add esp, 0xc
            add esi, 0x18
            mov word ptr [ecx], 1
            mov dword ptr [esp + 0x10], esi
            jmp L00426309
    L004262fa:
            mov edx, 0x676920
            mov ecx, 1
            call PhysicsError
    L00426309:
            mov ecx, dword ptr [esp + 0x14]
            mov edi, dword ptr [edi + 0x34]
            add ecx, 2
            test edi, edi
            mov dword ptr [esp + 0x14], ecx
            jne L00425f8c
    L0042631f:
            mov edx, dword ptr [esp + 0x30]
            mov ebp, dword ptr [esp + 0x19c0]
            lea eax, [esp + 0x1bc]
            mov edi, dword ptr [edx + 0x20]
            mov dword ptr [esp + 0x10], eax
            test edi, edi
            je L0042679b
            lea ecx, [esp + 0x138]
            mov dword ptr [esp + 0x64], ecx
    L0042634b:
            mov edx, dword ptr [esp + 0x2c]
            mov eax, dword ptr [edi]
            cmp eax, 4
            lea ebx, [esp + 0xdbc]
            mov esi, dword ptr [edx + 0x20]
            je L0042642a
            test esi, esi
            je L0042676f
            mov edx, dword ptr [esp + 0x19c4]
            mov eax, 0x28
            sub eax, edx
            mov dword ptr [esp + 0x40], eax
            lea eax, [edx + edx*2]
            shl eax, 5
            add eax, ebp
            mov dword ptr [esp + 0x54], eax
            xor eax, eax
            mov ax, word ptr [ecx]
            mov dword ptr [esp + 0x50], eax
            lea eax, [esp + 0x114]
            mov dword ptr [esp + 0x18], eax
    L0042639e:
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esi]
            xor ebp, ebp
            cmp eax, 4
            mov bp, word ptr [ecx]
            je L004263da
            mov edx, dword ptr [esp + 0x40]
            mov eax, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x54]
            push edx
            mov edx, dword ptr [esp + 0x54]
            push eax
            mov eax, dword ptr [esp + 0x18]
            push ecx
            mov ecx, dword ptr [esp + 0x3c]
            push ebp
            push edx
            mov edx, dword ptr [esp + 0x40]
            push ebx
            push eax
            push esi
            push edi
            call FUN_00427870
            jmp L00426404
    L004263da:
            mov ecx, dword ptr [esp + 0x40]
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x54]
            push ecx
            mov ecx, dword ptr [esp + 0x54]
            push edx
            mov edx, dword ptr [esp + 0x18]
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x3c]
            push ebp
            push edx
            mov edx, dword ptr [esp + 0x48]
            push ebx
            push edi
            push esi
            call FUN_004269c0
    L00426404:
            mov ecx, dword ptr [esp + 0x18]
            mov esi, dword ptr [esi + 0x34]
            mov dword ptr [esp + 0x28], eax
            lea eax, [ebp + ebp*2]
            add ecx, 2
            test esi, esi
            lea ebx, [ebx + eax*8]
            mov dword ptr [esp + 0x18], ecx
            jne L0042639e
            jmp L0042676b
    L0042642a:
            test esi, esi
            je L0042676f
            mov eax, dword ptr [esp + 0x19c4]
            lea eax, [eax + eax*2]
            shl eax, 5
            add eax, ebp
            mov dword ptr [esp + 0x50], eax
            xor eax, eax
            mov ax, word ptr [ecx]
            lea ecx, [esp + 0x114]
            mov dword ptr [esp + 0x98], eax
            mov dword ptr [esp + 0x40], ecx
    L0042645c:
            mov edx, dword ptr [esp + 0x40]
            mov eax, dword ptr [esi]
            xor ebp, ebp
            cmp eax, 4
            mov bp, word ptr [edx]
            mov dword ptr [esp + 0x90], ebp
            je L004264af
            mov edx, dword ptr [esp + 0x19c4]
            mov ecx, dword ptr [esp + 0x28]
            mov eax, 0x28
            sub eax, edx
            mov edx, dword ptr [esp + 0x50]
            push eax
            mov eax, dword ptr [esp + 0x9c]
            push ecx
            mov ecx, dword ptr [esp + 0x18]
            push edx
            mov edx, dword ptr [esp + 0x38]
            push ebp
            push eax
            push ebx
            push ecx
            mov ecx, dword ptr [esp + 0x4c]
            push esi
            push edi
            call FUN_004269c0
            jmp L0042674a
    L004264af:
            mov edx, dword ptr [esp + 0x28]
            lea eax, [esp + 0x14]
            mov dword ptr [esp + 0x54], edx
            push eax
            lea edx, [esp + 0x78]
            lea eax, [ebx + 0xc]
            lea ebp, [esi + 0x38]
            push edx
            push eax
            lea ecx, [edi + 0x38]
            push ebx
            mov edx, ebp
            call FUN_0045d5e0
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFLOAT_0058996c]
            fnstsw ax
            test ah, 0x41
            je L0042673f
            fld dword ptr [edi + 0x38]
            fld dword ptr [esp + 0x74]
            fld dword ptr [esp + 0x78]
            fld dword ptr [esp + 0x7c]
            fxch st(3)
            fchs
            fxch st(2)
            fmul st(0), st(2)
            fld dword ptr [edi + 0x3c]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [edi + 0x40]
            fxch st(5)
            fmul st(0), st(4)
            fld dword ptr [edi + 0x44]
            fxch st(3)
            fstp dword ptr [esp + 0x58]
            fxch st(3)
            fadd dword ptr [esp + 0x58]
            fxch st(1)
            fstp dword ptr [esp + 0x5c]
            fxch st(4)
            fadd dword ptr [esp + 0x5c]
            fxch st(4)
            fstp dword ptr [esp + 0x58]
            fxch st(1)
            fstp dword ptr [esp + 0x60]
            mov ecx, dword ptr [esp + 0x8c]
            lea edx, [esp + 0x74]
            fadd dword ptr [esp + 0x60]
            fxch st(2)
            fstp dword ptr [esp + 0x5c]
            fxch st(1)
            fstp dword ptr [esp + 0x60]
            push ecx
            lea eax, [esp + 0x20]
            push edx
            push eax
            fstp st(0)
            call BrMatrix34ApplyV
            mov ecx, dword ptr [esp + 0x3c]
            add esp, 0xc
            lea eax, [esp + 0x74]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x34]
            add edx, 0x2c
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyV
            fld dword ptr [gFLOAT_0058996c]
            fsub dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x28]
            fmul st(0), st(5)
            fld dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fxch st(4)
            fmul dword ptr [esp + 0x40]
            fxch st(3)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fmul st(0), st(5)
            fxch st(4)
            mov eax, dword ptr [esp + 0xa0]
            add esp, 0xc
            lea edx, [esp + 0x68]
            push eax
            push edx
            fmul st(0), st(5)
            fxch st(3)
            fst dword ptr [esp + 0x3c]
            fadd dword ptr [esp + 0x24]
            fxch st(2)
            fst dword ptr [esp + 0x40]
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fxch st(4)
            fstp dword ptr [esp + 0x28]
            lea ecx, [esp + 0x24]
            fadd dword ptr [esp + 0x28]
            fxch st(2)
            fstp dword ptr [esp + 0x2c]
            fxch st(2)
            fadd dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x70]
            push ecx
            fstp dword ptr [esp + 0x78]
            fstp dword ptr [esp + 0x7c]
            fstp st(0)
            call BrMatrix34TApplyV
            mov edx, dword ptr [esp + 0x38]
            add esp, 0xc
            lea ecx, [esp + 0x68]
            mov eax, dword ptr [edx]
            lea edx, [esp + 0x34]
            add eax, 0x2c
            push eax
            push ecx
            push edx
            call BrMatrix34TApplyV
            fld dword ptr [gFLOAT_0058996c]
            fsub dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(5)
            fstp dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fxch st(3)
            fmul dword ptr [esp + 0x40]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fxch st(5)
            fmul dword ptr [esp + 0x24]
            fxch st(3)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(4)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x40]
            fadd dword ptr [esp + 0x28]
            fxch st(2)
            fst dword ptr [esp + 0x44]
            fadd st(0), st(3)
            fxch st(4)
            fst dword ptr [esp + 0x48]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            add esp, 0xc
            fadd dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x1c]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x2c]
            mov ecx, dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fstp st(2)
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esi + 0x3c]
            fld dword ptr [esi + 0x40]
            fld dword ptr [esi + 0x44]
            fxch st(2)
            fadd st(0), st(5)
            fxch st(1)
            fadd st(0), st(4)
            fxch st(3)
            fstp st(5)
            fxch st(1)
            fadd st(0), st(4)
            fxch st(1)
            fstp dword ptr [esp + 0x80]
            mov edx, dword ptr [esp + 0x28]
            push 0
            fxch st(1)
            fstp dword ptr [esp + 0x88]
            push 0
            push 7
            fstp dword ptr [esp + 0x94]
            push eax
            push ecx
            lea eax, [esp + 0x7c]
            push edx
            push eax
            mov eax, dword ptr [esp + 0x30]
            lea ecx, [esp + 0x9c]
            lea edx, [esp + 0x74]
            fstp st(0)
            push ecx
            mov ecx, dword ptr [esp + 0x70]
            push eax
            fstp st(0)
            call AddObjectObjectForce
            mov dword ptr [esp + 0x54], eax
    L0042673f:
            mov eax, dword ptr [esp + 0x54]
            mov ebp, dword ptr [esp + 0x90]
    L0042674a:
            mov esi, dword ptr [esi + 0x34]
            lea ecx, [ebp + ebp*2]
            mov dword ptr [esp + 0x28], eax
            lea ebx, [ebx + ecx*8]
            mov ecx, dword ptr [esp + 0x40]
            add ecx, 2
            test esi, esi
            mov dword ptr [esp + 0x40], ecx
            jne L0042645c
    L0042676b:
            mov ecx, dword ptr [esp + 0x64]
    L0042676f:
            xor eax, eax
            mov edi, dword ptr [edi + 0x34]
            mov ax, word ptr [ecx]
            mov ebp, dword ptr [esp + 0x19c0]
            add ecx, 2
            lea edx, [eax + eax*2]
            mov eax, dword ptr [esp + 0x10]
            test edi, edi
            lea edx, [eax + edx*8]
            mov dword ptr [esp + 0x64], ecx
            mov dword ptr [esp + 0x10], edx
            jne L0042634b
    L0042679b:
            mov edi, dword ptr [esp + 0x28]
            test edi, edi
            jne L004267b2
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x19ac
            ret 8
    L004267b2:
            mov eax, dword ptr [esp + 0x30]
            mov esi, 1
            cmp edi, esi
            mov ecx, dword ptr [eax + 0x1c0]
            mov edx, dword ptr [eax + 0x1c4]
            mov dword ptr [eax + 0x74], ecx
            mov ecx, dword ptr [eax + 0x1c8]
            mov dword ptr [eax + 0x78], edx
            mov dword ptr [eax + 0x7c], ecx
            mov eax, dword ptr [esp + 0x2c]
            mov edx, dword ptr [eax + 0x1c0]
            mov ecx, dword ptr [eax + 0x1c4]
            mov dword ptr [eax + 0x74], edx
            mov edx, dword ptr [eax + 0x1c8]
            mov dword ptr [eax + 0x78], ecx
            mov dword ptr [eax + 0x7c], edx
            jle L00426866
            mov eax, dword ptr [esp + 0x19c4]
            lea eax, [eax + eax*2]
            shl eax, 5
            mov ebx, dword ptr [eax + ebp + 4]
            lea edx, [eax + ebp]
            lea ecx, [edx + 0x94]
    L00426813:
            mov eax, dword ptr [ecx - 0x30]
            fld dword ptr [ecx - 8]
            cmp eax, ebx
            jne L00426837
            fld dword ptr [edx + 0x2c]
            fld dword ptr [ecx - 4]
            fld dword ptr [edx + 0x30]
            fld dword ptr [edx + 0x34]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            _emit 0xd8
        _emit 0x09
            faddp st(1), st(0)
            jmp L00426851
    L00426837:
            fld dword ptr [edx + 0x38]
            fld dword ptr [ecx - 4]
            fld dword ptr [edx + 0x3c]
            fld dword ptr [edx + 0x40]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            _emit 0xd8
        _emit 0x09
            faddp st(1), st(0)
            fchs
    L00426851:
            fcomp qword ptr [gDouble_00589a08]
            fnstsw ax
            test ah, 1
            jne L00426866
            inc esi
            add ecx, 0x60
            cmp esi, edi
            jl L00426813
    L00426866:
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x19ac
            ret 8
            lea ecx, [ecx]
            _emit 0x99
            _emit 0x5d
            _emit 0x42
            _emit 0x00
            _emit 0x95
            _emit 0x5e
            _emit 0x42
            _emit 0x00
            _emit 0x2c
            _emit 0x5e
            _emit 0x42
            _emit 0x00
            _emit 0x95
            _emit 0x5e
            _emit 0x42
            _emit 0x00
            _emit 0x0b
            _emit 0x5f
            _emit 0x42
            _emit 0x00
            _emit 0x9e
            _emit 0x5f
            _emit 0x42
            _emit 0x00
            _emit 0x6a
            _emit 0x61
            _emit 0x42
            _emit 0x00
            _emit 0x95
            _emit 0x60
            _emit 0x42
            _emit 0x00
            _emit 0x6a
            _emit 0x61
            _emit 0x42
            _emit 0x00
            _emit 0x4d
            _emit 0x62
            _emit 0x42
            _emit 0x00
    }
}
