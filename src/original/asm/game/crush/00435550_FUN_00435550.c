/* Original assembly of FUN_00435550. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00435550
void C2_NAKED C2_HOOK_FASTCALL FUN_00435550(tCar_spec* pCar, br_actor* pActor, br_angle pAngle_x, br_angle pAngle_y, br_angle pAngle_z, const br_vector3* pArg6, float pArg7, tCrush_bend_bounds* pArg8) {
    __asm {
            sub esp, 0x4c
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [esp + 0x6c]
            mov dword ptr [esp + 0x10], ecx
            push ecx
            mov esi, dword ptr [esp + 0x78]
            fld dword ptr [edi + 8]
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fld dword ptr [edi + 4]
            fchs
            push ecx
            lea eax, [esp + 0x30]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            _emit 0xd9
        _emit 0x07
            fchs
            push ecx
            mov ebx, edx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push eax
            mov dword ptr [esp + 0x24], ebx
            mov dword ptr [esp + 0x68], esi
            call BrMatrix34Translate
            mov eax, dword ptr [esp + 0x74]
            add esp, 0x10
            test ax, ax
            je L004355ab
            lea ecx, [esp + 0x28]
            push eax
            push ecx
            call BrMatrix34PostRotateY
            add esp, 8
    L004355ab:
            mov eax, dword ptr [esp + 0x60]
            test ax, ax
            je L004355c2
            lea edx, [esp + 0x28]
            push eax
            push edx
            call BrMatrix34PostRotateX
            add esp, 8
    L004355c2:
            mov eax, dword ptr [esp + 0x68]
            test ax, ax
            je L004355d9
            push eax
            lea eax, [esp + 0x2c]
            push eax
            call BrMatrix34PostRotateZ
            add esp, 8
    L004355d9:
            mov ecx, dword ptr [edi + 8]
            mov edx, dword ptr [edi + 4]
            mov eax, dword ptr [edi]
            push ecx
            push edx
            lea ecx, [esp + 0x30]
            push eax
            push ecx
            call BrMatrix34PostTranslate
            add esp, 0x10
            push ebx
            push esi
            call BrActorToBounds
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x10]
            fld dword ptr [esi + 0xc]
            fld dword ptr [esi + 4]
            fxch st(3)
            fstp dword ptr [esi + 0x44]
            lea ebx, [esi + 0x44]
            lea ebp, [esi + 0x50]
            fxch st(1)
            fstp dword ptr [esi + 0x48]
            fld dword ptr [edi + 8]
            fld dword ptr [esi + 0x10]
            _emit 0xd9
        _emit 0x06
            fld dword ptr [esi + 4]
            fxch st(3)
            fstp dword ptr [esi + 0x4c]
            fld dword ptr [esi + 0x4c]
            fxch st(4)
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fxch st(4)
            fstp dword ptr [esi + 0x54]
            fld dword ptr [esi + 4]
            fld dword ptr [edi + 8]
            mov edx, dword ptr [esi]
            add esp, 8
            fstp dword ptr [esi + 0x58]
            _emit 0xd9
        _emit 0x03
            fxch st(2)
            fstp dword ptr [esi + 0x60]
            mov dword ptr [esi + 0x5c], edx
            mov eax, edx
            fld dword ptr [edi + 8]
            fstp dword ptr [esi + 0x64]
            fld dword ptr [esi + 0x48]
            fxch st(1)
            fstp dword ptr [esi + 0x6c]
            mov dword ptr [esi + 0x68], eax
            fld dword ptr [edi + 8]
            fstp dword ptr [esi + 0x70]
            fxch st(3)
            fsub dword ptr [esp + 0x70]
            fxch st(4)
            fstp dword ptr [esp + 0x74]
            fsub dword ptr [esp + 0x74]
            fxch st(2)
            fsub st(0), st(1)
            fld dword ptr [esp + 0x70]
            fld dword ptr [esp + 0x74]
            fstp dword ptr [esi + 0x24]
            fxch st(2)
            fstp dword ptr [esi + 0x28]
            fxch st(1)
            fstp dword ptr [esi + 0x2c]
            fxch st(1)
            fstp dword ptr [esi + 0x30]
            fstp dword ptr [esi + 0x34]
            fstp dword ptr [esi + 0x38]
            lea ecx, [esp + 0x28]
            lea edx, [esp + 0x18]
            push ecx
            push ebx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            _emit 0xd8
        _emit 0x23
            fxch st(1)
            fsub dword ptr [esi + 0x48]
            fxch st(2)
            fsub dword ptr [esi + 0x4c]
            fxch st(1)
            _emit 0xd9
        _emit 0x1b
            add esp, 0xc
            lea eax, [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esi + 0x48]
            lea ecx, [esp + 0x18]
            push eax
            fstp dword ptr [esi + 0x4c]
            push ebp
            push ecx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            fxch st(1)
            fsub dword ptr [esi + 0x54]
            fxch st(2)
            fsub dword ptr [esi + 0x58]
            fxch st(1)
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            add esp, 0xc
            lea edx, [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esi + 0x54]
            lea eax, [esi + 0x5c]
            lea ecx, [esp + 0x18]
            fstp dword ptr [esi + 0x58]
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fsub dword ptr [esi + 0x5c]
            fxch st(1)
            fsub dword ptr [esi + 0x60]
            fxch st(2)
            fsub dword ptr [esi + 0x64]
            fxch st(1)
            fstp dword ptr [esi + 0x5c]
            add esp, 0xc
            lea edx, [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esi + 0x60]
            lea eax, [esi + 0x68]
            lea ecx, [esp + 0x18]
            fstp dword ptr [esi + 0x64]
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyP
            _emit 0xd9
        _emit 0x03
            fld dword ptr [esi + 0x48]
            fld dword ptr [esi + 0x4c]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fsub dword ptr [esi + 0x68]
            add esp, 0xc
            fst dword ptr [esi + 0x68]
            fxch st(5)
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            fxch st(4)
            fsub dword ptr [esi + 0x54]
            fxch st(3)
            fsub dword ptr [esi + 0x58]
            fxch st(1)
            fsub dword ptr [esi + 0x6c]
            fxch st(2)
            fsub dword ptr [esi + 0x70]
            fxch st(4)
            fsub dword ptr [esi + 0x5c]
            fxch st(3)
            fsub dword ptr [esi + 0x60]
            fxch st(1)
            fsub dword ptr [esi + 0x64]
            fxch st(3)
            fadd st(0), st(5)
            fxch st(1)
            fadd st(0), st(2)
            fxch st(4)
            fstp dword ptr [esp + 0x74]
            fxch st(2)
            fadd dword ptr [esp + 0x74]
            fld st(1)
            fld dword ptr [esp + 0x74]
            fxch st(1)
            fstp dword ptr [esi + 0x6c]
            fstp dword ptr [esi + 0x70]
            fxch st(2)
            _emit 0xd9
        _emit 0x1b
            fxch st(2)
            fstp dword ptr [esi + 0x48]
            fstp dword ptr [esi + 0x4c]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [esi + 0x54]
            fld dword ptr [esi + 0x58]
            fld dword ptr [esi + 0x5c]
            fld dword ptr [esi + 0x60]
            fld dword ptr [esi + 0x64]
            fxch st(5)
            fsub st(0), st(7)
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fxch st(3)
            fsub st(0), st(5)
            fxch st(2)
            fsub dword ptr [esp + 0x74]
            fxch st(1)
            fsub st(0), st(6)
            fxch st(3)
            fsub st(0), st(5)
            fxch st(4)
            fsub dword ptr [esp + 0x74]
            fxch st(2)
            fstp dword ptr [esi + 0x54]
            fstp dword ptr [esi + 0x58]
            fxch st(1)
            fstp dword ptr [esi + 0x5c]
            fxch st(1)
            fstp dword ptr [esi + 0x60]
            fstp dword ptr [esi + 0x64]
            fstp st(0)
            fstp st(0)
            fld dword ptr [edi + 8]
            fcomp dword ptr [esp + 0x70]
            fnstsw ax
            test ah, 1
            je L0043582f
            mov eax, 1
            jmp L00435831
    L0043582f:
            xor eax, eax
    L00435831:
            mov dword ptr [esi + 0x74], eax
            mov edx, dword ptr [edi]
            mov dword ptr [esi + 0x18], edx
            mov eax, dword ptr [edi + 4]
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [esi + 0x1c], eax
            mov ecx, dword ptr [edi + 8]
            mov dword ptr [esp + 0x24], edx
            mov dword ptr [esi + 0x20], ecx
            mov ecx, 0x18
            mov word ptr [gCrush_vertex_compression_index], 0
            call ARStartPipingSession
            mov ecx, dword ptr [esp + 0x14]
            lea eax, [esp + 0x24]
            push eax
            push offset FUN_004358a0
            xor edx, edx
            call DRActorEnumRecurseWithTranslation
            call AREndPipingSession
            mov cx, word ptr [esp + 0x60]
            mov dx, word ptr [esp + 0x64]
            mov ax, word ptr [esp + 0x68]
            mov word ptr [esi + 0x3c], cx
            mov word ptr [esi + 0x3e], dx
            mov word ptr [esi + 0x40], ax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4c
            ret 0x18
            nop
    }
}
