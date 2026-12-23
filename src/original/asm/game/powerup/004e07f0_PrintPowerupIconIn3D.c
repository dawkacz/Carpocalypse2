/* Original assembly of PrintPowerupIconIn3D. powerup.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e07f0
void C2_NAKED C2_HOOK_FASTCALL PrintPowerupIconIn3D(int pX, int pY, tHeadup_icon* pIcon, tPowerup* pPowerup, int pScale, tU32 pTime) {
    __asm {
            sub esp, 0xc
            push ebx
            push esi
            mov esi, dword ptr [esp + 0x18]
            push edi
            test esi, esi
            mov ebx, edx
            mov dword ptr [esp + 0xc], ecx
            jne L004e085a
            mov eax, dword ptr [esp + 0x20]
            fild dword ptr [esp + 0xc]
            mov ecx, dword ptr [eax + 0x90]
            fsub dword ptr [gMatchFloat_0058acd0]
            mov byte ptr [ecx + 0x20], 4
            mov edx, dword ptr [eax + 0x90]
            mov ecx, 0xfffffff0
            sub ecx, ebx
            fstp dword ptr [edx + 0x50]
            mov edx, dword ptr [eax + 0x90]
            mov dword ptr [esp + 0x1c], ecx
            fild dword ptr [esp + 0x1c]
            fstp dword ptr [edx + 0x54]
            mov ecx, dword ptr [eax + 0x90]
            mov dword ptr [ecx + 0x58], esi
            mov ecx, dword ptr [eax + 0x90]
            call RenderThisHeadup
            pop edi
            pop esi
            pop ebx
            add esp, 0xc
            ret 0x10
    L004e085a:
            mov eax, dword ptr [esi + 0x10]
            test eax, eax
            je L004e09c1
            mov byte ptr [eax + 0x20], 4
            mov eax, dword ptr [esp + 0x24]
            test eax, eax
            je L004e0955
            mov edx, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esi + 0xc]
            sub edx, ecx
            mov dword ptr [esp + 0x14], 0
            mov dword ptr [esp + 0x10], edx
            mov eax, dword ptr [esi + 8]
            fild qword ptr [esp + 0x10]
            test eax, eax
            fmul dword ptr [gMatchFloat_0058acd4]
            fstp dword ptr [esp + 0x1c]
            jle L004e08d1
            fld dword ptr [gFLOAT_0058ac20]
            fsub dword ptr [esp + 0x1c]
            push 0x3f800000
            fst dword ptr [esp + 0x20]
            fmul dword ptr [gMatchFloat_0058acd8]
            fsubr dword ptr [gFLOAT_0058ac20]
            fstp dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x24]
            push eax
            push eax
            mov eax, dword ptr [esi + 0x10]
            add eax, 0x2c
            push eax
            jmp L004e08f1
    L004e08d1:
            fld dword ptr [gMatchFloat_0058acdc]
            fsub dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esi + 0x10]
            push 0x3f800000
            add ecx, 0x2c
            fstp dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x24]
            push eax
            push eax
            push ecx
    L004e08f1:
            call BrMatrix34Scale
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [gFLOAT_0058ac00]
            add esp, 0x10
            fsubr dword ptr [gFLOAT_0058ac20]
            fmul dword ptr [gMatchFloat_0058ace0]
            call _ftol
            mov edx, dword ptr [esi + 0x10]
            push eax
            add edx, 0x2c
            push edx
            call BrMatrix34PostRotateZ
            fld dword ptr [gFLOAT_0058ac20]
            fsub dword ptr [esp + 0x24]
            mov eax, dword ptr [esi + 0x10]
            add esp, 8
            mov edi, dword ptr [eax + 0x1c]
            fmul dword ptr [gMatchFloat_0058ace4]
            call _ftol
            mov ecx, dword ptr [edi + 0x58]
            push 0x40
            shl eax, 0x10
            push edi
            mov dword ptr [ecx + 0xc], eax
            call BrMaterialUpdate
            add esp, 8
            jmp L004e098a
    L004e0955:
            mov edx, dword ptr [esi + 0x10]
            mov eax, dword ptr [edx + 0x1c]
            mov ecx, dword ptr [eax + 0x58]
            mov edx, dword ptr [ecx + 0xc]
            mov dword ptr [ecx + 0xc], 0xff0000
            mov ecx, dword ptr [eax + 0x58]
            cmp edx, dword ptr [ecx + 0xc]
            je L004e097b
            push 0x40
            push eax
            call BrMaterialUpdate
            add esp, 8
    L004e097b:
            mov edx, dword ptr [esi + 0x10]
            add edx, 0x2c
            push edx
            call BrMatrix34Identity
            add esp, 4
    L004e098a:
            fild dword ptr [esp + 0xc]
            mov eax, dword ptr [esi + 0x10]
            mov ecx, 0xfffffff0
            sub ecx, ebx
            fsub dword ptr [gMatchFloat_0058acd0]
            mov dword ptr [esp + 0x1c], ecx
            fstp dword ptr [eax + 0x50]
            fild dword ptr [esp + 0x1c]
            mov edx, dword ptr [esi + 0x10]
            fstp dword ptr [edx + 0x54]
            mov eax, dword ptr [esi + 0x10]
            mov dword ptr [eax + 0x58], 0
            mov ecx, dword ptr [esi + 0x10]
            call RenderThisHeadup
    L004e09c1:
            pop edi
            pop esi
            pop ebx
            add esp, 0xc
            ret 0x10
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
