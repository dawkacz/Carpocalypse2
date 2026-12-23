/* Original assembly of FUN_004c5220. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c5220
void C2_NAKED C2_HOOK_FASTCALL FUN_004c5220(float* pParam1, float* pParam2, const float* pArg1, float* pArg2, const float* pArg3, const tU8* pArg4, int pArg5, tPhysics_group_data** pArg6, int pCount) {
    __asm {
            sub esp, 0x1c
            mov eax, dword ptr [esp + 0x38]
            push ebx
            push ebp
            xor ebx, ebx
            push esi
            push edi
            test eax, eax
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [esp + 0x24], ecx
            jle L004c5352
            mov ecx, dword ptr [esp + 0x44]
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x48], ecx
    L004c5249:
            mov eax, dword ptr [esp + 0x48]
            mov ecx, dword ptr [eax]
            mov ebp, dword ptr [ecx]
            test ebp, ebp
            mov dword ptr [esp + 0x28], ebp
            jle L004c5332
            lea eax, [edx + ebx*4]
            lea ecx, [ebx + ebx*4]
            mov dword ptr [esp + 0x44], eax
            lea eax, [ebx + ebx*4]
            lea ecx, [ecx + ecx*4]
            xor esi, esi
            lea eax, [eax + eax*4]
            mov dword ptr [esp + 0x14], esi
            shl ecx, 4
            lea eax, [ebx + eax*4]
            add ecx, edx
            mov dword ptr [esp + 0x18], ebp
            lea edi, [edx + eax*4]
            mov dword ptr [esp + 0x10], edi
    L004c5289:
            mov eax, dword ptr [esp + 0x24]
            sub eax, edx
    L004c528f:
            mov edx, dword ptr [esp + 0x48]
            add esi, 4
            add edi, 4
            dec ebp
            mov edx, dword ptr [edx]
            mov edx, dword ptr [edx + 0x18]
            mov edx, dword ptr [edx + esi - 4]
            mov dword ptr [eax + edi - 4], edx
            mov edx, dword ptr [esp + 0x48]
            mov edx, dword ptr [edx]
            mov edx, dword ptr [edx + 0x14]
            mov edx, dword ptr [edx + esi - 4]
            mov dword ptr [edi - 4], edx
            jne L004c528f
            test ebx, ebx
            jle L004c52eb
            mov edi, dword ptr [esp + 0x44]
            mov esi, ecx
            mov ebp, ebx
    L004c52c5:
            mov dword ptr [edi + eax], 0
            mov dword ptr [esi + eax], 0
            mov dword ptr [edi], 0
            mov dword ptr [esi], 0
            add esi, 4
            add edi, 0x190
            dec ebp
            jne L004c52c5
    L004c52eb:
            mov esi, dword ptr [esp + 0x44]
            mov ebp, dword ptr [esp + 0x28]
            mov edi, dword ptr [esp + 0x10]
            add esi, 4
            mov dword ptr [esp + 0x44], esi
            mov esi, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x1c]
            lea eax, [ebp*4]
            add esi, eax
            mov eax, dword ptr [esp + 0x18]
            add edi, 0x190
            add ecx, 0x190
            dec eax
            mov dword ptr [esp + 0x10], edi
            mov dword ptr [esp + 0x14], esi
            mov dword ptr [esp + 0x18], eax
            jne L004c5289
    L004c5332:
            mov ecx, dword ptr [esp + 0x48]
            mov eax, dword ptr [esp + 0x20]
            add ebx, ebp
            add ecx, 4
            dec eax
            mov dword ptr [esp + 0x48], ecx
            mov dword ptr [esp + 0x20], eax
            jne L004c5249
            mov ecx, dword ptr [esp + 0x24]
    L004c5352:
            mov esi, dword ptr [esp + 0x40]
            mov edi, dword ptr [esp + 0x3c]
            mov eax, esi
            sub eax, ebx
            cmp eax, 1
            jne L004c5371
            push edi
            push edx
            mov edx, dword ptr [esp + 0x38]
            push ebx
            call FUN_004c4f40
            jmp L004c5382
    L004c5371:
            cmp esi, ebx
            jle L004c5382
            push edi
            push edx
            mov edx, dword ptr [esp + 0x38]
            push esi
            push ebx
            call FUN_004c4850
    L004c5382:
            xor eax, eax
            test esi, esi
            jle L004c53a4
            mov ecx, dword ptr [esp + 0x34]
            mov ebp, dword ptr [esp + 0x38]
    L004c5390:
            xor edx, edx
            add ecx, 4
            mov dl, byte ptr [eax + edi]
            inc eax
            cmp eax, esi
            mov edx, dword ptr [ebp + edx*4]
            mov dword ptr [ecx - 4], edx
            jl L004c5390
    L004c53a4:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 0x1c
            nop
            nop
    }
}
