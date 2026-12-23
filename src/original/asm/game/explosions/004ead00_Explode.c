/* Original assembly of Explode. explosions.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ead00
void C2_NAKED C2_HOOK_FASTCALL Explode(tExplosion_animation* pExplosion_animation, br_actor* pActor, br_bounds3* pBounds, br_vector3* pPos) {
    __asm {
            sub esp, 0x4c
            push ebx
            push ebp
            push esi
            mov esi, edx
            mov ebx, ecx
            push edi
            mov dword ptr [esp + 0x3c], esi
            mov dword ptr [esp + 0x4c], ebx
            call GetTotalTime
            test esi, esi
            mov dword ptr [esp + 0x38], eax
            je L004eb012
            mov eax, dword ptr [ebx]
            mov ebp, dword ptr [ebx + 4]
            test eax, eax
            mov dword ptr [esp + 0x1c], 0
            jle L004eb012
            mov esi, dword ptr [esp + 0x60]
            mov edi, dword ptr [esp + 0x64]
    L004ead41:
            movsx edx, word ptr [ebp + 2]
            movsx ecx, word ptr [ebp]
            call IRandomBetween
            fld dword ptr [ebp + 0x18]
            fld dword ptr [ebp + 0x24]
            fld dword ptr [ebp + 0x1c]
            fld dword ptr [ebp + 0x28]
            fld dword ptr [ebp + 0x20]
            fld dword ptr [ebp + 0x2c]
            fxch st(5)
            fmul dword ptr [esi + 0xc]
            test eax, eax
            mov dword ptr [esp + 0x48], eax
            mov dword ptr [esp + 0x18], 0
            fstp dword ptr [esp + 0x24]
            fxch st(3)
            fmul dword ptr [esi + 0xc]
            fxch st(2)
            fmul dword ptr [esi + 0x10]
            fxch st(1)
            fmul dword ptr [esi + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esi + 0x14]
            fxch st(2)
            fstp dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esi + 0x14]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x30]
            jle L004eaffc
            jmp L004eadb6
    L004eadb2:
            mov edi, dword ptr [esp + 0x64]
    L004eadb6:
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x24]
            push eax
            push ecx
            call FRandomBetween
            mov ecx, 0x32
            fstp dword ptr [esp + 0x10]
            call PercentageChance
            neg eax
            sbb eax, eax
            mov edx, dword ptr [esp + 0x28]
            and eax, 2
            push edx
            dec eax
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x30]
            fild dword ptr [esp + 0x18]
            push eax
            fmul dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x58]
            call FRandomBetween
            mov ecx, 0x32
            fstp dword ptr [esp + 0x10]
            call PercentageChance
            neg eax
            sbb eax, eax
            mov ecx, dword ptr [esp + 0x30]
            and eax, 2
            mov edx, dword ptr [esp + 0x34]
            dec eax
            push ecx
            mov dword ptr [esp + 0x18], eax
            push edx
            fild dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x5c]
            call FRandomBetween
            mov ecx, 0x32
            fstp dword ptr [esp + 0x10]
            call PercentageChance
            neg eax
            sbb eax, eax
            and eax, 2
            dec eax
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x14]
            test edi, edi
            fmul dword ptr [esp + 0x10]
            je L004eae75
            _emit 0xd9
        _emit 0x07
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fxch st(2)
            fadd dword ptr [esp + 0x50]
            fxch st(1)
            fadd dword ptr [esp + 0x54]
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x54]
            jmp L004eae79
    L004eae75:
            fld dword ptr [esp + 0x50]
    L004eae79:
            fld dword ptr [esp + 0x54]
            fxch st(1)
            fadd dword ptr [ebp + 0x30]
            fxch st(1)
            fadd dword ptr [ebp + 0x34]
            fxch st(2)
            fadd dword ptr [ebp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            mov eax, dword ptr [ebp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x54]
            test eax, eax
            fstp dword ptr [esp + 0x58]
            je L004eaeb5
            mov edx, 0xffff
            xor ecx, ecx
            call IRandomBetween
            mov dword ptr [esp + 0x14], eax
            jmp L004eaebd
    L004eaeb5:
            mov dword ptr [esp + 0x14], 0
    L004eaebd:
            mov eax, dword ptr [ebp + 0x14]
            mov ecx, dword ptr [ebp + 0x10]
            mov esi, dword ptr [ebp + 0x40]
            push eax
            movsx ebx, word ptr [ebp + 4]
            push ecx
            call FRandomBetween
            movsx edx, word ptr [ebp + 0xc]
            fstp dword ptr [esp + 0x44]
            movsx ecx, word ptr [ebp + 0xa]
            call IRandomBetween
            movsx edx, word ptr [ebp + 8]
            movsx ecx, word ptr [ebp + 6]
            mov dword ptr [esp + 0x40], eax
            call IRandomBetween
            mov ecx, eax
            mov eax, dword ptr [esp + 0x38]
            add ecx, eax
            mov dword ptr [esp + 0x10], 0
            xor eax, eax
            mov edx, offset gExplosions
    L004eaf0a:
            cmp dword ptr [edx], 0
            je L004eaf1a
            inc eax
            add edx, 0x78
            cmp eax, 0x32
            jl L004eaf0a
            jmp L004eaf22
    L004eaf1a:
            mov dword ptr [esp + 0x10], 1
    L004eaf22:
            cmp eax, 0x32
            jne L004eaf67
            mov edi, dword ptr [gNext_explosion_slot]
            mov eax, edi
            lea edx, [edi + edi*2]
            lea edx, [edx + edx*4]
            lea edx, [edx*8 + gExplosions]
    L004eaf3c:
            inc eax
            cmp eax, 0x32
            jl L004eaf4b
            xor eax, eax
            mov edx, offset gExplosions
            jmp L004eaf4e
    L004eaf4b:
            add edx, 0x78
    L004eaf4e:
            cmp byte ptr [edx + 0xa], 0
            jne L004eaf5a
            cmp eax, edi
            je L004eaf67
            jmp L004eaf3c
    L004eaf5a:
            mov dword ptr [gNext_explosion_slot], eax
            mov dword ptr [esp + 0x10], 1
    L004eaf67:
            mov edi, dword ptr [esp + 0x10]
            test edi, edi
            je L004eb012
            fld dword ptr [esp + 0x44]
            fmul qword ptr [gDouble_0058aeb8]
            mov edi, dword ptr [esp + 0x3c]
            mov dword ptr [edx], ecx
            mov ecx, dword ptr [esp + 0x40]
            mov byte ptr [edx + 9], bl
            mov dword ptr [edx + 4], ecx
            lea ecx, [ebx*8]
            fstp dword ptr [edx + 0x14]
            mov ebx, ecx
            mov dword ptr [edx + 0xc], edi
            lea edi, [edx + 0x28]
            mov byte ptr [edx + 0xa], 0
            shr ecx, 2
            mov byte ptr [edx + 8], 0xff
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
            mov esi, dword ptr [esp + 0x50]
            lea ecx, [edx + 0x1c]
            mov dword ptr [edx + 0x1c], esi
            mov esi, dword ptr [esp + 0x54]
            mov dword ptr [ecx + 4], esi
            mov esi, dword ptr [esp + 0x58]
            mov dword ptr [ecx + 8], esi
            mov cx, word ptr [esp + 0x14]
            mov word ptr [edx + 0x18], cx
            mov ecx, eax
            call PipeSingleExplosion
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x48]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x18], eax
            jl L004eadb2
            mov ebx, dword ptr [esp + 0x4c]
            mov esi, dword ptr [esp + 0x60]
            mov edi, dword ptr [esp + 0x64]
    L004eaffc:
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [ebx]
            inc eax
            add ebp, 0x44
            cmp eax, ecx
            mov dword ptr [esp + 0x1c], eax
            jl L004ead41
    L004eb012:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4c
            ret 8
            nop
            nop
            nop
            nop
    }
}
