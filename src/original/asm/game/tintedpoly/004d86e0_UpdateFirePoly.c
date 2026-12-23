/* Original assembly of UpdateFirePoly. tintedpoly.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d86e0
void C2_NAKED C2_HOOK_FASTCALL UpdateFirePoly(int pIndex) {
    __asm {
            sub esp, 0x210
            mov eax, dword ptr [gINT_006a0444]
            push ebx
            push ebp
            mov edx, ecx
            push esi
            push edi
            test eax, eax
            mov dword ptr [esp + 0x1c], edx
            jne L004d8723
            lea eax, [edx + edx*4]
            mov ecx, 0x800
            shl eax, 6
            add eax, edx
            lea esi, [eax + eax*4]
            shl esi, 4
            xor eax, eax
            lea edi, [esi + gTintedPolys+0x2448]
            rep stosd
            mov ecx, 0x800
            lea edi, [esi + gTintedPolys+0x4448]
            rep stosd
    L004d8723:
            lea eax, [edx + edx*4]
            xor edi, edi
            shl eax, 6
            add eax, edx
            mov ebx, 5
            lea eax, [eax + eax*4]
            shl eax, 2
            mov dword ptr [esp + 0x14], eax
    L004d873c:
            mov dword ptr [esp + 0x10], 2
    L004d8744:
            mov edx, dword ptr [gINT_006a044c]
            mov esi, 0xff
            sub esi, edx
            mov edx, ebx
            lea ecx, [edi - 5]
            call IRandomBetween
            mov edx, 0x13
            mov ecx, 0xd
            mov ebp, eax
            call IRandomBetween
            add ebp, eax
            shl ebp, 6
            add ebp, edi
            mov dword ptr [esp + 0x18], ebp
            mov ebp, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x18]
            add eax, ebp
            mov dword ptr [eax*4 + gTintedPolys+0x2534], esi
            mov eax, dword ptr [esp + 0x10]
            dec eax
            mov dword ptr [esp + 0x10], eax
            jne L004d8744
            inc edi
            dec ebx
            cmp ebx, 1
            jg L004d873c
            mov eax, dword ptr [gINT_006a0444]
            mov edi, dword ptr [gINT_006a044c]
            cmp eax, 0x96
            jle L004d87b3
            inc edi
            mov dword ptr [gINT_006a044c], edi
    L004d87b3:
            mov eax, dword ptr [gINT_006a0440]
            inc eax
            cmp eax, 0x40
            mov dword ptr [gINT_006a0440], eax
            jl L004d87cd
            mov dword ptr [gINT_006a0440], 0
    L004d87cd:
            mov ecx, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x10], 0x3e
            lea eax, [ecx + ecx*4]
            shl eax, 6
            add eax, ecx
            lea ebx, [eax + eax*4]
            shl ebx, 4
            mov dword ptr [esp + 0x14], ebx
            lea esi, [ebx + gTintedPolys+0x2548]
    L004d87f1:
            mov ecx, esi
            mov edx, 0x1e
    L004d87f8:
            mov eax, dword ptr [ecx + 0x104]
            add eax, dword ptr [ecx - 0xfc]
            add eax, dword ptr [ecx + 8]
            add eax, dword ptr [ecx]
            shr eax, 2
            add eax, dword ptr [ecx + 4]
            shr eax, 1
            sub eax, dword ptr [ecx - 0x1ffc]
            sub eax, edi
            test eax, eax
            jle L004d8825
            mov dword ptr [ecx + 0x2000], eax
            jmp L004d882f
    L004d8825:
            mov dword ptr [ecx + 0x2000], 0
    L004d882f:
            add ecx, 0x100
            dec edx
            jne L004d87f8
            mov eax, dword ptr [esp + 0x10]
            add esi, 4
            dec eax
            mov dword ptr [esp + 0x10], eax
            jne L004d87f1
            cmp dword ptr [gINT_006a0444], 0x96
            jge L004d88a1
            mov edx, 6
            xor ecx, ecx
            call IRandomBetween
            cmp eax, 3
            jle L004d88a1
            mov edx, 0x14
            mov ecx, 0xc
            call IRandomBetween
            mov edx, 0x37
            mov ecx, 0x1e
            mov esi, eax
            call IRandomBetween
            shl esi, 6
            add esi, eax
            add esi, ebp
            shl esi, 2
            mov dword ptr [esi + gTintedPolys+0x2448], 0xff
            mov dword ptr [esi + gTintedPolys+0x4448], 0xbf
    L004d88a1:
            mov ecx, 0x800
            lea esi, [ebx + gTintedPolys+0x4448]
            lea edi, [ebx + gTintedPolys+0x2448]
            xor ebx, ebx
            rep movsd
            lea ecx, [ebp*4 + gTintedPolys+0x4448]
            mov dword ptr [esp + 0x10], ecx
    L004d88c1:
            mov edi, dword ptr [esp + 0x10]
            xor esi, esi
    L004d88c7:
            mov edx, dword ptr [edi]
            mov ecx, dword ptr [esp + 0x14]
            add edx, ebp
            mov eax, dword ptr [edx*4 + gTintedPolys+0x48]
            mov edx, dword ptr [ecx + gTintedPolys+0x44]
            push eax
            push ebx
            push esi
            push edx
            call BrPixelmapPixelSet
            add esp, 0x10
            inc esi
            add edi, 0x100
            cmp esi, 0x20
            jl L004d88c7
            mov ecx, dword ptr [esp + 0x10]
            inc ebx
            add ecx, 4
            cmp ebx, 0x40
            mov dword ptr [esp + 0x10], ecx
            jl L004d88c1
            mov ebp, dword ptr [esp + 0x14]
            push 0xfff
            mov eax, dword ptr [ebp + gTintedPolys+0x44]
            push eax
            call BrMapUpdate
            mov ecx, dword ptr [gINT_006a0444]
            mov esi, 0xa
            mov eax, ecx
            add esp, 8
            cdq
            idiv esi
            test edx, edx
            jne L004d89e9
            mov eax, dword ptr [gINT_006a0448]
            xor ebx, ebx
            cmp eax, ebx
            je L004d89eb
            cmp ecx, esi
            jle L004d89eb
            mov esi, 1
    L004d8951:
            push offset gMatchString_0065e8f4
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x24]
            call PathCat
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            xor eax, eax
            push offset gMatchString_0065e8f0
            repne scasb
            not ecx
            dec ecx
            push esi
            push offset gMatchString_0065e8e8
            lea ecx, [esp + ecx + 0x2c]
            push ecx
            call sprintf
            add esp, 0x10
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x20]
            call DRfopen
            cmp eax, ebx
            je L004d89b0
            push eax
            call fclose
            add esp, 4
            inc esi
            cmp esi, 0x2710
            jl L004d8951
            jmp L004d89ca
    L004d89b0:
            lea edx, [esp + 0x20]
            lea eax, [esp + 0x120]
            push edx
            push 0x59101c
            push eax
            call sprintf
            add esp, 0xc
    L004d89ca:
            mov ecx, dword ptr [ebp + gTintedPolys+0x44]
            lea edx, [esp + 0x120]
            push ecx
            push edx
            call BrPixelmapSave
            mov ecx, dword ptr [gINT_006a0444]
            add esp, 8
            jmp L004d89eb
    L004d89e9:
            xor ebx, ebx
    L004d89eb:
            inc ecx
            cmp ecx, 0xc8
            mov dword ptr [gINT_006a0444], ecx
            jl L004d8a0c
            mov dword ptr [gINT_006a0444], ebx
            mov dword ptr [gINT_006a0448], ebx
            mov dword ptr [gINT_006a044c], ebx
    L004d8a0c:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x210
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
    }
}
