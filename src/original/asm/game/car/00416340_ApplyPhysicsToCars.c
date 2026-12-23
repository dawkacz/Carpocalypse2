/* Original assembly of ApplyPhysicsToCars. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00416340
void C2_NAKED C2_HOOK_FASTCALL ApplyPhysicsToCars(tU32 pLast_tick_time, tU32 pFrame_period) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [gFreeze_mechanics]
            push ebx
            push ebp
            push esi
            xor ebx, ebx
            mov esi, edx
            mov ebp, ecx
            cmp eax, ebx
            mov dword ptr [esp + 0x14], esi
            mov dword ptr [esp + 0x10], ebp
            jne L004164f7
            mov eax, dword ptr [gNet_mode]
            push edi
            cmp eax, 3
            jne L00416371
            call ForceRebuildActiveCarList
    L00416371:
            mov edx, dword ptr [gNum_active_cars]
            mov eax, dword ptr [gNum_active_non_cars]
            add eax, edx
            cmp edx, eax
            mov dword ptr [gNum_cars_and_non_cars], eax
            jge L0041639d
            mov ecx, eax
            lea edi, [edx*4 + gActive_car_list]
            sub ecx, edx
            mov esi, offset gActive_non_car_list
            rep movsd
            mov esi, dword ptr [esp + 0x18]
    L0041639d:
            cmp eax, ebx
            mov dword ptr [last_frame_start], ebp
            mov dword ptr [esp + 0x10], ebx
            jle L004164b9
            mov ebp, offset gActive_car_list
            or edi, 0xffffffff
    L004163b7:
            mov eax, dword ptr [gOver_shoot]
            mov esi, dword ptr [ebp]
            cmp eax, ebx
            je L004163d5
            mov ecx, dword ptr [esi + 8]
            cmp byte ptr [ecx + 0x1dd], bl
            je L004163d5
            mov eax, 1
            jmp L004163d7
    L004163d5:
            xor eax, eax
    L004163d7:
            cmp esi, ebx
            mov dword ptr [esi + 0x64], eax
            je L00416497
            cmp dword ptr [esi + 0xc], 5
            jle L00416497
            mov ecx, esi
            call RecordLastDamage
            cmp dword ptr [esi + 0xc], 6
            jne L0041642a
            cmp dword ptr [gStop_opponents_moving], ebx
            je L0041642a
            mov eax, dword ptr [esi + 0x12d0]
            mov dword ptr [esi + 0x12b8], ebx
            and eax, 0xfff3ffff
            mov dword ptr [esi + 0x12c0], ebx
            mov dword ptr [esi + 0x12d0], eax
            mov dword ptr [esi + 0x12dc], edi
            mov dword ptr [esi + 0x12e0], edi
    L0041642a:
            cmp dword ptr [esi + 0x11f8], ebx
            jne L00416458
            cmp dword ptr [gLast_car_to_skid], esi
            jne L00416445
            mov ecx, dword ptr [gSkid_tag]
            call DRS3StopSound
    L00416445:
            cmp dword ptr [gLast_car_to_skid+0x4], esi
            jne L00416458
            mov ecx, dword ptr [gSkid_tag+0x4]
            call DRS3StopSound
    L00416458:
            cmp dword ptr [esi + 0xc], 7
            jne L00416490
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [esp + 0x14]
            add edx, 0xfffffc18
            cmp dword ptr [eax + 0x268], edx
            jae L00416490
            mov eax, dword ptr [esi + 0x12d0]
            mov dword ptr [esi + 0x12dc], edi
            and eax, 0xf7f3ffff
            mov dword ptr [esi + 0x12e0], edi
            mov dword ptr [esi + 0x12d0], eax
    L00416490:
            mov ecx, esi
            call SetSmokeLastDamageLevel
    L00416497:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gNum_cars_and_non_cars]
            inc eax
            add ebp, 4
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004163b7
            mov ebp, dword ptr [esp + 0x14]
            mov esi, dword ptr [esp + 0x18]
    L004164b9:
            push esi
            mov edx, ebp
            mov ecx, offset gCar_physics_callbacks
            call PHILDoPhysics
            call TimeToSendData
            test eax, eax
            je L004164e5
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            call SendCarData
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            call SendMines
    L004164e5:
            mov edx, esi
            lea ecx, [esi + ebp]
            call FinishCars
            mov ecx, esi
            call CheckForDeAttachmentOfNonCars
            pop edi
    L004164f7:
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    }
}
