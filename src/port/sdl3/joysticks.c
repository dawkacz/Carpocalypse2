#include "joysticks.h"

#include "c2_dinput.h"
#include "joystick.h"
#include "platform.h"

tJoystick_info g_Joystick_infos[16];
int g_Count_Joystick_infos;

/* What the original code knows of a joystick (c2_dinput.h). Its device only says that there is one. */
void* gDirectInputJoystickDevices[16];
tDirectInputJoystickInfo gDirectInputJoystickInfos[16];

int Joysticks_Find(SDL_JoystickID pWhich) {
    int i;

    for (i = 0; i < g_Count_Joystick_infos; i++) {
        if (g_Joystick_infos[i].which == pWhich) {
            return i;
        }
    }
    return -1;
}

void Joysticks_Add(SDL_JoystickID pWhich, const char* pName) {
    int index;

    if (g_Count_Joystick_infos >= (int)SDL_arraysize(g_Joystick_infos)) {
        return;
    }
    index = g_Count_Joystick_infos;
    SDL_zero(g_Joystick_infos[index]);
    g_Joystick_infos[index].which = pWhich;
    SDL_strlcpy(gDirectInputJoystickInfos[index].productName, pName != NULL ? pName : "",
        sizeof(gDirectInputJoystickInfos[index].productName));
    gDirectInputJoystickDevices[index] = &g_Joystick_infos[index];
    g_Count_Joystick_infos = index + 1;
}

void Joysticks_Remove(SDL_JoystickID pWhich) {
    int index;
    int count_after;

    index = Joysticks_Find(pWhich);
    if (index < 0) {
        return;
    }
    count_after = g_Count_Joystick_infos - index - 1;
    SDL_memmove(&g_Joystick_infos[index], &g_Joystick_infos[index + 1], count_after * sizeof(g_Joystick_infos[0]));
    SDL_memmove(&gDirectInputJoystickInfos[index], &gDirectInputJoystickInfos[index + 1],
        count_after * sizeof(gDirectInputJoystickInfos[0]));
    g_Count_Joystick_infos -= 1;
    gDirectInputJoystickDevices[g_Count_Joystick_infos] = NULL;
}

/* The rule of SelectNextDInputJoystick (0x00459a70). The original does nothing when the current joystick has been
 * unplugged. Here the table shrinks then, so it starts again at the first. */
int Joysticks_Next(int pCurrent, int pCount) {
    int next;

    if (pCurrent < 0 || pCount <= 0) {
        return pCurrent;
    }
    next = pCurrent + 1;
    if (next > pCount - 1 || next > 0xf) {
        next = 0;
    }
    return next;
}

/* 0x004599d0. The original reads the table without looking whether there is such a joystick. */
const char* C2_HOOK_FASTCALL GetCurrentJoystickName(void) {
    if (gJoystick_index < 0 || gJoystick_index >= g_Count_Joystick_infos) {
        return "";
    }
    return gDirectInputJoystickInfos[gJoystick_index].productName;
}
