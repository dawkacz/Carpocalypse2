/* Original assembly of Timers_Draw. timer.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00504810
void C2_NAKED C2_HOOK_FASTCALL Timers_Draw(br_pixelmap* pScreen) {
    __asm {
            sub esp, 0x80
            push ebx
            push ebp
            push esi
            push edi
            mov ebx, ecx
            xor edi, edi
            xor ecx, ecx
            mov dword ptr [esp + 0x1c], 0xffffffff
            mov dword ptr [esp + 0x18], edi
            mov eax, offset gTimers
    L00504831:
            mov ebp, dword ptr [eax]
            add eax, 0x1c
            add ecx, ebp
            cmp eax, offset gTimers_max_index
            jl L00504831
            mov edx, dword ptr [gTimers_draw_x]
            xor eax, eax
            mov ax, word ptr [ebx + 0x34]
            add edx, edx
            sub eax, edx
            mov dword ptr [esp + 0x14], edi
            mov dword ptr [esp + 0x10], eax
            mov esi, offset gTimers
            fild dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x10], ecx
            fidiv dword ptr [esp + 0x10]
            fstp dword ptr [esp + 0x10]
    L0050486c:
            mov ecx, edi
            mov edx, dword ptr [gTimers_draw_y]
            imul ecx, dword ptr [gTimers_draw_y_stride]
            lea eax, [esi + 0x18]
            push 0
            push eax
            lea eax, [ecx + edx - 3]
            push offset gFonts+0x3a0
            push eax
            mov edx, 0xa
            mov ecx, ebx
            call DRPixelmapText
            mov ecx, edi
            mov edx, dword ptr [gTimers_draw_y]
            imul ecx, dword ptr [gTimers_draw_y_stride]
            mov dword ptr [esp + 0x24], 0
            mov eax, dword ptr [esi + 0x14]
            lea ebp, [ecx + edx]
            mov ecx, dword ptr [esi]
            mov dword ptr [esp + 0x20], ecx
            push eax
            fild qword ptr [esp + 0x24]
            push ebp
            fmul dword ptr [esp + 0x18]
            fiadd dword ptr [gTimers_draw_x]
            call _ftol
            mov edx, dword ptr [gTimers_draw_x]
            push eax
            push ebp
            push edx
            push ebx
            call BrPixelmapLine
            mov eax, edi
            mov ecx, dword ptr [gTimers_draw_y]
            imul eax, dword ptr [gTimers_draw_y_stride]
            mov dword ptr [esp + 0x44], 0
            mov edx, dword ptr [esi + 0x14]
            lea ebp, [eax + ecx + 1]
            mov eax, dword ptr [esi]
            mov dword ptr [esp + 0x40], eax
            add esp, 0x18
            fild qword ptr [esp + 0x28]
            push edx
            push ebp
            fmul dword ptr [esp + 0x18]
            fiadd dword ptr [gTimers_draw_x]
            call _ftol
            mov ecx, dword ptr [gTimers_draw_x]
            push eax
            push ebp
            push ecx
            push ebx
            call BrPixelmapLine
            mov edx, edi
            mov eax, dword ptr [gTimers_draw_y]
            imul edx, dword ptr [gTimers_draw_y_stride]
            mov dword ptr [esp + 0x4c], 0
            mov ecx, dword ptr [esi + 0x14]
            lea ebp, [edx + eax + 2]
            mov edx, dword ptr [esi]
            mov dword ptr [esp + 0x48], edx
            add esp, 0x18
            fild qword ptr [esp + 0x30]
            push ecx
            push ebp
            fmul dword ptr [esp + 0x18]
            fiadd dword ptr [gTimers_draw_x]
            call _ftol
            push eax
            mov eax, dword ptr [gTimers_draw_x]
            push ebp
            push eax
            push ebx
            call BrPixelmapLine
            mov ecx, dword ptr [esi]
            add esp, 0x18
            push ecx
            push 0x655aa0
            lea edx, [esp + 0x48]
            push edx
            call sprintf
            mov ecx, edi
            mov edx, dword ptr [gTimers_draw_y]
            imul ecx, dword ptr [gTimers_draw_y_stride]
            add esp, 0xc
            lea eax, [esp + 0x40]
            mov dword ptr [esp + 0x3c], 0
            push 0
            push eax
            lea eax, [ecx + edx - 3]
            mov ecx, dword ptr [esi]
            mov dword ptr [esp + 0x40], ecx
            push offset gFonts+0x3a0
            fild qword ptr [esp + 0x44]
            push eax
            fmul dword ptr [esp + 0x20]
            fiadd dword ptr [gTimers_draw_x]
            fsub dword ptr [gMatchFloat_0058b178]
            call _ftol
            mov edx, eax
            mov ecx, ebx
            call DRPixelmapText
            mov eax, dword ptr [esi]
            cmp eax, dword ptr [esp + 0x18]
            jbe L005049ea
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x1c], edi
    L005049ea:
            add esi, 0x1c
            inc edi
            cmp esi, offset gTimers_max_index
            jl L0050486c
            mov esi, dword ptr [esp + 0x1c]
            cmp esi, -1
            je L00504a71
            mov edx, dword ptr [gBack_screen]
            mov ecx, esi
            mov dword ptr [esp + 0x3c], 0
            mov al, byte ptr [edx + 0x2c]
            sub al, 5
            neg al
            sbb eax, eax
            shl ecx, 3
            sub ecx, esi
            and eax, 0xffff8020
            add eax, 0xffdf
            mov edx, dword ptr [ecx*4 + gTimers]
            push eax
            mov dword ptr [esp + 0x3c], edx
            push 6
            fild qword ptr [esp + 0x40]
            fmul dword ptr [esp + 0x18]
            fsub dword ptr [gMatchFloat_0058b17c]
            call _ftol
            imul esi, dword ptr [gTimers_draw_y_stride]
            mov edx, dword ptr [gTimers_draw_x]
            push eax
            mov eax, dword ptr [gTimers_draw_y]
            add edx, -2
            lea ecx, [esi + eax - 2]
            push ecx
            push edx
            push ebx
            call BrPixelmapRectangle
            add esp, 0x18
    L00504a71:
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_0058b180]
            fstp qword ptr [esp + 0x38]
            fild dword ptr [gTimers_draw_x]
            fadd qword ptr [esp + 0x38]
            call _ftol
            mov ecx, dword ptr [gBack_screen]
            mov dl, byte ptr [ecx + 0x2c]
            mov ecx, dword ptr [gTimers_draw_y_stride]
            sub dl, 5
            neg dl
            sbb edx, edx
            and edx, 0xffff8400
            add edx, 0xf800
            push edx
            lea edx, [ecx + ecx*8]
            mov ecx, dword ptr [gTimers_draw_y]
            lea edx, [ecx + edx*2 + 3]
            dec ecx
            push edx
            push eax
            push ecx
            push eax
            push ebx
            call BrPixelmapLine
            mov eax, dword ptr [gTimers_tolerance]
            add esp, 0x18
            lea ecx, [esp + 0x50]
            push eax
            push offset gMatchFloat_00660e78
            push ecx
            call sprintf
            fild dword ptr [gTimers_draw_x]
            mov eax, dword ptr [gTimers_draw_y_stride]
            mov ecx, dword ptr [gTimers_draw_y]
            add esp, 0xc
            lea edx, [esp + 0x50]
            fadd qword ptr [esp + 0x38]
            lea eax, [eax + eax*8]
            push 0
            push edx
            push offset gFonts+0x3a0
            fsub qword ptr [gMatchDouble_0058b188]
            lea edx, [ecx + eax*2 + 7]
            push edx
            call _ftol
            mov edx, eax
            mov ecx, ebx
            call DRPixelmapText
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x80
            ret
            nop
            nop
            nop
            nop
    }
}
