/* Original assembly of PathGrooveBastard. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00478e30
void C2_NAKED C2_HOOK_FASTCALL PathGrooveBastard(tGroovidelic_spec* pGroove, tU32 pTime, br_matrix34* pMat, int pInterrupt_it) {
    __asm {
            sub esp, 0x10
            push ebx
            push ebp
            push esi
            mov esi, ecx
            xor ebp, ebp
            mov ebx, edx
            mov eax, dword ptr [esi + 0x18]
            push edi
            sub eax, ebp
            mov dword ptr [esp + 0x14], ebx
            je L00479111
            dec eax
            jne L00479879
            mov eax, dword ptr [esi + 0xc]
            lea edi, [esi + 0x30]
            mov ecx, edi
            add eax, 0x50
            mov ebp, dword ptr [esp + 0x24]
            mov edx, dword ptr [ecx]
            mov dword ptr [eax], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], ecx
            mov eax, dword ptr [esi + 0x3c]
            cmp eax, 1
            jne L00478ed8
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00478f37
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], 0
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x24], eax
            fild dword ptr [esp + 0x24]
            fmul qword ptr ds:[0x58a190]
            fcos
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esi + 0x2c]
            jmp L00478f3d
    L00478ed8:
            cmp eax, 2
            jne L00478f46
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00478f37
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], 0
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x24], eax
            fild dword ptr [esp + 0x24]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esi + 0x2c]
            jmp L00478f3d
    L00478f37:
            fld dword ptr ds:[0x58a118]
    L00478f3d:
            _emit 0xd9
        _emit 0x07
            fadd st(0), st(1)
            fstp dword ptr [ebp + 0x24]
            fstp st(0)
    L00478f46:
            mov eax, dword ptr [esi + 0x3c]
            test eax, eax
            jne L00478fab
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047900a
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], 0
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x24], eax
            fild dword ptr [esp + 0x24]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esi + 0x2c]
            jmp L00479010
    L00478fab:
            cmp eax, 2
            jne L0047901a
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047900a
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], 0
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x24], eax
            fild dword ptr [esp + 0x24]
            fmul qword ptr ds:[0x58a190]
            fcos
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esi + 0x2c]
            jmp L00479010
    L0047900a:
            fld dword ptr ds:[0x58a118]
    L00479010:
            fld dword ptr [esi + 0x34]
            fadd st(0), st(1)
            fstp dword ptr [ebp + 0x28]
            fstp st(0)
    L0047901a:
            mov eax, dword ptr [esi + 0x3c]
            test eax, eax
            jne L0047907f
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004790de
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], 0
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x24], eax
            fild dword ptr [esp + 0x24]
            fmul qword ptr ds:[0x58a190]
            fcos
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esi + 0x2c]
            jmp L004790e4
    L0047907f:
            cmp eax, 1
            jne L004790ee
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004790de
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], 0
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x24], eax
            fild dword ptr [esp + 0x24]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esi + 0x2c]
            jmp L004790e4
    L004790de:
            fld dword ptr ds:[0x58a118]
    L004790e4:
            fld dword ptr [esi + 0x38]
            fadd st(0), st(1)
            fstp dword ptr [ebp + 0x2c]
            fstp st(0)
    L004790ee:
            mov edx, dword ptr [esi + 0xc]
            add edx, 0x50
            add esi, 0x50
            mov eax, dword ptr [edx]
            mov dword ptr [esi], eax
            mov ecx, dword ptr [edx + 4]
            mov dword ptr [esi + 4], ecx
            mov edx, dword ptr [edx + 8]
            mov dword ptr [esi + 8], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 8
    L00479111:
            fld dword ptr [esi + 0x2c]
            fcomp dword ptr ds:[0x58a118]
            mov edi, dword ptr [esp + 0x24]
            fnstsw ax
            test ah, 0x40
            jne L00479392
            mov eax, dword ptr [esi + 0x1c]
            cmp eax, 5
            jne L0047916b
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479160
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], ebp
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fmul dword ptr [esi + 0x2c]
            jmp L004792d1
    L00479160:
            fld qword ptr ds:[0x58a130]
            jmp L004792d1
    L0047916b:
            cmp eax, 3
            jne L0047917b
            fld dword ptr [esi + 0x28]
            fmul dword ptr [esi + 0x2c]
            jmp L004792d1
    L0047917b:
            cmp eax, 4
            jne L00479188
            fld dword ptr [esi + 0x28]
            jmp L004792d1
    L00479188:
            cmp eax, ebp
            jne L004791e6
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004792cb
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], ebp
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L004791d8
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x2c]
            jmp L004792d1
    L004791d8:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x2c]
            jmp L004792d1
    L004791e6:
            cmp eax, 2
            jne L0047921b
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], ebp
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x28]
            fcompp
            fld dword ptr [esi + 0x2c]
            fnstsw ax
            test ah, 1
            je L004792d1
            fchs
            jmp L004792d1
    L0047921b:
            cmp eax, 6
            jne L00479275
            mov edx, dword ptr [esi + 0x28]
            xor ecx, ecx
            xor eax, eax
            mov dword ptr [esp + 0x10], ebp
            mov cl, byte ptr [edx]
            test ecx, ecx
            mov dword ptr [esp + 0x18], ecx
            jle L0047926d
            mov ecx, dword ptr [edx + 0x24]
            mov edi, dword ptr [ecx + 0x18cc]
    L0047923e:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            test ebx, edi
            je L00479258
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L00479258:
            mov ecx, dword ptr [esp + 0x18]
            inc eax
            cmp eax, ecx
            jl L0047923e
            mov edi, dword ptr [esp + 0x24]
            mov ebx, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x10], ebp
    L0047926d:
            fild dword ptr [esp + 0x10]
            xor ebp, ebp
            jmp L004792d1
    L00479275:
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004792cb
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], ebp
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x18], eax
            fild dword ptr [esp + 0x18]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esi + 0x2c]
            jmp L004792d1
    L004792cb:
            fld dword ptr ds:[0x58a118]
    L004792d1:
            mov eax, dword ptr [esp + 0x28]
            fadd dword ptr [esi + 0x38]
            cmp eax, ebp
            je L0047931b
            fld st(0)
            fld st(1)
            fxch st(1)
            fstp dword ptr [esi + 0x24]
            fcomp dword ptr [edi + 0x24]
            fnstsw ax
            test ah, 1
            je L004792f8
            mov dword ptr [esi + 0x20], 1
            jmp L00479374
    L004792f8:
            mov edx, dword ptr [esi + 0xc]
            mov eax, dword ptr [esi + 0x38]
            add edx, 0x50
            mov dword ptr [esi + 0x20], 2
            mov dword ptr [edx], eax
            mov ecx, dword ptr [esi + 0x3c]
            mov dword ptr [edx + 4], ecx
            mov eax, dword ptr [esi + 0x40]
            mov dword ptr [edx + 8], eax
            fstp dword ptr [edi + 0x24]
            jmp L00479392
    L0047931b:
            mov eax, dword ptr [esi + 0x20]
            cmp eax, ebp
            jne L0047933e
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [esi + 0x38]
            add ecx, 0x50
            mov dword ptr [ecx], edx
            mov eax, dword ptr [esi + 0x3c]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [esi + 0x40]
            mov dword ptr [ecx + 8], edx
            fstp dword ptr [edi + 0x24]
            jmp L00479392
    L0047933e:
            fcom dword ptr [esi + 0x24]
            cmp eax, 1
            fnstsw ax
            jne L0047936c
            test ah, 1
            je L00479390
            mov eax, dword ptr [esi + 0xc]
            mov ecx, dword ptr [esi + 0x38]
            add eax, 0x50
            mov dword ptr [esi + 0x20], ebp
            mov dword ptr [eax], ecx
            mov edx, dword ptr [esi + 0x3c]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [esi + 0x40]
            mov dword ptr [eax + 8], ecx
            fstp dword ptr [edi + 0x24]
            jmp L00479392
    L0047936c:
            test ah, 0x41
            jne L00479390
            mov dword ptr [esi + 0x20], ebp
    L00479374:
            mov edx, dword ptr [esi + 0xc]
            mov eax, dword ptr [esi + 0x38]
            add edx, 0x50
            mov dword ptr [edx], eax
            mov ecx, dword ptr [esi + 0x3c]
            mov dword ptr [edx + 4], ecx
            mov eax, dword ptr [esi + 0x40]
            mov dword ptr [edx + 8], eax
            fstp dword ptr [edi + 0x24]
            jmp L00479392
    L00479390:
            fstp st(0)
    L00479392:
            fld dword ptr [esi + 0x30]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004795fb
            mov eax, dword ptr [esi + 0x1c]
            cmp eax, 5
            jne L004793e8
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004793dd
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], ebp
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fmul dword ptr [esi + 0x30]
            jmp L0047954e
    L004793dd:
            fld qword ptr ds:[0x58a130]
            jmp L0047954e
    L004793e8:
            cmp eax, 3
            jne L004793f8
            fld dword ptr [esi + 0x28]
            fmul dword ptr [esi + 0x30]
            jmp L0047954e
    L004793f8:
            cmp eax, 4
            jne L00479405
            fld dword ptr [esi + 0x28]
            jmp L0047954e
    L00479405:
            cmp eax, ebp
            jne L00479463
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479548
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], ebp
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00479455
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x30]
            jmp L0047954e
    L00479455:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x30]
            jmp L0047954e
    L00479463:
            cmp eax, 2
            jne L00479498
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], ebp
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x28]
            fcompp
            fld dword ptr [esi + 0x30]
            fnstsw ax
            test ah, 1
            je L0047954e
            fchs
            jmp L0047954e
    L00479498:
            cmp eax, 6
            jne L004794f2
            mov edx, dword ptr [esi + 0x28]
            xor ecx, ecx
            xor eax, eax
            mov dword ptr [esp + 0x10], ebp
            mov cl, byte ptr [edx]
            test ecx, ecx
            mov dword ptr [esp + 0x18], ecx
            jle L004794ea
            mov ecx, dword ptr [edx + 0x24]
            mov edi, dword ptr [ecx + 0x18cc]
    L004794bb:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            test ebx, edi
            je L004794d5
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L004794d5:
            mov ecx, dword ptr [esp + 0x18]
            inc eax
            cmp eax, ecx
            jl L004794bb
            mov ebx, dword ptr [esp + 0x14]
            mov edi, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x10], ebp
    L004794ea:
            fild dword ptr [esp + 0x10]
            xor ebp, ebp
            jmp L0047954e
    L004794f2:
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479548
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], ebp
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x18], eax
            fild dword ptr [esp + 0x18]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esi + 0x30]
            jmp L0047954e
    L00479548:
            fld dword ptr ds:[0x58a118]
    L0047954e:
            mov eax, dword ptr [esp + 0x28]
            fadd dword ptr [esi + 0x3c]
            cmp eax, ebp
            je L0047957e
            fld st(0)
            fld st(1)
            fxch st(1)
            fstp dword ptr [esi + 0x24]
            fcomp dword ptr [edi + 0x28]
            fnstsw ax
            test ah, 1
            je L00479575
            mov dword ptr [esi + 0x20], 1
            jmp L004795db
    L00479575:
            mov dword ptr [esi + 0x20], 2
            jmp L004795db
    L0047957e:
            mov eax, dword ptr [esi + 0x20]
            cmp eax, ebp
            jne L004795a3
            mov ecx, dword ptr [esi + 0xc]
            lea eax, [esi + 0x38]
            add ecx, 0x50
            mov edx, dword ptr [eax]
            mov dword ptr [ecx], edx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [ecx + 4], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [ecx + 8], eax
            fstp dword ptr [edi + 0x28]
            jmp L004795fb
    L004795a3:
            fcom dword ptr [esi + 0x24]
            cmp eax, 1
            fnstsw ax
            jne L004795d3
            test ah, 1
            je L004795f9
            mov edx, dword ptr [esi + 0xc]
            lea ecx, [esi + 0x38]
            add edx, 0x50
            mov dword ptr [esi + 0x20], ebp
            mov eax, dword ptr [ecx]
            mov dword ptr [edx], eax
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [edx + 4], eax
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [edx + 8], ecx
            fstp dword ptr [edi + 0x28]
            jmp L004795fb
    L004795d3:
            test ah, 0x41
            jne L004795f9
            mov dword ptr [esi + 0x20], ebp
    L004795db:
            mov eax, dword ptr [esi + 0xc]
            lea edx, [esi + 0x38]
            add eax, 0x50
            mov ecx, dword ptr [edx]
            mov dword ptr [eax], ecx
            mov ecx, dword ptr [edx + 4]
            mov dword ptr [eax + 4], ecx
            mov edx, dword ptr [edx + 8]
            mov dword ptr [eax + 8], edx
            fstp dword ptr [edi + 0x28]
            jmp L004795fb
    L004795f9:
            fstp st(0)
    L004795fb:
            fld dword ptr [esi + 0x34]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479860
            mov eax, dword ptr [esi + 0x1c]
            cmp eax, 5
            jne L00479651
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00479646
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], ebp
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fmul dword ptr [esi + 0x34]
            jmp L004797b3
    L00479646:
            fld qword ptr ds:[0x58a130]
            jmp L004797b3
    L00479651:
            cmp eax, 3
            jne L00479661
            fld dword ptr [esi + 0x28]
            fmul dword ptr [esi + 0x34]
            jmp L004797b3
    L00479661:
            cmp eax, 4
            jne L0047966e
            fld dword ptr [esi + 0x28]
            jmp L004797b3
    L0047966e:
            cmp eax, ebp
            jne L004796cc
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004797ad
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], ebp
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L004796be
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x34]
            jmp L004797b3
    L004796be:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x34]
            jmp L004797b3
    L004796cc:
            cmp eax, 2
            jne L00479701
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], ebp
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fadd st(0), st(0)
            fld dword ptr [esi + 0x28]
            fcompp
            fld dword ptr [esi + 0x34]
            fnstsw ax
            test ah, 1
            je L004797b3
            fchs
            jmp L004797b3
    L00479701:
            cmp eax, 6
            jne L00479757
            mov edx, dword ptr [esi + 0x28]
            xor ecx, ecx
            xor eax, eax
            mov dword ptr [esp + 0x14], ebp
            mov cl, byte ptr [edx]
            cmp ecx, ebp
            mov dword ptr [esp + 0x18], ecx
            jle L0047974f
            mov ecx, dword ptr [edx + 0x24]
            mov edi, dword ptr [ecx + 0x18cc]
    L00479724:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            test ebx, edi
            je L0047973e
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L0047973e:
            mov ecx, dword ptr [esp + 0x18]
            inc eax
            cmp eax, ecx
            jl L00479724
            mov edi, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x14], ebp
    L0047974f:
            fild dword ptr [esp + 0x14]
            xor ebp, ebp
            jmp L004797b3
    L00479757:
            fld dword ptr [esi + 0x28]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004797ad
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], ebp
            fild qword ptr [esp + 0x18]
            fld dword ptr [esi + 0x28]
            call _CIfmod
            fdiv dword ptr [esi + 0x28]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x24], eax
            fild dword ptr [esp + 0x24]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esi + 0x34]
            jmp L004797b3
    L004797ad:
            fld dword ptr ds:[0x58a118]
    L004797b3:
            mov eax, dword ptr [esp + 0x28]
            fadd dword ptr [esi + 0x40]
            cmp eax, ebp
            je L004797e3
            fld st(0)
            fld st(1)
            fxch st(1)
            fstp dword ptr [esi + 0x24]
            fcomp dword ptr [edi + 0x2c]
            fnstsw ax
            test ah, 1
            je L004797da
            mov dword ptr [esi + 0x20], 1
            jmp L00479840
    L004797da:
            mov dword ptr [esi + 0x20], 2
            jmp L00479840
    L004797e3:
            mov eax, dword ptr [esi + 0x20]
            cmp eax, ebp
            jne L00479808
            mov ecx, dword ptr [esi + 0xc]
            lea eax, [esi + 0x38]
            add ecx, 0x50
            mov edx, dword ptr [eax]
            mov dword ptr [ecx], edx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [ecx + 4], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [ecx + 8], eax
            fstp dword ptr [edi + 0x2c]
            jmp L00479860
    L00479808:
            fcom dword ptr [esi + 0x24]
            cmp eax, 1
            fnstsw ax
            jne L00479838
            test ah, 1
            je L0047985e
            mov edx, dword ptr [esi + 0xc]
            lea ecx, [esi + 0x38]
            add edx, 0x50
            mov dword ptr [esi + 0x20], ebp
            mov eax, dword ptr [ecx]
            mov dword ptr [edx], eax
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [edx + 4], eax
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [edx + 8], ecx
            fstp dword ptr [edi + 0x2c]
            jmp L00479860
    L00479838:
            test ah, 0x41
            jne L0047985e
            mov dword ptr [esi + 0x20], ebp
    L00479840:
            mov eax, dword ptr [esi + 0xc]
            lea edx, [esi + 0x38]
            add eax, 0x50
            mov ecx, dword ptr [edx]
            mov dword ptr [eax], ecx
            mov ecx, dword ptr [edx + 4]
            mov dword ptr [eax + 4], ecx
            mov edx, dword ptr [edx + 8]
            mov dword ptr [eax + 8], edx
            fstp dword ptr [edi + 0x2c]
            jmp L00479860
    L0047985e:
            fstp st(0)
    L00479860:
            mov eax, dword ptr [esi + 0xc]
            add eax, 0x50
            add esi, 0x50
            mov ecx, dword ptr [eax]
            mov dword ptr [esi], ecx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esi + 4], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esi + 8], eax
    L00479879:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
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
            nop
            nop
            nop
    }
}
