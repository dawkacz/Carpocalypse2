/* Original assembly of InitSound. sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00455080
void C2_NAKED C2_HOOK_FASTCALL InitSound(void) {
    __asm {
            mov eax, dword ptr [gVirgin_pass]
            sub esp, 0x244
            push ebp
            xor ebp, ebp
            push esi
            cmp eax, ebp
            push edi
            je L00455252
            push 0x595d9c
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x154]
            call PathCat
            lea edx, [esp + 0x150]
            lea ecx, [esp + 0x150]
            push offset gMatchString_00595d90
            call PathCat
            cmp dword ptr [gSound_override], ebp
            je L004550dc
            mov dword ptr [gSound_enabled], ebp
            mov dword ptr [gSound_available], ebp
            jmp L00455103
    L004550dc:
            mov eax, dword ptr [gPed_sound_path]
            mov edx, dword ptr [gAusterity_mode]
            push eax
            lea ecx, [esp + 0x154]
            call S3Init
            neg eax
            sbb eax, eax
            inc eax
            mov dword ptr [gSound_enabled], eax
            mov dword ptr [gSound_available], eax
    L00455103:
            push 0xbf800000
            push 0xbf800000
            push 0x3e1467e2
            call S3Set3DSoundEnvironment
            or ecx, 0xffffffff
            mov edi, offset gApplication_path
            xor eax, eax
            lea edx, [esp + 0x10]
            repne scasb
            not ecx
            sub edi, ecx
            mov dword ptr [gVirgin_pass], ebp
            mov eax, ecx
            mov esi, edi
            shr ecx, 2
            mov edi, edx
            mov dword ptr [gCD_is_disabled], ebp
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            lea edx, [esp + 0x10]
            rep movsb
            mov edi, dword ptr [gDir_separator]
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
            lea edx, [esp + 0x10]
            and ecx, 3
            rep movsb
            mov edi, 0x595cfc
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
            lea ecx, [esp + 0x10]
            call PDCheckDriveExists
            test eax, eax
            je L00455678
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x10]
            call PFfopen
            mov esi, eax
            cmp esi, ebp
            je L00455252
            lea edx, [esp + 0x100]
            mov ecx, esi
            mov byte ptr [esp + 0x100], 0
            mov byte ptr [esp + 0xb0], 0
            mov byte ptr [esp + 0x60], 0
            call GetALineWithNoPossibleService
            lea edx, [esp + 0xb0]
            mov ecx, esi
            call GetALineWithNoPossibleService
            lea edx, [esp + 0x60]
            mov ecx, esi
            call GetALineWithNoPossibleService
            mov ecx, esi
            call PFfclose
            mov esi, 0x595cf4
            lea eax, [esp + 0x60]
    L00455219:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L0045523d
            test cl, cl
            je L00455239
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L0045523d
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00455219
    L00455239:
            xor eax, eax
            jmp L00455242
    L0045523d:
            sbb eax, eax
            sbb eax, -1
    L00455242:
            test eax, eax
            jne L00455250
            mov dword ptr [gCD_fully_installed], 1
    L00455250:
            xor ebp, ebp
    L00455252:
            cmp dword ptr [gSound_available], ebp
            je L0045566e
            mov eax, dword ptr [gSound_detail_level]
            cmp eax, ebp
            jne L0045527d
            mov esi, 2
            mov ebp, 3
            mov edi, esi
            mov dword ptr [esp + 0xc], 1
            jmp L004552a7
    L0045527d:
            cmp eax, 1
            jne L00455294
            mov esi, 4
            mov edi, 3
            mov ebp, esi
            mov dword ptr [esp + 0xc], edi
            jmp L004552a7
    L00455294:
            mov ebp, 5
            mov esi, 6
            mov edi, 4
            mov dword ptr [esp + 0xc], ebp
    L004552a7:
            mov eax, dword ptr [gDriver_outlet]
            test eax, eax
            jne L004552d9
            mov edx, 1
            mov ecx, edx
            call S3CreateOutlet
            test eax, eax
            mov dword ptr [gDriver_outlet], eax
            mov dword ptr [gIndexed_outlets], eax
            jne L004552d9
            mov dword ptr [gSound_available], eax
            pop edi
            pop esi
            pop ebp
            add esp, 0x244
            ret
    L004552d9:
            mov eax, dword ptr [gMusic_outlet]
            test eax, eax
            jne L0045531c
            mov edx, 1
            mov ecx, edx
            call S3CreateOutlet
            xor ecx, ecx
            mov dword ptr [gMusic_outlet], eax
            test eax, eax
            setne cl
            mov dword ptr [gMusic_available], ecx
            mov ecx, dword ptr [gSound_enabled]
            test ecx, ecx
            mov dword ptr [gIndexed_outlets+0x8], eax
            je L0045531c
            mov edx, dword ptr [gProgram_state+0x70]
            mov ecx, eax
            call S3SetOutletVolume
    L0045531c:
            mov edx, dword ptr [gSound_detail_level]
            mov eax, dword ptr [gOld_sound_detail_level]
            cmp eax, edx
            je L004554ad
            mov ecx, dword ptr [gXXX_outlet]
            test ecx, ecx
            je L00455348
            call S3ReleaseOutlet
            mov dword ptr [gXXX_outlet], 0
    L00455348:
            mov ecx, dword ptr [gPedestrians_outlet]
            test ecx, ecx
            je L00455361
            call S3ReleaseOutlet
            mov dword ptr [gPedestrians_outlet], 0
    L00455361:
            mov ecx, dword ptr [gEngine_outlet]
            test ecx, ecx
            je L0045537a
            call S3ReleaseOutlet
            mov dword ptr [gEngine_outlet], 0
    L0045537a:
            mov ecx, dword ptr [gCar_outlet]
            test ecx, ecx
            je L00455393
            call S3ReleaseOutlet
            mov dword ptr [gCar_outlet], 0
    L00455393:
            mov eax, dword ptr [gEngine_outlet]
            test eax, eax
            jne L004553d9
            mov edx, esi
            mov ecx, esi
            call S3CreateOutlet
            test eax, eax
            mov dword ptr [gEngine_outlet], eax
            mov dword ptr [gIndexed_outlets+0x4], eax
            jne L004553c2
            mov dword ptr [gSound_available], eax
            pop edi
            pop esi
            pop ebp
            add esp, 0x244
            ret
    L004553c2:
            mov ecx, dword ptr [gSound_enabled]
            test ecx, ecx
            je L004553d9
            mov edx, dword ptr [gProgram_state+0x74]
            mov ecx, eax
            call S3SetOutletVolume
    L004553d9:
            mov eax, dword ptr [gXXX_outlet]
            test eax, eax
            jne L0045541f
            mov edx, edi
            mov ecx, edi
            call S3CreateOutlet
            test eax, eax
            mov dword ptr [gXXX_outlet], eax
            mov dword ptr [gIndexed_outlets+0xc], eax
            jne L00455408
            mov dword ptr [gSound_available], eax
            pop edi
            pop esi
            pop ebp
            add esp, 0x244
            ret
    L00455408:
            mov ecx, dword ptr [gSound_enabled]
            test ecx, ecx
            je L0045541f
            mov edx, dword ptr [gProgram_state+0x74]
            mov ecx, eax
            call S3SetOutletVolume
    L0045541f:
            mov eax, dword ptr [gPedestrians_outlet]
            test eax, eax
            jne L00455465
            mov edx, ebp
            mov ecx, ebp
            call S3CreateOutlet
            test eax, eax
            mov dword ptr [gPedestrians_outlet], eax
            mov dword ptr [gIndexed_outlets+0x10], eax
            jne L0045544e
            mov dword ptr [gSound_available], eax
            pop edi
            pop esi
            pop ebp
            add esp, 0x244
            ret
    L0045544e:
            mov ecx, dword ptr [gSound_enabled]
            test ecx, ecx
            je L00455465
            mov edx, dword ptr [gProgram_state+0x74]
            mov ecx, eax
            call S3SetOutletVolume
    L00455465:
            mov eax, dword ptr [gCar_outlet]
            test eax, eax
            jne L004554ad
            mov ecx, dword ptr [esp + 0xc]
            mov edx, ecx
            call S3CreateOutlet
            test eax, eax
            mov dword ptr [gCar_outlet], eax
            mov dword ptr [gIndexed_outlets+0x14], eax
            jne L00455496
            mov dword ptr [gSound_available], eax
            pop edi
            pop esi
            pop ebp
            add esp, 0x244
            ret
    L00455496:
            mov ecx, dword ptr [gSound_enabled]
            test ecx, ecx
            je L004554ad
            mov edx, dword ptr [gProgram_state+0x74]
            mov ecx, eax
            call S3SetOutletVolume
    L004554ad:
            mov ecx, dword ptr [gEffects_outlet]
            test ecx, ecx
            jne L004554fe
            mov edx, 2
            mov ecx, edx
            call S3CreateOutlet
            mov ecx, eax
            test ecx, ecx
            mov dword ptr [gEffects_outlet], ecx
            mov dword ptr [gIndexed_outlets+0x14], ecx
            jne L004554e4
            mov dword ptr [gSound_available], eax
            pop edi
            pop esi
            pop ebp
            add esp, 0x244
            ret
    L004554e4:
            mov eax, dword ptr [gSound_enabled]
            test eax, eax
            je L004554fe
            mov edx, dword ptr [gProgram_state+0x74]
            call S3SetOutletVolume
            mov ecx, dword ptr [gEffects_outlet]
    L004554fe:
            mov eax, dword ptr [gSound_detail_level]
            mov dword ptr [gOld_sound_detail_level], eax
            mov eax, dword ptr [gSound_enabled]
            test eax, eax
            je L0045566e
            test ecx, ecx
            je L00455524
            mov edx, dword ptr [gProgram_state+0x74]
            call S3SetOutletVolume
    L00455524:
            mov eax, dword ptr [gSound_enabled]
            test eax, eax
            je L0045558c
            mov edx, dword ptr [gProgram_state+0x74]
            mov ecx, dword ptr [gXXX_outlet]
            call S3SetOutletVolume
            mov eax, dword ptr [gSound_enabled]
            test eax, eax
            je L0045558c
            mov edx, dword ptr [gProgram_state+0x74]
            mov ecx, dword ptr [gEngine_outlet]
            call S3SetOutletVolume
            mov eax, dword ptr [gSound_enabled]
            test eax, eax
            je L0045558c
            mov edx, dword ptr [gProgram_state+0x74]
            mov ecx, dword ptr [gDriver_outlet]
            call S3SetOutletVolume
            mov eax, dword ptr [gSound_enabled]
            test eax, eax
            je L0045558c
            mov edx, dword ptr [gProgram_state+0x74]
            mov ecx, dword ptr [gPedestrians_outlet]
            call S3SetOutletVolume
    L0045558c:
            mov eax, dword ptr [gINT_00595c44]
            test eax, eax
            je L00455654
            mov ecx, dword ptr [gProgram_state+0x70]
            push ecx
            push 0x595d74
            call dr_dprintf
            mov eax, dword ptr [gCDA_started_playing]
            xor esi, esi
            add esp, 8
            cmp eax, esi
            jne L004555cf
            push 0x595d40
            call dr_dprintf
            add esp, 4
            pop edi
            pop esi
            pop ebp
            add esp, 0x244
            ret
    L004555cf:
            cmp dword ptr [gProgram_state+0x70], 0x80
            jge L00455614
            cmp dword ptr [gCD_fully_installed], esi
            je L0045566e
            cmp dword ptr [gMusic_available], esi
            je L0045566e
            mov ecx, dword ptr [gINT_00684568]
            cmp ecx, esi
            je L0045566e
            call S3StopSound
            mov dword ptr [gINT_00684554], esi
            mov dword ptr [gINT_00684568], esi
            pop edi
            pop esi
            pop ebp
            add esp, 0x244
            ret
    L00455614:
            call S3IsCDAPlaying
            test eax, eax
            jne L0045566e
            call PDGetTotalTime
            add eax, 0x2710
            push eax
            push 0x595d08
            mov dword ptr [gNext_track_finished_check], eax
            call dr_dprintf
            mov ecx, dword ptr [gINT_00595c20]
            add esp, 8
            call DRS3StartCDA
            mov dword ptr [gINT_00684568], eax
            pop edi
            pop esi
            pop ebp
            add esp, 0x244
            ret
    L00455654:
            mov eax, dword ptr [gSound_enabled]
            test eax, eax
            je L0045566e
            mov edx, dword ptr [gProgram_state+0x70]
            mov ecx, dword ptr [gMusic_outlet]
            call S3SetOutletVolume
    L0045566e:
            pop edi
            pop esi
            pop ebp
            add esp, 0x244
            ret
    L00455678:
            mov dword ptr [gCD_fully_installed], 1
            jmp L00455252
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
