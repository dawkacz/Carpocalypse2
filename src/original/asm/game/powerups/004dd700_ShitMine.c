/* Original assembly of ShitMine. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004dd700
int C2_NAKED C2_HOOK_FASTCALL ShitMine(tPowerup* powerup, tCar_spec* car) {
    __asm {
            sub esp, 0x44
            mov eax, dword ptr [gNet_mode]
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            xor esi, esi
            cmp eax, 3
            mov dword ptr [esp + 0x14], edi
            mov ebp, ecx
            je L004dda7d
            xor ecx, ecx
            mov eax, offset gShit_mines
    L004dd726:
            test byte ptr [eax], 1
            je L004dd738
            add eax, 0x38
            inc ecx
            cmp eax, offset gCount_mutant_tail_parts
            jl L004dd726
            jmp L004dd746
    L004dd738:
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea esi, [eax*8 + gShit_mines]
    L004dd746:
            test esi, esi
            jne L004dd7a9
            call GetTotalTime
            mov ecx, dword ptr [ebp + 0x48]
            mov ebx, eax
            _emit 0xd9
        _emit 0x01
            fmul qword ptr [gDOUBLE_0058ac78]
            call _ftol
            or edi, 0xffffffff
            mov edx, offset gShit_mines+0x4
    L004dd769:
            mov ecx, dword ptr [edx - 4]
            test cl, 4
            je L004dd782
            test cl, 2
            jne L004dd782
            mov ecx, dword ptr [edx]
            sub ecx, ebx
            cmp ecx, eax
            jae L004dd782
            mov eax, ecx
            mov edi, esi
    L004dd782:
            add edx, 0x38
            inc esi
            cmp edx, offset gMatchData_007059c4
            jl L004dd769
            cmp edi, -1
            je L004dda7d
            mov edx, edi
            shl edx, 3
            sub edx, edi
            mov edi, dword ptr [esp + 0x14]
            lea esi, [edx*8 + gShit_mines]
    L004dd7a9:
            push edi
            mov edx, ebp
            mov ecx, esi
            call ConfigureShitMine
            mov cl, byte ptr [esi + 0x35]
            mov edx, edi
            inc cl
            mov dword ptr [esi + 0x30], edi
            mov byte ptr [esi + 0x35], cl
            mov ecx, esi
            call InitializeMineMotion
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            jne L004dd7da
            mov edx, dword ptr [esi + 8]
            mov ecx, dword ptr [edx]
            call PipeSingleMatrix34Type66
    L004dd7da:
            mov al, byte ptr [esi]
            push 0x10000
            push 0x10000
            push 0xff
            test al, 0x40
            push 1
            push offset gZero_v__car
            je L004dd806
            mov eax, dword ptr [esi + 8]
            mov edx, 0x151d
            mov ecx, dword ptr [eax]
            add ecx, 0x50
            push ecx
            jmp L004dd814
    L004dd806:
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [edx]
            mov edx, 0x151c
            add eax, 0x50
            push eax
    L004dd814:
            mov ecx, dword ptr [gXXX_outlet]
            call DRS3StartSound3D
            mov eax, dword ptr [esi + 0x30]
            test eax, eax
            je L004dd838
            cmp dword ptr [eax + 0xc], 8
            jne L004dd838
            xor edx, edx
            mov ecx, offset gMatchString_0065ec6c
            call PlayExclusiveFFBEffect
    L004dd838:
            mov eax, dword ptr [edi + 8]
            lea ecx, [esp + 0x30]
            lea edx, [eax + 0x8c]
            add eax, 0x14
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi + 8]
            add esp, 0xc
            lea edx, [esp + 0x3c]
            lea ecx, [eax + 0x8c]
            add eax, 0x14
            push ecx
            push eax
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x48]
            fsub dword ptr [esp + 0x3c]
            fxch st(1)
            fsub dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x50]
            fsub dword ptr [esp + 0x44]
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            add esp, 0xc
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_0058ac10]
            fnstsw ax
            test ah, 0x41
            jne L004dd8db
            fdivr qword ptr [gDOUBLE_0058ac18]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            jmp L004dd8f5
    L004dd8db:
            fstp st(0)
            mov dword ptr [esp + 0x24], 0x3f800000
            mov dword ptr [esp + 0x28], 0
            mov dword ptr [esp + 0x2c], 0
    L004dd8f5:
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul qword ptr [gDOUBLE_0058ac68]
            fxch st(1)
            fmul qword ptr [gDOUBLE_0058ac68]
            fld st(3)
            fxch st(3)
            fmul qword ptr [gDOUBLE_0058ac68]
            fxch st(5)
            faddp st(2), st(0)
            fxch st(2)
            faddp st(2), st(0)
            mov edx, dword ptr [gList_collision_infos]
            lea eax, [esp + 0x18]
            push offset gWorld_callbacks
            push eax
            fstp dword ptr [esp + 0x20]
            fxch st(2)
            fadd dword ptr [esp + 0x28]
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            mov ecx, dword ptr [esi + 8]
            fstp st(0)
            call TestForObjectInSensiblePlace
            test eax, eax
            jne L004dd96a
            mov edx, dword ptr [gSensible_place_blocker]
            mov ecx, dword ptr [esi + 8]
            push 0x3f800000
            jmp L004dda78
    L004dd96a:
            mov ecx, dword ptr [edi + 8]
            xor eax, eax
            xor edx, edx
            mov ax, word ptr [ecx + 0x174]
            mov dx, word ptr [ecx + 0x176]
            sub edx, eax
            lea ecx, [esp + 0x48]
            lea eax, [eax + eax*4]
            push edx
            shl eax, 4
            add eax, offset gFace_list__car
            lea edx, [esp + 0x14]
            push eax
            push ecx
            lea eax, [esp + 0x30]
            push edx
            push eax
            lea edx, [esp + 0x2c]
            lea ecx, [esp + 0x44]
            call FUN_004226d0
            test eax, eax
            jne L004dd9f4
            mov ecx, dword ptr [esi + 8]
            xor edx, edx
            mov ax, word ptr [ecx + 0x174]
            mov dx, word ptr [ecx + 0x176]
            sub edx, eax
            lea ecx, [esp + 0x48]
            lea eax, [eax + eax*4]
            push edx
            shl eax, 4
            add eax, offset gFace_list__car
            lea edx, [esp + 0x14]
            push eax
            push ecx
            lea eax, [esp + 0x30]
            push edx
            push eax
            lea edx, [esp + 0x2c]
            lea ecx, [esp + 0x44]
            call FUN_004226d0
            test eax, eax
            je L004dda7d
    L004dd9f4:
            fld dword ptr [gFLOAT_0058ac20]
            fsub dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fchs
            fsub qword ptr [gDOUBLE_0058ac80]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            mov eax, dword ptr [esi + 8]
            push 0x3f800000
            fstp st(0)
            fld dword ptr [esp + 0x1c]
            fadd dword ptr [eax + 0xb0]
            fstp dword ptr [eax + 0xb0]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [eax + 0xb4]
            fstp dword ptr [eax + 0xb4]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [eax + 0xb8]
            fstp dword ptr [eax + 0xb8]
            mov edx, dword ptr [esi + 8]
            mov ecx, dword ptr [edi + 8]
    L004dda78:
            call CollideShitMine
    L004dda7d:
            mov ebx, dword ptr [gPowerup_array]
            mov eax, 0x2fa0be83
            sub ebp, ebx
            pop edi
            mov ecx, ebp
            pop esi
            imul ecx
            mov eax, edx
            pop ebp
            sar eax, 5
            mov ecx, eax
            pop ebx
            shr ecx, 0x1f
            add eax, ecx
            add esp, 0x44
            ret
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
