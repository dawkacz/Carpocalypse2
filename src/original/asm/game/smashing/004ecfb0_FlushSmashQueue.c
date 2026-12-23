/* Original assembly of FlushSmashQueue. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ecfb0
void C2_NAKED C2_HOOK_FASTCALL FlushSmashQueue(int pFlush_powerups) {
    __asm {
            sub esp, 0x70
            mov edx, dword ptr [gCount_queued_smashes]
            push ebx
            push ebp
            push esi
            test edx, edx
            push edi
            mov dword ptr [esp + 0x4c], ecx
            mov dword ptr [esp + 0x30], 0
            jle L004ed25e
            mov ebp, offset gQueued_smashes+0x4c
    L004ecfd6:
            mov eax, dword ptr [ebp - 0x44]
            mov dword ptr [esp + 0x24], eax
            mov ecx, dword ptr [eax + 0x18]
            test ecx, ecx
            je L004ed1e7
            mov eax, dword ptr [ebp - 0xc]
            test eax, eax
            je L004ed025
            mov ecx, 0xc
            mov esi, ebp
            mov edi, offset gMatrix34_006b78a0
            lea eax, [ebp + 0x30]
            rep movsd
            mov ecx, dword ptr [eax]
            mov dword ptr [gINT_006a3334], 1
            mov dword ptr [gVector3_006a4688], ecx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [gVector3_006a4688+0x4], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [gVector3_006a4688+0x8], eax
            jmp L004ed02f
    L004ed025:
            mov dword ptr [gINT_006a3334], 0
    L004ed02f:
            mov ecx, dword ptr [ebp - 0x10]
            mov ebx, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ebp - 4]
            mov eax, dword ptr [ebp - 0x48]
            mov edi, dword ptr [ebp - 0x3c]
            mov dword ptr [esp + 0x34], ecx
            mov ecx, dword ptr [ebp - 0x4c]
            lea esi, [ebp - 0x2c]
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x38], edx
            mov dword ptr [esp + 0x3c], eax
            mov dword ptr [esp + 0x2c], ecx
            call GetTotalTime
            mov ecx, dword ptr [edi + 0x48]
            mov edx, dword ptr [edi + 0x4c]
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x14], edx
            lea eax, [ecx - 1]
            cmp edx, eax
            jge L004ed1e7
            cmp ebx, ecx
            jl L004ed080
            mov ebx, eax
            mov dword ptr [esp + 0x28], ebx
    L004ed080:
            mov edx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x24]
            mov ecx, edi
            xor ecx, edx
            mov edx, dword ptr [gUniverse_actor]
            mov dword ptr [esp + 0x44], ecx
            push edx
            lea ecx, [esp + 0x54]
            push eax
            push ecx
            call BrActorToActorMatrix34
            mov ecx, dword ptr [esp + 0x38]
            add esp, 0xc
            mov edx, edi
            push ebx
            call ActuallySmashCarPart
            mov edx, dword ptr [gCount_shrapnel_shower_calls]
            mov ecx, dword ptr [edi + 0x50]
            lea eax, [ebx + ebx*4]
            mov dword ptr [esp + 0x40], edx
            lea edx, [ebx + eax*2]
            shl edx, 4
            add edx, ebx
            lea eax, [ecx + edx*4 + 0x14]
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x48], eax
            lea eax, [edx + 1]
            lea edx, [eax + eax*4]
            lea edx, [eax + edx*2]
            shl edx, 4
            add edx, eax
            cmp eax, ebx
            lea ecx, [ecx + edx*4]
            jg L004ed1a9
            add ecx, 0x2bc
            mov dword ptr [esp + 0x10], ecx
            mov ecx, ebx
            sub ecx, eax
            inc ecx
            mov dword ptr [esp + 0x2c], ecx
    L004ed101:
            mov eax, dword ptr [esp + 0x10]
            test byte ptr [eax], 1
            je L004ed117
            mov eax, dword ptr [esp + 0x14]
            mov edx, ebx
            sub edx, eax
            cmp edx, 1
            jne L004ed190
    L004ed117:
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esi]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            mov eax, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x38]
            push eax
            push esi
            faddp st(1), st(0)
            push ecx
            lea eax, [esp + 0x5c]
            mov ecx, dword ptr [esp + 0x48]
            lea ebx, [ebp - 0x38]
            fsqrt
            fstp st(1)
            fstp dword ptr [esp]
            push 0
            push 0
            push eax
            mov eax, dword ptr [esp + 0x58]
            push eax
            mov eax, dword ptr [esp + 0x3c]
            push eax
            mov eax, dword ptr [esp + 0x44]
            push eax
            lea eax, [ebp - 0x20]
            push eax
            push eax
            mov eax, dword ptr [esp + 0x70]
            push ebx
            push eax
            mov eax, dword ptr [esp + 0x7c]
            push eax
            push edi
            call SmashItIntoVerySmallPiecesIndeed
            mov ecx, dword ptr [esp + 0x2c]
            mov ebx, dword ptr [esp + 0x28]
    L004ed190:
            mov edx, dword ptr [esp + 0x10]
            add edx, 0x2c4
            dec ecx
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [esp + 0x2c], ecx
            jne L004ed101
    L004ed1a9:
            mov eax, dword ptr [edi + 0x44]
            test eax, eax
            je L004ed1e7
            mov ecx, dword ptr [eax + 4]
            test ecx, ecx
            je L004ed1e7
            mov eax, dword ptr [edi + 0x4c]
            lea edx, [eax + eax*4]
            lea edx, [eax + edx*2]
            shl edx, 4
            add edx, eax
            mov eax, dword ptr [edi + 0x50]
            mov eax, dword ptr [eax + edx*4 + 0x2c0]
            sub eax, 0
            je L004ed1e4
            dec eax
            je L004ed1df
            dec eax
            jne L004ed1e7
            mov byte ptr [ecx], 0x3f
            jmp L004ed1e7
    L004ed1df:
            mov byte ptr [ecx], 0x3e
            jmp L004ed1e7
    L004ed1e4:
            mov byte ptr [ecx], 0x58
    L004ed1e7:
            mov eax, dword ptr [esp + 0x30]
            mov edx, dword ptr [gCount_queued_smashes]
            inc eax
            add ebp, 0x88
            cmp eax, edx
            mov dword ptr [esp + 0x30], eax
            jl L004ecfd6
            test edx, edx
            jle L004ed25e
            mov edi, 1
            mov esi, offset gQueued_smashes+0x44
    L004ed212:
            cmp dword ptr [esi], 0
            je L004ed250
            mov ecx, dword ptr [esi - 0x3c]
            mov edx, 0x7fff
            mov ebx, dword ptr [ecx + 0x18]
            mov ecx, ebx
            call DRModelUpdateAndKevificateMaterials
            mov edx, dword ptr [gCount_queued_smashes]
            cmp edi, edx
            jge L004ed250
            mov eax, edx
            lea ecx, [esi + 0x4c]
            sub eax, edi
    L004ed23a:
            mov ebp, dword ptr [ecx]
            cmp ebx, dword ptr [ebp + 0x18]
            jne L004ed247
            mov dword ptr [esi], 0
    L004ed247:
            add ecx, 0x88
            dec eax
            jne L004ed23a
    L004ed250:
            inc edi
            add esi, 0x88
            lea eax, [edi - 1]
            cmp eax, edx
            jl L004ed212
    L004ed25e:
            mov eax, dword ptr [esp + 0x4c]
            xor ebx, ebx
            cmp eax, ebx
            jne L004ed29f
            mov eax, dword ptr [gSize_powerup_queue]
            xor edi, edi
            cmp eax, ebx
            jle L004ed299
            mov esi, offset gPowerup_queue+0x4
    L004ed278:
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [esi - 4]
            call GotPowerup
            mov edx, dword ptr [esi + 4]
            mov ecx, dword ptr [esi]
            call MayQueuePowerupRespawn
            mov eax, dword ptr [gSize_powerup_queue]
            inc edi
            add esi, 0xc
            cmp edi, eax
            jl L004ed278
    L004ed299:
            mov dword ptr [gSize_powerup_queue], ebx
    L004ed29f:
            pop edi
            pop esi
            mov dword ptr [gCount_queued_smashes], ebx
            pop ebp
            pop ebx
            add esp, 0x70
            ret
            nop
            nop
            nop
    }
}
