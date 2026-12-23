/* Original assembly of ApplyCar. replay_callbacks.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c9490
void C2_NAKED C2_HOOK_FASTCALL ApplyCar(tPipe_chunk** pChunk) {
    __asm {
            sub esp, 0x1c
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [eax]
            test ecx, 0xffffff00
            jne L004c94ad
            mov ebx, offset gProgram_state+0xac
            jmp L004c94bf
    L004c94ad:
            mov edx, ecx
            and edx, 0xff
            shr ecx, 8
            call GetCarSpec
            mov ebx, eax
    L004c94bf:
            mov esi, dword ptr [ebp]
            mov edi, dword ptr [ebx + 0x10]
            add esi, 4
            add edi, 0x2c
            mov ecx, 0xc
            rep movsd
            mov ecx, dword ptr [ebp]
            mov edx, dword ptr [ebx + 8]
            add ecx, 0x34
            add edx, 0x68
            mov eax, dword ptr [ecx]
            mov dword ptr [edx], eax
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [edx + 4], eax
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [edx + 8], ecx
            mov eax, dword ptr [ebx + 8]
            mov edx, dword ptr [ebx + 0x10]
            add edx, 0x2c
            lea ecx, [eax + 0x68]
            push edx
            add eax, 0x1a8
            push ecx
            push eax
            call BrMatrix34TApplyV
            mov ecx, dword ptr [ebx + 8]
            add esp, 0xc
            fld dword ptr [ecx + 0x1a8]
            fld dword ptr [ecx + 0x1ac]
            fld dword ptr [ecx + 0x1b0]
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            faddp st(1), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fcomp qword ptr [gMatchDouble_0058a958]
            fstp st(0)
            fnstsw ax
            fstp st(0)
            test ah, 1
            fstp st(0)
            je L004c955f
            mov eax, dword ptr [ebx + 0x10]
            fld dword ptr [eax + 0x44]
            fchs
            fstp dword ptr [ebx + 0x70]
            fld dword ptr [eax + 0x48]
            fchs
            fstp dword ptr [ebx + 0x74]
            fld dword ptr [eax + 0x4c]
            fchs
            fstp dword ptr [ebx + 0x78]
            jmp L004c95d2
    L004c955f:
            fld dword ptr [ecx + 0x68]
            fld dword ptr [ecx + 0x6c]
            fld dword ptr [ecx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058a960]
            fnstsw ax
            test ah, 0x41
            jne L004c95c1
            _emit 0xdc
        _emit 0x3d
        _emit 0x68
        _emit 0xa9
        _emit 0x58
        _emit 0x00
            fld dword ptr [ecx + 0x68]
            fmul st(0), st(1)
            fstp dword ptr [ebx + 0x70]
            fld dword ptr [ecx + 0x6c]
            fmul st(0), st(1)
            fstp dword ptr [ebx + 0x74]
            fld dword ptr [ecx + 0x70]
            fmul st(0), st(1)
            fstp dword ptr [ebx + 0x78]
            fstp st(0)
            jmp L004c95d2
    L004c95c1:
            xor eax, eax
            mov dword ptr [ebx + 0x70], 0x3f800000
            fstp st(0)
            mov dword ptr [ebx + 0x74], eax
            mov dword ptr [ebx + 0x78], eax
    L004c95d2:
            mov edx, dword ptr [ebx + 0x10]
            lea esi, [ebx + 0x4c]
            fld dword ptr [ebx + 0x58]
            add edx, 0x50
            mov eax, esi
            mov ecx, dword ptr [edx]
            fmul dword ptr [gMatchFloat_0058a914]
            mov dword ptr [eax], ecx
            mov ecx, dword ptr [edx + 4]
            mov dword ptr [eax + 4], ecx
            mov edx, dword ptr [edx + 8]
            mov dword ptr [eax + 8], edx
            lea ecx, [esp + 0x14]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [ebx + 0x5c]
            fmul dword ptr [gMatchFloat_0058a914]
            lea edx, [esp + 0x20]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [ebx + 0x60]
            fmul dword ptr [gMatchFloat_0058a914]
            fstp dword ptr [esp + 0x1c]
            mov eax, dword ptr [ebx + 0x10]
            add eax, 0x2c
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x2c]
            _emit 0xd8
        _emit 0x06
            add esp, 0xc
            pop edi
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [esp + 0x20]
            fadd dword ptr [ebx + 0x50]
            pop esi
            fstp dword ptr [ebx + 0x50]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [ebx + 0x54]
            fstp dword ptr [ebx + 0x54]
            mov eax, dword ptr [ebp]
            movsx ecx, word ptr [eax + 0x40]
            mov dword ptr [esp + 8], ecx
            fild dword ptr [esp + 8]
            fmul qword ptr [gMatchDouble_0058a970]
            fstp dword ptr [ebx + 0x4a4]
            mov edx, dword ptr [ebp]
            mov ax, word ptr [edx + 0x42]
            xor edx, edx
            and eax, 0x7ff
            lea eax, [eax + eax*4]
            shl eax, 1
            mov dword ptr [esp + 8], eax
            fild dword ptr [esp + 8]
            fstp dword ptr [ebx + 0x1340]
            mov ecx, dword ptr [ebp]
            mov dx, word ptr [ecx + 0x42]
            shr edx, 0xc
            dec edx
            mov dword ptr [ebx + 0x135c], edx
            mov eax, dword ptr [ebp]
            mov cx, word ptr [eax + 0x42]
            shr ecx, 0xb
            and ecx, 1
            mov dword ptr [ebx + 0x64], ecx
            mov edx, dword ptr [ebp]
            pop ebp
            mov eax, dword ptr [edx + 0x44]
            mov dword ptr [ebx + 0x18cc], eax
            pop ebx
            add esp, 0x1c
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
