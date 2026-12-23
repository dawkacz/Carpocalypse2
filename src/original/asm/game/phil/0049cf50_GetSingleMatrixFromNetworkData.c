/* Original assembly of GetSingleMatrixFromNetworkData. phil.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049cf50
int C2_NAKED C2_HOOK_FASTCALL GetSingleMatrixFromNetworkData(tU8* pNet_data, br_matrix34* pMatrix) {
    __asm {
            sub esp, 0x1c
            push esi
            mov esi, ecx
            push edi
            mov edi, edx
            mov al, byte ptr [esi]
            and eax, 0xf
            cmp eax, 4
            ja L0049d1d9
            jmp dword ptr [eax*4 + 0x49d1f4]
            lea eax, [esp + 0x14]
            xor edx, edx
            mov dx, word ptr [esi + 0x14]
            push eax
            xor eax, eax
            mov dword ptr [esp + 0xc], edx
            mov ax, word ptr [esi + 0x16]
            xor edx, edx
            mov dx, word ptr [esi + 0x18]
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0xc]
            fild dword ptr [esp + 0x10]
            xor eax, eax
            mov dword ptr [esp + 0x14], edx
            mov ax, word ptr [esi + 0x1a]
            lea ecx, [esp + 0x18]
            fild dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x14], eax
            push ecx
            fild dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fadd st(0), st(0)
            fxch st(3)
            fadd st(0), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(3)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(2)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(1)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(3)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            call BrQuatNormalise
            add esp, 8
            lea ecx, [esp + 0x14]
            push ecx
            push edi
            call BrQuatToMatrix34
            mov edx, dword ptr [esi + 0x1c]
            mov dword ptr [edi + 0x24], edx
            mov eax, dword ptr [esi + 0x20]
            mov dword ptr [edi + 0x28], eax
            mov ecx, dword ptr [esi + 0x24]
            add esp, 8
            mov dword ptr [edi + 0x2c], ecx
            mov eax, 0x28
            pop edi
            pop esi
            add esp, 0x1c
            ret
            lea eax, [esi + 4]
            lea edx, [esp + 0x14]
            xor esi, esi
            push edx
            mov si, word ptr [eax]
            xor edx, edx
            mov dx, word ptr [eax + 2]
            mov dword ptr [esp + 0x14], esi
            fild dword ptr [esp + 0x14]
            xor esi, esi
            mov dword ptr [esp + 0x10], edx
            mov si, word ptr [eax + 4]
            xor edx, edx
            mov dx, word ptr [eax + 6]
            mov dword ptr [esp + 0xc], esi
            fild dword ptr [esp + 0x10]
            fild dword ptr [esp + 0xc]
            mov dword ptr [esp + 0x14], edx
            lea ecx, [esp + 0x18]
            fild dword ptr [esp + 0x14]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fadd st(0), st(0)
            fxch st(3)
            fadd st(0), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(3)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(2)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(1)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            push ecx
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            call BrQuatNormalise
            add esp, 8
            lea eax, [esp + 0x14]
            push eax
            push edi
            call BrQuatToMatrix34
            add esp, 8
            mov eax, 0xc
            pop edi
            pop esi
            add esp, 0x1c
            ret
            lea eax, [esi + 8]
            lea ecx, [esp + 0x14]
            xor esi, esi
            push ecx
            mov si, word ptr [eax]
            xor ecx, ecx
            mov cx, word ptr [eax + 2]
            mov dword ptr [esp + 0x14], esi
            fild dword ptr [esp + 0x14]
            xor esi, esi
            mov dword ptr [esp + 0x10], ecx
            mov si, word ptr [eax + 4]
            xor ecx, ecx
            mov cx, word ptr [eax + 6]
            mov dword ptr [esp + 0xc], esi
            fild dword ptr [esp + 0x10]
            fild dword ptr [esp + 0xc]
            mov dword ptr [esp + 0x14], ecx
            lea edx, [esp + 0x18]
            fild dword ptr [esp + 0x14]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a40c]
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fadd st(0), st(0)
            fxch st(3)
            fadd st(0), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(3)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(2)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(1)
            fsub dword ptr [gFLOAT_0058a3f8]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            push edx
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            call BrQuatNormalise
            add esp, 8
            lea edx, [esp + 0x14]
            push edx
            push edi
            call BrQuatToMatrix34
            add esp, 8
            mov eax, 0x10
            pop edi
            pop esi
            add esp, 0x1c
            ret
    L0049d1d9:
            mov edx, 0x659d18
            mov ecx, 9
            call PhysicsError
            or eax, 0xffffffff
            pop edi
            pop esi
            add esp, 0x1c
            ret
            lea ecx, [ecx]
            _emit 0x6e
            _emit 0xcf
            _emit 0x49
            _emit 0x00
            _emit 0x47
            _emit 0xd0
            _emit 0x49
            _emit 0x00
            _emit 0x10
            _emit 0xd1
            _emit 0x49
            _emit 0x00
            _emit 0x10
            _emit 0xd1
            _emit 0x49
            _emit 0x00
            _emit 0x47
            _emit 0xd0
            _emit 0x49
            _emit 0x00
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
