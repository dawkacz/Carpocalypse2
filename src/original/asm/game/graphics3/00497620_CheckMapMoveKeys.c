/* Original assembly of CheckMapMoveKeys. graphics3.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00497620
void C2_NAKED C2_HOOK_FASTCALL CheckMapMoveKeys(int pKey0, int pKey1) {
    __asm {
            sub esp, 8
            push esi
            mov esi, ecx
            push edi
            mov ecx, 0x1f
            call KeyIsDown
            xor edi, edi
            test eax, eax
            je L00497675
            cmp esi, edi
            je L00497675
            mov eax, dword ptr [gFrame_period]
            mov dword ptr [esp + 0xc], edi
            fld dword ptr [gHeadup_map_y_float]
            mov dword ptr [esp + 8], eax
            fild qword ptr [esp + 8]
            fmul qword ptr [gMatchDouble_0058a378]
            fsubp st(1), st(0)
            fst dword ptr [gHeadup_map_y_float]
            _emit 0xd8
        _emit 0x1d
        _emit 0x50
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L004976e8
            mov dword ptr [gHeadup_map_y_float], edi
            jmp L004976e8
    L00497675:
            mov ecx, 0x20
            call KeyIsDown
            test eax, eax
            je L004976f2
            cmp esi, edi
            je L004976f2
            mov ecx, dword ptr [gFrame_period]
            mov dword ptr [esp + 0xc], edi
            mov dword ptr [esp + 8], ecx
            mov edx, dword ptr [gBack_screen]
            fild qword ptr [esp + 8]
            xor ecx, ecx
            fmul qword ptr [gMatchDouble_0058a378]
            fadd dword ptr [gHeadup_map_y_float]
            fstp dword ptr [gHeadup_map_y_float]
            fld dword ptr [gHeadup_map_y_float]
            mov cx, word ptr [edx + 0x36]
            fadd dword ptr [gHeadup_map_h_float]
            mov dword ptr [esp + 8], ecx
            fild dword ptr [esp + 8]
            fcompp
            fnstsw ax
            test ah, 1
            je L004976e8
            sub ecx, dword ptr [gHeadup_map_h]
            mov dword ptr [esp + 8], ecx
            fild dword ptr [esp + 8]
            fstp dword ptr [gHeadup_map_y_float]
    L004976e8:
            call InitMap
            call SaveOptions
    L004976f2:
            mov ecx, 0x21
            call KeyIsDown
            test eax, eax
            je L00497754
            cmp esi, edi
            je L00497754
            mov eax, dword ptr [gFrame_period]
            mov dword ptr [esp + 0xc], edi
            fld dword ptr [gHeadup_map_x_float]
            mov dword ptr [esp + 8], eax
            fild qword ptr [esp + 8]
            fmul qword ptr [gMatchDouble_0058a378]
            fsubp st(1), st(0)
            fst dword ptr [gHeadup_map_x_float]
            _emit 0xd8
        _emit 0x1d
        _emit 0x50
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L004977ce
            mov dword ptr [gHeadup_map_x_float], 0
            call InitMap
            call SaveOptions
            pop edi
            pop esi
            add esp, 8
            ret
    L00497754:
            mov ecx, 0x22
            call KeyIsDown
            test eax, eax
            je L004977d8
            cmp esi, edi
            je L004977d8
            mov ecx, dword ptr [gFrame_period]
            mov dword ptr [esp + 0xc], edi
            mov dword ptr [esp + 8], ecx
            mov edx, dword ptr [gBack_screen]
            fild qword ptr [esp + 8]
            xor ecx, ecx
            fmul qword ptr [gMatchDouble_0058a378]
            fadd dword ptr [gHeadup_map_x_float]
            fst dword ptr [gHeadup_map_x_float]
            mov cx, word ptr [edx + 0x34]
            fadd dword ptr [gHeadup_map_w_float]
            mov dword ptr [esp + 8], ecx
            fild dword ptr [esp + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x25
        _emit 0x64
        _emit 0xa3
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L004977ce
            sub ecx, dword ptr [gHeadup_map_w]
            sub ecx, 8
            mov dword ptr [esp + 8], ecx
            fild dword ptr [esp + 8]
            fstp dword ptr [gHeadup_map_x_float]
    L004977ce:
            call InitMap
            call SaveOptions
    L004977d8:
            pop edi
            pop esi
            add esp, 8
            ret
            nop
            nop
    }
}
