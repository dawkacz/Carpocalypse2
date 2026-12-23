/* Original assembly of UpdateTintedPolyByMaterial. tintedpoly.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d7d80
void C2_NAKED C2_HOOK_FASTCALL UpdateTintedPolyByMaterial(int pIndex) {
    __asm {
            sub esp, 0x14
            push ebx
            push ebp
            push esi
            lea esi, [ecx + ecx*4]
            shl esi, 6
            add esi, ecx
            push edi
            lea esi, [esi + esi*4]
            shl esi, 4
            mov eax, dword ptr [esi + gTintedPolys+0x34]
            test eax, eax
            je L004d803b
            mov eax, dword ptr [esi + gTintedPolys+0x2c]
            test eax, eax
            je L004d803b
            mov eax, dword ptr [eax + 0x40]
            test eax, eax
            je L004d7edd
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L004d7edd
            xor ebp, ebp
            xor ebx, ebx
            mov bp, word ptr [eax + 0x34]
            mov bx, word ptr [eax + 0x36]
            mov dword ptr [esp + 0x20], ebx
            mov edi, ebp
            shr ebx, 2
            shr edi, 2
            push ebx
            push edi
            push eax
            call BrPixelmapPixelGet
            xor edx, edx
            mov dword ptr [esp + 0x1c], eax
            mov dl, ah
            and eax, 0xff
            xor ecx, ecx
            mov dword ptr [esp + 0x20], eax
            mov cl, byte ptr [esp + 0x1e]
            mov eax, dword ptr [esi + gTintedPolys+0x2c]
            add esp, 0xc
            mov dword ptr [esp + 0x18], ecx
            mov ecx, dword ptr [eax + 0x40]
            sub ebp, edi
            push ebx
            push ebp
            push ecx
            mov dword ptr [esp + 0x28], edx
            call BrPixelmapPixelGet
            mov ecx, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x1c], eax
            xor edx, edx
            add esp, 0xc
            mov dl, byte ptr [esp + 0x12]
            add ecx, edx
            mov edx, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x18], ecx
            xor ecx, ecx
            mov cl, ah
            and eax, 0xff
            add edx, ecx
            mov ecx, dword ptr [esp + 0x14]
            add ecx, eax
            mov eax, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x1c], edx
            mov edx, dword ptr [esi + gTintedPolys+0x2c]
            sub eax, ebx
            mov dword ptr [esp + 0x14], ecx
            mov dword ptr [esp + 0x20], eax
            push eax
            mov eax, dword ptr [edx + 0x40]
            push edi
            push eax
            call BrPixelmapPixelGet
            mov ebx, dword ptr [esp + 0x28]
            mov edi, dword ptr [esp + 0x24]
            xor edx, edx
            mov dword ptr [esp + 0x1c], eax
            xor ecx, ecx
            mov dl, ah
            mov cl, byte ptr [esp + 0x1e]
            add ebx, edx
            mov edx, dword ptr [esp + 0x20]
            and eax, 0xff
            add edi, ecx
            mov ecx, dword ptr [esi + gTintedPolys+0x2c]
            add esp, 0xc
            add edx, eax
            mov eax, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x14], edx
            mov edx, dword ptr [ecx + 0x40]
            push eax
            push ebp
            push edx
            call BrPixelmapPixelGet
            mov dword ptr [esp + 0x1c], eax
            xor ecx, ecx
            mov cl, byte ptr [esp + 0x1e]
            add esp, 0xc
            add ecx, edi
            sar ecx, 2
            xor edx, edx
            mov edi, ecx
            mov dl, ah
            and eax, 0xff
            add edx, ebx
            sar edx, 2
            mov ebx, edx
            mov edx, dword ptr [esp + 0x14]
            add eax, edx
            sar eax, 2
            mov ebp, eax
            jmp L004d7eef
    L004d7edd:
            mov edi, dword ptr [gTintedColourMap_red]
            mov ebx, dword ptr [gTintedColourMap_grn]
            mov ebp, dword ptr [gTintedColourMap_blu]
    L004d7eef:
            call GetTotalTime
            mov edx, dword ptr [esi + gTintedPolys+0x14]
            mov ecx, dword ptr [esi + gTintedPolys+0xc]
            add edx, dword ptr [esi + gTintedPolys+0x10]
            add edx, ecx
            jne L004d7f4e
            mov dword ptr [esi + gTintedPolys+0xc], edi
            mov dword ptr [esi + gTintedPolys+0x10], ebx
            shl edi, 8
            or edi, ebx
            mov dword ptr [esi + gTintedPolys+0x14], ebp
            mov dword ptr [esi + gTintedPolys+0x3c], eax
            mov eax, dword ptr [esi + gTintedPolys+0x4]
            shl edi, 8
            or edi, ebp
            push 4
            mov dword ptr [eax + 8], edi
            mov ecx, dword ptr [esi + gTintedPolys+0x4]
            push ecx
            call BrMaterialUpdate
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret
    L004d7f4e:
            sub eax, dword ptr [esi + gTintedPolys+0x3c]
            xor edx, edx
            shr eax, 0xc
            jns L004d7f5d
            xor eax, eax
    L004d7f5d:
            test eax, eax
            je L004d803b
            cmp ecx, edi
            je L004d7f9e
            jge L004d7f76
            lea edx, [eax + ecx]
            mov dword ptr [esi + gTintedPolys+0xc], edx
            jmp L004d7f7e
    L004d7f76:
            sub ecx, eax
            mov dword ptr [esi + gTintedPolys+0xc], ecx
    L004d7f7e:
            mov ecx, dword ptr [esi + gTintedPolys+0xc]
            mov edx, edi
            sub edx, eax
            cmp ecx, edx
            jle L004d7f99
            lea edx, [eax + edi]
            cmp ecx, edx
            jge L004d7f99
            mov dword ptr [esi + gTintedPolys+0xc], edi
    L004d7f99:
            mov edx, 1
    L004d7f9e:
            mov ecx, dword ptr [esi + gTintedPolys+0x10]
            cmp ecx, ebx
            je L004d7fd0
            jge L004d7fae
            add ecx, eax
            jmp L004d7fb0
    L004d7fae:
            sub ecx, eax
    L004d7fb0:
            mov edx, ebx
            mov dword ptr [esi + gTintedPolys+0x10], ecx
            sub edx, eax
            cmp ecx, edx
            jle L004d7fcb
            lea edx, [eax + ebx]
            cmp ecx, edx
            jge L004d7fcb
            mov dword ptr [esi + gTintedPolys+0x10], ebx
    L004d7fcb:
            mov edx, 1
    L004d7fd0:
            mov ecx, dword ptr [esi + gTintedPolys+0x14]
            cmp ecx, ebp
            je L004d8001
            jge L004d7fe0
            add ecx, eax
            jmp L004d7fe2
    L004d7fe0:
            sub ecx, eax
    L004d7fe2:
            mov edx, ebp
            mov dword ptr [esi + gTintedPolys+0x14], ecx
            sub edx, eax
            cmp ecx, edx
            jle L004d7ffc
            add eax, ebp
            cmp ecx, eax
            jge L004d7ffc
            mov dword ptr [esi + gTintedPolys+0x14], ebp
    L004d7ffc:
            mov edx, 1
    L004d8001:
            test edx, edx
            je L004d803b
            mov eax, dword ptr [esi + gTintedPolys+0xc]
            mov ebp, dword ptr [esi + gTintedPolys+0x10]
            mov edi, dword ptr [esi + gTintedPolys+0x14]
            mov ecx, dword ptr [esi + gTintedPolys+0x4]
            shl eax, 8
            or eax, ebp
            push 4
            shl eax, 8
            or eax, edi
            mov dword ptr [ecx + 8], eax
            mov edx, dword ptr [esi + gTintedPolys+0x4]
            push edx
            call BrMaterialUpdate
            add esp, 8
    L004d803b:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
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
