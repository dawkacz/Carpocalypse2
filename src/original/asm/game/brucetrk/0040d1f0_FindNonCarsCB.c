/* Original assembly of FindNonCarsCB. brucetrk.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040d1f0
intptr_t C2_NAKED C2_HOOK_CDECL FindNonCarsCB(br_actor* pActor, void* pData) {
    __asm {
            sub esp, 0x10c
            push ebx
            push esi
            mov esi, dword ptr [esp + 0x118]
            push edi
            mov ecx, esi
            call SetSmashableModel
            mov eax, dword ptr [esi + 0x14]
            cmp byte ptr [eax], 0x26
            jne L0040d232
            mov ecx, dword ptr [esi + 0x18]
            test ecx, ecx
            jne L0040d232
            push eax
            lea eax, [esp + 0x1c]
            push offset gMatchFloat_0058f5a8
            push eax
            call sprintf
            add esp, 0xc
            lea ecx, [esp + 0x18]
            call PDFatalError
    L0040d232:
            mov ecx, dword ptr [esi + 0x14]
            cmp byte ptr [ecx], 0x26
            jne L0040d4bd
            mov al, byte ptr [ecx + 1]
            cmp al, 0x30
            jl L0040d4bd
            cmp al, 0x39
            jg L0040d4bd
            movsx eax, byte ptr [ecx + 4]
            lea edx, [eax + eax*4]
            movsx eax, byte ptr [ecx + 5]
            lea eax, [eax + edx*2]
            lea edx, [eax + eax*4]
            movsx eax, byte ptr [ecx + 6]
            lea eax, [eax + edx*2]
            lea edx, [eax + eax*4]
            movsx eax, byte ptr [ecx + 7]
            lea edi, [eax + edx*2 - 0xd050]
            test edi, edi
            jl L0040d4ae
            mov ebx, dword ptr [esp + 0x120]
            cmp edi, dword ptr [ebx + 0x1c]
            jge L0040d4ae
            fld dword ptr [esi + 0x2c]
            fld dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x34]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esi + 0x38]
            fxch st(4)
            faddp st(2), st(0)
            fld dword ptr [esi + 0x3c]
            fld dword ptr [esi + 0x44]
            fld dword ptr [esi + 0x48]
            fxch st(3)
            faddp st(4), st(0)
            fxch st(5)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fcomp qword ptr [gMatchDouble_005893c8]
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(4)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(4)
            faddp st(2), st(0)
            fld dword ptr [esi + 0x40]
            fld dword ptr [esi + 0x4c]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            faddp st(5), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(2), st(0)
            fnstsw ax
            faddp st(3), st(0)
            test ah, 1
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fstp st(0)
            jne L0040d35b
            fld dword ptr [esp + 0x10]
            fcomp qword ptr [gMatchDouble_005893c8]
            fnstsw ax
            test ah, 1
            jne L0040d35b
            fld dword ptr [esp + 0xc]
            fcomp qword ptr [gMatchDouble_005893c8]
            fnstsw ax
            test ah, 1
            je L0040d375
    L0040d35b:
            push ecx
            push offset gMatchFloat_0058f58c
            call dr_dprintf
            fld dword ptr [esi + 0x50]
            fsub dword ptr [gMatchFloat_005893d0]
            add esp, 8
            fstp dword ptr [esi + 0x50]
    L0040d375:
            fld dword ptr [esp + 0x14]
            fcomp qword ptr [gMatchDouble_005893d8]
            fnstsw ax
            test ah, 0x41
            je L0040d3ac
            fld dword ptr [esp + 0x10]
            fcomp qword ptr [gMatchDouble_005893d8]
            fnstsw ax
            test ah, 0x41
            je L0040d3ac
            fld dword ptr [esp + 0xc]
            fcomp qword ptr [gMatchDouble_005893d8]
            fnstsw ax
            test ah, 0x41
            jne L0040d495
    L0040d3ac:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0xc]
            fxch st(2)
            fsqrt
            fxch st(1)
            fsqrt
            fxch st(2)
            fsqrt
            fld st(1)
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(3)
            fdivr qword ptr [gMatchDouble_005893e0]
            fxch st(1)
            fdivr qword ptr [gMatchDouble_005893e0]
            fxch st(3)
            fdivr qword ptr [gMatchDouble_005893e0]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fld dword ptr [esi + 0x2c]
            fld dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x34]
            fxch st(6)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x38]
            fxch st(4)
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esi + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0xc]
            fld dword ptr [esi + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fstp dword ptr [esi + 0x2c]
            fld dword ptr [esi + 0x44]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fstp dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x48]
            fxch st(6)
            fmul dword ptr [esp + 0x14]
            fstp dword ptr [esi + 0x34]
            fld dword ptr [esi + 0x4c]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fstp dword ptr [esi + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0xc]
            fxch st(5)
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esi + 0x3c]
            fxch st(1)
            fstp dword ptr [esi + 0x40]
            mov ecx, dword ptr [esi + 0x14]
            fxch st(3)
            fstp dword ptr [esi + 0x44]
            fstp dword ptr [esi + 0x48]
            fxch st(1)
            fstp dword ptr [esi + 0x4c]
            push ecx
            push offset gMatchFloat_0058f570
            fstp st(0)
            call dr_dprintf
            add esp, 8
    L0040d495:
            mov edx, dword ptr [ebx + 0x20]
            xor eax, eax
            mov dword ptr [edx + edi*4], esi
            mov dword ptr [esi + 0x5c], 0
            pop edi
            pop esi
            pop ebx
            add esp, 0x10c
            ret
    L0040d4ae:
            mov eax, 1
            pop edi
            pop esi
            pop ebx
            add esp, 0x10c
            ret
    L0040d4bd:
            test esi, esi
            je L0040d50b
            test ecx, ecx
            je L0040d50b
            cmp byte ptr [ecx + 1], 0xa3
            jne L0040d50b
            mov ecx, esi
            call SmoothificatePowerups
            mov eax, dword ptr [esi + 0x14]
            movsx ecx, byte ptr [eax + 2]
            movsx edx, byte ptr [eax + 3]
            lea ecx, [ecx + ecx*4]
            lea edi, [edx + ecx*2 - 0x210]
            cmp edi, 0x42
            jl L0040d4fa
            cmp edi, 0x55
            jg L0040d4fa
            xor edx, edx
            mov ecx, esi
            call SetSpinningPowerup
    L0040d4fa:
            cmp edi, 0x56
            jl L0040d50b
            cmp edi, 0x57
            jg L0040d50b
            mov ecx, esi
            call SetChangingPowerup
    L0040d50b:
            mov eax, dword ptr [esp + 0x120]
            push eax
            push offset FindNonCarsCB
            push esi
            call BrActorEnum
            add esp, 0xc
            pop edi
            pop esi
            pop ebx
            add esp, 0x10c
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
