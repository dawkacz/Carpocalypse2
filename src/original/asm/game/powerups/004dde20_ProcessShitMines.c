/* Original assembly of ProcessShitMines. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004dde20
void C2_NAKED C2_HOOK_FASTCALL ProcessShitMines(tU32 pTime) {
    __asm {
            push ecx
            push ebx
            push ebp
            push esi
            push edi
            mov dword ptr [esp + 0x10], ecx
            xor ebx, ebx
    L004dde2b:
            mov eax, ebx
            shl eax, 3
            sub eax, ebx
            lea edi, [eax*8 + gShit_mines]
            mov eax, dword ptr [eax*8 + gShit_mines]
            test al, 1
            je L004ddfe2
            test al, 0x80
            je L004ddfab
            mov esi, dword ptr [edi + 0x28]
            test esi, esi
            je L004ddfab
            and al, 0x7f
            mov dword ptr [edi], eax
            fld dword ptr [esi + 0x4c8]
            fcomp qword ptr [gDOUBLE_0058ac18]
            fnstsw ax
            test ah, 0x41
            je L004ddff2
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004dde9f
            mov ecx, esi
            call NetPlayerFromCar
            test eax, eax
            je L004dde9f
            mov ecx, esi
            call NetPlayerFromCar
            mov ecx, dword ptr [eax + 0x80]
            test ecx, ecx
            jne L004ddff2
    L004dde9f:
            mov eax, dword ptr [esi + 0x1b4]
            test eax, eax
            jne L004ddff2
            fld dword ptr [edi + 0x2c]
            fmul dword ptr [gFLOAT_0058ac40]
            push ecx
            mov ecx, esi
            mov ebp, 1
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call TotallySpamTheModel
    L004ddec6:
            test ebp, ebp
            je L004ddfab
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004ddee0
            cmp eax, 2
            jne L004ddfab
    L004ddee0:
            mov ecx, dword ptr [edi + 0x10]
            mov edx, dword ptr [edi + 0xc]
            mov ebp, dword ptr [esi + 8]
            push ecx
            push edx
            call FRandomBetween
            fld dword ptr [ebp + 4]
            fmul qword ptr [gDouble_0058abe0]
            fdivp st(1), st(0)
            fadd dword ptr [ebp + 0x6c]
            fstp dword ptr [ebp + 0x6c]
            mov eax, dword ptr [edi + 0x14]
            mov ebp, dword ptr [esi + 8]
            push eax
            call FRandomPosNeg
            fmul qword ptr [gDouble_0058abe8]
            fld dword ptr [ebp + 4]
            fdivp st(1), st(0)
            fadd dword ptr [ebp + 0x7c]
            fstp dword ptr [ebp + 0x7c]
            mov ecx, dword ptr [edi + 0x18]
            mov ebp, dword ptr [esi + 8]
            push ecx
            call FRandomPosNeg
            fmul qword ptr [gDouble_0058abe8]
            fld dword ptr [ebp + 4]
            fdivp st(1), st(0)
            fadd dword ptr [ebp + 0x74]
            fstp dword ptr [ebp + 0x74]
            mov edx, dword ptr [esi + 8]
            mov byte ptr [edx + 0xec], 0
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            mov eax, dword ptr [esi + 8]
            add ecx, 0x28
            mov dword ptr [eax + 0x49c], ecx
            mov eax, dword ptr [esi + 0x1b8]
            test eax, eax
            jne L004ddfab
            xor ebx, ebx
    L004ddf63:
            fld dword ptr [edi + 0x2c]
            fmul dword ptr [gFLOAT_0058ac8c]
            call _ftol
            mov edx, eax
            xor ecx, ecx
            call IRandomBetween
            mov edx, ebx
            mov ecx, esi
            push eax
            call DoDamage
            inc ebx
            cmp ebx, 0xc
            jl L004ddf63
            mov eax, dword ptr [edi + 0x30]
            cmp esi, eax
            je L004ddfab
            mov dword ptr [esi + 0x13ec], eax
            call PDGetTotalTime
            xor edx, edx
            mov ecx, esi
            mov dword ptr [esi + 0x13e4], eax
            call CrashEarnings
    L004ddfab:
            mov eax, dword ptr [edi]
            test al, 0x20
            je L004ddfb7
            and al, 0xdf
            mov dword ptr [edi], eax
            jmp L004ddfdb
    L004ddfb7:
            test al, 2
            je L004ddfcc
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edi + 4]
            cmp ecx, edx
            jae L004ddfe2
            and al, 0xfc
            mov dword ptr [edi], eax
            jmp L004ddfe2
    L004ddfcc:
            test al, 4
            je L004ddfe2
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edi + 4]
            cmp ecx, eax
            jae L004ddfe2
    L004ddfdb:
            mov ecx, edi
            call MineExplode
    L004ddfe2:
            inc ebx
            cmp ebx, 0x14
            jl L004dde2b
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L004ddff2:
            xor ebp, ebp
            jmp L004ddec6
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
