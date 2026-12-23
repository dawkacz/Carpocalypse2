/* Original assembly of DoMapOverlays. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00495e10
void C2_NAKED C2_HOOK_FASTCALL DoMapOverlays(br_pixelmap* pScreen) {
    __asm {
            sub esp, 0x34
            push ebx
            push ebp
            push esi
            mov ebx, ecx
            push edi
            mov dword ptr [esp + 0x14], ebx
            call PDGetTotalTime
            mov ebp, eax
            mov eax, dword ptr [gCurrent_race+0x98]
            mov dword ptr [esp + 0x18], ebp
            mov eax, dword ptr [eax + 0x210]
            test eax, eax
            je L00495e3c
            cmp eax, 3
            jne L00495e6d
    L00495e3c:
            mov eax, dword ptr [gMap_view]
            push 1
            cmp eax, 2
            jne L00495e5f
            push offset CalcMapCheckpoint
            mov edx, ebp
            mov ecx, ebx
            call DoSomeThingsToCheckpoints
            push 1
            push offset DrawCheckpoint
            jmp L00495e64
    L00495e5f:
            push offset CalcMapCheckpoint2
    L00495e64:
            mov edx, ebp
            mov ecx, ebx
            call DoSomeThingsToCheckpoints
    L00495e6d:
            mov eax, dword ptr [gShow_peds_on_map]
            test eax, eax
            jne L00495e9b
            mov ecx, dword ptr [gCurrent_race+0x98]
            cmp dword ptr [ecx + 0x210], 2
            je L00495e9b
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00495ee2
            mov edx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [edx + 0x4c]
            test eax, eax
            je L00495ecc
    L00495e9b:
            call GetPedCount
            mov edi, eax
            xor esi, esi
            test edi, edi
            jle L00495ecc
    L00495ea8:
            lea edx, [esp + 0x38]
            mov ecx, esi
            call GetPedPosition
            test eax, eax
            je L00495ec7
            lea eax, [esp + 0x38]
            push 0x34
            push eax
            mov edx, ebp
            mov ecx, ebx
            call DrawMapSmallBlip
    L00495ec7:
            inc esi
            cmp esi, edi
            jl L00495ea8
    L00495ecc:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00495ee2
            mov ecx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [ecx + 0x4c]
            test eax, eax
            jne L00495ef2
    L00495ee2:
            mov edx, dword ptr [gCurrent_race+0x98]
            mov eax, dword ptr [edx + 0x188]
            test eax, eax
            je L00495f1f
    L00495ef2:
            call GetPowerupCount
            mov edi, eax
            xor esi, esi
            test edi, edi
            jle L00495f1f
    L00495eff:
            lea edx, [esp + 0x38]
            mov ecx, esi
            call GetPowerupPosition
            lea eax, [esp + 0x38]
            mov edx, ebp
            push 4
            push eax
            mov ecx, ebx
            call DrawMapSmallBlip
            inc esi
            cmp esi, edi
            jl L00495eff
    L00495f1f:
            mov ebp, dword ptr [gShow_opponents]
            mov edx, dword ptr [gMap_view]
            neg ebp
            sbb ebp, ebp
            xor ecx, ecx
            and ebp, 2
            cmp edx, 1
            sete cl
            cmp ebp, ecx
            jl L00496072
    L00495f42:
            test ebp, ebp
            jne L00495f50
            mov dword ptr [esp + 0x10], 1
            jmp L00495f5b
    L00495f50:
            mov ecx, ebp
            call GetCarCount
            mov dword ptr [esp + 0x10], eax
    L00495f5b:
            mov eax, dword ptr [esp + 0x10]
            xor ebx, ebx
            test eax, eax
            jle L00496057
    L00495f69:
            test ebp, ebp
            jne L00495f74
            mov esi, offset gProgram_state+0xac
            jmp L00495f7f
    L00495f74:
            mov edx, ebx
            mov ecx, ebp
            call GetCarSpec
            mov esi, eax
    L00495f7f:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00495f95
            mov ecx, esi
            call NetPlayerFromCar
            mov dword ptr [esp + 0x1c], eax
            jmp L00495f99
    L00495f95:
            mov eax, dword ptr [esp + 0x1c]
    L00495f99:
            mov ecx, dword ptr [gNet_mode]
            test ecx, ecx
            je L00495fc6
            mov ecx, dword ptr [esi + 0x1d4]
            test ecx, ecx
            jne L0049604a
            mov ecx, dword ptr [eax + 0x6c]
            test ecx, ecx
            jne L0049604a
            cmp dword ptr [eax + 0x48], 6
            jl L0049604a
    L00495fc6:
            test ebp, ebp
            jne L00495fd5
            mov edx, dword ptr [gPlayer_car_master_actor]
            lea edi, [edx + 0x50]
            jmp L00495fe4
    L00495fd5:
            mov edx, ebx
            mov ecx, ebp
            call GetCarSpec
            mov edi, dword ptr [eax + 0x10]
            add edi, 0x50
    L00495fe4:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0049601c
            mov eax, dword ptr [esi + 0x84]
            test eax, eax
            je L0049601c
            mov ecx, esi
            call NetPlayerFromCar
            mov ecx, dword ptr [eax + 0x80]
            test ecx, ecx
            je L0049600d
            or eax, 0xffffffff
            jmp L00496031
    L0049600d:
            mov eax, dword ptr [esi + 0x84]
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x3c]
            mov eax, ecx
            jmp L00496031
    L0049601c:
            mov eax, dword ptr [esi + 0x1d4]
            test eax, eax
            je L0049602a
            xor eax, eax
            jmp L00496031
    L0049602a:
            mov eax, dword ptr [ebp*4 + gCar_map_colours]
    L00496031:
            mov edx, dword ptr [esi + 0x10]
            mov ecx, dword ptr [esp + 0x14]
            push eax
            mov eax, dword ptr [esp + 0x1c]
            add edx, 0x2c
            push edi
            push edx
            push eax
            mov edx, esi
            call DrawMapBlip
    L0049604a:
            mov eax, dword ptr [esp + 0x10]
            inc ebx
            cmp ebx, eax
            jl L00495f69
    L00496057:
            mov edx, dword ptr [gMap_view]
            dec ebp
            xor ecx, ecx
            cmp edx, 1
            sete cl
            cmp ebp, ecx
            jge L00495f42
            mov ebx, dword ptr [esp + 0x14]
    L00496072:
            mov edx, dword ptr [gCurrent_race+0x98]
            cmp dword ptr [edx + 0x210], 4
            jl L00496262
            mov eax, dword ptr [gCount_smashable_race_targets]
            xor ebp, ebp
            test eax, eax
            jle L00496262
            mov edi, offset gSmashable_race_targets+0x8
    L00496099:
            mov ecx, dword ptr [edi - 8]
            test ecx, ecx
            je L004960ae
            mov eax, dword ptr [edi - 4]
            cmp byte ptr [eax + 0x20], 1
            je L004960ae
            cmp dword ptr [eax + 0x18], ecx
            je L004960d6
    L004960ae:
            mov ecx, dword ptr [edi]
            test ecx, ecx
            jl L00496251
            lea eax, [ecx*8]
            sub eax, ecx
            mov ecx, dword ptr [gPedestrian_array]
            lea eax, [eax + eax*2]
            mov dl, byte ptr [ecx + eax*4 + 4]
            test dl, dl
            jle L00496251
    L004960d6:
            mov ecx, dword ptr [edi]
            test ecx, ecx
            jl L004960f3
            lea eax, [ecx*8]
            sub eax, ecx
            lea edx, [eax + eax*2]
            mov eax, dword ptr [gPedestrian_array]
            lea eax, [eax + edx*4 + 0x1c]
            jmp L004960f9
    L004960f3:
            mov eax, dword ptr [edi - 4]
            add eax, 0x50
    L004960f9:
            push offset gCurrent_race+0xed4
            lea ecx, [esp + 0x30]
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov edx, dword ptr [gHeadup_map_half_width]
            mov eax, dword ptr [gINT_0068d890]
            mov ecx, dword ptr [gHeadup_map_half_height]
            mov esi, dword ptr [gINT_0074ab88]
            add edx, eax
            mov eax, dword ptr [gINT_0068c858]
            add ecx, eax
            mov eax, dword ptr [gINT_0074ab8c]
            add edx, eax
            add ecx, esi
            mov dword ptr [esp + 0x28], edx
            mov dword ptr [esp + 0x20], ecx
            fild dword ptr [esp + 0x28]
            fild dword ptr [esp + 0x20]
            _emit 0xd9
        _emit 0x05
        _emit 0x50
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            fxch st(2)
            fsub dword ptr [esp + 0x38]
            fxch st(1)
            fsub dword ptr [esp + 0x3c]
            _emit 0xd9
        _emit 0x05
        _emit 0x50
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(3)
            fstp dword ptr [esp + 0x40]
            mov eax, dword ptr [gINT_0068d6f4]
            add esp, 0xc
            fxch st(2)
            faddp st(2), st(0)
            cmp eax, -1
            fstp dword ptr [esp + 0x28]
            je L00496196
            fcom dword ptr [gFLOAT_0074abc4]
            fnstsw ax
            test ah, 1
            je L004961c1
    L00496196:
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x28]
            mov dword ptr [gVector2_0068d8b0], ecx
            fstp dword ptr [gFLOAT_0074abc4]
            mov dword ptr [gVector2_0068d8b0+0x4], edx
            mov dword ptr [gINT_0068d8b8], eax
            mov dword ptr [gINT_0068d6f4], ebp
            jmp L004961c3
    L004961c1:
            fstp st(0)
    L004961c3:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            jne L00496251
            mov eax, dword ptr [esp + 0x18]
            test ah, 1
            je L00496251
            cmp dword ptr [gMap_view], 2
            jne L004961ec
            mov ecx, 1
            call PossibleLock
    L004961ec:
            mov ecx, dword ptr [gSmashy_dot]
            mov ax, word ptr [ecx + 0x36]
            mov si, word ptr [ecx + 0x34]
            push eax
            push esi
            shr ax, 1
            and eax, 0xffff
            push 0
            mov dword ptr [esp + 0x28], eax
            push 0
            fild dword ptr [esp + 0x2c]
            push ecx
            fsubr dword ptr [esp + 0x44]
            call _ftol
            shr si, 1
            and esi, 0xffff
            push eax
            mov dword ptr [esp + 0x34], esi
            fild dword ptr [esp + 0x34]
            fsubr dword ptr [esp + 0x44]
            call _ftol
            mov edx, eax
            mov ecx, ebx
            call DRPixelmapRectangleMaskedCopy
            cmp dword ptr [gMap_view], 2
            jne L00496251
            mov ecx, 1
            call PossibleUnlock
    L00496251:
            mov eax, dword ptr [gCount_smashable_race_targets]
            inc ebp
            add edi, 0xc
            cmp ebp, eax
            jl L00496099
    L00496262:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x34
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
