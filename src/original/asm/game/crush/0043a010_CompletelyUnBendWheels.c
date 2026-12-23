/* Original assembly of CompletelyUnBendWheels. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043a010
void C2_NAKED C2_HOOK_FASTCALL CompletelyUnBendWheels(tCar_spec* pCar_spec) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            xor edi, edi
            lea ebx, [esi + 0x12ec]
    L0043a021:
            mov ecx, dword ptr [ebx + 0x18]
            test ecx, ecx
            jne L0043a032
            mov ecx, dword ptr [ebx]
            test ecx, ecx
            je L0043a0ba
    L0043a032:
            call ActorsGroove
            test eax, eax
            je L0043a0ba
            mov ecx, dword ptr [eax + 0x18]
            test ecx, ecx
            jne L0043a0ba
            fld dword ptr [eax + 0x38]
            lea ecx, [eax + 0x38]
            mov eax, dword ptr [esi + 0x18d4]
            fchs
            fstp dword ptr [esp + 0x10]
            fld dword ptr [ecx + 4]
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [ecx + 8]
            fchs
            fstp dword ptr [esp + 0x18]
            mov eax, dword ptr [eax + edi + 0x1ec]
            lea edx, [esp + 0x10]
            mov dword ptr [ecx], eax
            mov eax, dword ptr [esi + 0x18d4]
            fld dword ptr [ecx]
            mov eax, dword ptr [eax + edi + 0x1f0]
            mov dword ptr [ecx + 4], eax
            mov eax, dword ptr [esi + 0x18d4]
            mov eax, dword ptr [eax + edi + 0x1f4]
            mov dword ptr [ecx + 8], eax
            fadd dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fadd dword ptr [ecx + 4]
            fstp dword ptr [esp + 0x14]
            fadd dword ptr [ecx + 8]
            fstp dword ptr [esp + 0x18]
            call PipeSingleVector3
    L0043a0ba:
            add edi, 0xc
            add ebx, 4
            cmp edi, 0x48
            jl L0043a021
            mov edx, 0xfffff00c
            mov edi, 0xffffedd8
            sub edx, esi
            lea eax, [esi + 0x1228]
            sub edi, esi
            mov ebx, 4
    L0043a0e2:
            mov ebp, dword ptr [esi + 0x18d4]
            lea ecx, [edx + eax]
            mov ecx, dword ptr [ecx + ebp]
            mov dword ptr [eax - 4], ecx
            mov ebp, dword ptr [esi + 0x18d4]
            lea ecx, [edi + eax]
            add eax, 0xc
            dec ebx
            mov ebp, dword ptr [ecx + ebp + 0x238]
            mov dword ptr [eax - 0xc], ebp
            mov ebp, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [ecx + ebp + 0x23c]
            mov dword ptr [eax - 8], ecx
            jne L0043a0e2
            push 0
            push 0
            push 0x3f800000
            push 0x3f800000
            push 0x3f800000
            mov ecx, esi
            call SetCarSuspGiveAndHeight
            mov dword ptr [esi + 0x1260], 0
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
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
    }
}
