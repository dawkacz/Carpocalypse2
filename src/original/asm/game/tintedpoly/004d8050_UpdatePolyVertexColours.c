/* Original assembly of UpdatePolyVertexColours. tintedpoly.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d8050
void C2_NAKED C2_HOOK_FASTCALL UpdatePolyVertexColours(int pTintedIndex) {
    __asm {
            _emit 0xa1
        _emit 0x34
        _emit 0x04
        _emit 0x6a
        _emit 0x00
            sub esp, 0x30
            push ebx
            xor ebx, ebx
            cmp eax, ebx
            je L004d8216
            cmp ecx, -1
            je L004d8216
            lea eax, [ecx + ecx*4]
            push edi
            shl eax, 6
            add eax, ecx
            push esi
            push ebp
            lea eax, [eax + eax*4]
            shl eax, 4
            mov ecx, dword ptr [eax + gTintedPolys+0xc]
            mov edx, dword ptr [eax + gTintedPolys+0x10]
            cmp ecx, edx
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x14], edx
            jg L004d8097
            mov ecx, edx
    L004d8097:
            mov eax, dword ptr [eax + gTintedPolys+0x14]
            cmp ecx, eax
            mov dword ptr [esp + 0x1c], eax
            ja L004d80a7
            mov ecx, eax
    L004d80a7:
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x24], ebx
            fild qword ptr [esp + 0x20]
            fild dword ptr [esp + 0x10]
            fild dword ptr [esp + 0x14]
            fxch st(2)
            _emit 0xdc
        _emit 0x3d
        _emit 0xa8
        _emit 0xab
        _emit 0x58
        _emit 0x00
            mov dword ptr [esp + 0x10], 4
            fild dword ptr [esp + 0x1c]
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            _emit 0xdc
        _emit 0x0d
        _emit 0xb0
        _emit 0xab
        _emit 0x58
        _emit 0x00
            fxch st(2)
            _emit 0xdc
        _emit 0x0d
        _emit 0xb0
        _emit 0xab
        _emit 0x58
        _emit 0x00
            fxch st(2)
            _emit 0xdc
        _emit 0x2d
        _emit 0xb8
        _emit 0xab
        _emit 0x58
        _emit 0x00
            fxch st(3)
            _emit 0xdc
        _emit 0x0d
        _emit 0xb0
        _emit 0xab
        _emit 0x58
        _emit 0x00
            fxch st(2)
            _emit 0xdc
        _emit 0x2d
        _emit 0xb8
        _emit 0xab
        _emit 0x58
        _emit 0x00
            fxch st(3)
            fstp st(1)
            fxch st(1)
            _emit 0xdc
        _emit 0x2d
        _emit 0xb8
        _emit 0xab
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fxch st(2)
            fxch st(1)
    L004d8115:
            _emit 0xa1
        _emit 0x34
        _emit 0x04
        _emit 0x6a
        _emit 0x00
            mov ecx, dword ptr [esp + 0x10]
            xor edx, edx
            mov eax, dword ptr [eax + ecx]
            xor ecx, ecx
            mov dword ptr [esp + 0x1c], eax
            mov cl, ah
            mov dl, byte ptr [esp + 0x1e]
            and eax, 0xff
            mov ebp, eax
            mov edi, edx
            mov eax, 0xaaaaaaab
            lea edx, [ebp + ecx]
            add edx, edi
            mul edx
            shr edx, 1
            mov esi, edx
            shr esi, 1
            and esi, 0xff
            lea eax, [esi + esi]
            cmp eax, ebx
            je L004d81f7
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x24], ebx
            fild qword ptr [esp + 0x20]
            mov dword ptr [esp + 0x14], esi
            mov dword ptr [esp + 0x18], ebx
            lea eax, [esi + ecx]
            mov dword ptr [esp + 0x2c], ebx
            _emit 0xdc
        _emit 0x3d
        _emit 0xc0
        _emit 0xab
        _emit 0x58
        _emit 0x00
            mov dword ptr [esp + 0x28], eax
            fimul dword ptr [esp + 0x14]
            _emit 0xdc
        _emit 0x0d
        _emit 0xc8
        _emit 0xab
        _emit 0x58
        _emit 0x00
            fild qword ptr [esp + 0x28]
            fmul st(0), st(3)
            fmul st(0), st(1)
            call _ftol
            lea ecx, [esi + edi]
            mov dword ptr [esp + 0x34], ebx
            mov dword ptr [esp + 0x30], ecx
            xor edx, edx
            fild qword ptr [esp + 0x30]
            mov dl, al
            mov dword ptr [esp + 0x1c], edx
            fmul st(0), st(4)
            fmul st(0), st(1)
            call _ftol
            add esi, ebp
            mov dword ptr [esp + 0x3c], 0
            mov dword ptr [esp + 0x38], esi
            mov ebx, dword ptr [esp + 0x1c]
            fild qword ptr [esp + 0x38]
            mov bh, al
            shl ebx, 8
            fmul st(0), st(2)
            fmul st(0), st(1)
            call _ftol
            mov edx, dword ptr [gRender_palette]
            mov ecx, dword ptr [esp + 0x10]
            and eax, 0xff
            or ebx, eax
            mov eax, dword ptr [edx + 8]
            fstp st(0)
            mov dword ptr [eax + ecx], ebx
            xor ebx, ebx
    L004d81f7:
            mov eax, dword ptr [esp + 0x10]
            add eax, 4
            cmp eax, 0x400
            mov dword ptr [esp + 0x10], eax
            jl L004d8115
            fstp st(0)
            fstp st(0)
            pop ebp
            pop esi
            fstp st(0)
            pop edi
    L004d8216:
            pop ebx
            add esp, 0x30
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
