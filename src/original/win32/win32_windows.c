#include "win32_windows.h"

#include "win32.h"

#include "main.h"
#include "errors.h"
#include "packfile.h"
#include "platform.h"

#include <windows.h>

#ifdef CARPOCALYPSE2_MATCHING
extern C2_NORETURN void C2_HOOK_FASTCALL PDShutdownSystem(void);
extern C2_NORETURN void C2_HOOK_FASTCALL QuitGame(void);
extern void C2_HOOK_CDECL dr_dprintf();
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_00662f18[];
extern char gFloat_00662e48[];
extern char gFloat_00662e68[];
extern char gFloat_00662ea8[];
extern char gFloat_00662ee8[];
extern char gFloat_00662f34[];
extern char gFloat_00662f50[];
extern char gFloat_00662f64[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_00662f18[];
extern char gMatchFloat_00662e48[];
extern char gMatchFloat_00662e68[];
extern char gMatchFloat_00662ea8[];
extern char gMatchFloat_00662ee8[];
extern char gMatchFloat_00662f34[];
extern char gMatchFloat_00662f50[];
extern char gMatchFloat_00662f64[];
#endif
#ifdef C2_USE_ASM
#include "asm/win32/win32_windows/0051cad0_SDL3ServiceMessages.c"
#else
// FUNCTION: CARMA2_C 0x0051cad0
void C2_HOOK_CDECL SDL3ServiceMessages(void) {
    MSG msg;

    dr_dprintf("Win32ServiceMessages() - START");
    while (1) {
        if (gWindowActiveState == 1) {
            SetForegroundWindow(gHWnd);
        }

        if (gWindowActiveState) {
            if (PeekMessageA(&msg, NULL, 0, 0, 1) == 0) {
                dr_dprintf("Win32ServiceMessages() - breaking cos PeekMessage() returned 0");
                break;
            }
        }
        if (!gWindowActiveState) {
            if (GetMessageA(&msg, NULL, 0, 0) == -1) {
                dr_dprintf("Win32ServiceMessages() - breaking cos GetMessage() returned -1");
                break;
            }
        }
        if (msg.message == WM_QUIT) {
            dr_dprintf("WM_QUIT received.");
            if (gWindowActiveState == 2) {
                dr_dprintf("Active, so lock the surface");
                dr_dprintf("QuitGame being called...");
                QuitGame();
            }
            PDShutdownSystem();
        }
        TranslateMessage(&msg);
        dr_dprintf("Win32ServiceMessages() - dispatching message...");
        DispatchMessageA(&msg);
    }
    dr_dprintf("Win32ServiceMessages() - END");
}
#endif


void C2_HOOK_FASTCALL PDDisposeActionReplayBuffer(void) {
    if (gActionReplayBufferFile != NULL) {
        PFfclose(gActionReplayBufferFile);
        gActionReplayBufferFile = NULL;
    }
}
