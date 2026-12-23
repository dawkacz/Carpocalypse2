/* Original assembly of DrawMapBlip. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00496270
void C2_NAKED C2_HOOK_FASTCALL DrawMapBlip(br_pixelmap* pScreen, tCar_spec* pCar, tU32 pTime, br_matrix34* pTrans, const br_vector3* pPos, br_uint_32 pColour) {
    __asm {
            sub esp, 0x1c
            push ebx
            mov ebx, dword ptr [esp + 0x24]
            push ebp
            mov ebp, ecx
            mov ecx, dword ptr [gMap_time]
            mov eax, ebx
            sub eax, ecx
            push esi
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x34]
            push edi
            push offset gCurrent_race+0xed4
            lea ecx, [esp + 0x24]
            push eax
            mov esi, edx
            push ecx
            call BrMatrix34ApplyP
            add esp, 0xc
            mov dword ptr [esp + 0x28], 0
            test esi, esi
            mov edi, 6
            je L00496438
            mov eax, dword ptr [esi + 0xc]
            cmp eax, edi
            je L004962d1
            test esi, esi
            je L00496438
            cmp eax, 7
            jne L00496438
    L004962d1:
            mov eax, dword ptr [esi + 0x1d4]
            test eax, eax
            je L004962e7
            cmp dword ptr [gTarget_lock_car_1], esi
            jne L00496438
    L004962e7:
            mov edx, dword ptr [gCurrent_race+0x98]
            cmp dword ptr [edx + 0x210], 1
            jne L00496304
            mov eax, dword ptr [esi + 0x1c0]
            test eax, eax
            je L00496438
    L00496304:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0049635f
            mov eax, dword ptr [gCurrent_net_game]
            cmp dword ptr [eax + 0x74], edi
            jne L00496328
            mov ecx, esi
            call NetPlayerFromCar
            mov ecx, dword ptr [eax + 0x80]
            test ecx, ecx
            je L0049635f
    L00496328:
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, dword ptr [ecx + 0x74]
            cmp edx, 7
            jne L0049634e
            mov eax, dword ptr [gIt_or_fox]
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            cmp esi, dword ptr [ecx*4 + gNet_players+0xc8]
            je L0049635f
    L0049634e:
            cmp edx, edi
            je L00496438
            cmp edx, 7
            je L00496438
    L0049635f:
            mov edx, dword ptr [gHeadup_map_half_width]
            mov eax, dword ptr [gINT_0068d890]
            mov ecx, dword ptr [gHeadup_map_half_height]
            mov edi, dword ptr [gINT_0074ab88]
            add edx, eax
            mov eax, dword ptr [gINT_0068c858]
            add ecx, eax
            mov eax, dword ptr [gINT_0074ab8c]
            add edx, eax
            add ecx, edi
            mov dword ptr [esp + 0x38], edx
            mov dword ptr [esp + 0x10], ecx
            fild dword ptr [esp + 0x38]
            fild dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            fsub dword ptr [esp + 0x24]
            fxch st(2)
            fchs
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            mov ecx, dword ptr [gTarget_lock_car_2]
            test ecx, ecx
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x38]
            je L00496401
            mov edx, dword ptr [gTarget_lock_enabled]
            test edx, edx
            jne L004963fd
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gFLOAT_0074ab90]
            fnstsw ax
            test ah, 1
            jne L00496401
            test edx, edx
            je L00496438
    L004963fd:
            cmp ecx, esi
            jne L00496438
    L00496401:
            mov eax, dword ptr [esi + 0x1d4]
            test eax, eax
            jne L00496438
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x18]
            mov dword ptr [gVector2_0068d6d8], ecx
            mov ecx, dword ptr [esp + 0x38]
            mov dword ptr [gTarget_lock_car_2], esi
            mov dword ptr [gVector2_0068d6d8+0x4], edx
            mov dword ptr [gFLOAT_0068d6e0], eax
            mov dword ptr [gFLOAT_0074ab90], ecx
    L00496438:
            mov eax, dword ptr [gMini_map_visible]
            test eax, eax
            jne L0049644e
            cmp dword ptr [gMap_view], 2
            jne L004967b4
    L0049644e:
            mov edx, dword ptr [esp + 0x34]
            push offset gCurrent_race+0xed4
            push edx
            push offset gCar_in_map_space
            call BrMatrix34Mul
            mov eax, dword ptr [gCar_in_map_space+0x1c]
            mov ecx, dword ptr [gCar_in_map_space+0x18]
            add esp, 0xc
            push eax
            push ecx
            call FastScalarArcTan2
            fsubr dword ptr [gMatchFloat_0058a388]
            fsub qword ptr [gMatchDouble_0058a390]
            call _ftol
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fmul qword ptr [gMatchDouble_0058a398]
            call _ftol
            cdq
            xor eax, edx
            mov edi, dword ptr [esp + 0x3c]
            sub eax, edx
            and eax, 0xf
            xor eax, edx
            sub eax, edx
            test esi, esi
            je L004964ba
            cmp dword ptr [esi + 0xc], 8
            jne L004964ba
            test bh, 1
            je L004964c9
    L004964ba:
            lea edx, [esp + 0x20]
            push edi
            push edx
            mov edx, eax
            mov ecx, ebp
            call DrawArrow
    L004964c9:
            cmp edi, 0xe0
            mov dword ptr [esp + 0x10], edi
            jge L004964df
            mov eax, edi
            xor ebx, ebx
            and al, 7
            cmp al, 4
            jmp L004964e9
    L004964df:
            mov ecx, edi
            xor ebx, ebx
            and cl, 0xf
            cmp cl, 8
    L004964e9:
            mov edx, dword ptr [gBack_screen]
            setge bl
            mov al, byte ptr [edx + 0x2c]
            dec ebx
            and ebx, 0xff
            cmp al, 3
            mov dword ptr [esp + 0x14], ebx
            je L00496530
            mov ecx, dword ptr [gRender_palette]
            mov edx, edi
            call PaletteEntry16Bit
            mov ecx, dword ptr [gRender_palette]
            and eax, 0xffff
            mov edx, ebx
            mov dword ptr [esp + 0x10], eax
            call PaletteEntry16Bit
            and eax, 0xffff
            mov dword ptr [esp + 0x14], eax
    L00496530:
            mov eax, dword ptr [esp + 0x30]
            and eax, 0x100
            mov edi, dword ptr [esp + eax*4 + 0x10]
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00496669
            mov eax, dword ptr [gCurrent_net_game]
            cmp dword ptr [eax + 0x74], 7
            jne L00496669
            mov eax, dword ptr [gIt_or_fox]
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            cmp esi, dword ptr [ecx*4 + gNet_players+0xc8]
            jne L00496669
            fld dword ptr [esp + 0x24]
            fsub dword ptr [gMatchFloat_0058a3a0]
            call _ftol
            fld dword ptr [esp + 0x20]
            _emit 0xd8
        _emit 0x25
        _emit 0x64
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            mov ebx, eax
            push edi
            push ebx
            call _ftol
            fld dword ptr [esp + 0x28]
            fsub dword ptr [gMatchFloat_0058a3a0]
            push eax
            push ebx
            call _ftol
            push eax
            push ebp
            call BrPixelmapLine
            fld dword ptr [esp + 0x3c]
            _emit 0xd8
        _emit 0x25
        _emit 0x64
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            add esp, 0x18
            call _ftol
            fld dword ptr [esp + 0x20]
            _emit 0xd8
        _emit 0x25
        _emit 0x64
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            mov ebx, eax
            push edi
            push ebx
            call _ftol
            fld dword ptr [esp + 0x28]
            fsub dword ptr [gMatchFloat_0058a3a0]
            push eax
            push ebx
            call _ftol
            push eax
            push ebp
            call BrPixelmapLine
            fld dword ptr [esp + 0x38]
            fsub dword ptr [gMatchFloat_0058a3a0]
            add esp, 0x18
            call _ftol
            fld dword ptr [esp + 0x24]
            _emit 0xd8
        _emit 0x25
        _emit 0x64
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            mov ebx, eax
            push edi
            call _ftol
            fld dword ptr [esp + 0x28]
            fsub dword ptr [gMatchFloat_0058a3a0]
            push eax
            push ebx
            call _ftol
            push eax
            push ebx
            push ebp
            call BrPixelmapLine
            fld dword ptr [esp + 0x38]
            _emit 0xd8
        _emit 0x25
        _emit 0x64
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            add esp, 0x18
            call _ftol
            fld dword ptr [esp + 0x24]
            _emit 0xd8
        _emit 0x25
        _emit 0x64
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            mov ebx, eax
            push edi
            call _ftol
            fld dword ptr [esp + 0x28]
            fsub dword ptr [gMatchFloat_0058a3a0]
            push eax
            push ebx
            call _ftol
            push eax
            push ebx
            push ebp
            call BrPixelmapLine
            add esp, 0x18
    L00496669:
            mov ecx, dword ptr [esp + 0x1c]
            cmp ecx, 0x1f4
            ja L004967b4
            test esi, esi
            je L004967b4
            cmp dword ptr [esi + 0xc], 8
            jne L004967b4
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            mov ecx, 0x88b8
            fld dword ptr [esp + 0x24]
            lea edx, [eax + eax*4]
            mov eax, 0x10624dd3
            shl edx, 1
            sub ecx, edx
            mul ecx
            fsub qword ptr [gMatchDouble_0058a3a8]
            mov esi, edx
            shr esi, 5
            call _ftol
            fld dword ptr [esp + 0x20]
            fsub qword ptr [gMatchDouble_0058a348]
            mov ebx, eax
            push edi
            sub ebx, esi
            push ebx
            call _ftol
            fld dword ptr [esp + 0x28]
            fsub qword ptr [gMatchDouble_0058a3a8]
            add eax, esi
            push eax
            push ebx
            call _ftol
            sub eax, esi
            push eax
            push ebp
            call BrPixelmapLine
            fld dword ptr [esp + 0x3c]
            fsub qword ptr [gMatchDouble_0058a348]
            add esp, 0x18
            call _ftol
            fld dword ptr [esp + 0x20]
            fsub qword ptr [gMatchDouble_0058a348]
            lea ebx, [eax + esi]
            push edi
            push ebx
            call _ftol
            fld dword ptr [esp + 0x28]
            fsub qword ptr [gMatchDouble_0058a3a8]
            add eax, esi
            push eax
            push ebx
            call _ftol
            sub eax, esi
            push eax
            push ebp
            call BrPixelmapLine
            fld dword ptr [esp + 0x38]
            fsub qword ptr [gMatchDouble_0058a3a8]
            add esp, 0x18
            call _ftol
            fld dword ptr [esp + 0x24]
            fsub qword ptr [gMatchDouble_0058a348]
            mov ebx, eax
            push edi
            sub ebx, esi
            call _ftol
            fld dword ptr [esp + 0x28]
            fsub qword ptr [gMatchDouble_0058a3a8]
            add eax, esi
            push eax
            push ebx
            call _ftol
            sub eax, esi
            push eax
            push ebx
            push ebp
            call BrPixelmapLine
            fld dword ptr [esp + 0x38]
            fsub qword ptr [gMatchDouble_0058a348]
            add esp, 0x18
            call _ftol
            fld dword ptr [esp + 0x24]
            fsub qword ptr [gMatchDouble_0058a348]
            lea ebx, [eax + esi]
            push edi
            call _ftol
            fld dword ptr [esp + 0x28]
            fsub qword ptr [gMatchDouble_0058a3a8]
            add eax, esi
            push eax
            push ebx
            call _ftol
            sub eax, esi
            push eax
            push ebx
            push ebp
            call BrPixelmapLine
            add esp, 0x18
    L004967b4:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 0x10
            nop
            nop
    }
}
