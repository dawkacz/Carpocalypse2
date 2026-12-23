/* Original assembly of WallLinearToPersp. world2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00448390
C2_NAKED br_material* C2_HOOK_FASTCALL WallLinearToPersp(br_model* pModel, tU16 pFace) {
    __asm {
            push ecx
            mov ecx, dword ptr [ecx + 0xc]
            mov word ptr [esp], dx
            mov eax, dword ptr [esp]
            push ebx
            and eax, 0xffff
            push ebp
            push esi
            push edi
            lea eax, [eax + eax*4]
            mov eax, dword ptr [ecx + eax*8 + 8]
            or ecx, 0xffffffff
            mov ebp, dword ptr [eax + 4]
            xor eax, eax
            mov edi, ebp
            repne scasb
            not ecx
            dec ecx
            mov edi, 0x5913b4
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            test ebp, ebp
            je L00448418
            cmp edx, ecx
            jae L004483d7
            xor eax, eax
            jmp L00448418
    L004483d7:
            lea eax, [ebp + edx]
            mov esi, 0x5913b4
            sub eax, ecx
    L004483e2:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L0044840a
            test cl, cl
            je L00448406
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L0044840a
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004483e2
    L00448406:
            xor eax, eax
            jmp L0044840f
    L0044840a:
            sbb eax, eax
            sbb eax, -1
    L0044840f:
            xor ecx, ecx
            test eax, eax
            sete cl
            mov eax, ecx
    L00448418:
            test eax, eax
            je L00448478
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            push 0xcf
            repne scasb
            not ecx
            dec ecx
            mov edi, 0x5913b4
            mov esi, ecx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            sub esi, ecx
            lea edx, [esi + 1]
            push edx
            call BrMemAllocate
            add esp, 8
            mov edi, eax
            push ebp
            push esi
            push 0x5913c4
            push edi
            call sprintf
            add esp, 0x10
            push edi
            call BrMaterialFind
            add esp, 4
            mov esi, eax
            push edi
            call BrMemFree
            add esp, 4
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L00448478:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            pop ecx
            ret
    }
}
