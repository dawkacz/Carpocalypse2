/* Original assembly of BrFixedATan2. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005375af
br_angle C2_NAKED C2_HOOK_CDECL BrFixedATan2(br_fixed_ls x, br_fixed_ls y) {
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
            jl L005376b2
            je L0053779a
            cmp ebx, 0
            jl L0053763e
            cmp ebx, ecx
            jl L0053760c
            je L00537602
            mov edx, ecx
            div ebx
            shr eax, 0x10
            xor ebx, ebx
            _emit 0x86
        _emit 0xdc
            mov cx, word ptr [ebx*2 + fixed_atan_table]
            mov dx, word ptr [ebx*2 + fixed_atan_table+0x2]
            sub edx, ecx
            imul dx
            mov al, ah
            mov ah, dl
            add eax, ecx
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L00537602:
            mov eax, 0x2000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053760c:
            mov edx, ebx
            div ecx
            shr eax, 0x10
            xor ebx, ebx
            _emit 0x86
        _emit 0xdc
            mov cx, word ptr [ebx*2 + fixed_atan_table]
            mov dx, word ptr [ebx*2 + fixed_atan_table+0x2]
            sub edx, ecx
            imul dx
            mov al, ah
            mov ah, dl
            add eax, ecx
            neg eax
            add eax, 0x4000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053763e:
            neg ebx
            cmp ebx, ecx
            jg L00537680
            je L00537676
            mov edx, ebx
            div ecx
            shr eax, 0x10
            xor ebx, ebx
            _emit 0x86
        _emit 0xdc
            mov cx, word ptr [ebx*2 + fixed_atan_table]
            mov dx, word ptr [ebx*2 + fixed_atan_table+0x2]
            sub edx, ecx
            imul dx
            mov al, ah
            mov ah, dl
            add eax, ecx
            add eax, 0x4000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L00537676:
            mov eax, 0x6000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L00537680:
            mov edx, ecx
            div ebx
            shr eax, 0x10
            xor ebx, ebx
            _emit 0x86
        _emit 0xdc
            mov cx, word ptr [ebx*2 + fixed_atan_table]
            mov dx, word ptr [ebx*2 + fixed_atan_table+0x2]
            sub edx, ecx
            imul dx
            mov al, ah
            mov ah, dl
            add eax, ecx
            neg eax
            add eax, 0x8000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L005376b2:
            neg ecx
            cmp ebx, 0
            jg L0053772d
            neg ebx
            cmp ebx, ecx
            jl L005376fb
            je L005376f1
            mov edx, ecx
            div ebx
            shr eax, 0x10
            xor ebx, ebx
            _emit 0x86
        _emit 0xdc
            mov cx, word ptr [ebx*2 + fixed_atan_table]
            mov dx, word ptr [ebx*2 + fixed_atan_table+0x2]
            sub edx, ecx
            imul dx
            mov al, ah
            mov ah, dl
            add eax, ecx
            add eax, 0x8000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L005376f1:
            mov eax, 0xa000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L005376fb:
            mov edx, ebx
            div ecx
            shr eax, 0x10
            xor ebx, ebx
            _emit 0x86
        _emit 0xdc
            mov cx, word ptr [ebx*2 + fixed_atan_table]
            mov dx, word ptr [ebx*2 + fixed_atan_table+0x2]
            sub edx, ecx
            imul dx
            mov al, ah
            mov ah, dl
            add eax, ecx
            neg eax
            add eax, 0xc000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053772d:
            cmp ebx, ecx
            jg L0053776d
            je L00537763
            mov edx, ebx
            div ecx
            shr eax, 0x10
            xor ebx, ebx
            _emit 0x86
        _emit 0xdc
            mov cx, word ptr [ebx*2 + fixed_atan_table]
            mov dx, word ptr [ebx*2 + fixed_atan_table+0x2]
            sub edx, ecx
            imul dx
            mov al, ah
            mov ah, dl
            add eax, ecx
            add eax, 0xc000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L00537763:
            mov eax, 0xe000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053776d:
            mov edx, ecx
            div ebx
            shr eax, 0x10
            xor ebx, ebx
            _emit 0x86
        _emit 0xdc
            mov cx, word ptr [ebx*2 + fixed_atan_table]
            mov dx, word ptr [ebx*2 + fixed_atan_table+0x2]
            sub edx, ecx
            imul dx
            mov al, ah
            mov ah, dl
            add eax, ecx
            neg eax
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L0053779a:
            cmp ebx, 0
            jl L005377a9
            mov eax, 0
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    L005377a9:
            mov eax, 0x8000
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    }
}
