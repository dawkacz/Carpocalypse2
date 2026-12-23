/* Original assembly of SetBRenderScreenAndBuffers. graphics1.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e4980
void C2_NAKED C2_HOOK_FASTCALL SetBRenderScreenAndBuffers(int pX_offset, int pY_offset, int pWidth, int pHeight) {
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            mov ebx, edx
            mov ebp, ecx
            call PDAllocateScreenAndBack
            mov esi, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gBack_screen]
            test esi, esi
            jne L004e49a1
            xor esi, esi
            mov si, word ptr [ecx + 0x34]
    L004e49a1:
            mov edi, dword ptr [esp + 0x18]
            test edi, edi
            jne L004e49ad
            mov di, word ptr [ecx + 0x36]
    L004e49ad:
            push edi
            push esi
            push ebx
            mov edx, ebp
            call DRPixelmapAllocateSub
            mov dword ptr [gRender_screen], eax
            mov eax, dword ptr [gGraf_spec_index]
            mov dword ptr [gWidth], esi
            xor esi, esi
            lea ecx, [eax + eax*2]
            mov dword ptr [gX_offset], ebp
            mov dword ptr [gY_offset], ebx
            mov dword ptr [gHeight], edi
            lea ecx, [eax + ecx*4]
            shl ecx, 2
            cmp dword ptr [ecx + gGraf_specs+0x8], esi
            je L004e4a3a
            mov edx, dword ptr [ecx + gGraf_specs+0xc]
            mov eax, dword ptr [ecx + gGraf_specs+0x28]
            shl edx, 1
            mov ecx, dword ptr [gScreen]
            sub eax, edx
            cdq
            sub eax, edx
            sar eax, 1
            mov word ptr [ecx + 0x30], ax
            mov eax, dword ptr [gGraf_spec_index]
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            shl eax, 2
            mov ecx, dword ptr [eax + gGraf_specs+0x10]
            mov eax, dword ptr [eax + gGraf_specs+0x2c]
            shl ecx, 1
            sub eax, ecx
            cdq
            sub eax, edx
            mov edx, dword ptr [gScreen]
            sar eax, 1
            mov word ptr [edx + 0x32], ax
            jmp L004e4a82
    L004e4a3a:
            mov eax, dword ptr [ecx + gGraf_specs+0x28]
            mov ebx, dword ptr [ecx + gGraf_specs+0xc]
            mov ecx, dword ptr [gScreen]
            sub eax, ebx
            cdq
            sub eax, edx
            sar eax, 1
            mov word ptr [ecx + 0x30], ax
            mov eax, dword ptr [gGraf_spec_index]
            lea edx, [eax + eax*2]
            lea ecx, [eax + edx*4]
            shl ecx, 2
            mov eax, dword ptr [ecx + gGraf_specs+0x2c]
            mov ebx, dword ptr [ecx + gGraf_specs+0x10]
            mov ecx, dword ptr [gScreen]
            sub eax, ebx
            cdq
            sub eax, edx
            sar eax, 1
            mov word ptr [ecx + 0x32], ax
    L004e4a82:
            mov edx, dword ptr [gScreen]
            mov word ptr [edx + 0x38], si
            mov eax, dword ptr [gScreen]
            mov word ptr [eax + 0x3a], si
            mov eax, dword ptr [gBack_screen]
            cmp eax, esi
            jne L004e4aa8
            push 1
            call FatalError
            add esp, 4
    L004e4aa8:
            mov eax, dword ptr [gDepth_buffer]
            cmp eax, esi
            je L004e4ac0
            push eax
            call BrPixelmapFree
            add esp, 4
            mov dword ptr [gDepth_buffer], esi
    L004e4ac0:
            mov ecx, dword ptr [gBack_screen]
            push 1
            push ecx
            call BrPixelmapMatch
            add esp, 8
            cmp eax, esi
            mov dword ptr [gDepth_buffer], eax
            jne L004e4ae9
            push 2
            call FatalError
            mov eax, dword ptr [gDepth_buffer]
            add esp, 4
    L004e4ae9:
            mov dl, byte ptr [eax + 0x2c]
            mov eax, dword ptr [gRender_screen]
            push 0x493e0
            push offset gTemporary_physics_render_buffer
            mov cl, byte ptr [eax + 0x2c]
            push edx
            push ecx
            call BrZbsBegin
            mov eax, dword ptr [gScreen]
            add esp, 0x10
            mov dword ptr [gBrZb_initialized], 1
            mov edx, 0x40
            mov cl, byte ptr [eax + 0x2c]
            push esi
            push esi
            push 0x40
            call DRPixelmapAllocate
            mov dword ptr [gRear_pixelmap], eax
            push eax
            call BrMapAdd
            add esp, 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
            nop
            nop
            nop
    }
}
