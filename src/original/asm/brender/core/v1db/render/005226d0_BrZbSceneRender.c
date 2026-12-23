/* Original assembly of BrZbSceneRender. render.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005226d0
void C2_NAKED C2_HOOK_CDECL BrZbSceneRender(br_actor* world, br_actor* camera, br_pixelmap* colour_buffer, br_pixelmap* depth_buffer) {
    __asm {
            mov edx, dword ptr [v1db+0xc]
            test edx, edx
            je L005228d4
            mov eax, dword ptr [esp + 0xc]
            push edi
            push esi
            mov esi, dword ptr [esp + 0xc]
            mov dword ptr [v1db+0x8], 1
            mov dword ptr [v1db+0x98], esi
            mov dword ptr [v1db+0x4fc], eax
            mov cx, word ptr [eax + 0x34]
            movsx edi, word ptr [eax + 0x38]
            push ebp
            push ebx
            mov ebx, ecx
            and ebx, 0xffff
            shr ebx, 1
            sub edi, ebx
            mov dword ptr [esp + 0x14], edi
            fild dword ptr [esp + 0x14]
            shr cx, 1
            and ecx, 0xffff
            mov dword ptr [esp + 0x14], ecx
            fild dword ptr [esp + 0x14]
            fdivp st(1), st(0)
            fstp dword ptr [v1db+0x4e4]
            mov cx, word ptr [eax + 0x36]
            movsx edi, word ptr [eax + 0x3a]
            mov ebx, ecx
            and ebx, 0xffff
            shr ebx, 1
            sub edi, ebx
            mov dword ptr [esp + 0x14], edi
            xor edi, edi
            fild dword ptr [esp + 0x14]
            shr cx, 1
            and ecx, 0xffff
            mov dword ptr [esp + 0x14], ecx
            xor ecx, ecx
            fild dword ptr [esp + 0x14]
            fdivp st(1), st(0)
            fchs
            fstp dword ptr [v1db+0x4e8]
            mov di, word ptr [eax + 0x34]
            mov cx, word ptr [eax + 0x30]
            shr edi, 1
            add ecx, edi
            mov dword ptr [esp + 0x14], ecx
            fild dword ptr [esp + 0x14]
            fsub dword ptr [gMatchFloat_0058b7d8]
            fstp dword ptr [v1db+0x4ec]
            mov cx, word ptr [eax + 0x34]
            shr cx, 1
            and ecx, 0xffff
            mov dword ptr [esp + 0x14], ecx
            fild dword ptr [esp + 0x14]
            fstp dword ptr [v1db+0x4f4]
            mov cx, word ptr [eax + 0x36]
            shr cx, 1
            and ecx, 0xffff
            mov dword ptr [esp + 0x14], ecx
            fild dword ptr [esp + 0x14]
            fsub dword ptr [gMatchFloat_0058b7d8]
            fstp dword ptr [v1db+0x4f0]
            mov cx, word ptr [eax + 0x36]
            shr cx, 1
            and ecx, 0xffff
            mov dword ptr [esp + 0x14], ecx
            fild dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [v1db+0x4f8]
            mov ecx, dword ptr [edx]
            push eax
            push 0xf9
            push 0
            push 0x7d
            push edx
            call dword ptr [ecx + 0x80]
            mov ecx, dword ptr [esp + 0x34]
            mov eax, dword ptr [v1db+0xc]
            add esp, 0x14
            mov edx, dword ptr [eax]
            push ecx
            push 0xfa
            push 0
            push 0x7d
            push eax
            call dword ptr [edx + 0x80]
            mov eax, dword ptr [v1db+0xc]
            add esp, 0x14
            mov edx, dword ptr [eax]
            push 1
            push 0xac
            push 0
            push 0x7b
            push eax
            call dword ptr [edx + 0x80]
            mov eax, dword ptr [esp + 0x2c]
            add esp, 0x14
            mov dword ptr [v1db+0x4c0], 0
            push eax
            push esi
            call BrDbSceneRenderBegin
            mov eax, dword ptr [esi + 0x18]
            mov ebx, dword ptr [v1db+0x4b8]
            mov ebp, dword ptr [v1db+0x4bc]
            mov edi, dword ptr [v1db+0x4c0]
            add esp, 8
            mov byte ptr [esp + 0x14], 0
            test eax, eax
            je L00522871
            mov ebx, eax
    L00522871:
            mov eax, dword ptr [esi + 0x1c]
            test eax, eax
            je L0052287a
            mov ebp, eax
    L0052287a:
            mov eax, dword ptr [esi + 0x24]
            test eax, eax
            je L00522883
            mov edi, eax
    L00522883:
            mov al, byte ptr [esi + 0x20]
            test al, al
            je L0052288e
            mov byte ptr [esp + 0x14], al
    L0052288e:
            mov esi, dword ptr [esi + 8]
            test esi, esi
            je L005228b1
    L00522895:
            mov cx, word ptr [v1db+0x94]
            mov edx, dword ptr [esp + 0x14]
            push ecx
            push edx
            push edi
            push ebp
            push ebx
            push esi
            call actorRender
            mov esi, dword ptr [esi]
            test esi, esi
            jne L00522895
    L005228b1:
            mov eax, dword ptr [v1db+0xc]
            push 0
            push eax
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0xfc]
            add esp, 8
            xor eax, eax
            mov dword ptr [v1db+0x8], eax
            mov dword ptr [v1db+0x98], eax
            pop ebx
            pop ebp
            pop esi
            pop edi
    L005228d4:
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
    }
}
