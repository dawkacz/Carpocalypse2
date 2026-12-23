/* Original assembly of ForEveryCarVertex. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004fe9c0
void C2_NAKED C2_HOOK_FASTCALL ForEveryCarVertex(tCar_spec* pCar_spec, tCar_vertex_cbfn* pCallback, int pUnknown) {
    __asm {
            sub esp, 0x14
            push ebx
            mov ebx, dword ptr [ecx + 0xe28]
            push ebp
            push esi
            push edi
            mov dword ptr [esp + 0x14], edx
            mov edx, dword ptr [ecx + 0x18d4]
            xor edi, edi
            cmp ebx, edi
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x18], edx
            mov dword ptr [esp + 0x1c], edi
            je L004fea4a
            mov eax, dword ptr [ebx + 0x4c]
            xor ebp, ebp
            cmp word ptr [eax + 8], di
            jbe L004fea4a
    L004fe9f4:
            mov eax, dword ptr [eax + 0x18]
            xor esi, esi
            cmp word ptr [edi + eax + 0x1e], si
            jbe L004fea31
    L004fea00:
            mov ecx, dword ptr [edi + eax + 0x18]
            xor eax, eax
            mov ax, word ptr [ecx + esi*2]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [ebx + 8]
            lea ecx, [eax + edx*8]
            test ecx, ecx
            je L004fea1f
            call dword ptr [esp + 0x14]
            or dword ptr [esp + 0x1c], eax
    L004fea1f:
            mov ecx, dword ptr [ebx + 0x4c]
            xor edx, edx
            inc esi
            mov eax, dword ptr [ecx + 0x18]
            mov dx, word ptr [edi + eax + 0x1e]
            cmp esi, edx
            jl L004fea00
    L004fea31:
            mov eax, dword ptr [ebx + 0x4c]
            xor ecx, ecx
            inc ebp
            add edi, 0x24
            mov cx, word ptr [eax + 8]
            cmp ebp, ecx
            jl L004fe9f4
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x18]
    L004fea4a:
            mov eax, dword ptr [ecx + 0xe0c]
            xor edi, edi
            mov dword ptr [esp + 0x1c], edi
            mov ecx, dword ptr [eax + 0x60]
            mov ebx, dword ptr [ecx + 4]
            cmp ebx, edi
            je L004feabd
            mov eax, dword ptr [ebx + 0x4c]
            xor ebp, ebp
            cmp word ptr [eax + 8], di
            jbe L004feabd
    L004fea6b:
            mov eax, dword ptr [eax + 0x18]
            xor esi, esi
            cmp word ptr [edi + eax + 0x1e], si
            jbe L004feaa8
    L004fea77:
            mov edx, dword ptr [edi + eax + 0x18]
            mov ecx, dword ptr [ebx + 8]
            xor eax, eax
            mov ax, word ptr [edx + esi*2]
            lea eax, [eax + eax*4]
            lea ecx, [ecx + eax*8]
            test ecx, ecx
            je L004fea96
            call dword ptr [esp + 0x14]
            or dword ptr [esp + 0x1c], eax
    L004fea96:
            mov edx, dword ptr [ebx + 0x4c]
            xor ecx, ecx
            inc esi
            mov eax, dword ptr [edx + 0x18]
            mov cx, word ptr [edi + eax + 0x1e]
            cmp esi, ecx
            jl L004fea77
    L004feaa8:
            mov eax, dword ptr [ebx + 0x4c]
            xor edx, edx
            inc ebp
            add edi, 0x24
            mov dx, word ptr [eax + 8]
            cmp ebp, edx
            jl L004fea6b
            mov edx, dword ptr [esp + 0x18]
    L004feabd:
            mov eax, dword ptr [edx + 0x270]
            mov dword ptr [esp + 0x10], 0
            test eax, eax
            jle L004feb6f
            lea eax, [edx + 0x274]
            mov dword ptr [esp + 0x1c], eax
    L004feadd:
            mov ecx, dword ptr [esp + 0x1c]
            xor edi, edi
            mov dword ptr [esp + 0x20], edi
            mov eax, dword ptr [ecx]
            mov ebx, dword ptr [eax + 0x18]
            cmp ebx, edi
            je L004feb4d
            mov eax, dword ptr [ebx + 0x4c]
            xor ebp, ebp
            cmp word ptr [eax + 8], di
            jbe L004feb4d
    L004feafb:
            mov eax, dword ptr [eax + 0x18]
            xor esi, esi
            cmp word ptr [edi + eax + 0x1e], si
            jbe L004feb38
    L004feb07:
            mov ecx, dword ptr [edi + eax + 0x18]
            xor eax, eax
            mov ax, word ptr [ecx + esi*2]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [ebx + 8]
            lea ecx, [eax + edx*8]
            test ecx, ecx
            je L004feb26
            call dword ptr [esp + 0x14]
            or dword ptr [esp + 0x20], eax
    L004feb26:
            mov ecx, dword ptr [ebx + 0x4c]
            xor edx, edx
            inc esi
            mov eax, dword ptr [ecx + 0x18]
            mov dx, word ptr [edi + eax + 0x1e]
            cmp esi, edx
            jl L004feb07
    L004feb38:
            mov eax, dword ptr [ebx + 0x4c]
            xor ecx, ecx
            inc ebp
            add edi, 0x24
            mov cx, word ptr [eax + 8]
            cmp ebp, ecx
            jl L004feafb
            mov edx, dword ptr [esp + 0x18]
    L004feb4d:
            mov eax, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [edx + 0x270]
            inc eax
            add esi, 0x14
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x1c], esi
            jl L004feadd
    L004feb6f:
            mov eax, dword ptr [edx + 0x2b0]
            mov dword ptr [esp + 0x10], 0
            test eax, eax
            jle L004fec21
            lea eax, [edx + 0x2b4]
            mov dword ptr [esp + 0x1c], eax
    L004feb8f:
            mov ecx, dword ptr [esp + 0x1c]
            xor edi, edi
            mov dword ptr [esp + 0x20], edi
            mov eax, dword ptr [ecx]
            mov ebx, dword ptr [eax + 0x18]
            cmp ebx, edi
            je L004febff
            mov eax, dword ptr [ebx + 0x4c]
            xor ebp, ebp
            cmp word ptr [eax + 8], di
            jbe L004febff
    L004febad:
            mov eax, dword ptr [eax + 0x18]
            xor esi, esi
            cmp word ptr [edi + eax + 0x1e], si
            jbe L004febea
    L004febb9:
            mov ecx, dword ptr [edi + eax + 0x18]
            xor eax, eax
            mov ax, word ptr [ecx + esi*2]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [ebx + 8]
            lea ecx, [eax + edx*8]
            test ecx, ecx
            je L004febd8
            call dword ptr [esp + 0x14]
            or dword ptr [esp + 0x20], eax
    L004febd8:
            mov ecx, dword ptr [ebx + 0x4c]
            xor edx, edx
            inc esi
            mov eax, dword ptr [ecx + 0x18]
            mov dx, word ptr [edi + eax + 0x1e]
            cmp esi, edx
            jl L004febb9
    L004febea:
            mov eax, dword ptr [ebx + 0x4c]
            xor ecx, ecx
            inc ebp
            add edi, 0x24
            mov cx, word ptr [eax + 8]
            cmp ebp, ecx
            jl L004febad
            mov edx, dword ptr [esp + 0x18]
    L004febff:
            mov eax, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [edx + 0x2b0]
            inc eax
            add esi, 0x14
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x1c], esi
            jl L004feb8f
    L004fec21:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 4
            nop
            nop
            nop
            nop
            nop
    }
}
