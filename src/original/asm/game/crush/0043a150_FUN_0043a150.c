/* Original assembly of FUN_0043a150. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043a150
void C2_NAKED C2_HOOK_FASTCALL FUN_0043a150(br_actor* pActor, tCrush_bend_bounds* pCrush_data, short pAngle_x, short pAngle_y, short pAngle_z, tCar_spec* pCar) {
    __asm {
            sub esp, 0x78
            push ebx
            push ebp
            push esi
            mov esi, edx
            mov dword ptr [esp + 0xc], ecx
            push edi
            fld dword ptr [esi + 0x20]
            fchs
            push ecx
            mov eax, dword ptr [esp + 0x9c]
            fstp dword ptr [esp]
            fld dword ptr [esi + 0x1c]
            fchs
            push ecx
            mov ebx, dword ptr [esp + 0x94]
            fstp dword ptr [esp]
            fld dword ptr [esi + 0x18]
            mov edi, dword ptr [esp + 0x98]
            mov ebp, dword ptr [esp + 0x9c]
            add word ptr [esi + 0x3c], bx
            add word ptr [esi + 0x3e], di
            add word ptr [esi + 0x40], bp
            push ecx
            fchs
            fstp dword ptr [esp]
            lea ecx, [esp + 0x2c]
            mov dword ptr [esp + 0x8c], esi
            push ecx
            mov dword ptr [esp + 0x94], eax
            call BrMatrix34Translate
            mov ax, word ptr [esi + 0x3e]
            add esp, 0x10
            test ax, ax
            je L0043a1d2
            lea edx, [esp + 0x20]
            push eax
            push edx
            call BrMatrix34PostRotateY
            add esp, 8
    L0043a1d2:
            mov ax, word ptr [esi + 0x3c]
            test ax, ax
            je L0043a1e9
            push eax
            lea eax, [esp + 0x24]
            push eax
            call BrMatrix34PostRotateX
            add esp, 8
    L0043a1e9:
            mov ax, word ptr [esi + 0x40]
            test ax, ax
            je L0043a200
            lea ecx, [esp + 0x20]
            push eax
            push ecx
            call BrMatrix34PostRotateZ
            add esp, 8
    L0043a200:
            mov edx, dword ptr [esi + 0x20]
            mov eax, dword ptr [esi + 0x1c]
            mov ecx, dword ptr [esi + 0x18]
            push edx
            push eax
            lea edx, [esp + 0x28]
            push ecx
            push edx
            call BrMatrix34PostTranslate
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi]
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi]
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0xc]
            fstp dword ptr [esp + 0x60]
            fld dword ptr [esi + 0x10]
            fstp dword ptr [esp + 0x64]
            fxch st(5)
            fstp dword ptr [esp + 0x68]
            fld dword ptr [esi + 0xc]
            fstp dword ptr [esp + 0x6c]
            fld dword ptr [esi + 4]
            fstp dword ptr [esp + 0x70]
            fld dword ptr [esi + 0x10]
            fxch st(4)
            fstp dword ptr [esp + 0x74]
            fld dword ptr [esi + 4]
            fxch st(3)
            fstp dword ptr [esp + 0x78]
            fxch st(3)
            fstp dword ptr [esp + 0x7c]
            add esp, 0x10
            lea eax, [esp + 0x20]
            fstp dword ptr [esp + 0x70]
            fxch st(1)
            fstp dword ptr [esp + 0x74]
            lea ecx, [esp + 0x50]
            push eax
            fstp dword ptr [esp + 0x7c]
            lea edx, [esp + 0x18]
            push ecx
            fstp dword ptr [esp + 0x84]
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fsub dword ptr [esp + 0x5c]
            fxch st(1)
            fsub dword ptr [esp + 0x60]
            fxch st(2)
            fsub dword ptr [esp + 0x64]
            fxch st(1)
            fstp dword ptr [esp + 0x5c]
            add esp, 0xc
            lea eax, [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x54]
            lea ecx, [esp + 0x5c]
            lea edx, [esp + 0x14]
            fstp dword ptr [esp + 0x58]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fsub dword ptr [esp + 0x68]
            fxch st(1)
            fsub dword ptr [esp + 0x6c]
            fxch st(2)
            fsub dword ptr [esp + 0x70]
            fxch st(1)
            fstp dword ptr [esp + 0x68]
            add esp, 0xc
            lea eax, [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x60]
            lea ecx, [esp + 0x68]
            push eax
            fstp dword ptr [esp + 0x68]
            lea edx, [esp + 0x18]
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fsub dword ptr [esp + 0x74]
            fxch st(1)
            fsub dword ptr [esp + 0x78]
            fxch st(2)
            fsub dword ptr [esp + 0x7c]
            fxch st(1)
            fstp dword ptr [esp + 0x74]
            add esp, 0xc
            lea eax, [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x6c]
            lea ecx, [esp + 0x74]
            lea edx, [esp + 0x14]
            fstp dword ptr [esp + 0x70]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x64]
            fxch st(2)
            fsub dword ptr [esp + 0x68]
            fxch st(1)
            fsub dword ptr [esp + 0x6c]
            fxch st(2)
            fsub dword ptr [esp + 0x70]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fsub dword ptr [esp + 0x80]
            add esp, 0xc
            fstp dword ptr [esp + 0x74]
            fld st(3)
            fsub dword ptr [esp + 0x68]
            fxch st(5)
            fst dword ptr [esp + 0x54]
            fsub dword ptr [esp + 0x6c]
            fxch st(3)
            fst dword ptr [esp + 0x58]
            fsub dword ptr [esp + 0x70]
            fxch st(1)
            fsub dword ptr [esp + 0x78]
            fxch st(2)
            fsub dword ptr [esp + 0x7c]
            fld dword ptr [esp + 0x5c]
            fxch st(3)
            fstp dword ptr [esp + 0x78]
            fld dword ptr [esp + 0x60]
            fxch st(1)
            fstp dword ptr [esp + 0x7c]
            fld dword ptr [esp + 0x64]
            fxch st(6)
            fst dword ptr [esp + 0x50]
            fxch st(4)
            fst dword ptr [esp + 0x54]
            fxch st(2)
            fst dword ptr [esp + 0x58]
            fxch st(4)
            fadd dword ptr [esp + 0x74]
            push ecx
            lea eax, [esp + 0x24]
            fstp dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x6c]
            fxch st(2)
            fadd dword ptr [esp + 0x7c]
            fstp dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x70]
            fxch st(4)
            fadd dword ptr [esp + 0x80]
            fstp dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x74]
            fxch st(3)
            fsub dword ptr [esp + 0x78]
            fstp dword ptr [esp + 0x60]
            fld dword ptr [esi + 0x20]
            fxch st(1)
            fsub dword ptr [esp + 0x7c]
            fstp dword ptr [esp + 0x64]
            fxch st(5)
            fsub dword ptr [esp + 0x80]
            fxch st(1)
            fsub dword ptr [esp + 0x78]
            fxch st(3)
            fsub dword ptr [esp + 0x7c]
            fxch st(2)
            fsub dword ptr [esp + 0x80]
            fxch st(5)
            fchs
            fxch st(1)
            fstp dword ptr [esp + 0x68]
            fxch st(2)
            fstp dword ptr [esp + 0x6c]
            fstp dword ptr [esp + 0x70]
            fxch st(2)
            fstp dword ptr [esp + 0x74]
            fxch st(1)
            fstp dword ptr [esp]
            push ecx
            fstp st(0)
            fld dword ptr [esi + 0x1c]
            fchs
            fstp dword ptr [esp]
            fld dword ptr [esi + 0x18]
            fchs
            push ecx
            fstp dword ptr [esp]
            push eax
            call BrMatrix34Translate
            add esp, 0x10
            test di, di
            je L0043a49b
            lea ecx, [esp + 0x20]
            push edi
            push ecx
            call BrMatrix34PostRotateY
            add esp, 8
    L0043a49b:
            test bx, bx
            je L0043a4ae
            lea edx, [esp + 0x20]
            push ebx
            push edx
            call BrMatrix34PostRotateX
            add esp, 8
    L0043a4ae:
            test bp, bp
            je L0043a4c1
            lea eax, [esp + 0x20]
            push ebp
            push eax
            call BrMatrix34PostRotateZ
            add esp, 8
    L0043a4c1:
            mov ecx, dword ptr [esi + 0x20]
            mov edx, dword ptr [esi + 0x1c]
            mov eax, dword ptr [esi + 0x18]
            push ecx
            push edx
            lea ecx, [esp + 0x28]
            push eax
            push ecx
            call BrMatrix34PostTranslate
            add esp, 0x10
            mov ecx, 0x18
            call ARStartPipingSession
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0x20]
            push edx
            push offset FUN_0043a560
            xor edx, edx
            call DRActorEnumRecurseWithTranslation
            call AREndPipingSession
            mov eax, dword ptr [esp + 0x50]
            mov ecx, dword ptr [esp + 0x54]
            mov edx, dword ptr [esp + 0x58]
            mov dword ptr [esi + 0x44], eax
            mov eax, dword ptr [esp + 0x5c]
            mov dword ptr [esi + 0x48], ecx
            mov ecx, dword ptr [esp + 0x60]
            mov dword ptr [esi + 0x4c], edx
            mov edx, dword ptr [esp + 0x64]
            mov dword ptr [esi + 0x50], eax
            mov eax, dword ptr [esp + 0x68]
            mov dword ptr [esi + 0x54], ecx
            mov ecx, dword ptr [esp + 0x6c]
            mov dword ptr [esi + 0x58], edx
            mov edx, dword ptr [esp + 0x70]
            mov dword ptr [esi + 0x5c], eax
            mov eax, dword ptr [esp + 0x74]
            mov dword ptr [esi + 0x60], ecx
            mov ecx, dword ptr [esp + 0x78]
            mov dword ptr [esi + 0x64], edx
            mov edx, dword ptr [esp + 0x7c]
            mov dword ptr [esi + 0x68], eax
            mov dword ptr [esi + 0x6c], ecx
            mov dword ptr [esi + 0x70], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x78
            ret 0x10
            nop
            nop
            nop
            nop
    }
}
