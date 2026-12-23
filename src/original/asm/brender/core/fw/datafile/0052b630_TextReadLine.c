/* Original assembly of TextReadLine. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052b630
int C2_NAKED C2_HOOK_STDCALL TextReadLine(br_datafile* df, char** ident, char** data) {
    __asm {
            push esi
            mov esi, dword ptr [esp + 8]
            mov eax, dword ptr [esi]
            push eax
            push 0x100
            call BrScratchString
            push eax
            call BrFileGetLine
            mov ecx, dword ptr [esi]
            add esp, 0xc
            push ecx
            call BrFileEof
            add esp, 4
            test eax, eax
            jne L0052b698
    L0052b65a:
            call BrScratchString
    L0052b65f:
            mov cl, byte ptr [eax]
            cmp cl, 0x20
            je L0052b66b
            cmp cl, 9
            jne L0052b66e
    L0052b66b:
            inc eax
            jmp L0052b65f
    L0052b66e:
            cmp byte ptr [eax], 0
            jne L0052b69e
            mov edx, dword ptr [esi]
            push edx
            push 0x100
            call BrScratchString
            push eax
            call BrFileGetLine
            mov eax, dword ptr [esi]
            add esp, 0xc
            push eax
            call BrFileEof
            add esp, 4
            test eax, eax
            je L0052b65a
    L0052b698:
            xor eax, eax
            pop esi
            ret 0xc
    L0052b69e:
            mov ecx, dword ptr [esp + 0xc]
            mov dword ptr [ecx], eax
            mov cl, byte ptr [eax]
            cmp cl, 0x20
            je L0052b6bd
    L0052b6ab:
            cmp cl, 9
            je L0052b6bd
            test cl, cl
            je L0052b6bd
            mov cl, byte ptr [eax + 1]
            inc eax
            cmp cl, 0x20
            jne L0052b6ab
    L0052b6bd:
            mov byte ptr [eax], 0
    L0052b6c0:
            mov cl, byte ptr [eax + 1]
            inc eax
            cmp cl, 0x20
            je L0052b6c0
            cmp cl, 9
            je L0052b6c0
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [edx], eax
            mov cl, byte ptr [eax]
            cmp cl, 0x22
            jne L0052b6fd
            mov cl, byte ptr [eax + 1]
            inc eax
            cmp cl, 0x22
            je L0052b714
    L0052b6e4:
            test cl, cl
            je L0052b714
            mov cl, byte ptr [eax + 1]
            inc eax
            cmp cl, 0x22
            jne L0052b6e4
            mov byte ptr [eax], 0
            mov eax, 1
            pop esi
            ret 0xc
    L0052b6fd:
            cmp cl, 0x20
            je L0052b714
    L0052b702:
            cmp cl, 9
            je L0052b714
            test cl, cl
            je L0052b714
            mov cl, byte ptr [eax + 1]
            inc eax
            cmp cl, 0x20
            jne L0052b702
    L0052b714:
            mov byte ptr [eax], 0
            mov eax, 1
            pop esi
            ret 0xc
    }
}
