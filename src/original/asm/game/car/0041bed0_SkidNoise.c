/* Original assembly of SkidNoise. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0041bed0
void C2_NAKED C2_HOOK_FASTCALL SkidNoise(tCar_spec* pCar, int pSide, br_scalar pV, int pMaterial_index) {
    __asm {
            sub esp, 0x3c
            push ebx
            push ebp
            push esi
            mov ebx, edx
            mov esi, ecx
            push edi
            mov edx, 1
            xor ecx, ecx
            call IRandomBetween
            fld dword ptr [esp + 0x50]
            fcomp dword ptr [gFloat_005897c4]
            mov edi, eax
            fnstsw ax
            test ah, 1
            jne L0041c19a
            mov eax, dword ptr [esp + 0x54]
            lea ebp, [eax + eax*4]
            shl ebp, 3
            cmp dword ptr [ebp + gCurrent_race+0xf18], -1
            je L0041c19a
            mov edx, 4
            xor ecx, ecx
            call IRandomBetween
            test eax, eax
            jne L0041c19a
            fld dword ptr [esp + 0x50]
            fmul dword ptr [gFlyCarAccelerationRate2]
            call _ftol
            mov dword ptr [edi*4 + 0x679408], eax
            lea eax, [ebx + 0x183]
            lea ecx, [ebx + ebx*2]
            lea eax, [eax + eax*2]
            mov edx, dword ptr [esi + ecx*4 + 0x122c]
            fld dword ptr [esi + eax*4]
            lea eax, [esi + ecx*4]
            mov dword ptr [esp + 0x24], edx
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x1228]
            mov eax, dword ptr [esi + 0x10]
            lea ecx, [esp + 0x1c]
            fsub dword ptr [esi + ebx*4 + 0x1264]
            add eax, 0x2c
            lea edx, [esp + 0x28]
            push eax
            push ecx
            push edx
            fstp dword ptr [esp + 0x2c]
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x34]
            fmul dword ptr [gFloat_005896d4]
            mov ecx, dword ptr [edi*4 + gSkid_tag]
            add esp, 0xc
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [gFloat_005896d4]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [gFloat_005896d4]
            fstp dword ptr [esp + 0x30]
            call DRS3SoundStillPlaying
            test eax, eax
            je L0041bfd7
            test esi, esi
            je L0041c02f
            cmp dword ptr [esi + 0xc], 8
            jne L0041c02f
            cmp dword ptr [edi*4 + gLast_car_to_skid], esi
            je L0041c02f
    L0041bfd7:
            push 0x10000
            mov edx, 0x14000
            mov ecx, 0xc000
            call IRandomBetween
            lea ecx, [esi + 0x13cc]
            lea edx, [esp + 0x2c]
            push eax
            mov eax, dword ptr [edi*4 + 0x679408]
            push eax
            push 1
            push ecx
            push edx
            mov edx, 4
            xor ecx, ecx
            call IRandomBetween
            mov ecx, dword ptr [gXXX_outlet]
            mov edx, eax
            add edx, 0x2328
            call DRS3StartSound3D
            mov dword ptr [edi*4 + gSkid_tag], eax
            mov dword ptr [edi*4 + gLast_car_to_skid], esi
    L0041c02f:
            cmp dword ptr [ebp + gCurrent_race+0xf28], 1
            jne L0041c19a
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x7c]
            fld dword ptr [eax + 0x78]
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fsubp st(1), st(0)
            fld dword ptr [esi + 0x1350]
            fld dword ptr [esi + 0x134c]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fld dword ptr [eax + 0x74]
            fld dword ptr [eax + 0x7c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fsubp st(1), st(0)
            fld dword ptr [esi + 0x1348]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [eax + 0x78]
            fld dword ptr [eax + 0x74]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fsubp st(1), st(0)
            fld dword ptr [esi + 0x1348]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x1b0]
            fld dword ptr [eax + 0x1ac]
            fmul dword ptr [gFloat_005896b4]
            fld st(0)
            fxch st(2)
            fmul dword ptr [gFloat_005896b4]
            fst dword ptr [esp + 0x48]
            fld dword ptr [eax + 0x1a8]
            fmul dword ptr [gFloat_005896b4]
            fadd dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x10]
            fxch st(2)
            fadd dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x14]
            fxch st(5)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fadd dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esi + 0x134c]
            fxch st(4)
            fstp dword ptr [esp + 0x18]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(1), st(0)
            fxch st(3)
            faddp st(3), st(0)
            fxch st(2)
            fchs
            fstp dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            mov eax, dword ptr [esi + 0x10]
            lea ecx, [esp + 0x10]
            fstp dword ptr [esp + 0x38]
            add eax, 0x2c
            lea edx, [esp + 0x34]
            fstp st(0)
            fld dword ptr [esi + 0x1350]
            fmul dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x34]
            fadd dword ptr [esp + 0x10]
            fxch st(1)
            fadd dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x3c]
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            push eax
            push ecx
            fstp dword ptr [esp + 0x20]
            push edx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x5c]
            fmul dword ptr [gMatchFloat_00589804]
            add esp, 0xc
            lea edx, [esp + 0x34]
            push 4
            push 0x3f800000
            push ecx
            lea ecx, [esp + 0x34]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call CreatePuffOfSmoke
    L0041c19a:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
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
    }
}
