/* Original assembly of UpdateViewedOpponentHeadup. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a9cb0
void C2_NAKED C2_HOOK_FASTCALL UpdateViewedOpponentHeadup(void) {
    __asm {
            sub esp, 0x100
            push ebx
            push ebp
            mov ebp, dword ptr [gCar_to_view]
            push esi
            test ebp, ebp
            push edi
            je L004a9de4
            cmp dword ptr [ebp + 0xc], 6
            jne L004a9de4
            xor eax, eax
            mov ax, word ptr [ebp + 0x80]
            and al, 0
            cmp eax, 0x200
            jne L004a9d18
            mov edx, dword ptr [gProgram_state+0x1c20]
            xor eax, eax
            mov ecx, offset gProgram_state+0x1d28
    L004a9cf1:
            cmp eax, edx
            jge L004a9d53
            cmp dword ptr [ecx], ebp
            je L004a9d02
            inc eax
            add ecx, 0x1a4
            jmp L004a9cf1
    L004a9d02:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea eax, [ecx + ecx*2]
            lea eax, [eax + eax*4]
            lea eax, [eax*4 + gProgram_state+0x1d20]
            jmp L004a9d55
    L004a9d18:
            cmp eax, 0x300
            jne L004a9d53
            mov edx, dword ptr [gNumber_of_cops_before_faffage]
            xor eax, eax
            mov ecx, offset gProgram_state+0x4e60
    L004a9d2c:
            cmp eax, edx
            jge L004a9d53
            cmp dword ptr [ecx], ebp
            je L004a9d3d
            inc eax
            add ecx, 0x1a4
            jmp L004a9d2c
    L004a9d3d:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea eax, [ecx + ecx*2]
            lea ecx, [eax + eax*4]
            lea eax, [ecx*4 + gProgram_state+0x4e58]
            jmp L004a9d55
    L004a9d53:
            xor eax, eax
    L004a9d55:
            mov dl, byte ptr [eax + 0xb0]
            mov ebx, 0x65a788
            movsx ecx, word ptr [eax + 0xe8]
            test dl, 0x20
            jne L004a9d71
            mov ebx, 0x676920
    L004a9d71:
            cmp ecx, 0x4e20
            jl L004a9d89
            mov dl, byte ptr [eax + ecx*4 - 0x137fe]
            mov edi, offset gMatchData_0065a784
            test dl, dl
            je L004a9d8e
    L004a9d89:
            mov edi, offset gMatchData_0065a780
    L004a9d8e:
            cmp ecx, 0x3a98
            jl L004a9da3
            cmp ecx, 0x4e20
            mov esi, offset gMatchData_0065a77c
            jl L004a9da8
    L004a9da3:
            mov esi, 0x676920
    L004a9da8:
            cmp ecx, 0x4e20
            jl L004a9dba
            movsx edx, word ptr [eax + ecx*4 - 0x13800]
            jmp L004a9dbc
    L004a9dba:
            mov edx, ecx
    L004a9dbc:
            push ebx
            push edi
            push esi
            push edx
            mov edx, dword ptr [eax + 0x7c]
            mov eax, dword ptr [eax + 4]
            push ecx
            push edx
            add ebp, 0xcc
            push eax
            push ebp
            lea ecx, [esp + 0x30]
            push offset gMatchFloat_0065a750
            push ecx
            call sprintf
            add esp, 0x28
            jmp L004a9de9
    L004a9de4:
            mov byte ptr [esp + 0x10], 0
    L004a9de9:
            mov ecx, dword ptr [gProgram_state+0x64]
            lea edx, [esp + 0x10]
            call ChangeHeadupText
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x100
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
