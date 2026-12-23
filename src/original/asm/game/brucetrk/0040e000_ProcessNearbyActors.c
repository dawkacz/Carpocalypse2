/* Original assembly of ProcessNearbyActors. brucetrk.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040e000
int C2_NAKED C2_HOOK_FASTCALL ProcessNearbyActors(tTrack_spec* pTrack, br_vector3* pPos, float pMax_dist, int pMatch_type, char pIdentifier_value, tS8 pIdentifier_index, tU16 pMatch_flags, tNearbyActors_cbfn* pCallback, void* pContext) {
    __asm {
            sub esp, 0x24
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            mov eax, dword ptr [esp + 0x3c]
            mov cl, byte ptr [esp + 0x40]
            _emit 0xd9
        _emit 0x07
            fsub dword ptr [esi + 0xc]
            fdiv dword ptr [esi + 4]
            mov dl, byte ptr [esp + 0x44]
            mov dword ptr [esp + 0x18], eax
            mov ax, word ptr [esp + 0x48]
            mov byte ptr [esp + 0x1c], cl
            mov ecx, dword ptr [esp + 0x50]
            mov byte ptr [esp + 0x1d], dl
            mov edx, dword ptr [esp + 0x4c]
            mov word ptr [esp + 0x1e], ax
            mov eax, dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x28], edi
            mov dword ptr [esp + 0x30], ecx
            mov dword ptr [esp + 0x2c], edx
            mov dword ptr [esp + 0x20], eax
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x24]
            call _ftol
            mov ecx, eax
            mov dword ptr [esp + 0x48], ecx
            mov ebx, ecx
            fild dword ptr [esp + 0x48]
            fmul dword ptr [esi + 4]
            fadd dword ptr [esi + 0xc]
            fld st(0)
            fadd dword ptr [esp + 0x38]
            fld st(1)
            fxch st(1)
            _emit 0xd8
        _emit 0x1f
            fnstsw ax
            test ah, 0x41
            jne L0040e09e
    L0040e087:
            test ebx, ebx
            je L0040e09e
            fsub dword ptr [esi + 4]
            dec ebx
            fld st(0)
            fadd dword ptr [esp + 0x38]
            _emit 0xd8
        _emit 0x1f
            fnstsw ax
            test ah, 0x41
            je L0040e087
    L0040e09e:
            fstp st(0)
            _emit 0xd9
        _emit 0x07
            fadd dword ptr [esp + 0x38]
            fxch st(1)
            fadd dword ptr [esi + 4]
            fxch st(1)
            mov ebp, ecx
            mov dword ptr [esp + 0x44], ebp
            fst dword ptr [esp + 0x40]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L0040e0e3
            xor edx, edx
            inc ecx
            mov dl, byte ptr [esi]
    L0040e0c5:
            cmp ecx, edx
            jge L0040e0df
            fld dword ptr [esp + 0x40]
            fxch st(1)
            fadd dword ptr [esi + 4]
            fxch st(1)
            fcomp st(1)
            inc ebp
            inc ecx
            fnstsw ax
            test ah, 0x41
            je L0040e0c5
    L0040e0df:
            mov dword ptr [esp + 0x44], ebp
    L0040e0e3:
            fstp st(0)
            fld dword ptr [edi + 8]
            fsub dword ptr [esi + 0x10]
            fdiv dword ptr [esi + 8]
            call _ftol
            mov ecx, eax
            mov dword ptr [esp + 0x40], ecx
            mov edx, ecx
            fild dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x40], edx
            fmul dword ptr [esi + 8]
            fadd dword ptr [esi + 0x10]
            fld st(0)
            fadd dword ptr [esp + 0x38]
            fld st(1)
            fxch st(1)
            fcomp dword ptr [edi + 8]
            fnstsw ax
            test ah, 0x41
            jne L0040e139
    L0040e11d:
            test edx, edx
            je L0040e135
            fsub dword ptr [esi + 8]
            dec edx
            fld st(0)
            fadd dword ptr [esp + 0x38]
            fcomp dword ptr [edi + 8]
            fnstsw ax
            test ah, 0x41
            je L0040e11d
    L0040e135:
            mov dword ptr [esp + 0x40], edx
    L0040e139:
            fstp st(0)
            fld dword ptr [esp + 0x38]
            fadd dword ptr [edi + 8]
            fxch st(1)
            fadd dword ptr [esi + 8]
            fxch st(1)
            mov ebp, ecx
            fst dword ptr [esp + 0x48]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L0040e281
            xor edx, edx
            inc ecx
            mov dl, byte ptr [esi + 1]
    L0040e162:
            cmp ecx, edx
            jge L0040e17c
            fld dword ptr [esp + 0x48]
            fxch st(1)
            fadd dword ptr [esi + 8]
            fxch st(1)
            fcomp st(1)
            inc ebp
            inc ecx
            fnstsw ax
            test ah, 0x41
            je L0040e162
    L0040e17c:
            mov edx, dword ptr [esp + 0x40]
            fstp st(0)
    L0040e182:
            xor ecx, ecx
            cmp ebx, ecx
            jge L0040e18c
            xor ebx, ebx
            jmp L0040e197
    L0040e18c:
            xor eax, eax
            mov al, byte ptr [esi]
            cmp ebx, eax
            jl L0040e197
            lea ebx, [eax - 1]
    L0040e197:
            mov edi, dword ptr [esp + 0x44]
            cmp edi, ecx
            jge L0040e1a5
            mov dword ptr [esp + 0x44], ecx
            jmp L0040e1b2
    L0040e1a5:
            xor eax, eax
            mov al, byte ptr [esi]
            cmp edi, eax
            jl L0040e1b2
            dec eax
            mov dword ptr [esp + 0x44], eax
    L0040e1b2:
            cmp edx, ecx
            jge L0040e1bc
            mov dword ptr [esp + 0x40], ecx
            jmp L0040e1ca
    L0040e1bc:
            xor eax, eax
            mov al, byte ptr [esi + 1]
            cmp edx, eax
            jl L0040e1ce
            dec eax
            mov dword ptr [esp + 0x40], eax
    L0040e1ca:
            mov edx, dword ptr [esp + 0x40]
    L0040e1ce:
            cmp ebp, ecx
            jge L0040e1d6
            xor ebp, ebp
            jmp L0040e1e2
    L0040e1d6:
            xor eax, eax
            mov al, byte ptr [esi + 1]
            cmp ebp, eax
            jl L0040e1e2
            lea ebp, [eax - 1]
    L0040e1e2:
            mov eax, dword ptr [esp + 0x44]
            mov dword ptr [esp + 0x48], ebx
            cmp ebx, eax
            jg L0040e275
            lea ebx, [ebx + ebx*2]
            shl ebx, 2
    L0040e1f8:
            cmp edx, ebp
            mov edi, edx
            jg L0040e246
    L0040e1fe:
            mov ecx, dword ptr [esi + 0x18]
            mov eax, dword ptr [ecx + edi*4]
            mov ecx, dword ptr [eax + ebx]
            add eax, ebx
            test ecx, ecx
            je L0040e241
            lea ecx, [esp + 0x18]
            mov edx, offset FoundAnActor
            push ecx
            mov ecx, dword ptr [eax]
            call DRActorEnumRecurse
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], 0
            fild qword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x15
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x40
            je L0040e266
            mov edx, dword ptr [esp + 0x40]
            fstp st(0)
    L0040e241:
            inc edi
            cmp edi, ebp
            jle L0040e1fe
    L0040e246:
            mov eax, dword ptr [esp + 0x48]
            mov ecx, dword ptr [esp + 0x44]
            inc eax
            add ebx, 0xc
            cmp eax, ecx
            mov dword ptr [esp + 0x48], eax
            jle L0040e1f8
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret 0x1c
    L0040e266:
            call _ftol
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret 0x1c
    L0040e275:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x24
            ret 0x1c
    L0040e281:
            fstp st(0)
            jmp L0040e182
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
