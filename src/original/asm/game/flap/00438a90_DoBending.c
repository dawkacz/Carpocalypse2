/* Original assembly of DoBending. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00438a90
void C2_NAKED C2_HOOK_FASTCALL DoBending(void) {
    __asm {
            mov eax, dword ptr [gCrush_lists]
            sub esp, 0x24
            test eax, eax
            je L00438d55
            push edi
            push esi
            mov edi, offset gCrush_lists
            push ebp
            push ebx
            mov dword ptr [esp + 0x14], edi
            mov dword ptr [esp + 0x24], edi
    L00438ab1:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [ecx + 0x18d4]
            mov al, byte ptr [edx + 0x4b8]
            test al, al
            jne L00438d2f
            mov eax, dword ptr [edi]
            mov dword ptr [esp + 0x14], edi
            mov ecx, dword ptr [eax + 0x18d4]
            mov al, byte ptr [ecx + 0x144]
            test al, al
            jne L00438d2f
            mov eax, dword ptr [edi + 4]
            mov dword ptr [esp + 0x1c], 0
            test eax, eax
            jle L00438d2f
            lea ecx, [edi + 0x48]
    L00438afb:
            fld dword ptr [ecx]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            je L00438b69
            fld dword ptr [ecx]
            fchs
            fld dword ptr [gCrushZero]
            fld dword ptr [gCrushZero]
            fld dword ptr [gCrushZero]
            fxch st(3)
            fstp dword ptr [ecx]
            fld dword ptr [ecx - 4]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            mov ebx, dword ptr [edi]
            lea ebp, [ecx - 0x40]
            fstp dword ptr [esp + 0x2c]
            mov edx, dword ptr [ebx + 0x18d4]
            mov esi, dword ptr [ebx + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            add esi, 0x24
            mov dword ptr [esp + 0x14], edi
            fcomp dword ptr [edx + 0x150]
            fnstsw ax
            test ah, 0x41
            je L00438b85
            fld dword ptr [ecx - 4]
            fcomp dword ptr [edx + 0x14c]
            fnstsw ax
            test ah, 1
            jne L00438ba1
    L00438b69:
            mov eax, dword ptr [esp + 0x1c]
            mov edx, dword ptr [edi + 4]
            inc eax
            add ecx, 0x54
            cmp eax, edx
            mov dword ptr [esp + 0x1c], eax
            jge L00438d2f
            jmp L00438afb
    L00438b85:
            mov edx, dword ptr [edx + 0x150]
            mov ecx, 1
            mov dword ptr [esp + 0x30], edx
            mov eax, dword ptr [esi + 8]
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x20], eax
            jmp L00438bbe
    L00438ba1:
            mov ecx, dword ptr [edx + 0x14c]
            mov dword ptr [esp + 0x18], 0
            mov dword ptr [esp + 0x30], ecx
            mov edx, dword ptr [esi + 0x14]
            mov ecx, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x20], edx
    L00438bbe:
            fld dword ptr [ebp + 0x4c]
            fabs
            fld st(0)
            fcomp dword ptr [gCrushSqrtHalf]
            xor edi, edi
            mov dword ptr [esp + 0x10], edi
            fnstsw ax
            test ah, 0x41
            jne L00438d84
            fld dword ptr [ebp + 0x40]
            mov eax, dword ptr [ebp + 0x50]
            fmul st(0), st(1)
            push eax
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            call srand
            add esp, 4
            mov ecx, 0x32
            call PercentageChance
            test eax, eax
            je L00438d59
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esi + 0x10]
            test eax, eax
            mov dword ptr [esp + 0x2c], ecx
            je L00438d68
            fld dword ptr [esp + 0x1c]
    L00438c1c:
            fld dword ptr [gMin_bend_force]
    L00438c22:
            fpatan
            fmul qword ptr [gDOUBLE_00589ad0]
            call _ftol
            mov edi, eax
    L00438c31:
            cmp di, 0x7ff8
            jae L00438c4b
            cmp di, 0x31c4
            jbe L00438c46
            mov ecx, 0x31c4
            jmp L00438c83
    L00438c46:
            cmp di, 0x7ff8
    L00438c4b:
            jbe L00438c5b
            cmp di, 0xce3c
            jae L00438c5b
            mov ecx, 0xce3c
            jmp L00438c83
    L00438c5b:
            and edi, 0xffff
            mov eax, 0x90090091
            imul edi
            add edx, edi
            sar edx, 0xb
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            lea eax, [edx + edx*4]
            lea ecx, [eax + eax*8]
            lea eax, [edx + ecx*2]
            lea ecx, [eax + eax*4]
            shl ecx, 3
    L00438c83:
            mov esi, dword ptr [esp + 0x10]
            cmp si, 0x7ff8
            jae L00438ca1
            cmp si, 0x238c
            jbe L00438c9c
            mov eax, 0x238c
            jmp L00438cd9
    L00438c9c:
            cmp si, 0x7ff8
    L00438ca1:
            jbe L00438cb1
            cmp si, 0xdc74
            jae L00438cb1
            mov eax, 0xdc74
            jmp L00438cd9
    L00438cb1:
            and esi, 0xffff
            mov eax, 0x90090091
            imul esi
            add edx, esi
            sar edx, 0xb
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            lea eax, [edx + edx*4]
            lea eax, [eax + eax*8]
            lea eax, [edx + eax*2]
            lea eax, [eax + eax*4]
            shl eax, 3
    L00438cd9:
            mov edx, dword ptr [esp + 0x20]
            push 1
            push edx
            lea edx, [esp + 0x30]
            push edx
            push 0
            mov edx, ecx
            push eax
            mov ecx, ebx
            call BendCar
            mov edx, 0x12000
            mov ecx, 0xe000
            push 0x10000
            call IRandomBetween
            mov edx, 0x13eb
            push eax
            mov eax, dword ptr [ebx + 8]
            push 0xff
            push 1
            mov ecx, dword ptr [eax]
            push offset gZero_v__car
            add ecx, 0x50
            push ecx
            mov ecx, dword ptr [gXXX_outlet]
            call DRS3StartSound3D
            mov edi, dword ptr [esp + 0x24]
    L00438d2f:
            mov edx, dword ptr [esp + 0x14]
            add edi, 0x158
            mov dword ptr [esp + 0x24], edi
            mov dword ptr [esp + 0x14], edi
            mov dword ptr [edx], 0
            mov eax, dword ptr [edi]
            test eax, eax
            jne L00438ab1
            pop ebx
            pop ebp
            pop esi
            pop edi
    L00438d55:
            add esp, 0x24
            ret
    L00438d59:
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [esi + 4]
            test eax, eax
            mov dword ptr [esp + 0x2c], edx
            je L00438d7b
    L00438d68:
            fld dword ptr [gMin_bend_force]
            fld dword ptr [esp + 0x1c]
            fchs
            fxch st(1)
            jmp L00438c22
    L00438d7b:
            fld dword ptr [esp + 0x1c]
            jmp L00438c1c
    L00438d84:
            fstp st(0)
            fld dword ptr [ebp + 0x44]
            fabs
            fld st(0)
            fcomp dword ptr [gCrushSqrtHalf]
            fnstsw ax
            test ah, 0x41
            jne L00438dec
            fld dword ptr [ebp + 0x44]
            fcomp dword ptr [gCrushZero]
            fmul dword ptr [ebp + 0x40]
            fnstsw ax
            test ah, 1
            je L00438dc0
            mov eax, dword ptr [esi + 0xc]
            fld dword ptr [gMin_bend_force]
            test ecx, ecx
            mov dword ptr [esp + 0x28], eax
            je L00438dd6
            jmp L00438dd0
    L00438dc0:
            mov edx, dword ptr [esi]
            fld dword ptr [gMin_bend_force]
            test ecx, ecx
            mov dword ptr [esp + 0x28], edx
            jne L00438dd6
    L00438dd0:
            fxch st(1)
            fchs
            fxch st(1)
    L00438dd6:
            fpatan
            fmul qword ptr [gDOUBLE_00589ad0]
            call _ftol
            mov dword ptr [esp + 0x10], eax
            jmp L00438c31
    L00438dec:
            fstp st(0)
            fld dword ptr [ebp + 0x48]
            fld dword ptr [ebp + 0x48]
            fabs
            fxch st(1)
            fcomp dword ptr [gCrushZero]
            fmul dword ptr [ebp + 0x40]
            fnstsw ax
            test ah, 1
            je L00438e28
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [gMin_bend_force]
            test ecx, ecx
            mov dword ptr [esp + 0x2c], eax
            jne L00438c22
            fxch st(1)
            fchs
            fxch st(1)
            jmp L00438c22
    L00438e28:
            mov edx, dword ptr [esi + 4]
            test ecx, ecx
            mov dword ptr [esp + 0x2c], edx
            je L00438c1c
            fld dword ptr [gMin_bend_force]
            fxch st(1)
            fchs
            fxch st(1)
            jmp L00438c22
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
