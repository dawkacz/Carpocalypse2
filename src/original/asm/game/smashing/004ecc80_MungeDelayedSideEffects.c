/* Original assembly of MungeDelayedSideEffects. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ecc80
void C2_NAKED C2_HOOK_FASTCALL MungeDelayedSideEffects(void) {
    __asm {
            sub esp, 0x28
            push ebx
            push ebp
            push esi
            push edi
            call GetTotalTime
            mov esi, eax
            mov edi, offset gSmash_explosions+0x88
            mov dword ptr [esp + 0x1c], esi
    L004ecc97:
            mov eax, dword ptr [edi - 0x84]
            xor edx, edx
            cmp eax, edx
            je L004ece81
            mov eax, dword ptr [edi - 0x88]
            sub eax, edx
            je L004ecd38
            dec eax
            jne L004ece81
            cmp esi, dword ptr [edi - 0x68]
            jb L004ece81
            cmp dword ptr [edi + 8], 1
            jne L004ecd13
            mov ecx, dword ptr [edi]
            mov eax, dword ptr [ecx + 0x14]
            cmp byte ptr [eax], 0x26
            jne L004ecd13
            mov al, byte ptr [eax + 1]
            cmp al, 0x30
            jl L004ecd13
            cmp al, 0x39
            jg L004ecd13
            call DoPullActorFromWorld
            mov eax, dword ptr [edi]
            lea edx, [edi - 0x64]
            push 0
            push 1
            mov ecx, dword ptr [eax + 0x14]
            lea eax, [edi - 0x80]
            push edx
            push eax
            mov byte ptr [ecx + 3], 0x21
            mov edx, dword ptr [edi + 0xc]
            lea ecx, [edi - 0x74]
            push ecx
            mov ecx, dword ptr [edi + 0x10]
            push edx
            mov edx, dword ptr [edi]
            call BashObject
            fstp st(0)
            jmp L004ece77
    L004ecd13:
            push edx
            lea eax, [edi - 0x64]
            push 1
            lea ecx, [edi - 0x80]
            push eax
            mov eax, dword ptr [edi + 0xc]
            lea edx, [edi - 0x74]
            push ecx
            mov ecx, dword ptr [edi + 0x10]
            push edx
            push eax
            lea edx, [edi - 0x48]
            call SmashEnvironment
            fstp st(0)
            jmp L004ece77
    L004ecd38:
            mov ecx, dword ptr [edi - 0x64]
            lea eax, [edi - 0x60]
            cmp ecx, edx
            lea ebx, [edi - 0x80]
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x18], edx
            mov ebp, eax
            jle L004ece64
    L004ecd57:
            cmp esi, dword ptr [ebp + 4]
            jb L004ece3b
            mov ecx, dword ptr [ebp]
            mov edx, dword ptr [ecx + 0x5c]
            test edx, edx
            jne L004ece2c
            call DoPullActorFromWorld
            mov esi, eax
            test esi, esi
            je L004ece28
            test dword ptr [esi + 0x100], 0x10000
            je L004ecd95
            mov ecx, esi
            call MakeLiftGoUp
            jmp L004ece1e
    L004ecd95:
            mov edx, dword ptr [ebp]
            mov ecx, dword ptr [ebx + 0x18]
            add edx, 0x50
            lea eax, [ebx + 0xc]
            push edx
            push eax
            push offset gZero_vector__smash
            lea edx, [esp + 0x38]
            push 0x3f800000
            lea eax, [esp + 0x30]
            push edx
            push eax
            mov edx, ebx
            call ApplyInitialMovement
            fld dword ptr [esp + 0x20]
            fmul qword ptr [gDouble_0058aeb8]
            mov ecx, dword ptr [esi + 8]
            fstp dword ptr [ecx + 0x68]
            fld dword ptr [esp + 0x24]
            fmul qword ptr [gDouble_0058aeb8]
            mov edx, dword ptr [esi + 8]
            fstp dword ptr [edx + 0x6c]
            fld dword ptr [esp + 0x28]
            fmul qword ptr [gDouble_0058aeb8]
            mov eax, dword ptr [esi + 8]
            fstp dword ptr [eax + 0x70]
            fld dword ptr [esp + 0x2c]
            fmul qword ptr [gDouble_0058af18]
            mov ecx, dword ptr [esi + 8]
            fstp dword ptr [ecx + 0x74]
            fld dword ptr [esp + 0x30]
            fmul qword ptr [gDouble_0058af18]
            mov edx, dword ptr [esi + 8]
            fstp dword ptr [edx + 0x78]
            fld dword ptr [esp + 0x34]
            fmul qword ptr [gDouble_0058af18]
            mov eax, dword ptr [esi + 8]
            fstp dword ptr [eax + 0x7c]
    L004ece1e:
            mov ecx, dword ptr [esi + 8]
            mov byte ptr [ecx + 0xec], 0
    L004ece28:
            mov eax, dword ptr [esp + 0x10]
    L004ece2c:
            mov ecx, dword ptr [esp + 0x14]
            mov esi, dword ptr [esp + 0x1c]
            inc ecx
            mov dword ptr [esp + 0x14], ecx
            jmp L004ece4d
    L004ece3b:
            mov edx, dword ptr [ebp]
            mov dword ptr [eax], edx
            mov ecx, dword ptr [ebp + 4]
            mov dword ptr [eax + 4], ecx
            add eax, 8
            mov dword ptr [esp + 0x10], eax
    L004ece4d:
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [edi - 0x64]
            inc ecx
            add ebp, 8
            cmp ecx, edx
            mov dword ptr [esp + 0x18], ecx
            jl L004ecd57
    L004ece64:
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [ebx + 0x1c]
            sub ecx, edx
            mov dword ptr [ebx + 0x1c], ecx
            mov eax, dword ptr [edi - 0x64]
            test eax, eax
            jne L004ece81
    L004ece77:
            mov dword ptr [edi - 0x84], 0
    L004ece81:
            add edi, 0xc8
            cmp edi, offset gPowerup_respawn_smashable+0x88
            jl L004ecc97
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x28
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
