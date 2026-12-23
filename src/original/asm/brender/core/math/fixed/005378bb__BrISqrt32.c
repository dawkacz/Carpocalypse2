/* Original assembly of _BrISqrt32. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005378bb
uint16_t C2_NAKED C2_HOOK_CDECL _BrISqrt32(uint32_t a) {
    __asm {
            push ebp
            mov ebp, esp
            push ebx
            push ecx
            push edx
            mov ebx, dword ptr [ebp + 8]
            xor ecx, ecx
            xor eax, eax
            xor edx, edx
            shld ecx, ebx, 2
            shl ebx, 2
            cmp edx, ecx
            jae L005378db
            sbb ecx, edx
            inc eax
            add edx, 2
    L005378db:
            shld ecx, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            jae L005378f0
            sbb ecx, edx
            inc eax
            add edx, 2
    L005378f0:
            shld ecx, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            jae L00537905
            sbb ecx, edx
            inc eax
            add edx, 2
    L00537905:
            shld ecx, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            jae L0053791a
            sbb ecx, edx
            inc eax
            add edx, 2
    L0053791a:
            shld ecx, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            jae L0053792f
            sbb ecx, edx
            inc eax
            add edx, 2
    L0053792f:
            shld ecx, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            jae L00537944
            sbb ecx, edx
            inc eax
            add edx, 2
    L00537944:
            shld ecx, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            jae L00537959
            sbb ecx, edx
            inc eax
            add edx, 2
    L00537959:
            shld ecx, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            jae L0053796e
            sbb ecx, edx
            inc eax
            add edx, 2
    L0053796e:
            shld ecx, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            jae L00537983
            sbb ecx, edx
            inc eax
            add edx, 2
    L00537983:
            shld ecx, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            jae L00537998
            sbb ecx, edx
            inc eax
            add edx, 2
    L00537998:
            shld ecx, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            jae L005379ad
            sbb ecx, edx
            inc eax
            add edx, 2
    L005379ad:
            shld ecx, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            jae L005379c2
            sbb ecx, edx
            inc eax
            add edx, 2
    L005379c2:
            shld ecx, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            jae L005379d7
            sbb ecx, edx
            inc eax
            add edx, 2
    L005379d7:
            shld ecx, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            jae L005379ec
            sbb ecx, edx
            inc eax
            add edx, 2
    L005379ec:
            shld ecx, ebx, 2
            shl ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            jae L00537a01
            sbb ecx, edx
            inc eax
            add edx, 2
    L00537a01:
            shld ecx, ebx, 2
            add eax, eax
            add edx, edx
            cmp edx, ecx
            adc eax, 0
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    }
}
