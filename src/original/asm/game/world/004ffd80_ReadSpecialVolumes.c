/* Original assembly of ReadSpecialVolumes. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ffd80
void C2_NAKED C2_HOOK_FASTCALL ReadSpecialVolumes(FILE* pF) {
    __asm {
            sub esp, 0x30
            push ebx
            push edi
            mov edi, ecx
            call GetAnInt
            mov ecx, edi
            mov dword ptr [gDefault_engine_noise_index], eax
            mov dword ptr [gDefault_water_spec_vol_real], 0x761b80
            call GetAnInt
            test eax, eax
            mov dword ptr ds:[0x75d77c], eax
            je L00500050
            lea ecx, [eax + eax*4]
            push 0xd2
            lea eax, [eax + ecx*2]
            lea edx, [eax + eax*4]
            shl edx, 2
            push edx
            call BrMemAllocate
            mov dword ptr ds:[0x75d780], eax
            mov ebx, eax
            mov eax, dword ptr ds:[0x75d77c]
            add esp, 8
            test eax, eax
            mov dword ptr [esp + 0x18], 0
            mov dword ptr [esp + 8], ebx
            jle L00500050
            push esi
            push ebp
            lea esi, [ebx + 8]
    L004ffdee:
            call PossibleService
            mov edx, offset gSpecial_effects_boundary_choices
            mov ecx, edi
            push 4
            call GetALineAndInterpretCommand
            cmp eax, 3
            mov dword ptr [ebx], eax
            mov dword ptr [esp + 0x24], eax
            jne L004ffe12
            mov dword ptr [ebx], 0
    L004ffe12:
            mov eax, dword ptr [ebx]
            sub eax, 0
            je L004ffe6e
            dec eax
            je L004ffe49
            dec eax
            je L004ffe31
            push 0x82
            call FatalError
            add esp, 4
            jmp L00500027
    L004ffe31:
            push 0
            push 0
            mov edx, ebx
            mov ecx, edi
            call ParseSpecialVolume
            mov dword ptr [gDefault_water_spec_vol_real], ebx
            jmp L00500027
    L004ffe49:
            lea eax, [esi + 8]
            lea ecx, [esi + 4]
            push eax
            push ecx
            push esi
            lea edx, [esi - 4]
            mov ecx, edi
            call GetFourScalars
            mov edx, ebx
            mov ecx, edi
            push 1
            push 0
            call ParseSpecialVolume
            jmp L00500027
    L004ffe6e:
            lea edx, [esi + 4]
            lea ebx, [esi - 4]
            push edx
            push esi
            mov edx, ebx
            mov ecx, edi
            call GetThreeScalars
            lea eax, [esi + 0x10]
            lea ecx, [esi + 0xc]
            push eax
            push ecx
            lea edx, [esi + 8]
            mov ecx, edi
            call GetThreeScalars
            lea eax, [esi + 0x1c]
            lea ecx, [esi + 0x18]
            push eax
            push ecx
            lea edx, [esi + 0x14]
            mov ecx, edi
            call GetThreeScalars
            lea eax, [esi + 0x28]
            lea ecx, [esi + 0x24]
            push eax
            push ecx
            lea edx, [esi + 0x20]
            mov ecx, edi
            call GetThreeScalars
            fld dword ptr ds:[0x58b148]
            fld dword ptr ds:[0x58b148]
            fld dword ptr ds:[0x58b14c]
            fld dword ptr ds:[0x58b14c]
            fld dword ptr ds:[0x58b14c]
            fxch st(4)
            fstp dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            lea ecx, [esi + 0x68]
            push ebx
            fstp dword ptr [esp + 0x38]
            lea edx, [esp + 0x2c]
            mov dword ptr [esp + 0x2c], 0xbf800000
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
            call GetNewBoundingBox
            lea ebp, [esi + 0x2c]
            push ebx
            push ebp
            call BrMatrix34Inverse
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x34]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [esi + 0x38]
            fld dword ptr [esi + 0x3c]
            fxch st(3)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            add esp, 8
            fst dword ptr [esp + 0x1c]
            fstp dword ptr [esi + 0x5c]
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x14]
            mov ebp, dword ptr [esp + 0x24]
            xor edx, edx
            fstp st(0)
            fld dword ptr [esi + 0x44]
            fld dword ptr [esi + 0x48]
            fld dword ptr [esi + 0x40]
            fld dword ptr [esi + 0x4c]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fxch st(3)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x14]
            test ebp, ebp
            sete dl
            faddp st(3), st(0)
            fxch st(4)
            fst dword ptr [esp + 0x18]
            push edx
            mov edx, dword ptr [esp + 0x14]
            fld st(3)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(5)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            push 0
            mov ecx, edi
            faddp st(3), st(0)
            fsqrt
            fxch st(2)
            fsqrt
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esi + 0x60]
            fxch st(1)
            fstp dword ptr [esi + 0x64]
            fstp st(0)
            call ParseSpecialVolume
            cmp dword ptr [esi + 0xac], -1
            je L00500023
            lea eax, [esi + 0x68]
            mov ecx, 3
    L004ffff9:
            _emit 0xd9
        _emit 0x00
            fsub dword ptr ds:[0x58b150]
            add eax, 4
            dec ecx
            fstp dword ptr [eax - 4]
            jne L004ffff9
            lea eax, [esi + 0x74]
            mov ecx, 3
    L00500012:
            _emit 0xd9
        _emit 0x00
            fsub dword ptr ds:[0x58b168]
            add eax, 4
            dec ecx
            fstp dword ptr [eax - 4]
            jne L00500012
    L00500023:
            mov ebx, dword ptr [esp + 0x10]
    L00500027:
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr ds:[0x75d77c]
            inc eax
            add ebx, 0xdc
            add esi, 0xdc
            cmp eax, ecx
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x10], ebx
            jl L004ffdee
            pop ebp
            pop esi
    L00500050:
            pop edi
            pop ebx
            add esp, 0x30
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
    }
}
