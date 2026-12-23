/* Original assembly of ApplyNonCarTumble. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00417fb0
void C2_NAKED C2_HOOK_FASTCALL ApplyNonCarTumble(tPhysics_object* pObject, br_vector3* pV, br_scalar pTumbleFactor, br_scalar pTumbleThreshold) {
    __asm {
            sub esp, 0x20
            push esi
            mov esi, ecx
            mov al, byte ptr [esi + 0x1dd]
            test al, al
            jne L00417fce
            mov al, byte ptr [esi + 0xec]
            test al, al
            je L00418227
    L00417fce:
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            _emit 0xd9
        _emit 0x02
            fxch st(2)
            fst dword ptr [esp + 4]
            fxch st(1)
            fst dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fst dword ptr [esp + 8]
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L00418227
            xor eax, eax
            push edx
            mov ax, word ptr [esi + 0x174]
            lea ecx, [esp + 0x10]
            lea edx, [eax + eax*4]
            shl edx, 4
            add edx, offset gFace_list__car+0x34
            call DRVector3SafeCross
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFloat_005895e8]
            fnstsw ax
            test ah, 0x41
            jne L00418097
            fdivr qword ptr [gZero]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x14]
            jmp L004180b1
    L00418097:
            fstp st(0)
            mov dword ptr [esp + 0xc], 0x3f800000
            mov dword ptr [esp + 0x10], 0
            mov dword ptr [esp + 0x14], 0
    L004180b1:
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0xc]
            add eax, 0x2c
            lea edx, [esp + 0x18]
            push eax
            push ecx
            push edx
            call BrMatrix34TApplyV
            fld dword ptr [esi + 0x78]
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esi + 0x7c]
            fmul dword ptr [esp + 0x2c]
            add esp, 0xc
            faddp st(1), st(0)
            fld dword ptr [esi + 0x74]
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fcomp qword ptr [gMatchDouble_00589780]
            fnstsw ax
            test ah, 0x41
            je L00418227
            fld dword ptr [esp + 8]
            fsqrt
            lea edx, [esi + 8]
            xor eax, eax
            fld dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x34]
            fld dword ptr [esi + 0x38]
            fxch st(2)
            fsub dword ptr [esi + 0x24]
            fxch st(1)
            fsub dword ptr [esi + 0x28]
            fxch st(2)
            fsub dword ptr [esi + 0x2c]
            fxch st(3)
            fsub dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
    L0041812e:
            fld dword ptr [esp + eax + 0xc]
            fmul dword ptr [gFloat_00589650]
            _emit 0xd9
        _emit 0x02
            fld dword ptr [esp + eax + 0x18]
            lea ecx, [esp + eax + 0x18]
            add eax, 4
            fmulp st(2), st(0)
            add edx, 4
            cmp eax, 0xc
            fdivp st(1), st(0)
            _emit 0xd9
        _emit 0x19
            jl L0041812e
            fld dword ptr [esp + 0x28]
            fmul dword ptr [gFloat_00589788]
            fld dword ptr [esi + 4]
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmulp st(3), st(0)
            fld dword ptr [esp + 0x20]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fadd dword ptr [esi + 0x74]
            fxch st(1)
            fadd dword ptr [esi + 0x78]
            fxch st(2)
            fadd dword ptr [esi + 0x7c]
            fxch st(1)
            fstp st(3)
            fld st(2)
            fxch st(1)
            fld st(2)
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fxch st(1)
            fst dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            faddp st(1), st(0)
            fld st(3)
            fld st(3)
            fxch st(3)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esi + 0x74]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fcomp dword ptr [gMatchFloat_0058978c]
            fxch st(1)
            fstp dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x7c]
            fnstsw ax
            test ah, 0x41
            jne L00418223
            fld dword ptr [gMatchFloat_0058978c]
            fdiv dword ptr [esp + 0x28]
            fsqrt
            fld dword ptr [esp + 0x2c]
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fstp dword ptr [esi + 0x74]
            fxch st(2)
            fstp dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x7c]
            fstp st(0)
            pop esi
            add esp, 0x20
            ret 8
    L00418223:
            fstp st(0)
            fstp st(0)
    L00418227:
            pop esi
            add esp, 0x20
            ret 8
            nop
            nop
    }
}
