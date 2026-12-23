/* Original assembly of WorkerCrush. replay_workers.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043bd70
void C2_NAKED C2_HOOK_FASTCALL WorkerCrush(br_model* pModel, void* pField_0x8, void* pField_0xe) {
    __asm {
            sub esp, 0x18
            push ebx
            push ebp
            push esi
            push edi
            mov esi, ecx
            push 0x3f800000
            push 0xbf800000
            lea ecx, [esp + 0x18]
            call ExpandVector3
            xor ebx, ebx
            cmp word ptr [esi + 0x10], bx
            jbe L0043be0b
            mov ebp, dword ptr [esp + 0x2c]
            xor edi, edi
    L0043bd9a:
            mov cx, word ptr [ebp]
            test cx, cx
            je L0043bdfa
            push 0x41200000
            push 0
            call DRU16ToScalar
            mov eax, dword ptr [esi + 8]
            fld st(0)
            fmul dword ptr [esp + 0x10]
            fld st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fadd dword ptr [eax + edi]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fstp dword ptr [eax + edi]
            add eax, edi
            mov ecx, dword ptr [esi + 8]
            fxch st(1)
            fadd dword ptr [ecx + edi + 4]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            lea eax, [ecx + edi + 4]
            fxch st(1)
            _emit 0xd9
        _emit 0x18
            mov edx, dword ptr [esi + 8]
            fadd dword ptr [edx + edi + 8]
            lea eax, [edx + edi + 8]
            _emit 0xd9
        _emit 0x18
    L0043bdfa:
            xor eax, eax
            inc ebx
            mov ax, word ptr [esi + 0x10]
            add ebp, 2
            add edi, 0x28
            cmp ebx, eax
            jl L0043bd9a
    L0043be0b:
            mov ax, word ptr [esi + 0x20]
            test al, 0x20
            je L0043be2a
            mov ecx, dword ptr [esi + 0x28]
            test ecx, ecx
            je L0043be2a
            mov dword ptr [ecx], 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret 4
    L0043be2a:
            or al, 0x20
            mov dword ptr [esi + 0x24], 0x431590
            mov word ptr [esi + 0x20], ax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret 4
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
            nop
    }
}
