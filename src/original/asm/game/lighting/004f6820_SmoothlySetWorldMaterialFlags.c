/* Original assembly of SmoothlySetWorldMaterialFlags. lighting.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f6820
void C2_NAKED C2_HOOK_FASTCALL SmoothlySetWorldMaterialFlags(tBrender_storage* pStorage) {
    __asm {
            push ebx
            mov ebx, ecx
            push esi
            push edi
            mov eax, dword ptr [ebx + 8]
            xor esi, esi
            xor edi, edi
            cmp eax, esi
            jle L004f68f1
            push ebp
            mov ebp, 0x3f800000
    L004f683a:
            mov eax, dword ptr [ebx + 0x38]
            mov ecx, dword ptr [eax + edi*4]
            mov eax, dword ptr [gNbPixelBits]
            cmp eax, 0x10
            jne L004f68e4
            mov edx, dword ptr [ecx + 0x94]
            mov eax, 0x5ba0
            cmp edx, eax
            jne L004f68b3
            fld dword ptr [ecx + 0x10]
            fcomp qword ptr [gMatchDouble_0058afd0]
            mov dword ptr [ecx + 0x94], eax
            xor edx, edx
            fnstsw ax
            test ah, 0x41
            je L004f687a
            mov edx, 1
    L004f687a:
            mov eax, dword ptr [ecx + 0x20]
            mov dword ptr [ecx + 0x10], ebp
            test al, 4
            mov dword ptr [ecx + 0x14], ebp
            jne L004f688c
            mov edx, 1
    L004f688c:
            or al, 4
            test al, 1
            mov dword ptr [ecx + 0x20], eax
            jne L004f689a
            mov edx, 1
    L004f689a:
            or al, 1
            test al, 2
            mov dword ptr [ecx + 0x20], eax
            je L004f68a8
            mov edx, 1
    L004f68a8:
            and al, 0xfd
            cmp edx, esi
            mov dword ptr [ecx + 0x20], eax
            je L004f68e4
            jmp L004f68d9
    L004f68b3:
            mov dword ptr [ecx + 0x94], esi
            mov edx, dword ptr [gLighting_data+0xc]
            mov dword ptr [ecx + 0x10], edx
            mov edx, dword ptr [ecx + 0x20]
            mov eax, dword ptr [gLighting_data+0x10]
            and edx, 0xfffffffd
            or edx, 5
            mov dword ptr [ecx + 0x14], eax
            mov dword ptr [ecx + 0x18], esi
            mov dword ptr [ecx + 0x20], edx
    L004f68d9:
            push 6
            push ecx
            call BrMaterialUpdate
            add esp, 8
    L004f68e4:
            mov eax, dword ptr [ebx + 8]
            inc edi
            cmp edi, eax
            jl L004f683a
            pop ebp
    L004f68f1:
            pop edi
            pop esi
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
