/* Original assembly of SSDXLogError. win32_ssdx.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005002d0
void C2_NAKED C2_HOOK_FASTCALL SSDXLogError(HRESULT hRes) {
    __asm {
            cmp ecx, 0x80004005
            jg L00500310
            je L005002fb
            cmp ecx, 0x80004001
            jne L0050049c
            mov eax, offset gMatchFloat_00660800
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L005002fb:
            mov eax, offset gMatchString_006607e8
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L00500310:
            cmp ecx, 0x80070057
            jg L00500350
            je L0050033b
            cmp ecx, 0x8007000e
            jne L0050049c
            mov eax, offset gMatchFloat_006607d4
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L0050033b:
            mov eax, offset gMatchFloat_006607c0
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L00500350:
            cmp ecx, 0x88760064
            jg L00500390
            je L0050037b
            cmp ecx, 0x8876005f
            jne L0050049c
            mov eax, offset gMatchFloat_006607a4
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L0050037b:
            mov eax, offset gMatchFloat_00660790
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L00500390:
            cmp ecx, 0x88760082
            jg L005003d0
            je L005003bb
            cmp ecx, 0x88760078
            jne L0050049c
            mov eax, offset gMatchFloat_0066077c
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L005003bb:
            mov eax, offset gMatchFloat_00660768
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L005003d0:
            cmp ecx, 0x88760096
            jg L00500410
            je L005003fb
            cmp ecx, 0x88760091
            jne L0050049c
            mov eax, offset gMatchFloat_0066074c
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L005003fb:
            mov eax, offset gMatchFloat_00660738
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L00500410:
            cmp ecx, 0x887601ae
            jg L0050044c
            je L00500437
            cmp ecx, 0x887600e1
            jne L0050049c
            mov eax, offset gMatchFloat_00660720
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L00500437:
            mov eax, offset gMatchFloat_0066070c
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L0050044c:
            cmp ecx, 0x8876021c
            jg L00500488
            je L00500473
            cmp ecx, 0x887601c2
            jne L0050049c
            mov eax, offset gMatchFloat_006606f8
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L00500473:
            mov eax, offset gMatchFloat_006606e0
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L00500488:
            cmp ecx, 0x8876024b
            je L005004dd
            cmp ecx, 0x8876024c
            je L005004c8
            test ecx, ecx
            je L005004b3
    L0050049c:
            mov eax, ecx
            and eax, 0xffff
            push eax
            push ecx
            push offset gMatchFloat_0066069c
            call dr_dprintf
            add esp, 0xc
            ret
    L005004b3:
            mov eax, offset gMatchString_00660694
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L005004c8:
            mov eax, offset gMatchFloat_0066067c
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
            add esp, 0xc
            ret
    L005004dd:
            mov eax, offset gMatchString_0066066c
            push ecx
            push eax
            push offset gMatchString_006607f8
            call dr_dprintf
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
            nop
            nop
            nop
    }
}
