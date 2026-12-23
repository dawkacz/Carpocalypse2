/* Original assembly of RepairSmash. smash.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ef910
void C2_NAKED C2_HOOK_FASTCALL RepairSmash(tCar_spec* pCar_spec, tCar_crush_buffer_entry* pSmash_data) {
    __asm {
            push ecx
            push ebx
            push ebp
            push esi
            mov esi, edx
            xor ebp, ebp
            push edi
            cmp word ptr [esi + 0x38], bp
            mov edi, dword ptr [esi + 0x3c]
            mov dword ptr [esp + 0x10], esi
            mov ebx, ecx
            jbe L004ef9b3
    L004ef92c:
            mov eax, dword ptr [edi + 0x4c]
            test eax, eax
            je L004ef9a1
            dec eax
            mov edx, edi
            push eax
            mov ecx, ebx
            call ActuallyRepairSmash
            or edx, 0xffffffff
            xor eax, eax
            mov ecx, offset gRepair_animations
    L004ef948:
            cmp dword ptr [ecx], edi
            je L004ef95a
            add ecx, 0xc
            inc eax
            cmp ecx, offset gRepair_animations+0x12c
            jl L004ef948
            jmp L004ef95c
    L004ef95a:
            mov edx, eax
    L004ef95c:
            test edx, edx
            jge L004ef980
            xor eax, eax
            mov ecx, offset gRepair_animations
    L004ef967:
            cmp dword ptr [ecx], 0
            je L004ef97a
            add ecx, 0xc
            inc eax
            cmp ecx, offset gRepair_animations+0x12c
            jl L004ef967
            jmp L004ef97c
    L004ef97a:
            mov edx, eax
    L004ef97c:
            test edx, edx
            jl L004ef9a1
    L004ef980:
            lea esi, [eax + eax*2]
            shl esi, 2
            mov dword ptr [esi + gRepair_animations], edi
            call GetTotalTime
            mov dword ptr [esi + gRepair_animations+0x4], eax
            mov dword ptr [esi + gRepair_animations+0x8], ebx
            mov esi, dword ptr [esp + 0x10]
    L004ef9a1:
            xor eax, eax
            inc ebp
            mov ax, word ptr [esi + 0x38]
            add edi, 0x7c
            cmp ebp, eax
            jl L004ef92c
    L004ef9b3:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    }
}
