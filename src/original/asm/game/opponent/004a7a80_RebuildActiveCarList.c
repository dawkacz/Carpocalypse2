/* Original assembly of RebuildActiveCarList. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a7a80
void C2_NAKED C2_HOOK_FASTCALL RebuildActiveCarList(void) {
    __asm {
            mov ecx, dword ptr [gActive_car_list_rebuild_required]
            mov eax, dword ptr [gNum_active_cars]
            sub esp, 0xfb4
            push ebx
            xor ebx, ebx
            push ebp
            push esi
            cmp ecx, ebx
            push edi
            je L004a7e70
            mov dword ptr [gActive_car_list_rebuild_required], ebx
            call PHILGetFirstObject
            mov esi, eax
            cmp esi, ebx
            je L004a7ae8
            lea edi, [esp + 0x24]
            mov ebp, 5
    L004a7ab9:
            mov ecx, esi
            call PHILGetNextObject
            test esi, esi
            je L004a7ae2
            mov ecx, dword ptr [esi + 0x23c]
            test ecx, ecx
            je L004a7ae2
            cmp byte ptr [esi + 0x238], 1
            jne L004a7ae2
            cmp dword ptr [ecx + 0xc], ebp
            jle L004a7ae2
            mov dword ptr [edi], esi
            inc ebx
            add edi, 4
    L004a7ae2:
            test eax, eax
            mov esi, eax
            jne L004a7ab9
    L004a7ae8:
            mov ecx, dword ptr [gProgram_state+0xb4]
            xor ebp, ebp
            mov dword ptr [esp + 0x10], ebp
            xor edi, edi
            mov esi, offset gActive_car_list
    L004a7afb:
            test edi, edi
            jle L004a7b0f
            mov ecx, offset gMatchData_0065a3f4
            call PDFatalError
            mov ecx, dword ptr [gProgram_state+0xb4]
    L004a7b0f:
            mov eax, dword ptr [gProgram_state+0xb0]
            test eax, eax
            je L004a7b21
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004a7b60
    L004a7b21:
            mov dword ptr [esi], 0x75bc2c
            inc ebp
            add esi, 4
            xor eax, eax
            test ebx, ebx
            mov dword ptr [gProgram_state+0x27c], 1
            jle L004a7b4f
            lea edx, [esp + 0x24]
    L004a7b3f:
            cmp dword ptr [edx], ecx
            je L004a7e88
            inc eax
            add edx, 4
            cmp eax, ebx
            jl L004a7b3f
    L004a7b4f:
            push 0
            push 0
            xor edx, edx
            call PHILAddActiveObject
            mov ecx, dword ptr [gProgram_state+0xb4]
    L004a7b60:
            inc edi
            cmp edi, 1
            jl L004a7afb
            mov eax, dword ptr [gNet_mode]
            mov dword ptr [esp + 0x10], ebp
            cmp eax, 2
            jne L004a7c1d
            xor edx, edx
            lea edi, [ebp*4 + gActive_car_list]
            mov dword ptr [esp + 0x14], edx
            mov ebp, offset gNet_players+0x19c
    L004a7b8a:
            xor ecx, ecx
            cmp eax, ecx
            je L004a7b98
            mov eax, dword ptr [gNumber_of_net_players]
            dec eax
            jmp L004a7b9a
    L004a7b98:
            xor eax, eax
    L004a7b9a:
            cmp edx, eax
            jge L004a7d77
            cmp edx, dword ptr [gThis_net_player_index]
            jge L004a7bb2
            mov eax, dword ptr [ebp - 0xd4]
            jmp L004a7bb5
    L004a7bb2:
            mov eax, dword ptr [ebp]
    L004a7bb5:
            cmp dword ptr [eax + 4], ecx
            jne L004a7bfe
            mov esi, dword ptr [esp + 0x10]
            mov dword ptr [edi], eax
            inc esi
            add edi, 4
            xor edx, edx
            mov dword ptr [eax + 0x1d0], 1
            mov eax, dword ptr [eax + 8]
            cmp ebx, ecx
            mov dword ptr [esp + 0x10], esi
            jle L004a7beb
            lea esi, [esp + 0x24]
    L004a7bdf:
            cmp dword ptr [esi], eax
            je L004a7bf8
            inc edx
            add esi, 4
            cmp edx, ebx
            jl L004a7bdf
    L004a7beb:
            push ecx
            push ecx
            xor edx, edx
            mov ecx, eax
            call PHILAddActiveObject
            jmp L004a7c04
    L004a7bf8:
            mov dword ptr [esp + edx*4 + 0x24], ecx
            jmp L004a7c04
    L004a7bfe:
            mov dword ptr [eax + 0x1d0], ecx
    L004a7c04:
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [gNet_mode]
            inc edx
            add ebp, 0xd4
            mov dword ptr [esp + 0x14], edx
            jmp L004a7b8a
    L004a7c1d:
            cmp eax, 3
            jne L004a7d81
            xor ecx, ecx
            lea esi, [ebp*4 + gActive_car_list]
            mov dword ptr [esp + 0x14], ecx
            mov edi, offset gNet_players+0x19c
    L004a7c38:
            test eax, eax
            je L004a7c47
            mov edx, dword ptr [gNumber_of_net_players]
            lea eax, [edx - 1]
            jmp L004a7c49
    L004a7c47:
            xor eax, eax
    L004a7c49:
            cmp ecx, eax
            jge L004a7d7d
            cmp ecx, dword ptr [gThis_net_player_index]
            jge L004a7c61
            mov ecx, dword ptr [edi - 0xd4]
            jmp L004a7c63
    L004a7c61:
            mov ecx, dword ptr [edi]
    L004a7c63:
            mov eax, dword ptr [ecx + 4]
            test eax, eax
            jne L004a7d54
            mov eax, dword ptr [gProgram_state+0xbc]
            mov edx, dword ptr [ecx + 0x10]
            add edx, 0x50
            fld dword ptr [eax + 0x54]
            fld dword ptr [eax + 0x50]
            _emit 0xd8
        _emit 0x22
            fxch st(1)
            fsub dword ptr [edx + 4]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [edx + 8]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [DAT_0058a47c]
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L004a7d14
            mov eax, dword ptr [gCar_to_view]
            cmp eax, offset gProgram_state+0xac
            je L004a7d54
            mov eax, dword ptr [eax + 0x10]
            fld dword ptr [eax + 0x54]
            fld dword ptr [eax + 0x50]
            _emit 0xd8
        _emit 0x22
            fxch st(1)
            fsub dword ptr [edx + 4]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [edx + 8]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [DAT_0058a47c]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004a7d54
    L004a7d14:
            mov dword ptr [esi], ecx
            inc ebp
            add esi, 4
            xor eax, eax
            mov dword ptr [ecx + 0x1d0], 1
            mov ecx, dword ptr [ecx + 8]
            test ebx, ebx
            jle L004a7d3d
            lea edx, [esp + 0x24]
    L004a7d31:
            cmp dword ptr [edx], ecx
            je L004a7d4a
            inc eax
            add edx, 4
            cmp eax, ebx
            jl L004a7d31
    L004a7d3d:
            push 0
            push 0
            xor edx, edx
            call PHILAddActiveObject
            jmp L004a7d5e
    L004a7d4a:
            mov dword ptr [esp + eax*4 + 0x24], 0
            jmp L004a7d5e
    L004a7d54:
            mov dword ptr [ecx + 0x1d0], 0
    L004a7d5e:
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [gNet_mode]
            inc ecx
            add edi, 0xd4
            mov dword ptr [esp + 0x14], ecx
            jmp L004a7c38
    L004a7d77:
            mov ebp, dword ptr [esp + 0x10]
            jmp L004a7d81
    L004a7d7d:
            mov dword ptr [esp + 0x10], ebp
    L004a7d81:
            mov eax, dword ptr [gProgram_state+0x1c20]
            xor edi, edi
            test eax, eax
            jle L004a7df9
            lea esi, [ebp*4 + gActive_car_list]
            mov ebp, offset gProgram_state+0x1dd0
    L004a7d98:
            mov edx, edi
            mov ecx, 2
            call GetCarSpec
            test byte ptr [ebp], 8
            jne L004a7dc0
            mov ecx, dword ptr [gPed_676914]
            test ecx, ecx
            jne L004a7dc0
            mov dword ptr [eax + 0x1d0], 0
            jmp L004a7de5
    L004a7dc0:
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [esi], eax
            inc ecx
            push ebx
            mov dword ptr [esp + 0x14], ecx
            mov ecx, dword ptr [eax + 8]
            lea edx, [esp + 0x28]
            add esi, 4
            mov dword ptr [eax + 0x1d0], 1
            call AddIfNotInList
    L004a7de5:
            mov eax, dword ptr [gProgram_state+0x1c20]
            inc edi
            add ebp, 0x1a4
            cmp edi, eax
            jl L004a7d98
            mov ebp, dword ptr [esp + 0x10]
    L004a7df9:
            mov eax, dword ptr [gNumber_of_cops_before_faffage]
            xor edi, edi
            test eax, eax
            jle L004a7e61
            lea esi, [ebp*4 + gActive_car_list]
            mov ebp, offset gProgram_state+0x4f08
    L004a7e10:
            mov edx, edi
            mov ecx, 3
            call GetCarSpec
            test byte ptr [ebp], 8
            jne L004a7e2c
            mov ecx, dword ptr [gPed_676914]
            test ecx, ecx
            je L004a7e51
    L004a7e2c:
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [esi], eax
            inc ecx
            push ebx
            mov dword ptr [esp + 0x14], ecx
            mov ecx, dword ptr [eax + 8]
            lea edx, [esp + 0x28]
            add esi, 4
            mov dword ptr [eax + 0x1d0], 1
            call AddIfNotInList
    L004a7e51:
            mov eax, dword ptr [gNumber_of_cops_before_faffage]
            inc edi
            add ebp, 0x1a4
            cmp edi, eax
            jl L004a7e10
    L004a7e61:
            mov edx, ebx
            lea ecx, [esp + 0x24]
            call RemoveAnythingStillInList
            mov eax, dword ptr [esp + 0x10]
    L004a7e70:
            cmp dword ptr [gNum_active_cars], eax
            je L004a7e7d
            mov dword ptr [gNum_active_cars], eax
    L004a7e7d:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xfb4
            ret
    L004a7e88:
            mov dword ptr [esp + eax*4 + 0x24], 0
            jmp L004a7b60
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
