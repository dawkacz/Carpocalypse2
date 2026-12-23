/* Original assembly of MoveAndCollideCar. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004168c0
void C2_NAKED C2_HOOK_FASTCALL MoveAndCollideCar(tCar_spec* pCar, br_scalar pDt) {
    __asm {
            sub esp, 0x18
            push ebx
            push esi
            mov esi, ecx
            push edi
            fld dword ptr [esi + 0xc4]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            jne L004168e5
            mov eax, dword ptr [esi + 0xc4]
            mov dword ptr [esp + 0x28], eax
    L004168e5:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041701b
            mov eax, dword ptr [gCar_flying]
            xor ebx, ebx
            cmp eax, ebx
            je L00416911
            cmp esi, dword ptr [gCar_to_view]
            je L0041701b
    L00416911:
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [esi + 0x159c], ebx
            cmp dword ptr [ecx + 0x250], 0x461c4000
            je L0041692b
            call TestAutoSpecialVolume
    L0041692b:
            mov ecx, dword ptr [esi + 8]
            call MungeSpecialVolume
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x50]
            fmul dword ptr [gFloat_005896b4]
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x54]
            fmul dword ptr [gFloat_005896b4]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x58]
            fmul dword ptr [gFloat_005896b4]
            fstp dword ptr [eax + 0x58]
            cmp byte ptr [esi + 0x18c8], bl
            je L00416bd4
            mov eax, dword ptr [esi + 8]
            cmp byte ptr [eax + 0xec], bl
            jne L004169a8
            mov ecx, dword ptr [eax + 0x258]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [gFlyCarAccelerationRate2]
            cmp ecx, ebx
            je L00416998
            fmul dword ptr [ecx + 0x88]
            fld dword ptr [eax + 0x6c]
            fxch st(1)
            jmp L0041699d
    L00416998:
            fld dword ptr [eax + 0x6c]
            fxch st(1)
    L0041699d:
            fmul qword ptr [gDouble_00589688]
            fsubp st(1), st(0)
            fstp dword ptr [eax + 0x6c]
    L004169a8:
            cmp byte ptr [esi + 0x18c8], 2
            jne L00416fc3
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [gCamera]
            add edx, 0x2c
            lea eax, [esp + 0x18]
            mov ecx, dword ptr [ecx]
            add ecx, 0x2c
            push ecx
            push edx
            push eax
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            add esp, 0xc
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFloat_005895e8]
            fnstsw ax
            test ah, 0x41
            jne L00416a36
            fdivr qword ptr [gZero]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            jmp L00416a50
    L00416a36:
            fstp st(0)
            mov dword ptr [esp + 0x18], 0x3f800000
            mov dword ptr [esp + 0x1c], 0
            mov dword ptr [esp + 0x20], 0
    L00416a50:
            test dword ptr [esi + 0x12d0], 0x80000
            je L00416a83
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x18]
            fadd dword ptr [eax + 0x74]
            fstp dword ptr [eax + 0x74]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x1c]
            fadd dword ptr [eax + 0x78]
            fstp dword ptr [eax + 0x78]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x7c]
    L00416a83:
            test dword ptr [esi + 0x12d0], 0x40000
            je L00416ab6
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x74]
            fsub dword ptr [esp + 0x18]
            fstp dword ptr [eax + 0x74]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x78]
            fsub dword ptr [esp + 0x1c]
            fstp dword ptr [eax + 0x78]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x7c]
            fsub dword ptr [esp + 0x20]
            fstp dword ptr [eax + 0x7c]
    L00416ab6:
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [ecx + 0x1a8]
            fld dword ptr [ecx + 0x1ac]
            fld dword ptr [ecx + 0x1b0]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFloat_005895e8]
            fnstsw ax
            test ah, 0x41
            jne L00416b30
            fdivr qword ptr [gZero]
            fld dword ptr [ecx + 0x1a8]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ecx + 0x1ac]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 0x1b0]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            jmp L00416b4a
    L00416b30:
            fstp st(0)
            mov dword ptr [esp + 0x18], 0x3f800000
            mov dword ptr [esp + 0x1c], 0
            mov dword ptr [esp + 0x20], 0
    L00416b4a:
            test dword ptr [esi + 0x12d0], 0x20000
            je L00416b7a
            fld dword ptr [esp + 0x18]
            fadd dword ptr [ecx + 0x74]
            fstp dword ptr [ecx + 0x74]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x1c]
            fadd dword ptr [eax + 0x78]
            fstp dword ptr [eax + 0x78]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x7c]
    L00416b7a:
            test dword ptr [esi + 0x12d0], 0x10000
            je L00416bad
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x74]
            fsub dword ptr [esp + 0x18]
            fstp dword ptr [eax + 0x74]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x78]
            fsub dword ptr [esp + 0x1c]
            fstp dword ptr [eax + 0x78]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x7c]
            fsub dword ptr [esp + 0x20]
            fstp dword ptr [eax + 0x7c]
    L00416bad:
            test dword ptr [esi + 0x12d0], 0x100000
            je L00416fc3
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x74], ebx
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x78], ebx
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x7c], ebx
            jmp L00416fc3
    L00416bd4:
            cmp esi, ebx
            je L00416fb7
            mov eax, dword ptr [esi + 0xc]
            cmp eax, 7
            jl L00416fb7
            mov ecx, dword ptr [gCar_flying]
            mov edi, dword ptr [esp + 0x28]
            cmp ecx, ebx
            je L00416c03
            cmp eax, 8
            jne L00416c03
            mov dword ptr [esi + 0x12b8], ebx
            jmp L00416c0b
    L00416c03:
            push edi
            mov ecx, esi
            call CalcEngineForce
    L00416c0b:
            mov ecx, esi
            push edi
            call CalcForce
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [ecx + 0x48]
            fld dword ptr [eax + 0x68]
            fld dword ptr [ecx + 0x44]
            fld dword ptr [eax + 0x70]
            fxch st(3)
            fmulp st(4), st(0)
            mov eax, dword ptr [esi + 0x135c]
            fmulp st(1), st(0)
            cmp eax, ebx
            mov dword ptr [esp + 0xc], eax
            faddp st(2), st(0)
            fmul dword ptr [ecx + 0x4c]
            faddp st(1), st(0)
            fchs
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x10]
            jne L00416c57
            fld dword ptr [gFlyCarZero]
            jmp L00416c65
    L00416c57:
            fld dword ptr [esp + 0x10]
            fdiv dword ptr [esi + 0x1368]
            fidiv dword ptr [esp + 0xc]
    L00416c65:
            fcom dword ptr [gFlyCarZero]
            fstp dword ptr [esi + 0x1344]
            fnstsw ax
            test ah, 1
            je L00416c84
            mov dword ptr [esi + 0x1344], ebx
            mov dword ptr [esi + 0x135c], ebx
    L00416c84:
            mov eax, dword ptr [esi + 0x12e8]
            mov edx, 0x40000
            cmp eax, ebx
            je L00416caf
            mov ecx, dword ptr [esi + 0x11f8]
            and ecx, 2
            inc ecx
            jne L00416cab
            cmp dword ptr [esi + 0x135c], ebx
            jne L00416e2c
    L00416cab:
            cmp eax, ebx
            jne L00416cc1
    L00416caf:
            fld dword ptr [esi + 0x12bc]
            fmul dword ptr [esi + 0x136c]
            fst dword ptr [esp + 0xc]
            jmp L00416ce5
    L00416cc1:
            fild dword ptr [esi + 0x135c]
            fld dword ptr [esi + 0x12bc]
            fmul dword ptr [esi + 0x136c]
            fxch st(1)
            fmul dword ptr [esi + 0x12b8]
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fsubr dword ptr [esp + 0xc]
    L00416ce5:
            mov ecx, dword ptr [esi + 0x135c]
            cmp ecx, ebx
            jne L00416d55
            fstp st(0)
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gF1000]
            fnstsw ax
            test ah, 0x41
            jne L00416d4f
            mov eax, dword ptr [esi + 0x12d0]
            test eax, 0x100000
            jne L00416d4f
            test eax, edx
            jne L00416d1d
            cmp dword ptr [esi + 0x12dc], ebx
            jle L00416d4f
    L00416d1d:
            cmp dword ptr [gCountdown], ebx
            jne L00416d4f
            fld dword ptr [esp + 0x10]
            fdiv dword ptr [esi + 0x1368]
            and eax, 0x1000000
            neg eax
            sbb eax, eax
            and al, 0xfe
            inc eax
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esi + 0x135c], eax
            fidiv dword ptr [esp + 0x14]
            fstp dword ptr [esi + 0x1344]
    L00416d4f:
            fld dword ptr [esp + 0xc]
            jmp L00416d9c
    L00416d55:
            cmp ecx, 2
            jge L00416d9c
            test dword ptr [esi + 0x12d0], 0x80000
            jne L00416d6e
            cmp dword ptr [esi + 0x12e0], ebx
            jle L00416d9c
    L00416d6e:
            fld dword ptr [esp + 0x10]
            fabs
            fcomp dword ptr [gOne]
            fnstsw ax
            test ah, 1
            je L00416d9c
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gF1000]
            fnstsw ax
            test ah, 0x41
            jne L00416d9c
            neg ecx
            mov dword ptr [esi + 0x135c], ecx
    L00416d9c:
            fld st(0)
            fdiv dword ptr [esi + 0x136c]
            cmp dword ptr [esi + 0x12c4], ebx
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esi + 0x1340]
            fxch st(1)
            fmul qword ptr [gMatchDouble_005896c0]
            fsubp st(1), st(0)
            fst dword ptr [esp + 0x28]
            fstp dword ptr [esi + 0x1340]
            je L00416e11
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L00416e13
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [esi + 0x1344]
            fnstsw ax
            test ah, 0x41
            jne L00416e13
            cmp dword ptr [esi + 0x135c], ebx
            je L00416e13
            fld dword ptr [esi + 0x1344]
            fcomp dword ptr [gF1000]
            fnstsw ax
            test ah, 0x41
            jne L00416e13
            mov eax, dword ptr [esi + 0x1344]
            mov dword ptr [esi + 0x1340], eax
            jmp L00416e13
    L00416e11:
            fstp st(0)
    L00416e13:
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            je L00416e2c
            mov dword ptr [esi + 0x1340], ebx
    L00416e2c:
            mov ecx, dword ptr [esi + 0x11f8]
            and ecx, 2
            jne L00416e93
    L00416e37:
            fld dword ptr [esi + 0x1344]
            fcomp dword ptr [gMatchFloat_005896c8]
            fnstsw ax
            test ah, 0x41
            jne L00416e93
            mov eax, dword ptr [esi + 0x135c]
            mov edi, dword ptr [esi + 0x1364]
            cmp eax, edi
            mov dword ptr [esp + 0xc], eax
            jge L00416e93
            cmp eax, ebx
            jle L00416e93
            cmp dword ptr [esi + 0x1360], ebx
            jne L00416e93
            fild dword ptr [esp + 0xc]
            inc eax
            cmp ecx, ebx
            mov dword ptr [esp + 0x28], eax
            mov dword ptr [esi + 0x135c], eax
            fild dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esi + 0x1344]
            fxch st(1)
            fdivp st(1), st(0)
            fstp dword ptr [esi + 0x1344]
            je L00416e37
    L00416e93:
            mov eax, dword ptr [esi + 0x135c]
            mov ecx, 1
            cmp eax, ecx
            jle L00416ef0
    L00416ea2:
            fld dword ptr [esi + 0x1344]
            fcomp dword ptr [gMatchFloat_005896cc]
            fnstsw ax
            test ah, 1
            je L00416ef0
            cmp dword ptr [esi + 0x1360], ebx
            jne L00416ef0
            mov eax, dword ptr [esi + 0x135c]
            mov dword ptr [esp + 0xc], eax
            dec eax
            fild dword ptr [esp + 0xc]
            mov dword ptr [esp + 0x28], eax
            cmp eax, ecx
            fild dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esi + 0x1344]
            fxch st(1)
            mov dword ptr [esi + 0x135c], eax
            fdivp st(1), st(0)
            fstp dword ptr [esi + 0x1344]
            jg L00416ea2
    L00416ef0:
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gFloat_005896d0]
            fnstsw ax
            test ah, 1
            je L00416f3c
            fld dword ptr [esi + 0x1344]
            fcomp dword ptr [gFloat_005896d0]
            fnstsw ax
            test ah, 1
            je L00416f3c
            cmp dword ptr [esi + 0x135c], ecx
            jg L00416f3c
            test dword ptr [esi + 0x12d0], edx
            jne L00416f3c
            cmp dword ptr [esi + 0x12dc], ebx
            jg L00416f3c
            cmp dword ptr [esi + 0x1360], ebx
            jne L00416f44
            mov dword ptr [esi + 0x135c], ebx
    L00416f3c:
            cmp dword ptr [esi + 0x1360], ebx
            je L00416f8c
    L00416f44:
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gMatchFloat_005896c8]
            fnstsw ax
            test ah, 1
            je L00416f8c
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gFloat_005896d0]
            fnstsw ax
            test ah, 0x41
            jne L00416f8c
            cmp dword ptr [esi + 0x135c], 2
            jl L00416f86
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gMatchFloat_005896cc]
            fnstsw ax
            test ah, 1
            jne L00416f8c
    L00416f86:
            mov dword ptr [esi + 0x1360], ebx
    L00416f8c:
            fld dword ptr [esi + 0x1340]
            fcomp dword ptr [gMatchFloat_005896c8]
            fnstsw ax
            test ah, 1
            jne L00416fc3
            test dword ptr [esi + 0x12d0], edx
            jne L00416faf
            cmp dword ptr [esi + 0x12dc], ebx
            jle L00416fc3
    L00416faf:
            mov dword ptr [esi + 0x1360], ebx
            jmp L00416fc3
    L00416fb7:
            mov ecx, dword ptr [esp + 0x28]
            push ecx
            mov ecx, esi
            call CalcForce
    L00416fc3:
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x50]
            fmul dword ptr [gFloat_005896d4]
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x54]
            fmul dword ptr [gFloat_005896d4]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x58]
            fmul dword ptr [gFloat_005896d4]
            fstp dword ptr [eax + 0x58]
            mov eax, dword ptr [esi + 8]
            lea edx, [eax + 0x8c]
            add eax, 0x14
            push edx
            push eax
            lea eax, [esi + 0x4c]
            push eax
            call BrMatrix34ApplyP
            add esp, 0xc
            xor edi, edi
    L0041700c:
            mov edx, edi
            mov ecx, esi
            call SkidMark
            inc edi
            cmp edi, 4
            jl L0041700c
    L0041701b:
            pop edi
            pop esi
            pop ebx
            add esp, 0x18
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
            nop
            nop
    }
}
