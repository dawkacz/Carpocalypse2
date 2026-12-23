/* Original assembly of DisposeTexturingMaterials. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004489d0
void C2_NAKED C2_HOOK_FASTCALL DisposeTexturingMaterials(void) {
    __asm {
            mov eax, dword ptr [gWall_texturing_level]
            sub esp, 8
            cmp eax, 1
            push ebx
            push ebp
            push esi
            push edi
            jne L00448a8c
            mov esi, dword ptr [gProgram_state+0x1bb4]
            xor ebx, ebx
            mov dword ptr [esp + 0x14], esi
            mov eax, dword ptr [esi + 0x14]
            cmp eax, ebx
            je L00448a01
            cmp byte ptr [eax], 0x26
            je L00448b6c
    L00448a01:
            cmp byte ptr [esi + 0x12], 1
            jne L00448a82
            mov ebp, dword ptr [esi + 0x18]
            cmp ebp, ebx
            je L00448a82
            cmp word ptr [ebp + 0x12], bx
            mov dword ptr [esp + 0x10], ebx
            jbe L00448a6c
    L00448a18:
            mov eax, ebx
            and eax, 0xffff
            lea esi, [eax + eax*4]
            mov eax, dword ptr [ebp + 0xc]
            shl esi, 3
            mov edi, dword ptr [esi + eax + 8]
            test edi, edi
            je L00448a61
            mov ecx, dword ptr [edi + 4]
            mov edx, offset gWall_texturing_tweakers+0x3c
            call HasThisSuffix
            test eax, eax
            je L00448a50
            mov ecx, dword ptr [edi + 4]
            mov edx, offset gWall_texturing_tweakers+0x3c
            call UnsuffixedMaterial
            jmp L00448a52
    L00448a50:
            xor eax, eax
    L00448a52:
            test eax, eax
            je L00448a61
            mov ecx, dword ptr [ebp + 0xc]
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esi + ecx + 8], eax
    L00448a61:
            inc ebx
            cmp bx, word ptr [ebp + 0x12]
            jb L00448a18
            mov esi, dword ptr [esp + 0x14]
    L00448a6c:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L00448a82
            push 0x7fff
            push ebp
            call BrModelUpdate
            add esp, 8
    L00448a82:
            push offset WallLinearToPersp
            jmp L00448b5e
    L00448a8c:
            test eax, eax
            jne L00448b6c
            mov esi, dword ptr [gProgram_state+0x1bb4]
            mov dword ptr [esp + 0x14], esi
            mov eax, dword ptr [esi + 0x14]
            test eax, eax
            je L00448aae
            cmp byte ptr [eax], 0x26
            je L00448b6c
    L00448aae:
            cmp byte ptr [esi + 0x12], 1
            jne L00448b59
            mov ebp, dword ptr [esi + 0x18]
            xor ebx, ebx
            cmp ebp, ebx
            je L00448b59
            cmp word ptr [ebp + 0x12], bx
            mov dword ptr [esp + 0x10], ebx
            jbe L00448b43
    L00448acf:
            mov edx, dword ptr [ebp + 0xc]
            mov eax, ebx
            and eax, 0xffff
            lea esi, [eax + eax*4]
            shl esi, 3
            mov edi, dword ptr [esi + edx + 8]
            test edi, edi
            je L00448b38
            mov ecx, dword ptr [edi + 4]
            mov edx, offset gWall_texturing_tweakers+0x34
            call HasThisSuffix
            test eax, eax
            je L00448b07
            mov ecx, dword ptr [edi + 4]
            mov edx, offset gWall_texturing_tweakers+0x34
            call UnsuffixedMaterial
            jmp L00448b29
    L00448b07:
            mov ecx, dword ptr [edi + 4]
            mov edx, offset gWall_texturing_tweakers+0x3c
            call HasThisSuffix
            test eax, eax
            je L00448b27
            mov ecx, dword ptr [edi + 4]
            mov edx, offset gWall_texturing_tweakers+0x3c
            call UnsuffixedMaterial
            jmp L00448b29
    L00448b27:
            xor eax, eax
    L00448b29:
            test eax, eax
            je L00448b38
            mov ecx, dword ptr [ebp + 0xc]
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esi + ecx + 8], eax
    L00448b38:
            inc ebx
            cmp bx, word ptr [ebp + 0x12]
            jb L00448acf
            mov esi, dword ptr [esp + 0x14]
    L00448b43:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L00448b59
            push 0x7fff
            push ebp
            call BrModelUpdate
            add esp, 8
    L00448b59:
            push offset WallUntexToPersp
    L00448b5e:
            push offset ProcessFaceMaterials
            push esi
            call BrActorEnum
            add esp, 0xc
    L00448b6c:
            mov eax, dword ptr [gRoad_texturing_level]
            xor ebx, ebx
            cmp eax, ebx
            jne L00448c2a
            mov esi, dword ptr [gProgram_state+0x1bb4]
            mov dword ptr [esp + 0x14], esi
            mov eax, dword ptr [esi + 0x14]
            cmp eax, ebx
            je L00448b95
            cmp byte ptr [eax], 0x26
            je L00448c2a
    L00448b95:
            cmp byte ptr [esi + 0x12], 1
            jne L00448c17
            mov ebp, dword ptr [esi + 0x18]
            cmp ebp, ebx
            je L00448c17
            cmp word ptr [ebp + 0x12], 0
            mov dword ptr [esp + 0x10], ebx
            jbe L00448c01
    L00448bad:
            mov edx, dword ptr [ebp + 0xc]
            mov eax, ebx
            and eax, 0xffff
            lea esi, [eax + eax*4]
            shl esi, 3
            mov edi, dword ptr [esi + edx + 8]
            test edi, edi
            je L00448bf6
            mov ecx, dword ptr [edi + 4]
            mov edx, offset gWall_texturing_tweakers+0x44
            call HasThisSuffix
            test eax, eax
            je L00448be5
            mov ecx, dword ptr [edi + 4]
            mov edx, offset gWall_texturing_tweakers+0x44
            call UnsuffixedMaterial
            jmp L00448be7
    L00448be5:
            xor eax, eax
    L00448be7:
            test eax, eax
            je L00448bf6
            mov ecx, dword ptr [ebp + 0xc]
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esi + ecx + 8], eax
    L00448bf6:
            inc ebx
            cmp bx, word ptr [ebp + 0x12]
            jb L00448bad
            mov esi, dword ptr [esp + 0x14]
    L00448c01:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L00448c17
            push 0x7fff
            push ebp
            call BrModelUpdate
            add esp, 8
    L00448c17:
            push offset RoadUntexToPersp
            push offset ProcessFaceMaterials
            push esi
            call BrActorEnum
            add esp, 0xc
    L00448c2a:
            cmp dword ptr [gWall_texturing_level], 2
            jne L00448c40
            cmp dword ptr [gRoad_texturing_level], 1
            je L00448ccb
    L00448c40:
            mov esi, dword ptr [gProgram_state+0x1bb4]
            mov dword ptr [esp + 0x14], esi
            mov eax, dword ptr [esi + 0x14]
            test eax, eax
            je L00448c56
            cmp byte ptr [eax], 0x26
            je L00448ccb
    L00448c56:
            cmp byte ptr [esi + 0x12], 1
            jne L00448cb8
            mov edi, dword ptr [esi + 0x18]
            test edi, edi
            je L00448cb8
            xor ebx, ebx
            xor ebp, ebp
            cmp word ptr [edi + 0x12], bx
            jbe L00448ca6
    L00448c6d:
            mov edx, dword ptr [edi + 0xc]
            mov eax, ebx
            and eax, 0xffff
            lea esi, [eax + eax*4]
            shl esi, 3
            mov eax, dword ptr [esi + edx + 8]
            test eax, eax
            je L00448c9b
            mov edx, ebx
            mov ecx, edi
            call DisposeSuffixedMaterials
            test eax, eax
            je L00448c9b
            mov ecx, dword ptr [edi + 0xc]
            mov ebp, eax
            mov dword ptr [esi + ecx + 8], eax
    L00448c9b:
            inc ebx
            cmp bx, word ptr [edi + 0x12]
            jb L00448c6d
            mov esi, dword ptr [esp + 0x14]
    L00448ca6:
            test ebp, ebp
            je L00448cb8
            push 0x7fff
            push edi
            call BrModelUpdate
            add esp, 8
    L00448cb8:
            push offset DisposeSuffixedMaterials
            push offset ProcessFaceMaterials
            push esi
            call BrActorEnum
            add esp, 0xc
    L00448ccb:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    }
}
