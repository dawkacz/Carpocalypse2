/* Original assembly of FUN_004bf490. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004bf490
void C2_NAKED C2_HOOK_FASTCALL FUN_004bf490(float* pDestination, int pStride, tCollision_contact** pRows, int pCount) {
    __asm {
            sub esp, 0xf8
            mov eax, dword ptr [esp + 0x100]
            push ebx
            xor ebx, ebx
            mov dword ptr [esp + 0x84], edx
            test eax, eax
            mov dword ptr [esp + 0x98], ecx
            mov dword ptr [esp + 0x88], ebx
            jle L004c03d8
            push edi
            push esi
            push ebp
    L004bf4c0:
            mov eax, dword ptr [esp + 0x10c]
            mov esi, dword ptr [eax + ebx*4]
            mov edi, dword ptr [esi + 8]
            mov ebp, dword ptr [esi + 4]
            test edi, edi
            mov dword ptr [esp + 0x8c], ebp
            je L004bf4e3
            cmp dword ptr [esi + 0x5c], 0xe
            jne L004bf4e3
            xor edi, edi
    L004bf4e3:
            cmp dword ptr [esi + 0x5c], 0xb
            jne L004bfc1a
            mov eax, dword ptr [esi + 4]
            mov edi, dword ptr [esi + 8]
            lea ecx, [esi + 0x2c]
            mov dword ptr [esp + 0x28], eax
            push eax
            lea edx, [esp + 0xdc]
            push ecx
            lea eax, [esp + 0x7c]
            push edx
            push eax
            lea edx, [esp + 0xd0]
            lea ecx, [esp + 0x54]
            call FUN_004be550
            test edi, edi
            mov ebp, eax
            je L004bf548
            add esi, 0x38
            push edi
            lea ecx, [esp + 0xd0]
            push esi
            lea edx, [esp + 0x58]
            push ecx
            push edx
            lea edx, [esp + 0x100]
            lea ecx, [esp + 0x78]
            call FUN_004be550
            mov dword ptr [esp + 0x9c], eax
    L004bf548:
            test ebx, ebx
            jl L004c03be
            mov eax, ebx
            mov ecx, dword ptr [esp + 0xa4]
            imul eax, dword ptr [esp + 0x90]
            mov edx, dword ptr [esp + 0x10c]
            lea esi, [ecx + eax*4]
            lea ecx, [ecx + ebx*4]
            inc ebx
            mov dword ptr [esp + 0x8c], ebx
    L004bf576:
            mov eax, dword ptr [edx]
            mov ebx, dword ptr [eax + 0x5c]
            cmp ebx, 0xb
            mov ebx, dword ptr [esp + 0x28]
            jne L004bf71f
            cmp dword ptr [eax + 4], ebx
            jne L004bf5b4
            fld dword ptr [eax + 0x34]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fstp dword ptr [ecx]
            jmp L004bf5e8
    L004bf5b4:
            cmp dword ptr [eax + 8], ebx
            jne L004bf5e2
            fld dword ptr [eax + 0x3c]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fchs
            fstp dword ptr [ecx]
            jmp L004bf5e8
    L004bf5e2:
            mov dword ptr [ecx], 0
    L004bf5e8:
            test ebp, ebp
            je L004bf646
            mov eax, dword ptr [edx]
            cmp dword ptr [eax + 4], ebp
            jne L004bf61a
            fld dword ptr [eax + 0x34]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x7c]
            fxch st(1)
            fmul dword ptr [esp + 0x78]
            fxch st(2)
            fmul dword ptr [esp + 0x74]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [ecx]
            jmp L004bf644
    L004bf61a:
            cmp dword ptr [eax + 8], ebp
            jne L004bf646
            fld dword ptr [eax + 0x3c]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x78]
            fxch st(1)
            fmul dword ptr [esp + 0x74]
            fxch st(2)
            fmul dword ptr [esp + 0x7c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsubr dword ptr [ecx]
    L004bf644:
            fstp dword ptr [ecx]
    L004bf646:
            test edi, edi
            je L004bfbea
            mov eax, dword ptr [edx]
            cmp dword ptr [eax + 4], edi
            jne L004bf67c
            fld dword ptr [eax + 0x34]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x70]
            fxch st(1)
            fmul dword ptr [esp + 0x6c]
            fxch st(2)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsubr dword ptr [ecx]
            jmp L004bf6a6
    L004bf67c:
            cmp dword ptr [eax + 8], edi
            jne L004bf6a8
            fld dword ptr [eax + 0x3c]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x6c]
            fxch st(1)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            fmul dword ptr [esp + 0x70]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [ecx]
    L004bf6a6:
            fstp dword ptr [ecx]
    L004bf6a8:
            mov ebx, dword ptr [esp + 0x9c]
            test ebx, ebx
            je L004bfbea
            mov eax, dword ptr [edx]
            cmp dword ptr [eax + 4], ebx
            jne L004bf6ea
            fld dword ptr [eax + 0x34]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x58]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(2)
            fmul dword ptr [esp + 0x50]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsubr dword ptr [ecx]
            fstp dword ptr [ecx]
            jmp L004bfbea
    L004bf6ea:
            cmp dword ptr [eax + 8], ebx
            jne L004bfbea
            fld dword ptr [eax + 0x3c]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x50]
            fxch st(2)
            fmul dword ptr [esp + 0x58]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [ecx]
            fstp dword ptr [ecx]
            jmp L004bfbea
    L004bf71f:
            cmp dword ptr [eax + 4], ebx
            jne L004bf7b5
            fld dword ptr [eax + 0x1c]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x1c]
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fsubp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(2)
            fadd dword ptr [esp + 0xc0]
            fxch st(4)
            fmul dword ptr [esp + 0x44]
            fxch st(4)
            fstp dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fadd dword ptr [esp + 0xc4]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [eax + 0x30]
            fxch st(2)
            fadd dword ptr [esp + 0xc8]
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [eax + 0x34]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x2c]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(3), st(0)
            faddp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx]
            fstp st(0)
            jmp L004bf850
    L004bf7b5:
            cmp dword ptr [eax + 8], ebx
            jne L004bf84a
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x20]
            fxch st(5)
            fmul dword ptr [esp + 0x48]
            fxch st(4)
            fmul dword ptr [esp + 0x4c]
            fsubp st(4), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fxch st(3)
            fadd dword ptr [esp + 0xc0]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fadd dword ptr [esp + 0xc4]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [eax + 0x38]
            fxch st(2)
            fadd dword ptr [esp + 0xc8]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(2)
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x40]
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fchs
            fstp dword ptr [ecx]
            fstp st(0)
            jmp L004bf850
    L004bf84a:
            mov dword ptr [ecx], 0
    L004bf850:
            test ebp, ebp
            je L004bf981
            mov eax, dword ptr [edx]
            cmp dword ptr [eax + 4], ebp
            jne L004bf8ee
            fld dword ptr [eax + 0x1c]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x1c]
            fmul dword ptr [esp + 0x78]
            fxch st(1)
            fmul dword ptr [esp + 0x7c]
            fsubp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x7c]
            fxch st(2)
            fadd dword ptr [esp + 0xd8]
            fxch st(4)
            fmul dword ptr [esp + 0x74]
            fxch st(4)
            fstp dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x74]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x78]
            fxch st(1)
            fadd dword ptr [esp + 0xdc]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [eax + 0x30]
            fxch st(2)
            fadd dword ptr [esp + 0xe0]
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [eax + 0x34]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x2c]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(3), st(0)
            faddp st(2), st(0)
            fxch st(1)
            fadd dword ptr [ecx]
            jmp L004bf97d
    L004bf8ee:
            cmp dword ptr [eax + 8], ebp
            jne L004bf981
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x20]
            fxch st(5)
            fmul dword ptr [esp + 0x78]
            fxch st(4)
            fmul dword ptr [esp + 0x7c]
            fsubp st(4), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x7c]
            fxch st(3)
            fadd dword ptr [esp + 0xd8]
            fxch st(2)
            fmul dword ptr [esp + 0x74]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x74]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x78]
            fxch st(1)
            fadd dword ptr [esp + 0xdc]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [eax + 0x38]
            fxch st(2)
            fadd dword ptr [esp + 0xe0]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(2)
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x40]
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsubr dword ptr [ecx]
    L004bf97d:
            fstp dword ptr [ecx]
            fstp st(0)
    L004bf981:
            test edi, edi
            je L004bfbea
            mov eax, dword ptr [edx]
            cmp dword ptr [eax + 4], edi
            jne L004bfa1f
            fld dword ptr [eax + 0x1c]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x1c]
            fmul dword ptr [esp + 0x6c]
            fxch st(1)
            fmul dword ptr [esp + 0x70]
            fsubp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x70]
            fxch st(2)
            fadd dword ptr [esp + 0xf0]
            fxch st(4)
            fmul dword ptr [esp + 0x68]
            fxch st(4)
            fstp dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x68]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x6c]
            fxch st(1)
            fadd dword ptr [esp + 0xf4]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [eax + 0x30]
            fxch st(2)
            fadd dword ptr [esp + 0xf8]
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [eax + 0x34]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x2c]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(3), st(0)
            faddp st(2), st(0)
            fxch st(1)
            fsubr dword ptr [ecx]
            jmp L004bfaae
    L004bfa1f:
            cmp dword ptr [eax + 8], edi
            jne L004bfab2
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x20]
            fxch st(5)
            fmul dword ptr [esp + 0x6c]
            fxch st(4)
            fmul dword ptr [esp + 0x70]
            fsubp st(4), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x70]
            fxch st(3)
            fadd dword ptr [esp + 0xf0]
            fxch st(2)
            fmul dword ptr [esp + 0x68]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x68]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x6c]
            fxch st(1)
            fadd dword ptr [esp + 0xf4]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [eax + 0x38]
            fxch st(2)
            fadd dword ptr [esp + 0xf8]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(2)
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x40]
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fadd dword ptr [ecx]
    L004bfaae:
            fstp dword ptr [ecx]
            fstp st(0)
    L004bfab2:
            mov ebx, dword ptr [esp + 0x9c]
            test ebx, ebx
            je L004bfbea
            mov eax, dword ptr [edx]
            cmp dword ptr [eax + 4], ebx
            jne L004bfb57
            fld dword ptr [eax + 0x1c]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x1c]
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x58]
            fsubp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x58]
            fxch st(2)
            fadd dword ptr [esp + 0xcc]
            fxch st(4)
            fmul dword ptr [esp + 0x50]
            fxch st(4)
            fstp dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x50]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fadd dword ptr [esp + 0xd0]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [eax + 0x30]
            fxch st(2)
            fadd dword ptr [esp + 0xd4]
            fxch st(2)
            fmul st(0), st(1)
            fld dword ptr [eax + 0x34]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x2c]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(3), st(0)
            faddp st(2), st(0)
            fxch st(1)
            fsubr dword ptr [ecx]
            jmp L004bfbe6
    L004bfb57:
            cmp dword ptr [eax + 8], ebx
            jne L004bfbea
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x20]
            fxch st(5)
            fmul dword ptr [esp + 0x54]
            fxch st(4)
            fmul dword ptr [esp + 0x58]
            fsubp st(4), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x58]
            fxch st(3)
            fadd dword ptr [esp + 0xcc]
            fxch st(2)
            fmul dword ptr [esp + 0x50]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x50]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fadd dword ptr [esp + 0xd0]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [eax + 0x38]
            fxch st(2)
            fadd dword ptr [esp + 0xd4]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(2)
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x40]
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fadd dword ptr [ecx]
    L004bfbe6:
            fstp dword ptr [ecx]
            fstp st(0)
    L004bfbea:
            mov eax, dword ptr [ecx]
            add edx, 4
            mov dword ptr [esi], eax
            mov eax, dword ptr [esp + 0x90]
            shl eax, 2
            add ecx, eax
            mov eax, dword ptr [esp + 0x8c]
            add esi, 4
            dec eax
            mov dword ptr [esp + 0x8c], eax
            jne L004bf576
            jmp L004c03b7
    L004bfc1a:
            lea ecx, [esi + 0x2c]
            push ebp
            lea edx, [esi + 0x14]
            push ecx
            push edx
            lea edx, [esp + 0xb4]
            lea ecx, [esp + 0x44]
            call SetUpForce
            mov eax, dword ptr [ebp + 0x1e4]
            test eax, eax
            je L004bfc61
            lea eax, [esp + 0xe4]
            push ebp
            lea ecx, [esp + 0x60]
            push eax
            push ecx
            lea edx, [esp + 0xb4]
            lea ecx, [esp + 0x44]
            call FUN_004becf0
            mov dword ptr [esp + 0x28], eax
            jmp L004bfc69
    L004bfc61:
            mov dword ptr [esp + 0x28], 0
    L004bfc69:
            xor ebp, ebp
            test edi, edi
            mov dword ptr [esp + 0xa0], ebp
            je L004bfcc3
            lea edx, [esi + 0x38]
            push edi
            add esi, 0x20
            push edx
            push esi
            lea edx, [esp + 0xc0]
            lea ecx, [esp + 0x38]
            call SetUpForce
            mov eax, dword ptr [edi + 0x1e4]
            test eax, eax
            je L004bfcc3
            lea eax, [esp + 0xfc]
            push edi
            lea ecx, [esp + 0x84]
            push eax
            push ecx
            lea edx, [esp + 0xc0]
            lea ecx, [esp + 0x38]
            call FUN_004becf0
            mov ebp, eax
            mov dword ptr [esp + 0xa0], ebp
    L004bfcc3:
            test ebx, ebx
            jl L004c03be
            mov eax, dword ptr [esp + 0x94]
            mov ecx, dword ptr [esp + 0xa4]
            mov edx, eax
            mov esi, dword ptr [esp + 0x10c]
            imul edx, dword ptr [esp + 0x90]
            lea ebx, [ecx + edx*4]
            lea ecx, [ecx + eax*4]
            inc eax
            mov dword ptr [esp + 0x98], eax
    L004bfcf8:
            mov dword ptr [ecx], 0
            mov eax, dword ptr [esi]
            mov edx, dword ptr [eax + 0x5c]
            cmp edx, 0xb
            jne L004bfea5
            mov edx, dword ptr [esp + 0x8c]
            cmp dword ptr [eax + 4], edx
            jne L004bfd3d
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            jmp L004bfd67
    L004bfd3d:
            cmp dword ptr [eax + 8], edx
            jne L004bfd69
            fld dword ptr [eax + 0x40]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fchs
    L004bfd67:
            fstp dword ptr [ecx]
    L004bfd69:
            test edi, edi
            je L004bfdc5
            cmp dword ptr [eax + 4], edi
            jne L004bfd99
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsubr dword ptr [ecx]
            jmp L004bfdc3
    L004bfd99:
            cmp dword ptr [eax + 8], edi
            jne L004bfdc5
            fld dword ptr [eax + 0x40]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [ecx]
    L004bfdc3:
            fstp dword ptr [ecx]
    L004bfdc5:
            mov edx, dword ptr [esp + 0x28]
            test edx, edx
            je L004bfe25
            cmp dword ptr [eax + 4], edx
            jne L004bfdf9
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x5c]
            fxch st(1)
            fmul dword ptr [esp + 0x60]
            fxch st(2)
            fmul dword ptr [esp + 0x64]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [ecx]
            jmp L004bfe23
    L004bfdf9:
            cmp dword ptr [eax + 8], edx
            jne L004bfe25
            fld dword ptr [eax + 0x40]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x64]
            fxch st(1)
            fmul dword ptr [esp + 0x5c]
            fxch st(2)
            fmul dword ptr [esp + 0x60]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsubr dword ptr [ecx]
    L004bfe23:
            fstp dword ptr [ecx]
    L004bfe25:
            test ebp, ebp
            je L004c0388
            cmp dword ptr [eax + 4], ebp
            jne L004bfe67
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x80]
            fxch st(1)
            fmul dword ptr [esp + 0x84]
            fxch st(2)
            fmul dword ptr [esp + 0x88]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsubr dword ptr [ecx]
            fstp dword ptr [ecx]
            jmp L004c0388
    L004bfe67:
            cmp dword ptr [eax + 8], ebp
            jne L004c0388
            fld dword ptr [eax + 0x40]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x88]
            fxch st(1)
            fmul dword ptr [esp + 0x80]
            fxch st(2)
            fmul dword ptr [esp + 0x84]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [ecx]
            fstp dword ptr [ecx]
            jmp L004c0388
    L004bfea5:
            mov ebp, dword ptr [esp + 0x8c]
            cmp dword ptr [eax + 4], ebp
            jne L004bff38
            fld dword ptr [eax + 0x1c]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x1c]
            fxch st(5)
            fmul dword ptr [esp + 0x3c]
            fxch st(4)
            fmul dword ptr [esp + 0x40]
            fsubp st(4), st(0)
            fmul dword ptr [esp + 0x40]
            fxch st(3)
            fadd dword ptr [esp + 0xa8]
            fxch st(4)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fsubp st(3), st(0)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fadd dword ptr [esp + 0xac]
            fxch st(2)
            fsubp st(1), st(0)
            fld dword ptr [eax + 0x2c]
            fxch st(1)
            fadd dword ptr [esp + 0xb0]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x30]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            jmp L004bffd0
    L004bff38:
            cmp dword ptr [eax + 8], ebp
            jne L004bffd4
            cmp edx, 0xe
            je L004bffd4
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x28]
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fsubp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            fadd dword ptr [esp + 0xa8]
            fxch st(4)
            fmul dword ptr [esp + 0x38]
            fxch st(4)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fadd dword ptr [esp + 0xac]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [eax + 0x40]
            fxch st(2)
            fadd dword ptr [esp + 0xb0]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x38]
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fchs
    L004bffd0:
            fstp dword ptr [ecx]
            fstp st(0)
    L004bffd4:
            test edi, edi
            je L004c0107
            cmp dword ptr [eax + 4], edi
            jne L004c006a
            fld dword ptr [eax + 0x1c]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x1c]
            fxch st(5)
            fmul dword ptr [esp + 0x30]
            fxch st(4)
            fmul dword ptr [esp + 0x34]
            fsubp st(4), st(0)
            fmul dword ptr [esp + 0x34]
            fxch st(3)
            fadd dword ptr [esp + 0xb4]
            fxch st(4)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fsubp st(3), st(0)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fadd dword ptr [esp + 0xb8]
            fxch st(2)
            fsubp st(1), st(0)
            fld dword ptr [eax + 0x2c]
            fxch st(1)
            fadd dword ptr [esp + 0xbc]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x30]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsubr dword ptr [ecx]
            jmp L004c0103
    L004c006a:
            cmp dword ptr [eax + 8], edi
            jne L004c0107
            cmp dword ptr [eax + 0x5c], 0xe
            je L004c0107
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x28]
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fsubp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fadd dword ptr [esp + 0xb4]
            fxch st(4)
            fmul dword ptr [esp + 0x2c]
            fxch st(4)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fadd dword ptr [esp + 0xb8]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [eax + 0x40]
            fxch st(2)
            fadd dword ptr [esp + 0xbc]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x38]
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fadd dword ptr [ecx]
    L004c0103:
            fstp dword ptr [ecx]
            fstp st(0)
    L004c0107:
            mov edx, dword ptr [esp + 0x28]
            test edx, edx
            je L004c0234
            cmp dword ptr [eax + 4], edx
            jne L004c01a1
            fld dword ptr [eax + 0x1c]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x1c]
            fxch st(5)
            fmul dword ptr [esp + 0x60]
            fxch st(4)
            fmul dword ptr [esp + 0x64]
            fsubp st(4), st(0)
            fmul dword ptr [esp + 0x64]
            fxch st(3)
            fadd dword ptr [esp + 0xe4]
            fxch st(4)
            fmul dword ptr [esp + 0x5c]
            fxch st(2)
            fmul dword ptr [esp + 0x5c]
            fxch st(2)
            fsubp st(3), st(0)
            fmul dword ptr [esp + 0x60]
            fxch st(2)
            fadd dword ptr [esp + 0xe8]
            fxch st(2)
            fsubp st(1), st(0)
            fld dword ptr [eax + 0x2c]
            fxch st(1)
            fadd dword ptr [esp + 0xec]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x30]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [ecx]
            jmp L004c0230
    L004c01a1:
            cmp dword ptr [eax + 8], edx
            jne L004c0234
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x28]
            fmul dword ptr [esp + 0x60]
            fxch st(1)
            fmul dword ptr [esp + 0x64]
            fsubp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x64]
            fxch st(2)
            fadd dword ptr [esp + 0xe4]
            fxch st(4)
            fmul dword ptr [esp + 0x5c]
            fxch st(4)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x5c]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x60]
            fxch st(1)
            fadd dword ptr [esp + 0xe8]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [eax + 0x40]
            fxch st(2)
            fadd dword ptr [esp + 0xec]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x38]
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsubr dword ptr [ecx]
    L004c0230:
            fstp dword ptr [ecx]
            fstp st(0)
    L004c0234:
            mov ebp, dword ptr [esp + 0xa0]
            test ebp, ebp
            je L004c0388
            cmp dword ptr [eax + 4], ebp
            jne L004c02e3
            fld dword ptr [eax + 0x1c]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x1c]
            fxch st(5)
            fmul dword ptr [esp + 0x84]
            fxch st(4)
            fmul dword ptr [esp + 0x88]
            fsubp st(4), st(0)
            fmul dword ptr [esp + 0x88]
            fxch st(3)
            fadd dword ptr [esp + 0xfc]
            fxch st(4)
            fmul dword ptr [esp + 0x80]
            fxch st(2)
            fmul dword ptr [esp + 0x80]
            fxch st(2)
            fsubp st(3), st(0)
            fmul dword ptr [esp + 0x84]
            fxch st(2)
            fadd dword ptr [esp + 0x100]
            fxch st(2)
            fsubp st(1), st(0)
            fld dword ptr [eax + 0x2c]
            fxch st(1)
            fadd dword ptr [esp + 0x104]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x30]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsubr dword ptr [ecx]
            jmp L004c0384
    L004c02e3:
            cmp dword ptr [eax + 8], ebp
            jne L004c0388
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x28]
            fmul dword ptr [esp + 0x84]
            fxch st(1)
            fmul dword ptr [esp + 0x88]
            fsubp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x88]
            fxch st(2)
            fadd dword ptr [esp + 0xfc]
            fxch st(4)
            fmul dword ptr [esp + 0x80]
            fxch st(4)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x80]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x84]
            fxch st(1)
            fadd dword ptr [esp + 0x100]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [eax + 0x40]
            fxch st(2)
            fadd dword ptr [esp + 0x104]
            fld dword ptr [eax + 0x3c]
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [eax + 0x38]
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fadd dword ptr [ecx]
    L004c0384:
            fstp dword ptr [ecx]
            fstp st(0)
    L004c0388:
            mov eax, dword ptr [ecx]
            mov edx, dword ptr [esp + 0x90]
            mov dword ptr [ebx], eax
            add esi, 4
            lea eax, [edx*4]
            add ebx, 4
            add ecx, eax
            mov eax, dword ptr [esp + 0x98]
            dec eax
            mov dword ptr [esp + 0x98], eax
            jne L004bfcf8
    L004c03b7:
            mov ebx, dword ptr [esp + 0x94]
    L004c03be:
            mov eax, dword ptr [esp + 0x110]
            inc ebx
            cmp ebx, eax
            mov dword ptr [esp + 0x94], ebx
            jl L004bf4c0
            pop ebp
            pop esi
            pop edi
    L004c03d8:
            pop ebx
            add esp, 0xf8
            ret 8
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
            nop
            nop
            nop
            nop
    }
}
