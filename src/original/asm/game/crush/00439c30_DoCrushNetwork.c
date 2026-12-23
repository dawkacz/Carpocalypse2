/* Original assembly of DoCrushNetwork. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00439c30
float C2_NAKED C2_HOOK_FASTCALL DoCrushNetwork(tCar_spec* pCar, int pAmount, float* pOut) {
    __asm {
            sub esp, 0x48
            push ebx
            push ebp
            push esi
            mov esi, ecx
            lea eax, [edx*8]
            push edi
            mov ebx, dword ptr [esi + 0x18d4]
            mov dword ptr [esp + 0x18], ebx
            mov dx, word ptr [ebx + 0x190]
            cmp dx, 0x3ffc
            jae L00439c71
            cmp dx, ax
            jae L00439c67
            mov ecx, edx
            neg ecx
            mov dword ptr [esp + 0x10], ecx
            jmp L00439c82
    L00439c67:
            mov ecx, eax
            neg ecx
            mov dword ptr [esp + 0x10], ecx
            jmp L00439c82
    L00439c71:
            mov ecx, edx
            neg ecx
            cmp cx, ax
            mov dword ptr [esp + 0x10], ecx
            jb L00439c82
            mov dword ptr [esp + 0x10], eax
    L00439c82:
            mov di, word ptr [ebx + 0x192]
            cmp di, 0x3ffc
            jae L00439ca1
            cmp di, ax
            jae L00439c9b
            mov ebp, edi
            neg ebp
            jmp L00439cac
    L00439c9b:
            mov ebp, eax
            neg ebp
            jmp L00439cac
    L00439ca1:
            mov ebp, edi
            neg ebp
            cmp bp, ax
            jb L00439cac
            mov ebp, eax
    L00439cac:
            mov cx, word ptr [ebx + 0x194]
            cmp cx, 0x3ffc
            jae L00439cc9
            cmp cx, ax
            jae L00439cc5
            mov ebx, ecx
            neg ebx
            jmp L00439cd4
    L00439cc5:
            neg eax
            jmp L00439cd2
    L00439cc9:
            mov ebx, ecx
            neg ebx
            cmp bx, ax
            jb L00439cd4
    L00439cd2:
            mov ebx, eax
    L00439cd4:
            cmp dx, 0x7ff8
            jae L00439ceb
            and edx, 0xffff
            mov dword ptr [esp + 0x14], edx
            fild dword ptr [esp + 0x14]
            jmp L00439cfb
    L00439ceb:
            neg edx
            and edx, 0xffff
            mov dword ptr [esp + 0x14], edx
            fild dword ptr [esp + 0x14]
    L00439cfb:
            fmul qword ptr [gDouble_00589b40]
            cmp di, 0x7ff8
            jae L00439d18
            and edi, 0xffff
            mov dword ptr [esp + 0x14], edi
            fild dword ptr [esp + 0x14]
            jmp L00439d28
    L00439d18:
            neg edi
            and edi, 0xffff
            mov dword ptr [esp + 0x14], edi
            fild dword ptr [esp + 0x14]
    L00439d28:
            fmul qword ptr [gDouble_00589b40]
            cmp cx, 0x7ff8
            jae L00439d45
            and ecx, 0xffff
            mov dword ptr [esp + 0x14], ecx
            fild dword ptr [esp + 0x14]
            jmp L00439d55
    L00439d45:
            neg ecx
            and ecx, 0xffff
            mov dword ptr [esp + 0x14], ecx
            fild dword ptr [esp + 0x14]
    L00439d55:
            fmul qword ptr [gDouble_00589b40]
            mov eax, dword ptr [esp + 0x10]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            cmp ax, 0x7ff8
            fstp dword ptr [esp + 0x1c]
            jae L00439d80
            and eax, 0xffff
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x14]
            jmp L00439d8f
    L00439d80:
            neg eax
            and eax, 0xffff
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x14]
    L00439d8f:
            fmul qword ptr [gDouble_00589b40]
            mov ecx, ebp
            fstp dword ptr [esp + 0x14]
            call NormalizedAngle
            fadd dword ptr [esp + 0x14]
            mov ecx, ebx
            fstp dword ptr [esp + 0x14]
            call NormalizedAngle
            fld dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x5c]
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x10]
            push esi
            fadd st(0), st(0)
            fxch st(1)
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            mov ecx, dword ptr [esi + 0x10]
            push ebx
            lea edi, [eax + 0x154]
            push ebp
            push edx
            mov edx, edi
            fstp dword ptr [esp + 0x6c]
            call FUN_0043a150
            fld dword ptr [edi + 0x1c]
            fld dword ptr [edi + 0x20]
            push ecx
            lea eax, [esp + 0x28]
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fld dword ptr [edi + 0x18]
            fxch st(1)
            fchs
            push ecx
            mov dword ptr [esp + 0x28], esi
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            mov dword ptr [esp + 0x60], edi
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push eax
            call BrMatrix34Translate
            mov ax, word ptr [edi + 0x3e]
            add esp, 0x10
            test ax, ax
            je L00439e2c
            lea ecx, [esp + 0x24]
            push eax
            push ecx
            call BrMatrix34PostRotateY
            add esp, 8
    L00439e2c:
            mov ax, word ptr [edi + 0x3c]
            test ax, ax
            je L00439e43
            lea edx, [esp + 0x24]
            push eax
            push edx
            call BrMatrix34PostRotateX
            add esp, 8
    L00439e43:
            mov ax, word ptr [edi + 0x40]
            test ax, ax
            je L00439e5a
            push eax
            lea eax, [esp + 0x28]
            push eax
            call BrMatrix34PostRotateZ
            add esp, 8
    L00439e5a:
            mov ecx, dword ptr [edi + 0x20]
            mov edx, dword ptr [edi + 0x1c]
            mov eax, dword ptr [edi + 0x18]
            push ecx
            push edx
            lea ecx, [esp + 0x2c]
            push eax
            push ecx
            call BrMatrix34PostTranslate
            mov eax, dword ptr [esi + 0x18d4]
            add esp, 0x10
            xor edi, edi
            cmp dword ptr [eax], 0
            jle L00439e9e
            xor ebx, ebx
    L00439e82:
            mov ecx, dword ptr [eax + 4]
            lea edx, [esp + 0x20]
            add ecx, ebx
            call FUN_0043aa20
            mov eax, dword ptr [esi + 0x18d4]
            inc edi
            add ebx, 0x1c
            cmp edi, dword ptr [eax]
            jl L00439e82
    L00439e9e:
            mov edx, dword ptr [esi + 0x18d4]
            mov ebp, 3
            mov ecx, esi
            mov dword ptr [edx + 8], ebp
            lea edx, [esp + 0x20]
            call FUN_0043aa80
            mov eax, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0x264]
            mov dword ptr [ecx + 0x14], edx
            mov eax, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0x268]
            mov dword ptr [ecx + 0x18], edx
            mov eax, dword ptr [esi + 0x18d4]
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0x26c]
            mov dword ptr [ecx + 0x1c], edx
            mov ecx, dword ptr [esi + 8]
            lea edx, [esp + 0x20]
            add ecx, 0x14
            call FUN_00434f60
            mov eax, dword ptr [esp + 0x18]
            cmp word ptr [eax + 0x190], 0
            jne L00439fb6
            cmp word ptr [eax + 0x192], 0
            jne L00439fb6
            cmp word ptr [eax + 0x194], 0
            jne L00439fb6
            mov eax, dword ptr [esi + 0x18d4]
            xor edi, edi
            mov byte ptr [eax + 0x144], 0
            mov eax, dword ptr [esi + 0x18d4]
            cmp dword ptr [eax], 0
            jle L00439f5e
            xor ebx, ebx
    L00439f46:
            mov ecx, dword ptr [eax + 4]
            add ecx, ebx
            call CompletelyUnBendCollisionShape
            mov eax, dword ptr [esi + 0x18d4]
            inc edi
            add ebx, 0x1c
            cmp edi, dword ptr [eax]
            jl L00439f46
    L00439f5e:
            mov ecx, dword ptr [esi + 0x18d4]
            mov dword ptr [ecx + 8], ebp
            mov ecx, esi
            call CompletelyUnBendWheels
            mov edx, dword ptr [esi + 0x18d4]
            mov eax, dword ptr [esi + 8]
            push 0
            mov ecx, dword ptr [edx + 0x264]
            mov dword ptr [eax + 0x14], ecx
            mov edx, dword ptr [esi + 0x18d4]
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [edx + 0x268]
            mov dword ptr [eax + 0x18], ecx
            mov edx, dword ptr [esi + 0x18d4]
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [edx + 0x26c]
            mov edx, offset EnableGroovers
            mov dword ptr [eax + 0x1c], ecx
            mov ecx, dword ptr [esi + 0xe0c]
            call DRActorEnumRecurse
    L00439fb6:
            fld dword ptr [esp + 0x5c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x48
            ret 4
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
