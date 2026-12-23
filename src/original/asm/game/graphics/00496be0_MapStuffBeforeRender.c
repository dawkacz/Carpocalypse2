/* Original assembly of MapStuffBeforeRender. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00496be0
void C2_NAKED C2_HOOK_FASTCALL MapStuffBeforeRender(void) {
    __asm {
            mov eax, dword ptr [gNet_mode]
            push esi
            xor esi, esi
            push edi
            cmp eax, esi
            mov dword ptr [gINT_0068d6f4], 0xffffffff
            je L00496c02
            mov eax, dword ptr [gCurrent_net_game]
            cmp dword ptr [eax + 0x74], 7
            je L00496c62
    L00496c02:
            cmp dword ptr [gPrevious_opponent_status], 8
            jne L00496c4e
            cmp dword ptr [gTarget_lock_car_1], esi
            je L00496c4e
            call PDGetTotalTime
            sub eax, dword ptr [gTime_oppobar_target_wasted]
            cmp eax, 0x9c4
            ja L00496c31
            mov dword ptr [gFLOAT_0074ab90], 0
            jmp L00496c68
    L00496c31:
            mov eax, dword ptr [gTarget_lock_enabled]
            mov dword ptr [gTarget_lock_car_2], esi
            cmp eax, esi
            mov dword ptr [gTarget_lock_car_1], esi
            je L00496c68
            mov dword ptr [gTarget_lock_enabled], esi
            jmp L00496c68
    L00496c4e:
            cmp dword ptr [gTarget_lock_enabled], esi
            je L00496c62
            mov dword ptr [gFLOAT_0074ab90], 0
            jmp L00496c68
    L00496c62:
            mov dword ptr [gTarget_lock_car_2], esi
    L00496c68:
            cmp dword ptr [gCurrent_race+0xf04], esi
            je L00496d74
            cmp dword ptr [gMap_view], 2
            jne L00496d74
            mov eax, dword ptr [gBack_screen]
            movsx ecx, word ptr [eax + 0x38]
            mov dword ptr [gBack_original_origin_x], ecx
            xor ecx, ecx
            movsx edx, word ptr [eax + 0x3a]
            mov dword ptr [gBack_original_origin_y], edx
            mov cx, word ptr [eax + 0x30]
            xor edx, edx
            mov dword ptr [gBack_original_base_x], ecx
            mov dx, word ptr [eax + 0x32]
            mov dword ptr [gBack_original_base_y], edx
            mov word ptr [eax + 0x38], si
            mov eax, dword ptr [gBack_screen]
            mov word ptr [eax + 0x3a], si
            mov ecx, dword ptr [gBack_screen]
            mov word ptr [ecx + 0x30], si
            mov edx, dword ptr [gBack_screen]
            mov word ptr [edx + 0x32], si
            mov edx, dword ptr [gCurrent_race+0xf04]
            cmp edx, esi
            je L00496d30
            cmp dword ptr [gGraf_data_index], esi
            je L00496d25
            mov ecx, 1
            call PossibleUnlock
            mov eax, dword ptr [gCurrent_race+0xf04]
            push 0x1e0
            push 0x280
            mov cx, word ptr [eax + 0x3a]
            mov dx, word ptr [eax + 0x38]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            push edx
            push eax
            mov ax, word ptr [ecx + 0x3a]
            mov dx, word ptr [ecx + 0x38]
            neg ax
            push eax
            neg dx
            call FRONTEND_Redraw
            jmp L00496d30
    L00496d25:
            mov ecx, dword ptr [gBack_screen]
            call DRPixelmapCopy
    L00496d30:
            mov eax, dword ptr [gCurrent_graf_data]
            mov edx, dword ptr [gMap_render_height_i]
            mov edi, dword ptr [gMap_render_width_i]
            push 1
            mov ecx, dword ptr [eax + 0x3ec]
            mov esi, dword ptr [eax + 0x3e8]
            mov eax, dword ptr [gMap_render_y_i]
            add edx, eax
            sub eax, ecx
            add edx, ecx
            mov ecx, dword ptr [gBack_screen]
            push edx
            mov edx, dword ptr [gMap_render_x_i]
            add edi, edx
            sub edx, esi
            add edi, esi
            push edi
            push eax
            call DimRectangleClipped
    L00496d74:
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
    }
}
