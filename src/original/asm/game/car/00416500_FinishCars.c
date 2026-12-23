/* Original assembly of FinishCars. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00416500
void C2_NAKED C2_HOOK_FASTCALL FinishCars(tU32 pLast_frame_time, tU32 pTime) {
    __asm {
            sub esp, 0x2c
            mov eax, dword ptr [gCar_flying]
            push ebx
            push ebp
            push esi
            xor ebx, ebx
            mov esi, ecx
            cmp eax, ebx
            push edi
            mov dword ptr [esp + 0x20], edx
            mov dword ptr [esp + 0x24], esi
            je L00416539
            mov eax, dword ptr [gCar_to_view]
            mov eax, dword ptr [eax + 8]
            mov edx, dword ptr [eax]
            lea ecx, [eax + 0x8c]
            add edx, 0x2c
            push ecx
            push edx
            call BrMatrix34Copy
            add esp, 8
    L00416539:
            mov eax, dword ptr [gNum_cars_and_non_cars]
            mov dword ptr [esp + 0x18], ebx
            cmp eax, ebx
            jle L004167a1
            mov dword ptr [esp + 0x14], 0x74c7c0
    L00416552:
            mov eax, dword ptr [esp + 0x14]
            mov esi, dword ptr [eax]
            mov ecx, dword ptr [esi + 0x10]
            mov edx, dword ptr [esi + 8]
            add ecx, 0x2c
            add edx, 0x14
            push ecx
            lea eax, [esi + 0x4c]
            push edx
            push eax
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0x7c]
            mov dword ptr [esp + 0x28], edx
            mov ecx, dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x70]
            fld dword ptr [eax + 0x68]
            fst dword ptr [esp + 0x1c]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul st(0), st(2)
            add esp, 0xc
            faddp st(1), st(0)
            fld dword ptr [esp + 0x1c]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_005895fc]
            fxch st(1)
            fcomp dword ptr [gFloat_005896ac]
            fstp dword ptr [esi + 0x7c]
            fnstsw ax
            fstp st(0)
            fld dword ptr [ecx + 0x44]
            fchs
            fstp dword ptr [esp + 0x30]
            mov ecx, dword ptr [esi + 0x10]
            test ah, 1
            fld dword ptr [ecx + 0x48]
            fchs
            fstp dword ptr [esp + 0x34]
            mov edx, dword ptr [esi + 0x10]
            fld dword ptr [edx + 0x4c]
            fchs
            fstp dword ptr [esp + 0x38]
            je L004165f5
            fld dword ptr [esi + 0x7c]
            fcomp dword ptr [gFloat_005896ac]
            fnstsw ax
            test ah, 0x41
            jne L004165f5
            mov dword ptr [esi + 0x7c], 0x38d1b717
    L004165f5:
            fld dword ptr [esi + 0x7c]
            fcomp dword ptr [gFloat_005896ac]
            fnstsw ax
            test ah, 0x41
            jne L0041667b
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [ecx + 0x68]
            fld dword ptr [ecx + 0x6c]
            fld dword ptr [ecx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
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
            jne L0041666a
            fdivr qword ptr [gZero]
            fld dword ptr [ecx + 0x68]
            fmul st(0), st(1)
            fstp dword ptr [esi + 0x70]
            fld dword ptr [ecx + 0x6c]
            fmul st(0), st(1)
            fstp dword ptr [esi + 0x74]
            fld dword ptr [ecx + 0x70]
            fmul st(0), st(1)
            fstp dword ptr [esi + 0x78]
            fstp st(0)
            jmp L004166e1
    L0041666a:
            fstp st(0)
            mov dword ptr [esi + 0x70], 0x3f800000
            mov dword ptr [esi + 0x74], ebx
            mov dword ptr [esi + 0x78], ebx
            jmp L004166e1
    L0041667b:
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x70]
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            faddp st(2), st(0)
            lea edi, [esi + 0x70]
            faddp st(1), st(0)
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            jne L004166b8
            push 0xbf800000
            push ebx
            lea eax, [esp + 0x38]
            push ebx
            push eax
            jmp L004166c4
    L004166b8:
            push 0x3f800000
            push ebx
            lea ecx, [esp + 0x38]
            push ebx
            push ecx
    L004166c4:
            call BrVector3SetFloat
            mov edx, dword ptr [esi + 0x10]
            add esp, 0x10
            add edx, 0x2c
            lea eax, [esp + 0x30]
            push edx
            push eax
            push edi
            call BrMatrix34ApplyV
            add esp, 0xc
    L004166e1:
            cmp esi, ebx
            je L0041677b
            cmp dword ptr [esi + 0xc], 5
            jle L0041677b
            mov eax, dword ptr [esi + 8]
            mov ecx, esi
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul dword ptr [gMatchFloat_005895fc]
            fstp dword ptr [esi + 0x4a4]
            call CalcGraphicalWheelStuff
            lea ebp, [esi + 0x1274]
            xor edi, edi
    L00416734:
            fld dword ptr [ebp - 0x10]
            mov ecx, edi
            sar ecx, 1
            fcomp dword ptr [esi + ecx*4 + 0x1218]
            fnstsw ax
            test ah, 1
            je L00416772
            mov eax, dword ptr [ebp]
            lea edx, [eax + eax*4]
            cmp dword ptr [edx*8 + gCurrent_race+0xf28], 2
            jl L00416772
            mov eax, dword ptr [esi + 8]
            cmp byte ptr [eax + 0xec], bl
            jne L00416772
            mov ecx, dword ptr [esp + 0x20]
            mov edx, edi
            push ecx
            mov ecx, esi
            call GenerateContinuousSmoke
    L00416772:
            inc edi
            add ebp, 4
            cmp edi, 4
            jl L00416734
    L0041677b:
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gNum_cars_and_non_cars]
            inc eax
            add edx, 4
            cmp eax, ecx
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x14], edx
            jl L00416552
            mov esi, dword ptr [esp + 0x24]
    L004167a1:
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            cmp ecx, esi
            jbe L004168b8
            mov edx, dword ptr [gCar_to_view]
            fld dword ptr [edx + 0x7c]
            fcomp dword ptr [gFloat_005896ac]
            fnstsw ax
            test ah, 0x41
            jne L004168b8
            mov eax, dword ptr [edx + 8]
            sub ecx, esi
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x24], ecx
            fild qword ptr [esp + 0x24]
            fld dword ptr [gCar_to_view_original_v+0x4]
            fld dword ptr [gCar_to_view_original_v]
            fsub dword ptr [eax + 0x68]
            fxch st(2)
            fmul dword ptr [gMatchFloat_005896b0]
            fxch st(1)
            fsub dword ptr [eax + 0x6c]
            fld dword ptr [gCar_to_view_original_v+0x8]
            fsub dword ptr [eax + 0x70]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fmul st(0), st(2)
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(3)
            fst dword ptr [esp + 0x28]
            fxch st(3)
            fadd dword ptr [eax + 0x68]
            fxch st(3)
            fadd dword ptr [eax + 0x6c]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fadd dword ptr [eax + 0x70]
            fxch st(3)
            fstp st(2)
            fld st(1)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            fld st(4)
            fmul st(0), st(5)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFloat_005895e8]
            fxch st(2)
            fxch st(3)
            fxch st(1)
            fxch st(2)
            fnstsw ax
            test ah, 0x41
            jne L00416897
            fdivr qword ptr [gZero]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [edx + 0x70]
            mov edx, dword ptr [gCar_to_view]
            fxch st(1)
            fstp dword ptr [edx + 0x74]
            mov eax, dword ptr [gCar_to_view]
            fstp dword ptr [eax + 0x78]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret
    L00416897:
            mov dword ptr [edx + 0x70], 0x3f800000
            mov ecx, dword ptr [gCar_to_view]
            fstp st(0)
            fstp st(0)
            mov dword ptr [ecx + 0x74], ebx
            mov edx, dword ptr [gCar_to_view]
            fstp st(0)
            fstp st(0)
            mov dword ptr [edx + 0x78], ebx
    L004168b8:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret
    }
}
