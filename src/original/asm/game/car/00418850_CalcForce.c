/* Original assembly of CalcForce. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00418850
void C2_NAKED C2_HOOK_FASTCALL CalcForce(tCar_spec* pCar, br_scalar pDt) {
    __asm {
        sub esp, 0x1e4
        fld dword ptr [gFlyCarZero]
        fld dword ptr [gFlyCarZero]
        push ebx
        push ebp
        push esi
        mov esi, ecx
        xor ecx, ecx
        push edi
        fld dword ptr [esi+0x1254]
        fadd dword ptr [esi+0x1260]
        fxch st(2)
        fstp dword ptr [esp+0x78]
        mov eax, dword ptr [esi+0x8]
        mov edi, dword ptr [esi+0x10]
        fstp dword ptr [esp+0x7c]
        mov dword ptr [esp+0x74], ecx
        mov edx, dword ptr [eax+0x258]
        fstp dword ptr [esi+0x1254]
        mov dword ptr [esi+0x195c], ecx
        mov eax, dword ptr [esi+0x8]
        fld dword ptr [esi+0x122c]
        fld dword ptr [esi+0x1244]
        fsub dword ptr [esi+0x60]
        fxch st(1)
        fsub dword ptr [esi+0x60]
        add edi, 0x2c
        mov dword ptr [esp+0xf0], ecx
        fdivp st(1), st(0)
        mov dword ptr [esp+0xf4], ecx
        mov dword ptr [esp+0xf8], ecx
        mov dword ptr [esp+0xfc], ecx
        mov dword ptr [esp+0xe8], ecx
        mov dword ptr [esp+0xec], edx
        mov dword ptr [esp+0xe4], edi
        mov dword ptr [esp+0x104], ecx
        mov dword ptr [esp+0x108], ecx
        mov dword ptr [esp+0x10c], ecx
        mov dword ptr [esp+0x110], ecx
        mov dword ptr [esp+0x28], ecx
        mov dword ptr [esp+0xa4], ecx
        mov dword ptr [esp+0xa8], ecx
        mov dword ptr [esp+0xac], ecx
        lea ebp, dword ptr [esp+0x194]
        fld dword ptr [edi+0xc]
        fld dword ptr [eax+0x68]
        fld dword ptr [eax+0x6c]
        fld dword ptr [eax+0x70]
        fxch st(3)
        fchs
        fstp dword ptr [esp+0x2c]
        fld dword ptr [edi+0x10]
        fchs
        fxch st(2)
        fmul qword ptr [gDouble_00589628]
        fxch st(1)
        fmul qword ptr [gDouble_00589628]
        fxch st(3)
        fmul qword ptr [gDouble_00589628]
        fxch st(2)
        fstp dword ptr [esp+0x30]
        fld dword ptr [edi+0x14]
        fchs
        fxch st(1)
        fstp dword ptr [esp+0x98]
        fxch st(2)
        fstp dword ptr [esp+0x9c]
        mov dword ptr [esi+0x1348], ecx
        mov dword ptr [esi+0x134c], ecx
        fstp dword ptr [esp+0xa0]
        fstp dword ptr [esp+0x34]
        fstp dword ptr [esp+0x70]
        mov dword ptr [esi+0x1350], ecx
        lea ebx, dword ptr [esi+0x1224]
        mov dword ptr [esp+0x40], 0x4
L004189a2:
        push edi
        push ebx
        push ebp
        call BrMatrix34ApplyP
        mov eax, dword ptr [esp+0x4c]
        add esp, 0xc
        add ebx, 0xc
        add ebp, 0xc
        dec eax
        mov dword ptr [esp+0x40], eax
        jne L004189a2
        fld dword ptr [esi+0x1218]
        fld dword ptr [esi+0x121c]
        fcompp
        fnstsw ax
        test ah, 0x1
        je L004189db
        fld dword ptr [esi+0x1218]
        jmp L004189e1
L004189db:
        fld dword ptr [esi+0x121c]
L004189e1:
        fsub qword ptr [gDouble_00589630]
        mov ecx, 0x40000000
        xor eax, eax
        mov dword ptr [esp+0x120], ecx
        mov dword ptr [esp+0x124], ecx
        fst dword ptr [esp+0x1c]
        fld dword ptr [esp+0x1c]
        fld dword ptr [esp+0x1c]
        fxch st(2)
        fmul dword ptr [esp+0x2c]
        fxch st(1)
        fmul dword ptr [esp+0x30]
        fxch st(2)
        fmul dword ptr [esp+0x34]
        fxch st(1)
        fstp dword ptr [esp+0x64]
        fxch st(1)
        fstp dword ptr [esp+0x68]
        mov dword ptr [esp+0x128], ecx
        fstp dword ptr [esp+0x6c]
        mov dword ptr [esp+0x12c], ecx
L00418a38:
        fld dword ptr [esp+eax+0x194]
        fld dword ptr [esp+eax+0x198]
        fld dword ptr [esp+eax+0x19c]
        fxch st(2)
        fmul dword ptr [gFloat_005896d4]
        fxch st(1)
        fmul dword ptr [gFloat_005896d4]
        fxch st(2)
        fmul dword ptr [gFloat_005896d4]
        fxch st(1)
        fstp dword ptr [esp+eax+0x164]
        fxch st(1)
        fstp dword ptr [esp+eax+0x168]
        add eax, 0xc
        fstp dword ptr [esp+eax+0x160]
        cmp eax, 0x30
        jl L00418a38
        fld dword ptr [esp+0x64]
        fmul dword ptr [gFloat_005896d4]
        mov eax, dword ptr [esi+0x8]
        xor ebp, ebp
        xor edx, edx
        fstp dword ptr [esp+0xb0]
        fld dword ptr [esp+0x68]
        fmul dword ptr [gFloat_005896d4]
        fstp dword ptr [esp+0xb4]
        fld dword ptr [esp+0x6c]
        fmul dword ptr [gFloat_005896d4]
        fstp dword ptr [esp+0xb8]
        mov bp, word ptr [eax+0x174]
        mov dx, word ptr [eax+0x176]
        lea edi, dword ptr [ebp+ebp*4]
        shl edi, 0x4
        add edi, offset gFace_list__car
        cmp ebp, edx
        jge L00418b95
        mov bl, 0x80
L00418ae5:
        mov eax, dword ptr [gUNK_006793d0]
        test eax, eax
        je L00418af7
        test byte ptr [edi+0x40], bl
        jne L00418b7d
L00418af7:
        lea eax, dword ptr [esp+0x80]
        lea ecx, dword ptr [esp+0x114]
        push eax
        lea edx, dword ptr [esp+0xb4]
        push ecx
        lea eax, dword ptr [esp+0x16c]
        push edx
        push eax
        mov edx, edi
        mov ecx, 0x4
        call MultiRayCheckSingleFace
        lea edx, dword ptr [esi+0x1674]
        xor ecx, ecx
L00418b2b:
        fld dword ptr [esp+ecx+0x80]
        fcomp dword ptr [esp+ecx+0x120]
        fnstsw ax
        test ah, 0x1
        je L00418b72
        mov eax, dword ptr [esp+ecx+0x80]
        mov dword ptr [esp+ecx+0xf0], edi
        mov dword ptr [esp+ecx+0x120], eax
        mov eax, dword ptr [esp+0x114]
        mov dword ptr [edx-0x8], eax
        mov eax, dword ptr [esp+0x118]
        mov dword ptr [edx-0x4], eax
        mov eax, dword ptr [esp+0x11c]
        mov dword ptr [edx], eax
L00418b72:
        add ecx, 0x4
        add edx, 0xc
        cmp ecx, 0x10
        jl L00418b2b
L00418b7d:
        mov ecx, dword ptr [esi+0x8]
        xor edx, edx
        inc ebp
        add edi, 0x50
        mov dx, word ptr [ecx+0x176]
        cmp ebp, edx
        jl L00418ae5
L00418b95:
        mov edx, dword ptr [esp+0x16c]
        mov eax, dword ptr [esp+0x164]
        mov ecx, dword ptr [esp+0x168]
        mov dword ptr [esp+0x154], edx
        mov dword ptr [esp+0x160], edx
        mov dword ptr [esp+0x14c], eax
        mov dword ptr [esp+0x150], ecx
        mov dword ptr [esp+0x158], eax
        mov dword ptr [esp+0x15c], ecx
        lea edx, dword ptr [esp+0x170]
        mov ebx, 0x3
L00418be0:
        lea ecx, dword ptr [esp+0x158]
        mov edi, 0x3
L00418bec:
        fld dword ptr [ecx-0xc]
        fld dword ptr [edx]
        fcompp
        fnstsw ax
        test ah, 0x41
        jne L00418bff
        fld dword ptr [ecx-0xc]
        jmp L00418c01
L00418bff:
        fld dword ptr [edx]
L00418c01:
        fld dword ptr [edx]
        fxch st(1)
        fstp dword ptr [ecx-0xc]
        fld dword ptr [ecx]
        fxch st(1)
        fcompp
        fnstsw ax
        test ah, 0x1
        je L00418c19
        fld dword ptr [ecx]
        jmp L00418c1b
L00418c19:
        fld dword ptr [edx]
L00418c1b:
        fstp dword ptr [ecx]
        add edx, 0x4
        add ecx, 0x4
        dec edi
        jne L00418bec
        dec ebx
        jne L00418be0
        xor ecx, ecx
L00418c2b:
        fld dword ptr [esp+ecx+0xb0]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x41
        jne L00418c56
        fld dword ptr [esp+ecx+0x158]
        fadd dword ptr [esp+ecx+0xb0]
        fstp dword ptr [esp+ecx+0x158]
        jmp L00418c6b
L00418c56:
        fld dword ptr [esp+ecx+0x14c]
        fadd dword ptr [esp+ecx+0xb0]
        fstp dword ptr [esp+ecx+0x14c]
L00418c6b:
        add ecx, 0x4
        cmp ecx, 0xc
        jl L00418c2b
        mov eax, dword ptr [gDrivable_on_count]
        mov dword ptr [esp+0x94], 0x0
        test eax, eax
        jbe L00418e3f
        mov dword ptr [esp+0x20], offset gDrivable_on_list
L00418c93:
        mov eax, dword ptr [esp+0x20]
        lea ecx, dword ptr [esp+0x14c]
        mov ebx, dword ptr [eax]
        mov dword ptr [esp+0xbc], ebx
        lea edx, dword ptr [ebx+0xf4]
        call BoundsOverlapTest__finteray
        test eax, eax
        je L00418e17
        mov edi, dword ptr [ebx+0x20]
        add ebx, 0x8c
        lea ecx, dword ptr [esp+0xb0]
        push ebx
        lea edx, dword ptr [esp+0x138]
        push ecx
        push edx
        mov dword ptr [esp+0x20], edi
        call BrMatrix34TApplyV
        add esp, 0xc
        test edi, edi
        je L00418e17
L00418ce8:
        lea ebp, dword ptr [esi+0x166c]
        lea eax, dword ptr [esp+0x164]
        sub eax, ebp
        xor edi, edi
        mov dword ptr [esp+0x5c], eax
L00418cfd:
        mov eax, dword ptr [esp+0x5c]
        push ebx
        lea ecx, dword ptr [esp+0x118]
        lea edx, dword ptr [eax+ebp]
        call DrMatrix34ApplyLPInverse
        fld dword ptr [esp+0x134]
        fadd dword ptr [esp+0x114]
        lea ecx, dword ptr [esp+0xc0]
        lea edx, dword ptr [esp+0x40]
        push ecx
        mov ecx, dword ptr [esp+0x18]
        lea eax, dword ptr [esp+0x84]
        push edx
        fstp dword ptr [esp+0xe0]
        fld dword ptr [esp+0x140]
        fadd dword ptr [esp+0x120]
        push eax
        push ecx
        lea edx, dword ptr [esp+0xe8]
        lea ecx, dword ptr [esp+0x124]
        fstp dword ptr [esp+0xec]
        fld dword ptr [esp+0x14c]
        fadd dword ptr [esp+0x12c]
        fstp dword ptr [esp+0xf0]
        call ShapeRayCast
        fld dword ptr [esp+0x40]
        fcomp dword ptr [esp+edi+0x120]
        fnstsw ax
        test ah, 0x1
        je L00418df5
        fld dword ptr [esp+0xc0]
        fchs
        fstp dword ptr [esp+0xc0]
        fld dword ptr [esp+0xc4]
        mov edx, dword ptr [esp+0x40]
        lea eax, dword ptr [esp+0xc0]
        fchs
        fstp dword ptr [esp+0xc4]
        fld dword ptr [esp+0xc8]
        push ebx
        push eax
        fchs
        fstp dword ptr [esp+0xd0]
        push ebp
        mov dword ptr [esp+edi+0x12c], edx
        call BrMatrix34ApplyV
        mov ecx, dword ptr [esp+0xc8]
        add esp, 0xc
        mov dword ptr [esp+edi+0xf0], 0x0
        mov dword ptr [esp+edi+0x104], ecx
L00418df5:
        add edi, 0x4
        add ebp, 0xc
        cmp edi, 0x10
        jl L00418cfd
        mov edx, dword ptr [esp+0x14]
        mov eax, dword ptr [edx+0x34]
        test eax, eax
        mov dword ptr [esp+0x14], eax
        jne L00418ce8
L00418e17:
        mov eax, dword ptr [esp+0x94]
        mov edx, dword ptr [esp+0x20]
        mov ecx, dword ptr [gDrivable_on_count]
        inc eax
        add edx, 0x4
        cmp eax, ecx
        mov dword ptr [esp+0x94], eax
        mov dword ptr [esp+0x20], edx
        jb L00418c93
L00418e3f:
        mov eax, dword ptr [esi+0x8]
        xor ecx, ecx
        mov eax, dword ptr [eax+0x258]
        cmp eax, ecx
        je L00418e5c
        mov eax, dword ptr [eax+0xb0]
        cmp eax, ecx
        je L00418e5c
        mov dword ptr [esp+0x28], eax
L00418e5c:
        lea eax, dword ptr [esi+0x166c]
        mov dword ptr [esp+0x48], ecx
        mov dword ptr [esp+0x20], eax
        lea eax, dword ptr [esi+0x1274]
        lea ebx, dword ptr [esp+0x120]
        mov dword ptr [esp+0x14], eax
        mov dword ptr [esp+0x38], ecx
L00418e7f:
        fld dword ptr [ebx]
        mov ecx, dword ptr [esp+0x48]
        fmul dword ptr [esp+0x1c]
        lea eax, dword ptr [ecx*4]
        mov dword ptr [esp+0x44], eax
        mov ecx, dword ptr [esp+eax+0xf0]
        fld st(0)
        test ecx, ecx
        fstp dword ptr [esp+0x3c]
        fstp dword ptr [ebx]
        je L00418f0d
        mov eax, dword ptr [ecx]
        test eax, eax
        je L00418f0d
        mov eax, dword ptr [eax+0x4]
        test eax, eax
        je L00418f0d
        mov edx, dword ptr [esp+0x28]
        test edx, edx
        je L00418ec0
        mov eax, edx
        jmp L00418ec6
L00418ec0:
        movsx eax, byte ptr [eax]
        sub eax, 0x2f
L00418ec6:
        mov ebp, dword ptr [esp+0x14]
        test eax, eax
        mov dword ptr [ebp], eax
        jl L00418ed6
        cmp eax, 0xb
        jle L00418edd
L00418ed6:
        mov dword ptr [ebp], 0x0
L00418edd:
        mov eax, dword ptr [ecx]
        test eax, eax
        je L00418f17
        mov edx, dword ptr [eax+0x4]
        test edx, edx
        je L00418f17
        mov edi, edx
        or ecx, -0x1
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        cmp ecx, 0xb
        jne L00418f17
        cmp byte ptr [edx+0x5], 0x7c
        jne L00418f17
        mov dword ptr [ebp+0x458], 0x0
        jmp L00418f17
L00418f0d:
        mov edx, dword ptr [esp+0x14]
        mov dword ptr [edx], 0x0
L00418f17:
        mov ebp, dword ptr [esp+0x38]
        mov ecx, dword ptr [esp+0xe4]
        mov edx, dword ptr [esp+0x20]
        push ecx
        lea eax, dword ptr [esp+ebp+0x1cc]
        push edx
        mov dword ptr [esp+0x9c], eax
        add eax, -0x4
        push eax
        mov dword ptr [esp+0xc8], eax
        call BrMatrix34TApplyV
        mov eax, dword ptr [esp+0x20]
        add esp, 0xc
        mov eax, dword ptr [eax]
        lea eax, dword ptr [eax+eax*4]
        mov dword ptr [esp+0x5c], eax
        fld dword ptr [eax*8+gCurrent_race+0xf14]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x40
        jne L0041904a
        mov eax, dword ptr [esp+0x20]
        fld dword ptr [eax]
        fmul dword ptr [esp+0x3c]
        fld dword ptr [eax+0x8]
        fmul dword ptr [esp+0x3c]
        fstp dword ptr [esp+0xe0]
        fld dword ptr [esp+ebp+0x194]
        fadd st(0), st(1)
        fmul dword ptr [gFloat_005897b8]
        call _ftol
        cdq
        fstp st(0)
        fld dword ptr [esp+ebp+0x19c]
        xor eax, edx
        fadd dword ptr [esp+0xe0]
        sub eax, edx
        cdq
        xor eax, edx
        sub eax, edx
        and eax, 0x7ff
        xor eax, edx
        fmul dword ptr [gFloat_005897b8]
        mov edi, eax
        sub edi, edx
        call _ftol
        cdq
        xor eax, edx
        sub eax, edx
        cdq
        xor eax, edx
        sub eax, edx
        and eax, 0x7ff
        xor eax, edx
        sub eax, edx
        cmp edi, 0x400
        jle L00418fee
        mov ecx, 0x800
        sub ecx, edi
        mov edi, ecx
L00418fee:
        cmp eax, 0x400
        jle L00418ffe
        mov edx, 0x800
        sub edx, eax
        mov eax, edx
L00418ffe:
        lea ecx, dword ptr [edi+eax]
        cmp ecx, 0x400
        jle L00419012
        mov ecx, 0x800
        sub ecx, eax
        sub ecx, edi
L00419012:
        sub ecx, 0x190
        mov dword ptr [esp+0x40], ecx
        jns L00419026
        mov dword ptr [esp+0x40], 0x0
L00419026:
        fild dword ptr [esp+0x40]
        mov ecx, dword ptr [esp+0x5c]
        mov eax, dword ptr [esp+0x94]
        fmul dword ptr [ecx*8+gCurrent_race+0xf14]
        fmul dword ptr [gFloat_005897bc]
        fmul dword ptr [eax]
        fadd dword ptr [esp+0x3c]
        fstp dword ptr [ebx]
L0041904a:
        fld dword ptr [ebx]
        fcomp dword ptr [gFloat_005896f4]
        fnstsw ax
        test ah, 0x1
        jne L00419225
        mov eax, dword ptr [esp+0x48]
        fld dword ptr [ebx]
        mov ecx, eax
        xor eax, 0x2
        sar ecx, 0x1
        lea edi, dword ptr [esi+eax*4+0x132c]
        fld dword ptr [esi+ecx*4+0x1218]
        fld dword ptr [edi]
        fmul qword ptr [gDouble_00589728]
        fsubp st(1), st(0)
        fcompp
        fnstsw ax
        test ah, 0x1
        jne L00419225
        mov edx, dword ptr [esp+0xbc]
        mov eax, dword ptr [esp+0x94]
        mov ebp, dword ptr [esp+0x44]
        fld dword ptr [edx]
        fadd dword ptr [esi+0x1348]
        fld dword ptr [eax]
        fld dword ptr [eax+0x4]
        fld dword ptr [ebx]
        fxch st(3)
        fstp dword ptr [esi+0x1348]
        fxch st(1)
        fadd dword ptr [esi+0x134c]
        mov eax, dword ptr [esp+0xe8]
        lea edx, dword ptr [esp+ebp+0x80]
        inc eax
        mov dword ptr [esp+0xe8], eax
        fstp dword ptr [esi+0x134c]
        fadd dword ptr [esi+0x1350]
        fstp dword ptr [esi+0x1350]
        fld dword ptr [edi]
        fmul qword ptr [gDouble_00589628]
        fld dword ptr [esi+ecx*4+0x1218]
        fld dword ptr [esi+ecx*4+0x1200]
        fxch st(2)
        fsubp st(3), st(0)
        fld dword ptr [esi+ecx*4+0x1208]
        fxch st(3)
        fst dword ptr [esp+0x40]
        mov edi, dword ptr [esp+0x14]
        mov eax, dword ptr [esp+0x40]
        fld st(0)
        fsub dword ptr [edi-0x10]
        fxch st(2)
        fsub st(0), st(1)
        fld dword ptr [edi-0x10]
        fxch st(1)
        fmulp st(4), st(0)
        fxch st(2)
        fdiv dword ptr [esp+0x1f8]
        fxch st(4)
        mov dword ptr [ebx], eax
        fmulp st(4), st(0)
        fxch st(1)
        fcomp dword ptr [esi+ecx*4+0x1218]
        fxch st(2)
        fsubp st(1), st(0)
        fnstsw ax
        fstp dword ptr [esp+0x40]
        test ah, 0x40
        fstp st(0)
        fld dword ptr [esp+0x40]
        fstp dword ptr [edx]
        je L004191bc
        mov eax, dword ptr [esp+0x20]
        fld dword ptr [eax+0x4]
        fld dword ptr [eax+0x8]
        fld dword ptr [eax]
        fxch st(2)
        fmul dword ptr [esp+0x9c]
        fxch st(1)
        fmul dword ptr [esp+0xa0]
        fxch st(2)
        fmul dword ptr [esp+0x98]
        fxch st(2)
        faddp st(1), st(0)
        fxch st(1)
        faddp st(1), st(0)
        fcomp dword ptr [gFloat_005897c0]
        fnstsw ax
        test ah, 0x41
        jne L004191bc
        mov eax, dword ptr [esi+0x8]
        fld dword ptr [esp+0x40]
        fld dword ptr [eax+0x4]
        fmul dword ptr [gFloat_005897c4]
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x41
        jne L004191ba
        mov ecx, dword ptr [esi+ecx*4+0x1218]
        fstp dword ptr [edx]
        mov dword ptr [ebx], ecx
        jmp L004191bc
L004191ba:
        fstp st(0)
L004191bc:
        fld dword ptr [edx]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x1
        je L004191d1
        mov dword ptr [edx], 0x0
L004191d1:
        mov eax, dword ptr [esp+0x20]
        fld dword ptr [eax-0x440]
        fld dword ptr [eax-0x448]
        fsub dword ptr [esi+0x58]
        fxch st(1)
        fsub dword ptr [esi+0x60]
        fld dword ptr [edx]
        fld dword ptr [edx]
        fld dword ptr [esp+0x78]
        fxch st(2)
        fmulp st(4), st(0)
        fxch st(1)
        fadd dword ptr [edx]
        fxch st(1)
        fmulp st(2), st(0)
        fxch st(2)
        fadd dword ptr [esp+0xac]
        fxch st(1)
        fsubr dword ptr [esp+0xa4]
        fxch st(2)
        fstp dword ptr [esp+0x78]
        fstp dword ptr [esp+0xac]
        fstp dword ptr [esp+0xa4]
        jmp L0041924d
L00419225:
        mov eax, dword ptr [esp+0x48]
        mov edx, dword ptr [esp+0x44]
        mov edi, dword ptr [esp+0x14]
        mov ebp, dword ptr [esp+0x44]
        sar eax, 0x1
        lea edx, dword ptr [esp+edx+0x80]
        mov ecx, dword ptr [esi+eax*4+0x1218]
        mov dword ptr [edx], 0x0
        mov dword ptr [ebx], ecx
L0041924d:
        fld dword ptr [edi-0x10]
        mov eax, dword ptr [ebx]
        fsub dword ptr [ebx]
        mov dword ptr [edi-0x10], eax
        mov edi, dword ptr [esp+ebp+0x104]
        test edi, edi
        fstp dword ptr [esp+ebp+0x134]
        je L00419482
        fld dword ptr [edx]
        fcomp dword ptr [gFlyCarZero]
        mov dword ptr [esi+0x195c], edi
        mov ecx, dword ptr [edi+0x23c]
        fnstsw ax
        test ah, 0x40
        jne L00419482
        mov al, byte ptr [edi+0xec]
        test al, al
        je L004192b9
        test ecx, ecx
        je L004192b9
        cmp byte ptr [edi+0x238], 0x1
        jne L004192b9
        cmp dword ptr [ecx+0xc], 0x5
        jg L004192b9
        test dword ptr [ecx+0x100], 0x10000
        jne L00419482
L004192b9:
        fld dword ptr [edx]
        fmul qword ptr [gDouble_00589688]
        fld dword ptr [esp+0x1f8]
        mov byte ptr [edi+0xec], 0x0
        fld dword ptr [edi+0x4]
        fxch st(1)
        fmulp st(2), st(0)
        fxch st(1)
        fstp dword ptr [esp+0x10]
        fdivr dword ptr [esp+0x10]
        fmul dword ptr [esp+0x2c]
        fstp dword ptr [esp+0x64]
        fld dword ptr [edi+0x4]
        fdivr dword ptr [esp+0x10]
        fmul dword ptr [esp+0x30]
        fld dword ptr [esp+0x64]
        fxch st(1)
        fstp dword ptr [esp+0x68]
        fld dword ptr [edi+0x4]
        fdivr dword ptr [esp+0x10]
        fmul dword ptr [esp+0x34]
        fstp dword ptr [esp+0x6c]
        fadd dword ptr [edi+0x68]
        fstp dword ptr [edi+0x68]
        fld dword ptr [esp+0x68]
        fadd dword ptr [edi+0x6c]
        fstp dword ptr [edi+0x6c]
        fld dword ptr [esp+0x6c]
        fadd dword ptr [edi+0x70]
        fstp dword ptr [edi+0x70]
        cmp dword ptr [gNet_mode], 0x2
        jne L00419341
        mov ecx, dword ptr [gPHIL_last_physics_tick]
        mov edx, dword ptr [esi+0x8]
        add ecx, 0x28
        mov dword ptr [edx+0x49c], ecx
L00419341:
        mov eax, dword ptr [edi+0x19c]
        test ah, 0x8
        jne L00419482
        lea ebp, dword ptr [edi+0x8c]
        lea eax, dword ptr [edi+0x14]
        push ebp
        lea ecx, dword ptr [esp+0xd0]
        push eax
        push ecx
        call BrMatrix34ApplyP
        mov eax, dword ptr [esp+0x44]
        add esp, 0xc
        lea edx, dword ptr [esp+0x64]
        fld dword ptr [esp+eax+0x194]
        fld dword ptr [esp+eax+0x198]
        fld dword ptr [esp+eax+0x19c]
        fxch st(2)
        fmul qword ptr [gDouble_00589688]
        fxch st(1)
        fmul qword ptr [gDouble_00589688]
        fxch st(2)
        fmul qword ptr [gDouble_00589688]
        fld st(1)
        fsub dword ptr [esp+0xcc]
        fxch st(3)
        fst dword ptr [esp+0x68]
        fsub dword ptr [esp+0xd0]
        fxch st(1)
        fst dword ptr [esp+0x6c]
        fsub dword ptr [esp+0xd4]
        fxch st(3)
        fst dword ptr [esp+0xcc]
        fld dword ptr [esp+0xcc]
        fxch st(1)
        fmul dword ptr [esp+0x34]
        fxch st(2)
        fst dword ptr [esp+0xd0]
        fld dword ptr [esp+0xd0]
        fxch st(1)
        fmul dword ptr [esp+0x34]
        fxch st(5)
        fst dword ptr [esp+0xd4]
        fld dword ptr [esp+0xd4]
        fxch st(1)
        fmul dword ptr [esp+0x30]
        push ebp
        lea eax, dword ptr [esp+0xd0]
        push edx
        push eax
        fsubp st(6), st(0)
        fmul dword ptr [esp+0x38]
        fxch st(5)
        fstp dword ptr [esp+0x70]
        fxch st(2)
        fsubp st(4), st(0)
        fld dword ptr [esp+0x70]
        fmul dword ptr [esp+0x1c]
        fxch st(4)
        fst dword ptr [esp+0x74]
        fmul dword ptr [esp+0x1c]
        fxch st(4)
        fstp dword ptr [esp+0x70]
        fxch st(3)
        fstp dword ptr [esp+0x74]
        fxch st(2)
        fmul dword ptr [esp+0x3c]
        fxch st(2)
        fmul dword ptr [esp+0x38]
        fsubp st(2), st(0)
        fxch st(1)
        fstp st(1)
        fmul dword ptr [esp+0x1c]
        fstp dword ptr [esp+0x78]
        call BrMatrix34TApplyV
        add edi, 0x74
        add esp, 0xc
        lea eax, dword ptr [esp+0xcc]
        mov ecx, 0x3
L0041946e:
        fld dword ptr [eax]
        fdiv dword ptr [edi-0x6c]
        add eax, 0x4
        add edi, 0x4
        dec ecx
        fadd dword ptr [edi-0x4]
        fstp dword ptr [edi-0x4]
        jne L0041946e
L00419482:
        mov eax, dword ptr [esp+0x20]
        mov ecx, dword ptr [esp+0x48]
        mov edi, dword ptr [esp+0x14]
        add eax, 0xc
        mov dword ptr [esp+0x20], eax
        mov eax, dword ptr [esp+0x38]
        add eax, 0xc
        inc ecx
        add edi, 0x4
        add ebx, 0x4
        cmp eax, 0x30
        mov dword ptr [esp+0x48], ecx
        mov dword ptr [esp+0x38], eax
        mov dword ptr [esp+0x14], edi
        jl L00418e7f
        mov eax, dword ptr [esp+0x104]
        xor edi, edi
        cmp eax, edi
        je L00419531
        cmp eax, dword ptr [esp+0x108]
        jne L00419531
        cmp eax, dword ptr [esp+0x10c]
        jne L00419531
        cmp eax, dword ptr [esp+0x110]
        jne L00419531
        mov ecx, dword ptr [eax+0x23c]
        cmp ecx, edi
        je L00419531
        cmp byte ptr [eax+0x238], 0x1
        jne L00419531
        cmp dword ptr [ecx+0xc], 0x5
        jg L00419531
        mov eax, dword ptr [ecx+0x100]
        test eax, 0x10000
        je L00419531
        test eax, 0x40000
        je L00419531
        test al, al
        jne L00419531
        test ah, 0xff
        jne L00419531
        cmp dword ptr [ecx+0xf8], edi
        jne L00419531
        cmp dword ptr [gNet_mode], 0x3
        je L00419531
        and al, 0x1
        or al, 0x1
        mov dword ptr [ecx+0x100], eax
L00419531:
        mov ecx, dword ptr [esi+0x8]
        mov ebp, dword ptr [esp+0xe8]
        mov al, byte ptr [ecx+0xec]
        test al, al
        je L0041954d
        cmp ebp, edi
        je L004196a4
L0041954d:
        test al, al
        je L00419558
        xor edx, edx
        call SetCollisionInfoDoNothingChain
L00419558:
        cmp esi, edi
        je L0041bc81
        cmp dword ptr [esi+0xc], 0x5
        jle L0041bc81
        cmp dword ptr [esi+0x1c4], edi
        je L0041bc81
        fld dword ptr [esi+0x1348]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x40
        je L004195b3
        fld dword ptr [esi+0x134c]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x40
        je L004195b3
        fld dword ptr [esi+0x1350]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x40
        jne L0041bc81
L004195b3:
        fld dword ptr [esi+0x1348]
        fld dword ptr [esi+0x134c]
        fld dword ptr [esi+0x1350]
        fxch st(2)
        fst dword ptr [esp+0x14]
        fld st(1)
        fxch st(1)
        fmul dword ptr [esp+0x14]
        fxch st(1)
        fmul st(0), st(2)
        fxch st(3)
        fst dword ptr [esp+0x14]
        fmul dword ptr [esp+0x14]
        fxch st(3)
        faddp st(1), st(0)
        fxch st(2)
        faddp st(2), st(0)
        fxch st(1)
        fsqrt
        fstp st(1)
        fcom dword ptr [gFloat_005895e8]
        fnstsw ax
        test ah, 0x41
        jne L0041962a
        fdivr qword ptr [gZero]
        fld dword ptr [esi+0x1348]
        fld dword ptr [esi+0x134c]
        fld dword ptr [esi+0x1350]
        fxch st(2)
        fxch st(1)
        fxch st(1)
        fmul st(0), st(3)
        fxch st(1)
        fmul st(0), st(3)
        fxch st(2)
        fmul st(0), st(3)
        fxch st(1)
        fstp st(3)
        jmp L0041963e
L0041962a:
        fstp st(0)
        fld dword ptr [gOne]
        fld dword ptr [gFlyCarZero]
        fld dword ptr [gFlyCarZero]
L0041963e:
        mov ecx, dword ptr [esi+0x8]
        fld dword ptr [ecx+0x4]
        fmul dword ptr [gFlyCarAccelerationRate2]
        fchs
        fstp dword ptr [esp+0x1c]
        fxch st(1)
        fmul dword ptr [esp+0x1c]
        fld dword ptr [esp+0x78]
        fxch st(2)
        fmul dword ptr [esp+0x1c]
        fld dword ptr [esp+0x7c]
        fxch st(4)
        fmul dword ptr [esp+0x1c]
        fxch st(2)
        fstp dword ptr [esp+0xdc]
        fxch st(2)
        fadd dword ptr [esp+0xdc]
        fxch st(2)
        fstp dword ptr [esp+0xe0]
        fxch st(2)
        fadd dword ptr [esp+0xe0]
        fxch st(2)
        fadd dword ptr [esp+0x74]
        fxch st(1)
        fstp dword ptr [esp+0x78]
        fxch st(1)
        fstp dword ptr [esp+0x7c]
        fstp dword ptr [esp+0x74]
L004196a4:
        mov ebx, dword ptr [esp+0xec]
L004196ab:
        cmp esi, edi
        je L0041986d
        cmp dword ptr [esi+0xc], 0x7
        jl L0041986d
        fld dword ptr [esi+0x1254]
        fcomp dword ptr [esi+0x1258]
        fnstsw ax
        test ah, 0x41
        jne L004196dc
        mov edx, dword ptr [esi+0x1258]
        mov dword ptr [esi+0x1254], edx
L004196dc:
        fld dword ptr [esi+0x1254]
        fld dword ptr [esi+0x1258]
        fchs
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x1
        je L004196fd
        fstp dword ptr [esi+0x1254]
        jmp L004196ff
L004196fd:
        fstp st(0)
L004196ff:
        test dword ptr [esi+0x12d0], 0x830000
        jne L00419843
        mov eax, dword ptr [gUNK_0074cf98]
        test eax, eax
        jne L00419734
        mov eax, dword ptr [esi+0x12d4]
        test eax, eax
        jg L00419843
        mov eax, dword ptr [esi+0x12d8]
        test eax, eax
        jg L00419843
L00419734:
        fld dword ptr [esi+0x126c]
        fcomp dword ptr [esi+0x121c]
        fnstsw ax
        test ah, 0x1
        jne L0041975e
        fld dword ptr [esi+0x1270]
        fcomp dword ptr [esi+0x121c]
        fnstsw ax
        test ah, 0x1
        je L00419843
L0041975e:
        fld dword ptr [esi+0x122c]
        mov eax, dword ptr [esi+0x8]
        fsub dword ptr [esi+0x1244]
        fld dword ptr [eax+0x7c]
        fxch st(1)
        fdivr dword ptr [esp+0x1f8]
        fld dword ptr [esi+0x1350]
        fld dword ptr [eax+0x78]
        fxch st(1)
        fmulp st(3), st(0)
        fld dword ptr [eax+0x74]
        fxch st(1)
        fmul dword ptr [esi+0x134c]
        fxch st(1)
        fmul dword ptr [esi+0x1348]
        fxch st(1)
        faddp st(3), st(0)
        faddp st(2), st(0)
        fld dword ptr [esp+0x1f8]
        fmul dword ptr [esi+0x1254]
        fxch st(1)
        fmulp st(2), st(0)
        fchs
        fstp dword ptr [esp+0x1c]
        fchs
        fld dword ptr [esp+0x1c]
        fld st(1)
        fxch st(1)
        fabs
        fxch st(1)
        fabs
        fxch st(1)
        fst dword ptr [esp+0x5c]
        fxch st(1)
        fst dword ptr [esp+0x5c]
        fcompp
        fnstsw ax
        test ah, 0x1
        jne L004197ee
        fld st(0)
        fmul dword ptr [esp+0x1c]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x1
        je L004197f4
L004197ee:
        fstp st(0)
        fld dword ptr [esp+0x1c]
L004197f4:
        mov ecx, dword ptr [gKey_mapping+0xbc]
        mov eax, 0x8f
        cmp ecx, eax
        jl L0041980b
        cmp dword ptr [gKey_mapping+0xc0], eax
        jge L00419834
L0041980b:
        fld dword ptr [esi+0x1254]
        fadd st(0), st(1)
        fld st(0)
        fmul st(0), st(2)
        fcomp dword ptr [gFlyCarZero]
        fstp dword ptr [esi+0x1254]
        fnstsw ax
        test ah, 0x41
        jne L00419834
        mov dword ptr [esi+0x1254], 0x0
L00419834:
        fmul dword ptr [gFloat_005897c8]
        call _ftol
        mov edi, eax
        jmp L00419845
L00419843:
        xor edi, edi
L00419845:
        cmp dword ptr [esi+0xc], 0x8
        jne L0041986d
        fld dword ptr [esp+0x13c]
        fsub dword ptr [esp+0x140]
        fmul dword ptr [gFloat_005895d0]
        call _ftol
        mov ecx, edi
        sub ecx, eax
        call SetJoystickFFBSteeringForce
L0041986d:
        xor ecx, ecx
        cmp ebp, ecx
        je L0041b8e8
        lea eax, dword ptr [esi+0x1264]
        mov dword ptr [esp+0x20], ecx
        mov dword ptr [esp+0x3c], -0x1
        mov dword ptr [esp+0x40], ecx
        lea edx, dword ptr [esp+0x168]
        lea ebx, dword ptr [esp+0x198]
        mov dword ptr [esp+0x38], eax
        mov dword ptr [esp+0x1c], ecx
        mov dword ptr [esp+0x48], ecx
L004198a7:
        mov eax, dword ptr [esp+0x1c]
        mov eax, dword ptr [esp+eax+0xf0]
        test eax, eax
        mov dword ptr [esp+0x14], eax
        je L004199c8
        mov ecx, eax
        mov eax, dword ptr [ecx]
        test eax, eax
        je L004199c8
        mov ebp, dword ptr [eax+0x4]
        test ebp, ebp
        je L004199c8
        mov edi, ebp
        or ecx, -0x1
        xor eax, eax
        repne scasb
        not ecx
        dec ecx
        cmp ecx, 0xb
        jne L004199c8
        cmp byte ptr [ebp+0x5], 0x7c
        jne L004199c8
        mov ecx, dword ptr [esp+0x48]
        xor eax, eax
        test ecx, ecx
        jle L0041991b
        mov edi, dword ptr [esp+0x20]
        mov ebp, dword ptr [esp+0x14]
        lea ecx, dword ptr [esp+0x120]
L0041990d:
        cmp ebp, dword ptr [ecx]
        je L00419923
        inc eax
        add ecx, 0x4
        cmp eax, edi
        jl L0041990d
        jmp L00419923
L0041991b:
        mov edi, dword ptr [esp+0x20]
        mov ebp, dword ptr [esp+0x14]
L00419923:
        cmp eax, edi
        jne L004199c8
        mov eax, dword ptr [esp+0x38]
        mov ecx, dword ptr [esp+0x1c]
        fld dword ptr [eax]
        mov eax, dword ptr [esi+0x10]
        fld dword ptr [eax+0x38]
        fxch st(1)
        fchs
        fxch st(1)
        fmul st(0), st(1)
        fld dword ptr [ebx-0x4]
        fld dword ptr [esp+ecx+0x80]
        fxch st(2)
        fstp dword ptr [edx-0x4]
        fld dword ptr [eax+0x3c]
        fmul st(0), st(3)
        fxch st(2)
        fmul dword ptr [gFloat_005897cc]
        fxch st(2)
        fstp dword ptr [edx]
        fld dword ptr [eax+0x40]
        fmul st(0), st(3)
        fxch st(2)
        fstp st(3)
        fld st(2)
        fxch st(2)
        fstp dword ptr [edx+0x4]
        fadd dword ptr [edx-0x4]
        fxch st(1)
        fcomp dword ptr [esp+0x40]
        fld dword ptr [ebx+0x4]
        fld st(2)
        fxch st(2)
        fstp dword ptr [edx-0x4]
        fld dword ptr [edx]
        fadd dword ptr [ebx]
        fnstsw ax
        test ah, 0x41
        fstp dword ptr [edx]
        mov eax, dword ptr [esp+0x48]
        fadd dword ptr [edx+0x4]
        fxch st(1)
        fstp dword ptr [esp+eax+0x104]
        fstp dword ptr [edx+0x4]
        jne L004199b0
        fstp dword ptr [esp+0x40]
        mov dword ptr [esp+0x3c], edi
        jmp L004199b2
L004199b0:
        fstp st(0)
L004199b2:
        mov dword ptr [esp+eax+0x120], ebp
        inc edi
        add edx, 0xc
        add eax, 0x4
        mov dword ptr [esp+0x20], edi
        mov dword ptr [esp+0x48], eax
L004199c8:
        mov eax, dword ptr [esp+0x1c]
        mov ebp, dword ptr [esp+0x38]
        add eax, 0x4
        add ebx, 0xc
        add ebp, 0x4
        cmp eax, 0x10
        mov dword ptr [esp+0x38], ebp
        mov dword ptr [esp+0x1c], eax
        jl L004198a7
        mov eax, dword ptr [esp+0x3c]
        xor ebp, ebp
        cmp eax, ebp
        jl L00419ac6
        lea ecx, dword ptr [eax*4]
        lea eax, dword ptr [eax+eax*2]
        shl eax, 0x2
        lea edx, dword ptr [esp+ecx+0x104]
        mov edi, dword ptr [esi+0x10]
        fld dword ptr [esp+eax+0x164]
        lea ebp, dword ptr [esp+eax+0x164]
        lea ebx, dword ptr [esp+eax+0x168]
        fmul dword ptr [gFloat_005896d4]
        fld dword ptr [edx]
        fxch st(1)
        fstp dword ptr [ebp]
        fld dword ptr [ebx]
        fmul dword ptr [gFloat_005896d4]
        fxch st(1)
        fchs
        fxch st(1)
        fstp dword ptr [ebx]
        lea eax, dword ptr [esp+eax+0x16c]
        mov dword ptr [esp+0xbc], ecx
        mov dword ptr [esp+0x5c], eax
        mov eax, dword ptr [edx]
        mov dword ptr [esp+0x90], eax
        mov eax, dword ptr [esp+0x5c]
        mov ecx, dword ptr [esi+0x8]
        mov edx, dword ptr [esp+0xbc]
        fld dword ptr [eax]
        fmul dword ptr [gFloat_005896d4]
        mov edx, dword ptr [esp+edx+0x120]
        push 0x0
        lea ebx, dword ptr [esp+0xdc]
        push 0x0
        fstp dword ptr [eax]
        fld dword ptr [edi+0x38]
        fmul st(0), st(1)
        mov eax, dword ptr [esp+0x98]
        add ecx, 0x68
        push ebx
        push ecx
        fstp dword ptr [esp+0xe8]
        fld dword ptr [edi+0x3c]
        fmul st(0), st(1)
        mov ecx, dword ptr [esi+0x8]
        push ebp
        push eax
        fstp dword ptr [esp+0xf4]
        fld dword ptr [edi+0x40]
        fmul st(0), st(1)
        fstp dword ptr [esp+0xf8]
        fstp st(0)
        call SmashEnvironment
        fstp st(0)
        xor ebp, ebp
L00419ac6:
        mov edi, dword ptr [esp+0xe4]
        mov ecx, 0x1
        call FlushSmashQueue
        fld dword ptr [esi+0x1348]
        fld dword ptr [esi+0x134c]
        fld dword ptr [esi+0x1350]
        fxch st(2)
        fst dword ptr [esp+0x14]
        fld st(1)
        fxch st(1)
        fmul dword ptr [esp+0x14]
        fxch st(1)
        fmul st(0), st(2)
        fxch st(3)
        fst dword ptr [esp+0x14]
        fmul dword ptr [esp+0x14]
        fxch st(3)
        faddp st(1), st(0)
        fld dword ptr [esi+0x1348]
        fxch st(3)
        faddp st(1), st(0)
        mov eax, dword ptr [esi+0x8]
        fld dword ptr [eax+0x1a8]
        fxch st(1)
        fsqrt
        fst dword ptr [esp+0x5c]
        fdivr qword ptr [gZero]
        fst dword ptr [esp+0x5c]
        fstp dword ptr [esp+0x1c]
        fxch st(2)
        fmul dword ptr [esp+0x1c]
        fld dword ptr [eax+0x1ac]
        fld dword ptr [eax+0x1b0]
        fxch st(2)
        fstp dword ptr [esi+0x1348]
        fld dword ptr [esi+0x134c]
        fmul dword ptr [esp+0x1c]
        fxch st(4)
        fmul dword ptr [gFloat_005896b4]
        fxch st(4)
        fstp dword ptr [esi+0x134c]
        fld dword ptr [esi+0x1350]
        fmul dword ptr [esp+0x1c]
        fxch st(1)
        fmul dword ptr [gFloat_005896b4]
        fxch st(1)
        fst dword ptr [esp+0x40]
        fxch st(2)
        fmul dword ptr [gFloat_005896b4]
        fxch st(2)
        fstp dword ptr [esi+0x1350]
        fld dword ptr [edi+0x4]
        fxch st(4)
        fstp dword ptr [esp+0xb0]
        fld dword ptr [edi+0x1c]
        fxch st(1)
        fstp dword ptr [esp+0xb4]
        fld dword ptr [esi+0x134c]
        fxch st(2)
        fstp dword ptr [esp+0xb8]
        fxch st(3)
        fmul dword ptr [esi+0x1348]
        fxch st(3)
        fmul dword ptr [esp+0x40]
        cmp esi, ebp
        faddp st(3), st(0)
        fmul dword ptr [edi+0x10]
        faddp st(2), st(0)
        fxch st(1)
        fstp st(1)
        je L00419be8
        cmp dword ptr [esi+0xc], 0x5
        jle L00419be8
        cmp dword ptr [esi+0x1c4], ebp
        je L00419be8
        fstp st(0)
        fld dword ptr [gOne]
L00419be8:
        mov eax, dword ptr [esi+0x1274]
        lea ecx, dword ptr [eax+eax*4]
        fmul dword ptr [ecx*8+gCurrent_race+0xf10]
        fcom dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x41
        jne L00419e4b
        fld dword ptr [esp+0xb8]
        mov eax, dword ptr [esi+0x8]
        fabs
        fmul dword ptr [eax+0x4]
        fmul dword ptr [gFlyCarAccelerationRate2]
        fld dword ptr [eax+0x4]
        fmul dword ptr [gFlyCarAccelerationRate2]
        fxch st(1)
        fmul st(0), st(2)
        fxch st(1)
        fstp st(2)
        fdiv dword ptr [esi+0x12a4]
        fst dword ptr [esp+0x10]
        fcomp st(1)
        fnstsw ax
        test ah, 0x41
        jne L00419c48
        fstp dword ptr [esp+0x10]
        jmp L00419c4a
L00419c48:
        fstp st(0)
L00419c4a:
        cmp dword ptr [esi+0x12e8], 0x4
        jne L00419dc1
        fld dword ptr [esi+0x126c]
        fcomp dword ptr [esi+0x121c]
        fnstsw ax
        test ah, 0x40
        je L00419dc1
        fld dword ptr [esi+0x1270]
        fcomp dword ptr [esi+0x121c]
        fnstsw ax
        test ah, 0x40
        je L00419dc1
        fld dword ptr [edi+0x18]
        fmul dword ptr [esi+0x1244]
        fstp dword ptr [esp+0x64]
        fld dword ptr [edi+0x1c]
        fmul dword ptr [esi+0x1244]
        fstp dword ptr [esp+0x68]
        fld dword ptr [edi+0x20]
        fmul dword ptr [esi+0x1244]
        fld dword ptr [esi+0x122c]
        fsub dword ptr [esi+0x1244]
        fxch st(1)
        fstp dword ptr [esp+0x6c]
        fld dword ptr [edi+0x24]
        fadd dword ptr [esp+0x64]
        fld dword ptr [esp+0x30]
        fld dword ptr [esp+0x34]
        fld dword ptr [esp+0x2c]
        fxch st(3)
        fstp dword ptr [esp+0x64]
        fld dword ptr [edi+0x28]
        fadd dword ptr [esp+0x68]
        fxch st(2)
        fmul st(0), st(4)
        fld dword ptr [esp+0x64]
        fxch st(2)
        fmul st(0), st(5)
        fxch st(3)
        fstp dword ptr [esp+0x68]
        fld dword ptr [edi+0x2c]
        fadd dword ptr [esp+0x6c]
        fxch st(4)
        fmul st(0), st(5)
        fld dword ptr [esp+0x68]
        fxch st(5)
        fst dword ptr [esp+0x6c]
        fxch st(1)
        fst dword ptr [esp+0x2c]
        fxch st(2)
        fst dword ptr [esp+0x30]
        fxch st(4)
        fst dword ptr [esp+0x34]
        fxch st(3)
        fmul dword ptr [gFloat_005896d4]
        fstp dword ptr [esp+0x134]
        fxch st(1)
        fmul dword ptr [gFloat_005896d4]
        fxch st(4)
        fmul dword ptr [gFloat_005896d4]
        fxch st(1)
        fmul dword ptr [gFloat_005896d4]
        fxch st(3)
        fmul dword ptr [gFloat_005896d4]
        fxch st(2)
        fmul dword ptr [gFloat_005896d4]
        fxch st(1)
        lea edx, dword ptr [esp+0x5c]
        push ebp
        fstp dword ptr [esp+0x13c]
        fxch st(2)
        fstp dword ptr [esp+0x140]
        fxch st(2)
        fstp dword ptr [esp+0xdc]
        fxch st(1)
        fstp dword ptr [esp+0xe0]
        lea eax, dword ptr [esp+0x50]
        push edx
        mov edx, dword ptr [gTrack_actor]
        lea ecx, dword ptr [esp+0x1cc]
        fstp dword ptr [esp+0xe8]
        push eax
        push ecx
        push edx
        lea edx, dword ptr [esp+0xec]
        lea ecx, dword ptr [esp+0x148]
        fstp st(0)
        call ActorFindFace
        fld dword ptr [esp+0x4c]
        fcomp dword ptr [gOne]
        fnstsw ax
        test ah, 0x41
        jne L00419df5
        mov dword ptr [esi+0x12a8], 0x1
        jmp L00419df5
L00419dc1:
        cmp dword ptr [esi+0x12a8], ebp
        je L00419e3d
        fld dword ptr [esi+0x126c]
        fcomp dword ptr [esi+0x121c]
        fnstsw ax
        test ah, 0x1
        jne L00419def
        fld dword ptr [esi+0x1270]
        fcomp dword ptr [esi+0x121c]
        fnstsw ax
        test ah, 0x1
        je L00419df5
L00419def:
        mov dword ptr [esi+0x12a8], ebp
L00419df5:
        cmp dword ptr [esi+0x12a8], ebp
        je L00419e3d
        fld dword ptr [esi+0x1244]
        fld dword ptr [esi+0x1244]
        fsub dword ptr [esi+0x60]
        fxch st(1)
        fsub dword ptr [esi+0x122c]
        fld dword ptr [esi+0x122c]
        fxch st(1)
        fdivp st(2), st(0)
        fsub dword ptr [esi+0x60]
        fxch st(1)
        fmul dword ptr [esp+0x10]
        fstp dword ptr [esp+0x10]
        fmul dword ptr [esp+0x10]
        fadd dword ptr [esp+0xa4]
        fstp dword ptr [esp+0xa4]
L00419e3d:
        fld dword ptr [esp+0x78]
        fsub dword ptr [esp+0x10]
        fstp dword ptr [esp+0x78]
        jmp L00419e4d
L00419e4b:
        fstp st(0)
L00419e4d:
        fld dword ptr [esi+0x1348]
        fld dword ptr [esi+0x1350]
        fld dword ptr [esi+0x134c]
        fxch st(2)
        fmul dword ptr [esp+0xb0]
        fxch st(1)
        fmul dword ptr [esp+0xb8]
        fxch st(2)
        fmul dword ptr [esp+0xb4]
        fxch st(2)
        faddp st(1), st(0)
        fld dword ptr [esi+0x1350]
        fxch st(2)
        faddp st(1), st(0)
        fld dword ptr [esp+0xb8]
        fld dword ptr [esi+0x1348]
        fxch st(2)
        fstp dword ptr [esp+0x1c]
        fxch st(2)
        fmul dword ptr [esp+0x1c]
        fld dword ptr [esi+0x134c]
        fxch st(3)
        fsub st(0), st(1)
        fxch st(2)
        fmul dword ptr [esp+0x1c]
        fxch st(3)
        fmul dword ptr [esp+0x1c]
        fxch st(2)
        fst dword ptr [esp+0xa0]
        fcomp dword ptr [gFlyCarZero]
        fld dword ptr [esp+0xb0]
        fld dword ptr [esp+0xb4]
        fxch st(4)
        fstp dword ptr [esp+0x98]
        fsub dword ptr [esp+0x98]
        fxch st(2)
        fstp dword ptr [esp+0x9c]
        fxch st(2)
        fsub dword ptr [esp+0x9c]
        fxch st(1)
        fstp dword ptr [esp+0x98]
        fnstsw ax
        fstp dword ptr [esp+0x9c]
        test ah, 0x1
        fstp st(0)
        mov dword ptr [esp+0x24], 0x3f800000
        jne L00419f1f
        mov dword ptr [esp+0x24], -0x40800000
L00419f1f:
        fld dword ptr [esp+0x9c]
        fld dword ptr [esp+0x98]
        fmul dword ptr [esp+0x98]
        fld dword ptr [esi+0x1348]
        fxch st(2)
        fmul dword ptr [esp+0x9c]
        fld dword ptr [esp+0xa0]
        fxch st(1)
        faddp st(2), st(0)
        fld dword ptr [esi+0x134c]
        fxch st(1)
        fmul dword ptr [esp+0xa0]
        mov ecx, dword ptr [esi+0x8]
        faddp st(2), st(0)
        fld dword ptr [esi+0x1254]
        fxch st(2)
        fsqrt
        fxch st(3)
        fchs
        fxch st(2)
        fmulp st(3), st(0)
        fld dword ptr [ecx+0x78]
        fxch st(3)
        fstp dword ptr [esp+0x18]
        fld st(0)
        fld st(2)
        fxch st(1)
        fmul st(0), st(2)
        fld dword ptr [esi+0x134c]
        fld dword ptr [esp+0x24]
        fmul dword ptr [esp+0x18]
        fxch st(3)
        fmul st(0), st(5)
        faddp st(2), st(0)
        fmulp st(5), st(0)
        fsqrt
        fld dword ptr [ecx+0x74]
        fmul dword ptr [esi+0x1348]
        faddp st(5), st(0)
        fld dword ptr [ecx+0x7c]
        fmul dword ptr [esi+0x1350]
        faddp st(5), st(0)
        fst dword ptr [esp+0x5c]
        fst dword ptr [esp+0x40]
        fcomp dword ptr [gFloat_005895e8]
        fxch st(3)
        fsubp st(3), st(0)
        fxch st(2)
        fnstsw ax
        fstp dword ptr [esp+0x18]
        test ah, 0x41
        jne L0041a005
        fld dword ptr [esp+0x40]
        fdivr qword ptr [gZero]
        mov dword ptr [esp+0xc8], 0x0
        fld st(0)
        fmul st(0), st(3)
        fxch st(1)
        fmul st(0), st(2)
        fxch st(1)
        fstp dword ptr [esp+0xc0]
        fstp dword ptr [esp+0xc4]
        fstp st(0)
        fstp st(0)
        jmp L0041a02a
L0041a005:
        fstp st(0)
        fstp st(0)
        mov dword ptr [esp+0xc0], 0x3f800000
        mov dword ptr [esp+0xc4], 0x0
        mov dword ptr [esp+0xc8], 0x0
L0041a02a:
        fld dword ptr [ecx+0xc]
        fld dword ptr [esi+0x134c]
        fld dword ptr [esi+0x1350]
        fxch st(2)
        fmul dword ptr [gFloat_005897d0]
        fxch st(1)
        fchs
        fld st(2)
        fmul st(0), st(3)
        fld st(1)
        fmul st(0), st(2)
        fxch st(3)
        fst dword ptr [esp+0x40]
        fdiv dword ptr [esp+0x1f8]
        fxch st(3)
        faddp st(1), st(0)
        fld dword ptr [esi+0x1244]
        fsub dword ptr [esi+0x122c]
        fxch st(1)
        fsqrt
        fxch st(3)
        fmul dword ptr [esp+0x18]
        fxch st(3)
        fst dword ptr [esp+0x5c]
        fxch st(1)
        fdivp st(3), st(0)
        fcom dword ptr [gFloat_005895e8]
        fxch st(2)
        fst dword ptr [esp+0x44]
        fchs
        fstp dword ptr [esp+0x38]
        fnstsw ax
        test ah, 0x41
        fxch st(1)
        jne L0041a0bf
        fdivr qword ptr [gZero]
        mov dword ptr [esp+0x50], 0x0
        fld st(0)
        fmul st(0), st(3)
        fxch st(1)
        fmul st(0), st(2)
        fxch st(1)
        fstp dword ptr [esp+0x54]
        fstp dword ptr [esp+0x58]
        fstp st(0)
        fstp st(0)
        jmp L0041a0dd
L0041a0bf:
        fstp st(0)
        fstp st(0)
        fstp st(0)
        mov dword ptr [esp+0x50], 0x3f800000
        mov dword ptr [esp+0x54], 0x0
        mov dword ptr [esp+0x58], 0x0
L0041a0dd:
        fld dword ptr [esp+0xc4]
        fld dword ptr [esp+0xc0]
        fmul dword ptr [esp+0x98]
        fld dword ptr [esp+0xc8]
        fxch st(2)
        fmul dword ptr [esp+0x9c]
        fld dword ptr [esp+0x98]
        fld dword ptr [esp+0x9c]
        fxch st(4)
        fmul dword ptr [esp+0xa0]
        fxch st(2)
        faddp st(3), st(0)
        fld dword ptr [esi+0x1254]
        fxch st(2)
        faddp st(3), st(0)
        fxch st(1)
        fabs
        fxch st(2)
        fst dword ptr [esp+0xbc]
        fxch st(2)
        fld st(2)
        fabs
        fst dword ptr [esp+0x5c]
        fstp dword ptr [esp+0x4c]
        fxch st(1)
        fmul dword ptr [esp+0x50]
        fld dword ptr [esp+0xa0]
        fxch st(4)
        fmul dword ptr [esp+0x54]
        fld dword ptr [esi+0x122c]
        fxch st(1)
        faddp st(2), st(0)
        fxch st(4)
        fmul dword ptr [esp+0x58]
        fxch st(4)
        fsub dword ptr [esi+0x60]
        fld dword ptr [esi+0x1254]
        fxch st(5)
        faddp st(2), st(0)
        fxch st(4)
        fcomp dword ptr [gFlyCarZero]
        fxch st(3)
        mov eax, dword ptr [esi+0x12b8]
        fmulp st(3), st(0)
        fxch st(2)
        mov dword ptr [esp+0x3c], eax
        fnstsw ax
        fmulp st(2), st(0)
        fxch st(1)
        fxch st(1)
        test ah, 0x41
        jne L0041a19f
        fadd st(0), st(1)
        fxch st(1)
        jmp L0041a1a3
L0041a19f:
        fsub st(0), st(1)
        fxch st(1)
L0041a1a3:
        fstp st(0)
        fld dword ptr [ecx+0x4]
        fdiv dword ptr [esp+0x1f8]
        fld dword ptr [esi+0x1298]
        fdiv dword ptr [esi+0x12a0]
        fld dword ptr [esp+0x78]
        fld dword ptr [esp+0x74]
        fmul dword ptr [esp+0xc0]
        fld dword ptr [esp+0x7c]
        fxch st(4)
        fmulp st(5), st(0)
        fxch st(4)
        fchs
        fxch st(1)
        fmul dword ptr [esp+0xc4]
        faddp st(4), st(0)
        fxch st(2)
        fmul dword ptr [esp+0xc8]
        fld dword ptr [gOne]
        fxch st(1)
        faddp st(4), st(0)
        fsub dword ptr [esp+0x70]
        fld dword ptr [esp+0x44]
        fxch st(4)
        fsubp st(3), st(0)
        fld dword ptr [esp+0x70]
        fxch st(3)
        fxch st(4)
        fxch st(3)
        fxch st(1)
        fdivr st(0), st(4)
        fxch st(2)
        fadd dword ptr [esi+0x1294]
        fxch st(2)
        fstp dword ptr [esp+0x10]
        fxch st(2)
        fadd dword ptr [esp+0x10]
        fxch st(2)
        fchs
        fmul dword ptr [esp+0x10]
        fxch st(2)
        fstp dword ptr [esp+0x44]
        fld dword ptr [esi+0x122c]
        fxch st(2)
        fadd dword ptr [esp+0x38]
        fld dword ptr [esi+0x1244]
        fsubp st(3), st(0)
        fstp dword ptr [esp+0x38]
        fxch st(1)
        fmul dword ptr [esp+0x44]
        fld dword ptr [esp+0xb0]
        fmul dword ptr [esp+0x50]
        fxch st(1)
        fmul dword ptr [esi+0x1254]
        fxch st(1)
        fxch st(2)
        fxch st(1)
        fld dword ptr [esp+0xb4]
        fmul dword ptr [esp+0x54]
        fxch st(1)
        fstp dword ptr [esp+0x48]
        faddp st(2), st(0)
        fld dword ptr [esp+0xb8]
        fmul dword ptr [esp+0x58]
        fld dword ptr [ecx+0x4]
        fld dword ptr [esi+0x1294]
        fxch st(2)
        faddp st(4), st(0)
        fld dword ptr [esp+0x74]
        fxch st(1)
        fmulp st(4), st(0)
        mov edi, dword ptr [esi+0x614]
        mov ecx, dword ptr [esi+0x5e8]
        fmul dword ptr [esp+0x50]
        fld dword ptr [esp+0x78]
        fxch st(4)
        fdiv dword ptr [esp+0x1f8]
        fxch st(4)
        lea eax, dword ptr [ecx+edi]
        cdq
        sub eax, edx
        sar eax, 0x1
        cmp eax, 0x14
        fmul dword ptr [esp+0x54]
        faddp st(1), st(0)
        fld dword ptr [esp+0x7c]
        fmul dword ptr [esp+0x58]
        faddp st(1), st(0)
        faddp st(3), st(0)
        fmul dword ptr [esi+0x12c0]
        fxch st(2)
        fstp dword ptr [esp+0x20]
        fdivp st(1), st(0)
        fstp st(1)
        fld dword ptr [esi+0x12c0]
        fsub st(0), st(1)
        fstp dword ptr [esp+0x1c]
        jle L0041a313
        add eax, -0x14
        mov dword ptr [esp+0x5c], eax
        fild dword ptr [esp+0x5c]
        fmul dword ptr [gFloat_005897d4]
        fsubr dword ptr [gOne]
        fld st(0)
        fmul st(0), st(1)
        fmulp st(2), st(0)
        fstp st(0)
L0041a313:
        mov eax, dword ptr [esi+0x5bc]
        mov edx, dword ptr [esi+0x590]
        add eax, edx
        cdq
        sub eax, edx
        sar eax, 0x1
        cmp eax, 0x14
        jle L0041a350
        add eax, -0x14
        mov dword ptr [esp+0x5c], eax
        fild dword ptr [esp+0x5c]
        fmul dword ptr [gFloat_005897d4]
        fsubr dword ptr [gOne]
        fld st(0)
        fmul st(0), st(1)
        fmul dword ptr [esp+0x1c]
        fstp dword ptr [esp+0x1c]
        fstp st(0)
L0041a350:
        fld dword ptr [esp+0x80]
        fadd dword ptr [esp+0x84]
        fld dword ptr [esi+0x12cc]
        fld dword ptr [esi+0x122c]
        fsub dword ptr [esi+0x1244]
        fxch st(1)
        fmulp st(2), st(0)
        fxch st(1)
        fadd st(0), st(2)
        fxch st(1)
        fstp st(2)
        fld st(1)
        fmul st(0), st(2)
        fmul dword ptr [esi+0x1254]
        fld dword ptr [esp+0x88]
        fadd dword ptr [esp+0x8c]
        fxch st(1)
        fmul dword ptr [esi+0x1254]
        fxch st(1)
        fxch st(2)
        fxch st(1)
        fld dword ptr [esi+0x12c8]
        fxch st(1)
        fsub dword ptr [gFloat_00589668]
        fsqrt
        fxch st(1)
        fmulp st(3), st(0)
        fst dword ptr [esp+0x5c]
        fxch st(2)
        fadd dword ptr [esp+0x1c]
        fxch st(2)
        fstp st(3)
        fstp dword ptr [esp+0x4c]
        fst dword ptr [esp+0x94]
        fdiv st(0), st(1)
        fstp dword ptr [esp+0x14]
        fstp st(0)
        fld dword ptr [esp+0x14]
        fadd dword ptr [esp+0x4c]
        fld dword ptr [esp+0x20]
        fabs
        fxch st(1)
        fst dword ptr [esp+0x70]
        fabs
        fxch st(1)
        fxch st(1)
        fcompp
        fnstsw ax
        test ah, 0x41
        jne L0041a424
        fld dword ptr [esp+0x20]
        fdiv dword ptr [esp+0x70]
        fld dword ptr [esp+0x4c]
        fld dword ptr [esp+0x14]
        fxch st(2)
        fabs
        fxch st(1)
        fmul st(0), st(1)
        fxch st(2)
        fmul st(0), st(1)
        fxch st(2)
        fstp dword ptr [esp+0x4c]
        fxch st(1)
        fstp dword ptr [esp+0x14]
        fstp st(0)
L0041a424:
        fld dword ptr [esp+0x94]
        fadd dword ptr [esp+0x4c]
        fmul dword ptr [esp+0x20]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x1
        je L0041a454
        fld dword ptr [esp+0x4c]
        fchs
        fstp dword ptr [esp+0x4c]
        fld dword ptr [esp+0x14]
        fchs
        fstp dword ptr [esp+0x14]
L0041a454:
        fld dword ptr [esp+0x14]
        fadd dword ptr [esp+0x4c]
        fld dword ptr [esp+0x3c]
        fsub dword ptr [esp+0x4c]
        fxch st(1)
        fsubr dword ptr [esp+0x20]
        test dword ptr [esi+0x12d0], 0x100000
        fstp dword ptr [esp+0x20]
        je L0041a48e
        cmp ecx, 0x3c
        jge L0041a48e
        cmp edi, 0x3c
        jge L0041a48e
        fsub dword ptr [esp+0x20]
        mov dword ptr [esi+0x135c], ebp
L0041a48e:
        fld dword ptr [esi+0x12a0]
        fdivr st(0), st(1)
        lea ecx, dword ptr [esp+0x100]
        lea edx, dword ptr [esp+0x130]
        push ecx
        lea eax, dword ptr [esp+0x14c]
        push edx
        push eax
        lea edx, dword ptr [esp+0x150]
        mov ecx, esi
        fstp dword ptr [esp+0x48]
        fstp st(0)
        fld dword ptr [esp+0x44]
        fld dword ptr [esp+0x48]
        fmul dword ptr [esp+0x48]
        fxch st(1)
        fmul dword ptr [esp+0x44]
        fxch st(1)
        fst dword ptr [esp+0xa0]
        fxch st(1)
        fstp dword ptr [esp+0x9c]
        fadd dword ptr [esp+0x9c]
        fsqrt
        fmul dword ptr [gFloat_00589650]
        fstp dword ptr [esp+0x34]
        call GetOilFrictionFactors
        lea ebx, dword ptr [esi+0x16cc]
        xor edi, edi
L0041a501:
        fld dword ptr [ebx]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x40
        jne L0041a51f
        push edi
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041a51f:
        inc edi
        add ebx, 0x4
        cmp edi, 0x4
        jl L0041a501
        cmp esi, ebp
        je L0041a53e
        cmp dword ptr [esi+0xc], 0x5
        jle L0041a53e
        mov ecx, dword ptr [esi+0x4d0]
        mov dword ptr [esp+0x1c], ecx
        jmp L0041a546
L0041a53e:
        mov dword ptr [esp+0x1c], 0x3f800000
L0041a546:
        fld dword ptr [esi+0x122c]
        fsub dword ptr [esi+0x60]
        fld dword ptr [esi+0x1228]
        fld dword ptr [esi+0x1224]
        fsub dword ptr [esi+0x58]
        fxch st(1)
        fsub dword ptr [esi+0x5c]
        fxch st(2)
        fstp dword ptr [esp+0x5c]
        mov ecx, dword ptr [esi+0x8]
        mov edx, dword ptr [esp+0x5c]
        fstp dword ptr [esp+0xcc]
        mov dword ptr [esp+0xd4], edx
        cmp esi, ebp
        fstp dword ptr [esp+0xd0]
        fld dword ptr [ecx+0x7c]
        fld dword ptr [ecx+0x78]
        fmul dword ptr [esp+0xd4]
        fxch st(1)
        fmul dword ptr [esp+0xd0]
        mov ebx, 0x7
        fsubp st(1), st(0)
        fld dword ptr [esp+0xb0]
        fld dword ptr [esp+0xb4]
        fxch st(2)
        fstp dword ptr [esp+0x64]
        fld dword ptr [ecx+0x74]
        fld dword ptr [ecx+0x7c]
        fmul dword ptr [esp+0xcc]
        fxch st(1)
        fmul dword ptr [esp+0xd4]
        fld dword ptr [esp+0xb8]
        fxch st(1)
        fsubp st(2), st(0)
        fxch st(2)
        fadd dword ptr [esp+0x64]
        fxch st(1)
        fstp dword ptr [esp+0x68]
        fld dword ptr [ecx+0x78]
        fld dword ptr [ecx+0x74]
        fmul dword ptr [esp+0xd0]
        fxch st(1)
        fmul dword ptr [esp+0xcc]
        fxch st(4)
        fadd dword ptr [esp+0x68]
        fxch st(4)
        fsubp st(1), st(0)
        fxch st(1)
        fstp dword ptr [esp+0x64]
        fxch st(2)
        fstp dword ptr [esp+0x68]
        fadd st(0), st(1)
        fstp dword ptr [esp+0x6c]
        fstp st(0)
        je L0041a6da
        cmp dword ptr [esi+0xc], ebx
        jl L0041a6da
        mov edx, dword ptr [esi+0x12d0]
        mov edi, 0x8000
        test edx, 0x10000
        jne L0041a643
        cmp dword ptr [esi+0x12d4], edi
        jle L0041a678
L0041a643:
        fld dword ptr [esi+0x1254]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x41
        jne L0041a678
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041a678
        fld dword ptr [esp+0x64]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x41
        je L0041a6bd
L0041a678:
        test edx, 0x20000
        jne L0041a688
        cmp dword ptr [esi+0x12d8], edi
        jle L0041a6da
L0041a688:
        fld dword ptr [esi+0x1254]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x1
        je L0041a6da
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x1
        je L0041a6da
        fld dword ptr [esp+0x64]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x1
        je L0041a6da
L0041a6bd:
        fld dword ptr [esp+0x24]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x41
        jne L0041a6da
        mov eax, dword ptr [esi+0x1294]
        mov dword ptr [esp+0x10], eax
        jmp L0041a71f
L0041a6da:
        fld dword ptr [esp+0x64]
        fabs
        fmul dword ptr [gFloat_005897d8]
        fld dword ptr [esi+0x129c]
        fxch st(1)
        fst dword ptr [esp+0x4c]
        fcomp dword ptr [gOne]
        fnstsw ax
        test ah, 0x41
        jne L0041a707
        mov dword ptr [esp+0x4c], 0x3f800000
L0041a707:
        fld dword ptr [esi+0x129c]
        fsub dword ptr [esi+0x1294]
        fmul dword ptr [esp+0x4c]
        fadd st(0), st(1)
        fstp dword ptr [esp+0x10]
        fstp st(0)
L0041a71f:
        fld dword ptr [esp+0x80]
        fld dword ptr [esp+0x84]
        fsqrt
        mov edx, dword ptr [esi+0x1278]
        mov eax, dword ptr [esi+0x1274]
        lea edx, dword ptr [edx+edx*4]
        lea eax, dword ptr [eax+eax*4]
        fxch st(1)
        fsqrt
        fld dword ptr [esp+0x100]
        fxch st(1)
        fst dword ptr [esp+0x70]
        fld dword ptr [esp+0x130]
        fxch st(2)
        fmul dword ptr [esp+0x1c]
        fxch st(2)
        fmul dword ptr [esp+0x1c]
        fxch st(3)
        fmul dword ptr [esp+0x10]
        fxch st(1)
        fmul dword ptr [esp+0x10]
        fxch st(2)
        fmulp st(1), st(0)
        fxch st(2)
        fmulp st(1), st(0)
        fxch st(1)
        fmul dword ptr [edx*8+gCurrent_race+0xf0c]
        fxch st(1)
        fmul dword ptr [eax*8+gCurrent_race+0xf0c]
        fld dword ptr [esp+0x130]
        fxch st(2)
        fst dword ptr [esp+0x18]
        fxch st(2)
        fcomp dword ptr [gOne]
        fstp dword ptr [esp+0x24]
        fadd dword ptr [esp+0x24]
        fnstsw ax
        test ah, 0x40
        fst dword ptr [esp+0x20]
        fstp dword ptr [esi+0x1358]
        je L0041a945
        fld dword ptr [esp+0x100]
        fcomp dword ptr [gOne]
        fnstsw ax
        test ah, 0x40
        je L0041a945
        cmp dword ptr [esi+0x12c4], ebp
        je L0041a945
        fld dword ptr [esp+0x28]
        fadd st(0), st(0)
        fcomp dword ptr [esp+0x20]
        fnstsw ax
        test ah, 0x41
        jne L0041a945
        fld dword ptr [esi+0x12b8]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x41
        jne L0041a945
        cmp esi, ebp
        je L0041a839
        cmp dword ptr [esi+0xc], ebx
        jl L0041a839
        fld dword ptr [esi+0x1344]
        fcomp dword ptr [gF1000]
        fnstsw ax
        test ah, 0x41
        jne L0041a945
        cmp dword ptr [esi+0x135c], ebp
        jle L0041a945
L0041a839:
        fld dword ptr [esp+0x28]
        fmul dword ptr [esp+0x28]
        fld dword ptr [esp+0x94]
        mov eax, dword ptr [esp+0x3c]
        fld st(1)
        fmul dword ptr [gFloat_005897dc]
        fxch st(1)
        mov dword ptr [esp+0x4c], eax
        fcompp
        fnstsw ax
        test ah, 0x41
        jne L0041a86d
        fstp st(0)
        fld dword ptr [gFlyCarZero]
        jmp L0041a87c
L0041a86d:
        fmul dword ptr [gFloat_005897dc]
        fsub dword ptr [esp+0x94]
        fsqrt
L0041a87c:
        fcom dword ptr [esp+0x20]
        fnstsw ax
        test ah, 0x1
        je L0041a8fd
        fld dword ptr [esp+0x3c]
        fcomp dword ptr [gFlyCarZero]
        mov dword ptr [esp+0x70], -0x1
        fnstsw ax
        test ah, 0x1
        jne L0041a8a8
        mov dword ptr [esp+0x70], 0x1
L0041a8a8:
        fld dword ptr [esp+0x20]
        fmul dword ptr [gFloat_005897e0]
        fld st(1)
        fmul st(0), st(2)
        fxch st(1)
        fstp st(2)
        fld st(1)
        fmul st(0), st(2)
        fild dword ptr [esp+0x70]
        fxch st(2)
        fsubp st(1), st(0)
        fld dword ptr [esp+0x3c]
        fabs
        fxch st(1)
        fsqrt
        fst dword ptr [esp+0x70]
        fxch st(2)
        fmulp st(2), st(0)
        fst dword ptr [esp+0x70]
        fxch st(1)
        fsubr dword ptr [esp+0x3c]
        fstp st(2)
        fld st(1)
        fabs
        fst dword ptr [esp+0x70]
        fxch st(1)
        fcompp
        fnstsw ax
        test ah, 0x41
        jne L0041a91b
        fstp dword ptr [esp+0x4c]
        jmp L0041a91d
L0041a8fd:
        fstp st(0)
        fld dword ptr [esi+0x1340]
        fld st(0)
        fmul st(0), st(1)
        fmul dword ptr [gFloat_00589640]
        fsub qword ptr [gDouble_00589618]
        fstp dword ptr [esi+0x12bc]
L0041a91b:
        fstp st(0)
L0041a91d:
        fld dword ptr [esp+0x3c]
        fsub dword ptr [esp+0x4c]
        fst dword ptr [esp+0x3c]
        fld st(0)
        fmul st(0), st(1)
        fadd dword ptr [esp+0x90]
        fsqrt
        fmul dword ptr [gFloat_00589650]
        fstp dword ptr [esp+0x28]
        jmp L0041a9f3
L0041a945:
        cmp esi, ebp
        je L0041a9ef
        cmp dword ptr [esi+0xc], ebx
        jl L0041a9ef
        mov edx, dword ptr [esi+0x135c]
        cmp edx, ebp
        jle L0041a9ef
        fld dword ptr [esi+0x1340]
        fcomp dword ptr [esi+0x1344]
        fnstsw ax
        test ah, 0x41
        jne L0041a9ef
        cmp dword ptr [esi+0x12c4], ebp
        jne L0041a9ef
        test dword ptr [esi+0x12d0], 0x4000000
        jne L0041a995
        mov dword ptr [esi+0x12c4], 0x1
L0041a995:
        fld dword ptr [esi+0x1340]
        fsub dword ptr [esi+0x1344]
        lea eax, dword ptr [edx+edx*4]
        lea edx, dword ptr [eax+eax*4]
        shl edx, 0x4
        mov dword ptr [esp+0x90], edx
        fild dword ptr [esp+0x90]
        fdivp st(1), st(0)
        fsubr dword ptr [gOne]
        fcom dword ptr [gFloat_005895c4]
        fnstsw ax
        test ah, 0x1
        je L0041a9d5
        fstp st(0)
        fld dword ptr [gFloat_005895c4]
L0041a9d5:
        fld dword ptr [esp+0x18]
        fld dword ptr [esp+0x24]
        fmul st(0), st(2)
        fxch st(1)
        fmul st(0), st(2)
        fxch st(1)
        fstp dword ptr [esp+0x24]
        fstp dword ptr [esp+0x18]
        fstp st(0)
L0041a9ef:
        fld dword ptr [esp+0x3c]
L0041a9f3:
        fld dword ptr [esp+0x38]
        fld dword ptr [esp+0x18]
        fadd dword ptr [esp+0x24]
        fxch st(1)
        fabs
        fst dword ptr [esp+0x90]
        fxch st(1)
        fstp dword ptr [esp+0x20]
        fcomp dword ptr [esp+0x20]
        fnstsw ax
        test ah, 0x41
        jne L0041abb9
        fld dword ptr [esp+0x20]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041abb9
        fstp st(0)
        fld dword ptr [esp+0x20]
        fdiv dword ptr [esp+0x90]
        fmul dword ptr [esp+0x1f8]
        fld dword ptr [esp+0x38]
        fld dword ptr [esi+0x1244]
        fsub dword ptr [esi+0x60]
        fxch st(1)
        fmul st(0), st(2)
        fld dword ptr [esp+0x44]
        fmul st(0), st(2)
        fxch st(1)
        fst dword ptr [esp+0x38]
        fdiv dword ptr [ecx+0x4]
        fld dword ptr [esp+0x48]
        fld dword ptr [esp+0x44]
        fmul dword ptr [esp+0x44]
        fld dword ptr [esp+0x98]
        fld dword ptr [esp+0x3c]
        fmul st(0), st(7)
        fxch st(5)
        fstp dword ptr [esp+0x90]
        fxch st(4)
        fmul dword ptr [esi+0x12a0]
        fstp dword ptr [esp+0x3c]
        fxch st(1)
        fmul dword ptr [esp+0x48]
        fld dword ptr [esp+0x9c]
        fxch st(4)
        fmul dword ptr [esp+0x50]
        fxch st(1)
        faddp st(2), st(0)
        fld dword ptr [ecx+0x4]
        fxch st(4)
        fmul dword ptr [esp+0x54]
        fxch st(4)
        fdivp st(2), st(0)
        fld dword ptr [esp+0x90]
        fmul dword ptr [esp+0x90]
        fdiv dword ptr [esp+0x40]
        faddp st(2), st(0)
        fxch st(3)
        faddp st(3), st(0)
        fld dword ptr [esp+0xa0]
        fmul dword ptr [esp+0x58]
        fxch st(1)
        fchs
        fxch st(1)
        faddp st(3), st(0)
        fstp dword ptr [esp+0x10]
        fadd dword ptr [esp+0xbc]
        fxch st(1)
        fmul dword ptr [esp+0x48]
        fxch st(1)
        fmul dword ptr [esp+0x44]
        fld dword ptr [esi+0x1348]
        fxch st(1)
        faddp st(2), st(0)
        fxch st(1)
        fstp dword ptr [esp+0x4c]
        fld dword ptr [ecx+0x74]
        fld dword ptr [ecx+0x78]
        fld dword ptr [ecx+0x7c]
        fxch st(3)
        fmulp st(2), st(0)
        fmul dword ptr [esi+0x134c]
        faddp st(1), st(0)
        fxch st(1)
        fmul dword ptr [esi+0x1350]
        faddp st(1), st(0)
        fmul st(0), st(1)
        fmul dword ptr [esp+0x44]
        fadd dword ptr [esp+0x4c]
        fstp dword ptr [esp+0x4c]
        fld dword ptr [esp+0x5c]
        fmul st(0), st(1)
        fld dword ptr [esp+0x10]
        fabs
        fxch st(1)
        fmul dword ptr [esp+0x38]
        fxch st(1)
        fstp st(2)
        fdiv dword ptr [esp+0x40]
        fxch st(1)
        fcomp qword ptr [gDouble_00589618]
        fmul dword ptr [esp+0x44]
        fnstsw ax
        fadd dword ptr [esp+0x4c]
        test ah, 0x41
        fstp dword ptr [esp+0x4c]
        jne L0041ab9d
        fld dword ptr [esp+0x10]
        fmul dword ptr [esp+0x1f8]
        fld dword ptr [esp+0x44]
        fld dword ptr [esp+0x48]
        fxch st(2)
        fdivr dword ptr [esp+0x4c]
        fxch st(1)
        fmul st(0), st(1)
        fxch st(2)
        fmul st(0), st(1)
        fxch st(2)
        fstp dword ptr [esp+0x44]
        fxch st(1)
        fstp dword ptr [esp+0x48]
        fstp st(0)
L0041ab9d:
        fld st(0)
        fmul dword ptr [esi+0x12a0]
        fld dword ptr [esp+0x38]
        fdiv st(0), st(2)
        fxch st(1)
        fdivr dword ptr [esp+0x3c]
        fxch st(1)
        fstp dword ptr [esp+0x38]
        fstp st(1)
L0041abb9:
        fld dword ptr [esi+0x122c]
        fsub dword ptr [esi+0x1244]
        fmul dword ptr [esi+0x1254]
        fld dword ptr [esp+0x28]
        fcomp dword ptr [gFloat_005896ac]
        fld dword ptr [esp+0x48]
        fxch st(1)
        fmul dword ptr [esp+0x14]
        fxch st(1)
        fsub dword ptr [esp+0x14]
        fxch st(1)
        fadd dword ptr [esp+0x44]
        fxch st(1)
        fstp dword ptr [esp+0x48]
        fnstsw ax
        fstp dword ptr [esp+0x44]
        test ah, 0x41
        jne L0041ac14
        fld dword ptr [esp+0x28]
        fadd st(0), st(0)
        fld dword ptr [esp+0x38]
        fdiv st(0), st(1)
        fxch st(2)
        fdiv st(0), st(1)
        fxch st(2)
        fstp dword ptr [esp+0x38]
        fstp st(0)
L0041ac14:
        fld dword ptr [esp+0x28]
        fcomp dword ptr [esp+0x24]
        fld dword ptr [esi+0x12a0]
        fld dword ptr [esp+0x28]
        fld dword ptr [esp+0x28]
        fxch st(2)
        fmul st(0), st(3)
        fnstsw ax
        fstp dword ptr [esp+0x3c]
        test ah, 0x41
        fstp dword ptr [esp+0x80]
        mov dword ptr [esi+0x11f8], ebp
        fstp dword ptr [esp+0x84]
        fstp st(0)
        jne L0041ac58
        mov edi, 0x1
        mov ecx, edi
        jmp L0041ac5f
L0041ac58:
        xor ecx, ecx
        mov edi, 0x1
L0041ac5f:
        fld dword ptr [esp+0x28]
        fcomp dword ptr [esp+0x18]
        fnstsw ax
        test ah, 0x41
        jne L0041ac72
        mov eax, edi
        jmp L0041ac74
L0041ac72:
        xor eax, eax
L0041ac74:
        lea eax, dword ptr [ecx+eax*2]
        cmp eax, 0x3
        ja L0041af3a
        jmp dword ptr [eax*4+gCalcForce_jump_table]
L0041ac87:
        fld dword ptr [esp+0x28]
        fadd st(0), st(0)
        fld dword ptr [esi+0x12b4]
        fxch st(1)
        fsub dword ptr [esp+0x24]
        fld dword ptr [esi+0x12b4]
        fxch st(1)
        fsub dword ptr [esp+0x18]
        fxch st(2)
        fmul dword ptr [esp+0x24]
        fxch st(2)
        fdiv dword ptr [esp+0x20]
        fxch st(1)
        cmp esi, offset gProgram_state+0xac
        mov dword ptr [esi+0x11f8], 0x2
        fmul dword ptr [esp+0x18]
        fxch st(2)
        fstp dword ptr [esp+0x80]
        fxch st(1)
        fstp dword ptr [esp+0x84]
        fst dword ptr [esp+0x10]
        jne L0041ace7
        fld dword ptr [gFloat_005897e4]
        jmp L0041aced
L0041ace7:
        fld dword ptr [gFloat_005897e8]
L0041aced:
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x1
        fstp st(0)
        jne L0041ad3a
        fld dword ptr [esp+0x24]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041ad1a
        push ebp
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041ad1a:
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041ad3a
        push edi
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041ad3a:
        mov edx, edi
        xor ecx, ecx
        call IRandomBetween
        test eax, eax
        je L0041ad76
        fld dword ptr [esp+0x24]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041af3a
        mov eax, dword ptr [esi+0x1274]
        mov ecx, dword ptr [esp+0x10]
        push eax
        push ecx
        xor edx, edx
        mov ecx, esi
        call SkidNoise
        jmp L0041af3a
L0041ad76:
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041af3a
        mov edx, dword ptr [esi+0x1278]
        mov eax, dword ptr [esp+0x10]
        push edx
        push eax
        mov edx, edi
        mov ecx, esi
        call SkidNoise
        jmp L0041af3a
L0041ada5:
        fld dword ptr [esi+0x12b4]
        fmul dword ptr [esp+0x24]
        fld dword ptr [esp+0x28]
        fxch st(1)
        fstp dword ptr [esp+0x80]
        fsub dword ptr [esp+0x80]
        fadd dword ptr [esp+0x28]
        fst dword ptr [esp+0x84]
        fcomp dword ptr [esp+0x18]
        fnstsw ax
        test ah, 0x41
        jne L0041af30
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041ae48
        fld dword ptr [esp+0x84]
        fsub dword ptr [esp+0x18]
        cmp esi, offset gProgram_state+0xac
        fdiv dword ptr [esp+0x18]
        fst dword ptr [esp+0x10]
        jne L0041ae11
        fld dword ptr [gFloat_005897e4]
        jmp L0041ae17
L0041ae11:
        fld dword ptr [gFloat_005897e8]
L0041ae17:
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x1
        fstp st(0)
        jne L0041ae33
        push edi
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041ae33:
        mov ecx, dword ptr [esi+0x1278]
        mov edx, dword ptr [esp+0x10]
        push ecx
        push edx
        mov edx, edi
        mov ecx, esi
        call SkidNoise
L0041ae48:
        fld dword ptr [esi+0x12b4]
        mov eax, dword ptr [esi+0x11f8]
        fmul dword ptr [esp+0x18]
        or al, 0x2
        mov dword ptr [esi+0x11f8], eax
        fstp dword ptr [esp+0x84]
        jmp L0041af3a
L0041ae6c:
        fld dword ptr [esi+0x12b4]
        fmul dword ptr [esp+0x18]
        fld dword ptr [esp+0x28]
        fxch st(1)
        fstp dword ptr [esp+0x84]
        fsub dword ptr [esp+0x84]
        fadd dword ptr [esp+0x28]
        fst dword ptr [esp+0x80]
        fcomp dword ptr [esp+0x24]
        fnstsw ax
        test ah, 0x41
        jne L0041af30
        fld dword ptr [esp+0x24]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041af0f
        fld dword ptr [esp+0x80]
        fsub dword ptr [esp+0x24]
        cmp esi, offset gProgram_state+0xac
        fdiv dword ptr [esp+0x24]
        fst dword ptr [esp+0x10]
        jne L0041aed8
        fld dword ptr [gFloat_005897e4]
        jmp L0041aede
L0041aed8:
        fld dword ptr [gFloat_005897e8]
L0041aede:
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x1
        fstp st(0)
        jne L0041aefa
        push ebp
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041aefa:
        mov eax, dword ptr [esi+0x1274]
        mov ecx, dword ptr [esp+0x10]
        push eax
        push ecx
        xor edx, edx
        mov ecx, esi
        call SkidNoise
L0041af0f:
        fld dword ptr [esi+0x12b4]
        mov eax, dword ptr [esi+0x11f8]
        fmul dword ptr [esp+0x24]
        or al, 0x2
        mov dword ptr [esi+0x11f8], eax
        fstp dword ptr [esp+0x80]
        jmp L0041af3a
L0041af30:
        mov dword ptr [gSlide_dist], 0x0
L0041af3a:
        cmp dword ptr [esi+0x11f8], ebp
        je L0041af97
        fld dword ptr [esi+0x125c]
        fmul dword ptr [esi+0x1254]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x41
        jne L0041af97
        fld dword ptr [esp+0x38]
        fabs
        fcomp dword ptr [gFloat_005897ec]
        fnstsw ax
        test ah, 0x41
        jne L0041af97
        fld dword ptr [esi+0x1254]
        fmul dword ptr [esp+0x38]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x1
        je L0041af97
        test dword ptr [esi+0x12d0], 0x4100000
        jne L0041af97
        mov dword ptr [esi+0x125c], ebp
L0041af97:
        fld dword ptr [esp+0x48]
        fld dword ptr [esp+0x44]
        fmul dword ptr [esp+0x44]
        fxch st(1)
        fmul dword ptr [esp+0x48]
        faddp st(1), st(0)
        fsqrt
        fmul dword ptr [gFloat_00589650]
        fst dword ptr [esp+0x28]
        fcomp dword ptr [gFloat_005896ac]
        fnstsw ax
        test ah, 0x41
        jne L0041afe4
        fld dword ptr [esp+0x28]
        fadd st(0), st(0)
        fld dword ptr [esp+0x48]
        fld dword ptr [esp+0x44]
        fdiv st(0), st(2)
        fxch st(1)
        fdiv st(0), st(2)
        fxch st(1)
        fstp dword ptr [esp+0x44]
        fstp dword ptr [esp+0x48]
        fstp st(0)
L0041afe4:
        fld dword ptr [esp+0x8c]
        fld dword ptr [esp+0x88]
        fsqrt
        mov eax, dword ptr [esi+0x127c]
        mov ecx, dword ptr [esi+0x1280]
        lea edx, dword ptr [eax+eax*4]
        lea eax, dword ptr [ecx+ecx*4]
        cmp esi, ebp
        fxch st(1)
        fsqrt
        fld dword ptr [esi+0x1298]
        fld dword ptr [esi+0x1298]
        fxch st(2)
        fst dword ptr [esp+0x5c]
        fld dword ptr [esp+0x144]
        fld dword ptr [esp+0x148]
        fxch st(3)
        fmulp st(5), st(0)
        fmul dword ptr [esp+0x1c]
        fld dword ptr [edx*8+gCurrent_race+0xf0c]
        fxch st(1)
        fmulp st(5), st(0)
        fmulp st(4), st(0)
        fxch st(2)
        fmulp st(2), st(0)
        fxch st(2)
        fstp dword ptr [esp+0x24]
        fxch st(1)
        fmul dword ptr [esp+0x1c]
        fmulp st(1), st(0)
        fmul dword ptr [eax*8+gCurrent_race+0xf0c]
        fstp dword ptr [esp+0x18]
        je L0041b0ad
        cmp dword ptr [esi+0xc], 0x8
        jne L0041b0ad
        fld dword ptr [esp+0x24]
        fld dword ptr [esp+0x18]
        fmul dword ptr [esp+0x8c]
        fld dword ptr [esi+0x7c]
        fxch st(2)
        fmul dword ptr [esp+0x88]
        fxch st(2)
        fmul dword ptr [gFloat_005897f4]
        fxch st(2)
        faddp st(1), st(0)
        fxch st(1)
        fsubr dword ptr [gOne]
        fxch st(1)
        fmul dword ptr [gFloat_005897f0]
        fxch st(1)
        fdivp st(1), st(0)
        call _ftol
        mov ecx, eax
        call SetJoystickFFBForce
L0041b0ad:
        fld dword ptr [esp+0x28]
        fld dword ptr [esp+0x18]
        fadd dword ptr [esp+0x24]
        fxch st(1)
        fcomp dword ptr [esp+0x24]
        mov ecx, dword ptr [esp+0x28]
        mov edx, ecx
        mov dword ptr [esp+0x88], ecx
        mov dword ptr [esp+0x8c], edx
        fst dword ptr [esp+0x20]
        fstp dword ptr [esi+0x1354]
        fnstsw ax
        test ah, 0x41
        jne L0041b0e8
        mov ecx, edi
        jmp L0041b0ea
L0041b0e8:
        xor ecx, ecx
L0041b0ea:
        fld dword ptr [esp+0x28]
        fcomp dword ptr [esp+0x18]
        fnstsw ax
        test ah, 0x41
        jne L0041b0fd
        mov eax, edi
        jmp L0041b0ff
L0041b0fd:
        xor eax, eax
L0041b0ff:
        lea eax, dword ptr [ecx+eax*2]
        dec eax
        je L0041b30c
        dec eax
        je L0041b241
        dec eax
        jne L0041b3d2
        fld dword ptr [esp+0x28]
        fadd st(0), st(0)
        fld dword ptr [esi+0x12b4]
        fxch st(1)
        fsub dword ptr [esp+0x24]
        fld dword ptr [esi+0x12b4]
        fxch st(1)
        fsub dword ptr [esp+0x18]
        fxch st(2)
        fmul dword ptr [esp+0x24]
        fxch st(2)
        fdiv dword ptr [esp+0x20]
        fxch st(1)
        mov ecx, dword ptr [esi+0x11f8]
        or ecx, edi
        cmp esi, offset gProgram_state+0xac
        mov dword ptr [esi+0x11f8], ecx
        fmul dword ptr [esp+0x18]
        fxch st(2)
        fstp dword ptr [esp+0x88]
        fxch st(1)
        fstp dword ptr [esp+0x8c]
        fst dword ptr [esp+0x10]
        jne L0041b17b
        fld dword ptr [gFloat_005897e4]
        jmp L0041b181
L0041b17b:
        fld dword ptr [gFloat_005897e8]
L0041b181:
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x1
        fstp st(0)
        jne L0041b1d0
        fld dword ptr [esp+0x24]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041b1af
        push 0x2
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041b1af:
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041b1d0
        push 0x3
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041b1d0:
        mov edx, edi
        xor ecx, ecx
        call IRandomBetween
        test eax, eax
        je L0041b20f
        fld dword ptr [esp+0x24]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041b3d2
        mov eax, dword ptr [esi+0x127c]
        mov ecx, dword ptr [esp+0x10]
        push eax
        push ecx
        mov edx, 0x2
        mov ecx, esi
        call SkidNoise
        jmp L0041b3d2
L0041b20f:
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041b3d2
        mov edx, dword ptr [esi+0x1280]
        mov eax, dword ptr [esp+0x10]
        push edx
        push eax
        mov edx, 0x3
        mov ecx, esi
        call SkidNoise
        jmp L0041b3d2
L0041b241:
        fld dword ptr [esi+0x12b4]
        fmul dword ptr [esp+0x18]
        fld dword ptr [esp+0x28]
        fxch st(1)
        fstp dword ptr [esp+0x8c]
        fsub dword ptr [esp+0x8c]
        fadd dword ptr [esp+0x28]
        fst dword ptr [esp+0x88]
        fcomp dword ptr [esp+0x24]
        fnstsw ax
        test ah, 0x41
        jne L0041b3d2
        fld dword ptr [esp+0x24]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041b2e8
        fld dword ptr [esp+0x88]
        fsub dword ptr [esp+0x24]
        cmp esi, offset gProgram_state+0xac
        fdiv dword ptr [esp+0x24]
        fst dword ptr [esp+0x10]
        jne L0041b2ad
        fld dword ptr [gFloat_005897e4]
        jmp L0041b2b3
L0041b2ad:
        fld dword ptr [gFloat_005897e8]
L0041b2b3:
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x1
        fstp st(0)
        jne L0041b2d0
        push 0x2
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041b2d0:
        mov ecx, dword ptr [esi+0x127c]
        mov edx, dword ptr [esp+0x10]
        push ecx
        push edx
        mov edx, 0x2
        mov ecx, esi
        call SkidNoise
L0041b2e8:
        fld dword ptr [esi+0x12b4]
        mov eax, dword ptr [esi+0x11f8]
        fmul dword ptr [esp+0x24]
        or eax, edi
        mov dword ptr [esi+0x11f8], eax
        fstp dword ptr [esp+0x88]
        jmp L0041b3d2
L0041b30c:
        fld dword ptr [esi+0x12b4]
        fmul dword ptr [esp+0x24]
        fld dword ptr [esp+0x28]
        fxch st(1)
        fstp dword ptr [esp+0x88]
        fsub dword ptr [esp+0x88]
        fadd dword ptr [esp+0x28]
        fst dword ptr [esp+0x8c]
        fcomp dword ptr [esp+0x18]
        fnstsw ax
        test ah, 0x41
        jne L0041b3d2
        fld dword ptr [esp+0x18]
        fcomp qword ptr [gDouble_00589618]
        fnstsw ax
        test ah, 0x41
        jne L0041b3b3
        fld dword ptr [esp+0x8c]
        fsub dword ptr [esp+0x18]
        cmp esi, offset gProgram_state+0xac
        fdiv dword ptr [esp+0x18]
        fst dword ptr [esp+0x10]
        jne L0041b378
        fld dword ptr [gFloat_005897e4]
        jmp L0041b37e
L0041b378:
        fld dword ptr [gFloat_005897e8]
L0041b37e:
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 0x1
        fstp st(0)
        jne L0041b39b
        push 0x3
        lea edx, dword ptr [esp+0xf4]
        mov ecx, esi
        call ConditionallyNoteSkid
L0041b39b:
        mov eax, dword ptr [esi+0x1280]
        mov ecx, dword ptr [esp+0x10]
        push eax
        push ecx
        mov edx, 0x3
        mov ecx, esi
        call SkidNoise
L0041b3b3:
        fld dword ptr [esi+0x12b4]
        mov eax, dword ptr [esi+0x11f8]
        fmul dword ptr [esp+0x18]
        or eax, edi
        mov dword ptr [esi+0x11f8], eax
        fstp dword ptr [esp+0x8c]
L0041b3d2:
        fld dword ptr [esp+0x38]
        fld dword ptr [esp+0x3c]
        fld dword ptr [esp+0x38]
        fld dword ptr [esp+0x3c]
        fxch st(3)
        fmul dword ptr [esp+0xc0]
        fld dword ptr [esp+0x38]
        fxch st(3)
        fmul dword ptr [esp+0x50]
        fld dword ptr [esp+0x3c]
        fxch st(1)
        faddp st(2), st(0)
        fxch st(2)
        fmul dword ptr [esp+0xc4]
        fld dword ptr [esp+0x44]
        fxch st(2)
        fst dword ptr [esp+0xb0]
        fxch st(5)
        fmul dword ptr [esp+0x54]
        faddp st(1), st(0)
        fxch st(3)
        fmul dword ptr [esp+0xc8]
        fld dword ptr [esp+0x48]
        fxch st(4)
        fst dword ptr [esp+0xb4]
        fxch st(3)
        fmul dword ptr [esp+0x58]
        faddp st(1), st(0)
        fxch st(1)
        fmul dword ptr [esp+0xc0]
        fld dword ptr [esp+0x44]
        fxch st(2)
        fst dword ptr [esp+0xb8]
        fxch st(4)
        fmul dword ptr [esp+0x50]
        faddp st(1), st(0)
        fxch st(1)
        fmul dword ptr [esp+0xc4]
        fld dword ptr [esp+0x48]
        fxch st(2)
        fstp dword ptr [esp+0x98]
        fld dword ptr [esi+0x1228]
        fxch st(2)
        fmul dword ptr [esp+0x54]
        faddp st(1), st(0)
        fld dword ptr [esp+0x44]
        fxch st(1)
        fstp dword ptr [esp+0x9c]
        fld dword ptr [esp+0x48]
        fxch st(1)
        fmul dword ptr [esp+0xc8]
        fxch st(1)
        fmul dword ptr [esp+0x58]
        faddp st(1), st(0)
        fxch st(1)
        fsub dword ptr [esi+0x1264]
        fxch st(1)
        fstp dword ptr [esp+0xa0]
        fld dword ptr [esi+0x1224]
        fsub dword ptr [esi+0x58]
        fxch st(1)
        fsub dword ptr [esi+0x5c]
        fxch st(1)
        fstp dword ptr [esp+0x50]
        fld dword ptr [esi+0x122c]
        fsub dword ptr [esi+0x60]
        fxch st(1)
        fstp dword ptr [esp+0x54]
        fxch st(3)
        fmul dword ptr [esp+0x80]
        fld dword ptr [esp+0x74]
        fxch st(4)
        fstp dword ptr [esp+0x58]
        fstp dword ptr [esp+0x2c]
        fxch st(2)
        fadd dword ptr [esp+0x2c]
        fxch st(2)
        fmul dword ptr [esp+0x80]
        fld dword ptr [esp+0x78]
        fxch st(2)
        fmul dword ptr [esp+0x80]
        fxch st(1)
        fstp dword ptr [esp+0x30]
        fxch st(1)
        fadd dword ptr [esp+0x30]
        fxch st(1)
        fstp dword ptr [esp+0x34]
        fxch st(1)
        fstp dword ptr [esp+0x74]
        fstp dword ptr [esp+0x78]
        fld dword ptr [esi+0x1234]
        fld dword ptr [esp+0x34]
        fld dword ptr [esp+0x2c]
        fxch st(2)
        fsub dword ptr [esi+0x1268]
        fxch st(1)
        fmul dword ptr [esp+0x54]
        fld dword ptr [esp+0xb0]
        fxch st(3)
        fmul dword ptr [esp+0x54]
        fld dword ptr [esp+0xb4]
        fld dword ptr [esp+0xb8]
        fld dword ptr [esp+0x7c]
        fadd dword ptr [esp+0x34]
        fstp dword ptr [esp+0x7c]
        fld dword ptr [esp+0x30]
        fmul dword ptr [esp+0x58]
        fsubp st(4), st(0)
        fxch st(3)
        fadd dword ptr [esp+0xa4]
        fstp dword ptr [esp+0xa4]
        fld dword ptr [esi+0x1230]
        fld dword ptr [esp+0x2c]
        fmul dword ptr [esp+0x58]
        fld dword ptr [esp+0x34]
        fmul dword ptr [esp+0x50]
        fsubp st(1), st(0)
        fstp dword ptr [esp+0xa8]
        fld dword ptr [esp+0x30]
        fmul dword ptr [esp+0x50]
        fxch st(3)
        fsubp st(3), st(0)
        fxch st(2)
        fadd dword ptr [esp+0xac]
        fstp dword ptr [esp+0xac]
        fld dword ptr [esi+0x1238]
        fxch st(4)
        fst dword ptr [esp+0x54]
        fxch st(2)
        fsub dword ptr [esi+0x58]
        fstp dword ptr [esp+0x50]
        fxch st(4)
        fmul dword ptr [esp+0x84]
        fxch st(1)
        fsub dword ptr [esi+0x5c]
        fxch st(4)
        fmul dword ptr [esp+0x84]
        fxch st(2)
        fmul dword ptr [esp+0x84]
        fxch st(3)
        fsub dword ptr [esi+0x60]
        fxch st(1)
        fst dword ptr [esp+0x2c]
        fxch st(2)
        fst dword ptr [esp+0x30]
        fxch st(3)
        fst dword ptr [esp+0x34]
        fld dword ptr [esp+0x34]
        fxch st(5)
        fstp dword ptr [esp+0x54]
        fmul dword ptr [esp+0x54]
        fxch st(1)
        fstp dword ptr [esp+0x58]
        fxch st(2)
        fmul dword ptr [esp+0x58]
        fxch st(1)
        fmul dword ptr [esp+0x58]
        fxch st(1)
        fsubp st(2), st(0)
        fld dword ptr [esp+0x74]
        fadd dword ptr [esp+0x2c]
        fxch st(2)
        fadd dword ptr [esp+0xa4]
        fld dword ptr [esp+0x78]
        fadd dword ptr [esp+0x30]
        fxch st(3)
        fstp dword ptr [esp+0x74]
        fstp dword ptr [esp+0xa4]
        fld dword ptr [esp+0x7c]
        fadd dword ptr [esp+0x34]
        fxch st(2)
        fstp dword ptr [esp+0x78]
        fxch st(2)
        fmul dword ptr [esp+0x50]
        fxch st(1)
        fstp dword ptr [esp+0x7c]
        fsubp st(1), st(0)
        fadd dword ptr [esp+0xa8]
        fstp dword ptr [esp+0xa8]
        fld dword ptr [esp+0x2c]
        fld dword ptr [esi+0x1240]
        fsub dword ptr [esi+0x126c]
        fxch st(1)
        fmul dword ptr [esp+0x54]
        fld dword ptr [esp+0x98]
        fld dword ptr [esp+0x9c]
        fld dword ptr [esp+0xa0]
        fld dword ptr [esp+0x30]
        fmul dword ptr [esp+0x50]
        fxch st(4)
        fsubp st(4), st(0)
        fxch st(4)
        fsub dword ptr [esi+0x5c]
        fxch st(3)
        fadd dword ptr [esp+0xac]
        fld dword ptr [esi+0x123c]
        fxch st(1)
        fstp dword ptr [esp+0xac]
        fld dword ptr [esi+0x1244]
        fxch st(1)
        fsub dword ptr [esi+0x58]
        fstp dword ptr [esp+0x50]
        fxch st(2)
        fmul dword ptr [esp+0x88]
        fxch st(1)
        fmul dword ptr [esp+0x88]
        fxch st(2)
        fsub dword ptr [esi+0x60]
        fxch st(4)
        fmul dword ptr [esp+0x88]
        fxch st(1)
        fst dword ptr [esp+0x2c]
        fld dword ptr [esp+0x2c]
        fxch st(4)
        fstp dword ptr [esp+0x54]
        fxch st(3)
        fmul dword ptr [esp+0x54]
        fxch st(4)
        fstp dword ptr [esp+0x58]
        fxch st(2)
        fmul dword ptr [esp+0x58]
        fxch st(1)
        fst dword ptr [esp+0x30]
        fld dword ptr [esp+0x30]
        fxch st(1)
        fmul dword ptr [esp+0x58]
        fxch st(1)
        fmul dword ptr [esp+0x50]
        fxch st(3)
        fst dword ptr [esp+0x34]
        fld dword ptr [esp+0x34]
        fld dword ptr [esp+0x74]
        fadd dword ptr [esp+0x2c]
        fstp dword ptr [esp+0x74]
        fld dword ptr [esp+0x78]
        fadd dword ptr [esp+0x30]
        fstp dword ptr [esp+0x78]
        fld dword ptr [esp+0x7c]
        fadd dword ptr [esp+0x34]
        fstp dword ptr [esp+0x7c]
        fxch st(1)
        fmul dword ptr [esp+0x54]
        fxch st(2)
        fsubp st(2), st(0)
        fmul dword ptr [esp+0x50]
        fxch st(4)
        fsubp st(3), st(0)
        fxch st(3)
        fsubp st(1), st(0)
        fxch st(2)
        fadd dword ptr [esp+0xa4]
        fxch st(2)
        fadd dword ptr [esp+0xa8]
        fxch st(1)
        fadd dword ptr [esp+0xac]
        fxch st(2)
        fstp dword ptr [esp+0xa4]
        fstp dword ptr [esp+0xa8]
        fld dword ptr [esi+0x124c]
        fsub dword ptr [esi+0x1270]
        fxch st(1)
        fstp dword ptr [esp+0xac]
        fld dword ptr [esi+0x1248]
        fsub dword ptr [esi+0x58]
        fxch st(1)
        fstp dword ptr [esp+0x54]
        fstp dword ptr [esp+0x50]
        fld dword ptr [esp+0x98]
        fld dword ptr [esp+0x9c]
        fld dword ptr [esp+0xa0]
        fld dword ptr [esi+0x1250]
        fld dword ptr [esp+0x54]
        fxch st(4)
        fmul dword ptr [esp+0x8c]
        fxch st(4)
        fsub dword ptr [esi+0x5c]
        fxch st(3)
        fmul dword ptr [esp+0x8c]
        fxch st(2)
        fmul dword ptr [esp+0x8c]
        fxch st(1)
        fsub dword ptr [esi+0x60]
        fxch st(4)
        fst dword ptr [esp+0x2c]
        fld dword ptr [esp+0x2c]
        fxch st(4)
        fstp dword ptr [esp+0x54]
        fxch st(3)
        fmul dword ptr [esp+0x54]
        fxch st(4)
        fstp dword ptr [esp+0x58]
        fxch st(2)
        fmul dword ptr [esp+0x58]
        fxch st(1)
        fst dword ptr [esp+0x30]
        fld dword ptr [esp+0x30]
        fxch st(1)
        fmul dword ptr [esp+0x58]
        fxch st(1)
        fmul dword ptr [esp+0x50]
        fxch st(3)
        fst dword ptr [esp+0x34]
        fld dword ptr [esp+0x34]
        fld dword ptr [esp+0x74]
        fadd dword ptr [esp+0x2c]
        fstp dword ptr [esp+0x74]
        fld dword ptr [esp+0x78]
        fadd dword ptr [esp+0x30]
        fstp dword ptr [esp+0x78]
        fld dword ptr [esp+0x7c]
        fadd dword ptr [esp+0x34]
        fstp dword ptr [esp+0x7c]
        fxch st(1)
        fmul dword ptr [esp+0x54]
        fxch st(2)
        fsubp st(2), st(0)
        fmul dword ptr [esp+0x50]
        fxch st(4)
        fsubp st(3), st(0)
        fxch st(3)
        fsubp st(1), st(0)
        fxch st(2)
        fstp dword ptr [esp+0x64]
        fstp dword ptr [esp+0x6c]
        fstp dword ptr [esp+0x68]
        fld dword ptr [esp+0xa4]
        fld dword ptr [esp+0xa8]
        fld dword ptr [esp+0xac]
        fxch st(2)
        fadd dword ptr [esp+0x64]
        fxch st(1)
        fadd dword ptr [esp+0x68]
        fxch st(2)
        fadd dword ptr [esp+0x6c]
        fxch st(1)
        fstp dword ptr [esp+0xa4]
        mov ebp, dword ptr [esp+0xe8]
        mov ebx, dword ptr [esp+0xec]
        fxch st(1)
        fstp dword ptr [esp+0xa8]
        fstp dword ptr [esp+0xac]
        jmp L0041b91a
L0041b8e8:
        mov dword ptr [esi+0x1354], ecx
        mov dword ptr [esi+0x1358], ecx
        cmp dword ptr [gLast_car_to_skid], esi
        jne L0041b907
        mov ecx, dword ptr [gSkid_tag]
        call DRS3StopSound
L0041b907:
        cmp dword ptr [gLast_car_to_skid+4], esi
        jne L0041b91a
        mov ecx, dword ptr [gSkid_tag+4]
        call DRS3StopSound
L0041b91a:
        mov eax, dword ptr [esp+0xe4]
        lea edx, dword ptr [esp+0x74]
        push eax
        lea ecx, dword ptr [esp+0x30]
        push edx
        push ecx
        mov dword ptr [esi+0x12e8], ebp
        call BrMatrix34ApplyV
        fld dword ptr [esp+0xb0]
        fld dword ptr [esp+0xb4]
        fld dword ptr [esp+0xb8]
        fxch st(2)
        fmul dword ptr [esp+0x204]
        fxch st(1)
        fmul dword ptr [esp+0x204]
        fxch st(2)
        fmul dword ptr [esp+0x204]
        fxch st(1)
        fstp dword ptr [esp+0x5c]
        mov ecx, dword ptr [esi+0x8]
        add esp, 0xc
        fxch st(1)
        fstp dword ptr [esp+0x54]
        lea edx, dword ptr [esp+0x50]
        fstp dword ptr [esp+0x58]
        call PhysicsObjectApplyTorque
        mov eax, dword ptr [esi+0x8]
        fld dword ptr [eax+0x4]
        fmul qword ptr [gDouble_00589628]
        fld dword ptr [esp+0x1f8]
        fxch st(1)
        fdivp st(1), st(0)
        fmul dword ptr [esp+0x2c]
        fld dword ptr [esp+0x1f8]
        fld dword ptr [esp+0x30]
        fxch st(2)
        fstp dword ptr [esp+0x50]
        fld dword ptr [eax+0x4]
        fmul qword ptr [gDouble_00589628]
        fld dword ptr [esp+0x1f8]
        fld dword ptr [esp+0x34]
        fxch st(2)
        fdivp st(3), st(0)
        fxch st(3)
        fmulp st(2), st(0)
        fld dword ptr [esp+0x50]
        fxch st(2)
        fstp dword ptr [esp+0x54]
        fld dword ptr [eax+0x4]
        fmul qword ptr [gDouble_00589628]
        fdivp st(3), st(0)
        fmulp st(2), st(0)
        fxch st(1)
        fstp dword ptr [esp+0x58]
        fadd dword ptr [eax+0x68]
        fstp dword ptr [eax+0x68]
        mov eax, dword ptr [esi+0x8]
        fld dword ptr [esp+0x54]
        fadd dword ptr [eax+0x6c]
        fstp dword ptr [eax+0x6c]
        mov eax, dword ptr [esi+0x8]
        fld dword ptr [esp+0x58]
        fadd dword ptr [eax+0x70]
        fstp dword ptr [eax+0x70]
        mov ecx, dword ptr [esi+0x8]
        fld dword ptr [ecx+0x68]
        fld dword ptr [ecx+0x6c]
        fld dword ptr [ecx+0x70]
        fld st(2)
        fld st(2)
        fxch st(1)
        fmul st(0), st(4)
        fxch st(1)
        fmul st(0), st(3)
        fxch st(2)
        fstp st(4)
        fld st(3)
        fmul st(0), st(4)
        fxch st(2)
        faddp st(1), st(0)
        fxch st(1)
        faddp st(1), st(0)
        fcomp dword ptr [gFloat_00589788]
        fnstsw ax
        fstp st(0)
        test ah, 0x1
        fstp st(0)
        je L0041bbf2
        mov edx, dword ptr [esi+0x12d0]
        test edx, 0x40000
        jne L0041ba60
        mov eax, dword ptr [esi+0x12dc]
        test eax, eax
        jle L0041ba6e
L0041ba60:
        mov eax, dword ptr [esi+0x135c]
        test eax, eax
        jne L0041bbf2
L0041ba6e:
        test edx, 0x80000
        jne L0041bbf2
        mov eax, dword ptr [esi+0x12e0]
        test eax, eax
        jg L0041bbf2
        fld dword ptr [esi+0x4c0]
        fcomp dword ptr [gFlyCarZero]
        fnstsw ax
        test ah, 0x40
        je L0041bbf2
        fld dword ptr [ecx+0x74]
        fld dword ptr [ecx+0x78]
        fld dword ptr [ecx+0x7c]
        fxch st(2)
        fst dword ptr [esp+0x5c]
        fld st(1)
        fxch st(1)
        fmul dword ptr [esp+0x5c]
        fxch st(1)
        fmul st(0), st(2)
        fxch st(3)
        fst dword ptr [esp+0x5c]
        fmul dword ptr [esp+0x5c]
        fxch st(3)
        faddp st(1), st(0)
        fxch st(2)
        faddp st(2), st(0)
        fxch st(1)
        fsqrt
        fstp st(1)
        fcomp qword ptr [gDouble_00589738]
        fnstsw ax
        test ah, 0x1
        je L0041bbf2
        test ebx, ebx
        je L0041bb51
        test esi, esi
        je L0041bb15
        cmp dword ptr [esi+0xc], 0x5
        jle L0041bb15
        mov eax, dword ptr [esi+0x1b0]
        test eax, eax
        je L0041bb15
        fld dword ptr [gOne]
        fsub dword ptr [ebx+0x88]
        fmul qword ptr [gDouble_005896a0]
        fsubr qword ptr [gZero]
        jmp L0041bb1b
L0041bb15:
        fld dword ptr [ebx+0x88]
L0041bb1b:
        fstp qword ptr [esp+0x5c]
        fld dword ptr [esp+0x30]
        fld dword ptr [esp+0x2c]
        fmul dword ptr [esp+0x2c]
        fld dword ptr [esp+0x34]
        fxch st(2)
        fmul dword ptr [esp+0x30]
        fxch st(2)
        fmul dword ptr [esp+0x34]
        fxch st(2)
        faddp st(1), st(0)
        fxch st(1)
        faddp st(1), st(0)
        fsqrt
        fdiv qword ptr [esp+0x5c]
        fdiv dword ptr [gGravity_multiplier]
        jmp L0041bb77
L0041bb51:
        fld dword ptr [esp+0x30]
        fld dword ptr [esp+0x2c]
        fmul dword ptr [esp+0x2c]
        fld dword ptr [esp+0x34]
        fxch st(2)
        fmul dword ptr [esp+0x30]
        fxch st(2)
        fmul dword ptr [esp+0x34]
        fxch st(2)
        faddp st(1), st(0)
        fxch st(1)
        faddp st(1), st(0)
        fsqrt
L0041bb77:
        fcomp dword ptr [ecx+0x4]
        fnstsw ax
        test ah, 0x1
        jne L0041bb8e
        test edx, 0x100000
        je L0041bbf2
        cmp ebp, 0x3
        jl L0041bbf2
L0041bb8e:
        fld dword ptr [gStop_timer]
        fcomp dword ptr [gFloat_005897f8]
        fnstsw ax
        test ah, 0x40
        je L0041bbab
        mov dword ptr [gStop_timer], 0x0
L0041bbab:
        fld dword ptr [gStop_timer]
        fcomp dword ptr [gFloat_00589650]
        fnstsw ax
        test ah, 0x41
        jne L0041bbf2
        mov edx, dword ptr [esi+0x8]
        push 0x0
        push 0x0
        add edx, 0x68
        push 0x0
        push edx
        call BrVector3SetFloat
        mov eax, dword ptr [esi+0x8]
        add esp, 0x10
        add eax, 0x74
        push 0x0
        push 0x0
        push 0x0
        push eax
        call BrVector3SetFloat
        add esp, 0x10
        mov dword ptr [gStop_timer], 0x3f000000
L0041bbf2:
        fld dword ptr [gStop_timer]
        fadd dword ptr [esp+0x1f8]
        fst dword ptr [gStop_timer]
        fcomp dword ptr [gOne]
        fnstsw ax
        test ah, 0x41
        jne L0041bc1c
        mov dword ptr [gStop_timer], 0x42c80000
L0041bc1c:
        mov ecx, dword ptr [esp+0x1f8]
        mov edx, dword ptr [esi+0x8]
        push ecx
        mov ecx, esi
        call AddDrag
        test esi, esi
        je L0041bc62
        cmp dword ptr [esi+0xc], 0x7
        jl L0041bc62
        fld dword ptr [esp+0xb8]
        fmul dword ptr [esp+0x80]
        fld dword ptr [esp+0xb8]
        fmul dword ptr [esp+0x84]
        fxch st(1)
        fchs
        fxch st(1)
        fsubp st(1), st(0)
        fstp dword ptr [esi+0x12b8]
L0041bc62:
        fld dword ptr [esi+0x1254]
        fsub dword ptr [esi+0x1260]
        pop edi
        fstp dword ptr [esi+0x1254]
        pop esi
        pop ebp
        pop ebx
        add esp, 0x1e4
        ret 0x4
L0041bc81:
        mov ebx, dword ptr [esp+0xec]
        fld dword ptr [gOne]
        cmp ebx, edi
        je L0041bcb7
        fsub dword ptr [ebx+0x88]
        mov edx, dword ptr [esi+0x8]
        mov eax, dword ptr [esi+0x1b0]
        cmp eax, edi
        fmul dword ptr [edx+0x254]
        je L0041bcb1
        fmul qword ptr [gDouble_005896a0]
L0041bcb1:
        fsubr dword ptr [gOne]
L0041bcb7:
        fmul dword ptr [gGravity_multiplier]
        mov eax, dword ptr [esi+0x8]
        fmul dword ptr [gFlyCarAccelerationRate2]
        mov dword ptr [eax+0x54], edi
        mov ecx, dword ptr [esi+0x8]
        mov eax, dword ptr [esp+0xe4]
        fld st(0)
        fmul dword ptr [esp+0x1f8]
        fchs
        fmul qword ptr [gDouble_00589688]
        fstp dword ptr [ecx+0x58]
        mov edx, dword ptr [esi+0x8]
        mov dword ptr [edx+0x5c], edi
        mov ecx, dword ptr [esi+0x8]
        fld dword ptr [eax+0x4]
        fld dword ptr [ecx+0x4]
        fmulp st(2), st(0)
        fmul st(0), st(1)
        fsubr dword ptr [esp+0x74]
        fstp dword ptr [esp+0x74]
        fld dword ptr [eax+0x10]
        fmul st(0), st(1)
        fsubr dword ptr [esp+0x78]
        fstp dword ptr [esp+0x78]
        fld dword ptr [eax+0x1c]
        fmul st(0), st(1)
        fsubr dword ptr [esp+0x7c]
        fstp dword ptr [esp+0x7c]
        fstp st(0)
        jmp L004196ab
    }
}
