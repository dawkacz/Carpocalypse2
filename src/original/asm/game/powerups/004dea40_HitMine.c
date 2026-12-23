/* Original assembly of HitMine. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004dea40
int C2_NAKED C2_HOOK_FASTCALL HitMine(tPowerup* powerup, tCar_spec* car) {
    __asm {
            push ecx
            push ebx
            push ebp
            push esi
            mov esi, edx
            push edi
            mov ebx, ecx
            fld dword ptr [esi + 0x4c8]
            fcomp qword ptr [gDOUBLE_0058ac18]
            fnstsw ax
            test ah, 0x41
            je L004deb86
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004dea89
            mov ecx, esi
            call NetPlayerFromCar
            test eax, eax
            je L004dea89
            mov ecx, esi
            call NetPlayerFromCar
            mov ecx, dword ptr [eax + 0x80]
            test ecx, ecx
            jne L004deb86
    L004dea89:
            mov eax, dword ptr [ebx + 0x48]
            mov edi, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 4]
            mov edx, dword ptr [eax]
            push ecx
            push edx
            call FRandomBetween
            fld dword ptr [edi + 4]
            fmul qword ptr [gDouble_0058abe0]
            fdivp st(1), st(0)
            fadd dword ptr [edi + 0x6c]
            fstp dword ptr [edi + 0x6c]
            mov eax, dword ptr [ebx + 0x48]
            mov edi, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 8]
            push ecx
            call FRandomPosNeg
            fmul qword ptr [gDouble_0058abe8]
            fld dword ptr [edi + 4]
            fdivp st(1), st(0)
            fadd dword ptr [edi + 0x7c]
            fstp dword ptr [edi + 0x7c]
            mov edx, dword ptr [ebx + 0x48]
            mov edi, dword ptr [esi + 8]
            mov eax, dword ptr [edx + 0xc]
            push eax
            call FRandomPosNeg
            fmul qword ptr [gDouble_0058abe8]
            fld dword ptr [edi + 4]
            fdivp st(1), st(0)
            test esi, esi
            fadd dword ptr [edi + 0x74]
            fstp dword ptr [edi + 0x74]
            je L004deb5b
            cmp dword ptr [esi + 0xc], 5
            jle L004deb5b
            fld dword ptr [esi + 0x18d0]
            fmul qword ptr [gDOUBLE_0058ac48]
            mov eax, dword ptr [esi + 0x1b8]
            test eax, eax
            fstp dword ptr [esp + 0x10]
            jne L004deb3c
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gFLOAT_0058ac8c]
            xor edi, edi
            call _ftol
            mov ebp, eax
    L004deb23:
            mov edx, ebp
            xor ecx, ecx
            call IRandomBetween
            mov edx, edi
            mov ecx, esi
            push eax
            call DamageUnit
            inc edi
            cmp edi, 0xc
            jl L004deb23
    L004deb3c:
            mov eax, dword ptr [esi + 0x1b4]
            test eax, eax
            jne L004deb5b
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gFLOAT_0058ac40]
            push ecx
            mov ecx, esi
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call TotallySpamTheModel
    L004deb5b:
            mov ecx, dword ptr [esi + 8]
            mov eax, 0x2fa0be83
            mov byte ptr [ecx + 0xec], 0
            mov ebp, dword ptr [gPowerup_array]
            sub ebx, ebp
            imul ebx
            mov eax, edx
            sar eax, 5
            mov edx, eax
            shr edx, 0x1f
            add eax, edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L004deb86:
            mov ebp, dword ptr [gPowerup_array]
            mov eax, 0x2fa0be83
            sub ebx, ebp
            pop edi
            imul ebx
            mov eax, edx
            pop esi
            sar eax, 5
            mov ecx, eax
            pop ebp
            shr ecx, 0x1f
            add eax, ecx
            pop ebx
            pop ecx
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
    }
}
