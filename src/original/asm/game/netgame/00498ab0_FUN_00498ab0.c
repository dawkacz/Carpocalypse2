/* Original assembly of FUN_00498ab0. netgame.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00498ab0
void C2_NAKED C2_HOOK_FASTCALL FUN_00498ab0(tCar_spec* pCar, tU8* pSrc) {
    __asm {
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            mov ecx, 0xd
            mov edi, dword ptr [ebp + 8]
            mov esi, edx
            add edi, 0x260
            lea ebx, [edx + 0x34]
            rep movsd
            mov ecx, ebx
            call GetNetworkDataSize
            mov edi, dword ptr [ebp + 8]
            mov ecx, eax
            mov edx, ecx
            mov esi, ebx
            add edi, 0x294
            add ebx, eax
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov eax, dword ptr [ebp + 8]
            mov cl, byte ptr [eax + 0x292]
            mov eax, 0x48c
            test cl, 8
            je L00498b19
    L00498b02:
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [ebx]
            add ebx, 4
            mov dword ptr [ecx + eax], edx
            add eax, 4
            cmp eax, 0x49c
            jl L00498b02
            jmp L00498b2e
    L00498b19:
            mov ecx, dword ptr [ebp + 8]
            add eax, 4
            cmp eax, 0x49c
            mov dword ptr [ecx + eax - 4], 0
            jl L00498b19
    L00498b2e:
            mov edx, dword ptr [ebp + 8]
            test byte ptr [edx + 0x292], 1
            je L00498b5e
            mov ecx, ebx
            call GetCompressedCrushVertexDataSize
            mov edi, dword ptr [ebp + 8]
            mov ecx, eax
            mov edx, ecx
            mov esi, ebx
            add edi, 0x2fc
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            add ebx, eax
            rep movsb
    L00498b5e:
            mov eax, dword ptr [ebp + 8]
            test byte ptr [eax + 0x292], 2
            je L00498b83
            mov cl, byte ptr [ebx]
            inc ebx
            mov byte ptr [eax + 0x481], cl
            mov edx, dword ptr [ebp + 8]
            mov ax, word ptr [ebx]
            add ebx, 2
            mov word ptr [edx + 0x482], ax
    L00498b83:
            mov ebp, dword ptr [ebp + 8]
            test byte ptr [ebp + 0x292], 4
            je L00498ba0
            mov ecx, dword ptr [ebx]
            mov dword ptr [ebp + 0x484], ecx
            mov edx, dword ptr [ebx + 4]
            mov dword ptr [ebp + 0x488], edx
    L00498ba0:
            pop edi
            pop esi
            pop ebp
            pop ebx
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
