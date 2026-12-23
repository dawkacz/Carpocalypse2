/* Original assembly of AdvanceDroneSection. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044e410
int C2_NAKED C2_HOOK_FASTCALL AdvanceDroneSection(tDrone_spec* pDrone) {
    __asm {
            push ebx
            push esi
            mov esi, ecx
            or ebx, 0xffffffff
            mov ax, word ptr [esi + 0xc]
            test ax, ax
            jge L0044e491
            movsx eax, word ptr [esi + 0xa]
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            mov ecx, dword ptr [gDrone_path_nodes]
            lea eax, [eax + edx*4]
            mov ax, word ptr [ecx + eax*4 + 0x12c]
            test ax, ax
            je L0044e479
            and eax, 0xffff
            xor edx, edx
            dec eax
            test eax, eax
            setl dl
            dec edx
            xor ecx, ecx
            and edx, eax
            call IRandomBetween
            lea edx, [eax + eax*8]
            movsx eax, word ptr [esi + 0xa]
            lea ecx, [eax + eax*8]
            lea ecx, [eax + ecx*2]
            lea eax, [eax + ecx*4]
            mov ecx, dword ptr [gDrone_path_nodes]
            lea eax, [ecx + eax*4]
            lea ecx, [eax + edx*4 + 0xc]
            mov dword ptr [esi + 0x10], ecx
            jmp L0044e49b
    L0044e479:
            mov dword ptr [esi + 0x14], 0
            mov dword ptr [esi + 0x10], 0
            mov word ptr [esi + 0xc], bx
            mov word ptr [esi + 0xa], bx
            jmp L0044e49b
    L0044e491:
            mov edx, dword ptr [esi + 0x14]
            mov word ptr [esi + 0xa], ax
            mov dword ptr [esi + 0x10], edx
    L0044e49b:
            mov eax, dword ptr [esi + 0x10]
            test eax, eax
            je L0044e4ab
            mov ax, word ptr [eax]
            mov word ptr [esi + 0xc], ax
            jmp L0044e4af
    L0044e4ab:
            mov word ptr [esi + 0xc], bx
    L0044e4af:
            mov ax, word ptr [esi + 0xc]
            test ax, ax
            jge L0044e4bd
            xor eax, eax
            pop esi
            pop ebx
            ret
    L0044e4bd:
            movsx eax, ax
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            mov ecx, dword ptr [gDrone_path_nodes]
            lea eax, [eax + edx*4]
            mov ax, word ptr [ecx + eax*4 + 0x12c]
            test ax, ax
            je L0044e522
            and eax, 0xffff
            xor edx, edx
            dec eax
            test eax, eax
            setl dl
            dec edx
            xor ecx, ecx
            and edx, eax
            call IRandomBetween
            lea edx, [eax + eax*8]
            movsx eax, word ptr [esi + 0xc]
            lea ecx, [eax + eax*8]
            lea ecx, [eax + ecx*2]
            lea eax, [eax + ecx*4]
            mov ecx, dword ptr [gDrone_path_nodes]
            lea eax, [ecx + eax*4]
            lea eax, [eax + edx*4 + 0xc]
            mov dword ptr [esi + 0x14], eax
            mov cx, word ptr [eax]
            mov eax, 1
            mov word ptr [esi + 0xe], cx
            pop esi
            pop ebx
            ret
    L0044e522:
            mov dword ptr [esi + 0x14], 0
            mov word ptr [esi + 0xe], bx
            pop esi
            mov eax, 1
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
