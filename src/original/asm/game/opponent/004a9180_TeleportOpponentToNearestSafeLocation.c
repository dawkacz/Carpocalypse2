/* Original assembly of TeleportOpponentToNearestSafeLocation. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a9180
void C2_NAKED C2_HOOK_FASTCALL TeleportOpponentToNearestSafeLocation(tOpponent_spec* pOpponent_spec) {
    __asm {
            sub esp, 0x20
            push ebx
            push esi
            mov esi, ecx
            lea eax, [esp + 0xc]
            push edi
            push eax
            mov eax, dword ptr [esi + 8]
            lea ecx, [esp + 0x24]
            lea edx, [esp + 0x18]
            push ecx
            push edx
            mov edx, dword ptr [eax + 0x10]
            xor ebx, ebx
            add edx, 0x50
            xor ecx, ecx
            mov dword ptr [esp + 0x18], ebx
            call FindNearestGeneralSection
            mov edi, eax
            cmp di, bx
            jl L004a93ac
            mov eax, dword ptr [esi + 8]
            mov dword ptr [esi + 0x68], ebx
            push ebp
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [eax + 0x12b8], ebx
            mov dword ptr [eax + 0x12c0], ebx
            mov dword ptr [eax + 0x1254], ebx
            mov dword ptr [eax + 0x135c], ebx
            mov dword ptr [eax + 0x1340], ebx
            mov dword ptr [ecx + 0x74], ebx
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x78], ebx
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x7c], ebx
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x68], ebx
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x6c], ebx
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x70], ebx
            mov eax, dword ptr [esi + 0xb0]
            test al, 8
            je L004a9230
            and al, 0xf7
            xor edx, edx
            mov dword ptr [esi + 0xb0], eax
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0x10]
            mov byte ptr [ecx + 0x20], 1
            mov ecx, esi
            call PipeSingleOppoRenderage
            mov dword ptr [gActive_car_list_rebuild_required], 1
    L004a9230:
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x78]
            fld dword ptr [eax + 0x74]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gOppo_render_zero]
            fnstsw ax
            test ah, 1
            je L004a9267
            mov al, 1
            jmp L004a9269
    L004a9267:
            xor al, al
    L004a9269:
            mov dword ptr [esi + 0x7c], ebx
            mov word ptr [esi + 0x80], di
            mov edx, dword ptr [esi + 0x7c]
            mov ecx, esi
            mov byte ptr [esi + edx*4 + 0x82], al
            mov eax, dword ptr [esi + 0x7c]
            inc eax
            or edx, 0xffffffff
            mov dword ptr [esi + 0x7c], eax
            call TopUpRandomRoute
            mov edi, 1
    L004a9293:
            movsx eax, word ptr [esi + edi*4 + 0x80]
            xor ecx, ecx
            mov cl, byte ptr [esi + edi*4 + 0x82]
            lea eax, [eax + eax*4]
            lea edx, [ecx + eax*2]
            mov eax, dword ptr [gProgram_state+0x5ec4]
            movsx ecx, word ptr [eax + edx*2]
            mov edx, dword ptr [esi + 8]
            shl ecx, 5
            mov eax, dword ptr [edx + 0x10]
            mov edx, dword ptr [gProgram_state+0x5ec0]
            mov ecx, dword ptr [ecx + edx]
            mov dword ptr [eax + 0x50], ecx
            movsx eax, word ptr [esi + edi*4 + 0x80]
            lea edx, [eax + eax*4]
            xor eax, eax
            mov al, byte ptr [esi + edi*4 + 0x82]
            lea ecx, [eax + edx*2]
            mov edx, dword ptr [gProgram_state+0x5ec4]
            movsx eax, word ptr [edx + ecx*2]
            mov ecx, dword ptr [esi + 8]
            shl eax, 5
            mov edx, dword ptr [ecx + 0x10]
            mov ecx, dword ptr [gProgram_state+0x5ec0]
            mov eax, dword ptr [eax + ecx + 4]
            mov dword ptr [edx + 0x54], eax
            xor edx, edx
            movsx eax, word ptr [esi + edi*4 + 0x80]
            mov dl, byte ptr [esi + edi*4 + 0x82]
            lea ecx, [eax + eax*4]
            lea eax, [edx + ecx*2]
            mov ecx, dword ptr [gProgram_state+0x5ec4]
            movsx edx, word ptr [ecx + eax*2]
            mov eax, dword ptr [esi + 8]
            shl edx, 5
            mov ecx, dword ptr [eax + 0x10]
            mov eax, dword ptr [gProgram_state+0x5ec0]
            mov edx, dword ptr [edx + eax + 8]
            mov dword ptr [ecx + 0x58], edx
            mov ecx, esi
            call CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck
            fld dword ptr [esi + 0x18]
            fcomp dword ptr [gIn_view_distance]
            fnstsw ax
            test ah, 0x41
            jne L004a9354
            mov dword ptr [esp + 0x10], 1
    L004a9354:
            mov eax, dword ptr [esi + 0x7c]
            inc edi
            cmp edi, eax
            jl L004a93a1
            lea ebp, [edi - 1]
            cmp eax, ebp
            jle L004a9395
            mov edx, 0xc
            sub edx, ebp
            cmp edx, ebx
            jle L004a9392
            lea ecx, [esi + 0x82]
            lea eax, [esi + ebp*4 + 0x80]
            mov edi, edx
    L004a937d:
            mov dx, word ptr [eax]
            add eax, 4
            mov word ptr [ecx - 2], dx
            mov dl, byte ptr [eax - 2]
            mov byte ptr [ecx], dl
            add ecx, 4
            dec edi
            jne L004a937d
    L004a9392:
            sub dword ptr [esi + 0x7c], ebp
    L004a9395:
            or edx, 0xffffffff
            mov ecx, esi
            xor edi, edi
            call TopUpRandomRoute
    L004a93a1:
            cmp dword ptr [esp + 0x10], ebx
            je L004a9293
            pop ebp
    L004a93ac:
            pop edi
            pop esi
            pop ebx
            add esp, 0x20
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
            nop
            nop
            nop
            nop
    }
}
