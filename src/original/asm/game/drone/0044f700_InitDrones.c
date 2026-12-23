/* Original assembly of InitDrones. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044f700
void C2_NAKED C2_HOOK_FASTCALL InitDrones(tRace_info* pRace_info) {
    __asm {
            push ebp
            mov ebp, esp
            and esp, 0xfffffff8
            sub esp, 8
            mov eax, dword ptr [gCount_drones]
            push ebx
            push ebp
            push esi
            push edi
            xor ebx, ebx
            mov edi, 1
            cmp eax, ebx
            mov dword ptr [gDrones_unmodified], edi
            mov dword ptr [gCount_rendered_drones], ebx
            mov dword ptr [gCurrent_selected_drone], ebx
            mov dword ptr [gINT_006820d4], ebx
            mov dword ptr [gINT_006844fc], ebx
            mov dword ptr [gINT_00681fb0], ebx
            mov dword ptr [esp + 0x10], ebx
            jle L0044f96b
            xor ebp, ebp
            mov dword ptr [esp + 0x14], ebp
            jmp L0044f756
    L0044f751:
            mov edi, 1
    L0044f756:
            mov eax, dword ptr [gDrone_specs]
            push edi
            mov ecx, dword ptr [eax + ebp + 0x38]
            mov edx, dword ptr [eax + ebp]
            lea esi, [eax + ebp]
            push ecx
            push edx
            push 0x5948f8
            call DoNotDprintf
            mov eax, dword ptr [esi + 0x38]
            add esp, 0x10
            cmp eax, edi
            je L0044f7b6
            mov eax, dword ptr [eax*4 + gDrone_state_functions]
            cmp eax, ebx
            je L0044f790
            mov edx, 4
            mov ecx, esi
            call eax
    L0044f790:
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            mov ecx, dword ptr [esi + 0x3c]
            mov edx, dword ptr [esi + 0x38]
            mov dword ptr [esi + 0x30], eax
            mov dword ptr [esi + 0x40], ecx
            mov dword ptr [esi + 0x3c], edx
            mov dword ptr [esi + 0x38], edi
            mov eax, dword ptr [gDrone_state_functions+0x4]
            cmp eax, ebx
            je L0044f7b6
            xor edx, edx
            mov ecx, esi
            call eax
    L0044f7b6:
            mov eax, dword ptr [gDrone_specs]
            mov ecx, dword ptr [eax + ebp + 4]
            lea esi, [eax + ebp]
            cmp dword ptr [ecx + 0x10], edi
            jne L0044f94a
            cmp dword ptr [gShow_drone_paths], ebx
            jne L0044f94a
            cmp byte ptr [esi + 0x44], bl
            jne L0044f94a
            mov edx, ecx
            test byte ptr [edx + 0x2c], 4
            jne L0044f7f5
            cmp dword ptr [gCount_active_drones], 0xc
            jge L0044f94a
    L0044f7f5:
            mov ecx, dword ptr [esi + 0x34]
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            add ecx, 0x3e8
            cmp eax, ecx
            jbe L0044f85a
            mov ecx, esi
            mov dword ptr [esi + 0x34], eax
            call InitDroneCollisionObject
            mov edi, dword ptr [gList_collision_infos]
            lea ebp, [esi + 0xf8]
            cmp edi, ebx
            je L0044f84f
    L0044f821:
            cmp ebp, edi
            je L0044f832
            mov edx, edi
            mov ecx, ebp
            call TestObjectOverlap
            test eax, eax
            jne L0044f847
    L0044f832:
            mov edi, dword ptr [edi + 0x220]
            cmp edi, ebx
            jne L0044f821
            mov ebp, dword ptr [esp + 0x14]
            mov eax, 1
            jmp L0044f85c
    L0044f847:
            mov ebp, dword ptr [esp + 0x14]
            xor eax, eax
            jmp L0044f85c
    L0044f84f:
            mov ebp, dword ptr [esp + 0x14]
            mov eax, 1
            jmp L0044f85c
    L0044f85a:
            xor eax, eax
    L0044f85c:
            cmp eax, ebx
            je L0044f94a
            lea edi, [esi + 0xf8]
            mov ecx, edi
            call PHILAddObject
            cmp eax, ebx
            jne L0044f94a
            push 0x3ff00000
            push ebx
            push ebx
            push edi
            call PHILSetObjectProperty
            add esp, 0x10
            push 1
            push 3
            push edi
            call PHILSetObjectProperty
            add esp, 0xc
            push 1
            push 7
            push edi
            call PHILSetObjectProperty
            add esp, 0xc
            push 1
            push 6
            push edi
            call PHILSetObjectProperty
            mov edx, dword ptr [esi + 0xec]
            add esp, 0xc
            add edx, 0x2c
            lea eax, [esi + 0x184]
            push edx
            push eax
            call BrMatrix34Copy
            mov ecx, dword ptr [esi + 4]
            mov byte ptr [esi + 0x44], 1
            add esp, 8
            test byte ptr [ecx + 0x2c], 4
            jne L0044f8dc
            inc dword ptr [gCount_active_drones]
    L0044f8dc:
            mov edx, dword ptr [esi + 0x38]
            mov eax, dword ptr [edx*4 + gDrone_state_functions]
            cmp eax, ebx
            je L0044f8f3
            mov edx, 3
            mov ecx, esi
            call eax
    L0044f8f3:
            mov eax, dword ptr [esi + 0x38]
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [gFrame]
            push eax
            push ecx
            push edx
            push offset gMatchFloat_00594dc8
            call DoNotDprintf
            mov esi, dword ptr [esi + 0xec]
            add esp, 0x10
            add esi, 0x50
            sub esp, 8
            sub esp, 8
            mov eax, dword ptr [gFrame]
            fld dword ptr [esi + 8]
            fstp qword ptr [esp + 8]
            fld dword ptr [esi + 4]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            _emit 0xd9
        _emit 0x06
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchString_00594dc0
            push eax
            push 0x594870
            call DoNotDprintf
            add esp, 0x24
    L0044f94a:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gCount_drones]
            inc eax
            add ebp, 0x5d8
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], ebp
            jl L0044f751
    L0044f96b:
            pop edi
            pop esi
            pop ebp
            pop ebx
            mov esp, ebp
            pop ebp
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
            nop
    }
}
