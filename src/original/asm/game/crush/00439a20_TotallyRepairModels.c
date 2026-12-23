/* Original assembly of TotallyRepairModels. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00439a20
intptr_t C2_NAKED C2_HOOK_CDECL TotallyRepairModels(br_actor* pActor, void* pUser) {
    __asm {
            mov eax, 0x301c
            call _chkstk
            mov eax, dword ptr [esp + 0x3020]
            mov eax, dword ptr [eax + 0x60]
            test eax, eax
            mov dword ptr [esp + 0x18], eax
            jne L00439a43
            add esp, 0x301c
            ret
    L00439a43:
            push edi
            push esi
            mov esi, dword ptr [esp + 0x302c]
            push ebp
            push ebx
            mov dword ptr [esp + 0x14], 0
            mov ecx, dword ptr [esi + 0xe14]
            test ecx, ecx
            jle L00439b97
            mov dword ptr [esp + 0x10], eax
    L00439a68:
            mov ecx, dword ptr [esp + 0x10]
            mov edi, dword ptr [ecx]
            test edi, edi
            je L00439b71
            mov eax, dword ptr [edi + 0x28]
            test eax, eax
            je L00439b71
            mov ebp, dword ptr [eax + 4]
            test ebp, ebp
            mov dword ptr [esp + 0x24], ebp
            je L00439b71
            cmp word ptr [edi + 0x10], 0x400
            jbe L00439aa2
            mov ecx, offset gMatchData_0058fcc0
            call PDFatalError
    L00439aa2:
            xor ebx, ebx
            cmp word ptr [edi + 0x10], bx
            jbe L00439b42
            jmp L00439ab4
    L00439ab0:
            mov ebp, dword ptr [esp + 0x24]
    L00439ab4:
            mov esi, ebx
            push 0x41200000
            and esi, 0xffff
            push 0xc1200000
            lea ecx, [esp + 0x20]
            lea edx, [esi + esi*4]
            lea ebp, [ebp + edx*2]
            mov edx, ebp
            call ExpandVector3
            mov ecx, dword ptr [edi + 8]
            lea eax, [esi + esi*4]
            fld dword ptr [esp + 0x18]
            shl eax, 3
            fsub dword ptr [eax + ecx]
            lea edx, [eax + ecx]
            lea ecx, [esi + esi*2]
            shl ecx, 2
            fstp dword ptr [esp + ecx + 0x2c]
            fld dword ptr [esp + 0x1c]
            fsub dword ptr [edx + 4]
            fstp dword ptr [esp + ecx + 0x30]
            fld dword ptr [esp + 0x20]
            fsub dword ptr [edx + 8]
            fstp dword ptr [esp + ecx + 0x34]
            mov ecx, dword ptr [esp + 0x18]
            mov dword ptr [edx], ecx
            mov edx, dword ptr [edi + 8]
            fld dword ptr [esp + 0x1c]
            fstp dword ptr [eax + edx + 4]
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [esp + 0x20]
            fstp dword ptr [eax + ecx + 8]
            mov dl, byte ptr [ebp + 6]
            and dl, 0xfb
            inc ebx
            mov byte ptr [ebp + 6], dl
            cmp bx, word ptr [edi + 0x10]
            jb L00439ab0
            mov esi, dword ptr [esp + 0x3034]
    L00439b42:
            lea edx, [esp + 0x2c]
            mov ecx, edi
            call AddModelMashToPipingSession
            mov ax, word ptr [edi + 0x20]
            test al, 0x20
            je L00439b64
            mov ecx, dword ptr [edi + 0x28]
            test ecx, ecx
            je L00439b64
            mov dword ptr [ecx], 1
            jmp L00439b71
    L00439b64:
            or al, 0x20
            mov dword ptr [edi + 0x24], 0x431590
            mov word ptr [edi + 0x20], ax
    L00439b71:
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esi + 0xe14]
            inc eax
            add edx, 4
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x10], edx
            jl L00439a68
            mov eax, dword ptr [esp + 0x28]
    L00439b97:
            mov edi, dword ptr [eax + 8]
            test edi, edi
            je L00439bdb
            mov edx, edi
            mov ecx, esi
            call TotallyRepairSmash
            mov eax, dword ptr [edi + 0x30]
            mov byte ptr [edi + 0x2c], 0
            test eax, eax
            je L00439bce
            mov cl, byte ptr [eax + 0x20]
            test cl, cl
            jne L00439bce
            mov byte ptr [eax + 0x15], 0
            mov edx, dword ptr [edi + 0x30]
            mov byte ptr [edx + 0x14], 1
            mov eax, dword ptr [edi + 0x30]
            mov dword ptr [eax + 0x18], 0
    L00439bce:
            mov edi, dword ptr [edi + 0x34]
            test edi, edi
            je L00439bdb
            mov dword ptr [edi], 0
    L00439bdb:
            pop ebx
            pop ebp
            pop esi
            xor eax, eax
            pop edi
            add esp, 0x301c
            ret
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
