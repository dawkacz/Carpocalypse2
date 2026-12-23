/* Original assembly of PHILSetObjectProperty. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b63b0
int C2_NAKED C2_HOOK_CDECL PHILSetObjectProperty(tPhysics_object *pCollision_info, int pParam, ...) {
    __asm {
            mov eax, dword ptr [gPHIL_enabled]
            test eax, eax
            je L004b63bc
            xor eax, eax
            ret
    L004b63bc:
            mov ecx, dword ptr [esp + 4]
            mov al, byte ptr [ecx + 0x239]
            cmp al, 2
            mov eax, dword ptr [ecx + 0x240]
            test eax, eax
            je L004b64fd
            mov edx, dword ptr [esp + 8]
            test edx, edx
            jl L004b64f7
            cmp edx, 9
            jge L004b64f7
            cmp edx, 8
            ja L004b64f4
            jmp dword ptr [edx*4 + 0x4b6504]
            lea ecx, [esp + 0xc]
            _emit 0xdd
        _emit 0x01
            fstp dword ptr [eax + 0x10]
            xor eax, eax
            ret
            mov edx, dword ptr [esp + 0xc]
            test edx, edx
            je L004b641b
            or byte ptr [eax + 4], 1
            call PositionChildren
            xor eax, eax
            ret
    L004b641b:
            and word ptr [eax + 4], 1
            xor eax, eax
            ret
            lea edx, [esp + 0xc]
            _emit 0xdd
        _emit 0x02
            fstp dword ptr [eax + 0xc]
            xor eax, eax
            ret
            mov edx, dword ptr [esp + 0xc]
            xor eax, eax
            test edx, edx
            mov edx, dword ptr [ecx + 0x19c]
            setne al
            and eax, 1
            and edx, 0xffffffbf
            shl eax, 6
            or eax, edx
            test al, 0x40
            mov dword ptr [ecx + 0x19c], eax
            jne L004b64f4
            mov eax, dword ptr [gFace_num__car]
            add eax, -2
            mov word ptr [ecx + 0x178], ax
            xor eax, eax
            ret
            mov eax, dword ptr [esp + 0xc]
            xor edx, edx
            test eax, eax
            mov eax, dword ptr [ecx + 0x19c]
            setne dl
            and edx, 1
            and al, 0xf7
            shl edx, 3
            or edx, eax
            xor eax, eax
            mov dword ptr [ecx + 0x19c], edx
            ret
            mov eax, dword ptr [esp + 0xc]
            xor edx, edx
            test eax, eax
            mov eax, dword ptr [ecx + 0x19c]
            setne dl
            and edx, 1
            and al, 0xef
            shl edx, 4
            or edx, eax
            xor eax, eax
            mov dword ptr [ecx + 0x19c], edx
            ret
            mov ecx, dword ptr [esp + 0xc]
            test ecx, ecx
            je L004b64c2
            or byte ptr [eax + 4], 4
            xor eax, eax
            ret
    L004b64c2:
            and word ptr [eax + 4], 4
            xor eax, eax
            ret
            mov edx, dword ptr [esp + 0xc]
            test edx, edx
            je L004b64e3
            or byte ptr [eax + 4], 8
            mov dword ptr [ecx + 0x250], 0x461c4000
            xor eax, eax
            ret
    L004b64e3:
            and word ptr [eax + 4], 8
            xor eax, eax
            ret
            lea ecx, [esp + 0xc]
            _emit 0xdd
        _emit 0x01
            fstp dword ptr [eax + 0x14]
    L004b64f4:
            xor eax, eax
            ret
    L004b64f7:
            mov eax, 5
            ret
    L004b64fd:
            mov eax, 3
            ret
            nop
            _emit 0xfb
            _emit 0x63
            _emit 0x4b
            _emit 0x00
            _emit 0x07
            _emit 0x64
            _emit 0x4b
            _emit 0x00
            _emit 0x23
            _emit 0x64
            _emit 0x4b
            _emit 0x00
            _emit 0x2f
            _emit 0x64
            _emit 0x4b
            _emit 0x00
            _emit 0x6b
            _emit 0x64
            _emit 0x4b
            _emit 0x00
            _emit 0x8f
            _emit 0x64
            _emit 0x4b
            _emit 0x00
            _emit 0xb3
            _emit 0x64
            _emit 0x4b
            _emit 0x00
            _emit 0xca
            _emit 0x64
            _emit 0x4b
            _emit 0x00
            _emit 0xeb
            _emit 0x64
            _emit 0x4b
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
