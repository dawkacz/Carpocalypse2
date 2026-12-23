/* Original assembly of SetUpShapeLimitingStuff. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042b0e0
void C2_NAKED C2_HOOK_FASTCALL SetUpShapeLimitingStuff(tCar_crush_spec* pCar_crush, tCar_spec* pCar_spec) {
    __asm {
            sub esp, 0x84
            push ebx
            push ebp
            mov ebp, edx
            mov dword ptr [esp + 0x10], ecx
            push esi
            push edi
            mov ecx, dword ptr [ebp + 0x1228]
            mov eax, dword ptr [ebp + 0x1224]
            mov edx, dword ptr [ebp + 0x122c]
            mov dword ptr [esp + 0x24], ecx
            mov dword ptr [esp + 0x30], ecx
            mov dword ptr [esp + 0x3c], ebp
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x28], edx
            mov dword ptr [esp + 0x2c], eax
            mov dword ptr [esp + 0x34], edx
            lea ecx, [ebp + 0x1230]
            mov ebx, 3
    L0042b129:
            lea edx, [esp + 0x2c]
            mov esi, 3
    L0042b132:
            fld dword ptr [ecx]
            fcomp dword ptr [edx - 0xc]
            fnstsw ax
            test ah, 1
            je L0042b145
            mov eax, dword ptr [ecx]
            mov dword ptr [edx - 0xc], eax
            jmp L0042b154
    L0042b145:
            fld dword ptr [ecx]
            fcomp dword ptr [edx]
            fnstsw ax
            test ah, 0x41
            jne L0042b154
            mov eax, dword ptr [ecx]
            mov dword ptr [edx], eax
    L0042b154:
            add ecx, 4
            add edx, 4
            dec esi
            jne L0042b132
            dec ebx
            jne L0042b129
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fxch st(5)
            fmul qword ptr [gDOUBLE_00589a38]
            fstp dword ptr [esp + 0x20]
            fxch st(3)
            fmul qword ptr [gDOUBLE_00589a38]
            fxch st(2)
            fmul qword ptr [gDOUBLE_00589a38]
            fxch st(1)
            fmul qword ptr [gDOUBLE_00589a38]
            fxch st(3)
            fmul qword ptr [gDOUBLE_00589a38]
            fxch st(4)
            fmul qword ptr [gDOUBLE_00589a38]
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            lea ebx, [ebp + 0x12ec]
            mov edi, 6
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x34]
    L0042b1d1:
            mov eax, dword ptr [ebx]
            test eax, eax
            je L0042b2a5
            mov ecx, dword ptr [eax + 0x60]
            test ecx, ecx
            je L0042b2a5
            mov esi, dword ptr [ecx]
            test esi, esi
            je L0042b2a5
            mov ecx, dword ptr [ebp + 0xe0c]
            lea edx, [esp + 0x64]
            push ecx
            push eax
            push edx
            call BrActorToActorMatrix34
            fld dword ptr [esi + 0x34]
            fld dword ptr [esi + 0x38]
            fld dword ptr [esi + 0x3c]
            fld dword ptr [esi + 0x40]
            fld dword ptr [esi + 0x44]
            fld dword ptr [esi + 0x48]
            fxch st(5)
            fadd dword ptr [esp + 0x94]
            add esp, 0xc
            xor ecx, ecx
            fstp dword ptr [esp + 0x4c]
            fxch st(3)
            fadd dword ptr [esp + 0x8c]
            fxch st(2)
            fadd dword ptr [esp + 0x90]
            fxch st(1)
            fadd dword ptr [esp + 0x88]
            fxch st(3)
            fadd dword ptr [esp + 0x8c]
            fxch st(4)
            fadd dword ptr [esp + 0x90]
            fxch st(2)
            fstp dword ptr [esp + 0x50]
            fstp dword ptr [esp + 0x54]
            fxch st(1)
            fstp dword ptr [esp + 0x58]
            fxch st(1)
            fstp dword ptr [esp + 0x5c]
            fstp dword ptr [esp + 0x60]
    L0042b26d:
            fld dword ptr [esp + ecx + 0x4c]
            fcomp dword ptr [esp + ecx + 0x20]
            fnstsw ax
            test ah, 1
            je L0042b286
            mov eax, dword ptr [esp + ecx + 0x4c]
            mov dword ptr [esp + ecx + 0x20], eax
            jmp L0042b29d
    L0042b286:
            fld dword ptr [esp + ecx + 0x58]
            fcomp dword ptr [esp + ecx + 0x2c]
            fnstsw ax
            test ah, 0x41
            jne L0042b29d
            mov edx, dword ptr [esp + ecx + 0x58]
            mov dword ptr [esp + ecx + 0x2c], edx
    L0042b29d:
            add ecx, 4
            cmp ecx, 0xc
            jl L0042b26d
    L0042b2a5:
            add ebx, 4
            dec edi
            jne L0042b1d1
            mov edi, dword ptr [esp + 0x18]
            lea ebx, [esp + 0x20]
            mov dword ptr [esp + 0x1c], 3
            lea esi, [edi + 0xa4]
            lea ecx, [edi + 0x2c]
            mov dword ptr [esp + 0x10], esi
            sub esi, ecx
            mov dword ptr [esp + 0x48], esi
            lea ebp, [edi + 0xbc]
            mov esi, 0xfffffffc
            mov edx, ebp
            sub esi, ecx
            mov dword ptr [esp + 0x38], ebp
            mov dword ptr [esp + 0x14], edx
            lea eax, [ecx + 4]
            mov dword ptr [esp + 0x40], esi
            jmp L0042b2f6
    L0042b2f2:
            mov edi, dword ptr [esp + 0x18]
    L0042b2f6:
            mov esi, dword ptr [eax - 4]
            xor ecx, ecx
            test esi, esi
            jle L0042b314
            lea esi, [edi + 0x44]
            sub esi, ebp
    L0042b304:
            mov edi, dword ptr [esi + edx]
            inc ecx
            mov dword ptr [edx], edi
            mov edi, dword ptr [eax - 4]
            add edx, 4
            cmp ecx, edi
            jl L0042b304
    L0042b314:
            mov edx, dword ptr [esp + 0x40]
            mov edi, dword ptr [ebx + 0xc]
            lea esi, [edx + eax]
            lea edx, [ecx + esi]
            inc ecx
            mov dword ptr [ebp + edx*4], edi
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [edx], ecx
            mov edx, dword ptr [eax]
            xor ecx, ecx
            test edx, edx
            jle L0042b357
            mov edi, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x14]
            add edi, 0x44
            add edx, 0x10
            sub edi, ebp
    L0042b344:
            mov ebp, dword ptr [edx + edi]
            inc ecx
            mov dword ptr [edx], ebp
            mov ebp, dword ptr [eax]
            add edx, 4
            cmp ecx, ebp
            jl L0042b344
            mov ebp, dword ptr [esp + 0x38]
    L0042b357:
            lea edx, [ecx + esi]
            mov esi, dword ptr [ebx]
            inc ecx
            add ebx, 4
            mov dword ptr [ebp + edx*4 + 0x10], esi
            mov edx, dword ptr [esp + 0x48]
            mov esi, dword ptr [esp + 0x10]
            mov dword ptr [edx + eax], ecx
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x1c]
            add edx, 0x20
            add eax, 8
            add esi, 8
            dec ecx
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x1c], ecx
            jne L0042b2f2
            mov eax, dword ptr [esp + 0x18]
            mov edi, ebp
            mov ebx, 3
            lea esi, [eax + 0xa4]
    L0042b3a4:
            mov ecx, dword ptr [esi]
            push offset DecreasingCompare
            push 4
            push ecx
            push edi
            call qsort
            mov edx, dword ptr [esi + 4]
            add esp, 0x10
            lea eax, [edi + 0x10]
            push offset IncreasingCompare
            push 4
            push edx
            push eax
            call qsort
            add esp, 0x10
            add esi, 8
            add edi, 0x20
            dec ebx
            jne L0042b3a4
            mov ebx, dword ptr [esp + 0x18]
            xor esi, esi
            mov dword ptr [esp + 0x10], esi
            cmp dword ptr [ebx], esi
            jle L0042b4ae
            mov dword ptr [esp + 0x14], esi
    L0042b3ed:
            mov ecx, dword ptr [ebx + 4]
            xor edi, edi
            add esi, ecx
            mov dword ptr [esp + 0x1c], edi
            cmp dword ptr [esi + 0xc], edi
            jle L0042b490
    L0042b401:
            lea ecx, [esp + 0x44]
            lea eax, [ebx + 0xa4]
            push ecx
            push eax
            mov eax, dword ptr [esi + 0x18]
            mov ecx, edi
            mov edx, ebp
            add ecx, eax
            call CrushLimitNumber
            mov edx, dword ptr [esi + 0x18]
            mov word ptr [edi + edx + 0x28], ax
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L0042b438
            mov eax, dword ptr [esi + 0x18]
            mov dword ptr [edi + eax + 0x24], 0
            jmp L0042b479
    L0042b438:
            mov edx, dword ptr [esi + 0x18]
            mov eax, dword ptr [esp + 0x3c]
            mov ecx, edi
            mov dword ptr [esp + 0x24], 0x7f7fffff
            add ecx, edx
            lea edx, [esp + 0x20]
            mov dword ptr [esp + 0x20], ecx
            mov ecx, dword ptr [eax + 0xe0c]
            push edx
            push offset SoftnessOfNearestPointCB
            xor edx, edx
            mov dword ptr [esp + 0x30], 0x3f800000
            call DRActorEnumRecurseWithTranslation
            mov ecx, dword ptr [esi + 0x18]
            fld dword ptr [esp + 0x28]
            fstp dword ptr [edi + ecx + 0x24]
    L0042b479:
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esi + 0xc]
            inc eax
            add edi, 0x38
            cmp eax, ecx
            mov dword ptr [esp + 0x1c], eax
            jl L0042b401
    L0042b490:
            mov eax, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x14]
            mov ecx, dword ptr [ebx]
            inc eax
            add esi, 0x1c
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], esi
            jl L0042b3ed
    L0042b4ae:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x84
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
