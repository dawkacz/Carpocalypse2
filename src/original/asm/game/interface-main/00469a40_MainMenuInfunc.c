/* Original assembly of MainMenuInfunc. interface-main.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00469a40
int C2_NAKED C2_HOOK_FASTCALL MainMenuInfunc(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 0x18
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            mov eax, dword ptr [ebp + 0xad1c]
            test eax, eax
            jne L00469a73
            call LoadMenuSettings
            mov ecx, ebp
            call FuckWithWidths
            mov eax, dword ptr [ebp + 0x114]
            test eax, eax
            je L00469a73
            mov dword ptr [eax + 0xb8c0], 1
    L00469a73:
            mov dword ptr [gFrontend_scrollbars_updated], 0
            call EdgeTriggerModeOff
            call WaitForNoKeys
            call EdgeTriggerModeOn
            call PDGetTotalTime
            mov ecx, dword ptr [gCurrent_race_group]
            mov dword ptr [gFrontend_time_last_input], eax
            mov eax, dword ptr [gRace_groups]
            sub ecx, eax
            mov eax, 0x2aaaaaab
            imul ecx
            sar edx, 1
            mov ecx, edx
            mov eax, edx
            shr ecx, 0x1f
            add eax, ecx
            mov ecx, 0xa
            cdq
            idiv ecx
            mov ecx, 0x4e
            lea ebx, [edx + 1]
            push ebx
            call IString_Get
            lea edx, [esp + 0x20]
            push eax
            push offset gMatchString_0058fd6c
            push edx
            call sprintf
            lea edi, [esp + 0x2c]
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 0x10
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [ebp + 0x439]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea ebx, [ebx*4 - 4]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov dword ptr [esp + 0x10], ebx
            and ecx, 3
            rep movsb
            mov eax, dword ptr [ebp + 0x87a4]
            mov ecx, dword ptr [ebp + 0x87a8]
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jg L00469bda
            lea ecx, [ebx + ebx*8]
            shl ecx, 4
            add ecx, ebx
            lea ebx, [ecx*4 + gRace_list+0x190]
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea edx, [ecx + ecx*2]
            lea eax, [eax + edx*2]
            lea edx, [ebp + eax*8 + 0x16c]
    L00469b4b:
            lea edi, [ebx - 0x190]
            or ecx, 0xffffffff
            xor eax, eax
            lea esi, [edx + 0x1d]
            repne scasb
            not ecx
            sub edi, ecx
            mov dword ptr [esp + 0x18], esi
            mov eax, ecx
            mov esi, edi
            mov edi, dword ptr [esp + 0x18]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, dword ptr [esp + 0x10]
            and ecx, 3
            rep movsb
            mov esi, dword ptr [gProgram_state+0x78]
            xor ecx, ecx
            cmp eax, esi
            sete cl
            mov dword ptr [edx], ecx
            mov eax, dword ptr [ebx]
            test eax, eax
            je L00469ba0
            mov dword ptr [edx - 0x2c], 2
            mov dword ptr [edx - 0x28], 3
            jmp L00469bae
    L00469ba0:
            mov dword ptr [edx - 0x2c], 0
            mov dword ptr [edx - 0x28], 1
    L00469bae:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x14]
            inc ecx
            add ebx, 0x244
            mov dword ptr [esp + 0x10], ecx
            mov ecx, dword ptr [ebp + 0x87a8]
            inc eax
            add edx, 0x158
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jle L00469b4b
    L00469bda:
            mov ecx, dword ptr [gIs_boundary_race]
            mov eax, dword ptr [gProgram_state+0x78]
            test ecx, ecx
            jne L00469bff
            mov ecx, dword ptr [gProgram_state+0x84]
            test ecx, ecx
            jne L00469bff
            mov dword ptr [ebp + 0xac0], 0xffffffff
            jmp L00469c09
    L00469bff:
            mov dword ptr [ebp + 0xac0], 1
    L00469c09:
            push 4
            push eax
            call sub_576c00
            mov eax, dword ptr [gProgram_state+0x78]
            or ecx, 0xffffffff
            add esp, 8
            lea edx, [ebp + 0x1f19]
            lea ebx, [eax + eax*8]
            shl ebx, 4
            add ebx, eax
            xor eax, eax
            shl ebx, 2
            push 0xd
            lea edi, [ebx + gRace_list+0x80]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            mov dl, 0x52
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea esi, [ebp + 0x1f19]
            mov ecx, esi
            call MungeMetaCharactersChar
            mov ecx, dword ptr [ebx + gRace_list+0x194]
            mov dl, 0x4f
            push ecx
            mov ecx, esi
            call MungeMetaCharactersNum
            mov edx, dword ptr [ebx + gRace_list+0x1dc]
            mov ecx, esi
            push edx
            mov dl, 0x4c
            call MungeMetaCharactersNum
            mov edi, offset gProgram_state+0x1a10
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [ebp + 0x19b9]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov eax, dword ptr [gProgram_state+0x8c]
            mov edx, dword ptr [gOpponents]
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            xor eax, eax
            shl ecx, 6
            lea edi, [ecx + edx + 0x90]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [ebp + 0x1c69]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, dword ptr [gProgram_state]
            call MungeCommas
            mov edi, eax
            or ecx, 0xffffffff
            lea edx, [ebp + 0x2071]
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            push 0
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            push 3
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov esi, 1
            mov dword ptr [gFrontend_car_image_outdated], esi
            mov dword ptr [ebp + 0xb8c0], esi
            mov dword ptr [gMouse_in_use], 0
            call BrActorAllocate
            mov dword ptr [gFrontend_menu_camera], eax
            mov eax, dword ptr [eax + 0x5c]
            add esp, 8
            mov byte ptr [eax + 4], 0
            mov word ptr [eax + 6], 0x3ffc
            mov dword ptr [eax + 8], 0x3f800000
            mov dword ptr [eax + 0xc], 0x40400000
            mov dword ptr [eax + 0x14], 0x44200000
            mov dword ptr [eax + 0x18], 0x43f00000
            call CreateAPOactor
            mov dword ptr [gFrontend_billboard_actors], eax
            mov ecx, dword ptr [eax + 0x1c]
            push 0xff
            push 0
            mov ecx, dword ptr [ecx + 0x40]
            push 0x80
            mov edx, 0xff
            call FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport
            mov dword ptr [gFrontend_APO_Colour_1], eax
            mov eax, dword ptr [gFrontend_billboard_actors]
            push 0xff
            push 0x80
            mov ecx, dword ptr [eax + 0x1c]
            push 0
            xor edx, edx
            mov ecx, dword ptr [ecx + 0x40]
            call FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport
            mov dword ptr [gFrontend_APO_Colour_2], eax
            mov eax, dword ptr [gFrontend_billboard_actors]
            push 0xff
            push 0xff
            mov ecx, dword ptr [eax + 0x1c]
            push 0
            xor edx, edx
            mov ecx, dword ptr [ecx + 0x40]
            call FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport
            mov ecx, ebp
            mov dword ptr [gFrontend_APO_Colour_3], eax
            call FuckWithWidths
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret
            nop
            nop
            nop
            nop
    }
}
