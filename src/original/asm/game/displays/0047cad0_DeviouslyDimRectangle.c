/* Original assembly of DeviouslyDimRectangle. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047cad0
void C2_NAKED C2_HOOK_FASTCALL DeviouslyDimRectangle(br_pixelmap* pPixelmap, int pLeft, int pTop, int pRight, int pBottom, int pKnock_out_corners) {
    __asm {
            push ecx
            mov eax, dword ptr [gDim_model]
            mov dword ptr [esp], edx
            _emit 0xdb
        _emit 0x44
        _emit 0x24
        _emit 0x00
            mov ecx, dword ptr [eax + 8]
            push 1
            fstp dword ptr [ecx + 0x28]
            mov edx, dword ptr [gDim_model]
            fild dword ptr [esp + 0x10]
            mov eax, dword ptr [edx + 8]
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gDim_model]
            mov eax, dword ptr [edx + 8]
            fstp dword ptr [eax + 0x78]
            mov ecx, dword ptr [gDim_model]
            fild dword ptr [esp + 0xc]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], edx
            mov eax, dword ptr [gDim_model]
            mov ecx, dword ptr [eax + 8]
            fchs
            fstp dword ptr [ecx + 0x7c]
            mov edx, dword ptr [gDim_model]
            fild dword ptr [esp + 0x14]
            mov eax, dword ptr [edx + 8]
            mov ecx, dword ptr [eax + 0x7c]
            mov dword ptr [eax + 4], ecx
            mov edx, dword ptr [gDim_model]
            mov eax, dword ptr [edx + 8]
            fchs
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [gDim_model]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [gDim_model]
            push eax
            call BrModelUpdate
            mov ecx, dword ptr [gDim_actor]
            add esp, 8
            mov byte ptr [ecx + 0x20], 4
            mov eax, dword ptr [gDim_actor]
            mov ecx, dword ptr [eax + 4]
            test ecx, ecx
            jne L0047cb88
            mov edx, dword ptr [g2d_camera]
            push eax
            push edx
            call BrActorAdd
            add esp, 8
    L0047cb88:
            mov eax, dword ptr [gDepth_buffer]
            mov ecx, dword ptr [gBack_screen]
            push eax
            mov eax, dword ptr [g2d_camera]
            push ecx
            push eax
            push eax
            call BrZbsSceneRender
            mov eax, dword ptr [gDim_actor]
            add esp, 0x10
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            je L0047cbbe
            push eax
            call BrActorRemove
            mov eax, dword ptr [gDim_actor]
            add esp, 4
    L0047cbbe:
            mov byte ptr [eax + 0x20], 1
            pop ecx
            ret 0x10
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
