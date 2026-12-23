/* Original assembly of GenerateContinuousSmoke. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004fa5b0
void C2_NAKED C2_HOOK_FASTCALL GenerateContinuousSmoke(tCar_spec* pCar, int pWheel, tU32 pTime) {
    __asm {
            sub esp, 0x34
            push ebx
            mov ebx, dword ptr [esp + 0x3c]
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            mov eax, dword ptr [esi + edi*4 + 0x1284]
            cmp eax, ebx
            jbe L004fa5db
            sub eax, ebx
            mov dword ptr [esi + edi*4 + 0x1284], eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x34
            ret 4
    L004fa5db:
            mov edx, 0x190
            mov ecx, 0xc8
            call IRandomBetween
            mov ecx, dword ptr [esi + edi*4 + 0x1284]
            sub eax, ebx
            add ecx, eax
            mov dword ptr [esi + edi*4 + 0x1284], ecx
            jns L004fa609
            mov dword ptr [esi + edi*4 + 0x1284], 0
    L004fa609:
            mov ecx, dword ptr [esi + 8]
            lea edx, [edi + edi*2]
            lea eax, [edi + 0x183]
            fld dword ptr [ecx + 0x7c]
            fld dword ptr [esi + edx*4 + 0x122c]
            fmul dword ptr [ecx + 0x78]
            fxch st(1)
            fmul dword ptr [esi + edx*4 + 0x1228]
            lea edx, [esi + edx*4]
            lea eax, [eax + eax*2]
            lea ebx, [esi + eax*4]
            fsubp st(1), st(0)
            _emit 0xd9
        _emit 0x03
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 0x74]
            fld dword ptr [ecx + 0x7c]
            fmulp st(2), st(0)
            fmul dword ptr [edx + 0x122c]
            fsubp st(1), st(0)
            _emit 0xd9
        _emit 0x03
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0x74]
            fld dword ptr [ecx + 0x78]
            fxch st(1)
            fmul dword ptr [edx + 0x1228]
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fsubp st(1), st(0)
            fld dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [ecx + 0x1a8]
            fmul dword ptr [gFLOAT_0058b054]
            fld dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fld dword ptr [ecx + 0x1ac]
            fmul dword ptr [gFLOAT_0058b054]
            fxch st(3)
            fadd dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [ecx + 0x1b0]
            fmul dword ptr [gFLOAT_0058b054]
            fxch st(2)
            fadd dword ptr [esp + 0x14]
            fxch st(3)
            fstp dword ptr [esp + 0x10]
            fadd st(0), st(1)
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fstp st(0)
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcom dword ptr [gMatchFloat_0058b058]
            fnstsw ax
            test ah, 1
            jne L004fa8c3
            fsqrt
            fmul dword ptr [gMatchFloat_0058b05c]
            fst dword ptr [esp + 0xc]
            fcomp dword ptr [gFLOAT_0058afdc]
            fnstsw ax
            test ah, 0x41
            jne L004fa726
            mov dword ptr [esp + 0xc], 0x3f800000
    L004fa726:
            fld dword ptr [edx + 0x1228]
            fld dword ptr [esi + edi*4 + 0x1264]
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFLOAT_0058b008]
            _emit 0xd9
        _emit 0x03
            fld dword ptr [edx + 0x122c]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058b060]
            fxch st(2)
            fmul qword ptr [gMatchDouble_0058b068]
            fld dword ptr [gMatchFloat_0058b070]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058b060]
            fxch st(4)
            fmul dword ptr [gFLOAT_0058b060]
            fxch st(1)
            fsubp st(3), st(0)
            fxch st(3)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            fnstsw ax
            fstp dword ptr [esp + 0x20]
            test ah, 1
            fstp dword ptr [esp + 0x44]
            je L004fa78f
            fld dword ptr [ecx + 0x50]
            jmp L004fa7a3
    L004fa78f:
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 0x41
            jne L004fa7af
            fld dword ptr [ecx + 0x44]
    L004fa7a3:
            fsub dword ptr [esp + 0x24]
            fdiv dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x44]
    L004fa7af:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gFLOAT_0058b008]
            fld dword ptr [gMatchFloat_0058b070]
            fnstsw ax
            test ah, 1
            je L004fa7cd
            fstp st(0)
            fld dword ptr [ecx + 0x48]
            jmp L004fa7e3
    L004fa7cd:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 0x41
            jne L004fa7eb
            fstp st(0)
            fld dword ptr [ecx + 0x3c]
    L004fa7e3:
            fsub dword ptr [esp + 0x1c]
            fdiv dword ptr [esp + 0x10]
    L004fa7eb:
            fld dword ptr [esp + 0x44]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L004fa7fe
            fstp st(0)
            fld dword ptr [esp + 0x44]
    L004fa7fe:
            fld st(0)
            fmul dword ptr [esp + 0x10]
            mov ecx, dword ptr [esi + 0x10]
            lea edx, [esp + 0x1c]
            add ecx, 0x2c
            lea eax, [esp + 0x28]
            fstp dword ptr [esp + 0x28]
            push ecx
            push edx
            fld st(0)
            fmul dword ptr [esp + 0x1c]
            push eax
            fstp dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x28]
            fadd dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fadd dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fadd dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x30]
            call BrMatrix34ApplyP
            mov ecx, dword ptr [esi + 0x10]
            add esp, 0xc
            add ecx, 0x2c
            lea edx, [esp + 0x10]
            push ecx
            lea eax, [esp + 0x38]
            push edx
            push eax
            call BrMatrix34ApplyV
            mov esi, dword ptr [esi + edi*4 + 0x1274]
            mov eax, dword ptr [gDust_rotate]
            add esp, 0xc
            lea ecx, [esi + esi*4]
            mov edx, dword ptr [ecx*8 + gCurrent_race+0xf28]
            mov ecx, dword ptr [gNum_dust_tables]
            lea eax, [edx + eax - 2]
            cmp eax, ecx
            jl L004fa89a
    L004fa894:
            sub eax, ecx
            cmp eax, ecx
            jge L004fa894
    L004fa89a:
            fld dword ptr [esp + 0xc]
            add eax, 8
            lea edx, [esp + 0x34]
            fadd st(0), st(0)
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            lea ecx, [esp + 0x34]
            call CreatePuffOfSmoke
            pop edi
            pop esi
            pop ebx
            add esp, 0x34
            ret 4
    L004fa8c3:
            pop edi
            pop esi
            fstp st(0)
            pop ebx
            add esp, 0x34
            ret 4
            nop
            nop
    }
}
