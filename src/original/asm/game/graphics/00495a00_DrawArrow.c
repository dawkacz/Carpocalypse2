/* Original assembly of DrawArrow. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00495a00
void C2_NAKED C2_HOOK_FASTCALL DrawArrow(br_pixelmap* pScreen, br_uint_32 pArrow_index, const br_vector3 *pPos, br_uint_32 pColour) {
    __asm {
            sub esp, 0x24
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x38]
            mov ebx, edx
            cmp esi, -1
            push edi
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x24], ecx
            jne L00495a27
            xor ebp, ebp
            mov edi, 0x84
            mov dword ptr [esp + 0x2c], ebp
            jmp L00495a60
    L00495a27:
            mov ebp, esi
            cmp esi, 0xe0
            mov dword ptr [esp + 0x2c], ebp
            jge L00495a4b
            mov eax, esi
            xor ecx, ecx
            and al, 7
            cmp al, 4
            setge cl
            dec ecx
            and ecx, 0xff
            mov edi, ecx
            jmp L00495a60
    L00495a4b:
            mov edx, esi
            xor eax, eax
            and dl, 0xf
            cmp dl, 8
            setge al
            dec eax
            and eax, 0xff
            mov edi, eax
    L00495a60:
            mov ecx, dword ptr [gBack_screen]
            mov dword ptr [esp + 0x30], edi
            cmp byte ptr [ecx + 0x2c], 3
            je L00495ab4
            mov ecx, dword ptr [gRender_palette]
            mov edx, ebp
            call PaletteEntry16Bit
            mov ecx, dword ptr [gRender_palette]
            and eax, 0xffff
            mov edx, edi
            mov dword ptr [esp + 0x2c], eax
            call PaletteEntry16Bit
            and eax, 0xffff
            cmp esi, -1
            mov dword ptr [esp + 0x30], eax
            jne L00495ab4
            mov ecx, 0xff00ff
            call Colour24BitTo16Bit
            and eax, 0xffff
            mov dword ptr [esp + 0x30], eax
    L00495ab4:
            mov eax, ebx
            lea edx, [esp + 0x2c]
            and eax, 3
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x1c], 2
            lea eax, [eax + eax*2]
            lea ecx, [eax + eax*4]
            shl ecx, 4
            add ecx, offset gArrows
            mov dword ptr [esp + 0x18], ecx
    L00495adc:
            mov eax, dword ptr [ecx]
            lea esi, [ecx + 4]
            test eax, eax
            jle L00495b70
            mov ecx, dword ptr [esp + 0x14]
            mov edi, ebx
            and edi, 8
            and ebx, 4
            mov edx, dword ptr [ecx]
            mov ebp, eax
            mov dword ptr [esp + 0x20], edx
    L00495afd:
            mov eax, dword ptr [esi]
            test edi, edi
            je L00495b13
            mov ecx, dword ptr [esi + 4]
            add esi, 4
            neg eax
            mov dword ptr [esp + 0x10], eax
            neg ecx
            jmp L00495b1d
    L00495b13:
            mov ecx, dword ptr [esi + 4]
            add esi, 4
            mov dword ptr [esp + 0x10], eax
    L00495b1d:
            add esi, 4
            mov dword ptr [esp + 0x3c], ecx
            test ebx, ebx
            je L00495b32
            neg ecx
            mov dword ptr [esp + 0x3c], eax
            mov dword ptr [esp + 0x10], ecx
    L00495b32:
            fild dword ptr [esp + 0x3c]
            mov ecx, dword ptr [esp + 0x38]
            mov eax, dword ptr [esp + 0x20]
            push eax
            fadd dword ptr [ecx + 4]
            call _ftol
            fild dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x3c]
            push eax
            fadd dword ptr [edx]
            call _ftol
            push eax
            mov eax, dword ptr [esp + 0x30]
            push eax
            call BrPixelmapPixelSet
            add esp, 0x10
            dec ebp
            jne L00495afd
            mov ebx, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x18]
    L00495b70:
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x1c]
            add ecx, 0x3c0
            add edx, 4
            dec eax
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x1c], eax
            jne L00495adc
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret 8
            nop
            nop
    }
}
