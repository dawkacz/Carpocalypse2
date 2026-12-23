/* Original assembly of CheckCar. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c6a30
int C2_NAKED C2_HOOK_FASTCALL CheckCar(tPipe_chunk* pChunk_ptr, int pChunk_count, tU32 pTime) {
    __asm {
            sub esp, 0x1c
            push ebx
            push esi
            push edi
            mov edi, edx
            mov dword ptr [esp + 0xc], ecx
            call ARReplayForwards
            mov ebx, dword ptr [esp + 0x2c]
            test eax, eax
            mov eax, dword ptr [gOldest_time]
            je L004c6a5d
            cmp ebx, eax
            ja L004c6a65
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x1c
            ret 4
    L004c6a5d:
            cmp ebx, eax
            jae L004c6ba7
    L004c6a65:
            xor esi, esi
            test edi, edi
            jle L004c6ba7
    L004c6a6f:
            mov eax, dword ptr [esp + 0xc]
            mov ecx, dword ptr [eax]
            test ecx, 0xffffff00
            jne L004c6a84
            mov eax, offset gProgram_state+0xac
            jmp L004c6a94
    L004c6a84:
            mov edx, ecx
            and edx, 0xff
            shr ecx, 8
            call GetCarSpec
    L004c6a94:
            cmp eax, dword ptr [gCar_ptr]
            je L004c6aba
            mov edx, 5
            lea ecx, [esp + 0xc]
            call ARAdvanceChunkPtr
            inc esi
            cmp esi, edi
            jl L004c6a6f
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x1c
            ret 4
    L004c6aba:
            mov ecx, dword ptr [esp + 0xc]
            lea esi, [esp + 0x10]
            mov edx, dword ptr [ecx + 0x28]
            mov dword ptr [gCar_pos], edx
            mov edi, dword ptr [ecx + 0x2c]
            lea edx, [ecx + 4]
            mov dword ptr [gCar_pos+0x4], edi
            mov ecx, dword ptr [ecx + 0x30]
            push edx
            mov dword ptr [gCar_pos+0x8], ecx
            lea edx, [esp + 0x20]
            fld dword ptr [eax + 0x58]
            fmul dword ptr [gMatchFloat_0058a914]
            push esi
            push edx
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [eax + 0x5c]
            fmul dword ptr [gMatchFloat_0058a914]
            fstp dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x60]
            fmul dword ptr [gMatchFloat_0058a914]
            fstp dword ptr [esp + 0x24]
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x28]
            fadd dword ptr [gCar_pos]
            fxch st(1)
            fadd dword ptr [gCar_pos+0x4]
            fld dword ptr [esp + 0x30]
            fadd dword ptr [gCar_pos+0x8]
            fxch st(2)
            fst dword ptr [gCar_pos]
            fsub dword ptr [gReference_pos]
            fxch st(1)
            fst dword ptr [gCar_pos+0x4]
            fsub dword ptr [gReference_pos+0x4]
            fxch st(2)
            fst dword ptr [gCar_pos+0x8]
            fsub dword ptr [gReference_pos+0x8]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            faddp st(3), st(0)
            add esp, 0xc
            mov dword ptr [gTrigger_time], ebx
            faddp st(2), st(0)
            fxch st(1)
            fcomp dword ptr [gMax_distance]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004c6ba7
            mov eax, 1
            pop edi
            pop esi
            pop ebx
            add esp, 0x1c
            ret 4
    L004c6ba7:
            pop edi
            pop esi
            xor eax, eax
            pop ebx
            add esp, 0x1c
            ret 4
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
            nop
            nop
    }
}
