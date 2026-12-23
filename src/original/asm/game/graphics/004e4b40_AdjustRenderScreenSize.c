/* Original assembly of AdjustRenderScreenSize. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e4b40
void C2_NAKED C2_HOOK_FASTCALL AdjustRenderScreenSize(void) {
    __asm {
            call ReinitialiseRenderStuff
            cmp dword ptr [gMap_view], 2
            jne L004e4b91
            mov eax, dword ptr [gRender_screen]
            mov cx, word ptr [gMap_render_x_i]
            mov word ptr [eax + 0x30], cx
            mov edx, dword ptr [gRender_screen]
            mov ax, word ptr [gMap_render_y_i]
            mov word ptr [edx + 0x32], ax
            mov ecx, dword ptr [gRender_screen]
            mov dx, word ptr [gMap_render_width_i]
            mov word ptr [ecx + 0x34], dx
            mov eax, dword ptr [gRender_screen]
            mov cx, word ptr [gMap_render_height_i]
            mov word ptr [eax + 0x36], cx
            jmp L004e4bdf
    L004e4b91:
            mov edx, dword ptr [gRender_screen]
            mov ax, word ptr [gProgram_state+0x54]
            mov word ptr [edx + 0x30], ax
            mov edx, dword ptr [gRender_screen]
            mov cx, word ptr [gProgram_state+0x58]
            mov word ptr [edx + 0x32], cx
            mov eax, dword ptr [gProgram_state+0x60]
            mov ecx, dword ptr [gProgram_state+0x58]
            sub eax, ecx
            mov ecx, dword ptr [gRender_screen]
            mov word ptr [ecx + 0x36], ax
            mov edx, dword ptr [gProgram_state+0x5c]
            mov eax, dword ptr [gProgram_state+0x54]
            sub edx, eax
            mov eax, dword ptr [gRender_screen]
            mov word ptr [eax + 0x34], dx
    L004e4bdf:
            mov eax, dword ptr [gRender_screen]
            xor ecx, ecx
            movsx edx, word ptr [eax + 0x28]
            mov cx, word ptr [eax + 0x34]
            cmp ecx, edx
            mov cl, byte ptr [eax + 0x2d]
            je L004e4bfa
            and cl, 0xfb
            jmp L004e4bfd
    L004e4bfa:
            or cl, 4
    L004e4bfd:
            mov byte ptr [eax + 0x2d], cl
            mov eax, dword ptr [gRender_screen]
            mov cx, word ptr [eax + 0x34]
            shr cx, 1
            mov word ptr [eax + 0x38], cx
            mov eax, dword ptr [gRender_screen]
            xor ecx, ecx
            mov dx, word ptr [eax + 0x36]
            shr dx, 1
            mov word ptr [eax + 0x3a], dx
            mov eax, dword ptr [gRender_screen]
            xor edx, edx
            mov cx, word ptr [eax + 0x34]
            mov dword ptr [gWidth], ecx
            mov dx, word ptr [eax + 0x36]
            mov dword ptr [gHeight], edx
            call ReinitialiseForwardCamera
            mov eax, dword ptr [gRender_screen]
            xor ecx, ecx
            xor edx, edx
            mov cx, word ptr [eax + 0x36]
            mov dx, word ptr [eax + 0x34]
            push ecx
            xor ecx, ecx
            mov cx, word ptr [eax + 0x32]
            push edx
            xor edx, edx
            push ecx
            mov dx, word ptr [eax + 0x30]
            mov ecx, dword ptr [gHud_tinted1]
            call SetTintedPolySize
            mov eax, dword ptr [gRender_screen]
            xor edx, edx
            xor ecx, ecx
            mov dx, word ptr [eax + 0x36]
            mov cx, word ptr [eax + 0x34]
            push edx
            xor edx, edx
            mov dx, word ptr [eax + 0x32]
            push ecx
            mov ecx, dword ptr [gHud_tinted2]
            push edx
            xor edx, edx
            mov dx, word ptr [eax + 0x30]
            call SetTintedPolySize
            mov eax, dword ptr [gRender_screen]
            xor ecx, ecx
            xor edx, edx
            mov cx, word ptr [eax + 0x36]
            mov dx, word ptr [eax + 0x34]
            push ecx
            xor ecx, ecx
            mov cx, word ptr [eax + 0x32]
            push edx
            xor edx, edx
            push ecx
            mov dx, word ptr [eax + 0x30]
            mov ecx, dword ptr [gHud_tinted4]
            call SetTintedPolySize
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
    }
}
