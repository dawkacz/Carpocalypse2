/* Original assembly of InitPhysMasterCrushData. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042ad10
void C2_NAKED C2_HOOK_FASTCALL InitPhysMasterCrushData(tCar_spec* pCar_spec) {
    __asm {
            sub esp, 0x18
            push ebx
            push ebp
            mov ebp, dword ptr [ecx + 0x18d4]
            xor ebx, ebx
            push esi
            cmp ebp, ebx
            push edi
            mov dword ptr [esp + 0x14], ecx
            je L0042b0d8
            mov esi, dword ptr [ecx + 8]
            cmp esi, ebx
            mov dword ptr [esp + 0x18], esi
            je L0042b0d8
            xor eax, eax
            lea ecx, [esi + 0x30]
    L0042ad3f:
            fld dword ptr [ecx - 0xc]
            mov edi, dword ptr [ebp + eax + 0x2c]
            mov edx, eax
            fsub dword ptr [gUNK_00589a44]
            add edx, edi
            add ecx, 4
            fstp dword ptr [ebp + edx*4 + 0x44]
            fld dword ptr [ecx - 4]
            mov edx, dword ptr [ebp + eax + 0x30]
            fsub dword ptr [gUNK_00589a48]
            add edx, eax
            add eax, 8
            fstp dword ptr [ebp + edx*4 + 0x54]
            mov edx, dword ptr [ebp + eax + 0x24]
            inc edx
            mov dword ptr [ebp + eax + 0x24], edx
            mov edi, dword ptr [ebp + eax + 0x28]
            inc edi
            cmp eax, 0x18
            mov dword ptr [ebp + eax + 0x28], edi
            jl L0042ad3f
            mov dword ptr [ebp], ebx
            mov eax, dword ptr [esi + 0x20]
            cmp eax, ebx
            je L0042ad9c
    L0042ad8e:
            mov edx, dword ptr [ebp]
            inc edx
            mov dword ptr [ebp], edx
            mov eax, dword ptr [eax + 0x34]
            cmp eax, ebx
            jne L0042ad8e
    L0042ad9c:
            mov eax, dword ptr [ebp]
            push 0x8a
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            shl ecx, 2
            push ecx
            call BrMemAllocate
            mov dword ptr [ebp + 4], eax
            mov edi, dword ptr [esi + 0x20]
            add esp, 8
            cmp edi, ebx
            mov esi, eax
            je L0042af0e
    L0042adc7:
            mov eax, dword ptr [edi + 0x38]
            mov edx, 0x8a
            mov dword ptr [esi + 0xc], eax
            lea ecx, [eax + 8]
            mov dword ptr [esi + 0x10], ecx
            call AllocateShapePolyhedron
            mov dword ptr [esi], eax
            mov dword ptr [eax], 1
            mov edx, dword ptr [edi + 0x38]
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [eax + 0x38], edx
            mov ecx, dword ptr [edi + 0x38]
            cmp ecx, ebx
            jle L0042ae35
            xor edx, edx
    L0042adf8:
            mov ecx, dword ptr [edi + 0x44]
            mov ebx, dword ptr [eax + 0x44]
            mov ecx, dword ptr [edx + ecx]
            mov dword ptr [edx + ebx], ecx
            mov ecx, dword ptr [edi + 0x44]
            mov ebx, dword ptr [eax + 0x44]
            mov ecx, dword ptr [edx + ecx + 4]
            mov dword ptr [edx + ebx + 4], ecx
            mov ecx, dword ptr [edi + 0x44]
            mov ebx, dword ptr [eax + 0x44]
            mov ecx, dword ptr [edx + ecx + 8]
            mov dword ptr [edx + ebx + 8], ecx
            mov ecx, dword ptr [esp + 0x10]
            mov ebx, dword ptr [edi + 0x38]
            inc ecx
            add edx, 0xc
            cmp ecx, ebx
            mov dword ptr [esp + 0x10], ecx
            jl L0042adf8
            xor ebx, ebx
    L0042ae35:
            mov ecx, eax
            call FillInShape
            mov ecx, dword ptr [esi + 0x10]
            mov edx, 0x8a
            call AllocateShapePolyhedron
            mov dword ptr [esi + 4], eax
            mov eax, dword ptr [esi + 0x10]
            mov edx, eax
            push 0x8a
            shl edx, 3
            sub edx, eax
            shl edx, 3
            push edx
            call BrMemAllocate
            mov dword ptr [esi + 0x18], eax
            mov eax, dword ptr [esi + 0xc]
            add esp, 8
            cmp eax, ebx
            mov dword ptr [esp + 0x10], ebx
            jle L0042aefd
            xor eax, eax
            xor ecx, ecx
    L0042ae7d:
            mov edx, dword ptr [edi + 0x44]
            mov ebx, dword ptr [esi + 0x18]
            mov edx, dword ptr [ecx + edx]
            add ecx, 0xc
            mov dword ptr [eax + ebx], edx
            mov edx, dword ptr [edi + 0x44]
            mov ebx, dword ptr [esi + 0x18]
            mov edx, dword ptr [ecx + edx - 8]
            mov dword ptr [eax + ebx + 4], edx
            mov edx, dword ptr [edi + 0x44]
            mov ebx, dword ptr [esi + 0x18]
            mov edx, dword ptr [ecx + edx - 4]
            mov dword ptr [eax + ebx + 8], edx
            mov edx, dword ptr [esi + 0x18]
            add edx, eax
            mov ebx, dword ptr [edx]
            mov dword ptr [edx + 0xc], ebx
            mov edx, dword ptr [esi + 0x18]
            add edx, eax
            mov ebx, dword ptr [edx + 4]
            mov dword ptr [edx + 0x10], ebx
            mov edx, dword ptr [esi + 0x18]
            add edx, eax
            mov ebx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x14], ebx
            mov edx, dword ptr [esi + 0x18]
            add edx, eax
            mov ebx, dword ptr [edx]
            mov dword ptr [edx + 0x18], ebx
            mov edx, dword ptr [esi + 0x18]
            add edx, eax
            mov ebx, dword ptr [edx + 4]
            mov dword ptr [edx + 0x1c], ebx
            mov edx, dword ptr [esi + 0x18]
            add edx, eax
            add eax, 0x38
            mov ebx, dword ptr [edx + 8]
            mov dword ptr [edx + 0x20], ebx
            mov edx, dword ptr [esp + 0x10]
            mov ebx, dword ptr [esi + 0xc]
            inc edx
            cmp edx, ebx
            mov dword ptr [esp + 0x10], edx
            jl L0042ae7d
            xor ebx, ebx
    L0042aefd:
            mov dword ptr [esi + 8], ebx
            mov edi, dword ptr [edi + 0x34]
            add esi, 0x1c
            cmp edi, ebx
            jne L0042adc7
    L0042af0e:
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [ebp + 4]
            mov ecx, dword ptr [eax + 0x20]
            mov dword ptr [ebp + 0xc], ecx
            mov ecx, dword ptr [edx]
            mov dword ptr [eax + 0x20], ecx
            mov eax, dword ptr [ebp]
            xor edx, edx
            dec eax
            test eax, eax
            jle L0042af45
            xor eax, eax
    L0042af2c:
            mov ecx, dword ptr [ebp + 4]
            inc edx
            mov esi, dword ptr [eax + ecx]
            mov ecx, dword ptr [eax + ecx + 0x1c]
            add eax, 0x1c
            mov dword ptr [esi + 0x34], ecx
            mov ecx, dword ptr [ebp]
            dec ecx
            cmp edx, ecx
            jl L0042af2c
    L0042af45:
            mov eax, dword ptr [ebp]
            mov edi, dword ptr [esp + 0x14]
            mov edx, eax
            shl edx, 3
            sub edx, eax
            mov eax, dword ptr [ebp + 4]
            mov ecx, dword ptr [eax + edx*4 - 0x1c]
            mov edx, edi
            mov dword ptr [ecx + 0x34], ebx
            mov ecx, ebp
            mov dword ptr [ebp + 8], ebx
            call SetUpShapeLimitingStuff
            cmp dword ptr [gNet_mode], ebx
            je L0042afc9
            mov word ptr [ebp + 0x24], bx
            mov word ptr [ebp + 0x26], bx
            cmp dword ptr [gNet_mode], 2
            jne L0042afc9
            push 0x8a
            push 0x60
            call BrMemAllocate
            mov dword ptr [ebp + 0x20], eax
            mov ecx, dword ptr [gNumber_of_net_players]
            mov eax, 1
            add esp, 8
            cmp ecx, eax
            jle L0042afc9
            mov ecx, offset gNet_players+0xf8
    L0042afa8:
            mov edx, dword ptr [ebp + 0x20]
            mov esi, dword ptr [ecx]
            add ecx, 0xd4
            mov dword ptr [edx + eax*8 - 8], esi
            mov edx, dword ptr [ebp + 0x20]
            mov byte ptr [edx + eax*8 - 4], bl
            mov edx, dword ptr [gNumber_of_net_players]
            inc eax
            cmp eax, edx
            jl L0042afa8
    L0042afc9:
            lea esi, [ebp + 0x564]
            add edi, 0x1228
            mov dword ptr [esp + 0x10], 4
    L0042afdd:
            push 0x8a
            mov edx, 1
            mov ecx, 2
            call AllocateWireFrameCollisionShape
            mov dword ptr [esi], eax
            mov eax, dword ptr [eax + 0x40]
            fld dword ptr [edi - 4]
            fmul dword ptr [gMatchFloat_00589a4c]
            _emit 0xd9
        _emit 0x07
            fmul dword ptr [gMatchFloat_00589a4c]
            fst dword ptr [esp + 0x20]
            fld dword ptr [edi + 4]
            fmul dword ptr [gMatchFloat_00589a4c]
            fstp dword ptr [esp + 0x24]
            fld st(1)
            _emit 0xd9
        _emit 0x18
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0x40]
            fstp dword ptr [edx + 4]
            mov eax, dword ptr [esi]
            mov edx, dword ptr [esp + 0x24]
            mov ecx, dword ptr [eax + 0x40]
            mov dword ptr [ecx + 8], edx
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0x40]
            fstp dword ptr [ecx + 0xc]
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [esp + 0x20]
            mov eax, dword ptr [edx + 0x40]
            mov dword ptr [eax + 0x10], ecx
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [esp + 0x24]
            mov eax, dword ptr [edx + 0x40]
            mov dword ptr [eax + 0x14], ecx
            mov edx, dword ptr [esi]
            mov eax, dword ptr [edx + 0x40]
            mov dword ptr [eax + 0x10], ebx
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0x44]
            mov byte ptr [edx], bl
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0x44]
            mov byte ptr [ecx + 1], 1
            mov ecx, dword ptr [esi]
            call FillInShape
            mov eax, dword ptr [esp + 0x10]
            add esi, 4
            add edi, 0xc
            dec eax
            mov dword ptr [esp + 0x10], eax
            jne L0042afdd
            mov edx, dword ptr [ebp + 0x4cc]
            mov esi, dword ptr [esp + 0x14]
            mov dword ptr [edx + 0x60], esi
            mov dword ptr [ebp + 0x574], ebx
            movsx eax, byte ptr [esi + 0xcc]
            push eax
            call tolower
            add esp, 4
            cmp eax, ebx
            je L0042b0d8
            add esi, 0xcd
    L0042b0b1:
            mov ecx, dword ptr [ebp + 0x574]
            lea edx, [eax + ecx*2]
            and edx, 0xffff
            inc esi
            mov dword ptr [ebp + 0x574], edx
            movsx eax, byte ptr [esi - 1]
            push eax
            call tolower
            add esp, 4
            cmp eax, ebx
            jne L0042b0b1
    L0042b0d8:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret
    }
}
