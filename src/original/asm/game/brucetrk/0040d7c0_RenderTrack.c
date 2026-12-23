/* Original assembly of RenderTrack. brucetrk.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040d7c0
void C2_NAKED C2_HOOK_FASTCALL RenderTrack(br_actor* pWorld, tTrack_spec* pTrack_spec, br_actor* pCamera, br_matrix34* pCamera_to_world) {
    __asm {
            mov eax, dword ptr [esp + 4]
            sub esp, 0x3c
            push ebx
            push ebp
            mov ebp, edx
            push esi
            mov esi, dword ptr [eax + 0x5c]
            push edi
            mov eax, dword ptr [ebp + 0x18]
            test eax, eax
            jne L0040d7ea
            push ecx
            call BrZbsSceneRenderAdd
            add esp, 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret 8
    L0040d7ea:
            mov edi, dword ptr [esp + 0x54]
            fld dword ptr [edi + 0x24]
            fsub dword ptr [ebp + 0xc]
            fdiv dword ptr [ebp + 4]
            fld dword ptr [edi + 0x2c]
            fsub dword ptr [ebp + 0x10]
            fdiv dword ptr [ebp + 8]
            fxch st(1)
            fst dword ptr [esp + 0x50]
            fxch st(1)
            fxch st(1)
            _emit 0xd8
        _emit 0x1d
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L0040d81f
            mov dword ptr [esp + 0x50], 0
    L0040d81f:
            xor ecx, ecx
            mov cl, byte ptr [ebp]
            mov dword ptr [esp + 0x2c], ecx
            fild dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x50]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            jne L0040d845
            _emit 0xd8
        _emit 0x25
        _emit 0xbc
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fstp dword ptr [esp + 0x50]
            jmp L0040d847
    L0040d845:
            fstp st(0)
    L0040d847:
            _emit 0xd8
        _emit 0x15
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L0040d85c
            fstp st(0)
            _emit 0xd9
        _emit 0x05
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
    L0040d85c:
            xor edx, edx
            mov dl, byte ptr [ebp + 1]
            mov dword ptr [esp + 0x2c], edx
            fild dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x14]
            fcom dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 1
            jne L0040d884
            fstp st(0)
            fld dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x25
        _emit 0xbc
        _emit 0x93
        _emit 0x58
        _emit 0x00
    L0040d884:
            fld dword ptr [esp + 0x50]
            call _ftol
            mov bl, al
            call _ftol
            mov cx, word ptr [esi + 6]
            lea edx, [esp + 0x40]
            fld dword ptr [esi + 0x10]
            shr cx, 1
            and ecx, 0xffff
            push edi
            mov dword ptr [esp + 0x54], ecx
            lea ecx, [esp + 0x38]
            fild dword ptr [esp + 0x54]
            push edx
            push ecx
            mov byte ptr [esp + 0x24], bl
            mov byte ptr [esp + 0x1c], bl
            fmul qword ptr [gMatchDouble_005893e8]
            fld dword ptr [gMatchFloat_005893f0]
            fld st(1)
            fsin
            mov byte ptr [esp + 0x28], al
            mov byte ptr [esp + 0x5c], al
            fxch st(2)
            fcos
            fxch st(2)
            fst dword ptr [esp + 0x38]
            fxch st(2)
            fst dword ptr [esp + 0x38]
            fdivp st(2), st(0)
            fxch st(2)
            fmul st(0), st(1)
            fld st(1)
            fxch st(3)
            fstp dword ptr [esp + 0x48]
            fstp dword ptr [esp + 0x40]
            fxch st(1)
            fstp dword ptr [esp + 0x44]
            fld dword ptr [esi + 0xc]
            fmul dword ptr [gYon_factor]
            fmul dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esi + 0xc]
            fmul dword ptr [gYon_factor]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x50]
            fstp st(0)
            fld dword ptr [esi + 0xc]
            fmul dword ptr [gYon_factor]
            fmul dword ptr [gMatchFloat_005893f0]
            fstp dword ptr [esp + 0x54]
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x40]
            fadd dword ptr [edi + 0x24]
            fsub dword ptr [ebp + 0xc]
            fdiv dword ptr [ebp + 4]
            add esp, 0xc
            fst dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x3c]
            fadd dword ptr [edi + 0x2c]
            fsub dword ptr [ebp + 0x10]
            fxch st(1)
            _emit 0xd8
        _emit 0x1d
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fdiv dword ptr [ebp + 8]
            fnstsw ax
            test ah, 1
            je L0040d971
            mov dword ptr [esp + 0x20], 0
    L0040d971:
            xor edx, edx
            mov dl, byte ptr [ebp]
            mov dword ptr [esp + 0x2c], edx
            fild dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x20]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            jne L0040d997
            _emit 0xd8
        _emit 0x25
        _emit 0xbc
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fstp dword ptr [esp + 0x20]
            jmp L0040d999
    L0040d997:
            fstp st(0)
    L0040d999:
            _emit 0xd8
        _emit 0x15
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L0040d9ae
            fstp st(0)
            _emit 0xd9
        _emit 0x05
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
    L0040d9ae:
            xor eax, eax
            mov al, byte ptr [ebp + 1]
            mov dword ptr [esp + 0x2c], eax
            fild dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x14]
            fcom dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 1
            jne L0040d9d6
            fstp st(0)
            fld dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x25
        _emit 0xbc
        _emit 0x93
        _emit 0x58
        _emit 0x00
    L0040d9d6:
            fld dword ptr [esp + 0x20]
            call _ftol
            mov bl, al
            call _ftol
            cmp bl, byte ptr [esp + 0x18]
            jae L0040d9f2
            mov byte ptr [esp + 0x18], bl
            jmp L0040d9fc
    L0040d9f2:
            cmp bl, byte ptr [esp + 0x10]
            jbe L0040d9fc
            mov byte ptr [esp + 0x10], bl
    L0040d9fc:
            cmp al, byte ptr [esp + 0x1c]
            jae L0040da08
            mov byte ptr [esp + 0x1c], al
            jmp L0040da12
    L0040da08:
            cmp al, byte ptr [esp + 0x50]
            jbe L0040da12
            mov byte ptr [esp + 0x50], al
    L0040da12:
            fld dword ptr [esp + 0x40]
            lea ecx, [esp + 0x40]
            push edi
            lea edx, [esp + 0x38]
            push ecx
            fchs
            fstp dword ptr [esp + 0x48]
            push edx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x40]
            fadd dword ptr [edi + 0x24]
            fld dword ptr [ebp + 4]
            fld dword ptr [esp + 0x48]
            fxch st(2)
            fsub dword ptr [ebp + 0xc]
            fxch st(2)
            fadd dword ptr [edi + 0x2c]
            fxch st(1)
            fdivp st(2), st(0)
            add esp, 0xc
            fsub dword ptr [ebp + 0x10]
            fdiv dword ptr [ebp + 8]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fxch st(1)
            _emit 0xd8
        _emit 0x1d
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L0040da70
            mov dword ptr [esp + 0x20], 0
    L0040da70:
            xor eax, eax
            mov al, byte ptr [ebp]
            mov dword ptr [esp + 0x2c], eax
            fild dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x20]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            jne L0040da96
            _emit 0xd8
        _emit 0x25
        _emit 0xbc
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fstp dword ptr [esp + 0x20]
            jmp L0040da98
    L0040da96:
            fstp st(0)
    L0040da98:
            _emit 0xd8
        _emit 0x15
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L0040daad
            fstp st(0)
            _emit 0xd9
        _emit 0x05
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
    L0040daad:
            xor ecx, ecx
            mov cl, byte ptr [ebp + 1]
            mov dword ptr [esp + 0x2c], ecx
            fild dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x14]
            fcom dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 1
            jne L0040dad5
            fstp st(0)
            fld dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x25
        _emit 0xbc
        _emit 0x93
        _emit 0x58
        _emit 0x00
    L0040dad5:
            fld dword ptr [esp + 0x20]
            call _ftol
            mov bl, al
            call _ftol
            cmp bl, byte ptr [esp + 0x18]
            jae L0040daf1
            mov byte ptr [esp + 0x18], bl
            jmp L0040dafb
    L0040daf1:
            cmp bl, byte ptr [esp + 0x10]
            jbe L0040dafb
            mov byte ptr [esp + 0x10], bl
    L0040dafb:
            cmp al, byte ptr [esp + 0x1c]
            jae L0040db07
            mov byte ptr [esp + 0x1c], al
            jmp L0040db11
    L0040db07:
            cmp al, byte ptr [esp + 0x50]
            jbe L0040db11
            mov byte ptr [esp + 0x50], al
    L0040db11:
            fld dword ptr [esp + 0x44]
            lea edx, [esp + 0x40]
            push edi
            lea eax, [esp + 0x38]
            push edx
            fchs
            fstp dword ptr [esp + 0x4c]
            push eax
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x40]
            fadd dword ptr [edi + 0x24]
            fld dword ptr [ebp + 4]
            fld dword ptr [esp + 0x48]
            fxch st(2)
            fsub dword ptr [ebp + 0xc]
            fxch st(2)
            fadd dword ptr [edi + 0x2c]
            fxch st(1)
            fdivp st(2), st(0)
            add esp, 0xc
            fsub dword ptr [ebp + 0x10]
            fdiv dword ptr [ebp + 8]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fxch st(1)
            _emit 0xd8
        _emit 0x1d
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L0040db6f
            mov dword ptr [esp + 0x20], 0
    L0040db6f:
            xor ecx, ecx
            mov cl, byte ptr [ebp]
            mov dword ptr [esp + 0x2c], ecx
            fild dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x20]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            jne L0040db95
            _emit 0xd8
        _emit 0x25
        _emit 0xbc
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fstp dword ptr [esp + 0x20]
            jmp L0040db97
    L0040db95:
            fstp st(0)
    L0040db97:
            _emit 0xd8
        _emit 0x15
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L0040dbac
            fstp st(0)
            _emit 0xd9
        _emit 0x05
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
    L0040dbac:
            xor edx, edx
            mov dl, byte ptr [ebp + 1]
            mov dword ptr [esp + 0x2c], edx
            fild dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x14]
            fcom dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 1
            jne L0040dbd4
            fstp st(0)
            fld dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x25
        _emit 0xbc
        _emit 0x93
        _emit 0x58
        _emit 0x00
    L0040dbd4:
            fld dword ptr [esp + 0x20]
            call _ftol
            mov bl, al
            call _ftol
            cmp bl, byte ptr [esp + 0x18]
            jae L0040dbf0
            mov byte ptr [esp + 0x18], bl
            jmp L0040dbfa
    L0040dbf0:
            cmp bl, byte ptr [esp + 0x10]
            jbe L0040dbfa
            mov byte ptr [esp + 0x10], bl
    L0040dbfa:
            cmp al, byte ptr [esp + 0x1c]
            jae L0040dc06
            mov byte ptr [esp + 0x1c], al
            jmp L0040dc10
    L0040dc06:
            cmp al, byte ptr [esp + 0x50]
            jbe L0040dc10
            mov byte ptr [esp + 0x50], al
    L0040dc10:
            fld dword ptr [esp + 0x40]
            lea eax, [esp + 0x40]
            push edi
            lea ecx, [esp + 0x38]
            push eax
            fchs
            fstp dword ptr [esp + 0x48]
            push ecx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x40]
            fadd dword ptr [edi + 0x24]
            fld dword ptr [ebp + 4]
            fld dword ptr [esp + 0x48]
            fxch st(2)
            fsub dword ptr [ebp + 0xc]
            fxch st(2)
            fadd dword ptr [edi + 0x2c]
            fxch st(1)
            fdivp st(2), st(0)
            add esp, 0xc
            fsub dword ptr [ebp + 0x10]
            fdiv dword ptr [ebp + 8]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fxch st(1)
            _emit 0xd8
        _emit 0x1d
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L0040dc6e
            mov dword ptr [esp + 0x20], 0
    L0040dc6e:
            xor edx, edx
            mov dl, byte ptr [ebp]
            mov esi, edx
            mov dword ptr [esp + 0x2c], esi
            fild dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x20]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            jne L0040dc96
            _emit 0xd8
        _emit 0x25
        _emit 0xbc
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fstp dword ptr [esp + 0x20]
            jmp L0040dc98
    L0040dc96:
            fstp st(0)
    L0040dc98:
            _emit 0xd8
        _emit 0x15
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L0040dcad
            fstp st(0)
            _emit 0xd9
        _emit 0x05
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
    L0040dcad:
            xor eax, eax
            mov al, byte ptr [ebp + 1]
            mov edi, eax
            mov dword ptr [esp + 0x2c], edi
            fild dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x14]
            fcom dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 1
            jne L0040dcd7
            fstp st(0)
            fld dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x25
        _emit 0xbc
        _emit 0x93
        _emit 0x58
        _emit 0x00
    L0040dcd7:
            fld dword ptr [esp + 0x20]
            call _ftol
            mov bl, al
            call _ftol
            cmp bl, byte ptr [esp + 0x18]
            jae L0040dcf3
            mov byte ptr [esp + 0x18], bl
            jmp L0040dcfd
    L0040dcf3:
            cmp bl, byte ptr [esp + 0x10]
            jbe L0040dcfd
            mov byte ptr [esp + 0x10], bl
    L0040dcfd:
            mov cl, byte ptr [esp + 0x1c]
            cmp al, cl
            jae L0040dd0d
            mov cl, al
            mov byte ptr [esp + 0x1c], cl
            jmp L0040dd17
    L0040dd0d:
            cmp al, byte ptr [esp + 0x50]
            jbe L0040dd17
            mov byte ptr [esp + 0x50], al
    L0040dd17:
            mov dl, byte ptr [esp + 0x18]
            test dl, dl
            jbe L0040dd25
            dec dl
            mov byte ptr [esp + 0x18], dl
    L0040dd25:
            mov eax, dword ptr [esp + 0x10]
            dec esi
            and eax, 0xff
            cmp eax, esi
            jge L0040dd37
            inc byte ptr [esp + 0x10]
    L0040dd37:
            test cl, cl
            jbe L0040dd41
            dec cl
            mov byte ptr [esp + 0x1c], cl
    L0040dd41:
            mov eax, dword ptr [esp + 0x50]
            dec edi
            and eax, 0xff
            cmp eax, edi
            jge L0040dd53
            inc byte ptr [esp + 0x50]
    L0040dd53:
            mov eax, dword ptr [esp + 0x54]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x18]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x2c]
            fcompp
            fnstsw ax
            test ah, 1
            je L0040dea5
            cmp dl, byte ptr [esp + 0x10]
            ja L0040dfcc
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x18]
            and ecx, 0xff
            and eax, 0xff
            mov dword ptr [esp + 0x28], ecx
            sub ecx, eax
            inc ecx
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [esp + 0x10], ecx
    L0040dda4:
            mov cl, byte ptr [esp + 0x1c]
            mov al, byte ptr [esp + 0x50]
            cmp cl, al
            ja L0040de83
            mov ecx, dword ptr [esp + 0x50]
            mov ebx, dword ptr [esp + 0x1c]
            and ecx, 0xff
            and ebx, 0xff
            mov esi, ecx
            mov dword ptr [esp + 0x18], ebx
            sub esi, ebx
            mov dword ptr [esp + 0x2c], ecx
            inc esi
            jmp L0040dddb
    L0040ddd7:
            mov ecx, dword ptr [esp + 0x2c]
    L0040dddb:
            mov edi, dword ptr [esp + 0x54]
            fld dword ptr [edi + 0x18]
            _emit 0xd8
        _emit 0x1d
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L0040ddf9
            mov dl, byte ptr [esp + 0x24]
            mov byte ptr [esp + 0x20], dl
            jmp L0040de0d
    L0040ddf9:
            mov al, byte ptr [esp + 0x30]
            mov dl, byte ptr [esp + 0x28]
            add al, dl
            mov dl, byte ptr [esp + 0x24]
            sub al, dl
            mov byte ptr [esp + 0x20], al
    L0040de0d:
            fld dword ptr [edi + 0x20]
            _emit 0xd8
        _emit 0x1d
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L0040de27
            mov cl, byte ptr [esp + 0x18]
            mov byte ptr [esp + 0x14], cl
            jmp L0040de35
    L0040de27:
            mov al, byte ptr [esp + 0x18]
            mov dl, bl
            add dl, cl
            sub dl, al
            mov byte ptr [esp + 0x14], dl
    L0040de35:
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x20]
            mov edx, dword ptr [ebp + 0x18]
            and ecx, 0xff
            and eax, 0xff
            mov ecx, dword ptr [edx + ecx*4]
            lea eax, [eax + eax*2]
            lea eax, [ecx + eax*4]
            mov ecx, dword ptr [eax]
            test ecx, ecx
            je L0040de73
            mov edx, dword ptr [gRender_alternative_track_actors]
            test edx, edx
            je L0040de67
            push ecx
            jmp L0040de6b
    L0040de67:
            mov edx, dword ptr [eax + 4]
            push edx
    L0040de6b:
            call BrZbsSceneRenderAdd
            add esp, 4
    L0040de73:
            mov ecx, dword ptr [esp + 0x18]
            inc ecx
            dec esi
            mov dword ptr [esp + 0x18], ecx
            jne L0040ddd7
    L0040de83:
            mov ecx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x10]
            inc ecx
            dec eax
            mov dword ptr [esp + 0x24], ecx
            mov dword ptr [esp + 0x10], eax
            jne L0040dda4
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret 8
    L0040dea5:
            cmp cl, byte ptr [esp + 0x50]
            ja L0040dfcc
            mov ecx, dword ptr [esp + 0x50]
            mov eax, dword ptr [esp + 0x1c]
            and ecx, 0xff
            and eax, 0xff
            mov dword ptr [esp + 0x2c], ecx
            sub ecx, eax
            inc ecx
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [esp + 0x1c], ecx
    L0040ded5:
            mov al, byte ptr [esp + 0x18]
            mov cl, byte ptr [esp + 0x10]
            cmp al, cl
            ja L0040dfb4
            mov ecx, dword ptr [esp + 0x10]
            mov ebx, dword ptr [esp + 0x18]
            and ecx, 0xff
            and ebx, 0xff
            mov esi, ecx
            mov dword ptr [esp + 0x50], ebx
            sub esi, ebx
            mov dword ptr [esp + 0x28], ecx
            inc esi
            jmp L0040df0c
    L0040df08:
            mov ecx, dword ptr [esp + 0x28]
    L0040df0c:
            mov edi, dword ptr [esp + 0x54]
            fld dword ptr [edi + 0x18]
            _emit 0xd8
        _emit 0x1d
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L0040df2a
            mov cl, byte ptr [esp + 0x50]
            mov byte ptr [esp + 0x20], cl
            jmp L0040df38
    L0040df2a:
            mov al, byte ptr [esp + 0x50]
            mov dl, bl
            add dl, cl
            sub dl, al
            mov byte ptr [esp + 0x20], dl
    L0040df38:
            fld dword ptr [edi + 0x20]
            _emit 0xd8
        _emit 0x1d
        _emit 0xb8
        _emit 0x93
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L0040df52
            mov al, byte ptr [esp + 0x24]
            mov byte ptr [esp + 0x14], al
            jmp L0040df66
    L0040df52:
            mov cl, byte ptr [esp + 0x30]
            mov dl, byte ptr [esp + 0x2c]
            mov al, byte ptr [esp + 0x24]
            add cl, dl
            sub cl, al
            mov byte ptr [esp + 0x14], cl
    L0040df66:
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [ebp + 0x18]
            and edx, 0xff
            and eax, 0xff
            mov ecx, dword ptr [ecx + edx*4]
            lea eax, [eax + eax*2]
            lea eax, [ecx + eax*4]
            mov ecx, dword ptr [eax]
            test ecx, ecx
            je L0040dfa4
            mov edx, dword ptr [gRender_alternative_track_actors]
            test edx, edx
            je L0040df98
            push ecx
            jmp L0040df9c
    L0040df98:
            mov edx, dword ptr [eax + 4]
            push edx
    L0040df9c:
            call BrZbsSceneRenderAdd
            add esp, 4
    L0040dfa4:
            mov ecx, dword ptr [esp + 0x50]
            inc ecx
            dec esi
            mov dword ptr [esp + 0x50], ecx
            jne L0040df08
    L0040dfb4:
            mov ecx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x1c]
            inc ecx
            dec eax
            mov dword ptr [esp + 0x24], ecx
            mov dword ptr [esp + 0x1c], eax
            jne L0040ded5
    L0040dfcc:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret 8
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
