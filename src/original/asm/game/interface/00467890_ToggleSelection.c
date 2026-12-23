/* Original assembly of ToggleSelection. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00467890
void C2_NAKED C2_HOOK_FASTCALL ToggleSelection(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov dword ptr [esp + 0x14], edi
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea edx, [ecx + eax*2]
            mov ebx, dword ptr [edi + edx*8 + 0x170]
            lea eax, [edi + edx*8]
            test ebx, ebx
            je L00467958
            mov eax, dword ptr [edi + 0x104]
            xor esi, esi
            test eax, eax
            jle L0046790e
            lea edx, [edi + 0x16c]
    L004678d4:
            cmp dword ptr [edx + 4], ebx
            jne L004678fd
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea eax, [ecx + eax*2]
            mov ebp, dword ptr [edi + eax*8 + 0x168]
            test ebp, ebp
            je L004678fd
            mov dword ptr [edx], 0
            mov ecx, dword ptr [gFrontend_selected_item_index]
    L004678fd:
            mov eax, dword ptr [edi + 0x104]
            inc esi
            add edx, 0x158
            cmp esi, eax
            jl L004678d4
    L0046790e:
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov ecx, dword ptr [edi + eax*8 + 0x168]
            test ecx, ecx
            lea eax, [edi + eax*8]
            je L00467a27
            mov edx, dword ptr [eax + 0x16c]
            xor ecx, ecx
            test edx, edx
            sete cl
            mov dword ptr [eax + 0x16c], ecx
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0xbbc
            call DRS3StartSound
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L00467958:
            mov eax, dword ptr [eax + 0x174]
            test eax, eax
            je L00467a27
            lea edx, [eax + eax*2]
            mov eax, dword ptr [edi + edx*8 + 0xaf18]
            mov dword ptr [esp + 0x10], ecx
            mov esi, dword ptr [edi + edx*8 + 0xaf14]
            lea ebp, [edi + edx*8]
            cmp esi, eax
            jg L00467a0f
            lea eax, [esi + esi*4]
            lea edx, [esi + eax*2]
            mov eax, esi
            shl eax, 3
            sub eax, esi
            lea ebx, [edx*4 + gFrontend_brender_items+0x10]
            lea eax, [eax + eax*2]
            lea edx, [esi + eax*2]
            lea edi, [edi + edx*8 + 0x16c]
    L004679a7:
            cmp esi, ecx
            jg L004679c9
            mov eax, dword ptr [gFrontend_images+0x10]
            mov ecx, dword ptr [ebx - 4]
            push eax
            push ecx
            call BrPixelmapCopy
            mov edx, dword ptr [gFrontend_images+0x10]
            mov eax, dword ptr [ebx]
            add esp, 8
            push edx
            push eax
            jmp L004679e5
    L004679c9:
            mov ecx, dword ptr [gFrontend_images+0x14]
            mov edx, dword ptr [ebx - 4]
            push ecx
            push edx
            call BrPixelmapCopy
            mov eax, dword ptr [gFrontend_images+0x14]
            mov ecx, dword ptr [ebx]
            add esp, 8
            push eax
            push ecx
    L004679e5:
            call BrPixelmapCopy
            mov ecx, dword ptr [esp + 0x18]
            add esp, 8
            mov dword ptr [edi], 0
            mov eax, dword ptr [ebp + 0xaf18]
            inc esi
            add ebx, 0x2c
            add edi, 0x158
            cmp esi, eax
            jle L004679a7
            mov edi, dword ptr [esp + 0x14]
    L00467a0f:
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov dword ptr [edi + eax*8 + 0x16c], 1
    L00467a27:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
            nop
    }
}
