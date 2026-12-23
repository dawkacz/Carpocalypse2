/* Original assembly of WorkerDroneStraightPos. replay_workers.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00452880
void C2_NAKED C2_HOOK_FASTCALL WorkerDroneStraightPos(int pDrone_index, tDrone_path_node_section* pSection, tU16 pSpeed, tU16 pProgress) {
    __asm {
            sub esp, 0xc
            mov eax, ecx
            push ebx
            shl eax, 5
            sub eax, ecx
            push esi
            mov esi, edx
            push edi
            mov edx, dword ptr [gDrone_specs]
            lea eax, [eax + eax*2]
            push 0x43fa0000
            push 0xc3fa0000
            lea ecx, [ecx + eax*2]
            lea edi, [edx + ecx*8]
            mov ecx, dword ptr [esp + 0x24]
            call DRU16ToScalar
            fstp dword ptr [edi + 0xe4]
            mov ebx, dword ptr [esp + 0x20]
            push 0x437f0000
            push 0
            mov ecx, ebx
            mov dword ptr [edi + 0xe0], 0
            call DRU16ToScalar
            fsubr dword ptr [esi + 0x1c]
            push 0x437f0000
            push 0
            mov ecx, ebx
            fmul dword ptr [esi + 0x10]
            fstp dword ptr [esp + 0x14]
            call DRU16ToScalar
            fsubr dword ptr [esi + 0x1c]
            push 0x437f0000
            push 0
            mov ecx, ebx
            fmul dword ptr [esi + 0x14]
            fstp dword ptr [esp + 0x18]
            call DRU16ToScalar
            fsubr dword ptr [esi + 0x1c]
            movsx eax, word ptr [esi]
            fmul dword ptr [esi + 0x18]
            fld dword ptr [esp + 0xc]
            fchs
            fstp dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
            lea ecx, [eax + eax*8]
            fchs
            fstp dword ptr [esp + 0x14]
            lea edx, [eax + ecx*2]
            mov ecx, dword ptr [gDrone_path_nodes]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [edi + 0xec]
            fld dword ptr [ecx + eax*4]
            fadd dword ptr [esp + 0xc]
            fstp dword ptr [edx + 0x50]
            movsx eax, word ptr [esi]
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            mov ecx, dword ptr [gDrone_path_nodes]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [edi + 0xec]
            fld dword ptr [ecx + eax*4 + 4]
            fadd dword ptr [esp + 0x10]
            fstp dword ptr [edx + 0x54]
            movsx eax, word ptr [esi]
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            mov ecx, dword ptr [gDrone_path_nodes]
            lea eax, [eax + edx*4]
            fld dword ptr [ecx + eax*4 + 8]
            fadd dword ptr [esp + 0x14]
            mov edx, dword ptr [edi + 0xec]
            fstp dword ptr [edx + 0x58]
            mov eax, dword ptr [esi + 0x10]
            mov ecx, dword ptr [esi + 0x14]
            mov edx, dword ptr [esi + 0x18]
            mov dword ptr [esp + 0xc], eax
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x14], edx
            mov eax, dword ptr [edi + 4]
            test byte ptr [eax + 0x2c], 0x10
            je L004529b1
            mov dword ptr [esp + 0x10], 0
    L004529b1:
            mov ecx, dword ptr [edi + 0xec]
            lea edx, [esp + 0xc]
            call PointActorAlongThisBloodyVector
            mov ecx, edi
            call DoDroneFunkyGroovyThings
            pop edi
            pop esi
            pop ebx
            add esp, 0xc
            ret 8
    }
}
