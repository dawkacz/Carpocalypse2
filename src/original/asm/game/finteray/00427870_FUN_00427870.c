/* Original assembly of FUN_00427870. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00427870
int C2_NAKED C2_HOOK_FASTCALL FUN_00427870(tPhysics_object* pObject1, tPhysics_object* pObject2, tPhysics_shape* pShape1, tPhysics_shape* pShape2, const br_vector3* pVertices1, const br_vector3* pVertices2, int pCount1, int pCount2, void* pRecords, int pRecord_count, undefined4 pArg11) {
    __asm {
            sub esp, 0xc8
            push ebx
            push ebp
            mov dword ptr [esp + 0x10], edx
            mov al, 0xff
            push esi
            push edi
            mov edx, ecx
            mov byte ptr [esp + 0x13], al
            mov byte ptr [esp + 0x12], al
            mov eax, dword ptr [esp + 0xf0]
            xor edi, edi
            xor ecx, ecx
            cmp eax, edi
            mov dword ptr [esp + 0x14], edx
            mov ebp, 1
            jle L00427a14
            mov eax, dword ptr [esp + 0xdc]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x10]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x18]
            fxch st(5)
            fsub dword ptr [gFLOAT_00589a10]
            fxch st(4)
            fsub dword ptr [gFLOAT_00589a10]
            fxch st(3)
            fsub dword ptr [gFLOAT_00589a10]
            fxch st(2)
            fsub dword ptr [gFLOAT_00589a14]
            fxch st(1)
            fsub dword ptr [gFLOAT_00589a14]
            fxch st(5)
            fsub dword ptr [gFLOAT_00589a14]
            fxch st(4)
            fxch st(5)
            fxch st(3)
            fxch st(4)
            fxch st(2)
            fxch st(3)
            fxch st(1)
            fxch st(2)
            mov eax, dword ptr [esp + 0xe8]
            lea esi, [eax + 4]
            jmp L0042790d
    L0042790b:
            xor edi, edi
    L0042790d:
            fld dword ptr [esi - 4]
            fcomp st(6)
            fnstsw ax
            test ah, 1
            je L00427929
            fld dword ptr [esi + 8]
            fcomp st(6)
            mov dword ptr [esp + 0x20], ebp
            fnstsw ax
            test ah, 1
            jne L0042792d
    L00427929:
            mov dword ptr [esp + 0x20], edi
    L0042792d:
            _emit 0xd9
        _emit 0x06
            fcomp st(5)
            fnstsw ax
            test ah, 1
            je L00427948
            fld dword ptr [esi + 0xc]
            fcomp st(5)
            mov dword ptr [esp + 0x24], ebp
            fnstsw ax
            test ah, 1
            jne L0042794c
    L00427948:
            mov dword ptr [esp + 0x24], edi
    L0042794c:
            fld dword ptr [esi + 4]
            fcomp st(4)
            fnstsw ax
            test ah, 1
            je L00427968
            fld dword ptr [esi + 0x10]
            fcomp st(4)
            mov dword ptr [esp + 0x1c], ebp
            fnstsw ax
            test ah, 1
            jne L0042796c
    L00427968:
            mov dword ptr [esp + 0x1c], edi
    L0042796c:
            fld dword ptr [esi - 4]
            fcomp st(3)
            fnstsw ax
            test ah, 0x41
            jne L00427988
            fld dword ptr [esi + 8]
            fcomp st(3)
            fnstsw ax
            test ah, 0x41
            jne L00427988
            mov ebx, ebp
            jmp L0042798a
    L00427988:
            xor ebx, ebx
    L0042798a:
            _emit 0xd9
        _emit 0x06
            fcomp st(2)
            fnstsw ax
            test ah, 0x41
            jne L004279a5
            fld dword ptr [esi + 0xc]
            fcomp st(2)
            fnstsw ax
            test ah, 0x41
            jne L004279a5
            mov edx, ebp
            jmp L004279a7
    L004279a5:
            xor edx, edx
    L004279a7:
            fcom dword ptr [esi + 4]
            fnstsw ax
            test ah, 1
            je L004279bf
            fcom dword ptr [esi + 0x10]
            fnstsw ax
            test ah, 1
            je L004279bf
            mov eax, ebp
            jmp L004279c1
    L004279bf:
            xor eax, eax
    L004279c1:
            shl al, 1
            add al, dl
            mov dl, byte ptr [esp + 0x20]
            shl al, 1
            add al, bl
            mov bl, byte ptr [esp + 0x1c]
            shl al, 1
            add al, bl
            mov bl, byte ptr [esp + 0x24]
            shl al, 1
            add al, bl
            mov bl, byte ptr [esp + 0x12]
            shl al, 1
            add al, dl
            add esi, 0x18
            mov byte ptr [esp + ecx + 0x58], al
            and bl, al
            mov eax, dword ptr [esp + 0xf0]
            inc ecx
            cmp ecx, eax
            mov byte ptr [esp + 0x12], bl
            jl L0042790b
            fstp st(0)
            fstp st(0)
            mov edx, dword ptr [esp + 0x14]
            xor edi, edi
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L00427a14:
            mov al, byte ptr [esp + 0x12]
            test al, al
            je L00427a30
            mov eax, dword ptr [esp + 0xf8]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc8
            ret 0x24
    L00427a30:
            mov eax, dword ptr [esp + 0xec]
            xor ecx, ecx
            cmp eax, edi
            jle L00427bb0
            mov eax, dword ptr [esp + 0xe0]
            mov edx, dword ptr [esp + 0xe4]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x10]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0x18]
            fxch st(5)
            fsub dword ptr [gFLOAT_00589a10]
            fxch st(4)
            fsub dword ptr [gFLOAT_00589a10]
            fxch st(3)
            fsub dword ptr [gFLOAT_00589a10]
            fxch st(2)
            fsub dword ptr [gFLOAT_00589a14]
            fxch st(1)
            fsub dword ptr [gFLOAT_00589a14]
            fxch st(5)
            fsub dword ptr [gFLOAT_00589a14]
            fxch st(4)
            fxch st(5)
            fxch st(3)
            fxch st(4)
            fxch st(2)
            fxch st(3)
            fxch st(1)
            fxch st(2)
            lea esi, [edx + 4]
            jmp L00427aa8
    L00427aa6:
            xor edi, edi
    L00427aa8:
            fld dword ptr [esi - 4]
            fcomp st(6)
            fnstsw ax
            test ah, 1
            je L00427ac4
            fld dword ptr [esi + 8]
            fcomp st(6)
            mov dword ptr [esp + 0x1c], ebp
            fnstsw ax
            test ah, 1
            jne L00427ac8
    L00427ac4:
            mov dword ptr [esp + 0x1c], edi
    L00427ac8:
            _emit 0xd9
        _emit 0x06
            fcomp st(5)
            fnstsw ax
            test ah, 1
            je L00427ae3
            fld dword ptr [esi + 0xc]
            fcomp st(5)
            mov dword ptr [esp + 0x24], ebp
            fnstsw ax
            test ah, 1
            jne L00427ae7
    L00427ae3:
            mov dword ptr [esp + 0x24], edi
    L00427ae7:
            fld dword ptr [esi + 4]
            fcomp st(4)
            fnstsw ax
            test ah, 1
            je L00427b03
            fld dword ptr [esi + 0x10]
            fcomp st(4)
            mov dword ptr [esp + 0x20], ebp
            fnstsw ax
            test ah, 1
            jne L00427b07
    L00427b03:
            mov dword ptr [esp + 0x20], edi
    L00427b07:
            fld dword ptr [esi - 4]
            fcomp st(3)
            fnstsw ax
            test ah, 0x41
            jne L00427b23
            fld dword ptr [esi + 8]
            fcomp st(3)
            fnstsw ax
            test ah, 0x41
            jne L00427b23
            mov ebx, ebp
            jmp L00427b25
    L00427b23:
            xor ebx, ebx
    L00427b25:
            _emit 0xd9
        _emit 0x06
            fcomp st(2)
            fnstsw ax
            test ah, 0x41
            jne L00427b40
            fld dword ptr [esi + 0xc]
            fcomp st(2)
            fnstsw ax
            test ah, 0x41
            jne L00427b40
            mov edx, ebp
            jmp L00427b42
    L00427b40:
            xor edx, edx
    L00427b42:
            fcom dword ptr [esi + 4]
            fnstsw ax
            test ah, 1
            je L00427b5a
            fcom dword ptr [esi + 0x10]
            fnstsw ax
            test ah, 1
            je L00427b5a
            mov eax, ebp
            jmp L00427b5c
    L00427b5a:
            xor eax, eax
    L00427b5c:
            shl al, 1
            add al, dl
            mov dl, byte ptr [esp + 0x1c]
            shl al, 1
            add al, bl
            mov bl, byte ptr [esp + 0x20]
            shl al, 1
            add al, bl
            mov bl, byte ptr [esp + 0x24]
            shl al, 1
            add al, bl
            mov bl, byte ptr [esp + 0x13]
            shl al, 1
            add al, dl
            add esi, 0x18
            mov byte ptr [esp + ecx + 0x98], al
            and bl, al
            mov eax, dword ptr [esp + 0xec]
            inc ecx
            cmp ecx, eax
            mov byte ptr [esp + 0x13], bl
            jl L00427aa6
            fstp st(0)
            fstp st(0)
            mov edx, dword ptr [esp + 0x14]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L00427bb0:
            mov al, byte ptr [esp + 0x13]
            test al, al
            je L00427bcc
            mov eax, dword ptr [esp + 0xf8]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc8
            ret 0x24
    L00427bcc:
            mov esi, dword ptr [esp + 0xf8]
            mov ecx, dword ptr [edx + 0x19c]
            mov ebx, dword ptr [esp + 0xfc]
            mov edi, dword ptr [esp + 0xf4]
            mov eax, 0x100
            mov ebp, esi
            test ecx, eax
            mov dword ptr [esp + 0x20], ebp
            jne L00427c06
            mov ecx, dword ptr [esp + 0x18]
            test dword ptr [ecx + 0x19c], eax
            je L00427eb7
    L00427c06:
            fld dword ptr [edx + 0x30]
            fld dword ptr [edx + 0x34]
            fld dword ptr [edx + 0x38]
            fxch st(2)
            fadd dword ptr [edx + 0x24]
            fxch st(1)
            fadd dword ptr [edx + 0x28]
            fxch st(2)
            fadd dword ptr [edx + 0x2c]
            fld st(1)
            fmul dword ptr [gFLOAT_00589a1c]
            fxch st(3)
            fst dword ptr [esp + 0x38]
            fmul dword ptr [gFLOAT_00589a1c]
            fxch st(1)
            fst dword ptr [esp + 0x3c]
            fmul dword ptr [gFLOAT_00589a1c]
            fxch st(3)
            fstp dword ptr [esp + 0x34]
            lea eax, [edx + 0x8c]
            lea edx, [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            mov dword ptr [esp + 0x24], eax
            push eax
            lea eax, [esp + 0x44]
            push edx
            push eax
            mov dword ptr [esp + 0x28], 0
            fstp st(0)
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x24]
            add esp, 0xc
            fld dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x48]
            fxch st(2)
            fsub dword ptr [ecx + 0xb0]
            fxch st(1)
            fsub dword ptr [ecx + 0xb4]
            fxch st(2)
            fsub dword ptr [ecx + 0xb8]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            lea ebp, [ecx + 0x8c]
            lea edx, [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            push ebp
            lea eax, [esp + 0x38]
            fstp dword ptr [esp + 0x58]
            push edx
            push eax
            call BrMatrix34TApplyV
            mov edx, dword ptr [esp + 0x24]
            fld dword ptr [edx + 0x34]
            fld dword ptr [edx + 0x30]
            fadd dword ptr [edx + 0x24]
            fxch st(1)
            fadd dword ptr [edx + 0x28]
            fld dword ptr [edx + 0x38]
            fadd dword ptr [edx + 0x2c]
            fxch st(2)
            fmul dword ptr [gFLOAT_00589a1c]
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a1c]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x44]
            fxch st(4)
            fmul dword ptr [gFLOAT_00589a1c]
            fld dword ptr [esp + 0x48]
            fxch st(2)
            fsubrp st(4), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fxch st(3)
            fsub dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fxch st(2)
            fsub dword ptr [esp + 0x3c]
            add esp, 0xc
            fld st(1)
            fmul st(0), st(2)
            fld st(3)
            fmul st(0), st(4)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_005899a8]
            fxch st(2)
            fxch st(3)
            fxch st(2)
            fnstsw ax
            test ah, 0x41
            jne L00427d73
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x30]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L00427d93
    L00427d73:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x28], 0x3f800000
            mov dword ptr [esp + 0x2c], 0
            mov dword ptr [esp + 0x30], 0
    L00427d93:
            lea ecx, [esp + 0x28]
            lea eax, [esp + 0x1c]
            push ecx
            lea ecx, [esp + 0x9c]
            push eax
            mov eax, dword ptr [esp + 0xec]
            push ecx
            mov ecx, dword ptr [esp + 0xec]
            push ebx
            push esi
            push edi
            push eax
            mov eax, dword ptr [esp + 0xf8]
            push ecx
            mov ecx, dword ptr [esp + 0x34]
            push eax
            call FUN_00427fd0
            mov esi, eax
            lea edx, [esp + 0x28]
            mov ecx, dword ptr [esp + 0x24]
            lea eax, [esp + 0x40]
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyV
            add esp, 0xc
            lea ecx, [esp + 0x40]
            lea edx, [esp + 0x28]
            push ebp
            push ecx
            push edx
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x34]
            fchs
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            add esp, 0xc
            lea eax, [esp + 0x28]
            lea ecx, [esp + 0x1c]
            lea edx, [esp + 0x58]
            push eax
            mov eax, dword ptr [esp + 0xec]
            push ecx
            mov ecx, dword ptr [esp + 0xe4]
            fchs
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            push edx
            mov edx, dword ptr [esp + 0xec]
            push ebx
            push esi
            push edi
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x38]
            fchs
            fstp dword ptr [esp + 0x50]
            push edx
            mov edx, dword ptr [esp + 0x38]
            call FUN_00427fd0
            mov esi, eax
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            je L00427eaf
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x18]
            mov edx, 0x200
            mov ebx, dword ptr [eax + 0x19c]
            or ebx, edx
            mov dword ptr [eax + 0x19c], ebx
            mov edi, dword ptr [ecx + 0x19c]
            or edi, edx
            mov dword ptr [ecx + 0x19c], edi
            mov eax, dword ptr [eax + 0x228]
            test eax, eax
            je L00427ea0
            cmp eax, dword ptr [ecx + 0x228]
            jne L00427ea0
            mov eax, dword ptr [esp + 0x20]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc8
            ret 0x24
    L00427ea0:
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc8
            ret 0x24
    L00427eaf:
            mov ebp, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x14]
    L00427eb7:
            mov eax, dword ptr [esp + 0xe0]
            cmp dword ptr [eax], 2
            je L00427f01
            mov edx, dword ptr [esp + 0xec]
            lea ecx, [esp + 0x98]
            push ecx
            mov ecx, dword ptr [esp + 0xe8]
            push ebx
            push esi
            push edi
            push edx
            mov edx, dword ptr [esp + 0xf0]
            push ecx
            mov ecx, dword ptr [esp + 0x2c]
            push eax
            push edx
            mov edx, dword ptr [esp + 0x38]
            call FUN_00428530
            mov esi, eax
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0xe0]
    L00427f01:
            mov ecx, dword ptr [esp + 0xdc]
            cmp dword ptr [ecx], 2
            je L00427f4b
            lea ecx, [esp + 0x58]
            push ecx
            mov ecx, dword ptr [esp + 0xf4]
            push ebx
            push esi
            push edi
            push ecx
            mov ecx, dword ptr [esp + 0xfc]
            push ecx
            mov ecx, dword ptr [esp + 0xf4]
            push ecx
            mov ecx, dword ptr [esp + 0x34]
            push eax
            call FUN_00428530
            mov esi, eax
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0xe0]
            mov ecx, dword ptr [esp + 0xdc]
    L00427f4b:
            test esi, esi
            je L00427f94
            lea ebp, [ebp + ebp*2]
            shl ebp, 5
            cmp edx, dword ptr [ebp + edi + 4]
            je L00427f94
            lea ebp, [esp + 0x98]
            push ebp
            lea ebp, [esp + 0x5c]
            push ebp
            push ebx
            push esi
            mov esi, dword ptr [esp + 0xf4]
            push edi
            push esi
            mov esi, dword ptr [esp + 0x100]
            push esi
            push ecx
            mov ecx, dword ptr [esp + 0x38]
            push eax
            call FUN_004287a0
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc8
            ret 0x24
    L00427f94:
            lea edx, [esp + 0x58]
            push edx
            lea edx, [esp + 0x9c]
            push edx
            mov edx, dword ptr [esp + 0xf0]
            push ebx
            push esi
            push edi
            push edx
            mov edx, dword ptr [esp + 0xfc]
            push edx
            mov edx, dword ptr [esp + 0x34]
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x38]
            call FUN_004287a0
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc8
            ret 0x24
    }
}
