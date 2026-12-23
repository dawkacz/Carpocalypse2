/* Original assembly of SendCarData. netgame.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00497900
void C2_NAKED C2_HOOK_FASTCALL SendCarData(tU32 pNext_frame_time) {
    __asm {
            sub esp, 0x268
            mov eax, dword ptr [gNet_mode]
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            test eax, eax
            mov dword ptr [esp + 0x20], esi
            je L00497ee0
            cmp eax, 2
            jne L00497941
            xor edx, edx
            mov cl, 0x12
            call NetStartBroadcastContents
            test eax, eax
            je L00497953
            mov ecx, dword ptr [gRace_start]
            mov dword ptr [eax + 4], ecx
            mov ecx, eax
            call NetBroadcastContents
            jmp L00497953
    L00497941:
            xor edx, edx
            mov cl, 0x12
            call NetGetToHostContents
            mov edx, dword ptr [gRace_start]
            mov dword ptr [eax + 4], edx
    L00497953:
            mov eax, dword ptr [gNet_mode]
            cmp eax, 2
            jne L00497ed4
            mov eax, dword ptr [gNumber_of_net_players]
            mov dword ptr [esp + 0x1c], 0
            test eax, eax
            jle L00497e73
            mov edi, offset gNet_players+0xc8
            mov dword ptr [esp + 0x18], edi
    L0049797f:
            mov ebp, dword ptr [edi]
            mov dword ptr [esp + 0x28], ebp
            mov eax, dword ptr [ebp + 4]
            test eax, eax
            jne L00497e4e
            mov ecx, dword ptr [ebp + 8]
            mov byte ptr [esp + 0x13], 0
            call GetHierarchyNetworkSize
            mov edx, dword ptr [ebp + 0x640]
            mov byte ptr [esp + 0x2c], al
            mov ebx, dword ptr [esp + 0x2c]
            mov ecx, 0x1e
            and ebx, 0xff
            cmp edx, ecx
            lea eax, [ebx + 0x34]
            jg L004979d5
            cmp dword ptr [ebp + 0x66c], ecx
            jg L004979d5
            cmp dword ptr [ebp + 0x698], ecx
            jg L004979d5
            cmp dword ptr [ebp + 0x6c4], ecx
            jle L004979dd
    L004979d5:
            mov byte ptr [esp + 0x13], 8
            add eax, 0x10
    L004979dd:
            mov byte ptr [esp + 0x3c], al
            mov eax, dword ptr [edi - 0xa4]
            mov byte ptr [esp + 0x3d], 0x10
            mov dword ptr [esp + 0x40], eax
            mov dword ptr [esp + 0x44], esi
            fld dword ptr [ebp + 0x1254]
            fdiv dword ptr [ebp + 0x1258]
            fmul dword ptr [gFLOAT_0058a3d0]
            call _ftol
            mov word ptr [esp + 0x54], ax
            mov eax, dword ptr [ebp + 0x12d0]
            mov dword ptr [esp + 0x4c], eax
            mov ecx, dword ptr [ebp + 0x12dc]
            sar ecx, 9
            and al, 0
            and ecx, 0xff
            or eax, ecx
            mov dword ptr [esp + 0x4c], eax
            mov edx, dword ptr [ebp + 0x12e0]
            sar edx, 1
            and edx, 0xff00
            and ah, 0
            or edx, eax
            mov dword ptr [esp + 0x4c], edx
            fld dword ptr [ebp + 0x1340]
            call _ftol
            mov word ptr [esp + 0x56], ax
            xor esi, esi
            lea edi, [ebp + 0x1264]
    L00497a60:
            _emit 0xd9
        _emit 0x07
            mov eax, esi
            sar eax, 1
            fdiv dword ptr [ebp + eax*4 + 0x1218]
            fmul dword ptr [gFLOAT_0058a3d4]
            call _ftol
            mov byte ptr [esp + esi + 0x48], al
            inc esi
            add edi, 4
            cmp esi, 4
            jl L00497a60
            xor eax, eax
            lea ecx, [ebp + 0x4e0]
    L00497a8d:
            mov dl, byte ptr [ecx]
            add ecx, 0x2c
            mov byte ptr [esp + eax + 0x5c], dl
            inc eax
            cmp eax, 0xc
            jl L00497a8d
            mov al, byte ptr [ebp + 0x18a8]
            push 0x68
            mov byte ptr [esp + 0x6c], al
            mov cl, byte ptr [ebp + 0x18ac]
            mov byte ptr [esp + 0x6d], cl
            mov dl, byte ptr [ebp + 0x18b0]
            mov byte ptr [esp + 0x6e], dl
            mov eax, dword ptr [ebp + 0x18a4]
            mov dword ptr [esp + 0x5c], eax
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [ecx + 0x49c]
            mov dword ptr [esp + 0x54], edx
            mov eax, dword ptr [ebp + 0x18d4]
            mov dl, byte ptr [esp + 0x17]
            mov cx, word ptr [eax + 0x24]
            mov byte ptr [esp + 0x72], dl
            mov word ptr [esp + 0x70], cx
            mov ecx, dword ptr [ebp + 8]
            lea edx, [esp + 0x74]
            call GetHierarchyNetworkStuff
            cmp eax, ebx
            je L00497b09
            push offset gMatchFloat_00659c38
            push 0x72
            call FatalError
            add esp, 8
    L00497b09:
            mov al, byte ptr [esp + 0x13]
            lea ecx, [esp + ebx + 0x70]
            test al, 8
            je L00497b2d
            lea eax, [ebp + 0x132c]
            mov edx, 4
    L00497b20:
            mov esi, dword ptr [eax]
            add eax, 4
            mov dword ptr [ecx], esi
            add ecx, 4
            dec edx
            jne L00497b20
    L00497b2d:
            mov ecx, dword ptr [gNumber_of_net_players]
            mov al, byte ptr [esp + 0x3c]
            mov edi, 1
            mov byte ptr [esp + 0x13], al
            cmp ecx, edi
            mov dword ptr [esp + 0x24], edi
            jle L00497e09
            mov dword ptr [esp + 0x14], 0x74bdb8
    L00497b54:
            mov ebx, dword ptr [esp + 0x1c]
            cmp ebx, edi
            jne L00497b73
            mov eax, dword ptr [ebp + 8]
            mov edx, dword ptr [eax + 0x49c]
            mov esi, dword ptr [eax + 0x274]
            cmp edx, esi
            je L00497de8
    L00497b73:
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [eax + 0xac]
            test edx, edx
            je L00497b9d
            xor esi, esi
            dec ecx
            test ecx, ecx
            jle L00497b9f
            mov eax, offset gNet_players+0x24
    L00497b8d:
            cmp dword ptr [eax], edx
            je L00497b9f
            inc esi
            add eax, 0xd4
            cmp esi, ecx
            jl L00497b8d
            jmp L00497b9f
    L00497b9d:
            mov esi, edi
    L00497b9f:
            cmp ebx, edi
            mov ebx, dword ptr [esp + 0x18]
            je L00497c2d
            mov eax, dword ptr [ebx]
            lea ecx, [esi + esi*2]
            mov eax, dword ptr [eax + 0x10]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            fld dword ptr [eax + 0x50]
            fld dword ptr [eax + 0x54]
            fxch st(1)
            sub ecx, esi
            mov ecx, dword ptr [ecx*4 + gNet_players+0xc8]
            mov ecx, dword ptr [ecx + 0x10]
            fsub dword ptr [ecx + 0x50]
            fxch st(1)
            fsub dword ptr [ecx + 0x54]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [ecx + 0x58]
            fxch st(2)
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcomp dword ptr [gFLOAT_0058a3d8]
            fnstsw ax
            test ah, 1
            jne L00497c2d
            mov edx, dword ptr [esp + 0x14]
            mov cl, 0x2d
            mov eax, dword ptr [edx]
            xor edx, edx
            push eax
            call NetGetToPlayerContents
            mov ecx, eax
            mov edx, dword ptr [esp + 0x1c]
            call CompressCarDataChunk
            jmp L00497de8
    L00497c2d:
            mov dl, byte ptr [esp + 0x6e]
            mov cl, byte ptr [esp + 0x13]
            mov edi, dword ptr [ebx]
            and dl, 0xf8
            mov byte ptr [esp + 0x3c], cl
            mov byte ptr [esp + 0x6e], dl
            mov eax, dword ptr [edi + 0x18d4]
            mov ecx, dword ptr [eax + 0x1c]
            test ecx, ecx
            je L00497d9f
            mov ecx, dword ptr [eax + 0x28]
            test ecx, ecx
            je L00497c9f
            mov cx, word ptr [eax + 0x24]
            mov dl, cl
            and dl, 1
            neg dl
            sbb edx, edx
            neg edx
            inc edx
            add edx, ecx
            mov word ptr [eax + 0x24], dx
            mov eax, dword ptr [edi + 0x18d4]
            mov ecx, dword ptr [eax + 0x20]
            call SetAllShapeStatusFlags
            mov ecx, dword ptr [edi + 0x18d4]
            mov edx, dword ptr [ebx - 0xa4]
            mov ecx, dword ptr [ecx + 0x20]
            call ClearShapeStatusFlag
            mov edx, dword ptr [edi + 0x18d4]
            mov dword ptr [edx + 0x28], 0
    L00497c9f:
            mov ecx, dword ptr [edi + 0x18d4]
            lea eax, [esi + esi*2]
            mov ecx, dword ptr [ecx + 0x20]
            lea eax, [eax + eax*8]
            shl eax, 1
            sub eax, esi
            mov edx, dword ptr [eax*4 + gNet_players+0x24]
            call CarShapeNeedsSendingToPlayer
            test eax, eax
            je L00497d9f
            mov ecx, edi
            mov bl, 1
            call FUN_0043d900
            mov ecx, dword ptr [edi + 0x18d4]
            mov ebp, eax
            mov dl, byte ptr [ecx + 0x144]
            test dl, dl
            je L00497ce6
            mov bl, 3
            lea eax, [ebp + 3]
    L00497ce6:
            mov dl, byte ptr [ecx + 0x4b8]
            test dl, dl
            je L00497cf6
            or bl, 4
            add eax, 8
    L00497cf6:
            mov edx, dword ptr [esp + 0x3c]
            mov cl, byte ptr [esp + 0x6e]
            and edx, 0xff
            or cl, bl
            mov byte ptr [esp + 0x6e], cl
            lea esi, [esp + edx + 0x3c]
            mov dl, byte ptr [esp + 0x3c]
            add dl, al
            test bl, 1
            mov byte ptr [esp + 0x3c], dl
            je L00497d28
            mov edx, edi
            mov ecx, esi
            call EncodeNetShapeData
            add esi, ebp
    L00497d28:
            test bl, 2
            je L00497d83
            mov ecx, dword ptr [edi + 0x18d4]
            xor dl, dl
            fld dword ptr [ecx + 0x174]
            fcomp dword ptr [ecx + 0x14c]
            fnstsw ax
            test ah, 0x40
            je L00497d4a
            mov dl, 1
    L00497d4a:
            mov ax, word ptr [ecx + 0x190]
            test ax, ax
            je L00497d5d
            or dl, 2
            mov ecx, eax
            jmp L00497d7a
    L00497d5d:
            mov ax, word ptr [ecx + 0x192]
            test ax, ax
            je L00497d70
            or dl, 4
            mov ecx, eax
            jmp L00497d7a
    L00497d70:
            mov cx, word ptr [ecx + 0x194]
            or dl, 8
    L00497d7a:
            mov byte ptr [esi], dl
            inc esi
            mov word ptr [esi], cx
            add esi, 2
    L00497d83:
            test bl, 4
            je L00497d9b
            mov edx, dword ptr [edi + 0x18d4]
            mov ecx, esi
            add edx, 0x548
            call CompressPlane
    L00497d9b:
            mov ebp, dword ptr [esp + 0x28]
    L00497d9f:
            mov al, byte ptr [esp + 0x3c]
            mov edx, dword ptr [esp + 0x14]
            mov cl, al
            and cl, 1
            add al, cl
            mov cl, 0x10
            mov byte ptr [esp + 0x3c], al
            mov eax, dword ptr [edx]
            mov edx, dword ptr [esp + 0x3c]
            push eax
            and edx, 0xff
            call NetGetToPlayerContents
            lea esi, [esp + 0x3c]
            mov edi, eax
            mov ecx, dword ptr [esp + 0x3c]
            and ecx, 0xff
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov edi, dword ptr [esp + 0x24]
    L00497de8:
            mov ecx, dword ptr [esp + 0x14]
            inc edi
            add ecx, 0xd4
            mov dword ptr [esp + 0x24], edi
            mov dword ptr [esp + 0x14], ecx
            mov ecx, dword ptr [gNumber_of_net_players]
            cmp edi, ecx
            jl L00497b54
    L00497e09:
            mov eax, dword ptr [ebp + 0x18a0]
            test eax, eax
            je L00497e4a
            mov ecx, dword ptr [esp + 0x20]
            add eax, 0xfffffe0c
            cmp eax, ecx
            jae L00497e4a
            xor edx, edx
            mov cl, 0x17
            call NetStartBroadcastContents
            test eax, eax
            je L00497e4a
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [ecx - 0xa4]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [ebp + 0x18a0]
            mov dword ptr [eax + 8], ecx
            mov ecx, eax
            call NetBroadcastContents
    L00497e4a:
            mov esi, dword ptr [esp + 0x20]
    L00497e4e:
            mov eax, dword ptr [esp + 0x1c]
            mov edi, dword ptr [esp + 0x18]
            mov ecx, dword ptr [gNumber_of_net_players]
            inc eax
            add edi, 0xd4
            cmp eax, ecx
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [esp + 0x18], edi
            jl L0049797f
    L00497e73:
            mov eax, dword ptr [gNum_active_non_cars]
            xor ebx, ebx
            test eax, eax
            jle L00497ee0
            mov edi, offset gActive_non_car_list
            mov ebp, 0x100000
    L00497e88:
            mov ecx, dword ptr [edi]
            test dword ptr [ecx + 0x100], ebp
            je L00497ebc
            mov eax, dword ptr [ecx + 0xc]
            cmp eax, 2
            jne L00497ea5
            push 0
            mov edx, esi
            call SendDetachedNonCarData
            jmp L00497ebc
    L00497ea5:
            cmp eax, 3
            jne L00497eb5
            push 0
            mov edx, esi
            call SendSplitHalfNonCarData
            jmp L00497ebc
    L00497eb5:
            mov edx, esi
            call SendNonCar
    L00497ebc:
            mov eax, dword ptr [gNum_active_non_cars]
            inc ebx
            add edi, 4
            cmp ebx, eax
            jl L00497e88
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x268
            ret
    L00497ed4:
            cmp eax, 3
            jne L00497ee0
            mov ecx, esi
            call SendLocalCarData
    L00497ee0:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x268
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
