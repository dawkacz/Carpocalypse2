/* Original assembly of PissedEffect. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004df3b0
void C2_NAKED C2_HOOK_FASTCALL PissedEffect(tPowerup* powerup, tU32 time) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            push edi
            call GetTotalTime
            mov ebp, eax
            mov eax, dword ptr [gCredit_multiplier]
            test eax, eax
            je L004df565
            mov ebx, offset gPissed_flicker_frames
    L004df3d0:
            mov esi, ebx
            mov edi, 1
    L004df3d7:
            fld dword ptr [esi - 0x30]
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gFLOAT_0058ac0c]
            fnstsw ax
            test ah, 0x40
            jne L004df4e2
            _emit 0xd9
        _emit 0x06
            mov dword ptr [esp + 0x14], ebp
            mov dword ptr [esp + 0x18], 0
            fild qword ptr [esp + 0x14]
            fadd dword ptr [esi + 0x30]
            fxch st(1)
            call _CIfmod
            _emit 0xd8
        _emit 0x36
            fmul qword ptr [gDouble_0058abe8]
            fcom qword ptr [gMatchDouble_0058ac98]
            fnstsw ax
            test ah, 0x41
            jne L004df443
            fld qword ptr [gDouble_0058abe8]
            fsub st(0), st(1)
            fmul qword ptr [gMatchDouble_0058aca0]
            call _ftol
            shl eax, 2
            mov ecx, offset gCosine_array
            sub ecx, eax
            fstp st(0)
            _emit 0xd9
        _emit 0x01
            jmp L004df4ba
    L004df443:
            fcom qword ptr [gMatchDouble_0058aca8]
            fnstsw ax
            test ah, 0x41
            jne L004df471
            fsub qword ptr [gMatchDouble_0058aca8]
            fmul qword ptr [gMatchDouble_0058aca0]
            call _ftol
            mov edx, offset gCosine_array
            shl eax, 2
            sub edx, eax
            _emit 0xd9
        _emit 0x02
            fchs
            jmp L004df4ba
    L004df471:
            fcom qword ptr [gMatchDouble_0058acb0]
            fnstsw ax
            test ah, 0x41
            jne L004df4a3
            fld qword ptr [gMatchDouble_0058aca8]
            fsub st(0), st(1)
            fmul qword ptr [gMatchDouble_0058aca0]
            call _ftol
            mov ecx, offset gCosine_array
            shl eax, 2
            sub ecx, eax
            fstp st(0)
            _emit 0xd9
        _emit 0x01
            fchs
            jmp L004df4ba
    L004df4a3:
            fmul qword ptr [gMatchDouble_0058aca0]
            call _ftol
            shl eax, 2
            mov edx, offset gCosine_array
            sub edx, eax
            _emit 0xd9
        _emit 0x02
    L004df4ba:
            fmul dword ptr [esp + 0x10]
            fsub dword ptr [gMatchFloat_0058acb8]
            fmul dword ptr [gCamera_angle]
            fmul qword ptr [gMatchDouble_0058acc0]
            call _ftol
            mov ecx, dword ptr [gCamera]
            mov edx, dword ptr [ecx + 0x5c]
            mov word ptr [edx + 6], ax
    L004df4e2:
            add esi, 4
            dec edi
            jne L004df3d7
            add ebx, 0xc
            cmp ebx, offset gPissed_flicker_limit
            jl L004df3d0
            call GetTotalTime
            cmp eax, dword ptr [gPissed_next_time]
            jbe L004df565
            push -1
            mov edx, 0x14000
            mov ecx, 0xc000
            call IRandomBetween
            mov ecx, 0x32
            push eax
            push 0xff
            push 0xff
            push 1
            call PercentageChance
            mov ecx, dword ptr [gXXX_outlet]
            mov edx, eax
            neg edx
            sbb edx, edx
            add edx, 0xe13
            call DRS3StartSound2
            mov edx, 0xbb8
            mov ecx, 0x5dc
            call IRandomBetween
            mov esi, eax
            call GetTotalTime
            add esi, eax
            mov dword ptr [gPissed_next_time], esi
    L004df565:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
            nop
            nop
            nop
    }
}
