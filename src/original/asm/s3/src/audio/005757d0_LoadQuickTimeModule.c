/* Original assembly of LoadQuickTimeModule. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005757d0
C2_NAKED void* C2_HOOK_CDECL LoadQuickTimeModule(void) {
    __asm {
            sub esp, 0x104
            push esi
            push edi
            xor esi, esi
            push offset gMatchString_0067370c
            _emit 0xff
        _emit 0x15
        _emit 0x98
        _emit 0x90
        _emit 0x58
        _emit 0x00
            test eax, eax
            je L00575818
            lea ecx, [esp + 8]
            push 0x104
            push ecx
            _emit 0x8b
        _emit 0x3d
        _emit 0x7c
        _emit 0x91
        _emit 0x58
        _emit 0x00
            push eax
            call edi
            test eax, eax
            je L0057581e
            lea eax, [esp + 8]
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0xa8
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov esi, eax
            pop edi
            mov eax, esi
            pop esi
            add esp, 0x104
            ret
    L00575818:
            _emit 0x8b
        _emit 0x3d
        _emit 0x7c
        _emit 0x91
        _emit 0x58
        _emit 0x00
    L0057581e:
            lea eax, [esp + 8]
            push 0x104
            push eax
            push 0
            call edi
            test eax, eax
            je L005758b5
            lea edi, [esp + 8]
            mov ecx, 0xffffffff
            sub eax, eax
            repne scasb
            not ecx
            lea eax, [esp + 8]
            lea ecx, [esp + ecx + 6]
            cmp ecx, eax
            jb L00575862
    L0057584f:
            mov al, byte ptr [ecx]
            cmp al, 0x5c
            je L00575862
            cmp al, 0x2f
            je L00575862
            dec ecx
            lea eax, [esp + 8]
            cmp ecx, eax
            jae L0057584f
    L00575862:
            lea eax, [esp + 8]
            cmp ecx, eax
            jb L005758b5
            mov edi, offset gMatchString_0067370c
            sub eax, eax
            mov byte ptr [ecx + 1], 0
            mov ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov ecx, 0xffffffff
            lea edi, [esp + 8]
            sub eax, eax
            repne scasb
            dec edi
            mov ecx, edx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            lea eax, [esp + 8]
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0xa8
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov esi, eax
            test esi, esi
            jne L0057593a
    L005758b5:
            lea eax, [esp + 8]
            push 0x104
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0x14
        _emit 0x91
        _emit 0x58
        _emit 0x00
            test eax, eax
            je L0057593a
            mov edi, 0x662528
            mov ecx, 0xffffffff
            sub eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov ecx, 0xffffffff
            lea edi, [esp + 8]
            sub eax, eax
            repne scasb
            dec edi
            mov ecx, edx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov edi, offset gMatchString_0067370c
            mov ecx, 0xffffffff
            sub eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov ecx, 0xffffffff
            lea edi, [esp + 8]
            sub eax, eax
            repne scasb
            dec edi
            mov ecx, edx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            lea eax, [esp + 8]
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0xa8
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov esi, eax
    L0057593a:
            mov eax, esi
            pop edi
            pop esi
            add esp, 0x104
            ret
    }
}
