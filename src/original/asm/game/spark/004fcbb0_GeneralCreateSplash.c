/* Original assembly of GeneralCreateSplash. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004fcbb0
void C2_NAKED C2_HOOK_FASTCALL GeneralCreateSplash(tPhysics_object* pObject, const br_vector3* pVelocity, const br_vector3* pOmega, const br_vector3* pNormal, br_scalar pWater_distance, const br_bounds3* pBounds, const br_matrix34* pMatrix, tU32 pTime) {
    __asm {
            sub esp, 0x88
            push ebx
            mov ebx, edx
            push ebp
            push esi
            fld dword ptr [ebx + 4]
            fld dword ptr [ebx + 8]
            fld dword ptr [ebx]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            push edi
            mov dword ptr [esp + 0x3c], 0
            mov dword ptr [esp + 0x40], 0
            mov dword ptr [esp + 0x24], ecx
            faddp st(1), st(0)
            fmul qword ptr [gDOUBLE_0058b108]
            fcomp qword ptr [gDOUBLE_0058b010]
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L004fd522
            mov ebp, dword ptr [esp + 0xac]
            mov esi, dword ptr [esp + 0xa0]
            push ebp
            lea eax, [esp + 0x4c]
            push esi
            push eax
            call BrMatrix34TApplyV
            mov edi, dword ptr [esp + 0xb4]
            add esp, 0xc
            lea ecx, [esp + 0x10]
            push ebp
            push edi
            push ecx
            call BrMatrix34ApplyP
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esi + 8]
            fmul dword ptr [esp + 0x24]
            lea edx, [esp + 0x54]
            add esp, 0xc
            mov ecx, edi
            sub edx, edi
            faddp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esi]
            mov dword ptr [esp + 0x1c], 3
            faddp st(1), st(0)
            fsub dword ptr [esp + 0xa4]
            fld st(0)
    L004fcc77:
            fld dword ptr [edx + ecx]
            fcomp dword ptr [gFLOAT_0058b008]
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [ecx]
            fmul dword ptr [edx + ecx]
            fnstsw ax
            test ah, 0x41
            jne L004fcc93
            faddp st(2), st(0)
            jmp L004fcc95
    L004fcc93:
            faddp st(1), st(0)
    L004fcc95:
            mov eax, dword ptr [esp + 0x1c]
            add ecx, 4
            dec eax
            mov dword ptr [esp + 0x1c], eax
            jne L004fcc77
            fxch st(1)
            fmul st(0), st(1)
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L004fd522
            fld dword ptr [ebx + 4]
            fld dword ptr [esi + 4]
            fld dword ptr [ebx + 8]
            fld dword ptr [ebx]
            fxch st(2)
            fmulp st(3), st(0)
            mov ecx, dword ptr [edi + 0xc]
            mov edx, dword ptr [edi]
            mov eax, dword ptr [edi + 8]
            mov dword ptr [esp + 0x8c], ecx
            fmul dword ptr [esi + 8]
            fxch st(1)
            fmul dword ptr [esi]
            fxch st(1)
            faddp st(2), st(0)
            mov dword ptr [esp + 0x80], edx
            mov edx, dword ptr [edi + 0x10]
            mov dword ptr [esp + 0x88], eax
            mov eax, dword ptr [edi + 0x14]
            faddp st(1), st(0)
            push ebp
            lea ecx, [esp + 0x70]
            push ebx
            push ecx
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x58]
            fxch st(2)
            fmul dword ptr [esp + 0x5c]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x9c], edx
            mov dword ptr [esp + 0xa0], eax
            mov dword ptr [esp + 0x90], 0x3c23d70a
            call BrMatrix34TApplyV
            fld dword ptr [ebp + 0x2c]
            fld dword ptr [esi + 8]
            fld dword ptr [ebp + 0x28]
            fld dword ptr [ebp + 0x24]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [esi + 4]
            fxch st(1)
            fmul dword ptr [esi]
            fxch st(1)
            faddp st(2), st(0)
            add esp, 0xc
            mov edx, 3
            xor ecx, ecx
            faddp st(1), st(0)
            fsubr dword ptr [esp + 0xa4]
            fstp dword ptr [esp + 0x78]
            call IRandomBetween
            xor edx, edx
            mov dword ptr [esp + 0x7c], eax
            mov ecx, 2
            mov dword ptr [esp + 0x2c], edx
            mov dword ptr [esp + 0x1c], 3
    L004fcd92:
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x28], 0
            sub eax, ecx
            lea esi, [ecx*4]
            lea edi, [eax*4]
    L004fcdae:
            mov eax, dword ptr [esp + 0x7c]
            mov ecx, dword ptr [esp + 0x28]
            xor eax, ecx
            test al, 1
            je L004fcdc5
            fld dword ptr [esp + edi + 0x80]
            jmp L004fcdcc
    L004fcdc5:
            fld dword ptr [esp + edi + 0x8c]
    L004fcdcc:
            fstp dword ptr [esp + edi + 0x30]
            test al, 2
            je L004fcddd
            fld dword ptr [esp + esi + 0x80]
            jmp L004fcde4
    L004fcddd:
            fld dword ptr [esp + esi + 0x8c]
    L004fcde4:
            fld st(0)
            fld dword ptr [esp + edi + 0x48]
            fxch st(1)
            fstp dword ptr [esp + esi + 0x30]
            fld dword ptr [esp + esi + 0x48]
            fld dword ptr [esp + edi + 0x30]
            fmulp st(2), st(0)
            fxch st(1)
            fsubr dword ptr [esp + 0x78]
            fxch st(2)
            fmulp st(1), st(0)
            fsubp st(1), st(0)
            fdiv dword ptr [esp + edx*4 + 0x48]
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [esp + edx*4 + 0x80]
            fnstsw ax
            test ah, 1
            jne L004fcf9e
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [esp + edx*4 + 0x8c]
            fnstsw ax
            test ah, 0x41
            je L004fcf9e
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x6c]
            fld dword ptr [esp + 0x70]
            fld dword ptr [esp + 0x74]
            fxch st(3)
            fstp dword ptr [esp + edx*4 + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [esp + 0x3c]
            fnstsw ax
            test ah, 1
            je L004fcefe
            fld dword ptr [esp + 0x40]
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 1
            je L004fceb9
            mov edx, dword ptr [esp + 0xb0]
            lea eax, [esp + 0x48]
            push edx
            mov edx, dword ptr [esp + 0xa0]
            lea ecx, [esp + 0x64]
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x30]
            lea eax, [esp + 0x78]
            push edx
            push eax
            push ebx
            mov edx, ebp
            call SingleSplash
            mov edx, dword ptr [esp + 0x2c]
    L004fceb9:
            mov ecx, dword ptr [esp + 0x3c]
            mov eax, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x40], ecx
            mov ecx, dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x3c], eax
            mov eax, dword ptr [esp + 0x58]
            mov dword ptr [esp + 0x60], ecx
            mov ecx, dword ptr [esp + 0x5c]
            mov dword ptr [esp + 0x64], eax
            mov eax, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x68], ecx
            mov ecx, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x54], eax
            mov eax, dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x58], ecx
            mov dword ptr [esp + 0x5c], eax
            jmp L004fcf9e
    L004fcefe:
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [esp + 0x40]
            fnstsw ax
            test ah, 1
            je L004fcf6f
            fld dword ptr [esp + 0x40]
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 1
            je L004fcf4d
            mov ecx, dword ptr [esp + 0xb0]
            lea edx, [esp + 0x48]
            push ecx
            mov ecx, dword ptr [esp + 0xa0]
            lea eax, [esp + 0x64]
            push edx
            push eax
            lea edx, [esp + 0x78]
            push ecx
            mov ecx, dword ptr [esp + 0x34]
            push edx
            push ebx
            mov edx, ebp
            call SingleSplash
            mov edx, dword ptr [esp + 0x2c]
    L004fcf4d:
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x40], eax
            mov eax, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x60], ecx
            mov ecx, dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x64], eax
            mov dword ptr [esp + 0x68], ecx
            jmp L004fcf9e
    L004fcf6f:
            mov edx, dword ptr [esp + 0xb0]
            lea eax, [esp + 0x48]
            push edx
            mov edx, dword ptr [esp + 0xa0]
            lea ecx, [esp + 0x34]
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x30]
            lea eax, [esp + 0x78]
            push edx
            push eax
            push ebx
            mov edx, ebp
            call SingleSplash
            mov edx, dword ptr [esp + 0x2c]
    L004fcf9e:
            mov eax, dword ptr [esp + 0x28]
            inc eax
            cmp eax, 4
            mov dword ptr [esp + 0x28], eax
            jl L004fcdae
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, edx
            inc edx
            dec eax
            test eax, eax
            mov dword ptr [esp + 0x2c], edx
            mov dword ptr [esp + 0x1c], eax
            jg L004fcd92
            fld dword ptr [esp + 0x40]
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 1
            je L004fd346
            fld dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x68]
            fxch st(2)
            fsub dword ptr [esp + 0x54]
            fxch st(1)
            fsub dword ptr [esp + 0x58]
            fxch st(2)
            fsub dword ptr [esp + 0x5c]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            push 0x3f19999a
            push 0x3ecccccd
            fstp dword ptr [esp + 0x20]
            call SRandomBetween
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x58]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x5c]
            fxch st(3)
            fxch st(5)
            fxch st(4)
            fxch st(3)
            fxch st(2)
            fxch st(1)
            fxch st(3)
            fadd st(0), st(5)
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fxch st(3)
            fadd dword ptr [esp + 0x34]
            fxch st(3)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            push 0x3e99999a
            push 0x3e4ccccd
            fadd dword ptr [esp + 0x40]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
            fstp st(0)
            call SRandomBetween
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fadd dword ptr [esp + 0x54]
            fxch st(2)
            fadd dword ptr [esp + 0x58]
            fxch st(1)
            fadd dword ptr [esp + 0x5c]
            fxch st(2)
            fstp dword ptr [esp + 0x54]
            push 0x3e99999a
            push 0x3e4ccccd
            fstp dword ptr [esp + 0x60]
            fstp dword ptr [esp + 0x64]
            call SRandomBetween
            fld dword ptr [esp + 0x70]
            fld dword ptr [esp + 0x6c]
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            fchs
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x74]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fadd dword ptr [esp + 0x60]
            fstp dword ptr [esp + 0x60]
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            faddp st(4), st(0)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x50]
            fxch st(1)
            fadd dword ptr [esp + 0x64]
            fxch st(2)
            fadd dword ptr [esp + 0x68]
            fxch st(1)
            faddp st(3), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            fstp dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x4c]
            fxch st(2)
            fchs
            fxch st(2)
            fxch st(1)
            fmul st(0), st(2)
            fld dword ptr [esp + 0x50]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x6c]
            fxch st(3)
            fmul st(0), st(4)
            fld dword ptr [esp + 0x70]
            fld dword ptr [esp + 0x74]
            fxch st(4)
            fstp dword ptr [esp + 0x10]
            fxch st(4)
            fadd dword ptr [esp + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fxch st(3)
            fadd dword ptr [esp + 0x14]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x3c]
            fxch st(2)
            fst dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp dword ptr [esp + 0x7c]
            fstp st(0)
            fld dword ptr [esp + 0x7c]
            fcom dword ptr [gFLOAT_0058b110]
            fnstsw ax
            test ah, 0x41
            jne L004fd1e5
            fdivr qword ptr [gDOUBLE_0058b010]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            jmp L004fd1fb
    L004fd1e5:
            fstp st(0)
            fld dword ptr [gFLOAT_0058afdc]
            fld dword ptr [gFLOAT_0058b008]
            mov dword ptr [esp + 0x18], 0
    L004fd1fb:
            fld st(0)
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058b114]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058b114]
            fxch st(4)
            fmul dword ptr [gFLOAT_0058b114]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [gFLOAT_0058afec]
            fxch st(4)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [gFLOAT_0058afec]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [gFLOAT_0058afec]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fadd dword ptr [esp + 0x30]
            mov edi, dword ptr [esp + 0xb0]
            mov eax, dword ptr [esp + 0x9c]
            mov esi, dword ptr [esp + 0x24]
            lea ecx, [esp + 0x48]
            push edi
            lea edx, [esp + 0x34]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x1c]
            fxch st(1)
            fadd dword ptr [esp + 0x38]
            push ecx
            push edx
            lea ecx, [esp + 0x78]
            push eax
            push ecx
            mov edx, ebp
            fstp dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x6c]
            fxch st(1)
            fadd dword ptr [esp + 0x4c]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x70]
            fxch st(6)
            fstp dword ptr [esp + 0x24]
            fxch st(3)
            fadd dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fxch st(2)
            fadd dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x68]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fxch st(2)
            fadd dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x6c]
            fld dword ptr [esp + 0x74]
            fadd dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x70]
            fld dword ptr [esp + 0x78]
            fadd dword ptr [esp + 0x28]
            fxch st(2)
            fstp dword ptr [esp + 0x74]
            fld dword ptr [esp + 0x7c]
            fadd dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x78]
            fxch st(1)
            fstp dword ptr [esp + 0x7c]
            fstp st(0)
            push ebx
            mov ecx, esi
            call SingleSplash
            lea edx, [esp + 0x48]
            lea eax, [esp + 0x54]
            push edi
            push edx
            mov edx, dword ptr [esp + 0xa4]
            push eax
            lea ecx, [esp + 0x78]
            push edx
            push ecx
            push ebx
            mov edx, ebp
            mov ecx, esi
            call SingleSplash
            lea eax, [esp + 0x48]
            lea ecx, [esp + 0x60]
            mov edx, dword ptr [esp + 0x9c]
            push edi
            push eax
            push ecx
            lea eax, [esp + 0x78]
            push edx
            push eax
            push ebx
            mov edx, ebp
            mov ecx, esi
            call SingleSplash
            jmp L004fd38d
    L004fd346:
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 1
            je L004fd382
            mov ecx, dword ptr [esp + 0xb0]
            lea edx, [esp + 0x48]
            push ecx
            mov ecx, dword ptr [esp + 0xa0]
            lea eax, [esp + 0x58]
            push edx
            push eax
            lea edx, [esp + 0x78]
            push ecx
            mov ecx, dword ptr [esp + 0x34]
            push edx
            push ebx
            mov edx, ebp
            call SingleSplash
    L004fd382:
            mov esi, dword ptr [esp + 0x24]
            mov edi, dword ptr [esp + 0xb0]
    L004fd38d:
            fld dword ptr [esp + 0x78]
            fmul dword ptr [gFLOAT_0058b054]
            test esi, esi
            fstp dword ptr [esp + 0x78]
            je L004fd522
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L004fd3b6
            cmp byte ptr [esi + 0x238], 1
            je L004fd3b8
    L004fd3b6:
            xor eax, eax
    L004fd3b8:
            test eax, eax
            je L004fd522
            cmp dword ptr [eax + 0xc], 5
            jle L004fd522
            xor edx, edx
            add eax, 0x122c
            mov dword ptr [esp + 0x24], edx
            mov dword ptr [esp + 0x1c], eax
    L004fd3d9:
            mov eax, dword ptr [esi + 0x20]
            test dl, 1
            je L004fd3e6
            fld dword ptr [eax + 0x10]
            jmp L004fd3e9
    L004fd3e6:
            fld dword ptr [eax + 4]
    L004fd3e9:
            fld dword ptr [eax + 0x14]
            mov ecx, dword ptr [esp + 0x1c]
            fmul qword ptr [gDOUBLE_0058b0c8]
            fld dword ptr [ecx]
            fxch st(2)
            fmul qword ptr [gDOUBLE_0058b0c8]
            fxch st(1)
            fld st(0)
            fld st(2)
            fxch st(1)
            fst dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fld st(4)
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [eax + 0x14]
            fxch st(3)
            fmul dword ptr [esp + 0x50]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fsub dword ptr [gFLOAT_0058b028]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fsubr dword ptr [esp + 0x78]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058b054]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fcomp dword ptr [gFLOAT_0058b008]
            fadd dword ptr [esp + 0x2c]
            fnstsw ax
            test ah, 0x41
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            jne L004fd46b
            mov ecx, 1
            jmp L004fd46d
    L004fd46b:
            xor ecx, ecx
    L004fd46d:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 0x41
            jne L004fd485
            mov eax, 1
            jmp L004fd487
    L004fd485:
            xor eax, eax
    L004fd487:
            cmp ecx, eax
            je L004fd503
            fld dword ptr [esp + 0x2c]
            fsub dword ptr [esp + 0x28]
            fxch st(2)
            fsub qword ptr [gDOUBLE_0058b118]
            fxch st(2)
            fdivr dword ptr [esp + 0x2c]
            lea edx, [esp + 0x48]
            push edi
            lea eax, [esp + 0x14]
            push edx
            mov edx, dword ptr [esp + 0xa4]
            push eax
            lea ecx, [esp + 0x78]
            push edx
            push ecx
            push ebx
            mov edx, ebp
            mov ecx, esi
            fld dword ptr [esp + 0x58]
            fxch st(3)
            fmulp st(1), st(0)
            fld st(1)
            fxch st(1)
            fsubp st(3), st(0)
            fmul dword ptr [gFLOAT_0058b060]
            fxch st(2)
            fxch st(3)
            fxch st(3)
            fmul dword ptr [gFLOAT_0058b060]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058b060]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fxch st(2)
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x30]
            fstp st(0)
            call SingleSplash
            mov edx, dword ptr [esp + 0x24]
            jmp L004fd509
    L004fd503:
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L004fd509:
            mov ecx, dword ptr [esp + 0x1c]
            inc edx
            add ecx, 0xc
            cmp edx, 4
            mov dword ptr [esp + 0x24], edx
            mov dword ptr [esp + 0x1c], ecx
            jl L004fd3d9
    L004fd522:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x88
            ret 0x18
            nop
    }
}
