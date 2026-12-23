/* Original assembly of FUN_0045a670. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045a670
void C2_NAKED C2_HOOK_FASTCALL FUN_0045a670(void) {
    __asm {
            mov eax, dword ptr [gINT_0068b8e4]
            sub esp, 0x118
            push ebx
            xor ebx, ebx
            push esi
            cmp eax, ebx
            push edi
            je L0045a6bc
            mov eax, dword ptr [gAcc_poly_actor]
            mov dword ptr [gINT_0068b8e4], ebx
            cmp eax, ebx
            je L0045a7e1
            cmp dword ptr [gRender_acc_poly_actor], ebx
            je L0045a7e1
            push eax
            call BrActorRemove
            add esp, 4
            mov dword ptr [gRender_acc_poly_actor], ebx
            pop edi
            pop esi
            pop ebx
            add esp, 0x118
            ret
    L0045a6bc:
            mov ecx, dword ptr [gProgram_state+0x64]
            push 0x15e
            mov edx, 0xa
            mov dword ptr [gINT_0068b8e4], 1
            call FUN_0044a8a0
            mov edi, offset gRace_head_ups
            mov esi, 0x78
    L0045a6e5:
            mov ecx, dword ptr [edi]
            push esi
            mov edx, 0xa
            call FUN_0044a8a0
            mov ecx, dword ptr [edi]
            mov edx, 0xfffffffe
            call ChangeHeadupFont
            add esi, 0xa
            add edi, 4
            cmp esi, 0x154
            jl L0045a6e5
            push 0x43600000
            push 0x43020000
            push 0x42ec0000
            push 0x41000000
            call CreateAccentPolyActor
            cmp dword ptr [gHeadup_text_buffer_0079d860+0x8], ebx
            jne L0045a7e1
            push 0x676920
            mov edx, offset gRace_path
            lea ecx, [esp + 0x28]
            call PathCat
            cmp dword ptr [gHeadup_text_buffer_0079d860+0x14], 5
            jge L0045a757
            mov dword ptr [gHeadup_text_buffer_0079d860+0x14], 0xa
    L0045a757:
            mov edi, 0x594e9c
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0xc]
            repne scasb
            not ecx
            sub edi, ecx
            mov dword ptr [gHeadup_text_buffer_0079d860], ebx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            mov dword ptr [gHeadup_text_buffer_0079d860+0x8], ebx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov dword ptr [gHeadup_text_buffer_0079d860+0xc], ebx
            and ecx, 3
            mov dword ptr [gHeadup_text_buffer_0079d860+0x18], ebx
            rep movsb
            lea ecx, [esp + 0xc]
            mov dword ptr [gHeadup_text_buffer_0079d860+0x4], ebx
            mov dword ptr [gHeadup_text_buffer_0079d860+0x10], 0x16
            mov dword ptr [esp + 0x18], 0x79d860
            call DRstrlwr
            lea ecx, [esp + 0xc]
            lea edx, [esp + 0x18]
            mov dword ptr [esp + 0x1c], ecx
            push edx
            mov edx, offset FUN_0045a7f0
            lea ecx, [esp + 0x28]
            call PDEnumPath
            mov eax, dword ptr [gHeadup_text_buffer_0079d860]
            mov dword ptr [gHeadup_text_buffer_0079d860+0xc], ebx
            mov dword ptr [gHeadup_text_buffer_0079d860+0x18], eax
    L0045a7e1:
            pop edi
            pop esi
            pop ebx
            add esp, 0x118
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
