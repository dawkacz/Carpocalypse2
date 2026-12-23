/* Original assembly of LoadBRFont. font.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00466050
C2_NAKED br_font* C2_HOOK_FASTCALL LoadBRFont(const char* pName) {
    __asm {
            mov eax, dword ptr [gGraf_spec_index]
            sub esp, 0x104
            push ebp
            push esi
            mov esi, ecx
            push edi
            lea ecx, [eax + eax*2]
            lea edx, [eax + ecx*4]
            lea ecx, [esp + 0x10]
            mov eax, dword ptr [edx*4 + gGraf_specs+0x1c]
            mov edx, offset gApplication_path
            push eax
            call PathCat
            lea edx, [esp + 0x10]
            lea ecx, [esp + 0x10]
            push 0x59b09c
            call PathCat
            lea edx, [esp + 0x10]
            lea ecx, [esp + 0x10]
            push esi
            call PathCat
            mov edx, offset gFile_mode_rb
            lea ecx, [esp + 0x10]
            call DRfopen
            mov ebp, eax
            call PossibleService
            push 0xa6
            push 0x18
            call BrMemAllocate
            add esp, 8
            mov esi, eax
            mov edx, 0x18
            mov ecx, esi
            push ebp
            push 1
            call PFfread
            mov ecx, dword ptr [esi]
            push ecx
            call BrSwap32
            mov dword ptr [esi], eax
            mov ax, word ptr [esi + 4]
            xor edx, edx
            xor ecx, ecx
            mov dl, ah
            add esp, 4
            mov dh, al
            mov ax, word ptr [esi + 6]
            mov cl, ah
            mov word ptr [esi + 4], dx
            mov ch, al
            mov ax, word ptr [esi + 8]
            xor edx, edx
            mov word ptr [esi + 6], cx
            mov dh, al
            push 0xa7
            sar ax, 8
            or edx, eax
            mov ax, word ptr [esi + 0xa]
            mov word ptr [esi + 8], dx
            mov cx, ax
            xor edx, edx
            push 0x100
            sar cx, 8
            mov dh, al
            or ecx, edx
            mov word ptr [esi + 0xa], cx
            call BrMemAllocate
            add esp, 8
            mov edx, 0x100
            mov ecx, eax
            mov dword ptr [esi + 0xc], eax
            push ebp
            push 1
            call PFfread
            push 0xa8
            push 0x200
            call BrMemAllocate
            add esp, 8
            mov dword ptr [esi + 0x10], eax
            push ebp
            push 1
            mov edx, 0x200
            mov ecx, eax
            call PFfread
            xor eax, eax
    L0046616b:
            mov ecx, dword ptr [esi + 0x10]
            xor edx, edx
            lea edi, [eax + ecx]
            add eax, 2
            cmp eax, 0x200
            mov cx, word ptr [edi]
            mov dl, ch
            mov dh, cl
            mov word ptr [edi], dx
            jl L0046616b
            call PossibleService
            mov edx, 4
            lea ecx, [esp + 0xc]
            push ebp
            push 1
            call PFfread
            mov eax, dword ptr [esp + 0xc]
            push eax
            call BrSwap32
            add esp, 4
            mov dword ptr [esp + 0xc], eax
            call PossibleService
            mov ecx, dword ptr [esp + 0xc]
            push 0xa9
            push ecx
            call BrMemAllocate
            add esp, 8
            mov dword ptr [esi + 0x14], eax
            mov edx, dword ptr [esp + 0xc]
            mov ecx, eax
            push ebp
            push 1
            call PFfread
            mov ecx, ebp
            call PFfclose
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            add esp, 0x104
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
