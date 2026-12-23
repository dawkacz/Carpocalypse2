/* Original assembly of FUN_0042e2e0. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042e2e0
void C2_NAKED C2_HOOK_FASTCALL FUN_0042e2e0(tCar_spec* pCar, float* pPlane, int pFlag) {
    __asm {
            sub esp, 0x54
            push ebx
            mov ebx, ecx
            push ebp
            push esi
            mov eax, dword ptr [ebx + 0x1b4]
            push edi
            mov edi, edx
            test eax, eax
            mov dword ptr [esp + 0x18], edi
            je L0042e307
            mov eax, dword ptr [ebx + 0x1d4]
            test eax, eax
            je L0042f101
    L0042e307:
            fld dword ptr [ebx + 0x4c8]
            fcomp qword ptr [gDOUBLE_00589a60]
            fnstsw ax
            test ah, 0x40
            je L0042f101
            mov eax, dword ptr [ebx + 8]
            mov esi, dword ptr [ebx + 0x18d4]
            fld dword ptr [edi]
            add eax, 0x24
            fabs
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x10]
            fld dword ptr [eax + 0x14]
            fxch st(2)
            fsub dword ptr [eax]
            fxch st(1)
            fsub dword ptr [eax + 4]
            fxch st(2)
            fsub dword ptr [eax + 8]
            fxch st(3)
            fcomp dword ptr [gCrushSqrtHalf]
            mov dword ptr [esp + 0x30], eax
            fmul dword ptr [gFLOAT_00589a28]
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a28]
            fxch st(2)
            fmul dword ptr [gFLOAT_00589a28]
            fxch st(1)
            fstp dword ptr [esp + 0x48]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            fnstsw ax
            fstp dword ptr [esp + 0x50]
            test ah, 0x41
            jne L0042e382
            xor ecx, ecx
            jmp L0042e39e
    L0042e382:
            fld dword ptr [edi + 4]
            fabs
            fcomp dword ptr [gCrushSqrtHalf]
            mov ecx, 1
            fnstsw ax
            test ah, 0x41
            je L0042e39e
            mov ecx, 2
    L0042e39e:
            lea edx, [ecx + 2]
            lea eax, [ecx + 1]
            mov dword ptr [esp + 0x34], edx
            mov ebp, 3
            cdq
            fld dword ptr [edi + 4]
            idiv ebp
            fld dword ptr [edi + 8]
            mov eax, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x10], ecx
            shl ecx, 2
            mov dword ptr [esp + 0x38], ebp
            fld dword ptr [edi + ecx]
            fld dword ptr [edi + ecx]
            mov dword ptr [esp + ecx + 0x48], 0
            mov ecx, dword ptr [esp + 0x38]
            fcomp dword ptr [gCrushZero]
            mov ebp, edx
            cdq
            idiv ecx
            fnstsw ax
            lea ecx, [ebp*4]
            mov dword ptr [esp + 0x40], ebp
            mov dword ptr [esp + 0x2c], ecx
            mov ecx, dword ptr [esp + 0x30]
            test ah, 1
            fld dword ptr [ecx + ebp*4 + 0xc]
            mov ebp, dword ptr [esp + 0x2c]
            fld dword ptr [ecx + ebp]
            fxch st(1)
            faddp st(1), st(0)
            fld dword ptr [ecx + edx*4]
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a2c]
            mov dword ptr [esp + 0x38], edx
            lea ebp, [edx*4]
            mov dword ptr [esp + 0x30], ebp
            mov ebp, dword ptr [esp + 0x2c]
            fstp dword ptr [esp + ebp + 0x48]
            fadd dword ptr [ecx + edx*4 + 0xc]
            mov edx, dword ptr [esp + 0x30]
            fmul dword ptr [gFLOAT_00589a2c]
            fstp dword ptr [esp + edx + 0x48]
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x48]
            fxch st(2)
            fmul dword ptr [esp + 0x50]
            fxch st(2)
            fmul dword ptr [edi]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsub dword ptr [edi + 0xc]
            fxch st(1)
            fdivp st(1), st(0)
            fchs
            fstp dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x30], 1
            jne L0042e478
            mov dword ptr [esp + 0x30], 0
    L0042e478:
            mov ecx, dword ptr [ebx + 0xe0c]
            push ebx
            mov edx, offset MakeCarModelsMaterialsDoubleSided
            call DRActorEnumRecurse
            fld dword ptr [edi]
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            mov eax, dword ptr [ebx + 0xe0c]
            mov ecx, dword ptr [esi + 0x4d0]
            fld dword ptr [edi + 0xc]
            fxch st(3)
            mov edx, dword ptr [esi + 0x4cc]
            mov edi, dword ptr [eax + 0x60]
            fstp dword ptr [esp + 0x54]
            fxch st(1)
            fstp dword ptr [esp + 0x58]
            lea ebp, [esp + 0x54]
            mov dword ptr [esp + 0x14], edx
            fstp dword ptr [esp + 0x5c]
            push 0
            mov dword ptr [esp + 0x30], ecx
            fstp dword ptr [esp + 0x64]
            fld dword ptr [eax + 0x50]
            fld dword ptr [eax + 0x54]
            fld dword ptr [eax + 0x58]
            fxch st(2)
            fmul dword ptr [esp + 0x58]
            fxch st(1)
            fmul dword ptr [esp + 0x5c]
            fxch st(2)
            fmul dword ptr [esp + 0x60]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            lea eax, [ecx + 0x18]
            lea edx, [esi + 0x4c4]
            push ebp
            push eax
            fsubr dword ptr [esp + 0x6c]
            mov dword ptr [esp + 0x34], edi
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x48], eax
            fstp dword ptr [esp + 0x6c]
            mov ecx, dword ptr [edi]
            call FUN_0042f5d0
            mov eax, dword ptr [ebx + 0xe14]
            mov ebp, 1
            cmp eax, ebp
            jle L0042e55e
            mov eax, dword ptr [esp + 0x24]
            mov ecx, edi
            sub eax, ecx
            lea edi, [ecx + 4]
            mov dword ptr [esp + 0x1c], eax
    L0042e532:
            mov ecx, dword ptr [edi]
            test ecx, ecx
            je L0042e550
            lea eax, [esp + 0x54]
            push 1
            push eax
            mov eax, dword ptr [esp + 0x24]
            lea edx, [esp + 0x4c]
            push edx
            lea edx, [eax + edi]
            call FUN_0042f5d0
    L0042e550:
            mov eax, dword ptr [ebx + 0xe14]
            inc ebp
            add edi, 4
            cmp ebp, eax
            jl L0042e532
    L0042e55e:
            mov edx, dword ptr [esp + 0x14]
            push ebx
            mov ecx, offset gSplit_car_crush_info_buffer
            call FUN_0042f170
            mov edi, eax
            test edi, edi
            mov dword ptr [esp + 0x1c], edi
            jne L0042e5d3
            mov eax, dword ptr [ebx + 0xe14]
            xor esi, esi
            test eax, eax
            jle L0042e5a9
            mov edi, dword ptr [esp + 0x24]
    L0042e587:
            mov ecx, dword ptr [edi]
            push ecx
            call BrModelRemove
            add esp, 4
            push eax
            call BrModelFree
            mov eax, dword ptr [ebx + 0xe14]
            add esp, 4
            inc esi
            add edi, 4
            cmp esi, eax
            jl L0042e587
    L0042e5a9:
            mov edx, dword ptr [esp + 0x3c]
            mov eax, dword ptr [edx]
            push eax
            call BrModelFree
            mov ecx, dword ptr [ebx + 0xe0c]
            add esp, 4
            mov edx, offset MakeCarModelsMaterialsSingleSided
            push ebx
            call DRActorEnumRecurse
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x54
            ret 4
    L0042e5d3:
            mov ecx, ebx
            call CloseDownPowerUpsForCar
            mov eax, dword ptr [edi + 8]
            add eax, 0x20
            mov ecx, dword ptr [eax]
            cmp dword ptr [ecx], 2
            jne L0042e5f9
    L0042e5e7:
            mov ecx, dword ptr [ecx + 0x34]
            mov dword ptr [eax], ecx
            mov eax, dword ptr [edi + 8]
            add eax, 0x20
            mov ecx, dword ptr [eax]
            cmp dword ptr [ecx], 2
            je L0042e5e7
    L0042e5f9:
            mov eax, dword ptr [ebx + 0xe14]
            xor edx, edx
            test eax, eax
            jle L0042e627
            mov eax, dword ptr [esp + 0x24]
            mov ecx, dword ptr [esp + 0x28]
            sub ecx, eax
    L0042e60f:
            mov ebp, dword ptr [eax]
            mov edi, dword ptr [ecx + eax]
            mov dword ptr [ecx + eax], ebp
            mov dword ptr [eax], edi
            mov edi, dword ptr [ebx + 0xe14]
            inc edx
            add eax, 4
            cmp edx, edi
            jl L0042e60f
    L0042e627:
            mov eax, dword ptr [esp + 0x28]
            mov edx, dword ptr [ebx + 0xe0c]
            mov ebp, dword ptr [esp + 0x14]
            mov ecx, dword ptr [eax]
            mov dword ptr [edx + 0x18], ecx
            mov ecx, ebx
            call FUN_004f5a60
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0042e67f
            mov eax, dword ptr [esi + 0x270]
            xor edi, edi
            test eax, eax
            jle L0042e678
            lea ebp, [esi + 0x27c]
    L0042e65c:
            mov edx, dword ptr [ebp]
            mov ecx, ebx
            call FullyDetachBit
            mov eax, dword ptr [esi + 0x270]
            inc edi
            add ebp, 0x14
            cmp edi, eax
            jl L0042e65c
            mov ebp, dword ptr [esp + 0x14]
    L0042e678:
            mov ecx, esi
            call MungeDetachLists
    L0042e67f:
            mov ecx, dword ptr [gNon_track_actor]
            mov edx, ebp
            call FUN_004c86b0
            mov edx, dword ptr [gNon_track_actor]
            push ebp
            push edx
            call BrActorAdd
            mov eax, dword ptr [ebx + 0x10]
            add esp, 8
            add eax, 0x2c
            lea ecx, [ebp + 0x2c]
            push eax
            push ecx
            call BrMatrix34Copy
            mov eax, dword ptr [esp + 0x24]
            xor ecx, ecx
            add esp, 8
            mov edx, ebp
            mov cx, word ptr [eax + 0x80]
            call PHILSendDetachBit
            mov ecx, dword ptr [ebx + 0xe0c]
            mov edi, dword ptr [ecx + 8]
            test edi, edi
            je L0042e820
    L0042e6d4:
            mov edx, dword ptr [edi]
            mov ebp, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x3c], edx
            mov edx, dword ptr [edi + 0x60]
            test edx, edx
            je L0042e6f0
            mov eax, dword ptr [edx + 0xc]
            test eax, eax
            jne L0042f10b
    L0042e6f0:
            xor ecx, ecx
            lea eax, [ebx + 0x12ec]
    L0042e6f8:
            cmp edi, dword ptr [eax + 0x18]
            je L0042f10b
            cmp edi, dword ptr [eax]
            je L0042f10b
            inc ecx
            add eax, 4
            cmp ecx, 6
            jl L0042e6f8
            test edx, edx
            je L0042e814
            mov ebp, dword ptr [edx]
            test ebp, ebp
            je L0042e814
            fld dword ptr [ebp + 0x38]
            fld dword ptr [ebp + 0x3c]
            fld dword ptr [ebp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x58]
            fxch st(1)
            fmul dword ptr [esp + 0x5c]
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsub dword ptr [esp + 0x60]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L0042e75f
            mov ecx, 1
            jmp L0042e761
    L0042e75f:
            xor ecx, ecx
    L0042e761:
            fld dword ptr [ebp + 0x48]
            fld dword ptr [ebp + 0x40]
            fld dword ptr [ebp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x5c]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(2)
            fmul dword ptr [esp + 0x58]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsub dword ptr [esp + 0x60]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L0042e79c
            mov eax, 1
            jmp L0042e79e
    L0042e79c:
            xor eax, eax
    L0042e79e:
            cmp ecx, eax
            jne L0042e7d4
            test ecx, ecx
            jne L0042e814
            mov edx, edi
            call FUN_004c86b0
            push edi
            call BrActorRemove
            mov ecx, dword ptr [esp + 0x30]
            add esp, 4
            mov edx, edi
            call FUN_004c86b0
            mov eax, dword ptr [esp + 0x2c]
            push edi
            push eax
            call BrActorAdd
            add esp, 8
            mov dword ptr [edi + 0x18], ebp
            jmp L0042e814
    L0042e7d4:
            mov ecx, dword ptr [ebx + 0x18d4]
            cmp dword ptr [ecx + 0x494], 8
            je L0042e814
            mov edx, edi
            xor ecx, ecx
            call FUN_004c86b0
            push edi
            call BrActorRemove
            mov eax, dword ptr [ebx + 0x18d4]
            add esp, 4
            mov edx, dword ptr [eax + 0x494]
            mov dword ptr [eax + edx*4 + 0x498], edi
            mov eax, dword ptr [ebx + 0x18d4]
            inc dword ptr [eax + 0x494]
    L0042e814:
            mov edi, dword ptr [esp + 0x3c]
            test edi, edi
            jne L0042e6d4
    L0042e820:
            mov dword ptr [gCount_crush_detach_list], 0
            mov edi, dword ptr [ebx + 8]
            mov eax, dword ptr [edi]
            mov dword ptr [esi + 0x4d4], eax
            fld dword ptr [edi + 4]
            fdiv dword ptr [ebx + 0x4c8]
            fstp dword ptr [esi + 0x4d8]
            fld dword ptr [edi + 8]
            fdiv dword ptr [ebx + 0x4c8]
            fstp dword ptr [esi + 0x4dc]
            fld dword ptr [edi + 0xc]
            fdiv dword ptr [ebx + 0x4c8]
            fstp dword ptr [esi + 0x4e0]
            fld dword ptr [edi + 0x10]
            fdiv dword ptr [ebx + 0x4c8]
            fstp dword ptr [esi + 0x4e4]
            mov ecx, dword ptr [edi + 0x14]
            mov dword ptr [esi + 0x4e8], ecx
            mov edx, dword ptr [edi + 0x18]
            mov dword ptr [esi + 0x4ec], edx
            mov eax, dword ptr [edi + 0x1c]
            lea edx, [edi + 0x24]
            lea ecx, [esi + 0x4f4]
            mov dword ptr [esi + 0x4f0], eax
            call DRBoundsCopy
            lea edx, [edi + 0x3c]
            lea ecx, [esi + 0x50c]
            call DRBoundsCopy
            mov ecx, dword ptr [edi + 0x54]
            mov dword ptr [esi + 0x524], ecx
            mov edx, dword ptr [edi + 0x58]
            mov dword ptr [esi + 0x528], edx
            mov eax, dword ptr [edi + 0x5c]
            mov dword ptr [esi + 0x52c], eax
            mov ecx, dword ptr [edi + 0x68]
            mov dword ptr [esi + 0x530], ecx
            mov edx, dword ptr [edi + 0x6c]
            mov dword ptr [esi + 0x534], edx
            mov eax, dword ptr [edi + 0x70]
            mov dword ptr [esi + 0x538], eax
            mov ecx, dword ptr [edi + 0x74]
            mov dword ptr [esi + 0x53c], ecx
            mov edx, dword ptr [edi + 0x78]
            mov dword ptr [esi + 0x540], edx
            mov eax, dword ptr [edi + 0x7c]
            mov edi, dword ptr [esp + 0x1c]
            mov dword ptr [esi + 0x544], eax
            mov ecx, dword ptr [ebx + 8]
            mov edx, dword ptr [edi + 8]
            add ecx, 0x8c
            add edx, 0x8c
            push ecx
            push edx
            call BrMatrix34Copy
            mov eax, dword ptr [ebx + 8]
            mov ecx, dword ptr [edi + 8]
            add esp, 8
            mov edx, dword ptr [eax + 0x258]
            mov dword ptr [ecx + 0x258], edx
            mov eax, dword ptr [ebx + 8]
            mov ecx, dword ptr [edi + 8]
            mov edx, dword ptr [eax + 0x25c]
            mov dword ptr [ecx + 0x25c], edx
            mov eax, dword ptr [ebx + 8]
            mov ecx, dword ptr [edi + 8]
            mov edx, dword ptr [eax + 0x244]
            mov dword ptr [ecx + 0x244], edx
            mov eax, dword ptr [ebx + 8]
            mov ecx, dword ptr [edi + 8]
            mov edx, dword ptr [eax + 0x248]
            mov dword ptr [ecx + 0x248], edx
            mov eax, dword ptr [ebx + 8]
            mov ecx, dword ptr [edi + 8]
            mov edx, dword ptr [eax + 0x24c]
            mov dword ptr [ecx + 0x24c], edx
            mov eax, dword ptr [ebx + 8]
            mov ecx, dword ptr [edi + 8]
            mov edx, dword ptr [eax + 0x250]
            mov dword ptr [ecx + 0x250], edx
            mov eax, dword ptr [ebx + 8]
            mov ecx, dword ptr [edi + 8]
            mov edx, dword ptr [eax + 0x254]
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [ecx + 0x254], edx
            mov ebp, dword ptr [ebx + 8]
            fld dword ptr [esi + eax*4 + 0x500]
            fld dword ptr [esi + eax*4 + 0x4f4]
            fld dword ptr [esi + eax*4 + 0x4e8]
            fxch st(2)
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            fsubr dword ptr [esp + 0x20]
            fxch st(2)
            fsub dword ptr [esi + eax*4 + 0x4f4]
            fld st(1)
            fadd st(0), st(3)
            fld st(1)
            fmul st(0), st(4)
            mov eax, dword ptr [esi + 0x4e8]
            mov edi, dword ptr [edi + 8]
            fdiv st(0), st(1)
            fld st(4)
            fsub st(0), st(1)
            fld st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(6)
            fld dword ptr [esi + 0x4d8]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fadd dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fdivp st(1), st(0)
            fld dword ptr [esi + 0x4d8]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            mov dword ptr [ebp + 0x14], eax
            mov ecx, dword ptr [esi + 0x4ec]
            fsub dword ptr [esp + 0x2c]
            mov dword ptr [ebp + 0x18], ecx
            mov edx, dword ptr [esi + 0x4f0]
            mov dword ptr [ebp + 0x1c], edx
            mov eax, dword ptr [esi + 0x4e8]
            fstp dword ptr [esp + 0x24]
            mov dword ptr [edi + 0x14], eax
            mov ecx, dword ptr [esi + 0x4ec]
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [edi + 0x18], ecx
            mov edx, dword ptr [esi + 0x4f0]
            mov dword ptr [edi + 0x1c], edx
            fld dword ptr [esi + eax*4 + 0x4f4]
            fadd st(0), st(1)
            fstp dword ptr [esp + 0x14]
            fstp st(0)
            fxch st(2)
            fmul st(0), st(1)
            fdiv st(0), st(2)
            fadd st(0), st(3)
            fadd dword ptr [esi + eax*4 + 0x4f4]
            fxch st(2)
            fstp st(0)
            fstp st(0)
            fxch st(1)
            fstp st(0)
            fld dword ptr [esp + 0x20]
            fsub dword ptr [gFLOAT_00589a90]
            fld dword ptr [esp + 0x14]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L0042ea90
            fstp dword ptr [esp + 0x14]
            jmp L0042ea92
    L0042ea90:
            fstp st(0)
    L0042ea92:
            fld dword ptr [esp + 0x20]
            fsub dword ptr [gFLOAT_00589a94]
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fcomp dword ptr [esp + 0x28]
            fnstsw ax
            test ah, 1
            je L0042eab5
            fstp st(0)
            fld dword ptr [esp + 0x28]
    L0042eab5:
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            je L0042ead9
            mov eax, dword ptr [esp + 0x2c]
            mov ecx, dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x14]
            mov dword ptr [ebp + 4], eax
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [edi + 4], ecx
            fstp dword ptr [ebp + eax*4 + 0x14]
            jmp L0042eaf3
    L0042ead9:
            mov edx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x2c]
            mov dword ptr [ebp + 4], edx
            mov dword ptr [edi + 4], eax
            mov eax, dword ptr [esp + 0x10]
            fstp dword ptr [ebp + eax*4 + 0x14]
            fld dword ptr [esp + 0x14]
    L0042eaf3:
            fstp dword ptr [edi + eax*4 + 0x14]
            mov ecx, dword ptr [esi + 0x53c]
            mov dword ptr [ebp + 0x74], ecx
            mov edx, dword ptr [esi + 0x540]
            mov dword ptr [ebp + 0x78], edx
            mov eax, dword ptr [esi + 0x544]
            mov dword ptr [ebp + 0x7c], eax
            mov ecx, dword ptr [esi + 0x53c]
            mov dword ptr [edi + 0x74], ecx
            mov edx, dword ptr [esi + 0x540]
            mov dword ptr [edi + 0x78], edx
            mov eax, dword ptr [esi + 0x544]
            mov dword ptr [edi + 0x7c], eax
            lea eax, [ebp + 0x68]
            fld dword ptr [ebp + 0x1c]
            fld dword ptr [ebp + 0x18]
            fsub dword ptr [esi + 0x4ec]
            fxch st(1)
            fsub dword ptr [esi + 0x4f0]
            fld dword ptr [esi + 0x540]
            fld dword ptr [esi + 0x544]
            fxch st(3)
            fstp dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            lea ecx, [esp + 0x48]
            fmul dword ptr [esp + 0x50]
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [ebp + 0x14]
            fsub dword ptr [esi + 0x4e8]
            fxch st(1)
            fsubp st(2), st(0)
            fstp dword ptr [esp + 0x48]
            fstp dword ptr [eax]
            fld dword ptr [esi + 0x53c]
            fld dword ptr [esi + 0x544]
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fmul dword ptr [esp + 0x50]
            fsubp st(1), st(0)
            fstp dword ptr [ebp + 0x6c]
            fld dword ptr [esi + 0x540]
            fld dword ptr [esi + 0x53c]
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fsubp st(1), st(0)
            fstp dword ptr [ebp + 0x70]
            mov edx, dword ptr [esi + 0x4d4]
            add edx, 0x2c
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x54]
            fadd dword ptr [esi + 0x530]
            fld dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x5c]
            fxch st(2)
            fstp dword ptr [ebp + 0x68]
            mov ecx, dword ptr [ebp]
            lea eax, [ebp + 0x68]
            fadd dword ptr [esi + 0x534]
            add esp, 0xc
            add ecx, 0x2c
            push ecx
            push eax
            fstp dword ptr [ebp + 0x6c]
            fadd dword ptr [esi + 0x538]
            lea edx, [ebp + 0x1a8]
            push edx
            fstp dword ptr [ebp + 0x70]
            call BrMatrix34TApplyV
            fld dword ptr [edi + 0x1c]
            fld dword ptr [edi + 0x18]
            fsub dword ptr [esi + 0x4ec]
            fxch st(1)
            fsub dword ptr [esi + 0x4f0]
            fld dword ptr [esi + 0x540]
            fld dword ptr [esi + 0x544]
            fxch st(3)
            fstp dword ptr [esp + 0x58]
            fxch st(1)
            fstp dword ptr [esp + 0x5c]
            lea eax, [edi + 0x68]
            add esp, 0xc
            fmul dword ptr [esp + 0x50]
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [edi + 0x14]
            fsub dword ptr [esi + 0x4e8]
            fxch st(1)
            fsubp st(2), st(0)
            lea ecx, [esp + 0x48]
            fstp dword ptr [esp + 0x48]
            fstp dword ptr [eax]
            fld dword ptr [esi + 0x53c]
            fld dword ptr [esi + 0x544]
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fmul dword ptr [esp + 0x50]
            fsubp st(1), st(0)
            fstp dword ptr [edi + 0x6c]
            fld dword ptr [esi + 0x540]
            fld dword ptr [esi + 0x53c]
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fsubp st(1), st(0)
            fstp dword ptr [edi + 0x70]
            mov edx, dword ptr [esi + 0x4d4]
            add edx, 0x2c
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x54]
            fadd dword ptr [esi + 0x530]
            fld dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x5c]
            fxch st(2)
            fstp dword ptr [edi + 0x68]
            lea eax, [edi + 0x68]
            mov ecx, dword ptr [edi]
            fadd dword ptr [esi + 0x534]
            add esp, 0xc
            add ecx, 0x2c
            lea edx, [edi + 0x1a8]
            push ecx
            push eax
            fstp dword ptr [edi + 0x6c]
            push edx
            fadd dword ptr [esi + 0x538]
            fstp dword ptr [edi + 0x70]
            call BrMatrix34TApplyV
            mov eax, dword ptr [esp + 0x40]
            shl eax, 2
            fld dword ptr [esi + eax + 0x4d4]
            fmul dword ptr [ebp + 4]
            mov edx, dword ptr [esp + 0x4c]
            add esp, 0xc
            fdiv dword ptr [esi + 0x4d8]
            lea ecx, [edx*4 + 8]
            lea edx, [esp + edx*4 + 0x48]
            mov dword ptr [esp + 0x40], edx
            mov edx, dword ptr [esp + 0x38]
            lea edx, [edx*4 + 8]
            fstp dword ptr [ebp + eax]
            fld dword ptr [esi + eax + 0x4d4]
            fld dword ptr [edi + 4]
            fmulp st(1), st(0)
            fdiv dword ptr [esi + 0x4d8]
            fstp dword ptr [edi + eax]
            mov eax, dword ptr [esp + 0x10]
            fld dword ptr [edi + eax*4 + 0x14]
            fld dword ptr [esi + eax*4 + 0x4e8]
            fld dword ptr [ebp + eax*4 + 0x14]
            fxch st(1)
            fsubp st(2), st(0)
            fsub dword ptr [esi + eax*4 + 0x4e8]
            fld dword ptr [ebp + 4]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fld st(1)
            fmulp st(2), st(0)
            fld dword ptr [edi + 4]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(3)
            fmulp st(2), st(0)
            fmulp st(2), st(0)
            fld dword ptr [esi + ecx + 0x4d4]
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [ebp + 4]
            fxch st(2)
            fsub st(0), st(1)
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x34]
            fxch st(1)
            fdiv dword ptr [esi + 0x4d8]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(2)
            mov eax, dword ptr [esp + 0x40]
            fstp dword ptr [eax]
            fld dword ptr [eax]
            fxch st(2)
            fstp dword ptr [ebp + ecx]
            fld dword ptr [esi + 0x4d8]
            fld dword ptr [edi + 4]
            fmulp st(3), st(0)
            mov eax, dword ptr [esp + 0x38]
            fdivp st(2), st(0)
            fxch st(1)
            lea eax, [esp + eax*4 + 0x48]
            fstp dword ptr [edi + ecx]
            fsubr dword ptr [esi + edx + 0x4d4]
            fld dword ptr [ebp + 4]
            fmul st(0), st(1)
            xor ecx, ecx
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x2c], ecx
            fdiv dword ptr [esi + 0x4d8]
            fxch st(1)
            fstp dword ptr [eax]
            fld dword ptr [eax]
            fxch st(1)
            fstp dword ptr [ebp + edx]
            fld dword ptr [edi + 4]
            fmulp st(1), st(0)
            fdiv dword ptr [esi + 0x4d8]
            fstp dword ptr [edi + edx]
            mov edx, dword ptr [esp + 0x1c]
            mov byte ptr [ebp + 0xed], 1
            mov byte ptr [edi + 0xed], 1
            mov byte ptr [ebp + 0xec], cl
            mov byte ptr [edi + 0xec], cl
            mov ebp, dword ptr [ebx + 0x18d4]
            mov eax, dword ptr [edx + 8]
            mov edx, dword ptr [ebp]
            mov dword ptr [esp + 0x40], eax
            mov edi, dword ptr [eax + 0x20]
            cmp edx, ecx
            jle L0042eeaf
            mov dword ptr [esp + 0x14], ecx
    L0042ee35:
            mov eax, dword ptr [ebp + 4]
            mov ecx, dword ptr [esp + 0x14]
            add eax, ecx
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            jne L0042ee94
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax]
            push edx
            mov edx, dword ptr [eax + 4]
            push edi
            call SplitPolyhedronByPlane
            mov edi, dword ptr [edi + 0x34]
            mov eax, dword ptr [esp + 0x20]
            test eax, eax
            je L0042ee74
            mov eax, dword ptr [ebp + 4]
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [ecx + eax + 4]
            mov eax, dword ptr [esp + 0x20]
            mov dword ptr [eax + 0x34], edx
            jmp L0042ee85
    L0042ee74:
            mov ecx, dword ptr [ebp + 4]
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [ebx + 8]
            mov ecx, dword ptr [eax + ecx + 4]
            mov dword ptr [edx + 0x20], ecx
    L0042ee85:
            mov edx, dword ptr [ebp + 4]
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [eax + edx + 4]
            mov dword ptr [esp + 0x20], ecx
    L0042ee94:
            mov eax, dword ptr [esp + 0x2c]
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [ebp]
            inc eax
            add edx, 0x1c
            cmp eax, ecx
            mov dword ptr [esp + 0x2c], eax
            mov dword ptr [esp + 0x14], edx
            jl L0042ee35
    L0042eeaf:
            mov eax, dword ptr [esp + 0x20]
            xor ecx, ecx
            cmp eax, ecx
            je L0042eebc
            mov dword ptr [eax + 0x34], ecx
    L0042eebc:
            mov edx, dword ptr [esp + 0x2c]
            cmp edx, 4
            jge L0042eedb
            mov eax, 4
            sub eax, edx
    L0042eecc:
            mov dword ptr [edi + 0x38], ecx
            mov dword ptr [edi + 0x3c], ecx
            mov dword ptr [edi + 0x40], ecx
            mov edi, dword ptr [edi + 0x34]
            dec eax
            jne L0042eecc
    L0042eedb:
            lea ecx, [ebp + 0x564]
            mov ebp, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x38], 4
    L0042eeed:
            mov edx, dword ptr [ecx]
            mov eax, dword ptr [edx + 0x40]
            fld dword ptr [eax]
            fld dword ptr [eax + 8]
            fld dword ptr [ebp + 8]
            fld dword ptr [eax + 4]
            fxch st(3)
            fmul dword ptr [ebp]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [ebp + 4]
            faddp st(1), st(0)
            fsub dword ptr [ebp + 0xc]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L0042ef31
            mov eax, dword ptr [ebx + 8]
            mov edi, dword ptr [eax + 0x20]
            mov dword ptr [eax + 0x20], edx
            mov edx, dword ptr [ecx]
            mov dword ptr [edx + 0x34], edi
            jmp L0042ef40
    L0042ef31:
            mov edi, dword ptr [esp + 0x40]
            mov eax, dword ptr [edi + 0x20]
            mov dword ptr [edi + 0x20], edx
            mov edx, dword ptr [ecx]
            mov dword ptr [edx + 0x34], eax
    L0042ef40:
            mov eax, dword ptr [esp + 0x38]
            add ecx, 4
            dec eax
            mov dword ptr [esp + 0x38], eax
            jne L0042eeed
            mov dword ptr [esi + 0x28], 1
            lea eax, [ebx + 0x1264]
            mov ecx, 4
    L0042ef60:
            mov edx, dword ptr [ebx + 0x1220]
            mov dword ptr [eax], edx
            add eax, 4
            dec ecx
            jne L0042ef60
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [eax + 8]
            call UpdateCollisionObject
            mov ecx, dword ptr [ebx + 8]
            call UpdateCollisionObject
            mov ecx, ebx
            call GetCarOverallBoundsMinY
            mov ecx, dword ptr [ebx + 8]
            mov ebp, dword ptr [esp + 0x18]
            fstp dword ptr [ecx + 0x40]
            mov edx, dword ptr [ebx + 8]
            mov dword ptr [ebx + 0x12e8], 0
            mov edi, dword ptr [edx + 0x224]
            test edi, edi
            je L0042f03a
    L0042efae:
            mov eax, dword ptr [edi + 0x188]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x1c]
            fld dword ptr [ebp + 8]
            fld dword ptr [eax + 0x18]
            fxch st(3)
            fmul dword ptr [ebp]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [ebp + 4]
            faddp st(1), st(0)
            fsub dword ptr [ebp + 0xc]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            je L0042f02c
            mov edx, dword ptr [edi]
            xor ecx, ecx
            mov eax, dword ptr [edx + 0x5c]
            mov cx, word ptr [eax + 0x80]
            call PHILSendDetachBit
            mov ecx, dword ptr [edi + 0x220]
            mov dword ptr [esp + 0x40], ecx
            mov ecx, edi
            call PHILRemoveFromParentChain
            mov ecx, dword ptr [ebx + 8]
            call PHILDetachObjectState
            mov edx, edi
            mov edi, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [edi + 8]
            call PhysicsAddObject
            mov ecx, dword ptr [edi + 8]
            call PHILDetachObjectState
            mov edi, dword ptr [esp + 0x40]
            jmp L0042f032
    L0042f02c:
            mov edi, dword ptr [edi + 0x220]
    L0042f032:
            test edi, edi
            jne L0042efae
    L0042f03a:
            cmp dword ptr [gNum_active_non_cars], 0x63
            je L0042f072
            mov eax, dword ptr [esp + 0x1c]
            mov edx, dword ptr [gSplit_car_driver]
            push 0
            push 0
            mov dword ptr [eax + 0xc], edx
            mov ecx, dword ptr [gNum_active_non_cars]
            xor edx, edx
            mov dword ptr [ecx*4 + gActive_non_car_list], eax
            inc ecx
            mov dword ptr [gNum_active_non_cars], ecx
            mov ecx, dword ptr [eax + 8]
            call PHILQueueDetachBit
    L0042f072:
            xor edi, edi
            mov byte ptr [esi + 0x4b8], 1
            mov dword ptr [ebx + 0xe24], edi
            mov eax, dword ptr [ebp]
            mov dword ptr [esi + 0x548], eax
            mov ecx, dword ptr [ebp + 4]
            mov dword ptr [esi + 0x54c], ecx
            mov edx, dword ptr [ebp + 8]
            mov dword ptr [esi + 0x550], edx
            mov eax, dword ptr [ebp + 0xc]
            mov dword ptr [esi + 0x554], eax
            mov eax, dword ptr [esp + 0x10]
            cmp eax, 1
            je L0042f0d5
            cmp ebx, edi
            mov byte ptr [ebx + 0x18c8], 1
            mov dword ptr [ebx + 0x1340], edi
            je L0042f0c5
            cmp dword ptr [ebx + 0xc], 6
            je L0042f0ce
    L0042f0c5:
            cmp dword ptr [gNet_mode], 2
            jne L0042f0d5
    L0042f0ce:
            mov ecx, ebx
            call KnackerThisCar
    L0042f0d5:
            cmp dword ptr [esp + 0x68], edi
            je L0042f0ef
            mov ecx, dword ptr [gMax_split_damage]
            mov edx, dword ptr [gMin_split_damage]
            push ecx
            mov ecx, ebx
            call ApplyRandomDamageToCar
    L0042f0ef:
            xor ecx, ecx
            push 1
            mov cx, word ptr [ebx + 0x80]
            mov edx, ebp
            call FUN_004c86f0
    L0042f101:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x54
            ret 4
    L0042f10b:
            fld dword ptr [edi + 0x54]
            fld dword ptr [ebp + 4]
            fld dword ptr [edi + 0x58]
            fld dword ptr [edi + 0x50]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [ebp + 8]
            fxch st(1)
            fmul dword ptr [ebp]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsub dword ptr [ebp + 0xc]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            je L0042e814
            mov edx, edi
            xor ecx, ecx
            call FUN_004c86b0
            push edi
            call BrActorRemove
            mov ebp, dword ptr [esp + 0x30]
            add esp, 4
            mov edx, edi
            mov ecx, ebp
            call FUN_004c86b0
            push edi
            push ebp
            call BrActorAdd
            add esp, 8
            jmp L0042e814
            nop
            nop
            nop
            nop
            nop
    }
}
