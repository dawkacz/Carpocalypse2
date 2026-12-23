/* Original assembly of FUN_004b7960. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b7960
void C2_NAKED C2_HOOK_FAKE_THISCALL FUN_004b7960(tPhysics_joint_data* pJoint_data, float pDt) {
    __asm {
            sub esp, 0x54
            push ebx
            mov ebx, ecx
            push ebp
            push esi
            mov ecx, dword ptr [ebx + 0x5c]
            push edi
            cmp ecx, 9
            je L004b833c
            fld dword ptr [esp + 0x68]
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 0x40
            jne L004b833c
            mov esi, dword ptr [ebx + 4]
            mov edi, dword ptr [ebx + 8]
            cmp ecx, 0xb
            jne L004b7cc7
            lea eax, [ebx + 0x2c]
            push esi
            lea ecx, [esp + 0x2c]
            push eax
            lea edx, [esp + 0x3c]
            push ecx
            push edx
            lea edx, [esp + 0x20]
            lea ecx, [esp + 0x2c]
            call FUN_004be550
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            mov ebp, eax
            fadd dword ptr [esi + 0x74]
            test ebp, ebp
            fstp dword ptr [esi + 0x74]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x78]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [esi + 0x7c]
            fstp dword ptr [esi + 0x7c]
            je L004b7b1f
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            lea eax, [esi + 0x1a8]
            lea ecx, [esi + 0x8c]
            push ecx
            lea edx, [esi + 0x68]
            fadd dword ptr [eax]
            push eax
            push edx
            fstp dword ptr [eax]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [esi + 0x1ac]
            fstp dword ptr [esi + 0x1ac]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [esi + 0x1b0]
            fstp dword ptr [esi + 0x1b0]
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x74]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x74]
            fxch st(1)
            fmul dword ptr [esp + 0x74]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            lea eax, [ebp + 0x1a8]
            add esp, 0xc
            lea ecx, [ebp + 0x8c]
            lea edx, [ebp + 0x68]
            fadd dword ptr [eax]
            push ecx
            push eax
            push edx
            fstp dword ptr [eax]
            fld dword ptr [esp + 0x38]
            fadd dword ptr [ebp + 0x1ac]
            fstp dword ptr [ebp + 0x1ac]
            fld dword ptr [esp + 0x3c]
            fadd dword ptr [ebp + 0x1b0]
            fstp dword ptr [ebp + 0x1b0]
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x40]
            fmul dword ptr [esp + 0x74]
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x74]
            fxch st(1)
            fmul dword ptr [esp + 0x74]
            fxch st(2)
            fst dword ptr [esp + 0x40]
            fxch st(1)
            fstp dword ptr [esp + 0x44]
            fxch st(1)
            fstp dword ptr [esp + 0x48]
            fadd dword ptr [ebp + 0x74]
            add esp, 0xc
            fstp dword ptr [ebp + 0x74]
            fld dword ptr [esp + 0x38]
            fadd dword ptr [ebp + 0x78]
            fstp dword ptr [ebp + 0x78]
            fld dword ptr [esp + 0x3c]
            fadd dword ptr [ebp + 0x7c]
            fstp dword ptr [ebp + 0x7c]
    L004b7b1f:
            test edi, edi
            je L004b833c
            add ebx, 0x38
            push edi
            lea eax, [esp + 0x2c]
            push ebx
            lea ecx, [esp + 0x3c]
            push eax
            push ecx
            lea edx, [esp + 0x20]
            lea ecx, [esp + 0x2c]
            call FUN_004be550
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x68]
            fchs
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x68]
            fxch st(2)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            mov esi, eax
            fadd dword ptr [edi + 0x74]
            test esi, esi
            fstp dword ptr [edi + 0x74]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [edi + 0x78]
            fstp dword ptr [edi + 0x78]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [edi + 0x7c]
            fstp dword ptr [edi + 0x7c]
            je L004b833c
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            lea eax, [edi + 0x1a8]
            lea edx, [edi + 0x8c]
            push edx
            lea ecx, [edi + 0x68]
            fadd dword ptr [eax]
            push eax
            push ecx
            fstp dword ptr [eax]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [edi + 0x1ac]
            fstp dword ptr [edi + 0x1ac]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [edi + 0x1b0]
            fstp dword ptr [edi + 0x1b0]
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x74]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x74]
            fxch st(1)
            fmul dword ptr [esp + 0x74]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            lea eax, [esi + 0x1a8]
            add esp, 0xc
            lea edx, [esi + 0x8c]
            lea ecx, [esi + 0x68]
            fadd dword ptr [eax]
            push edx
            push eax
            push ecx
            fstp dword ptr [eax]
            fld dword ptr [esp + 0x38]
            fadd dword ptr [esi + 0x1ac]
            fstp dword ptr [esi + 0x1ac]
            fld dword ptr [esp + 0x3c]
            fadd dword ptr [esi + 0x1b0]
            fstp dword ptr [esi + 0x1b0]
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x40]
            fmul dword ptr [esp + 0x74]
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x74]
            fxch st(1)
            fmul dword ptr [esp + 0x74]
            fxch st(2)
            fst dword ptr [esp + 0x40]
            fxch st(1)
            fstp dword ptr [esp + 0x44]
            fxch st(1)
            fstp dword ptr [esp + 0x48]
            fadd dword ptr [esi + 0x74]
            add esp, 0xc
            fstp dword ptr [esi + 0x74]
            fld dword ptr [esp + 0x38]
            fadd dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x78]
            fld dword ptr [esp + 0x3c]
            fadd dword ptr [esi + 0x7c]
            fstp dword ptr [esi + 0x7c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x54
            ret 4
    L004b7cc7:
            mov eax, dword ptr [esi + 0x1e4]
            test eax, eax
            je L004b7eb4
            lea edx, [ebx + 0x2c]
            push esi
            lea eax, [ebx + 0x14]
            push edx
            push eax
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x28]
            call SetUpForce
            lea ecx, [esp + 0x28]
            lea edx, [esp + 0x34]
            push esi
            push ecx
            push edx
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x28]
            call FUN_004becf0
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            mov ebp, eax
            fadd dword ptr [esi + 0x74]
            fstp dword ptr [esi + 0x74]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x78]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [esi + 0x7c]
            fstp dword ptr [esi + 0x7c]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fadd dword ptr [ebp + 0x74]
            fstp dword ptr [ebp + 0x74]
            fld dword ptr [esp + 0x38]
            fadd dword ptr [ebp + 0x78]
            fstp dword ptr [ebp + 0x78]
            fld dword ptr [esp + 0x3c]
            fadd dword ptr [ebp + 0x7c]
            fstp dword ptr [ebp + 0x7c]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fadd dword ptr [esi + 0x1a8]
            lea eax, [esi + 0x8c]
            lea ecx, [esp + 0x10]
            push eax
            lea edx, [esp + 0x44]
            push ecx
            push edx
            fstp dword ptr [esi + 0x1a8]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [esi + 0x1ac]
            fstp dword ptr [esi + 0x1ac]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [esi + 0x1b0]
            fstp dword ptr [esi + 0x1b0]
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x4c]
            fadd dword ptr [esi + 0x68]
            add esp, 0xc
            lea eax, [ebp + 0x8c]
            lea ecx, [esp + 0x28]
            lea edx, [esp + 0x40]
            push eax
            push ecx
            fstp dword ptr [esi + 0x68]
            fld dword ptr [esp + 0x4c]
            fadd dword ptr [esi + 0x6c]
            push edx
            fstp dword ptr [esi + 0x6c]
            fld dword ptr [esp + 0x54]
            fadd dword ptr [esi + 0x70]
            fstp dword ptr [esi + 0x70]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x74]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x74]
            fxch st(1)
            fmul dword ptr [esp + 0x74]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fadd dword ptr [ebp + 0x1a8]
            fstp dword ptr [ebp + 0x1a8]
            fld dword ptr [esp + 0x38]
            fadd dword ptr [ebp + 0x1ac]
            fstp dword ptr [ebp + 0x1ac]
            fld dword ptr [esp + 0x3c]
            fadd dword ptr [ebp + 0x1b0]
            fstp dword ptr [ebp + 0x1b0]
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x4c]
            fadd dword ptr [ebp + 0x68]
            add esp, 0xc
            fstp dword ptr [ebp + 0x68]
            fld dword ptr [esp + 0x44]
            fadd dword ptr [ebp + 0x6c]
            fstp dword ptr [ebp + 0x6c]
            fld dword ptr [esp + 0x48]
            fadd dword ptr [ebp + 0x70]
            fstp dword ptr [ebp + 0x70]
            jmp L004b7fe9
    L004b7eb4:
            fld dword ptr [ebx + 0x2c]
            fmul dword ptr [esp + 0x68]
            fld dword ptr [esi + 4]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            lea eax, [esi + 0x8c]
            lea ecx, [esp + 0x58]
            fdivr dword ptr [esp + 0x4c]
            push eax
            lea edx, [esp + 0x44]
            push ecx
            push edx
            fld dword ptr [ebx + 0x30]
            fmul dword ptr [esp + 0x74]
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            fld dword ptr [esi + 4]
            fxch st(1)
            fstp dword ptr [esp + 0x5c]
            fdivr dword ptr [esp + 0x5c]
            fld dword ptr [ebx + 0x34]
            fmul dword ptr [esp + 0x74]
            fxch st(1)
            fstp dword ptr [esp + 0x68]
            fld dword ptr [esi + 4]
            fxch st(1)
            fstp dword ptr [esp + 0x60]
            fdivr dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x64]
            fxch st(1)
            fstp dword ptr [esp + 0x6c]
            fadd dword ptr [esi + 0x1a8]
            fstp dword ptr [esi + 0x1a8]
            fld dword ptr [esp + 0x68]
            fadd dword ptr [esi + 0x1ac]
            fstp dword ptr [esi + 0x1ac]
            fld dword ptr [esp + 0x6c]
            fadd dword ptr [esi + 0x1b0]
            fstp dword ptr [esi + 0x1b0]
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x4c]
            fadd dword ptr [esi + 0x68]
            mov eax, dword ptr [esi + 0x19c]
            add esp, 0xc
            test ah, 8
            fstp dword ptr [esi + 0x68]
            fld dword ptr [esp + 0x44]
            fadd dword ptr [esi + 0x6c]
            fstp dword ptr [esi + 0x6c]
            fld dword ptr [esp + 0x48]
            fadd dword ptr [esi + 0x70]
            fstp dword ptr [esi + 0x70]
            jne L004b7fe9
            fld dword ptr [ebx + 0x18]
            fld dword ptr [ebx + 0x1c]
            fld dword ptr [ebx + 0x1c]
            fld dword ptr [ebx + 0x18]
            fld dword ptr [ebx + 0x14]
            fld dword ptr [ebx + 0x14]
            fxch st(5)
            fmul dword ptr [esp + 0x54]
            fxch st(4)
            fmul dword ptr [esp + 0x50]
            fsubp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(3)
            fstp dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(3)
            fmul dword ptr [esp + 0x50]
            fxch st(3)
            fsubp st(2), st(0)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x44]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x48]
            fld dword ptr [esi + 8]
            fdivr dword ptr [esp + 0x40]
            fadd dword ptr [esi + 0x74]
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x10]
            fxch st(2)
            fstp dword ptr [esi + 0x74]
            fdivr dword ptr [esp + 0x44]
            fadd dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x78]
            fdivr dword ptr [esp + 0x48]
            fadd dword ptr [esi + 0x7c]
            fstp dword ptr [esi + 0x7c]
    L004b7fe9:
            test edi, edi
            je L004b833c
            cmp dword ptr [ebx + 0x5c], 0xe
            je L004b833c
            mov eax, dword ptr [edi + 0x1e4]
            test eax, eax
            je L004b8203
            lea eax, [ebx + 0x38]
            push edi
            add ebx, 0x20
            push eax
            push ebx
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x28]
            call SetUpForce
            lea ecx, [esp + 0x28]
            lea edx, [esp + 0x34]
            push edi
            push ecx
            push edx
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x28]
            call FUN_004becf0
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x68]
            fchs
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x68]
            fxch st(2)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            mov esi, eax
            fadd dword ptr [edi + 0x74]
            fstp dword ptr [edi + 0x74]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [edi + 0x78]
            fstp dword ptr [edi + 0x78]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [edi + 0x7c]
            fstp dword ptr [edi + 0x7c]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fadd dword ptr [esi + 0x74]
            fstp dword ptr [esi + 0x74]
            fld dword ptr [esp + 0x38]
            fadd dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x78]
            fld dword ptr [esp + 0x3c]
            fadd dword ptr [esi + 0x7c]
            fstp dword ptr [esi + 0x7c]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x10]
            fadd dword ptr [edi + 0x1a8]
            lea eax, [edi + 0x8c]
            lea ecx, [esp + 0x10]
            push eax
            lea edx, [esp + 0x44]
            push ecx
            push edx
            fstp dword ptr [edi + 0x1a8]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [edi + 0x1ac]
            fstp dword ptr [edi + 0x1ac]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [edi + 0x1b0]
            fstp dword ptr [edi + 0x1b0]
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x4c]
            fadd dword ptr [edi + 0x68]
            add esp, 0xc
            lea eax, [esi + 0x8c]
            lea ecx, [esp + 0x28]
            lea edx, [esp + 0x40]
            push eax
            push ecx
            fstp dword ptr [edi + 0x68]
            fld dword ptr [esp + 0x4c]
            fadd dword ptr [edi + 0x6c]
            push edx
            fstp dword ptr [edi + 0x6c]
            fld dword ptr [esp + 0x54]
            fadd dword ptr [edi + 0x70]
            fstp dword ptr [edi + 0x70]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x74]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x74]
            fxch st(1)
            fmul dword ptr [esp + 0x74]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fadd dword ptr [esi + 0x1a8]
            fstp dword ptr [esi + 0x1a8]
            fld dword ptr [esp + 0x38]
            fadd dword ptr [esi + 0x1ac]
            fstp dword ptr [esi + 0x1ac]
            fld dword ptr [esp + 0x3c]
            fadd dword ptr [esi + 0x1b0]
            fstp dword ptr [esi + 0x1b0]
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x4c]
            fadd dword ptr [esi + 0x68]
            add esp, 0xc
            fstp dword ptr [esi + 0x68]
            fld dword ptr [esp + 0x44]
            fadd dword ptr [esi + 0x6c]
            fstp dword ptr [esi + 0x6c]
            fld dword ptr [esp + 0x48]
            fadd dword ptr [esi + 0x70]
            fstp dword ptr [esi + 0x70]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x54
            ret 4
    L004b8203:
            fld dword ptr [ebx + 0x38]
            fld dword ptr [esp + 0x68]
            fchs
            fxch st(1)
            fmul st(0), st(1)
            fld dword ptr [edi + 4]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            lea eax, [edi + 0x8c]
            lea ecx, [esp + 0x58]
            fdivr dword ptr [esp + 0x4c]
            push eax
            lea edx, [esp + 0x44]
            push ecx
            push edx
            fld dword ptr [ebx + 0x3c]
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            fld dword ptr [edi + 4]
            fxch st(1)
            fstp dword ptr [esp + 0x5c]
            fdivr dword ptr [esp + 0x5c]
            fld dword ptr [ebx + 0x40]
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x68]
            fld dword ptr [edi + 4]
            fxch st(1)
            fstp dword ptr [esp + 0x60]
            fdivr dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x64]
            fxch st(1)
            fstp dword ptr [esp + 0x6c]
            fadd dword ptr [edi + 0x1a8]
            fstp dword ptr [edi + 0x1a8]
            fstp st(0)
            fld dword ptr [esp + 0x68]
            fadd dword ptr [edi + 0x1ac]
            fstp dword ptr [edi + 0x1ac]
            fld dword ptr [esp + 0x6c]
            fadd dword ptr [edi + 0x1b0]
            fstp dword ptr [edi + 0x1b0]
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x4c]
            fadd dword ptr [edi + 0x68]
            mov eax, dword ptr [edi + 0x19c]
            add esp, 0xc
            test ah, 8
            fstp dword ptr [edi + 0x68]
            fld dword ptr [esp + 0x44]
            fadd dword ptr [edi + 0x6c]
            fstp dword ptr [edi + 0x6c]
            fld dword ptr [esp + 0x48]
            fadd dword ptr [edi + 0x70]
            fstp dword ptr [edi + 0x70]
            jne L004b833c
            fld dword ptr [ebx + 0x24]
            fld dword ptr [ebx + 0x28]
            fld dword ptr [ebx + 0x28]
            fld dword ptr [ebx + 0x24]
            fld dword ptr [ebx + 0x20]
            fld dword ptr [ebx + 0x20]
            fxch st(5)
            fmul dword ptr [esp + 0x54]
            fxch st(4)
            fmul dword ptr [esp + 0x50]
            fsubp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(3)
            fstp dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(3)
            fmul dword ptr [esp + 0x50]
            fxch st(3)
            fsubp st(2), st(0)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x44]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x48]
            fld dword ptr [edi + 8]
            fdivr dword ptr [esp + 0x40]
            fadd dword ptr [edi + 0x74]
            fld dword ptr [edi + 0xc]
            fld dword ptr [edi + 0x10]
            fxch st(2)
            fstp dword ptr [edi + 0x74]
            fdivr dword ptr [esp + 0x44]
            fadd dword ptr [edi + 0x78]
            fstp dword ptr [edi + 0x78]
            fdivr dword ptr [esp + 0x48]
            fadd dword ptr [edi + 0x7c]
            fstp dword ptr [edi + 0x7c]
    L004b833c:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x54
            ret 4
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
