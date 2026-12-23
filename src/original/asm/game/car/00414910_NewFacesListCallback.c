/* Original assembly of NewFacesListCallback. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00414910
void C2_NAKED C2_HOOK_FASTCALL NewFacesListCallback(tPhysics_object* pCollision, tFace_ref* pPling_face) {
    __asm {
            sub esp, 0x20
            push esi
            mov esi, ecx
            push edi
            mov edi, edx
            mov eax, dword ptr [esi + 0x250]
            mov dword ptr [esp + 0xc], eax
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L00414c98
            mov edx, 7
            call PHILGetObjectProperty
            mov cl, byte ptr [esi + 0x238]
            cmp cl, 1
            je L00414959
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L00414c98
            jmp L0041495b
    L00414959:
            fstp st(0)
    L0041495b:
            test esi, esi
            je L004149d9
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L004149d9
            cmp cl, 1
            jne L004149d9
            cmp dword ptr [eax + 0xc], 8
            jne L004149d9
            cmp dword ptr [esi + 0x250], 0x461c4000
            je L004149d9
            mov eax, dword ptr [gDouble_pling_water]
            test eax, eax
            je L004149d9
            fld dword ptr [esi + 0x248]
            fld dword ptr [esi + 0x104]
            fld dword ptr [esi + 0x244]
            fld dword ptr [esi + 0x100]
            fld dword ptr [esi + 0x24c]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x108]
            faddp st(1), st(0)
            fsub dword ptr [esi + 0x250]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            je L004149d9
            mov dword ptr [gInTheSea], 1
            call FreezeCamera
    L004149d9:
            test edi, edi
            je L00414b75
            fld dword ptr [edi + 0x38]
            fabs
            fcomp dword ptr [gMatchFloat_005895d4]
            fnstsw ax
            test ah, 0x41
            jne L00414b75
            mov ecx, dword ptr [edi + 0x34]
            mov dword ptr [esi + 0x244], ecx
            mov edx, dword ptr [edi + 0x38]
            mov dword ptr [esi + 0x248], edx
            mov eax, dword ptr [edi + 0x3c]
            fld dword ptr [esi + 0x248]
            fcomp dword ptr [gFlyCarZero]
            mov dword ptr [esi + 0x24c], eax
            fnstsw ax
            test ah, 1
            je L00414a4f
            fld dword ptr [esi + 0x244]
            fchs
            fstp dword ptr [esi + 0x244]
            fld dword ptr [esi + 0x248]
            fchs
            fstp dword ptr [esi + 0x248]
            fld dword ptr [esi + 0x24c]
            fchs
            fstp dword ptr [esi + 0x24c]
    L00414a4f:
            fld dword ptr [edi + 0xc]
            fld dword ptr [esi + 0x24c]
            fld dword ptr [edi + 8]
            fld dword ptr [esi + 0x248]
            fld dword ptr [edi + 4]
            fxch st(3)
            fmulp st(4), st(0)
            test esi, esi
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x244]
            faddp st(1), st(0)
            fstp dword ptr [esp + 8]
            mov ecx, dword ptr [esp + 8]
            mov dword ptr [esi + 0x250], ecx
            je L00414bb3
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L00414bb3
            cmp byte ptr [esi + 0x238], 1
            jne L00414bb3
            cmp dword ptr [eax + 0xc], 8
            jne L00414bb3
            mov edx, dword ptr [edi]
            mov eax, dword ptr [edx + 4]
            cmp byte ptr [eax + 1], 0x21
            jne L00414b69
            fld dword ptr [esi + 0xf8]
            fld dword ptr [esi + 0x248]
            fld dword ptr [esi + 0xf4]
            fld dword ptr [esi + 0x244]
            fld dword ptr [esi + 0xfc]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x24c]
            faddp st(1), st(0)
            fsub dword ptr [esp + 8]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L00414b5d
            mov ecx, dword ptr [esi]
            lea edx, [esi + 0x24]
            add ecx, 0x2c
            push ecx
            lea ecx, [esp + 0x14]
            call GetNewBoundingBox
            fld dword ptr [esi + 0x248]
            fld dword ptr [esi + 0x244]
            fld dword ptr [esi + 0x24c]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsub dword ptr [esi + 0x250]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L00414b5d
            mov dword ptr [gInTheSea], 1
            call FreezeCamera
    L00414b5d:
            mov dword ptr [gDouble_pling_water], 1
            jmp L00414bb3
    L00414b69:
            mov dword ptr [gDouble_pling_water], 0
            jmp L00414bb3
    L00414b75:
            test esi, esi
            mov dword ptr [esi + 0x250], 0x461c4000
            je L00414bb3
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L00414bb3
            cmp byte ptr [esi + 0x238], 1
            jne L00414bb3
            cmp dword ptr [eax + 0xc], 8
            jne L00414bb3
            mov edx, dword ptr [gInTheSea]
            dec edx
            neg edx
            sbb edx, edx
            and edx, 0xfffffffe
            add edx, 2
            mov dword ptr [gInTheSea], edx
    L00414bb3:
            fld dword ptr [esp + 0xc]
            fsub dword ptr [esi + 0x250]
            fabs
            fcomp qword ptr [gMatchDouble_005895d8]
            fnstsw ax
            test ah, 0x41
            jne L00414c98
            mov edx, 6
            mov ecx, esi
            call PHILGetObjectProperty
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L00414c01
            mov ecx, 0x3b
            call ARStartPipingSession
            mov edx, esi
            mov ecx, esi
            call AddExtendedSplashToPipingSession
            call AREndPipingSession
    L00414c01:
            test esi, esi
            je L00414c98
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L00414c60
            cmp byte ptr [esi + 0x238], 1
            jne L00414c60
            test eax, eax
            je L00414c42
            cmp dword ptr [eax + 0xc], 5
            jle L00414c42
            mov ecx, 0x14
            call ARStartPipingSession
            mov ecx, esi
            call AddSplashToPipingSession
            call AREndPipingSession
            pop edi
            pop esi
            add esp, 0x20
            ret
    L00414c42:
            mov ecx, 0x3b
            call ARStartPipingSession
            mov edx, dword ptr [esi]
            mov ecx, esi
            call AddExtendedSplashToPipingSession
            call AREndPipingSession
            pop edi
            pop esi
            add esp, 0x20
            ret
    L00414c60:
            test esi, esi
            je L00414c98
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L00414c98
            mov al, byte ptr [esi + 0x238]
            cmp al, 2
            jb L00414c98
            cmp al, 4
            ja L00414c98
            mov ecx, 0x3b
            call ARStartPipingSession
            mov edx, dword ptr [esi + 0x23c]
            mov ecx, esi
            call AddExtendedSplashToPipingSession
            call AREndPipingSession
    L00414c98:
            pop edi
            pop esi
            add esp, 0x20
            ret
            nop
            nop
    }
}
