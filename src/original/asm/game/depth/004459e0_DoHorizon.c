/* Original assembly of DoHorizon. depth.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004459e0
void C2_NAKED C2_HOOK_FAKE_THISCALL DoHorizon(br_pixelmap* pRender_buffer, undefined4 pEdx, br_actor* pCamera, br_matrix34* pCamera_to_world) {
    __asm {
            sub esp, 0x10
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [gHorizon_material]
            push ebx
            push ebp
            mov eax, dword ptr [eax + 0x5c]
            push esi
            mov esi, dword ptr [edx + 0x40]
            push edi
            mov dx, word ptr [eax + 6]
            mov ebx, ecx
            shr dx, 1
            and edx, 0xffff
            xor edi, edi
            mov dword ptr [esp + 0x24], edx
            mov di, word ptr [ebx + 0x34]
            fild dword ptr [esp + 0x24]
            xor ebp, ebp
            mov dword ptr [esp + 0x18], edi
            mov bp, word ptr [esi + 0x34]
            mov dword ptr [esp + 0x1c], 0
            fmul qword ptr [gMatchDouble_00589cd0]
            fld dword ptr [eax + 0x10]
            mov dword ptr [esp + 0x14], ebp
            fld st(1)
            fsin
            fxch st(2)
            fcos
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fdivp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fild dword ptr [esp + 0x18]
            fild dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fld qword ptr [gMatchDouble_00589cb8]
            fxch st(2)
            fdivp st(1), st(0)
            fxch st(1)
            fpatan
            fmul qword ptr [gMatchDouble_00589cd8]
            call _ftol
            shl eax, 1
            and eax, 0xffff
            mov dword ptr [esp + 0x18], eax
            fild dword ptr [esp + 0x18]
            fmul qword ptr [gMatchDouble_00589ce0]
            fdivr dword ptr [gMatchFloat_00589cc4]
            fsub dword ptr [gMatchFloat_00589ce8]
            call _ftol
            mov ecx, dword ptr [esp + 0x28]
            fld dword ptr [ecx + 0x18]
            fld dword ptr [ecx + 0x20]
            mov ecx, eax
            mov eax, 0xfff0
            cdq
            idiv ecx
            fpatan
            mov dword ptr [esp + 0x18], eax
            fmul qword ptr [gMatchDouble_00589cd8]
            call _ftol
            mov dx, ax
            mov eax, dword ptr [esp + 0x18]
            and eax, 0xffff
            and edx, 0xffff
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x18], edx
            fild dword ptr [esp + 0x14]
            fild dword ptr [esp + 0x18]
            fmul qword ptr [gMatchDouble_00589ce0]
            fxch st(1)
            fmul qword ptr [gMatchDouble_00589ce0]
            fst dword ptr [esp + 0x18]
            fdivp st(1), st(0)
            fchs
            fmul dword ptr [esp + 0x24]
            call _ftol
            test eax, eax
            mov dword ptr [esp + 0x24], eax
            jge L00445b1a
    L00445b12:
            add eax, ebp
            js L00445b12
            mov dword ptr [esp + 0x24], eax
    L00445b1a:
            cmp ebp, eax
            jge L00445b28
    L00445b1e:
            sub eax, ebp
            cmp eax, ebp
            jg L00445b1e
            mov dword ptr [esp + 0x24], eax
    L00445b28:
            mov eax, dword ptr [esp + 0x28]
            xor ebp, ebp
            mov bp, word ptr [esi + 0x36]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x18]
            fst dword ptr [esp + 0x28]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x1c]
            fxch st(2)
            fmul st(0), st(3)
            xor eax, eax
            mov dword ptr [esp + 0x14], ebp
            mov ax, word ptr [ebx + 0x36]
            faddp st(1), st(0)
            mov dword ptr [esp + 0x18], eax
            fsqrt
            fst dword ptr [esp + 0x28]
            fdivp st(1), st(0)
            fdiv dword ptr [esp + 0x10]
            fild dword ptr [esp + 0x18]
            fmulp st(1), st(0)
            fmul dword ptr [gMatchFloat_00589cec]
            call _ftol
            xor edx, edx
            mov ecx, eax
            mov dx, word ptr [gSky_image_underground]
            mov eax, edx
            imul eax, ebp
            fstp st(0)
            xor ebp, ebp
            mov bp, word ptr [gSky_image_height]
            cdq
            idiv ebp
            mov ebp, eax
            sub ebp, ecx
            mov ecx, dword ptr [esp + 0x14]
            sub ebp, ecx
            test edi, edi
            mov dword ptr [esp + 0x28], ebp
            jle L00445bf9
            mov ecx, dword ptr [esp + 0x24]
            mov ebp, dword ptr [esp + 0x1c]
    L00445bb0:
            xor eax, eax
            sub edi, ebp
            mov ax, word ptr [esi + 0x34]
            sub eax, ecx
            cmp edi, eax
            jl L00445bc0
            mov edi, eax
    L00445bc0:
            mov dx, word ptr [esi + 0x36]
            mov ax, word ptr [esi + 0x3a]
            sub cx, word ptr [esi + 0x38]
            push edx
            neg ax
            push edi
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x38]
            mov dx, bp
            push esi
            sub dx, word ptr [ebx + 0x38]
            push ecx
            mov ecx, ebx
            call DRPixelmapRectangleCopy
            add ebp, edi
            xor edi, edi
            mov di, word ptr [ebx + 0x34]
            xor ecx, ecx
            cmp ebp, edi
            jl L00445bb0
            mov ebp, dword ptr [esp + 0x28]
    L00445bf9:
            mov edx, dword ptr [esi + 8]
            mov al, byte ptr [edx]
            mov edx, ebp
            mov byte ptr [esp + 0x28], al
            mov ax, word ptr [ebx + 0x3a]
            movsx ecx, ax
            add edx, ecx
            test edx, edx
            jle L00445c37
            mov ecx, dword ptr [esp + 0x28]
            lea edx, [ebp + eax]
            and ecx, 0xff
            push ecx
            mov cx, word ptr [ebx + 0x34]
            push edx
            mov dx, word ptr [ebx + 0x38]
            neg eax
            push ecx
            push eax
            neg dx
            mov ecx, ebx
            call DRPixelmapRectangleFill
    L00445c37:
            mov di, word ptr [esi + 0x36]
            movsx edx, word ptr [esi + 0x28]
            mov ecx, edi
            and ecx, 0xffff
            lea eax, [ecx - 1]
            imul edx, eax
            mov eax, dword ptr [esi + 8]
            mov dl, byte ptr [edx + eax]
            xor eax, eax
            mov ax, word ptr [ebx + 0x36]
            mov byte ptr [esp + 0x28], dl
            sub eax, ebp
            sub eax, ecx
            movsx ecx, word ptr [ebx + 0x3a]
            sub eax, ecx
            test eax, eax
            jle L00445c8d
            mov edx, dword ptr [esp + 0x28]
            add ebp, edi
            and edx, 0xff
            mov ecx, ebx
            push edx
            mov dx, word ptr [ebx + 0x38]
            push eax
            mov ax, word ptr [ebx + 0x34]
            push eax
            push ebp
            neg dx
            call DRPixelmapRectangleFill
    L00445c8d:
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
    }
}
