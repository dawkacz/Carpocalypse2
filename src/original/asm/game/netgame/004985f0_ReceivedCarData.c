/* Original assembly of ReceivedCarData. netgame.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004985f0
void C2_NAKED C2_HOOK_FASTCALL ReceivedCarData(tNet_message_chunk_car_data* pContents) {
    __asm {
            push ecx
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            xor ebx, ebx
            mov ecx, dword ptr [gNumber_of_net_players]
            xor esi, esi
            xor ebp, ebp
            cmp ecx, ebx
            jle L00498631
            mov edx, dword ptr [edi + 4]
            mov eax, offset gNet_players+0x24
    L0049860f:
            cmp dword ptr [eax], edx
            je L0049861f
            inc ebp
            add eax, 0xd4
            cmp ebp, ecx
            jl L0049860f
            jmp L00498631
    L0049861f:
            lea eax, [ebp + ebp*2]
            lea eax, [eax + eax*8]
            shl eax, 1
            sub eax, ebp
            mov esi, dword ptr [eax*4 + gNet_players+0xc8]
    L00498631:
            cmp esi, ebx
            je L00498a9d
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [edi + 8]
            mov ecx, dword ptr [eax + 0x268]
            cmp ecx, edx
            ja L00498a9d
            cmp dword ptr [esi + 4], ebx
            je L004986c8
            mov ecx, esi
            call EnableCar
            mov edx, dword ptr [esi + 8]
            lea ecx, [edi + 0x34]
            push 2
            call SelectCrushNetwork
            mov edx, dword ptr [gFace_num__car]
            mov eax, dword ptr [esi + 8]
            add edx, -2
            mov word ptr [eax + 0x178], dx
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [edi + 8]
            mov dword ptr [ecx + 0x268], edx
            mov eax, dword ptr [esi + 8]
            mov byte ptr [eax + 0x261], 0xff
            xor eax, eax
    L00498691:
            mov ecx, dword ptr [esi + 8]
            mov dl, byte ptr [eax + edi + 0xc]
            mov byte ptr [eax + ecx + 0x26c], dl
            inc eax
            cmp eax, 4
            jl L00498691
            xor eax, eax
    L004986a7:
            mov ecx, dword ptr [esi + 8]
            mov dl, byte ptr [eax + edi + 0x20]
            mov byte ptr [eax + ecx + 0x280], dl
            inc eax
            cmp eax, 0xc
            jl L004986a7
            mov ecx, esi
            call DisableCar
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L004986c8:
            mov ecx, dword ptr [gNet_mode]
            cmp ecx, 2
            jne L0049880f
            cmp ebp, dword ptr [gThis_net_player_index]
            je L00498a9d
            mov ecx, dword ptr [edi + 0x14]
            mov edx, dword ptr [eax + 0x49c]
            cmp edx, ecx
            ja L0049875a
            mov edx, edi
            mov ecx, esi
            call FUN_00498ab0
            mov eax, dword ptr [esi + 0x18d4]
            mov cx, word ptr [edi + 0x30]
            cmp cx, word ptr [eax + 0x24]
            je L0049879e
            mov ecx, dword ptr [eax + 0x20]
            call SetAllShapeStatusFlags
            mov edx, dword ptr [esi + 0x18d4]
            mov ebp, dword ptr [edi + 4]
            mov edx, dword ptr [edx + 0x20]
            cmp edx, ebx
            je L0049874a
            xor eax, eax
            mov ecx, edx
    L00498729:
            cmp dword ptr [ecx], ebp
            je L00498746
            inc eax
            add ecx, 8
            cmp eax, 0xc
            jl L00498729
            mov eax, dword ptr [esi + 0x18d4]
            mov cx, word ptr [edi + 0x30]
            mov word ptr [eax + 0x26], cx
            jmp L0049879e
    L00498746:
            mov byte ptr [edx + eax*8 + 4], bl
    L0049874a:
            mov eax, dword ptr [esi + 0x18d4]
            mov cx, word ptr [edi + 0x30]
            mov word ptr [eax + 0x26], cx
            jmp L0049879e
    L0049875a:
            cmp ecx, ebx
            jne L0049876d
            mov dword ptr [eax + 0x274], ebx
            mov edx, dword ptr [esi + 8]
            mov byte ptr [edx + 0x261], bl
    L0049876d:
            mov eax, dword ptr [esi + 0x18d4]
            mov cx, word ptr [edi + 0x30]
            cmp cx, word ptr [eax + 0x24]
            jne L0049879e
            mov edx, dword ptr [eax + 0x20]
            mov ebp, dword ptr [edi + 4]
            cmp edx, ebx
            je L0049879e
            xor eax, eax
            mov ecx, edx
    L0049878b:
            cmp dword ptr [ecx], ebp
            je L0049879a
            inc eax
            add ecx, 8
            cmp eax, 0xc
            jl L0049878b
            jmp L0049879e
    L0049879a:
            mov byte ptr [edx + eax*8 + 4], bl
    L0049879e:
            xor edx, edx
            xor eax, eax
            mov dl, byte ptr [edi + 0x2c]
            xor ecx, ecx
            mov dword ptr [esi + 0x18a8], edx
            mov al, byte ptr [edi + 0x2d]
            mov dword ptr [esi + 0x18ac], eax
            mov cl, byte ptr [edi + 0x2e]
            mov dword ptr [esi + 0x18b0], ecx
            mov edx, dword ptr [edi + 0x10]
            mov dword ptr [esi + 0x12d0], edx
            mov eax, dword ptr [edi + 0x10]
            shl eax, 0x18
            mov ecx, 0xffffffff
            js L004987e0
            sar eax, 0xf
            mov dword ptr [esi + 0x12dc], eax
            jmp L004987e6
    L004987e0:
            mov dword ptr [esi + 0x12dc], ecx
    L004987e6:
            mov edi, dword ptr [edi + 0x10]
            and edi, 0xffffff00
            shl edi, 0x10
            js L00498803
            sar edi, 0xf
            mov dword ptr [esi + 0x12e0], edi
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L00498803:
            mov dword ptr [esi + 0x12e0], ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L0049880f:
            cmp ecx, 3
            jne L00498a9d
            lea eax, [ebp + ebp*2]
            mov ecx, dword ptr [gCar_to_view_id]
            lea eax, [eax + eax*8]
            shl eax, 1
            sub eax, ebp
            cmp ecx, dword ptr [eax*4 + gNet_players+0x24]
            jne L00498837
            call ReallyViewOpponent
    L00498837:
            cmp ebp, dword ptr [gThis_net_player_index]
            je L00498a76
            mov edx, edi
            mov ecx, esi
            call FUN_00498ab0
            xor edx, edx
            xor eax, eax
            mov dl, byte ptr [edi + 0x2c]
            xor ecx, ecx
            mov dword ptr [esi + 0x18a8], edx
            mov al, byte ptr [edi + 0x2d]
            mov dword ptr [esi + 0x18ac], eax
            mov cl, byte ptr [edi + 0x2e]
            mov eax, dword ptr [esi + 8]
            mov dword ptr [esi + 0x18b0], ecx
            mov ecx, 0xffffffff
            mov edx, dword ptr [eax + 0x270]
            mov dword ptr [esi + 0x12d0], edx
            mov eax, dword ptr [eax + 0x270]
            shl eax, 0x18
            js L004988a3
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [edx + 0x270]
            shl eax, 0x18
            sar eax, 0xf
            mov dword ptr [esi + 0x12dc], eax
            jmp L004988a9
    L004988a3:
            mov dword ptr [esi + 0x12dc], ecx
    L004988a9:
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [edx + 0x270]
            and al, 0
            shl eax, 0x10
            js L004988d2
            mov ecx, edx
            mov edx, dword ptr [ecx + 0x270]
            and dl, 0
            shl edx, 0x10
            sar edx, 0xf
            mov dword ptr [esi + 0x12e0], edx
            jmp L004988d8
    L004988d2:
            mov dword ptr [esi + 0x12e0], ecx
    L004988d8:
            cmp dword ptr [esi + 0x1d0], ebx
            jne L00498a9d
            mov edx, dword ptr [esi + 8]
            push 2
            lea ecx, [edi + 0x34]
            call SelectCrushNetwork
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0xb0]
            mov dword ptr [esi + 0x4c], ecx
            mov edx, dword ptr [eax + 0xb4]
            mov dword ptr [esi + 0x50], edx
            mov eax, dword ptr [eax + 0xb8]
            mov dword ptr [esi + 0x54], eax
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0xb0]
            mov dword ptr [eax + 0x80], ecx
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0xb4]
            mov dword ptr [eax + 0x84], edx
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0xb8]
            mov dword ptr [eax + 0x88], ecx
            mov eax, dword ptr [esi + 0xc]
            cmp eax, 7
            jl L004989b7
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x18a4]
            mov edx, dword ptr [edx + 0x27c]
            cmp edx, eax
            jbe L004989b7
            sub edx, eax
            cmp edx, 0x186a0
            jb L00498979
            mov ecx, esi
            call TotallyRepairACar
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0x27c]
            mov dword ptr [esi + 0x18a4], ecx
            jmp L00498987
    L00498979:
            lea eax, [esp + 0x10]
            mov ecx, esi
            push eax
            call ComputeCarImpact
            fstp st(0)
    L00498987:
            xor eax, eax
            lea ecx, [esi + 0x4e0]
    L0049898f:
            mov edi, dword ptr [esi + 8]
            xor edx, edx
            add ecx, 0x2c
            mov dl, byte ptr [eax + edi + 0x280]
            inc eax
            mov dword ptr [ecx - 0x2c], edx
            cmp eax, 0xc
            jl L0049898f
            mov ecx, esi
            call SetSmokeLastDamageLevel
            mov ecx, esi
            call StopCarSmoking
            jmp L004989de
    L004989b7:
            xor eax, eax
            lea ecx, [esi + 0x4e0]
    L004989bf:
            mov edi, dword ptr [esi + 8]
            xor edx, edx
            add ecx, 0x2c
            mov dl, byte ptr [eax + edi + 0x280]
            inc eax
            mov dword ptr [ecx - 0x2c], edx
            cmp eax, 0xc
            jl L004989bf
            mov ecx, esi
            call SortOutSmoke
    L004989de:
            mov eax, dword ptr [gFace_num__car]
            mov ecx, dword ptr [esi + 8]
            add eax, -2
            mov word ptr [ecx + 0x178], ax
            mov eax, dword ptr [esi + 8]
            mov cl, byte ptr [eax + 0x292]
            test cl, 1
            je L00498a9d
            mov edx, dword ptr [esi + 0x18d4]
            mov ax, word ptr [eax + 0x290]
            cmp ax, word ptr [edx + 0x24]
            je L00498a9d
            test cl, 2
            je L00498a27
            mov ecx, esi
            call WeldCarByNetwork
            jmp L00498a36
    L00498a27:
            cmp byte ptr [edx + 0x144], bl
            je L00498a36
            mov ecx, esi
            call CrushCarByNetwork
    L00498a36:
            mov ecx, dword ptr [esi + 8]
            test byte ptr [ecx + 0x292], 4
            je L00498a4b
            mov ecx, esi
            call WeldCarPartial
            jmp L00498a60
    L00498a4b:
            mov edx, dword ptr [esi + 0x18d4]
            cmp byte ptr [edx + 0x4b8], bl
            je L00498a60
            mov ecx, esi
            call WeldCar
    L00498a60:
            mov edx, dword ptr [esi + 8]
            mov ecx, esi
            add edx, 0x2fc
            call UpdateCrushVertices
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L00498a76:
            mov eax, dword ptr [esi + 0x18d4]
            mov cx, word ptr [edi + 0x30]
            mov word ptr [eax + 0x26], cx
            mov edx, dword ptr [esi + 8]
            mov ecx, dword ptr [edi + 0x14]
            mov eax, dword ptr [edx + 0x49c]
            cmp eax, ecx
            jae L00498a9d
            mov edx, edi
            mov ecx, esi
            call FUN_00498ab0
    L00498a9d:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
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
    }
}
