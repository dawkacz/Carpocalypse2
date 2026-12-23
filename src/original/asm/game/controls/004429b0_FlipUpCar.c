/* Original assembly of FlipUpCar. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004429b0
void C2_NAKED C2_HOOK_FASTCALL FlipUpCar(tCar_spec* pCar_spec) {
    __asm {
            sub esp, 0x38
            push ebx
            push ebp
            push esi
            mov esi, ecx
            xor ebp, ebp
            push edi
            cmp esi, ebp
            mov dword ptr [esp + 0x14], ebp
            je L004429f2
            cmp dword ptr [esi + 0xc], 8
            jne L004429f2
            cmp dword ptr [gNet_mode], ebp
            jne L004429f2
            call FadePaletteDown
            mov ecx, 0x3c
            call KeyIsDown
            test eax, eax
            je L004429f2
    L004429e4:
            mov ecx, 0x3c
            call KeyIsDown
            test eax, eax
            jne L004429e4
    L004429f2:
            mov eax, dword ptr [esi + 0x18d4]
            cmp eax, ebp
            je L00442a0d
            mov cl, byte ptr [eax + 0x4b8]
            test cl, cl
            je L00442a0d
            mov ecx, esi
            call WeldCar
    L00442a0d:
            mov ecx, dword ptr [esi + 8]
            xor edx, edx
            call SetCollisionInfoChildsDoNothing
            mov ecx, esi
            call EnableCar
            mov ebx, 1
            xor ecx, ecx
            mov dword ptr [esp + 0x10], ebx
            lea edx, [esi + 0x1264]
    L00442a2f:
            _emit 0xd9
        _emit 0x02
            mov eax, ecx
            sar eax, 1
            fcomp dword ptr [esi + eax*4 + 0x1218]
            fnstsw ax
            test ah, 1
            jne L00442a49
            mov dword ptr [esp + 0x10], ebp
            mov ebx, ebp
    L00442a49:
            inc ecx
            add edx, 4
            cmp ecx, 4
            jl L00442a2f
            jmp L00442a5a
    L00442a54:
            mov ebx, dword ptr [esp + 0x10]
            xor ebp, ebp
    L00442a5a:
            mov ecx, dword ptr [esi + 0x10]
            fld dword ptr [ecx + 0x50]
            fsub dword ptr [esi + 0xe5c]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [ecx + 0x54]
            fsub dword ptr [esi + 0xe60]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [ecx + 0x58]
            fsub dword ptr [esi + 0xe64]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchFloat_00589c78]
            fnstsw ax
            test ah, 0x41
            jne L00442ab5
            mov dword ptr [esp + 0x10], ebp
            mov ebx, ebp
    L00442ab5:
            lea edx, [ebx + ebx*2]
            add ecx, 0x2c
            shl edx, 4
            lea edi, [edx + esi + 0xe38]
            push edi
            push ecx
            call BrMatrix34Copy
            mov eax, dword ptr [esi + 8]
            add esp, 8
            add eax, 0x8c
            push edi
            push eax
            call BrMatrix34Copy
            add esp, 8
            lea eax, [esi + 0x1c]
            push edi
            push eax
            call BrMatrix34Copy
            add esp, 8
            lea ecx, [esp + 0x20]
            lea edx, [esp + 0x1c]
            lea eax, [esp + 0x24]
            push ecx
            mov ecx, dword ptr [esi + 0x10]
            push edx
            push eax
            lea edx, [esp + 0x48]
            add ecx, 0x50
            mov dword ptr [esp + 0x48], 0
            mov dword ptr [esp + 0x4c], 0x3e9467e2
            mov dword ptr [esp + 0x50], 0
            call FindFace
            fld dword ptr [esp + 0x1c]
            _emit 0xd8
        _emit 0x1d
        _emit 0x54
        _emit 0x9c
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L00442b9e
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [esp + 0x3c]
            fadd dword ptr [eax + 0x50]
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [esp + 0x40]
            fadd dword ptr [eax + 0x54]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [esp + 0x44]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            mov ecx, dword ptr [esi + 0x10]
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [ecx + 0x50]
            mov dword ptr [edx + 0xb0], eax
            mov ecx, dword ptr [esi + 0x10]
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [ecx + 0x54]
            mov dword ptr [edx + 0xb4], eax
            mov ecx, dword ptr [esi + 0x10]
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [ecx + 0x58]
            mov dword ptr [edx + 0xb8], eax
            mov eax, dword ptr [esi + 0x10]
            mov ecx, dword ptr [eax + 0x50]
            mov dword ptr [esi + 0x40], ecx
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [esi + 0x44], edx
            mov eax, dword ptr [eax + 0x58]
            mov dword ptr [esi + 0x48], eax
    L00442b9e:
            mov ecx, dword ptr [esi + 0x10]
            mov eax, dword ptr [esi + 8]
            add ecx, 0x2c
            lea edx, [esp + 0x24]
            push ecx
            add eax, 0x68
            push edx
            push eax
            mov dword ptr [esp + 0x30], 0
            mov dword ptr [esp + 0x34], 0
            mov dword ptr [esp + 0x38], 0xb951b717
            call BrMatrix34ApplyV
            mov ecx, dword ptr [esi + 8]
            add esp, 0xc
            cmp ebx, ebp
            mov dword ptr [ecx + 0x74], ebp
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x78], ebp
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x7c], ebp
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0xa4]
            fchs
            fstp dword ptr [esi + 0x70]
            fld dword ptr [eax + 0xa8]
            fchs
            fstp dword ptr [esi + 0x74]
            fld dword ptr [eax + 0xac]
            fchs
            fstp dword ptr [esi + 0x78]
            jl L00442c2c
            inc ebx
    L00442c0c:
            lea eax, [esi + 0xe38]
            mov ebp, 0x13
    L00442c17:
            lea edi, [eax + 0x30]
            push edi
            push eax
            call BrMatrix34Copy
            add esp, 8
            dec ebp
            mov eax, edi
            jne L00442c17
            dec ebx
            jne L00442c0c
    L00442c2c:
            mov ebp, dword ptr [esi + 8]
            mov edi, dword ptr [ebp + 0x224]
            test edi, edi
            je L00442c9b
    L00442c39:
            lea eax, [edi + 0x8c]
            mov dword ptr [esp + 0x18], 3
    L00442c47:
            mov ecx, ebp
            mov edx, 3
            sub ecx, edi
    L00442c50:
            mov ebx, dword ptr [ecx + eax]
            mov dword ptr [eax], ebx
            add eax, 4
            dec edx
            jne L00442c50
            mov ecx, dword ptr [esp + 0x18]
            dec ecx
            mov dword ptr [esp + 0x18], ecx
            jne L00442c47
            push 0
            push 0
            lea ecx, [edi + 0x68]
            push 0
            push ecx
            call BrVector3SetFloat
            add esp, 0x10
            lea edx, [edi + 0x74]
            push 0
            push 0
            push 0
            push edx
            call BrVector3SetFloat
            add esp, 0x10
            mov ecx, edi
            call FlipUpCollisionInfo
            mov edi, dword ptr [edi + 0x220]
            test edi, edi
            jne L00442c39
    L00442c9b:
            mov ecx, dword ptr [esi + 8]
            call PositionChildren
            lea edx, [esp + 0x30]
            mov ecx, esi
            xor edi, edi
            call TestForCarInSensiblePlace
            test eax, eax
            jne L00442d68
    L00442cb8:
            cmp edi, 0xa
            jge L00442d68
            fld dword ptr [esp + 0x30]
            fmul dword ptr [gMatchFloat_00589c84]
            mov eax, dword ptr [esi + 0x10]
            inc edi
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [gMatchFloat_00589c84]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [gMatchFloat_00589c84]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x30]
            fadd dword ptr [eax + 0x50]
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [esp + 0x34]
            fadd dword ptr [eax + 0x54]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [esp + 0x38]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            mov eax, dword ptr [esi + 0x10]
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0x50]
            mov dword ptr [ecx + 0xb0], edx
            mov eax, dword ptr [esi + 0x10]
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [ecx + 0xb4], edx
            mov eax, dword ptr [esi + 0x10]
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0x58]
            mov dword ptr [ecx + 0xb8], edx
            mov eax, dword ptr [esi + 0x10]
            mov ecx, dword ptr [eax + 0x50]
            mov dword ptr [esi + 0x40], ecx
            mov edx, dword ptr [eax + 0x54]
            mov dword ptr [esi + 0x44], edx
            mov eax, dword ptr [eax + 0x58]
            lea edx, [esp + 0x30]
            mov ecx, esi
            mov dword ptr [esi + 0x48], eax
            call TestForCarInSensiblePlace
            test eax, eax
            je L00442cb8
    L00442d68:
            mov ecx, dword ptr [esp + 0x14]
            inc ecx
            cmp edi, 0xa
            mov dword ptr [esp + 0x14], ecx
            jne L00442d81
            mov eax, ecx
            cmp eax, 3
            jl L00442a54
    L00442d81:
            mov ecx, dword ptr [esi + 0x10]
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [ecx + 0x50]
            mov dword ptr [edx + 0xb0], eax
            mov ecx, dword ptr [esi + 0x10]
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [ecx + 0x54]
            mov dword ptr [edx + 0xb4], eax
            mov ecx, dword ptr [esi + 0x10]
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [ecx + 0x58]
            mov ecx, 4
            mov dword ptr [edx + 0xb8], eax
            xor edx, edx
            mov dword ptr [esi + 0x1254], edx
            lea eax, [esi + 0x1264]
    L00442dc1:
            mov edi, dword ptr [esi + 0x1220]
            mov dword ptr [eax], edi
            add eax, 4
            dec ecx
            jne L00442dc1
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [esi + 0x1340], edx
            mov dword ptr [esi + 0x135c], edx
            cmp esi, edx
            mov dword ptr [ecx + 0x25c], edx
            je L00442dff
            cmp dword ptr [esi + 0xc], 8
            jne L00442dff
            call InitialiseExternalCamera
            mov edx, 0x64
            mov ecx, esi
            call PositionExternalCamera
    L00442dff:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x38
            ret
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
