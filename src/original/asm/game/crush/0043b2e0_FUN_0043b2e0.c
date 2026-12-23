/* Original assembly of FUN_0043b2e0. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043b2e0
intptr_t C2_NAKED C2_HOOK_CDECL FUN_0043b2e0(br_actor* pActor, tCrush_displacement_context* pContext) {
    __asm {
            mov eax, dword ptr [esp + 4]
            sub esp, 0x18
            mov edx, dword ptr [eax + 0x60]
            push ebx
            push ebp
            push esi
            test edx, edx
            push edi
            je L0043b3e8
            mov eax, dword ptr [edx + 8]
            test eax, eax
            je L0043b3e8
            mov cl, byte ptr [eax + 0x2c]
            test cl, cl
            je L0043b3e8
            mov ecx, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x14], 0
            mov eax, dword ptr [ecx]
            mov esi, dword ptr [eax + 0xe14]
            test esi, esi
            jle L0043b3e8
            mov dword ptr [esp + 0x2c], edx
    L0043b32c:
            mov eax, dword ptr [esp + 0x2c]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [esp + 0x18], edx
            mov esi, dword ptr [eax]
            test esi, esi
            je L0043b3c4
            mov eax, dword ptr [esi + 0x28]
            test eax, eax
            je L0043b3c4
            mov eax, dword ptr [eax + 4]
            test eax, eax
            je L0043b3c4
            fld dword ptr [gCrushZero]
            xor ebp, ebp
            cmp word ptr [esi + 0x10], bp
            fst dword ptr [esp + 0x10]
            jbe L0043b3c0
            fstp st(0)
            xor ebx, ebx
            mov edi, eax
            jmp L0043b36b
    L0043b369:
            fstp st(0)
    L0043b36b:
            push 0x41200000
            push 0xc1200000
            mov edx, edi
            lea ecx, [esp + 0x24]
            call ExpandVector3
            mov eax, dword ptr [esi + 8]
            lea ecx, [esp + 0x1c]
            fld dword ptr [esp + 0x10]
            add eax, ebx
            mov edx, 3
    L0043b392:
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x20
            add ecx, 4
            add eax, 4
            dec edx
            fabs
            faddp st(1), st(0)
            jne L0043b392
            fst dword ptr [esp + 0x10]
            xor ecx, ecx
            inc ebp
            mov cx, word ptr [esi + 0x10]
            add edi, 0xa
            add ebx, 0x28
            cmp ebp, ecx
            jl L0043b369
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x30]
    L0043b3c0:
            _emit 0xd8
        _emit 0x02
            _emit 0xd9
        _emit 0x1a
    L0043b3c4:
            mov edx, dword ptr [ecx]
            mov eax, dword ptr [esp + 0x14]
            mov edi, dword ptr [esp + 0x2c]
            inc eax
            mov esi, dword ptr [edx + 0xe14]
            add edi, 4
            cmp eax, esi
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x2c], edi
            jl L0043b32c
    L0043b3e8:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x18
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
            nop
    }
}
