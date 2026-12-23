/* Original assembly of ActorBoxPick. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045f8c0
int C2_NAKED C2_HOOK_FASTCALL ActorBoxPick(tBounds* bnds, br_actor* ap, br_model* model, br_material* material, tFace_ref* face_list, int max_face, br_matrix34* pMat, tWorld_callbacks* pWorld_callbacks) {
    __asm {
    L0045f8c0:
            sub esp, 0x12c
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            xor ebp, ebp
            mov ebx, ecx
            mov dword ptr [esp + 0x30], 1
            mov eax, dword ptr [edi + 0x18]
            test eax, eax
            je L0045f8e5
            mov dword ptr [esp + 0x10], eax
            jmp L0045f8f0
    L0045f8e5:
            mov eax, dword ptr [esp + 0x140]
            mov dword ptr [esp + 0x10], eax
    L0045f8f0:
            mov ecx, dword ptr [edi + 0x1c]
            test ecx, ecx
            jne L0045f8fe
            mov ecx, dword ptr [esp + 0x144]
    L0045f8fe:
            mov dword ptr [esp + 0x14], ecx
            mov cl, byte ptr [edi + 0x20]
            cmp cl, 1
            jne L0045f91e
            mov eax, dword ptr [esp + 0x14c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x12c
            ret 0x18
    L0045f91e:
            mov ecx, dword ptr [edi + 0x14]
            test ecx, ecx
            je L0045fe6d
            cmp byte ptr [ecx], 0x26
            jne L0045fe6d
            test eax, eax
            jne L0045f94a
            mov eax, dword ptr [esp + 0x14c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x12c
            ret 0x18
    L0045f94a:
            mov ecx, dword ptr [edi + 8]
            test ecx, ecx
            jne L0045fcf0
            cmp byte ptr [edi + 0x12], 1
            jne L0045fef8
            fld dword ptr [eax + 0x34]
            fld dword ptr [eax + 0x3c]
            fld dword ptr [edi + 0x44]
            fxch st(2)
            fmul dword ptr [edi + 0x2c]
            lea ecx, [eax + 0x34]
            fld dword ptr [ecx + 4]
            fld dword ptr [edi + 0x38]
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [ecx]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ecx + 0x10]
            fsub dword ptr [ecx + 4]
            fstp dword ptr [esp + 0x1c]
            fxch st(4)
            fmulp st(3), st(0)
            fld dword ptr [edi + 0x2c]
            fld dword ptr [ecx + 0x14]
            fsub dword ptr [ecx + 8]
            fstp dword ptr [esp + 0x20]
            fxch st(3)
            faddp st(2), st(0)
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(1)
            fcomp dword ptr [gUNK_00589fac]
            fxch st(1)
            faddp st(1), st(0)
            fnstsw ax
            fadd dword ptr [edi + 0x50]
            test ah, 0x41
            jne L0045f9c1
            fld dword ptr [esp + 0x18]
            fmul dword ptr [edi + 0x2c]
            jmp L0045f9c7
    L0045f9c1:
            fld dword ptr [gUNK_00589fac]
    L0045f9c7:
            fld dword ptr [edi + 0x38]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x41
            jne L0045f9e0
            fld dword ptr [edi + 0x38]
            fmul dword ptr [esp + 0x1c]
            jmp L0045f9e6
    L0045f9e0:
            fld dword ptr [gUNK_00589fac]
    L0045f9e6:
            fld dword ptr [edi + 0x44]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x41
            jne L0045f9ff
            fld dword ptr [edi + 0x44]
            fmul dword ptr [esp + 0x20]
            jmp L0045fa05
    L0045f9ff:
            fld dword ptr [gUNK_00589fac]
    L0045fa05:
            fld st(3)
            fadd st(0), st(1)
            fadd st(0), st(2)
            fadd st(0), st(3)
            fcomp dword ptr [ebx + 0x2c]
            fstp st(0)
            fnstsw ax
            fstp st(0)
            test ah, 1
            fstp st(0)
            jne L0045fcda
            fld dword ptr [edi + 0x2c]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L0045fa3a
            fld dword ptr [esp + 0x18]
            fmul dword ptr [edi + 0x2c]
            jmp L0045fa40
    L0045fa3a:
            fld dword ptr [gUNK_00589fac]
    L0045fa40:
            fld dword ptr [edi + 0x38]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L0045fa59
            fld dword ptr [edi + 0x38]
            fmul dword ptr [esp + 0x1c]
            jmp L0045fa5f
    L0045fa59:
            fld dword ptr [gUNK_00589fac]
    L0045fa5f:
            fld dword ptr [edi + 0x44]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L0045fa78
            fld dword ptr [edi + 0x44]
            fmul dword ptr [esp + 0x20]
            jmp L0045fa7e
    L0045fa78:
            fld dword ptr [gUNK_00589fac]
    L0045fa7e:
            fxch st(3)
            fadd st(0), st(3)
            fadd st(0), st(1)
            fadd st(0), st(2)
            fcomp dword ptr [ebx + 0x38]
            fxch st(2)
            fstp st(0)
            fxch st(1)
            fstp st(0)
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L0045fef8
            fld dword ptr [ecx + 8]
            fld dword ptr [edi + 0x34]
            fld dword ptr [edi + 0x4c]
            fld dword ptr [ecx + 4]
            fld dword ptr [edi + 0x40]
            fxch st(3)
            fmul dword ptr [ecx]
            fxch st(4)
            fmulp st(2), st(0)
            fmulp st(2), st(0)
            faddp st(2), st(0)
            fld dword ptr [edi + 0x34]
            fcomp dword ptr [gUNK_00589fac]
            faddp st(1), st(0)
            fnstsw ax
            fadd dword ptr [edi + 0x58]
            test ah, 0x41
            jne L0045fad7
            fld dword ptr [edi + 0x34]
            fmul dword ptr [esp + 0x18]
            jmp L0045fadd
    L0045fad7:
            fld dword ptr [gUNK_00589fac]
    L0045fadd:
            fld dword ptr [edi + 0x40]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x41
            jne L0045faf6
            fld dword ptr [edi + 0x40]
            fmul dword ptr [esp + 0x1c]
            jmp L0045fafc
    L0045faf6:
            fld dword ptr [gUNK_00589fac]
    L0045fafc:
            fld dword ptr [edi + 0x4c]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x41
            jne L0045fb15
            fld dword ptr [edi + 0x4c]
            fmul dword ptr [esp + 0x20]
            jmp L0045fb1b
    L0045fb15:
            fld dword ptr [gUNK_00589fac]
    L0045fb1b:
            fld st(3)
            fadd st(0), st(1)
            fadd st(0), st(2)
            fadd st(0), st(3)
            fcomp dword ptr [ebx + 0x34]
            fstp st(0)
            fnstsw ax
            fstp st(0)
            test ah, 1
            fstp st(0)
            jne L0045fcda
            fld dword ptr [edi + 0x34]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L0045fb50
            fld dword ptr [edi + 0x34]
            fmul dword ptr [esp + 0x18]
            jmp L0045fb56
    L0045fb50:
            fld dword ptr [gUNK_00589fac]
    L0045fb56:
            fld dword ptr [edi + 0x40]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L0045fb6f
            fld dword ptr [edi + 0x40]
            fmul dword ptr [esp + 0x1c]
            jmp L0045fb75
    L0045fb6f:
            fld dword ptr [gUNK_00589fac]
    L0045fb75:
            fld dword ptr [edi + 0x4c]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L0045fb8e
            fld dword ptr [edi + 0x4c]
            fmul dword ptr [esp + 0x20]
            jmp L0045fb94
    L0045fb8e:
            fld dword ptr [gUNK_00589fac]
    L0045fb94:
            fxch st(3)
            fadd st(0), st(3)
            fadd st(0), st(1)
            fadd st(0), st(2)
            fcomp dword ptr [ebx + 0x40]
            fxch st(2)
            fstp st(0)
            fxch st(1)
            fstp st(0)
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L0045fef8
            fld dword ptr [ecx + 8]
            fld dword ptr [edi + 0x30]
            fld dword ptr [edi + 0x48]
            fld dword ptr [ecx + 4]
            fld dword ptr [edi + 0x3c]
            fxch st(3)
            fmul dword ptr [ecx]
            fxch st(4)
            fmulp st(2), st(0)
            fmulp st(2), st(0)
            faddp st(2), st(0)
            fld dword ptr [edi + 0x30]
            fcomp dword ptr [gUNK_00589fac]
            faddp st(1), st(0)
            fnstsw ax
            fadd dword ptr [edi + 0x54]
            test ah, 0x41
            jne L0045fbed
            fld dword ptr [edi + 0x30]
            fmul dword ptr [esp + 0x18]
            jmp L0045fbf3
    L0045fbed:
            fld dword ptr [gUNK_00589fac]
    L0045fbf3:
            fld dword ptr [edi + 0x3c]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x41
            jne L0045fc0c
            fld dword ptr [edi + 0x3c]
            fmul dword ptr [esp + 0x1c]
            jmp L0045fc12
    L0045fc0c:
            fld dword ptr [gUNK_00589fac]
    L0045fc12:
            fld dword ptr [edi + 0x48]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x41
            jne L0045fc2b
            fld dword ptr [edi + 0x48]
            fmul dword ptr [esp + 0x20]
            jmp L0045fc31
    L0045fc2b:
            fld dword ptr [gUNK_00589fac]
    L0045fc31:
            fld st(3)
            fadd st(0), st(1)
            fadd st(0), st(2)
            fadd st(0), st(3)
            fcomp dword ptr [ebx + 0x30]
            fstp st(0)
            fnstsw ax
            fstp st(0)
            test ah, 1
            fstp st(0)
            jne L0045fcda
            fld dword ptr [edi + 0x30]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L0045fc66
            fld dword ptr [edi + 0x30]
            fmul dword ptr [esp + 0x18]
            jmp L0045fc6c
    L0045fc66:
            fld dword ptr [gUNK_00589fac]
    L0045fc6c:
            fld dword ptr [edi + 0x3c]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L0045fc85
            fld dword ptr [edi + 0x3c]
            fmul dword ptr [esp + 0x1c]
            jmp L0045fc8b
    L0045fc85:
            fld dword ptr [gUNK_00589fac]
    L0045fc8b:
            fld dword ptr [edi + 0x48]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L0045fca4
            fld dword ptr [edi + 0x48]
            fmul dword ptr [esp + 0x20]
            jmp L0045fcaa
    L0045fca4:
            fld dword ptr [gUNK_00589fac]
    L0045fcaa:
            fxch st(3)
            fadd st(0), st(3)
            fadd st(0), st(1)
            fadd st(0), st(2)
            fcomp dword ptr [ebx + 0x3c]
            fxch st(2)
            fstp st(0)
            fxch st(1)
            fstp st(0)
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L0045fcf0
            mov eax, dword ptr [esp + 0x14c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x12c
            ret 0x18
    L0045fcda:
            fstp st(0)
            mov eax, dword ptr [esp + 0x14c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x12c
            ret 0x18
    L0045fcf0:
            mov eax, dword ptr [esp + 0x150]
            lea esi, [edi + 0x2c]
            test eax, eax
            jne L0045fd07
            mov dword ptr [esp + 0x150], esi
            jmp L0045fd27
    L0045fd07:
            push eax
            lea edx, [esp + 0xb0]
            push esi
            push edx
            call BrMatrix34Mul
            lea eax, [esp + 0xb8]
            add esp, 0xc
            mov dword ptr [esp + 0x150], eax
    L0045fd27:
            lea ecx, [esp + 0x7c]
            push esi
            push ecx
            call BrMatrix34LPInverse
            mov eax, dword ptr [ebx]
            add esp, 8
            lea edx, [esp + 0x7c]
            lea ecx, [esp + 0x10c]
            push edx
            push eax
            push ecx
            call BrMatrix34Mul
            mov ecx, dword ptr [ebx + 8]
            lea eax, [ebx + 4]
            lea edx, [esp + 0x118]
            mov dword ptr [esp + 0x40], eax
            mov eax, dword ptr [eax]
            mov dword ptr [esp + 0x44], edx
            mov edx, dword ptr [ebx + 0xc]
            mov dword ptr [esp + 0x48], eax
            mov eax, dword ptr [ebx + 0x10]
            mov dword ptr [esp + 0x4c], ecx
            mov ecx, dword ptr [ebx + 0x14]
            mov dword ptr [esp + 0x50], edx
            mov edx, dword ptr [ebx + 0x18]
            add esp, 0xc
            mov dword ptr [esp + 0x48], eax
            mov dword ptr [esp + 0x4c], ecx
            lea eax, [esp + 0x7c]
            mov dword ptr [esp + 0x50], edx
            lea ecx, [ebx + 0x1c]
            push eax
            lea edx, [esp + 0x58]
            push ecx
            push edx
            call BrMatrix34ApplyP
            mov ecx, dword ptr [esp + 0x44]
            mov eax, dword ptr [ebx + 0x28]
            add esp, 0xc
            lea edx, [esp + 0x3c]
            mov dword ptr [esp + 0x60], eax
            push ecx
            lea ecx, [esp + 0x68]
            call GetNewBoundingBox
            mov edx, dword ptr [edi + 0x14]
            mov al, byte ptr [edx + 1]
            cmp al, 0x30
            jl L0045fe65
            cmp al, 0x39
            jg L0045fe65
            mov eax, dword ptr [esp + 0x10]
            lea ecx, [esp + 0x64]
            lea edx, [eax + 0x34]
            call BoundsOverlapTest__finteray
            test eax, eax
            je L0045fef8
            mov ecx, dword ptr [ebx]
            lea edx, [esp + 0x7c]
            push ecx
            push edx
            call BrMatrix34LPInverse
            add esp, 8
            lea eax, [esp + 0x7c]
            lea ecx, [esp + 0xdc]
            push eax
            push esi
            push ecx
            call BrMatrix34Mul
            add esp, 0xc
            lea edx, [esp + 0xdc]
            lea ecx, [esp + 0x18]
            push edx
            mov edx, dword ptr [edi + 0x18]
            add edx, 0x34
            call GetNewBoundingBox
            lea ecx, [esp + 0x18]
            mov edx, dword ptr [esp + 0x34]
            call BoundsOverlapTest__finteray
            test eax, eax
            je L0045fef8
            mov eax, dword ptr [esp + 0x154]
            test eax, eax
            je L0045fe65
            mov eax, dword ptr [eax + 0x10]
            test eax, eax
            je L0045fe65
            mov ecx, edi
            call eax
            test eax, eax
            je L0045fe65
            mov eax, dword ptr [esp + 0x14c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x12c
            ret 0x18
    L0045fe65:
            mov eax, dword ptr [esp + 0x10]
            lea ebx, [esp + 0x38]
    L0045fe6d:
            mov cl, byte ptr [edi + 0x12]
            cmp cl, 1
            je L0045fef4
            cmp cl, 4
            jbe L0045fe8e
            cmp cl, 6
            ja L0045fe8e
            mov edx, dword ptr [edi + 0x5c]
            lea ecx, [ebx + 0x2c]
            call BoundsOverlapTest__finteray
            mov dword ptr [esp + 0x30], eax
    L0045fe8e:
            mov esi, dword ptr [esp + 0x14c]
    L0045fe95:
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            je L0045fee5
            mov edx, dword ptr [edi + 8]
            test edx, edx
            je L0045fee5
    L0045fea4:
            mov eax, dword ptr [esp + 0x154]
            mov ecx, dword ptr [esp + 0x150]
            push eax
            lea eax, [ebp + ebp*4]
            push ecx
            mov ecx, dword ptr [esp + 0x150]
            mov edi, dword ptr [edx]
            push esi
            shl eax, 4
            add eax, ecx
            mov ecx, dword ptr [esp + 0x20]
            push eax
            mov eax, dword ptr [esp + 0x20]
            push ecx
            push eax
            mov ecx, ebx
            call L0045f8c0
            sub esi, eax
            mov edx, edi
            add ebp, esi
            mov esi, eax
            test edi, edi
            jne L0045fea4
    L0045fee5:
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x12c
            ret 0x18
    L0045fef4:
            test eax, eax
            jne L0045ff0c
    L0045fef8:
            mov eax, dword ptr [esp + 0x14c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x12c
            ret 0x18
    L0045ff0c:
            mov eax, dword ptr [gActorBoxPick_StopGroovidelics]
            test eax, eax
            je L0045fe8e
            mov esi, dword ptr [esp + 0x10]
            lea ecx, [ebx + 0x2c]
            lea edx, [esi + 0x34]
            call BoundsOverlapTest__finteray
            test eax, eax
            je L0045fe8e
            mov ecx, dword ptr [esp + 0x150]
            mov ebp, dword ptr [esp + 0x14c]
            mov edx, dword ptr [esp + 0x148]
            mov eax, dword ptr [esp + 0x14]
            push ecx
            push ebp
            push edx
            push eax
            push esi
            mov edx, ebx
            mov ecx, edi
            call ModelPickBox
            mov esi, eax
            mov eax, dword ptr [esp + 0x150]
            test eax, eax
            je L0045ff80
            mov ecx, ebp
            sub ecx, esi
            je L0045ff80
            mov eax, dword ptr [esp + 0x154]
            test eax, eax
            je L0045ff80
            mov eax, dword ptr [eax + 0x14]
            test eax, eax
            je L0045ff80
            mov ecx, edi
            call eax
    L0045ff80:
            sub ebp, esi
            jmp L0045fe95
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
