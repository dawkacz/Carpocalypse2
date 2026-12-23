/* Original assembly of StartFlic. flicplay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00461ad0
int C2_NAKED C2_HOOK_FASTCALL StartFlic(char* pFile_name, int pIndex, tFlic_descriptor_ptr pFlic_info, tU32 pSize, tS8* pData_ptr, br_pixelmap* pDest_pixelmap, int pX_offset, int pY_offset, int pFrame_rate) {
    __asm {
            sub esp, 0x104
            mov eax, dword ptr [gPlay_from_disk]
            push ebx
            push ebp
            push esi
            push edi
            xor edi, edi
            cmp eax, edi
            mov dword ptr [esp + 0x10], edx
            mov esi, ecx
            je L00461bb3
            push offset gMatchString_0059ac9c
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x18]
            call PathCat
            lea edx, [esp + 0x14]
            lea ecx, [esp + 0x14]
            push esi
            call PathCat
            mov edx, offset gFile_mode_rb
            lea ecx, [esp + 0x14]
            call DRfopen
            mov ebx, dword ptr [esp + 0x118]
            cmp eax, edi
            mov dword ptr [ebx + 0x68], eax
            jne L00461b37
            push esi
            push 0xd
            call FatalError
            add esp, 8
    L00461b37:
            mov ecx, dword ptr [ebx + 0x68]
            call GetFileLength
            mov ebp, eax
            cmp ebp, 0x124f8
            jge L00461b4e
            mov dword ptr [ebx + 0x64], ebp
            jmp L00461b55
    L00461b4e:
            mov dword ptr [ebx + 0x64], 0x124f8
    L00461b55:
            cmp dword ptr [ebx + 4], edi
            jne L00461b6e
            mov eax, dword ptr [ebx + 0x64]
            push 0xfd
            push eax
            call BrMemAllocate
            add esp, 8
            mov dword ptr [ebx + 4], eax
    L00461b6e:
            mov edx, dword ptr [ebx + 0x68]
            mov eax, dword ptr [ebx + 0x64]
            mov ecx, dword ptr [ebx + 4]
            push edx
            push eax
            mov edx, 1
            mov dword ptr [ebx], ecx
            call PFfread
            mov edi, esi
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov edi, offset gLast_flic_name
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov eax, dword ptr [ebx + 0x64]
            sub ebp, eax
            xor edi, edi
            mov dword ptr [ebx + 0x60], ebp
            jmp L00461bc6
    L00461bb3:
            mov ebx, dword ptr [esp + 0x118]
            mov eax, dword ptr [esp + 0x120]
            mov dword ptr [ebx], eax
            mov dword ptr [ebx + 0x68], edi
    L00461bc6:
            mov ecx, ebx
            call MemReadU32
            mov ecx, ebx
            mov dword ptr [ebx + 0x2c], eax
            call MemReadU16
            cmp ax, 0xaf11
            jne L00461be2
            mov dword ptr [ebx + 0x58], edi
            jmp L00461bf3
    L00461be2:
            cmp ax, 0xaf12
            jne L00461d3d
            mov dword ptr [ebx + 0x58], 1
    L00461bf3:
            mov ecx, ebx
            call MemReadU16
            and eax, 0xffff
            mov ecx, ebx
            mov dword ptr [ebx + 0x4c], eax
            mov dword ptr [ebx + 0x50], edi
            call MemReadU16
            and eax, 0xffff
            mov ecx, ebx
            mov dword ptr [ebx + 0x44], eax
            call MemReadU16
            and eax, 0xffff
            mov ecx, ebx
            mov dword ptr [ebx + 0x48], eax
            call MemReadU16
            cmp ax, 8
            je L00461c3f
            push offset gLast_flic_name
            push 0xf
            call FatalError
            add esp, 8
    L00461c3f:
            mov edx, 2
            mov ecx, ebx
            call MemSkipBytes
            mov ecx, ebx
            call MemReadU16
            mov edx, 0x6e
            mov ecx, ebx
            mov esi, eax
            call MemSkipBytes
            mov eax, dword ptr [esp + 0x128]
            mov ebp, dword ptr [esp + 0x124]
            cmp eax, -1
            mov dword ptr [ebx + 0x38], ebp
            jne L00461c8e
            cmp ebp, edi
            je L00461d4d
            mov edx, dword ptr [ebx + 0x44]
            xor eax, eax
            mov ax, word ptr [ebp + 0x34]
            sub eax, edx
            cdq
            sub eax, edx
            sar eax, 1
    L00461c8e:
            mov dword ptr [ebx + 0x3c], eax
    L00461c91:
            mov eax, dword ptr [esp + 0x12c]
            cmp eax, -1
            jne L00461cb8
            cmp ebp, edi
            je L00461cb3
            mov edx, dword ptr [ebx + 0x48]
            xor eax, eax
            mov ax, word ptr [ebp + 0x36]
            sub eax, edx
            cdq
            sub eax, edx
            sar eax, 1
            jmp L00461cb8
    L00461cb3:
            mov dword ptr [ebx + 0x40], edi
            jmp L00461cbb
    L00461cb8:
            mov dword ptr [ebx + 0x40], eax
    L00461cbb:
            mov ecx, dword ptr [esp + 0x130]
            cmp ecx, edi
            je L00461cd3
            mov eax, 0x3e8
            cdq
            idiv ecx
            mov dword ptr [ebx + 0x30], eax
            jmp L00461d0b
    L00461cd3:
            cmp si, di
            jne L00461ce9
            push offset gLast_flic_name
            push 0x10
            call FatalError
            add esp, 8
            jmp L00461d0b
    L00461ce9:
            cmp dword ptr [ebx + 0x58], edi
            je L00461cf9
            and esi, 0xffff
            mov dword ptr [ebx + 0x30], esi
            jmp L00461d0b
    L00461cf9:
            and esi, 0xffff
            mov ecx, esi
            shl ecx, 3
            sub ecx, esi
            shl ecx, 1
            mov dword ptr [ebx + 0x30], ecx
    L00461d0b:
            mov edx, dword ptr [esp + 0x10]
            cmp ebp, edi
            mov dword ptr [ebx + 0x54], edx
            je L00461d2b
            movsx eax, word ptr [ebp + 0x28]
            imul eax, dword ptr [ebx + 0x40]
            mov edx, dword ptr [ebp + 8]
            mov ecx, dword ptr [ebx + 0x3c]
            add eax, edx
            add eax, ecx
            mov dword ptr [ebx + 0x28], eax
    L00461d2b:
            mov dword ptr [ebx + 0x38], ebp
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x104
            ret 0x1c
    L00461d3d:
            pop edi
            pop esi
            pop ebp
            or eax, 0xffffffff
            pop ebx
            add esp, 0x104
            ret 0x1c
    L00461d4d:
            mov dword ptr [ebx + 0x3c], edi
            jmp L00461c91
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
