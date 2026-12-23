/* Original assembly of BendCar. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00433c70
void C2_NAKED C2_HOOK_FASTCALL BendCar(tCar_spec* pCar, br_angle pAngle_x, br_angle pAngle_y, br_angle pAngle_z, const br_vector3* pArg5, float pArg6, int pArg7) {
    __asm {
            sub esp, 0x4c
            push ebx
            push esi
            mov esi, ecx
            mov word ptr [esp + 0xc], dx
            mov ebx, dword ptr [esi + 0x18d4]
            test ebx, ebx
            je L00433ffa
            mov eax, dword ptr [esi + 0x1b4]
            test eax, eax
            jne L00433ffa
            mov al, byte ptr [ebx + 0x144]
            test al, al
            jne L00433ffa
            mov eax, dword ptr [esp + 0x60]
            push edi
            push ebp
            xor ebp, ebp
            mov ecx, dword ptr [eax + 8]
            mov eax, dword ptr [ebx + 0x270]
            test eax, eax
            mov dword ptr [esp + 0x10], ecx
            jle L00433d47
            lea edi, [ebx + 0x27c]
    L00433cc9:
            mov edx, dword ptr [edi - 8]
            mov eax, dword ptr [edx + 0x60]
            test eax, eax
            je L00433d12
            mov ecx, dword ptr [eax]
            test ecx, ecx
            je L00433d12
            fld dword ptr [esp + 0x10]
            fsub dword ptr [esp + 0x6c]
            fmul dword ptr [gFloat_00589ae4]
            fcom dword ptr [gCrushZero]
            fadd dword ptr [esp + 0x6c]
            fnstsw ax
            test ah, 1
            je L00433d06
            fld dword ptr [ecx + 0x3c]
            fcompp
            fnstsw ax
            test ah, 1
            jne L00433d12
            jmp L00433d39
    L00433d06:
            fld dword ptr [ecx + 0x48]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L00433d39
    L00433d12:
            mov ecx, dword ptr [edi]
            call BitObjectIsSufficientlyOutsideCarObjectToDetach
            test eax, eax
            je L00433d28
            mov edx, dword ptr [edi]
            mov ecx, esi
            call FullyDetachBit
            jmp L00433d39
    L00433d28:
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [edi - 8]
            mov edx, dword ptr [edi - 4]
            push eax
            push ecx
            mov ecx, esi
            call ReAttachBit
    L00433d39:
            mov eax, dword ptr [ebx + 0x270]
            inc ebp
            add edi, 0x14
            cmp ebp, eax
            jl L00433cc9
    L00433d47:
            mov ecx, ebx
            call MungeDetachLists
            mov edx, dword ptr [esi + 0x18d4]
            mov eax, dword ptr [esp + 0x6c]
            mov ecx, dword ptr [esp + 0x68]
            add edx, 0x154
            push edx
            mov edx, dword ptr [esp + 0x68]
            push eax
            mov eax, dword ptr [esp + 0x68]
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            push edx
            mov edx, dword ptr [esi + 0x10]
            push eax
            push ecx
            mov ecx, esi
            call FUN_00435550
            mov edi, dword ptr [esi + 0x18d4]
            lea edx, [esp + 0x28]
            add edi, 0x154
            push ecx
            mov dword ptr [esp + 0x28], esi
            mov dword ptr [esp + 0x5c], edi
            fld dword ptr [edi + 0x20]
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fld dword ptr [edi + 0x1c]
            fchs
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fld dword ptr [edi + 0x18]
            fchs
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push edx
            call BrMatrix34Translate
            mov ax, word ptr [edi + 0x3e]
            add esp, 0x10
            test ax, ax
            je L00433dd1
            push eax
            lea eax, [esp + 0x2c]
            push eax
            call BrMatrix34PostRotateY
            add esp, 8
    L00433dd1:
            mov ax, word ptr [edi + 0x3c]
            test ax, ax
            je L00433de8
            lea ecx, [esp + 0x28]
            push eax
            push ecx
            call BrMatrix34PostRotateX
            add esp, 8
    L00433de8:
            mov ax, word ptr [edi + 0x40]
            test ax, ax
            je L00433dff
            lea edx, [esp + 0x28]
            push eax
            push edx
            call BrMatrix34PostRotateZ
            add esp, 8
    L00433dff:
            mov eax, dword ptr [edi + 0x20]
            mov ecx, dword ptr [edi + 0x1c]
            mov edx, dword ptr [edi + 0x18]
            push eax
            push ecx
            lea eax, [esp + 0x30]
            push edx
            push eax
            call BrMatrix34PostTranslate
            add esp, 0x10
            mov ecx, esi
            call LoseCarPowerups
            mov ecx, dword ptr [esi + 0x18d4]
            mov eax, dword ptr [ecx + 8]
            test eax, eax
            je L00433e33
            mov ecx, esi
            call SwapShapesIfPossible
    L00433e33:
            mov eax, dword ptr [esi + 0x18d4]
            xor edi, edi
            cmp dword ptr [eax], 0
            jle L00433e5e
            xor ebx, ebx
    L00433e42:
            mov ecx, dword ptr [eax + 4]
            lea edx, [esp + 0x24]
            add ecx, ebx
            call FUN_00435110
            mov eax, dword ptr [esi + 0x18d4]
            inc edi
            add ebx, 0x1c
            cmp edi, dword ptr [eax]
            jl L00433e42
    L00433e5e:
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [edx + 0x14]
            mov dword ptr [eax + 0x264], ecx
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [edx + 0x18]
            mov dword ptr [eax + 0x268], ecx
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [edx + 0x1c]
            mov dword ptr [eax + 0x26c], ecx
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [edx + 0x14]
            mov dword ptr [eax + 0x10], ecx
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [edx + 0x18]
            mov dword ptr [eax + 0x14], ecx
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [edx + 0x1c]
            lea edx, [esp + 0x24]
            mov dword ptr [eax + 0x18], ecx
            mov ecx, dword ptr [esi + 0x18d4]
            add ecx, 0x10
            call FUN_00434f60
            mov edx, dword ptr [esi + 0x18d4]
            mov ecx, esi
            mov dword ptr [edx + 8], 0xb
            call SwapShapesIfPossible
            lea edx, [esp + 0x24]
            mov ecx, esi
            call FUN_00435310
            mov ecx, esi
            call FUN_004f5a60
            mov eax, dword ptr [esp + 0x70]
            test eax, eax
            je L00433f14
            mov eax, dword ptr [gMax_bend_damage]
            mov edx, dword ptr [gMin_bend_damage]
            push eax
            mov ecx, esi
            call ApplyRandomDamageToCar
    L00433f14:
            mov eax, dword ptr [esi + 8]
            mov dword ptr [esi + 0xe24], 0
            add eax, 0x24
            mov edi, dword ptr [esi + 0x18d4]
            xor edx, edx
            mov ecx, esi
            fld dword ptr [eax + 0xc]
            _emit 0xd8
        _emit 0x20
            fld dword ptr [eax + 0x10]
            fxch st(1)
            fmul dword ptr [gFloat_00589ae8]
            fxch st(1)
            fsub dword ptr [eax + 4]
            fld dword ptr [eax + 0x14]
            fld st(2)
            _emit 0xd8
        _emit 0x00
            fxch st(2)
            fmul dword ptr [gFloat_00589ae8]
            fxch st(1)
            fsub dword ptr [eax + 8]
            fxch st(2)
            fstp dword ptr [edi + 0x11c]
            fld dword ptr [eax + 4]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fadd dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [gFloat_00589ae8]
            fxch st(1)
            mov edi, dword ptr [esi + 0x18d4]
            fstp dword ptr [edi + 0x120]
            fld dword ptr [eax + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fadd dword ptr [esp + 0x20]
            mov edi, dword ptr [esi + 0x18d4]
            fstp dword ptr [edi + 0x124]
            fld dword ptr [eax + 0xc]
            mov edi, dword ptr [esi + 0x18d4]
            fsub st(0), st(1)
            fstp dword ptr [edi + 0x128]
            mov edi, dword ptr [esi + 0x18d4]
            fstp st(0)
            fld dword ptr [eax + 0x10]
            fsub dword ptr [esp + 0x1c]
            fstp dword ptr [edi + 0x12c]
            fld dword ptr [eax + 0x14]
            fsub dword ptr [esp + 0x20]
            mov eax, dword ptr [esi + 0x18d4]
            fstp dword ptr [eax + 0x130]
            mov eax, dword ptr [esi + 0x18d4]
            mov edi, dword ptr [eax + 0x2b0]
            mov dword ptr [eax + 0x1d0], edi
            mov eax, dword ptr [esi + 0x18d4]
            mov byte ptr [eax + 0x144], 1
            call CrashEarnings
            pop ebp
            pop edi
    L00433ffa:
            pop esi
            pop ebx
            add esp, 0x4c
            ret 0x14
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
