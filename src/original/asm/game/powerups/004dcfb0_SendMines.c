/* Original assembly of SendMines. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004dcfb0
void C2_NAKED C2_HOOK_FASTCALL SendMines(tU32 pNext_frame_time) {
    __asm {
            sub esp, 0x254
            mov eax, dword ptr [gNet_mode]
            mov dword ptr [esp + 8], ecx
            cmp eax, 2
            jne L004dd1a2
            cmp dword ptr [gNumber_of_net_players], 1
            je L004dd1a2
            push edi
            push esi
            push ebp
            push ebx
            mov ebp, offset gShit_mines+0x34
    L004dcfde:
            mov cl, byte ptr [ebp - 0x34]
            lea eax, [ebp - 0x34]
            test cl, 1
            je L004dd18f
            sub eax, offset gShit_mines
            mov ecx, eax
            mov eax, 0x92492493
            imul ecx
            add edx, ecx
            mov cl, byte ptr [ebp + 1]
            sar edx, 5
            mov eax, edx
            mov byte ptr [esp + 0x2b], cl
            mov ecx, dword ptr [ebp - 4]
            shr eax, 0x1f
            add edx, eax
            mov byte ptr [esp + 0x2a], dl
            mov dl, byte ptr [ebp]
            mov byte ptr [esp + 0x2c], dl
            call NetPlayerFromCar
            mov ecx, eax
            mov eax, 0x4d4873ed
            sub ecx, offset gNet_players
            push 0x48
            imul ecx
            mov ecx, dword ptr [esp + 0x1c]
            sar edx, 6
            mov eax, edx
            mov dword ptr [esp + 0x34], ecx
            mov ecx, dword ptr [ebp - 0x2c]
            shr eax, 0x1f
            add edx, eax
            mov byte ptr [esp + 0x31], dl
            lea edx, [esp + 0x38]
            call GetHierarchyNetworkStuff
            mov ecx, dword ptr [ebp - 0x2c]
            call GetHierarchyNetworkSize
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x14]
            fsub dword ptr [gMatchFloat_0058ac54]
            call _ftol
            mov ebx, eax
            mov eax, dword ptr [gNumber_of_net_players]
            mov edi, 1
            mov byte ptr [esp + 0x28], bl
            cmp eax, edi
            mov byte ptr [esp + 0x29], 0x31
            mov dword ptr [esp + 0x14], edi
            jle L004dd18f
            mov dword ptr [esp + 0x10], 0x74be64
    L004dd098:
            mov edx, dword ptr [esp + 0x10]
            mov esi, dword ptr [edx]
            test esi, esi
            je L004dd0c7
            mov ecx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            lea edx, [ecx - 1]
            test edx, edx
            jle L004dd0c9
            mov ecx, offset gNet_players+0x24
    L004dd0b6:
            cmp dword ptr [ecx], esi
            je L004dd0c9
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004dd0b6
            jmp L004dd0c9
    L004dd0c7:
            mov eax, edi
    L004dd0c9:
            mov ecx, dword ptr [ebp - 0x2c]
            lea edx, [eax + eax*2]
            fld dword ptr [ecx + 0xb0]
            lea edx, [edx + edx*8]
            fld dword ptr [ecx + 0xb4]
            shl edx, 1
            fld dword ptr [ecx + 0xb8]
            fxch st(2)
            sub edx, eax
            mov eax, dword ptr [edx*4 + gNet_players+0xc8]
            mov eax, dword ptr [eax + 8]
            fsub dword ptr [eax + 0xb0]
            fxch st(1)
            fsub dword ptr [eax + 0xb4]
            fxch st(2)
            fsub dword ptr [eax + 0xb8]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            faddp st(3), st(0)
            faddp st(2), st(0)
            fxch st(1)
            fcomp dword ptr [gMatchFloat_0058ac58]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004dd16f
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx - 0xac]
            mov cl, 0x31
            push edx
            mov edx, ebx
            call NetGetToPlayerContents
            test eax, eax
            je L004dd16f
            mov ecx, ebx
            mov edi, eax
            mov eax, ecx
            lea esi, [esp + 0x28]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov edi, dword ptr [esp + 0x14]
    L004dd16f:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [gNumber_of_net_players]
            inc edi
            add ecx, 0xd4
            cmp edi, eax
            mov dword ptr [esp + 0x14], edi
            mov dword ptr [esp + 0x10], ecx
            jl L004dd098
    L004dd18f:
            add ebp, 0x38
            cmp ebp, offset gPickedup_powerups+0x14
            jl L004dcfde
            pop ebx
            pop ebp
            pop esi
            pop edi
    L004dd1a2:
            add esp, 0x254
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
