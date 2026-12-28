#include "ov004_wifi.h"

extern const MoveOptions gOv004_MoveParams;

void Ov004_StartSettingsMove(void (*callback)(int event)) {
    gOv004_SettingsMove = Ov004_AllocMemory(sizeof(SettingsMove), 0x20);
    gOv004_SettingsMove->callback = callback;
    gOv004_SettingsMove->missedEvent = FALSE;
    gOv004_SettingsMove->closing = FALSE;
    {
        MoveOptions params = gOv004_MoveParams;

        params.title = Ov004_GetMessage(gOv004_Messages, MSG_MOVE_NAME);
        params.description = Ov004_GetMessage(gOv004_Messages, MSG_MOVE_INTRODUCTION);
        params.languageDigit = Ov004_GetLanguage() + '1';
        Ov004_InitMove((ShareWork *)gOv004_SettingsMove->link, &params);
    }
    if (!Ov004_StartMove()) {
        OS_HaltForever();
    }
    gOv004_SettingsMove->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_UpdateSettingsMove, 0,
                                              UI_TASK_PRIORITY);
}
