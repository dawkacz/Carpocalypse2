/* Original assembly of DroneStateFuncReset. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044cc70
void C2_NAKED C2_HOOK_FASTCALL DroneStateFuncReset(tDrone_spec* pDrone, tDroneStateFuncState state) {
    __asm {
            push ebx
            mov eax, edx
            xor ebx, ebx
            push ebp
            push esi
            sub eax, ebx
            push edi
            mov ebp, ecx
            je L0044cd25
            dec eax
            je L0044cca0
            sub eax, 3
            jne L0044cfbb
            push offset gMatchFloat_00594950
            call DoNotDprintf
            add esp, 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0044cca0:
            push offset gMatchFloat_00594934
            call DoNotDprintf
            mov eax, dword ptr [gShow_drone_paths]
            add esp, 4
            cmp eax, ebx
            jne L0044cfbb
            mov eax, dword ptr [ebp + 0x38]
            mov ecx, dword ptr [ebp]
            push 2
            push eax
            push ecx
            push 0x5948f8
            call DoNotDprintf
            mov eax, dword ptr [ebp + 0x38]
            add esp, 0x10
            cmp eax, 2
            je L0044cfbb
            mov eax, dword ptr [eax*4 + gDrone_state_functions]
            cmp eax, ebx
            je L0044ccf1
            mov edx, 4
            mov ecx, ebp
            call eax
    L0044ccf1:
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            mov eax, dword ptr [ebp + 0x3c]
            mov ecx, dword ptr [ebp + 0x38]
            mov dword ptr [ebp + 0x30], edx
            mov dword ptr [ebp + 0x40], eax
            mov dword ptr [ebp + 0x3c], ecx
            mov dword ptr [ebp + 0x38], 2
            mov eax, dword ptr [gDrone_state_functions+0x8]
            cmp eax, ebx
            je L0044cfbb
            xor edx, edx
            mov ecx, ebp
            call eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0044cd25:
            push offset gMatchFloat_005948dc
            call DoNotDprintf
            mov edx, dword ptr [ebp + 0xec]
            add esp, 4
            cmp byte ptr [edx + 0x20], 4
            jne L0044cd6d
            mov eax, dword ptr [ebp]
            push eax
            push 0x5948c8
            call DoNotDprintf
            mov eax, dword ptr [gCount_rendered_drones]
            add esp, 8
            dec eax
            xor edx, edx
            mov dword ptr [gCount_rendered_drones], eax
            mov ecx, dword ptr [ebp + 0xec]
            mov byte ptr [ecx + 0x20], 1
            mov ecx, ebp
            call PipeSingleDroneRender
    L0044cd6d:
            cmp byte ptr [ebp + 0x44], bl
            je L0044ce3b
            mov byte ptr [ebp + 0x44], bl
            mov ecx, dword ptr [gCount_active_drones]
            dec ecx
            mov dword ptr [gCount_active_drones], ecx
            mov edx, dword ptr [ebp + 0xec]
            cmp byte ptr [edx + 0x20], 4
            jne L0044cdc1
            mov eax, dword ptr [ebp]
            push eax
            push 0x5948c8
            call DoNotDprintf
            mov eax, dword ptr [gCount_rendered_drones]
            add esp, 8
            dec eax
            xor edx, edx
            mov dword ptr [gCount_rendered_drones], eax
            mov ecx, dword ptr [ebp + 0xec]
            mov byte ptr [ecx + 0x20], 1
            mov ecx, ebp
            call PipeSingleDroneRender
    L0044cdc1:
            lea ecx, [ebp + 0xf8]
            call PHILRemoveObject
            mov edx, dword ptr [ebp + 0x38]
            mov eax, dword ptr [edx*4 + gDrone_state_functions]
            cmp eax, ebx
            je L0044cde3
            mov edx, 2
            mov ecx, ebp
            call eax
    L0044cde3:
            mov eax, dword ptr [ebp + 0x38]
            mov ecx, dword ptr [ebp]
            mov edx, dword ptr [gFrame]
            push eax
            push ecx
            push edx
            push 0x594898
            call DoNotDprintf
            mov eax, dword ptr [ebp + 0xec]
            add esp, 0x10
            add eax, 0x50
            sub esp, 8
            sub esp, 8
            fld dword ptr [eax + 8]
            fstp qword ptr [esp + 8]
            fld dword ptr [eax + 4]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            _emit 0xd9
        _emit 0x00
            mov eax, dword ptr [gFrame]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push 0x59488c
            push eax
            push 0x594870
            call DoNotDprintf
            add esp, 0x24
    L0044ce3b:
            push offset gMatchFloat_00594840
            call DoNotDprintf
            mov ax, word ptr [ebp + 8]
            or ecx, 0xffffffff
            mov word ptr [ebp + 0xa], ax
            mov word ptr [ebp + 0xe], cx
            movsx eax, ax
            mov word ptr [ebp + 0xc], cx
            mov dword ptr [ebp + 0x14], ebx
            lea ecx, [eax + eax*8]
            mov dword ptr [ebp + 0x10], ebx
            mov dword ptr [ebp + 0x18], ebx
            mov dword ptr [ebp + 0x1c], ebx
            lea edx, [eax + ecx*2]
            mov dword ptr [ebp + 0x20], ebx
            mov ecx, dword ptr [gDrone_path_nodes]
            add esp, 4
            lea eax, [eax + edx*4]
            shl eax, 2
            mov edx, dword ptr [ecx + eax]
            mov dword ptr [ebp + 0x24], edx
            mov ecx, dword ptr [gDrone_path_nodes]
            mov edx, dword ptr [ecx + eax + 4]
            mov dword ptr [ebp + 0x28], edx
            mov ecx, dword ptr [gDrone_path_nodes]
            mov edx, dword ptr [ecx + eax + 8]
            mov eax, 0x3f800000
            mov dword ptr [ebp + 0xe4], eax
            mov dword ptr [ebp + 0x48], eax
            mov eax, dword ptr [ebp + 0xf4]
            mov dword ptr [ebp + 0x2c], edx
            cmp eax, ebx
            mov dword ptr [ebp + 0xdc], ebx
            jl L0044cf36
            mov ecx, dword ptr [ebp + 4]
            mov edx, dword ptr [ecx + 0x84]
            mov ecx, dword ptr [ecx + 0x78]
            mov eax, dword ptr [edx + eax*4]
            mov edx, dword ptr [gDroneStorage+0x2c]
            mov edx, dword ptr [edx + ecx*4]
            mov edi, dword ptr [eax + 8]
            mov ecx, dword ptr [edx + 0xc]
            mov dword ptr [eax + 0xc], ecx
            mov cx, word ptr [edx + 0x12]
            mov word ptr [eax + 0x12], cx
            xor ecx, ecx
            mov cx, word ptr [eax + 0x10]
            mov esi, dword ptr [edx + 8]
            lea ecx, [ecx + ecx*4]
            shl ecx, 3
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov eax, dword ptr [ebp + 4]
            mov edx, dword ptr [ebp + 0xf4]
            mov ecx, dword ptr [eax + 0x80]
            mov byte ptr [ecx + edx], bl
            mov eax, dword ptr [ebp + 4]
            mov edx, dword ptr [ebp + 0xf0]
            mov dword ptr [ebp + 0xf4], 0xffffffff
            mov ecx, dword ptr [eax + 0x78]
            mov eax, dword ptr [gDroneStorage+0x2c]
            mov ecx, dword ptr [eax + ecx*4]
            mov dword ptr [edx + 0x18], ecx
    L0044cf36:
            mov edx, dword ptr [ebp + 4]
            mov ecx, dword ptr [ebp + 0xec]
            add ecx, 0x50
            mov eax, dword ptr [edx + 0x10]
            call dword ptr [eax*4 + gDrone_form_within_rendering_distance_functions]
            mov ecx, ebp
            mov byte ptr [ebp + 0x45], al
            mov dword ptr [ebp + 0x5d4], ebx
            call PipeDroneMatrix
            movsx eax, word ptr [ebp + 8]
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            mov ecx, dword ptr [ebp + 0xec]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            mov eax, dword ptr [edx + eax*4]
            mov dword ptr [ecx + 0x50], eax
            movsx eax, word ptr [ebp + 8]
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            mov ecx, dword ptr [ebp + 0xec]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            mov eax, dword ptr [edx + eax*4 + 4]
            mov dword ptr [ecx + 0x54], eax
            movsx eax, word ptr [ebp + 8]
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            mov ecx, dword ptr [ebp + 0xec]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            mov eax, dword ptr [edx + eax*4 + 8]
            mov dword ptr [ecx + 0x58], eax
    L0044cfbb:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    }
}
