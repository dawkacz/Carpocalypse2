/* Original assembly of SetUpQuickHingeData. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004baec0
int C2_NAKED C2_HOOK_FASTCALL SetUpQuickHingeData(tPhysics_object** pObject_list, tPhysics_object* pObject, void* pBuffer1, void* pBuffer2, int pArg, tWorld_callbacks* pWorld_callbacks) {
    __asm {
            sub esp, 0xac4
            push ebx
            push ebp
            push esi
            push edi
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x50], ecx
            xor edi, edi
            mov esi, edx
    L004baed6:
            mov eax, dword ptr [esp + 0x50]
            mov ebx, dword ptr [esi + 0x1d8]
            lea ecx, [esp + 0x54]
            mov dword ptr [esp + 0x40], edi
            mov ebp, dword ptr [eax]
            push ecx
            mov edx, ebp
            mov ecx, esi
            call AppendOverlappingObjects
            mov ecx, esi
            mov edx, dword ptr [esp + 0xae4]
            mov eax, dword ptr [esp + 0xad8]
            push ebp
            push edx
            push edi
            push eax
            lea edx, [esp + 0x64]
            call QuickHingeGen
            mov edi, eax
            mov eax, dword ptr [gNet_mode]
            cmp eax, 2
            jne L004bafea
            cmp dword ptr [esi + 0xf0], 1
            jne L004bafea
            cmp edi, dword ptr [esp + 0x40]
            jle L004bafea
            fld dword ptr [esi + 0xb4]
            fld dword ptr [esi + 0xb0]
            fsub dword ptr [esi + 0xe0]
            fxch st(1)
            fsub dword ptr [esi + 0xe4]
            fld dword ptr [esi + 0xb8]
            fsub dword ptr [esi + 0xe8]
            fld dword ptr [esi + 0x68]
            fld dword ptr [esi + 0x6c]
            fxch st(4)
            fst dword ptr [esp + 0x44]
            fxch st(3)
            fst dword ptr [esp + 0x48]
            fxch st(2)
            fst dword ptr [esp + 0x4c]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(4)
            fst dword ptr [esp + 0x3c]
            fld dword ptr [esi + 0x70]
            fxch st(4)
            fmul dword ptr [esp + 0x44]
            fld st(4)
            fxch st(4)
            fmul dword ptr [esp + 0x48]
            faddp st(1), st(0)
            fxch st(5)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            faddp st(4), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(2)
            fsqrt
            fxch st(2)
            fsqrt
            fxch st(2)
            fst dword ptr [esp + 0x40]
            fxch st(2)
            fst dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a7c8]
            fxch st(2)
            fsub qword ptr [gDOUBLE_0058a7d0]
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L004baffd
    L004bafea:
            mov eax, dword ptr [esp + 0x14]
            mov esi, ebx
            cmp ebx, eax
            je L004bb0b4
            jmp L004baed6
    L004baffd:
            mov eax, dword ptr [esi + 0x19c]
            mov ebp, dword ptr [esp + 0x14]
            or ah, 0x10
            xor ebx, ebx
            mov dword ptr [esi + 0x19c], eax
            mov dword ptr [esi + 0xf0], ebx
            mov esi, ebp
    L004bb01a:
            mov al, byte ptr [esi + 0xec]
            test al, al
            jne L004bb096
            cmp dword ptr [esi + 0xf0], 1
            jne L004bb041
            mov edx, dword ptr [esi]
            lea ecx, [esi + 0xbc]
            add edx, 0x2c
            push ecx
            push edx
            call BrMatrix34Copy
            jmp L004bb053
    L004bb041:
            mov ecx, dword ptr [esi]
            lea eax, [esi + 0x8c]
            add ecx, 0x2c
            push eax
            push ecx
            call BrMatrix34LPNormalise
    L004bb053:
            mov edi, dword ptr [esi + 0x224]
            add esp, 8
            test edi, edi
            je L004bb071
    L004bb060:
            mov ecx, edi
            call ResetObjectAndChildren
            mov edi, dword ptr [edi + 0x220]
            test edi, edi
            jne L004bb060
    L004bb071:
            push 0x3d23d70a
            mov ecx, esi
            call FUN_004b8ee0
            xor edx, edx
            mov ecx, esi
            call MergeBoundsIntoParent
            mov eax, dword ptr [esi + 0x194]
            test eax, eax
            je L004bb096
            mov ecx, esi
            call eax
            or ebx, eax
    L004bb096:
            mov esi, dword ptr [esi + 0x1d8]
            cmp esi, ebp
            jne L004bb01a
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xac4
            ret 0x10
    L004bb0b4:
            mov ebp, edi
            mov dword ptr [gMatchData_00692dd8], 0
            mov dword ptr [esp + 0x24], ebp
            mov ebx, eax
            xor edi, edi
            mov esi, eax
    L004bb0ca:
            inc edi
            cmp edi, 0x64
            jle L004bb0e3
            mov edx, offset gMatchString_0065d054
            mov ecx, 0xa
            call PhysicsError
            mov eax, dword ptr [esp + 0x14]
    L004bb0e3:
            mov esi, dword ptr [esi + 0x1d8]
            cmp esi, eax
            jne L004bb0ca
    L004bb0ed:
            test byte ptr [ebx + 0x19c], 0x10
            jne L004bb206
            mov edx, dword ptr [esp + 0xad8]
            push 0x28
            push ebp
            mov ecx, ebx
            mov edi, ebp
            call CollectJointLimitsIntoBuffer
            mov esi, dword ptr [ebx + 0x224]
            mov ebp, eax
            test esi, esi
            mov dword ptr [esp + 0x24], ebp
            je L004bb158
            test esi, esi
            je L004bb152
    L004bb121:
            mov ebp, dword ptr [esp + 0xad8]
            push 0x28
            push eax
            mov edx, ebp
            mov ecx, esi
            call CollectJointLimitsIntoBuffer
            mov ecx, dword ptr [esi + 0x224]
            test ecx, ecx
            je L004bb148
            push 0x28
            push eax
            mov edx, ebp
            call CollectJointLimitsOfTree
    L004bb148:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004bb121
    L004bb152:
            mov ebp, eax
            mov dword ptr [esp + 0x24], ebp
    L004bb158:
            cmp edi, ebp
            je L004bb206
            cmp dword ptr [ebx + 0xf0], 2
            jne L004bb206
            mov ecx, dword ptr [ebx + 0x228]
            lea eax, [ebx + 0x228]
            test ecx, ecx
            mov esi, ebx
            je L004bb1a0
    L004bb17f:
            mov ecx, dword ptr [esi + 0x188]
            test ecx, ecx
            je L004bb1a0
            cmp dword ptr [ecx], 0
            je L004bb1a0
            mov esi, dword ptr [eax]
            mov ecx, dword ptr [esi + 0x228]
            lea eax, [esi + 0x228]
            test ecx, ecx
            jne L004bb17f
    L004bb1a0:
            mov edi, dword ptr [esi + 0x224]
            mov dword ptr [esi + 0xf0], 0
            test edi, edi
            je L004bb1c7
    L004bb1b4:
            xor edx, edx
            mov ecx, edi
            call SetFieldF0Tree
            mov edi, dword ptr [edi + 0x220]
            test edi, edi
            jne L004bb1b4
    L004bb1c7:
            mov eax, dword ptr [esp + 0xae4]
            test eax, eax
            je L004bb1df
            mov eax, dword ptr [eax + 0x1c]
            test eax, eax
            je L004bb1df
            xor edx, edx
            mov ecx, esi
            call eax
    L004bb1df:
            mov eax, dword ptr [esi + 0x224]
            test eax, eax
            jne L004bb1f3
            mov eax, dword ptr [esi + 0x18c]
            test eax, eax
            je L004bb206
    L004bb1f3:
            mov eax, dword ptr [esi + 0x218]
            test eax, eax
            jne L004bb206
            push 0
            mov ecx, esi
            call MoveJointedObject
    L004bb206:
            mov ebx, dword ptr [ebx + 0x1d8]
            mov eax, dword ptr [esp + 0x14]
            cmp ebx, eax
            jne L004bb0ed
            test ebp, ebp
            jne L004bb22b
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xac4
            ret 0x10
    L004bb22b:
            jle L004bb3ca
            mov edx, dword ptr [esp + 0xad8]
            mov dword ptr [esp + 0x10], ebp
            mov ebx, 0x400
            lea esi, [edx + 0x14]
    L004bb244:
            mov eax, dword ptr [esi - 0x10]
            test dword ptr [eax + 0x19c], ebx
            je L004bb263
    L004bb24f:
            mov ecx, dword ptr [esi - 0x10]
            mov ecx, dword ptr [ecx + 0x228]
            mov dword ptr [esi - 0x10], ecx
            test dword ptr [ecx + 0x19c], ebx
            jne L004bb24f
    L004bb263:
            cmp eax, dword ptr [esi - 0x10]
            je L004bb2f8
            fld dword ptr [eax + 0x14]
            _emit 0xd8
        _emit 0x06
            lea edi, [eax + 0x8c]
            lea edx, [esp + 0x44]
            push edi
            push esi
            push edx
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [eax + 0x18]
            fadd dword ptr [esi + 4]
            fstp dword ptr [esi + 4]
            fld dword ptr [eax + 0x1c]
            fadd dword ptr [esi + 8]
            fstp dword ptr [esi + 8]
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi - 0x10]
            add esp, 0xc
            add eax, 0x8c
            lea edx, [esp + 0x44]
            push eax
            mov ecx, esi
            call DrMatrix34ApplyLPInverse
            mov eax, dword ptr [esi - 0x10]
            lea ebp, [esi + 0x18]
            _emit 0xd9
        _emit 0x06
            fsub dword ptr [eax + 0x14]
            push edi
            lea ecx, [esp + 0x48]
            push ebp
            push ecx
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [esi + 4]
            fsub dword ptr [eax + 0x18]
            fstp dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fsub dword ptr [eax + 0x1c]
            fstp dword ptr [esi + 8]
            call BrMatrix34ApplyV
            mov edx, dword ptr [esi - 0x10]
            add esp, 0xc
            add edx, 0x8c
            lea eax, [esp + 0x44]
            push edx
            push eax
            push ebp
            call BrMatrix34TApplyV
            mov ebp, dword ptr [esp + 0x30]
            add esp, 0xc
    L004bb2f8:
            mov eax, dword ptr [esi - 0xc]
            test eax, eax
            je L004bb3b8
            test dword ptr [eax + 0x19c], ebx
            je L004bb31f
    L004bb30b:
            mov ecx, dword ptr [esi - 0xc]
            mov ecx, dword ptr [ecx + 0x228]
            mov dword ptr [esi - 0xc], ecx
            test dword ptr [ecx + 0x19c], ebx
            jne L004bb30b
    L004bb31f:
            cmp eax, dword ptr [esi - 0x10]
            je L004bb3b8
            fld dword ptr [eax + 0x14]
            fadd dword ptr [esi + 0xc]
            lea edi, [esi + 0xc]
            lea ebp, [eax + 0x8c]
            push ebp
            lea edx, [esp + 0x48]
            push edi
            push edx
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [eax + 0x18]
            fadd dword ptr [esi + 0x10]
            fstp dword ptr [esi + 0x10]
            fld dword ptr [eax + 0x1c]
            fadd dword ptr [esi + 0x14]
            fstp dword ptr [esi + 0x14]
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi - 0xc]
            add esp, 0xc
            add eax, 0x8c
            lea edx, [esp + 0x44]
            push eax
            mov ecx, edi
            call DrMatrix34ApplyLPInverse
            mov eax, dword ptr [esi - 0xc]
            lea ecx, [esp + 0x44]
            _emit 0xd9
        _emit 0x07
            fsub dword ptr [eax + 0x14]
            push ebp
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [esi + 0x10]
            fsub dword ptr [eax + 0x18]
            lea edi, [esi + 0x24]
            push edi
            push ecx
            fstp dword ptr [esi + 0x10]
            fld dword ptr [esi + 0x14]
            fsub dword ptr [eax + 0x1c]
            fstp dword ptr [esi + 0x14]
            call BrMatrix34ApplyV
            mov edx, dword ptr [esi - 0xc]
            add esp, 0xc
            add edx, 0x8c
            lea eax, [esp + 0x44]
            push edx
            push eax
            push edi
            call BrMatrix34TApplyV
            mov ebp, dword ptr [esp + 0x30]
            add esp, 0xc
    L004bb3b8:
            mov eax, dword ptr [esp + 0x10]
            add esi, 0x60
            dec eax
            mov dword ptr [esp + 0x10], eax
            jne L004bb244
    L004bb3ca:
            mov ecx, dword ptr [esp + 0xae0]
            mov edx, dword ptr [esp + 0xadc]
            push ecx
            mov ecx, dword ptr [esp + 0xadc]
            push edx
            mov edx, ebp
            mov dword ptr [esp + 0x3c], ebp
            call CopyPhysicsJointData
            lea edi, [esp + 0x624]
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x24], eax
            xor eax, eax
            mov dword ptr [esp + 0x38], eax
            mov dword ptr [esp + 0x58], eax
    L004bb405:
            mov eax, dword ptr [edx + 0x218]
            test eax, eax
            je L004bb452
            mov ecx, dword ptr [esp + 0x58]
            mov dword ptr [edi], eax
            mov esi, dword ptr [edx + 0x218]
            inc ecx
            add edi, 4
            xor eax, eax
            mov ebx, dword ptr [esi]
            mov dword ptr [esp + 0x58], ecx
            mov ecx, dword ptr [esi + 4]
            test ebx, ebx
            jle L004bb452
            mov esi, dword ptr [esp + 0x38]
            lea esi, [esp + esi*4 + 0x70]
    L004bb436:
            mov ebx, dword ptr [esp + 0x38]
            mov dword ptr [esi], ecx
            inc eax
            add ecx, 0x60
            inc ebx
            add esi, 4
            mov dword ptr [esp + 0x38], ebx
            mov ebx, dword ptr [edx + 0x218]
            cmp eax, dword ptr [ebx]
            jl L004bb436
    L004bb452:
            mov edx, dword ptr [edx + 0x1d8]
            mov eax, dword ptr [esp + 0x14]
            cmp edx, eax
            jne L004bb405
            mov esi, dword ptr [esp + 0x24]
            test esi, esi
            jle L004bb486
            mov edi, dword ptr [esp + 0x38]
            mov ecx, dword ptr [esp + 0xad8]
            mov edx, esi
            lea eax, [esp + edi*4 + 0x70]
    L004bb479:
            mov dword ptr [eax], ecx
            add eax, 4
            add ecx, 0x60
            dec edx
            jne L004bb479
            jmp L004bb48a
    L004bb486:
            mov edi, dword ptr [esp + 0x38]
    L004bb48a:
            lea eax, [edi + esi]
            cmp eax, 0x64
            jle L004bb49d
            mov esi, 0x64
            sub esi, edi
            mov dword ptr [esp + 0x24], esi
    L004bb49d:
            cmp ebp, esi
            jle L004bb4a5
            mov dword ptr [esp + 0x34], esi
    L004bb4a5:
            lea ebp, [edi*4]
            lea eax, [edi + esi]
            lea edx, [esp + 0x70]
            push eax
            lea ecx, [esp + ebp + 0x308]
            push edx
            mov dword ptr [esp + 0x64], ecx
            mov ecx, dword ptr [gPhysics_buffer3_ptr]
            mov edx, 0x64
            mov dword ptr [esp + 0x58], eax
            call FUN_004bf490
            mov ebx, dword ptr [esp + 0x14]
            mov edi, ebx
    L004bb4da:
            mov eax, dword ptr [edi + 0x1c0]
            mov ecx, dword ptr [edi + 0x1c4]
            mov edx, dword ptr [edi + 0x1c8]
            mov dword ptr [edi + 0x74], eax
            mov dword ptr [edi + 0x78], ecx
            mov dword ptr [edi + 0x7c], edx
            mov esi, dword ptr [edi + 0x224]
            test esi, esi
            je L004bb533
    L004bb4ff:
            mov eax, dword ptr [esi + 0x1c0]
            mov ecx, dword ptr [esi + 0x1c4]
            mov edx, dword ptr [esi + 0x1c8]
            mov dword ptr [esi + 0x74], eax
            mov dword ptr [esi + 0x78], ecx
            mov dword ptr [esi + 0x7c], edx
            mov ecx, dword ptr [esi + 0x224]
            test ecx, ecx
            je L004bb529
            call ResetOmegaTree
    L004bb529:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004bb4ff
    L004bb533:
            mov edi, dword ptr [edi + 0x1d8]
            cmp edi, ebx
            jne L004bb4da
            mov eax, dword ptr [gINT_0065d014]
            mov esi, dword ptr [esp + 0x34]
            lea edx, [esp + ebp + 0x70]
            lea ebx, [esp + ebp + 0x494]
            xor ebp, ebp
            mov dword ptr [esp + 0x10], edx
            test eax, eax
            mov dword ptr [esp + 0x40], ebx
            mov dword ptr [esp + 0x3c], ebp
            je L004bb579
            mov eax, dword ptr [esp + 0x24]
            push esi
            push eax
            mov ecx, ebx
            call FUN_004c0430
            mov dword ptr [esp + 0x3c], eax
            jmp L004bba73
    L004bb579:
            mov ecx, dword ptr [esp + 0x24]
            cmp esi, ecx
            jge L004bb58a
            sub ecx, esi
            lea edi, [ebx + esi*4]
            xor eax, eax
            rep stosd
    L004bb58a:
            test esi, esi
            jle L004bb79f
            mov edx, dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x34]
            mov esi, ebx
            sub esi, edx
    L004bb59e:
            mov eax, dword ptr [edx]
            cmp dword ptr [eax + 0x5c], 0xb
            mov ecx, dword ptr [eax + 4]
            jne L004bb619
            fld dword ptr [ecx + 0x74]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [eax + 0x30]
            fld dword ptr [ecx + 0x7c]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x34]
            faddp st(1), st(0)
            fchs
            fstp dword ptr [esi + edx]
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L004bb5f3
            fld dword ptr [ecx + 0x7c]
            fld dword ptr [eax + 0x40]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [eax + 0x3c]
            fld dword ptr [ecx + 0x74]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x38]
            faddp st(1), st(0)
            fadd dword ptr [esi + edx]
            fstp dword ptr [esi + edx]
    L004bb5f3:
            fld dword ptr [esi + edx]
            fcomp qword ptr [gDOUBLE_0058a7a0]
            fnstsw ax
            test ah, 1
            je L004bb60f
            mov dword ptr [esi + edx], 0x3a83126f
            jmp L004bb78d
    L004bb60f:
            mov ebp, 1
            jmp L004bb78d
    L004bb619:
            fld dword ptr [eax + 0x1c]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [eax + 0x18]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [ecx + 0x7c]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x14]
            fld dword ptr [ecx + 0x7c]
            fld dword ptr [eax + 0x1c]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [ecx + 0x74]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x18]
            fld dword ptr [ecx + 0x74]
            fld dword ptr [eax + 0x14]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [ecx + 0x78]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0x1a8]
            fadd dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ecx + 0x1ac]
            fadd dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 0x1b0]
            fadd dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x34]
            fld dword ptr [eax + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fchs
            fstp dword ptr [esi + edx]
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L004bb74d
            fld dword ptr [eax + 0x28]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [eax + 0x24]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [ecx + 0x7c]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x20]
            fld dword ptr [ecx + 0x7c]
            fld dword ptr [eax + 0x28]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [ecx + 0x74]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x24]
            fld dword ptr [ecx + 0x74]
            fld dword ptr [eax + 0x20]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [ecx + 0x78]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0x1a8]
            fadd dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ecx + 0x1ac]
            fadd dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 0x1b0]
            fadd dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x40]
            fld dword ptr [eax + 0x3c]
            fld dword ptr [eax + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [esi + edx]
            fstp dword ptr [esi + edx]
    L004bb74d:
            fld dword ptr [esi + edx]
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 1
            je L004bb766
            mov dword ptr [esi + edx], 0
            jmp L004bb77b
    L004bb766:
            fld dword ptr [esi + edx]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            jne L004bb77b
            mov ebp, 1
    L004bb77b:
            fld dword ptr [esi + edx]
            fmul qword ptr [gDOUBLE_0058a7d8]
            fsubr qword ptr [gDOUBLE_0058a798]
            fstp dword ptr [esi + edx]
    L004bb78d:
            add edx, 4
            dec edi
            jne L004bb59e
            mov esi, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x3c], ebp
    L004bb79f:
            test ebp, ebp
            jne L004bba6b
            test esi, esi
            jle L004bba30
            mov esi, dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x40]
            mov ebx, dword ptr [esp + 0x34]
            sub edi, esi
    L004bb7bd:
            mov eax, dword ptr [esi]
            cmp dword ptr [eax + 0x5c], 0xb
            jne L004bb7db
            _emit 0xd9
        _emit 0x00
            fsubr qword ptr [gDOUBLE_0058a7a0]
            fmul qword ptr [gDOUBLE_0058a7e0]
            fstp dword ptr [esi + edi]
            jmp L004bb9f9
    L004bb7db:
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L004bb939
            mov ecx, dword ptr [eax + 4]
            fld dword ptr [ecx + 0x14]
            fadd dword ptr [eax + 0x14]
            fstp dword ptr [esp + 0x44]
            mov edx, dword ptr [eax + 4]
            fld dword ptr [edx + 0x18]
            fadd dword ptr [eax + 0x18]
            fstp dword ptr [esp + 0x48]
            mov ecx, dword ptr [eax + 4]
            fld dword ptr [ecx + 0x1c]
            fadd dword ptr [eax + 0x1c]
            lea ecx, [esp + 0x18]
            fstp dword ptr [esp + 0x4c]
            mov edx, dword ptr [eax + 4]
            lea eax, [esp + 0x44]
            add edx, 0x8c
            push edx
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov edx, dword ptr [esi]
            add esp, 0xc
            lea ecx, [esp + 0x28]
            mov eax, dword ptr [edx + 8]
            lea edx, [esp + 0x18]
            add eax, 0x8c
            push eax
            call DrMatrix34ApplyLPInverse
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 4]
            lea ecx, [esp + 0x44]
            mov eax, dword ptr [edx]
            lea edx, [esp + 0x18]
            add eax, 0x2c
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi]
            add esp, 0xc
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x60]
            add edx, 0x2c
            push edx
            lea edx, [esp + 0x1c]
            call DrMatrix34ApplyLPInverse
            fld dword ptr [esp + 0x60]
            fsub dword ptr [esp + 0x28]
            mov eax, dword ptr [esi]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x64]
            fsub dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x68]
            fsub dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x30]
            cmp dword ptr [eax + 0x5c], 5
            jne L004bb906
            mov ecx, dword ptr [eax + 8]
            add eax, 0x38
            add ecx, 0x8c
            lea edx, [esp + 0x18]
            push ecx
            push eax
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi]
            add esp, 0xc
            mov ecx, dword ptr [eax + 8]
            lea eax, [esp + 0x18]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x60]
            add edx, 0x2c
            push edx
            push eax
            push ecx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x6c]
            fmul dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x70]
            fmul dword ptr [esp + 0x38]
            add esp, 0xc
            faddp st(1), st(0)
            fld dword ptr [esp + 0x68]
            fmul dword ptr [esp + 0x30]
            faddp st(1), st(0)
            fmul dword ptr [gFLOAT_0058a7c8]
            fchs
            fstp dword ptr [esi + edi]
            jmp L004bb9f9
    L004bb906:
            fld dword ptr [eax + 0x40]
            fld dword ptr [eax + 0x3c]
            fld dword ptr [eax + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul dword ptr [gFLOAT_0058a7c8]
            fchs
            fstp dword ptr [esi + edi]
            jmp L004bb9f9
    L004bb939:
            mov ecx, dword ptr [eax + 4]
            lea edx, [esp + 0x44]
            lea ebp, [esp + 0x18]
            fld dword ptr [ecx + 0x14]
            fadd dword ptr [eax + 0x14]
            fstp dword ptr [esp + 0x44]
            mov ecx, dword ptr [eax + 4]
            fld dword ptr [ecx + 0x18]
            fadd dword ptr [eax + 0x18]
            fstp dword ptr [esp + 0x48]
            mov ecx, dword ptr [eax + 4]
            fld dword ptr [ecx + 0x1c]
            fadd dword ptr [eax + 0x1c]
            fstp dword ptr [esp + 0x4c]
            mov eax, dword ptr [eax + 4]
            mov ecx, dword ptr [eax]
            add ecx, 0x2c
            push ecx
            push edx
            push ebp
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi]
            add esp, 0xc
            lea edx, [esp + 0x18]
            lea ecx, [esp + 0x28]
            mov eax, dword ptr [eax + 4]
            add eax, 0x8c
            push eax
            call DrMatrix34ApplyLPInverse
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            fsub dword ptr [esp + 0x44]
            fxch st(1)
            fsub dword ptr [esp + 0x48]
            fxch st(2)
            fsub dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            mov eax, dword ptr [esi]
            mov ebp, dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x34]
            fld dword ptr [eax + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul dword ptr [gFLOAT_0058a7c8]
            fsubr qword ptr [gDOUBLE_0058a798]
            fstp dword ptr [esi + edi]
    L004bb9f9:
            fld dword ptr [esi + edi]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 1
            je L004bba12
            mov dword ptr [esi + edi], 0x3c23d70a
            jmp L004bba1b
    L004bba12:
            mov ebp, 1
            mov dword ptr [esp + 0x3c], ebp
    L004bba1b:
            add esi, 4
            dec ebx
            jne L004bb7bd
            mov ebx, dword ptr [esp + 0x40]
            mov esi, 0xb
            jmp L004bba35
    L004bba30:
            mov esi, 0xb
    L004bba35:
            test ebp, ebp
            jne L004bba5d
            mov edx, dword ptr [esp + 0x34]
            test edx, edx
            jle L004bba5d
            mov ecx, dword ptr [esp + 0x10]
            mov eax, ebx
            sub ecx, ebx
    L004bba49:
            mov edi, dword ptr [ecx + eax]
            cmp dword ptr [edi + 0x5c], esi
            je L004bba57
            mov dword ptr [eax], 0x3d4ccccd
    L004bba57:
            add eax, 4
            dec edx
            jne L004bba49
    L004bba5d:
            mov esi, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x3c], 1
            jmp L004bba73
    L004bba6b:
            mov dword ptr [esp + 0x3c], 0
    L004bba73:
            mov edi, dword ptr [esp + 0x38]
            lea edx, [esp + 0x70]
            push edi
            lea ecx, [esp + 0x498]
            call FUN_004b77b0
            lea edx, [esp + 0x624]
            lea eax, [esp + 0x6c]
            mov ecx, dword ptr [esp + 0x58]
            push ecx
            push edx
            mov edx, dword ptr [esp + 0x58]
            push esi
            push edi
            lea ecx, [esp + 0x210]
            push eax
            push ecx
            mov ecx, dword ptr [gPhysics_buffer3_ptr]
            push 0x64
            lea eax, [esp + 0x320]
            push edx
            push eax
            lea edx, [esp + 0x4b8]
            call FUN_004c3b60
            test eax, eax
            je L004bbacf
            inc dword ptr [gINT_006940a4]
    L004bbacf:
            mov eax, dword ptr [gMatchData_00692dd8]
            test eax, eax
            je L004bbda7
            mov esi, dword ptr [esp + 0x14]
            mov ebx, dword ptr [esp + 0x24]
            xor ebp, ebp
    L004bbae6:
            mov edi, dword ptr [esi + 0x18c]
            test edi, edi
            je L004bbd2e
            mov al, byte ptr [esi + 0x1e0]
            test al, al
            je L004bbd2e
            mov ecx, dword ptr [edi + 0x50]
            xor eax, eax
            test ecx, ecx
            jle L004bbb1b
            lea edx, [edi + 0x54]
    L004bbb0e:
            cmp dword ptr [edx], 0xa
            je L004bbb1b
            inc eax
            add edx, 0x20
            cmp eax, ecx
            jl L004bbb0e
    L004bbb1b:
            cmp eax, ecx
            je L004bbd2e
            shl eax, 5
            push 0
            push 0
            fld dword ptr [eax + edi + 0x58]
            lea ecx, [esp + 0x30]
            push 0
            fstp dword ptr [esp + 0x60]
            push ecx
            call BrVector3SetFloat
            add esp, 0x10
            test ebx, ebx
            jle L004bbcc4
            mov edx, dword ptr [esp + 0xad8]
            mov ecx, dword ptr [esp + 0x5c]
            mov edi, ebx
            lea eax, [edx + 0x14]
    L004bbb59:
            cmp dword ptr [eax - 0x10], esi
            jne L004bbc02
            _emit 0xd9
        _emit 0x00
            fld dword ptr [eax + 4]
            mov edx, dword ptr [esi + 0x18c]
            fld dword ptr [eax + 8]
            fxch st(2)
            fsub dword ptr [edx + 8]
            fxch st(1)
            fsub dword ptr [edx + 0xc]
            fxch st(2)
            fsub dword ptr [edx + 0x10]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x1c]
            fxch st(4)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x18]
            fxch st(5)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x1c]
            fld dword ptr [eax + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x1c]
            fxch st(5)
            fmul st(0), st(4)
            fsubp st(5), st(0)
            _emit 0xd9
        _emit 0x01
            fmulp st(5), st(0)
            fxch st(5)
            fmul st(0), st(3)
            fxch st(4)
            fstp dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x60]
            fadd dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            _emit 0xd9
        _emit 0x01
            fxch st(1)
            fsubp st(5), st(0)
            fmulp st(4), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fstp dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x64]
            fadd dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            _emit 0xd9
        _emit 0x01
            fxch st(1)
            fsubp st(4), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fmulp st(2), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fstp st(1)
            jmp L004bbcaf
    L004bbc02:
            cmp dword ptr [eax - 0xc], esi
            jne L004bbcb7
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x10]
            mov edx, dword ptr [esi + 0x18c]
            fld dword ptr [eax + 0x14]
            fxch st(2)
            fsub dword ptr [edx + 8]
            fxch st(1)
            fsub dword ptr [edx + 0xc]
            fxch st(2)
            fsub dword ptr [edx + 0x10]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x28]
            fxch st(4)
            fstp dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x24]
            fxch st(5)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x28]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x24]
            _emit 0xd9
        _emit 0x01
            fchs
            fstp dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(4)
            fmul dword ptr [esp + 0x20]
            fsubp st(4), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fsubp st(3), st(0)
            fxch st(3)
            fadd dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x64]
            fadd dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fsubp st(1), st(0)
            fmul dword ptr [esp + 0x10]
    L004bbcaf:
            fadd dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x30]
    L004bbcb7:
            add ecx, 4
            add eax, 0x60
            dec edi
            jne L004bbb59
    L004bbcc4:
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [esp + 0x54]
            fnstsw ax
            test ah, 0x41
            jne L004bbd27
            test ebx, ebx
            mov ebp, 1
            mov byte ptr [esi + 0x1e0], 0
            jle L004bbd2e
            mov eax, dword ptr [esp + 0xad8]
            mov ecx, ebx
            add eax, 0x5c
    L004bbd0f:
            cmp dword ptr [eax - 0x58], esi
            je L004bbd19
            cmp dword ptr [eax - 0x54], esi
            jne L004bbd1f
    L004bbd19:
            mov dword ptr [eax], 5
    L004bbd1f:
            add eax, 0x60
            dec ecx
            jne L004bbd0f
            jmp L004bbd2e
    L004bbd27:
            mov byte ptr [esi + 0xec], 1
    L004bbd2e:
            mov esi, dword ptr [esi + 0x1d8]
            mov eax, dword ptr [esp + 0x14]
            cmp esi, eax
            jne L004bbae6
            test ebp, ebp
            je L004bbda1
            mov esi, dword ptr [esp + 0x50]
            lea ecx, [esp + 0x70]
            push esi
            push ecx
            mov ecx, dword ptr [gPhysics_buffer3_ptr]
            mov edx, 0x64
            call FUN_004bf490
            lea eax, [esp + 0x624]
            mov edx, dword ptr [esp + 0x58]
            mov ecx, dword ptr [esp + 0x34]
            mov edi, dword ptr [esp + 0x38]
            push edx
            push eax
            push ecx
            lea edx, [esp + 0x78]
            push edi
            lea eax, [esp + 0x210]
            push edx
            push eax
            push 0x64
            lea ecx, [esp + 0x320]
            push esi
            push ecx
            mov ecx, dword ptr [gPhysics_buffer3_ptr]
            lea edx, [esp + 0x4b8]
            call FUN_004c3b60
            jmp L004bbdaf
    L004bbda1:
            mov edi, dword ptr [esp + 0x38]
            jmp L004bbdaf
    L004bbda7:
            mov edi, dword ptr [esp + 0x38]
            mov ebx, dword ptr [esp + 0x24]
    L004bbdaf:
            mov edx, dword ptr [esp + 0x34]
            fld dword ptr [gFLOAT_0058a768]
            test edx, edx
            jle L004bc182
            mov ebp, dword ptr [esp + 0x5c]
            mov ecx, ebp
    L004bbdc7:
            _emit 0xd8
        _emit 0x11
            fnstsw ax
            test ah, 1
            je L004bbdd4
            fstp st(0)
            _emit 0xd9
        _emit 0x01
    L004bbdd4:
            add ecx, 4
            dec edx
            jne L004bbdc7
            fstp st(0)
    L004bbddc:
            xor ecx, ecx
            test edi, edi
            jle L004bbe04
            lea edx, [esp + 0x304]
    L004bbde9:
            _emit 0xd9
        _emit 0x02
            fcomp dword ptr [gFLOAT_0058a7e8]
            fnstsw ax
            test ah, 0x41
            jne L004bbdfc
            inc ecx
            add edx, 4
    L004bbdfc:
            inc ecx
            add edx, 4
            cmp ecx, edi
            jl L004bbde9
    L004bbe04:
            test ebx, ebx
            jle L004bbe34
            mov eax, dword ptr [esp + 0xad8]
            mov edx, ebp
            mov esi, ebx
            lea ecx, [eax + 0x5c]
    L004bbe16:
            _emit 0xd9
        _emit 0x02
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 0x40
            je L004bbe2b
            mov dword ptr [ecx], 9
    L004bbe2b:
            add edx, 4
            add ecx, 0x60
            dec esi
            jne L004bbe16
    L004bbe34:
            mov esi, dword ptr [esp + 0xae4]
            mov dword ptr [gINT_00692dc8], 0
            mov eax, dword ptr [esi]
            test eax, eax
            je L004bbe57
            mov ecx, dword ptr [esp + 0xad8]
            push ebx
            mov edx, ebp
            call eax
    L004bbe57:
            mov eax, dword ptr [gINT_00692dc8]
            test eax, eax
            jne L004bbe9a
            mov eax, dword ptr [esi + 4]
            test eax, eax
            je L004bbe75
            push edi
            lea edx, [esp + 0x308]
            lea ecx, [esp + 0x74]
            call eax
    L004bbe75:
            mov eax, dword ptr [gINT_00692dc8]
            test eax, eax
            jne L004bbe9a
            xor esi, esi
            test edi, edi
            jle L004bbe9a
    L004bbe84:
            mov ecx, dword ptr [esp + esi*4 + 0x304]
            push ecx
            mov ecx, dword ptr [esp + esi*4 + 0x74]
            call FUN_004b7960
            inc esi
            cmp esi, edi
            jl L004bbe84
    L004bbe9a:
            test ebx, ebx
            jle L004bbf71
            mov edx, dword ptr [esp + 0xad8]
            mov eax, dword ptr [esp + 0x24]
            mov ebx, dword ptr [esp + 0x5c]
            mov dword ptr [esp + 0x50], eax
            lea ebp, [edx + 0x5c]
    L004bbeb8:
            _emit 0xd9
        _emit 0x03
            fst dword ptr [esp + 0x54]
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 0x40
            jne L004bbf5c
            cmp dword ptr [ebp], 9
            je L004bbf5c
            mov ecx, dword ptr [ebp - 0x54]
            mov edx, dword ptr [esp + 0x54]
            mov edi, dword ptr [ebp - 0x58]
            lea esi, [ebp - 0x5c]
            mov dword ptr [esp + 0x40], ecx
            push edx
            mov ecx, esi
            call FUN_004b7960
            cmp dword ptr [ebp], 0xb
            je L004bbf5c
            mov eax, dword ptr [esp + 0x40]
            test eax, eax
            je L004bbf2a
            test byte ptr [edi + 0x1dd], 2
            je L004bbf12
            test byte ptr [eax + 0x1dd], 2
            jne L004bbf5c
    L004bbf12:
            mov eax, dword ptr [gINT_00692ddc]
            cmp eax, 0x32
            jge L004bbf5c
            lea ecx, [eax + eax*2]
            shl ecx, 5
            lea edx, [ecx + gCollision_contacts]
            jmp L004bbf49
    L004bbf2a:
            test byte ptr [edi + 0x1dd], 1
            jne L004bbf5c
            mov eax, dword ptr [gINT_00692ddc]
            cmp eax, 0x32
            jge L004bbf5c
            lea edx, [eax + eax*2]
            shl edx, 5
            lea edx, [edx + gCollision_contacts]
    L004bbf49:
            mov ecx, 0x18
            mov edi, edx
            rep movsd
            mov ecx, dword ptr [ebx]
            inc eax
            mov dword ptr [edx], ecx
            mov dword ptr [gINT_00692ddc], eax
    L004bbf5c:
            mov eax, dword ptr [esp + 0x50]
            add ebp, 0x60
            add ebx, 4
            dec eax
            mov dword ptr [esp + 0x50], eax
            jne L004bbeb8
    L004bbf71:
            mov eax, dword ptr [esp + 0x3c]
            test eax, eax
            je L004bbf9f
            mov eax, dword ptr [gINT_00692dc8]
            test eax, eax
            jne L004bbf9f
            mov edx, dword ptr [esp + 0xae4]
            mov eax, dword ptr [esp + 0x38]
            push edx
            push eax
            lea edx, [esp + 0x30c]
            lea ecx, [esp + 0x78]
            call FUN_004bc190
    L004bbf9f:
            mov eax, dword ptr [esp + 0x14]
            xor ebp, ebp
            mov dword ptr [esp + 0x10], eax
            mov ebx, eax
            xor edi, edi
            mov esi, eax
    L004bbfaf:
            inc edi
            cmp edi, 0x64
            jle L004bbfc8
            mov edx, offset gMatchString_0065d054
            mov ecx, 0xa
            call PhysicsError
            mov eax, dword ptr [esp + 0x14]
    L004bbfc8:
            mov esi, dword ptr [esi + 0x1d8]
            cmp esi, eax
            jne L004bbfaf
    L004bbfd2:
            mov ecx, ebx
            call ClampObjectSpin
            mov esi, dword ptr [ebx + 0x224]
            add ebp, eax
            test esi, esi
            je L004bc011
            xor edi, edi
            test esi, esi
            je L004bc00f
    L004bbfeb:
            mov ecx, esi
            call ClampObjectSpin
            mov ecx, dword ptr [esi + 0x224]
            add edi, eax
            test ecx, ecx
            je L004bc005
            call ClampObjectSpinTree
            add edi, eax
    L004bc005:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004bbfeb
    L004bc00f:
            add ebp, edi
    L004bc011:
            mov ebx, dword ptr [ebx + 0x1d8]
            mov eax, dword ptr [esp + 0x14]
            cmp ebx, eax
            jne L004bbfd2
            test ebp, ebp
            mov dword ptr [esp + 0x54], ebp
            je L004bc0cf
    L004bc02b:
            mov ecx, dword ptr [esp + 0x10]
            mov esi, dword ptr [ecx + 0x218]
            test esi, esi
            je L004bc0b5
            mov eax, dword ptr [esi]
            xor edx, edx
            test eax, eax
            jle L004bc060
            xor eax, eax
            lea ecx, [esp + 0x264]
    L004bc04a:
            mov ebx, dword ptr [esi + 4]
            mov edi, eax
            add edi, ebx
            inc edx
            mov dword ptr [ecx], edi
            mov edi, dword ptr [esi]
            add eax, 0x60
            add ecx, 4
            cmp edx, edi
            jl L004bc04a
    L004bc060:
            mov edx, dword ptr [esi]
            lea ecx, [esp + 0x7b4]
            push edx
            lea edx, [esp + 0x268]
            call FUN_004b77b0
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x944]
            push eax
            lea edx, [esp + 0x7b8]
            push ecx
            mov ecx, dword ptr [esi + 0x18]
            push edx
            mov edx, dword ptr [esi + 0x14]
            call RqBackSub
            mov esi, dword ptr [esi]
            xor edi, edi
            test esi, esi
            jle L004bc0b5
    L004bc09c:
            mov eax, dword ptr [esp + edi*4 + 0x944]
            mov ecx, dword ptr [esp + edi*4 + 0x264]
            push eax
            call FUN_004b7960
            inc edi
            cmp edi, esi
            jl L004bc09c
    L004bc0b5:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [ecx + 0x1d8]
            mov ecx, dword ptr [esp + 0x14]
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jne L004bc02b
    L004bc0cf:
            mov esi, dword ptr [esp + 0x14]
            xor ebx, ebx
            mov ebp, 1
    L004bc0da:
            mov al, byte ptr [esi + 0xec]
            test al, al
            jne L004bc155
            cmp dword ptr [esi + 0xf0], ebp
            jne L004bc100
            mov eax, dword ptr [esi]
            lea edx, [esi + 0xbc]
            add eax, 0x2c
            push edx
            push eax
            call BrMatrix34Copy
            jmp L004bc112
    L004bc100:
            mov edx, dword ptr [esi]
            lea ecx, [esi + 0x8c]
            add edx, 0x2c
            push ecx
            push edx
            call BrMatrix34LPNormalise
    L004bc112:
            mov edi, dword ptr [esi + 0x224]
            add esp, 8
            test edi, edi
            je L004bc130
    L004bc11f:
            mov ecx, edi
            call ResetObjectAndChildren
            mov edi, dword ptr [edi + 0x220]
            test edi, edi
            jne L004bc11f
    L004bc130:
            push 0x3d23d70a
            mov ecx, esi
            call FUN_004b8ee0
            xor edx, edx
            mov ecx, esi
            call MergeBoundsIntoParent
            mov eax, dword ptr [esi + 0x194]
            test eax, eax
            je L004bc155
            mov ecx, esi
            call eax
            or ebx, eax
    L004bc155:
            mov esi, dword ptr [esi + 0x1d8]
            mov eax, dword ptr [esp + 0x14]
            cmp esi, eax
            jne L004bc0da
            mov eax, dword ptr [esp + 0x54]
            or ebx, eax
            mov eax, dword ptr [esp + 0x24]
            je L004bc175
            neg eax
    L004bc175:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xac4
            ret 0x10
    L004bc182:
            mov ebp, dword ptr [esp + 0x5c]
            fstp st(0)
            jmp L004bbddc
            nop
            nop
            nop
    }
}
