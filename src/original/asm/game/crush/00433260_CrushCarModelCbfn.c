/* Original assembly of CrushCarModelCbfn. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00433260
intptr_t C2_NAKED C2_HOOK_FASTCALL CrushCarModelCbfn(br_actor* pActor, br_matrix34* pMat, void* pContext) {
    __asm {
            mov al, byte ptr [ecx + 0x12]
            sub esp, 0x44
            cmp al, 1
            push ebx
            push ebp
            push esi
            push edi
            mov ebp, edx
            jne L00433342
            mov eax, dword ptr [ecx + 0x60]
            test eax, eax
            mov dword ptr [esp + 0x14], eax
            je L00433342
            mov eax, dword ptr [eax + 8]
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            je L00433342
            mov esi, dword ptr [esp + 0x58]
            xor ebx, ebx
            mov eax, dword ptr [esi + 4]
            cmp dword ptr [eax], 0
            jle L004332bb
            xor edi, edi
    L004332a2:
            push ebp
            lea edx, [edi + eax + 4]
            lea ecx, [esp + edi + 0x28]
            call DrMatrix34ApplyLPInverse
            mov eax, dword ptr [esi + 4]
            inc ebx
            add edi, 0xc
            cmp ebx, dword ptr [eax]
            jl L004332a2
    L004332bb:
            mov eax, dword ptr [esi + 4]
            push ebp
            add eax, 0x44
            lea ecx, [esp + 0x1c]
            push eax
            push ecx
            call BrMatrix34TApplyV
            mov edx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esi]
            fld dword ptr [esi + 8]
            fmul dword ptr [edx + 0x28]
            add esp, 0xc
            xor edi, edi
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            mov ecx, dword ptr [eax + 0xe14]
            test ecx, ecx
            jle L00433342
            mov ebx, dword ptr [esp + 0x14]
    L00433312:
            mov eax, dword ptr [eax + 0x18d4]
            lea ecx, [esp + 0x18]
            add eax, 0x11c
            lea edx, [esp + 0x24]
            push eax
            mov eax, dword ptr [esi + 4]
            push ecx
            mov ecx, dword ptr [ebx]
            push edx
            mov edx, dword ptr [eax]
            call SimpleCrushModel
            mov eax, dword ptr [esi]
            inc edi
            add ebx, 4
            cmp edi, dword ptr [eax + 0xe14]
            jl L00433312
    L00433342:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x44
            ret 4
            nop
            nop
    }
}
