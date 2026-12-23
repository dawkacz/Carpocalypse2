/* Original assembly of FUN_004f6320. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f6320
void C2_NAKED C2_HOOK_FASTCALL FUN_004f6320(tSmashable_noncar_action* pAction) {
    __asm {
            push ebx
            push ebp
            mov ebp, dword ptr [gCount_smashable_noncar_shrapnel_actors]
            push esi
            mov esi, ecx
            push edi
            xor ecx, ecx
            test ebp, ebp
            jle L004f635a
            mov dl, byte ptr [esi + 0xa]
            mov edi, offset gSmashable_noncar_shrapnel_actors
    L004f633a:
            mov eax, dword ptr [edi]
            mov eax, dword ptr [eax + 0x14]
            cmp byte ptr [eax + 1], dl
            jne L004f6352
            mov al, byte ptr [eax + 2]
            mov bl, byte ptr [esi + 0xb]
            cmp al, bl
            je L004f64c3
    L004f6352:
            inc ecx
            add edi, 4
            cmp ecx, ebp
            jl L004f633a
    L004f635a:
            xor ecx, ecx
    L004f635c:
            test ecx, ecx
            je L004f64be
            mov eax, dword ptr [gProgram_state+0x1bc0]
            xor edx, edx
            mov dx, word ptr [esi + 8]
            cmp dword ptr [eax + edx*4], 0
            jne L004f64be
            call CloneActor
            mov edi, eax
            xor ecx, ecx
            mov cx, word ptr [esi + 8]
            mov edx, dword ptr [edi + 0x14]
            push ecx
            add edx, 4
            push offset gMatchString_00660084
            push edx
            call sprintf
            mov ecx, dword ptr [gProgram_state+0x1bc0]
            xor eax, eax
            mov ax, word ptr [esi + 8]
            add esp, 0xc
            mov dword ptr [ecx + eax*4], edi
            mov edx, dword ptr [gDont_render_actor]
            push edi
            push edx
            call BrActorAdd
            add esp, 8
            lea eax, [esi + 0x24]
            lea ecx, [edi + 0x2c]
            push eax
            push ecx
            call BrMatrix34Copy
            mov eax, dword ptr [edi + 0x5c]
            add esp, 8
            test eax, eax
            jne L004f6499
            mov ecx, edi
            call DoPullActorFromWorld
            mov ebp, eax
            test ebp, ebp
            je L004f6499
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [esi + 0xc]
            mov dword ptr [edx + 0x68], eax
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [esi + 0x10]
            mov dword ptr [ecx + 0x6c], edx
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [esi + 0x14]
            mov dword ptr [eax + 0x70], ecx
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [esi + 0x18]
            mov dword ptr [edx + 0x74], eax
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [esi + 0x1c]
            mov dword ptr [ecx + 0x78], edx
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [esi + 0x20]
            mov dword ptr [eax + 0x7c], ecx
            mov edx, dword ptr [esi + 4]
            push edx
            call srand
            mov ecx, dword ptr [esi + 0x54]
            add esp, 4
            call PercentageChance
            test eax, eax
            je L004f647e
            mov eax, dword ptr [esi + 0x58]
            xor ebx, ebx
            test eax, eax
            jle L004f647e
    L004f643d:
            mov eax, dword ptr [edi + 0x18]
            push 0x989680
            mov ecx, dword ptr [eax + 0x4c]
            xor eax, eax
            mov edx, dword ptr [ecx + 0x18]
            xor ecx, ecx
            mov ax, word ptr [edx + 0x1e]
            mov edx, eax
            call IRandomBetween
            mov edx, dword ptr [esi + 0x60]
            mov ecx, dword ptr [esi + 0x5c]
            push eax
            call IRandomBetween
            mov edx, edi
            mov ecx, 2
            push eax
            push 0
            push ebp
            call CreateSmokeColumn2
            mov eax, dword ptr [esi + 0x58]
            inc ebx
            cmp ebx, eax
            jl L004f643d
    L004f647e:
            mov ecx, dword ptr [gProgram_state+0x1bbc]
            xor eax, eax
            mov ax, word ptr [esi + 8]
            inc eax
            cmp ecx, eax
            jge L004f64be
            mov dword ptr [gProgram_state+0x1bbc], eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L004f6499:
            push edi
            call BrActorRemove
            add esp, 4
            push edi
            call BrActorFree
            mov edx, dword ptr [gProgram_state+0x1bc0]
            add esp, 4
            xor ecx, ecx
            mov cx, word ptr [esi + 8]
            mov dword ptr [edx + ecx*4], 0
    L004f64be:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L004f64c3:
            mov ecx, dword ptr [ecx*4 + gSmashable_noncar_shrapnel_actors]
            jmp L004f635c
            nop
    }
}
