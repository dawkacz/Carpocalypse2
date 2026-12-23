/* Original assembly of FUN_0043c240. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043c240
void C2_NAKED C2_HOOK_FASTCALL FUN_0043c240(tCar_spec* pCar_spec, float* pPlane) {
    __asm {
            sub esp, 0x20
            fld dword ptr [edx]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 0xc]
            fxch st(3)
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            lea ebx, [esp + 0x20]
            mov eax, dword ptr [esi + 0xe0c]
            mov edi, dword ptr [esi + 0x18d4]
            push 0
            push ebx
            mov ecx, dword ptr [eax + 0x60]
            lea ebp, [edi + 0x4c4]
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x18], ecx
            mov edx, ebp
            fstp dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x1c], edi
            mov dword ptr [esp + 0x20], ebp
            fstp dword ptr [esp + 0x34]
            fld dword ptr [eax + 0x54]
            fld dword ptr [eax + 0x50]
            fld dword ptr [eax + 0x58]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsubr dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x34]
            mov eax, dword ptr [edi + 0x4d0]
            mov ecx, dword ptr [ecx]
            add eax, 0x18
            push eax
            call FUN_0042f5d0
            mov eax, dword ptr [esi + 0xe14]
            mov ebx, 1
            cmp eax, ebx
            jle L0043c319
            mov ecx, dword ptr [esp + 0x10]
            mov eax, ecx
            lea edi, [ecx + 4]
            sub ebp, eax
    L0043c2e8:
            mov ecx, dword ptr [edi]
            test ecx, ecx
            je L0043c303
            lea edx, [esp + 0x20]
            push 1
            lea eax, [esp + 0x20]
            push edx
            push eax
            lea edx, [ebp + edi]
            call FUN_0042f5d0
    L0043c303:
            mov eax, dword ptr [esi + 0xe14]
            inc ebx
            add edi, 4
            cmp ebx, eax
            jl L0043c2e8
            mov ebp, dword ptr [esp + 0x18]
            mov edi, dword ptr [esp + 0x14]
    L0043c319:
            mov eax, dword ptr [esi + 0xe14]
            xor edx, edx
            test eax, eax
            jle L0043c349
            mov ecx, dword ptr [esp + 0x10]
            mov eax, ebp
            sub ecx, ebp
    L0043c32d:
            mov ebx, dword ptr [eax]
            mov edi, dword ptr [ecx + eax]
            mov dword ptr [ecx + eax], ebx
            mov dword ptr [eax], edi
            mov edi, dword ptr [esi + 0xe14]
            inc edx
            add eax, 4
            cmp edx, edi
            jl L0043c32d
            mov edi, dword ptr [esp + 0x14]
    L0043c349:
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esi + 0xe0c]
            push esi
            mov eax, dword ptr [edx]
            mov edx, offset MakeCarModelsMaterialsDoubleSided
            mov dword ptr [ecx + 0x18], eax
            mov ecx, dword ptr [esi + 0xe0c]
            call DRActorEnumRecurse
            mov ecx, dword ptr [edi + 0x4d0]
            mov esi, dword ptr [ecx + 0x18]
            test esi, esi
            je L0043c3c7
            mov eax, dword ptr [esi + 0x4c]
            xor ebx, ebx
            cmp word ptr [eax + 8], bx
            jbe L0043c3c7
            xor edi, edi
    L0043c383:
            mov edx, dword ptr [eax + 0x18]
            xor eax, eax
            mov ecx, dword ptr [edx + edi + 0xc]
            mov ax, word ptr [ecx]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [esi + 0xc]
            mov eax, dword ptr [eax + edx*8 + 8]
            test eax, eax
            je L0043c3b6
            mov ecx, dword ptr [eax + 0x20]
            test ch, 0x10
            jne L0043c3b6
            or ch, 0x10
            push 2
            push eax
            mov dword ptr [eax + 0x20], ecx
            call BrMaterialUpdate
            add esp, 8
    L0043c3b6:
            mov eax, dword ptr [esi + 0x4c]
            xor ecx, ecx
            inc ebx
            add edi, 0x24
            mov cx, word ptr [eax + 8]
            cmp ebx, ecx
            jl L0043c383
    L0043c3c7:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret
            nop
    }
}
