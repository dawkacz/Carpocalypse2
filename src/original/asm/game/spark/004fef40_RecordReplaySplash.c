/* Original assembly of RecordReplaySplash. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004fef40
void C2_NAKED C2_HOOK_FASTCALL RecordReplaySplash(void* pObject, int pType, tU32 pWater_density, const tU32* pNormal, const tU32* pBounds) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [gReplay_splash_flags]
            push edi
            mov ebx, edx
            mov edi, ecx
            or edx, 0xffffffff
            xor ecx, ecx
            mov eax, offset gReplay_splashes
    L004fef58:
            mov ebp, 1
            shl ebp, cl
            test ebp, esi
            jne L004fef6b
            test edx, edx
            jge L004fef73
            mov edx, ecx
            jmp L004fef73
    L004fef6b:
            cmp edi, dword ptr [eax]
            je L004ff023
    L004fef73:
            add eax, 0x30
            inc ecx
            cmp eax, offset gDust_rotate
            jl L004fef58
            test edx, edx
            jge L004fef96
            mov edx, 0xa
            xor ecx, ecx
            call IRandomBetween
            mov esi, dword ptr [gReplay_splash_flags]
            jmp L004fef98
    L004fef96:
            mov eax, edx
    L004fef98:
            mov edx, 1
            mov ecx, eax
            shl edx, cl
            lea eax, [eax + eax*2]
            or esi, edx
            shl eax, 4
            mov dword ptr [gReplay_splash_flags], esi
            mov dword ptr [eax + gReplay_splashes], edi
            mov dword ptr [eax + gReplay_splashes+0x4], ebx
    L004fefbb:
            mov ecx, dword ptr [esp + 0x14]
            pop edi
            mov dword ptr [eax + gReplay_splashes+0x8], ecx
            mov ecx, dword ptr [esp + 0x14]
            pop esi
            pop ebp
            mov edx, dword ptr [ecx]
            pop ebx
            mov dword ptr [eax + gReplay_splashes+0xc], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [eax + gReplay_splashes+0x10], edx
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [eax + gReplay_splashes+0x14], ecx
            mov ecx, dword ptr [esp + 0xc]
            mov edx, dword ptr [ecx]
            mov dword ptr [eax + gReplay_splashes+0x18], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [eax + gReplay_splashes+0x1c], edx
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + gReplay_splashes+0x20], edx
            mov edx, dword ptr [ecx + 0xc]
            mov dword ptr [eax + gReplay_splashes+0x24], edx
            mov edx, dword ptr [ecx + 0x10]
            mov dword ptr [eax + gReplay_splashes+0x28], edx
            mov ecx, dword ptr [ecx + 0x14]
            mov dword ptr [eax + gReplay_splashes+0x2c], ecx
            ret 0xc
    L004ff023:
            lea eax, [ecx + ecx*2]
            shl eax, 4
            jmp L004fefbb
            nop
            nop
            nop
            nop
            nop
    }
}
