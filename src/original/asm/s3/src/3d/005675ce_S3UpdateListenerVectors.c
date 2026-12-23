/* Original assembly of S3UpdateListenerVectors. 3d.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005675ce
void C2_NAKED C2_HOOK_FASTCALL S3UpdateListenerVectors(void) {
    __asm {
            push ebp
            mov ebp, esp
            cmp dword ptr [gS3_listener_pos_ptr], 0
            je L005675f0
            mov eax, dword ptr [gS3_listener_pos_is_brender]
            push eax
            mov edx, dword ptr [gS3_listener_pos_ptr]
            mov ecx, offset gS3_listener_position_now
            call S3CopyVector3
    L005675f0:
            cmp dword ptr [gS3_listener_vel_ptr], 0
            je L00567612
            mov ecx, dword ptr [gS3_listener_vel_is_brender]
            push ecx
            mov edx, dword ptr [gS3_listener_vel_ptr]
            mov ecx, offset gS3_listener_vel_now
            call S3CopyVector3
            jmp L0056768e
    L00567612:
            fld dword ptr [gS3_listener_position_now]
            fsub dword ptr [gS3_listener_position_old]
            fimul dword ptr [gS3_delta_time]
            fdiv dword ptr [gMatchFloat_0058d4e0]
            fstp dword ptr [gS3_listener_vel_now]
            fld dword ptr [gS3_listener_position_now+0x4]
            fsub dword ptr [gS3_listener_position_old+0x4]
            fimul dword ptr [gS3_delta_time]
            fdiv dword ptr [gMatchFloat_0058d4e0]
            fstp dword ptr [gS3_listener_vel_now+0x4]
            fld dword ptr [gS3_listener_position_now+0x8]
            fsub dword ptr [gS3_listener_position_old+0x8]
            fimul dword ptr [gS3_delta_time]
            fdiv dword ptr [gMatchFloat_0058d4e0]
            fstp dword ptr [gS3_listener_vel_now+0x8]
            mov edx, dword ptr [gS3_listener_position_now]
            mov dword ptr [gS3_listener_position_old], edx
            mov eax, dword ptr [gS3_listener_position_now+0x4]
            mov dword ptr [gS3_listener_position_old+0x4], eax
            mov ecx, dword ptr [gS3_listener_position_now+0x8]
            mov dword ptr [gS3_listener_position_old+0x8], ecx
    L0056768e:
            cmp dword ptr [gS3_listener_left_ptr], 0
            je L005676b0
            mov edx, dword ptr [gS3_listener_left_is_brender]
            push edx
            mov edx, dword ptr [gS3_listener_left_ptr]
            mov ecx, offset gS3_listener_left_now
            call S3CopyVector3
            jmp L005676d8
    L005676b0:
            fld dword ptr [gS3_listener_position_now]
            fsub dword ptr [gMatchFloat_0058d50c]
            fstp dword ptr [gS3_listener_left_now]
            mov eax, dword ptr [gS3_listener_position_now+0x4]
            mov dword ptr [gS3_listener_left_now+0x4], eax
            mov ecx, dword ptr [gS3_listener_position_now+0x8]
            mov dword ptr [gS3_listener_left_now+0x8], ecx
    L005676d8:
            pop ebp
            ret
    }
}
