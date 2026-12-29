#include "ov004_wifi.h"

void Ov004_LeaveProgram(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_EnableTasks(UI_TASKS_FRAME, FALSE);
    Ov004_EnableTasks(UI_TASKS_VBLANK, FALSE);
    Ov004_FreeCells(UI_TOP);
    Ov004_FreeCells(UI_BOTTOM);
    Ov004_FreeTitle();
    Ov004_FreeCursor();
    Ov004_FreeMessages(gOv004_Messages);
    Ov004_FreeMessageFiles();
    Ov004_FreeSettings();
    Ov004_EndProgram();
}
