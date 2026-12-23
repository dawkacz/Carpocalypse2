/* Original assembly of SmoothCarCrushShapePoints. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043b740
void C2_NAKED C2_HOOK_FASTCALL SmoothCarCrushShapePoints(tCar_spec* pCar, float pStep) {
    __asm {
            sub esp, 0x10
            mov eax, dword ptr [ecx + 0x18d4]
            push ebp
            xor ebp, ebp
            mov dword ptr [esp + 0x10], ecx
            mov edx, dword ptr [eax]
            mov dword ptr [esp + 0xc], ebp
            cmp edx, ebp
            jle L0043b827
            push edi
            push esi
            push ebx
            mov dword ptr [esp + 0x10], ebp
    L0043b765:
            mov edi, dword ptr [eax + 4]
            mov edx, dword ptr [esp + 0x10]
            add edi, edx
            mov dword ptr [esp + 0x14], ebp
            cmp dword ptr [edi + 0xc], ebp
            jle L0043b800
    L0043b77b:
            mov eax, dword ptr [edi + 0x18]
            mov ebx, 3
            lea esi, [eax + ebp]
            lea ecx, [esi + 0x18]
            mov edx, ecx
            sub esi, ecx
    L0043b78d:
            _emit 0xd9
        _emit 0x02
            fcomp dword ptr [esi + edx]
            _emit 0xd9
        _emit 0x02
            fnstsw ax
            test ah, 0x41
            jne L0043b7ad
            fsub dword ptr [esp + 0x24]
            _emit 0xd9
        _emit 0x12
            fcomp dword ptr [esi + edx]
            fnstsw ax
            test ah, 1
            je L0043b7ce
            jmp L0043b7c9
    L0043b7ad:
            fcomp dword ptr [esi + edx]
            fnstsw ax
            test ah, 1
            je L0043b7ce
            _emit 0xd9
        _emit 0x02
            fadd dword ptr [esp + 0x24]
            _emit 0xd9
        _emit 0x12
            fcomp dword ptr [esi + edx]
            fnstsw ax
            test ah, 0x41
            jne L0043b7ce
    L0043b7c9:
            mov eax, dword ptr [esi + edx]
            mov dword ptr [edx], eax
    L0043b7ce:
            add edx, 4
            dec ebx
            jne L0043b78d
            call DRVector3TestForNan
            test eax, eax
            je L0043b7e7
            mov ecx, 0x58fbcc
            call PDEnterDebugger
    L0043b7e7:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [edi + 0xc]
            inc eax
            add ebp, 0x38
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L0043b77b
            mov ecx, dword ptr [esp + 0x1c]
            xor ebp, ebp
    L0043b800:
            mov eax, dword ptr [ecx + 0x18d4]
            mov edx, dword ptr [esp + 0x18]
            mov edi, dword ptr [esp + 0x10]
            inc edx
            mov esi, dword ptr [eax]
            add edi, 0x1c
            cmp edx, esi
            mov dword ptr [esp + 0x18], edx
            mov dword ptr [esp + 0x10], edi
            jl L0043b765
            pop ebx
            pop esi
            pop edi
    L0043b827:
            mov ecx, dword ptr [ecx + 0x18d4]
            pop ebp
            mov dword ptr [ecx + 8], 3
            add esp, 0x10
            ret 4
            nop
            nop
            nop
            nop
            nop
    }
}
