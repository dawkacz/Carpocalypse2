/* Original assembly of ObjectGrooveBastard. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00479890
void C2_NAKED C2_HOOK_FASTCALL ObjectGrooveBastard(tGroovidelic_spec* pGroove, tU32 pTime, br_matrix34* pMat, int pInterrupt_it) {
    __asm {
            sub esp, 0x20
            push ebx
            push ebp
            push esi
            mov esi, ecx
            mov ebx, edx
            push edi
            mov eax, dword ptr [esi + 0x5c]
            mov dword ptr [esp + 0x10], ebx
            cmp eax, 3
            ja L0047b0b8
            xor edi, edi
            jmp dword ptr [eax*4 + 0x47b0c4]
            mov eax, dword ptr [esi + 0x70]
            xor edi, edi
            sub eax, edi
            je L00479c29
            dec eax
            je L00479a7c
            dec eax
            jne L0047b0b8
            mov eax, dword ptr [esi + 0x60]
            cmp eax, 5
            jne L0047990d
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479a71
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fmul qword ptr ds:[0x58a188]
            jmp L0047a006
    L0047990d:
            cmp eax, 3
            jne L00479920
            fld dword ptr [esi + 0x6c]
            fmul qword ptr ds:[0x58a188]
            jmp L0047a006
    L00479920:
            cmp eax, 4
            jne L0047992d
            fld dword ptr [esi + 0x6c]
            jmp L0047a006
    L0047992d:
            cmp eax, edi
            jne L00479991
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479a71
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00479980
            fsub dword ptr ds:[0x58a150]
            fmul qword ptr ds:[0x58a188]
            jmp L0047a006
    L00479980:
            fsubr dword ptr ds:[0x58a174]
            fmul qword ptr ds:[0x58a188]
            jmp L0047a006
    L00479991:
            cmp eax, 2
            jne L004799ce
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x6c]
            fcompp
            fnstsw ax
            test ah, 1
            je L004799c3
            fld qword ptr ds:[0x58a1b0]
            jmp L0047a006
    L004799c3:
            fld qword ptr ds:[0x58a188]
            jmp L0047a006
    L004799ce:
            cmp eax, 6
            jne L00479a19
            mov esi, dword ptr [esi + 0x6c]
            xor ebx, ebx
            xor eax, eax
            mov dword ptr [esp + 0x38], edi
            mov bl, byte ptr [esi]
            cmp ebx, edi
            jle L00479a10
            mov ecx, dword ptr [esi + 0x24]
            mov edx, dword ptr [ecx + 0x18cc]
    L004799ed:
            mov cl, byte ptr [eax + esi + 1]
            mov ebp, 1
            shl ebp, cl
            test ebp, edx
            je L00479a07
            mov ebp, 1
            mov ecx, eax
            shl ebp, cl
            add edi, ebp
    L00479a07:
            inc eax
            cmp eax, ebx
            jl L004799ed
            mov dword ptr [esp + 0x38], edi
    L00479a10:
            fild dword ptr [esp + 0x38]
            jmp L0047a006
    L00479a19:
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479a71
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fmul qword ptr ds:[0x58a190]
            fsin
            fmul qword ptr ds:[0x58a188]
            jmp L0047a006
    L00479a71:
            fld qword ptr ds:[0x58a130]
            jmp L0047a006
    L00479a7c:
            mov eax, dword ptr [esi + 0x60]
            cmp eax, 5
            jne L00479aba
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479c1e
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fmul qword ptr ds:[0x58a188]
            jmp L0047a029
    L00479aba:
            cmp eax, 3
            jne L00479acd
            fld dword ptr [esi + 0x6c]
            fmul qword ptr ds:[0x58a188]
            jmp L0047a029
    L00479acd:
            cmp eax, 4
            jne L00479ada
            fld dword ptr [esi + 0x6c]
            jmp L0047a029
    L00479ada:
            cmp eax, edi
            jne L00479b3e
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479c1e
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00479b2d
            fsub dword ptr ds:[0x58a150]
            fmul qword ptr ds:[0x58a188]
            jmp L0047a029
    L00479b2d:
            fsubr dword ptr ds:[0x58a174]
            fmul qword ptr ds:[0x58a188]
            jmp L0047a029
    L00479b3e:
            cmp eax, 2
            jne L00479b7b
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x6c]
            fcompp
            fnstsw ax
            test ah, 1
            je L00479b70
            fld qword ptr ds:[0x58a1b0]
            jmp L0047a029
    L00479b70:
            fld qword ptr ds:[0x58a188]
            jmp L0047a029
    L00479b7b:
            cmp eax, 6
            jne L00479bc6
            mov esi, dword ptr [esi + 0x6c]
            xor ebx, ebx
            xor eax, eax
            mov dword ptr [esp + 0x38], edi
            mov bl, byte ptr [esi]
            cmp ebx, edi
            jle L00479bbd
            mov edx, dword ptr [esi + 0x24]
            mov edx, dword ptr [edx + 0x18cc]
    L00479b9a:
            mov cl, byte ptr [eax + esi + 1]
            mov ebp, 1
            shl ebp, cl
            test ebp, edx
            je L00479bb4
            mov ebp, 1
            mov ecx, eax
            shl ebp, cl
            add edi, ebp
    L00479bb4:
            inc eax
            cmp eax, ebx
            jl L00479b9a
            mov dword ptr [esp + 0x38], edi
    L00479bbd:
            fild dword ptr [esp + 0x38]
            jmp L0047a029
    L00479bc6:
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479c1e
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fmul qword ptr ds:[0x58a190]
            fsin
            fmul qword ptr ds:[0x58a188]
            jmp L0047a029
    L00479c1e:
            fld qword ptr ds:[0x58a130]
            jmp L0047a029
    L00479c29:
            mov eax, dword ptr [esi + 0x60]
            cmp eax, 5
            jne L00479c67
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479dcb
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fmul qword ptr ds:[0x58a188]
            jmp L0047a04c
    L00479c67:
            cmp eax, 3
            jne L00479c7a
            fld dword ptr [esi + 0x6c]
            fmul qword ptr ds:[0x58a188]
            jmp L0047a04c
    L00479c7a:
            cmp eax, 4
            jne L00479c87
            fld dword ptr [esi + 0x6c]
            jmp L0047a04c
    L00479c87:
            cmp eax, edi
            jne L00479ceb
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479dcb
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00479cda
            fsub dword ptr ds:[0x58a150]
            fmul qword ptr ds:[0x58a188]
            jmp L0047a04c
    L00479cda:
            fsubr dword ptr ds:[0x58a174]
            fmul qword ptr ds:[0x58a188]
            jmp L0047a04c
    L00479ceb:
            cmp eax, 2
            jne L00479d28
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x6c]
            fcompp
            fnstsw ax
            test ah, 1
            je L00479d1d
            fld qword ptr ds:[0x58a1b0]
            jmp L0047a04c
    L00479d1d:
            fld qword ptr ds:[0x58a188]
            jmp L0047a04c
    L00479d28:
            cmp eax, 6
            jne L00479d73
            mov esi, dword ptr [esi + 0x6c]
            xor ebx, ebx
            xor eax, eax
            mov dword ptr [esp + 0x38], edi
            mov bl, byte ptr [esi]
            cmp ebx, edi
            jle L00479d6a
            mov ecx, dword ptr [esi + 0x24]
            mov edx, dword ptr [ecx + 0x18cc]
    L00479d47:
            mov cl, byte ptr [eax + esi + 1]
            mov ebp, 1
            shl ebp, cl
            test ebp, edx
            je L00479d61
            mov ebp, 1
            mov ecx, eax
            shl ebp, cl
            add edi, ebp
    L00479d61:
            inc eax
            cmp eax, ebx
            jl L00479d47
            mov dword ptr [esp + 0x38], edi
    L00479d6a:
            fild dword ptr [esp + 0x38]
            jmp L0047a04c
    L00479d73:
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479dcb
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fmul qword ptr ds:[0x58a190]
            fsin
            fmul qword ptr ds:[0x58a188]
            jmp L0047a04c
    L00479dcb:
            fld qword ptr ds:[0x58a130]
            jmp L0047a04c
            mov eax, dword ptr [esi + 0x60]
            mov edi, 1
            xor ebp, ebp
            cmp eax, 5
            mov dword ptr [esp + 0x20], edi
            jne L00479e23
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479e18
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], ebp
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fmul dword ptr [esi + 0x70]
            jmp L00479f85
    L00479e18:
            fld qword ptr ds:[0x58a130]
            jmp L00479f85
    L00479e23:
            cmp eax, 3
            jne L00479e33
            fld dword ptr [esi + 0x6c]
            fmul dword ptr [esi + 0x70]
            jmp L00479f85
    L00479e33:
            cmp eax, 4
            jne L00479e40
            fld dword ptr [esi + 0x6c]
            jmp L00479f85
    L00479e40:
            cmp eax, ebp
            jne L00479e9e
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479f7f
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], ebp
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00479e90
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x70]
            jmp L00479f85
    L00479e90:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x70]
            jmp L00479f85
    L00479e9e:
            cmp eax, 2
            jne L00479ed3
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], ebp
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x6c]
            fcompp
            fld dword ptr [esi + 0x70]
            fnstsw ax
            test ah, 1
            je L00479f85
            fchs
            jmp L00479f85
    L00479ed3:
            cmp eax, 6
            jne L00479f29
            mov edx, dword ptr [esi + 0x6c]
            xor ecx, ecx
            xor eax, eax
            mov dword ptr [esp + 0x10], ebp
            mov cl, byte ptr [edx]
            cmp ecx, ebp
            mov dword ptr [esp + 0x28], ecx
            jle L00479f1d
            mov ecx, dword ptr [edx + 0x24]
            mov edi, dword ptr [ecx + 0x18cc]
    L00479ef6:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            test ebx, edi
            je L00479f10
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L00479f10:
            mov ecx, dword ptr [esp + 0x28]
            inc eax
            cmp eax, ecx
            jl L00479ef6
            mov dword ptr [esp + 0x10], ebp
    L00479f1d:
            fild dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x20]
            xor ebp, ebp
            jmp L00479f85
    L00479f29:
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479f7f
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], ebp
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x28], eax
            fild dword ptr [esp + 0x28]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esi + 0x70]
            jmp L00479f85
    L00479f7f:
            fld dword ptr ds:[0x58a118]
    L00479f85:
            cmp dword ptr [esp + 0x38], ebp
            je L00479faa
            fcom dword ptr [esi + 0x74]
            fst dword ptr [esi + 0x68]
            fnstsw ax
            test ah, 1
            je L00479fa1
            mov dword ptr [esi + 0x64], 1
            jmp L00479fe7
    L00479fa1:
            mov dword ptr [esi + 0x64], 2
            jmp L00479fe7
    L00479faa:
            mov eax, dword ptr [esi + 0x64]
            cmp eax, 1
            jne L00479fc9
            fcom dword ptr [esi + 0x68]
            fnstsw ax
            test ah, 1
            je L00479fe5
            cmp dword ptr [gPed_676914], ebp
            jne L00479fe5
            mov dword ptr [esi + 0x64], ebp
            jmp L00479fe7
    L00479fc9:
            cmp eax, 2
            jne L00479fe7
            fcom dword ptr [esi + 0x68]
            fnstsw ax
            test ah, 0x41
            jne L00479fe5
            cmp dword ptr [gPed_676914], ebp
            jne L00479fe5
            mov dword ptr [esi + 0x64], ebp
            jmp L00479fe7
    L00479fe5:
            xor edi, edi
    L00479fe7:
            cmp edi, ebp
            je L00479ff0
            fstp dword ptr [esi + 0x74]
            jmp L00479ff2
    L00479ff0:
            fstp st(0)
    L00479ff2:
            mov eax, dword ptr [esi + 0x78]
            sub eax, ebp
            je L0047a049
            dec eax
            je L0047a026
            dec eax
            jne L0047b0b8
            fld dword ptr [esi + 0x74]
    L0047a006:
            fmul qword ptr ds:[0x58a140]
            call _ftol
            mov ecx, dword ptr [esp + 0x34]
            mov edx, eax
            call DRMatrix34PostRotateZ
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 8
    L0047a026:
            fld dword ptr [esi + 0x74]
    L0047a029:
            fmul qword ptr ds:[0x58a140]
            call _ftol
            mov ecx, dword ptr [esp + 0x34]
            mov edx, eax
            call DRMatrix34PostRotateY
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 8
    L0047a049:
            fld dword ptr [esi + 0x74]
    L0047a04c:
            fmul qword ptr ds:[0x58a140]
            call _ftol
            mov ecx, dword ptr [esp + 0x34]
            mov edx, eax
            call DRMatrix34PostRotateX
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 8
            mov eax, dword ptr [esi + 0x60]
            cmp eax, 5
            jne L0047a0bf
            fld dword ptr [esi + 0x74]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a0aa
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x74]
            call _CIfmod
            fdiv dword ptr [esi + 0x74]
            fmul dword ptr [esi + 0x80]
            fstp qword ptr [esp + 0x20]
            jmp L0047a230
    L0047a0aa:
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x24], 0
            jmp L0047a230
    L0047a0bf:
            cmp eax, 3
            jne L0047a0d2
            fld dword ptr [esi + 0x74]
            fmul dword ptr [esi + 0x80]
            jmp L0047a22c
    L0047a0d2:
            cmp eax, 4
            jne L0047a0df
            fld dword ptr [esi + 0x74]
            jmp L0047a22c
    L0047a0df:
            cmp eax, edi
            jne L0047a143
            fld dword ptr [esi + 0x74]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a226
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x74]
            call _CIfmod
            fdiv dword ptr [esi + 0x74]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L0047a132
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x80]
            jmp L0047a22c
    L0047a132:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x80]
            jmp L0047a22c
    L0047a143:
            cmp eax, 2
            jne L0047a17b
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x74]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x74]
            fcompp
            fld dword ptr [esi + 0x80]
            fnstsw ax
            test ah, 1
            je L0047a22c
            fchs
            jmp L0047a22c
    L0047a17b:
            cmp eax, 6
            jne L0047a1cd
            mov edx, dword ptr [esi + 0x74]
            xor ecx, ecx
            mov dword ptr [esp + 0x38], edi
            xor edi, edi
            mov cl, byte ptr [edx]
            xor eax, eax
            cmp ecx, edi
            mov dword ptr [esp + 0x28], ecx
            jle L0047a1c7
            mov ecx, dword ptr [edx + 0x24]
            mov edi, dword ptr [ecx + 0x18cc]
    L0047a1a0:
            mov cl, byte ptr [eax + edx + 1]
            mov ebp, 1
            shl ebp, cl
            test ebp, edi
            je L0047a1bc
            mov ebp, 1
            mov ecx, eax
            shl ebp, cl
            add dword ptr [esp + 0x38], ebp
    L0047a1bc:
            mov ecx, dword ptr [esp + 0x28]
            inc eax
            cmp eax, ecx
            jl L0047a1a0
            xor edi, edi
    L0047a1c7:
            fild dword ptr [esp + 0x38]
            jmp L0047a22c
    L0047a1cd:
            fld dword ptr [esi + 0x74]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a226
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x74]
            call _CIfmod
            fdiv dword ptr [esi + 0x74]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esi + 0x80]
            jmp L0047a22c
    L0047a226:
            fld dword ptr ds:[0x58a118]
    L0047a22c:
            fstp qword ptr [esp + 0x20]
    L0047a230:
            mov eax, dword ptr [esi + 0x60]
            cmp eax, 5
            jne L0047a280
            fld dword ptr [esi + 0x70]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a26b
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x70]
            call _CIfmod
            fdiv dword ptr [esi + 0x70]
            fmul dword ptr [esi + 0x7c]
            fstp qword ptr [esp + 0x18]
            jmp L0047a3e8
    L0047a26b:
            mov dword ptr [esp + 0x18], 0
            mov dword ptr [esp + 0x1c], 0
            jmp L0047a3e8
    L0047a280:
            cmp eax, 3
            jne L0047a290
            fld dword ptr [esi + 0x70]
            fmul dword ptr [esi + 0x7c]
            jmp L0047a3e4
    L0047a290:
            cmp eax, 4
            jne L0047a29d
            fld dword ptr [esi + 0x70]
            jmp L0047a3e4
    L0047a29d:
            cmp eax, edi
            jne L0047a2fb
            fld dword ptr [esi + 0x70]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a3de
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x70]
            call _CIfmod
            fdiv dword ptr [esi + 0x70]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L0047a2ed
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x7c]
            jmp L0047a3e4
    L0047a2ed:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x7c]
            jmp L0047a3e4
    L0047a2fb:
            cmp eax, 2
            jne L0047a330
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x70]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x70]
            fcompp
            fld dword ptr [esi + 0x7c]
            fnstsw ax
            test ah, 1
            je L0047a3e4
            fchs
            jmp L0047a3e4
    L0047a330:
            cmp eax, 6
            jne L0047a388
            mov edx, dword ptr [esi + 0x70]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x38], ebp
            test ecx, ecx
            mov dword ptr [esp + 0x28], ecx
            jle L0047a380
            mov ecx, dword ptr [edx + 0x24]
            mov edi, dword ptr [ecx + 0x18cc]
    L0047a355:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            test ebx, edi
            je L0047a36f
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L0047a36f:
            mov ecx, dword ptr [esp + 0x28]
            inc eax
            cmp eax, ecx
            jl L0047a355
            mov ebx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x38], ebp
    L0047a380:
            fild dword ptr [esp + 0x38]
            xor edi, edi
            jmp L0047a3e4
    L0047a388:
            fld dword ptr [esi + 0x70]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a3de
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x70]
            call _CIfmod
            fdiv dword ptr [esi + 0x70]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esi + 0x7c]
            jmp L0047a3e4
    L0047a3de:
            fld dword ptr ds:[0x58a118]
    L0047a3e4:
            fstp qword ptr [esp + 0x18]
    L0047a3e8:
            mov eax, dword ptr [esi + 0x60]
            cmp eax, 5
            jne L0047a42a
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a41f
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fmul dword ptr [esi + 0x78]
            jmp L0047a58e
    L0047a41f:
            fld qword ptr ds:[0x58a130]
            jmp L0047a58e
    L0047a42a:
            cmp eax, 3
            jne L0047a43a
            fld dword ptr [esi + 0x6c]
            fmul dword ptr [esi + 0x78]
            jmp L0047a58e
    L0047a43a:
            cmp eax, 4
            jne L0047a447
            fld dword ptr [esi + 0x6c]
            jmp L0047a58e
    L0047a447:
            cmp eax, edi
            jne L0047a4a5
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a588
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L0047a497
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x78]
            jmp L0047a58e
    L0047a497:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x78]
            jmp L0047a58e
    L0047a4a5:
            cmp eax, 2
            jne L0047a4da
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x6c]
            fcompp
            fld dword ptr [esi + 0x78]
            fnstsw ax
            test ah, 1
            je L0047a58e
            fchs
            jmp L0047a58e
    L0047a4da:
            cmp eax, 6
            jne L0047a532
            mov edx, dword ptr [esi + 0x6c]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x38], ebp
            test ecx, ecx
            mov dword ptr [esp + 0x28], ecx
            jle L0047a52a
            mov ecx, dword ptr [edx + 0x24]
            mov edi, dword ptr [ecx + 0x18cc]
    L0047a4ff:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            test ebx, edi
            je L0047a519
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L0047a519:
            mov ecx, dword ptr [esp + 0x28]
            inc eax
            cmp eax, ecx
            jl L0047a4ff
            mov ebx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x38], ebp
    L0047a52a:
            fild dword ptr [esp + 0x38]
            xor edi, edi
            jmp L0047a58e
    L0047a532:
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a588
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esi + 0x78]
            jmp L0047a58e
    L0047a588:
            fld dword ptr ds:[0x58a118]
    L0047a58e:
            fld qword ptr [esp + 0x20]
            fsub qword ptr ds:[0x58a1a0]
            fld qword ptr [esp + 0x18]
            fsub qword ptr ds:[0x58a1a0]
            fxch st(2)
            fsub qword ptr ds:[0x58a1a0]
            fxch st(1)
            fxch st(2)
            fst dword ptr [esp + 0x38]
            push ecx
            mov edx, dword ptr [esp + 0x38]
            fxch st(2)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            fst dword ptr [esp + 0x40]
            fxch st(1)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push edx
            call BrMatrix34PostScale
            add esp, 0x10
            mov eax, dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x78]
            mov eax, dword ptr [eax + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fld dword ptr [eax + 0x40]
            fld dword ptr [eax + 0x44]
            fld dword ptr [eax + 0x48]
            fxch st(2)
            fsub dword ptr [eax + 0x34]
            fxch st(1)
            fsub dword ptr [eax + 0x38]
            fxch st(2)
            fsub dword ptr [eax + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            add eax, 0x34
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fnstsw ax
            fstp dword ptr [esp + 0x18]
            test ah, 0x40
            je L0047a9a7
            mov eax, dword ptr [esi + 0x60]
            cmp eax, 5
            jne L0047a66b
            fld dword ptr [esi + 0x74]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a656
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x74]
            call _CIfmod
            fdiv dword ptr [esi + 0x74]
            fmul dword ptr [esi + 0x80]
            fstp qword ptr [esp + 0x28]
            jmp L0047a7e2
    L0047a656:
            mov dword ptr [esp + 0x28], 0
            mov dword ptr [esp + 0x2c], 0
            jmp L0047a7e2
    L0047a66b:
            cmp eax, 3
            jne L0047a67e
            fld dword ptr [esi + 0x74]
            fmul dword ptr [esi + 0x80]
            jmp L0047a7de
    L0047a67e:
            cmp eax, 4
            jne L0047a68b
            fld dword ptr [esi + 0x74]
            jmp L0047a7de
    L0047a68b:
            cmp eax, edi
            jne L0047a6ef
            fld dword ptr [esi + 0x74]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a7d8
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x74]
            call _CIfmod
            fdiv dword ptr [esi + 0x74]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L0047a6de
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x80]
            jmp L0047a7de
    L0047a6de:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x80]
            jmp L0047a7de
    L0047a6ef:
            cmp eax, 2
            jne L0047a727
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x74]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x74]
            fcompp
            fld dword ptr [esi + 0x80]
            fnstsw ax
            test ah, 1
            je L0047a7de
            fchs
            jmp L0047a7de
    L0047a727:
            cmp eax, 6
            jne L0047a77f
            mov edx, dword ptr [esi + 0x74]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x38], ebp
            test ecx, ecx
            mov dword ptr [esp + 0x28], ecx
            jle L0047a777
            mov ecx, dword ptr [edx + 0x24]
            mov edi, dword ptr [ecx + 0x18cc]
    L0047a74c:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            test ebx, edi
            je L0047a766
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L0047a766:
            mov ecx, dword ptr [esp + 0x28]
            inc eax
            cmp eax, ecx
            jl L0047a74c
            mov ebx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x38], ebp
    L0047a777:
            fild dword ptr [esp + 0x38]
            xor edi, edi
            jmp L0047a7de
    L0047a77f:
            fld dword ptr [esi + 0x74]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a7d8
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x2c], edi
            fild qword ptr [esp + 0x28]
            fld dword ptr [esi + 0x74]
            call _CIfmod
            fdiv dword ptr [esi + 0x74]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esi + 0x80]
            jmp L0047a7de
    L0047a7d8:
            fld dword ptr ds:[0x58a118]
    L0047a7de:
            fstp qword ptr [esp + 0x28]
    L0047a7e2:
            mov eax, dword ptr [esi + 0x60]
            cmp eax, 5
            jne L0047a824
            fld dword ptr [esi + 0x70]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a819
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x14], edi
            fild qword ptr [esp + 0x10]
            fld dword ptr [esi + 0x70]
            call _CIfmod
            fdiv dword ptr [esi + 0x70]
            fmul dword ptr [esi + 0x7c]
            jmp L0047a97c
    L0047a819:
            fld qword ptr ds:[0x58a130]
            jmp L0047a97c
    L0047a824:
            cmp eax, 3
            jne L0047a834
            fld dword ptr [esi + 0x70]
            fmul dword ptr [esi + 0x7c]
            jmp L0047a97c
    L0047a834:
            cmp eax, 4
            jne L0047a841
            fld dword ptr [esi + 0x70]
            jmp L0047a97c
    L0047a841:
            cmp eax, edi
            jne L0047a89f
            fld dword ptr [esi + 0x70]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a976
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x14], edi
            fild qword ptr [esp + 0x10]
            fld dword ptr [esi + 0x70]
            call _CIfmod
            fdiv dword ptr [esi + 0x70]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L0047a891
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x7c]
            jmp L0047a97c
    L0047a891:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x7c]
            jmp L0047a97c
    L0047a89f:
            cmp eax, 2
            jne L0047a8d4
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x14], edi
            fild qword ptr [esp + 0x10]
            fld dword ptr [esi + 0x70]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x70]
            fcompp
            fld dword ptr [esi + 0x7c]
            fnstsw ax
            test ah, 1
            je L0047a97c
            fchs
            jmp L0047a97c
    L0047a8d4:
            cmp eax, 6
            jne L0047a920
            mov esi, dword ptr [esi + 0x70]
            xor edx, edx
            xor edi, edi
            xor eax, eax
            mov dl, byte ptr [esi]
            mov dword ptr [esp + 0x38], edi
            mov ebp, edx
            test ebp, ebp
            jle L0047a91a
            mov ecx, dword ptr [esi + 0x24]
            mov edx, dword ptr [ecx + 0x18cc]
    L0047a8f7:
            mov cl, byte ptr [eax + esi + 1]
            mov ebx, 1
            shl ebx, cl
            test ebx, edx
            je L0047a911
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add edi, ebx
    L0047a911:
            inc eax
            cmp eax, ebp
            jl L0047a8f7
            mov dword ptr [esp + 0x38], edi
    L0047a91a:
            fild dword ptr [esp + 0x38]
            jmp L0047a97c
    L0047a920:
            fld dword ptr [esi + 0x70]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a976
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x14], edi
            fild qword ptr [esp + 0x10]
            fld dword ptr [esi + 0x70]
            call _CIfmod
            fdiv dword ptr [esi + 0x70]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esi + 0x7c]
            jmp L0047a97c
    L0047a976:
            fld dword ptr ds:[0x58a118]
    L0047a97c:
            fld dword ptr [esp + 0x18]
            fdivr qword ptr [esp + 0x28]
            push ecx
            mov edx, dword ptr [esp + 0x38]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            fdiv dword ptr [esp + 0x28]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push edx
            call BrMatrix34PostShearX
            add esp, 0xc
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 8
    L0047a9a7:
            fld dword ptr [esi + 0x7c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            mov eax, dword ptr [esi + 0x60]
            je L0047ad4a
            cmp eax, 5
            jne L0047aa0e
            fld dword ptr [esi + 0x74]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047a9f9
            mov dword ptr [esp + 0x20], ebx
            mov dword ptr [esp + 0x24], edi
            fild qword ptr [esp + 0x20]
            fld dword ptr [esi + 0x74]
            call _CIfmod
            fdiv dword ptr [esi + 0x74]
            fmul dword ptr [esi + 0x80]
            fstp qword ptr [esp + 0x20]
            jmp L0047ab85
    L0047a9f9:
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x24], 0
            jmp L0047ab85
    L0047aa0e:
            cmp eax, 3
            jne L0047aa21
            fld dword ptr [esi + 0x74]
            fmul dword ptr [esi + 0x80]
            jmp L0047ab81
    L0047aa21:
            cmp eax, 4
            jne L0047aa2e
            fld dword ptr [esi + 0x74]
            jmp L0047ab81
    L0047aa2e:
            cmp eax, edi
            jne L0047aa92
            fld dword ptr [esi + 0x74]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047ab7b
            mov dword ptr [esp + 0x20], ebx
            mov dword ptr [esp + 0x24], edi
            fild qword ptr [esp + 0x20]
            fld dword ptr [esi + 0x74]
            call _CIfmod
            fdiv dword ptr [esi + 0x74]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L0047aa81
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x80]
            jmp L0047ab81
    L0047aa81:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x80]
            jmp L0047ab81
    L0047aa92:
            cmp eax, 2
            jne L0047aaca
            mov dword ptr [esp + 0x20], ebx
            mov dword ptr [esp + 0x24], edi
            fild qword ptr [esp + 0x20]
            fld dword ptr [esi + 0x74]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x74]
            fcompp
            fld dword ptr [esi + 0x80]
            fnstsw ax
            test ah, 1
            je L0047ab81
            fchs
            jmp L0047ab81
    L0047aaca:
            cmp eax, 6
            jne L0047ab22
            mov edx, dword ptr [esi + 0x74]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x38], ebp
            test ecx, ecx
            mov dword ptr [esp + 0x20], ecx
            jle L0047ab1a
            mov ecx, dword ptr [edx + 0x24]
            mov edi, dword ptr [ecx + 0x18cc]
    L0047aaef:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            test ebx, edi
            je L0047ab09
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L0047ab09:
            mov ecx, dword ptr [esp + 0x20]
            inc eax
            cmp eax, ecx
            jl L0047aaef
            mov ebx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x38], ebp
    L0047ab1a:
            fild dword ptr [esp + 0x38]
            xor edi, edi
            jmp L0047ab81
    L0047ab22:
            fld dword ptr [esi + 0x74]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047ab7b
            mov dword ptr [esp + 0x20], ebx
            mov dword ptr [esp + 0x24], edi
            fild qword ptr [esp + 0x20]
            fld dword ptr [esi + 0x74]
            call _CIfmod
            fdiv dword ptr [esi + 0x74]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esi + 0x80]
            jmp L0047ab81
    L0047ab7b:
            fld dword ptr ds:[0x58a118]
    L0047ab81:
            fstp qword ptr [esp + 0x20]
    L0047ab85:
            mov eax, dword ptr [esi + 0x60]
            cmp eax, 5
            jne L0047abc7
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047abbc
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x14], edi
            fild qword ptr [esp + 0x10]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fmul dword ptr [esi + 0x78]
            jmp L0047ad1f
    L0047abbc:
            fld qword ptr ds:[0x58a130]
            jmp L0047ad1f
    L0047abc7:
            cmp eax, 3
            jne L0047abd7
            fld dword ptr [esi + 0x6c]
            fmul dword ptr [esi + 0x78]
            jmp L0047ad1f
    L0047abd7:
            cmp eax, 4
            jne L0047abe4
            fld dword ptr [esi + 0x6c]
            jmp L0047ad1f
    L0047abe4:
            cmp eax, edi
            jne L0047ac42
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047ad19
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x14], edi
            fild qword ptr [esp + 0x10]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L0047ac34
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x78]
            jmp L0047ad1f
    L0047ac34:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x78]
            jmp L0047ad1f
    L0047ac42:
            cmp eax, 2
            jne L0047ac77
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x14], edi
            fild qword ptr [esp + 0x10]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x6c]
            fcompp
            fld dword ptr [esi + 0x78]
            fnstsw ax
            test ah, 1
            je L0047ad1f
            fchs
            jmp L0047ad1f
    L0047ac77:
            cmp eax, 6
            jne L0047acc3
            mov esi, dword ptr [esi + 0x6c]
            xor edx, edx
            xor edi, edi
            xor eax, eax
            mov dl, byte ptr [esi]
            mov dword ptr [esp + 0x38], edi
            mov ebp, edx
            test ebp, ebp
            jle L0047acbd
            mov ecx, dword ptr [esi + 0x24]
            mov edx, dword ptr [ecx + 0x18cc]
    L0047ac9a:
            mov cl, byte ptr [eax + esi + 1]
            mov ebx, 1
            shl ebx, cl
            test ebx, edx
            je L0047acb4
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add edi, ebx
    L0047acb4:
            inc eax
            cmp eax, ebp
            jl L0047ac9a
            mov dword ptr [esp + 0x38], edi
    L0047acbd:
            fild dword ptr [esp + 0x38]
            jmp L0047ad1f
    L0047acc3:
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047ad19
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x14], edi
            fild qword ptr [esp + 0x10]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esi + 0x78]
            jmp L0047ad1f
    L0047ad19:
            fld dword ptr ds:[0x58a118]
    L0047ad1f:
            fld dword ptr [esp + 0x18]
            fdivr qword ptr [esp + 0x20]
            push ecx
            mov edx, dword ptr [esp + 0x38]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            fdiv dword ptr [esp + 0x30]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push edx
            call BrMatrix34PostShearY
            add esp, 0xc
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 8
    L0047ad4a:
            cmp eax, 5
            jne L0047ad97
            fld dword ptr [esi + 0x70]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047ad82
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], edi
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x70]
            call _CIfmod
            fdiv dword ptr [esi + 0x70]
            fmul dword ptr [esi + 0x7c]
            fstp qword ptr [esp + 0x18]
            jmp L0047aeff
    L0047ad82:
            mov dword ptr [esp + 0x18], 0
            mov dword ptr [esp + 0x1c], 0
            jmp L0047aeff
    L0047ad97:
            cmp eax, 3
            jne L0047ada7
            fld dword ptr [esi + 0x70]
            fmul dword ptr [esi + 0x7c]
            jmp L0047aefb
    L0047ada7:
            cmp eax, 4
            jne L0047adb4
            fld dword ptr [esi + 0x70]
            jmp L0047aefb
    L0047adb4:
            cmp eax, edi
            jne L0047ae12
            fld dword ptr [esi + 0x70]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047aef5
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], edi
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x70]
            call _CIfmod
            fdiv dword ptr [esi + 0x70]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L0047ae04
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x7c]
            jmp L0047aefb
    L0047ae04:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x7c]
            jmp L0047aefb
    L0047ae12:
            cmp eax, 2
            jne L0047ae47
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], edi
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x70]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x70]
            fcompp
            fld dword ptr [esi + 0x7c]
            fnstsw ax
            test ah, 1
            je L0047aefb
            fchs
            jmp L0047aefb
    L0047ae47:
            cmp eax, 6
            jne L0047ae9f
            mov edx, dword ptr [esi + 0x70]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x38], ebp
            test ecx, ecx
            mov dword ptr [esp + 0x18], ecx
            jle L0047ae97
            mov ecx, dword ptr [edx + 0x24]
            mov edi, dword ptr [ecx + 0x18cc]
    L0047ae6c:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            test ebx, edi
            je L0047ae86
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L0047ae86:
            mov ecx, dword ptr [esp + 0x18]
            inc eax
            cmp eax, ecx
            jl L0047ae6c
            mov ebx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x38], ebp
    L0047ae97:
            fild dword ptr [esp + 0x38]
            xor edi, edi
            jmp L0047aefb
    L0047ae9f:
            fld dword ptr [esi + 0x70]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047aef5
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], edi
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x70]
            call _CIfmod
            fdiv dword ptr [esi + 0x70]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esi + 0x7c]
            jmp L0047aefb
    L0047aef5:
            fld dword ptr ds:[0x58a118]
    L0047aefb:
            fstp qword ptr [esp + 0x18]
    L0047aeff:
            mov eax, dword ptr [esi + 0x60]
            cmp eax, 5
            jne L0047af41
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047af36
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x14], edi
            fild qword ptr [esp + 0x10]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fmul dword ptr [esi + 0x78]
            jmp L0047b097
    L0047af36:
            fld qword ptr ds:[0x58a130]
            jmp L0047b097
    L0047af41:
            cmp eax, 3
            jne L0047af51
            fld dword ptr [esi + 0x6c]
            fmul dword ptr [esi + 0x78]
            jmp L0047b097
    L0047af51:
            cmp eax, 4
            jne L0047af5e
            fld dword ptr [esi + 0x6c]
            jmp L0047b097
    L0047af5e:
            cmp eax, edi
            jne L0047afbc
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047b091
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x14], edi
            fild qword ptr [esp + 0x10]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L0047afae
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x78]
            jmp L0047b097
    L0047afae:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x78]
            jmp L0047b097
    L0047afbc:
            cmp eax, 2
            jne L0047aff1
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x14], edi
            fild qword ptr [esp + 0x10]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x6c]
            fcompp
            fld dword ptr [esi + 0x78]
            fnstsw ax
            test ah, 1
            je L0047b097
            fchs
            jmp L0047b097
    L0047aff1:
            cmp eax, 6
            jne L0047b03b
            mov esi, dword ptr [esi + 0x6c]
            xor ebx, ebx
            xor edi, edi
            xor eax, eax
            mov bl, byte ptr [esi]
            mov dword ptr [esp + 0x38], edi
            test ebx, ebx
            jle L0047b035
            mov edx, dword ptr [esi + 0x24]
            mov edx, dword ptr [edx + 0x18cc]
    L0047b012:
            mov cl, byte ptr [eax + esi + 1]
            mov ebp, 1
            shl ebp, cl
            test ebp, edx
            je L0047b02c
            mov ebp, 1
            mov ecx, eax
            shl ebp, cl
            add edi, ebp
    L0047b02c:
            inc eax
            cmp eax, ebx
            jl L0047b012
            mov dword ptr [esp + 0x38], edi
    L0047b035:
            fild dword ptr [esp + 0x38]
            jmp L0047b097
    L0047b03b:
            fld dword ptr [esi + 0x6c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047b091
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x14], edi
            fild qword ptr [esp + 0x10]
            fld dword ptr [esi + 0x6c]
            call _CIfmod
            fdiv dword ptr [esi + 0x6c]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esi + 0x78]
            jmp L0047b097
    L0047b091:
            fld dword ptr ds:[0x58a118]
    L0047b097:
            fld dword ptr [esp + 0x20]
            fdivr qword ptr [esp + 0x18]
            push ecx
            mov eax, dword ptr [esp + 0x38]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            fdiv dword ptr [esp + 0x30]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push eax
            call BrMatrix34PostShearZ
            add esp, 0xc
    L0047b0b8:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 8
            mov edi, edi
            _emit 0xb4
            _emit 0x98
            _emit 0x47
            _emit 0x00
            _emit 0xd6
            _emit 0x9d
            _emit 0x47
            _emit 0x00
            _emit 0x6c
            _emit 0xa0
            _emit 0x47
            _emit 0x00
            _emit 0xd3
            _emit 0xa5
            _emit 0x47
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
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
