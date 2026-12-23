/* Original assembly of FUN_004b8350. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b8350
int C2_NAKED C2_HOOK_FASTCALL FUN_004b8350(tPhysics_object* pObject, tCollision_contact* pContacts) {
    __asm {
    L004b8350:
            sub esp, 0x5c
            push ebx
            push ebp
            push esi
            mov esi, ecx
            xor ecx, ecx
            xor ebx, ebx
            mov eax, dword ptr [esi + 0x188]
            push edi
            cmp eax, ecx
            mov edi, edx
            je L004b8a6b
            mov edx, dword ptr [eax]
            cmp edx, ecx
            je L004b8a6b
            test dword ptr [esi + 0x19c], 0x400
            jne L004b8a6b
            mov ebx, dword ptr [esi + 0x230]
            cmp edx, 4
            je L004b83e4
            mov eax, 3
            lea ebp, [esp + 0x18]
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x10], eax
    L004b83a3:
            lea eax, [esp + 0x18]
            mov dword ptr [esp + 0x18], 0
            push eax
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x24], 0
            push edi
            mov edx, ebx
            mov ecx, esi
            mov dword ptr [ebp], 0x3f800000
            call CreateJointForce
            add edi, 0x60
            add ebp, 4
            mov eax, dword ptr [esp + 0x14]
            dec eax
            mov dword ptr [esp + 0x14], eax
            jne L004b83a3
            jmp L004b8414
    L004b83e4:
            add eax, 0x20
            mov edx, ebx
            push eax
            push edi
            mov ecx, esi
            call CreateJointForce
            mov ecx, dword ptr [esi + 0x188]
            add edi, 0x60
            add ecx, 0x2c
            mov edx, ebx
            push ecx
            push edi
            mov ecx, esi
            call CreateJointForce
            add edi, 0x60
            mov dword ptr [esp + 0x10], 2
    L004b8414:
            mov edx, dword ptr [esi + 0x188]
            mov eax, dword ptr [edx]
            dec eax
            cmp eax, 3
            ja L004b8a59
            jmp dword ptr [eax*4 + 0x4b8c10]
            mov ebp, dword ptr [esi + 0x230]
            mov ecx, 0xd0
            call GetPhysicsScratchPointer
            mov ecx, 0xd0
            mov dword ptr [esp + 0x14], eax
            call IncreasePhysicsScratchPointer
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [esi + 0x1e4], eax
            add eax, 0x68
            mov dword ptr [ebp + 0x1e4], eax
            mov eax, dword ptr [esi + 0x1e4]
            mov dword ptr [eax], 0
            mov ecx, dword ptr [esi + 0x1e4]
            mov dword ptr [ecx + 4], ebp
            mov edx, dword ptr [ebp + 0x1e4]
            mov dword ptr [edx], 0
            mov eax, dword ptr [ebp + 0x1e4]
            lea ebp, [esi + 0x8c]
            mov dword ptr [eax + 4], esi
            mov ecx, dword ptr [esi + 0x1e4]
            lea eax, [esp + 0x3c]
            push ebp
            mov edx, dword ptr [ecx + 4]
            push eax
            mov dword ptr [esp + 0x1c], edx
            call BrMatrix34LPInverse
            mov edx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esi + 0x1e4]
            add esp, 8
            lea ecx, [esp + 0x3c]
            add edx, 0x8c
            add eax, 0x38
            push ecx
            push edx
            push eax
            call BrMatrix34Mul
            mov edx, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esi + 0x1e4]
            add esp, 0xc
            add ecx, 0x38
            mov eax, dword ptr [edx + 0x1e4]
            add eax, 0x38
            push ecx
            push eax
            call BrMatrix34LPInverse
            mov ecx, dword ptr [esi + 0x1e4]
            mov edx, dword ptr [esp + 0x1c]
            add esp, 8
            mov dword ptr [ecx], 1
            mov eax, dword ptr [edx + 0x1e4]
            mov ecx, esi
            mov dword ptr [eax], 1
            call FUN_004b8cf0
            mov eax, dword ptr [esi + 0x188]
            lea ecx, [ebx + 0x8c]
            push ecx
            lea edx, [esp + 0x1c]
            fld dword ptr [eax + 0x48]
            fmul dword ptr [ebx + 0x78]
            fld dword ptr [ebx + 0x74]
            fmul dword ptr [eax + 0x44]
            faddp st(1), st(0)
            fld dword ptr [eax + 0x4c]
            fmul dword ptr [ebx + 0x7c]
            lea ecx, [esp + 0x28]
            faddp st(1), st(0)
            fld dword ptr [eax + 0x44]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x48]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x4c]
            fmul st(0), st(1)
            push edx
            push ecx
            fstp dword ptr [esp + 0x2c]
            fstp st(0)
            fld dword ptr [ebx + 0x74]
            fsub dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [ebx + 0x78]
            fsub dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [ebx + 0x7c]
            fsub dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x2c]
            call BrMatrix34ApplyV
            add esp, 0xc
            lea edx, [esp + 0x24]
            lea eax, [esp + 0x18]
            push ebp
            push edx
            push eax
            call BrMatrix34TApplyV
            mov eax, dword ptr [esi + 0x188]
            add esp, 0xc
            fld dword ptr [esi + 0x74]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x40]
            fld dword ptr [eax + 0x3c]
            fxch st(2)
            fmulp st(3), st(0)
            lea ecx, [ebx + 0x8c]
            lea edx, [esp + 0x24]
            fmul dword ptr [esi + 0x7c]
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x78]
            fld dword ptr [eax + 0x38]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul st(0), st(3)
            push ecx
            fstp dword ptr [esi + 0x74]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(3)
            fxch st(1)
            fadd dword ptr [esi + 0x74]
            fxch st(1)
            fstp dword ptr [esi + 0x78]
            fld dword ptr [eax + 0x40]
            fxch st(2)
            fadd dword ptr [esi + 0x78]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esi + 0x74]
            fxch st(1)
            fstp dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x7c]
            fstp st(0)
            fld dword ptr [esp + 0x24]
            fadd dword ptr [esi + 0x7c]
            fstp dword ptr [esi + 0x7c]
            fld dword ptr [eax + 0x14]
            fsub dword ptr [ebx + 0x14]
            lea ecx, [esp + 0x1c]
            push edx
            push ecx
            fstp dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x18]
            fsub dword ptr [ebx + 0x18]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x1c]
            fsub dword ptr [ebx + 0x1c]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [ebx + 0x7c]
            fld dword ptr [ebx + 0x78]
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x30]
            fld dword ptr [ebx + 0x74]
            fld dword ptr [ebx + 0x7c]
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x34]
            fld dword ptr [ebx + 0x78]
            fld dword ptr [ebx + 0x74]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x38]
            call BrMatrix34ApplyV
            fld dword ptr [ebx + 0x68]
            fadd dword ptr [esp + 0x24]
            add esp, 0xc
            lea edx, [esp + 0x18]
            lea eax, [esp + 0x30]
            push ebp
            push edx
            fstp dword ptr [esp + 0x20]
            fld dword ptr [ebx + 0x6c]
            fadd dword ptr [esp + 0x24]
            push eax
            fstp dword ptr [esp + 0x28]
            fld dword ptr [ebx + 0x70]
            fadd dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x2c]
            call BrMatrix34TApplyV
            mov eax, dword ptr [esi + 0x188]
            add esp, 0xc
            fld dword ptr [eax + 8]
            fsub dword ptr [esi + 0x14]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0xc]
            fsub dword ptr [esi + 0x18]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x10]
            fsub dword ptr [esi + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            lea ecx, [esi + 0x1a8]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fsubp st(2), st(0)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x30]
            fxch st(1)
            fsubp st(2), st(0)
            fsub dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x34]
            fsub dword ptr [esp + 0x28]
            fxch st(2)
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x38]
            fsub dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esi + 0x1b0]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fld dword ptr [eax + 0x40]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            faddp st(1), st(0)
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x3c]
            fmul dword ptr [esp + 0x34]
            faddp st(2), st(0)
            fld dword ptr [esi + 0x1ac]
            fxch st(4)
            fmulp st(5), st(0)
            fld dword ptr [eax + 0x3c]
            fxch st(1)
            fmulp st(3), st(0)
            fxch st(2)
            faddp st(4), st(0)
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [eax + 0x38]
            fxch st(2)
            faddp st(3), st(0)
            fxch st(2)
            fsubp st(2), st(0)
            push ebp
            lea edx, [esi + 0x68]
            push ecx
            push edx
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x40]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x2c]
            fstp st(0)
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            _emit 0xd8
        _emit 0x01
            fxch st(1)
            fadd dword ptr [esi + 0x1ac]
            fxch st(2)
            fadd dword ptr [esi + 0x1b0]
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fxch st(1)
            fstp dword ptr [esi + 0x1ac]
            fstp dword ptr [esi + 0x1b0]
            call BrMatrix34ApplyV
            add esp, 0xc
            jmp L004b8a65
            mov dword ptr [edi], 0
            mov dword ptr [edi + 4], esi
            mov dword ptr [edi + 8], ebx
            mov eax, dword ptr [esi + 0x188]
            lea ebp, [esi + 0x8c]
            fld dword ptr [eax + 8]
            fsub dword ptr [esi + 0x14]
            push ebp
            fstp dword ptr [edi + 0x14]
            mov ecx, dword ptr [esi + 0x188]
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [esi + 0x18]
            fstp dword ptr [edi + 0x18]
            mov edx, dword ptr [esi + 0x188]
            fld dword ptr [edx + 0x10]
            fsub dword ptr [esi + 0x1c]
            fstp dword ptr [edi + 0x1c]
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [eax + 0x14]
            fsub dword ptr [ebx + 0x14]
            lea eax, [edi + 0x2c]
            push eax
            fstp dword ptr [edi + 0x20]
            mov ecx, dword ptr [esi + 0x188]
            fld dword ptr [ecx + 0x18]
            fsub dword ptr [ebx + 0x18]
            fstp dword ptr [edi + 0x24]
            mov edx, dword ptr [esi + 0x188]
            fld dword ptr [edx + 0x1c]
            fsub dword ptr [ebx + 0x1c]
            fstp dword ptr [edi + 0x28]
            mov ecx, dword ptr [esi + 0x188]
            mov edx, dword ptr [ecx + 0x20]
            mov dword ptr [eax], edx
            mov ecx, dword ptr [esi + 0x188]
            lea eax, [esp + 0x20]
            mov edx, dword ptr [ecx + 0x24]
            push eax
            mov dword ptr [edi + 0x30], edx
            mov ecx, dword ptr [esi + 0x188]
            mov edx, dword ptr [ecx + 0x28]
            mov dword ptr [edi + 0x34], edx
            call BrMatrix34ApplyV
            add esp, 0xc
            lea eax, [ebx + 0x8c]
            lea ecx, [esp + 0x18]
            lea edx, [edi + 0x38]
            push eax
            push ecx
            push edx
            mov dword ptr [esp + 0x20], eax
            call BrMatrix34TApplyV
            add esp, 0xc
            mov dword ptr [edi + 0x5c], 0xb
            add edi, 0x60
            mov dword ptr [edi], 0
            mov dword ptr [edi + 4], esi
            mov dword ptr [edi + 8], ebx
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [eax + 8]
            fsub dword ptr [esi + 0x14]
            fstp dword ptr [edi + 0x14]
            mov ecx, dword ptr [esi + 0x188]
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [esi + 0x18]
            fstp dword ptr [edi + 0x18]
            mov edx, dword ptr [esi + 0x188]
            fld dword ptr [edx + 0x10]
            fsub dword ptr [esi + 0x1c]
            fstp dword ptr [edi + 0x1c]
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [eax + 0x14]
            fsub dword ptr [ebx + 0x14]
            fstp dword ptr [edi + 0x20]
            mov ecx, dword ptr [esi + 0x188]
            fld dword ptr [ecx + 0x18]
            fsub dword ptr [ebx + 0x18]
            fstp dword ptr [edi + 0x24]
            mov edx, dword ptr [esi + 0x188]
            fld dword ptr [edx + 0x1c]
            fsub dword ptr [ebx + 0x1c]
            fstp dword ptr [edi + 0x28]
            mov ecx, dword ptr [esi + 0x188]
            lea eax, [edi + 0x2c]
            push ebp
            push eax
            mov edx, dword ptr [ecx + 0x2c]
            mov dword ptr [eax], edx
            mov ecx, dword ptr [esi + 0x188]
            lea eax, [esp + 0x20]
            mov edx, dword ptr [ecx + 0x30]
            push eax
            mov dword ptr [edi + 0x30], edx
            mov ecx, dword ptr [esi + 0x188]
            mov edx, dword ptr [ecx + 0x34]
            mov dword ptr [edi + 0x34], edx
            call BrMatrix34ApplyV
            mov ecx, dword ptr [esp + 0x20]
            add esp, 0xc
            lea edx, [esp + 0x18]
            lea eax, [edi + 0x38]
            push ecx
            push edx
            push eax
            call BrMatrix34TApplyV
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [edi + 0x5c], 0xb
            add esp, 0xc
            add edi, 0x60
            add eax, 2
            mov dword ptr [esp + 0x10], eax
            jmp L004b8a65
            mov dword ptr [edi], 0
            mov dword ptr [edi + 4], esi
            mov dword ptr [edi + 8], ebx
            mov ecx, dword ptr [esi + 0x188]
            fld dword ptr [ecx + 8]
            fsub dword ptr [esi + 0x14]
            fstp dword ptr [edi + 0x14]
            mov edx, dword ptr [esi + 0x188]
            fld dword ptr [edx + 0xc]
            fsub dword ptr [esi + 0x18]
            fstp dword ptr [edi + 0x18]
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [eax + 0x10]
            fsub dword ptr [esi + 0x1c]
            fstp dword ptr [edi + 0x1c]
            mov ecx, dword ptr [esi + 0x188]
            fld dword ptr [ecx + 0x14]
            fsub dword ptr [ebx + 0x14]
            fstp dword ptr [edi + 0x20]
            mov edx, dword ptr [esi + 0x188]
            fld dword ptr [edx + 0x18]
            fsub dword ptr [ebx + 0x18]
            fstp dword ptr [edi + 0x24]
            mov eax, dword ptr [esi + 0x188]
            fld dword ptr [eax + 0x1c]
            fsub dword ptr [ebx + 0x1c]
            lea eax, [edi + 0x2c]
            fstp dword ptr [edi + 0x28]
            mov ecx, dword ptr [esi + 0x188]
            mov edx, dword ptr [ecx + 0x20]
            mov dword ptr [eax], edx
            mov ecx, dword ptr [esi + 0x188]
            mov edx, dword ptr [ecx + 0x24]
            mov dword ptr [edi + 0x30], edx
            mov ecx, dword ptr [esi + 0x188]
            mov edx, dword ptr [ecx + 0x28]
            lea ecx, [esi + 0x8c]
            mov dword ptr [edi + 0x34], edx
            push ecx
            lea edx, [esp + 0x1c]
            push eax
            push edx
            call BrMatrix34ApplyV
            add esp, 0xc
            add ebx, 0x8c
            lea eax, [esp + 0x18]
            lea ecx, [edi + 0x38]
            push ebx
            push eax
            push ecx
            call BrMatrix34TApplyV
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [edi + 0x5c], 0xb
            add esp, 0xc
            add edi, 0x60
            inc eax
            mov dword ptr [esp + 0x10], eax
            jmp L004b8a65
    L004b8a59:
            xor edx, edx
            mov ecx, 5
            call PhysicsError
    L004b8a65:
            mov ebx, dword ptr [esp + 0x10]
            xor ecx, ecx
    L004b8a6b:
            mov eax, dword ptr [esi + 0x18c]
            cmp eax, ecx
            je L004b8bdc
            cmp dword ptr [eax], 5
            jne L004b8af0
            mov dword ptr [edi], ecx
            mov dword ptr [edi + 4], esi
            mov dword ptr [edi + 8], ecx
            mov dword ptr [edi + 0xc], ecx
            mov edx, dword ptr [esi + 0x18c]
            add edi, 0x60
            inc ebx
            mov eax, dword ptr [edx + 0x20]
            mov dword ptr [edi - 0x34], eax
            mov edx, dword ptr [esi + 0x18c]
            mov eax, dword ptr [edx + 0x24]
            mov dword ptr [edi - 0x30], eax
            mov edx, dword ptr [esi + 0x18c]
            mov eax, dword ptr [edx + 0x28]
            mov edx, 0xa
            mov dword ptr [edi - 0x2c], eax
            mov dword ptr [edi - 4], edx
            mov dword ptr [edi], ecx
            mov dword ptr [edi + 4], esi
            mov dword ptr [edi + 8], ecx
            mov dword ptr [edi + 0xc], ecx
            mov eax, dword ptr [esi + 0x18c]
            mov eax, dword ptr [eax + 0x2c]
            mov dword ptr [edi + 0x2c], eax
            mov eax, dword ptr [esi + 0x18c]
            mov eax, dword ptr [eax + 0x30]
            mov dword ptr [edi + 0x30], eax
            mov eax, dword ptr [esi + 0x18c]
            mov eax, dword ptr [eax + 0x34]
            mov dword ptr [edi + 0x5c], edx
            mov dword ptr [edi + 0x34], eax
            jmp L004b8bd8
    L004b8af0:
            mov eax, 0x2c
            add ebx, 3
            mov edx, 0xa
    L004b8afd:
            mov dword ptr [edi], ecx
            mov dword ptr [edi + 4], esi
            mov dword ptr [edi + 8], ecx
            mov dword ptr [edi + 0xc], ecx
            mov ebp, dword ptr [esi + 0x18c]
            add eax, 4
            add edi, 0x60
            cmp eax, 0x38
            fld dword ptr [ebp + 8]
            fsub dword ptr [esi + 0x14]
            fstp dword ptr [edi - 0x4c]
            mov ebp, dword ptr [esi + 0x18c]
            fld dword ptr [ebp + 0xc]
            fsub dword ptr [esi + 0x18]
            fstp dword ptr [edi - 0x48]
            mov ebp, dword ptr [esi + 0x18c]
            fld dword ptr [ebp + 0x10]
            fsub dword ptr [esi + 0x1c]
            fstp dword ptr [edi - 0x44]
            mov dword ptr [edi - 0x34], ecx
            mov dword ptr [edi - 0x30], ecx
            mov dword ptr [edi - 0x2c], ecx
            mov dword ptr [edi + eax - 0x64], 0x3f800000
            mov dword ptr [edi - 4], edx
            jl L004b8afd
            mov edx, dword ptr [esi + 0x18c]
            mov eax, dword ptr [edx]
            dec eax
            je L004b8bdc
            dec eax
            je L004b8b75
            dec eax
            je L004b8bdc
            xor edx, edx
            mov ecx, 5
            call PhysicsError
            xor ecx, ecx
            jmp L004b8bdc
    L004b8b75:
            mov dword ptr [edi], ecx
            mov dword ptr [edi + 4], esi
            mov dword ptr [edi + 8], ecx
            mov dword ptr [edi + 0xc], ecx
            mov eax, dword ptr [esi + 0x18c]
            fld dword ptr [eax + 8]
            fsub dword ptr [esi + 0x14]
            fstp dword ptr [edi + 0x14]
            mov edx, dword ptr [esi + 0x18c]
            fld dword ptr [edx + 0xc]
            fsub dword ptr [esi + 0x18]
            fstp dword ptr [edi + 0x18]
            mov eax, dword ptr [esi + 0x18c]
            fld dword ptr [eax + 0x10]
            fsub dword ptr [esi + 0x1c]
            fstp dword ptr [edi + 0x1c]
            mov edx, dword ptr [esi + 0x18c]
            mov eax, dword ptr [edx + 0x20]
            mov dword ptr [edi + 0x2c], eax
            mov edx, dword ptr [esi + 0x18c]
            mov eax, dword ptr [edx + 0x24]
            mov dword ptr [edi + 0x30], eax
            mov edx, dword ptr [esi + 0x18c]
            mov eax, dword ptr [edx + 0x28]
            mov dword ptr [edi + 0x34], eax
            mov dword ptr [edi + 0x5c], 0xb
    L004b8bd8:
            add edi, 0x60
            inc ebx
    L004b8bdc:
            mov esi, dword ptr [esi + 0x224]
            cmp esi, ecx
            je L004b8c03
    L004b8be6:
            mov edx, edi
            mov ecx, esi
            call L004b8350
            mov esi, dword ptr [esi + 0x220]
            lea ecx, [eax + eax*2]
            shl ecx, 5
            add ebx, eax
            add edi, ecx
            test esi, esi
            jne L004b8be6
    L004b8c03:
            pop edi
            pop esi
            mov eax, ebx
            pop ebp
            pop ebx
            add esp, 0x5c
            ret
            lea ecx, [ecx]
            _emit 0xf9
            _emit 0x87
            _emit 0x4b
            _emit 0x00
            _emit 0x8b
            _emit 0x89
            _emit 0x4b
            _emit 0x00
            _emit 0x65
            _emit 0x8a
            _emit 0x4b
            _emit 0x00
            _emit 0x2d
            _emit 0x84
            _emit 0x4b
            _emit 0x00
    }
}
