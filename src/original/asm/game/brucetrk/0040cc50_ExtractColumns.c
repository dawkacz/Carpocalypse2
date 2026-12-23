/* Original assembly of ExtractColumns. brucetrk.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040cc50
void C2_NAKED C2_HOOK_FASTCALL ExtractColumns(tTrack_spec* pTrack_spec) {
    __asm {
            sub esp, 0x134
            push ebx
            mov ebx, ecx
            push ebp
            xor ebp, ebp
            mov eax, dword ptr [ebx + 0x14]
            push esi
            push edi
            mov dword ptr [esp + 0x14], ebp
            mov eax, dword ptr [eax + 0x14]
            cmp byte ptr [eax], 0x50
            jne L0040cce1
            cmp byte ptr [eax + 1], 0x50
            jne L0040cce1
            cmp byte ptr [eax + 3], 0x31
            jne L0040cc7e
            add eax, 5
            jmp L0040cce1
    L0040cc7e:
            lea ecx, [esp + 0x44]
            push offset gMatchFloat_0058f52c
            push ecx
            call sprintf
            mov edx, dword ptr [ebx + 0x14]
            add esp, 8
            lea ecx, [esp + 0x44]
            mov eax, dword ptr [edx + 0x14]
            push 4
            push eax
            push ecx
            call strncat
            mov edi, offset gMatchData_0058f528
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 0xc
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x44]
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x44]
            call PDFatalError
            mov eax, dword ptr [esp + 0x18]
    L0040cce1:
            lea ecx, [esp + 0x28]
            lea edx, [esp + 0x1c]
            push ecx
            push edx
            lea ecx, [esp + 0x2c]
            lea edx, [esp + 0x28]
            push ecx
            push edx
            push offset gMatchString_0058f51c
            push eax
            call sscanf
            add esp, 0x18
            sub eax, 3
            je L0040cd32
            dec eax
            je L0040cd29
            mov eax, 1
            mov dword ptr [esp + 0x1c], 0
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [ebx + 0x1c], ebp
            jmp L0040cd3f
    L0040cd29:
            mov eax, dword ptr [esp + 0x28]
            mov dword ptr [ebx + 0x1c], eax
            jmp L0040cd3f
    L0040cd32:
            push offset gMatchFloat_0058f49c
            call BrFailure
            add esp, 4
    L0040cd3f:
            mov cl, byte ptr [esp + 0x20]
            mov dl, byte ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x1c]
            mov byte ptr [ebx], cl
            mov ecx, dword ptr [ebx + 0x14]
            mov byte ptr [ebx + 1], dl
            lea edx, [esp + 0x2c]
            push ecx
            push edx
            mov dword ptr [esp + 0x18], eax
            call BrActorToBounds
            fld dword ptr [esp + 0x18]
            fmul dword ptr [gMatchFloat_005893c0]
            fld dword ptr [esp + 0x40]
            fsub dword ptr [esp + 0x34]
            xor eax, eax
            add esp, 8
            mov al, byte ptr [ebx]
            mov dword ptr [esp + 0x18], eax
            xor eax, eax
            fsub st(0), st(1)
            fidiv dword ptr [esp + 0x18]
            mov al, byte ptr [ebx + 1]
            push 0x86
            mov dword ptr [esp + 0x1c], eax
            lea ecx, [eax*4]
            push ecx
            fstp dword ptr [ebx + 4]
            fld dword ptr [esp + 0x48]
            fsub dword ptr [esp + 0x3c]
            fsub st(0), st(1)
            fidiv dword ptr [esp + 0x20]
            fstp dword ptr [ebx + 8]
            fstp st(0)
            fld dword ptr [esp + 0x34]
            fsub dword ptr [esp + 0x18]
            fstp dword ptr [ebx + 0xc]
            fld dword ptr [esp + 0x3c]
            fsub dword ptr [esp + 0x18]
            fstp dword ptr [ebx + 0x10]
            call BrMemAllocate
            mov dword ptr [ebx + 0x18], eax
            mov al, byte ptr [ebx + 1]
            add esp, 8
            test al, al
            je L0040ce2d
    L0040cdd9:
            xor eax, eax
            mov esi, ebp
            mov al, byte ptr [ebx]
            and esi, 0xffff
            push 0x87
            lea edx, [eax + eax*2]
            shl edx, 2
            push edx
            shl esi, 2
            call BrMemAllocate
            mov ecx, dword ptr [ebx + 0x18]
            add esp, 8
            mov dword ptr [ecx + esi], eax
            mov edx, dword ptr [ebx + 0x18]
            xor eax, eax
            mov al, byte ptr [ebx]
            mov edi, dword ptr [edx + esi]
            lea ecx, [eax + eax*2]
            xor eax, eax
            shl ecx, 2
            mov edx, ecx
            shr ecx, 2
            rep stosd
            mov ecx, edx
            and ecx, 3
            inc ebp
            rep stosb
            movzx ax, byte ptr [ebx + 1]
            cmp bp, ax
            jne L0040cdd9
    L0040ce2d:
            mov eax, dword ptr [ebx + 0x1c]
            push 0x88
            add eax, 0xfa
            mov dword ptr [gMax_count_non_cars], eax
            mov ecx, dword ptr [ebx + 0x1c]
            lea edx, [eax*4]
            mov dword ptr [gCount_track_non_cars], ecx
            push edx
            call BrMemAllocate
            mov dword ptr [ebx + 0x20], eax
            mov eax, dword ptr [esp + 0x1c]
            xor esi, esi
            add esp, 8
            cmp eax, esi
            je L0040ce71
            mov eax, dword ptr [ebx + 0x18]
            mov edx, dword ptr [ebx + 0x14]
            mov ecx, dword ptr [eax]
            mov dword ptr [ecx], edx
            jmp L0040ce83
    L0040ce71:
            mov eax, dword ptr [ebx + 0x14]
            push ebx
            push offset ProcessModelsCB
            push eax
            call BrActorEnum
            add esp, 0xc
    L0040ce83:
            mov eax, dword ptr [ebx + 0x1c]
            mov edi, dword ptr [ebx + 0x20]
            cmp eax, esi
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x14], esi
            jle L0040ced2
            mov ebp, edi
    L0040ce97:
            mov eax, dword ptr [ebp]
            test eax, eax
            jne L0040cea4
            inc dword ptr [esp + 0x10]
            jmp L0040cebf
    L0040cea4:
            mov dword ptr [edi], eax
            mov ecx, dword ptr [eax + 0x14]
            push esi
            add ecx, 4
            push 0x58f494
            push ecx
            call sprintf
            add esp, 0xc
            inc esi
            add edi, 4
    L0040cebf:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [ebx + 0x1c]
            inc eax
            add ebp, 4
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L0040ce97
    L0040ced2:
            mov eax, dword ptr [esp + 0x10]
            mov esi, dword ptr [gMax_count_non_cars]
            mov edx, dword ptr [gCount_track_non_cars]
            sub esi, eax
            sub edx, eax
            mov dword ptr [gMax_count_non_cars], esi
            mov dword ptr [gCount_track_non_cars], edx
            mov ecx, dword ptr [ebx + 0x1c]
            sub ecx, eax
            pop edi
            pop esi
            mov dword ptr [ebx + 0x1c], ecx
            pop ebp
            pop ebx
            add esp, 0x134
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
    }
}
