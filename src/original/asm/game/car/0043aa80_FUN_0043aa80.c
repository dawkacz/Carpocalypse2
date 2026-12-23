/* Original assembly of FUN_0043aa80. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043aa80
void C2_NAKED C2_HOOK_FASTCALL FUN_0043aa80(tCar_spec* pCar, void* pArg2) {
    __asm {
            sub esp, 0x24
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov dword ptr [esp + 0x10], edx
            xor ebx, ebx
            lea ebp, [edi + 0x12ec]
    L0043aa95:
            mov ecx, dword ptr [ebp + 0x18]
            test ecx, ecx
            jne L0043aaa7
            mov ecx, dword ptr [ebp]
            test ecx, ecx
            je L0043ab52
    L0043aaa7:
            call ActorsGroove
            test eax, eax
            je L0043ab52
            mov ecx, dword ptr [eax + 0x18]
            test ecx, ecx
            jne L0043ab52
            fld dword ptr [eax + 0x38]
            lea esi, [eax + 0x38]
            mov eax, dword ptr [edi + 0x18d4]
            fchs
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esi + 4]
            fchs
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esi + 8]
            fchs
            fstp dword ptr [esp + 0x24]
            mov ecx, dword ptr [ebx + eax + 0x1ec]
            mov dword ptr [esi], ecx
            mov edx, dword ptr [edi + 0x18d4]
            mov eax, dword ptr [ebx + edx + 0x1f0]
            mov dword ptr [esi + 4], eax
            mov ecx, dword ptr [edi + 0x18d4]
            mov edx, dword ptr [ebx + ecx + 0x1f4]
            mov ecx, esi
            mov dword ptr [esi + 8], edx
            mov edx, dword ptr [esp + 0x10]
            call FUN_00434f60
            mov eax, dword ptr [edi + 0x18d4]
            lea edx, [esp + 0x1c]
            fld dword ptr [esi]
            mov ecx, dword ptr [ebx + eax + 0x1f0]
            mov dword ptr [esi + 4], ecx
            mov ecx, esi
            fadd dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [esi + 4]
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [esi + 8]
            fstp dword ptr [esp + 0x24]
            call PipeSingleVector3
    L0043ab52:
            add ebx, 0xc
            add ebp, 4
            cmp ebx, 0x48
            jl L0043aa95
            mov ebx, 0xfffff00c
            mov ecx, 0xffffedd8
            sub ebx, edi
            sub ecx, edi
            lea esi, [edi + 0x1228]
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x14], 4
            jmp L0043ab87
    L0043ab83:
            mov ecx, dword ptr [esp + 0x18]
    L0043ab87:
            mov eax, dword ptr [edi + 0x18d4]
            lea ebp, [ebx + esi]
            add ecx, esi
            mov edx, dword ptr [esp + 0x10]
            fld dword ptr [ebp + eax]
            fmul qword ptr [gDOUBLE_00589a38]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + ecx + 0x238]
            add eax, ecx
            lea ecx, [esp + 0x28]
            fmul qword ptr [gDOUBLE_00589a38]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x23c]
            fmul qword ptr [gDOUBLE_00589a38]
            fstp dword ptr [esp + 0x30]
            call FUN_00434f60
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x28]
            fmul qword ptr [gDOUBLE_00589af8]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            fmul qword ptr [gDOUBLE_00589af8]
            fxch st(2)
            fmul qword ptr [gDOUBLE_00589af8]
            fxch st(1)
            fstp dword ptr [esi - 4]
            mov eax, dword ptr [esp + 0x14]
            add esi, 0xc
            fxch st(1)
            fstp dword ptr [esi - 0xc]
            fstp dword ptr [esi - 8]
            dec eax
            mov dword ptr [esp + 0x14], eax
            jne L0043ab83
            push 0
            push 0
            push 0x3f800000
            push 0x3f800000
            push 0x3f800000
            mov ecx, edi
            call SetCarSuspGiveAndHeight
            mov eax, dword ptr [edi + 0x18d4]
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edx + 0x34]
            fld dword ptr [ecx + 0x20]
            fcomp dword ptr [eax + 0x14c]
            fnstsw ax
            test ah, 0x40
            je L0043ac7b
            xor edx, edx
            mov dx, word ptr [ecx + 0x3e]
            mov dword ptr [esp + 0x18], edx
            fild dword ptr [esp + 0x18]
            fmul qword ptr [gDOUBLE_00589b00]
            fcom dword ptr [gFLOAT_00589b08]
            fnstsw ax
            test ah, 1
            jne L0043ac6f
            fsub dword ptr [gFLOAT_00589b0c]
    L0043ac6f:
            fmul dword ptr [gFLOAT_00589b10]
            fstp dword ptr [edi + 0x1260]
    L0043ac7b:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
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
            nop
            nop
    }
}
