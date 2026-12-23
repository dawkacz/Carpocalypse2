/* Original assembly of DoFlapping. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004381b0
void C2_NAKED C2_HOOK_FASTCALL DoFlapping(void) {
    __asm {
            sub esp, 0x34
            mov eax, dword ptr [gCount_toggled_doors]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            mov dword ptr [esp + 0x14], 0
            jle L00438329
            mov esi, offset gToggled_doors+0x8
            mov dword ptr [esp + 0x18], esi
    L004381d5:
            mov ecx, dword ptr [esi - 8]
            test ecx, ecx
            je L0043830b
            mov ebx, dword ptr [ecx + 0x60]
            test ebx, ebx
            je L0043830b
            mov eax, dword ptr [ebx + 8]
            test eax, eax
            je L0043830b
            mov eax, dword ptr [eax + 0x30]
            test eax, eax
            je L0043830b
            mov al, byte ptr [eax]
            test al, al
            jne L004382fe
            test byte ptr [esi], 1
            je L004382fa
            mov eax, dword ptr [esi + 4]
            mov ebp, dword ptr [esi - 4]
            test ebx, ebx
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [esp + 0x10], ebp
            je L0043830b
            mov eax, dword ptr [ebx + 8]
            test eax, eax
            je L0043830b
            mov edi, dword ptr [eax + 0x30]
            test edi, edi
            mov dword ptr [esp + 0x20], edi
            je L0043830b
            mov al, byte ptr [edi + 0x20]
            test al, al
            je L00438268
            mov edx, dword ptr [esp + 0x1c]
            push 1
            push edx
            mov edx, ebp
            call SetBitForDetachment
            mov dword ptr [ebp + 0xe24], 0
            jmp L0043830b
    L00438268:
            mov esi, dword ptr [ebx]
            test esi, esi
            je L004382c7
            mov eax, dword ptr [esi + 0x4c]
            xor ebp, ebp
            cmp word ptr [eax + 8], bp
            jbe L004382c3
            xor edi, edi
    L0043827b:
            mov eax, dword ptr [eax + 0x18]
            mov ecx, dword ptr [eax + edi + 0xc]
            xor eax, eax
            mov ax, word ptr [ecx]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [esi + 0xc]
            mov eax, dword ptr [eax + edx*8 + 8]
            test eax, eax
            je L004382ae
            mov ecx, dword ptr [eax + 0x20]
            test ch, 0x10
            jne L004382ae
            or ch, 0x10
            push 2
            push eax
            mov dword ptr [eax + 0x20], ecx
            call BrMaterialUpdate
            add esp, 8
    L004382ae:
            mov eax, dword ptr [esi + 0x4c]
            xor ecx, ecx
            inc ebp
            add edi, 0x24
            mov cx, word ptr [eax + 8]
            cmp ebp, ecx
            jl L0043827b
            mov edi, dword ptr [esp + 0x20]
    L004382c3:
            mov ebp, dword ptr [esp + 0x10]
    L004382c7:
            mov edx, dword ptr [ebx]
            mov ecx, 1
            call PipeSingleDSModel
            mov eax, dword ptr [ebp + 0x18d4]
            mov esi, dword ptr [esp + 0x18]
            mov cl, byte ptr [eax + 0x134]
            inc cl
            mov byte ptr [eax + 0x134], cl
            mov byte ptr [edi], 1
            mov dword ptr [ebp + 0xe24], 0
            jmp L0043830b
    L004382fa:
            test al, al
            je L0043830b
    L004382fe:
            test byte ptr [esi], 1
            jne L0043830b
            mov edx, dword ptr [esi - 4]
            call StopFlapping
    L0043830b:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gCount_toggled_doors]
            inc eax
            add esi, 0x10
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x18], esi
            jl L004381d5
    L00438329:
            mov eax, dword ptr [gNum_active_cars]
            xor ebp, ebp
            cmp eax, ebp
            mov dword ptr [gCount_toggled_doors], ebp
            jle L004384b1
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            mov edx, dword ptr [last_flap_bits]
            mov ebx, offset gActive_car_list
    L0043834f:
            mov esi, dword ptr [ebx]
            test esi, esi
            je L004384a0
            cmp dword ptr [esi + 0xc], 5
            jle L004384a0
            mov edi, dword ptr [esi + 0x18d4]
            test edi, edi
            je L004384a0
            mov al, byte ptr [edi + 0x134]
            test al, al
            je L0043846e
            mov eax, dword ptr [esi + 8]
            sub ecx, edx
            mov dword ptr [esp + 0x24], 0
            mov dword ptr [esp + 0x20], ecx
            fld dword ptr [eax + 0x68]
            fsub dword ptr [edi + 0x138]
            fild qword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x6c]
            fsub dword ptr [edi + 0x13c]
            fxch st(1)
            fmul dword ptr [gFLOAT_00589b34]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [eax + 0x70]
            fsub dword ptr [edi + 0x140]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fld st(2)
            fxch st(4)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fdiv dword ptr [esp + 0x10]
            fxch st(1)
            mov edx, dword ptr [esi + 0x10]
            lea eax, [esp + 0x28]
            add edx, 0x2c
            lea ecx, [esp + 0x38]
            push edx
            push eax
            push ecx
            fdiv dword ptr [esp + 0x1c]
            fxch st(3)
            fdiv dword ptr [esp + 0x1c]
            fld dword ptr [gBatty_gravity]
            fld dword ptr [gBatty_gravity+0x4]
            fld dword ptr [gBatty_gravity+0x8]
            fxch st(4)
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fadd dword ptr [esp + 0x34]
            fxch st(5)
            fstp dword ptr [esp + 0x38]
            fadd dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fxch st(1)
            fadd dword ptr [esp + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fstp st(0)
            call BrMatrix34TApplyV
            add esp, 0xc
            mov ecx, 0x17
            mov dword ptr [esp + 0x34], esi
            call ARStartPipingSession
            mov ecx, dword ptr [esi + 0xe0c]
            lea edx, [esp + 0x34]
            push edx
            push offset FlapBit
            xor edx, edx
            call DRActorEnumRecurseWithSnart
            call AREndPipingSession
    L0043846e:
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 0x68]
            mov dword ptr [edi + 0x138], ecx
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [edx + 0x6c]
            mov dword ptr [edi + 0x13c], eax
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [ecx + 0x70]
            mov dword ptr [edi + 0x140], edx
            mov ecx, dword ptr [gPHIL_last_physics_tick]
            mov edx, ecx
            mov dword ptr [last_flap_bits], edx
    L004384a0:
            mov eax, dword ptr [gNum_active_cars]
            inc ebp
            add ebx, 4
            cmp ebp, eax
            jl L0043834f
    L004384b1:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x34
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
