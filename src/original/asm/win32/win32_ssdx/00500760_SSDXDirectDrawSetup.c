/* Original assembly of SSDXDirectDrawSetup. win32_ssdx.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00500760
void C2_NAKED C2_HOOK_FASTCALL SSDXDirectDrawSetup(int pWidth, int pHeight, int pBits, int* pPitch) {
    __asm {
            sub esp, 0x470
            mov eax, dword ptr [gWindowed]
            push ebx
            push ebp
            mov ebx, edx
            test eax, eax
            mov ebp, ecx
            mov dword ptr [esp + 8], 0
            je L00500795
            mov eax, dword ptr [esp + 0x480]
            push eax
            call LocalWindowedDDSetup
            pop ebp
            pop ebx
            add esp, 0x470
            ret 8
    L00500795:
            push edi
            push esi
            mov esi, dword ptr [esp + 0x484]
            push esi
            push ebx
            push ebp
            push offset gMatchFloat_00660b1c
            call dr_dprintf
            mov eax, dword ptr [gEnumerate_DirectX_surfaces]
            add esp, 0x10
            test eax, eax
            jne L005007c6
            cmp ebp, 0x140
            jne L005007c6
            mov ecx, 1
            jmp L005007c8
    L005007c6:
            xor ecx, ecx
    L005007c8:
            mov eax, dword ptr [gDirectDraw2]
            push ecx
            push 0
            push esi
            mov edx, dword ptr [eax]
            push ebx
            push ebp
            push eax
            call dword ptr [edx + 0x54]
            mov esi, eax
            push ebx
            push ebp
            push 0
            push 0
            push offset gSSDXWindowPos
            _emit 0xff
        _emit 0x15
        _emit 0xcc
        _emit 0x91
        _emit 0x58
        _emit 0x00
            test esi, esi
            jne L00500984
            mov ecx, 0x1b
            xor eax, eax
            lea edi, [esp + 0x14]
            push offset gMatchFloat_00660ae8
            rep stosd
            mov eax, dword ptr [gEnumerate_DirectX_surfaces]
            mov dword ptr [esp + 0x18], 0x6c
            mov ecx, eax
            neg ecx
            sbb ecx, ecx
            xor edx, edx
            and ecx, 0x20
            or ecx, 1
            test eax, eax
            setne dl
            neg eax
            sbb eax, eax
            mov dword ptr [esp + 0x1c], ecx
            and eax, 0x18
            mov dword ptr [esp + 0x2c], edx
            or ah, 0xa
            mov dword ptr [esp + 0x80], eax
            call dr_dprintf
            mov eax, dword ptr [gDirectDraw]
            add esp, 4
            lea edx, [esp + 0x14]
            mov ecx, dword ptr [eax]
            push esi
            push offset gPrimary_surface
            push edx
            push eax
            call dword ptr [ecx + 0x18]
            mov esi, eax
            test esi, esi
            jne L00500984
            mov eax, dword ptr [gEnumerate_DirectX_surfaces]
            test eax, eax
            je L005008a8
            push offset gMatchFloat_00660aac
            call dr_dprintf
            mov eax, dword ptr [gPrimary_surface]
            add esp, 4
            lea edx, [esp + 0x10]
            mov ecx, dword ptr [eax]
            push offset LocalEnumAttachedSurfacesCallback
            push edx
            push eax
            call dword ptr [ecx + 0x24]
            mov esi, eax
            mov eax, dword ptr [esp + 0x10]
            push eax
            push offset gMatchFloat_00660a80
            call dr_dprintf
            add esp, 8
            jmp L0050090f
    L005008a8:
            push ebx
            push ebp
            push 0
            push 0
            push offset gSSDXRect
            _emit 0xff
        _emit 0x15
        _emit 0xcc
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov ecx, 0x1b
            xor eax, eax
            lea edi, [esp + 0x14]
            push offset gMatchFloat_006605dc
            rep stosd
            mov dword ptr [esp + 0x18], 0x6c
            mov dword ptr [esp + 0x1c], 7
            mov dword ptr [esp + 0x80], 0x840
            mov dword ptr [esp + 0x24], ebp
            mov dword ptr [esp + 0x20], ebx
            call dr_dprintf
            mov eax, dword ptr [gDirectDraw]
            add esp, 4
            lea edx, [esp + 0x14]
            mov ecx, dword ptr [eax]
            push 0
            push offset gAttached_surface
            push edx
            push eax
            call dword ptr [ecx + 0x18]
            mov esi, eax
    L0050090f:
            test esi, esi
            jne L00500984
            lea eax, [esp + 0x82]
            mov ecx, 0x100
    L0050091f:
            mov byte ptr [eax + 1], 0
            mov byte ptr [eax], 0
            mov byte ptr [eax - 1], 0
            mov byte ptr [eax - 2], 0
            add eax, 4
            dec ecx
            jne L0050091f
            push offset gMatchFloat_00660a4c
            call dr_dprintf
            mov eax, dword ptr [gDirectDraw]
            add esp, 4
            lea edx, [esp + 0x80]
            mov ecx, dword ptr [eax]
            push 0
            push offset gDirectDrawPalette
            push edx
            push 0x44
            push eax
            call dword ptr [ecx + 0x14]
            mov esi, eax
            test esi, esi
            jne L00500984
            push offset gMatchFloat_00660a1c
            call dr_dprintf
            mov eax, dword ptr [gPrimary_surface]
            mov edx, dword ptr [gDirectDrawPalette]
            add esp, 4
            mov ecx, dword ptr [eax]
            push edx
            push eax
            call dword ptr [ecx + 0x7c]
            mov esi, eax
    L00500984:
            call SSDXLockAttachedSurface
            mov eax, dword ptr [gAttached_surface_locked]
            test eax, eax
            je L005009c8
            mov eax, dword ptr [gAttached_surface]
            mov edx, dword ptr [gSSDXLockedRect]
            push edx
            push eax
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0x80]
            mov edi, eax
            test edi, edi
            jne L005009b4
            mov dword ptr [gAttached_surface_locked], eax
            jmp L005009c8
    L005009b4:
            push 0x66052c
            call dr_dprintf
            add esp, 4
            mov ecx, edi
            call SSDXLogError
    L005009c8:
            mov eax, dword ptr [esp + 0x488]
            mov ecx, dword ptr [gSSDXPitch]
            test esi, esi
            mov dword ptr [eax], ecx
            je L005009fe
            push offset gMatchFloat_006609ec
            call dr_dprintf
            add esp, 4
            mov ecx, esi
            call SSDXLogError
            mov eax, esi
            pop esi
            pop edi
            pop ebp
            pop ebx
            add esp, 0x470
            ret 8
    L005009fe:
            mov edx, dword ptr [gSSDXPitch]
            push edx
            push offset gMatchFloat_006609ac
            call dr_dprintf
            add esp, 8
            mov eax, esi
            pop esi
            pop edi
            pop ebp
            pop ebx
            add esp, 0x470
            ret 8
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
            nop
            nop
            nop
            nop
    }
}
