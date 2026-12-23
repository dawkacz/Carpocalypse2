/* Original assembly of ApplyGWS. replay_callbacks.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c96c0
void C2_NAKED C2_HOOK_FASTCALL ApplyGWS(tPipe_chunk** pChunk) {
    __asm {
            push ecx
            push esi
            mov esi, ecx
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax]
            test ecx, 0xffffff00
            jne L004c96d7
            mov eax, offset gProgram_state+0xac
            jmp L004c96e7
    L004c96d7:
            mov edx, ecx
            and edx, 0xff
            shr ecx, 8
            call GetCarSpec
    L004c96e7:
            mov ecx, dword ptr [esi]
            movsx edx, byte ptr [ecx + 6]
            mov dword ptr [esp + 4], edx
            fild dword ptr [esp + 4]
            fmul qword ptr [gMatchDouble_0058a978]
            fstp dword ptr [eax + 0x4a8]
            mov ecx, dword ptr [esi]
            movsx edx, byte ptr [ecx + 7]
            mov dword ptr [esp + 4], edx
            fild dword ptr [esp + 4]
            fmul qword ptr [gMatchDouble_0058a978]
            fstp dword ptr [eax + 0x4ac]
            mov ecx, dword ptr [esi]
            movsx edx, byte ptr [ecx + 8]
            mov dword ptr [esp + 4], edx
            fild dword ptr [esp + 4]
            fmul qword ptr [gMatchDouble_0058a978]
            fstp dword ptr [eax + 0x4b0]
            mov ecx, dword ptr [esi]
            movsx edx, byte ptr [ecx + 9]
            mov dword ptr [esp + 4], edx
            fild dword ptr [esp + 4]
            fmul qword ptr [gMatchDouble_0058a978]
            fstp dword ptr [eax + 0x4b4]
            mov ecx, dword ptr [esi]
            pop esi
            movsx edx, word ptr [ecx + 4]
            mov dword ptr [esp], edx
            _emit 0xdb
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fmul qword ptr [gMatchDouble_0058a980]
            fstp dword ptr [eax + 0x4a0]
            pop ecx
            ret
            nop
            nop
            nop
            nop
    }
}
