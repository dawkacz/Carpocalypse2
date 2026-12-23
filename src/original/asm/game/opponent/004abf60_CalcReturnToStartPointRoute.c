/* Original assembly of CalcReturnToStartPointRoute. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004abf60
void C2_NAKED C2_HOOK_FASTCALL CalcReturnToStartPointRoute(tOpponent_spec* pOpponent_spec) {
    __asm {
            sub esp, 0x70
            lea eax, [esp + 4]
            lea edx, [esp + 8]
            push ebp
            push esi
            mov ebp, ecx
            push edi
            push eax
            lea ecx, [esp + 0x24]
            mov eax, dword ptr [ebp + 8]
            push ecx
            mov dword ptr [ebp + 0x7c], 0
            push edx
            mov edx, dword ptr [eax + 0x10]
            xor ecx, ecx
            add edx, 0x50
            call FindNearestGeneralSection
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            mov ecx, eax
            faddp st(1), st(0)
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [DAT_0058a4e8]
            fnstsw ax
            test ah, 0x41
            jne L004abfe9
            fdivr qword ptr [DAT_0058a4a0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x1c]
            jmp L004ac003
    L004abfe9:
            fstp st(0)
            mov dword ptr [esp + 0x14], 0x3f800000
            mov dword ptr [esp + 0x18], 0
            mov dword ptr [esp + 0x1c], 0
    L004ac003:
            mov eax, dword ptr [ebp + 8]
            fld dword ptr [eax + 0x78]
            fld dword ptr [eax + 0x70]
            fld dword ptr [eax + 0x74]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gOppo_render_zero]
            fnstsw ax
            test ah, 0x41
            mov eax, dword ptr [ebp + 0x7c]
            jne L004ac053
            cmp eax, 0xc
            jge L004ac06e
            mov word ptr [ebp + eax*4 + 0x80], cx
            mov ecx, dword ptr [ebp + 0x7c]
            mov byte ptr [ebp + ecx*4 + 0x82], 1
            jmp L004ac06b
    L004ac053:
            cmp eax, 0xc
            jge L004ac06e
            mov word ptr [ebp + eax*4 + 0x80], cx
            mov edx, dword ptr [ebp + 0x7c]
            mov byte ptr [ebp + edx*4 + 0x82], 0
    L004ac06b:
            inc dword ptr [ebp + 0x7c]
    L004ac06e:
            mov eax, dword ptr [ebp + 0x7c]
            push ebp
            push 0
            push 1
            mov cx, word ptr [ebp + eax*4 + 0x7c]
            mov word ptr [esp + 0x38], cx
            mov dl, byte ptr [ebp + eax*4 + 0x7e]
            mov eax, dword ptr [gSFS_count]
            mov dword ptr [gSFS_cycles_this_time], 0
            inc eax
            lea ecx, [esp + 0x18]
            mov dword ptr [gSFS_count], eax
            mov ax, word ptr [ebp + 0x1a0]
            push eax
            mov byte ptr [esp + 0x3e], dl
            push ecx
            lea edx, [esp + 0x68]
            lea ecx, [esp + 0x40]
            call SearchForSection
            mov eax, dword ptr [gSFS_cycles_this_time]
            mov esi, dword ptr [gSFS_total_cycles]
            mov ecx, dword ptr [gSFS_max_cycles]
            add esi, eax
            cmp eax, ecx
            mov dword ptr [gSFS_total_cycles], esi
            jle L004ac0dc
            mov ecx, eax
            mov dword ptr [gSFS_max_cycles], ecx
    L004ac0dc:
            fild dword ptr [gSFS_total_cycles]
            sub esp, 8
            fidiv dword ptr [gSFS_count]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push ecx
            push offset gMatchFloat_0065aed8
            call DoNotDprintf_opponent
            mov ecx, dword ptr [esp + 0x1c]
            add esp, 0x10
            cmp ecx, 1
            jle L004ac140
            mov edx, dword ptr [ebp + 0x7c]
            mov eax, 0xc
            sub eax, edx
            dec ecx
            cmp ecx, eax
            jge L004ac116
            mov eax, ecx
    L004ac116:
            mov ecx, eax
            lea esi, [esp + 0x58]
            lea edi, [ebp + edx*4 + 0x80]
            mov edx, 2
            rep movsd
            mov ecx, dword ptr [ebp + 0x7c]
            add ecx, eax
            mov dword ptr [ebp + 0x7c], ecx
            mov ecx, ebp
            call TopUpRandomRoute
            pop edi
            pop esi
            pop ebp
            add esp, 0x70
            ret
    L004ac140:
            mov edx, dword ptr [ebp + 8]
            add edx, 0xec
            push edx
            push offset gMatchFloat_0065ae8c
            call DoNotDprintf_opponent
            mov eax, dword ptr [ebp + 0x7c]
            add esp, 8
            cmp eax, 0xc
            jg L004ac16d
            mov edx, 0xe
            mov ecx, ebp
            sub edx, eax
            call TopUpRandomRoute
    L004ac16d:
            pop edi
            pop esi
            pop ebp
            add esp, 0x70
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
    }
}
