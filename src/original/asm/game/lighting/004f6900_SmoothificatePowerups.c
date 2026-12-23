/* Original assembly of SmoothificatePowerups. lighting.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f6900
void C2_NAKED C2_HOOK_FASTCALL SmoothificatePowerups(br_actor* pActor) {
    __asm {
            mov eax, dword ptr [gNbPixelBits]
            push ebx
            push ebp
            push esi
            cmp eax, 0x10
            push edi
            jne L004f6a12
            mov ebx, dword ptr [ecx + 0x18]
            test ebx, ebx
            je L004f6a12
            mov ecx, dword ptr [ecx + 0x1c]
            mov ebp, 0x3f800000
            test ecx, ecx
            je L004f698c
            fld dword ptr [ecx + 0x10]
            fcomp qword ptr [gMatchDouble_0058afd0]
            xor edx, edx
            mov dword ptr [ecx + 0x94], 0x5ba0
            fnstsw ax
            test ah, 0x41
            je L004f694a
            mov edx, 1
    L004f694a:
            mov eax, dword ptr [ecx + 0x20]
            mov dword ptr [ecx + 0x10], ebp
            test al, 4
            mov dword ptr [ecx + 0x14], ebp
            jne L004f695c
            mov edx, 1
    L004f695c:
            or al, 4
            test al, 1
            mov dword ptr [ecx + 0x20], eax
            jne L004f696a
            mov edx, 1
    L004f696a:
            or al, 1
            test al, 2
            mov dword ptr [ecx + 0x20], eax
            je L004f6978
            mov edx, 1
    L004f6978:
            and al, 0xfd
            test edx, edx
            mov dword ptr [ecx + 0x20], eax
            je L004f698c
            push 6
            push ecx
            call BrMaterialUpdate
            add esp, 8
    L004f698c:
            xor edi, edi
            cmp word ptr [ebx + 0x12], di
            jbe L004f6a12
            xor esi, esi
    L004f6996:
            mov eax, dword ptr [ebx + 0xc]
            mov ecx, dword ptr [esi + eax + 8]
            test ecx, ecx
            je L004f6a04
            fld dword ptr [ecx + 0x10]
            fcomp qword ptr [gMatchDouble_0058afd0]
            xor edx, edx
            mov dword ptr [ecx + 0x94], 0x5ba0
            fnstsw ax
            test ah, 0x41
            je L004f69c2
            mov edx, 1
    L004f69c2:
            mov eax, dword ptr [ecx + 0x20]
            mov dword ptr [ecx + 0x10], ebp
            test al, 4
            mov dword ptr [ecx + 0x14], ebp
            jne L004f69d4
            mov edx, 1
    L004f69d4:
            or al, 4
            test al, 1
            mov dword ptr [ecx + 0x20], eax
            jne L004f69e2
            mov edx, 1
    L004f69e2:
            or al, 1
            test al, 2
            mov dword ptr [ecx + 0x20], eax
            je L004f69f0
            mov edx, 1
    L004f69f0:
            and al, 0xfd
            test edx, edx
            mov dword ptr [ecx + 0x20], eax
            je L004f6a04
            push 6
            push ecx
            call BrMaterialUpdate
            add esp, 8
    L004f6a04:
            xor ecx, ecx
            inc edi
            mov cx, word ptr [ebx + 0x12]
            add esi, 0x28
            cmp edi, ecx
            jl L004f6996
    L004f6a12:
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
    }
}
