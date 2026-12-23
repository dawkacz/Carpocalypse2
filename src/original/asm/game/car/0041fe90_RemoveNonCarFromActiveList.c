/* Original assembly of RemoveNonCarFromActiveList. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0041fe90
void C2_NAKED C2_HOOK_FASTCALL RemoveNonCarFromActiveList(br_actor* pActor) {
    __asm {
            push esi
            push edi
            mov edi, dword ptr [ecx + 0x5c]
            mov ecx, dword ptr [gNum_active_non_cars]
            xor esi, esi
            test ecx, ecx
            jle L0041fef9
            mov eax, offset gActive_non_car_list
    L0041fea6:
            cmp dword ptr [eax], edi
            je L0041feb5
            inc esi
            add eax, 4
            cmp esi, ecx
            jl L0041fea6
            pop edi
            pop esi
            ret
    L0041feb5:
            dec ecx
            mov dword ptr [gNum_active_non_cars], ecx
            mov ecx, dword ptr [edi + 8]
            call PHILRemoveObject
            mov ecx, dword ptr [gNum_active_non_cars]
            cmp esi, ecx
            jge L0041fee2
            lea eax, [esi*4 + gActive_non_car_list]
            sub ecx, esi
    L0041fed7:
            mov edx, dword ptr [eax + 4]
            mov dword ptr [eax], edx
            add eax, 4
            dec ecx
            jne L0041fed7
    L0041fee2:
            mov dword ptr [edi + 0xc], 0
            mov eax, dword ptr [gCar_to_view]
            cmp eax, edi
            jne L0041fef9
            xor ecx, ecx
            call FUN_0040e530
    L0041fef9:
            pop edi
            pop esi
            ret
            nop
            nop
            nop
            nop
    }
}
