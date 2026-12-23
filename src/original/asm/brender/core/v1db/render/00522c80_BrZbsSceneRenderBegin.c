/* Original assembly of BrZbsSceneRenderBegin. render.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00522c80
void C2_NAKED C2_HOOK_CDECL BrZbsSceneRenderBegin(br_actor* world, br_actor* camera, br_pixelmap* colour_buffer, br_pixelmap* depth_buffer) {
    __asm {
            mov eax, dword ptr [esp + 0xc]
            push esi
            mov esi, dword ptr [esp + 8]
            mov dword ptr [v1db+0x8], 3
            mov dword ptr [v1db+0x98], esi
            mov dword ptr [v1db+0x4fc], eax
            mov cx, word ptr [eax + 0x34]
            push edi
            movsx edx, word ptr [eax + 0x38]
            mov edi, ecx
            and edi, 0xffff
            shr edi, 1
            sub edx, edi
            mov dword ptr [esp + 0xc], edx
            fild dword ptr [esp + 0xc]
            shr cx, 1
            and ecx, 0xffff
            mov dword ptr [esp + 0xc], ecx
            fild dword ptr [esp + 0xc]
            fdivp st(1), st(0)
            fstp dword ptr [v1db+0x4e4]
            mov cx, word ptr [eax + 0x36]
            movsx edx, word ptr [eax + 0x3a]
            mov edi, ecx
            and edi, 0xffff
            shr edi, 1
            sub edx, edi
            mov dword ptr [esp + 0xc], edx
            xor edx, edx
            fild dword ptr [esp + 0xc]
            shr cx, 1
            and ecx, 0xffff
            mov dword ptr [esp + 0xc], ecx
            xor ecx, ecx
            fild dword ptr [esp + 0xc]
            fdivp st(1), st(0)
            fchs
            fstp dword ptr [v1db+0x4e8]
            mov dx, word ptr [eax + 0x34]
            mov cx, word ptr [eax + 0x30]
            shr edx, 1
            add ecx, edx
            mov dword ptr [esp + 0xc], ecx
            fild dword ptr [esp + 0xc]
            fsub dword ptr [gMatchFloat_0058b7d8]
            fstp dword ptr [v1db+0x4ec]
            mov cx, word ptr [eax + 0x34]
            shr cx, 1
            and ecx, 0xffff
            mov dword ptr [esp + 0xc], ecx
            fild dword ptr [esp + 0xc]
            fstp dword ptr [v1db+0x4f4]
            mov dx, word ptr [eax + 0x36]
            shr dx, 1
            and edx, 0xffff
            mov dword ptr [esp + 0xc], edx
            fild dword ptr [esp + 0xc]
            fsub dword ptr [gMatchFloat_0058b7d8]
            fstp dword ptr [v1db+0x4f0]
            mov cx, word ptr [eax + 0x36]
            shr cx, 1
            and ecx, 0xffff
            mov dword ptr [esp + 0xc], ecx
            mov ecx, dword ptr [v1db+0xc]
            fild dword ptr [esp + 0xc]
            fchs
            fstp dword ptr [v1db+0x4f8]
            mov edx, dword ptr [ecx]
            push eax
            push 0xf9
            push 0
            push 0x7d
            push ecx
            call dword ptr [edx + 0x80]
            mov eax, dword ptr [v1db+0xc]
            add esp, 0x14
            mov ecx, dword ptr [eax]
            push 0
            push 0xfa
            push 0
            push 0x7d
            push eax
            call dword ptr [ecx + 0x80]
            mov ecx, dword ptr [esp + 0x2c]
            mov eax, dword ptr [v1db+0xc]
            add esp, 0x14
            mov edx, dword ptr [eax]
            push ecx
            push 0xfa
            push 0
            push 0x7d
            push eax
            call dword ptr [edx + 0x80]
            mov edx, dword ptr [v1db+0x4d0]
            mov edi, dword ptr [esp + 0x24]
            mov dword ptr [v1db+0x4d8], edx
            mov edx, dword ptr [v1db+0x4c4]
            mov eax, dword ptr [edi + 0x5c]
            add esp, 0x14
            mov ecx, dword ptr [eax + 0xc]
            mov dword ptr [edx + 0x10], ecx
            mov ecx, dword ptr [v1db+0x4c4]
            mov eax, dword ptr [eax + 8]
            mov dword ptr [ecx + 0xc], eax
            mov edx, dword ptr [v1db+0x4c4]
            mov word ptr [edx + 0x22], 0
            mov edx, dword ptr [v1db+0x4c4]
            mov eax, dword ptr [v1db+0xc]
            push edx
            push 0x102
            mov dword ptr [v1db+0x4cc], 0
            mov ecx, dword ptr [eax]
            push 0
            push 0x7b
            push eax
            call dword ptr [ecx + 0x80]
            mov eax, dword ptr [v1db+0xc]
            add esp, 0x14
            mov ecx, dword ptr [eax]
            push offset v1db+0x4d0
            push 0x103
            push 0
            push 0x7b
            push eax
            call dword ptr [ecx + 0x80]
            mov eax, dword ptr [v1db+0xc]
            add esp, 0x14
            mov edx, dword ptr [eax]
            push 0x1b3
            push 0xac
            push 0
            push 0x7b
            push eax
            call dword ptr [edx + 0x80]
            mov eax, dword ptr [v1db+0x4c4]
            add esp, 0x14
            mov dword ptr [v1db+0x4c0], eax
            push edi
            push esi
            call BrDbSceneRenderBegin
            add esp, 8
            pop edi
            pop esi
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
    }
}
