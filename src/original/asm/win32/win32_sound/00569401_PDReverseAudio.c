/* Original assembly of PDReverseAudio. win32_sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00569401
int C2_NAKED C2_HOOK_FASTCALL PDReverseAudio(tS3_channel* pChannel) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x24
            mov dword ptr [ebp - 0x24], ecx
            mov dword ptr [ebp - 0xc], 0
            mov eax, dword ptr [ebp - 0x24]
            mov ecx, dword ptr [eax + 0x60]
            mov edx, dword ptr [ecx + 0x48]
            mov dword ptr [ebp - 0x14], edx
            cmp dword ptr [ebp - 0x14], 0
            jne L0056942d
            mov eax, 1
            jmp L00569503
    L0056942d:
            mov eax, dword ptr [ebp - 0x24]
            mov ecx, dword ptr [eax + 0x60]
            mov edx, dword ptr [ecx + 0x40]
            mov dword ptr [ebp - 8], edx
            mov eax, dword ptr [ebp - 8]
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [ebp - 0x20], ecx
            mov edx, dword ptr [ebp - 8]
            mov eax, dword ptr [edx]
            mov dword ptr [ebp - 4], eax
            push 0
            push 0
            push 0
            lea ecx, [ebp - 0x18]
            push ecx
            lea edx, [ebp - 0xc]
            push edx
            mov eax, dword ptr [ebp - 4]
            push eax
            push 0
            mov ecx, dword ptr [ebp - 0x14]
            push ecx
            mov edx, dword ptr [ebp - 0x14]
            mov eax, dword ptr [edx]
            call dword ptr [eax + 0x2c]
            test eax, eax
            jne L00569501
            cmp dword ptr [ebp - 4], 0x1e8480
            jbe L00569482
            xor eax, eax
            jmp L00569503
    L00569482:
            mov dl, 0xf0
            mov ecx, dword ptr [ebp - 4]
            call S3MemAllocate
            mov dword ptr [ebp - 0x1c], eax
            cmp dword ptr [ebp - 0x1c], 0
            jne L0056949c
            mov eax, 1
            jmp L00569503
    L0056949c:
            mov ecx, dword ptr [ebp - 0x18]
            push ecx
            mov edx, dword ptr [ebp - 0xc]
            push edx
            mov eax, dword ptr [ebp - 0x1c]
            push eax
            call memmove
            add esp, 0xc
            mov dword ptr [ebp - 0x10], 0
            jmp L005694c2
    L005694b9:
            mov ecx, dword ptr [ebp - 0x10]
            add ecx, 1
            mov dword ptr [ebp - 0x10], ecx
    L005694c2:
            mov edx, dword ptr [ebp - 0x10]
            cmp edx, dword ptr [ebp - 0x18]
            jge L005694e1
            mov eax, dword ptr [ebp - 4]
            sub eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [ebp - 0xc]
            add ecx, dword ptr [ebp - 0x10]
            mov edx, dword ptr [ebp - 0x1c]
            mov al, byte ptr [edx + eax - 1]
            mov byte ptr [ecx], al
            jmp L005694b9
    L005694e1:
            mov ecx, dword ptr [ebp - 0x1c]
            call S3MemFree
            push 0
            push 0
            mov ecx, dword ptr [ebp - 0x18]
            push ecx
            mov edx, dword ptr [ebp - 0xc]
            push edx
            mov eax, dword ptr [ebp - 0x14]
            push eax
            mov ecx, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ecx]
            call dword ptr [edx + 0x4c]
    L00569501:
            xor eax, eax
    L00569503:
            mov esp, ebp
            pop ebp
            ret
    }
}
