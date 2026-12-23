/* Original assembly of _M_br_device_pixelmap_gen_line. pmgen.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053c840
br_error C2_NAKED C2_HOOK_CDECL _M_br_device_pixelmap_gen_line(br_device_pixelmap* self, br_point* s, br_point* e, br_uint_32 colour) {
    __asm {
            mov eax, dword ptr [esp + 0xc]
            sub esp, 0x38
            mov ecx, dword ptr [esp + 0x40]
            lea edx, [esp + 0x28]
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x48]
            push edi
            push esi
            push eax
            push ecx
            lea eax, [esp + 0x4c]
            push edx
            push eax
            call PixelmapLineClip
            add esp, 0x14
            test eax, eax
            je L0053d643
            movsx eax, word ptr [esi + 0x38]
            mov edx, dword ptr [esp + 0x40]
            mov edi, dword ptr [esp + 0x38]
            movsx ecx, word ptr [esi + 0x3a]
            mov ebp, dword ptr [esp + 0x44]
            sub edx, eax
            sub edi, eax
            mov eax, dword ptr [esp + 0x3c]
            sub ebp, ecx
            sub eax, ecx
            mov ecx, edi
            mov dword ptr [esp + 0x3c], eax
            sub ecx, edx
            mov eax, 0
            setns al
            dec eax
            mov dword ptr [esp + 0x38], edi
            mov edi, dword ptr [esp + 0x3c]
            and al, 0xfe
            inc eax
            mov dword ptr [esp + 0x44], ebp
            mov ebx, eax
            mov dword ptr [esp + 0x40], edx
            imul ebx, ecx
            sub edi, ebp
            mov ecx, 0
            setns cl
            dec ecx
            and ecx, 0xfffffffe
            inc ecx
            mov ebp, ecx
            imul ebp, edi
            test ebx, ebx
            jne L0053c8f5
            test ebp, ebp
            jne L0053c8f5
            mov edx, dword ptr [esp + 0x58]
            mov ecx, dword ptr [esi]
            lea eax, [esp + 0x40]
            push edx
            push eax
            push esi
            call dword ptr [ecx + 0xa0]
            add esp, 0xc
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x38
            ret
    L0053c8f5:
            sub eax, ecx
            neg eax
            sbb eax, eax
            and al, 0xfe
            inc eax
            cmp ebp, ebx
            mov dword ptr [esp + 0x10], eax
            jle L0053c93e
            mov ecx, dword ptr [esp + 0x44]
            mov eax, dword ptr [esp + 0x38]
            mov edi, dword ptr [esp + 0x3c]
            xor edx, ecx
            xor eax, edi
            xor ecx, edx
            xor edi, eax
            xor ebx, ebp
            xor edx, ecx
            xor eax, edi
            xor ebp, ebx
            mov dword ptr [esp + 0x44], ecx
            mov dword ptr [esp + 0x40], edx
            mov dword ptr [esp + 0x3c], edi
            mov dword ptr [esp + 0x38], eax
            xor ebx, ebp
            mov dword ptr [esp + 0x14], 1
            jmp L0053c94e
    L0053c93e:
            mov eax, dword ptr [esp + 0x38]
            mov ecx, dword ptr [esp + 0x44]
            mov dword ptr [esp + 0x14], 0
    L0053c94e:
            cmp edx, eax
            jle L0053c962
            mov edi, eax
            mov eax, dword ptr [esp + 0x3c]
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x54], edx
            jmp L0053c970
    L0053c962:
            mov dword ptr [esp + 0x4c], ecx
            mov ecx, dword ptr [esp + 0x3c]
            mov edi, edx
            mov dword ptr [esp + 0x54], eax
    L0053c970:
            mov dword ptr [esp + 0x50], ecx
            lea ecx, [ebx - 1]
            mov eax, ecx
            cdq
            and edx, 3
            add eax, edx
            sar eax, 2
            mov dword ptr [esp + 0x28], eax
            mov eax, ecx
            cdq
            xor eax, edx
            sub eax, edx
            and eax, 3
            xor eax, edx
            sub eax, edx
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0053c9ae
            mov edx, dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0x34], edi
            mov dword ptr [esp + 0x30], edx
            jmp L0053c9ba
    L0053c9ae:
            mov eax, dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x34], eax
    L0053c9ba:
            mov edx, dword ptr [esp + 0x58]
            mov ecx, dword ptr [esi]
            lea eax, [esp + 0x30]
            push edx
            push eax
            push esi
            call dword ptr [ecx + 0xa0]
            mov eax, dword ptr [esp + 0x20]
            add esp, 0xc
            test eax, eax
            je L0053c9ea
            mov ecx, dword ptr [esp + 0x50]
            mov edx, dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x30], ecx
            mov dword ptr [esp + 0x34], edx
            jmp L0053c9fa
    L0053c9ea:
            mov eax, dword ptr [esp + 0x54]
            mov ecx, dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], ecx
    L0053c9fa:
            mov eax, dword ptr [esp + 0x58]
            mov edx, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push eax
            push ecx
            push esi
            call dword ptr [edx + 0xa0]
            lea eax, [ebp + ebp]
            add esp, 0xc
            mov dword ptr [esp + 0x20], eax
            sub eax, ebx
            shl eax, 1
            mov dword ptr [esp + 0x2c], eax
            jns L0053cfbf
            mov edx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x28]
            lea ecx, [edx + edx]
            mov dword ptr [esp + 0x24], ecx
            sub ecx, ebx
            test eax, eax
            mov dword ptr [esp + 0x18], ecx
            jle L0053d64d
            mov ebx, dword ptr [esp + 0x58]
            mov ebp, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x28], eax
            jmp L0053ca55
    L0053ca51:
            mov ecx, dword ptr [esp + 0x18]
    L0053ca55:
            mov edx, dword ptr [esp + 0x54]
            mov eax, dword ptr [esp + 0x4c]
            inc edi
            dec edx
            test ecx, ecx
            mov dword ptr [esp + 0x54], edx
            jge L0053cb4e
            test ebp, ebp
            je L0053ca79
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edi
            jmp L0053ca81
    L0053ca79:
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x34], eax
    L0053ca81:
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push ebx
            push ecx
            push esi
            call dword ptr [eax + 0xa0]
            add esp, 0xc
            test ebp, ebp
            je L0053caa6
            mov edx, dword ptr [esp + 0x4c]
            inc edi
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x34], edi
            jmp L0053cab3
    L0053caa6:
            mov eax, dword ptr [esp + 0x4c]
            inc edi
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x34], eax
    L0053cab3:
            mov ecx, dword ptr [esi]
            lea edx, [esp + 0x30]
            push ebx
            push edx
            push esi
            call dword ptr [ecx + 0xa0]
            add esp, 0xc
            test ebp, ebp
            je L0053cadb
            mov eax, dword ptr [esp + 0x50]
            mov ecx, dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], ecx
            jmp L0053caeb
    L0053cadb:
            mov edx, dword ptr [esp + 0x54]
            mov eax, dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x34], eax
    L0053caeb:
            mov ecx, dword ptr [esi]
            lea edx, [esp + 0x30]
            push ebx
            push edx
            push esi
            call dword ptr [ecx + 0xa0]
            add esp, 0xc
            test ebp, ebp
            je L0053cb18
            mov eax, dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [esp + 0x54]
            dec eax
            mov dword ptr [esp + 0x54], eax
            mov dword ptr [esp + 0x34], eax
            jmp L0053cb2d
    L0053cb18:
            mov eax, dword ptr [esp + 0x54]
            mov ecx, dword ptr [esp + 0x50]
            dec eax
            mov dword ptr [esp + 0x34], ecx
            mov dword ptr [esp + 0x54], eax
            mov dword ptr [esp + 0x30], eax
    L0053cb2d:
            mov edx, dword ptr [esi]
            lea eax, [esp + 0x30]
            push ebx
            push eax
            push esi
            call dword ptr [edx + 0xa0]
            mov ecx, dword ptr [esp + 0x30]
            mov eax, dword ptr [esp + 0x24]
            add esp, 0xc
            add eax, ecx
            jmp L0053cd5a
    L0053cb4e:
            mov edx, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x18]
            cmp ecx, edx
            jge L0053cc58
            test ebp, ebp
            je L0053cb6c
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edi
            jmp L0053cb74
    L0053cb6c:
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x34], eax
    L0053cb74:
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push ebx
            push ecx
            push esi
            call dword ptr [eax + 0xa0]
            add esp, 0xc
            test ebp, ebp
            je L0053cba3
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x10]
            add eax, ecx
            inc edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edi
            jmp L0053cbba
    L0053cba3:
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x10]
            inc edi
            add eax, ecx
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x34], eax
    L0053cbba:
            mov edx, dword ptr [esi]
            lea eax, [esp + 0x30]
            push ebx
            push eax
            push esi
            call dword ptr [edx + 0xa0]
            add esp, 0xc
            test ebp, ebp
            je L0053cbe2
            mov ecx, dword ptr [esp + 0x50]
            mov edx, dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x30], ecx
            mov dword ptr [esp + 0x34], edx
            jmp L0053cbf2
    L0053cbe2:
            mov eax, dword ptr [esp + 0x54]
            mov ecx, dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], ecx
    L0053cbf2:
            mov edx, dword ptr [esi]
            lea eax, [esp + 0x30]
            push ebx
            push eax
            push esi
            call dword ptr [edx + 0xa0]
            add esp, 0xc
            test ebp, ebp
            je L0053cc25
            mov eax, dword ptr [esp + 0x50]
            mov edx, dword ptr [esp + 0x10]
            sub eax, edx
            mov dword ptr [esp + 0x50], eax
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [esp + 0x54]
            dec eax
            mov dword ptr [esp + 0x54], eax
            jmp L0053cc40
    L0053cc25:
            mov eax, dword ptr [esp + 0x54]
            mov ecx, dword ptr [esp + 0x10]
            dec eax
            mov dword ptr [esp + 0x54], eax
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [esp + 0x50]
            sub eax, ecx
            mov dword ptr [esp + 0x50], eax
    L0053cc40:
            mov ecx, dword ptr [esi]
            lea edx, [esp + 0x30]
            push ebx
            push edx
            push esi
            mov dword ptr [esp + 0x40], eax
            call dword ptr [ecx + 0xa0]
            jmp L0053cd4d
    L0053cc58:
            test ebp, ebp
            je L0053cc70
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x34], edi
            add eax, ecx
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x30], eax
            jmp L0053cc82
    L0053cc70:
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x30], edi
            add eax, ecx
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x34], eax
    L0053cc82:
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push ebx
            push ecx
            push esi
            call dword ptr [eax + 0xa0]
            add esp, 0xc
            test ebp, ebp
            je L0053cca7
            mov edx, dword ptr [esp + 0x4c]
            inc edi
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x34], edi
            jmp L0053ccb4
    L0053cca7:
            mov eax, dword ptr [esp + 0x4c]
            inc edi
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x34], eax
    L0053ccb4:
            mov ecx, dword ptr [esi]
            lea edx, [esp + 0x30]
            push ebx
            push edx
            push esi
            call dword ptr [ecx + 0xa0]
            add esp, 0xc
            test ebp, ebp
            je L0053cce2
            mov eax, dword ptr [esp + 0x50]
            mov ecx, dword ptr [esp + 0x10]
            sub eax, ecx
            mov dword ptr [esp + 0x50], eax
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [esp + 0x54]
            jmp L0053ccf8
    L0053cce2:
            mov ecx, dword ptr [esp + 0x54]
            mov eax, dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x30], ecx
            mov ecx, dword ptr [esp + 0x10]
            sub eax, ecx
            mov dword ptr [esp + 0x50], eax
    L0053ccf8:
            mov edx, dword ptr [esi]
            mov dword ptr [esp + 0x34], eax
            lea eax, [esp + 0x30]
            push ebx
            push eax
            push esi
            call dword ptr [edx + 0xa0]
            add esp, 0xc
            test ebp, ebp
            je L0053cd29
            mov eax, dword ptr [esp + 0x54]
            mov ecx, dword ptr [esp + 0x50]
            dec eax
            mov dword ptr [esp + 0x30], ecx
            mov dword ptr [esp + 0x54], eax
            mov dword ptr [esp + 0x34], eax
            jmp L0053cd3e
    L0053cd29:
            mov eax, dword ptr [esp + 0x54]
            mov edx, dword ptr [esp + 0x50]
            dec eax
            mov dword ptr [esp + 0x34], edx
            mov dword ptr [esp + 0x54], eax
            mov dword ptr [esp + 0x30], eax
    L0053cd3e:
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push ebx
            push ecx
            push esi
            call dword ptr [eax + 0xa0]
    L0053cd4d:
            mov edx, dword ptr [esp + 0x38]
            mov eax, dword ptr [esp + 0x24]
            add esp, 0xc
            add eax, edx
    L0053cd5a:
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x28]
            dec eax
            mov dword ptr [esp + 0x28], eax
            jne L0053ca51
            mov ecx, dword ptr [esp + 0x18]
    L0053cd71:
            mov edx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x4c]
            test edx, edx
            je L0053d643
            test ecx, ecx
            jge L0053ce2f
            test ebp, ebp
            je L0053cd98
            inc edi
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edi
            jmp L0053cda1
    L0053cd98:
            inc edi
            mov dword ptr [esp + 0x34], eax
            mov dword ptr [esp + 0x30], edi
    L0053cda1:
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push ebx
            push ecx
            push esi
            call dword ptr [eax + 0xa0]
            mov eax, dword ptr [esp + 0x28]
            add esp, 0xc
            cmp eax, 1
            jle L0053cdee
            test ebp, ebp
            je L0053cdcf
            mov edx, dword ptr [esp + 0x4c]
            inc edi
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x34], edi
            jmp L0053cddc
    L0053cdcf:
            mov eax, dword ptr [esp + 0x4c]
            inc edi
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x34], eax
    L0053cddc:
            mov ecx, dword ptr [esi]
            lea edx, [esp + 0x30]
            push ebx
            push edx
            push esi
            call dword ptr [ecx + 0xa0]
            add esp, 0xc
    L0053cdee:
            cmp dword ptr [esp + 0x1c], 2
            jle L0053d643
            test ebp, ebp
            je L0053ce16
            mov ecx, dword ptr [esp + 0x54]
            mov eax, dword ptr [esp + 0x50]
            dec ecx
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], ecx
            mov ecx, dword ptr [esi]
            push ebx
            jmp L0053d634
    L0053ce16:
            mov edx, dword ptr [esp + 0x54]
            mov eax, dword ptr [esp + 0x50]
            mov ecx, dword ptr [esi]
            dec edx
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x34], eax
            push ebx
            jmp L0053d634
    L0053ce2f:
            cmp ecx, dword ptr [esp + 0x20]
            jge L0053cef9
            test ebp, ebp
            je L0053ce48
            inc edi
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edi
            jmp L0053ce51
    L0053ce48:
            inc edi
            mov dword ptr [esp + 0x34], eax
            mov dword ptr [esp + 0x30], edi
    L0053ce51:
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push ebx
            push ecx
            push esi
            call dword ptr [eax + 0xa0]
            mov eax, dword ptr [esp + 0x28]
            add esp, 0xc
            cmp eax, 1
            jle L0053ceaa
            test ebp, ebp
            je L0053ce85
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x4c]
            add edx, eax
            inc edi
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x34], edi
            jmp L0053ce98
    L0053ce85:
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x4c]
            inc edi
            add ecx, edx
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x34], ecx
    L0053ce98:
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push ebx
            push ecx
            push esi
            call dword ptr [eax + 0xa0]
            add esp, 0xc
    L0053ceaa:
            cmp dword ptr [esp + 0x1c], 2
            jle L0053d643
            test ebp, ebp
            je L0053cecc
            mov eax, dword ptr [esp + 0x54]
            mov edx, dword ptr [esp + 0x50]
            dec eax
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x34], eax
            jmp L0053cedd
    L0053cecc:
            mov ecx, dword ptr [esp + 0x54]
            mov edx, dword ptr [esp + 0x50]
            dec ecx
            mov dword ptr [esp + 0x34], edx
            mov dword ptr [esp + 0x30], ecx
    L0053cedd:
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push ebx
            push ecx
            push esi
            call dword ptr [eax + 0xa0]
            add esp, 0xc
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x38
            ret
    L0053cef9:
            test ebp, ebp
            je L0053cf12
            mov ecx, dword ptr [esp + 0x10]
            add eax, ecx
            inc edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edi
            jmp L0053cf25
    L0053cf12:
            mov ecx, dword ptr [esp + 0x10]
            inc edi
            add eax, ecx
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x34], eax
    L0053cf25:
            mov edx, dword ptr [esi]
            lea eax, [esp + 0x30]
            push ebx
            push eax
            push esi
            call dword ptr [edx + 0xa0]
            mov eax, dword ptr [esp + 0x28]
            add esp, 0xc
            cmp eax, 1
            jle L0053cf72
            test ebp, ebp
            je L0053cf53
            mov ecx, dword ptr [esp + 0x4c]
            inc edi
            mov dword ptr [esp + 0x30], ecx
            mov dword ptr [esp + 0x34], edi
            jmp L0053cf60
    L0053cf53:
            mov edx, dword ptr [esp + 0x4c]
            inc edi
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x34], edx
    L0053cf60:
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push ebx
            push ecx
            push esi
            call dword ptr [eax + 0xa0]
            add esp, 0xc
    L0053cf72:
            cmp dword ptr [esp + 0x1c], 2
            jle L0053d643
            test ebp, ebp
            je L0053cfa0
            mov eax, dword ptr [esp + 0x50]
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x54]
            sub eax, ecx
            mov ecx, dword ptr [esi]
            dec edx
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edx
            push ebx
            jmp L0053d634
    L0053cfa0:
            mov eax, dword ptr [esp + 0x54]
            mov ecx, dword ptr [esp + 0x10]
            dec eax
            push ebx
            mov dword ptr [esp + 0x34], eax
            mov eax, dword ptr [esp + 0x54]
            sub eax, ecx
            mov ecx, dword ptr [esi]
            mov dword ptr [esp + 0x38], eax
            jmp L0053d634
    L0053cfbf:
            sub ebp, ebx
            shl ebp, 1
            mov dword ptr [esp + 0x20], ebp
            lea eax, [ebp + ebp]
            mov dword ptr [esp + 0x24], eax
            add eax, ebx
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x28]
            test eax, eax
            jle L0053d361
            mov dword ptr [esp + 0x28], eax
    L0053cfe5:
            mov edx, dword ptr [esp + 0x54]
            mov eax, dword ptr [esp + 0x18]
            inc edi
            dec edx
            test eax, eax
            mov dword ptr [esp + 0x54], edx
            jle L0053d136
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0053d01b
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x10]
            add eax, ecx
            mov dword ptr [esp + 0x34], edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x30], eax
            jmp L0053d031
    L0053d01b:
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x10]
            add eax, ecx
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x34], eax
    L0053d031:
            mov ebx, dword ptr [esp + 0x58]
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push ebx
            push ecx
            push esi
            call dword ptr [eax + 0xa0]
            mov ebp, dword ptr [esp + 0x20]
            add esp, 0xc
            test ebp, ebp
            je L0053d068
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x10]
            add eax, ecx
            inc edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edi
            jmp L0053d07f
    L0053d068:
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x10]
            inc edi
            add eax, ecx
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x34], eax
    L0053d07f:
            mov edx, dword ptr [esi]
            lea eax, [esp + 0x30]
            push ebx
            push eax
            push esi
            call dword ptr [edx + 0xa0]
            add esp, 0xc
            test ebp, ebp
            je L0053d0ad
            mov ebx, dword ptr [esp + 0x50]
            mov eax, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x54]
            sub ebx, eax
            mov dword ptr [esp + 0x30], ebx
            mov dword ptr [esp + 0x34], ebp
            jmp L0053d0c3
    L0053d0ad:
            mov ebx, dword ptr [esp + 0x50]
            mov eax, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x54]
            sub ebx, eax
            mov dword ptr [esp + 0x30], ebp
            mov dword ptr [esp + 0x34], ebx
    L0053d0c3:
            mov edx, dword ptr [esp + 0x58]
            mov ecx, dword ptr [esi]
            lea eax, [esp + 0x30]
            push edx
            push eax
            push esi
            call dword ptr [ecx + 0xa0]
            mov eax, dword ptr [esp + 0x20]
            add esp, 0xc
            test eax, eax
            je L0053d0fa
            mov ecx, dword ptr [esp + 0x10]
            sub ebx, ecx
            dec ebp
            mov dword ptr [esp + 0x50], ebx
            mov dword ptr [esp + 0x30], ebx
            mov dword ptr [esp + 0x54], ebp
            mov dword ptr [esp + 0x34], ebp
            jmp L0053d111
    L0053d0fa:
            mov eax, dword ptr [esp + 0x10]
            dec ebp
            sub ebx, eax
            mov dword ptr [esp + 0x54], ebp
            mov dword ptr [esp + 0x30], ebp
            mov dword ptr [esp + 0x50], ebx
            mov dword ptr [esp + 0x34], ebx
    L0053d111:
            mov edx, dword ptr [esp + 0x58]
            mov ecx, dword ptr [esi]
            lea eax, [esp + 0x30]
            push edx
            push eax
            push esi
            call dword ptr [ecx + 0xa0]
            mov ecx, dword ptr [esp + 0x30]
            mov eax, dword ptr [esp + 0x24]
            add esp, 0xc
            add eax, ecx
            jmp L0053d34e
    L0053d136:
            mov ecx, dword ptr [esp + 0x20]
            cmp eax, ecx
            mov eax, dword ptr [esp + 0x14]
            jge L0053d23c
            test eax, eax
            je L0053d158
            mov edx, dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0x34], edi
            mov dword ptr [esp + 0x30], edx
            jmp L0053d164
    L0053d158:
            mov eax, dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x34], eax
    L0053d164:
            mov ebx, dword ptr [esp + 0x58]
            mov ecx, dword ptr [esi]
            lea edx, [esp + 0x30]
            push ebx
            push edx
            push esi
            call dword ptr [ecx + 0xa0]
            mov ebp, dword ptr [esp + 0x20]
            add esp, 0xc
            test ebp, ebp
            je L0053d19b
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x10]
            add eax, ecx
            inc edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edi
            jmp L0053d1b2
    L0053d19b:
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x10]
            inc edi
            add eax, ecx
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x34], eax
    L0053d1b2:
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push ebx
            push ecx
            push esi
            call dword ptr [eax + 0xa0]
            add esp, 0xc
            test ebp, ebp
            je L0053d1da
            mov ebp, dword ptr [esp + 0x50]
            mov ebx, dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x30], ebp
            mov dword ptr [esp + 0x34], ebx
            jmp L0053d1ea
    L0053d1da:
            mov ebx, dword ptr [esp + 0x54]
            mov ebp, dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x30], ebx
            mov dword ptr [esp + 0x34], ebp
    L0053d1ea:
            mov eax, dword ptr [esp + 0x58]
            mov edx, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push eax
            push ecx
            push esi
            call dword ptr [edx + 0xa0]
            mov eax, dword ptr [esp + 0x20]
            add esp, 0xc
            test eax, eax
            je L0053d220
            mov ecx, dword ptr [esp + 0x10]
            sub ebp, ecx
            dec ebx
            mov dword ptr [esp + 0x50], ebp
            mov dword ptr [esp + 0x30], ebp
            mov dword ptr [esp + 0x54], ebx
            jmp L0053d32a
    L0053d220:
            mov eax, dword ptr [esp + 0x10]
            dec ebx
            sub ebp, eax
            mov dword ptr [esp + 0x54], ebx
            mov dword ptr [esp + 0x30], ebx
            mov dword ptr [esp + 0x50], ebp
            mov dword ptr [esp + 0x34], ebp
            jmp L0053d32e
    L0053d23c:
            test eax, eax
            je L0053d258
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x10]
            add eax, ecx
            mov dword ptr [esp + 0x34], edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x30], eax
            jmp L0053d26e
    L0053d258:
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x10]
            add eax, ecx
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x34], eax
    L0053d26e:
            mov ebx, dword ptr [esp + 0x58]
            mov edx, dword ptr [esi]
            lea eax, [esp + 0x30]
            push ebx
            push eax
            push esi
            call dword ptr [edx + 0xa0]
            mov ebp, dword ptr [esp + 0x20]
            add esp, 0xc
            test ebp, ebp
            je L0053d29b
            mov ecx, dword ptr [esp + 0x4c]
            inc edi
            mov dword ptr [esp + 0x30], ecx
            mov dword ptr [esp + 0x34], edi
            jmp L0053d2a8
    L0053d29b:
            mov edx, dword ptr [esp + 0x4c]
            inc edi
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x34], edx
    L0053d2a8:
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push ebx
            push ecx
            push esi
            call dword ptr [eax + 0xa0]
            add esp, 0xc
            test ebp, ebp
            je L0053d2da
            mov ebx, dword ptr [esp + 0x50]
            mov eax, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x54]
            sub ebx, eax
            mov dword ptr [esp + 0x50], ebx
            mov dword ptr [esp + 0x30], ebx
            mov dword ptr [esp + 0x34], ebp
            jmp L0053d2f4
    L0053d2da:
            mov ebx, dword ptr [esp + 0x50]
            mov eax, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x54]
            sub ebx, eax
            mov dword ptr [esp + 0x30], ebp
            mov dword ptr [esp + 0x50], ebx
            mov dword ptr [esp + 0x34], ebx
    L0053d2f4:
            mov eax, dword ptr [esp + 0x58]
            mov edx, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push eax
            push ecx
            push esi
            call dword ptr [edx + 0xa0]
            mov eax, dword ptr [esp + 0x20]
            add esp, 0xc
            test eax, eax
            je L0053d321
            dec ebp
            mov dword ptr [esp + 0x30], ebx
            mov dword ptr [esp + 0x54], ebp
            mov dword ptr [esp + 0x34], ebp
            jmp L0053d32e
    L0053d321:
            dec ebp
            mov dword ptr [esp + 0x54], ebp
            mov dword ptr [esp + 0x30], ebp
    L0053d32a:
            mov dword ptr [esp + 0x34], ebx
    L0053d32e:
            mov eax, dword ptr [esp + 0x58]
            mov edx, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push eax
            push ecx
            push esi
            call dword ptr [edx + 0xa0]
            mov edx, dword ptr [esp + 0x38]
            mov eax, dword ptr [esp + 0x24]
            add esp, 0xc
            add eax, edx
    L0053d34e:
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x28]
            dec eax
            mov dword ptr [esp + 0x28], eax
            jne L0053cfe5
    L0053d361:
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            je L0053d643
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            jle L0053d459
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0053d39a
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x10]
            add eax, ecx
            inc edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edi
            jmp L0053d3b1
    L0053d39a:
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x10]
            inc edi
            add eax, ecx
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x34], eax
    L0053d3b1:
            mov ebp, dword ptr [esp + 0x58]
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push ebp
            push ecx
            push esi
            call dword ptr [eax + 0xa0]
            mov eax, dword ptr [esp + 0x28]
            add esp, 0xc
            cmp eax, 1
            jle L0053d416
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0053d3ee
            mov ebx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x4c]
            inc edi
            lea eax, [ebx + edx]
            mov dword ptr [esp + 0x34], edi
            mov dword ptr [esp + 0x30], eax
            jmp L0053d402
    L0053d3ee:
            mov ebx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x4c]
            inc edi
            lea edx, [ebx + ecx]
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x34], edx
    L0053d402:
            mov eax, dword ptr [esi]
            lea ecx, [esp + 0x30]
            push ebp
            push ecx
            push esi
            call dword ptr [eax + 0xa0]
            add esp, 0xc
            jmp L0053d41a
    L0053d416:
            mov ebx, dword ptr [esp + 0x10]
    L0053d41a:
            cmp dword ptr [esp + 0x1c], 2
            jle L0053d643
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0053d445
            mov eax, dword ptr [esp + 0x50]
            mov edx, dword ptr [esp + 0x54]
            sub eax, ebx
            dec edx
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edx
            jmp L0053d631
    L0053d445:
            mov eax, dword ptr [esp + 0x54]
            dec eax
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [esp + 0x50]
            sub eax, ebx
            jmp L0053d62d
    L0053d459:
            mov ecx, dword ptr [esp + 0x20]
            cmp eax, ecx
            mov eax, dword ptr [esp + 0x14]
            jge L0053d53b
            test eax, eax
            je L0053d47c
            mov eax, dword ptr [esp + 0x4c]
            inc edi
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edi
            jmp L0053d489
    L0053d47c:
            mov ecx, dword ptr [esp + 0x4c]
            inc edi
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x34], ecx
    L0053d489:
            mov ebx, dword ptr [esp + 0x58]
            mov edx, dword ptr [esi]
            lea eax, [esp + 0x30]
            push ebx
            push eax
            push esi
            call dword ptr [edx + 0xa0]
            mov ebp, dword ptr [esp + 0x28]
            add esp, 0xc
            cmp ebp, 1
            jle L0053d4ea
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0053d4c5
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x4c]
            add ecx, edx
            inc edi
            mov dword ptr [esp + 0x30], ecx
            mov dword ptr [esp + 0x34], edi
            jmp L0053d4d8
    L0053d4c5:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x4c]
            inc edi
            add eax, ecx
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x34], eax
    L0053d4d8:
            mov edx, dword ptr [esi]
            lea eax, [esp + 0x30]
            push ebx
            push eax
            push esi
            call dword ptr [edx + 0xa0]
            add esp, 0xc
    L0053d4ea:
            cmp ebp, 2
            jle L0053d643
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0053d50e
            mov edx, dword ptr [esp + 0x54]
            mov ecx, dword ptr [esp + 0x50]
            dec edx
            mov dword ptr [esp + 0x30], ecx
            mov dword ptr [esp + 0x34], edx
            jmp L0053d51f
    L0053d50e:
            mov eax, dword ptr [esp + 0x54]
            mov ecx, dword ptr [esp + 0x50]
            dec eax
            mov dword ptr [esp + 0x34], ecx
            mov dword ptr [esp + 0x30], eax
    L0053d51f:
            mov edx, dword ptr [esi]
            lea eax, [esp + 0x30]
            push ebx
            push eax
            push esi
            call dword ptr [edx + 0xa0]
            add esp, 0xc
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x38
            ret
    L0053d53b:
            test eax, eax
            je L0053d558
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x10]
            add eax, ecx
            inc edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edi
            jmp L0053d56f
    L0053d558:
            mov eax, dword ptr [esp + 0x4c]
            mov ecx, dword ptr [esp + 0x10]
            inc edi
            add eax, ecx
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x4c], eax
            mov dword ptr [esp + 0x34], eax
    L0053d56f:
            mov ebp, dword ptr [esp + 0x58]
            mov ecx, dword ptr [esi]
            lea edx, [esp + 0x30]
            push ebp
            push edx
            push esi
            call dword ptr [ecx + 0xa0]
            mov eax, dword ptr [esp + 0x28]
            mov ebx, dword ptr [esp + 0x20]
            add esp, 0xc
            cmp eax, 1
            jle L0053d5c4
            test ebx, ebx
            je L0053d5a5
            mov eax, dword ptr [esp + 0x4c]
            inc edi
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edi
            jmp L0053d5b2
    L0053d5a5:
            mov ecx, dword ptr [esp + 0x4c]
            inc edi
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x34], ecx
    L0053d5b2:
            mov edx, dword ptr [esi]
            lea eax, [esp + 0x30]
            push ebp
            push eax
            push esi
            call dword ptr [edx + 0xa0]
            add esp, 0xc
    L0053d5c4:
            cmp dword ptr [esp + 0x1c], 2
            jle L0053d643
            mov ecx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x18]
            cmp eax, ecx
            jle L0053d609
            test ebx, ebx
            je L0053d5f4
            mov eax, dword ptr [esp + 0x50]
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x54]
            sub eax, ecx
            dec edx
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edx
            jmp L0053d631
    L0053d5f4:
            mov eax, dword ptr [esp + 0x54]
            mov ecx, dword ptr [esp + 0x10]
            dec eax
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [esp + 0x50]
            sub eax, ecx
            jmp L0053d62d
    L0053d609:
            test ebx, ebx
            je L0053d620
            mov ecx, dword ptr [esp + 0x54]
            mov eax, dword ptr [esp + 0x50]
            dec ecx
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], ecx
            jmp L0053d631
    L0053d620:
            mov edx, dword ptr [esp + 0x54]
            mov eax, dword ptr [esp + 0x50]
            dec edx
            mov dword ptr [esp + 0x30], edx
    L0053d62d:
            mov dword ptr [esp + 0x34], eax
    L0053d631:
            mov ecx, dword ptr [esi]
            push ebp
    L0053d634:
            lea edx, [esp + 0x34]
            push edx
            push esi
            call dword ptr [ecx + 0xa0]
            add esp, 0xc
    L0053d643:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x38
            ret
    L0053d64d:
            mov ebx, dword ptr [esp + 0x58]
            mov ebp, dword ptr [esp + 0x14]
            jmp L0053cd71
    }
}
