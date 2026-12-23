/* Original assembly of FUN_004edbe0. smashing.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004edbe0
void C2_NAKED C2_HOOK_FASTCALL FUN_004edbe0(tSmashable_item_spec* param_1, tPhysics_object* param_2, tShrapnel_side_effects* param_3, const br_vector3* param_4, float param_5) {
    __asm {
            mov eax, 0x7e0c
            call _chkstk
            mov dword ptr [esp + 0x20], edx
            push ebx
            push ebp
            call GetTotalTime
            mov ebp, dword ptr [esp + 0x7e18]
            mov dword ptr [esp + 0x38], eax
            mov dword ptr [esp + 0x2c], 0
            mov eax, dword ptr [ebp]
            mov ebx, dword ptr [ebp + 4]
            test eax, eax
            mov dword ptr [esp + 8], ebx
            jle L004ee243
            push edi
            push esi
    L004edc1c:
            mov eax, dword ptr [ebx + 4]
            lea edi, [ebx + 0x2c]
            cmp eax, 1
            mov dword ptr [esp + 0x38], edi
            jne L004edc3d
            mov esi, edi
            mov ecx, 6
            lea edi, [esp + 0xdc]
            rep movsd
            jmp L004edc96
    L004edc3d:
            mov eax, dword ptr [esp + 0x30]
            lea ecx, [esp + 0xdc]
            lea esi, [eax + 0x8c]
            push esi
            push edi
            push ecx
            call BrMatrix34ApplyP
            add esp, 0xc
            add edi, 0xc
            lea edx, [esp + 0xe8]
            push esi
            push edi
            push edx
            call BrMatrix34ApplyP
            add esp, 0xc
            lea ecx, [esp + 0xe8]
            mov edx, 3
    L004edc7a:
            fld dword ptr [ecx - 0xc]
            _emit 0xd8
        _emit 0x19
            fnstsw ax
            test ah, 0x41
            jne L004edc90
            fld dword ptr [ecx - 0xc]
            mov eax, dword ptr [ecx]
            mov dword ptr [ecx - 0xc], eax
            _emit 0xd9
        _emit 0x19
    L004edc90:
            add ecx, 4
            dec edx
            jne L004edc7a
    L004edc96:
            mov ecx, dword ptr [gTrack_actor]
            push 0
            add ecx, 0x2c
            push 0x190
            mov dword ptr [esp + 0xe0], ecx
            lea edx, [esp + 0x124]
            lea ecx, [esp + 0xe0]
            call FindFacesInBox
            mov ecx, dword ptr [ebx + 0x44]
            test ecx, ecx
            jne L004edcf4
            fld dword ptr [esp + 0x14]
            fdiv dword ptr [esp + 0x7e28]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fdiv dword ptr [esp + 0x7e28]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fdiv dword ptr [esp + 0x7e28]
            fstp dword ptr [esp + 0x1c]
    L004edcf4:
            test eax, eax
            jle L004ee226
            lea ebx, [esp + 0x164]
            mov dword ptr [esp + 0x3c], eax
    L004edd07:
            mov eax, dword ptr [ebx - 0x48]
            or esi, 0xffffffff
            test eax, eax
            mov dword ptr [esp + 0x20], 0
            je L004ede0f
            mov ebp, dword ptr [eax + 4]
            test ebp, ebp
            je L004ede0f
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 0xb
            jne L004ede0f
            cmp byte ptr [ebp + 5], 0x7c
            jne L004ede0f
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + 0x28]
            test eax, eax
            je L004edd98
            cmp eax, 1
            je L004edd98
            cmp eax, 4
            jne L004ee209
            mov eax, edx
            lea edi, [eax + 8]
            mov eax, ebp
    L004edd67:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [edi]
            jne L004edd8b
            test cl, cl
            je L004edd87
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [edi + 1]
            jne L004edd8b
            add eax, 2
            add edi, 2
            test cl, cl
            jne L004edd67
    L004edd87:
            xor eax, eax
            jmp L004edd90
    L004edd8b:
            sbb eax, eax
            sbb eax, -1
    L004edd90:
            test eax, eax
            jne L004ee209
    L004edd98:
            fld dword ptr [ebx - 0x44]
            fld dword ptr [ebx - 0x40]
            fld dword ptr [ebx - 0x3c]
            fxch st(2)
            fadd dword ptr [ebx - 0x38]
            fxch st(1)
            fadd dword ptr [ebx - 0x34]
            fxch st(2)
            fadd dword ptr [ebx - 0x24]
            fxch st(1)
            fadd dword ptr [ebx - 0x2c]
            fxch st(2)
            fadd dword ptr [ebx - 0x28]
            fxch st(1)
            fadd dword ptr [ebx - 0x30]
            fxch st(2)
            fmul dword ptr [gFloat_0058af38]
            fxch st(1)
            fmul dword ptr [gFloat_0058af38]
            fxch st(2)
            fmul dword ptr [gFloat_0058af38]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            xor eax, eax
            mov edx, dword ptr [gTrack_smashable_environment_specs]
            mov al, byte ptr [ebp + 6]
            xor esi, esi
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            lea ecx, [eax + eax*2]
            shl ecx, 3
            sub ecx, eax
            shl ecx, 5
            fstp dword ptr [esp + 0x2c]
            lea eax, [ecx + edx - 0x2e0]
            mov dword ptr [esp + 0x20], eax
            jmp L004edf55
    L004ede0f:
            mov ebp, dword ptr [ebx]
            test ebp, ebp
            je L004edf55
            mov edx, dword ptr [ebp + 0x14]
            test edx, edx
            je L004ede3d
            mov edi, edx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 0xb
            jne L004ede37
            cmp byte ptr [edx + 5], 0x7c
            je L004ede76
    L004ede37:
            cmp byte ptr [edx + 1], 0xa3
            je L004ede76
    L004ede3d:
            test ebp, ebp
            je L004edf55
            mov edx, dword ptr [ebp + 0x14]
            test edx, edx
            je L004edf55
            cmp byte ptr [edx], 0x26
            jne L004edf55
            movsx eax, byte ptr [edx + 1]
            movsx ecx, byte ptr [edx + 2]
            lea eax, [eax + eax*4]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [ecx*4 + gSmashable_triggers_by_identifier]
            test eax, eax
            je L004edf55
    L004ede76:
            cmp byte ptr [edx], 0x26
            jne L004edec6
            mov cl, byte ptr [edx + 1]
            cmp cl, 0x30
            jl L004edec6
            cmp cl, 0x39
            jg L004edec6
            cmp byte ptr [edx + 3], 0x21
            je L004ee209
            mov eax, dword ptr [esp + 0x10]
            mov eax, dword ptr [eax + 0x28]
            test eax, eax
            je L004edf18
            cmp eax, 3
            je L004edf18
            cmp eax, 6
            jne L004ee209
            mov eax, dword ptr [esp + 0x38]
            cmp cl, byte ptr [eax - 0x23]
            jne L004ee209
            mov cl, byte ptr [edx + 2]
            cmp cl, byte ptr [eax - 0x22]
            jne L004ee209
            jmp L004edf18
    L004edec6:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [ecx + 0x28]
            test eax, eax
            je L004edf18
            cmp eax, 2
            je L004edf18
            cmp eax, 5
            jne L004ee209
            mov eax, ecx
            mov edi, edx
            lea ebp, [eax + 8]
    L004edee6:
            mov cl, byte ptr [edi]
            mov al, cl
            cmp cl, byte ptr [ebp]
            jne L004edf0b
            test al, al
            je L004edf07
            mov cl, byte ptr [edi + 1]
            mov al, cl
            cmp cl, byte ptr [ebp + 1]
            jne L004edf0b
            add edi, 2
            add ebp, 2
            test al, al
            jne L004edee6
    L004edf07:
            xor eax, eax
            jmp L004edf10
    L004edf0b:
            sbb eax, eax
            sbb eax, -1
    L004edf10:
            test eax, eax
            jne L004ee209
    L004edf18:
            mov eax, dword ptr [ebx]
            mov esi, 1
            mov ecx, dword ptr [eax + 0x50]
            mov dword ptr [esp + 0x24], ecx
            mov ecx, dword ptr [eax + 0x54]
            mov eax, dword ptr [eax + 0x58]
            mov dword ptr [esp + 0x28], ecx
            mov dword ptr [esp + 0x2c], eax
            xor eax, eax
            mov al, byte ptr [edx + 6]
            mov edx, dword ptr [gTrack_smashable_environment_specs]
            lea ecx, [eax + eax*2]
            shl ecx, 3
            sub ecx, eax
            shl ecx, 5
            lea eax, [ecx + edx - 0x2e0]
            mov dword ptr [esp + 0x20], eax
    L004edf55:
            cmp esi, -1
            je L004ee209
            mov eax, offset gSmash_explosions+0x88
            mov ecx, 1
    L004edf68:
            mov edx, dword ptr [eax - 0x84]
            test edx, edx
            je L004edfa6
            cmp dword ptr [eax - 0x88], ecx
            jne L004edfa6
            cmp esi, ecx
            jne L004edf86
            mov edx, dword ptr [eax]
            mov edi, dword ptr [ebx]
            cmp edx, edi
            je L004edfb4
    L004edf86:
            test esi, esi
            jne L004edfa6
            mov edx, dword ptr [eax]
            mov edi, dword ptr [ebx]
            cmp edx, edi
            jne L004edfa6
            mov dx, word ptr [eax + 4]
            cmp dx, word ptr [ebx + 4]
            jne L004edfa6
            mov dx, word ptr [eax + 6]
            cmp dx, word ptr [ebx + 6]
            je L004edfb4
    L004edfa6:
            add eax, 0xc8
            cmp eax, offset gPowerup_respawn_smashable+0x88
            jl L004edf68
            jmp L004edfbc
    L004edfb4:
            mov dword ptr [esp + 0x20], 0
    L004edfbc:
            mov eax, dword ptr [esp + 0x20]
            test eax, eax
            je L004ee209
            mov ecx, dword ptr [esp + 0x30]
            mov eax, dword ptr [ebx]
            cmp eax, dword ptr [ecx]
            je L004ee209
            mov ebp, ecx
            mov edi, dword ptr [esp + 0x10]
            lea edx, [ebp + 0x68]
            mov eax, dword ptr [ebp + 0x68]
            mov dword ptr [esp + 0x44], eax
            mov ecx, dword ptr [edx + 4]
            mov dword ptr [esp + 0x48], ecx
            xor ecx, ecx
            mov edx, dword ptr [edx + 8]
            mov cx, word ptr [edi]
            mov dword ptr [esp + 0x4c], edx
            xor edx, edx
            mov dx, word ptr [edi + 2]
            call IRandomBetween
            mov edx, dword ptr [esp + 0x40]
            mov dword ptr [esp + 0xcc], esi
            add eax, edx
            mov dword ptr [esp + 0x5c], eax
            mov eax, dword ptr [edi + 0x44]
            dec eax
            je L004ee069
            dec eax
            jne L004ee0fc
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fsub dword ptr [ebp + 0xb0]
            fxch st(1)
            fsub dword ptr [ebp + 0xb4]
            fld dword ptr [esp + 0x2c]
            fsub dword ptr [ebp + 0xb8]
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFloat_0058aec4]
            fnstsw ax
            test ah, 0x41
            jne L004ee0dc
            jmp L004ee0ae
    L004ee069:
            fld dword ptr [ebp + 0xb4]
            fld dword ptr [ebp + 0xb0]
            fsub dword ptr [esp + 0x24]
            fxch st(1)
            fsub dword ptr [esp + 0x28]
            fld dword ptr [ebp + 0xb8]
            fsub dword ptr [esp + 0x2c]
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFloat_0058aec4]
            fnstsw ax
            test ah, 0x41
            jne L004ee0dc
    L004ee0ae:
            fdivr qword ptr [gDouble_0058aec8]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L004ee0fc
    L004ee0dc:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x14], 0x3f800000
            mov dword ptr [esp + 0x18], 0
            mov dword ptr [esp + 0x1c], 0
    L004ee0fc:
            fld dword ptr [edi + 0x48]
            fcomp dword ptr [gFloat_0058aec0]
            fnstsw ax
            test ah, 1
            jne L004ee141
            fld dword ptr [edi + 0x48]
            fld dword ptr [edi + 0x48]
            fld dword ptr [edi + 0x48]
            fld dword ptr [edi + 0x48]
            fxch st(3)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x60]
            fstp dword ptr [esp + 0x64]
            fstp dword ptr [esp + 0x68]
            fstp dword ptr [esp + 0xd0]
            jmp L004ee18d
    L004ee141:
            fld dword ptr [esp + 0x7e28]
            fmul dword ptr [edi + 0x48]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(3)
            fchs
            fstp dword ptr [esp + 0xd0]
            fxch st(1)
            fmul dword ptr [esp + 0xd0]
            fxch st(1)
            fmul dword ptr [esp + 0xd0]
            fxch st(2)
            fmul dword ptr [esp + 0xd0]
            fxch st(1)
            fstp dword ptr [esp + 0x60]
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            fstp dword ptr [esp + 0x68]
    L004ee18d:
            mov ecx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x54], ecx
            mov dword ptr [esp + 0x50], eax
            mov eax, dword ptr [esp + 0x20]
            mov ecx, 0x14
            lea esi, [ebx - 0x48]
            lea edi, [esp + 0x7c]
            mov dword ptr [esp + 0x58], edx
            rep movsd
            mov dword ptr [esp + 0x78], eax
            mov dword ptr [esp + 0xd4], ebp
            xor eax, eax
            mov ecx, offset gSmash_explosions+0x4
    L004ee1c9:
            cmp dword ptr [ecx], 0
            je L004ee1df
            add ecx, 0xc8
            inc eax
            cmp ecx, offset gPowerup_respawn_smashable+0x4
            jl L004ee1c9
            jmp L004ee209
    L004ee1df:
            lea eax, [eax + eax*4]
            mov ecx, 0x25
            lea esi, [esp + 0x44]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov dword ptr [eax + gSmash_explosions], 1
            lea edi, [eax + gSmash_explosions+0x8]
            mov dword ptr [eax + gSmash_explosions+0x4], ebp
            rep movsd
    L004ee209:
            mov eax, dword ptr [esp + 0x3c]
            add ebx, 0x50
            dec eax
            mov dword ptr [esp + 0x3c], eax
            jne L004edd07
            mov ebp, dword ptr [esp + 0x7e20]
            mov ebx, dword ptr [esp + 0x10]
    L004ee226:
            mov eax, dword ptr [esp + 0x34]
            mov ecx, dword ptr [ebp]
            inc eax
            add ebx, 0x4c
            cmp eax, ecx
            mov dword ptr [esp + 0x34], eax
            mov dword ptr [esp + 0x10], ebx
            jl L004edc1c
            pop esi
            pop edi
    L004ee243:
            pop ebp
            pop ebx
            add esp, 0x7e0c
            ret 0xc
            nop
            nop
    }
}
