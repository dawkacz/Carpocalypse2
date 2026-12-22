/* Original assembly of GetOilFrictionFactors. oil.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a7530
void C2_NAKED C2_HOOK_FASTCALL GetOilFrictionFactors(tCar_spec* pCar, br_scalar* pFl, br_scalar* pFr, br_scalar* pRl, br_scalar* pRr) {
    __asm {
            sub esp, 0x24
            mov eax, dword ptr [esp + 0x28]
            push ebx
            push ebp
            push esi
            mov esi, ecx
            mov dword ptr [edx], 0x3f800000
            mov ecx, dword ptr [esp + 0x38]
            mov dword ptr [eax], 0x3f800000
            mov eax, dword ptr [esp + 0x3c]
            push edi
            mov dword ptr [ecx], 0x3f800000
            mov dword ptr [esp + 0x24], edx
            test esi, esi
            mov dword ptr [eax], 0x3f800000
            je L004a77c2
            cmp dword ptr [esi + 0xc], 5
            jle L004a77c2
            mov eax, dword ptr [esi + 0x1594]
            test eax, eax
            je L004a774a
            xor ebx, ebx
            mov edi, offset gOily_spills+0x50
            mov dword ptr [esp + 0x10], ebx
    L004a758c:
            fld dword ptr [edi - 4]
            mov ecx, dword ptr [edi - 8]
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [gMatchData_0058a450]
            mov dword ptr [esp + 0x1c], ecx
            fnstsw ax
            test ah, 0x40
            jne L004a772e
            mov eax, dword ptr [esi + 0x1594]
            mov edx, 1
            mov ecx, ebx
            shl edx, cl
            test edx, eax
            je L004a772e
            mov eax, dword ptr [edi - 0x10]
            mov edx, dword ptr [esi + 0x10]
            mov ecx, dword ptr [edi - 0xc]
            mov dword ptr [esp + 0x18], eax
            add edx, 0x2c
            mov dword ptr [esp + 0x14], ecx
            lea eax, [esi + 0x123c]
            push edx
            lea ecx, [esp + 0x2c]
            push eax
            push ecx
            call BrMatrix34ApplyP
            add esp, 0xc
            mov edx, ebx
            lea ecx, [esp + 0x28]
            call PointInSpill
            mov ebx, dword ptr [esp + 0x1c]
            mov ebp, dword ptr [esp + 0x20]
            test eax, eax
            je L004a762c
            push ebp
            push ebx
            call SRandomBetween
            fstp dword ptr [esi + 0x16d4]
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x18]
            push edx
            push eax
            call SRandomBetween
            fstp dword ptr [esi + 0x16e4]
            mov ecx, dword ptr [edi]
            mov dword ptr [esi + 0x1704], ecx
    L004a762c:
            mov edx, dword ptr [esi + 0x10]
            lea eax, [esi + 0x1248]
            add edx, 0x2c
            lea ecx, [esp + 0x28]
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov edx, dword ptr [esp + 0x1c]
            add esp, 0xc
            lea ecx, [esp + 0x28]
            call PointInSpill
            test eax, eax
            je L004a7682
            push ebp
            push ebx
            call SRandomBetween
            fstp dword ptr [esi + 0x16d8]
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x18]
            push edx
            push eax
            call SRandomBetween
            fstp dword ptr [esi + 0x16e8]
            mov ecx, dword ptr [edi]
            mov dword ptr [esi + 0x1708], ecx
    L004a7682:
            mov edx, dword ptr [esi + 0x10]
            lea eax, [esi + 0x1224]
            add edx, 0x2c
            lea ecx, [esp + 0x28]
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov edx, dword ptr [esp + 0x1c]
            add esp, 0xc
            lea ecx, [esp + 0x28]
            call PointInSpill
            test eax, eax
            je L004a76d8
            push ebp
            push ebx
            call SRandomBetween
            fstp dword ptr [esi + 0x16cc]
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x18]
            push edx
            push eax
            call SRandomBetween
            fstp dword ptr [esi + 0x16dc]
            mov ecx, dword ptr [edi]
            mov dword ptr [esi + 0x16fc], ecx
    L004a76d8:
            mov edx, dword ptr [esi + 0x10]
            lea eax, [esi + 0x1230]
            add edx, 0x2c
            lea ecx, [esp + 0x28]
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov edx, dword ptr [esp + 0x1c]
            add esp, 0xc
            lea ecx, [esp + 0x28]
            call PointInSpill
            test eax, eax
            je L004a772e
            push ebp
            push ebx
            call SRandomBetween
            fstp dword ptr [esi + 0x16d0]
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x18]
            push edx
            push eax
            call SRandomBetween
            fstp dword ptr [esi + 0x16e0]
            mov ecx, dword ptr [edi]
            mov dword ptr [esi + 0x1700], ecx
    L004a772e:
            mov ebx, dword ptr [esp + 0x10]
            add edi, 0x54
            inc ebx
            cmp edi, offset gMinimum_yness_before_knackerisation
            mov dword ptr [esp + 0x10], ebx
            jl L004a758c
            mov edx, dword ptr [esp + 0x24]
    L004a774a:
            fld dword ptr [esi + 0x16d4]
            fcomp dword ptr [gMatchData_0058a450]
            fnstsw ax
            test ah, 0x40
            jne L004a7765
            mov eax, dword ptr [esi + 0x16e4]
            mov dword ptr [edx], eax
    L004a7765:
            fld dword ptr [esi + 0x16d8]
            fcomp dword ptr [gMatchData_0058a450]
            fnstsw ax
            test ah, 0x40
            jne L004a7784
            mov edx, dword ptr [esp + 0x38]
            mov ecx, dword ptr [esi + 0x16e8]
            mov dword ptr [edx], ecx
    L004a7784:
            fld dword ptr [esi + 0x16cc]
            fcomp dword ptr [gMatchData_0058a450]
            fnstsw ax
            test ah, 0x40
            jne L004a77a3
            mov ecx, dword ptr [esp + 0x3c]
            mov eax, dword ptr [esi + 0x16dc]
            mov dword ptr [ecx], eax
    L004a77a3:
            fld dword ptr [esi + 0x16d0]
            fcomp dword ptr [gMatchData_0058a450]
            fnstsw ax
            test ah, 0x40
            jne L004a77c2
            mov eax, dword ptr [esp + 0x40]
            mov edx, dword ptr [esi + 0x16e0]
            mov dword ptr [eax], edx
    L004a77c2:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret 0xc
            nop
            nop
            nop
            nop
    }
}
