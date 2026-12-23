/* Original assembly of BrTransformToTransform. transfrm.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00531d70
void C2_NAKED C2_HOOK_CDECL BrTransformToTransform(br_transform* dest, const br_transform* src) {
    __asm {
            sub esp, 0x30
            push esi
            mov esi, dword ptr [esp + 0x3c]
            push edi
            mov edi, dword ptr [esp + 0x3c]
            mov ax, word ptr [edi]
            cmp ax, word ptr [esi]
            jne L00531d92
            mov ecx, 0xd
            rep movsd
            pop edi
            pop esi
            add esp, 0x30
            ret
    L00531d92:
            cmp ax, 1
            ja L00531dbb
            add edi, 4
            push esi
            push edi
            call BrTransformToMatrix34
            add esp, 8
            cmp word ptr [esi], 0
            jne L00531dd7
            push edi
            push edi
            call BrMatrix34LPNormalise
            add esp, 8
            pop edi
            pop esi
            add esp, 0x30
            ret
    L00531dbb:
            lea eax, [esp + 8]
            push esi
            push eax
            call BrTransformToMatrix34
            add esp, 8
            lea ecx, [esp + 8]
            push ecx
            push edi
            call BrMatrix34ToTransform
            add esp, 8
    L00531dd7:
            pop edi
            pop esi
            add esp, 0x30
            ret
            nop
            nop
            nop
    }
}
