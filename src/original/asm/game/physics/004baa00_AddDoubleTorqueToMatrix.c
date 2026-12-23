/* Original assembly of AddDoubleTorqueToMatrix. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004baa00
int C2_NAKED C2_HOOK_FASTCALL AddDoubleTorqueToMatrix(tPhysics_object* pObject) {
    __asm {
    L004baa00:
            sub esp, 0x40
            push ebp
            push esi
            mov esi, ecx
            xor ebp, ebp
            cmp esi, ebp
            mov dword ptr [esp + 0xc], 1
            je L004bae70
            push edi
            push ebx
    L004baa1b:
            cmp dword ptr [esi + 0x21c], 0x3f800000
            je L004baa4b
            fld dword ptr [esi + 8]
            fdiv dword ptr [esi + 0x21c]
            fstp dword ptr [esi + 8]
            fld dword ptr [esi + 0xc]
            fdiv dword ptr [esi + 0x21c]
            fstp dword ptr [esi + 0xc]
            fld dword ptr [esi + 0x10]
            fdiv dword ptr [esi + 0x21c]
            fstp dword ptr [esi + 0x10]
    L004baa4b:
            cmp dword ptr [esi + 0xf0], ebp
            je L004baa6a
            mov eax, dword ptr [esi + 0x19c]
            mov dword ptr [esi + 0xf0], ebp
            shr eax, 5
            and al, 1
            mov byte ptr [esi + 0xec], al
    L004baa6a:
            mov eax, dword ptr [esi + 0x19c]
            xor ebx, ebx
            mov ecx, eax
            and ah, 0xfe
            shr ecx, 1
            and ecx, 0x100
            or ecx, eax
            mov al, byte ptr [esi + 0xec]
            test al, al
            mov dword ptr [esi + 0x19c], ecx
            jne L004badeb
            mov al, byte ptr [esi + 0x1df]
            test al, al
            je L004baaad
            cmp dword ptr [esi + 0x1d8], esi
            jne L004baaad
            mov byte ptr [esi + 0x1df], bl
    L004baaad:
            fld dword ptr [esi + 0x1d0]
            fld dword ptr [esi + 0x1cc]
            fadd dword ptr [esi + 0x74]
            fxch st(1)
            fadd dword ptr [esi + 0x78]
            lea edi, [esi + 0x74]
            mov al, byte ptr [esi + 0x1dd]
            fld dword ptr [esi + 0x1d4]
            fadd dword ptr [esi + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fld st(1)
            fmulp st(2), st(0)
            fld dword ptr [esi + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmulp st(2), st(0)
            test al, al
            fld dword ptr [esi + 0x10]
            fxch st(3)
            fmul dword ptr [esi + 8]
            faddp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fdiv dword ptr [esi + 4]
            jne L004bab1f
            mov al, byte ptr [esi + 0x1df]
            test al, al
            je L004bab1f
            fld dword ptr [gFLOAT_0058a768]
            jmp L004bab50
    L004bab1f:
            fld dword ptr [esi + 0x68]
            fld dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fstp st(1)
    L004bab50:
            fcomp qword ptr [gDOUBLE_0058a7a0]
            fnstsw ax
            test ah, 1
            je L004bade9
            fcomp qword ptr [gDOUBLE_0058a7a8]
            fnstsw ax
            test ah, 1
            je L004badeb
            fld dword ptr [esi + 0x54]
            fld dword ptr [esi + 0x58]
            fld dword ptr [esi + 0x5c]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esi + 0x54]
            fld dword ptr [esi + 0x58]
            fxch st(4)
            faddp st(2), st(0)
            fld dword ptr [esi + 0x5c]
            fxch st(2)
            fsqrt
            lea edx, [esi + 0x68]
            mov al, byte ptr [esi + 0x1df]
            test al, al
            fst dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x10]
            fdiv dword ptr [esp + 0x10]
            fxch st(3)
            fdiv dword ptr [esp + 0x10]
            fxch st(1)
            fdiv dword ptr [esp + 0x10]
            fld dword ptr [edx]
            fld dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x1b4]
            fxch st(6)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esi + 0x1b8]
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esi + 0x70]
            fxch st(3)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esi + 0x1bc]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            faddp st(1), st(0)
            fxch st(5)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            faddp st(3), st(0)
            faddp st(4), st(0)
            faddp st(1), st(0)
            fxch st(2)
            fchs
            fxch st(2)
            fchs
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            jne L004bad93
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFLOAT_0058a7b0]
            fnstsw ax
            test ah, 1
            je L004badeb
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gFLOAT_0058a7b4]
            fxch st(1)
            fsub dword ptr [esp + 0x1c]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L004badeb
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x1c]
            fxch st(3)
            fmulp st(3), st(0)
            fld dword ptr [esi + 0x18]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [esi + 0x14]
            fxch st(2)
            fadd dword ptr [esi + 0x1a8]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [esi + 0x1c]
            fld dword ptr [esi + 0x18]
            fxch st(2)
            fmulp st(3), st(0)
            fld dword ptr [esi + 0x14]
            fxch st(1)
            fmul dword ptr [edi]
            xor ecx, ecx
            fsubp st(3), st(0)
            fxch st(1)
            fmul dword ptr [edi]
            fxch st(2)
            fadd dword ptr [esi + 0x1ac]
            fld dword ptr [esi + 0x78]
            fmulp st(2), st(0)
            fstp dword ptr [esp + 0x3c]
            fsubp st(1), st(0)
            fadd dword ptr [esi + 0x1b0]
            fstp dword ptr [esp + 0x40]
    L004bacdd:
            test cl, 2
            je L004bace7
            mov eax, dword ptr [esi + 0x24]
            jmp L004bacea
    L004bace7:
            mov eax, dword ptr [esi + 0x30]
    L004bacea:
            test cl, 1
            mov dword ptr [esp + 0x2c], eax
            je L004bacf8
            mov eax, dword ptr [esi + 0x28]
            jmp L004bacfb
    L004bacf8:
            mov eax, dword ptr [esi + 0x34]
    L004bacfb:
            test cl, 4
            mov dword ptr [esp + 0x30], eax
            je L004bad09
            fld dword ptr [esi + 0x2c]
            jmp L004bad0c
    L004bad09:
            fld dword ptr [esi + 0x38]
    L004bad0c:
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [edi]
            fld dword ptr [edi]
            fld dword ptr [esi + 0x78]
            fxch st(5)
            fmul st(0), st(6)
            fxch st(4)
            fmul dword ptr [esp + 0x30]
            fsubp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(3)
            fadd dword ptr [esp + 0x38]
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fstp st(5)
            fld st(4)
            fxch st(1)
            fsubp st(3), st(0)
            fmul st(0), st(4)
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fadd dword ptr [esp + 0x3c]
            fxch st(3)
            fmul dword ptr [esp + 0x2c]
            fxch st(3)
            fst dword ptr [esp + 0x48]
            fxch st(3)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fadd dword ptr [esp + 0x40]
            fxch st(1)
            faddp st(2), st(0)
            fst dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x4c]
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_0058a7b8]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L004badeb
            inc ecx
            cmp ecx, 8
            jl L004bacdd
    L004bad93:
            cmp dword ptr [esi + 0x18c], ebp
            je L004badb8
            mov al, byte ptr [esi + 0x1dd]
            test al, al
            jne L004badb8
            fld dword ptr [esi + 0x9c]
            fcomp qword ptr [gDOUBLE_0058a7c0]
            fnstsw ax
            test ah, 0x41
            jne L004badeb
    L004badb8:
            push ebp
            push ebp
            push ebp
            push edx
            mov ebx, 1
            call BrVector3SetFloat
            add esp, 0x10
            push ebp
            push ebp
            push ebp
            push edi
            call BrVector3SetFloat
            add esp, 0x10
            lea ecx, [esi + 0x1c0]
            push ebp
            push ebp
            push ebp
            push ecx
            call BrVector3SetFloat
            add esp, 0x10
            jmp L004badeb
    L004bade9:
            fstp st(0)
    L004badeb:
            mov edx, dword ptr [esi]
            lea edi, [esi + 0x8c]
            add edx, 0x2c
            mov byte ptr [esi + 0x1df], bl
            push edx
            push edi
            call BrMatrix34Copy
            add esp, 8
            lea eax, [esi + 0x14]
            lea ecx, [esi + 0x80]
            push edi
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi + 0x224]
            add esp, 0xc
            cmp eax, ebp
            je L004bae3b
            mov ecx, eax
            call L004baa00
            mov cl, byte ptr [esi + 0x1df]
            test cl, cl
            je L004bae4b
            shl al, 1
            add al, cl
            jmp L004bae45
    L004bae3b:
            mov al, byte ptr [esi + 0x1df]
            mov dl, 3
            imul dl
    L004bae45:
            mov byte ptr [esi + 0x1df], al
    L004bae4b:
            mov al, byte ptr [esi + 0x1df]
            mov ecx, dword ptr [esp + 0x14]
            mov esi, dword ptr [esi + 0x220]
            shr eax, 1
            and eax, 1
            and ecx, eax
            cmp esi, ebp
            mov dword ptr [esp + 0x14], ecx
            jne L004baa1b
            pop ebx
            pop edi
    L004bae70:
            mov eax, dword ptr [esp + 0xc]
            pop esi
            pop ebp
            add esp, 0x40
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
