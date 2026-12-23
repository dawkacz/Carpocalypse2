/* Original assembly of LocalWindowedDDSetup. win32_ssdx.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005000a0
void C2_NAKED C2_HOOK_FASTCALL LocalWindowedDDSetup(int pWidth, int pHeight, int* pPitch) {
    __asm {
            sub esp, 0x6c
            push ebx
            push ebp
            push esi
            mov ebx, edx
            push edi
            mov ebp, ecx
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
            lea edi, [esp + 0x10]
            push offset gMatchFloat_00660624
            rep stosd
            mov dword ptr [esp + 0x14], 0x6c
            mov dword ptr [esp + 0x18], 1
            mov dword ptr [esp + 0x7c], 0x200
            call dr_dprintf
            mov eax, dword ptr [gDirectDraw]
            add esp, 4
            lea edx, [esp + 0x10]
            mov ecx, dword ptr [eax]
            push 0
            push offset gPrimary_surface
            push edx
            push eax
            call dword ptr [ecx + 0x18]
            mov esi, eax
            test esi, esi
            jne L00500261
            mov ecx, 0x1b
            lea edi, [esp + 0x10]
            rep stosd
            push offset gMatchFloat_006605dc
            mov dword ptr [esp + 0x14], 0x6c
            mov dword ptr [esp + 0x18], 7
            mov dword ptr [esp + 0x7c], 0x840
            mov dword ptr [esp + 0x20], ebp
            mov dword ptr [esp + 0x1c], ebx
            call dr_dprintf
            mov eax, dword ptr [gDirectDraw]
            add esp, 4
            lea edx, [esp + 0x10]
            mov ecx, dword ptr [eax]
            push esi
            push offset gAttached_surface
            push edx
            push eax
            call dword ptr [ecx + 0x18]
            mov esi, eax
            test esi, esi
            jne L00500261
            mov eax, dword ptr [gDirectDraw]
            push esi
            push offset gDirectDrawClipper
            push esi
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x10]
            mov esi, eax
            test esi, esi
            jne L00500261
            mov eax, dword ptr [gDirectDrawClipper]
            mov ecx, dword ptr [gHWnd_SSDX]
            push ecx
            push esi
            mov edx, dword ptr [eax]
            push eax
            call dword ptr [edx + 0x20]
            mov esi, eax
            test esi, esi
            jne L00500261
            mov eax, dword ptr [gPrimary_surface]
            mov ecx, dword ptr [gDirectDrawClipper]
            push ecx
            push eax
            mov edx, dword ptr [eax]
            call dword ptr [edx + 0x70]
            mov esi, eax
            test esi, esi
            jne L00500261
            mov edx, dword ptr [gHWnd_SSDX]
            push edx
            _emit 0xff
        _emit 0x15
        _emit 0xc0
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov esi, eax
            push offset gSSDX_system_palette
            push 0x100
            push 0
            push esi
            _emit 0xff
        _emit 0x15
        _emit 0x24
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov eax, dword ptr [gHWnd_SSDX]
            push esi
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0xb4
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov eax, offset gSSDX_system_palette+0x3
    L005001f0:
            cmp eax, offset gSSDX_system_palette+0x2b
            jl L00500203
            cmp eax, offset gSSDX_system_palette+0x3d7
            jg L00500203
            mov byte ptr [eax], 4
            jmp L00500206
    L00500203:
            mov byte ptr [eax], 0
    L00500206:
            add eax, 4
            cmp eax, offset gEnumerate_DirectX_surfaces+0x3
            jl L005001f0
            push offset gMatchFloat_006605a8
            call dr_dprintf
            mov eax, dword ptr [gDirectDraw]
            add esp, 4
            mov ecx, dword ptr [eax]
            push 0
            push offset gDirectDrawPalette
            push offset gSSDX_system_palette
            push 0x44
            push eax
            call dword ptr [ecx + 0x14]
            mov esi, eax
            test esi, esi
            jne L00500261
            push offset gMatchFloat_00660578
            call dr_dprintf
            mov eax, dword ptr [gPrimary_surface]
            mov ecx, dword ptr [gDirectDrawPalette]
            add esp, 4
            mov edx, dword ptr [eax]
            push ecx
            push eax
            call dword ptr [edx + 0x7c]
            mov esi, eax
            test esi, esi
            je L00500268
    L00500261:
            mov ecx, esi
            call SSDXLogError
    L00500268:
            call SSDXLockAttachedSurface
            mov eax, dword ptr [gAttached_surface_locked]
            test eax, eax
            je L005002ac
            mov eax, dword ptr [gAttached_surface]
            mov ecx, dword ptr [gSSDXLockedRect]
            push ecx
            push eax
            mov edx, dword ptr [eax]
            call dword ptr [edx + 0x80]
            mov edi, eax
            test edi, edi
            jne L00500298
            mov dword ptr [gAttached_surface_locked], eax
            jmp L005002ac
    L00500298:
            push 0x66052c
            call dr_dprintf
            add esp, 4
            mov ecx, edi
            call SSDXLogError
    L005002ac:
            mov edx, dword ptr [esp + 0x80]
            mov eax, dword ptr [gSSDXPitch]
            pop edi
            mov dword ptr [edx], eax
            mov eax, esi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x6c
            ret 4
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
