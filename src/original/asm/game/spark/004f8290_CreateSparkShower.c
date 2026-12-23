/* Original assembly of CreateSparkShower. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f8290
void C2_NAKED C2_HOOK_FASTCALL CreateSparkShower(br_vector3* pPosition, br_vector3* pVelocity, br_vector3* pForce, tNon_car_spec* pOwner1, tNon_car_spec* pOwner2) {
    __asm {
            sub esp, 0x28
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x38]
            push edi
            mov edi, edx
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esi]
            fxch st(2)
            fst dword ptr [esp + 0x3c]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            mov edx, dword ptr [esp + 0x40]
            mov ebp, ecx
            test edx, edx
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fst dword ptr [esp + 0x3c]
            je L004f82e3
            mov eax, dword ptr [edx + 0xc]
            mov ebx, edx
            cmp eax, 8
            je L004f82e7
    L004f82e3:
            mov ebx, dword ptr [esp + 0x44]
    L004f82e7:
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esi]
            fdiv st(0), st(3)
            fxch st(2)
            mov dword ptr [esp + 0x10], ebx
            fdiv st(0), st(3)
            fxch st(1)
            fdiv st(0), st(3)
            fxch st(3)
            fcomp dword ptr [gFLOAT_0058aff0]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            fnstsw ax
            fstp dword ptr [esp + 0x28]
            test ah, 1
            jne L004f861e
            mov eax, dword ptr [esp + 0x44]
            mov ecx, dword ptr [esp + 0x3c]
            push 0
            push 0
            push eax
            push edx
            lea edx, [esp + 0x30]
            push ecx
            push edx
            mov edx, edi
            mov ecx, ebp
            call CreateShrapnelShower
            mov eax, dword ptr [esp + 0x40]
            test eax, eax
            je L004f8349
            cmp dword ptr [eax + 0xc], 5
            jg L004f8372
    L004f8349:
            mov ecx, dword ptr [eax + 0x100]
            mov edx, 0x200000
            test ecx, edx
            jne L004f8372
            mov ecx, dword ptr [esp + 0x44]
            test ecx, ecx
            je L004f8366
            cmp dword ptr [ecx + 0xc], 5
            jg L004f8372
    L004f8366:
            test dword ptr [ecx + 0x100], edx
            je L004f861e
    L004f8372:
            fld dword ptr [esi + 8]
            fld dword ptr [edi + 8]
            fld dword ptr [esi]
            fmul dword ptr [edi]
            fld dword ptr [edi + 4]
            fld dword ptr [esp + 0x3c]
            fmul dword ptr [esp + 0x3c]
            mov eax, dword ptr [eax + 0x10]
            lea ecx, [esp + 0x14]
            add eax, 0x2c
            push eax
            push ecx
            fstp dword ptr [esp + 0x4c]
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esi + 4]
            fld dword ptr [esi]
            fld dword ptr [esi + 4]
            fxch st(2)
            faddp st(3), st(0)
            fld dword ptr [esi + 8]
            fxch st(3)
            fdiv dword ptr [esp + 0x4c]
            fxch st(1)
            push edi
            fmul st(0), st(1)
            fld dword ptr [edi]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(4)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(2)
            fsub dword ptr [esp + 0x20]
            fxch st(3)
            fstp st(1)
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [edi + 8]
            fld dword ptr [edi + 4]
            fsub st(0), st(3)
            fxch st(1)
            fsub st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            fstp st(0)
            fstp st(0)
            call BrMatrix34TApplyV
            mov eax, dword ptr [ebx + 0x10]
            add esp, 0xc
            fld dword ptr [ebp]
            fsub dword ptr [eax + 0x50]
            fld dword ptr [ebp + 4]
            fld dword ptr [ebp + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            lea edx, [eax + 0x2c]
            lea ecx, [esp + 0x14]
            fsub dword ptr [eax + 0x54]
            push edx
            push ecx
            push ebp
            fstp dword ptr [esp + 0x24]
            fsub dword ptr [eax + 0x58]
            fstp dword ptr [esp + 0x28]
            call BrMatrix34TApplyV
            mov edx, dword ptr [ebx + 0x10]
            add esp, 0xc
            add edx, 0x2c
            lea eax, [esp + 0x14]
            push edx
            push esi
            push eax
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058b02c]
            fxch st(2)
            fstp dword ptr [esi]
            add esp, 0xc
            fstp dword ptr [esi + 4]
            fxch st(1)
            fstp dword ptr [esi + 8]
            call _ftol
            mov ecx, 3
            sub ecx, eax
            cmp ecx, 0x14
            jle L004f8481
            mov ecx, 0x14
    L004f8481:
            test ecx, ecx
            jle L004f861e
            mov dword ptr [esp + 0x40], ecx
            mov ecx, dword ptr [gSpark_next]
            jmp L004f8499
    L004f8495:
            mov ebx, dword ptr [esp + 0x10]
    L004f8499:
            mov eax, ecx
            mov ecx, dword ptr [ebp]
            shl eax, 6
            push 0
            push 0
            mov dword ptr [eax + gSparks+0x4], ecx
            mov edx, dword ptr [ebp + 4]
            mov dword ptr [eax + gSparks+0x8], edx
            mov ecx, dword ptr [ebp + 8]
            lea edx, [eax + gSparks+0x28]
            push 0
            push edx
            mov dword ptr [eax + gSparks+0xc], ecx
            call BrVector3SetFloat
            add esp, 0x10
            push 0x3f800000
            push 0xbf800000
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
            lea eax, [esp + 0x1c]
            push ecx
            fstp dword ptr [esp]
            push eax
            call BrVector3SetFloat
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 4]
            fld dword ptr [esi]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esi + 4]
            fxch st(3)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esi + 8]
            fld dword ptr [esi]
            fxch st(2)
            faddp st(3), st(0)
            fxch st(2)
            fdiv dword ptr [esp + 0x54]
            fxch st(3)
            mov ecx, dword ptr [gSpark_next]
            add esp, 0x10
            mov eax, ecx
            shl eax, 6
            fmul st(0), st(3)
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul st(0), st(4)
            fld dword ptr [esp + 0x1c]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fxch st(3)
            fsub dword ptr [esp + 0x30]
            fxch st(3)
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fsub dword ptr [esp + 0x34]
            fxch st(1)
            fsubr dword ptr [esp + 0x14]
            fstp dword ptr [eax + gSparks+0x10]
            fxch st(1)
            fstp dword ptr [eax + gSparks+0x14]
            mov edx, 1
            fstp dword ptr [eax + gSparks+0x18]
            shl edx, cl
            fstp st(0)
            fld dword ptr [edi]
            fadd dword ptr [eax + gSparks+0x10]
            fstp dword ptr [eax + gSparks+0x10]
            fld dword ptr [eax + gSparks+0x14]
            fadd dword ptr [edi + 4]
            fstp dword ptr [eax + gSparks+0x14]
            fld dword ptr [eax + gSparks+0x18]
            fadd dword ptr [edi + 8]
            fstp dword ptr [eax + gSparks+0x18]
            mov dword ptr [eax + gSparks], 0x3e8
            mov dword ptr [eax + gSparks+0x38], ebx
            mov ebx, dword ptr [gSpark_flags]
            or ebx, edx
            mov edx, dword ptr [gPHIL_mechanics_time_sync]
            inc ecx
            mov dword ptr [eax + gSparks+0x34], edx
            cmp ecx, 0x20
            mov dword ptr [gSpark_flags], ebx
            mov byte ptr [eax + gSparks+0x3c], 0
            mov dword ptr [gSpark_next], ecx
            jl L004f860f
            xor ecx, ecx
            mov dword ptr [gSpark_next], ecx
    L004f860f:
            mov eax, dword ptr [esp + 0x40]
            dec eax
            mov dword ptr [esp + 0x40], eax
            jne L004f8495
    L004f861e:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x28
            ret 0xc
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
