/* Original assembly of DoGibShower. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ccb10
void C2_NAKED C2_HOOK_FASTCALL DoGibShower(tU32 pFragment_owner, tU32 pTime, tU32 pSeed, float pForce, int pStarting_size, br_vector3* pInitial_position, br_vector3* pInitial_velocity, br_vector3* pDirection) {
    __asm {
            sub esp, 0xc
            push ebp
            mov dword ptr [esp + 8], edx
            mov dword ptr [esp + 4], ecx
            call rand
            mov dword ptr [esp + 0xc], eax
            mov eax, dword ptr [esp + 0x14]
            push eax
            call srand
            mov eax, dword ptr [esp + 0x20]
            mov edx, dword ptr [gGiblet_sizes]
            add esp, 4
            mov dword ptr [esp + 0x14], eax
            lea ecx, [eax + eax*2]
            lea ebp, [edx + ecx*8]
            mov ecx, dword ptr [gGiblet_size_count]
            cmp eax, ecx
            jge L004ccc20
            push edi
            push esi
            push ebx
    L004ccb57:
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [ebp + 4]
            fnstsw ax
            test ah, 1
            jne L004ccc03
            fld dword ptr [esp + 0x24]
            fsub dword ptr [ebp + 4]
            fdiv dword ptr [ebp + 8]
            fsub dword ptr [gFLOAT_0058a9c8]
            call _ftol
            mov ebx, eax
            xor eax, eax
            mov al, byte ptr [ebp + 1]
            cmp ebx, eax
            jle L004ccb8b
            mov ebx, eax
    L004ccb8b:
            xor edi, edi
            test ebx, ebx
            jle L004ccc03
    L004ccb91:
            xor edx, edx
            push 2
            mov dl, byte ptr [ebp + 2]
            xor ecx, ecx
            dec edx
            call IRandomBetween
            mov ecx, dword ptr [ebp + eax*4 + 0xc]
            mov edx, dword ptr [esp + 0x14]
            call FindShrapnelFragment
            mov esi, eax
            test esi, esi
            je L004ccc03
            mov eax, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x2c]
            push 0
            push 0
            push 0
            push eax
            push ecx
            mov ecx, dword ptr [esi]
            push 0
            mov edx, offset gGiblet_initial_position
            call PositionFragment
            fstp dword ptr [esp + 0x28]
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x34]
            push 0
            push 0
            push offset gZero_vector__smash
            push edx
            push offset gGiblet_min_max_time
            push eax
            push ecx
            mov edx, offset gGiblet_initial_speed
            mov ecx, esi
            call InitFragmentSpeed
            inc edi
            cmp edi, ebx
            jl L004ccb91
    L004ccc03:
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [gGiblet_size_count]
            inc eax
            add ebp, 0x18
            cmp eax, ecx
            mov dword ptr [esp + 0x20], eax
            jl L004ccb57
            pop ebx
            pop esi
            pop edi
    L004ccc20:
            mov edx, dword ptr [esp + 0xc]
            push edx
            call srand
            add esp, 4
            pop ebp
            add esp, 0xc
            ret 0x18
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
