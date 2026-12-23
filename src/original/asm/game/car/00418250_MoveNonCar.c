/* Original assembly of MoveNonCar. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00418250
void C2_NAKED C2_HOOK_FASTCALL MoveNonCar(tNon_car_spec* pNon_car, br_scalar pDt) {
    __asm {
            sub esp, 0x20
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            xor ebx, ebx
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esi + 0x100]
            or ecx, 0x100000
            mov edi, dword ptr [eax + 0x258]
            mov dword ptr [esi + 0x100], ecx
            cmp dword ptr [gCar_flying], ebx
            je L0041828a
            cmp dword ptr [gCar_to_view], esi
            je L00418843
    L0041828a:
            mov ecx, dword ptr [esi + 0x10]
            mov eax, dword ptr [ecx + 0x14]
            cmp byte ptr [eax + 3], 0x21
            je L00418394
            mov byte ptr [eax + 3], 0x26
            mov eax, dword ptr [esi + 8]
            cmp dword ptr [eax + 0x18c], ebx
            jne L00418354
            mov edx, dword ptr [eax]
            mov eax, dword ptr [edx + 0x14]
            mov byte ptr [eax + 3], 0x21
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x74], ebx
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x78], ebx
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x7c], ebx
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x68], ebx
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x6c], ebx
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x70], ebx
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xcc]
            mov dword ptr [ecx + 4], edx
            mov eax, dword ptr [esi + 8]
            mov byte ptr [eax + 0xed], 1
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esi + 0xe4]
            fmul dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esi + 0xe8]
            fmul dword ptr [eax + 4]
            fstp dword ptr [eax + 0xc]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esi + 0xec]
            fmul dword ptr [eax + 4]
            fstp dword ptr [eax + 0x10]
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [ecx + 0x1d8]
            cmp eax, ebx
            je L00418394
            mov edx, dword ptr [eax + 0x23c]
            cmp edx, ebx
            je L00418394
            cmp byte ptr [eax + 0x238], 1
            jne L00418394
            cmp edx, esi
            je L00418394
            lea edx, [ecx + 0x68]
            push offset gVector3_00661678
            push edx
            lea edx, [esi + 0x4c]
            call PushObject
            jmp L00418394
    L00418354:
            push ebx
            push ebx
            add eax, 0x68
            push ebx
            push eax
            call BrVector3SetFloat
            mov eax, dword ptr [esi + 8]
            add esp, 0x10
            add eax, 0x74
            push ebx
            push ebx
            push ebx
            push eax
            call BrVector3SetFloat
            mov ecx, dword ptr [esi + 8]
            add esp, 0x10
            add ecx, 0x1c0
            push ebx
            push ebx
            push ebx
            push ecx
            call BrVector3SetFloat
            mov edx, dword ptr [esi + 8]
            add esp, 0x10
            mov byte ptr [edx + 0xec], 1
    L00418394:
            mov eax, dword ptr [esi + 0x10]
            mov ecx, dword ptr [eax + 0x14]
            cmp byte ptr [ecx + 3], 0x21
            jne L00418843
            cmp edi, ebx
            je L004183c0
            fld dword ptr [esp + 0x34]
            fmul dword ptr [gFlyCarAccelerationRate2]
            fmul dword ptr [edi + 0x88]
            fmul qword ptr [gDouble_00589688]
            jmp L004183ca
    L004183c0:
            fld dword ptr [esp + 0x34]
            fmul qword ptr [gDouble_00589790]
    L004183ca:
            mov edx, dword ptr [esi + 8]
            cmp edi, ebx
            fld st(0)
            mov dword ptr [edx + 0x54], ebx
            mov eax, dword ptr [esi + 8]
            fchs
            fstp dword ptr [eax + 0x58]
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x5c], ebx
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x6c]
            fsub st(0), st(1)
            fstp dword ptr [eax + 0x6c]
            mov eax, dword ptr [esi + 8]
            fstp st(0)
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            lea ecx, [eax + 0x68]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fmul qword ptr [gDouble_00589628]
            je L00418436
            fmul dword ptr [edi + 0x8c]
    L00418436:
            fld dword ptr [esp + 0x34]
            fmul dword ptr [gFloat_0058969c]
            lea edx, [esp + 0x18]
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x01
            fxch st(1)
            fdiv dword ptr [eax + 4]
            fxch st(1)
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x6c]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x70]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            call DRVector3Diminish
            mov ecx, dword ptr [esi + 8]
            cmp edi, ebx
            fld dword ptr [ecx + 0x74]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [ecx + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            je L004184b4
            fmul dword ptr [edi + 0x8c]
    L004184b4:
            fmul dword ptr [esp + 0x14]
            fld dword ptr [ecx + 0x74]
            fmul st(0), st(1)
            lea edx, [esp + 0x18]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ecx + 0x78]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 0x7c]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            call ApplyWaterOmegaBrake
            fld dword ptr [esi + 0xdc]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L00418510
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [esi + 0xe0]
            push ecx
            lea edx, [ecx + 0x68]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esi + 0xdc]
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call ApplyNonCarTumble
    L00418510:
            test dword ptr [esi + 0x100], 0x10000
            je L00418843
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0xf0]
            add edx, 0x8c
            add eax, 0x38
            push edx
            lea ecx, [esp + 0x28]
            push eax
            push ecx
            call BrMatrix34ApplyV
            mov edi, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0xf0]
            mov ebp, dword ptr [esi + 0xf4]
            add esp, 0xc
            fld dword ptr [edi + 0x1b0]
            fld dword ptr [eax + 0x40]
            fld dword ptr [edi + 0x1a8]
            fld dword ptr [eax + 0x38]
            fld dword ptr [edi + 0x1b8]
            fld dword ptr [edi + 0x1bc]
            fxch st(4)
            fmulp st(5), st(0)
            fld dword ptr [edi + 0x1ac]
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(2)
            faddp st(4), st(0)
            fld dword ptr [eax + 0x3c]
            fld dword ptr [edi + 0x1b4]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(4), st(0)
            fld dword ptr [gFlyCarZero]
            fxch st(4)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [ebp + 8]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x34]
            mov eax, dword ptr [esi + 0x100]
            fsubr dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            test eax, 0x20000
            je L00418604
            test byte ptr [edi + 0x1dd], 2
            je L00418604
            cmp al, bl
            jne L00418604
            test ah, 0xff
            jne L00418604
            cmp dword ptr [esi + 0xf8], ebx
            jne L00418604
            cmp dword ptr [gNet_mode], 3
            je L00418604
            and al, 1
            or al, 1
            mov dword ptr [esi + 0x100], eax
    L00418604:
            mov ecx, dword ptr [esi + 0x100]
            mov edx, ecx
            and edx, 0xff
            jne L00418703
            mov al, byte ptr [edi + 0xec]
            cmp al, bl
            jne L0041862e
            cmp dword ptr [esi + 0xf8], ebx
            jne L00418703
    L0041862e:
            test ch, 0xff
            jne L00418647
            cmp al, bl
            jne L004187d8
            cmp dword ptr [esi + 0xf8], ebx
            jne L004187d8
    L00418647:
            fld dword ptr [ebp + 4]
            fmul qword ptr [gDouble_00589798]
            fxch st(1)
            fcomp qword ptr [gDouble_00589738]
            fld dword ptr [ebp + 0xc]
            fxch st(1)
            fchs
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fnstsw ax
            fstp dword ptr [esp + 0x34]
            test ah, 0x41
            jne L004187da
            fld dword ptr [esp + 0x14]
            fcomp qword ptr [gDouble_005897a0]
            fnstsw ax
            test ah, 0x41
            jne L004187da
            xor edx, edx
            xor eax, eax
            mov dl, byte ptr [esi + 0xfd]
            mov al, ch
            cmp eax, edx
            jae L004186c2
            test byte ptr [edi + 0x1dd], 2
            je L004186c2
            mov edx, ecx
            and dl, 0
            add edx, 0x100
            xor edx, ecx
            and edx, 0xff00
            xor edx, ecx
            mov dword ptr [esi + 0x100], edx
            jmp L004187da
    L004186c2:
            and ch, 0
            push ebx
            mov dword ptr [esi + 0x100], ecx
            mov byte ptr [edi + 0xec], 1
            mov eax, dword ptr [esi + 8]
            push ebx
            add eax, 0x68
            push ebx
            push eax
            call BrVector3SetFloat
            mov ecx, dword ptr [esi + 8]
            add esp, 0x10
            add ecx, 0x74
            push ebx
            push ebx
            push ebx
            push ecx
            call BrVector3SetFloat
            add esp, 0x10
            mov dword ptr [esp + 0x34], 0
            jmp L004187da
    L00418703:
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fmul qword ptr [gDouble_00589798]
            fxch st(1)
            fcomp qword ptr [gDouble_005897a8]
            fnstsw ax
            fstp dword ptr [esp + 0x34]
            test ah, 1
            je L004187da
            fld dword ptr [esp + 0x14]
            fcomp qword ptr [gDouble_005897b0]
            fnstsw ax
            test ah, 1
            je L004187da
            cmp dword ptr [esi + 0xf8], ebx
            je L00418745
            cmp edx, 1
            jne L00418759
    L00418745:
            call GetRaceTime
            mov edx, dword ptr [esi + 0xf4]
            add eax, dword ptr [edx + 0x10]
            mov dword ptr [esi + 0xf8], eax
    L00418759:
            mov eax, dword ptr [esi + 0x100]
            xor edx, edx
            mov dl, byte ptr [esi + 0xfd]
            mov ecx, eax
            and ecx, 0xff
            cmp ecx, edx
            jae L00418798
            mov edx, dword ptr [esi + 8]
            test byte ptr [edx + 0x1dd], 2
            je L00418798
            cmp ecx, ebx
            je L004187da
            lea ecx, [eax + 1]
            xor ecx, eax
            and ecx, 0xff
            xor ecx, eax
            mov dword ptr [esi + 0x100], ecx
            jmp L004187da
    L00418798:
            mov edx, dword ptr [esi + 8]
            and al, 0
            mov dword ptr [esi + 0x100], eax
            push ebx
            mov byte ptr [edx + 0xec], 1
            mov eax, dword ptr [esi + 8]
            push ebx
            add eax, 0x68
            push ebx
            push eax
            call BrVector3SetFloat
            mov ecx, dword ptr [esi + 8]
            add esp, 0x10
            add ecx, 0x74
            push ebx
            push ebx
            push ebx
            push ecx
            call BrVector3SetFloat
            add esp, 0x10
            mov dword ptr [esp + 0x34], 0
            jmp L004187da
    L004187d8:
            fstp st(0)
    L004187da:
            mov edx, dword ptr [esi + 0xf0]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [edx + 0x38]
            fmul dword ptr [esp + 0x34]
            fadd dword ptr [eax + 0x68]
            fstp dword ptr [eax + 0x68]
            mov ecx, dword ptr [esi + 0xf0]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [ecx + 0x3c]
            fmul dword ptr [esp + 0x34]
            fadd dword ptr [eax + 0x6c]
            fstp dword ptr [eax + 0x6c]
            mov edx, dword ptr [esi + 0xf0]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [edx + 0x40]
            fmul dword ptr [esp + 0x34]
            fadd dword ptr [eax + 0x70]
            fstp dword ptr [eax + 0x70]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x68]
            fmul dword ptr [esp + 0x10]
            fstp dword ptr [eax + 0x68]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x6c]
            fmul dword ptr [esp + 0x10]
            fstp dword ptr [eax + 0x6c]
            mov esi, dword ptr [esi + 8]
            fld dword ptr [esi + 0x70]
            fmul dword ptr [esp + 0x10]
            fstp dword ptr [esi + 0x70]
    L00418843:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 4
            nop
            nop
            nop
    }
}
