/* Original assembly of CreateSparks. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f7d60
void C2_NAKED C2_HOOK_FASTCALL CreateSparks(const br_vector3* pPosition, br_vector3* pVelocity, const br_vector3* pForce, br_scalar pStrength, tCar_spec* pCar) {
    __asm {
            sub esp, 0x40
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov ebp, ecx
            mov edx, dword ptr [esp + 0x54]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [edx]
            fxch st(2)
            fst dword ptr [esp + 0x54]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fxch st(2)
            faddp st(3), st(0)
            fld dword ptr [edx]
            fxch st(3)
            fsqrt
            fst dword ptr [esp + 0x54]
            fstp dword ptr [esp + 0x54]
            fxch st(2)
            fdiv dword ptr [esp + 0x54]
            fxch st(2)
            fdiv dword ptr [esp + 0x54]
            fxch st(1)
            fdiv dword ptr [esp + 0x54]
            fld dword ptr [edx + 4]
            fxch st(3)
            fstp dword ptr [esp + 0x44]
            fld dword ptr [edx + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x48]
            fld dword ptr [edi + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [edx]
            fxch st(3)
            fmul dword ptr [edi + 4]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(2)
            fmul dword ptr [edi]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp st(1)
            fcom dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 1
            je L004f7e26
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFLOAT_0058aff0]
            fld dword ptr [esp + 0x54]
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fdivr qword ptr [gDOUBLE_0058b010]
            fxch st(1)
            fdivr st(0), st(2)
            fxch st(1)
            fstp st(2)
            fsubp st(1), st(0)
            jmp L004f7e38
    L004f7e26:
            fstp st(0)
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFLOAT_0058aff0]
            fdivr qword ptr [gDOUBLE_0058b010]
    L004f7e38:
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 4]
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fadd dword ptr [edi + 4]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fadd dword ptr [edi + 8]
            fxch st(2)
            fmul dword ptr [edx]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fadd dword ptr [edi]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fsqrt
            push ecx
            xor ebx, ebx
            fst dword ptr [esp + 0x20]
            fmul dword ptr [gFLOAT_0058b018]
            fxch st(3)
            fstp dword ptr [edi]
            fstp dword ptr [edi + 4]
            fxch st(1)
            fsubr qword ptr [gDOUBLE_0058b020]
            fxch st(1)
            fstp dword ptr [edi + 8]
            fstp dword ptr [esp]
            push ebx
            call FRandomBetween
            fmul dword ptr [esp + 0x58]
            call _ftol
            cmp eax, 0xa
            jle L004f7edb
            mov eax, 0xa
    L004f7edb:
            cmp eax, ebx
            jle L004f8003
            mov ecx, dword ptr [gSpark_next]
            mov dword ptr [esp + 0x1c], eax
    L004f7eed:
            mov edx, dword ptr [ebp]
            mov eax, ecx
            shl eax, 6
            shl ecx, 6
            mov dword ptr [eax + gSparks+0x4], edx
            mov edx, dword ptr [ebp + 4]
            mov dword ptr [eax + gSparks+0x8], edx
            mov edx, dword ptr [ebp + 8]
            mov dword ptr [eax + gSparks+0xc], edx
            mov edx, dword ptr [esp + 0x44]
            mov dword ptr [eax + gSparks+0x28], edx
            mov edx, dword ptr [esp + 0x48]
            mov dword ptr [eax + gSparks+0x2c], edx
            mov edx, dword ptr [esp + 0x4c]
            mov dword ptr [eax + gSparks+0x30], edx
            mov edx, dword ptr [edi]
            mov dword ptr [eax + gSparks+0x10], edx
            mov edx, dword ptr [edi + 4]
            mov dword ptr [eax + gSparks+0x14], edx
            mov edx, dword ptr [edi + 8]
            push 0x3f666666
            push 0x3f000000
            mov dword ptr [eax + gSparks+0x18], edx
            lea esi, [ecx + gSparks+0x10]
            call FRandomBetween
            mov eax, dword ptr [gSpark_next]
            fmul dword ptr [esi]
            shl eax, 6
            push 0x3f666666
            push 0x3f000000
            fstp dword ptr [esi]
            lea esi, [eax + gSparks+0x14]
            call FRandomBetween
            fmul dword ptr [esi]
            push 0x3f666666
            push 0x3f000000
            fstp dword ptr [esi]
            mov esi, dword ptr [gSpark_next]
            shl esi, 6
            call FRandomBetween
            mov ecx, dword ptr [gSpark_next]
            mov eax, dword ptr [gSpark_flags]
            mov edx, 1
            shl edx, cl
            fmul dword ptr [esi + gSparks+0x18]
            or eax, edx
            inc ecx
            fstp dword ptr [esi + gSparks+0x18]
            mov dword ptr [gSpark_flags], eax
            mov eax, dword ptr [gPHIL_mechanics_time_sync]
            mov dword ptr [esi + gSparks], 0x3e8
            mov dword ptr [esi + gSparks+0x38], ebx
            mov dword ptr [esi + gSparks+0x34], eax
            cmp ecx, 0x20
            mov byte ptr [esi + gSparks+0x3c], bl
            mov dword ptr [gSpark_next], ecx
            jl L004f7ff4
            xor ecx, ecx
            mov dword ptr [gSpark_next], ecx
    L004f7ff4:
            mov eax, dword ptr [esp + 0x1c]
            dec eax
            mov dword ptr [esp + 0x1c], eax
            jne L004f7eed
    L004f8003:
            fld dword ptr [esp + 0x54]
            fmul dword ptr [esp + 0x58]
            fst dword ptr [esp + 0x58]
            fcomp dword ptr [gFLOAT_0058aff0]
            fnstsw ax
            test ah, 1
            jne L004f827d
            mov edx, dword ptr [esp + 0x5c]
            lea ecx, [esp + 0x2c]
            fld dword ptr [ebp]
            mov eax, dword ptr [edx + 0x10]
            lea edx, [esp + 0x38]
            fsub dword ptr [eax + 0x50]
            fld dword ptr [ebp + 4]
            fld dword ptr [ebp + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x2c]
            lea esi, [eax + 0x2c]
            fsub dword ptr [eax + 0x54]
            push esi
            push ecx
            push edx
            fstp dword ptr [esp + 0x3c]
            fsub dword ptr [eax + 0x58]
            fstp dword ptr [esp + 0x40]
            call BrMatrix34TApplyV
            mov esi, dword ptr [esp + 0x68]
            add esp, 0xc
            lea ecx, [esp + 0x44]
            lea edx, [esp + 0x20]
            mov eax, dword ptr [esi + 0x10]
            add eax, 0x2c
            push eax
            push ecx
            push edx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058b028]
            fld dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058b028]
            fld dword ptr [esp + 0x48]
            fxch st(4)
            fmul dword ptr [gFLOAT_0058b028]
            fld dword ptr [esp + 0x4c]
            fxch st(3)
            fstp dword ptr [esp + 0x38]
            fxch st(3)
            fadd dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fxch st(3)
            fadd dword ptr [esp + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0x44]
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            add esp, 0xc
            fadd dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x58]
            fmul dword ptr [gFLOAT_0058b02c]
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            call _ftol
            mov ecx, 3
            sub ecx, eax
            cmp ecx, 0xa
            jle L004f80fe
            mov ecx, 0xa
    L004f80fe:
            cmp ecx, ebx
            jle L004f8266
            mov dword ptr [esp + 0x58], ecx
            mov ecx, dword ptr [gSpark_next]
    L004f8110:
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(5)
            mov eax, ecx
            push 0x3f800000
            shl eax, 6
            push 0xbf800000
            fstp dword ptr [eax + gSparks+0x4]
            fxch st(3)
            fstp dword ptr [eax + gSparks+0x8]
            fxch st(1)
            fstp dword ptr [eax + gSparks+0xc]
            fstp dword ptr [eax + gSparks+0x28]
            fstp dword ptr [eax + gSparks+0x2c]
            fstp dword ptr [eax + gSparks+0x30]
            call FRandomBetween
            push ecx
            fstp dword ptr [esp]
            push 0x3f800000
            push 0xbe4ccccd
            call FRandomBetween
            push ecx
            fstp dword ptr [esp]
            push 0x3f800000
            push 0xbf800000
            call FRandomBetween
            lea eax, [esp + 0x34]
            push ecx
            fstp dword ptr [esp]
            push eax
            call BrVector3SetFloat
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            mov ecx, dword ptr [gSpark_next]
            mov esi, dword ptr [gSpark_flags]
            mov eax, ecx
            mov edx, 1
            faddp st(1), st(0)
            shl eax, 6
            shl edx, cl
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            fsubr dword ptr [esp + 0x3c]
            fxch st(2)
            fsubr dword ptr [esp + 0x40]
            fxch st(1)
            fsubr dword ptr [esp + 0x44]
            fxch st(2)
            fstp dword ptr [eax + gSparks+0x10]
            add esp, 0x10
            or esi, edx
            fstp dword ptr [eax + gSparks+0x14]
            mov dword ptr [gSpark_flags], esi
            mov esi, dword ptr [esp + 0x5c]
            fstp dword ptr [eax + gSparks+0x18]
            mov dword ptr [eax + gSparks], 0x3e8
            mov dword ptr [eax + gSparks+0x38], esi
            mov edx, dword ptr [gPHIL_mechanics_time_sync]
            inc ecx
            mov dword ptr [eax + gSparks+0x34], edx
            cmp ecx, 0x20
            mov dword ptr [gSpark_next], ecx
            mov byte ptr [eax + gSparks+0x3c], bl
            jl L004f8257
            xor ecx, ecx
            mov dword ptr [gSpark_next], ecx
    L004f8257:
            mov eax, dword ptr [esp + 0x58]
            dec eax
            mov dword ptr [esp + 0x58], eax
            jne L004f8110
    L004f8266:
            mov eax, dword ptr [esp + 0x54]
            push ebx
            push ebx
            push esi
            push esi
            lea ecx, [esp + 0x54]
            push eax
            push ecx
            mov edx, edi
            mov ecx, ebp
            call CreateShrapnelShower
    L004f827d:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x40
            ret 0xc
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
