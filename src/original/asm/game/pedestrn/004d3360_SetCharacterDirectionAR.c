/* Original assembly of SetCharacterDirectionAR. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d3360
void C2_NAKED C2_HOOK_FASTCALL SetCharacterDirectionAR(tPed_character_instance* pPed, br_vector3* pDir, br_vector3* pUp) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov ebp, edx
            test byte ptr [esi + 0x14], 1
            je L004d3380
            mov eax, dword ptr [esi]
            movsx edx, byte ptr [esi + 5]
            mov ecx, dword ptr [eax + 0x28]
            mov eax, dword ptr [ecx + 0x38]
            mov ebx, dword ptr [eax + edx*8 + 4]
            jmp L004d3389
    L004d3380:
            mov ecx, esi
            call GetRootObject
            mov ebx, eax
    L004d3389:
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004d339f
            mov eax, dword ptr [gBOOL_00744804]
            test eax, eax
            je L004d34d8
    L004d339f:
            test byte ptr [esi + 0x14], 4
            jne L004d33e0
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L004d33e0
            mov edi, dword ptr [esi + 0xe4]
            mov eax, dword ptr [gPedestrian_array]
            mov ecx, edi
            sub ecx, eax
            mov eax, 0x30c30c31
            imul ecx
            movsx eax, word ptr [edi + 6]
            mov ecx, edx
            sar ecx, 4
            mov edx, ecx
            shr edx, 0x1f
            add ecx, edx
            mov edx, ebp
            shl eax, 0x10
            or ecx, eax
            call PipeSinglePedDir
    L004d33e0:
            mov ecx, dword ptr [esp + 0x14]
            mov edx, ebp
            push ecx
            mov ecx, esi
            call SetCharacterDirection
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L004d34d8
            mov ecx, dword ptr [ebx]
            lea edx, [ebx + 0x8c]
            add ecx, 0x2c
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx]
            fxch st(2)
            fmulp st(4), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fmul dword ptr [edx]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gPed_matrix_orientation_threshold]
            fnstsw ax
            test ah, 1
            jne L004d3483
            fld dword ptr [edx + 0xc]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [edx + 0x10]
            fld dword ptr [edx + 0x14]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 0x14]
            faddp st(1), st(0)
            fcomp dword ptr [gPed_matrix_orientation_threshold]
            fnstsw ax
            test ah, 1
            jne L004d3483
            fld dword ptr [ecx + 0x18]
            fld dword ptr [edx + 0x18]
            fld dword ptr [edx + 0x1c]
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [ecx + 0x20]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [edx + 0x20]
            faddp st(1), st(0)
            fcomp dword ptr [gPed_matrix_orientation_threshold]
            fnstsw ax
            test ah, 1
            je L004d34d8
    L004d3483:
            test byte ptr [esi + 0x14], 1
            je L004d349b
            mov edx, dword ptr [esi]
            movsx ecx, byte ptr [esi + 5]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x38]
            mov eax, dword ptr [edx + ecx*8 + 4]
            jmp L004d34a2
    L004d349b:
            mov ecx, esi
            call GetRootObject
    L004d34a2:
            mov ecx, 0x2c
            lea edx, [eax + 0x8c]
    L004d34ad:
            mov esi, 3
    L004d34b2:
            mov edi, dword ptr [eax]
            add ecx, 4
            add edx, 4
            dec esi
            mov edi, dword ptr [edi + ecx - 4]
            mov dword ptr [edx - 4], edi
            jne L004d34b2
            cmp ecx, 0x50
            jl L004d34ad
            mov ecx, dword ptr [eax + 0x19c]
            or ch, 1
            mov dword ptr [eax + 0x19c], ecx
    L004d34d8:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
            nop
    }
}
