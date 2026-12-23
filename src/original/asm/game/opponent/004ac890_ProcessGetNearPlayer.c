/* Original assembly of ProcessGetNearPlayer. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ac890
void C2_NAKED C2_HOOK_FASTCALL ProcessGetNearPlayer(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    __asm {
            mov eax, edx
            push ebp
            push esi
            sub eax, 0
            push edi
            mov esi, ecx
            je L004ac99e
            dec eax
            jne L004ac9d2
            mov ecx, dword ptr [esi + 8]
            xor eax, eax
            mov ax, word ptr [ecx + 0x80]
            and al, 0
            cmp eax, 0x300
            jne L004ac8ef
            fld dword ptr [esi + 0x14]
            fcomp dword ptr [gOppo_pursuit_precinct_distance]
            fnstsw ax
            test ah, 0x41
            jne L004ac8ef
            add ecx, 0xec
            push ecx
            push offset gMatchFloat_0065b1ac
            call DoNotDprintf_opponent
            add esp, 8
            push 9
            push esi
            call NewObjective
            add esp, 8
            pop edi
            pop esi
            pop ebp
            ret
    L004ac8ef:
            mov ax, word ptr [esi + 0xe8]
            cmp ax, 0x4e20
            jle L004ac945
            movsx ebp, ax
            mov eax, dword ptr [esi + 0x7c]
            sub ebp, 0x4e20
            cmp eax, ebp
            jle L004ac93c
            mov edi, 0xc
            sub edi, ebp
            test edi, edi
            jle L004ac939
            lea ecx, [esi + 0x82]
            lea eax, [esi + ebp*4 + 0x80]
    L004ac924:
            mov dx, word ptr [eax]
            add eax, 4
            mov word ptr [ecx - 2], dx
            mov dl, byte ptr [eax - 2]
            mov byte ptr [ecx], dl
            add ecx, 4
            dec edi
            jne L004ac924
    L004ac939:
            sub dword ptr [esi + 0x7c], ebp
    L004ac93c:
            mov word ptr [esi + 0xe8], 0x4e20
    L004ac945:
            cmp dword ptr [esi + 0x7c], 0xa
            jg L004ac959
            push 0
            mov edx, offset gProgram_state+0xac
            mov ecx, esi
            call NewCalcGetNearPlayerRoute
    L004ac959:
            push 0
            push 0
            push 0
            mov edx, 1
            mov ecx, esi
            call ProcessFollowPath
            cmp eax, 2
            je L004ac97a
            cmp eax, 1
            jne L004ac9d2
            cmp eax, 2
            jne L004ac98e
    L004ac97a:
            push offset gProgram_state+0xac
            push 2
            push esi
            call NewObjective
            add esp, 0xc
            pop edi
            pop esi
            pop ebp
            ret
    L004ac98e:
            mov eax, dword ptr [esi + 8]
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065b16c
            jmp L004ac9ad
    L004ac99e:
            mov ecx, dword ptr [esi + 8]
            add ecx, 0xec
            push ecx
            push offset gMatchFloat_0065b138
    L004ac9ad:
            call DoNotDprintf_opponent
            add esp, 8
            mov edx, offset gProgram_state+0xac
            mov ecx, esi
            push 1
            call NewCalcGetNearPlayerRoute
            xor edx, edx
            mov ecx, esi
            push 0
            push 0
            push 0
            call ProcessFollowPath
    L004ac9d2:
            pop edi
            pop esi
            pop ebp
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
    }
}
