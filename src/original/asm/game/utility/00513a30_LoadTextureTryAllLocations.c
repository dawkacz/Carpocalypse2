/* Original assembly of LoadTextureTryAllLocations. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00513a30
int C2_NAKED C2_HOOK_FASTCALL LoadTextureTryAllLocations(char* pName, br_pixelmap** pMaps, int pCapacity) {
    __asm {
            mov eax, 0x4298
            call _chkstk
            mov dword ptr [esp + 8], edx
            xor eax, eax
            push ebx
            push ebp
            push esi
            mov edx, ecx
            push edi
            mov edi, edx
            or ecx, 0xffffffff
            xor ebx, ebx
            repne scasb
            not ecx
            dec ecx
            mov dword ptr [esp + 0x424], ebx
            mov edi, offset gApplication_path
            mov dword ptr [esp + 0x10], edx
            mov byte ptr [ecx + edx - 4], al
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x24]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, offset gCurrent_load_directory
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L00513aef
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x24]
            mov esi, edi
            mov ebp, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea edx, [esp + 0x24]
            and ecx, 3
            rep movsb
            mov edi, offset gCurrent_load_directory
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            and ecx, 3
            rep movsb
    L00513aef:
            mov esi, 0x660108
            mov eax, offset gCurrent_load_directory
    L00513af9:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00513b1d
            test cl, cl
            je L00513b19
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00513b1d
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00513af9
    L00513b19:
            xor ebp, ebp
            jmp L00513b22
    L00513b1d:
            sbb ebp, ebp
            sbb ebp, -1
    L00513b22:
            mov dword ptr [esp + 0x14], ebp
            mov esi, 0x6556f0
            mov eax, offset gCurrent_load_directory
    L00513b30:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00513b52
            test cl, cl
            je L00513b57
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00513b52
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00513b30
            jmp L00513b57
    L00513b52:
            sbb ebx, ebx
            sbb ebx, -1
    L00513b57:
            test ebp, ebp
            je L00513bf6
            test ebx, ebx
            je L00513bf6
            lea edi, [esp + 0x24]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x24]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, offset gCurrent_load_name
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L00513bf6
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x24]
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea edx, [esp + 0x24]
            and ecx, 3
            rep movsb
            mov edi, offset gCurrent_load_name
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
    L00513bf6:
            mov eax, dword ptr [gGraf_spec_index]
            lea edi, [esp + 0x24]
            lea esi, [esp + 0x24]
            lea ecx, [eax + eax*2]
            mov dword ptr [esp + 0x20], esi
            lea edx, [eax + ecx*4]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, dword ptr [edx*4 + gGraf_specs+0x1c]
            mov eax, ecx
            mov esi, edi
            mov edi, dword ptr [esp + 0x20]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L00513c9b
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea ebp, [esp + 0x24]
            mov esi, edi
            mov edi, ebp
            mov ebp, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea ebp, [esp + 0x24]
            and ecx, 3
            rep movsb
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edx, ecx
            mov edi, ebp
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ebp, dword ptr [esp + 0x14]
            mov ecx, edx
            and ecx, 3
            rep movsb
    L00513c9b:
            lea edi, [esp + 0x24]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x24]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, dword ptr [esp + 0x10]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L00513d28
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x24]
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea edx, [esp + 0x24]
            and ecx, 3
            rep movsb
            mov edi, dword ptr [esp + 0x10]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
    L00513d28:
            mov edi, offset gApplication_path
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x224]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, offset gCurrent_load_directory
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L00513dc1
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x224]
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea edx, [esp + 0x224]
            and ecx, 3
            rep movsb
            mov edi, offset gCurrent_load_directory
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
    L00513dc1:
            test ebp, ebp
            je L00513e70
            test ebx, ebx
            je L00513e70
            lea edi, [esp + 0x224]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x224]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, offset gCurrent_load_name
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L00513e70
            mov edx, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            mov edi, edx
            lea ebx, [esp + 0x224]
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea ebx, [esp + 0x224]
            and ecx, 3
            rep movsb
            mov edi, offset gCurrent_load_name
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebp, ecx
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            and ecx, 3
            rep movsb
            jmp L00513e76
    L00513e70:
            mov edx, dword ptr [gDir_separator]
    L00513e76:
            lea edi, [esp + 0x224]
            or ecx, 0xffffffff
            xor eax, eax
            lea ebx, [esp + 0x224]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, ebx
            mov ebx, dword ptr [esp + 0x10]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L00513f0b
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea ebp, [esp + 0x224]
            mov esi, edi
            mov edi, ebp
            mov ebp, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea ebp, [esp + 0x224]
            and ecx, 3
            rep movsb
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebx, ecx
            mov edi, ebp
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
    L00513f0b:
            lea edi, [esp + 0x24]
            or ecx, 0xffffffff
            xor eax, eax
            lea ebx, [esp + 0x124]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, ebx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x6572b0
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L00513f9f
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea ebx, [esp + 0x124]
            mov esi, edi
            mov edx, ecx
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea edx, [esp + 0x124]
            and ecx, 3
            rep movsb
            mov edi, 0x6572b0
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
    L00513f9f:
            lea eax, [esp + 0x424]
            mov edx, offset GetFileName
            push eax
            lea ecx, [esp + 0x128]
            call PFForEveryFile2
            lea edi, [esp + 0x24]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x324]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x657290
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L00514050
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x324]
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            lea edx, [esp + 0x324]
            and ecx, 3
            rep movsb
            mov edi, 0x657290
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
    L00514050:
            lea eax, [esp + 0x424]
            mov edx, offset GetAdditionalFileName
            push eax
            lea ecx, [esp + 0x328]
            call PFForEveryFile2
            lea edi, [esp + 0x24]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x124]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x6572a8
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L00514101
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x124]
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            lea edx, [esp + 0x124]
            and ecx, 3
            rep movsb
            mov edi, 0x6572a8
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
    L00514101:
            lea eax, [esp + 0x424]
            mov edx, offset GetAdditionalFileName
            push eax
            lea ecx, [esp + 0x128]
            call PFForEveryFile2
            lea edi, [esp + 0x24]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x324]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x657288
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L005141b2
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x324]
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            lea edx, [esp + 0x324]
            and ecx, 3
            rep movsb
            mov edi, 0x657288
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
    L005141b2:
            lea eax, [esp + 0x424]
            mov edx, offset GetAdditionalFileName
            push eax
            lea ecx, [esp + 0x328]
            call PFForEveryFile2
            mov eax, dword ptr [esp + 0x424]
            test eax, eax
            je L0051422b
            xor ebx, ebx
            test eax, eax
            jle L0051454b
            mov edi, dword ptr [esp + 0x18]
            lea esi, [esp + 0x428]
    L005141eb:
            mov edx, dword ptr [gPixelFlags]
            mov eax, dword ptr [gRender_palette]
            lea ecx, [esp + 0x1c]
            push ecx
            push edx
            push eax
            mov edx, esi
            lea ecx, [esp + 0x30]
            call DRLdImg
            mov dword ptr [edi], eax
            inc ebx
            mov eax, dword ptr [esp + 0x424]
            add esi, 0x10
            add edi, 4
            cmp ebx, eax
            jl L005141eb
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4298
            ret 4
    L0051422b:
            lea edi, [esp + 0x224]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x124]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x6572b0
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L005142c6
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x124]
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            lea edx, [esp + 0x124]
            and ecx, 3
            rep movsb
            mov edi, 0x6572b0
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
    L005142c6:
            lea eax, [esp + 0x424]
            mov edx, offset GetFileName
            push eax
            lea ecx, [esp + 0x128]
            call PFForEveryFile2
            lea edi, [esp + 0x224]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x324]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x657290
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L0051437a
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x324]
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            lea edx, [esp + 0x324]
            and ecx, 3
            rep movsb
            mov edi, 0x657290
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
    L0051437a:
            lea eax, [esp + 0x424]
            mov edx, offset GetAdditionalFileName
            push eax
            lea ecx, [esp + 0x328]
            call PFForEveryFile2
            lea edi, [esp + 0x224]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x124]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x6572a8
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L0051442e
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x124]
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            lea edx, [esp + 0x124]
            and ecx, 3
            rep movsb
            mov edi, 0x6572a8
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
    L0051442e:
            lea eax, [esp + 0x424]
            mov edx, offset GetAdditionalFileName
            push eax
            lea ecx, [esp + 0x128]
            call PFForEveryFile2
            lea edi, [esp + 0x224]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x324]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x657288
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            je L005144e2
            mov edi, dword ptr [gDir_separator]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [esp + 0x324]
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            lea edx, [esp + 0x324]
            and ecx, 3
            rep movsb
            mov edi, 0x657288
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebx, ecx
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
    L005144e2:
            lea eax, [esp + 0x424]
            mov edx, offset GetAdditionalFileName
            push eax
            lea ecx, [esp + 0x328]
            call PFForEveryFile2
            mov eax, dword ptr [esp + 0x424]
            test eax, eax
            je L0051455a
            xor ebx, ebx
            test eax, eax
            jle L0051454b
            mov edi, dword ptr [esp + 0x18]
            lea esi, [esp + 0x428]
    L00514517:
            mov edx, dword ptr [gPixelFlags]
            mov eax, dword ptr [gRender_palette]
            lea ecx, [esp + 0x1c]
            push ecx
            push edx
            push eax
            mov edx, esi
            lea ecx, [esp + 0x230]
            call DRLdImg
            mov dword ptr [edi], eax
            inc ebx
            mov eax, dword ptr [esp + 0x424]
            add esi, 0x10
            add edi, 4
            cmp ebx, eax
            jl L00514517
    L0051454b:
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4298
            ret 4
    L0051455a:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x4298
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
