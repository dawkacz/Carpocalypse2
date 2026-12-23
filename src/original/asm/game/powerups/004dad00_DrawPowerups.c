/* Original assembly of DrawPowerups. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004dad00
void C2_NAKED C2_HOOK_FASTCALL DrawPowerups(tU32 pTime) {
    __asm {
            sub esp, 0xc
            mov edx, dword ptr [gCurrent_graf_data]
            push ebx
            push ebp
            mov ebp, ecx
            mov eax, dword ptr [edx + 0x290]
            xor ecx, ecx
            mov dword ptr [esp + 0x10], eax
            mov eax, dword ptr [gNumber_of_icons]
            push esi
            mov esi, dword ptr [edx + 0x298]
            test eax, eax
            push edi
            mov dword ptr [esp + 0x10], ecx
            jle L004dadd8
            mov ebx, offset gPickedup_powerups+0x4
    L004dad37:
            cmp ecx, 5
            jge L004dadd8
            mov eax, dword ptr [ebx - 4]
            lea edi, [ebx - 4]
            cmp dword ptr [eax + 0x14], 0
            je L004dadbd
            mov eax, dword ptr [edx + 0x29c]
            add esi, eax
            mov eax, dword ptr [ebx]
            cmp eax, 4
            mov dword ptr [esp + 0x14], esi
            jge L004dada1
            mov eax, dword ptr [ebx + 4]
            mov edx, ebp
            test eax, eax
            mov eax, dword ptr [ebx + 8]
            jge L004dad82
            sub edx, eax
            mov eax, 0x1b4e81b5
            mul edx
            shr edx, 4
            mov eax, 3
            sub eax, edx
            mov dword ptr [ebx], eax
            jmp L004dad90
    L004dad82:
            sub edx, eax
            mov eax, 0x1b4e81b5
            mul edx
            shr edx, 4
            mov dword ptr [ebx], edx
    L004dad90:
            mov eax, dword ptr [ebx]
            cmp eax, 4
            jle L004dafb2
            mov dword ptr [ebx], 4
    L004dada1:
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [edi]
            push 0
            push esi
            push ecx
            push edi
            push edx
            mov edx, ebp
            mov ecx, 1
            call DrawSinglePowerupIcon
    L004dadb9:
            mov ecx, dword ptr [esp + 0x10]
    L004dadbd:
            mov eax, dword ptr [gNumber_of_icons]
            mov edx, dword ptr [gCurrent_graf_data]
            inc ecx
            add ebx, 0x14
            cmp ecx, eax
            mov dword ptr [esp + 0x10], ecx
            jl L004dad37
    L004dadd8:
            mov eax, dword ptr [gInventory_cycling]
            xor edi, edi
            cmp eax, edi
            mov eax, dword ptr [gInventory_selected]
            je L004daf6c
            cmp eax, edi
            jl L004dafaa
            call GetTotalTime
            cmp eax, dword ptr [gInventory_timeout]
            jb L004dae0d
            mov dword ptr [gInventory_timeout], edi
            mov dword ptr [gInventory_cycling], edi
    L004dae0d:
            mov eax, dword ptr [gCurrent_graf_data]
            mov esi, dword ptr [gInventory_selected]
            mov edx, dword ptr [eax + 0x2a4]
    L004dae1e:
            mov ecx, dword ptr [esi*4 + gInventory]
            cmp ecx, edi
            jl L004dae65
            mov eax, dword ptr [eax + 0x2a8]
            push 1
            push eax
            lea eax, [ecx*8]
            sub eax, ecx
            push edx
            push edi
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov ecx, dword ptr [gPowerup_array]
            lea edx, [ecx + eax*4]
            xor ecx, ecx
            push edx
            mov edx, ebp
            call DrawSinglePowerupIcon
            mov ecx, eax
            mov eax, dword ptr [gCurrent_graf_data]
            mov edx, dword ptr [eax + 0x2b8]
            add edx, ecx
    L004dae65:
            inc esi
            cmp esi, 0x14
            jl L004dae6d
            xor esi, esi
    L004dae6d:
            cmp esi, dword ptr [gInventory_selected]
            jne L004dae1e
            cmp edx, edi
            jl L004dafaa
            mov ecx, dword ptr [eax + 0x2b0]
            push 1
            push ecx
            mov ecx, dword ptr [gBack_screen]
            push edx
            mov edx, dword ptr [eax + 0x2ac]
            mov eax, dword ptr [eax + 0x2b4]
            push edx
            push eax
            push ecx
            call DimRectangle
            mov edx, dword ptr [gCurrent_graf_data]
            mov ebx, dword ptr [gInventory_selected]
            add esp, 0x18
            mov edi, dword ptr [edx + 0x2b4]
            mov ecx, dword ptr [ebx*4 + gInventory]
            mov esi, dword ptr [edx + 0x2a4]
            mov edx, dword ptr [edx + 0x2b0]
            lea eax, [edi + 0x64]
            sub edx, 9
            push eax
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [gPowerup_array]
            lea ecx, [eax + ecx*4 + 0x50]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            push offset gFonts+0x740
            push edx
            lea edx, [edi + 1]
            call DRPixelmapText
            mov edx, dword ptr [gCurrent_graf_data]
    L004daf01:
            mov ecx, dword ptr [ebx*4 + gInventory]
            test ecx, ecx
            jl L004daf54
            lea eax, [ecx*8]
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [gPowerup_array]
            lea eax, [eax + ecx*4]
            mov ecx, dword ptr [gInventory_cycling]
            test ecx, ecx
            je L004daf54
            mov ecx, dword ptr [edx + 0x2a8]
            push 1
            push ecx
            push esi
            push 0
            push eax
            mov edx, ebp
            mov ecx, 1
            call DrawSinglePowerupIcon
            mov edx, dword ptr [gCurrent_graf_data]
            add eax, dword ptr [edx + 0x2b8]
            mov esi, eax
    L004daf54:
            inc ebx
            cmp ebx, 0x14
            jl L004daf5c
            xor ebx, ebx
    L004daf5c:
            cmp ebx, dword ptr [gInventory_selected]
            jne L004daf01
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    L004daf6c:
            cmp eax, edi
            jl L004dafaa
            mov ecx, dword ptr [edx + 0x2a8]
            push edi
            push ecx
            mov ecx, dword ptr [eax*4 + gInventory]
            mov edx, dword ptr [edx + 0x2a4]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            push edx
            mov edx, dword ptr [gPowerup_array]
            push edi
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            lea eax, [edx + ecx*4]
            mov edx, ebp
            push eax
            mov ecx, 1
            call DrawSinglePowerupIcon
    L004dafaa:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    L004dafb2:
            test eax, eax
            jge L004dada1
            mov eax, dword ptr [gNumber_of_icons]
            lea esi, [ebx + 0x10]
            sub eax, ecx
            dec eax
            lea ecx, [eax + eax*4]
            shl ecx, 2
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, dword ptr [gNumber_of_icons]
            and ecx, 3
            dec eax
            rep movsb
            mov esi, dword ptr [esp + 0x14]
            mov dword ptr [gNumber_of_icons], eax
            jmp L004dadb9
            nop
            nop
            nop
    }
}
