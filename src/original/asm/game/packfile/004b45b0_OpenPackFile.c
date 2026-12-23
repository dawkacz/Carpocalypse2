/* Original assembly of OpenPackFile. packfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b45b0
tTWTVFS C2_NAKED C2_HOOK_FASTCALL OpenPackFile(const char* path) {
    __asm {
            sub esp, 0x108
            push ebx
            push ebp
            push esi
            push edi
            mov dword ptr [esp + 0x14], ecx
            mov edi, ecx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x18]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x18]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            push offset gFile_mode_rb
            rep movsb
            mov edi, offset gMatchString_0065cf1c
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            lea eax, [esp + 0x1c]
            and ecx, 3
            push eax
            rep movsb
            call fopen
            mov ebp, eax
            add esp, 8
            test ebp, ebp
            je L004b4651
            xor ecx, ecx
            mov eax, offset gTwatVfsMountPoints
            mov dword ptr [esp + 0x10], ecx
    L004b4632:
            cmp dword ptr [eax], 0
            je L004b465f
            add eax, 0x108
            inc ecx
            cmp eax, offset gDisableTiffConversionStack
            jl L004b4632
            push ebp
            mov dword ptr [esp + 0x14], ecx
            call fclose
            add esp, 4
    L004b4651:
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x108
            ret
    L004b465f:
            mov edi, dword ptr [esp + 0x14]
            mov ebx, ecx
            shl ebx, 5
            mov dword ptr [esp + 0x10], ecx
            add ebx, ecx
            or ecx, 0xffffffff
            xor eax, eax
            shl ebx, 3
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [ebx + gTwatVfsMountPoints+0x4]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, ebp
            call ReadU32
            mov esi, eax
            push ebp
            call rewind
            add esp, 4
            push 0xd0
            push esi
            call BrMemAllocate
            add esp, 8
            mov dword ptr [ebx + gTwatVfsMountPoints], eax
            push ebp
            push 1
            push esi
            push eax
            call fread
            mov ecx, dword ptr [ebx + gTwatVfsMountPoints]
            add esp, 0x10
            mov edx, esi
            call SplungeSomeData
            mov esi, dword ptr [ebx + gTwatVfsMountPoints]
            push ebp
            mov dword ptr [ebx + gTwatVfsMountPoints+0x104], esi
            call fclose
            mov eax, dword ptr [esi + 4]
            mov edx, dword ptr [ebx + gTwatVfsMountPoints]
            add esp, 4
            lea ecx, [eax*8]
            sub ecx, eax
            lea ecx, [edx + ecx*8 + 8]
            xor edx, edx
            test eax, eax
            jle L004b4720
            lea eax, [esi + 8]
    L004b4708:
            mov dword ptr [eax + 0x34], ecx
            mov edi, dword ptr [eax]
            add edi, 3
            add eax, 0x38
            and edi, 0xfffffffc
            add ecx, edi
            mov edi, dword ptr [esi + 4]
            inc edx
            cmp edx, edi
            jl L004b4708
    L004b4720:
            mov eax, dword ptr [esp + 0x10]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x108
            ret
            nop
    }
}
