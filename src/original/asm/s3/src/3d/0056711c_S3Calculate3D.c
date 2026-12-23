/* Original assembly of S3Calculate3D. 3d.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056711c
int C2_NAKED C2_HOOK_FASTCALL S3Calculate3D(tS3_channel* pChannel, int pAmbient) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x60
            mov dword ptr [ebp - 0x50], edx
            mov dword ptr [ebp - 0x4c], ecx
            mov dword ptr [ebp - 0x40], 0x3f800000
            mov dword ptr [ebp - 0xc], 0
            mov dword ptr [ebp - 8], 0xbf800000
            mov dword ptr [ebp - 4], 0
            mov eax, dword ptr [ebp - 0x4c]
            mov ecx, dword ptr [eax + 0x74]
            mov dword ptr [ebp - 0x18], ecx
            cmp dword ptr [ebp - 0x18], 0
            je L00567219
            mov edx, dword ptr [ebp - 0x18]
            cmp dword ptr [edx + 8], 0
            je L00567178
            mov eax, dword ptr [ebp - 0x18]
            mov ecx, dword ptr [eax + 4]
            push ecx
            mov edx, dword ptr [ebp - 0x18]
            mov edx, dword ptr [edx + 8]
            mov ecx, dword ptr [ebp - 0x4c]
            add ecx, 0x2c
            call S3CopyVector3
    L00567178:
            mov eax, dword ptr [ebp - 0x18]
            cmp dword ptr [eax + 0xc], 0
            je L0056719b
            mov ecx, dword ptr [ebp - 0x18]
            mov edx, dword ptr [ecx + 4]
            push edx
            mov eax, dword ptr [ebp - 0x18]
            mov edx, dword ptr [eax + 0xc]
            mov ecx, dword ptr [ebp - 0x4c]
            add ecx, 0x38
            call S3CopyVector3
            jmp L00567219
    L0056719b:
            mov ecx, dword ptr [ebp - 0x4c]
            mov edx, dword ptr [ebp - 0x4c]
            fld dword ptr [ecx + 0x2c]
            fsub dword ptr [edx + 0x44]
            fimul dword ptr [gS3_delta_time]
            fdiv dword ptr [gMatchFloat_0058d4e0]
            mov eax, dword ptr [ebp - 0x4c]
            fstp dword ptr [eax + 0x38]
            mov ecx, dword ptr [ebp - 0x4c]
            mov edx, dword ptr [ebp - 0x4c]
            fld dword ptr [ecx + 0x30]
            fsub dword ptr [edx + 0x48]
            fimul dword ptr [gS3_delta_time]
            fdiv dword ptr [gMatchFloat_0058d4e0]
            mov eax, dword ptr [ebp - 0x4c]
            fstp dword ptr [eax + 0x3c]
            mov ecx, dword ptr [ebp - 0x4c]
            mov edx, dword ptr [ebp - 0x4c]
            fld dword ptr [ecx + 0x34]
            fsub dword ptr [edx + 0x4c]
            fimul dword ptr [gS3_delta_time]
            fdiv dword ptr [gMatchFloat_0058d4e0]
            mov eax, dword ptr [ebp - 0x4c]
            fstp dword ptr [eax + 0x40]
            mov ecx, dword ptr [ebp - 0x4c]
            mov edx, dword ptr [ebp - 0x4c]
            mov eax, dword ptr [edx + 0x2c]
            mov dword ptr [ecx + 0x44], eax
            mov ecx, dword ptr [ebp - 0x4c]
            mov edx, dword ptr [ebp - 0x4c]
            mov eax, dword ptr [edx + 0x30]
            mov dword ptr [ecx + 0x48], eax
            mov ecx, dword ptr [ebp - 0x4c]
            mov edx, dword ptr [ebp - 0x4c]
            mov eax, dword ptr [edx + 0x34]
            mov dword ptr [ecx + 0x4c], eax
    L00567219:
            mov ecx, dword ptr [ebp - 0x4c]
            fld dword ptr [ecx + 0x2c]
            fsub dword ptr [gS3_listener_position_now]
            mov edx, dword ptr [ebp - 0x4c]
            fld dword ptr [edx + 0x2c]
            fsub dword ptr [gS3_listener_position_now]
            fmulp st(1), st(0)
            mov eax, dword ptr [ebp - 0x4c]
            fld dword ptr [eax + 0x30]
            fsub dword ptr [gS3_listener_position_now+0x4]
            mov ecx, dword ptr [ebp - 0x4c]
            fld dword ptr [ecx + 0x30]
            fsub dword ptr [gS3_listener_position_now+0x4]
            fmulp st(1), st(0)
            faddp st(1), st(0)
            mov edx, dword ptr [ebp - 0x4c]
            fld dword ptr [edx + 0x34]
            fsub dword ptr [gS3_listener_position_now+0x8]
            mov eax, dword ptr [ebp - 0x4c]
            fld dword ptr [eax + 0x34]
            fsub dword ptr [gS3_listener_position_now+0x8]
            fmulp st(1), st(0)
            faddp st(1), st(0)
            fst dword ptr [ebp - 0x14]
            fcomp dword ptr [gMatchData_0058d4e4]
            fnstsw ax
            test ah, 1
            je L00567283
            fld dword ptr [ebp - 0x14]
            fchs
            fstp dword ptr [ebp - 0x14]
    L00567283:
            mov ecx, dword ptr [ebp - 0x4c]
            fld dword ptr [ebp - 0x14]
            fcomp dword ptr [ecx + 0x58]
            fnstsw ax
            test ah, 0x41
            jne L0056729a
            xor eax, eax
            jmp L00567571
    L0056729a:
            fld dword ptr [ebp - 0x14]
            fcomp qword ptr [gMatchData_0058d4e8]
            fnstsw ax
            test ah, 0x40
            jne L005672c0
            fld dword ptr [ebp - 0x14]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            call sqrt
            add esp, 8
            fstp dword ptr [ebp - 0x10]
            jmp L005672c7
    L005672c0:
            mov dword ptr [ebp - 0x10], 0
    L005672c7:
            cmp dword ptr [ebp - 0x50], 0
            je L0056738f
            fld dword ptr [ebp - 0x10]
            fcomp dword ptr [gMatchData_0058d4e4]
            fnstsw ax
            test ah, 0x40
            jne L0056738f
            mov edx, dword ptr [ebp - 0x4c]
            fld dword ptr [edx + 0x2c]
            fsub dword ptr [gS3_listener_position_now]
            mov eax, dword ptr [ebp - 0x4c]
            fld dword ptr [eax + 0x38]
            fsub dword ptr [gS3_listener_vel_now]
            fmulp st(1), st(0)
            mov ecx, dword ptr [ebp - 0x4c]
            fld dword ptr [ecx + 0x30]
            fsub dword ptr [gS3_listener_position_now+0x4]
            mov edx, dword ptr [ebp - 0x4c]
            fld dword ptr [edx + 0x3c]
            fsub dword ptr [gS3_listener_vel_now+0x4]
            fmulp st(1), st(0)
            faddp st(1), st(0)
            mov eax, dword ptr [ebp - 0x4c]
            fld dword ptr [eax + 0x34]
            fsub dword ptr [gS3_listener_position_now+0x8]
            mov ecx, dword ptr [ebp - 0x4c]
            fld dword ptr [ecx + 0x40]
            fsub dword ptr [gS3_listener_vel_now+0x8]
            fmulp st(1), st(0)
            faddp st(1), st(0)
            fdiv dword ptr [ebp - 0x10]
            fst dword ptr [ebp - 0x3c]
            fdiv dword ptr [gFLOAT_006b2c68]
            fsubr qword ptr [gMatchDouble_0058d4f0]
            fst dword ptr [ebp - 0x40]
            fcomp dword ptr [gMatchFloat_0058d4f8]
            fnstsw ax
            test ah, 0x41
            jne L00567362
            mov dword ptr [ebp - 0x40], 0x40000000
            jmp L00567379
    L00567362:
            fld dword ptr [ebp - 0x40]
            fcomp qword ptr [gMatchDouble_0058d500]
            fnstsw ax
            test ah, 1
            je L00567379
            mov dword ptr [ebp - 0x40], 0x3f000000
    L00567379:
            mov edx, dword ptr [ebp - 0x4c]
            fild dword ptr [edx + 0x54]
            fmul dword ptr [ebp - 0x40]
            call _ftol
            mov ecx, dword ptr [ebp - 0x4c]
            mov dword ptr [ecx + 0x10], eax
            jmp L0056739b
    L0056738f:
            mov edx, dword ptr [ebp - 0x4c]
            mov eax, dword ptr [ebp - 0x4c]
            mov ecx, dword ptr [eax + 0x54]
            mov dword ptr [edx + 0x10], ecx
    L0056739b:
            fld dword ptr [ebp - 0x10]
            fdiv dword ptr [gMatchFloat_0058d508]
            fadd dword ptr [gMatchFloat_0058d50c]
            fdivr dword ptr [gMatchFloat_0058d50c]
            fstp dword ptr [ebp - 0x38]
            cmp dword ptr [gS3_inside_cockpit], 0
            jne L005673c8
            fld dword ptr [ebp - 0x38]
            fmul dword ptr [gMatchFloat_0058d510]
            fstp dword ptr [ebp - 0x38]
    L005673c8:
            mov edx, dword ptr [ebp - 0x4c]
            fld dword ptr [edx + 0x2c]
            fsub dword ptr [gS3_listener_position_now]
            fstp dword ptr [ebp - 0x30]
            mov eax, dword ptr [ebp - 0x4c]
            fld dword ptr [eax + 0x30]
            fsub dword ptr [gS3_listener_position_now+0x4]
            fstp dword ptr [ebp - 0x2c]
            mov ecx, dword ptr [ebp - 0x4c]
            fld dword ptr [ecx + 0x34]
            fsub dword ptr [gS3_listener_position_now+0x8]
            fstp dword ptr [ebp - 0x28]
            mov edx, dword ptr [gS3_listener_left_now]
            mov dword ptr [ebp - 0x24], edx
            mov eax, dword ptr [gS3_listener_left_now+0x4]
            mov dword ptr [ebp - 0x20], eax
            mov ecx, dword ptr [gS3_listener_left_now+0x8]
            mov dword ptr [ebp - 0x1c], ecx
    L0056740f:
            fld dword ptr [ebp - 0x24]
            fmul dword ptr [ebp - 0x24]
            fld dword ptr [ebp - 0x20]
            fmul dword ptr [ebp - 0x20]
            faddp st(1), st(0)
            fld dword ptr [ebp - 0x1c]
            fmul dword ptr [ebp - 0x1c]
            faddp st(1), st(0)
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            call sqrt
            add esp, 8
            fst dword ptr [ebp - 0x54]
            fst dword ptr [ebp - 0x44]
            fcomp dword ptr [gMatchFloat_0058d514]
            fnstsw ax
            test ah, 0x41
            jne L00567472
            fld dword ptr [ebp - 0x44]
            fdivr qword ptr [gMatchDouble_0058d4f0]
            fst dword ptr [ebp - 0x58]
            fstp dword ptr [ebp - 0x44]
            fld dword ptr [ebp - 0x24]
            fmul dword ptr [ebp - 0x44]
            fstp dword ptr [ebp - 0x24]
            fld dword ptr [ebp - 0x20]
            fmul dword ptr [ebp - 0x44]
            fstp dword ptr [ebp - 0x20]
            fld dword ptr [ebp - 0x1c]
            fmul dword ptr [ebp - 0x44]
            fstp dword ptr [ebp - 0x1c]
            jmp L00567487
    L00567472:
            mov dword ptr [ebp - 0x24], 0x3f800000
            mov dword ptr [ebp - 0x20], 0
            mov dword ptr [ebp - 0x1c], 0
    L00567487:
            xor edx, edx
            test edx, edx
            jne L0056740f
    L0056748d:
            fld dword ptr [ebp - 0x30]
            fmul dword ptr [ebp - 0x30]
            fld dword ptr [ebp - 0x2c]
            fmul dword ptr [ebp - 0x2c]
            faddp st(1), st(0)
            fld dword ptr [ebp - 0x28]
            fmul dword ptr [ebp - 0x28]
            faddp st(1), st(0)
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            call sqrt
            add esp, 8
            fst dword ptr [ebp - 0x5c]
            fst dword ptr [ebp - 0x48]
            fcomp dword ptr [gMatchFloat_0058d514]
            fnstsw ax
            test ah, 0x41
            jne L005674f0
            fld dword ptr [ebp - 0x48]
            fdivr qword ptr [gMatchDouble_0058d4f0]
            fst dword ptr [ebp - 0x60]
            fstp dword ptr [ebp - 0x48]
            fld dword ptr [ebp - 0x30]
            fmul dword ptr [ebp - 0x48]
            fstp dword ptr [ebp - 0x30]
            fld dword ptr [ebp - 0x2c]
            fmul dword ptr [ebp - 0x48]
            fstp dword ptr [ebp - 0x2c]
            fld dword ptr [ebp - 0x28]
            fmul dword ptr [ebp - 0x48]
            fstp dword ptr [ebp - 0x28]
            jmp L00567505
    L005674f0:
            mov dword ptr [ebp - 0x30], 0x3f800000
            mov dword ptr [ebp - 0x2c], 0
            mov dword ptr [ebp - 0x28], 0
    L00567505:
            xor eax, eax
            test eax, eax
            jne L0056748d
            fld dword ptr [ebp - 0x24]
            fmul dword ptr [ebp - 0x30]
            fld dword ptr [ebp - 0x20]
            fmul dword ptr [ebp - 0x2c]
            faddp st(1), st(0)
            fld dword ptr [ebp - 0x1c]
            fmul dword ptr [ebp - 0x28]
            faddp st(1), st(0)
            fchs
            fstp dword ptr [ebp - 0x34]
            mov ecx, dword ptr [ebp - 0x4c]
            mov edx, dword ptr [ebp - 0x34]
            mov dword ptr [ecx + 0x28], edx
            mov eax, dword ptr [ebp - 0x4c]
            fild dword ptr [eax + 0x50]
            fmul dword ptr [ebp - 0x38]
            call _ftol
            mov ecx, dword ptr [ebp - 0x4c]
            mov dword ptr [ecx + 0x24], eax
            mov edx, dword ptr [ebp - 0x4c]
            cmp dword ptr [edx + 0x24], 0
            jge L00567556
            mov eax, dword ptr [ebp - 0x4c]
            mov dword ptr [eax + 0x24], 0
    L00567556:
            mov ecx, dword ptr [ebp - 0x4c]
            cmp dword ptr [ecx + 0x24], 0xff
            jle L0056756c
            mov edx, dword ptr [ebp - 0x4c]
            mov dword ptr [edx + 0x24], 0xff
    L0056756c:
            mov eax, 1
    L00567571:
            mov esp, ebp
            pop ebp
            ret
    }
}
