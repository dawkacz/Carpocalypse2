/* Original assembly of DoTestPowerHeadup. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00449830
void C2_NAKED C2_HOOK_FASTCALL DoTestPowerHeadup(int pLevel, const char* pAPO_str) {
    __asm {
            sub esp, 0x10
            movsx eax, byte ptr [edx]
            push ebx
            push ebp
            push esi
            sub eax, 0x41
            push edi
            mov dword ptr [esp + 0x1c], edx
            mov esi, ecx
            je L004498ef
            sub eax, 0xe
            je L004498a3
            dec eax
            jne L0044993a
            mov eax, dword ptr [gPower_colour_map]
            mov ecx, dword ptr [gProgram_state+0x1964]
            mov ebp, dword ptr [gIcon_power]
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [gPrev_ps_apo_levels+0x4]
            mov ebx, 2
            cmp esi, eax
            mov dword ptr [esp + 0x10], ecx
            jne L00449888
            cmp ecx, dword ptr [gPrev_ps_drawn_levels+0x4]
            jne L00449888
            xor eax, eax
            jmp L0044988d
    L00449888:
            mov eax, 1
    L0044988d:
            mov dword ptr [gPS_apo_level_changed+0x4], eax
            mov dword ptr [gPrev_ps_apo_levels+0x4], esi
            mov dword ptr [gPrev_ps_drawn_levels+0x4], ecx
            jmp L00449946
    L004498a3:
            mov eax, dword ptr [gPrev_ps_apo_levels+0x8]
            mov ecx, dword ptr [gProgram_state+0x1968]
            mov edx, dword ptr [gOffensive_colour_map]
            mov ebp, dword ptr [gIcon_offense]
            cmp esi, eax
            mov ebx, 2
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x14], edx
            jne L004498d7
            cmp ecx, dword ptr [gPrev_ps_drawn_levels+0x4]
            jne L004498d7
            xor eax, eax
            jmp L004498dc
    L004498d7:
            mov eax, 1
    L004498dc:
            mov dword ptr [gPS_apo_level_changed+0x8], eax
            mov dword ptr [gPrev_ps_drawn_levels+0x8], ecx
            mov dword ptr [gPrev_ps_apo_levels+0x8], esi
            jmp L00449946
    L004498ef:
            mov eax, dword ptr [gArmour_colour_map]
            mov ecx, dword ptr [gProgram_state+0x1960]
            mov ebp, dword ptr [gIcon_armour]
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [gPrev_ps_apo_levels]
            mov ebx, 2
            cmp esi, eax
            mov dword ptr [esp + 0x10], ecx
            jne L00449922
            cmp ecx, dword ptr [gPrev_ps_drawn_levels]
            jne L00449922
            xor eax, eax
            jmp L00449927
    L00449922:
            mov eax, 1
    L00449927:
            mov dword ptr [gPS_apo_level_changed], eax
            mov dword ptr [gPrev_ps_apo_levels], esi
            mov dword ptr [gPrev_ps_drawn_levels], ecx
            jmp L00449946
    L0044993a:
            mov ebp, dword ptr [esp + 0x1c]
            mov ebx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x1c]
    L00449946:
            test eax, eax
            je L00449ae8
            mov edi, dword ptr [esp + 0x14]
            mov edx, dword ptr [gPowerbar]
            mov ecx, edi
            call DRPixelmapCopy
            mov cx, word ptr [ebp + 0x36]
            mov dx, word ptr [ebp + 0x34]
            push ecx
            push edx
            push 0
            push 0
            push ebp
            push 0
            mov edx, ebx
            mov ecx, edi
            call DRPixelmapRectangleMaskedCopy
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x18], esi
            sub eax, esi
            xor edi, edi
            mov dword ptr [esp + 0x10], eax
    L00449989:
            xor esi, esi
    L0044998b:
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            jle L004499c5
            mov eax, dword ptr [gIcon_litBloc1]
            mov dx, word ptr [eax + 0x36]
            mov cx, word ptr [eax + 0x34]
            push edx
            mov edx, esi
            imul edx, ecx
            add edx, ebx
            push ecx
            add dx, word ptr [ebp + 0x34]
            mov ecx, dword ptr [esp + 0x1c]
            push 0
            push 0
            push eax
            push edi
            add edx, 2
            call DRPixelmapRectangleMaskedCopy
            dec dword ptr [esp + 0x18]
            jmp L00449a2b
    L004499c5:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            jle L004499ff
            mov eax, dword ptr [gIcon_grnBlock1]
            mov dx, word ptr [eax + 0x36]
            mov cx, word ptr [eax + 0x34]
            push edx
            mov edx, esi
            imul edx, ecx
            add edx, ebx
            push ecx
            add dx, word ptr [ebp + 0x34]
            mov ecx, dword ptr [esp + 0x1c]
            push 0
            push 0
            push eax
            push edi
            add edx, 2
            call DRPixelmapRectangleMaskedCopy
            dec dword ptr [esp + 0x10]
            jmp L00449a2b
    L004499ff:
            mov eax, dword ptr [gIcon_greyBloc1]
            mov dx, word ptr [eax + 0x36]
            mov cx, word ptr [eax + 0x34]
            push edx
            mov edx, esi
            imul edx, ecx
            add edx, ebx
            push ecx
            add dx, word ptr [ebp + 0x34]
            mov ecx, dword ptr [esp + 0x1c]
            push 0
            push 0
            push eax
            push edi
            add edx, 2
            call DRPixelmapRectangleMaskedCopy
    L00449a2b:
            inc esi
            cmp esi, 0xa
            jl L0044998b
            add edi, 5
            sub ebx, 2
            cmp edi, 0xf
            jl L00449989
            mov eax, dword ptr [esp + 0x1c]
            movsx eax, byte ptr [eax]
            sub eax, 0x41
            je L00449ab6
            sub eax, 0xe
            je L00449a89
            dec eax
            jne L00449ae8
            mov ecx, dword ptr [gPower_colour_map]
            push 0xfff
            push ecx
            call BrMapUpdate
            mov edx, dword ptr [gPower_material]
            mov eax, dword ptr [gPower_colour_map]
            add esp, 8
            mov dword ptr [edx + 0x40], eax
            mov ecx, dword ptr [gPower_material]
            push 8
            push ecx
            jmp L00449ae0
    L00449a89:
            mov edx, dword ptr [gOffensive_colour_map]
            push 0xfff
            push edx
            call BrMapUpdate
            mov eax, dword ptr [gOffence_material]
            mov ecx, dword ptr [gOffensive_colour_map]
            add esp, 8
            mov dword ptr [eax + 0x40], ecx
            mov edx, dword ptr [gOffence_material]
            push 8
            push edx
            jmp L00449ae0
    L00449ab6:
            mov eax, dword ptr [gArmour_colour_map]
            push 0xfff
            push eax
            call BrMapUpdate
            mov ecx, dword ptr [gArmour_material]
            mov edx, dword ptr [gArmour_colour_map]
            add esp, 8
            mov dword ptr [ecx + 0x40], edx
            mov eax, dword ptr [gArmour_material]
            push 8
            push eax
    L00449ae0:
            call BrMaterialUpdate
            add esp, 8
    L00449ae8:
            mov ecx, dword ptr [gArmour_actor]
            mov al, 4
            pop edi
            pop esi
            mov byte ptr [ecx + 0x20], al
            mov edx, dword ptr [gPower_actor]
            pop ebp
            pop ebx
            mov byte ptr [edx + 0x20], al
            mov ecx, dword ptr [gOffense_actor]
            mov byte ptr [ecx + 0x20], al
            add esp, 0x10
            ret
            nop
            nop
            nop
    }
}
