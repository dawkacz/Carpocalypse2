/* Original assembly of FUN_00435310. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00435310
void C2_NAKED C2_HOOK_FASTCALL FUN_00435310(tCar_spec* pCar, void* pTransform_context) {
    __asm {
            sub esp, 0x2c
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov dword ptr [esp + 0x10], edx
            xor ebx, ebx
            lea ebp, [edi + 0x12ec]
    L00435325:
            mov ecx, dword ptr [ebp + 0x18]
            test ecx, ecx
            jne L00435337
            mov ecx, dword ptr [ebp]
            test ecx, ecx
            je L004353e2
    L00435337:
            call ActorsGroove
            test eax, eax
            je L004353e2
            mov ecx, dword ptr [eax + 0x18]
            test ecx, ecx
            jne L004353e2
            mov ecx, dword ptr [eax + 0x38]
            lea esi, [eax + 0x38]
            mov eax, dword ptr [edi + 0x18d4]
            mov dword ptr [ebx + eax + 0x1ec], ecx
            mov edx, dword ptr [edi + 0x18d4]
            mov eax, dword ptr [esi + 4]
            mov dword ptr [ebx + edx + 0x1f0], eax
            mov ecx, dword ptr [edi + 0x18d4]
            mov edx, dword ptr [esi + 8]
            mov dword ptr [ebx + ecx + 0x1f4], edx
            mov edx, dword ptr [esp + 0x10]
            fld dword ptr [esi]
            fchs
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esi + 4]
            fchs
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esi + 8]
            fchs
            fstp dword ptr [esp + 0x2c]
            mov ecx, esi
            call FUN_00434f60
            mov eax, dword ptr [edi + 0x18d4]
            lea edx, [esp + 0x24]
            fld dword ptr [esi]
            mov ecx, dword ptr [ebx + eax + 0x1f0]
            mov dword ptr [esi + 4], ecx
            mov ecx, esi
            fadd dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fadd dword ptr [esi + 4]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fadd dword ptr [esi + 8]
            fstp dword ptr [esp + 0x2c]
            call PipeSingleVector3
    L004353e2:
            add ebx, 0xc
            add ebp, 4
            cmp ebx, 0x48
            jl L00435325
            mov eax, 0xfffff00c
            mov ecx, 0xffffedd8
            sub eax, edi
            sub ecx, edi
            lea esi, [edi + 0x1228]
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x1c], ecx
            mov dword ptr [esp + 0x14], 4
            jmp L0043541f
    L00435417:
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x1c]
    L0043541f:
            mov edx, dword ptr [edi + 0x18d4]
            mov ebx, dword ptr [esi - 4]
            lea ebp, [eax + esi]
            lea eax, [ecx + esi]
            lea ecx, [esi + 4]
            mov dword ptr [ebp + edx], ebx
            mov ebx, dword ptr [edi + 0x18d4]
            mov ebp, dword ptr [esi]
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [eax + ebx + 0x238], ebp
            mov ebx, dword ptr [edi + 0x18d4]
            mov ebp, dword ptr [ecx]
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [eax + ebx + 0x23c], ebp
            mov ebx, dword ptr [esp + 0x20]
            fld dword ptr [esi - 4]
            fld dword ptr [esi]
            fld dword ptr [ebx]
            fxch st(2)
            fmul qword ptr [gDOUBLE_00589a38]
            fxch st(1)
            fmul qword ptr [gDOUBLE_00589a38]
            fxch st(2)
            fmul qword ptr [gDOUBLE_00589a38]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            lea ecx, [esp + 0x30]
            fstp dword ptr [esp + 0x38]
            call FUN_00434f60
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x30]
            fmul qword ptr [gDOUBLE_00589af8]
            fld dword ptr [esp + 0x38]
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
            fstp dword ptr [ebx]
            dec eax
            mov dword ptr [esp + 0x14], eax
            jne L00435417
            push 0
            push 0
            push 0x3f800000
            push 0x3f800000
            push 0x3f800000
            mov ecx, edi
            call SetCarSuspGiveAndHeight
            mov edx, dword ptr [edi + 0x18d4]
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [eax + 0x34]
            fld dword ptr [ecx + 0x20]
            fcomp dword ptr [edx + 0x14c]
            fnstsw ax
            test ah, 0x40
            je L00435541
            xor eax, eax
            mov ax, word ptr [ecx + 0x3e]
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fmul qword ptr [gDOUBLE_00589b00]
            fcom dword ptr [gFLOAT_00589b08]
            fnstsw ax
            test ah, 1
            jne L00435535
            fsub dword ptr [gFLOAT_00589b0c]
    L00435535:
            fmul dword ptr [gFLOAT_00589b10]
            fstp dword ptr [edi + 0x1260]
    L00435541:
            mov ecx, edi
            call CalcGraphicalWheelStuff
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret
    }
}
