/* Original assembly of InitPhysModCrushData. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042aa20
void C2_NAKED C2_HOOK_FASTCALL InitPhysModCrushData(tCar_spec* pCar_spec) {
    __asm {
            sub esp, 0x1c
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov dword ptr [esp + 0x10], esi
            lea edi, [esi + 0x1228]
            mov dword ptr [esp + 0x18], 4
    L0042aa3b:
            mov eax, dword ptr [esi + 8]
            mov dword ptr [esp + 0x14], 1
            mov ebx, dword ptr [eax + 0x20]
            test ebx, ebx
            je L0042aaf6
    L0042aa51:
            cmp dword ptr [ebx], 1
            jne L0042aae1
            fld dword ptr [edi - 4]
            _emit 0xd9
        _emit 0x07
            fld dword ptr [edi + 4]
            fxch st(2)
            fmul qword ptr [gDOUBLE_00589a38]
            fxch st(1)
            fmul qword ptr [gDOUBLE_00589a38]
            fxch st(2)
            fmul qword ptr [gDOUBLE_00589a38]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            mov edx, dword ptr [ebx + 0x40]
            xor ecx, ecx
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            test edx, edx
            fstp dword ptr [esp + 0x28]
            mov ebp, 1
            jle L0042aadd
            mov esi, dword ptr [ebx + 0x4c]
    L0042aa9b:
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 4]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [esi + 0xc]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            jne L0042aad7
            inc ecx
            add esi, 0x10
            cmp ecx, edx
            jl L0042aa9b
            jmp L0042aad9
    L0042aad7:
            xor ebp, ebp
    L0042aad9:
            mov esi, dword ptr [esp + 0x10]
    L0042aadd:
            test ebp, ebp
            jne L0042aaee
    L0042aae1:
            mov ebx, dword ptr [ebx + 0x34]
            test ebx, ebx
            jne L0042aa51
            jmp L0042aaf6
    L0042aaee:
            mov dword ptr [esp + 0x14], 0
    L0042aaf6:
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0042ab08
            mov ecx, offset gMatchFloat_0058fa44
            call PDFatalError
    L0042ab08:
            mov eax, dword ptr [esp + 0x18]
            add edi, 0xc
            dec eax
            mov dword ptr [esp + 0x18], eax
            jne L0042aa3b
            mov eax, dword ptr [esi + 0x18d4]
            test eax, eax
            je L0042ac5d
            xor edx, edx
            mov ecx, esi
            call SwitchCarModels
            mov edi, dword ptr [esi + 0x18d4]
            test edi, edi
            je L0042aba5
            mov dword ptr [esp + 0x20], 0
            mov ecx, dword ptr [edi + 0x14c]
            mov dword ptr [esp + 0x24], ecx
            mov edx, dword ptr [edi + 0x150]
            mov ecx, dword ptr [esi + 0xe0c]
            lea eax, [esp + 0x20]
            mov dword ptr [esp + 0x28], edx
            push eax
            mov edx, offset AccumulateSquashVertices
            call DRActorEnumRecurse
            mov eax, dword ptr [esp + 0x20]
            push 0x8a
            lea ecx, [eax + eax*2]
            shl ecx, 1
            push ecx
            call BrMemAllocate
            mov dword ptr [edi + 0x1cc], eax
            mov edx, dword ptr [esi + 0xe0c]
            mov eax, dword ptr [edi + 0x4d0]
            add esp, 8
            add edx, 0x2c
            add eax, 0x2c
            push edx
            push eax
            call BrMatrix34Copy
            add esp, 8
    L0042aba5:
            mov ecx, dword ptr [esi + 0xe0c]
            push esi
            mov edx, offset InitModelCrushDataCB
            call DRActorEnumRecurse
            mov ecx, esi
            call InitPhysMasterCrushData
            mov eax, dword ptr [esi + 8]
            mov dword ptr [esp + 0x18], esi
            mov ecx, dword ptr [esi + 0xe0c]
            lea edx, [esp + 0x18]
            fld dword ptr [eax + 0x48]
            fld dword ptr [eax + 0x4c]
            fsub dword ptr [eax + 0x40]
            fxch st(1)
            fsub dword ptr [eax + 0x3c]
            fld dword ptr [eax + 0x50]
            fsub dword ptr [eax + 0x44]
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [eax + 4]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            fdivp st(1), st(0)
            push edx
            mov edx, offset InitPhysCrushDataCB
            fstp dword ptr [esp + 0x20]
            call DRActorEnumRecurse
            mov eax, dword ptr [esi + 0x18d4]
            test eax, eax
            je L0042ac5d
            lea edi, [eax + 0x44]
            lea esi, [eax + 0x2c]
            mov ebx, 3
    L0042ac15:
            mov eax, dword ptr [esi]
            push offset DecreasingCompare
            push 4
            push eax
            push edi
            call qsort
            mov ecx, dword ptr [esi + 4]
            add esp, 0x10
            lea edx, [edi + 0x10]
            push offset IncreasingCompare
            push 4
            push ecx
            push edx
            call qsort
            add esp, 0x10
            add esi, 8
            add edi, 0x20
            dec ebx
            jne L0042ac15
            mov eax, dword ptr [esp + 0x10]
            mov edx, offset InitVertexDataCB
            push eax
            mov ecx, dword ptr [eax + 0xe0c]
            call DRActorEnumRecurse
    L0042ac5d:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret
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
