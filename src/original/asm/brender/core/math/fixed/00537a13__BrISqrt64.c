/* Original assembly of _BrISqrt64. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00537a13
br_uint_32 C2_NAKED C2_HOOK_FASTCALL _BrISqrt64(uint64_t a) {
    __asm {
            xor esi, esi
            xor eax, eax
            xor edx, edx
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537a2e
            sbb esi, edx
            inc eax
            add edx, 2
    L00537a2e:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537a43
            sbb esi, edx
            inc eax
            add edx, 2
    L00537a43:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537a58
            sbb esi, edx
            inc eax
            add edx, 2
    L00537a58:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537a6d
            sbb esi, edx
            inc eax
            add edx, 2
    L00537a6d:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537a82
            sbb esi, edx
            inc eax
            add edx, 2
    L00537a82:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537a97
            sbb esi, edx
            inc eax
            add edx, 2
    L00537a97:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537aac
            sbb esi, edx
            inc eax
            add edx, 2
    L00537aac:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537ac1
            sbb esi, edx
            inc eax
            add edx, 2
    L00537ac1:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537ad6
            sbb esi, edx
            inc eax
            add edx, 2
    L00537ad6:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537aeb
            sbb esi, edx
            inc eax
            add edx, 2
    L00537aeb:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537b00
            sbb esi, edx
            inc eax
            add edx, 2
    L00537b00:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537b15
            sbb esi, edx
            inc eax
            add edx, 2
    L00537b15:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537b2a
            sbb esi, edx
            inc eax
            add edx, 2
    L00537b2a:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537b3f
            sbb esi, edx
            inc eax
            add edx, 2
    L00537b3f:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537b54
            sbb esi, edx
            inc eax
            add edx, 2
    L00537b54:
            shld esi, ecx, 2
            shl ecx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537b69
            sbb esi, edx
            inc eax
            add edx, 2
    L00537b69:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537b7e
            sbb esi, edx
            inc eax
            add edx, 2
    L00537b7e:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537b93
            sbb esi, edx
            inc eax
            add edx, 2
    L00537b93:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537ba8
            sbb esi, edx
            inc eax
            add edx, 2
    L00537ba8:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537bbd
            sbb esi, edx
            inc eax
            add edx, 2
    L00537bbd:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537bd2
            sbb esi, edx
            inc eax
            add edx, 2
    L00537bd2:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537be7
            sbb esi, edx
            inc eax
            add edx, 2
    L00537be7:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537bfc
            sbb esi, edx
            inc eax
            add edx, 2
    L00537bfc:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537c11
            sbb esi, edx
            inc eax
            add edx, 2
    L00537c11:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537c26
            sbb esi, edx
            inc eax
            add edx, 2
    L00537c26:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537c3b
            sbb esi, edx
            inc eax
            add edx, 2
    L00537c3b:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537c50
            sbb esi, edx
            inc eax
            add edx, 2
    L00537c50:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537c65
            sbb esi, edx
            inc eax
            add edx, 2
    L00537c65:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537c7a
            sbb esi, edx
            inc eax
            add edx, 2
    L00537c7a:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537c8f
            sbb esi, edx
            inc eax
            add edx, 2
    L00537c8f:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537ca4
            sbb esi, edx
            inc eax
            add edx, 2
    L00537ca4:
            shld esi, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, esi
            jae L00537cb9
            sbb esi, edx
            inc eax
            add edx, 2
    L00537cb9:
            ret
    }
}
