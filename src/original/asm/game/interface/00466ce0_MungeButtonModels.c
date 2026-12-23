/* Original assembly of MungeButtonModels. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00466ce0
void C2_NAKED C2_HOOK_FASTCALL MungeButtonModels(tFrontend_spec* pFrontend, int pButton_index) {
    __asm {
            push ebx
            push ebp
            lea eax, [edx + edx*2]
            mov ebp, ecx
            push esi
            xor esi, esi
            lea ecx, [edx + eax*4]
            mov eax, dword ptr [ebp + ecx*4 + 0x879c]
            test eax, eax
            lea ebx, [ebp + ecx*4]
            jle L00466d91
            push edi
    L00466d01:
            mov ecx, dword ptr [ebx + 0x87a4]
            mov eax, esi
            add eax, ecx
            push 1
            lea edx, [eax + eax*4]
            lea ecx, [eax + edx*2]
            mov edx, dword ptr [ecx*4 + gFrontend_brender_items+0x4]
            mov edi, dword ptr [edx + 8]
            mov edx, eax
            shl edx, 3
            sub edx, eax
            lea edx, [edx + edx*2]
            lea eax, [eax + edx*2]
            fild dword ptr [ebp + eax*8 + 0x150]
            lea eax, [ebp + eax*8]
            fadd dword ptr [edi + 0x28]
            fstp dword ptr [edi + 0x78]
            mov edx, dword ptr [ecx*4 + gFrontend_brender_items+0x4]
            mov edx, dword ptr [edx + 8]
            mov edi, dword ptr [edx + 0x78]
            mov dword ptr [edx + 0x50], edi
            mov edx, dword ptr [ecx*4 + gFrontend_brender_items+0x4]
            fild dword ptr [eax + 0x154]
            mov edx, dword ptr [edx + 8]
            fsubr dword ptr [edx + 0x7c]
            fstp dword ptr [edx + 0x54]
            mov eax, dword ptr [ecx*4 + gFrontend_brender_items+0x4]
            mov eax, dword ptr [eax + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], edx
            mov eax, dword ptr [ecx*4 + gFrontend_brender_items+0x4]
            push eax
            call BrModelUpdate
            mov eax, dword ptr [ebx + 0x879c]
            add esp, 8
            inc esi
            cmp esi, eax
            jl L00466d01
            pop edi
    L00466d91:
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
