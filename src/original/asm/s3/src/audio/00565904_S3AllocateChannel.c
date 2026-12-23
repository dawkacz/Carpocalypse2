/* Original assembly of S3AllocateChannel. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00565904
C2_NAKED tS3_channel* C2_HOOK_FASTCALL S3AllocateChannel(tS3_outlet* pOutlet, int pPriority) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x1c
            mov dword ptr [ebp - 0x18], edx
            mov dword ptr [ebp - 0x14], ecx
            mov eax, dword ptr [ebp - 0x14]
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [ebp - 0x10], ecx
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [ebp - 4], edx
            cmp dword ptr [ebp - 0x10], 0
            je L00565a37
    L00565929:
            cmp dword ptr [ebp - 0x10], 0
            je L005659d9
            mov eax, dword ptr [ebp - 0x10]
            cmp dword ptr [eax], 0
            je L005659b4
            mov ecx, dword ptr [ebp - 0x10]
            cmp dword ptr [ecx + 8], 0
            jne L005659b4
            mov edx, dword ptr [ebp - 4]
            cmp dword ptr [edx + 0x60], 0
            je L00565966
            mov eax, dword ptr [ebp - 4]
            mov edx, dword ptr [eax + 0x24]
            mov ecx, dword ptr [ebp - 4]
            mov eax, dword ptr [ecx + 0x60]
            mov ecx, dword ptr [eax + 8]
            call S3CalculatePriority
            mov dword ptr [ebp - 0xc], eax
            jmp L0056596d
    L00565966:
            mov dword ptr [ebp - 0xc], 0
    L0056596d:
            mov ecx, dword ptr [ebp - 0x10]
            cmp dword ptr [ecx + 0x60], 0
            je L0056598f
            mov edx, dword ptr [ebp - 0x10]
            mov edx, dword ptr [edx + 0x24]
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [eax + 0x60]
            mov ecx, dword ptr [ecx + 8]
            call S3CalculatePriority
            mov dword ptr [ebp - 8], eax
            jmp L00565996
    L0056598f:
            mov dword ptr [ebp - 8], 0
    L00565996:
            mov edx, dword ptr [ebp - 0xc]
            cmp edx, dword ptr [ebp - 8]
            jge L005659a6
            mov eax, dword ptr [ebp - 4]
            mov dword ptr [ebp - 0x1c], eax
            jmp L005659ac
    L005659a6:
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ebp - 0x1c], ecx
    L005659ac:
            mov edx, dword ptr [ebp - 0x1c]
            mov dword ptr [ebp - 4], edx
            jmp L005659cb
    L005659b4:
            mov eax, dword ptr [ebp - 0x10]
            cmp dword ptr [eax + 8], 0
            jne L005659cb
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ecx], 1
            mov eax, dword ptr [ebp - 0x10]
            jmp L00565a39
    L005659cb:
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [edx + 0x64]
            mov dword ptr [ebp - 0x10], eax
            jmp L00565929
    L005659d9:
            mov ecx, dword ptr [ebp - 4]
            cmp dword ptr [ecx + 0x60], 0
            je L00565a04
            mov edx, dword ptr [ebp - 4]
            cmp dword ptr [edx + 8], 0
            jne L00565a04
            mov eax, dword ptr [ebp - 4]
            mov edx, dword ptr [eax + 0x24]
            mov ecx, dword ptr [ebp - 4]
            mov eax, dword ptr [ecx + 0x60]
            mov ecx, dword ptr [eax + 8]
            call S3CalculatePriority
            mov dword ptr [ebp - 0xc], eax
            jmp L00565a0b
    L00565a04:
            mov dword ptr [ebp - 0xc], 0
    L00565a0b:
            mov ecx, dword ptr [ebp - 0x18]
            cmp ecx, dword ptr [ebp - 0xc]
            jle L00565a37
            mov edx, dword ptr [ebp - 4]
            cmp dword ptr [edx + 8], 0
            jne L00565a37
            mov eax, dword ptr [ebp - 4]
            mov dword ptr [eax + 4], 2
            mov ecx, dword ptr [ebp - 4]
            call S3StopChannel
            mov ecx, dword ptr [ebp - 4]
            mov dword ptr [ecx], 1
    L00565a37:
            xor eax, eax
    L00565a39:
            mov esp, ebp
            pop ebp
            ret
    }
}
