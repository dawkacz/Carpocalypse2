/* Original assembly of AddRepulseLink. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004da870
void C2_NAKED C2_HOOK_FASTCALL AddRepulseLink(tU32 pTime, tCar_spec* pCar, tCar_spec* pVictim_car, br_vector3* pOrigin, br_vector3* pVictim, float pField_0x18, float pField_0x1c) {
    __asm {
            push ecx
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x14]
            mov dword ptr [esp + 8], ecx
            push esi
            push edi
            or ecx, 0xffffffff
            mov ebx, 0x7fffffff
            xor edi, edi
            mov esi, offset gRepulse_links
    L004da88c:
            mov eax, dword ptr [esi]
            test eax, eax
            je L004da8a8
            cmp eax, ebx
            jae L004da89a
            mov ebx, eax
            mov ebp, edi
    L004da89a:
            add esi, 0x28
            inc edi
            cmp esi, offset gRace_powerup_respawn_bools
            jl L004da88c
            jmp L004da8aa
    L004da8a8:
            mov ecx, edi
    L004da8aa:
            test ecx, ecx
            jge L004da8b0
            mov ecx, ebp
    L004da8b0:
            lea eax, [ecx + ecx*4]
            mov ecx, dword ptr [esp + 0x1c]
            shl eax, 3
            pop edi
            pop esi
            mov dword ptr [eax + gRepulse_links+0x4], ecx
            mov ecx, dword ptr [esp + 0x18]
            mov dword ptr [eax + gRepulse_links+0x8], ecx
            mov ecx, dword ptr [esp + 8]
            mov dword ptr [eax + gRepulse_links], ecx
            mov ecx, dword ptr [esp + 0x1c]
            mov dword ptr [eax + gRepulse_links+0x10], 0xffffffff
            mov dword ptr [eax + gRepulse_links+0x18], ecx
            mov ecx, dword ptr [esp + 0x20]
            pop ebp
            mov dword ptr [eax + gRepulse_links+0x1c], ecx
            mov dword ptr [eax + gRepulse_links+0x20], edx
            mov edx, dword ptr [esp + 0xc]
            pop ebx
            mov dword ptr [eax + gRepulse_links+0x24], edx
            pop ecx
            ret 0x14
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
