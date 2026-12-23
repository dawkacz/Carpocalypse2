/* Original assembly of RecacheAndSetFace. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d1d70
C2_NAKED tPed_face_cache_0x34* C2_HOOK_FASTCALL RecacheAndSetFace(tPedestrian* pPed, int* pArg2, int* pArg3, br_vector3* pArg4, int pArg5, tU32 pTime) {
    __asm {
            sub esp, 0x10
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x20]
            mov ebp, edx
            mov ebx, ecx
            push edi
            mov dword ptr [esp + 0x1c], ebp
            mov dword ptr [ebp], 0
            mov dword ptr [esi], 0
            mov ecx, dword ptr [ebx]
            call GetCharacterMatrixPtr
            mov edx, dword ptr [ebx + 0xc]
            mov ecx, eax
            mov eax, dword ptr [esp + 0x2c]
            mov edi, dword ptr [edx + 0xb0]
            test eax, eax
            jne L004d201c
            test edi, edi
            je L004d201c
            fld dword ptr [ecx + 0x24]
            fsub dword ptr [edi + 0x24]
            fcomp qword ptr [gPed_face_cache_margin]
            fnstsw ax
            test ah, 0x41
            je L004d201c
            fld dword ptr [ecx + 0x28]
            fsub dword ptr [edi + 0x28]
            fcomp qword ptr [gPed_face_cache_margin]
            fnstsw ax
            test ah, 0x41
            je L004d201c
            fld dword ptr [ecx + 0x2c]
            fsub dword ptr [edi + 0x2c]
            fcomp qword ptr [gPed_face_cache_margin]
            fnstsw ax
            test ah, 0x41
            je L004d201c
            fld dword ptr [edi + 0x18]
            fsub dword ptr [ecx + 0x24]
            fcomp qword ptr [gPed_face_cache_margin]
            fnstsw ax
            test ah, 0x41
            je L004d201c
            fld dword ptr [edi + 0x1c]
            fsub dword ptr [ecx + 0x28]
            fcomp qword ptr [gPed_face_cache_margin]
            fnstsw ax
            test ah, 0x41
            je L004d201c
            fld dword ptr [edi + 0x20]
            fsub dword ptr [ecx + 0x2c]
            fcomp qword ptr [gPed_face_cache_margin]
            fnstsw ax
            test ah, 0x41
            je L004d201c
            mov esi, dword ptr [edi + 0x30]
            test esi, esi
            je L004d1f87
            fld dword ptr [esi + 0x18]
            fld dword ptr [esi + 0x10]
            fsub dword ptr [esi + 4]
            fxch st(1)
            fsub dword ptr [esi + 0xc]
            fld dword ptr [ecx + 0x2c]
            fld dword ptr [ecx + 0x24]
            fld dword ptr [esi + 0x24]
            fxch st(4)
            fst dword ptr [esp + 0x18]
            fst dword ptr [esp + 0x30]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x2c], eax
            fld dword ptr [esp + 0x2c]
            fxch st(4)
            fsub dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x1c]
            fsub dword ptr [esi + 4]
            fxch st(3)
            fsub dword ptr [esi + 0xc]
            fxch st(2)
            fsub dword ptr [esi + 4]
            fld dword ptr [esp + 0x30]
            fxch st(3)
            fstp dword ptr [esp + 0x30]
            fxch st(4)
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x2c]
            fxch st(5)
            fstp dword ptr [esp + 0x10]
            fxch st(5)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul st(0), st(1)
            fxch st(2)
            fsubp st(5), st(0)
            fxch st(3)
            fmul st(0), st(2)
            fsubp st(1), st(0)
            fmulp st(3), st(0)
            fxch st(2)
            fcomp dword ptr [gConst_replay_rate_zero]
            fxch st(1)
            fnstsw ax
            test ah, 1
            jne L004d1f83
            fxch st(1)
            fld st(1)
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fsubp st(2), st(0)
            fxch st(1)
            fmulp st(1), st(0)
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 1
            jne L004d1f87
            fld dword ptr [esi + 0x24]
            fld dword ptr [esi + 0x1c]
            fsub dword ptr [esi + 0x10]
            fxch st(1)
            fsub dword ptr [esi + 0x18]
            fld dword ptr [ecx + 0x2c]
            fld dword ptr [ecx + 0x24]
            fld dword ptr [esi + 0xc]
            fxch st(4)
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esi + 4]
            fxch st(2)
            fsub dword ptr [esi + 0x18]
            fxch st(1)
            fsub dword ptr [esi + 0x10]
            fxch st(4)
            fsub dword ptr [esi + 0x18]
            fxch st(2)
            fsub dword ptr [esi + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(4)
            fmul st(0), st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fsubp st(4), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fmulp st(2), st(0)
            fxch st(1)
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004d1f7f
            mov eax, 1
            jmp L004d1f8b
    L004d1f7f:
            xor eax, eax
            jmp L004d1f8b
    L004d1f83:
            fstp st(0)
            fstp st(0)
    L004d1f87:
            mov eax, dword ptr [esp + 0x24]
    L004d1f8b:
            test eax, eax
            je L004d2045
            test edx, edx
            je L004d1fc9
            mov ecx, dword ptr [ebx]
            call GetCharacterMatrixPtr
            mov ecx, dword ptr [esp + 0x28]
            xor edx, edx
            push ecx
            mov ecx, dword ptr [ebx]
            mov ebp, eax
            call GetClearanceFromCharacterInstance
            xor edx, edx
            mov dl, byte ptr [edi + 4]
            push ecx
            lea ecx, [ebp + 0x24]
            fstp dword ptr [esp]
            push edx
            mov edx, dword ptr [edi]
            call CastRayDownThruFaces
            mov dword ptr [edi + 0x30], eax
            mov ebp, dword ptr [esp + 0x1c]
    L004d1fc9:
            test esi, esi
            mov dword ptr [ebp], 1
            je L004d2006
            mov eax, dword ptr [edi + 0x30]
            test eax, eax
            je L004d2006
            mov ebx, dword ptr [ebx + 0xc]
            fld dword ptr [esi + 0x38]
            fld dword ptr [ebx + 4]
            fld dword ptr [esi + 0x3c]
            fld dword ptr [ebx + 8]
            fld dword ptr [esi + 0x34]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [ebx]
            faddp st(1), st(0)
            fcomp qword ptr [gPed_face_normal_threshold]
            fnstsw ax
            test ah, 1
            je L004d2045
    L004d2006:
            mov eax, dword ptr [esp + 0x24]
            mov dword ptr [eax], 1
            mov eax, edi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 0x10
    L004d201c:
            mov ecx, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x28]
            push ecx
            mov ecx, ebx
            call CachePedestrianFaces
            mov edx, dword ptr [ebx + 0xc]
            xor eax, eax
            mov edi, dword ptr [edx + 0xb0]
            test edi, edi
            setne al
            mov dword ptr [ebp], eax
            mov dword ptr [esi], 1
    L004d2045:
            mov eax, edi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 0x10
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
            nop
    }
}
