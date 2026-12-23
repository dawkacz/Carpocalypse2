/* Original assembly of BrMatrix34ToEuler. angles.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005320d0
C2_NAKED br_euler* C2_HOOK_CDECL BrMatrix34ToEuler(br_euler* euler, const br_matrix34* mat) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x1c]
            xor edx, edx
            xor ebx, ebx
            mov cl, byte ptr [esi + 6]
            push edi
            mov byte ptr [esp + 0x10], cl
            mov eax, dword ptr [esp + 0x10]
            and eax, 0xff
            shl eax, 2
            mov dl, byte ptr [eax + gMatchData_0066cba0]
            mov bl, byte ptr [eax + gMatchData_0066cba2]
            mov ebp, edx
            xor edx, edx
            mov dl, byte ptr [eax + gMatchData_0066cba1]
            test cl, 8
            mov edi, edx
            je L005321db
            lea eax, [ebx + ebx*2]
            lea ecx, [ebp + edi*2]
            mov dword ptr [esp + 0x18], eax
            add edx, ecx
            mov ecx, dword ptr [esp + 0x24]
            add eax, ebp
            fld dword ptr [ecx + eax*4]
            fld dword ptr [ecx + edx*4]
            fst dword ptr [esp + 0x20]
            lea eax, [ecx + eax*4]
            lea edx, [ecx + edx*4]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul st(0), st(2)
            mov dword ptr [esp + 0x14], eax
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058b8a0]
            fnstsw ax
            test ah, 0x41
            jne L005321a7
            mov ecx, dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x02
            _emit 0xd9
        _emit 0x01
            fpatan
            fmul qword ptr [gMatchDouble_0058b8a8]
            call _ftol
            mov edx, ebp
            mov word ptr [esi], ax
            mov eax, dword ptr [esp + 0x24]
            shl edx, 4
            fld dword ptr [edx + eax]
            fpatan
            fmul qword ptr [gMatchDouble_0058b8a8]
            call _ftol
            lea ebp, [ebp + ebp*2]
            mov word ptr [esi + 2], ax
            mov eax, dword ptr [esp + 0x24]
            add ebx, ebp
            add edi, ebp
            fld dword ptr [eax + edi*4]
            fld dword ptr [eax + ebx*4]
            fchs
            jmp L00532277
    L005321a7:
            mov edx, dword ptr [esp + 0x18]
            lea eax, [edi + edx]
            shl edi, 4
            fld dword ptr [edi + ecx]
            fld dword ptr [ecx + eax*4]
            fchs
            fxch st(1)
            fpatan
            fmul qword ptr [gMatchDouble_0058b8a8]
            call _ftol
            mov ecx, dword ptr [esp + 0x24]
            mov word ptr [esi], ax
            shl ebp, 4
            fld dword ptr [ebp + ecx]
            jmp L005322bb
    L005321db:
            mov edx, ebp
            lea eax, [ebp + ebp*2]
            mov ebp, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x20], eax
            shl edx, 4
            add eax, edi
            fld dword ptr [edx + ebp]
            fld dword ptr [ebp + eax*4]
            fst dword ptr [esp + 0x24]
            lea ecx, [edx + ebp]
            lea eax, [ebp + eax*4]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul st(0), st(2)
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x14], ecx
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058b8a0]
            fnstsw ax
            test ah, 0x41
            jne L0053228a
            mov ecx, ebx
            mov edx, edi
            lea eax, [ebx + edi*2]
            shl ecx, 4
            add edx, eax
            fld dword ptr [ecx + ebp]
            fld dword ptr [ebp + edx*4]
            fxch st(1)
            fpatan
            fmul qword ptr [gMatchDouble_0058b8a8]
            call _ftol
            mov ecx, dword ptr [esp + 0x20]
            mov word ptr [esi], ax
            add ebx, ecx
            fld dword ptr [ebp + ebx*4]
            fchs
            fxch st(1)
            fpatan
            fmul qword ptr [gMatchDouble_0058b8a8]
            call _ftol
            mov edx, dword ptr [esp + 0x18]
            mov word ptr [esi + 2], ax
            mov eax, dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x02
            _emit 0xd9
        _emit 0x00
    L00532277:
            fpatan
            fmul qword ptr [gMatchDouble_0058b8a8]
            call _ftol
            mov word ptr [esi + 4], ax
            jmp L005322d2
    L0053228a:
            lea ecx, [edi + ebx*2]
            mov edx, ebx
            add edx, ecx
            shl edi, 4
            fld dword ptr [ebp + edx*4]
            fchs
            fld dword ptr [edi + ebp]
            fpatan
            fmul qword ptr [gMatchDouble_0058b8a8]
            call _ftol
            mov word ptr [esi], ax
            mov eax, dword ptr [esp + 0x20]
            add ebx, eax
            fld dword ptr [ebp + ebx*4]
            fchs
            fxch st(1)
    L005322bb:
            fpatan
            fmul qword ptr [gMatchDouble_0058b8a8]
            call _ftol
            mov word ptr [esi + 2], ax
            mov word ptr [esi + 4], 0
    L005322d2:
            mov al, byte ptr [esp + 0x10]
            test al, 4
            je L005322f9
            mov cx, word ptr [esi]
            mov dx, word ptr [esi + 2]
            neg cx
            mov word ptr [esi], cx
            mov cx, word ptr [esi + 4]
            neg dx
            neg cx
            mov word ptr [esi + 2], dx
            mov word ptr [esi + 4], cx
    L005322f9:
            test al, 0x10
            je L0053230b
            mov ax, word ptr [esi]
            mov dx, word ptr [esi + 4]
            mov word ptr [esi], dx
            mov word ptr [esi + 4], ax
    L0053230b:
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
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
