/* Original assembly of DoOpponentStatusHeadup. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00494900
void C2_NAKED C2_HOOK_FASTCALL DoOpponentStatusHeadup(void) {
    __asm {
            mov eax, dword ptr [gLit_op_stat]
            sub esp, 0x204
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            jne L00494922
            mov ecx, offset gMatchString_00659b58
            call LoadPixelmap
            mov dword ptr [gLit_op_stat], eax
    L00494922:
            mov ecx, dword ptr [gBack_screen]
            xor edx, edx
            mov dl, byte ptr [ecx + 0x2c]
            mov ecx, eax
            call BRPM_convert
            mov edx, offset gOppo_stat_flash_change_1
            mov ecx, 0xfa
            push offset gOppo_stat_flash_state_1
            call Flash
            mov eax, dword ptr [gTarget_lock_enabled]
            mov ebx, 6
            test eax, eax
            je L004949a4
            push offset gOppo_stat_flash_state_2
            mov edx, offset gOppo_stat_flash_change_2
            mov ecx, 0x1f4
            call Flash
            test eax, eax
            je L004949a4
            mov eax, dword ptr [gBack_screen]
            xor edx, edx
            mov ecx, 0xfd
            mov dx, word ptr [eax + 0x34]
            push edx
            call GetMiscString
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            push offset gFonts+0x5360
            mov ecx, dword ptr [eax + 0x4dc]
            mov edx, dword ptr [eax + 0x4d8]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            jmp L004949e8
    L004949a4:
            mov eax, dword ptr [gTarget_lock_car_2]
            test eax, eax
            je L004949b9
            mov ecx, dword ptr [eax + 0xc]
            cmp ecx, ebx
            mov ecx, 0xf7
            jne L004949be
    L004949b9:
            mov ecx, 0xf6
    L004949be:
            call GetMiscString
            mov ecx, dword ptr [gBack_screen]
            xor edx, edx
            mov dx, word ptr [ecx + 0x34]
            push edx
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            push offset gFonts+0x5360
            mov edx, dword ptr [eax + 0x4dc]
            push edx
            mov edx, dword ptr [eax + 0x4d8]
    L004949e8:
            call DRPixelmapText
            mov ecx, dword ptr [gBack_screen]
            xor eax, eax
            mov ax, word ptr [ecx + 0x34]
            mov ecx, 0xf8
            push eax
            call GetMiscString
            mov ecx, dword ptr [gBack_screen]
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            push offset gFonts+0x5360
            mov edx, dword ptr [eax + 0x4e4]
            push edx
            mov edx, dword ptr [eax + 0x4e0]
            call DRPixelmapText
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            jne L00494a6a
            mov ecx, dword ptr [gBack_screen]
            xor eax, eax
            mov ax, word ptr [ecx + 0x34]
            mov ecx, 0xf9
            push eax
            call GetMiscString
            mov ecx, dword ptr [gBack_screen]
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            push offset gFonts+0x5360
            mov edx, dword ptr [eax + 0x4ec]
            push edx
            mov edx, dword ptr [eax + 0x4e8]
            call DRPixelmapText
    L00494a6a:
            mov ecx, dword ptr [gTarget_lock_car_2]
            test ecx, ecx
            je L00494f30
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00494a91
            call NetPlayerFromCar
            mov edi, eax
            lea edx, [esp + 0x14]
            add edi, 0x28
            jmp L00494ab2
    L00494a91:
            xor eax, eax
            mov ax, word ptr [ecx + 0x80]
            mov edx, eax
            mov ecx, eax
            and edx, 0xff
            shr ecx, 8
            call GetDriverName
            lea edx, [esp + 0x14]
            mov edi, eax
    L00494ab2:
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            xor edx, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            lea eax, [esp + 0x14]
            and ecx, 3
            rep movsb
            mov ecx, dword ptr [gBack_screen]
            mov dx, word ptr [ecx + 0x34]
            push edx
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            push offset gFonts+0x5360
            mov edx, dword ptr [eax + 0x4f4]
            push edx
            mov edx, dword ptr [eax + 0x4f0]
            call DRPixelmapText
            mov eax, dword ptr [gCurrent_graf_data]
            mov edx, dword ptr [gCar_icons_model_actor]
            push 0
            add edx, 0x2c
            mov ecx, dword ptr [eax + 0x4fc]
            neg ecx
            mov dword ptr [esp + 0x14], ecx
            push ecx
            fild dword ptr [esp + 0x18]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fild dword ptr [eax + 0x4f8]
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push edx
            call BrMatrix34Translate
            mov eax, dword ptr [gTarget_lock_car_2]
            add esp, 0x10
            mov ecx, dword ptr [eax]
            mov eax, dword ptr [gCar_icons_model_actor]
            push 8
            mov edx, dword ptr [ecx*8 + gCar_icons+0x4]
            mov ecx, dword ptr [eax + 0x1c]
            mov edx, dword ptr [edx*4 + gTexture_maps]
            mov dword ptr [ecx + 0x40], edx
            mov eax, dword ptr [gCar_icons_model_actor]
            mov ecx, dword ptr [eax + 0x1c]
            push ecx
            call BrMaterialUpdate
            mov edx, dword ptr [gTarget_lock_car_2]
            add esp, 8
            mov eax, dword ptr [edx]
            mov edx, dword ptr [gCar_icons_model_actor]
            mov ecx, dword ptr [eax*8 + gCar_icons]
            mov dword ptr [edx + 0x18], ecx
            mov ecx, dword ptr [gCar_icons_model_actor]
            call RenderThisHeadup
            mov ecx, dword ptr [gTarget_lock_car_2]
            test ecx, ecx
            je L00494f30
            call GetAverageCrushLevel
            mov esi, eax
            lea eax, [esp + 0x14]
            push esi
            push offset gMatchString_00655b3c
            push eax
            mov dword ptr [esp + 0x1c], esi
            call sprintf
            mov ecx, dword ptr [gBack_screen]
            xor edx, edx
            add esp, 0xc
            lea eax, [esp + 0x14]
            mov dx, word ptr [ecx + 0x34]
            push edx
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            push offset gFonts+0x5360
            mov edx, dword ptr [eax + 0x504]
            push edx
            mov edx, dword ptr [eax + 0x500]
            call DRPixelmapText
            push 0xa
            push esi
            call sub_576c00
            mov eax, dword ptr [gLit_op_stat_actor]
            add esp, 8
            test eax, eax
            jne L00494c11
            mov eax, dword ptr [gCurrent_graf_data]
            mov edx, dword ptr [eax + 0x50c]
            mov ecx, dword ptr [eax + 0x508]
            add edx, 2
            call BuildOppoBar
    L00494c11:
            test esi, esi
            jle L00494cab
            cmp esi, 0x64
            jle L00494c27
            mov esi, 0x64
            mov dword ptr [esp + 0x10], esi
    L00494c27:
            mov eax, dword ptr [gLit_op_stat_actor]
            mov edx, esi
            fild dword ptr [esp + 0x10]
            mov ecx, dword ptr [eax + 0x18]
            push 0x40
            shl edx, 8
            mov eax, dword ptr [ecx + 8]
            sub edx, esi
            push ecx
            _emit 0xd9
        _emit 0x00
            fadd st(0), st(1)
            fstp dword ptr [eax + 0x28]
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x50]
            fadd st(0), st(1)
            fstp dword ptr [eax + 0x78]
            mov eax, 0x51eb851f
            mov esi, dword ptr [ecx + 8]
            imul edx
            fstp st(0)
            sar edx, 5
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            or al, 0xff
            sub al, dl
            mov byte ptr [esi + 0x3d], al
            mov esi, dword ptr [ecx + 8]
            mov byte ptr [esi + 0x3e], dl
            mov esi, dword ptr [ecx + 8]
            mov byte ptr [esi + 0x3f], 0
            mov esi, dword ptr [ecx + 8]
            mov byte ptr [esi + 0x8d], al
            mov eax, dword ptr [ecx + 8]
            mov byte ptr [eax + 0x8e], dl
            mov edx, dword ptr [ecx + 8]
            mov byte ptr [edx + 0x8f], 0
            call BrModelUpdate
            mov ecx, dword ptr [gLit_op_stat_actor]
            add esp, 8
            call RenderThisHeadup
    L00494cab:
            mov ecx, dword ptr [gTarget_lock_car_2]
            test ecx, ecx
            je L00494f30
            cmp dword ptr [ecx + 0xc], ebx
            jne L00494f30
            call GetOpponentStatus
            mov ecx, dword ptr [gTarget_lock_car_1]
            mov esi, eax
            mov eax, dword ptr [gTarget_lock_car_2]
            cmp ecx, eax
            jne L00494ce8
            cmp dword ptr [gPrevious_opponent_status], esi
            jne L00494ce8
            mov edi, dword ptr [gOppo_stat_message_index]
            jmp L00494d04
    L00494ce8:
            lea eax, [esi + esi*4]
            lea ecx, [esi + eax*2]
            mov edx, dword ptr [ecx*4 + gOppo_status_messages]
            xor ecx, ecx
            dec edx
            call IRandomBetween
            mov edi, eax
            mov eax, dword ptr [gTarget_lock_car_2]
    L00494d04:
            cmp esi, 8
            jne L00494d11
            cmp dword ptr [gTarget_lock_car_1], eax
            jne L00494d19
    L00494d11:
            cmp dword ptr [gPrevious_opponent_status], esi
            je L00494d28
    L00494d19:
            call PDGetTotalTime
            mov dword ptr [gTime_oppobar_target_wasted], eax
            mov eax, dword ptr [gTarget_lock_car_2]
    L00494d28:
            cmp esi, 8
            mov dword ptr [gOppo_stat_message_index], edi
            mov dword ptr [gPrevious_opponent_status], esi
            mov dword ptr [gTarget_lock_car_1], eax
            jne L00494d4c
            mov ecx, dword ptr [gOppo_stat_flash_state_1]
            test ecx, ecx
            je L00494f30
    L00494d4c:
            mov ecx, dword ptr [gNet_mode]
            test ecx, ecx
            jne L00494f30
            mov ebx, dword ptr [eax + 0x18c4]
            lea edx, [esi + esi*4]
            add edi, esi
            or ecx, 0xffffffff
            push 0x25
            lea eax, [edi + edx*2]
            lea edx, [esp + 0x18]
            mov edi, dword ptr [eax*4 + gOppo_status_messages+0x4]
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x18]
            push ecx
            call strchr
            mov ebp, eax
            add esp, 8
            test ebp, ebp
            je L00494e49
    L00494da9:
            lea edi, [ebp + 1]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x114]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            test ebx, ebx
            mov ecx, 0x100
            je L00494dde
            mov ecx, 0x101
    L00494dde:
            call GetMiscString
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            push 0x25
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov edi, ebp
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea edx, [esp + 0x18]
            and ecx, 3
            rep movsb
            lea edi, [esp + 0x118]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea eax, [esp + 0x18]
            and ecx, 3
            push eax
            rep movsb
            call strchr
            mov ebp, eax
            add esp, 8
            test ebp, ebp
            jne L00494da9
    L00494e49:
            lea ecx, [esp + 0x14]
            push 0x26
            push ecx
            call strchr
            mov ebp, eax
            add esp, 8
            test ebp, ebp
            je L00494f02
    L00494e62:
            lea edi, [ebp + 1]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x114]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            test ebx, ebx
            mov ecx, 0x102
            je L00494e97
            mov ecx, 0x103
    L00494e97:
            call GetMiscString
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            push 0x26
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov edi, ebp
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea edx, [esp + 0x18]
            and ecx, 3
            rep movsb
            lea edi, [esp + 0x118]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea eax, [esp + 0x18]
            and ecx, 3
            push eax
            rep movsb
            call strchr
            mov ebp, eax
            add esp, 8
            test ebp, ebp
            jne L00494e62
    L00494f02:
            mov ecx, dword ptr [gBack_screen]
            xor edx, edx
            lea eax, [esp + 0x14]
            mov dx, word ptr [ecx + 0x34]
            push edx
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            push offset gFonts+0x5360
            mov edx, dword ptr [eax + 0x514]
            push edx
            mov edx, dword ptr [eax + 0x510]
            call DRPixelmapText
    L00494f30:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x204
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
