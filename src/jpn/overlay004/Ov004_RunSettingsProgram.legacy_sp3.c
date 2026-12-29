#include "../game/ov004_wifi_scene.h"
#include "ov004_wifi.h"

extern void Os_WaitForVBlank(void);    /* waits for the vertical blank */

/* The program, from beginning to end. Returns -1 if the options are wrong. */
int Ov004_RunSettingsProgram(int heap, int language, int options) {
    int list;

    gOv004_HeapMemory = heap;
    if (!Ov004_SetOptions(language, options)) {
        return -1;
    }
    gOv004_ProgramEnded = FALSE;
    Ov004_InitSystem();
    Ov004_InitDisplays();
    Ov004_InitSound();
    Ov004_SetScreen(Ov004_LoadProgram);
    list = UI_TASKS_FRAME;
    do {
        Ov004_ReadInput();
        gOv004_Screen();
        Ov004_RunTasks(list);
        Ov004_UpdateScreenPower();
        Ov004_UpdatePowerLed();
        Os_WaitForVBlank();
    } while (!gOv004_ProgramEnded);
    Ov004_FreeSystem();
    return 0;
}
