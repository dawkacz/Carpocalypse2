/* Original assembly of ConvertPixelmapType. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00519200
void C2_NAKED C2_HOOK_FASTCALL ConvertPixelmapType(br_pixelmap* pMap, int pPixel_type) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            mov ebp, ecx
            xor ebx, ebx
            push esi
            push edi
            mov al, byte ptr [ebp + 0x2c]
            mov dword ptr [esp + 0x18], edx
            cmp al, 5
            je L00519226
            cmp al, 0x12
            jne L00519230
            cmp edx, 0x1f
            jne L00519230
            mov ebx, offset FUN_005192c0
            jmp L00519230
    L00519226:
            cmp edx, 4
            jne L00519230
            mov ebx, offset FUN_005192a0
    L00519230:
            test ebx, ebx
            je L00519296
            mov eax, dword ptr [ebp + 8]
            cmp word ptr [ebp + 0x36], 0
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], 0
            jbe L00519293
    L0051924a:
            mov edi, dword ptr [esp + 0x10]
            xor esi, esi
            cmp word ptr [ebp + 0x34], si
            jbe L00519268
    L00519256:
            mov ecx, edi
            call ebx
            xor ecx, ecx
            inc esi
            mov cx, word ptr [ebp + 0x34]
            add edi, 2
            cmp esi, ecx
            jl L00519256
    L00519268:
            movsx eax, word ptr [ebp + 0x28]
            cdq
            mov ecx, dword ptr [esp + 0x14]
            sub eax, edx
            mov edx, dword ptr [esp + 0x10]
            inc ecx
            sar eax, 1
            mov dword ptr [esp + 0x14], ecx
            lea eax, [edx + eax*2]
            xor edx, edx
            mov dx, word ptr [ebp + 0x36]
            mov dword ptr [esp + 0x10], eax
            cmp ecx, edx
            jl L0051924a
            mov edx, dword ptr [esp + 0x18]
    L00519293:
            mov byte ptr [ebp + 0x2c], dl
    L00519296:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
            nop
            nop
    }
}
