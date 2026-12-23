/* Original assembly of DoFullyDetaching. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00438900
void C2_NAKED C2_HOOK_FASTCALL DoFullyDetaching(void) {
    __asm {
            mov eax, dword ptr [gNet_mode]
            sub esp, 0xc
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            je L00438919
            cmp eax, 2
            jne L00438a6c
    L00438919:
            mov eax, dword ptr [gNum_active_cars]
            mov dword ptr [esp + 0x14], 0
            test eax, eax
            jle L00438a6c
            mov ebp, offset gActive_car_list
    L00438933:
            mov eax, dword ptr [ebp]
            test eax, eax
            je L00438a52
            cmp dword ptr [eax + 0xc], 5
            jle L00438a52
            mov ebx, dword ptr [eax + 0x18d4]
            test ebx, ebx
            je L00438a52
            mov eax, dword ptr [ebx + 0x270]
            mov dword ptr [esp + 0x10], 0
            test eax, eax
            jle L00438a4b
            lea edi, [ebx + 0x27c]
    L00438972:
            mov eax, dword ptr [edi + 4]
            mov eax, dword ptr [eax + 0x24]
            cmp eax, 4
            ja L004389dc
            jmp dword ptr [eax*4 + 0x438a74]
            mov esi, 1
            jmp L004389de
            mov ecx, dword ptr [edi]
            call BitObjectIsSufficientlyOutsideCarObjectToDetach
            mov esi, eax
            call PDGetTotalTime
            mov ecx, eax
            mov eax, dword ptr [edi + 8]
            sub ecx, eax
            mov dword ptr [esp + 0x18], ecx
            fild dword ptr [esp + 0x18]
            fcomp dword ptr [gMax_detach_time_ms]
            fnstsw ax
            test ah, 1
            je L004389de
            lea eax, [ecx + ecx*4]
            lea ecx, [eax + eax*4]
            shl ecx, 2
            mov dword ptr [esp + 0x18], ecx
            fild dword ptr [esp + 0x18]
            fdiv dword ptr [gMax_detach_time_ms]
            call _ftol
            mov ecx, eax
            call PercentageChance
            and esi, eax
            jmp L004389de
    L004389dc:
            xor esi, esi
    L004389de:
            test esi, esi
            je L00438a31
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00438a27
            mov ecx, dword ptr [gCount_net_crush_full_detach_bit_list]
            xor esi, esi
            xor eax, eax
            test ecx, ecx
            jle L00438a17
            mov edx, dword ptr [edi]
            mov ecx, offset gNet_crush_full_detach_bit_list+0x4
    L00438a00:
            cmp dword ptr [ecx], edx
            je L00438a12
            inc eax
            add ecx, 0xc
            cmp eax, dword ptr [gCount_net_crush_full_detach_bit_list]
            jl L00438a00
            jmp L00438a17
    L00438a12:
            mov esi, 1
    L00438a17:
            test esi, esi
            jne L00438a31
            mov edx, dword ptr [edi]
            mov ecx, dword ptr [ebp]
            call SendFullyDetachBit
            jmp L00438a31
    L00438a27:
            mov edx, dword ptr [edi]
            mov ecx, dword ptr [ebp]
            call FullyDetachBit
    L00438a31:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [ebx + 0x270]
            inc eax
            add edi, 0x14
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L00438972
    L00438a4b:
            mov ecx, ebx
            call MungeDetachLists
    L00438a52:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gNum_active_cars]
            inc eax
            add ebp, 4
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L00438933
    L00438a6c:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
            _emit 0x8b
            _emit 0x89
            _emit 0x43
            _emit 0x00
            _emit 0x8b
            _emit 0x89
            _emit 0x43
            _emit 0x00
            _emit 0x84
            _emit 0x89
            _emit 0x43
            _emit 0x00
            _emit 0xdc
            _emit 0x89
            _emit 0x43
            _emit 0x00
            _emit 0x84
            _emit 0x89
            _emit 0x43
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
