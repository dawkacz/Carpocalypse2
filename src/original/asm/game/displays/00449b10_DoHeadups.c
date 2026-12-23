/* Original assembly of DoHeadups. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00449b10
void C2_NAKED C2_HOOK_FASTCALL DoHeadups(tU32 pThe_time) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [gNet_mode]
            push ebx
            xor ebx, ebx
            push ebp
            push esi
            cmp eax, ebx
            push edi
            mov dword ptr [esp + 0x14], ecx
            je L00449b2b
            call DoNetScores
    L00449b2b:
            cmp dword ptr [gQueued_headup_count], ebx
            je L00449b9d
            call PDGetTotalTime
            sub eax, dword ptr [gLast_centre_headup]
            cmp eax, 0x3e8
            jb L00449b9d
            mov eax, dword ptr [gQueued_headups+0x8]
            mov ecx, dword ptr [gQueued_headups+0x4]
            mov edx, dword ptr [gQueued_headups]
            push 1
            push offset gQueued_headups+0xc
            push eax
            push ecx
            mov ecx, 4
            call NewTextHeadupSlot2
            mov eax, dword ptr [gQueued_headup_count]
            cmp eax, ebx
            je L00449b9d
            dec eax
            mov esi, offset gQueued_headups+0x10c
            mov edx, eax
            mov dword ptr [gQueued_headup_count], eax
            shl edx, 5
            add edx, eax
            mov edi, offset gQueued_headups
            lea ecx, [eax + edx*2]
            shl ecx, 2
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
    L00449b9d:
            mov eax, dword ptr [gHeadup_detail_level]
            cmp eax, ebx
            je L00449bee
            cmp eax, 3
            je L00449bee
            mov eax, dword ptr [gTimer_headup]
            cmp eax, ebx
            jl L00449c2f
            lea ecx, [eax + eax*4]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov edx, dword ptr [ecx*4 + gHeadups+0xc]
            lea eax, [ecx*4 + gHeadups]
            mov ecx, dword ptr [ecx*4 + gHeadups+0x4]
            mov dword ptr [eax + 0xc], 0x185
            sub ecx, edx
            mov dword ptr [eax + 8], 0xd
            add ecx, 0x185
            mov dword ptr [eax + 4], ecx
            jmp L00449c2f
    L00449bee:
            mov eax, dword ptr [gTimer_headup]
            cmp eax, ebx
            jl L00449c2f
            lea ecx, [eax + eax*4]
            lea edx, [ecx + ecx*8]
            shl edx, 1
            sub edx, eax
            mov ecx, dword ptr [edx*4 + gHeadups+0x4]
            lea eax, [edx*4 + gHeadups]
            mov edx, dword ptr [edx*4 + gHeadups+0xc]
            mov dword ptr [eax + 0xc], 0x27a
            sub ecx, edx
            mov dword ptr [eax + 8], 2
            add ecx, 0x27a
            mov dword ptr [eax + 4], ecx
    L00449c2f:
            mov edi, offset gHeadups
            mov dword ptr [esp + 0x10], ebx
            mov esi, offset gHeadups+0x44
            mov dword ptr [esp + 0x18], edi
    L00449c41:
            mov eax, dword ptr [esi - 0x44]
            mov ebp, dword ptr [gRender_screen]
            cmp eax, ebx
            je L00449f56
            cmp dword ptr [gProgram_state+0x90], 2
            je L00449c64
            cmp dword ptr [esi - 0x10], ebx
            jne L00449f56
    L00449c64:
            cmp eax, 3
            je L00449c8f
            cmp eax, 4
            je L00449ca7
            cmp eax, 1
            jne L00449c78
            cmp byte ptr [esi + 8], bl
            jne L00449c8f
    L00449c78:
            cmp eax, 2
            je L00449c86
            cmp eax, 5
            jne L00449f56
    L00449c86:
            cmp byte ptr [esi + 8], bl
            je L00449f56
    L00449c8f:
            cmp eax, 4
            je L00449ca7
            mov eax, dword ptr [esi]
            cmp eax, ebx
            je L00449ca7
            cmp dword ptr [esp + 0x14], eax
            jb L00449ca7
            mov dword ptr [edi], ebx
            jmp L00449f56
    L00449ca7:
            mov ecx, dword ptr [esi - 0x30]
            cmp ecx, ebx
            je L00449cc2
            lea eax, [esi - 0xc]
            lea edx, [esi + 4]
            push eax
            call Flash
            test eax, eax
            je L00449f56
    L00449cc2:
            mov eax, dword ptr [esi - 0x44]
            dec eax
            cmp eax, 4
            ja L00449f56
            jmp dword ptr [eax*4 + 0x449f84]
            mov edx, dword ptr [esi + 0x108]
            mov eax, dword ptr [esi - 0x10]
            lea ecx, [esi + 8]
            push ecx
            mov ecx, dword ptr [esi + 0x104]
            push edx
            mov edx, eax
            neg edx
            push ecx
            mov ecx, dword ptr [gScreen_wobble_y]
            sbb edx, edx
            and edx, ecx
            mov ecx, dword ptr [esi - 0x3c]
            add edx, ecx
            mov ecx, dword ptr [esi - 0x40]
            neg eax
            push edx
            mov edx, dword ptr [gScreen_wobble_x]
            sbb eax, eax
            and eax, edx
            add eax, ecx
            push eax
            push ebp
            call BrPixelmapText
            add esp, 0x18
            jmp L00449f56
            mov eax, dword ptr [gHeadup_detail_level]
            cmp eax, 2
            je L00449d64
            cmp eax, 5
            je L00449d64
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gCredits_won_headup]
            cmp eax, ecx
            je L00449f56
            cmp eax, dword ptr [gPed_kill_count_headup]
            je L00449f56
            cmp eax, dword ptr [gCar_kill_count_headup]
            je L00449f56
            cmp eax, dword ptr [gLaps_headup]
            je L00449f56
    L00449d64:
            mov eax, dword ptr [esi - 0x14]
            mov edx, dword ptr [esi - 0x10]
            cmp eax, ebx
            mov eax, dword ptr [esi - 0x34]
            push eax
            mov eax, dword ptr [esi + 0x104]
            lea ecx, [esi + 8]
            push ecx
            push eax
            mov ecx, edx
            je L00449dad
            mov eax, dword ptr [gScreen_wobble_y]
            neg ecx
            sbb ecx, ecx
            and ecx, eax
            mov eax, dword ptr [esi - 0x3c]
            add ecx, eax
            mov eax, dword ptr [esi - 0x40]
            neg edx
            push ecx
            mov ecx, dword ptr [gScreen_wobble_x]
            sbb edx, edx
            and edx, ecx
            mov ecx, ebp
            add edx, eax
            call DRPixelmapCleverText
            jmp L00449f56
    L00449dad:
            mov eax, dword ptr [gScreen_wobble_y]
            neg ecx
            sbb ecx, ecx
            and ecx, eax
            mov eax, dword ptr [esi - 0x3c]
            add ecx, eax
            mov eax, dword ptr [esi - 0x40]
            neg edx
            push ecx
            mov ecx, dword ptr [gScreen_wobble_x]
            sbb edx, edx
            and edx, ecx
            mov ecx, ebp
            add edx, eax
            call DRPixelmapText
            jmp L00449f56
            mov edx, dword ptr [esi - 0x10]
            mov edi, dword ptr [gScreen_wobble_y]
            mov eax, dword ptr [esi - 0x3c]
            push 1
            neg edx
            sbb edx, edx
            xor ecx, ecx
            mov cx, word ptr [ebp + 0x34]
            and edx, edi
            lea edi, [edx + eax]
            mov eax, 0x66666667
            lea edx, [edi + 0x3c]
            push edx
            lea edx, [ecx + ecx*8]
            imul edx
            sar edx, 2
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x66666667
            push edx
            imul ecx
            sar edx, 2
            mov ecx, edx
            push edi
            mov edi, dword ptr [esi + 0x104]
            mov eax, 0x8d3dcb09
            shr ecx, 0x1f
            add edx, ecx
            sub edi, offset gFonts
            push edx
            imul edi
            mov ecx, edx
            push ebp
            add ecx, edi
            lea ebp, [esi + 8]
            sar ecx, 9
            mov edx, ecx
            shr edx, 0x1f
            add ecx, edx
            mov edx, ebp
            call OoerrIveGotTextInMeBoxMissus
            mov edi, dword ptr [esp + 0x18]
            jmp L00449f56
            mov eax, dword ptr [esi + 0x118]
            sub eax, ebx
            je L00449eec
            dec eax
            je L00449eb0
            dec eax
            jne L00449f56
            mov ecx, dword ptr [gFrame_period]
            mov ebp, dword ptr [esi + 0x10c]
            mov eax, ecx
            shl eax, 6
            add eax, ecx
            mov ecx, dword ptr [esi + 0x114]
            lea edx, [eax + eax*4]
            mov eax, 0x10624dd3
            mul edx
            shr edx, 6
            sub ebp, edx
            mov eax, ebp
            mov dword ptr [esi + 0x10c], ebp
            cmp eax, ecx
            jg L00449f35
            mov dword ptr [edi], ebx
            jmp L00449f56
    L00449eb0:
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esi + 0x11c]
            sub edx, ecx
            cmp edx, 0x3e8
            jbe L00449ed9
            mov dword ptr [esi + 0x118], 2
            call GetTotalTime
            mov dword ptr [esi + 0x11c], eax
    L00449ed9:
            mov eax, dword ptr [esi + 0x108]
            mov ecx, dword ptr [esi - 0x3c]
            mov edx, dword ptr [esi - 0x38]
            push ebx
            push 2
            push eax
            push ecx
            jmp L00449f4e
    L00449eec:
            mov ecx, dword ptr [gFrame_period]
            mov eax, ecx
            shl eax, 6
            add eax, ecx
            mov ecx, dword ptr [esi + 0x10c]
            lea edx, [eax + eax*4]
            mov eax, 0x10624dd3
            mul edx
            shr edx, 6
            sub ecx, edx
            mov eax, ecx
            mov dword ptr [esi + 0x10c], ecx
            cmp eax, ebx
            jg L00449f35
            mov dword ptr [esi + 0x10c], ebx
            mov dword ptr [esi + 0x118], 1
            call GetTotalTime
            mov dword ptr [esi + 0x11c], eax
    L00449f35:
            mov eax, dword ptr [esi + 0x108]
            mov ecx, dword ptr [esi - 0x3c]
            mov edx, dword ptr [esi - 0x38]
            push ebx
            push 2
            push eax
            mov eax, dword ptr [esi + 0x10c]
            push ecx
            add edx, eax
    L00449f4e:
            lea ecx, [esi + 8]
            call PolyFontText
    L00449f56:
            mov ebp, dword ptr [esp + 0x10]
            add edi, 0x164
            inc ebp
            add esi, 0x164
            cmp edi, offset gLast_earn_time
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [esp + 0x18], edi
            jl L00449c41
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
            nop
            _emit 0xd6
            _emit 0x9c
            _emit 0x44
            _emit 0x00
            _emit 0x1f
            _emit 0x9d
            _emit 0x44
            _emit 0x00
            _emit 0x35
            _emit 0x9f
            _emit 0x44
            _emit 0x00
            _emit 0x59
            _emit 0x9e
            _emit 0x44
            _emit 0x00
            _emit 0xdb
            _emit 0x9d
            _emit 0x44
            _emit 0x00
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
