/* Original assembly of BrScreenXYZToCamera. custsupt.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00527480
void C2_NAKED C2_HOOK_CDECL BrScreenXYZToCamera(br_vector3* point, br_actor* camera, br_pixelmap* screen_buffer, br_int_16 x, br_int_16 y, br_scalar sz) {
    __asm {
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 8]
            push esi
            push edi
            mov esi, dword ptr [eax + 0x5c]
            push ecx
            push eax
            call BrScreenZToCamera
            mov ecx, dword ptr [esp + 0x1c]
            xor eax, eax
            movsx edi, word ptr [esp + 0x20]
            fstp dword ptr [esp + 0x18]
            movsx edx, word ptr [ecx + 0x38]
            mov ax, word ptr [ecx + 0x34]
            add edx, edi
            shl edx, 1
            mov dword ptr [esp + 0x28], eax
            sub eax, edx
            mov dword ptr [esp + 0x20], eax
            xor eax, eax
            fild dword ptr [esp + 0x20]
            mov ax, word ptr [ecx + 0x36]
            add esp, 8
            movsx ecx, word ptr [ecx + 0x3a]
            fild dword ptr [esp + 0x20]
            movsx edx, word ptr [esp + 0x1c]
            fdivp st(1), st(0)
            add ecx, edx
            mov dword ptr [esp + 0x20], eax
            shl ecx, 1
            sub ecx, eax
            xor eax, eax
            mov dword ptr [esp + 0x18], ecx
            mov al, byte ptr [esi + 4]
            sub eax, 0
            fild dword ptr [esp + 0x18]
            fild dword ptr [esp + 0x20]
            fdivp st(1), st(0)
            fstp dword ptr [esp + 0x18]
            je L00527570
            dec eax
            jne L005275ae
            mov ax, word ptr [esi + 6]
            fld dword ptr [esi + 0x10]
            shr ax, 1
            and eax, 0xffff
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [esp + 0xc]
            fild dword ptr [esp + 0x1c]
            fmul qword ptr [gMatchDouble_0058b830]
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp st(3)
            fld st(2)
            fcos
            fxch st(3)
            fsin
            fxch st(3)
            fst dword ptr [esp + 0x1c]
            fxch st(3)
            fst dword ptr [esp + 0x1c]
            fdivp st(3), st(0)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fdiv dword ptr [esp + 0x18]
            fxch st(1)
            fdiv dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x10]
            fxch st(2)
            _emit 0xd9
        _emit 0x18
            fstp dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
            pop edi
            pop esi
            ret
    L00527570:
            fld dword ptr [esi + 0x14]
            fmul dword ptr [esi + 0x10]
            fxch st(1)
            fchs
            fmulp st(1), st(0)
            fld dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0xc]
            fchs
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058b828]
            _emit 0xd9
        _emit 0x18
            fld dword ptr [esi + 0x18]
            fxch st(1)
            fmulp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058b828]
            fxch st(1)
            fstp dword ptr [eax + 8]
            fstp dword ptr [eax + 4]
            pop edi
            pop esi
            ret
    L005275ae:
            pop edi
            pop esi
            fstp st(0)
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
            nop
            nop
    }
}
