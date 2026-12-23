/* Original assembly of SelectNearestDrone. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004532e0
void C2_NAKED C2_HOOK_FASTCALL SelectNearestDrone(void) {
    __asm {
            sub esp, 0x10
            push ebx
            push ebp
            mov ebp, dword ptr [gDrone_specs]
            push esi
            push edi
            mov edi, dword ptr [gCount_drones]
            xor ecx, ecx
            mov dword ptr [esp + 0x10], 0x7f7fffff
            test edi, edi
            jle L0045336f
            mov esi, dword ptr [gProgram_state+0xbc]
            mov ebx, dword ptr [esp + 0x10]
            lea edx, [ebp + 0xec]
    L00453311:
            fld dword ptr [esi + 0x54]
            mov eax, dword ptr [edx]
            fld dword ptr [esi + 0x50]
            fsub dword ptr [eax + 0x50]
            fxch st(1)
            fsub dword ptr [eax + 0x54]
            fld dword ptr [esi + 0x58]
            fsub dword ptr [eax + 0x58]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp st(1)
            fld st(0)
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L00453360
            fstp dword ptr [esp + 0x10]
            mov ebx, ecx
            jmp L00453362
    L00453360:
            fstp st(0)
    L00453362:
            inc ecx
            add edx, 0x5d8
            cmp ecx, edi
            jl L00453311
            jmp L00453373
    L0045336f:
            mov ebx, dword ptr [esp + 0x10]
    L00453373:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gDrone_select_max_distance_squared]
            fnstsw ax
            test ah, 1
            je L00453437
            mov ecx, dword ptr [gSelected_drone_path_index]
            test ecx, ecx
            jl L004533aa
            mov eax, ecx
            shl eax, 5
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov edx, dword ptr [ebp + ecx*8 + 0xec]
            mov byte ptr [edx + 0x20], 4
    L004533aa:
            fld dword ptr [esp + 0x10]
            sub esp, 8
            mov dword ptr [gSelected_drone_path_index], ebx
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push ebx
            push offset gMatchFloat_00595500
            push offset gDrone_selection_buffer
            call sprintf
            add esp, 0x14
            xor edx, edx
            mov ecx, 4
            push offset gDrone_selection_buffer
            push -1
            push 0xbb8
            call NewTextHeadupSlot
            mov esi, dword ptr [gCount_drone_forms]
            xor eax, eax
            test esi, esi
            jle L0045344f
            mov edx, dword ptr [gSelected_drone_path_index]
            mov ecx, edx
            shl ecx, 5
            sub ecx, edx
            lea ecx, [ecx + ecx*2]
            lea edx, [edx + ecx*2]
            mov ecx, dword ptr [gDrone_specs]
            mov edx, dword ptr [ecx + edx*8 + 4]
            mov ecx, offset gDrone_forms
    L00453413:
            cmp edx, ecx
            je L0045342a
            inc eax
            add ecx, 0x88
            cmp eax, esi
            jl L00453413
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L0045342a:
            mov dword ptr [gSelected_drone_form_index], eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L00453437:
            push offset gMatchFloat_005954e8
            push -1
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
    L0045344f:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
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
    }
}
