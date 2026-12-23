/* Original assembly of RotateObjectFirstOrder. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c0ac0
void C2_NAKED C2_HOOK_FASTCALL RotateObjectFirstOrder(void* pContact, tWorld_callbacks* pWorld_callbacks) {
    __asm {
            sub esp, 0x94
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov ebp, edx
            mov ebx, dword ptr [edi + 8]
            mov esi, dword ptr [edi + 4]
            test ebx, ebx
            je L004c11e9
            cmp dword ptr [edi + 0x5c], 0xe
            je L004c11e9
            mov dl, byte ptr [esi + 0x1dd]
            mov al, 2
            fld dword ptr [edi]
            or dl, al
            mov byte ptr [esi + 0x1dd], dl
            mov cl, byte ptr [ebx + 0x1dd]
            or cl, al
            mov byte ptr [ebx + 0x1dd], cl
            fld dword ptr [esi + 0x78]
            fld dword ptr [edi + 0x1c]
            fld dword ptr [esi + 0x78]
            fxch st(3)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [edi + 0x18]
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [esi + 0x7c]
            fxch st(1)
            fmul dword ptr [esi + 0x7c]
            fsubp st(2), st(0)
            fld dword ptr [edi + 0x14]
            fxch st(2)
            fadd dword ptr [esi + 0x1a8]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esi + 0x74]
            fld dword ptr [edi + 0x18]
            fxch st(2)
            fmulp st(3), st(0)
            fld dword ptr [esi + 0x74]
            fxch st(1)
            fmul dword ptr [edi + 0x1c]
            fsubp st(3), st(0)
            fld dword ptr [ebx + 0x78]
            fxch st(3)
            fadd dword ptr [esi + 0x1ac]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [edi + 0x14]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(3)
            fmulp st(3), st(0)
            fld dword ptr [edi + 0x28]
            fld dword ptr [ebx + 0x7c]
            fxch st(4)
            fsubp st(2), st(0)
            fld dword ptr [edi + 0x24]
            fxch st(2)
            fadd dword ptr [esi + 0x1b0]
            fstp dword ptr [esp + 0x3c]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            lea eax, [esp + 0x74]
            lea ecx, [esp + 0x14]
            fstp dword ptr [esp + 0x74]
            fld dword ptr [ebx + 0x7c]
            fld dword ptr [ebx + 0x74]
            fld dword ptr [edi + 0x20]
            fmulp st(2), st(0)
            fmul dword ptr [edi + 0x28]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x78]
            fld dword ptr [ebx + 0x74]
            fld dword ptr [ebx + 0x78]
            fxch st(1)
            fmul dword ptr [edi + 0x24]
            fxch st(1)
            fmul dword ptr [edi + 0x20]
            fld dword ptr [esp + 0x74]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [esp + 0x78]
            fxch st(2)
            fstp dword ptr [esp + 0x7c]
            fadd dword ptr [ebx + 0x1a8]
            fld dword ptr [esp + 0x7c]
            fxch st(1)
            fstp dword ptr [esp + 0x74]
            fxch st(1)
            fadd dword ptr [ebx + 0x1ac]
            fstp dword ptr [esp + 0x78]
            fadd dword ptr [ebx + 0x1b0]
            fstp dword ptr [esp + 0x7c]
            mov edx, dword ptr [ebx]
            add edx, 0x2c
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi]
            add esp, 0xc
            add eax, 0x2c
            lea ecx, [esp + 0x14]
            push eax
            lea edx, [esp + 0x78]
            push ecx
            push edx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x48]
            fxch st(2)
            fsub dword ptr [esp + 0x80]
            fxch st(1)
            fsub dword ptr [esp + 0x84]
            fxch st(2)
            fsub dword ptr [esp + 0x88]
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            add esp, 0xc
            lea eax, [esi + 0x8c]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            lea ecx, [edi + 0x2c]
            lea edx, [esp + 0x14]
            fstp dword ptr [esp + 0x3c]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi]
            add esp, 0xc
            add eax, 0x2c
            lea ecx, [esp + 0x14]
            push eax
            lea edx, [esp + 0x90]
            push ecx
            push edx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x9c]
            fld dword ptr [esp + 0x98]
            fmul dword ptr [esp + 0x40]
            fld dword ptr [esp + 0xa0]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x98]
            fxch st(3)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x9c]
            fld dword ptr [esp + 0xa0]
            fxch st(2)
            faddp st(3), st(0)
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x44]
            fxch st(5)
            fmul st(0), st(4)
            fld dword ptr [esp + 0x48]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fsub dword ptr [esp + 0x20]
            fxch st(2)
            fmul st(0), st(4)
            fld dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(5)
            fsub dword ptr [esp + 0x24]
            fxch st(3)
            fmul st(0), st(4)
            fxch st(2)
            fstp st(4)
            fld st(3)
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            add esp, 0xc
            fsub dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x38]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esi + 0x64]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [ebx + 0x64]
            fxch st(2)
            fsqrt
            fst dword ptr [esp + 0x24]
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gFLOAT_0058a84c]
            fxch st(4)
            fmul dword ptr [gFLOAT_0058a848]
            fstp dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x20]
            fadd dword ptr [esp + 0x20]
            fnstsw ax
            test ah, 1
            fstp dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fadd dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            jne L004c11ca
            fld dword ptr [esp + 0x10]
            fchs
            fdivr dword ptr [gFLOAT_0058a800]
            lea ecx, [esp + 0x58]
            lea edx, [esp + 0x14]
            fld st(0)
            fmul st(0), st(3)
            fstp dword ptr [esp + 0x58]
            fld st(0)
            fmul dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x5c]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x60]
            mov eax, dword ptr [esi]
            add eax, 0x2c
            push eax
            push ecx
            fstp st(0)
            push edx
            fstp st(0)
            call BrMatrix34ApplyV
            mov eax, dword ptr [ebx]
            add esp, 0xc
            add eax, 0x2c
            lea ecx, [esp + 0x14]
            push eax
            lea edx, [esp + 0x68]
            push ecx
            push edx
            call BrMatrix34TApplyV
            mov ecx, dword ptr [esi + 0x19c]
            mov eax, 0x800
            add esp, 0xc
            test ecx, eax
            jne L004c0e37
            fld dword ptr [edi + 0x18]
            fld dword ptr [edi + 0x1c]
            fld dword ptr [edi + 0x1c]
            fld dword ptr [edi + 0x14]
            fld dword ptr [edi + 0x14]
            fld dword ptr [edi + 0x18]
            fxch st(5)
            fmul dword ptr [esp + 0x60]
            fxch st(4)
            fmul dword ptr [esp + 0x5c]
            fsubp st(4), st(0)
            fld dword ptr [esi + 8]
            fdivp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x58]
            fxch st(1)
            fmul dword ptr [esp + 0x60]
            fxch st(2)
            fmul dword ptr [esp + 0x5c]
            fxch st(4)
            fmul dword ptr [esp + 0x58]
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(1)
            fsubp st(3), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esi + 0x10]
            fld dword ptr [esi + 0xc]
            fdivp st(2), st(0)
            fdivp st(2), st(0)
            fstp dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x3c]
            jmp L004c0e4f
    L004c0e37:
            mov dword ptr [esp + 0x34], 0
            mov dword ptr [esp + 0x38], 0
            mov dword ptr [esp + 0x3c], 0
    L004c0e4f:
            test dword ptr [ebx + 0x19c], eax
            jne L004c0eb3
            fld dword ptr [edi + 0x24]
            fld dword ptr [edi + 0x28]
            fld dword ptr [edi + 0x28]
            fld dword ptr [edi + 0x20]
            fld dword ptr [edi + 0x20]
            fld dword ptr [edi + 0x24]
            fxch st(5)
            fmul dword ptr [esp + 0x6c]
            fxch st(4)
            fmul dword ptr [esp + 0x68]
            fsubp st(4), st(0)
            fld dword ptr [ebx + 8]
            fdivp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x64]
            fxch st(1)
            fmul dword ptr [esp + 0x6c]
            fxch st(2)
            fmul dword ptr [esp + 0x68]
            fxch st(4)
            fmul dword ptr [esp + 0x64]
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(1)
            fsubp st(3), st(0)
            fld dword ptr [ebx + 0x10]
            fld dword ptr [ebx + 0xc]
            fdivp st(2), st(0)
            fdivp st(3), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0xa0]
            fxch st(1)
            jmp L004c0eca
    L004c0eb3:
            fld dword ptr [gFLOAT_0058a768]
            fld dword ptr [gFLOAT_0058a768]
            mov dword ptr [esp + 0xa0], 0
    L004c0eca:
            fld dword ptr [esi + 4]
            fld dword ptr [ebx + 4]
            fdivr dword ptr [gFLOAT_0058a800]
            fxch st(1)
            fdivr dword ptr [gFLOAT_0058a800]
            fld dword ptr [edi + 0x18]
            fld dword ptr [edi + 0x14]
            fld dword ptr [edi + 0x1c]
            fxch st(3)
            faddp st(4), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fsubp st(1), st(0)
            fld dword ptr [edi + 0x18]
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x60]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [edi + 0x14]
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x58]
            fld dword ptr [edi + 0x1c]
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [edi + 0x28]
            fmul st(0), st(5)
            fxch st(1)
            fsubp st(3), st(0)
            fld dword ptr [edi + 0x24]
            fmul dword ptr [esp + 0xa0]
            fxch st(3)
            fmul dword ptr [esp + 0x5c]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [edi + 0x20]
            fmul dword ptr [esp + 0xa0]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fadd st(0), st(2)
            fld dword ptr [edi + 0x28]
            fmul st(0), st(5)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [edi + 0x24]
            fmul st(0), st(5)
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [edi + 0x20]
            fmul st(0), st(4)
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x64]
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fsubp st(1), st(0)
            fld dword ptr [esp + 0x68]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x6c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [esp + 0x24]
            fstp st(1)
            fld st(0)
            fabs
            fcomp dword ptr [gFLOAT_0058a850]
            fnstsw ax
            test ah, 0x41
            jne L004c11c8
            fdivr dword ptr [esp + 0x10]
            fcom dword ptr [esp + 0x20]
            fnstsw ax
            test ah, 0x41
            jne L004c0fd4
            fstp st(0)
            fld dword ptr [esp + 0x20]
    L004c0fd4:
            fld dword ptr [esi + 4]
            fdivr st(0), st(1)
            fld dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x60]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x64]
            fxch st(2)
            fmul st(0), st(4)
            fxch st(3)
            fmul st(0), st(4)
            fxch st(1)
            fstp dword ptr [esp + 0x58]
            fxch st(2)
            fstp dword ptr [esp + 0x5c]
            fxch st(1)
            fstp dword ptr [esp + 0x60]
            fld dword ptr [ebx + 4]
            fdivr st(0), st(3)
            fld dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x6c]
            fxch st(2)
            fchs
            fstp dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fld st(4)
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            fxch st(1)
            fstp dword ptr [esp + 0x68]
            fstp dword ptr [esp + 0x6c]
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + 0x58]
            fld st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [edi + 0x44]
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + 0x5c]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fstp dword ptr [edi + 0x48]
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + 0x60]
            fstp dword ptr [edi + 0x4c]
            fld dword ptr [ebx + 4]
            fmul dword ptr [esp + 0x64]
            fstp dword ptr [edi + 0x50]
            fld dword ptr [ebx + 4]
            fmul dword ptr [esp + 0x68]
            mov eax, dword ptr [edi + 0x5c]
            lea ecx, [esp + 0x14]
            or ah, 1
            fstp dword ptr [edi + 0x54]
            fld dword ptr [ebx + 4]
            fmul dword ptr [esp + 0x6c]
            mov dword ptr [edi + 0x5c], eax
            lea eax, [esp + 0x58]
            fstp dword ptr [edi + 0x58]
            fadd dword ptr [esi + 0x74]
            fxch st(1)
            fadd dword ptr [esi + 0x78]
            fxch st(1)
            fstp dword ptr [esi + 0x74]
            fstp dword ptr [esi + 0x78]
            fstp st(0)
            fld st(0)
            fmul dword ptr [esp + 0x3c]
            fld st(2)
            fld dword ptr [esp + 0xa0]
            fxch st(3)
            fchs
            fstp dword ptr [esp + 0x10]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fadd dword ptr [esi + 0x7c]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            fstp dword ptr [esi + 0x7c]
            fadd dword ptr [ebx + 0x74]
            fxch st(1)
            fadd dword ptr [ebx + 0x78]
            fxch st(3)
            fadd dword ptr [ebx + 0x7c]
            fxch st(1)
            fstp dword ptr [ebx + 0x74]
            fxch st(2)
            fstp dword ptr [ebx + 0x78]
            fxch st(1)
            fstp dword ptr [ebx + 0x7c]
            mov edx, dword ptr [esi]
            add edx, 0x2c
            push edx
            push eax
            push ecx
            fstp st(0)
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x20]
            fadd dword ptr [esi + 0x68]
            add esp, 0xc
            lea eax, [esp + 0x64]
            lea ecx, [esp + 0x14]
            fstp dword ptr [esi + 0x68]
            fld dword ptr [esp + 0x18]
            fadd dword ptr [esi + 0x6c]
            fstp dword ptr [esi + 0x6c]
            fld dword ptr [esp + 0x1c]
            fadd dword ptr [esi + 0x70]
            fstp dword ptr [esi + 0x70]
            fld dword ptr [esp + 0x58]
            fadd dword ptr [esi + 0x1a8]
            fstp dword ptr [esi + 0x1a8]
            fld dword ptr [esp + 0x5c]
            fadd dword ptr [esi + 0x1ac]
            fstp dword ptr [esi + 0x1ac]
            fld dword ptr [esp + 0x60]
            fadd dword ptr [esi + 0x1b0]
            fstp dword ptr [esi + 0x1b0]
            mov edx, dword ptr [ebx]
            add edx, 0x2c
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x20]
            fadd dword ptr [ebx + 0x68]
            add esp, 0xc
            fstp dword ptr [ebx + 0x68]
            fld dword ptr [esp + 0x18]
            fadd dword ptr [ebx + 0x6c]
            fstp dword ptr [ebx + 0x6c]
            fld dword ptr [esp + 0x1c]
            fadd dword ptr [ebx + 0x70]
            fstp dword ptr [ebx + 0x70]
            fld dword ptr [esp + 0x64]
            fadd dword ptr [ebx + 0x1a8]
            fstp dword ptr [ebx + 0x1a8]
            fld dword ptr [esp + 0x68]
            fadd dword ptr [ebx + 0x1ac]
            fstp dword ptr [ebx + 0x1ac]
            fld dword ptr [esp + 0x6c]
            fadd dword ptr [ebx + 0x1b0]
            fstp dword ptr [ebx + 0x1b0]
            jmp L004c11ce
    L004c11c8:
            fstp st(0)
    L004c11ca:
            fstp st(0)
            fstp st(0)
    L004c11ce:
            mov ecx, dword ptr [edi + 4]
            call CapOmega
            mov ecx, dword ptr [edi + 8]
            call CapOmega
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L004c11e9:
            mov eax, dword ptr [edi]
            mov dl, byte ptr [esi + 0x1dd]
            mov dword ptr [esp + 0x10], eax
            mov eax, 1
            or dl, al
            mov byte ptr [esi + 0x1dd], dl
            mov ecx, dword ptr [edi + 0x5c]
            cmp ecx, eax
            jne L004c1299
            fld dword ptr [edi + 0x14]
            fld dword ptr [edi + 0x18]
            fld dword ptr [edi + 0x1c]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a854]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a854]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a854]
            fxch st(1)
            fadd dword ptr [edi + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fadd dword ptr [edi + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fadd dword ptr [edi + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fxch st(5)
            fmul dword ptr [esp + 0x30]
            fxch st(4)
            fmul dword ptr [esp + 0x2c]
            fsubp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fsubp st(1), st(0)
            fxch st(1)
            fxch st(2)
            fxch st(1)
            jmp L004c12db
    L004c1299:
            fld dword ptr [esi + 0x78]
            fld dword ptr [edi + 0x1c]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fmulp st(3), st(0)
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fmul dword ptr [edi + 0x18]
            fsubp st(3), st(0)
            fld dword ptr [edi + 0x14]
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x74]
            fxch st(2)
            fmulp st(4), st(0)
            fld dword ptr [edi + 0x18]
            fxch st(1)
            fmul dword ptr [edi + 0x1c]
            fxch st(1)
            fxch st(3)
            fxch st(2)
            fxch st(1)
            fsubp st(4), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fmul dword ptr [edi + 0x14]
            fsubp st(1), st(0)
    L004c12db:
            fxch st(2)
            fadd dword ptr [esi + 0x1a8]
            fxch st(1)
            fadd dword ptr [esi + 0x1ac]
            fxch st(2)
            fadd dword ptr [esi + 0x1b0]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            lea ecx, [esi + 0x8c]
            lea ebx, [edi + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            push ecx
            lea edx, [esp + 0x2c]
            fstp dword ptr [esp + 0x20]
            push ebx
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi]
            add esp, 0xc
            add eax, 0x2c
            lea ecx, [esp + 0x28]
            push eax
            lea edx, [esp + 0x84]
            push ecx
            push edx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x90]
            fld dword ptr [esp + 0x8c]
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x94]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            faddp st(3), st(0)
            add esp, 0xc
            test ebp, ebp
            fld st(2)
            fld st(3)
            fxch st(1)
            fmul dword ptr [esp + 0x80]
            fstp dword ptr [esp + 0x28]
            fxch st(4)
            fsub dword ptr [esp + 0x28]
            fxch st(4)
            fmul dword ptr [esp + 0x84]
            fxch st(3)
            fmul dword ptr [esp + 0x88]
            fxch st(3)
            fstp dword ptr [esp + 0x2c]
            fsub dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fsub dword ptr [esp + 0x30]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x1c]
            je L004c13da
            mov ebp, dword ptr [ebp + 0x18]
            test ebp, ebp
            mov dword ptr [esp + 0x24], ebp
            je L004c13da
            mov ecx, dword ptr [edi + 0xc]
            test ecx, ecx
            je L004c13da
            call dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x10]
            jmp L004c13de
    L004c13da:
            fld dword ptr [esp + 0x10]
    L004c13de:
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a848]
            fld dword ptr [esi + 0x60]
            fxch st(2)
            faddp st(3), st(0)
            fstp dword ptr [esp + 0x70]
            fxch st(1)
            fsqrt
            fxch st(1)
            fmul dword ptr [esp + 0x70]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [gFLOAT_0058a84c]
            fadd dword ptr [esp + 0x70]
            fnstsw ax
            test ah, 1
            fstp dword ptr [esp + 0x70]
            jne L004c182d
            fld dword ptr [esp + 0x20]
            fchs
            fdivr dword ptr [gFLOAT_0058a800]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            fstp dword ptr [esp + 0x54]
            mov eax, dword ptr [esi + 0x19c]
            test ah, 8
            jne L004c14e6
            fld dword ptr [edi + 0x18]
            fld dword ptr [edi + 0x1c]
            fld dword ptr [edi + 0x1c]
            fld dword ptr [edi + 0x14]
            fld dword ptr [edi + 0x14]
            fld dword ptr [edi + 0x18]
            fxch st(5)
            fmul dword ptr [esp + 0x54]
            fxch st(4)
            fmul dword ptr [esp + 0x50]
            fsubp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(3)
            fstp dword ptr [esp + 0x40]
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x50]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x44]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x48]
            fld dword ptr [esi + 8]
            fdivr dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x40]
            fld dword ptr [esi + 0xc]
            fdivr dword ptr [esp + 0x44]
            fstp dword ptr [esp + 0x44]
            fld dword ptr [esi + 0x10]
            fdivr dword ptr [esp + 0x48]
            fstp dword ptr [esp + 0x48]
            jmp L004c14fe
    L004c14e6:
            mov dword ptr [esp + 0x40], 0
            mov dword ptr [esp + 0x44], 0
            mov dword ptr [esp + 0x48], 0
    L004c14fe:
            fld dword ptr [esi + 0x78]
            fld dword ptr [edi + 0x30]
            fld dword ptr [edi + 0x34]
            fld dword ptr [esi + 0x74]
            fxch st(3)
            fmulp st(2), st(0)
            fmul dword ptr [esi + 0x7c]
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [ebx]
            faddp st(1), st(0)
            fst dword ptr [esp + 0x10]
            fabs
            fcomp dword ptr [gFLOAT_0058a858]
            fnstsw ax
            test ah, 1
            je L004c166a
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x74]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 1
            je L004c166a
            fld dword ptr [esi + 0x68]
            fld dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fcomp qword ptr [gDOUBLE_0058a7a0]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004c166a
            fld dword ptr [ebx]
            fld dword ptr [edi + 0x30]
            fld dword ptr [edi + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esi + 0x74]
            fsub dword ptr [esp + 0x28]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fstp dword ptr [esi + 0x74]
            push 0
            push 0
            fsub dword ptr [esp + 0x34]
            lea eax, [esp + 0x48]
            push 0
            push eax
            fstp dword ptr [esi + 0x78]
            fsub dword ptr [esp + 0x40]
            fstp dword ptr [esi + 0x7c]
            call BrVector3SetFloat
            fld dword ptr [esi + 0x1a8]
            fld dword ptr [esi + 0x1b0]
            mov ecx, dword ptr [esi + 0x1ac]
            add esp, 0x10
            fld st(1)
            mov dword ptr [esp + 0x18], ecx
            fld dword ptr [esp + 0x18]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [gFLOAT_0058a84c]
            fnstsw ax
            test ah, 1
            jne L004c1829
            fld dword ptr [esp + 0x20]
            fchs
            fxch st(2)
            fdiv st(0), st(2)
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x18]
            fdiv st(0), st(2)
            fstp dword ptr [esp + 0x50]
            fdiv st(0), st(1)
            fstp dword ptr [esp + 0x54]
            fstp st(0)
    L004c166a:
            fld dword ptr [esi + 4]
            fdivr dword ptr [gFLOAT_0058a800]
            fld dword ptr [edi + 0x1c]
            fld dword ptr [edi + 0x18]
            fld dword ptr [edi + 0x14]
            fld dword ptr [edi + 0x1c]
            fld dword ptr [edi + 0x18]
            fld dword ptr [edi + 0x14]
            fxch st(5)
            fmul dword ptr [esp + 0x44]
            fxch st(4)
            fmul dword ptr [esp + 0x48]
            fsubp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(3)
            fstp dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [esp + 0x50]
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x54]
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            faddp st(1), st(0)
            fld st(0)
            fabs
            fcomp dword ptr [gFLOAT_0058a850]
            fnstsw ax
            test ah, 0x41
            jne L004c182b
            fdivr dword ptr [esp + 0x20]
            fcom dword ptr [esp + 0x70]
            fnstsw ax
            test ah, 0x41
            jne L004c170f
            fstp st(0)
            fld dword ptr [esp + 0x70]
    L004c170f:
            fld st(0)
            fld st(1)
            fld st(2)
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x4c]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(3)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            fxch st(2)
            fstp dword ptr [esp + 0x44]
            fxch st(1)
            fstp dword ptr [esp + 0x48]
            fld dword ptr [esi + 4]
            fdivp st(2), st(0)
            mov ebp, dword ptr [edi + 0x5c]
            lea edx, [esp + 0x4c]
            or ebp, 0x100
            lea eax, [esp + 0x28]
            fld dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x50]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x40]
            fxch st(3)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(4)
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            fstp dword ptr [esp + 0x54]
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + 0x4c]
            fstp dword ptr [edi + 0x44]
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + 0x50]
            fstp dword ptr [edi + 0x48]
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + 0x54]
            mov dword ptr [edi + 0x5c], ebp
            fstp dword ptr [edi + 0x4c]
            mov ecx, dword ptr [esi]
            fadd dword ptr [esi + 0x74]
            add ecx, 0x2c
            push ecx
            push edx
            push eax
            fstp dword ptr [esi + 0x74]
            fstp st(0)
            fld dword ptr [esp + 0x50]
            fadd dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x78]
            fld dword ptr [esp + 0x54]
            fadd dword ptr [esi + 0x7c]
            fstp dword ptr [esi + 0x7c]
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x34]
            fadd dword ptr [esi + 0x68]
            add esp, 0xc
            fstp dword ptr [esi + 0x68]
            fld dword ptr [esp + 0x2c]
            fadd dword ptr [esi + 0x6c]
            fstp dword ptr [esi + 0x6c]
            fld dword ptr [esp + 0x30]
            fadd dword ptr [esi + 0x70]
            fstp dword ptr [esi + 0x70]
            fld dword ptr [esp + 0x4c]
            fadd dword ptr [esi + 0x1a8]
            fstp dword ptr [esi + 0x1a8]
            fld dword ptr [esp + 0x50]
            fadd dword ptr [esi + 0x1ac]
            fstp dword ptr [esi + 0x1ac]
            fld dword ptr [esp + 0x54]
            fadd dword ptr [esi + 0x1b0]
            fstp dword ptr [esi + 0x1b0]
            mov ecx, dword ptr [edi + 4]
            call CapOmega
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L004c1829:
            fstp st(0)
    L004c182b:
            fstp st(0)
    L004c182d:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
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
