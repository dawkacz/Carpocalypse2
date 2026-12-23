/* Original assembly of APTCPostCollision. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00416070
void C2_NAKED C2_HOOK_FASTCALL APTCPostCollision(void) {
    __asm {
            mov eax, dword ptr [gCar_flying]
            push esi
            test eax, eax
            push edi
            je L004160c0
            mov esi, dword ptr [gCar_to_view]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0xb4]
            fsub dword ptr [gF1000]
            fstp dword ptr [eax + 0xb4]
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esi + 0x10]
            add eax, 0x8c
            add ecx, 0x2c
            push eax
            push ecx
            call BrMatrix34Copy
            mov ecx, dword ptr [esi + 8]
            add esp, 8
            call PositionChildren
            mov ecx, dword ptr [esi + 8]
            xor edx, edx
            call SetCollisionInfoChildsDoNothing
    L004160c0:
            mov eax, dword ptr [gNum_active_cars]
            xor edi, edi
            test eax, eax
            jle L00416142
            mov esi, offset gActive_car_list
    L004160d0:
            mov ecx, dword ptr [esi]
            fld dword ptr [ecx + 0x4c8]
            fcomp qword ptr [gZero]
            fnstsw ax
            test ah, 0x40
            jne L0041611f
            fld dword ptr [ecx + 0x4c8]
            mov eax, dword ptr [ecx + 8]
            fdivr qword ptr [gZero]
            fld dword ptr [eax + 4]
            fmul st(0), st(1)
            fstp dword ptr [eax + 4]
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 8]
            fmul st(0), st(1)
            fstp dword ptr [eax + 8]
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0xc]
            fmul st(0), st(1)
            fstp dword ptr [eax + 0xc]
            mov ecx, dword ptr [ecx + 8]
            fld dword ptr [ecx + 0x10]
            fmul st(0), st(1)
            fstp dword ptr [ecx + 0x10]
            fstp st(0)
    L0041611f:
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0x12e8]
            test ecx, ecx
            je L00416135
            mov ecx, dword ptr [eax + 8]
            xor edx, edx
            call SetCollisionInfoChildsDoNothing
    L00416135:
            mov eax, dword ptr [gNum_active_cars]
            inc edi
            add esi, 4
            cmp edi, eax
            jl L004160d0
    L00416142:
            mov eax, dword ptr [gNum_cars_and_non_cars]
            xor edx, edx
            test eax, eax
            jle L00416173
            mov ecx, offset gActive_car_list
    L00416152:
            mov eax, dword ptr [ecx]
            add ecx, 4
            mov esi, dword ptr [eax + 8]
            mov edi, dword ptr [eax + 0x64]
            movsx esi, byte ptr [esi + 0x1dd]
            or edi, esi
            inc edx
            mov dword ptr [eax + 0x64], edi
            mov eax, dword ptr [gNum_cars_and_non_cars]
            cmp edx, eax
            jl L00416152
    L00416173:
            call UpdateCrushTimers
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00416186
            call UpdateCrushPainList
    L00416186:
            mov ecx, dword ptr [gList_collision_infos]
            call APTCPostCollisionTree
            pop edi
            pop esi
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
            nop
            nop
    }
}
