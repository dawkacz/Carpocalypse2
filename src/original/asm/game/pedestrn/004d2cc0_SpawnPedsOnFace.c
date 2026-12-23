/* Original assembly of SpawnPedsOnFace. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d2cc0
void C2_NAKED C2_HOOK_FASTCALL SpawnPedsOnFace(br_face *pFace, br_model *pModel) {
    __asm {
            sub esp, 0xe4
            mov eax, dword ptr [gNet_mode]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            mov dword ptr [esp + 0x28], edx
            mov ebp, ecx
            jne L004d334e
            fld dword ptr [ebp + 0x1c]
            fcomp dword ptr [gPed_cos_max_slope]
            fnstsw ax
            test ah, 0x41
            jne L004d334e
            mov edx, dword ptr [ebp + 8]
            test edx, edx
            je L004d334e
            mov esi, dword ptr [edx + 4]
            test esi, esi
            je L004d334e
            mov edi, esi
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            add ecx, -5
            cmp ecx, 7
            jbe L004d334e
            cmp byte ptr [esi + 7], 0x3f
            jne L004d334e
            cmp dword ptr [gPed_count], 0x7d0
            jge L004d334e
            mov ecx, dword ptr [gCount_race_pedestrian_specs]
            mov ebx, dword ptr [gRace_pedestrian_specs]
            xor eax, eax
            mov dword ptr [esp + 0x24], ebx
            test ecx, ecx
            jle L004d334e
    L004d2d52:
            cmp dword ptr [ebx + 8], edx
            je L004d2d6e
            inc eax
            add ebx, 0x20
            cmp eax, ecx
            jl L004d2d52
            mov dword ptr [esp + 0x24], ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xe4
            ret
    L004d2d6e:
            mov eax, dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x24], ebx
            mov ecx, dword ptr [eax + 8]
            xor eax, eax
            mov ax, word ptr [ebp]
            lea edx, [eax + eax*4]
            lea eax, [ecx + edx*8]
            mov edx, dword ptr [ecx + edx*8]
            mov dword ptr [esp + 0x48], edx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esp + 0x4c], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esp + 0x50], eax
            xor eax, eax
            mov ax, word ptr [ebp + 2]
            lea edx, [eax + eax*4]
            lea eax, [ecx + edx*8]
            mov edx, dword ptr [ecx + edx*8]
            mov dword ptr [esp + 0x30], edx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esp + 0x34], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esp + 0x38], eax
            xor eax, eax
            mov ax, word ptr [ebp + 4]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x30]
            lea edx, [eax + eax*4]
            fmul dword ptr [esp + 0x50]
            lea eax, [ecx + edx*8]
            mov ecx, dword ptr [ecx + edx*8]
            fsubp st(1), st(0)
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esp + 0x3c], ecx
            mov dword ptr [esp + 0x40], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esp + 0x44], eax
            fld dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x30]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x3c]
            fmul dword ptr [esp + 0x38]
            fsubp st(1), st(0)
            fld dword ptr [esp + 0x3c]
            fmul dword ptr [esp + 0x50]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x48]
            fsubp st(1), st(0)
            fabs
            fmul dword ptr [gMatchFloat_0058a9f8]
            fmul qword ptr [gMatchDouble_0058ab48]
            fld dword ptr [ebx + 0xc]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 1
            je L004d2e3d
            fstp st(0)
            fld dword ptr [ebx + 0xc]
            fchs
            jmp L004d2e49
    L004d2e3d:
            fmul dword ptr [ebx + 0xc]
            fmul dword ptr [gMatchFloat_0058ab50]
            fsubr dword ptr [ebx + 0x10]
    L004d2e49:
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x2c]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            call floor
            add esp, 8
            call _ftol
            test eax, eax
            mov dword ptr [esp + 0x28], eax
            mov dword ptr [esp + 0x60], 0
            jle L004d3343
    L004d2e78:
            cmp dword ptr [gPed_count], 0x7d0
            jge L004d334e
            mov ecx, dword ptr [ebx + 4]
            mov edx, dword ptr [ecx]
            xor ecx, ecx
            dec edx
            call IRandomBetween
            mov edx, dword ptr [ebx + 4]
            mov edi, eax
            shl edi, 4
            mov ebp, dword ptr [edx + 4]
            or ecx, 0xffffffff
            add edi, ebp
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x64]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            xor ebp, ebp
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, dword ptr [gAnimalsOn]
            and ecx, 3
            test eax, eax
            rep movsb
            jne L004d2f01
            mov eax, dword ptr [gPed_animal_count]
            xor esi, esi
            test eax, eax
            jle L004d2f01
            mov edi, offset gPed_animal_names
    L004d2ede:
            mov edx, edi
            lea ecx, [esp + 0x64]
            call DRStricmp
            test eax, eax
            je L004d2efc
            mov eax, dword ptr [gPed_animal_count]
            inc esi
            add edi, 0x20
            cmp esi, eax
            jl L004d2ede
            jmp L004d2f01
    L004d2efc:
            mov ebp, 1
    L004d2f01:
            test ebp, ebp
            jne L004d332e
            push 0x3f800000
            call SRandomPosNeg
            mov dword ptr [esp + 0x1c], ebp
            fstp dword ptr [esp + 0x18]
            push 0x3f800000
            call SRandomPosNeg
            fstp dword ptr [esp + 0x20]
            push 0x3f666666
            push 0x3dcccccd
            call SRandomBetween
            fstp dword ptr [esp + 0x14]
            push 0x3f666666
            push 0x3dcccccd
            call SRandomBetween
            fst dword ptr [esp + 0x10]
            fadd dword ptr [esp + 0x14]
            fcomp dword ptr [gFLOAT_0058a9d8]
            fnstsw ax
            test ah, 0x41
            jne L004d2f80
            fld dword ptr [gFLOAT_0058a9d8]
            fld dword ptr [gFLOAT_0058a9d8]
            fsub dword ptr [esp + 0x14]
            fxch st(1)
            fsub dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x10]
    L004d2f80:
            fld dword ptr [gFLOAT_0058a9d8]
            fsub dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x34]
            fxch st(2)
            fsub dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(4)
            mov ecx, dword ptr [ebx]
            lea edx, [esp + 0xa4]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x3c]
            fmul dword ptr [esp + 0x10]
            push edx
            faddp st(1), st(0)
            fxch st(4)
            fmul st(0), st(3)
            fxch st(4)
            fstp dword ptr [esp + 0x58]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            faddp st(4), st(0)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            faddp st(3), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x48]
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            mov dword ptr [esp + 0x14], ecx
            mov ecx, dword ptr [gPed_count]
            mov eax, ecx
            shl eax, 3
            faddp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x60]
            sub eax, ecx
            mov ecx, dword ptr [gPedestrian_array]
            fstp st(0)
            lea eax, [eax + eax*2]
            lea ebp, [ecx + eax*4]
            call BrMatrix34Identity
            mov edx, dword ptr [esp + 0x58]
            mov eax, dword ptr [esp + 0x5c]
            mov ecx, dword ptr [esp + 0x60]
            mov dword ptr [esp + 0xcc], edx
            mov dword ptr [esp + 0xd0], eax
            mov dword ptr [esp + 0xd4], ecx
            add esp, 4
            lea edx, [esp + 0xa4]
            lea ecx, [esp + 0x64]
            call BuildCharacterInstance
            xor edx, edx
            mov dword ptr [ebp], eax
    L004d3069:
            mov esi, 2
    L004d306e:
            mov ecx, dword ptr [eax]
            mov ecx, dword ptr [ecx + 0x2c]
            mov ecx, dword ptr [ecx + edx]
            test ecx, ecx
            je L004d3085
            or byte ptr [ecx + 0x20], 0x20
            mov dword ptr [ecx + 0x24], 0x4d34e0
    L004d3085:
            add edx, 4
            dec esi
            jne L004d306e
            cmp edx, 0x20
            jl L004d3069
            lea edx, [esp + 0x64]
            lea eax, [esp + 0xd4]
            push edx
            push offset gMatchString_0065e698
            push eax
            call sprintf
            add esp, 0xc
            lea ecx, [esp + 0xd4]
            push ecx
            call BrMapFind
            mov ebx, eax
            add esp, 4
            test ebx, ebx
            jne L004d30d5
            lea edx, [esp + 0xd4]
            push edx
            push 0xa8
            call FatalError
            add esp, 8
    L004d30d5:
            lea edi, [esp + 0x64]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x84]
            repne scasb
            not ecx
            sub edi, ecx
            push 1
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            push offset gMatchString_0058f44c
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            lea edi, [esp + 0x8c]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            lea ecx, [esp + ecx + 0x8c]
            push ecx
            call sprintf
            add esp, 0xc
            lea edx, [esp + 0x84]
            push edx
            call BrMaterialFind
            add esp, 4
            test eax, eax
            je L004d3147
            push 8
            push eax
            mov dword ptr [eax + 0x40], ebx
            call BrMaterialUpdate
            add esp, 8
    L004d3147:
            mov edi, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x10]
            mov byte ptr [ebp + 4], 0x64
            mov dword ptr [ebp + 0x14], eax
            lea ecx, [edi + 0x14]
            mov dword ptr [ebp + 0x4c], 0x3f800000
            mov dword ptr [ebp + 0x18], ecx
            mov edx, dword ptr [eax + 0xc]
            push 0
            push 0
            test edx, edx
            push 0
            push 0
            je L004d3182
            mov ecx, dword ptr [eax + 8]
            call IRandomBetween
            mov edx, 0x1e
            push eax
            jmp L004d3186
    L004d3182:
            push -1
            xor edx, edx
    L004d3186:
            mov ecx, ebp
            call SetPedMove
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x18]
            fld st(2)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gPed_direction_length_epsilon]
            fnstsw ax
            test ah, 0x41
            jne L004d31fe
            fdivr qword ptr [gPed_kill_min_height]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            jmp L004d3218
    L004d31fe:
            fstp st(0)
            mov dword ptr [esp + 0x18], 0x3f800000
            mov dword ptr [esp + 0x1c], 0
            mov dword ptr [esp + 0x20], 0
    L004d3218:
            mov ecx, dword ptr [ebp]
            push offset y_unit_vector
            lea edx, [esp + 0x1c]
            call SetCharacterDirectionAR
            mov edx, dword ptr [esp + 0x54]
            mov eax, dword ptr [esp + 0x58]
            mov ecx, dword ptr [esp + 0x5c]
            mov dword ptr [ebp + 0x1c], edx
            mov dword ptr [ebp + 0x20], eax
            mov dword ptr [ebp + 0x24], ecx
            mov ecx, dword ptr [gCurrent_race+0x98]
            mov ebx, dword ptr [gPed_groups]
            mov eax, dword ptr [ecx + 0x210]
            cmp eax, 5
            jne L004d329b
            mov edx, dword ptr [edi + 4]
            mov esi, dword ptr [ecx + 0x21c]
            sub edx, ebx
            sar edx, 3
            cmp edx, esi
            jne L004d329b
            mov ecx, dword ptr [gPed_count]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            mov ecx, dword ptr [gPedestrian_array]
            lea eax, [eax + eax*2]
            or byte ptr [ecx + eax*4 + 9], 2
            mov edx, dword ptr [gPed_count]
            lea eax, [ecx + eax*4 + 8]
            push edx
            xor edx, edx
            xor ecx, ecx
            call AddSmashableRaceTarget
            jmp L004d331f
    L004d329b:
            cmp eax, 2
            jne L004d331f
            mov esi, dword ptr [ecx + 0x214]
            test esi, esi
            jge L004d32d3
            mov ecx, dword ptr [gPed_count]
            mov edi, dword ptr [gTotal_count_smash_peds]
            mov eax, ecx
            inc edi
            shl eax, 3
            sub eax, ecx
            mov ecx, dword ptr [gPedestrian_array]
            mov dword ptr [gTotal_count_smash_peds], edi
            lea eax, [eax + eax*2]
            lea eax, [ecx + eax*4 + 8]
            jmp L004d331b
    L004d32d3:
            xor edx, edx
            test esi, esi
            jle L004d331f
            mov eax, dword ptr [edi + 4]
            sub eax, ebx
            sar eax, 3
            add ecx, 0x218
    L004d32e7:
            cmp eax, dword ptr [ecx]
            je L004d32f5
            inc edx
            add ecx, 4
            cmp edx, esi
            jl L004d32e7
            jmp L004d331f
    L004d32f5:
            mov ecx, dword ptr [gPed_count]
            mov edi, dword ptr [gTotal_count_smash_peds]
            mov eax, ecx
            inc edi
            shl eax, 3
            sub eax, ecx
            mov dword ptr [gTotal_count_smash_peds], edi
            lea edx, [eax + eax*2]
            mov eax, dword ptr [gPedestrian_array]
            lea eax, [eax + edx*4 + 8]
    L004d331b:
            or byte ptr [eax + 1], 2
    L004d331f:
            mov eax, dword ptr [gPed_count]
            mov ebx, dword ptr [esp + 0x24]
            inc eax
            mov dword ptr [gPed_count], eax
    L004d332e:
            mov eax, dword ptr [esp + 0x60]
            mov ecx, dword ptr [esp + 0x28]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x60], eax
            jl L004d2e78
    L004d3343:
            fild dword ptr [esp + 0x28]
            fsubr dword ptr [esp + 0x2c]
            fstp dword ptr [ebx + 0x10]
    L004d334e:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xe4
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
