/* Original assembly of FUN_004b9230. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b9230
void C2_NAKED C2_HOOK_FAKE_THISCALL FUN_004b9230(tPhysics_object* pObject, tPhysics_object** ppChanged_object, float pDelta_time) {
    __asm {
    L004b9230:
            sub esp, 0x8c
            push ebx
            push ebp
            push esi
            mov esi, ecx
            mov ebx, edx
            push edi
            mov eax, dword ptr [esi + 0x188]
            mov dword ptr [esp + 0x1c], ebx
            test eax, eax
            je L004b957d
            cmp dword ptr [eax], 0
            je L004b957d
            mov edi, dword ptr [esi + 0x230]
            test edi, edi
            jne L004b9272
            mov edx, 0x676920
            mov ecx, 0xb
            call PhysicsError
    L004b9272:
            mov eax, dword ptr [esi + 0x19c]
            test ah, 4
            je L004b939d
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [esi]
            add eax, 0x2c
            lea ebp, [esi + 0x1e8]
            push eax
            add ecx, 0x2c
            push ebp
            push ecx
            call BrMatrix34Mul
            add esp, 0xc
            lea edx, [edi + 0x1c0]
            lea ebx, [esi + 0x74]
            push ebp
            push edx
            push ebx
            call BrMatrix34TApplyV
            mov eax, dword ptr [ebx]
            mov ebx, dword ptr [esi + 0x78]
            add esp, 0xc
            mov dword ptr [esi + 0x1c0], eax
            mov eax, dword ptr [esi + 0x7c]
            lea edx, [edi + 0x14]
            push ebp
            lea ecx, [esp + 0x14]
            mov dword ptr [esi + 0x1c4], ebx
            mov dword ptr [esi + 0x1c8], eax
            call DrMatrix34ApplyLPInverse
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0x18]
            fld dword ptr [esi + 0x1c]
            fxch st(2)
            fsub dword ptr [esp + 0x10]
            fxch st(1)
            fsub dword ptr [esp + 0x14]
            fxch st(2)
            fsub dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x7c]
            fxch st(4)
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esi + 0x74]
            fxch st(5)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x74]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x78]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fsubp st(1), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            lea ebp, [esi + 0x8c]
            lea ebx, [esi + 0x68]
            fsubp st(1), st(0)
            lea ecx, [esp + 0x20]
            push ebp
            push ecx
            push ebx
            fstp dword ptr [esp + 0x34]
            call BrMatrix34ApplyV
            fld dword ptr [edi + 0x68]
            _emit 0xd8
        _emit 0x03
            add esp, 0xc
            lea edx, [esi + 0x1a8]
            push ebp
            push ebx
            _emit 0xd9
        _emit 0x1b
            fld dword ptr [edi + 0x6c]
            fadd dword ptr [esi + 0x6c]
            push edx
            fstp dword ptr [esi + 0x6c]
            fld dword ptr [edi + 0x70]
            fadd dword ptr [esi + 0x70]
            fstp dword ptr [esi + 0x70]
            call BrMatrix34TApplyV
            mov ebx, dword ptr [esp + 0x28]
            add esp, 0xc
            jmp L004b95f8
    L004b939d:
            mov eax, dword ptr [esi + 0x188]
            mov eax, dword ptr [eax]
            dec eax
            cmp eax, 3
            ja L004b94ed
            jmp dword ptr [eax*4 + 0x4b9638]
            lea eax, [edi + 0x8c]
            lea ecx, [edi + 0x1c0]
            push eax
            lea edx, [esp + 0x14]
            push ecx
            push edx
            call BrMatrix34ApplyV
            add esp, 0xc
            lea ebp, [esi + 0x8c]
            lea eax, [esp + 0x10]
            lea ecx, [esp + 0x30]
            push ebp
            push eax
            push ecx
            call BrMatrix34TApplyV
            fld dword ptr [esi + 0x74]
            fsub dword ptr [esp + 0x3c]
            mov eax, dword ptr [esi + 0x188]
            lea ebx, [esi + 0x74]
            add esp, 0xc
            lea edx, [esp + 0x3c]
            fmul dword ptr [eax + 0x38]
            fld dword ptr [esi + 0x78]
            fsub dword ptr [esp + 0x34]
            fmul dword ptr [eax + 0x3c]
            faddp st(1), st(0)
            fld dword ptr [esi + 0x7c]
            fsub dword ptr [esp + 0x38]
            fmul dword ptr [eax + 0x40]
            lea eax, [edi + 0x8c]
            push eax
            push edx
            faddp st(1), st(0)
            fmul dword ptr [esp + 0xa8]
            fstp dword ptr [esp + 0x34]
            call BrMatrix34LPInverse
            add esp, 8
            lea eax, [esp + 0x3c]
            lea ecx, [esp + 0x6c]
            push eax
            push ebp
            push ecx
            call BrMatrix34Mul
            mov edx, dword ptr [edi]
            mov ecx, dword ptr [esi]
            add esp, 0xc
            add edx, 0x2c
            lea eax, [esp + 0x6c]
            add ecx, 0x2c
            push edx
            push eax
            push ecx
            call BrMatrix34Mul
            fld dword ptr [esp + 0x38]
            mov edx, dword ptr [esi + 0x188]
            add esp, 0xc
            fmul qword ptr [gDOUBLE_0058a770]
            add edx, 0x38
            push edx
            call _ftol
            push eax
            mov eax, dword ptr [esi]
            add eax, 0x2c
            push eax
            call BrMatrix34PreRotate
            mov ecx, dword ptr [ebx]
            mov edx, dword ptr [esi + 0x78]
            mov eax, dword ptr [esi + 0x7c]
            add esp, 0xc
            mov dword ptr [esi + 0x1c0], ecx
            mov dword ptr [esi + 0x1c4], edx
            mov dword ptr [esi + 0x1c8], eax
            push ebp
            lea ecx, [esp + 0x14]
            push ebx
            push ecx
            call BrMatrix34ApplyV
            mov edx, dword ptr [esi]
            add esp, 0xc
            add edx, 0x2c
            lea eax, [esp + 0x10]
            push edx
            push eax
            push ebx
            call BrMatrix34TApplyV
            mov ebx, dword ptr [esp + 0x28]
            add esp, 0xc
            jmp L004b94f9
            mov ecx, dword ptr [esp + 0xa0]
            push ecx
            mov ecx, esi
            call RotateObject
            jmp L004b94f9
            mov edx, dword ptr [esp + 0xa0]
            mov ecx, esi
            push edx
            call RotateObject
            jmp L004b94f9
    L004b94ed:
            xor edx, edx
            mov ecx, 5
            call PhysicsError
    L004b94f9:
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esi + 0x188]
            add eax, 0x2c
            add ecx, 8
            push eax
            lea edx, [esp + 0x14]
            push ecx
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [esi + 0x188]
            add esp, 0xc
            add eax, 0x2c
            add ecx, 0x14
            lea edx, [esp + 0x20]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x2c]
            fsub dword ptr [esp + 0x1c]
            mov eax, dword ptr [esi]
            add esp, 0xc
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x24]
            fsub dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x28]
            fsub dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x10]
            fadd dword ptr [eax + 0x50]
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi]
            fld dword ptr [esp + 0x14]
            fadd dword ptr [eax + 0x54]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [esi]
            fld dword ptr [esp + 0x18]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            jmp L004b95f8
    L004b957d:
            mov eax, dword ptr [esi + 0x18c]
            test eax, eax
            je L004b95a5
            cmp dword ptr [eax], 0
            je L004b95a5
            mov edi, dword ptr [esp + 0xa0]
            mov ecx, esi
            push edi
            call RotateObject
            mov ecx, esi
            push edi
            call FUN_004b8fe0
            jmp L004b95f8
    L004b95a5:
            fld dword ptr [esi + 0x68]
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esp + 0xa0]
            fmul dword ptr [esp + 0xa0]
            fld dword ptr [esi + 0x6c]
            fxch st(1)
            fadd dword ptr [eax + 0x50]
            fld dword ptr [esi + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0xa0]
            fxch st(1)
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi]
            push ecx
            fxch st(1)
            fxch st(1)
            fadd dword ptr [eax + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0xa4]
            fxch st(1)
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [esi]
            mov ecx, esi
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            call RotateObject
    L004b95f8:
            mov edi, dword ptr [esi + 0x224]
            test edi, edi
            je L004b961d
            mov ebp, dword ptr [esp + 0xa0]
    L004b9609:
            mov edx, ebx
            push ebp
            mov ecx, edi
            call L004b9230
            mov edi, dword ptr [edi + 0x220]
            test edi, edi
            jne L004b9609
    L004b961d:
            mov eax, dword ptr [esi + 0x18c]
            test eax, eax
            je L004b9629
            mov dword ptr [ebx], esi
    L004b9629:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x8c
            ret 4
            mov edi, edi
            _emit 0xb6
            _emit 0x93
            _emit 0x4b
            _emit 0x00
            _emit 0xcb
            _emit 0x94
            _emit 0x4b
            _emit 0x00
            _emit 0xdc
            _emit 0x94
            _emit 0x4b
            _emit 0x00
            _emit 0xb6
            _emit 0x93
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
    }
}
