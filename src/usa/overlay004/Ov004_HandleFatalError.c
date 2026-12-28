#include "ov004_wifi_task.h"

/* The message stays: only turning the console off helps. */
void Ov004_HandleFatalError(WifiTask *task) {
    int type, code, isNew;

    isNew = TakeIsNew(task);
    if (isNew) {
        type = Wifi_GetErrorType(Wifi_GetSession());
        code = Wifi_GetErrorCode(Wifi_GetSession());
        task->errorText = Wifi_FindErrorText(type, code);
        Ov004_ShowError(task, code, 0, task->errorText, GameText_Get(TEXT_FATAL_ERROR));
    }
}
