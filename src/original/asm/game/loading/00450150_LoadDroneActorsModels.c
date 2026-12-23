/* Original assembly of LoadDroneActorsModels. loading.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00450150
void C2_NAKED C2_HOOK_FASTCALL LoadDroneActorsModels(tDrone_spec* pDrone) {
    __asm {
            sub esp, 0x33c
            push ebx
            push ebp
            push esi
            push edi
            mov ebx, ecx
            call PossibleService
            lea eax, [esp + 0x1c]
            push eax
            call BrMatrix34Identity
            mov eax, dword ptr [ebx + 0xf0]
            xor esi, esi
            add esp, 4
            cmp eax, esi
            je L0045019d
            cmp dword ptr [eax + 0xc], esi
            je L00450188
            push eax
            call BrActorRemove
            add esp, 4
    L00450188:
            mov ecx, dword ptr [ebx + 0xf0]
            push ecx
            call BrActorFree
            add esp, 4
            mov dword ptr [ebx + 0xf0], esi
    L0045019d:
            mov eax, dword ptr [ebx + 0xec]
            cmp eax, esi
            je L004501e1
            add eax, 0x2c
            lea edx, [esp + 0x1c]
            push eax
            push edx
            call BrMatrix34Copy
            mov eax, dword ptr [ebx + 0xec]
            add esp, 8
            cmp dword ptr [eax + 0xc], esi
            je L004501cc
            push eax
            call BrActorRemove
            add esp, 4
    L004501cc:
            mov eax, dword ptr [ebx + 0xec]
            push eax
            call BrActorFree
            add esp, 4
            mov dword ptr [ebx + 0xec], esi
    L004501e1:
            _emit 0x8b
        _emit 0x0d
        _emit 0xb0
        _emit 0x4d
        _emit 0x59
        _emit 0x00
            mov dx, word ptr [gMatchData_00594db4]
            mov al, byte ptr [gMatchFloat_00594db6]
            mov dword ptr [gCurrent_load_directory], ecx
            mov word ptr [gCurrent_load_directory+0x4], dx
            mov byte ptr [gCurrent_load_directory+0x6], al
            mov edi, dword ptr [ebx + 4]
            or ecx, 0xffffffff
            xor eax, eax
            mov ebp, 3
            repne scasb
            not ecx
            sub edi, ecx
            push offset gCurrent_load_directory
            mov edx, ecx
            mov esi, edi
            mov edi, offset gCurrent_load_name
            shr ecx, 2
            rep movsd
            mov ecx, edx
            lea edx, [esp + 0x50]
            and ecx, ebp
            rep movsb
            mov edi, offset gApplication_path
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x50]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, ebp
            rep movsb
            lea ecx, [esp + 0x50]
            call PathCat
            lea edx, [esp + 0x4c]
            lea ecx, [esp + 0x4c]
            push offset gCurrent_load_name
            call PathCat
            mov ecx, dword ptr [ebx + 4]
            mov eax, dword ptr [ecx + 0x70]
            test eax, eax
            jge L004503d6
            mov edx, offset gMatchFloat_00594efc
            xor ecx, ecx
            call PrintMemoryDump
            lea edx, [esp + 0x4c]
            mov ecx, offset gDroneStorage
            call LoadAllImagesInDirectory
            lea edx, [esp + 0x4c]
            mov ecx, offset gDroneStorage
            call LoadAllShadeTablesInDirectory
            mov esi, dword ptr [gDroneStorage+0x8]
            lea edx, [esp + 0x4c]
            push 2
            mov ecx, offset gDroneStorage
            call LoadAllMaterialsInDirectory
            cmp esi, dword ptr [gDroneStorage+0x8]
            jge L0045031e
            mov edi, 4
    L004502cc:
            mov edx, dword ptr [gDroneStorage+0x38]
            mov eax, dword ptr [edx + esi*4]
            test eax, eax
            je L0045030f
            mov ecx, dword ptr [eax + 0x40]
            test ecx, ecx
            je L0045030f
            mov edx, dword ptr [eax + 0x20]
            push 0x7fff
            or edx, ebp
            mov dword ptr [eax + 0x20], edx
            mov eax, dword ptr [gDroneStorage+0x38]
            mov eax, dword ptr [eax + esi*4]
            mov ecx, dword ptr [eax + 0x20]
            or ecx, edi
            mov dword ptr [eax + 0x20], ecx
            mov ecx, dword ptr [gDroneStorage+0x38]
            mov edx, dword ptr [ecx + esi*4]
            push edx
            call BrMaterialUpdate
            add esp, 8
    L0045030f:
            call PossibleService
            mov eax, dword ptr [gDroneStorage+0x8]
            inc esi
            cmp esi, eax
            jl L004502cc
    L0045031e:
            mov eax, dword ptr [ebx + 4]
            mov ecx, dword ptr [gDroneStorage+0x4]
            lea edx, [esp + 0x4c]
            mov dword ptr [eax + 0x70], ecx
            mov ecx, offset gDroneStorage
            call LoadAllModelsInDirectory
            mov eax, dword ptr [ebx + 4]
            mov edx, dword ptr [gDroneStorage+0x4]
            sub edx, dword ptr [eax + 0x70]
            mov dword ptr [eax + 0x74], edx
            mov ecx, dword ptr [ebx + 4]
            fld dword ptr [ecx + 0x28]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 0x40
            jne L004503ca
            mov dword ptr [ecx + 0x78], 0xffffffff
            mov edx, dword ptr [ebx + 4]
            mov esi, dword ptr [edx + 0x70]
            mov eax, dword ptr [edx + 0x74]
            add eax, esi
            cmp esi, eax
            jge L0045039d
    L00450370:
            mov ecx, dword ptr [gDroneStorage+0x2c]
            mov eax, dword ptr [ecx + esi*4]
            mov ecx, dword ptr [eax + 4]
            call DRStricmp
            test eax, eax
            je L00450397
            mov edx, dword ptr [ebx + 4]
            inc esi
            mov ecx, dword ptr [edx + 0x74]
            mov edi, dword ptr [edx + 0x70]
            add ecx, edi
            cmp esi, ecx
            jl L00450370
            jmp L0045039d
    L00450397:
            mov edx, dword ptr [ebx + 4]
            mov dword ptr [edx + 0x78], esi
    L0045039d:
            mov eax, dword ptr [ebx + 4]
            mov ecx, dword ptr [eax + 0x78]
            test ecx, ecx
            jge L004503ca
            push eax
            push eax
            lea eax, [esp + 0x154]
            push offset gMatchFloat_00594ed0
            push eax
            call sprintf
            add esp, 0x10
            lea ecx, [esp + 0x14c]
            call PDFatalError
    L004503ca:
            mov edx, offset gMatchFloat_00594eac
            xor ecx, ecx
            call PrintMemoryDump
    L004503d6:
            push 0
            push 0
            call BrActorAllocate
            add esp, 8
            mov dword ptr [ebx + 0xec], eax
            lea ecx, [esp + 0x1c]
            add eax, 0x2c
            push ecx
            push eax
            call BrMatrix34Copy
            mov edx, dword ptr [ebx]
            add esp, 8
            lea eax, [esp + 0x14c]
            push edx
            push offset gMatchString_00594ea4
            push eax
            call sprintf
            mov edx, dword ptr [ebx + 0xec]
            add esp, 0xc
            lea ecx, [esp + 0x14c]
            push ecx
            push edx
            call BrResStrDup
            mov ecx, dword ptr [ebx + 0xec]
            add esp, 8
            mov dword ptr [ecx + 0x14], eax
            mov edx, dword ptr [ebx + 0xec]
            mov eax, dword ptr [gNon_track_actor]
            push edx
            push eax
            call BrActorAdd
            mov ecx, dword ptr [ebx + 4]
            add esp, 8
            lea edx, [esp + 0x4c]
            push ecx
            lea ecx, [esp + 0x250]
            call PathCat
            mov edi, 0x594e9c
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x24c]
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
            lea eax, [esp + 0x24c]
            and ecx, ebp
            push eax
            rep movsb
            call BrActorLoad
            add esp, 4
            mov dword ptr [ebx + 0xf0], eax
            test eax, eax
            jne L004504c9
            mov ecx, dword ptr [ebx + 4]
            lea edx, [esp + 0x14c]
            push ecx
            push offset gMatchFloat_00594e74
            push edx
            call sprintf
            add esp, 0xc
            lea ecx, [esp + 0x14c]
            call PDFatalError
    L004504c9:
            mov eax, dword ptr [ebx + 4]
            mov dword ptr [esp + 0x10], ebx
            mov ecx, dword ptr [eax + 0x70]
            mov edx, dword ptr [eax + 0x74]
            lea eax, [esp + 0x10]
            mov dword ptr [esp + 0x14], ecx
            mov ecx, dword ptr [ebx + 0xf0]
            mov dword ptr [esp + 0x18], edx
            push eax
            mov edx, offset LinkyCallback
            call DRActorEnumRecurse
            mov ecx, dword ptr [ebx + 0xec]
            mov byte ptr [ecx + 0x20], 1
            mov edx, dword ptr [ebx + 0xf0]
            mov eax, dword ptr [ebx + 0xec]
            push edx
            push eax
            call BrActorAdd
            mov ecx, dword ptr [ebx + 4]
            add esp, 8
            mov edx, dword ptr [ecx + 0x2c]
            test dl, 0x20
            jne L004505eb
            mov eax, dword ptr [ebx + 0xf0]
            fld dword ptr [ecx + 0x44]
            mov eax, dword ptr [eax + 0x18]
            add eax, 0x34
            or edx, 0x20
            fld dword ptr [eax + 0xc]
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fmul qword ptr [gMatchDouble_00589e58]
            _emit 0xd9
        _emit 0x00
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [ecx + 0x4c]
            fmul qword ptr [gMatchDouble_00589e58]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x54]
            fld dword ptr [eax + 0x10]
            fsub dword ptr [eax + 4]
            fld dword ptr [ecx + 0x40]
            fxch st(2)
            fmulp st(1), st(0)
            fxch st(1)
            fmul qword ptr [gMatchDouble_00589e58]
            fxch st(1)
            fadd dword ptr [eax + 4]
            fld dword ptr [ecx + 0x48]
            fxch st(1)
            fstp dword ptr [ecx + 0x58]
            fld dword ptr [eax + 0x14]
            fsub dword ptr [eax + 8]
            fxch st(1)
            fmul qword ptr [gMatchDouble_00589e58]
            fxch st(2)
            fmulp st(1), st(0)
            fld dword ptr [ecx + 0x50]
            fxch st(1)
            fadd dword ptr [eax + 8]
            fxch st(1)
            fmul qword ptr [gMatchDouble_00589e58]
            fld dword ptr [ecx + 0x3c]
            fxch st(2)
            fstp dword ptr [ecx + 0x5c]
            fld dword ptr [eax + 0xc]
            _emit 0xd8
        _emit 0x20
            fld dword ptr [eax + 0xc]
            fxch st(4)
            fmulp st(1), st(0)
            fxch st(2)
            fmul qword ptr [gMatchDouble_00589e58]
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(2)
            fstp dword ptr [ecx + 0x60]
            fld dword ptr [eax + 0x10]
            fsub dword ptr [eax + 4]
            fld dword ptr [eax + 0x10]
            fxch st(3)
            fmulp st(1), st(0)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x64]
            fld dword ptr [eax + 0x14]
            fsub dword ptr [eax + 8]
            fld dword ptr [eax + 0x14]
            fxch st(2)
            fmulp st(1), st(0)
            mov dword ptr [ecx + 0x2c], edx
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x68]
    L004505eb:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x33c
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
            nop
    }
}
