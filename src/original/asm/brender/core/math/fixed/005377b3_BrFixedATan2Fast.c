/* Original assembly of BrFixedATan2Fast. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005377b3
br_angle C2_NAKED C2_HOOK_CDECL BrFixedATan2Fast(br_fixed_ls x, br_fixed_ls y) {
    __asm {
            push ebp
            mov ebp, esp
            push ebx
            push ecx
            push edx
            mov ebx, dword ptr [ebp + 0xc]
            mov ecx, dword ptr [ebp + 8]
            xor eax, eax
            cmp ecx, 0
            jl L00537836
            je L005378a2
            cmp ebx, 0
            jl L00537800
            cmp ebx, ecx
            jl L005377e3
            je L005377f6
            mov edx, ecx
            div ebx
            shr eax, 0x13
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L005377e3:
            mov edx, ebx
            div ecx
            shr eax, 0x13
            neg eax
            add eax, 0x4000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L005377f6:
            mov eax, 0x2000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L00537800:
            neg ebx
            cmp ebx, ecx
            jg L00537823
            je L00537819
            mov edx, ebx
            div ecx
            shr eax, 0x13
            add eax, 0x4000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L00537819:
            mov eax, 0x6000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L00537823:
            mov edx, ecx
            div ebx
            shr eax, 0x13
            neg eax
            add eax, 0x8000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L00537836:
            neg ecx
            cmp ebx, 0
            jg L00537873
            je L00537856
            neg ebx
            cmp ebx, ecx
            jl L00537860
            mov edx, ecx
            div ebx
            shr eax, 0x13
            add eax, 0x8000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L00537856:
            mov eax, 0xa000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L00537860:
            mov edx, ebx
            div ecx
            shr eax, 0x13
            neg eax
            add eax, 0xc000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L00537873:
            cmp ebx, ecx
            jg L00537894
            je L0053788a
            mov edx, ebx
            div ecx
            shr eax, 0x13
            add eax, 0xc000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053788a:
            mov eax, 0xe000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L00537894:
            mov edx, ecx
            div ebx
            shr eax, 0x13
            neg eax
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L005378a2:
            cmp ebx, 0
            jl L005378b1
            mov eax, 0
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L005378b1:
            mov eax, 0x8000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    }
}
