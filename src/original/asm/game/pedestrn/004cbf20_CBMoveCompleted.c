/* Original assembly of CBMoveCompleted. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004cbf20
int C2_NAKED C2_HOOK_FASTCALL CBMoveCompleted(tPed_character_instance* pCharacter) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            push edi
            mov ebp, ecx
            call GetTotalTime
            movsx edx, byte ptr [ebp + 7]
            mov edi, eax
            mov eax, dword ptr [ebp]
            mov esi, dword ptr [ebp + 0xe4]
            mov ecx, dword ptr [eax + 0x28]
            mov eax, dword ptr [ecx + 0x40]
            mov ebx, dword ptr [eax + edx*8]
            mov al, byte ptr [ebp + 0x14]
            test al, 4
            je L004cbf52
            call SetPedRetainRootMode
    L004cbf52:
            lea eax, [ebx - 2]
            cmp eax, 0x6f
            ja L004cc1f0
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x4cc244]
            jmp dword ptr [ecx*4 + 0x4cc224]
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004cbfa6
            mov cl, byte ptr [eax + 0x20]
            test cl, cl
            je L004cbfa6
            mov ecx, dword ptr [eax + 0x9c]
            test ecx, ecx
            je L004cbfa6
            mov edx, dword ptr [eax + 0xa0]
            test edx, edx
            jl L004cbfa6
            call DRS3SoundStillPlaying
            test eax, eax
            je L004cbfa6
            mov edx, dword ptr [esi + 0xc]
            mov ecx, dword ptr [edx + 0x9c]
            call DRS3StopSound
    L004cbfa6:
            mov eax, dword ptr [gPeds_suicidal]
            test eax, eax
            jne L004cbff7
            fld dword ptr [ebp + 0xc0]
            fld dword ptr [ebp + 0xc4]
            fld dword ptr [ebp + 0xc8]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a9c8]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a9c8]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a9c8]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            push edi
            push 0
            fstp dword ptr [esp + 0x20]
            lea edx, [esp + 0x18]
            mov ecx, esi
            call SetPedXZDirection
    L004cbff7:
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [gPed_flags_0058f2e4]
            mov eax, dword ptr [eax + 0xc]
            test ecx, eax
            jne L004cc047
            test dword ptr [gPed_flags_0058f2e4+0x8], eax
            jne L004cc047
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004cc047
            mov dword ptr [eax + 0x80], 0x64
            mov ecx, dword ptr [esi + 0xc]
            push 1
            push edi
            mov dword ptr [ecx + 0xb8], 0x3db851ec
            mov edx, dword ptr [esi + 0xc]
            push 0
            push 0
            mov eax, dword ptr [edx + 0x80]
            mov edx, 0x29
            push eax
            jmp L004cc1e9
    L004cc047:
            push 1
            push edi
            push 0
            push 0
            push -1
            mov edx, 0x29
            jmp L004cc1e9
            mov ecx, dword ptr [esi]
            mov eax, dword ptr [ecx + 0xc]
            mov ecx, dword ptr [gPed_flags_0058f2e4]
            test ecx, eax
            jne L004cc0aa
            test dword ptr [gPed_flags_0058f2e4+0x8], eax
            jne L004cc0aa
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004cc0aa
            mov dword ptr [eax + 0x80], 0x64
            mov edx, dword ptr [esi + 0xc]
            push 1
            push edi
            mov dword ptr [edx + 0xb8], 0x3db851ec
            mov eax, dword ptr [esi + 0xc]
            push 0
            push 0
            mov ecx, dword ptr [eax + 0x80]
            mov edx, 0x28
            push ecx
            jmp L004cc1e9
    L004cc0aa:
            push 1
            push edi
            push 0
            push 0
            push -1
            mov edx, 0x28
            jmp L004cc1e9
            push 5
            push edi
            push 1
            push 0
            push -1
            mov edx, 0x61
            jmp L004cc1e9
            mov al, byte ptr [esi + 4]
            push 5
            push edi
            push 0
            test al, al
            push 0
            push -1
            jle L004cc196
            mov edx, 0x5d
            mov ecx, esi
            call SetPedMove
            mov al, byte ptr [esi + 4]
            test al, al
            jle L004cc1f0
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004cc1f0
            mov dword ptr [eax + 0x1c], 0x65e4e0
            mov edx, dword ptr [esi + 0xc]
            xor ebx, ebx
            mov dword ptr [edx + 0x78], edi
            mov eax, dword ptr [esi + 0xc]
            mov byte ptr [eax + 0x1a], 0
            mov edi, dword ptr [esi]
            mov ecx, dword ptr [esi + 0xc]
            mov eax, dword ptr [edi]
            mov edx, dword ptr [ecx + 0x1c]
            mov ecx, dword ptr [eax + 0x28]
            mov al, byte ptr [edi + 4]
            mov bl, byte ptr [edx + 1]
            movsx ebp, byte ptr [ecx + 0x4d]
            test al, al
            jl L004cc1f0
            test ebp, ebp
            push 0
            mov ecx, edi
            jge L004cc16a
            call GetCharacterModelSet
            mov ecx, dword ptr [edi + 0xe4]
            mov edx, ebp
            push eax
            push -1
            push 0
            call PipeSinglePedModelChange
            mov edx, ebx
            mov ecx, edi
            push 0
            call SetCharacterAllBonesModel
            jmp L004cc1f0
    L004cc16a:
            call GetCharacterModelSet
            mov edx, ebp
            mov ecx, edi
            push eax
            push ebx
            call GetCharacterBoneModel
            mov ecx, dword ptr [edi + 0xe4]
            mov edx, ebp
            push eax
            call PipeSinglePedModelChange
            mov edx, ebp
            mov ecx, edi
            push 0
            push ebx
            call SetCharacterBoneModel
            jmp L004cc1f0
    L004cc196:
            mov edx, 0x5e
            jmp L004cc1e9
            push 0x3f800000
            push 0x3f800000
            mov edx, edi
            mov ecx, esi
            call DoPostElectricution
            jmp L004cc1f0
            mov eax, dword ptr [gBlind_pedestrians]
            test eax, eax
            jne L004cc1db
            mov eax, dword ptr [gPed_valium_left]
            test eax, eax
            jne L004cc1db
            push 0
            mov edx, edi
            mov ecx, esi
            mov dword ptr [esi + 0x10], 0
            call StartPedRunning
            mov dword ptr [esi + 0x28], edi
            jmp L004cc1f0
    L004cc1db:
            push 0
            push edi
            push 0
            push 0
            push -1
            mov edx, 0x1e
    L004cc1e9:
            mov ecx, esi
            call SetPedMove
    L004cc1f0:
            mov eax, dword ptr [esi + 0xc]
            xor ecx, ecx
            cmp eax, ecx
            je L004cc20f
            mov eax, dword ptr [eax + 0xb0]
            cmp eax, ecx
            je L004cc20f
            mov dword ptr [eax + 0x14], ecx
            mov edx, dword ptr [esi + 0xc]
            mov dword ptr [edx + 0xb0], ecx
    L004cc20f:
            call ClearPedRetainRootMode
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
            lea ecx, [ecx]
            _emit 0x6d
            _emit 0xbf
            _emit 0x4c
            _emit 0x00
            _emit 0x6d
            _emit 0xbf
            _emit 0x4c
            _emit 0x00
            _emit 0x5a
            _emit 0xc0
            _emit 0x4c
            _emit 0x00
            _emit 0xb2
            _emit 0xc1
            _emit 0x4c
            _emit 0x00
            _emit 0xbd
            _emit 0xc0
            _emit 0x4c
            _emit 0x00
            _emit 0xd0
            _emit 0xc0
            _emit 0x4c
            _emit 0x00
            _emit 0x9d
            _emit 0xc1
            _emit 0x4c
            _emit 0x00
            _emit 0xf0
            _emit 0xc1
            _emit 0x4c
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x01
            _emit 0x01
            _emit 0x07
            _emit 0x02
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x05
            _emit 0x05
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x06
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
