/* Original assembly of SendLocalCarData. netgame.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00497fc0
void C2_NAKED C2_HOOK_FASTCALL SendLocalCarData(tU32 pNext_frame_time) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [gProgram_state+0xb0]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            mov dword ptr [esp + 0x14], ecx
            jne L00498360
            mov ecx, dword ptr [gProgram_state+0xb4]
            mov byte ptr [esp + 0x13], 0
            call GetHierarchyNetworkSize
            mov ecx, dword ptr [gProgram_state+0x6ec]
            mov byte ptr [esp + 0x18], al
            mov ebx, dword ptr [esp + 0x18]
            mov eax, 0x1e
            and ebx, 0xff
            cmp ecx, eax
            lea esi, [ebx + 0x34]
            jg L00498020
            cmp dword ptr [gProgram_state+0x718], eax
            jg L00498020
            cmp dword ptr [gProgram_state+0x744], eax
            jg L00498020
            cmp dword ptr [gProgram_state+0x770], eax
            jle L00498028
    L00498020:
            mov byte ptr [esp + 0x13], 8
            add esi, 0x10
    L00498028:
            mov eax, dword ptr [gProgram_state+0x1980]
            mov ecx, dword ptr [eax + 0x1c]
            test ecx, ecx
            je L004980bf
            mov ecx, dword ptr [eax + 0x28]
            test ecx, ecx
            je L00498066
            mov cx, word ptr [eax + 0x24]
            mov dl, cl
            and dl, 1
            neg dl
            sbb edx, edx
            add edx, 2
            add edx, ecx
            mov word ptr [eax + 0x24], dx
            mov eax, dword ptr [gProgram_state+0x1980]
            mov dword ptr [eax + 0x28], 0
            mov eax, dword ptr [gProgram_state+0x1980]
    L00498066:
            mov cx, word ptr [eax + 0x24]
            cmp cx, word ptr [eax + 0x26]
            je L004980bf
            mov al, byte ptr [esp + 0x13]
            mov ecx, offset gProgram_state+0xac
            or al, 1
            mov byte ptr [esp + 0x13], al
            call FUN_0043d900
            mov dword ptr [esp + 0x18], eax
            add esi, eax
            mov eax, dword ptr [gProgram_state+0x1980]
            mov cl, byte ptr [eax + 0x144]
            test cl, cl
            je L004980a7
            mov dl, byte ptr [esp + 0x13]
            or dl, 2
            add esi, 3
            mov byte ptr [esp + 0x13], dl
    L004980a7:
            mov cl, byte ptr [eax + 0x4b8]
            test cl, cl
            je L004980bf
            mov cl, byte ptr [esp + 0x13]
            or cl, 4
            add esi, 8
            mov byte ptr [esp + 0x13], cl
    L004980bf:
            mov edx, esi
            mov cl, 0x10
            call NetGetToHostContents
            mov esi, eax
            mov eax, dword ptr [gThis_net_player_index]
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            mov ecx, dword ptr [esp + 0x14]
            shl edx, 1
            sub edx, eax
            mov eax, dword ptr [edx*4 + gNet_players+0x24]
            mov dword ptr [esi + 8], ecx
            mov dword ptr [esi + 4], eax
            fld dword ptr [gProgram_state+0x1300]
            fdiv dword ptr [gProgram_state+0x1304]
            fmul dword ptr [gFLOAT_0058a3d0]
            call _ftol
            mov word ptr [esi + 0x18], ax
            mov ecx, dword ptr [gProgram_state+0x137c]
            mov dword ptr [esi + 0x10], ecx
            mov eax, dword ptr [gProgram_state+0x1388]
            sar eax, 9
            and eax, 0xff
            and cl, 0
            or eax, ecx
            mov dword ptr [esi + 0x10], eax
            mov edx, dword ptr [gProgram_state+0x138c]
            sar edx, 1
            and ah, 0
            and edx, 0xff00
            or eax, edx
            mov dword ptr [esi + 0x10], eax
            fld dword ptr [gProgram_state+0x13ec]
            call _ftol
            mov word ptr [esi + 0x1a], ax
            mov eax, dword ptr [gProgram_state+0xb4]
            xor edi, edi
            mov ebp, offset gProgram_state+0x1310
            mov ecx, dword ptr [eax + 0x49c]
            mov dword ptr [esi + 0x14], ecx
    L0049815d:
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            mov edx, edi
            sar edx, 1
            fdiv dword ptr [edx*4 + gProgram_state+0x12c4]
            fmul dword ptr [gFLOAT_0058a3d4]
            call _ftol
            mov byte ptr [edi + esi + 0xc], al
            add ebp, 4
            inc edi
            cmp ebp, offset gProgram_state+0x1320
            jl L0049815d
            lea ecx, [esi + 0x20]
            mov eax, offset gProgram_state+0x58c
    L0049818e:
            mov dl, byte ptr [eax]
            add eax, 0x2c
            mov byte ptr [ecx], dl
            inc ecx
            cmp eax, offset gProgram_state+0x79c
            jl L0049818e
            mov al, byte ptr [gProgram_state+0x1954]
            push 0x68
            mov byte ptr [esi + 0x2c], al
            mov cl, byte ptr [gProgram_state+0x1958]
            mov byte ptr [esi + 0x2d], cl
            mov dl, byte ptr [gProgram_state+0x195c]
            mov byte ptr [esi + 0x2e], dl
            mov eax, dword ptr [gProgram_state+0x1950]
            mov dword ptr [esi + 0x1c], eax
            mov ecx, dword ptr [gProgram_state+0x1980]
            mov al, byte ptr [esp + 0x17]
            add esi, 0x34
            mov dx, word ptr [ecx + 0x24]
            mov byte ptr [esi - 2], al
            mov word ptr [esi - 4], dx
            mov ecx, dword ptr [gProgram_state+0xb4]
            mov edx, esi
            call GetHierarchyNetworkStuff
            cmp eax, ebx
            je L004981f9
            push offset gMatchFloat_00659c38
            push 0x72
            call FatalError
            add esp, 8
    L004981f9:
            add esi, ebx
            mov bl, byte ptr [esp + 0x13]
            test bl, 8
            je L0049821a
            mov eax, offset gProgram_state+0x13d8
    L00498209:
            mov ecx, dword ptr [eax]
            add eax, 4
            mov dword ptr [esi], ecx
            add esi, 4
            cmp eax, offset gProgram_state+0x13e8
            jl L00498209
    L0049821a:
            test bl, 1
            je L0049822f
            mov edx, offset gProgram_state+0xac
            mov ecx, esi
            call EncodeNetShapeData
            add esi, dword ptr [esp + 0x18]
    L0049822f:
            test bl, 2
            je L00498286
            mov edx, dword ptr [gProgram_state+0x1980]
            xor cl, cl
            fld dword ptr [edx + 0x174]
            fcomp dword ptr [edx + 0x14c]
            fnstsw ax
            test ah, 0x40
            je L00498251
            mov cl, 1
    L00498251:
            mov ax, word ptr [edx + 0x190]
            test ax, ax
            je L00498262
            or cl, 2
            jmp L0049827d
    L00498262:
            mov ax, word ptr [edx + 0x192]
            test ax, ax
            je L00498273
            or cl, 4
            jmp L0049827d
    L00498273:
            mov ax, word ptr [edx + 0x194]
            or cl, 8
    L0049827d:
            mov byte ptr [esi], cl
            inc esi
            mov word ptr [esi], ax
            add esi, 2
    L00498286:
            test bl, 4
            je L0049829e
            mov edx, dword ptr [gProgram_state+0x1980]
            mov ecx, esi
            add edx, 0x548
            call CompressPlane
    L0049829e:
            mov eax, dword ptr [gProgram_state+0x194c]
            test eax, eax
            je L004982e0
            mov ecx, dword ptr [esp + 0x14]
            add eax, 0xfffffe0c
            cmp eax, ecx
            jae L004982e0
            xor edx, edx
            mov cl, 0x17
            call NetGetToHostContents
            mov ecx, dword ptr [gThis_net_player_index]
            lea edx, [ecx + ecx*2]
            lea edx, [edx + edx*8]
            shl edx, 1
            sub edx, ecx
            mov ecx, dword ptr [edx*4 + gNet_players+0x24]
            mov dword ptr [eax + 4], ecx
            mov edx, dword ptr [gProgram_state+0x194c]
            mov dword ptr [eax + 8], edx
    L004982e0:
            mov eax, dword ptr [gNumber_of_net_players]
            mov cl, 0x2a
            lea edx, [eax*8 + 4]
            call NetGetToHostContents
            mov ecx, dword ptr [gThis_net_player_index]
            lea edx, [ecx + ecx*2]
            lea edx, [edx + edx*8]
            shl edx, 1
            sub edx, ecx
            mov ecx, dword ptr [edx*4 + gNet_players+0x24]
            mov dword ptr [eax + 4], ecx
            mov dl, byte ptr [gNumber_of_net_players]
            dec dl
            mov byte ptr [eax + 8], dl
            mov ecx, dword ptr [gNumber_of_net_players]
            xor edx, edx
            test ecx, ecx
            jle L00498360
            mov ecx, offset gNet_players+0xc8
            add eax, 0x10
    L0049832c:
            cmp edx, dword ptr [gThis_net_player_index]
            je L0049834c
            mov esi, dword ptr [ecx - 0xa4]
            mov dword ptr [eax - 4], esi
            mov esi, dword ptr [ecx]
            mov esi, dword ptr [esi + 0x18d4]
            mov si, word ptr [esi + 0x24]
            mov word ptr [eax], si
    L0049834c:
            mov esi, dword ptr [gNumber_of_net_players]
            inc edx
            add eax, 8
            add ecx, 0xd4
            cmp edx, esi
            jl L0049832c
    L00498360:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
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
