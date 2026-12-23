/* Original assembly of FogAccordingToGPSCDE. depth.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004451a0
void C2_NAKED C2_HOOK_FASTCALL FogAccordingToGPSCDE(br_material* pMaterial) {
    __asm {
            sub esp, 8
            mov edx, dword ptr [gProgram_state+0x1be0]
            push ebx
            push ebp
            push esi
            mov esi, ecx
            mov eax, dword ptr [gProgram_state+0x1be4]
            mov ecx, dword ptr [gProgram_state+0x1be8]
            mov ebx, dword ptr [gProgram_state+0x1bf0]
            mov ebp, dword ptr [gProgram_state+0x1bf4]
            mov dword ptr [esp + 0xc], ecx
            lea ecx, [edx + 1]
            push edi
            mov edi, dword ptr [gProgram_state+0x1bec]
            cmp ecx, 3
            ja L00445310
            jmp dword ptr [ecx*4 + 0x445328]
            and dword ptr [esi + 0x20], 0xfff7ffff
            jmp L00445310
            fld qword ptr [gMatchDouble_00589ca8]
            neg eax
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x14]
            fmul qword ptr [gMatchDouble_00589cb0]
            call _CIpow
            fmul dword ptr [gCamera_yon]
            fld qword ptr [gMatchDouble_00589ca8]
            fild dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589cb0]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fstp dword ptr [esi + 0x5c]
            fxch st(1)
            call _CIpow
            fmul dword ptr [gCamera_yon]
            mov eax, dword ptr [esi + 0x20]
            mov dword ptr [esi + 0x64], 0
            or eax, 0x80000
            fstp dword ptr [esi + 0x60]
            mov dword ptr [esi + 0x20], eax
            jmp L00445310
            fld qword ptr [gMatchDouble_00589ca8]
            neg eax
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x14]
            fmul qword ptr [gMatchDouble_00589cb0]
            call _CIpow
            fmul dword ptr [gCamera_yon]
            fld qword ptr [gMatchDouble_00589ca8]
            fild dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589cb0]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fstp dword ptr [esi + 0x5c]
            fxch st(1)
            call _CIpow
            fmul dword ptr [gCamera_yon]
            mov eax, dword ptr [esi + 0x20]
            mov dword ptr [esi + 0x64], 0xf8f8f8
            or eax, 0x80000
            fstp dword ptr [esi + 0x60]
            mov dword ptr [esi + 0x20], eax
            jmp L00445310
            fld qword ptr [gMatchDouble_00589ca8]
            neg eax
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x14]
            fmul qword ptr [gMatchDouble_00589cb0]
            call _CIpow
            fmul dword ptr [gCamera_yon]
            fld qword ptr [gMatchDouble_00589ca8]
            fild dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589cb0]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fstp dword ptr [esi + 0x5c]
            fxch st(1)
            call _CIpow
            fmul dword ptr [gCamera_yon]
            mov eax, dword ptr [esi + 0x20]
            shl edi, 8
            or edi, ebx
            shl edi, 8
            or edi, ebp
            or eax, 0x80000
            fstp dword ptr [esi + 0x60]
            mov dword ptr [esi + 0x20], eax
            mov dword ptr [esi + 0x64], edi
    L00445310:
            push 0x7fff
            push esi
            call BrMaterialUpdate
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
            mov edi, edi
            _emit 0xe3
            _emit 0x51
            _emit 0x44
            _emit 0x00
            _emit 0xef
            _emit 0x51
            _emit 0x44
            _emit 0x00
            _emit 0x50
            _emit 0x52
            _emit 0x44
            _emit 0x00
            _emit 0xae
            _emit 0x52
            _emit 0x44
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
