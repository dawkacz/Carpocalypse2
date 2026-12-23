/* Original assembly of FUN_0045acf0. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045acf0
void C2_NAKED C2_HOOK_FASTCALL FUN_0045acf0(void) {
    __asm {
            mov eax, dword ptr [gINT_0068b8e4]
            push ebx
            xor ebx, ebx
            push esi
            cmp eax, ebx
            push edi
            je L0045ad30
            mov eax, dword ptr [gAcc_poly_actor]
            mov dword ptr [gINT_0068b8e4], ebx
            cmp eax, ebx
            je L0045ae12
            cmp dword ptr [gRender_acc_poly_actor], ebx
            je L0045ae12
            push eax
            call BrActorRemove
            add esp, 4
            mov dword ptr [gRender_acc_poly_actor], ebx
            pop edi
            pop esi
            pop ebx
            ret
    L0045ad30:
            mov ecx, dword ptr [gProgram_state+0x64]
            push 0x15e
            mov edx, 0xa
            mov dword ptr [gINT_0068b8e4], 2
            call FUN_0044a8a0
            mov edi, offset gRace_head_ups
            mov esi, 0x78
    L0045ad59:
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
            jl L0045ad59
            push 0x43600000
            push 0x43020000
            push 0x42ec0000
            push 0x41000000
            call CreateAccentPolyActor
            cmp dword ptr [gHeadup_text_buffer_0079d880+0x8], ebx
            jne L0045ae12
            cmp dword ptr [gHeadup_text_buffer_0079d880+0x14], 5
            jge L0045adb4
            mov dword ptr [gHeadup_text_buffer_0079d880+0x14], 0xa
    L0045adb4:
            mov dword ptr [gHeadup_text_buffer_0079d880], ebx
            mov dword ptr [gHeadup_text_buffer_0079d880+0x8], ebx
            mov dword ptr [gHeadup_text_buffer_0079d880+0xc], ebx
            mov dword ptr [gHeadup_text_buffer_0079d880+0x18], ebx
            mov dword ptr [gHeadup_text_buffer_0079d880+0x4], ebx
            mov dword ptr [gHeadup_text_buffer_0079d880+0x10], 0x16
            xor edi, edi
    L0045adde:
            push 0x3c
            call malloc
            mov esi, eax
            add esp, 4
            cmp esi, ebx
            je L0045ae0c
            push edi
            push offset gMatchString_00596438
            push esi
            mov dword ptr [esi], ebx
            call sprintf
            add esp, 0xc
            mov edx, esi
            mov ecx, offset gHeadup_text_buffer_0079d880
            push ebx
            call FUN_0045a920
    L0045ae0c:
            inc edi
            cmp edi, 0xa
            jl L0045adde
    L0045ae12:
            pop edi
            pop esi
            pop ebx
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
    }
}
