/* Original assembly of UpdateCrushVertices. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043db00
void C2_NAKED C2_HOOK_FASTCALL UpdateCrushVertices(tCar_spec* pCar, tU8* pField) {
    __asm {
            sub esp, 0x10
            push ebx
            mov ebx, ecx
            push ebp
            push esi
            mov eax, dword ptr [ebx + 0x18d4]
            push edi
            mov ebp, edx
            mov dword ptr [esp + 0x18], ebx
            mov cl, byte ptr [eax + 0x4b8]
            test cl, cl
            je L0043db9c
            mov ecx, dword ptr [ebx + 8]
            xor eax, eax
            mov al, byte ptr [ebp]
            inc ebp
            mov esi, dword ptr [ecx + 0x20]
            mov dword ptr [esp + 0x10], eax
            test esi, esi
            je L0043dc8a
    L0043db37:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            jle L0043dc8a
            mov eax, dword ptr [esi]
            cmp eax, 1
            je L0043db4f
            cmp eax, 3
            jne L0043db90
    L0043db4f:
            xor edx, edx
            xor edi, edi
            mov dl, byte ptr [ebp]
            inc ebp
            mov eax, edx
            mov dword ptr [esi + 0x38], edx
            test eax, eax
            jle L0043db8c
            xor ebx, ebx
    L0043db62:
            mov eax, dword ptr [esi + 0x44]
            mov ecx, ebx
            push 0x40200000
            push 0xc0200000
            mov edx, ebp
            add ecx, eax
            call ExpandVector3
            mov eax, dword ptr [esi + 0x38]
            add ebp, 6
            inc edi
            add ebx, 0xc
            cmp edi, eax
            jl L0043db62
            mov ebx, dword ptr [esp + 0x18]
    L0043db8c:
            dec dword ptr [esp + 0x10]
    L0043db90:
            mov esi, dword ptr [esi + 0x34]
            test esi, esi
            jne L0043db37
            jmp L0043dc8a
    L0043db9c:
            mov ecx, dword ptr [eax]
            inc ebp
            test ecx, ecx
            mov dword ptr [esp + 0x1c], 0
            jle L0043dc8a
            mov dword ptr [esp + 0x10], 0
    L0043dbb7:
            mov esi, dword ptr [eax + 4]
            mov ecx, dword ptr [esp + 0x10]
            add esi, ecx
            xor edi, edi
            mov dword ptr [esp + 0x14], edi
            cmp dword ptr [esi + 0xc], edi
            jle L0043dc5f
            xor ebx, ebx
    L0043dbd1:
            mov eax, dword ptr [esi + 0x18]
            push 0x40200000
            push 0xc0200000
            mov edx, ebp
            lea ecx, [edi + eax + 0x18]
            call ExpandVector3
            mov ecx, dword ptr [esi + 0x18]
            add ebp, 6
            add ebx, 0xc
            mov edx, dword ptr [edi + ecx + 0x18]
            lea eax, [edi + ecx]
            mov dword ptr [eax + 0xc], edx
            mov eax, dword ptr [esi + 0x18]
            add eax, edi
            mov ecx, dword ptr [eax + 0x1c]
            mov dword ptr [eax + 0x10], ecx
            mov edx, dword ptr [esi + 0x18]
            mov ecx, dword ptr [edi + edx + 0x20]
            lea eax, [edi + edx]
            add edi, 0x38
            mov dword ptr [eax + 0x14], ecx
            mov eax, dword ptr [esi]
            mov edx, dword ptr [esi + 0x18]
            mov ecx, dword ptr [eax + 0x44]
            mov edx, dword ptr [edi + edx - 0x2c]
            mov dword ptr [ecx + ebx - 0xc], edx
            mov ecx, dword ptr [esi]
            mov eax, dword ptr [esi + 0x18]
            mov edx, dword ptr [ecx + 0x44]
            mov eax, dword ptr [edi + eax - 0x28]
            mov dword ptr [edx + ebx - 8], eax
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [esi + 0x18]
            mov eax, dword ptr [edx + 0x44]
            mov ecx, dword ptr [edi + ecx - 0x24]
            mov dword ptr [eax + ebx - 4], ecx
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esi + 0xc]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L0043dbd1
            mov ebx, dword ptr [esp + 0x18]
    L0043dc5f:
            mov ecx, dword ptr [esi]
            call FillInShape
            mov eax, dword ptr [ebx + 0x18d4]
            mov ecx, dword ptr [esp + 0x1c]
            mov esi, dword ptr [esp + 0x10]
            inc ecx
            mov edx, dword ptr [eax]
            add esi, 0x1c
            cmp ecx, edx
            mov dword ptr [esp + 0x1c], ecx
            mov dword ptr [esp + 0x10], esi
            jl L0043dbb7
    L0043dc8a:
            mov ecx, dword ptr [ebx + 8]
            call UpdateCollisionObject
            mov ecx, ebx
            call GetCarOverallBoundsMinY
            mov edx, dword ptr [ebx + 8]
            pop edi
            pop esi
            fstp dword ptr [edx + 0x40]
            mov eax, dword ptr [ebx + 8]
            mov ecx, dword ptr [ebx + 0x18d4]
            pop ebp
            mov dx, word ptr [eax + 0x290]
            mov word ptr [ecx + 0x26], dx
            mov eax, dword ptr [ebx + 0x18d4]
            mov cx, word ptr [eax + 0x26]
            mov word ptr [eax + 0x24], cx
            mov edx, dword ptr [ebx + 0x18d4]
            pop ebx
            mov dword ptr [edx + 8], 0
            add esp, 0x10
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
