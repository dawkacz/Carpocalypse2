/* Original assembly of ScanCarsPositions. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c6920
void C2_NAKED C2_HOOK_FASTCALL ScanCarsPositions(tCar_spec* pCar, br_vector3* pSource_pos, br_scalar pMax_distance_sqr, tU32 pOffset_time, tU32 pTime_period, br_vector3* pCar_pos, tU32* pTime_returned) {
    __asm {
            push ecx
            push esi
            push edi
            mov esi, edx
            mov edi, ecx
            call ARGetPipePlayPtr
            mov dword ptr [esp + 8], eax
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [gTrigger_time], 0
            mov dword ptr [gMax_distance], eax
            mov ecx, dword ptr [esi]
            mov dword ptr [gReference_pos], ecx
            mov edx, dword ptr [esi + 4]
            mov dword ptr [gReference_pos+0x4], edx
            mov eax, dword ptr [esi + 8]
            mov dword ptr [gReference_pos+0x8], eax
            mov dword ptr [gCar_ptr], edi
            call ARReplayForwards
            test eax, eax
            je L004c6989
            call GetTotalTime
            mov ecx, dword ptr [esp + 0x14]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x18]
            add ecx, eax
            mov dword ptr [gOldest_time], eax
            mov dword ptr [gYoungest_time], ecx
            jmp L004c69a4
    L004c6989:
            call GetTotalTime
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x18]
            sub eax, edx
            mov dword ptr [gOldest_time], eax
            sub eax, ecx
            mov dword ptr [gYoungest_time], eax
    L004c69a4:
            push offset CarTimeout
            push offset CheckCar
            call GetTotalTime
            mov edx, 5
            lea ecx, [esp + 0x10]
            push eax
            call ARScanBuffer
            mov eax, dword ptr [gCar_pos]
            mov ecx, dword ptr [esp + 0x1c]
            mov edx, ecx
            mov dword ptr [edx], eax
            mov eax, dword ptr [gCar_pos+0x4]
            mov dword ptr [edx + 4], eax
            mov eax, dword ptr [gCar_pos+0x8]
            mov dword ptr [edx + 8], eax
            _emit 0xd9
        _emit 0x01
            fcomp dword ptr [gMatchFloat_0058a910]
            fnstsw ax
            test ah, 0x41
            jne L004c6a12
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [gInitial_position]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fxch st(2)
            _emit 0xd9
        _emit 0x19
            fsub dword ptr [gInitial_position+0x4]
            fstp dword ptr [ecx + 4]
            fsub dword ptr [gInitial_position+0x8]
            fstp dword ptr [ecx + 8]
    L004c6a12:
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [gTrigger_time]
            pop edi
            pop esi
            mov dword ptr [ecx], edx
            pop ecx
            ret 0x14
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
