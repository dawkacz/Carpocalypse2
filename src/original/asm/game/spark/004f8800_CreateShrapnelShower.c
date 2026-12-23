/* Original assembly of CreateShrapnelShower. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f8800
void C2_NAKED C2_HOOK_FASTCALL CreateShrapnelShower(const br_vector3* pPosition, const br_vector3* pVelocity, const br_vector3* pDirection, br_scalar pStrength, tCar_spec* pCar1, tCar_spec* pCar2, int pMaterialCount, br_material** pMaterials) {
    __asm {
            fld dword ptr [esp + 8]
            fcomp dword ptr [gFLOAT_0058aff0]
            sub esp, 0x20
            push ebx
            push ebp
            fnstsw ax
            push esi
            push edi
            test ah, 1
            mov ebx, ecx
            jne L004f8b38
            mov eax, dword ptr [esp + 0x48]
            test eax, eax
            je L004f882e
            fld dword ptr [gFLOAT_0058b030]
            jmp L004f8834
    L004f882e:
            fld dword ptr [gFLOAT_0058b034]
    L004f8834:
            fld dword ptr [edx + 4]
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 1
            je L004f8847
            fsub dword ptr [edx + 4]
    L004f8847:
            mov esi, dword ptr [esp + 0x34]
            fld dword ptr [esi + 4]
            fmul st(0), st(1)
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esi]
            fxch st(4)
            fadd dword ptr [edx + 4]
            fxch st(3)
            fxch st(4)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(4)
            fld dword ptr [esp + 0x38]
            fmul dword ptr [gFLOAT_0058b038]
            fxch st(3)
            fsubr dword ptr [edx]
            fxch st(1)
            fsubr dword ptr [edx + 8]
            fxch st(2)
            fsubp st(4), st(0)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            call _ftol
            lea eax, [eax + eax*2]
            shl eax, 2
            cmp eax, 0x14
            fstp st(0)
            jle L004f88a7
            mov eax, 0x14
    L004f88a7:
            fld dword ptr [esp + 0x38]
            fsub dword ptr [gFLOAT_0058b03c]
            test eax, eax
            fmul dword ptr [gFLOAT_0058b040]
            fmul dword ptr [gFLOAT_0058b044]
            fstp dword ptr [esp + 0x38]
            jle L004f8b38
            fld dword ptr [esp + 0x28]
            fsubr qword ptr [gDOUBLE_0058b048]
            fld dword ptr [esp + 0x38]
            fchs
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            mov edi, dword ptr [esp + 0x38]
            mov ecx, dword ptr [gShrapnel_index]
            fstp dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x34], eax
    L004f88f5:
            mov edx, dword ptr [gShrapnel_flags]
            mov eax, 1
            shl eax, cl
            test edx, eax
            jne L004f8929
            lea edx, [ecx + ecx*4]
            lea eax, [ecx + edx*2]
            mov edx, dword ptr [gNon_track_actor]
            mov ecx, dword ptr [eax*4 + gShrapnel]
            push ecx
            push edx
            call BrActorAdd
            mov ecx, dword ptr [gShrapnel_index]
            add esp, 8
    L004f8929:
            mov edx, dword ptr [gShrapnel_flags]
            mov eax, 1
            shl eax, cl
            push edi
            push ebp
            or edx, eax
            mov dword ptr [gShrapnel_flags], edx
            lea edx, [ecx + ecx*4]
            lea eax, [ecx + edx*2]
            mov edx, dword ptr [ebx]
            mov ecx, dword ptr [eax*4 + gShrapnel]
            mov dword ptr [ecx + 0x50], edx
            mov eax, dword ptr [gShrapnel_index]
            lea ecx, [eax + eax*4]
            lea edx, [eax + ecx*2]
            mov ecx, dword ptr [ebx + 4]
            mov eax, dword ptr [edx*4 + gShrapnel]
            mov dword ptr [eax + 0x54], ecx
            mov eax, dword ptr [gShrapnel_index]
            lea edx, [eax + eax*4]
            lea eax, [eax + edx*2]
            mov edx, dword ptr [ebx + 8]
            mov ecx, dword ptr [eax*4 + gShrapnel]
            mov dword ptr [ecx + 0x58], edx
            call FRandomBetween
            mov eax, dword ptr [esp + 0x14]
            push ecx
            fstp dword ptr [esp]
            push edi
            push eax
            call FRandomBetween
            push ecx
            fstp dword ptr [esp]
            push edi
            push ebp
            call FRandomBetween
            push ecx
            lea ecx, [esp + 0x24]
            fstp dword ptr [esp]
            push ecx
            call BrVector3SetFloat
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esi + 8]
            fmul dword ptr [esp + 0x30]
            mov eax, dword ptr [gShrapnel_index]
            mov ecx, dword ptr [esp + 0x58]
            add esp, 0x10
            faddp st(1), st(0)
            fld dword ptr [esi]
            fmul dword ptr [esp + 0x18]
            lea edx, [eax + eax*4]
            faddp st(1), st(0)
            fld dword ptr [esi + 4]
            fmul st(0), st(1)
            fld dword ptr [esi + 8]
            fmul st(0), st(2)
            fld dword ptr [esi]
            fmul st(0), st(3)
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x1c]
            fsub st(0), st(4)
            fxch st(1)
            fsub st(0), st(3)
            fxch st(2)
            fsubr dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x24]
            fxch st(1)
            lea eax, [eax + edx*2]
            shl eax, 2
            fstp dword ptr [eax + gShrapnel+0x4]
            test ecx, ecx
            fxch st(1)
            fstp dword ptr [eax + gShrapnel+0x8]
            fxch st(1)
            fstp dword ptr [eax + gShrapnel+0xc]
            mov ecx, dword ptr [gPHIL_mechanics_time_sync]
            fadd dword ptr [eax + gShrapnel+0x4]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [eax + gShrapnel+0x4]
            fadd dword ptr [eax + gShrapnel+0x8]
            fstp dword ptr [eax + gShrapnel+0x8]
            fadd dword ptr [eax + gShrapnel+0xc]
            fstp dword ptr [eax + gShrapnel+0xc]
            mov dword ptr [eax + gShrapnel+0x10], ecx
            mov dword ptr [eax + gShrapnel+0x14], 0
            fstp st(0)
            fstp st(0)
            fstp st(0)
            je L004f8a90
            mov edx, dword ptr [esp + 0x44]
            xor ecx, ecx
            dec edx
            call IRandomBetween
            mov ecx, dword ptr [gShrapnel_index]
            lea edx, [ecx + ecx*4]
            lea ecx, [ecx + edx*2]
            mov edx, dword ptr [ecx*4 + gShrapnel]
            mov ecx, dword ptr [esp + 0x48]
            mov eax, dword ptr [ecx + eax*4]
            jmp L004f8b0c
    L004f8a90:
            mov edx, 2
            xor ecx, ecx
            call IRandomBetween
            test eax, eax
            jne L004f8abd
            mov eax, dword ptr [gShrapnel_index]
            lea ecx, [eax + eax*4]
            lea edx, [eax + ecx*2]
            mov ecx, dword ptr [gBlack_material]
            mov eax, dword ptr [edx*4 + gShrapnel]
            mov dword ptr [eax + 0x1c], ecx
            jmp L004f8b0f
    L004f8abd:
            mov edx, 1
            xor ecx, ecx
            call IRandomBetween
            test eax, eax
            je L004f8ad7
            mov edx, dword ptr [esp + 0x3c]
            mov dword ptr [esp + 0x38], edx
            jmp L004f8adf
    L004f8ad7:
            mov eax, dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x38], eax
    L004f8adf:
            mov ecx, dword ptr [esp + 0x38]
            mov edx, dword ptr [ecx + 0x6c]
            xor ecx, ecx
            dec edx
            call IRandomBetween
            mov ecx, dword ptr [gShrapnel_index]
            lea edx, [ecx + ecx*4]
            lea ecx, [ecx + edx*2]
            mov edx, dword ptr [ecx*4 + gShrapnel]
            mov ecx, dword ptr [esp + 0x38]
            mov eax, dword ptr [ecx + eax*4 + 0x84]
    L004f8b0c:
            mov dword ptr [edx + 0x1c], eax
    L004f8b0f:
            mov ecx, dword ptr [gShrapnel_index]
            inc ecx
            cmp ecx, 0x1e
            mov dword ptr [gShrapnel_index], ecx
            jl L004f8b29
            xor ecx, ecx
            mov dword ptr [gShrapnel_index], ecx
    L004f8b29:
            mov eax, dword ptr [esp + 0x34]
            dec eax
            mov dword ptr [esp + 0x34], eax
            jne L004f88f5
    L004f8b38:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 0x18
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
